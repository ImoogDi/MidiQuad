/**
 * @file    QuadMenu.cpp
 * @author  ImoogDi
 * @brief   Display-handling for MidiQuad app.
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

#include <QuadMenu.h>
#include <QuadMidi.h>

using namespace QuadSet;

namespace QuadUI {

/**
 * @brief constructor for CMenu class.
 * @param [in ]   w         display-width (128)
 * @param [in ]   h         display-height( 64)
 * @param [in ]   twi       pointer to TwoWire object
 * @param [in ]   rst_pin   reset Pin-number
 */
CMenu::CMenu(uint16_t w, uint16_t h, TwoWire *twi, int16_t rst_pin) :
  Adafruit_SH1106G(w, h, twi, rst_pin),
  rotaryencoder(ENCODE_A, ENCODE_B, QuadSet::D12_CLICK),
  _eeprom_int_ext(Cfg::I2C_EEPROM_ADDRESS)
{
  //set columns, lines for charsize: 6x8
  _maxcolumns = w/6;
  _maxlines   = h/8;

  _showDisplayDetailTimer = millis();

  for (byte i=0; i<strlen(_strbuffer); i++) {
    _strbuffer[i]=0;
  }
  _waitfor_Timerexpire = true;
}

/**
 * @brief destructor for CMenu class
 */
CMenu::~CMenu(void) {
  for (uint8_t i_cv=0; i_cv<ASSIGN_OUT_AMOUNT; i_cv++) {
    if (gp_assign_objs[i_cv] != NULL) {
      delete gp_assign_objs[i_cv];
      gp_assign_objs[i_cv] = NULL;
    }
  }
}

/**
 * @brief has to be called before using the CMenu-obj.
 */
void CMenu::begin(void)
{
  Wire.begin();
  delay(250); // wait for the OLED to power up
  if (this->Adafruit_SH1106G::begin(I2C_ADDRESS1, true)) {
    // OK
  } else {
    // failure, try next address
    this->Adafruit_SH1106G::begin(I2C_ADDRESS2, true);
  }
  this->clearDisplay();
  this->rotaryencoder.begin();
  pos_reset();
  _eeprom_int_ext.begin();
  // wait a bit before setting 'write enable'
  delay(100);
  _Calc_max_patch_counts();
  _assign.begin(this);
  _gateassign.begin(this);
}

/**
 * @brief Initial display with revision at startup.
 */
void CMenu::InitDisplay(void)
{
  this->clearDisplay();
  this->setTextColor(SH110X_WHITE);
  print_colline(STR_MENU_MIDIQUAD,1,0,TEXTSIZE_12x16);
  print_colline(STR_MENU_INIT,6,4);
  this->display();
}

/**
 * @brief Display of updated menu. To be called whenever button is pushed.
 */
void CMenu::updateMenu(void) {

  if (_waitfor_Timerexpire) { // Menue is active, choose selection
    switch (_menu)
    {
      case STARTUP:
        _prev_menu = MENU_DEFAULT;
        _menu = INITDEFAULTS;
        _eeprom_int_ext.write_Byte(ADDR_PATCH_SIZE, sizeof(part_t));
        break;
      case INITDEFAULTS:
        _prev_menu = INITDEFAULTS;
        _menu = MENU_DEFAULT;
        break;
      case MENU_DEFAULT:
        _prev_menu = MENU_DEFAULT;
        _menu = SETTINGS;
        break;
      case SETTINGS:
        //stop adjustment if currently running
        if (_adjustment_running) {
          _adjustment_running=false;
          if (_pCalibration != NULL) {
            delete _pCalibration;
            _pCalibration = NULL;
          }
          //restoring configuration from EEPROM
          gdata_update_Semaphore=true;
          _GetLastActivePatchData(Current_Part_cfg);
          gdata_update_Semaphore=false;
        }
        switch (_mod(_encoderPos, SET_LAST_VALUE))
        {
          case SET_MIDI_CONFIG:
            // set MIDI-channel 1...4 & porttype
            _prev_menu = MENU_DEFAULT;
            _menu = MIDI_SET_CONFIG;
            break;
          case SET_RUNNING_MODE:
            // set current running Mode
            _prev_menu = MENU_DEFAULT;
            _menu = MODE_SET;
            break;
        #ifdef CALIBRATION_TEST_ENABLE
          case SET_ADJUSTMENT:
            // set Adjustment-mode for CV1...CV8
            _prev_menu = MENU_DEFAULT;
            _menu = ADJUSTMENT;
            break;
        #endif
          case SET_CLOCK_DIV:
            // set Clock Divider value
            _prev_menu = MENU_DEFAULT;
            _menu = CLOCK_DIVIDER_SET;
            break;
          case SET_LOAD_SAVE_DELETE:
            // Load/Save/Delete settings
            _prev_menu = MENU_DEFAULT;
            _menu = LOAD_SAVE_SELECT;
            break;
          case SET_RESET_MIDI:
            // reset midi
            _prev_menu = MENU_DEFAULT;
            _menu = PANIC;
            break;
          case SET_GLIDE:
            // set portamento
            _prev_menu = MENU_DEFAULT;
            _menu = GLIDE;
            break;
          case SET_PATCH_DATA:
            // show patch data
            _prev_menu = MENU_DEFAULT;
            _menu = SHOW_CFG_DATA;
            break;
          case SET_ASSIGNMENT:
            // assign data
            _prev_menu = MENU_DEFAULT;
            _menu = ASSIGN_SET;
            break;
          case SET_GATE_ASSIGNMENT:
            // assign data
            _prev_menu = MENU_DEFAULT;
            _menu = GATE_ASSIGN_SET;
            break;

          default:
            _prev_menu = MENU_DEFAULT;
          break;
        }
        break;

      //////////////////////////////////////
      // set MIDI-configuration, MIDI-channel 1...4 & porttype
      //////////////////////////////////////
      case MIDI_SET_CONFIG:
        _menu = MIDI_SET_CONFIG_VALUE;
        break;
      case MIDI_SET_CONFIG_VALUE:
        _menu = SETTINGS;
        break;
      //////////////////////////////////////
      // set current running Mode
      //////////////////////////////////////
      case MODE_SET:
        _menu = SETTINGS;
        break;
      #ifdef CALIBRATION_TEST_ENABLE
        //////////////////////////////////////
        // set Adjustment-mode for CV1...CV8
        //////////////////////////////////////
        case ADJUSTMENT:
          _prev_menu = MENU_DEFAULT;
          _menu = MENU_DEFAULT;
          break;
      #endif
      //////////////////////////////////////
      // set Clock Divider value
      //////////////////////////////////////
      case CLOCK_DIVIDER:
        _prev_menu = MENU_DEFAULT;
        _menu = CLOCK_DIVIDER_SET;
        break;
      case CLOCK_DIVIDER_SET:
        _prev_menu = MENU_DEFAULT;
        _menu = MENU_DEFAULT;
        break;
      //////////////////////////////////////
      // Load/Save/Delete settings
      //////////////////////////////////////
      case LOAD_SAVE_SELECT:
        _prev_menu = MENU_DEFAULT;
        _menu = SELECT_PATCH_NR;
        break;
      case SELECT_PATCH_NR:
        switch(_menuctrl.select) {
          case 0:
            _prev_menu = MENU_DEFAULT;
            _menu = LOAD_SET;
          break;
          case 1:
            // select patch-name input at first
            _menu = SELECT_CHAR_INDEX;
          break;
          case 2:
            // delete the selected patch
            _menu = DELETE_SET;
          break;
          default:
            _prev_menu = MENU_DEFAULT;
            _menu = LOAD_SET;
          break;
        } //end switch(
        break;
      case SELECT_CHAR_INDEX:
        _prev_menu = SAVE_SET;
        _menu = SELECT_CHAR;
        break;
      case SELECT_CHAR:
        _prev_menu = SAVE_SET;
        _menu = SELECT_CHAR_INDEX;
        break;
      case SAVE_SET:
        _prev_menu = MENU_DEFAULT;
        _menu = MENU_DEFAULT;
        break;
      case LOAD_SET:
        _prev_menu = MENU_DEFAULT;
        _menu = MENU_DEFAULT;
        break;
      case DELETE_SET:
        _prev_menu = MENU_DEFAULT;
        _menu = MENU_DEFAULT;
        break;
      //////////////////////////////////////
      // reset midi
      //////////////////////////////////////
      case PANIC:
        _prev_menu = MENU_DEFAULT;
        _menu = MENU_DEFAULT;
        break;
      //////////////////////////////////////
      // set Pitch-Bend CH
      //////////////////////////////////////
      case PITCH_BEND_SET_CH:
        _menu = MENU_DEFAULT;
        break;
      //////////////////////////////////////
      // set CC
      //////////////////////////////////////
      case CC_SET_CH:
        _menu = MENU_DEFAULT;
        break;
      //////////////////////////////////////
      // set Portamento
      //////////////////////////////////////
      case GLIDE:
        _menu = MENU_DEFAULT;
        break;
      //////////////////////////////////////
      // show Patch data
      //////////////////////////////////////
      case SHOW_CFG_DATA:
        _menu = MENU_DEFAULT;
        break;
      //////////////////////////////////////
      // show Assign data
      //////////////////////////////////////
      case SHOW_CFG_ASSIGN:
        _menu = MENU_DEFAULT;
        break;
    }
  }
  else { // Highlight wasn't visible, reinitialize highlight timer
    _showDefaultDisplayTimer = millis();
    _waitfor_Timerexpire = true;
    _menu = MENU_DEFAULT;
    _prev_menu = MENU_DEFAULT;
  }
  // Reset encoder position
  pos_reset();
  updateSelection(); // Refresh screen
}

