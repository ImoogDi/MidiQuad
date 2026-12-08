/**
 * @file    QuadMidi.cpp
 * @author  ImoogDi
 * @brief   Midi data handling for MidiQuad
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
#include <QuadMidi.h>
#include <MQ_dac_adjustment.h>

using namespace QuadSet;

namespace QuadMidi {

/************** setup Gate / LED's to defaults **********************/
// SPI gate-data transfer
static HC_74595 Gate_Ctrl (HC595_RCLK);

static DAC::MCP4922 Pitch1(D8_CS1, DAC::DAC_A);
static DAC::MCP4922 Pitch2(D9_CS2, DAC::DAC_A);
static DAC::MCP4922 Pitch3(D10_CS3, DAC::DAC_A);
static DAC::MCP4922 Pitch4(D2_CS4, DAC::DAC_A);
DAC::MCP4922 pitchDACs[CV_amount] = { Pitch1, Pitch2, Pitch3, Pitch4 }; /**< Pitcharray for CV1-Out...CV4-Out */

static midi_note_t midi_Note[CV_amount];
static pitch_control_t pitch_ctrl;
static midi_cc_t midi_cc;

////////////////////////////////////////////////////////////////////////////////
// Midi Callback-Fkt
/**
 * @brief Note ON,  Callback function.
 * @param [in ]   channel   current midi-channel (1 to 16)
 * @param [in ]   pitch     current pitch to be set
 * @param [in ]   velocity  current velocity to be set
 */
