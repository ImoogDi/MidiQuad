/**
 * @file    QuadMenu.h
 * @author  ImoogDi
 * @brief   declaration-file for 'QuadMenu.cpp'.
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

#ifndef QUADMENU_h
#define QUADMENU_h 1

#include <QuadCfg.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <rotaryencoder.h>
#include <E2Prom_AT.h>
#include <MQ_calibration.h>
#include <MQ_assignment.h>
#include <MQ_gateassign.h>

using namespace Cfg;

namespace QuadUI {

#define STR_MENU_REVISION     "Rev:1.0"


const uint8_t  I2C_ADDRESS1 = 0x3c; /**< I2C primary address display */
const uint8_t  I2C_ADDRESS2 = 0x3d; /**< I2C second address  display */
const uint16_t SCREEN_WIDTH = 128;  /**< display width  */
const uint16_t SCREEN_HEIGHT= 64;   /**< display heigth */
const int16_t  OLED_RESET   = -1;   /**< OLED reset (default:off) */

// Show Default Display after 10 seconds.
#define WAIT4ACTIONS_TIMEOUT 10000  /**< display wait 4 actions timeout */

/**
 * @enum eMenu_t
 * @brief menu statemaschine steps.
 */
typedef enum {
  STARTUP,                /**< startup */
  INITDEFAULTS,           /**< init defaults */
  MENU_DEFAULT,           /**< default menu */
  SETTINGS,               /**< setting selection */
  MIDI_SET_CONFIG,        /**< set config for midi */
  MIDI_SET_CONFIG_VALUE,  /**< set value for midi */
  MODE_SET,               /**< set runmode */
  ADJUSTMENT,             /**< adjustment (calibration) */
  PITCH_BEND_SET_CH,      /**< set pichbend channel (TBD) */
  CC_SET_CH,              /**< set channel */
  CLOCK_DIVIDER,          /**< select clockdivider */
  CLOCK_DIVIDER_SET,      /**< set clockdivider value */
  LOAD_SAVE_SELECT,       /**< select Load, Save or Delete state */
  SELECT_PATCH_NR,        /**< input patch-number */
  SELECT_CHAR_INDEX,      /**< select character to be changed */
  SELECT_CHAR,            /**< input new character */
  SAVE_SET,               /**< saveing patch */
  LOAD_SET,               /**< load patch */
  DELETE_SET,             /**< delete patch */
  PANIC,                  /**< reset all CV- and Gate-Outs */
  GLIDE,                  /**< select Glide (Portamento) value */
  SHOW_CFG_DATA,          /**< show current patch-data */
  SHOW_CFG_ASSIGN,        /**< show current CV assignment-data */
  SHOW_CFG_GATE_ASSIGN,   /**< show current Gate assignment-data */
  ASSIGN_SET,             /**< set CV assignment */
  GATE_ASSIGN_SET,        /**< set Gate assignment */
} eMenu_t;

/**
 * @enum Set_t
 * @brief menu data-set steps.
 */
typedef enum {
  SET_MIDI_CONFIG = 0,            /**< Midi- channel and -type configuration */
  SET_RUNNING_MODE,               /**< Midi running mode selection */
  #ifdef CALIBRATION_TEST_ENABLE
    SET_ADJUSTMENT,               /**< Adjustment of CV-output values */
  #endif
  SET_CLOCK_DIV,                  /**< Midi masterclock selection */
  SET_LOAD_SAVE_DELETE,           /**< Load, Save or Delete of patchdata */
  SET_RESET_MIDI,                 /**< Midi Panic reset of CV- & Gate-Outputs */
  SET_GLIDE,                      /**< Input of Glide-/Portamento-Value */
  SET_PATCH_DATA,                 /**< Selection of current Patchdata-set */
  SET_ASSIGNMENT,                 /**< Assignment of Midi-data to CV-Outs */
  SET_GATE_ASSIGNMENT,            /**< Assignment of functions to Gate-Outs */
  //
  SET_LAST_VALUE                  /**< must be the last enum */
} Set_t;

/**
 * @struct menuctrl_t
 * @brief used for menu-control
 */
typedef struct {
  uint8_t cfg_index{0};           /**< used as:patchindex in menucontrol */
  uint8_t select{0};              /**< used as:menuepoint selection in menucontrol */
  uint8_t value{0};               /**< used as:encodervalue in menucontrol */
} menuctrl_t;

