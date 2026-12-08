/**
 * @file    QuadSetHW.cpp
 * @author  ImoogDi
 * @brief   initialisation and configuration of MidiQuad.
 * @version 1.0
 * @date    2026/11/30
 * @copyright (c) 2026 ImoogDi@github.com, GPLv3
 *
 * This file is part of MidiQuad.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 */

#include <QuadCfg.h>
#include <util/atomic.h>

using namespace Cfg;

namespace QuadSet {

/**
 * @brief hardware initialisation.
 */
void hw_init(void) {
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    //DAC chip-selects 1...4 ports
    //  set as: 'High'-level and output
    digitalWriteFast(D8_CS1, HIGH);
    digitalWriteFast(D9_CS2, HIGH);
    digitalWriteFast(D10_CS3,HIGH);
    digitalWriteFast(D2_CS4, HIGH);
    pinMode(D8_CS1 , OUTPUT);
    pinMode(D9_CS2 , OUTPUT);
    pinMode(D10_CS3, OUTPUT);
    pinMode(D2_CS4 , OUTPUT);

    //encoder ports
    pinMode(D12_CLICK, INPUT_PULLUP);
    pinMode(ENCODE_A, INPUT_PULLUP);
    pinMode(ENCODE_B, INPUT_PULLUP);

    digitalWriteFast(MIDI_CLOCK, LOW);
    digitalWriteFast(MIDI_RESET, LOW);
    pinMode(MIDI_CLOCK, OUTPUT);
    pinMode(MIDI_RESET, OUTPUT);

    //shift-register 'HC595' ports
    digitalWriteFast(HC595_RCLK, LOW);
    pinMode(HC595_RCLK, OUTPUT);

    // Set Midi-Type switch A/B to 'low'->; type:A
    // set Port D0 (A3) as output and low
    digitalWriteFast(MIDI_SET_A_B, LOW);
    pinMode(MIDI_SET_A_B, OUTPUT);

    //init SPI-interface with default values
    SPI.begin();
    // set double speed
    SPI0.CTRLA |= _BV(SPI_CLK2X_bp);

    // set ~Offset1 as output and High (offset disabled)
    pinMode(CV_OUT_OFFSET_1, OUTPUT);
    digitalWriteFast(CV_OUT_OFFSET_1, HIGH);

    // set ~Offset2 as output and High (offset disabled)
    pinMode(CV_OUT_OFFSET_2, OUTPUT);
    digitalWriteFast(CV_OUT_OFFSET_2, HIGH);

    //// Set Timer TCA for LFO-signal on Gate 5 ////
    // 0. clear TCA0 timer registers
    TCA0.SINGLE.CTRLA = 0;
    TCA0.SINGLE.CTRLB = 0;
    TCA0.SINGLE.CTRLC = 0;
    TCA0.SINGLE.CTRLD = 0;
    TCA0.SINGLE.EVCTRL = 0;
    TCA0.SINGLE.INTCTRL= 0;
    // Set timer TCA0 16-Bit Timer/Counter used for Waveform Generation
    //  1. Set Prescaler in TCA0.CTRLA
    TCA0.SINGLE.CTRLA = TCA_SINGLE_CLKSEL_DIV1024_gc;
    //  2. Normal mode:
      //  set counter(CNT) TCA0.CNT
      //  write compare(TOP) to TCA0.PER
      //    PER = fclk_per / (2*prescale*frequency) - 1  (prescale=1024)
      //     frequency range: 200Hz ... 0,2Hz (PER:47...65535)
      //                        5Hz    -> PER=1952
      //                        0.15Hz -> PER=65535
    TCA0.SINGLE.CNT  = 0;
    // 2. Normal mode:
    TCA0.SINGLE.CTRLB |= TCA_SINGLE_WGMODE_NORMAL_gc;

    // 3. set corresponding port (PB2 := D5) to OUTPUT
    digitalWriteFast(AUX1_D5, LOW);
    pinMode(AUX1_D5, OUTPUT);

    //// Set Timer TCB for LFO-signal on Gate 6 ////
    // get clock from prescaler TCA
    TCB0.CTRLA = TCB_CLKSEL_CLKTCA_gc;
    // set periodic interrupt
    TCB0.CTRLB = TCB_CNTMODE_INT_gc;
    // no events used
    TCB0.EVCTRL = 0;
    // set CMP interrupt
    TCB0.INTCTRL = TCB_CAPTEI_bm;
    // reset counter
    TCB0.CNT = 0;
    // preset TOP-value
    TCB0.CCMP  = 0xFFFF;
    // D6 out TimerB
    digitalWriteFast(AUX2_D6, LOW);
    pinMode(AUX2_D6, OUTPUT);

    // set timerA TCA0 periphal Enable-flag
    TCA0.SINGLE.CTRLA |= (1<<TCA_SINGLE_ENABLE_bp);

    // disable Watchdog, write only if not busy
    while(WDT.STATUS & WDT_SYNCBUSY_bm) {}
    WDT.CTRLA = 0;
  } //end ATOMIC_BLOCK()
}

