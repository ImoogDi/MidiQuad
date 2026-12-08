/**
 * @file    rotaryencoder.cpp
 * @author  ImoogDi
 * @brief   returns current state of encoder-data and encoder-switch.
 *           update() has to be called cyclic.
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

#include "rotaryencoder.h"

/**
 * @brief constructor for CRotaryEncoder class.
 * @param [in ]   port_ENC_A     port for encoder-pin A
 * @param [in ]   port_ENC_B     port for encoder-pin B
 * @param [in ]   port_ENC_PUSH  port for push-sw
 */
CRotaryEncoder::CRotaryEncoder(uint8_t port_ENC_A, uint8_t port_ENC_B, uint8_t port_ENC_PUSH)
  : Encoder(port_ENC_A, port_ENC_B)
{
  _port_ENC_A = port_ENC_A;
  _port_ENC_B = port_ENC_B;
  _port_ENC_PUSH = port_ENC_PUSH;
  _keyDownTicks = 0;
  _button_pushed = false;
  _button_pushed_prev = false;

  _button=CRotaryEncoder::Open;
  _doubleClickTicks=0;
  setup_encoder_CW();
}

/**
 * @brief has to be called before using the CRotaryEncoder-obj.
 */
void CRotaryEncoder::begin(void)
{
  //  check if port-numbers are for analog inputs,
#if defined(AVR_NANO_EVERY)||defined(ARDUINO_NANO_EVERY)||defined(ARDUINO_AVR_NANO_EVERY)||defined(__AVR_ATmega4809__)
  // on Nano-Every port A6 and A7 can be used as portpins too.
  // setup digital port-pin 'A'
  pinMode(_port_ENC_A, INPUT_PULLUP);
  // setup digital port-pin 'B'
  pinMode(_port_ENC_B, INPUT_PULLUP);
#else
  // then setup the adc instead of digital port-inputs
  // The arduino Nano has that ports A6/A7 available only as analog inputs
  if ((_port_ENC_A==A6)||(_port_ENC_A==A7)||(_port_ENC_B==A6)||(_port_ENC_B==A7))
  {
    // setup ADC - channel
    _setupADC();
  } else {
    // setup digital port-pin 'A'
    pinMode(_port_ENC_A, INPUT);
    // setup digital port-pin 'B'
    pinMode(_port_ENC_B, INPUT);
  }
#endif
  // set up Click-port only if it is required
  if (_port_ENC_PUSH != 99) {
    pinMode(_port_ENC_PUSH, INPUT_PULLUP);
  }
  _sampleTime = millis();
  _set_defaults();
}

/**
 * @brief update of encoder-position. Has to be called cyclic in main-loop.
 * @return True if new values are available, else false
 */
bool CRotaryEncoder::update(void)
{
  bool rtn_value = false;
  // elapsed time > debounceDelay ? -> action
  if(millis() >= (_sampleTime + (unsigned long)ENC_DEBOUNCE_DELAY))
  {
    // Updates sample Time
    _sampleTime = millis();
    // read current encoder-value and check it for up/down to previous
    _newEncPosition = this->read();
    if ( (_newEncPosition-3) > _oldEncPosition) {
      _oldEncPosition = _newEncPosition;
      rtn_value = true;
      if (_upCW) {
        _upstate=false; _downstate=true;
      } else {
        _upstate=true; _downstate=false;
      }
    }
    if ( (_newEncPosition+3) < _oldEncPosition ) {
      _oldEncPosition = _newEncPosition;
      rtn_value = true;
      if (_upCW) {
        _upstate=true; _downstate=false;
      } else {
        _upstate=false; _downstate=true;
      }

    }
    // encoder push-switch status handling
    if (_port_ENC_PUSH != 99) {
      // read port, if Low then button:=pushed
      _button_pushed = !(bool)digitalRead(_port_ENC_PUSH);
      if (_button_pushed == _button_pushed_prev) {
        if ( _button_pushed ) {
          _keyDownTicks++;
          if (_keyDownTicks > (ENC_HOLDTIME / ENC_DEBOUNCE_DELAY)) {
            _button = HoldOn;
          }
        } else {
          if (_keyDownTicks) {
            if (_button == HoldOn) {
              _button = Released;
              _doubleClickTicks = 0;
            } else {
              if (_doubleClickTicks > 1) {
                if (_doubleClickTicks < (ENC_DOUBLECLICKTIME / ENC_DEBOUNCE_DELAY)) {
                  _button = DoubleClicked;
                  _doubleClickTicks = 0;
                }
              } else {
                _doubleClickTicks = (ENC_DOUBLECLICKTIME / ENC_DEBOUNCE_DELAY);
              }
            }
          }
          _keyDownTicks = 0;
        } //end if not button_pushed
      } //end if (_button_pushed == _prev

      if (_doubleClickTicks > 0) {
        _doubleClickTicks--;
        if (--_doubleClickTicks == 0) {
          _button = Pushed;
        }
      }
      _button_pushed_prev = _button_pushed;
    }  // end button-check required
  } //end if(millis()...
  if (rtn_value == false) {
    _upstate=false;
    _downstate=false;
  }
  return rtn_value;
}

/**
 * @brief setup dac-inputs for encoder pin-status reading.
 */
void CRotaryEncoder::_setupADC(void)
{
#if defined(AVR_NANO_EVERY)||defined(ARDUINO_NANO_EVERY)||defined(ARDUINO_AVR_NANO_EVERY)||defined(__AVR_ATmega4809__)
  // not used in this context
#else
  // Activate ADC with Prescaler 256 --> 16Mhz/256 = 62500Hz
  ADCSRA = _BV(ADEN) | _BV(ADPS2) | _BV(ADPS1) | _BV(ADPS0);
  //AREF, AVCC with external capacitor at AREF pin
  ADMUX =  _BV(REFS0);
  // free running mode
  ADCSRB = 0;
  // start conversion first time
  ADCSRA |= _BV(ADSC);
#endif
}

/**
 * @brief returns current button-state (Open, HoldOn, Released, Pushed, DoubleClicked)
 * @return current button-state.
 */
CRotaryEncoder::Button_t CRotaryEncoder::getButtonState(void)
{
  CRotaryEncoder::Button_t ret = _button;
  if (_button != CRotaryEncoder::HoldOn) {
    _button = CRotaryEncoder::Open; // reset
  }
  return ret;
}
