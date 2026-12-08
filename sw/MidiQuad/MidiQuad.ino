/**
 * @file    MidiQuad.ino
 * @author  ImoogDi
 * @brief   MidiQuad app.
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
 
//////////////////////////////////////////////////////////////////////////
//midi-transver is done default on USB
//// enable:MIDI_SERIAL1 do switch to serial1 - transfer
//
#define MIDI_SERIAL1


#include <QuadSetHW.h>
#include <QuadMenu.h>
#include <QuadMidi.h>
#if not (defined(AVR_NANO_EVERY)||defined(ARDUINO_NANO_EVERY)||defined(ARDUINO_AVR_NANO_EVERY)||defined(__AVR_ATmega4809__))
  #error "Runable only on 'Arduino Nano Every' (Lack of memory on Arduino Nano)"
#endif

using namespace QuadSet;
using namespace QuadUI;

#ifndef MIDI_SERIAL1
  //using 'USB' as default transfer interface
  MIDI_CREATE_DEFAULT_INSTANCE();
#else
  //using 'serial1' as default transfer interface
  struct Serial1_Settings : public midi::DefaultSettings
  {
      static const unsigned SysExMaxSize = 256; // Accept SysEx messages up to 256 bytes long.
      static const long BaudRate = 31250;
  };
  // Create a 'MIDI' object using Serial1_Settings bound to Serial1.
  MIDI_CREATE_CUSTOM_INSTANCE(HardwareSerial, Serial1, MIDI, Serial1_Settings);
#endif


QuadUI::CMenu QuadMenu(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
CRotaryEncoder::Button_t bstate;
unsigned long int buttoncheck_timer=millis();


// -----------------------------------------------------------------------------
/**
 * @brief HW-setup for the project.
 */
void setup()
{
  uint8_t Midicfg = CFG_BIT_MASK;
  //hardware init
  QuadSet::hw_init();
  //Reset Midi-Note handling
  QuadMidi::reset_Gate_Note_values();
  QuadMidi::resetMidiCtrlValues();

  MIDI.setHandleNoteOn(QuadMidi::handleNoteOn);
  MIDI.setHandleNoteOff(QuadMidi::handleNoteOff);
  MIDI.setHandleClock(QuadMidi::handleClock);
  MIDI.setHandleStart(QuadMidi::handleStart);
  MIDI.setHandleStop(QuadMidi::handleStop);
  MIDI.setHandleContinue(QuadMidi::handleContinue);
  MIDI.setHandleSystemReset(QuadMidi::handleSystemReset);

  MIDI.setHandlePitchBend(QuadMidi::handlePitchBend);
  MIDI.setHandleControlChange(QuadMidi::handleControlChange);
  MIDI.setHandleAfterTouchChannel(QuadMidi::handleAfterTouchChannel);
  MIDI.setHandleProgramChange(QuadMidi::handleProgramChange);
  MIDI.begin(MIDI_CHANNEL_OMNI);
  //serial1 RX-data disabled to avoid unwanted-/unhandled-data and interrupts at startup. 
  QuadSet::midi_rx_disable();
  if (QuadSet::get_midi_cfg(Midicfg)) {
    // set defaults
    Midicfg = CFG_BIT_MIDI_OUT;
  } else {
    //invalid config, set defaults
    // defaults are: Midi-Out Mode: Out, Midi-connector Type: A:='0'
    Midicfg = CFG_BIT_MIDI_OUT;
  }
  QuadSet::set_midi_cfg(Midicfg);

  //startup and init default-Menu
  QuadMenu.begin();
  QuadMenu.InitDisplay();
  // check for longtime pressed button on startup -> enter calibrationmode
  while ((millis() - buttoncheck_timer) < 4000L) {
    QuadMenu.rotaryencoder.update();
    bstate = QuadMenu.rotaryencoder.getButtonState();
    if (bstate != CRotaryEncoder::Open) {
      start_calibration_mode();
    } else {
      if ((millis() - buttoncheck_timer) > 2000L) {
        // release the check-loop
        break;
      }
    }
  }
  QuadMidi::LED_check();
  QuadMenu.updateMenu();
} //end setup()

/**
 * @brief Endless lopp running the project.
 */
void loop()
{
    //read current midi-data
    if ( MIDI.read() ) {
      //handling is done in callback-functions
    } else {

      if (QuadMenu.rotaryencoder.update()) {
        QuadMenu.pos_up();
        QuadMenu.pos_down();
        QuadMenu.updateSelection();
      }
      bstate = QuadMenu.rotaryencoder.getButtonState();
      if (bstate != CRotaryEncoder::Open) 
      {
        switch (bstate) 
        {
          case CRotaryEncoder::HoldOn:
            QuadMenu.SetDefaultMenu();
            break;
          case CRotaryEncoder::Released:
            break;
          case CRotaryEncoder::Pushed:
            QuadMenu.updateMenu();
            break;
          case CRotaryEncoder::DoubleClicked:
            QuadMenu.SetPrevMenu();
            break;
        }
      }
      QuadMenu.CheckDisplayTimeout();
      QuadMidi::checkMidiCtrlValues();
      QuadSet::midi_rx_enable();
      QuadMenu.check_midi_ports();
    } //end if ( MIDI.read()...
} //end loop()

/**
 * @brief Start calibration-mode, startet at power on, released with reset.
 */
void start_calibration_mode(void) {
  QuadMenu.clearDisplay();
  QuadMenu.print_colline(STR_MENU_ADJUSTMENT,0,1,TEXTSIZE_12x16);
  QuadMenu.display();
  delay(1000);
  QuadMenu.rotaryencoder.ClearEncoder();
  QuadMenu.SetCalibrationMenu(); 
}
// -----------------------------------------------------------------------------