const uint8_t TEXTSIZE_6x8   = 1; /**< textsize1 */
const uint8_t TEXTSIZE_12x16 = 2; /**< textsize2 */
const uint8_t TEXTSIZE_18x24 = 3; /**< textsize3 */

#define STR_MONO_LAST  "MonoLast"
#define STR_MONO_FIRST "MonoFirst"
#define STR_DUO        "Duo"
#define STR_POLY4      "Poly4"
#define STR_POLY3_1    "Poly3+1"
#define STR_POLYROUND  "Polycycl"
#define STR_POLY4_X    "Poly4/x"

//Menu strings
#define STR_MENU_SETTINGS     "SETTINGS"
#define STR_MENU_MIDIQUAD     "MidiQuad"
#define STR_MENU_MIDICHANNEL  "MidiChan."
#define STR_MENU_MIDICONFIG   "MidiConfig"
#define STR_MENU_RUN_MODE     "Run-Mode"
#define STR_MENU_ADJUSTMENT   "Adjustment"
#define STR_MENU_CLOCKTIME    "Clocktime"
#define STR_MENU_LOAD_SAVE    "Load/Save"
#define STR_MENU_GLIDE        "Glide"
#define STR_MENU_PANIC        "Panic"
#define STR_MENU_INIT         " -Init-"
#define STR_MENU_CONFIGNAME   "Cfg-Name "
#define STR_MENU_SHOW_PATCH   "Patchdata"
#define STR_MENU_SHOW_ASSIGN  "Assign CV"
#define STR_MENU_SHOW_GATE_ASSIGN  "AssignGate"
#define STR_MENU_SHOW_PRESET  "Presetdata"
#define STR_MENU_SHOW_PREASS  "Preassign"
#define STR_MENU_MIDI_TYPE    "MidiPortType:"
#define STR_MENU_MIDI_OUT     "Out "
#define STR_MENU_MIDI_THRU    "Thru"
#define STR_MENU_MIDI_TYPE_A  "A"
#define STR_MENU_MIDI_TYPE_B  "B"
#define STR_MENU_FAILED       "Failed"
#define STR_MENU_UNDEFIEND    "---"
#define STR_MENU_COLON        ":"
#define STR_MENU_COLON_SPACE  ": "
#define STR_MENU_SELECT       "SELECT"
#define STR_MENU_LOAD         "Load"
#define STR_MENU_LOADED       "Loaded"
#define STR_MENU_SAVE         "Save"
#define STR_MENU_SAVING       "Saving"
#define STR_MENU_DELETE       "Delete"
#define STR_MENU_DONE         "Done"
#define STR_MENU_RESET        "Reset"
#define STR_MENU_OFF          "<Off>"
#define STR_MENU_ON           "<On>"
#define STR_MENU_NOPRESET_WRITE "No Preset overwrite"
#define STR_MENU_WARNING      "!WARNING!"
#define STR_MENU_WRONG_CABLE  "Wrong Cabletype"
#define STR_MENU_ON_MIDI_OUT  "on Midi-Out"
#define STR_MENU_TRS_TYPE     "TRS required"
#define STR_MENU_HOLD_SELECT  "Hold Button to leave"
#define STR_MENU_PRESS_TWICE  "Press twice to leave"
#define STR_MENU_TURN_SELECT  "Turn it for changes"
#define STR_MENU_COPYRIGHT    "(c) ImoogDi"

// Patch-definitions
//   last patch-address (Patch0-Patch8): 10 + 9*47 -> 433 with internal+external EEPROM
const uint8_t MAX_PATCH_COUNTS = 9;  /**< max patch amount */
const uint8_t MAX_PRESET_COUNTS= 3;  /**< max preset amount */

class CCal;

/**
 * @class CMenu.
 * @brief The main class for MidiQuad menue handling.
 */
class CMenu : public Adafruit_SH1106G
{
  public:
    CMenu(uint16_t w, uint16_t h, TwoWire *twi, int16_t rst_pin = -1);
    ~CMenu(void);
    CRotaryEncoder rotaryencoder; /**< encoder-obj used for selection and changing */

