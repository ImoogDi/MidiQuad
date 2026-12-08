/**
 * @file    QuadCfg.h
 * @author  ImoogDi
 * @brief   declaration-file for 'QuadCfg.cpp'.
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

#ifndef QUADCFG_H
 #define QUADCFG_H 1

#include <MCP4922.h>
#include "HC_74595.h"
#include <QuadSetHW.h>

namespace Cfg {

// EEPROM Addresses
const uint16_t ADDR_PATCH_SIZE        =  0;   /**< eeprom-adr: patchsize */
const uint16_t ADDR_LAST_ACTIVE_PATCH =  1;   /**< eeprom-adr: last active patch */
const uint16_t ADDR_MIDI_CONFIG       =  2;   /**< eeprom-adr: midi configuration */
const uint16_t ADDR_CHECKSUM_CALIB_DATA  = 4; /**< eeprom-adr: checksum calibrationdata (word-size) */
const uint16_t ADDR_CHECKSUM_CALIB_DATA_2= 5; /**< eeprom-adr: checksum calibrationdata (word-size) */

const uint16_t ADDR_PATCH_DATA_BASE   = 10;   /**< eeprom-adr: first byte of patch-data struct */

// I2C-EEPROM config-data
const uint8_t I2C_EEPROM_ADDRESS=0x50;    /**< I2C address of display */

/////////////// defines for Midi config /////////////////////////////
const uint8_t CFG_BIT_MIDI_OUT   = 0x01;  /**< configuration-bit: Midi.Out set */
const uint8_t CFG_BIT_MIDI_TYPE_B= 0x02;  /**< configuration-bit: Midi.Type B set */
const uint8_t CFG_BIT_MASK       = 0x7F;  /**< configuration-Mask */

const uint8_t CV_OUT_AMOUNT        = 8*sizeof(uint8_t);   /**< amount of all CV-Outs */
const uint8_t GATE_OUT_AMOUNT      = 8*sizeof(uint8_t);   /**< amount of all Gate-Outs */
const uint8_t ASSIGN_OUT_AMOUNT    = 4*sizeof(uint8_t);   /**< amount of pitch CV-Outs */

//////// typedefinitons ///////////////////////////////
/**
 * @typedef eRunMode_t
 * @brief used for runmode selection.
 */
typedef uint8_t eRunMode_t;
const eRunMode_t MODE_MONO_LAST_ANY= 0;   /**< runmode: Mono, Last any */
const eRunMode_t MODE_MONO_FIRST   = 1;   /**< runmode: Mono, First */
const eRunMode_t MODE_DUO          = 2;   /**< runmode: Duo */
const eRunMode_t MODE_POLY_3_1     = 3;   /**< runmode: Poly, 3 Channels poly, one special */
const eRunMode_t MODE_POLY_4       = 4;   /**< runmode: Poly, 4 Channels poly, common midi-channel */
const eRunMode_t MODE_POLY_ROUND   = 5;   /**< runmode: Poly, 4 Channels poly, round robbin */
const eRunMode_t MODE_POLY_4_X     = 6;   /**< runmode: 4 Channels poly, any midi-channel */
const eRunMode_t _MODE_MOD_MAX     = 7;   /**< runmode: Maximum for mode value-checking */

/**
 * @enum emode_t
 * @brief modes for assignment CV5-Out...CV8-Out.
 */
typedef enum : uint8_t {
  // CV_Out #7 and #8 are switchable to:bi -polar bei hardware (bi -polar:hw)
  // all other CV_Outs# are only uni-polar                     (uni-polar)
  CFG_MODE_NONE      = 0, /**< none assignment value */
  CFG_MODE_VELOCITY,  /**< assignment: Velocity */
  CFG_MODE_CC1,       /**< //CC  assignable to CV_Out#:5...8      (uni-polar:hw) */
  CFG_MODE_CC1_BI,    /**< //CC  assignable to CV_Out#:only 7,8   (bi -polar:hw) */
  CFG_MODE_CH_AFTER,  /**< //Ch-Aftertouch assignable to CV_Out#:5...8 */
  CFG_MODE_CH_AFT_BI, /**< //Ch-Aftertouch assignable to CV_Out#:only 7,8 */
  CFG_MODE_VOLUME,    /**< //Volumne assignable to CV_Out#:5...8 */
  CFG_MODE_EXPRESS,   /**< //Expression assignable to CV_Out#:5...8 */
  CFG_MODE_MAX        /**< assignment maximum value */
} emode_t;