void handleNoteOn(byte channel, byte pitch, byte velocity)
{
  uint8_t i = 0;
  uint8_t assign_index=0;
  bool Pitchsaved=false;

  //wait if data is currently updated
  while (Cfg::gdata_update_Semaphore) {};

  // set notoff at first for that pitch
  handleNoteOff(channel, pitch, velocity);
  if (velocity == 0) {
    /* special handling 'not off', some keyboards will send velocity := 0 for not off */
    return;
  }
  switch (Cfg::Current_Part_cfg.run_mode)
  {
    case Cfg::MODE_DUO :
    {
      assign_index=0;
      // check for odd unused ports:CV1 and CV3 -> (index:0 and 2)
      if ((channel == Cfg::Current_Part_cfg.midichan[Cfg::CV1_Out]) || \
          (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV3_Out]))
      {
        if ((midi_Note[Cfg::CV1_Out].midiPitch == -1) && (midi_Note[Cfg::CV3_Out].midiPitch == -1)) {
          _Gate_Clrmask((GATE_1_BIT|GATE_3_BIT), DATA_WRITE);
          pitchDACs[Cfg::CV1_Out].setValue(_initNoteOn_DACvalue(pitch, Cfg::CV1_Out));
          pitchDACs[Cfg::CV3_Out].setValue(_initNoteOn_DACvalue(pitch, Cfg::CV3_Out));
          // setup velocity to assigned CV_Outs
          while (assign_index < Cfg::ASSIGN_OUT_AMOUNT-1) {
            if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_VELOCITY ) {
              Cfg::gp_assign_objs[assign_index]->setupAssigned_CV_Out(Cfg::CV1_Out, velocity);
              // terminate the loop
              break;
            }
            assign_index++;
          }
          _Gate_Setmask((GATE_1_BIT|GATE_3_BIT), DATA_WRITE);
          Pitchsaved=true;
        }
      }
      if (Pitchsaved==false)
      {
        //check for even unused ports:CV2 and CV4 -> (index:1 and 3)
        if ((channel == Cfg::Current_Part_cfg.midichan[Cfg::CV2_Out]) || \
            (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV4_Out]))
        {
          if ((midi_Note[Cfg::CV2_Out].midiPitch == -1) && (midi_Note[Cfg::CV4_Out].midiPitch == -1)) {
            _Gate_Clrmask((GATE_2_BIT|GATE_4_BIT), DATA_WRITE);
            pitchDACs[Cfg::CV2_Out].setValue(_initNoteOn_DACvalue(pitch, Cfg::CV2_Out));
            pitchDACs[Cfg::CV4_Out].setValue(_initNoteOn_DACvalue(pitch, Cfg::CV4_Out));
          // setup velocity to assigned CV_Outs
            while (assign_index < Cfg::ASSIGN_OUT_AMOUNT-1) {
              if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_VELOCITY ) {
                Cfg::gp_assign_objs[assign_index]->setupAssigned_CV_Out(Cfg::CV2_Out, velocity);
                // terminate the loop
                break;
              }
              assign_index++;
            }
            _Gate_Setmask((GATE_2_BIT|GATE_4_BIT), DATA_WRITE);
          }
        }
      }
    } //end MODE_DUO
    break;
    case Cfg::MODE_POLY_3_1:
    {
      //Only that Midi-Channel configured for CV1 is used for CV1 ... CV3.
      // Midi-Channel configured for CV4 is used only for CV4.
      //  This one can be the same as for CV1
      //check the channels on CV1 and CV4 (Index:0 and 3)
      if ((channel == Cfg::Current_Part_cfg.midichan[Cfg::CV1_Out]) || \
          (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV4_Out]))
      {
        assign_index=0;
        //do actions on CV1 ... CV3
        if (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV1_Out]) {
          for (byte CVindex=0; CVindex<CV_amount - 1; CVindex++)
          {
            if (midi_Note[CVindex].midiPitch == -1) {
              pitchDACs[CVindex].setValue(_initNoteOn_DACvalue(pitch, CVindex));
              // setup velocity to assigned CV_Outs
              assign_index = 0;
              while (assign_index < Cfg::ASSIGN_OUT_AMOUNT-1) {
                if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_VELOCITY ) {
                  Cfg::gp_assign_objs[assign_index]->setupAssigned_CV_Out(CVindex, velocity);
                  // terminate the loop
                  break;
                }
                assign_index++;
              }
              _Gate_Set(CVindex, DATA_WRITE);
              Pitchsaved=true;
              break;
            } else {
              // increment nextnote index using in case of non free CV1...CV3
              pitch_ctrl.nextNoteOutput = (pitch_ctrl.nextNoteOutput + 1) % (CV_amount - 1);
            }
          }
          if (Pitchsaved==false) {
            //no empty storage found, fource the pitch to the nextNote - index
            // overwriting the old pitch with the new one
            _Gate_Clr(pitch_ctrl.nextNoteOutput, DATA_WRITE);
            pitchDACs[pitch_ctrl.nextNoteOutput].setValue(_initNoteOn_DACvalue(pitch, pitch_ctrl.nextNoteOutput));
            // setup velocity to assigned CV_Outs
            assign_index=0;
            while (assign_index < Cfg::ASSIGN_OUT_AMOUNT-1) {
              if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_VELOCITY ) {
                Cfg::gp_assign_objs[assign_index]->setupAssigned_CV_Out(pitch_ctrl.nextNoteOutput, velocity);
                // terminate the loop
                break;
              }
              assign_index++;
            }
            _Gate_Set(pitch_ctrl.nextNoteOutput, DATA_WRITE);
          } //end if (Pitchsaved==false)
        }//end if (channel == CV1 ... CV3

        //do actions on CV4 only (Index:3)
        if (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV4_Out]) {
          if (midi_Note[Cfg::CV4_Out].midiPitch != -1) {
            // Last Note forced if Pitch-storage is not free
            //  set gate off and overwrite the current pitch with the new one
            _Gate_Clrmask(GATE_4_BIT, DATA_WRITE);
          }
          pitchDACs[Cfg::CV4_Out].setValue(_initNoteOn_DACvalue(pitch, Cfg::CV4_Out));
          // setup velocity to assigned CV_Outs
          assign_index = 0;
          while (assign_index < Cfg::ASSIGN_OUT_AMOUNT-1) {
            if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_VELOCITY ) {
              Cfg::gp_assign_objs[assign_index]->setupAssigned_CV_Out(Cfg::CV4_Out, velocity);
              // terminate the loop
              break;
            }
            assign_index++;
          }
          _Gate_Setmask(GATE_4_BIT, DATA_WRITE);
        } //end if (channel == CV4
      } //end if (channel == CV1 or CV4
    } //end MODE_POLY_3_1
    break;
    case Cfg::MODE_POLY_4 :
    {
      if(channel == Cfg::Current_Part_cfg.midichan[Cfg::CV1_Out])
      {
        i=0;
        Pitchsaved=false;
        while (i < CV_amount) {
          if (midi_Note[i].midiPitch == -1) {
            Pitchsaved=true;
            break;
          } else {
            i++;
          }
        }
        if (Pitchsaved == false) {
          //force CV1 to have the new pitch (Last Note)
          i=0;
          _Gate_Clr(i, DATA_WRITE);
        }
        pitchDACs[i].setValue(_initNoteOn_DACvalue(pitch, i));
        // setup velocity to assigned CV_Outs
        assign_index=0;
        while (assign_index < Cfg::ASSIGN_OUT_AMOUNT) {
          if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_VELOCITY ) {
            Cfg::gp_assign_objs[assign_index]->setupAssigned_CV_Out(i, velocity);
            // terminate the loop
            break;
          }
          assign_index++;
        }
        _Gate_Set(i, DATA_WRITE);
      } //end if (midi-channel := CV1.channel)
    } //end MODE_POLY_4
    break;
    case Cfg::MODE_POLY_4_X:
    {
      //check if any configured Midi-channel is received.
      // if valid, handle the pitch
      if (_Is_configured_channel(channel) ) {
        for (byte CVindex=0; CVindex<CV_amount; CVindex++)
        {
          //search for channel-matching and assign the pitch
          if (channel == Cfg::Current_Part_cfg.midichan[CVindex]) {
            if (midi_Note[CVindex].midiPitch == -1) {
              pitchDACs[CVindex].setValue(_initNoteOn_DACvalue(pitch, CVindex));
              assign_index=0;
              while (assign_index < Cfg::ASSIGN_OUT_AMOUNT) {
                if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_VELOCITY ) {
                  Cfg::gp_assign_objs[assign_index]->setupAssigned_CV_Out(CVindex, velocity);
                  // terminate the loop
                  break;
                }
                assign_index++;
              }
              _Gate_Set(CVindex, DATA_WRITE);
              Pitchsaved=true;
              break;
            }
          }
        } //end for(CVindex=0 ...
        if (Pitchsaved==false) {
          //no empty storage found, fource the pitch to the first
          //  matching  midichannel index.
          for (byte CVindex=0; CVindex<CV_amount; CVindex++)
          {
            //overwrite the old pitch with the new one
            if (channel == Cfg::Current_Part_cfg.midichan[CVindex]) {
              _Gate_Clr(CVindex, DATA_WRITE);
              pitchDACs[CVindex].setValue(_initNoteOn_DACvalue(pitch, CVindex));
              // setup velocity to assigned CV_Outs
              assign_index=0;
              while (assign_index < Cfg::ASSIGN_OUT_AMOUNT) {
                if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_VELOCITY ) {
                  Cfg::gp_assign_objs[assign_index]->setupAssigned_CV_Out(CVindex, velocity);
                  // terminate the loop
                  break;
                }
                assign_index++;
              }
              _Gate_Set(CVindex, DATA_WRITE);
              break;
            }
          }
        } //end if (Pitchsaved==false)
      } //end if (_Is_configured_channel(channel) )
    } //end MODE_POLY_4_X
    break;
    case Cfg::MODE_POLY_ROUND :
    {
      //set pitch if 'midi-channel' is the first on (CV1) defined
      if (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV1_Out]) {
        i=0;
        Pitchsaved=false;
        while (i < CV_amount) {
          pitch_ctrl.nextNoteOutput += 1;
          pitch_ctrl.nextNoteOutput %= CV_amount;
          if (midi_Note[pitch_ctrl.nextNoteOutput].midiPitch == -1) {
            Pitchsaved=true;
            break;
          } else {
            i++;
          }
        }
        if (Pitchsaved == false) {
          //no empty storage found, so set the CV1 for that new pitch (Last Note)
          pitch_ctrl.nextNoteOutput = 0;
          _Gate_Clr(pitch_ctrl.nextNoteOutput, DATA_WRITE);
        }
        pitchDACs[pitch_ctrl.nextNoteOutput].setValue(_initNoteOn_DACvalue(pitch, pitch_ctrl.nextNoteOutput));
        // setup velocity to assigned CV_Outs
        assign_index=0;
        while (assign_index < Cfg::ASSIGN_OUT_AMOUNT) {
          if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_VELOCITY ) {
            Cfg::gp_assign_objs[assign_index]->setupAssigned_CV_Out(pitch_ctrl.nextNoteOutput, velocity);
            // terminate the loop
            break;
          }
          assign_index++;
        } //end while()
        _Gate_Set(pitch_ctrl.nextNoteOutput, DATA_WRITE);
      } //end if (midi-channel := 1.channel)
    } //end MODE_POLY_ROUND
    break;
    case Cfg::MODE_MONO_LAST_ANY :
    {
      //set pitch if 'midi-channel' is the last on (CV1) defined
      if (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV1_Out]) {
        _Gate_Clrmask((GATE_1_BIT|GATE_2_BIT|GATE_3_BIT|GATE_4_BIT), DATA_WRITE);
        for (uint8_t i=0; i < CV_amount; i++) {
          midi_Note[i].midiPitch = pitch;
          pitchDACs[i].setValue(_initNoteOn_DACvalue(pitch, i));
        }
        for (uint8_t assign_index=0; assign_index < Cfg::ASSIGN_OUT_AMOUNT; assign_index++) {
          if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_VELOCITY ) {
            Cfg::gp_assign_objs[assign_index]->setupAllAssigned_CV_Outs(velocity);
            // terminate the loop
            break;
          }
        }
        _Gate_Setmask((GATE_1_BIT|GATE_2_BIT|GATE_3_BIT|GATE_4_BIT), DATA_WRITE);
      } //end if (midi-channel := 1.channel)
    } //end MODE_MONO_LAST_ANY
    break;
    case Cfg::MODE_MONO_FIRST :
    {
      //set pitch if 'midi-channel' is the first on (CV1) defined
      if (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV1_Out]) {
        if (midi_Note[Cfg::CV1_Out].midiPitch == -1) {
          _Gate_Clrmask((GATE_1_BIT|GATE_2_BIT|GATE_3_BIT|GATE_4_BIT), DATA_WRITE);
          for (uint8_t i=0; i < CV_amount; i++) {
            midi_Note[i].midiPitch = pitch;
            pitchDACs[i].setValue(_initNoteOn_DACvalue(pitch, i));
          }
          for (uint8_t assign_index=0; assign_index < Cfg::ASSIGN_OUT_AMOUNT; assign_index++) {
            if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_VELOCITY ) {
              Cfg::gp_assign_objs[assign_index]->setupAllAssigned_CV_Outs(velocity);
              // terminate the loop
              break;
            }
          }
          _Gate_Setmask((GATE_1_BIT|GATE_2_BIT|GATE_3_BIT|GATE_4_BIT), DATA_WRITE);
        }
      } //end if (midi-channel := 1.channel)
    } //end MODE_MONO_FIRST
    break;
    default :
    break;
  }
}