/**
 * @brief Set timer A to frequency-value.
 * @param [in ]   newfrequency    frequency-value to be set
 * @param [in ]   input_multi10   multiplicator-flag (default:false)
 */
void set_timerA_frequency(uint16_t newfrequency, bool input_multi10) {
  // PER = fclk_per / (2*prescale*frequency) - 1  (prescale=1024)
  //  for fclk_per=20Mhz
  //    factor = 20000000/(2*1024) := 9766
  //    PER = 9766 / newfrequency
  newfrequency = (newfrequency>1) ? newfrequency : 2;
  uint16_t new_topvalue = (uint16_t)(97660L/newfrequency);
  if (input_multi10 == false) new_topvalue /= 10;
  if (new_topvalue>65530) new_topvalue = 0xffff;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    TCA0.SINGLE.CNT  = 0;
    TCA0.SINGLE.PER  = new_topvalue;
  }
}

/**
 * @brief Set timer B to frequency-value.
 * @param [in ]   newfrequency    frequency-value to be set
 * @param [in ]   input_multi10   multiplicator-flag (default:false)
 */
void set_timerB_frequency(uint16_t newfrequency, bool input_multi10) {
  // PER = fclk_per / (2*prescale*frequency) - 1  (prescale=1024)
  //  for fclk_per=20Mhz
  //    factor = 20000000/(2*1024) := 9766
  //    PER = 9766 / newfrequency
  newfrequency = (newfrequency>1) ? newfrequency : 2;
  uint16_t new_topvalue = (uint16_t)(97660L/newfrequency);
  if (input_multi10 == false) new_topvalue /= 10;
  if (new_topvalue>65530) new_topvalue = 0xffff;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    TCB0.CNT  = 0;
    TCB0.CCMP  = new_topvalue;
  }
}

/**
 * @brief Start timer A.
 */
void start_timerA(void) {
  TCA0.SINGLE.CNT  = 0;
  // clear interrupt-flag before enable again
  TCA0.SINGLE.INTFLAGS = (1<<TCA_SINGLE_OVF_bp);
  // enable interrupt for OVF
  TCA0.SINGLE.INTCTRL |= (1<<TCA_SINGLE_OVF_bp);
}

/**
 * @brief Stop timer A.
 */
void stop_timerA(void) {
  // disable interrupt for OVF
  TCA0.SINGLE.INTCTRL &= (uint8_t)~(1<<TCA_SINGLE_OVF_bp);
}

/**
 * @brief Start timer B.
 */
void start_timerB(void) {
  TCB0.CNT  = 0;
  // set CMP interrupt
  TCB0.INTCTRL |= TCB_CAPTEI_bm;
  // set timerB TCB0 Enable-flag
  TCB0.CTRLA |= (1<<TCB_ENABLE_bp);
}

/**
 * @brief Stop timer B.
 */
void stop_timerB(void) {
  // stop timerB TCB0
  TCB0.CTRLA &= (uint8_t)~(1<<TCB_ENABLE_bp);
}

/**
 * @brief Starts/Stops gated timer A on Gate5-Out.
 *
 *  The attached port is set to High or Low according to the Onflag
 * @param [in ]   Onflag    starts LFO if true, else stops
 */
void Gated_LFO_Gate5(bool Onflag) {
  if(Onflag) {
    //start with high-level on Gate5-Out
    digitalWriteFast(AUX1_D5, HIGH);
    start_timerA();
  } else {
    // stop timerA TCA0
    stop_timerA();
    digitalWriteFast(AUX1_D5, LOW);
  }
}