/**
 * @brief Update selection on menu-content. Called whenever encoder is turned or on startup.
 */
void CMenu::updateSelection() {
  part_t local_Part_cfg={0};
  uint8_t Midicfg;

  this->clearDisplay();
  this->setTextSize(2);

  if ((_encoderPosPrev != _encoderPos) && (_menu <= MENU_DEFAULT)) {
    _menu = SETTINGS;
  }

  switch (_menu)
  {
    case STARTUP:
    case INITDEFAULTS:
    {
      //// write patch-size to EEPROM
      _eeprom_int_ext.write_Byte(ADDR_PATCH_SIZE, sizeof(part_t));
      //// get values from EEPROM if available, else set defaults
      byte patchindex;
      bool rtn = _GetLastActivePatchIndex(patchindex);
      if (rtn && _GetLastActivePatchData(Current_Part_cfg)) {
        _menuctrl.cfg_index = patchindex;
      } else {
        //no patch-data available, init default values
        _init_cfg(Current_Part_cfg);
      }
      //// get calibration-data from USERROW-EEPROM
      _get_calibration_data();
      //// use current configuration and set global assignment CV-Out objects (CV5...CV8)
      _set_assignment_CV_Outs(Current_Part_cfg);
      //// use current configuration and set global Gate-Out objects (Gate5...Gate8)
      _set_assign_Gate_Outs(Current_Part_cfg);

      _prev_menu = MENU_DEFAULT;
      _menu = MENU_DEFAULT;
    }
      // No break statement, continue through next case
    case MENU_DEFAULT:
      _defaultDisplay();
      //stop adjustment if currently running
      if (_adjustment_running) {
        _adjustment_running=false;
        if (_pCalibration != NULL) {
          delete _pCalibration;
          _pCalibration = NULL;
        }
        //restoring configuration from EEPROM
        gdata_update_Semaphore=true;
        _GetLastActivePatchData(Current_Part_cfg);
        gdata_update_Semaphore=false;
      }
    break;
    case PITCH_BEND_SET_CH:
      _pitchBendChan = _mod(_encoderPos, 3);
      // No break statement, continue through next case
    case CC_SET_CH:
      if (_menu == CC_SET_CH) _ccChan = _mod(_encoderPos, 3);
      // No break statement, continue through next case
    case SETTINGS:
      this->clearDisplay();
      this->println_colline(STR_MENU_SETTINGS,0,0,TEXTSIZE_12x16);

      switch (_mod(_encoderPos, SET_LAST_VALUE))
      {
        case SET_MIDI_CONFIG:
          print_colline(STR_MENU_MIDICONFIG,0,2,TEXTSIZE_12x16);
          break;
        case SET_RUNNING_MODE:
          print_colline(STR_MENU_RUN_MODE,0,2,TEXTSIZE_12x16);
          break;
      #ifdef CALIBRATION_TEST_ENABLE
        case SET_ADJUSTMENT:
          print_colline(STR_MENU_ADJUSTMENT,0,2,TEXTSIZE_12x16);
          break;
      #endif
        case SET_CLOCK_DIV:
          print_colline(STR_MENU_CLOCKTIME,0,2,TEXTSIZE_12x16);
          break;
        case SET_LOAD_SAVE_DELETE:
          print_colline(STR_MENU_LOAD_SAVE,0,2,TEXTSIZE_12x16);
          break;
        case SET_RESET_MIDI:
          print_colline(STR_MENU_PANIC,0,2,TEXTSIZE_12x16);
          break;
        case SET_GLIDE:
          print_colline(STR_MENU_GLIDE,0,2,TEXTSIZE_12x16);
          break;
        case SET_PATCH_DATA:
          print_colline(STR_MENU_SHOW_PATCH,0,2,TEXTSIZE_12x16);
          break;
        case SET_ASSIGNMENT:
          print_colline(STR_MENU_SHOW_ASSIGN,0,2,TEXTSIZE_12x16);
          break;
        case SET_GATE_ASSIGNMENT:
          print_colline(STR_MENU_SHOW_GATE_ASSIGN,0,2,TEXTSIZE_12x16);
          break;
        default:
          print_colline("SET:???:",0,2,TEXTSIZE_12x16);this->print(_encoderPos);
          _encoderPos = 0;
        break;
      }
      break;
    //////////////////////////////////////
    // set MIDI-coniguration, channel line 1...4 and porttype:A/B
    //////////////////////////////////////
    case MIDI_SET_CONFIG:
      _menuctrl.select = _mod(_encoderPos,5);
      uint8_t y_offset;
      // No break statement, continue through next case
    case MIDI_SET_CONFIG_VALUE:
    {
      this->clearDisplay();
      this->setTextColor(SH110X_WHITE);
      this->_show_Midicfg();
      if (_menu == MIDI_SET_CONFIG) {
        y_offset = _menuctrl.select*8 + 23;
        this->drawLine((int16_t)78, (int16_t)y_offset, (int16_t)90, (int16_t)y_offset, SH110X_WHITE);
        display();
      }
      if (_menuctrl.select < 4) {
        // selection for midi-channels
        if (_menu == MIDI_SET_CONFIG_VALUE) {
          //get current value from config and set encoderpos
          if (_encoderPos == _encoderPosPrev) {
            _encoderPos = _mod(Current_Part_cfg.midichan[_menuctrl.select],17);
          }
          _menuctrl.value = _mod(_encoderPos,17);
          if (_menuctrl.value == 0) _menuctrl.value=1;
          gdata_update_Semaphore=true;
          Current_Part_cfg.midichan[_menuctrl.select] = _menuctrl.value;
           // '_menuctrl.select'-range: 0...3, add 1 for cv1...4 range
          _set_MidiChannels((_menuctrl.select+1), _menuctrl.value);
          gdata_update_Semaphore=false;
          this->clearDisplay();
          this->setTextColor(SH110X_WHITE);
          this->_show_Midicfg();
          this->setTextColor(SH110X_BLACK, SH110X_WHITE);
          if (Current_Part_cfg.midichan[_menuctrl.select] < 10)
            print_colline(Current_Part_cfg.midichan[_menuctrl.select],14, _menuctrl.select+2);
          else
            print_colline(Current_Part_cfg.midichan[_menuctrl.select],13,_menuctrl.select+2);
          this->setTextColor(SH110X_WHITE);
        }
      } else {
        // selection for midi porttype
          // get current value from config and set encoderpos
        if (_encoderPos == _encoderPosPrev) {
          _encoderPos = ((Midicfg & CFG_BIT_MIDI_TYPE_B) == CFG_BIT_MIDI_TYPE_B);
        }
        _menuctrl.value = _mod(_encoderPos,2);
        //set bit-mask to cfg-data
        Midicfg &= CFG_BIT_MASK;
        if (_menuctrl.value) {
          Midicfg |= CFG_BIT_MIDI_TYPE_B;
        } else {
          Midicfg &= ~(CFG_BIT_MIDI_TYPE_B);
        }
        this->setTextColor(SH110X_WHITE);
        print_colline(STR_MENU_MIDI_TYPE,0,6);
        if (_menu == MIDI_SET_CONFIG_VALUE) {
          this->setTextColor(SH110X_BLACK, SH110X_WHITE);
        }
        print_colline(_MidiCfg2Str(Midicfg, CFG_BIT_MIDI_TYPE_B),14,6);
        gdata_update_Semaphore=true;
        //write data to EEPROM
        _eeprom_int_ext.write_Byte(ADDR_MIDI_CONFIG, Midicfg);
        QuadSet::set_midi_cfg(Midicfg);
        gdata_update_Semaphore=false;
      }
      this->setTextColor(SH110X_WHITE);
    } //end case MIDI_SET_CONFIG_VALUE
    break;
    //////////////////////////////////////
    // set current running Mode
    //////////////////////////////////////
    case MODE_SET:
      print_colline(STR_MENU_RUN_MODE,0,0,TEXTSIZE_12x16);
      //preset old value
      if (_encoderPos == _encoderPosPrev) {
        _encoderPos = Current_Part_cfg.run_mode;
      }
      //set new value
      gdata_update_Semaphore=true;
      Current_Part_cfg.run_mode = (eRunMode_t)_mod(_encoderPos, _MODE_MOD_MAX);
      _set_MidiChannels();
      gdata_update_Semaphore=false;
      this->setTextColor(SH110X_BLACK, SH110X_WHITE);
      print_colline(_Mode2Str(Current_Part_cfg.run_mode),0,2,TEXTSIZE_12x16);
      this->setTextColor(SH110X_WHITE);
      break;
      //////////////////////////////////////
      // set Adjustment-mode for CV1...CV8
      //////////////////////////////////////
      case ADJUSTMENT:
        if (_adjustment_running == false) {
          _adjustment_running=true;
          if (_pCalibration == NULL) {
              _pCalibration = new CCal();
          }
          // check if pointer is still 'NULL', then disable calibration
          if (_pCalibration == NULL) {
            _adjustment_running=false;
          } else {
            _pCalibration->begin(this);
          }
        }
        break;
    //////////////////////////////////////
    // set Assignment-data for CV5...CV8
    //////////////////////////////////////
    case ASSIGN_SET:
      _assign.loop();
      // take over assignment to global objects
      for (uint8_t assign_index=0; assign_index < Cfg::ASSIGN_OUT_AMOUNT; assign_index++) {
        Cfg::gp_assign_objs[assign_index]->assign_hex2Digit();
      }
      break;
    //////////////////////////////////////
    // set Gate-Assignment-data for Gate5...Gate8
    //////////////////////////////////////
    case GATE_ASSIGN_SET:
      _gateassign.loop();
      // take over assignment to global objects
      Cfg::g_assign_gates.assign_hex2Bits();
      break;
    //////////////////////////////////////
    // set Clock Divider value
    //////////////////////////////////////
    case CLOCK_DIVIDER:
      // No break statement, continue through next case
    case CLOCK_DIVIDER_SET:
      print_colline(STR_MENU_CLOCKTIME,0,0,TEXTSIZE_12x16);
      if (_menu == CLOCK_DIVIDER_SET) {
        //preset old value
        if (_encoderPos == _encoderPosPrev) {
          _encoderPos = _Clock2EncoderMapping(Current_Part_cfg.clock_div);
        }
        //set new value
        gdata_update_Semaphore=true;
        this->setTextColor(SH110X_BLACK, SH110X_WHITE);
        Current_Part_cfg.clock_div = _Encoder2ClockMapping(_mod(_encoderPos, 8));
        gdata_update_Semaphore=false;
        print_colline(_Clockdiv2Str(Current_Part_cfg.clock_div),0,2,TEXTSIZE_12x16);
        this->setTextColor(SH110X_WHITE);
      }
      break;
    //////////////////////////////////////
    // Load/Save settings
    //////////////////////////////////////
    case LOAD_SAVE_SELECT:
      _menuctrl.select = _mod(_encoderPos,3);
      print_colline(STR_MENU_SELECT,0,0,TEXTSIZE_12x16);
      print_colline(STR_MENU_LOAD,0,3);
      print_colline(STR_MENU_SAVE,0,4);
      print_colline(STR_MENU_DELETE,0,5);
      this->setTextColor(SH110X_BLACK, SH110X_WHITE);
      switch(_menuctrl.select) {
        case 0:
          print_colline(STR_MENU_LOAD,0,3);
        break;
        case 1:
          print_colline(STR_MENU_SAVE,0,4);
        break;
        case 2:
          print_colline(STR_MENU_DELETE,0,5);
        break;
        default:
          print_colline(STR_MENU_UNDEFIEND,0,3);
        break;
      }
      this->setTextColor(SH110X_WHITE);
      break;
    case SAVE_SET:
      this->noCursor();
      if (_menuctrl.cfg_index < Max_patch_counts()) {
        memcpy(Current_Part_cfg.patch_name, _strbuffer, sizeof(Current_Part_cfg.patch_name));
        print_colline(STR_MENU_SAVING,0,0,TEXTSIZE_12x16);
        bool fktrtn = _WriteEEPROM_PatchData(_menuctrl.cfg_index , Current_Part_cfg);
        if (fktrtn) {
          print_colline(STR_MENU_DONE,0,4);
          _SetLastActivePatchIndex(_menuctrl.cfg_index);
        } else {
          print_colline(STR_MENU_FAILED,0,2,TEXTSIZE_12x16);
        }
      } else {
        print_colline(STR_MENU_NOPRESET_WRITE,0,5);
        _menu = MENU_DEFAULT;
      }
      break;
    case LOAD_SET:
      this->noCursor();
      // disable Midi-RX
      QuadSet::midi_rx_disable();
      // clear current gate- and pitch-values
      QuadMidi::reset_Gate_Note_values();
      print_colline(STR_MENU_LOAD,0,0,TEXTSIZE_12x16);
      if (_menuctrl.cfg_index < Max_patch_counts()) {
        if(_IsPatchAvailable(_menuctrl.cfg_index)) {
          //load data from EEPROM
          if ( _ReadEEPROM_PatchData(_menuctrl.cfg_index, Current_Part_cfg) ) {
            _SetLastActivePatchIndex(_menuctrl.cfg_index);
            print_colline(STR_MENU_LOADED,0,0,TEXTSIZE_12x16);
            print_colline(Current_Part_cfg.patch_name,0,2,TEXTSIZE_12x16);
          } else {
            print_colline(STR_MENU_FAILED,0,2,TEXTSIZE_12x16);
          }
        } else {
          //patch-data not available, init default values for this patch_index
          _init_cfg(Current_Part_cfg);
          print_colline(Current_Part_cfg.patch_name,0,2,TEXTSIZE_12x16);
        }
      } else {
        //get presetdata from PROGMEM for preset_index
        if ( _ReadPROGMEM_PresetData(_menuctrl.cfg_index, local_Part_cfg) ) {
          memcpy(&Current_Part_cfg, &local_Part_cfg, sizeof(Current_Part_cfg));
          print_colline(STR_MENU_LOADED,0,0,TEXTSIZE_12x16);
          print_colline(Current_Part_cfg.patch_name,0,2,TEXTSIZE_12x16);
        }
      }
      // enable Midi-RX again
      QuadSet::midi_rx_enable();
      break;
    case DELETE_SET:
      if (_menuctrl.cfg_index < Max_patch_counts()) {
        if ( _DeletePatch(_menuctrl.cfg_index) ) {
          print_colline(STR_MENU_DONE,0,4);
          // reset patchindex and reload config
          _menuctrl.cfg_index = 0;
          _SetLastActivePatchIndex(_menuctrl.cfg_index);
          _ReadEEPROM_PatchData(_menuctrl.cfg_index, Current_Part_cfg);
        } else {
          print_colline(STR_MENU_FAILED,0,2,TEXTSIZE_12x16);
        }
      } else {
        print_colline(STR_MENU_NOPRESET_WRITE,0,5);
      }
      break;
    case SELECT_PATCH_NR:
      if (_encoderPos == _encoderPosPrev) {
        _encoderPos = _menuctrl.cfg_index;
      }
      // clear buffer at first
      for (byte i=0; i<strlen(_strPatchLabel); i++) { _strPatchLabel[i]=0; }
      for (byte i=0; i<strlen(_strbuffer); i++) { _strbuffer[i]=0; }
      _encoderPos = _mod(_encoderPos, (Max_patch_counts()+MAX_PRESET_COUNTS));
      _menuctrl.cfg_index = _encoderPos;
      if (_menuctrl.cfg_index < Max_patch_counts()) {
        sprintf(_strPatchLabel,"Patch %d", _menuctrl.cfg_index+1);
        if (_IsPatchAvailable(_menuctrl.cfg_index ) )
        { //get cfgdata from EEPROM for current patch_index
          if ( _ReadEEPROM_PatchData(_menuctrl.cfg_index, local_Part_cfg) ) {
            memcpy(_strbuffer, local_Part_cfg.patch_name, sizeof(local_Part_cfg.patch_name));
            _show_cfgdata(local_Part_cfg, _menuctrl.cfg_index);
          } else {
            memcpy(_strbuffer, "Failed", sizeof(_strbuffer));
            print_colline(_strPatchLabel,0,0,TEXTSIZE_12x16);
            print_colline(_strbuffer,0,2,TEXTSIZE_12x16);
          }
        } else {
          memcpy(_strbuffer, "empty", sizeof(_strbuffer));
          print_colline(_strPatchLabel,0,0,TEXTSIZE_12x16);
          print_colline(_strbuffer,0,2,TEXTSIZE_12x16);
        }
      } else {
        //get presetdata from PROGMEM for preset_index
        if ( _ReadPROGMEM_PresetData(_menuctrl.cfg_index, local_Part_cfg) ) {
          _show_cfgdata(local_Part_cfg, _menuctrl.cfg_index);
        }
      }
      //no break
    case SELECT_CHAR_INDEX:
      if (_menu == SELECT_CHAR_INDEX) {
        if (_menuctrl.cfg_index < Max_patch_counts()) {
          if (_encoderPos == _encoderPosPrev) {
            _encoderPos = _buffer_char_index;
          }
          _buffer_char_index = _mod(_encoderPos,10);
          //print titel and patchname
          print_colline(_strPatchLabel,0,0,TEXTSIZE_12x16);
          print_colline(_strbuffer,0,2,TEXTSIZE_12x16);
          //set cursor on
          this->setCursor(_buffer_char_index*12, 48);
          this->cursor();
        } else {
          print_colline(STR_MENU_NOPRESET_WRITE,0,5);
          _menu = MENU_DEFAULT;
        }
      }
      //no break
    case SELECT_CHAR:
      if (_menu == SELECT_CHAR) {
        uint8_t termindex=sizeof(Current_Part_cfg.patch_name)-1;
        termindex=(_strbuffer[_buffer_char_index]==0)?_buffer_char_index+1:termindex;
        this->noCursor();
        if (_encoderPos == _encoderPosPrev) {
          _encoderPos = _ASCII2EncoderMapping(_strbuffer[_buffer_char_index]);
        }
        _encoderPos = _mod(_encoderPos,64);
        char selectedchar=_Encoder2ASCIIMapping(_encoderPos);
        _strbuffer[_buffer_char_index] = selectedchar;
        //set terminating '0'
        _strbuffer[termindex]=0;
        _write_charselect_ruler(_encoderPos, 7);
        //print titel and patchname
        print_colline(_strPatchLabel,0,0,TEXTSIZE_12x16);
        print_colline(_strbuffer,0,2,TEXTSIZE_12x16);
        this->setCursor(_buffer_char_index*12, 32);
        //set char-tagging on
        this->setTextColor(SH110X_BLACK, SH110X_WHITE);
        this->print(selectedchar);
        //set char-tagging off
        this->setTextColor(SH110X_WHITE);
      }
      break;
    //////////////////////////////////////
    // reset midi
    //////////////////////////////////////
    case PANIC:
      print_colline(STR_MENU_RESET,0,0,TEXTSIZE_12x16);
      QuadMidi::reset_Gate_Note_values();
      print_colline(STR_MENU_DONE,0,2,TEXTSIZE_12x16);
      break;
    //////////////////////////////////////
    // set Portamento
    //////////////////////////////////////
    case GLIDE:
      this->println_colline(STR_MENU_GLIDE,0,0,TEXTSIZE_12x16);
      if (_encoderPos == _encoderPosPrev) {
        _encoderPos = Current_Part_cfg.portamento;
      }
      Current_Part_cfg.portamento = (eRunMode_t)_mod(_encoderPos,128);
      // force Glide to be 'On', if value is changed
      QuadMidi::SetGlide(true);
      this->setTextColor(SH110X_BLACK, SH110X_WHITE);
      if (Current_Part_cfg.portamento == 0) {
        QuadMidi::SetGlide(false);
      }
      this->setTextSize(0);
      this->println();
      this->printf("Value:<%d>", (uint8_t)Current_Part_cfg.portamento);
      this->println();
      this->print("Status:");
      if (QuadMidi::IsGlideOn()) this->print(STR_MENU_ON); else this->print(STR_MENU_OFF);
      this->setTextColor(SH110X_WHITE);
      break;
    //////////////////////////////////////
    // show Config data
    //////////////////////////////////////
    case SHOW_CFG_DATA:
      if (_IsCfgValid(Current_Part_cfg)) {
        _show_cfgdata(Current_Part_cfg, _menuctrl.cfg_index);
      } else {
        sprintf(_strPatchLabel,"Config %d is empty", _menuctrl.cfg_index+1);
        print_colline(_strPatchLabel,0,3);
      }
      break;
    //////////////////////////////////////
    // show Assign data
    //////////////////////////////////////
    case SHOW_CFG_ASSIGN:
      if (_IsCfgValid(Current_Part_cfg)) {
        _show_cfgassign(Current_Part_cfg, _menuctrl.cfg_index);
      } else {
        sprintf(_strPatchLabel,"Config %d is empty", _menuctrl.cfg_index+1);
        print_colline(_strPatchLabel,0,3);
      }
      break;
    //////////////////////////////////////
    // show Gate Assign data
    //////////////////////////////////////
    case SHOW_CFG_GATE_ASSIGN:
      if (_IsCfgValid(Current_Part_cfg)) {
        _show_cfg_gateassign(Current_Part_cfg, _menuctrl.cfg_index);
      } else {
        sprintf(_strPatchLabel,"Config %d is empty", _menuctrl.cfg_index+1);
        print_colline(_strPatchLabel,0,3);
      }
      break;
  } //end switch(_menu)
  this->display();
  _encoderPosPrev = _encoderPos;
}

