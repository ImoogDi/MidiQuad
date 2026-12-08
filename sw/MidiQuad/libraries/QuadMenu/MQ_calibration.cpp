/**
 * @file    MQ_calibration.cpp
 * @author  ImoogDi
 * @brief   Calibration-handling for MidiQuad app.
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

#include <MQ_calibration.h>

namespace QuadUI {

/**
 * @brief reset function at address 0
 */
void(* resetFunc) (void) = 0;

/**
 * @brief constructor for CCal class.
 */
CCal::CCal(void) :
  _p_menu(NULL), _run_loop(true),
  _CV_Out(CALIB_CV1_OUT), _step(CALIB_STEP_START)
{
}

/**
 * @brief destructor for CCal class.
 */
CCal::~CCal(void) {
  for (uint8_t i_assign=0; i_assign<ASSIGN_OUT_AMOUNT; i_assign++) {
    if (_passign_CV_Outs[i_assign] != NULL) delete _passign_CV_Outs[i_assign];
  }
}

/**
 * @brief start of calibration-handling.
 * @param [in ]   pthis_menu  pointer to obj CMenu
 * @warning       has to be called at first !
 */
void CCal::begin(CMenu * pthis_menu) {
  if ((pthis_menu != NULL) && _step==CALIB_STEP_START) {
    _p_menu = pthis_menu;
    _CV_Out = CALIB_CV1_OUT;
    _step = CALIB_STEP_INIT;
    _initCV_Outs();
    load_calibration_data();
    _p_menu->rotaryencoder.ClearEncoder();
    _updateMenu();
    this->_loop();
  }
}

void  CCal::load_calibration_data(const Cfg::CArray_Nsize< Cfg::calibdata_t, Cfg::CV_OUT_AMOUNT > *pCalibData) {
  // load data from USERROW-EEPROM
  uint16_t readsize=0;
  uint8_t *pdata = (uint8_t *)&_dac_cal_value;
  uint8_t *pdatacopy = NULL;
  if (pCalibData != NULL) pdatacopy = (uint8_t *)pCalibData;
  for (uint16_t adr=0; adr < sizeof(_dac_cal_value); adr++) {
    readsize += _user_eeprom.read(adr, *pdata);
    if (pdatacopy != NULL) { *pdatacopy = *pdata; pdatacopy++; }
    pdata++;
  }
  uint16_t checksum = 999;
  uint16_t ref_checksum = 0;
  if (readsize == sizeof(_dac_cal_value)) {
    // make checksum and compare it to the registered one
    checksum = Cfg::make_checksum((uint8_t *)&_dac_cal_value, readsize);
    EEPROM.get(ADDR_CHECKSUM_CALIB_DATA, ref_checksum);
  }
  if (checksum == ref_checksum) {
    _calib_data_valid=true;
  } else {
    // checksum invalid, set default values
    pdata = (uint8_t *)&_dac_cal_value;
    pdatacopy = NULL;
    if (pCalibData != NULL) pdatacopy = (uint8_t *)pCalibData;
    for (uint16_t adr=0; adr < sizeof(_dac_cal_value); adr++) {
      *pdata++ = 0;
      if (pdatacopy != NULL) { *pdatacopy++ = 0; }
    }
    _calib_data_valid=false;
  }
}

/**
 * @brief creating objects for CV-Out DAC calibration.
 */
void CCal::_initCV_Outs(void) {
  for (uint8_t i_assign=0; i_assign<ASSIGN_OUT_AMOUNT; i_assign++) {
    if (gp_assign_objs[i_assign] != NULL) {
      delete gp_assign_objs[i_assign];
    }
    _passign_CV_Outs[i_assign] = new CDAC_access();
  }
}

/**
 * @brief running through menues until end of selection.
 */
