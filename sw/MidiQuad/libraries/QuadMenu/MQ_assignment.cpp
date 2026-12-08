/**
 * @file    MQ_assignment.cpp
 * @author  ImoogDi
 * @brief   CV assignment handling for MidiQuad.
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

#include <MQ_assignment.h>
#include <QuadMenu.h>

namespace QuadUI {

/**
 * @brief constructor for CAssign class.
 */
CAssign::CAssign(void) : _run_loop(false), _step(ASSIGN_STEP_START) {
}

/**
 * @brief start of assignment-handling.
 * @param [in ]   pthis_menu  pointer to obj:QuadUI::CMenu
 * @warning       has to be called at first !
 */
void CAssign::begin(QuadUI::CMenu * pthis_menu) {
  if ((pthis_menu != NULL) && _step==ASSIGN_STEP_START) {
    _p_menu = pthis_menu;
    _step=ASSIGN_STEP_INIT;
    _updateMenu();
  }
}

/**
 * @brief running through menues until end of selection.
 * @param [in ]   loop  true for running through menues, else false
 */
void CAssign::loop(bool loop) {
  _run_loop = loop;
  CRotaryEncoder::Button_t bstate;
  _p_menu->rotaryencoder.ClearEncoder();
  _assign_ctrl.column=1;
  _assign_ctrl.row=1;
  _assign_ctrl.inverse=true;
  _step=ASSIGN_STEP_INIT;
  _updateMenu();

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
          _step = ASSIGN_STEP_END;
          this->_updateSelection();
          break;
        case CRotaryEncoder::Released:
          // nothing to do
          break;
        case CRotaryEncoder::Pushed:
          this->_updateMenu();
          break;
        case CRotaryEncoder::DoubleClicked:
          _step = ASSIGN_STEP_END;
          this->_updateSelection();
          break;
      }
    }
  }
}

/**
 * @brief update Menu, Called whenever button is pushed.
 */
void CAssign::_updateMenu(void) {
  switch (_step) {
    case ASSIGN_STEP_START :
    case ASSIGN_STEP_INIT :
      _prev_step = ASSIGN_STEP_INIT;
      _step = ASSIGN_STEP_SELECT_ROW_COLUMN;
    break;
    case ASSIGN_STEP_SELECT_ROW_COLUMN :
      _prev_step = ASSIGN_STEP_INIT;
      _step = ASSIGN_STEP_DATA_INPUT;
    break;
    case ASSIGN_STEP_DATA_INPUT :
      _prev_step = ASSIGN_STEP_DATA_INPUT;
      _step = ASSIGN_STEP_SELECT_ROW_COLUMN;
      _assign_ctrl.column = 1;
    break;
    default :
      _step = ASSIGN_STEP_END;
      _run_loop=false;
      return;
    break;
  } //end switch(_step)
  _updateSelection(); // Refresh screen
} //end updateMenu()

/**
 * @brief update selection, Called whenever encoder is turned or on startup.
 */