/**
 * @brief Note OFF,  Callback function.
 * @param [in ]   channel   current midi-channel (1 to 16)
 * @param [in ]   pitch     current pitch to be set off
 * @param [in ]   velocity  current velocity to be set off
 */
void handleNoteOff(byte channel, byte pitch, byte velocity)
{
  //wait if data is currently updated
  while (Cfg::gdata_update_Semaphore) {};

  uint8_t i = 0;
  uint8_t is_off=0;

  switch (Cfg::Current_Part_cfg.run_mode)
  {
    case Cfg::MODE_DUO :
    {
      is_off=0;
      // check for odd unused ports:CV1 and CV3 -> (index:0 and 2)
      if ((channel == Cfg::Current_Part_cfg.midichan[Cfg::CV1_Out]) || \
          (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV3_Out]))
      {
        if ((midi_Note[Cfg::CV1_Out].midiPitch == pitch) || (midi_Note[Cfg::CV3_Out].midiPitch == pitch)) {
          midi_Note[Cfg::CV1_Out].midiPitch = -1;
          midi_Note[Cfg::CV3_Out].midiPitch = -1;
          _Gate_Clrmask((GATE_1_BIT|GATE_3_BIT), DATA_WRITE);
          is_off++;
        }
      }
      //check for even unused ports:CV2 and CV4 -> (index:1 and 3)
      if ((channel == Cfg::Current_Part_cfg.midichan[Cfg::CV2_Out]) || \
          (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV4_Out]))
      {
        if ((midi_Note[Cfg::CV2_Out].midiPitch == pitch) || (midi_Note[Cfg::CV4_Out].midiPitch == pitch)) {
          midi_Note[Cfg::CV2_Out].midiPitch = -1;
          midi_Note[Cfg::CV4_Out].midiPitch = -1;
          _Gate_Clrmask((GATE_2_BIT|GATE_4_BIT), DATA_WRITE);
          is_off++;
        }
      }
    } //end MODE_DUO
    break;
    case Cfg::MODE_POLY_ROUND :
    {
      // only Midi-channel for CV1 is handeled in this mode
      if (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV1_Out]) {
        i = 0;
        while (i < CV_amount) {
          if (midi_Note[i].midiPitch == pitch) {
            _Gate_Clr(i, DATA_WRITE);
            midi_Note[i].midiPitch = -1;
          }
          i++;
        }
      } //end if(channel == CV1 ...
    } //end MODE_POLY_ROUND
    break;
    case Cfg::MODE_POLY_3_1:
    {
      // only Midi-channels for CV1 and CV4 are handeled in this mode
      if ((channel == Cfg::Current_Part_cfg.midichan[Cfg::CV1_Out]) || \
          (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV4_Out]))
      {
        //do actions on CV1 ... CV3
        if (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV1_Out]) {
          i=0;
          while (i < CV_amount - 1) {
            if (midi_Note[i].midiPitch == pitch) {
              _Gate_Clr(i, DATA_WRITE);
              midi_Note[i].midiPitch = -1;
            }
            i++;
          }
        } //end if(channel == CV1...

        //do actions on CV4 only
        if (channel == Cfg::Current_Part_cfg.midichan[Cfg::CV4_Out]) {
          if (midi_Note[Cfg::CV4_Out].midiPitch == pitch) {
            _Gate_Clrmask(GATE_4_BIT, DATA_WRITE);
            midi_Note[Cfg::CV4_Out].midiPitch = -1;
          }
        }
      } //end if(channel == CV1 or CV4 ...
    } //end MODE_POLY_3_1
    break;
    case Cfg::MODE_POLY_4 :
      //no break-statement
    case Cfg::MODE_POLY_4_X:
    {
      i=0;
      is_off=0;
      while (i < CV_amount) {
        if ((midi_Note[i].midiPitch == pitch) && \
            (channel == Cfg::Current_Part_cfg.midichan[i]))
        {
          _Gate_Clr(i, DATA_WRITE);
          midi_Note[i].midiPitch = -1;
          is_off++;
        }
        i++;
      }
      if (is_off==0) {
        i=0;
        //pitch not found in assigned channels, so
        // remove that pitch from any channel
        while (i < CV_amount) {
          if (midi_Note[i].midiPitch == pitch) {
            _Gate_Clr(i, DATA_WRITE);
            midi_Note[i].midiPitch = -1;
          }
          i++;
        }
      } //end if(is_off=0 ...
    } //end MODE_POLY_4_X
    break;
    case Cfg::MODE_MONO_LAST_ANY :
    {
      i=0;
      // handling for all CV-Out's with pitch saved for CV1.
      if (midi_Note[Cfg::CV1_Out].midiPitch == pitch) {
        _Gate_Clrmask((GATE_1_BIT|GATE_2_BIT|GATE_3_BIT|GATE_4_BIT), DATA_WRITE);
        while (i < CV_amount) {
          midi_Note[i].midiPitch = -1;
          i++;
        }
      }
    } //end MODE_MONO_LAST_ANY
    break;
    case Cfg::MODE_MONO_FIRST :
    {
      i=0;
      // handling for all CV-Out's with pitch saved for CV1.
      if (midi_Note[Cfg::CV1_Out].midiPitch == pitch) {
        _Gate_Clrmask((GATE_1_BIT|GATE_2_BIT|GATE_3_BIT|GATE_4_BIT), DATA_WRITE);
        while (i < CV_amount) {
          midi_Note[i].midiPitch = -1;
          i++;
        }
      }
    } //end MODE_MONO_FIRST
    break;
    default:
      //reset all CV- and Gate-outputs
      _Gate_Clrmask((GATE_1_BIT|GATE_2_BIT|GATE_3_BIT|GATE_4_BIT), DATA_WRITE);
      i=0;
      while (i < CV_amount) {
        midi_Note[i].midiPitch = -1;
        midi_Note[i].glide_offset = 0;
        i++;
      }
    break;
  }
}