/**
 * @enum egateass_t
 * @brief modes for gate-assignment Gate5-Out...Gate8-Out.
 */
typedef enum : uint8_t {
  CFG_GATE_NONE      = 0,  /**< none gate-assignment value */
  CFG_GATE_EMPTY,   /**< gate-assignment: empty */
  CFG_NOGATE_LFO1,  /**< gate-assignment: LFO1 */
  CFG_NOGATE_LFO2,  /**< gate-assignment: LFO2 */
  CFG_GATE_LFOG1,   /**< gate-assignment: gated LFO1 */
  CFG_GATE_LFOG2,   /**< gate-assignment: gated LFO2 */
  CFG_GATE_OR,      /**< gate-assignment: OR logic */
  CFG_GATE_XOR,     /**< gate-assignment: XOR logic */
  CFG_GATE_AND,     /**< gate-assignment: AND logic */
  CFG_GATE_MAX      /**< gate-assignment maximum value */
} egateass_t;

/**
 * @struct modeass_val_t
 * @brief struct for assignment CV5-Out...CV8-Out.
 */
typedef struct {
  emode_t mode{0};    /**< assignment: mode */
  int16_t value{0};   /**< assignment: value */
  uint16_t assign{0}; /**< assignment: CV-Out assignvalue (hex) */
} modeass_val_t;

/**
 * @struct gateass_val_t
 * @brief struct for gate-assignment Gate5-Out...Gate8-Out.
 */
typedef struct {
  egateass_t gatetype{0};         /**< gate-assignment: gatetype */
  uint16_t gateIn_assign_hex{0};  /**< gate-assignment: Gate-Out assignvalue (hex) */
} gateass_val_t;

/**
 * @struct part_t
 * @brief struct for patch configuration-data.
 */
typedef struct {
  char patch_name[11];    /**< patchname, has to be at this first position in struct */
  uint8_t run_mode;       /**< midi runmode */
  uint8_t clock_div{6};   /**< clockdivider value set to default:1/16 Beat */
  uint8_t portamento{0};  /**< portamento/glide-value */
  uint8_t midichan[4];    /**< midichannel-array for CV1-Out...CV4-Out */
  modeass_val_t cv5_cv8[4]; /**< assignment array for CV5-Out...CV8-Out */
  gateass_val_t gate5_gate8[4]; /**< gate-assignment array for Gate5-Out...Gate8-Out */
} part_t;

/**
 * @struct calibdata_t
 * @brief struct for calibration-data storage.
 */
typedef struct {
  int8_t CV_0V{0};  /**< calibration-value: offset */
  int8_t CV_2V{0};  /**< calibration-value: 2 Volt */
  int8_t CV_4V{0};  /**< calibration-value: 4 Volt */
  int8_t CV_6V{0};  /**< calibration-value: 6 Volt */
  int8_t CV_8V{0};  /**< calibration-value: 8 Volt */
} calibdata_t;

/**
 * @struct assign_ctrl_t
 * @brief struct for assignment menu-handling.
 */
typedef struct {
  uint8_t column{0};  /**< menu-ctrl: column-value */
  uint8_t row{0};     /**< menu-ctrl: row-value */
  bool inverse{false}; /**< menu-ctrl: inverse display=true, else false */
} assign_ctrl_t;

/**
 * @enum eCV_out_t
 * @brief CV1 to CV8 enumeration used for array indexing.
 */
typedef enum : uint8_t {
  CV1_Out = 0,  /**< CV1-Out index */
  CV2_Out,      /**< CV2-Out index */
  CV3_Out,      /**< CV3-Out index */
  CV4_Out,      /**< CV4-Out index */
  CV5_Out,      /**< CV5-Out index */
  CV6_Out,      /**< CV6-Out index */
  CV7_Out,      /**< CV7-Out index */
  CV8_Out       /**< CV8-Out index */
} eCV_out_t;

