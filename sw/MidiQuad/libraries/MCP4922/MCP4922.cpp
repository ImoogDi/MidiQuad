/**
 * @file    MCP4922.cpp
 * @author  ImoogDi
 * @brief   dac setup and write-handling for MidiQuad app.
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

#include <SPI.h>
#include "MCP4922.h"

namespace DAC {

/**
 * @class MCP4922.
 * @brief default constructor for MCP4922 class.
 */
MCP4922::MCP4922(void) {
}

/**
 * @class MCP4922.
 * @brief constructor for MCP4922 class.
 * @param [in ]   CS        Chipselect for DAC-device
 * @param [in ]   DAC_nr    DAC-number (0/1)
 * @param [in ]   gain      Gain x1(Gain1x) or x2(Gain2x)
 */
MCP4922::MCP4922(const uint8_t CS, const uint8_t DAC_nr, const uint8_t gain)
{
 _chipselect = CS;
 _DAC_nr = DAC_nr;
 _GAIN   = gain;

  pinMode(_chipselect,OUTPUT);
  digitalWrite(_chipselect,HIGH);
}

//************************************************************************

/**
 * @brief Set DAC Output to value.
 * @param [in ]   Value   to be set on DAC-Output
 * @return true on success, else false
 */
bool MCP4922::setValue(const int Value) {
  // check configuration, if not configured return false
  if (_chipselect == 255) return false;
  unsigned int command = _DAC_nr ? 0x9000 : 0x1000;

  command |= bool(_GAIN) ? 0x0000 : 0x2000;
  command |= (Value & 0x0FFF);

  digitalWrite(_chipselect,LOW);
  SPI.transfer(command>>8);
  SPI.transfer(command&0xFF);
  digitalWrite(_chipselect,HIGH);
  return true;
}

} // end namespace DAC