/**
 * @brief Set pitchband value,  Callback function.
 * @param [in ]   channel   current midi-channel (1 to 16)
 * @param [in ]   bend      pitchband value to be set
 */
void handlePitchBend(byte channel, int bend)
{
  //wait if data is currently updated
  while (Cfg::gdata_update_Semaphore) {};

  pitch_ctrl.bendOffset = bend >> 4;

  pitchDACs[Cfg::CV1_Out].setValue(midi_Note[Cfg::CV1_Out].BaseDACvalue + pitch_ctrl.bendOffset);
  pitchDACs[Cfg::CV2_Out].setValue(midi_Note[Cfg::CV2_Out].BaseDACvalue + pitch_ctrl.bendOffset);
  pitchDACs[Cfg::CV3_Out].setValue(midi_Note[Cfg::CV3_Out].BaseDACvalue + pitch_ctrl.bendOffset);
  pitchDACs[Cfg::CV4_Out].setValue(midi_Note[Cfg::CV4_Out].BaseDACvalue + pitch_ctrl.bendOffset);
}

static uint8_t _clockcounter = 6; /**< clockcounter set default to  1/16 */
/**
 * @brief Handle midi-clock info,  Callback function.
 */
void handleClock(void)
{
  //wait if data is currently updated
  while (Cfg::gdata_update_Semaphore) {};

  digitalWriteFast(QuadSet::MIDI_CLOCK, LOW);
  if (_clockcounter == 0) {
    digitalWriteFast(QuadSet::MIDI_CLOCK, HIGH);
    _clockcounter = Cfg::Current_Part_cfg.clock_div;
  }
  _clockcounter = (_clockcounter > 0) ? --_clockcounter : 0;
}

/**
 * @brief Handle midi-start info,  Callback function.
 */
void handleStart(void)
{
  //reset clockdivider
  _clockcounter = 0;
  digitalWriteFast(QuadSet::MIDI_RESET, LOW);
}