/**
 * @brief Check encoder-update data timeout and show default display
 */
void CMenu::CheckDisplayTimeout(void)
{
  //no default-display if adjustment is running
  if (_adjustment_running) {
    return;
  }
  // If timer expired, show Default-Display
  if (_waitfor_Timerexpire && ((millis() - _showDefaultDisplayTimer) > WAIT4ACTIONS_TIMEOUT)) {
    _waitfor_Timerexpire = false;
    _showDisplayDetailTimer = millis();
    _menu = MENU_DEFAULT; // Return to Default Display
    updateSelection();    // Refresh screen
  }
  if(_waitfor_Timerexpire==false && (millis() - _showDisplayDetailTimer)  > 2000L) {
    _showDisplayDetailTimer = millis();
    _UpdatedefaultDisplay();
  }
}

static unsigned long int check_timer = millis();
static uint8_t sample_counter = 0;

/**
 * @brief Check Midi-Out port for shorting protection
 */
void CMenu::check_midi_ports(void) {
  if ((millis() - check_timer) > 50L) {
    check_timer = millis();
    QuadSet::sample_midi_ports();
    sample_counter++;
  }
  if (sample_counter > 20) {
    sample_counter=0;
    //check results and reset limits
    if (QuadSet::sample_max_value() < 50) {
      // midi-port 'Out/Thru' wrong connected
      _Wrong_cable_type();
    }
    QuadSet::sample_max_value(QuadSet::limit_reset);
    QuadSet::sample_min_value(QuadSet::limit_reset);
  }
}

