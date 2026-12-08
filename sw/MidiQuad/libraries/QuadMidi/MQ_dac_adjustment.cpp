/**
 * @file    MQ_dac_adjustment.cpp
 * @author  ImoogDi
 * @brief   DAC adjustment-handling for MidiQuad app.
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

#include <MQ_dac_adjustment.h>
#include <MQ_calibration.h>
#include <QuadMidi.h>

namespace MQ_adjust {

  /**
    * Function that maps values using a multi-linear scale defined by equidistant
    * fixed points along the specified range. This is used to implement DACs calibration, and
    * it's adapted from Befaco MIDI Thing and Emilie Gillet's CVpal.
    */
  int16_t dac_correction(const uint8_t & midipitch , const uint8_t & CV_index) {
    uint16_t pitch = (midipitch > QuadMidi::MIDI_C0_value) ? midipitch - QuadMidi::MIDI_C0_value : 0;
    uint16_t segment = pitch / STEPS_PER_INTERVAL;
    segment = (segment > INTERVAL_AMOUNT - 1) ? (INTERVAL_AMOUNT - 1) : segment;
    int16_t lower_value;
    int16_t upper_value;
    switch (segment) {
      case  QuadUI::CALIB_SEL_CVx_0 :
        lower_value = gcalibration_data[CV_index].CV_0V;
        upper_value = gcalibration_data[CV_index].CV_2V;
      break;
      case  QuadUI::CALIB_SEL_CVx_1:
        lower_value = gcalibration_data[CV_index].CV_2V;
        upper_value = gcalibration_data[CV_index].CV_4V;
      break;
      case  QuadUI::CALIB_SEL_CVx_2:
        lower_value = gcalibration_data[CV_index].CV_4V;
        upper_value = gcalibration_data[CV_index].CV_6V;
      break;
      case  QuadUI::CALIB_SEL_CVx_3:
        lower_value = gcalibration_data[CV_index].CV_6V;
        upper_value = gcalibration_data[CV_index].CV_8V;
      break;
      default :
        lower_value = 0;
        upper_value = 0;
      break;
    }
    int16_t rtnvalue = lower_value;
    return rtnvalue += ((int16_t)(pitch-segment*STEPS_PER_INTERVAL) * (upper_value-lower_value) / (int16_t)STEPS_PER_INTERVAL);
  }

} //end namespace MQ_adjust

