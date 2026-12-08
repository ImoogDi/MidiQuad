/**
 * @file    QuadMidi.h
 * @author  ImoogDi
 * @brief   declaration-file for 'QuadMidi.cpp'.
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

#ifndef QUADMINI_H
  #define QUADMINI_H 1

#include <QuadCfg.h>
#include <MIDI.h>

namespace QuadMidi {

const uint8_t CV_amount=4;         /**< Amount of CV-Outs for pitchcontrol */
const int16_t CV_range_factor=42;  /**< factor for DAC value calculation */
const uint8_t MIDI_C0_value  =12;  /**< Midi note 'C0' basevalue */
const uint16_t Glide_multiply =10; /**< multiplier for Glide-calcuation */

const uint8_t  BANKSELECT_MSB       = 0;  /**< Midi CC Bankselect MSB */
const uint8_t  MODULATIONWHEEL_MSB  = 1;  /**< Midi CC Modulationwheel MSB */
const uint8_t  BREATH_AFTERTOUCH_MSB= 2;  /**< Midi CC Aftertouch MSB */
const uint8_t  PORTAMENTOTIME_MSB   = 5;  /**< Midi CC Portamento Time MSB */
const uint8_t  VOLUME_MSB           = 7;  /**< Midi CC Volume MSB */
const uint8_t  EXPRESSION_MSB       = 11; /**< Midi CC Expression MSB */
const uint8_t  BANKSELECT_LSB       = 32; /**< Midi CC Bankselect LSB */
const uint8_t  MODULATIONWHEEL_LSB  = 33; /**< Midi CC Modulationwheel LSB */
const uint8_t  BREATH_AFTERTOUCH_LSB= 34; /**< Midi CC Aftertouch LSB */
const uint8_t  PORTAMENTOTIME_LSB   = 37; /**< Midi CC Portamento Time LSB */
const uint8_t  VOLUME_LSB           = 39; /**< Midi CC Volume LSB */
const uint8_t  EXPRESSION_LSB       = 43; /**< Midi CC Expression LSB */
const uint8_t  PORTAMENTO_ONOFF     = 65; /**< Midi CC Portamento On/Off */
const uint8_t  PORTAMENTOCONTROL    = 84; /**< Midi CC Portamento control */
const uint8_t  ALLSOUND_OFF         = 120;/**< Midi CC All sound off */
const uint8_t  ALLNOTES_OFF         = 123;/**< Midi CC All notes off */

//---------------------------- extern objects -----------------------------------------
extern void reset_Gate_Note_values(void);
extern DAC::MCP4922 pitchDACs[CV_amount];

/**
 * @struct midi_note_t
 * @brief used for midi-note handling
 */
typedef struct {
  int8_t midiPitch{-1};         /**<  midipitch, default: -1 = unused */
  int16_t LastDACvalue{0};      /**<  last DAC-value preset to 0 */
  int16_t BaseDACvalue{0};      /**<  base DAC-value preset to 0 */
  int16_t glide_offset{0};      /**<  0 = 0ff; +- values sets gliding Pitch */
  int16_t modulation{0};        /**<  0 = 0ff; +- values sets Pitch - modulation */
  uint16_t TargetPitchfraction{0}; /**<  Glide pitch target-fraction value, preset to 0 */
  uint16_t GlidePitchmulti{0};  /**<  Glide pitch DAC value * multiply, preset to 0 */
  uint8_t aftertouch{0};        /**<  Aftertouch value, preset to 0 */
} midi_note_t;

/**
 * @union uword_t
 * @brief used as union for byte/word handling
 */
typedef union {
  uint16_t  wrd{0};     /**< union word part */
  /**
   * @struct ibytes_
   * @brief word struct with LSB MSB
   */
  struct ibytes_ {
    uint8_t lsb;        /**< union byte part, LSB */
    uint8_t msb;        /**< union byte part, MSB */
  } ibytes;             /**< union word part, bytes: LSB & MSB */
} uword_t;

/**
 * @struct midi_cc_t
 * @brief used for midi CC control-data handling
 */
typedef struct {
  uword_t mod_wheel{0};         /**< modwheel value preset to 0 */
  uword_t breath_after{0};      /**< breath/aftertouch value preset to 0 */
  uword_t channel_volume{100};  /**< volumne preset to 100% at startup */
  uword_t expression{100};      /**< expression preset to 100% at startup */
  bool    glide_on{false};      /**< glide-flag preset to false at startup */
} midi_cc_t;

/**
 * @struct pitch_control_t
 * @brief used for pitchcontrol handling
 */
typedef struct {
  int bendOffset{0};            /**< pitchbend value preset to 0 */
  int8_t nextNoteOutput{-1};    /**< next CV-Out value preset to -1 */
} pitch_control_t;

static unsigned long int _checkMidiCtrl_Timer{0L};

static bool _Is_configured_channel(byte);

// MIDI Callback-Fkt predefinition
void handleNoteOn(byte channel, byte pitch, byte velocity);
void handleNoteOff(byte channel, byte pitch, byte velocity);
void handlePitchBend(byte channel, int bend);
void handleClock(void);
void handleContinue(void);
void handleStop(void);
void handleSystemReset(void);
void handleStart(void);
void handleAfterTouchChannel(byte channel, byte pressure);
void handleControlChange(byte channel, byte number, byte value);
void handleProgramChange(byte channel, byte number);

void checkMidiCtrlValues(void);
void resetMidiCtrlValues(void);
void LED_check(void);
bool IsGlideOn(void);
void SetGlide(bool flag);

void _Gate_Setmask(const QuadSet::gate_mask_t bitmask, bool write = false);
void _Gate_Clrmask(const QuadSet::gate_mask_t bitmask, bool write = false);
void _Gate_Set(const uint8_t CVindex, bool write = false);
void _Gate_Clr(const uint8_t CVindex, bool write = false);
int16_t _initNoteOn_DACvalue(uint8_t midipitch, uint8_t CV_index);
int16_t _calcDACvalue(const uint8_t & midipitch, const uint8_t & CV_index);
void _setGlideParameter(uint8_t CV_index);
void _nextGlidePitchmulti(const uint8_t & CV_index);
/**
 * @brief Returns base DAC value multiplied with range_factor
 * @param [in ]   midipitch   DAC-value requested for this midipitch
 * @return  calculated base DAC value (without bitchbend ect.)
 */
inline int16_t _baseDACvalue(uint8_t midipitch) {
  return (midipitch > MIDI_C0_value) ? (midipitch - MIDI_C0_value)*CV_range_factor : 0;
}

} //end namespace QuadMidi

#endif //end QUADMINI_H