    void begin(void);
    // Called whenever button is pushed
    void updateMenu();
    // Called whenever encoder is turned
    void updateSelection();
    /**
     * @brief Increments counter on encoder.up() and restarts display-timer.
     */
    void pos_up(void)     {
      if (rotaryencoder.up()) {
        _encoderPos++;
        _showDefaultDisplayTimer = millis();
        _waitfor_Timerexpire = true;
      }
    }
    /**
     * @brief Decrements counter on encoder.down() and restarts display-timer.
     */
    void pos_down(void) {
      if (rotaryencoder.down()) {
        _encoderPos--;
        _showDefaultDisplayTimer = millis();
        _waitfor_Timerexpire = true;
      }
    }
    /**
     * @brief Resets encoder-counter.
     */
    void pos_reset(void) {
      _encoderPos = 0;
      _encoderPosPrev = 0;
    }
    /**
     * @brief sets previous menu-state and updateSelection.
     */
    void SetPrevMenu(void) {
      _menu = _prev_menu;
      updateSelection();
      pos_reset();
    }
    /**
     * @brief Sets default menu-state and updateSelection.
     */
    void SetDefaultMenu(void) {
      _menu = MENU_DEFAULT;
      updateSelection();
    }
    /**
     * @brief Sets calibration menu-state and updateSelection.
     */
    void SetCalibrationMenu(void) {
      _menu = ADJUSTMENT;
      updateSelection();
    }
    void CheckDisplayTimeout(void);
    void InitDisplay(void);
    void check_midi_ports(void);
    /**
     * @brief returns maximal amount of storeable patches.
     * @return maximal amount of patches
     */
    uint8_t Max_patch_counts(void) { return _max_patch_counts; }

    void print_colline(const char * ,int16_t column=0, int16_t line=0, uint8_t textsize=TEXTSIZE_6x8);
    void print_colline(const uint8_t & bytevalue ,int16_t column=0, int16_t line=0,  uint8_t textsize=TEXTSIZE_6x8);
    void print_colline(const int16_t & intvalue , int16_t column, int16_t line,  uint8_t textsize=TEXTSIZE_6x8);
    void println_colline(const char * ,int16_t column=0, int16_t line=0, uint8_t textsize=TEXTSIZE_6x8);
    void println_colline(const uint8_t & bytevalue ,int16_t column=0, int16_t line=0,  uint8_t textsize=TEXTSIZE_6x8);
    void printVerticalLine(int16_t column=-1, uint8_t textsize=TEXTSIZE_6x8);

  private:
    unsigned char _encoderPos{0};
    unsigned char _encoderPosPrev{0};
    unsigned char _maxlines{0};
    unsigned char _maxcolumns{0};
    eMenu_t _menu{STARTUP};
    eMenu_t _prev_menu{MENU_DEFAULT};

    unsigned char _pitchBendChan{0};
    unsigned char _ccChan{0};
    unsigned char _buffer_char_index{0};

    char _strbuffer[20]={0};
    char _strPatchLabel[20]={0};
    menuctrl_t _menuctrl;

    unsigned char _mod(signed char a, signed char b);

    // eeprom handling (intern/extern)
    eep_at::Ce2p_AT _eeprom_int_ext;
    // flag indicating Adjustment true := running
    bool  _adjustment_running{false};
    // Flag indicating whether for running timer on Default-display show
    bool _waitfor_Timerexpire;
    unsigned long int _showDefaultDisplayTimer{0L};
    unsigned long int _showDisplayDetailTimer{0L};
    uint8_t _max_patch_counts{0};
    CCal * _pCalibration{NULL};
    CAssign _assign;
    CGateAssign _gateassign;

    void _defaultDisplay(void);
    void _UpdatedefaultDisplay(void);
    void _show_cfgdata(part_t & cfgdata, uint8_t cfg_index);
    void _show_cfgassign(part_t & cfgdata, uint8_t cfg_index);
    void _show_cfg_gateassign(part_t & cfgdata, uint8_t cfg_index);
    void _show_MidiChannels(part_t & cfgdata);
    void _show_Midicfg(void);
    void _set_MidiChannels(const uint8_t cv_nr=0, uint8_t midichannel = 0xFF);
    void _write_charselect_ruler(uint8_t encvalue, uint8_t columne);
    void _Wrong_cable_type(void);
    bool _GetLastActivePatchData(part_t & cfgdata);
    bool _GetLastActivePatchIndex(uint8_t & patchindex);
    bool _SetLastActivePatchIndex(uint8_t & patchindex);
    bool _GetMidiConfigData(uint8_t & MidiCfgdata);
    void _init_cfg(part_t &);
    void _clear_cfg(part_t &);
    void _get_calibration_data(void);
    void _set_assignment_CV_Outs(part_t &);
    void _set_assign_Gate_Outs(part_t & cfg_obj);