/**
 * @brief Handle midi-continue info,  Callback function.
 */
void handleContinue(void)
{
  digitalWriteFast(QuadSet::MIDI_RESET, LOW);
}

/**
 * @brief Handle midi-stop info,  Callback function.
 */
void handleStop(void)
{
  //reset clockdivider
  _clockcounter = 0;
  digitalWriteFast(QuadSet::MIDI_CLOCK, LOW);
  digitalWriteFast(QuadSet::MIDI_RESET, HIGH);
}

/**
 * @brief Handle midi-systemreset info,  Callback function.
 */
void handleSystemReset(void)
{
  //wait if data is currently updated
  while (Cfg::gdata_update_Semaphore) {};

  _Gate_Clrmask((GATE_1_BIT|GATE_2_BIT|GATE_3_BIT|GATE_4_BIT));
  digitalWriteFast(QuadSet::CV_OUT_OFFSET_1, HIGH);
  digitalWriteFast(QuadSet::CV_OUT_OFFSET_2, HIGH);

  uint8_t i=0;
  while (i < CV_amount) {
    midi_Note[i].midiPitch = -1;
    midi_Note[i].BaseDACvalue = 0;
    midi_Note[i].LastDACvalue = 0;
    midi_Note[i].glide_offset = 0;
    midi_Note[i].TargetPitchfraction = 0;
    midi_Note[i].GlidePitchmulti = 0;
    pitchDACs[i].setValue(0);
    if ( Cfg::gp_assign_objs[i]->AssignMode() == Cfg::CFG_MODE_VELOCITY ) {
      Cfg::gp_assign_objs[i]->setupDAC((Cfg::eassign_CV_out_t)i, 0);
    }
    i++;
  }
  digitalWriteFast(QuadSet::MIDI_RESET, HIGH);
}

/**
 * @brief Set channelpreasure value,  Callback function.
 * @param [in ]   channel   current midi-channel (1 to 16)
 * @param [in ]   pressure  channel-preasure value to be set
 */
void handleAfterTouchChannel(byte channel, byte pressure)
{
  uint16_t dac_value;
  //wait if data is currently updated
  while (Cfg::gdata_update_Semaphore) {};
  // check channel-number and set pressure if configured
  if (_Is_configured_channel(channel) ) {
    for (uint8_t CVindex=0; CVindex<CV_amount; CVindex++) {
      if (channel == Cfg::Current_Part_cfg.midichan[CVindex]) {
        midi_Note[CVindex].aftertouch = pressure;
        // calculate DAC-value (in %) and assign it to configured CV_Out
        for (uint8_t assign_index=0; assign_index < Cfg::ASSIGN_OUT_AMOUNT; assign_index++) {
          if (( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_CH_AFTER ) || \
              ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_CH_AFT_BI ))
          {
            dac_value = pressure * Cfg::gp_assign_objs[assign_index]->Getfactor();
            if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_CH_AFT_BI ) {
              // dac = (pressure(max:127) * %(max:127)) / 8  100%/8 ->> ~12:= dac-factor
              //setup port for -2.5 ... +2.5 Volt range
              dac_value >>= 3;
              Cfg::gp_assign_objs[assign_index]->setupAllAssigned_CV_HW_Offsets(QuadSet::On);
            } else {
              // dac = (pressure(max:127) * %(max:127)) / 4  100%/4 ->> 25:= dac-factor
              //setup port for 0 ... +8 Volt range
              dac_value >>= 2;
              Cfg::gp_assign_objs[assign_index]->setupAllAssigned_CV_HW_Offsets(QuadSet::Off);
            }
            // check maxvalue
            if (dac_value >= 0x1000) dac_value = 0x0FFF;
            Cfg::gp_assign_objs[assign_index]->setupAllAssigned_CV_Outs(dac_value);
            break;
          }
        } //end for(assign_index)
      } //end if(channel)
    } //end for(CVindex)
  } //end if(Is_configured)
}

/**
 * @brief Set Midi-CC value,  Callback function.
 * @param [in ]   channel   current midi-channel (1 to 16)
 * @param [in ]   number    Midi-CC value to be set (0 to 127)
 * @param [in ]   value     CC value to be changed (0 to 127)
 *
 *  Enumeration of Control Change command numbers. \n
 *  See the detailed controllers numbers & description \n
 *  here:  http://www.somascape.org/midi/tech/spec.html#ctrlnums
 */
