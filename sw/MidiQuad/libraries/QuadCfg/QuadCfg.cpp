/**
 * @file    QuadCfg.cpp
 * @author  ImoogDi
 * @brief   Configuration-handling for MidiQuad app.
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

#include <QuadCfg.h>

namespace Cfg {
  part_t Current_Part_cfg;    /**< global used config.data for exchange between QuadMenu and QuadMidi */
  bool gdata_update_Semaphore = false;  /**< Semaphore used before writing to 'Current_Part_cfg' */

  bool gcalibration_valid = false;  /**< valid flag for calibrationdata  */
  CArray_Nsize< calibdata_t, CV_OUT_AMOUNT >  gcalibration_data;  /**< calibration-data used in QuadMidi DAC-setup */

  CArray_Nsize< Cassign_config *, ASSIGN_OUT_AMOUNT >  gp_assign_objs;  /**< Assign object pointer-array for CV5...CV8 */

  Cassign_Gate_config  g_assign_gates;  /**< gate-Assign object array for Gate5...Gate8 */

  /**
   * @brief Creates checksum (CRC16) for length data.
   *   this is used to validate calibration-data
   * @param [in ]   data    pointer to data
   * @param [in ]   length  length of data (Bytes)
   * @return checksum of data
   */
  uint16_t make_checksum(const uint8_t * data, size_t length) {
    uint16_t checksum = 0;
    const uint8_t *pdata = data;
    while (length--) {
      checksum += *pdata++;
    }
    return checksum ^ 0xffff;
  }

  uint8_t Cassign_CV::obj_amount=0;  /**< Preset obj-counter */

  /**
   * @brief constructor for Cassign_CV class
   */
  Cassign_CV::Cassign_CV(void) {
    for (uint8_t as_cv_out_nr=0; as_cv_out_nr < ASSIGN_OUT_AMOUNT; as_cv_out_nr++) {
      _dac_as_cvout[as_cv_out_nr].setdac_nr(DAC::DAC_B);
      _dac_as_cvout[as_cv_out_nr].setGain(DAC::Gain1x);
      switch (as_cv_out_nr) {
        case ASSIGN_CV5_Out :
          _dac_as_cvout[as_cv_out_nr].setchipselect(QuadSet::D8_CS1);
        break;
        case ASSIGN_CV6_Out :
          _dac_as_cvout[as_cv_out_nr].setchipselect(QuadSet::D9_CS2);
        break;
        case ASSIGN_CV7_Out :
          _dac_as_cvout[as_cv_out_nr].setchipselect(QuadSet::D10_CS3);
        break;
        case ASSIGN_CV8_Out :
          _dac_as_cvout[as_cv_out_nr].setchipselect(QuadSet::D2_CS4);
        break;
        default  :
        break;
      } // end switch()
    } //end for()
    Cassign_CV::obj_amount++;
  }

  /**
   * @brief Setup all HW-offsets for assigned CV-Outs.
   * @param [in ]   OnFlag  true if offset:ON else false
   * @return true if any CV-Out was assigned, else false
   */
  bool Cassign_config::setupAllAssigned_CV_HW_Offsets(bool OnFlag) {
    uint8_t rtncounter=0;
    for (uint8_t as_nibble=0; as_nibble < ASSIGN_NIBBLE_AMOUNT; as_nibble++) {
      eassign_CV_out_t  CV_Out = GetAssignedCV_Out(static_cast<eassign_nibble_t>(as_nibble));
      switch (CV_Out) {
        case ASSIGN_CV7_Out :
          if(OnFlag) {
            digitalWriteFast(QuadSet::CV_OUT_OFFSET_1, LOW);
            if(rtncounter < 4) rtncounter++;
          } else {
            digitalWriteFast(QuadSet::CV_OUT_OFFSET_1, HIGH);
            if(rtncounter) rtncounter--;
          }
        break;
        case ASSIGN_CV8_Out :
          if(OnFlag) {
            digitalWriteFast(QuadSet::CV_OUT_OFFSET_2, LOW);
            if(rtncounter < 4) rtncounter++;
          } else {
            digitalWriteFast(QuadSet::CV_OUT_OFFSET_2, HIGH);
            if(rtncounter) rtncounter--;
          }
        break;
        default:
          rtncounter=0;
        break;
      }
    }
    return (bool)rtncounter;
  }

  //-------------------------
  /**
   * @brief returns the modified gatecontrol-byte according to the gate-assignment.
   * @param [in ]   GateByteIn  current gate controlbyte input
   * @return modified gate controlbyte
   */
  const bitmask_t Cassign_Gate_config::addAssignedGates(const bitmask_t GateByteIn) {
    bitmask_t ByteRtn = GateByteIn;
    for (uint8_t assign_index=ASSIGN_index0; assign_index < ASSIGN_index_NONE; assign_index++) {
      uint8_t assigned_mask = this->GetAssignMask((eassign_index_t)assign_index);
      uint8_t current_gates = (ByteRtn & assigned_mask);
      uint8_t GateOut = (0x10 << assign_index); // range: 0x10...0x80 for Gate5...Gate8
      switch (this->AssignType((eassign_index_t)assign_index)) {
        case CFG_GATE_OR :
          // or handling
          //  G1  G2  Out
          //   0   0   0
          //   1   0   1
          //   0   1   1
          //   1   1   1
          (current_gates > 0) ? ByteRtn |= GateOut : ByteRtn &= (uint8_t)~GateOut;
        break;
        case CFG_GATE_XOR :
          // xor handling
          //  G1  G2  Out
          //   0   0   0
          //   1   0   1
          //   0   1   1
          //   1   1   0
          if ((current_gates > 0 ) && (current_gates != assigned_mask) ) {
            ByteRtn |= GateOut;
          } else {
            ByteRtn &= (uint8_t)~GateOut;
          }
        break;
        case CFG_GATE_AND :
          // and handling
          //  G1  G2  Out
          //   0   0   0
          //   1   0   0
          //   0   1   0
          //   1   1   1
          (current_gates == assigned_mask) ? ByteRtn |= GateOut : ByteRtn &= (uint8_t)~GateOut;
        break;
        case CFG_GATE_EMPTY :
          // stop timer and reset Gate if empty-gatetype is available
          if (assign_index==ASSIGN_index0) QuadSet::Gated_LFO_Gate5(false);
          if (assign_index==ASSIGN_index1) QuadSet::Gated_LFO_Gate6(false);
        break;
        case CFG_GATE_LFOG1 :
          QuadSet::Gated_LFO_Gate5((bool)(GateByteIn & QuadSet::GATE_1_BIT));
        break;
        case CFG_GATE_LFOG2 :
          QuadSet::Gated_LFO_Gate6((bool)(GateByteIn & QuadSet::GATE_2_BIT));
        break;
        case CFG_NOGATE_LFO1 :
          // LFO1 must be running if selected
          QuadSet::Gated_LFO_Gate5(true);
        break;
        case CFG_NOGATE_LFO2 :
          // LFO2 must be running if selected
          QuadSet::Gated_LFO_Gate6(true);
        break;
        default :
          ByteRtn = GateByteIn;
          QuadSet::Gated_LFO_Gate5(false);
          QuadSet::Gated_LFO_Gate6(false);
        break;
      }
    }
    return ByteRtn;
  }
} //end namespace Cfg