/**
 * @brief Displays char-string at column- and line-position.
 * @param [in ]   pstr      pointer to char-string
 * @param [in ]   column    start-column for print
 * @param [in ]   line      line  for print
 * @param [in ]   textsize  fontsize-value (1...3)
 */
void CMenu::print_colline(const char * pstr, int16_t column, int16_t line, uint8_t textsize) {
  // text size x*y: 1 is default 6x8, 2 is 12x16, 3 is 18x24, etc
  int16_t set_x, set_y;
  set_x = column * 6 * textsize;
  set_y = line * 8 * textsize;
  set_x = (set_x > this->width()) ? this->width() : set_x;
  set_y = (set_y > this->height()) ? this->height() : set_y;
  this->setTextSize(textsize);
  this->setCursor(set_x, set_y);
  this->print(pstr);
}

/**
 * @brief Displays byte-value at column- and line-position.
 * @param [in ]   bytevalue reference of byte-value to be printed
 * @param [in ]   column    start-column for print
 * @param [in ]   line      line  for print
 * @param [in ]   textsize  fontsize-value (1...3)
 */
void CMenu::print_colline(const uint8_t & bytevalue , int16_t column, int16_t line,  uint8_t textsize) {
  // text size x*y: 1 is default 6x8, 2 is 12x16, 3 is 18x24, etc
  int16_t set_x, set_y;
  set_x = column * 6 * textsize;
  set_y = line * 8 * textsize;
  set_x = (set_x > this->width()) ? this->width() : set_x;
  set_y = (set_y > this->height()) ? this->height() : set_y;
  this->setTextSize(textsize);
  this->setCursor(set_x, set_y);
  this->print(bytevalue);
}