void handleControlChange(byte channel, byte number, byte value)
{
/*
 *   0 - 63  High resolution continuous controllers (0-31 = MSB; 32-63 = LSB)
 *  64 - 69  Switches
 *  70 -119  Low resolution continuous controllers
 * 120 -127  Channel Mode messages
 */
 /*
  * Meaning                     CC#
  * =================================
  * High Resolution (MSB)
  * ----------------------------------
    BankSelect  (MSB)           = 0,
    ModulationWheel (MSB)       = 1,
    Breath-/Aftertouch (MSB)    = 2,
    FootController (MSB)        = 4,
    PortamentoTime(Glide)  (MSB)= 5,
    DataEntry (MSB)             = 6,
    Channel Volume (MSB)        = 7,
    Expression (MSB)            = 11,
  * ----------------------------------
  * High Resolution (LSB)
  * ----------------------------------
    BankSelect  (LSB)           = 32,
    ModulationWheel (LSB)       = 33,
    Breath-/Aftertouch (LSB)    = 34,
    PortamentoTime (LSB)        = 37,
    DataEntry (LSB)             = 38,
    Channel Volume (LSB)        = 39,
    Expression (LSB)            = 43,
    // Switches --------------------
    Sustain    On/Off           = 64,
    Portamento On/Off           = 65,
    Sostenuto  On/Off           = 66,
    SoftPedal  On/Off           = 67,
    Legato     On/Off           = 68,
    Hold                        = 69,
    Portamentocontrol           = 84,
    All Sound Off               = 120,
    ResetAllControllers         = 121,
    AllNotesOff                 = 123,
  */

  //wait if data is currently updated
  while (Cfg::gdata_update_Semaphore) {};
  uint16_t dac_value;

  switch (number) {
    case BANKSELECT_MSB:
      //nothing to do
    break;
    case BANKSELECT_LSB:
      //nothing to do
    break;
    case MODULATIONWHEEL_MSB:     // range: (0...32767; MSB & LSB)
      midi_cc.mod_wheel.ibytes.msb = value;
      for (uint8_t assign_index=0; assign_index < Cfg::ASSIGN_OUT_AMOUNT; assign_index++) {
        if (( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_CC1 ) || \
            ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_CC1_BI ))
        {
          // calculate DAC-value
          dac_value =  (midi_cc.mod_wheel.wrd >> 6);                    // range: (0...511)
          dac_value *= Cfg::gp_assign_objs[assign_index]->Getfactor();  // range: (0...51100) for 100%
          if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_CC1_BI ) {
            //setup port for -2.5 ... +2.5 Volt range
            dac_value >>= 5;  // (value/32) // ~100%/3:=dac-factor      // range: (0... 1596) for 100%
            Cfg::gp_assign_objs[assign_index]->setupAllAssigned_CV_HW_Offsets(QuadSet::On);
          } else {
            dac_value >>= 4;  // (value/16) // ~100%/6:=dac-factor      // range: (0... 3193) for 100%
            Cfg::gp_assign_objs[assign_index]->setupAllAssigned_CV_HW_Offsets(QuadSet::Off);
          }
          // check maxvalue
          if (dac_value >= 0x1000) dac_value = 0x0FFF;
          Cfg::gp_assign_objs[assign_index]->setupAllAssigned_CV_Outs(dac_value);
          break;
        }
      }
    break;
    case MODULATIONWHEEL_LSB:
      midi_cc.mod_wheel.ibytes.lsb = value;
    break;
    case BREATH_AFTERTOUCH_MSB:
      midi_cc.breath_after.ibytes.msb = value;
    break;
    case BREATH_AFTERTOUCH_LSB:
      midi_cc.breath_after.ibytes.lsb = value;
    break;
    case PORTAMENTOTIME_MSB:      // range: 0...127
      // using only MSB value
      // set Portamento (Glide) to value (range:0...127) where 0 is off
      Cfg::Current_Part_cfg.portamento = value;
    break;
    case PORTAMENTOTIME_LSB:
      // unused
    break;
    case PORTAMENTO_ONOFF:
      //used for On/Off
      // set Glide:off or on
      midi_cc.glide_on = (value < 64 ) ? false : true;
    break;
    case PORTAMENTOCONTROL:   //PTC message
      // When a Note On message is received after a PTC message,
      // the voice's pitch glides from the key number specified in the PTC message
      // to the new Note On's pitch at the rate set by Controller 5 (Portamento Time),
      // ignoring the current status of Controller 65 (Portamento On/Off).
      // A PTC message only affects the next Note On received on the relevant MIDI channel.
      //  key (pitch) from where the portamente/glide starts
    break;
    case ALLSOUND_OFF:
      reset_Gate_Note_values();
    break;
    case ALLNOTES_OFF:
      reset_Gate_Note_values();
    break;
    case EXPRESSION_MSB:          // range: (0...32767; MSB & LSB)
      midi_cc.expression.ibytes.msb = value;
      for (uint8_t assign_index=0; assign_index < Cfg::ASSIGN_OUT_AMOUNT; assign_index++) {
        if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_EXPRESS ) {
          // calculate DAC-value
          dac_value =  (midi_cc.expression.wrd >> 6);                   // range: (0...511)
          dac_value *= Cfg::gp_assign_objs[assign_index]->Getfactor();  // range: (0...51100) for 100%
          dac_value >>= 4;  // (value/16) // ~100%/6:=dac-factor        // range: (0... 3193) for 100%
          // check maxvalue
          if (dac_value >= 0x1000) dac_value = 0x0FFF;
          Cfg::gp_assign_objs[assign_index]->setupAllAssigned_CV_Outs(dac_value);
          Cfg::gp_assign_objs[assign_index]->setupAllAssigned_CV_HW_Offsets(QuadSet::Off);
          break;
        }
      }
    break;
    case VOLUME_MSB:              // range: (0...32767; MSB & LSB)
      midi_cc.channel_volume.ibytes.msb = value;
      for (uint8_t assign_index=0; assign_index < Cfg::ASSIGN_OUT_AMOUNT; assign_index++) {
        if ( Cfg::gp_assign_objs[assign_index]->AssignMode() == Cfg::CFG_MODE_VOLUME ) {
          // calculate DAC-value
          dac_value =  (midi_cc.channel_volume.wrd >> 6);               // range: (0...511)
          dac_value *= Cfg::gp_assign_objs[assign_index]->Getfactor();  // range: (0...51100) for 100%
          dac_value >>= 4;  // (value/16) // ~100%/6:=dac-factor        // range: (0... 3193) for 100%
          // check maxvalue
          if (dac_value >= 0x1000) dac_value = 0x0FFF;
          Cfg::gp_assign_objs[assign_index]->setupAllAssigned_CV_Outs(dac_value);
          Cfg::gp_assign_objs[assign_index]->setupAllAssigned_CV_HW_Offsets(QuadSet::Off);
          break;
        }
      }
    break;
    case EXPRESSION_LSB:
      midi_cc.expression.ibytes.lsb = value;
    break;
    case VOLUME_LSB:
      midi_cc.channel_volume.ibytes.lsb = value;
    break;
    default:
    break;
  }
}