void CAssign::_updateSelection(void) {
  uint16_t assign_value=0;
  uint8_t  assign_type =CFG_MODE_NONE;
  switch (_step) {
    case ASSIGN_STEP_START :
    case ASSIGN_STEP_INIT :
    break;
    case ASSIGN_STEP_SELECT_ROW_COLUMN :
    {
      _assign_ctrl.inverse=true;
      if (_p_menu->rotaryencoder.up()) {
        _assign_ctrl.column++;
        if (_assign_ctrl.column > 6) _assign_ctrl.column=1;
      }
      if (_p_menu->rotaryencoder.down()) {
        _assign_ctrl.row++;
        if (_assign_ctrl.row > ASSIGN_OUT_AMOUNT) _assign_ctrl.row=1;
      }
      _displayData();
    } //end ASSIGN_STEP_DATA_INPUT
    break;
    case ASSIGN_STEP_DATA_INPUT:
    {
      //// Type input
      if (_assign_ctrl.column == 1) {
        assign_type = Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].mode;
        if (_p_menu->rotaryencoder.up())   {
          assign_type++;
          if (assign_type >= CFG_MODE_MAX) assign_type = CFG_MODE_VELOCITY;
          Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].mode = (emode_t)assign_type;
          // force assignment to CV7- and CV8-Out for +- (bi)-modes
          if ((assign_type == CFG_MODE_CC1_BI)or(assign_type == CFG_MODE_CH_AFT_BI)) {
            Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].assign = 0x8700;
          }
        }
        if (_p_menu->rotaryencoder.down()) {
          assign_type--;
          if (assign_type < CFG_MODE_VELOCITY) assign_type = CFG_MODE_MAX-1;
          Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].mode = (emode_t)assign_type;
          // force assignment to CV7- and CV8-Out for +- (bi)-modes
          if ((assign_type == CFG_MODE_CC1_BI)or(assign_type == CFG_MODE_CH_AFT_BI)) {
            Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].assign = 0x8700;
          }
        }
      } else {
        _p_menu->setTextColor(SH110X_WHITE);
      }
      //// Value input
      if (_assign_ctrl.column == 2) {
        if (_p_menu->rotaryencoder.up())   {
          Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].value++;
          if(Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].value > 127) {
            Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].value = 127;
          }
        }
        if (_p_menu->rotaryencoder.down()) {
          if(Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].value) {
            Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].value--;
          }
        }
      } else {
        _p_menu->setTextColor(SH110X_WHITE);
      }
      //// assignment input
      if (_assign_ctrl.column > 2) {
        uint16_t assign_digit;
        uint16_t assign_mask=0xF;
        uint8_t shift_factor=0;

        switch (_assign_ctrl.column) {
          // Array-Index | Column
          case 3: // 0   | 3
          case 4: // 1   | 4
          case 5: // 2   | 5
          case 6: // 3   | 6:max column
            assign_type = Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].mode;
            // Array-index (shift_factor) := current-column - 3
            shift_factor = (_assign_ctrl.column - 3)*4;
            assign_value = Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].assign;
            assign_digit = ((assign_value >> shift_factor) & 0xF);
            if (assign_digit < ASSIGN_5) assign_digit = ASSIGN_5;
            if ((assign_type == CFG_MODE_CC1_BI)or(assign_type == CFG_MODE_CH_AFT_BI)) {
              if (assign_digit < ASSIGN_7) assign_digit = ASSIGN_7;
            }
            if (_p_menu->rotaryencoder.up())   {
              assign_digit++;
              if (assign_digit > ASSIGN_NONE) {
                assign_digit = ASSIGN_5;
                if ((assign_type == CFG_MODE_CC1_BI)or(assign_type == CFG_MODE_CH_AFT_BI)) {
                  // force assignment-value for +/-(bi)-modes to CV7-Out
                  assign_digit = ASSIGN_7;
                }
              }
            }
            if (_p_menu->rotaryencoder.down()) {
              assign_digit--;
              if (assign_digit < ASSIGN_5) assign_digit = ASSIGN_NONE;
              if ((assign_type == CFG_MODE_CC1_BI)or(assign_type == CFG_MODE_CH_AFT_BI)) {
                if (assign_digit < ASSIGN_7) assign_digit = ASSIGN_NONE;
              }
            }
            assign_digit <<= shift_factor;
            assign_mask  <<= shift_factor;
            assign_value = (Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].assign & (uint16_t)~assign_mask) + assign_digit;
            Current_Part_cfg.cv5_cv8[_assign_ctrl.row - 1].assign = assign_value;
          break;
          default:
            _p_menu->setTextColor(SH110X_WHITE);
          break;
        }
      } //end if()
      _displayData();
    } //end ASSIGN_STEP_DATA_INPUT
    break;
    case ASSIGN_STEP_END :
      _step=ASSIGN_STEP_SELECT_ROW_COLUMN;
      _run_loop=false;
    break;
    default :
    break;
  } //end switch (_step)
} //end updateSelection()

/**
 * @brief displays assignment data for CV5...CV8.
 */
void CAssign::_displayData(void) {
  _p_menu->clearDisplay();
  this->show_AssignedCVs(Current_Part_cfg);
  _p_menu->setTextColor(SH110X_WHITE);
  _p_menu->display();
}

/**
 * @brief shows details on assigned data CV5...CV8.
 * @param [in ]   cfgdata  reference to current configurationdata
 */