void CCal::_loop(void) {
  CRotaryEncoder::Button_t bstate;
  _p_menu->rotaryencoder.ClearEncoder();

  while(_run_loop)
  {
    if (_p_menu->rotaryencoder.update()) {
        this->_updateSelection();
    }
    bstate = _p_menu->rotaryencoder.getButtonState();
    if (bstate != CRotaryEncoder::Open) {
      switch (bstate)
      {
        case CRotaryEncoder::HoldOn:
          _step = CALIB_STEP_ASK_SAVE_DATA;
          this->_updateSelection();
          break;
        case CRotaryEncoder::Released:
          // nothing to do
          break;
        case CRotaryEncoder::Pushed:
          this->_updateMenu();
          break;
        case CRotaryEncoder::DoubleClicked:
          this->_SetPrevMenu();
          break;
      }
    }
  }
}

/**
 * @brief update Menu, Called whenever button is pushed.
 */
void CCal::_updateMenu(void) {
  switch (_step) {
    case CALIB_STEP_START :
    case CALIB_STEP_INIT :
      _prev_step = CALIB_STEP_START;
      _step = CALIB_STEP_SELECT_CV_OUT;
    break;
    case CALIB_STEP_SELECT_CV_OUT :
      _prev_step = CALIB_STEP_INIT;
      _step = CALIB_STEP_SELECT_VOLTAGE;
    break;
    case CALIB_STEP_SELECT_VOLTAGE :
      _prev_step = CALIB_STEP_SELECT_CV_OUT;
      _step = CALIB_STEP_DATA;
    break;
    case CALIB_STEP_DATA :
      _prev_step = CALIB_STEP_SELECT_VOLTAGE;
      _step = CALIB_STEP_SELECT_CV_OUT;
    break;
    case CALIB_STEP_ASK_SAVE_DATA :
      _prev_step = CALIB_STEP_DATA;
      _step = CALIB_STEP_SAVE_DATA;
    break;
    case CALIB_STEP_SAVE_DATA :
      _prev_step = CALIB_STEP_ASK_SAVE_DATA;
      _step = CALIB_STEP_END;
    break;
    case CALIB_STEP_END :
      _prev_step = CALIB_STEP_SAVE_DATA;
      _step = CALIB_STEP_END;
      // call resetfunction
      resetFunc();
    break;
    default :
      _step = CALIB_STEP_END;
    break;
  } //end switch(_step)
  _updateSelection(); // Refresh screen
} //end updateMenu()

/**
 * @brief update selection, Called whenever encoder is turned or on startup.
 */