    uint8_t _Calc_max_patch_counts(void);

    void noCursor(void) {
      this->drawLine(this->getCursorX(), this->getCursorY(), this->getCursorX()+10, getCursorY(), SH110X_BLACK);
    }
    void cursor(void) {
      this->drawLine(this->getCursorX(), this->getCursorY(), this->getCursorX()+10, getCursorY(), SH110X_WHITE);
    }

    const char * _Mode2Str(const eRunMode_t runmode);
    const char * _Clockdiv2Str(const uint8_t clockdivider);
    const char * _MidiCfg2Str(const uint8_t eepromvalue, const uint8_t bitvalue);
    unsigned char _Encoder2ClockMapping(unsigned char value);
    unsigned char _Clock2EncoderMapping(unsigned char value);
             char _Encoder2ASCIIMapping(const unsigned char ENC_value);
             char _ASCII2EncoderMapping(const unsigned char ASCII_value);
    bool _IsCfgValid(Cfg::part_t & cfg);
    // EEPROM access
    bool _IsAnyPatchAvailable(void);
    bool _IsPatchAvailable(uint8_t patchindex);
    bool _ReadEEPROM_PatchData(uint8_t patchindex,  part_t & cfgdata);
    bool _WriteEEPROM_PatchData(uint8_t patchindex, const part_t & cfgdata);
    bool _ReadPROGMEM_PresetData(uint8_t presetindex, part_t & cfgdata);
    bool _DeletePatch(const uint8_t patchindex);
}; //end CMenu

/**
 * @brief  Preset-values stored in Flash used for MidiQuad.
 *  There are only three preset defined, cause on limited memory.
 */