/**
 * @enum eassign_t
 * @brief assign numbers used for assignment.
 */
typedef enum : uint8_t {
  ASSIGN_1 = 1, /**< assign index 1 */
  ASSIGN_2,     /**< assign index 2 */
  ASSIGN_3,     /**< assign index 3 */
  ASSIGN_4,     /**< assign index 4 */
  ASSIGN_5,     /**< assign index 5 */
  ASSIGN_6,     /**< assign index 6 */
  ASSIGN_7,     /**< assign index 7 */
  ASSIGN_8,     /**< assign index 8 */
  ASSIGN_NONE = 9 /**< assign none */
} eassign_t;

/**
 * @enum eassign_CV_out_t
 * @brief assign-enumeration used for CV5 to CV8 - array indexing.
 */
typedef enum : uint8_t {
  ASSIGN_CV5_Out = 0, /**< CV5-Out assign index */
  ASSIGN_CV6_Out,     /**< CV6-Out assign index*/
  ASSIGN_CV7_Out,     /**< CV7-Out assign index */
  ASSIGN_CV8_Out,     /**< CV8-Out assign index */
  ASSIGN_CV_NONE = 9  /**< assign none */
} eassign_CV_out_t;

/**
 * @enum eassign_index_t
 * @brief assign-enumeration used for gate-assignment.
 */
typedef enum : uint8_t {
  ASSIGN_index0 = 0,  /**< Gate5-Out assign index */
  ASSIGN_index1,      /**< Gate6-Out assign index */
  ASSIGN_index2,      /**< Gate7-Out assign index */
  ASSIGN_index3,      /**< Gate8-Out assign index */
  ASSIGN_index_NONE   /**< assign none */
} eassign_index_t;

/**
 * @enum eassign_nibble_t
 * @brief nibble-enumeration used for assignment.
 */
typedef enum : uint8_t {
  ASSIGN_NIBBLE_1 = 0,  /**< nibble1 index */
  ASSIGN_NIBBLE_2,      /**< nibble2 index */
  ASSIGN_NIBBLE_3,      /**< nibble3 index */
  ASSIGN_NIBBLE_4,      /**< nibble4 index */
  ASSIGN_NIBBLE_AMOUNT  /**< amount of nibbles in assignment */
} eassign_nibble_t;

//////// templates ///////////////////////////////
/**
 * @brief class generating one array of type T with N instances.
 *
 * @tparam T array-typename
 * @tparam N size of array of type:T
 */
template<typename T, int N>
class CArray_Nsize
{
  public:
    explicit CArray_Nsize();
    /**
     * @brief standart constructor.
     */
    CArray_Nsize( const CArray_Nsize<T,N>& );
    /**
     * @brief copy operator.
     */
    CArray_Nsize<T,N>& operator = ( const CArray_Nsize<T,N>&);
    /**
     * @brief destructor.
     */
    ~CArray_Nsize() {};

    T& operator [] ( int );
    const T& operator [] ( int ) const;

  private:
    T _data[N]={0};
};

/**
 * @brief standart constructor.
 *
 * @tparam T array-typename
 * @tparam N size of array of type:T
 */
template<typename T, int N>
  inline CArray_Nsize<T,N>::CArray_Nsize() {};

/**
 * @brief return of T array[index].
 *
 * @tparam T array-typename
 * @tparam N size of array of type:T
 */
template<typename T, int N>
T& CArray_Nsize<T,N>::operator [] (int index) {
  return (index < N) ? _data[index] : _data[0];
}

/**
 * @brief return of const T array[index].
 *
 * @tparam T array-typename
 * @tparam N size of array of type:T
 */
template<typename T, int N>
const T& CArray_Nsize<T,N>::operator [] (int index) const {
  return (index < N) ? _data[index] : _data[0];
}

//////// Classes ///////////////////////////////
/**
 * @class Cassign_CV
 * @brief basic class for assignment of data.
 */