/**
 * @brief Displays int-value at column- and line-position.
 * @param [in ]   intvalue  reference of integer-value to be printed
 * @param [in ]   column    start-column for print
 * @param [in ]   line      line  for print
 * @param [in ]   textsize  fontsize-value (1...3)
 */
void CMenu::print_colline(const int16_t & intvalue , int16_t column, int16_t line,  uint8_t textsize) {
  // text size x*y: 1 is default 6x8, 2 is 12x16, 3 is 18x24, etc
  int16_t set_x, set_y;
  set_x = column * 6 * textsize;
  set_y = line * 8 * textsize;
  set_x = (set_x > this->width()) ? this->width() : set_x;
  set_y = (set_y > this->height()) ? this->height() : set_y;
  this->setTextSize(textsize);
  this->setCursor(set_x, set_y);
  this->print(intvalue);
}

/**
 * @brief Displays char-string at column- and line-position with LF.
 * @param [in ]   pstr      pointer to char-string
 * @param [in ]   column    start-column for print
 * @param [in ]   line      line  for print
 * @param [in ]   textsize  fontsize-value (1...3)
 */
void CMenu::println_colline(const char *pstr, int16_t column, int16_t line, uint8_t textsize) {
  print_colline(pstr, column, line, textsize);
  this->println();
}

/**
 * @brief Displays byte-value at column- and line-position with LF.
 * @param [in ]   bytevalue reference of byte-value to be printed
 * @param [in ]   column    start-column for print
 * @param [in ]   line      line  for print
 * @param [in ]   textsize  fontsize-value (1...3)
 */
void CMenu::println_colline(const uint8_t & bytevalue , int16_t column, int16_t line,  uint8_t textsize) {
  print_colline(bytevalue, column, line, textsize);
  this->println();
}

/**
 * @brief Print vertical line at column and current line-position.
 * @param [in ]   column    start-column for print
 * @param [in ]   textsize  fontsize-value (1...3)
 */
void CMenu::printVerticalLine(int16_t column, uint8_t textsize) {
  int16_t x;
  x = (column == -1) ? this->getCursorX() : column *= (6 * textsize);
  x += (6 * textsize)/2 - 1;
  int16_t y_max = this->getCursorY() + 8 * textsize;
  this->drawLine(x, this->getCursorY(), x, y_max, SH110X_WHITE);
  x += (6 * textsize)/2;
  // set cursor to next position
  this->setCursor(x, this->getCursorY());
}

/**
 * @brief return modulo value of inputs a and b
 * @param [in ]   a   first modulo  value
 * @param [in ]   b   second modulo value
 * @return modulo result of input a and b
 */
unsigned char CMenu::_mod(signed char a, signed char b)
{
    if (b < 0) { b= -1*b; }
    signed char r = a % b;
    return r < 0 ? (unsigned char)(r + b) : (unsigned char)r;
}

/**
 * @brief Mapping runmode to string.
 * @param [in ]   runmode to be mapped to string
 * @return String mapped to runmode-enum.
 */
const char * CMenu::_Mode2Str(const eRunMode_t runmode)
{
  const char * pmode;
  switch(runmode) {
    case  MODE_MONO_LAST_ANY:
      pmode = STR_MONO_LAST;
    break;
    case  MODE_MONO_FIRST:
      pmode = STR_MONO_FIRST;
    break;
    case  MODE_DUO:
      pmode = STR_DUO;
    break;
    case  MODE_POLY_3_1:
      pmode = STR_POLY3_1;
    break;
    case  MODE_POLY_4:
      pmode = STR_POLY4;
    break;
    case  MODE_POLY_ROUND:
      pmode = STR_POLYROUND;
    break;
    case MODE_POLY_4_X:
      pmode = STR_POLY4_X;
    break;
    default:
      pmode="---";
    break;
  }
  return pmode;
}

/**
 * @brief Mapping clockdevider-value to string.
 * @param [in ]   clockdivider to be mapped to string
 * @return String mapped to clockdivider-value.
 */
const char *  CMenu::_Clockdiv2Str(const uint8_t clockdivider)
{
  const char *  pTimeDiv;
  switch(clockdivider) {
    case  24:
      pTimeDiv = "1/4";
    break;
    case  12:
      pTimeDiv = "1/8";
    break;
    case   6:
      pTimeDiv = "1/16";
    break;
    case   3:
      pTimeDiv = "1/32";
    break;
    case  16:
      pTimeDiv = "1/4T";
    break;
    case   8:
      pTimeDiv = "1/8T";
    break;
    case   4:
      pTimeDiv = "1/16T";
    break;
    case   2:
      pTimeDiv = "1/32T";
    break;
    default:
      pTimeDiv = "-?-";
    break;
  }
  return pTimeDiv;
}

/**
 * @brief Mapping midi configuration-value to string.
 * @param [in ]   eepromvalue   current e2prom cfg-value
 * @param [in ]   bitvalue      cfg-bitvalue to be checkt
 * @return String mapped to bitvalue.
 */
const char * CMenu::_MidiCfg2Str(const uint8_t eepromvalue, const uint8_t bitvalue) {
  const char *  pCfgstr;
  switch (bitvalue) {
    case CFG_BIT_MIDI_OUT:
      if((eepromvalue & CFG_BIT_MIDI_OUT) == CFG_BIT_MIDI_OUT) {
        pCfgstr=STR_MENU_MIDI_OUT;
      } else {
        pCfgstr=STR_MENU_MIDI_THRU;
      }
    break;
    case CFG_BIT_MIDI_TYPE_B:
      if((eepromvalue & CFG_BIT_MIDI_TYPE_B) == CFG_BIT_MIDI_TYPE_B) {
        pCfgstr=STR_MENU_MIDI_TYPE_B;
      } else {
        pCfgstr=STR_MENU_MIDI_TYPE_A;
      }
    break;
  }
  if (eepromvalue > CFG_BIT_MASK)
    pCfgstr=STR_MENU_UNDEFIEND;
  return pCfgstr;
}

/**
 * @brief Mapping from encoder- to clock divider-value.
 * @param [in ]   value   encoder-value mapped to divider-value
 * @return clocktime divider-value
 */
unsigned char CMenu::_Encoder2ClockMapping(unsigned char value)
{
  unsigned char maprtn=0;
  switch(value) {
    //encoder to clockdiv
    case 0:
      maprtn=24; // 1/4
    break;
    case 1:
      maprtn=12; // 1/8
    break;
    case 2:
      maprtn= 6; // 1/16
    break;
    case 3:
      maprtn= 3; // 1/32
    break;
    case 4:
      maprtn=16; // 1/4T
    break;
    case 5:
      maprtn= 8; // 1/8T
    break;
    case 6:
      maprtn= 4; // 1/16T
    break;
    case 7:
      maprtn= 2; // 1/32T
    break;
    default:
      maprtn=99;
    break;
  }
  return maprtn;
}

/**
 * @brief Mapping from clock divider- to encoder-value.
 * @param [in ]   value   divider-value mapped to encoder-value
 * @return encoder-value
 */
unsigned char CMenu::_Clock2EncoderMapping(unsigned char value)
{
  unsigned char maprtn=0;
  switch(value) {
    //clockdiv to encoder
    case 24:
      maprtn=0; // 1/4
    break;
    case 12:
      maprtn=1; // 1/8
    break;
    case  6:
      maprtn=2; // 1/16
    break;
    case  3:
      maprtn=3; // 1/32
    break;
    case 16:
      maprtn=4; // 1/4T
    break;
    case  8:
      maprtn=5; // 1/8T
    break;
    case  4:
      maprtn=6; // 1/16T
    break;
    case  2:
      maprtn=7; // 1/32T
    break;
    default:
      maprtn=99;
    break;
  }
  return maprtn;
}

