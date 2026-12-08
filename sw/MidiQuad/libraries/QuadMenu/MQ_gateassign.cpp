/**
 * @file    MQ_gateassign.cpp
 * @author  ImoogDi
 * @brief   Gate assignment handling for MidiQuad.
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

#include <MQ_gateassign.h>
#include <QuadMenu.h>

namespace QuadUI {

/**
 * @brief constructor for CGateAssign class.
 */
CGateAssign::CGateAssign(void) : _run_loop(false), _step(GATE_ASSIGN_STEP_START) {
}

/**
 * @brief start of gate assignment-handling.
 * @param [in ]   pthis_menu  pointer to obj:QuadUI::CMenu
 * @warning       has to be called at first !
 */
void CGateAssign::begin(QuadUI::CMenu * pthis_menu) {
  if ((pthis_menu != NULL) && _step==GATE_ASSIGN_STEP_START) {
    _p_menu = pthis_menu;
    _step=GATE_ASSIGN_STEP_INIT;
    _updateMenu();
  }
}

/**
 * @brief running through menues until end of selection.
 * @param [in ]   loop  true for running through menues, else false
 */
void CGateAssign::loop(bool loop) {
  _run_loop = loop;
  CRotaryEncoder::Button_t bstate;
  _p_menu->rotaryencoder.ClearEncoder();
  _assign_ctrl.column=1;
  _assign_ctrl.row=1;
  _assign_ctrl.inverse=true;
  _step=GATE_ASSIGN_STEP_INIT;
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
          _step = GATE_ASSIGN_STEP_END;
          this->_updateSelection();
          break;
        case CRotaryEncoder::Released:
          // nothing to do
          break;
        case CRotaryEncoder::Pushed:
          this->_updateMenu();
          break;
        case CRotaryEncoder::DoubleClicked:
          _step = GATE_ASSIGN_STEP_END;
          this->_updateSelection();
          break;
      }
    }
  }
}

/**
 * @brief update Menu, Called whenever button is pushed.
 */
void CGateAssign::_updateMenu() {
  switch (_step) {
    case GATE_ASSIGN_STEP_START :
    case GATE_ASSIGN_STEP_INIT :
      _prev_step = GATE_ASSIGN_STEP_INIT;
      _step = GATE_ASSIGN_STEP_SELECT_ROW_COLUMN;
    break;
    case GATE_ASSIGN_STEP_SELECT_ROW_COLUMN :
      _prev_step = GATE_ASSIGN_STEP_INIT;
      _step = GATE_ASSIGN_STEP_DATA_INPUT;
    break;
    case GATE_ASSIGN_STEP_DATA_INPUT :
      _prev_step = GATE_ASSIGN_STEP_DATA_INPUT;
      _step = GATE_ASSIGN_STEP_SELECT_ROW_COLUMN;
      _assign_ctrl.column = 1;
    break;
    default :
      _step = GATE_ASSIGN_STEP_END;
      _run_loop=false;
      return;
    break;
  } //end switch(_step)
  _updateSelection(); // Refresh screen
} //end updateMenu()

/**
 * @brief update selection, Called whenever encoder is turned or on startup.
 */
