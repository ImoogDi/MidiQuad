/**
 * @file    rotaryencoder.h
 * @author  ImoogDi
 * @brief   declaration-file for 'rotaryencoder.cpp'.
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

#ifndef _ROTARY_ENCODER_h
#define _ROTARY_ENCODER_h

//rotary encoder include
  // This following optional setting causes Encoder to use more optimized code
  // but give us linking-problems (only 1 instance alowed)
  //#define  ENCODER_OPTIMIZE_INTERRUPTS
#include <Encoder.h>

#define ENC_DEBOUNCE_DELAY     5  /**<  check encoder and button every x milliseconds */
#define ENC_DOUBLECLICKTIME  600  /**<  second click within 600ms */
#define ENC_HOLDTIME        1250  /**<  long time pressure value 1.25s */


/**
 * @brief  Class that handles rotary encoder turns and pushes.
 */
class CRotaryEncoder : public Encoder
{
  public:
    /**
     * @enum Button_t
     * @brief button return-values.
     */
    typedef enum {
      Open = 0,     /**<  status: open */
      HoldOn,       /**<  status: Hold (longer then HOLDTIME) */
      Released,     /**<  status: released */
      Pushed,       /**<  status: pushed */
      DoubleClicked /**<  status: double clicked */
    } Button_t;
  public:
    CRotaryEncoder(uint8_t port_ENC_A, uint8_t port_ENC_B, uint8_t port_ENC_CLICK = 99) ;
    void begin(void);
    bool update();
    Button_t getButtonState(void);

    /**
     * @brief Forces button-state to 'Open'.
     */
    void ClearEncoder(void) {
      _button = CRotaryEncoder::Open;
      _upstate=false;
      _downstate=false;
    }

    /**
     * @brief returns True, if encoder is incremented.
     * @return True if encoder is incremented. Flag is cleared after reading.
     */
    bool up(void)  { bool rtn_value=_upstate; _upstate=false; return rtn_value; }

    /**
     * @brief returns True, if encoder is decremented.
     * @return True if encoder is decremented. Flag is cleared after reading.
     */
    bool down(void){ bool rtn_value=_downstate; _downstate=false; return rtn_value; }

    /**
     * @brief Setup encoder increment-direction (default to 'CW').
     * @param [in ]   CW_turn flag to set encoder to Clockwise increment (default=true)
     */
    void setup_encoder_CW(bool CW_turn=true) {_upCW=(CW_turn) ? true : false;}

  private:
    uint8_t _port_ENC_PUSH;
    uint8_t _port_ENC_A;
    uint8_t _port_ENC_B;
    unsigned long _sampleTime{0L};
    int32_t _oldEncPosition{0};
    int32_t _newEncPosition{0};
    bool _button_pushed{false};
    bool _button_pushed_prev{false};
    bool _upstate{false};
    bool _downstate{false};
    //upstate on Counter Wise
    bool _upCW{true};
    int     _keyDownTicks;
    uint8_t _doubleClickTicks;
    volatile Button_t _button;

    void _setupADC(void);
    void _set_defaults(void) {
      _oldEncPosition=0;
      _newEncPosition=0;
      _upstate=false;
      _downstate=false;
    }
};

#endif

