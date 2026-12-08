/**
 * @file    MQ_assignment.h
 * @author  ImoogDi
 * @brief   declaration-file for 'MQ_assignment.cpp'.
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

#ifndef MQ_ASSIGNMENT_h
#define MQ_ASSIGNMENT_h 1


#include <QuadCfg.h>

namespace QuadUI {

class CMenu;

/**
 * @enum eassign_step_t
 * @brief Statemachine steps for assignment.
 */
typedef enum : uint8_t {
  ASSIGN_STEP_START,            /**< Step:0 */
  ASSIGN_STEP_INIT,             /**< Step:1 */
  ASSIGN_STEP_SELECT_ROW_COLUMN,/**< Step:2 */
  ASSIGN_STEP_DATA_INPUT,       /**< Step:3 */
  ASSIGN_STEP_END               /**< Step:end */
} eassign_step_t;

/**
 * @class CAssign.
 * @brief Assignment class for CV5...CV8 handling.
 */
class CAssign
{
  public:
    CAssign(void);
    ~CAssign(void) { }
    void begin(QuadUI::CMenu * pthis_menu=NULL);
    void show_AssignedCVs(Cfg::part_t & cfgdata);
    void loop(bool loop=true);

  private:
    CMenu * _p_menu{NULL};
    eassign_step_t _step{ASSIGN_STEP_START};
    eassign_step_t _prev_step{ASSIGN_STEP_START};
    Cfg::assign_ctrl_t _assign_ctrl;

    bool _run_loop{false};

    //////////// private funcitons ////////////
    // Called whenever button is pushed
    void _updateMenu(void);
    // Called whenever encoder is turned
    void _updateSelection(void);
    void _SetPrevMenu(void) {
      _step = _prev_step;
      _updateSelection();
    }
    void _displayData(void);
};

} //end namespace QuadUI


#endif //end MQ_ASSIGNMENT_h
