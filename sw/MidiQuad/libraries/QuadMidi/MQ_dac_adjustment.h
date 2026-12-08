/**
 * @file    MQ_dac_adjustment.h
 * @author  ImoogDi
 * @brief   declaration-file for 'MQ_dac_adjustment.cpp'.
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

#ifndef MQ_DAC_ADJUSTMENT_h
#define MQ_DAC_ADJUSTMENT_h 1

#include <QuadCfg.h>

namespace MQ_adjust {

  const uint8_t INTERVAL_AMOUNT = 4;      /**< amount of segments */
  const uint8_t STEPS_PER_INTERVAL = 24;  /**<  2(octaves)*12(midivalues) */

  int16_t dac_correction(const uint8_t & midipitch , const uint8_t & CV_index);

} //end namespace MQ_adjust

#endif //end MQ_DAC_ADJUSTMENT_h