const Cfg::part_t g_presets[] = {
 //12345678901
  "pMonoFirst", // patch_name
  1,            // run_mode 'MODE_MONO_FIRST'
  24,           // clock_div '1/4 Beat'
  0,            // portamento (Glide)
  1,1,1,1,      // midichannel 1
  // assignments are: CV_Out# 5 to velocity (1...4)
  // assignments are: CV_Out# 6 to volume
  //  MODE_VELOCITY,'0x0005' := assignment of CV_OUT#:5 to velocity
  //  MODE_VOLUME  ,'0x0060' := assignment of CV_OUT#:6 to volumne
  //  MODE_CC      ,'0x0700' := assignment of CC:1 to CV_OUT#:7
  //  MODE_CAft    ,'0x8000' := assignment of CAftertouch to CV_OUT#:8
  //  assignments are:
  //                      +-------:=  D (Column)
  //                      |+------:=  C (Column)
  //                      ||+-----:=  B (Column)
  //                      |||+----:=  A (Column)
  //                      ||||
  //                      vvvv
  CFG_MODE_VELOCITY,100,0x0005, // cv5_cv8[0].mode/value/assign(hex)
  CFG_MODE_VOLUME  ,100,0x0006, // cv5_cv8[1].mode/value/assign(hex)
  CFG_MODE_CC1     ,100,0x0007, // cv5_cv8[2].mode/value/assign(hex)
  CFG_MODE_CH_AFTER,100,0x0008, // cv5_cv8[3].mode/value/assign(hex)
  //                  +-------:=  Gate_OUT#:8
  //                  |+------:=  Gate_OUT#:7
  //                  ||+-----:=  Gate_OUT#:6
  //                  |||+----:=  Gate_OUT#:5
  //                  ||||
  //                  vvvv
  CFG_GATE_LFOG1   ,100, // gate5_gate8[0].mode/frequncy 10.0Hz(dez)
  CFG_NOGATE_LFO2  , 50, // gate5_gate8[1].mode/frequncy  5.0Hz(dez)
  CFG_GATE_OR      ,0x4321, // gate5_gate8[2].mode/assign(hex)
  CFG_GATE_EMPTY   ,0x4321, // gate5_gate8[3].mode/assign(hex)
 //12345678901
  "pDuo      ", // patch_name
  2,            // run_mode 'MODE_DUO'
  6,            // clock_div '1/16 Beat'
  0,            // portamento (Glide)
  1,1,1,1,      // midichannel 1 used for first and second channel
  // assignments are: CV_Out# 5 to velocity 1 & 3
  // assignments are: CV_Out# 6 to velocity 2 & 4
  //  MODE_VELOCITY,'0x6565' := assignment CV_OUT#5->velocity1&3 and CV_Out#6->velocity2&4
  //  MODE_LFO     ,'0x8000' := assignment of LFO  to CV_OUT#:8 (uni-polar:hw)
  //  MODE_CC      ,'0x0000' := Non assignment of CC:1 (uni-polar:hw) to Outputs
  //  MODE_CC_BIPOL,'0x0700' := assignment of CC:1 to CV_OUT#:7 (bi -polar:hw)
  //  assignments are:
  //                      +-------:=  D (Column)
  //                      |+------:=  C (Column)
  //                      ||+-----:=  B (Column)
  //                      |||+----:=  A (Column)
  //                      ||||
  //                      vvvv
  CFG_MODE_VELOCITY,100,0x6565, // cv5_cv8[0].mode/value/assign(hex)
  CFG_MODE_EXPRESS ,100,0x8000, // cv5_cv8[1].mode/value/assign(hex)
  CFG_MODE_CC1     ,100,0x0000, // cv5_cv8[2].mode/value/assign(hex)
  CFG_MODE_CH_AFTER,100,0x0700, // cv5_cv8[3].mode/value/assign(hex)
  //                  +-------:=  Gate_OUT#:8
  //                  |+------:=  Gate_OUT#:7
  //                  ||+-----:=  Gate_OUT#:6
  //                  |||+----:=  Gate_OUT#:5
  //                  ||||
  //                  vvvv
  CFG_GATE_LFOG1   ,100,    // gate5_gate8[0].mode/frequncy 10.0Hz(dez)
  CFG_GATE_OR      ,0x0021, // gate5_gate8[1].mode/assign(hex)
  CFG_GATE_OR      ,0x0043, // gate5_gate8[2].mode/assign(hex)
  CFG_GATE_XOR     ,0x4001, // gate5_gate8[3].mode/assign(hex)
 //12345678901
  "pPoly333_4", // patch_name
  3,            // run_mode 'MODE_POLY_3_4'
  6,            // clock_div '1/16 Beat'
  0,            // portamento (Glide)
  3,3,3,4,      // midichannel 3 for CV1...CV3 outputs, channel4 for CV4 only.
  // assignments are: CV_Out# 5...7 to velocity 1...3
  // assignment  is : CV_Out# 8 to LFO
  //  MODE_VELOCITY,'0x0765' := assignment CV_OUT#5...7 -> velocity 1...3
  //  MODE_LFO     ,'0x8000' := assignment of LFO  to CV_OUT#:8
  //  MODE_LFO_VCO ,'0x4321' := assignment of LFO to pitch VCOs#:4...1 (bi -polar:sw)
  //  MODE_CC      ,'0x0000' := No assignment of CC:1 to Outputs
  //  assignments are:
  //                      +-------:=  D (Column)
  //                      |+------:=  C (Column)
  //                      ||+-----:=  B (Column)
  //                      |||+----:=  A (Column)
  //                      ||||
  //                      vvvv
  CFG_MODE_VELOCITY,100,0x0765, // cv5_cv8[0].mode/value/assign(hex)
  CFG_MODE_EXPRESS ,100,0x0000, // cv5_cv8[1].mode/value/assign(hex)
  CFG_MODE_CC1_BI  ,100,0x8000, // cv5_cv8[2].mode/value/assign(hex)
  CFG_MODE_CH_AFTER,100,0x0000, // cv5_cv8[3].mode/value/assign(hex)
  //                  +-------:=  Gate_OUT#:8
  //                  |+------:=  Gate_OUT#:7
  //                  ||+-----:=  Gate_OUT#:6
  //                  |||+----:=  Gate_OUT#:5
  //                  ||||
  //                  vvvv
  CFG_GATE_LFOG1   ,100,    // gate5_gate8[2].mode/frequncy 10.0Hz(dez)
  CFG_GATE_OR      ,0x0321, // gate5_gate8[0].mode/assign(hex)
  CFG_GATE_OR      ,0x4321, // gate5_gate8[1].mode/assign(hex)
  CFG_GATE_XOR     ,0x4001, // gate5_gate8[3].mode/assign(hex)
};

} //end namespace QuadUI

#endif // end #ifndef QUADMENU_h
