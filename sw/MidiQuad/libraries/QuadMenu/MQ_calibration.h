/**
 * @file    MQ_calibration.h
 * @author  ImoogDi
 * @brief   declaration-file for 'MQ_calibration.cpp'.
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

#ifndef MQ_CALIBRATION_h
#define MQ_CALIBRATION_h 1


#include <QuadCfg.h>
#include <QuadMenu.h>
#include <QuadMidi.h>

namespace QuadUI {

class CMenu;

/** @brief Save-display position:x */
#define SAVE_POS_X            40
/** @brief Save-display position:y */
#define SAVE_POX_Y            32
/** @brief Save-display question: yes */
#define SAVE_YES              "yes"
/** @brief Save-display question: no */
#define SAVE_NO               "no"
/** @brief Save-display str: / */
#define STR_SLASH             "/"

/**
 * @typedef calib_cv_out_t
 * @brief CV1...CV8 numbering.
 */
typedef uint8_t calib_cv_out_t;
const calib_cv_out_t  CALIB_CV1_OUT = 1;  /**< Calibration CV1-Out:1 */
const calib_cv_out_t  CALIB_CV2_OUT = 2;  /**< Calibration CV1-Out:2 */
const calib_cv_out_t  CALIB_CV3_OUT = 3;  /**< Calibration CV1-Out:3 */
const calib_cv_out_t  CALIB_CV4_OUT = 4;  /**< Calibration CV1-Out:4 */
const calib_cv_out_t  CALIB_CV5_OUT = 5;  /**< Calibration CV1-Out:5 */
const calib_cv_out_t  CALIB_CV6_OUT = 6;  /**< Calibration CV1-Out:6 */
const calib_cv_out_t  CALIB_CV7_OUT = 7;  /**< Calibration CV1-Out:7 */
const calib_cv_out_t  CALIB_CV8_OUT = 8;  /**< Calibration CV1-Out:8 */

/**
 * @typedef calib_sel_t
 * @brief Calibration-step for any CVx-Out (x=1...8).
 */
typedef uint8_t calib_sel_t;
const calib_sel_t CALIB_SEL_START = 99;  /**< Calibration selection: start */
const calib_sel_t CALIB_SEL_CVx_0 =  0;  /**< Calibration selection: CVx-Offset */
const calib_sel_t CALIB_SEL_CVx_1 =  1;  /**< Calibration selection: CVx-2Volt */
const calib_sel_t CALIB_SEL_CVx_2 =  2;  /**< Calibration selection: CVx-4Volt */
const calib_sel_t CALIB_SEL_CVx_3 =  3;  /**< Calibration selection: CVx-6Volt */
const calib_sel_t CALIB_SEL_CVx_4 =  4;  /**< Calibration selection: CVx-8Volt */

/**
 * @enum calib_step_t
 * @brief Statemachine steps for calibration.
 */
typedef enum : uint8_t {
  CALIB_STEP_START,         /**< Step:0 */
  CALIB_STEP_INIT,          /**< Step:1 */
  CALIB_STEP_SELECT_CV_OUT, /**< Step:2 */
  CALIB_STEP_SELECT_VOLTAGE,/**< Step:3 */
  CALIB_STEP_DATA,          /**< Step:4 */
  CALIB_STEP_ASK_SAVE_DATA, /**< Step:5 */
  CALIB_STEP_SAVE_DATA,     /**< Step:6 */
  CALIB_STEP_END            /**< Step:end */
} calib_step_t;

/**
 * @class CCal.
 * @brief class for CV1...CV8 calibration handling.
 */
class CCal
{
  public:
    CCal(void);
    ~CCal(void);
    void begin(CMenu * pthis_menu=NULL);

    /**
     * @brief load calibration data from array[CV_OUT_AMOUNT].
     * @param [in ]   pCalibData  pointer to calibrationdata array[CV_OUT_AMOUNT]
     */
    void load_calibration_data(const Cfg::CArray_Nsize< Cfg::calibdata_t, Cfg::CV_OUT_AMOUNT > *pCalibData=NULL);

    /**
     * @brief Returns status of calibration-data.
     * @return true if calibrationdata valid, else false
     */
    bool calibration_data_valid(void) { return _calib_data_valid; }

    /**
     * @brief returns index to calibration-data.
     * @param [in ]   cv_out    reference to CV-Out number value
     * @return index to calibration data-array
     */
    const uint8_t cv_out2index(const calib_cv_out_t & cv_out) {
      return (cv_out >= CALIB_CV1_OUT) ? (uint8_t)(cv_out - CALIB_CV1_OUT) : 0;
    }

  private:
    CMenu * _p_menu{NULL};
    calib_step_t _step{CALIB_STEP_START};
    calib_step_t _prev_step{CALIB_STEP_START};
    calib_cv_out_t _CV_Out{CALIB_CV1_OUT};
    calib_sel_t _calibration_select{CALIB_SEL_CVx_0};
    Cfg::CArray_Nsize< Cfg::calibdata_t, Cfg::CV_OUT_AMOUNT >  _dac_cal_value;
    Cfg::CArray_Nsize< Cfg::CDAC_access *, Cfg::ASSIGN_OUT_AMOUNT >  _passign_CV_Outs;
    eep_at::Ce2p_user _user_eeprom;

    bool _run_loop{true};
    bool _save_data{false};
    bool _calib_data_valid{false};

    int8_t  _current_cal_value{0};
    int16_t _dac_value{0};
    int16_t _set_dac_value{0};

    //////////// private funcitons ////////////
    void _loop(void);
    void _save_calibration_data(void);
    void _initCV_Outs(void);

    // Called whenever button is pushed
    void _updateMenu(void);
    // Called whenever encoder is turned
    void _updateSelection(void);
    void _SetPrevMenu(void) {
      _step = _prev_step;
      _updateSelection();
    }
    void _displayData(void);
    void _saveMenu(bool save_data=false);
};

} //end namespace QuadUI


#endif //end MQ_CALIBRATION_h