class Cassign_CV : DAC::MCP4922
{
  static uint8_t obj_amount;
  public:
    Cassign_CV(void);
    ~Cassign_CV(void) {}

    /**
     * @brief Set DAC for CV-Out.
     * @param [in ]   as_cv_out_nr  CV-Out number
     * @param [in ]   dac_value     dac-value to be set
     */
    void setDAC(const eassign_CV_out_t & as_cv_out_nr, const int16_t & dac_value) {
      _dac_as_cvout[as_cv_out_nr].setValue(dac_value);
    }

    /**
     * @brief Get amount of objects.
     * @return amount of instances of this object
     */
    const uint8_t GetAmount(void) { return Cassign_CV::obj_amount; }

    /**
     * @brief virtual function setupDAC() for CV-Out.
     * @param [in ]   as_cv_out_nr  CV-Out number
     * @param [in ]   value         dac-value to be set
     * @sa  override this setupDAC(p1, p2) for implementation
     */
    virtual void setupDAC(const eassign_CV_out_t & as_cv_out_nr, int16_t value) = 0;

  private:
    DAC::MCP4922 _dac_as_cvout[ASSIGN_OUT_AMOUNT];
};

/**
 * @class Cassign_config
 * @brief class for assignment data to CV-Outputs.
 */
class Cassign_config : public Cassign_CV
{
  public:
    /**
     * @brief constructor for Cassign_config class.
    */
    Cassign_config(const eassign_index_t & as_index, const part_t & cfg) :
      _as_index(as_index), _pcfg(&cfg)
    {
      assign_hex2Digit();
    }

    /**
     * @brief Get current Assignment-Mode.
     * @return return of current Assignment-Mode
    */
    const emode_t  AssignMode(void) {
      return (_pcfg != NULL) ? _pcfg->cv5_cv8[_as_index].mode : CFG_MODE_NONE;
    }

    /**
     * @brief Get current Assignment-value/factor.
     * @return return of current Assignment-value/factor
    */
    const int16_t  Getfactor(void) { return (_pcfg != NULL) ? _pcfg->cv5_cv8[_as_index].value : 0; }

    /**
     * @brief Get current Assignment.
     * @return return of current Assignment
    */
    const uint16_t GetAssign(void) { return (_pcfg != NULL) ? _pcfg->cv5_cv8[_as_index].assign : 0; }

    /**
     * @brief Set Assignmentvalue to matching CVx(x=5...8)) digit-value.
     * @return true
    */
    bool assign_hex2Digit(void) {
      if (AssignMode() == CFG_MODE_NONE) return false;
      uint16_t as_value = GetAssign();
      uint8_t valid_assign_max=0;
      uint8_t _valid_assignment[ASSIGN_NIBBLE_AMOUNT]={ASSIGN_CV_NONE};
      //// searching for assignable CV_Outs only in VELOCITY-Mode
      if ( AssignMode() ==  CFG_MODE_VELOCITY ) {
        uint8_t search_value = 0;
        as_value = GetAssign();
        for (uint8_t search_index=0; search_index < ASSIGN_NIBBLE_AMOUNT; search_index++) {
          search_value = (as_value & 0xF);
          if ((search_value >= static_cast<eassign_t>(ASSIGN_5)) && (search_value < ASSIGN_NONE)) {
            _valid_assignment[valid_assign_max] = search_value;
            valid_assign_max++;
          }
          as_value >>= 4;
        } // end for()
      } // end if(CFG_MODE_VELOCITY)

      uint8_t assign_index=0;
      uint8_t assign_CV_Out_value=0;
      uint8_t valid_assign_index=0;
      as_value = GetAssign();
      for (uint8_t nibble_index=0; nibble_index < ASSIGN_NIBBLE_AMOUNT; nibble_index++) {
        // get current assignment nibble
        assign_CV_Out_value = (as_value & 0xF);
        // check valid range
        if (assign_CV_Out_value != 0) {
          if(assign_CV_Out_value >= ASSIGN_NONE) {
            _hexDigit[assign_index] = ASSIGN_CV_NONE;
          } else {
            _hexDigit[assign_index] = (assign_CV_Out_value >= ASSIGN_5) ?  (assign_CV_Out_value - ASSIGN_5) :  ASSIGN_CV_NONE;
          }
        } else {
          switch ( AssignMode() ) {
            case CFG_MODE_VELOCITY :
            { // handle CVx_Out values less then CV5_Out for Voice
              if (valid_assign_max > 0) {
                if (valid_assign_index >= valid_assign_max) { valid_assign_index=0; }
                _hexDigit[assign_index] = _valid_assignment[valid_assign_index] - ASSIGN_5;
                valid_assign_index++;
              } else {
                _hexDigit[assign_index] = ASSIGN_CV_NONE;
              }
            }
            break;
            default:
              _hexDigit[assign_index] = ASSIGN_CV_NONE;
            break;
          }
        }
        as_value >>= 4; assign_index++;
      }
      switch ( AssignMode() ) {
        case CFG_MODE_VELOCITY :
        case CFG_MODE_CC1 :
        case CFG_MODE_CH_AFTER :
        case CFG_MODE_VOLUME :
        case CFG_MODE_EXPRESS :
          this->setupAllAssigned_CV_HW_Offsets(QuadSet::Off);
        break;
        default:
        break;
      }
      return true;
    } //end assign_hex2Digit()