void CCal::_updateSelection() {
  if ( (_CV_Out>=CALIB_CV1_OUT) && (_CV_Out<=CALIB_CV8_OUT) ) {
    switch (_step) {
      case CALIB_STEP_START :
      case CALIB_STEP_INIT :
        //no break
      case CALIB_STEP_SELECT_CV_OUT :
      {
        if (_p_menu->rotaryencoder.up())   {
          (_CV_Out < CALIB_CV8_OUT) ? _CV_Out++ : _CV_Out = CALIB_CV8_OUT;
          _calibration_select = CALIB_SEL_CVx_0;
        }
        if (_p_menu->rotaryencoder.down()) {
          (_CV_Out > CALIB_CV1_OUT) ? _CV_Out-- : _CV_Out = CALIB_CV1_OUT;
          _calibration_select = CALIB_SEL_CVx_0;
        }
        _displayData();
      } //end CALIB_STEP_SELECT_CV_OUT
      break;
      case CALIB_STEP_SELECT_VOLTAGE :
      {
        if (_p_menu->rotaryencoder.up())   {
          (_calibration_select < CALIB_SEL_CVx_4) ? _calibration_select++ : _calibration_select = CALIB_SEL_CVx_4;
        }
        if (_p_menu->rotaryencoder.down()) {
          (_calibration_select > CALIB_SEL_CVx_0) ? _calibration_select-- : _calibration_select = CALIB_SEL_CVx_0;
        }
        switch (_calibration_select) {
          case CALIB_SEL_CVx_0 :
            _current_cal_value = _dac_cal_value[cv_out2index(_CV_Out)].CV_0V;
            _dac_value = 0;
          break;
          case CALIB_SEL_CVx_1 :
            _current_cal_value = _dac_cal_value[cv_out2index(_CV_Out)].CV_2V;
            _dac_value = 2 * QuadMidi::MIDI_C0_value * QuadMidi::CV_range_factor;
          break;
          case CALIB_SEL_CVx_2 :
            _current_cal_value = _dac_cal_value[cv_out2index(_CV_Out)].CV_4V;
            _dac_value = 4 * QuadMidi::MIDI_C0_value * QuadMidi::CV_range_factor;
          break;
          case CALIB_SEL_CVx_3 :
            _current_cal_value = _dac_cal_value[cv_out2index(_CV_Out)].CV_6V;
            _dac_value = 6 * QuadMidi::MIDI_C0_value * QuadMidi::CV_range_factor;
          break;
          case CALIB_SEL_CVx_4 :
            _current_cal_value = _dac_cal_value[cv_out2index(_CV_Out)].CV_8V;
            _dac_value = 8 * QuadMidi::MIDI_C0_value * QuadMidi::CV_range_factor;
          break;
          default :
          break;
        } //end switch (_calibration_select)
        _displayData();
      } //end CALIB_STEP_SELECT_VOLTAGE
      break;
      case CALIB_STEP_DATA :
      {
        if (_p_menu->rotaryencoder.up())   { _current_cal_value++; }
        if (_p_menu->rotaryencoder.down()) { _current_cal_value--; }
        _set_dac_value = _dac_value + _current_cal_value;
        _set_dac_value = (_set_dac_value > 0) ? _set_dac_value : 0;
        if (cv_out2index(_CV_Out) < 4)
          // CV1 ... CV4 Ouputs (range: 0...3 in pitchDACs)
          QuadMidi::pitchDACs[cv_out2index(_CV_Out)].setValue(_set_dac_value);
        else {
          // CV5 ... CV8 Ouputs (range: 0...3 in velocityDACs)
          uint8_t _dac_index = cv_out2index(_CV_Out) - 4;
          _passign_CV_Outs[_dac_index]->setupDAC((eassign_CV_out_t)_dac_index, _set_dac_value);
        }
        switch (_calibration_select) {
          case CALIB_SEL_CVx_0 :
            _dac_cal_value[cv_out2index(_CV_Out)].CV_0V = _current_cal_value;
          break;
          case CALIB_SEL_CVx_1 :
            _dac_cal_value[cv_out2index(_CV_Out)].CV_2V = _current_cal_value;
          break;
          case CALIB_SEL_CVx_2 :
            _dac_cal_value[cv_out2index(_CV_Out)].CV_4V = _current_cal_value;
          break;
          case CALIB_SEL_CVx_3 :
            _dac_cal_value[cv_out2index(_CV_Out)].CV_6V = _current_cal_value;
          break;
          case CALIB_SEL_CVx_4 :
            _dac_cal_value[cv_out2index(_CV_Out)].CV_8V = _current_cal_value;
          break;
        } //end switch (_calibration_select)
        _displayData();
      } //end CALIB_STEP_DATA
      break;
      case CALIB_STEP_ASK_SAVE_DATA :
        if (_p_menu->rotaryencoder.up())   { _save_data = true; }
        if (_p_menu->rotaryencoder.down()) { _save_data = false; }
        _saveMenu(_save_data);
      break;
      case CALIB_STEP_SAVE_DATA :
      {
        if (_save_data) {
          _save_calibration_data();
        }
        _updateMenu();
      } //end CALIB_STEP_SAVE_DATA
      break;
      case CALIB_STEP_END :
        _p_menu->clearDisplay();
        if (_save_data && calibration_data_valid()==false) {
          _p_menu->print_colline("Save failed",5,3);
        } else {
          _p_menu->print_colline("Done",8,3);
        }
        _p_menu->print_colline("Press Button",5,5);
        _p_menu->print_colline("for Restart",5,6);
        _p_menu->display();
      break;
    default :
    break;
    } //end switch (_step)
  } //end if (inrange)
} //end updateSelection()

/**
 * @brief save calibrationdata to eeprom and generate checksum.
 */