/**
 * @brief Mapping from encoder-value to ASCII-char
 * @param [in ]   ENC_value   encoder-value to be mapped
 * @return ASCII-char mapped to encoder-inut
 *  mapping is done like:
 *    0 - 25 -> upper case A-Z
 *   26 - 51 -> lower case a-z
 *   52 - 61 -> digits 0-9
 *   62      -> space
 *   63      -> -
 */
char CMenu::_Encoder2ASCIIMapping(const unsigned char ENC_value)
{
  char ASCIIrtn=0;
  // upper cases
  if (ENC_value < 26) {
    ASCIIrtn = ENC_value + 65;
  } else {
    // lower cases
    if (ENC_value < 52) {
      ASCIIrtn = ENC_value + 71;
    } else {
      // digits
      if (ENC_value < 62) {
        ASCIIrtn = ENC_value - 4;
      } else {
        switch (ENC_value) {
          case 62 :
            // space
            ASCIIrtn = 32;
          break;
          case 63:
            // Hyphen
            ASCIIrtn = 45;
          break;
          default:
            // set 'space' for all others
            ASCIIrtn = 32;
          break;
        } // end switch (...
      } // end if (...<62)
    } // end if (...<52)
  } //end if (...<26)
  return ASCIIrtn;
}

/**
 * @brief Mapping from ASCII-char to encoder-value
 * @param [in ]   ASCII_value   ASCII_value-value to be mapped
 * @return encoder-value mapped to ASCII-inut
 *  mapping is done like:
 *   upper case A-Z ->  0 - 25
 *   lower case a-z -> 26 - 51
 *   digits 0-9     -> 52 - 61
 *   space          -> 62
 *   -              -> 63
 */
char CMenu::_ASCII2EncoderMapping(const unsigned char ASCII_value)
{
  char ENCrtn=62;
  // digits
  if ((ASCII_value >= '0') && (ASCII_value <= '9')){
    ENCrtn = ASCII_value - 4;
  } else {
    // upper cases
    if ((ASCII_value >= 'A') && (ASCII_value <= 'Z')){
      ENCrtn = ASCII_value - 65;
    } else {
      // lower cases
      if ((ASCII_value >= 'a') && (ASCII_value <= 'z')){
        ENCrtn = ASCII_value - 71;
      } else {
        // else space
        ENCrtn=62;
      }
    }
  }
  // space
  if (ASCII_value == 32) {
    ENCrtn = 62;
  }
  // Hyphen
  if (ASCII_value == 45) {
    ENCrtn = 63;
  }
  return ENCrtn;
}

/**
 * @brief Display current configured values.
 */
void CMenu::_UpdatedefaultDisplay(void)
{
  static byte detail_counter=0;
  char strbuffer[30];

  switch(detail_counter) {
    case 0:
    case 1:
    case 2:
      _defaultDisplay();
    break;
    case 3:
    case 4:
      this->clearDisplay();
      print_colline(STR_MENU_RUN_MODE,0,0,TEXTSIZE_12x16);
      print_colline(_Mode2Str(Current_Part_cfg.run_mode),0,2,TEXTSIZE_12x16);
    break;
    case 5:
    case 6:
      this->clearDisplay();
      this->_show_Midicfg();
    break;
    case 7:
      memcpy(strbuffer, Current_Part_cfg.patch_name, sizeof(Current_Part_cfg.patch_name));
      this->clearDisplay();
      print_colline(STR_MENU_CONFIGNAME,0,0,TEXTSIZE_12x16);
      print_colline(strbuffer,0,2,TEXTSIZE_12x16);
    break;
    case 8:
    case 9:
      _show_cfgdata(Current_Part_cfg, _menuctrl.cfg_index);
    break;
    case 10:
    case 11:
      _show_cfgassign(Current_Part_cfg, _menuctrl.cfg_index);
    break;
    case 12:
    case 13:
      _show_cfg_gateassign(Current_Part_cfg, _menuctrl.cfg_index);
    break;
    default:
      _defaultDisplay();
      detail_counter=0;
    break;
  }//end switch(
    detail_counter++;
  this->display();
}

/**
 * @brief Display defaults (Name and Revision).
 */
void CMenu::_defaultDisplay(void)
{
  this->noCursor();
  this->clearDisplay();
  this->setTextColor(SH110X_WHITE);
  print_colline(STR_MENU_MIDIQUAD,1,0,TEXTSIZE_12x16);
  print_colline(STR_MENU_REVISION,6,4);
  print_colline(STR_MENU_COPYRIGHT,5,7);
  this->display();
}

/**
 * @brief Displays 'Wrong cable-type on Midi-Out'.
 */
void CMenu::_Wrong_cable_type(void)
{
  this->clearDisplay();
  this->setTextColor(SH110X_WHITE);
  print_colline(STR_MENU_WARNING,0,0,TEXTSIZE_12x16);
  print_colline(STR_MENU_WRONG_CABLE,1,3);
  print_colline(STR_MENU_ON_MIDI_OUT,2,4);
  print_colline(STR_MENU_TRS_TYPE,2,6);
  this->display();
}

/**
 * @brief Show Patch configuration-data at index-position
 * @param [in ]   cfgdata   reference to config-data struct
 * @param [in ]   cfg_index index to config-data struct
 */
void CMenu::_show_cfgdata(part_t & cfgdata, uint8_t cfg_index)
{
  this->noCursor();
  this->clearDisplay();
  this->setTextColor(SH110X_WHITE);
  if (cfg_index >= Max_patch_counts()) {
    print_colline(STR_MENU_SHOW_PRESET); this->printf(": %d / %d", cfg_index+1, MAX_PRESET_COUNTS);
  } else {
    print_colline(STR_MENU_SHOW_PATCH); this->printf(": %d / %d", cfg_index+1, Max_patch_counts());
  }
  //print configuration-name
  print_colline(STR_MENU_CONFIGNAME,0,1);
  this->print(STR_MENU_COLON);
  this->print(cfgdata.patch_name);
  //print runmode
  print_colline(STR_MENU_RUN_MODE,0,2);
  this->print(" :");
  this->print(_Mode2Str(cfgdata.run_mode));
  //print midi-channel
  _show_MidiChannels(cfgdata);
  //print clocktime
  print_colline(STR_MENU_CLOCKTIME,0,5);
  this->print(STR_MENU_COLON_SPACE);
  this->print(_Clockdiv2Str(cfgdata.clock_div));
  //print Glide/Portamento & On/Off
  print_colline(STR_MENU_GLIDE,0,6);
  print_colline(STR_MENU_COLON_SPACE,9,6);
  this->printf("%d  ",cfgdata.portamento);
  if (cfgdata.portamento > 0) {
    this->print(STR_MENU_ON);
    QuadMidi::SetGlide(true);
  } else {
    this->print(STR_MENU_OFF);
    QuadMidi::SetGlide(false);
  }
  this->display();
}

/**
 * @brief Show assignment configuration-data at index-position
 * @param [in ]   cfgdata   reference to config-data struct
 * @param [in ]   cfg_index index to config-data struct
 */
void CMenu::_show_cfgassign(part_t & cfgdata, uint8_t cfg_index)
{
  this->clearDisplay();
  this->setTextColor(SH110X_WHITE);
  if (cfg_index >= Max_patch_counts()) {
    print_colline(STR_MENU_SHOW_PREASS); this->printf(": %d / %d", cfg_index+1, MAX_PRESET_COUNTS);
  } else {
    print_colline(STR_MENU_SHOW_ASSIGN); this->printf(": %d / %d", cfg_index+1, Max_patch_counts());
  }
  //print configuration-name
  print_colline(STR_MENU_CONFIGNAME,0,1);
  this->print(STR_MENU_COLON);
  this->print(cfgdata.patch_name);
  _assign.show_AssignedCVs(cfgdata);
  this->display();
}

/**
 * @brief Show gateassignment configuration-data at index-position
 * @param [in ]   cfgdata   reference to config-data struct
 * @param [in ]   cfg_index index to config-data struct
 */
void CMenu::_show_cfg_gateassign(part_t & cfgdata, uint8_t cfg_index)
{
  this->clearDisplay();
  this->setTextColor(SH110X_WHITE);
  if (cfg_index >= Max_patch_counts()) {
    print_colline(STR_MENU_SHOW_PREASS); this->printf(": %d / %d", cfg_index+1, MAX_PRESET_COUNTS);
  } else {
    print_colline(STR_MENU_SHOW_GATE_ASSIGN); this->printf(": %d / %d", cfg_index+1, Max_patch_counts());
  }
  //print configuration-name
  print_colline(STR_MENU_CONFIGNAME,0,1);
  this->print(STR_MENU_COLON);
  this->print(cfgdata.patch_name);
  _gateassign.show_AssignedGates(cfgdata);
  this->display();
}