    /**
     * @brief Get assigned CV-Out number.
     * @param [in ]   as_nibble   assignment-nibble
     * @return Assigned CV-Out number if valid, else 'ASSIGN_CV_NONE'
     */
    const eassign_CV_out_t  GetAssignedCV_Out(const eassign_nibble_t as_nibble) {
      if (as_nibble >= ASSIGN_NIBBLE_AMOUNT) return ASSIGN_CV_NONE;
      return static_cast<eassign_CV_out_t>(_hexDigit[as_nibble]);
    }

    /**
     * @brief Setup DAC of all assigned CV-Outs.
     * @param [in ]   parameter   parameter to be set
     */
    void setupAllAssigned_CV_Outs(int16_t parameter) {
      for (uint8_t as_nibble=0; as_nibble < ASSIGN_NIBBLE_AMOUNT; as_nibble++) {
        eassign_CV_out_t  CV_Out = GetAssignedCV_Out(static_cast<eassign_nibble_t>(as_nibble));
        if (CV_Out != ASSIGN_CV_NONE) setupDAC(CV_Out, parameter);
      }
    }

    /**
     * @brief Setup DAC of assigned CV-Outs.
     * @param [in ]   iCV_Out     number of CV-Out to be set
     * @param [in ]   parameter   parameter to be set
     */
    void setupAssigned_CV_Out(const uint8_t & iCV_Out, int16_t parameter) {
      eassign_CV_out_t as_CV_out = GetAssignedCV_Out(static_cast<eassign_nibble_t>(iCV_Out));
      if (as_CV_out != ASSIGN_CV_NONE) {
        setupDAC(as_CV_out, parameter);
      } else {
        setupAllAssigned_CV_Outs(parameter);
      }
    }

    /**
     * @brief Setup DAC of assigned CV-Outs.
     * @param [in ]   as_cv_out_nr assigment number of CV-Out to be set
     * @param [in ]   parameter   parameter to be set
     */
    void setupDAC(const eassign_CV_out_t & as_cv_out_nr, int16_t parameter) override {
      if (AssignMode() == CFG_MODE_VELOCITY) {
        // factor 25 is 100% velocity ->> 100/4
        parameter *= (Getfactor() / 4);
      }
      setDAC(as_cv_out_nr, parameter);
    }

    bool setupAllAssigned_CV_HW_Offsets(bool OnFlag);

  private:
    const eassign_index_t _as_index;
    const part_t * _pcfg{NULL};
    uint8_t _hexDigit[ASSIGN_NIBBLE_AMOUNT+1]={0};
};

/**
 * @class CDAC_access
 * @brief class for DAC-output setup for CV-Outputs.
 */