void  CCal::_save_calibration_data(void) {
  uint16_t writesize=0;
  uint8_t *pdata = (uint8_t *)&_dac_cal_value;
  for (uint16_t adr=0; adr < sizeof(_dac_cal_value); adr++) {
    writesize += _user_eeprom.write(adr, (uint8_t)*pdata);
    pdata++;
  }
  if (writesize == sizeof(_dac_cal_value)) {
    uint16_t ref_checksum = 0;
    // make checksum and write it to the EEPROM
    ref_checksum = Cfg::make_checksum((uint8_t *)&_dac_cal_value, writesize);
    EEPROM.put(ADDR_CHECKSUM_CALIB_DATA, ref_checksum);
    _calib_data_valid=true;
  } else {
    _calib_data_valid=false;
  }
}

/**
 * @brief save data display.
 * @param [in ]   save_data  true if data should be stored to eeprom, else false
 */
void CCal::_saveMenu(bool save_data) {
  _p_menu->clearDisplay();
  _p_menu->setTextSize(0);
  _p_menu->setCursor(10, 16);
  _p_menu->print("Save config-data?");
  _p_menu->setCursor(SAVE_POS_X, SAVE_POX_Y);
  if (save_data)  {
      _p_menu->setTextColor(SH110X_WHITE);
      _p_menu->print(SAVE_NO);
      _p_menu->print(STR_SLASH);
      _p_menu->setTextColor(SH110X_BLACK, SH110X_WHITE);
      _p_menu->print(SAVE_YES);
      _p_menu->setTextColor(SH110X_WHITE);
  } else {
      _p_menu->setTextColor(SH110X_BLACK, SH110X_WHITE);
      _p_menu->print(SAVE_NO);
      _p_menu->setTextColor(SH110X_WHITE);
      _p_menu->print(STR_SLASH);
      _p_menu->print(SAVE_YES);
  }
  _p_menu->display();
}

/**
 * @brief displays calibration-steps for CV1...CV8.
 */
void CCal::_displayData(void) {
  _p_menu->clearDisplay();
  switch (_step) {
    case CALIB_STEP_ASK_SAVE_DATA :
      //nothing to do
    break;
    case CALIB_STEP_DATA :
    {
      _p_menu->print_colline("DAC-Value :",0,4);
      if (_step == CALIB_STEP_DATA) {
        _p_menu->setTextColor(SH110X_BLACK, SH110X_WHITE);
      }
      _p_menu->printf("%u", _set_dac_value);
      _p_menu->setTextColor(SH110X_WHITE);
      _p_menu->print_colline("cal-faktor:",0,5); _p_menu->printf("%02d",_current_cal_value);
    }
    // no break
    case CALIB_STEP_SELECT_VOLTAGE :
    {
      _p_menu->print_colline((_calibration_select+1),0,3); _p_menu->print_colline(".Step",1,3);
      _p_menu->print_colline(":",10,3);
      if (_step == CALIB_STEP_SELECT_VOLTAGE) {
        _p_menu->setTextColor(SH110X_BLACK, SH110X_WHITE);
      }
      switch (_calibration_select) {
        case CALIB_SEL_CVx_0 :
          _p_menu->print_colline("Offset",11,3);
        break;
        case CALIB_SEL_CVx_1 :
          _p_menu->print_colline("2 Volt",11,3);
        break;
        case CALIB_SEL_CVx_2 :
          _p_menu->print_colline("4 Volt",11,3);
        break;
        case CALIB_SEL_CVx_3 :
          _p_menu->print_colline("6 Volt",11,3);
        break;
        case CALIB_SEL_CVx_4 :
          _p_menu->print_colline("8 Volt",11,3);
        break;
      } //end switch (_calibration_select)
    }
    // no break
    case CALIB_STEP_SELECT_CV_OUT :
    {
      _p_menu->setTextColor(SH110X_WHITE);
      _p_menu->print_colline("CV-Out:",0,0,TEXTSIZE_12x16);
      if (_step == CALIB_STEP_SELECT_CV_OUT) {
        _p_menu->setTextColor(SH110X_BLACK, SH110X_WHITE);
      }
      _p_menu->print(_CV_Out);
      _p_menu->setTextColor(SH110X_WHITE);
      _p_menu->print_colline(STR_MENU_HOLD_SELECT,0,6);
    }
    break;
  }
  _p_menu->setTextColor(SH110X_WHITE);
  _p_menu->display();
}

} //end namespace QuadUI