/**
 * @brief Show current Midi-channel and -type configuration
 */
void CMenu::_show_Midicfg(void) {
  char strbuffer[30];
  uint8_t Midicfg;

  this->println_colline(STR_MENU_MIDICONFIG,0,0,TEXTSIZE_12x16);
  this->setTextSize(TEXTSIZE_6x8);
  // fill up 'buffer' with current midichannel-data and print
  strbuffer[0]=0;
  for (byte i=0; i<4; i++) {
    sprintf(strbuffer,"CV%d Channel#:%2d", i+1, Current_Part_cfg.midichan[i]);
    this->println(strbuffer);
  }
  if (_GetMidiConfigData(Midicfg)) {
    print_colline(STR_MENU_MIDI_TYPE,0,6); this->print(" ");
    this->print(_MidiCfg2Str(Midicfg, CFG_BIT_MIDI_TYPE_B));
  }
}

/**
 * @brief Show current Midi-channel configuration
 * @param [in ]   cfgdata   reference to config-data struct
 */
void CMenu::_show_MidiChannels(part_t & cfgdata) {
  char strbuffer[30]={0};
  char strdigit[10];
  print_colline("CV-Out#  : 1  2  3  4",0,3);
  print_colline(STR_MENU_MIDICHANNEL,0,4);
  this->print(":");
  for (byte i=0; i<4; i++) {
    if (cfgdata.midichan[i] < 10)
      sprintf(strdigit," %d ", cfgdata.midichan[i]);
    else
      sprintf(strdigit,"%d ", cfgdata.midichan[i]);
    strcat(strbuffer, strdigit);
  }
  this->print(strbuffer);
}

/**
 * @brief Writing ASCII char-ruler at columne.
 * @param [in ]   encvalue  current encoder-value
 * @param [in ]   columne   columne where the ruler should be printed
 */
void CMenu::_write_charselect_ruler(uint8_t encvalue, uint8_t columne) {
  uint8_t startvalue=_mod((encvalue-8),64);
  print_colline("", 1, columne);
  for (uint8_t index=startvalue; index < (startvalue+16); index++) {
    uint8_t rangeindex=_mod(index,64);
    char selectedchar=_Encoder2ASCIIMapping(rangeindex);
    if(rangeindex == encvalue) {
      this->setTextColor(SH110X_BLACK, SH110X_WHITE);
    }
    this->print(selectedchar);
    this->setTextColor(SH110X_WHITE);
  }
}

/**
 * @brief Setting the midi-channels according to the current run-mode.
 * @param [in ]   cv_nr       CV-out number (range: 1...4)
 * @param [in ]   midichannel required midi-channel (range: 1...16)
 */
void CMenu::_set_MidiChannels(const uint8_t cv_nr, const uint8_t midichannel) {
  uint8_t cv1_channel;
  uint8_t i=0;
  if (midichannel ==  0xFF)
    cv1_channel = Current_Part_cfg.midichan[0];
  else
    cv1_channel = midichannel;
  switch (Current_Part_cfg.run_mode) {
    case  MODE_MONO_FIRST:
      // 'midi-channel' defined for CV1 is used.
      //   set all others to the same value
      // no break here
    case  MODE_MONO_LAST_ANY:
      // no break here
    case  MODE_POLY_4:
      // no break here
    case  MODE_POLY_ROUND:
      for (i=0; i<4; i++) {
        Current_Part_cfg.midichan[i] = cv1_channel;
      }
    break;
    case  MODE_POLY_3_1:
      // 'midi-channel' defined for CV1 is used for CV1...CV3.
      // 'midi-channel' configured for CV4 is used only for CV4.
      //  handle only 'cv_nr'-range: 0...3
      if (cv_nr < 4) {
        for (i=0; i<3; i++) {
          Current_Part_cfg.midichan[i] = cv1_channel;
        }
      }
    break;
    case  MODE_DUO:
      //nothing to do
    break;
    case  MODE_POLY_4_X:
      //nothing to do
    break;
  }
}

/*
 *
 * name: _IsAnyPatchAvailable
 * @param: void
 * @return true if any Patch is available in EEPROM, else false
 *
 */

/**
 * @brief Returns status of patch-availability
 * @return True if any patch is available, else false
 */
bool CMenu::_IsAnyPatchAvailable(void)
{ bool rtnvalue=false;
  for (byte patchindex=0; patchindex < Max_patch_counts(); patchindex++) {
    if (_IsPatchAvailable(patchindex)) {
      rtnvalue=true;
      break;
    }
  }
  return rtnvalue;
}

/**
 * @brief Returning the last active patchdata.
 * @param [out]   cfgdata   reference to configuration-struct
 * @return True if last active patchdata is available, else false
 */
bool CMenu::_GetLastActivePatchData(part_t & cfgdata)
{ bool rtnvalue=false;
  if (_IsAnyPatchAvailable()) {
    byte LastActivePatchNumber;
    rtnvalue = (_eeprom_int_ext.read_Byte(ADDR_LAST_ACTIVE_PATCH, LastActivePatchNumber) == 1);
    if (rtnvalue && (LastActivePatchNumber < Max_patch_counts())) {
      rtnvalue = _ReadEEPROM_PatchData(LastActivePatchNumber, cfgdata);
    }
  }
  return rtnvalue;
}

/**
 * @brief Returning the Midi configuration data.
 * @param [out]   MidiCfgdata   reference to Midi configuration-data
 * @return True if MidiConfigData is valid, else false
 */
bool CMenu::_GetMidiConfigData(uint8_t & MidiCfgdata)
{
  bool rtnvalue = (_eeprom_int_ext.read_Byte(ADDR_MIDI_CONFIG, MidiCfgdata) == 1);
  if (rtnvalue && (MidiCfgdata <= CFG_BIT_MASK)) {
    rtnvalue = true;
  }
  return rtnvalue;
}

/**
 * @brief Returns true if patch for this index is available.
 * @param [in ]   patchindex
 * @return True if Patch is available, else false
 */
bool CMenu::_IsPatchAvailable(uint8_t patchindex)
{ bool rtnvalue=false;
  part_t patch_cfgdata;
  if (patchindex < Max_patch_counts()) {
    uint16_t eeprom_addr = (uint16_t)(ADDR_PATCH_DATA_BASE + patchindex*sizeof(part_t));
    uint16_t readsize = _eeprom_int_ext.read_Block(eeprom_addr, (uint8_t *)&patch_cfgdata, sizeof(part_t));
    if ((readsize == sizeof(part_t)) && (patch_cfgdata.run_mode < _MODE_MOD_MAX)) {
      rtnvalue=true;
      // check midichannels for valid range
      for (uint8_t index=0; index < 4; index++) {
        if ( (patch_cfgdata.midichan[index] < 1) || (patch_cfgdata.midichan[index] > 16) ) {
          // midi-channel out of range, return false
          rtnvalue=false;
          break;
        }
      }
    }
  }
  return rtnvalue;
}

/**
 * @brief Returns true if configuration is valid.
 * @param [in ]   cfg   reference to current configuration
 * @return True if configuration is valid, else false
 *  This checks the first char in the patchname.
 *   if it is a ASCII-char then true else false
 */
bool CMenu::_IsCfgValid(Cfg::part_t & cfg)
{ bool rtnvalue=false;
  //check cfg-name first char and running-mode
  if (isalpha(cfg.patch_name[0]) && (cfg.run_mode < _MODE_MOD_MAX)) {
    rtnvalue=true;
  }
  return rtnvalue;
}

/**
 * @brief Reading patchdata from E2Prom using 'patchindex' as pointer
 * @param [in ]   patchindex  patchindex to E2Prom-patchdata
 * @param [out]   cfgdata     reference to patchdata-struct
 * @return True if Patchdata can be read, else false
 */
bool CMenu::_ReadEEPROM_PatchData(uint8_t patchindex, part_t & cfgdata)
{
  bool rtnvalue = _IsPatchAvailable(patchindex);
  if (rtnvalue) {
    uint16_t eeprom_addr = (uint16_t)(ADDR_PATCH_DATA_BASE + patchindex*sizeof(part_t));
    uint16_t readsize = _eeprom_int_ext.read_Block(eeprom_addr, (uint8_t *)&cfgdata, sizeof(part_t));
    rtnvalue = (readsize == sizeof(part_t));
  }
  return rtnvalue;
}