void CGateAssign::_updateSelection() {
  uint16_t assign_value=0;
  uint8_t  _gatetype = Cfg::CFG_GATE_NONE;
  switch (_step) {
    case GATE_ASSIGN_STEP_START :
    case GATE_ASSIGN_STEP_INIT :
    break;
    case GATE_ASSIGN_STEP_SELECT_ROW_COLUMN :
    {
      _assign_ctrl.inverse=true;
      _gatetype = Current_Part_cfg.gate5_gate8[_assign_ctrl.row - 1].gatetype;
      if (_p_menu->rotaryencoder.up()) {
        _assign_ctrl.column++;
        switch (_gatetype) {
          case Cfg::CFG_GATE_EMPTY :
            _assign_ctrl.column=1;
          break;
          default  :
            if (_assign_ctrl.column > 5) _assign_ctrl.column=1;
          break;
        }
      }
      if (_p_menu->rotaryencoder.down()) {
        _assign_ctrl.row++;
        if (_gatetype == Cfg::CFG_GATE_EMPTY) {
          _assign_ctrl.column=1;
        }
        if (_assign_ctrl.row > ASSIGN_OUT_AMOUNT) _assign_ctrl.row=1;
      }
      _displayData();
    } //end GATE_ASSIGN_STEP_DATA_INPUT
    break;
    case GATE_ASSIGN_STEP_DATA_INPUT:
    {
      //// Type input
      _gatetype = Current_Part_cfg.gate5_gate8[_assign_ctrl.row - 1].gatetype;
      if (_assign_ctrl.column == 1) {
        if (_p_menu->rotaryencoder.up())   {
          _gatetype++;
          // checking LFx1&2, only selectable for Gate5(AS1) )and Gate6(AS2)
          switch(_assign_ctrl.row) {
            case 1 :
              if ((_gatetype==CFG_NOGATE_LFO2)or(_gatetype==CFG_GATE_LFOG2)) _gatetype++;
            break;
            case 2 :
              if ((_gatetype==CFG_NOGATE_LFO1)or(_gatetype==CFG_GATE_LFOG1))  _gatetype++;
            break;
            case 3 :
              //no break
            case 4 :
              if ((_gatetype>=CFG_NOGATE_LFO1)and(_gatetype<=CFG_GATE_LFOG2))  _gatetype = CFG_GATE_LFOG2+1;
            break;
            default:
            break;
          }
          if (_gatetype >= CFG_GATE_MAX) _gatetype = CFG_GATE_EMPTY;
          Current_Part_cfg.gate5_gate8[_assign_ctrl.row - 1].gatetype = (egateass_t)_gatetype;
        }
        if (_p_menu->rotaryencoder.down()) {
          _gatetype--;
          // checking LFx1&2, only selectable for Gate5(AS1) )and Gate6(AS2)
          switch(_assign_ctrl.row) {
            case 1 :
              if ((_gatetype==CFG_NOGATE_LFO2)or(_gatetype==CFG_GATE_LFOG2)) _gatetype--;
            break;
            case 2 :
              if ((_gatetype==CFG_NOGATE_LFO1)or(_gatetype==CFG_GATE_LFOG1))  _gatetype--;
            break;
            case 3 :
              //no break
            case 4 :
              if ((_gatetype>=CFG_NOGATE_LFO1)and(_gatetype<=CFG_GATE_LFOG2)) _gatetype = CFG_NOGATE_LFO1-1;
            break;
            default:
            break;
          }
          if (_gatetype < CFG_GATE_EMPTY) _gatetype = CFG_GATE_MAX-1;
          Current_Part_cfg.gate5_gate8[_assign_ctrl.row - 1].gatetype = (egateass_t)_gatetype;
        }
      } else {
        _p_menu->setTextColor(SH110X_WHITE);
      }
      //// assignment input
      if (_assign_ctrl.column > 1) {
        uint16_t assign_digit;
        uint16_t assign_mask=0xF;
        uint8_t shift_factor=0;
        uint8_t copy_value=_assign_ctrl.row;
        switch (_assign_ctrl.column) {
          // Array-Index | Column
          case 2: // 0   | 2
          case 3: // 1   | 3
          case 4: // 2   | 4
          case 5: // 3   | 5:max column
            switch(_gatetype) {
              case CFG_NOGATE_LFO1:
              case CFG_NOGATE_LFO2:
              case CFG_GATE_LFOG1 :
              case CFG_GATE_LFOG2 :
                // dezimal value for LFO's
                assign_value = Current_Part_cfg.gate5_gate8[_assign_ctrl.row - 1].gateIn_assign_hex;
                if (_p_menu->rotaryencoder.up())   {
                  assign_value++;
                  if (assign_value > 2000) assign_value = 2000;
                }
                if (_p_menu->rotaryencoder.down()) {
                  (assign_value > 1) ? assign_value-- : assign_value = 1;
                }
                Current_Part_cfg.gate5_gate8[_assign_ctrl.row - 1].gateIn_assign_hex = assign_value;
              break;
              default :
                // Array-index (shift_factor) := current-column - 2
                shift_factor = (_assign_ctrl.column - 2)*4;
                assign_value = Current_Part_cfg.gate5_gate8[_assign_ctrl.row - 1].gateIn_assign_hex;
                assign_digit = ((assign_value >> shift_factor) & 0xF);
                if (_p_menu->rotaryencoder.up())   {
                  assign_digit++;
                  if (assign_digit > ASSIGN_4) assign_digit = 0;
                }
                if (_p_menu->rotaryencoder.down()) {
                  (assign_digit > 0) ? assign_digit-- : assign_digit = ASSIGN_4;
                }
                assign_digit <<= shift_factor;
                assign_mask  <<= shift_factor;
                assign_value = (Current_Part_cfg.gate5_gate8[_assign_ctrl.row - 1].gateIn_assign_hex & (uint16_t)~assign_mask) + assign_digit;
                Current_Part_cfg.gate5_gate8[_assign_ctrl.row - 1].gateIn_assign_hex = assign_value;
              break;
            }
          break;
          default:
            _p_menu->setTextColor(SH110X_WHITE);
          break;
        }
      } //end if()
      _displayData();
    } //end GATE_ASSIGN_STEP_DATA_INPUT
    break;
    case GATE_ASSIGN_STEP_END :
      _step=GATE_ASSIGN_STEP_SELECT_ROW_COLUMN;
      _run_loop=false;
    break;
    default :
    break;
  } //end switch (_step)
} //end updateSelection()


/**
 * @brief displays assignment data for Gate5...Gate8.
 */
void CGateAssign::_displayData(void) {
  _p_menu->clearDisplay();
  this->show_AssignedGates(Current_Part_cfg);
  _p_menu->setTextColor(SH110X_WHITE);
  _p_menu->display();
}