/**
 * @brief Starts/Stops gated timer B on Gate6-Out.
 *
 *  The attached port is set to High or Low according to the Onflag
 * @param [in ]   Onflag    starts LFO if true, else stops
 */
void Gated_LFO_Gate6(bool Onflag) {
  if(Onflag) {
    //start with high-level on Gate6-Out
    digitalWriteFast(AUX2_D6, HIGH);
    start_timerB();
  } else {
    stop_timerB();
    digitalWriteFast(AUX2_D6, LOW);
  }
}

/**
 * @brief Interrupt Service for Timer TCA OVF Overflow flag.
 */
ISR(TCA0_OVF_vect)
{
  // Toggle PortB2 := D5 Pin-Out (Gate5)
  PORTB.OUTTGL = PIN2_bm;
  // clear interrupt-flag
  TCA0.SINGLE.INTFLAGS = (1<<TCA_SINGLE_OVF_bp);
}

/**
 * @brief Interrupt Service for Timer TCB.
 */
ISR(TCB0_INT_vect)
{
  // Toggle PortF4 := D6 Pin-Out (Gate6)
  PORTF.OUTTGL = PIN4_bm;
  // clear interrupt-flag
  TCB0.INTFLAGS = (1<<TCB_CAPT_bp);
}

/**
 * @brief return of Midi hardware configuration.
 * @param [out]   Midicfg   reference to midiconfiguration-struct
 * @return true if valid, else false
 */
bool get_midi_cfg(uint8_t & Midicfg) {
  bool rtnvalue=false;
  Midicfg = EEPROM[Cfg::ADDR_MIDI_CONFIG];
  if (Midicfg <= Cfg::CFG_BIT_MASK) {
    rtnvalue = true;
  }
  return rtnvalue;
}

/**
 * @brief Midi hardware configuration.
 * @param [in ]   Midicfg reference to configuration-struct
 */
void set_midi_cfg(uint8_t & Midicfg) {
  //set output / Thru Mode is set externly with MIDI.obj

  //set Midi Type: A or B output
  if (Midicfg & Cfg::CFG_BIT_MIDI_TYPE_B) {
    // set Midi Type: B
    //  Port PD0:='A3' as output and high
    digitalWriteFast(MIDI_SET_A_B, HIGH);
    pinMode(MIDI_SET_A_B, OUTPUT);
  } else {
    // set Midi Type: A
    //  Port PD0:='A3' as output and low
    digitalWriteFast(MIDI_SET_A_B, LOW);
    pinMode(MIDI_SET_A_B, OUTPUT);
  }
}

/**
 * @brief Disable Midi-data receiving.
 * @sa  used in MidiQuad.ino setup()
 */
void midi_rx_disable(void) {
  //disable RX-interrupt flag of uart1 (serial1)
  USART1.CTRLA &= ~(USART_RXCIE_bm);
}

/**
 * @brief Enable Midi-data receiving.
 * @sa  used in MidiQuad.ino loop()
 */
void midi_rx_enable(void) {
  if (USART1.CTRLA & USART_RXCIE_bm) {
    //nothing to do, already enabled
  } else {
    //set RX-enable flag
    USART1.CTRLA |= _BV(USART_RXCIE_bp);
  }
}

static int16_t max_value=0;     /**< preset max-value */
static int16_t min_value=0x3ff; /**< preset min-value */

/**
 * @brief sample Midi-Out port (wrong cable detection).
 */
void sample_midi_ports(void) {
  int16_t adc_value=0;
  adc_value=analogRead(midi_port_sample_Pin);
  max_value = (adc_value > max_value) ? adc_value : max_value;
  min_value = (adc_value < min_value) ? adc_value : min_value;
}

/**
 * @brief return max sample-value.
 * @param [in ]   reset clear max value if true, else not
 */
int16_t sample_max_value(bool reset) {
  if (reset) max_value=0;
  return max_value;
}

/**
 * @brief return min sample-value.
 * @param [in ]   reset clear min value if true, else not
 */
int16_t sample_min_value(bool reset) {
  if (reset) min_value=0x3ff;
  return min_value;
}

} //end namespace QuadSet