/**
 * @brief Reading presetdata from E2Prom using 'index' as pointer
 * @param [in ]   index       index to E2Prom-patchdata
 * @param [out]   presetdata  reference to presetdata-struct
 * @return True if presetdata can be read, else false
 */
bool CMenu::_ReadPROGMEM_PresetData(uint8_t index, part_t & presetdata)
{ bool rtnvalue=false;
  uint8_t presetindex = 0;
  if (index >= Max_patch_counts()) {
    presetindex = index - Max_patch_counts();
  } else return false;

  uint8_t * pcfgbyte=reinterpret_cast<uint8_t *>(&presetdata);
  uint8_t * pPROGMEMbyte=(uint8_t *)&g_presets[presetindex];
  for(uint8_t index=0; index < sizeof(Cfg::part_t); index++) {
    *pcfgbyte++ = *pPROGMEMbyte++;
  }
  rtnvalue = (presetindex < MAX_PRESET_COUNTS) ? true: false;
  return rtnvalue;
}

/**
 * @brief Writing patchdata to E2Prom using 'patchindex' as pointer
 * @param [in ]   patchindex  patchindex to E2Prom-patchdata
 * @param [in ]   cfgdata     reference to patchdata-struct
 * @return True if Patchdata can be written, else false
 */
bool CMenu::_WriteEEPROM_PatchData(uint8_t patchindex, const part_t & cfgdata)
{ bool rtnvalue=false;
  if (patchindex < Max_patch_counts()) {
    uint16_t eeprom_addr = (uint16_t)(ADDR_PATCH_DATA_BASE + patchindex*sizeof(part_t));
    uint16_t writesize = _eeprom_int_ext.write_Block(eeprom_addr, (uint8_t *)&cfgdata, sizeof(part_t));
    rtnvalue = (writesize == sizeof(part_t));
  }
  return rtnvalue;
}

/**
 * @brief initialisation of configuration-obj.
 * @param [out]   cfg_obj   reference to configuration-struct
 */
void CMenu::_init_cfg(part_t & cfg_obj)
{
  cfg_obj.run_mode = MODE_MONO_LAST_ANY;
  cfg_obj.clock_div = 6; // 1/16 Beat as default value
  cfg_obj.portamento= 0;
  strcpy(cfg_obj.patch_name, "Default");
  //init all midi-channels to channel:1
  for (uint8_t i=0; i<sizeof(cfg_obj.midichan); i++) {
    cfg_obj.midichan[i]=1;
  }
  //init all assignments for CV5...CV8
  cfg_obj.cv5_cv8[0].mode=Cfg::CFG_MODE_VELOCITY;
  cfg_obj.cv5_cv8[0].value=100;   //default 100%
  cfg_obj.cv5_cv8[0].assign=0x0005;
  cfg_obj.cv5_cv8[1].mode=Cfg::CFG_MODE_VOLUME;
  cfg_obj.cv5_cv8[1].value=100;   //default 100%
  cfg_obj.cv5_cv8[1].assign=0x0060;
  cfg_obj.cv5_cv8[2].mode=Cfg::CFG_MODE_CC1;
  cfg_obj.cv5_cv8[2].value=100;   //default 100%
  cfg_obj.cv5_cv8[2].assign=0x0700;
  cfg_obj.cv5_cv8[3].mode=Cfg::CFG_MODE_CH_AFTER;
  cfg_obj.cv5_cv8[3].value=100;   //default 100%
  cfg_obj.cv5_cv8[3].assign=0x8000;
  cfg_obj.gate5_gate8[0].gatetype=Cfg::CFG_GATE_LFOG1;
  cfg_obj.gate5_gate8[0].gateIn_assign_hex=10;
  cfg_obj.gate5_gate8[1].gatetype=Cfg::CFG_GATE_EMPTY;
  cfg_obj.gate5_gate8[1].gateIn_assign_hex=0;
  cfg_obj.gate5_gate8[2].gatetype=Cfg::CFG_GATE_EMPTY;
  cfg_obj.gate5_gate8[2].gateIn_assign_hex=0;
  cfg_obj.gate5_gate8[3].gatetype=Cfg::CFG_GATE_EMPTY;
  cfg_obj.gate5_gate8[3].gateIn_assign_hex=0;
}

/**
 * @brief clear of configuration-obj.
 * @param [out]   cfg_obj   reference to configuration-struct
 */
void CMenu::_clear_cfg(part_t & cfg_obj)
{
  uint8_t * p_data=(uint8_t*)&cfg_obj;
  for (uint8_t i=0; i<sizeof(part_t); i++, p_data++) *p_data=0xFF;
}

/**
 * @brief sets assignment for CV-Outputs CV5...CV8.
 * @param [out]   cfg_obj   reference to configuration-struct
 */
void CMenu::_set_assignment_CV_Outs(part_t & cfg_obj)
{
  // assign all ports CV5...CV8 according to the configuration
  for (uint8_t i_assign=0; i_assign<ASSIGN_OUT_AMOUNT; i_assign++) {
    gp_assign_objs[i_assign] = new Cassign_config((eassign_index_t)i_assign, cfg_obj);
  }
}

/**
 * @brief sets gate-assignment for Gate-Outputs Gate5...Gate8.
 * @param [out]   cfg_obj   reference to configuration-struct
 */
void CMenu::_set_assign_Gate_Outs(part_t & cfg_obj)
{
  Cfg::g_assign_gates.SetCfg(cfg_obj);
  Cfg::g_assign_gates.assign_hex2Bits();
}

/**
 * @brief reads calibration-data from USERROW-eeprom.
 */
void CMenu::_get_calibration_data(void) {
  //// get calibration-data from USERROW-EEPROM
  if (_pCalibration == NULL) { _pCalibration = new CCal(); }
  //   read calibration-data if pointer isn't 'NULL'
  if (_pCalibration != NULL) {
    _pCalibration->load_calibration_data(& gcalibration_data);
    gcalibration_valid = _pCalibration->calibration_data_valid();
    delete _pCalibration;
    _pCalibration = NULL;
  }
}

/**
 * @brief Returns maximal patch-amount storeable to eeprom.
 * @return maximal patch-amount
 */
uint8_t CMenu::_Calc_max_patch_counts(void) {
  uint16_t eeprom_size = _eeprom_int_ext.size_sum();
  _max_patch_counts = (eeprom_size - ADDR_PATCH_DATA_BASE) / sizeof(part_t) - 1;
  return (uint8_t)_max_patch_counts;
}

/**
 * @brief Returns last active patch-index.
 * @param [out]   patchindex  reference to index-value
 * @return true if last index available, else false
 */
bool CMenu::_GetLastActivePatchIndex(uint8_t & patchindex) {
  uint8_t index;
  bool rtnvalue = (_eeprom_int_ext.read_Byte(ADDR_LAST_ACTIVE_PATCH, index) == 1);
  if (rtnvalue && (index < Max_patch_counts())) {
    patchindex = index;
  } else {
    patchindex = 0;
    rtnvalue = false;
  }
  return rtnvalue;
}

/**
 * @brief Sets last active patch-index.
 * @param [in ]   patchindex  reference to index-value
 * @return true if last index storeable, else false
 */
bool CMenu::_SetLastActivePatchIndex(uint8_t & patchindex) {
  if (patchindex >= Max_patch_counts()) return false;
  return (_eeprom_int_ext.write_Byte(ADDR_LAST_ACTIVE_PATCH, patchindex) == 1);
}

/**
 * @brief Delete patch number:patchindex.
 * @param [in ]   patchindex  reference to index-value
 * @return true if patch is deleted, else false
 */
bool CMenu::_DeletePatch(const uint8_t patchindex) {
  uint16_t addr_start= (uint16_t)(ADDR_PATCH_DATA_BASE + patchindex*sizeof(part_t));
  uint16_t addr_end  = addr_start+sizeof(part_t);
  uint8_t bytes=0;
  bool rtnvalue=false;
  print_colline(STR_MENU_DELETE,0,0,TEXTSIZE_12x16);
  for (uint16_t addr=addr_start; addr < addr_end; addr++) {
    bytes += _eeprom_int_ext.update_Byte(addr, 0xFF);
  }
  if (bytes == sizeof(part_t)) { rtnvalue=true; }
  return rtnvalue;
}

} //end namespace QuadUI