class CDAC_access : public Cassign_CV
{
  public:
    CDAC_access(void) {}
    ~CDAC_access(void) {}

    void setupDAC(const eassign_CV_out_t & as_cv_out_nr, int16_t parameter) override {
      setDAC(as_cv_out_nr, parameter);
    }
  private:
};

/**
 * @class Cassign_Gate_config
 * @brief class for assignment data to Gate-Outputs.
 */
class Cassign_Gate_config
{
  public:
    Cassign_Gate_config(void) {
      assign_hex2Bits();
    }
    ~Cassign_Gate_config(void) {}

    /**
     * @brief Set current configuration
     * @param [in ]   cfg  reference to current configuration
     * @warning Must be set before using the object
    */
    void SetCfg(const part_t & cfg) { _pcfg = &cfg; }

    /**
     * @brief Get current Assignment-Type.
     * @param [in ]   as_index  assigment number
     * @return return of current Assignment-Type
    */
    const egateass_t  AssignType(const eassign_index_t & as_index) {
      return (_pcfg != NULL) ? _pcfg->gate5_gate8[as_index].gatetype : CFG_GATE_NONE;
    }

    /**
     * @brief Get current Assignment-Mask.
     * @param [in ]   as_index  assigment number
     * @return return of current Assignment-Mask
    */
    const uint8_t   GetAssignMask(const eassign_index_t & as_index) { return _assignmask[as_index];}

    /**
     * @brief Set Assignment-mask and -values for Gate-Out5...Gate-Out8.
     * @return true
    */
    bool assign_hex2Bits(void) {
      if (_pcfg == NULL) return false;
      uint16_t assign_value;
      uint8_t  LFOx_request=0;
      for (uint8_t assign_index=0; assign_index < ASSIGN_OUT_AMOUNT; assign_index++) {
        _assignmask[assign_index] = 0;
        assign_value = _pcfg->gate5_gate8[assign_index].gateIn_assign_hex;
        switch (_pcfg->gate5_gate8[assign_index].gatetype) {
          case CFG_NOGATE_LFO1:
            LFOx_request |= (1<<0);
            // no break
          case CFG_GATE_LFOG1 :
            QuadSet::set_timerA_frequency(assign_value, true);
          break;
          case CFG_NOGATE_LFO2:
            LFOx_request |= (1<<1);
            // no break
          case CFG_GATE_LFOG2 :
            QuadSet::set_timerB_frequency(assign_value, true);
          break;
          default:
          break;
        }
        for (uint8_t assign_nibble=0; assign_nibble < ASSIGN_NIBBLE_AMOUNT; assign_nibble++) {
          // assign gate-maskbits occording to assign-values
          _assignmask[assign_index] |= (assign_value & 0xF) ? (1<<((assign_value & 0xF)-1)) : 0;
          assign_value >>= 4;
        }
      }
      if (LFOx_request & (1<<0)) QuadSet::start_timerA(); else QuadSet::stop_timerA();
      if (LFOx_request & (1<<1)) QuadSet::start_timerB(); else QuadSet::stop_timerB();
      return true;
    }

    const bitmask_t addAssignedGates(const bitmask_t GateByteIn);

  private:
    const part_t * _pcfg{NULL};
    uint8_t _assignmask[ASSIGN_OUT_AMOUNT]={0};
};


// global used config.data for exchange between QuadMenu and QuadMidi
extern part_t Current_Part_cfg;
// to be used before writing to 'Current_Part_cfg'
extern bool    gdata_update_Semaphore;

// calibration-data used in QuadMidi DAC-setup
extern bool gcalibration_valid;
extern CArray_Nsize< calibdata_t, CV_OUT_AMOUNT >  gcalibration_data;

// Assign object pointer-array for CV5...CV8
extern CArray_Nsize< Cassign_config *, ASSIGN_OUT_AMOUNT >  gp_assign_objs;

// Assign object for gate5...gate8
extern Cassign_Gate_config  g_assign_gates;

//////// functions /////////////////////////////
extern uint16_t make_checksum(const uint8_t * data, size_t length);

} //end namespace Cfg

#endif //end QUADCFG_H
