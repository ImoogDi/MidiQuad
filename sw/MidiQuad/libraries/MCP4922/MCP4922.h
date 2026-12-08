/**
 * @file    MCP4922.h
 * @author  ImoogDi
 * @brief   declaration-file for 'MCP4922.cpp'.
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

#ifndef MCP4922_h
#define MCP4922_h

#if defined(ARDUINO) && ARDUINO >= 100
#include "Arduino.h"
#else
#include "WProgram.h"
#endif

namespace DAC {

const uint8_t DAC_A = 0;  /**< DAC number A  */
const uint8_t DAC_B = 1;  /**< DAC number B  */
const uint8_t Gain2x = 0; /**< DAC Gain 2x   */
const uint8_t Gain1x = 1; /**< DAC Gain 1x   */

/**
 * @class MCP4922.
 * @brief used for DAC-handling.
 */
class MCP4922
{
  public:
    MCP4922(void);
    /**
     * @brief constructor for MCP4922 class.
     * @param [in ]   CS        Chipselect for DAC-device
     * @param [in ]   DAC_nr    DAC-number (0/1)
     * @param [in ]   gain      Gain, default=x1(Gain1x)
     */
    MCP4922(const uint8_t CS, const uint8_t DAC_nr, const uint8_t gain = DAC::Gain1x);

    /**
     * @brief Set Chipselect pin-number for the DAC.
     * @param [in ]   cs    Chipselect-Pin
     */
    void setchipselect(const uint8_t cs) { _chipselect = cs; }

    /**
     * @brief Set DAC-number (0/1) for the used DAC.
     * @param [in ]   dac_nr    DAC number to be set
     */
    void setdac_nr(const uint8_t dac_nr) { _DAC_nr = dac_nr; }

    /**
     * @brief Set gain (x1/x2) for the DAC.
     * @param [in ]   bgain    Gain x1(Gain1x) or x2(Gain2x)
     */
    void setGain(const uint8_t bgain) { _GAIN = bgain; }
    bool setValue(const int Value);

  private:
    uint8_t _chipselect{255};
    uint8_t _DAC_nr{DAC::DAC_A};
    uint8_t _GAIN{DAC::Gain1x};
};

} // end namespace DAC
#endif