/**
 * @brief Set programm-change,  Callback function.
 * @param [in ]   channel   current midi-channel (1 to 16)
 * @param [in ]   number    programm-number to be set
 */
void handleProgramChange(byte channel, byte number)
{ //call Config-Setup for that Program number.

}

/**
 * @brief reset all Gate- and CV-Output values.
 * @see   Menu Panic-selection (case PANIC) and CC All notes/sound Off
 */
void reset_Gate_Note_values(void)
{
  // Reset Gates
  _Gate_Clrmask((GATE_1_BIT|GATE_2_BIT|GATE_3_BIT|GATE_4_BIT));
  // Set controls
  digitalWriteFast(QuadSet::CV_OUT_OFFSET_1, HIGH);
  digitalWriteFast(QuadSet::CV_OUT_OFFSET_2, HIGH);
  // Reset Notevalues
  uint8_t i=0;
  while (i < CV_amount) {
    midi_Note[i].midiPitch = -1;
    pitchDACs[i].setValue(0);
    Cfg::gp_assign_objs[i]->setDAC((Cfg::eassign_CV_out_t)i, 0);
    i++;
  }
  pitch_ctrl.nextNoteOutput = 0;
}

/**
 * @brief checking Glide internal control-infos to handle pitches.
 * @see   MidiQuad.ino (loop call)
 */
void checkMidiCtrlValues(void) {
  // do nothing, if portamento is 'off' and ctrl-value update currently running
  if ((QuadMidi::IsGlideOn() == false) || Cfg::gdata_update_Semaphore) {
    _checkMidiCtrl_Timer = millis();
    return;
  }
  // check values every Ctrl_timer 'ticks'
  if ((millis() - _checkMidiCtrl_Timer) > 1) {
    _checkMidiCtrl_Timer = millis();

    uint8_t CV_index;
    CV_index=0;
    while (CV_index<CV_amount) {
      if (midi_Note[CV_index].midiPitch != -1) {
        // note-CV is on, do Glidepitch calcualtion
        if (abs(midi_Note[CV_index].glide_offset) > 0) {
          _nextGlidePitchmulti(CV_index);
          midi_Note[CV_index].glide_offset = midi_Note[CV_index].BaseDACvalue - midi_Note[CV_index].GlidePitchmulti / Glide_multiply;
          pitchDACs[CV_index].setValue(_calcDACvalue(midi_Note[CV_index].midiPitch, CV_index));
        } else {
          midi_Note[CV_index].glide_offset = 0;
          midi_Note[CV_index].GlidePitchmulti = 0;
        }
      }
      CV_index++;
    } //end while()
  } //end if(millis() - ...)
}

/**
 * @brief reset internal control-infos.
 * @see   MidiQuad.ino (setup call)
 */
void resetMidiCtrlValues(void) {
  uint8_t CV_index=0;
  while (CV_index<CV_amount) {
    midi_Note[CV_index].midiPitch   = -1;
    midi_Note[CV_index].LastDACvalue= 0;
    midi_Note[CV_index].BaseDACvalue= 0;
    midi_Note[CV_index].glide_offset= 0;
    midi_Note[CV_index].TargetPitchfraction = 0;
    midi_Note[CV_index].GlidePitchmulti = 0;
    CV_index++;
  }
  Cfg::gdata_update_Semaphore = false;
  _checkMidiCtrl_Timer = millis();
}

/**
 * @brief lightning up all LED's in sequence.
 * @see   MidiQuad.ino (setup call)
 */
void LED_check(void) {
  uint8_t gate_nr=1;
  for (gate_nr=1; gate_nr <= 8; gate_nr++) {
    Gate_Ctrl.BitposSet(gate_nr-1, DATA_WRITE);
    delay(100);
  }
  delay(100);
  digitalWriteFast(QuadSet::MIDI_CLOCK, HIGH);
  delay(300);
  digitalWriteFast(QuadSet::MIDI_CLOCK, LOW);
  digitalWriteFast(QuadSet::MIDI_RESET, HIGH);
  delay(500);
  for (gate_nr=1; gate_nr <= 8; gate_nr++) {
    Gate_Ctrl.BitposClr(gate_nr-1, DATA_WRITE);
    delay(100);
  }
  digitalWriteFast(QuadSet::MIDI_RESET, LOW);
}

/**
 * @brief Returns glide-on staus true if set, else false.
 * @see   MidiQuad.ino (setup call)
 */
bool IsGlideOn(void) {
  return midi_cc.glide_on;
}

/**
 * @brief Sets glide status flag.
 * @param [in ]   flag   current midi-channel (1 to 16)
 */
void SetGlide(bool flag) {
  midi_cc.glide_on = flag;
}

/**
 * @brief Set bit in Gate-control with bitmask.
 * @param [in ]   bitmask     bit to be set, range: (01,02,04,08,10,20,40,80)hex
 * @param [in ]   writeflag   true if write is requested, else default:false
 */
void _Gate_Setmask(const QuadSet::gate_mask_t bitmask, bool writeflag) {
  bitmask_t Setbyte = Cfg::g_assign_gates.addAssignedGates(Gate_Ctrl.GetCtrl_Byte() | bitmask);
  Gate_Ctrl.writeData(Setbyte, writeflag);
}

/**
 * @brief Clear bit in Gate-control with bitmask.
 * @param [in ]   bitmask     bit to be cleared, range: (01,02,04,08,10,20,40,80)hex
 * @param [in ]   writeflag   true if write is requested, else default:false
 */
void _Gate_Clrmask(const QuadSet::gate_mask_t bitmask, bool writeflag) {
  bitmask_t Clrbyte = Cfg::g_assign_gates.addAssignedGates(Gate_Ctrl.GetCtrl_Byte() & (uint8_t)~bitmask);
  Gate_Ctrl.writeData(Clrbyte, writeflag);
}

