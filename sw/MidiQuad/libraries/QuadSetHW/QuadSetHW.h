/**
 * @file    QuadSetHW.h
 * @author  ImoogDi
 * @brief   declaration-file for 'QuadSetHW.cpp'.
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

#ifndef _QUADSETHW_h_
#define _QUADSETHW_h_

#include <EEPROM.h>
#include "HC_74595.h"

namespace QuadSet {

/* ***************** Port-defines * (Arduino Pin Nr. ) ************ */
/* Midi-Ports */
const uint8_t MIDI_CLOCK = 3;     /**< pin PF5:='D3' as output */
const uint8_t MIDI_RESET = 4;     /**< pin PC6:='D4' as output */
const uint8_t MIDI_SET_A_B = 17;  /**< pin PD0:='A3' as output */


/* ************* ENCODER-Pins ************************ */
const uint8_t D12_CLICK = 12;     /**< pin PE1:='D12'as output */
#define ENCODE_A    A6            /**< pin PD4:='A6' as input */
#define ENCODE_B    A7            /**< pin PD5:='A7' as input */

/* ************* Offset-Pin on A1 ******************** */
const uint8_t CV_OUT_OFFSET_1 = 15;  /**< pin PD2:='A1' as output */

/* ************* 74HC595 Inputs ********************** */
// chip-/output- select
const uint8_t HC595_RCLK = 7;   /**< pin PA1:='D7' as output */
const uint8_t AUX1_D5    = 5;   /**< pin PB2:='D5' as output */
const uint8_t AUX2_D6    = 6;   /**< pin PF4:='D6' as output */

/* ************* DAC CS & SPI Pins ******************* */
const uint8_t D2_CS4 =  2;        /**< pin PA0:='D2' as output */
const uint8_t D8_CS1 =  8;        /**< pin PE3:='D8' as output */
const uint8_t D9_CS2 =  9;        /**< pin PB0:='D9' as output */
const uint8_t D10_CS3= 10;        /**< pin PB1:='D10'as output */

/************** Control Bit-Definitions ************************************/
const uint8_t CV_OUT_OFFSET_2 = 16; /**< pin PD1:='A2' as output */

/************** GATE Mask-Definitions ***********************************/
/**
 * @typedef gate_mask_t
 * @brief Gate mask-bits for Gate-control.
 */
typedef uint8_t gate_mask_t;
const gate_mask_t GATE_1_BIT = BIT0_bm; /**< Gate1 bit */
const gate_mask_t GATE_2_BIT = BIT1_bm; /**< Gate2 bit */
const gate_mask_t GATE_3_BIT = BIT2_bm; /**< Gate3 bit */
const gate_mask_t GATE_4_BIT = BIT3_bm; /**< Gate4 bit */
const bool DATA_WRITE = true; /**< write force-flag */
const bool On = true;         /**< On(true) */
const bool Off = false;       /**< Off(false) */

// pin AIN0 for midi-out connection sampling
const int midi_port_sample_Pin = A0; /**< pin PD3:='A0' as sample-input */
const bool limit_reset = true;   /**< flag for sampled limits reset */

void hw_init(void);
void set_midi_cfg(uint8_t & Midicfg);
bool get_midi_cfg(uint8_t & Midicfg);
void midi_rx_disable(void);
void midi_rx_enable(void);
void sample_midi_ports(void);
int16_t sample_max_value(bool reset=false);
int16_t sample_min_value(bool reset=false);
void set_timerA_frequency(uint16_t newfrequency, bool input_multi10=false);
void set_timerB_frequency(uint16_t newfrequency, bool input_multi10=false);
void start_timerA(void);
void stop_timerA(void);
void start_timerB(void);
void stop_timerB(void);
void Gated_LFO_Gate5(bool Onflag=true);
void Gated_LFO_Gate6(bool Onflag=true);

} //end namespace QuadSet

#endif // end #ifndef _QUADSETHW_h_
