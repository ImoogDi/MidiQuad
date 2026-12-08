/**
 * @file    MQ_gateassign.h
 * @author  ImoogDi
 * @brief   declaration-file for 'MQ_gateassign.cpp'.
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

#ifndef MQ_GATEASSIGN_h
#define MQ_GATEASSIGN_h 1


#include <QuadCfg.h>

namespace QuadUI {

class CMenu;

/**
 * @enum egateassign_step_t
 * @brief Statemachine steps for gate-assignment.
 */
typedef enum : uint8_t {
  GATE_ASSIGN_STEP_START,            /**< Step:0 */
  GATE_ASSIGN_STEP_INIT,             /**< Step:1 */
  GATE_ASSIGN_STEP_SELECT_ROW_COLUMN,/**< Step:2 */
  GATE_ASSIGN_STEP_DATA_INPUT,       /**< Step:3 */
  GATE_ASSIGN_STEP_END               /**< Step:end */
} egateassign_step_t;

/**
 * @class CGateAssign.
 * @brief Gate Assignment class for Gate5...Gate8 handling.
 */
class CGateAssign
{
  public:
    CGateAssign(void);
    ~CGateAssign(void) { }
    void begin(QuadUI::CMenu * pthis_menu=NULL);
    void show_AssignedGates(Cfg::part_t & cfgdata);
    void loop(bool loop=true);

  private:
    CMenu * _p_menu{NULL};
    egateassign_step_t _step{GATE_ASSIGN_STEP_START};
    egateassign_step_t _prev_step{GATE_ASSIGN_STEP_START};
    Cfg::assign_ctrl_t _assign_ctrl;

    bool _run_loop{false};

    //////////// private funcitons ////////////

    // Called whenever button is pushed
    void _updateMenu();
    // Called whenever encoder is turned
    void _updateSelection();
    void _SetPrevMenu(void) {
      _step = _prev_step;
      _updateSelection();
    }
    void _displayData(void);
};

} //end namespace QuadUI


#endif //end MQ_GATEASSIGN_h