/**
 * @brief shows details on assigned data Gate5...Gate8.
 * @param [in ]   cfgdata  reference to current configurationdata
 */
void CGateAssign::show_AssignedGates(Cfg::part_t & cfgdata) {
  if(_run_loop) {
    // start printing on first line for 'cylic assignment selection'
    _p_menu->print_colline("AS",0,0);
    _p_menu->printVerticalLine(2, TEXTSIZE_6x8);
  } else {
    _assign_ctrl.inverse=false;
    // start printing on third line for 'display assignmant data'
    _p_menu->print_colline("AS",0,2);
    _p_menu->printVerticalLine(2, TEXTSIZE_6x8);
  }
  bool inverse=false;
  _p_menu->print("Type");  _p_menu->printVerticalLine(7, TEXTSIZE_6x8);
  _p_menu->print("ValuI"); _p_menu->printVerticalLine(13, TEXTSIZE_6x8);
  _p_menu->println("GateO");
  for (uint8_t assign_index=0; assign_index < Cfg::ASSIGN_OUT_AMOUNT; assign_index++) {
    _p_menu->printf(" %d",assign_index+1); _p_menu->printVerticalLine();
    if (((_assign_ctrl.row-1) == assign_index) && _assign_ctrl.inverse) {
      inverse=true;
    }
    if ((_assign_ctrl.column==1) && inverse) {
      _p_menu->setTextColor(SH110X_BLACK, SH110X_WHITE);
      inverse=false;
    }
    switch(cfgdata.gate5_gate8[assign_index].gatetype) {
      case  Cfg::CFG_GATE_OR:
        _p_menu->print("OR");
      break;
      case  Cfg::CFG_GATE_XOR:
        _p_menu->print("XOR");
      break;
      case  Cfg::CFG_GATE_AND :
        _p_menu->print("AND");
      break;
      case  Cfg::CFG_GATE_EMPTY :
        _p_menu->print(" --");
      break;
      case  Cfg::CFG_NOGATE_LFO1 :
        _p_menu->print("LFO1");
      break;
      case  Cfg::CFG_NOGATE_LFO2 :
        _p_menu->print("LFO2");
      break;
      case  Cfg::CFG_GATE_LFOG1 :
        _p_menu->print("LFG1");
      break;
      case  Cfg::CFG_GATE_LFOG2 :
        _p_menu->print("LFG2");
      break;
      default  :
        _p_menu->print("    ");
        _assign_ctrl.inverse=false;
        _p_menu->setTextColor(SH110X_WHITE);
        inverse=false;
      break;
    }
    _p_menu->setTextColor(SH110X_WHITE);
    _p_menu->printVerticalLine(7, TEXTSIZE_6x8);
    if ((_assign_ctrl.column==2) && inverse) {
      _p_menu->setTextColor(SH110X_BLACK, SH110X_WHITE);
      inverse=false;
    }
    uint16_t assign_value = cfgdata.gate5_gate8[assign_index].gateIn_assign_hex;
    uint8_t nibble=0;
    uint8_t fraction;
    switch(cfgdata.gate5_gate8[assign_index].gatetype) {
      case CFG_NOGATE_LFO1 :
      case CFG_NOGATE_LFO2 :
      case CFG_GATE_LFOG1 :
      case CFG_GATE_LFOG2 :
        fraction = assign_value/10;
        if(assign_value<1000) _p_menu->print(" ");
        if(assign_value<100) _p_menu->print(" ");
        _p_menu->printf("%d",fraction);
        _p_menu->printf(".");
        _p_menu->printf("%d",(assign_value-fraction*10));
        _p_menu->setTextColor(SH110X_WHITE);
      break;
      default :
        _p_menu->print(" ");
        for (uint8_t assign_nibble=0; assign_nibble < Cfg::ASSIGN_NIBBLE_AMOUNT; assign_nibble++) {
          nibble=(assign_value & 0xF);
          switch (cfgdata.gate5_gate8[assign_index].gatetype) {
            case Cfg::CFG_GATE_EMPTY :
              _p_menu->printf(" ");
              continue;
            break;
            default  :
              if (((_assign_ctrl.column - 2) == assign_nibble) && inverse) {
                _p_menu->setTextColor(SH110X_BLACK, SH110X_WHITE);
                inverse=false;
              }
              if ((nibble >= ASSIGN_1) && (nibble < ASSIGN_5)) _p_menu->printf("%d",nibble); else _p_menu->printf(".");
              assign_value >>= 4;
            break;
          }
          _p_menu->setTextColor(SH110X_WHITE);
        }
      break;
    }
    _p_menu->printVerticalLine(13, TEXTSIZE_6x8);
    _p_menu->printf(" %d", assign_index + ASSIGN_5);
    _p_menu->println();
  }

  if(_run_loop) {
    _p_menu->print_colline(STR_MENU_TURN_SELECT,0,6);
    _p_menu->print_colline(STR_MENU_PRESS_TWICE,0,7);
  }
  _p_menu->display();
}


} //end namespace QuadUI