/**
 * @brief Set bit in Gate-control at CVindex-position.
 * @param [in ]   CVindex     bit to be set, range: (0...3)
 * @param [in ]   writeflag   true if write is requested, else default:false
 */
void _Gate_Set(const uint8_t CVindex, bool writeflag) {
  Gate_Ctrl.BitposSet(CVindex, false);
  bitmask_t Setbyte = Cfg::g_assign_gates.addAssignedGates(Gate_Ctrl.GetCtrl_Byte());
  Gate_Ctrl.writeData(Setbyte, writeflag);
}

/**
 * @brief Clear bit in Gate-control at CVindex-position.
 * @param [in ]   CVindex     bit to be cleared, range: (0...3)
 * @param [in ]   writeflag   true if write is requested, else default:false
 */
void _Gate_Clr(const uint8_t CVindex, bool writeflag) {
  Gate_Ctrl.BitposClr(CVindex, false);
  bitmask_t Clrbyte = Cfg::g_assign_gates.addAssignedGates(Gate_Ctrl.GetCtrl_Byte());
  Gate_Ctrl.writeData(Clrbyte, writeflag);
}

/**
 * @brief Check of midi-channel available in current configuration.
 * @param [in ]   channel   current midi-channel (1 to 16)
 * @return true if channel is in configured range, else false
 */
bool _Is_configured_channel(byte channel)
{
  bool Is=false;
  //if channel is in configured range return true else false
  if (memchr(Cfg::Current_Part_cfg.midichan, channel, sizeof(Cfg::Current_Part_cfg.midichan)) != NULL) {
    Is=true;
  }
  return Is;
}

/**
 * @brief Initial DAC value corrected with adjustment-values.
 * @param [in ]   midipitch   pitch-value to be set
 * @param [in ]   CV_index    index for CV-Out range: (0...3)
 * @return calculated dac value for midipitch
 */
int16_t _initNoteOn_DACvalue(uint8_t midipitch, uint8_t CV_index) {
  int16_t rtnvalue=0;
  if (CV_index<CV_amount) {
    //save previous value at first
    midi_Note[CV_index].LastDACvalue = midi_Note[CV_index].BaseDACvalue;
    //set new basevalue
    midi_Note[CV_index].BaseDACvalue=_baseDACvalue(midipitch);
    _setGlideParameter(CV_index);
    rtnvalue=_calcDACvalue(midipitch, CV_index);
    midi_Note[CV_index].midiPitch=midipitch;
  } else {
    midi_Note[Cfg::CV1_Out].BaseDACvalue=_baseDACvalue(midipitch);
    rtnvalue=midi_Note[Cfg::CV1_Out].BaseDACvalue + pitch_ctrl.bendOffset;
    midi_Note[Cfg::CV1_Out].midiPitch=midipitch;
  }
  return rtnvalue;
}

/**
 * @brief DAC value corrected with adjustment-values from eeprom.
 * @param [in ]   midipitch   pitch-value to be set
 * @param [in ]   CV_index    index for CV-Out range: (0...3)
 * @return corrected dac value for midipitch
 */
int16_t _calcDACvalue(const uint8_t & midipitch , const uint8_t & CV_index) {
  int16_t rtnvalue=0;
  if (CV_index<CV_amount) {
    midi_Note[CV_index].BaseDACvalue=_baseDACvalue(midipitch);
    int16_t correction_value = MQ_adjust::dac_correction(midipitch, CV_index);
    rtnvalue =  ( midi_Note[CV_index].BaseDACvalue + \
                  correction_value + \
                  pitch_ctrl.bendOffset - \
                  midi_Note[CV_index].glide_offset
                );
  }
  return rtnvalue;
}

/**
 * @brief Set parameter Glide for CV-Out.
 * @param [in ]   CV_index    index for CV-Out range: (0...3)
 */
void _setGlideParameter(uint8_t CV_index) {
  if (CV_index >= CV_amount) return;

  if (Cfg::Current_Part_cfg.portamento == 0) {
    midi_Note[CV_index].glide_offset= 0;
  } else {
    //calculate glide_offset startvalues
    midi_Note[CV_index].TargetPitchfraction = midi_Note[CV_index].BaseDACvalue * Glide_multiply / Cfg::Current_Part_cfg.portamento;
    midi_Note[CV_index].GlidePitchmulti = midi_Note[CV_index].LastDACvalue * Glide_multiply;
    midi_Note[CV_index].glide_offset = midi_Note[CV_index].BaseDACvalue - midi_Note[CV_index].LastDACvalue;
  }
}

/**
 * @brief Calculation of next Glide fraction-value.
 * @param [in ]   CV_index    index for CV-Out range: (0...3)
 * @see used in: checkMidiCtrlValues()
 *
 * Calculation of glide-pitch \n
 * Glide_multiply * GP_t+1 = Glide_multiply * GP_t + Glide_multiply / GF * (TP - GP_t) \n
 *  where: \n
 *    GP_t+1 := GlidePitch at Timestep + 1 \n
 *    GP_t   := GlidePitch at Timestep \n
 *    GF     := GlideFactor (portamento) \n
 *    TP     := TargetPitch (to be reached after end of Glide) \n
 *    Glide_multiply := factor for higher resolution (512)
 *
 */
void _nextGlidePitchmulti(const uint8_t & CV_index) {
  uint16_t GlidePitchfraction = midi_Note[CV_index].GlidePitchmulti / (uint16_t)Cfg::Current_Part_cfg.portamento;
  uint16_t diff_fraction = midi_Note[CV_index].TargetPitchfraction - GlidePitchfraction;
  midi_Note[CV_index].GlidePitchmulti = midi_Note[CV_index].GlidePitchmulti + diff_fraction;
}

} //end namespace QuadMidi