void CAssign::show_AssignedCVs(Cfg::part_t & cfgdata) {
  if(_run_loop) {
  // start printing on first line for 'cylic assignment selection'
  _p_menu->print_colline("AS",0,0); _p_menu->printVerticalLine();
  } else {
    _assign_ctrl.inverse=false;
  // start printing on third line for 'display assignmant data'
  _p_menu->print_colline("AS",0,2); _p_menu->printVerticalLine();
  }
  bool inverse=false;
  _p_menu->print("Type"); _p_menu->printVerticalLine();
  _p_menu->print("Valu"); _p_menu->printVerticalLine();
  _p_menu->println(" A B C D");
  for (uint8_t assign_index=0; assign_index < Cfg::ASSIGN_OUT_AMOUNT; assign_index++) {
    _p_menu->printf(" %d",assign_index+1); _p_menu->printVerticalLine();
    if (((_assign_ctrl.row-1) == assign_index) && _assign_ctrl.inverse) {
      inverse=true;
    }
    if ((_assign_ctrl.column==1) && inverse) {
      _p_menu->setTextColor(SH110X_BLACK, SH110X_WHITE);
      inverse=false;
    }
    switch(cfgdata.cv5_cv8[assign_index].mode) {
      case  Cfg::CFG_MODE_VELOCITY:
        _p_menu->print("Vel ");
      break;
      case  Cfg::CFG_MODE_CC1:
        _p_menu->print("CC1 ");
      break;
      case  Cfg::CFG_MODE_CC1_BI:
        _p_menu->print("CC1-");
      break;
      case  Cfg::CFG_MODE_CH_AFTER :
        _p_menu->print("CAt ");
      break;
      case  Cfg::CFG_MODE_CH_AFT_BI :
        _p_menu->print("CAt-");
      break;
      case  Cfg::CFG_MODE_VOLUME :
        _p_menu->print("Vol ");
      break;
      case Cfg::CFG_MODE_EXPRESS :
        _p_menu->print("Expr");
      break;
      default  :
        _p_menu->print("    ");
        _assign_ctrl.inverse=false;
        _p_menu->setTextColor(SH110X_WHITE);
        inverse=false;
      break;
    }
    _p_menu->setTextColor(SH110X_WHITE);
    _p_menu->printVerticalLine();
    if ((_assign_ctrl.column==2) && inverse) {
      _p_menu->setTextColor(SH110X_BLACK, SH110X_WHITE);
      inverse=false;
    }
    _p_menu->printf("%3d", cfgdata.cv5_cv8[assign_index].value);
    _p_menu->setTextColor(SH110X_WHITE);
    switch(cfgdata.cv5_cv8[assign_index].mode) {
      case Cfg::CFG_MODE_VELOCITY :
      case Cfg::CFG_MODE_EXPRESS :
      case Cfg::CFG_MODE_CC1 :
      case Cfg::CFG_MODE_CC1_BI :
      case Cfg::CFG_MODE_CH_AFTER :
      case Cfg::CFG_MODE_CH_AFT_BI :
      case Cfg::CFG_MODE_VOLUME :
        _p_menu->print("%"); _p_menu->printVerticalLine();
      break;
      default:
        _p_menu->print(" "); _p_menu->printVerticalLine();
      break;
    }
    uint16_t assign_value = cfgdata.cv5_cv8[assign_index].assign;
    uint8_t nibble=0;
    for (uint8_t assign_nibble=0; assign_nibble < Cfg::ASSIGN_NIBBLE_AMOUNT; assign_nibble++) {
      nibble=(assign_value & 0xF);
      if (((_assign_ctrl.column - 3) == assign_nibble) && inverse) {
        _p_menu->setTextColor(SH110X_BLACK, SH110X_WHITE);
        inverse=false;
      }
      if ((nibble >= ASSIGN_5) && (nibble < ASSIGN_NONE)) _p_menu->printf("%2d",nibble); else _p_menu->printf(" .");
      assign_value >>= 4;
      _p_menu->setTextColor(SH110X_WHITE);
    }
    _p_menu->println();
  }

  if(_run_loop) {
    _p_menu->print_colline(STR_MENU_TURN_SELECT,0,6);
    _p_menu->print_colline(STR_MENU_PRESS_TWICE,0,7);
  }
  _p_menu->display();
}

} //end namespace QuadUI

