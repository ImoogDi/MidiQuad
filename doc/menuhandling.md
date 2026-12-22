#  MidiQuad
 Menu-Handling of MidiQuad 8 channel Midi to CV/Gate eurorack-modul.

**Table of Contents**

- [Basics](#basics)
- [Adjustment](#adjustment)
- [Settings](#settings)
- [License](#license)

## Basics<a name="basics"></a>

- Main Overview  
![Main Overview](./pictures/menu/MQ_menu_basics.png)

### Display

- 1.3´´ OLED-Display 128x64 pixels (I2C-interface, SH1106-type).

### Push-Encoder handling

- **[Turn]** turn the encoder CCW for decrements and CW for increments.
- **[Short Press]** a short click on Push-Button.
- **[Double Press]** two short clicks on Push-Button.
- **[Long Press]** keep the Push-Button pressed for at leased 1.3 seconds.

### CV1...CV4 / Gate1...Gate4 / LED1...LED4

- CV1...CV4       Outputs for Pitch-Voltages (Range: 0-8V, 1Volt/Octave)  
- Gate1...Gate4   Gate-Control voltage assigned to CV1-CV4 (Range: 0/5V)  
- LED1...LED4     Four LED's assigned to Gate1-Gate4.  

The assignment of voltages is dependent on the current 'Run-Mode' 
(e.g. Mode: 'MonoFirst' differs to 'Poly4').

### CV5...CV8

- CV5...CV8       Midi CC-assignment Voltages (Range: 0-8V)  

Following Midi-CC messages are assignable  

- 'Assign CV' Menu:  
![Assign CV](./pictures/menu/MidiQuad_Settings_Assign_CV.png)
<br>
    <table>
        <tr>
            <th>Name</th>
            <th>Function</th>
            <th>Value<br>(default)</th>
            <th>Voltage Range<br>(max)</th>
        </tr>
        <tr>
            <td>Vel</td>
            <td>Velocity</td>
            <td>100%</td>
            <td>0...8Volt</td>
        </tr>
        <tr>
            <td>Vol</td>
            <td>Volumne</td>
            <td>100%</td>
            <td>0...8Volt</td>
        </tr>
        <tr>
            <td>CC1</td>
            <td>CC1 Mod-Wheel message</td>
            <td>100%</td>
            <td>0...8Volt</td>
        </tr>
        <tr>
            <td>CC1-</td>
            <td>CC1 Mod-Wheel message<br>
                (only available at CV7, CV8).
            </td>
            <td>100%</td>
            <td>-2.5...+2.5Volt</td>
        </tr>
        <tr>
            <td>CAt</td>
            <td>CC aftertouch</td>
            <td>100%</td>
            <td>0...8Volt</td>
        </tr>
        <tr>
            <td>CAt-</td>
            <td>CC aftertouch<br>
                (only available at CV7, CV8).
            </td>
            <td>100%</td>
            <td>-2.5...+2.5Volt</td>
        </tr>
        <tr>
            <td>Expr</td>
            <td>Expression</td>
            <td>100%</td>
            <td>0...8Volt</td>
        </tr>
    </table>

### Gate5...Gate8 / LED5...LED8

- Gate5...Gate8   Gates assignable to LFO, gated LFO or Logic values (Range: 0/5V)  

Following Gate-assignments are possible:  

- 'AssignGate' Menu:  
![Assign Gate](./pictures/menu/MidiQuad_Settings_AssignGate.png)
<br>
        <table>
            <tr>
                <th>Name</th>
                <th>Function</th>
                <th>Value<br>(example)</th>
                <th>Comment</th>
            </tr>
            <tr>
                <td>LFO1</td>
                <td>LFO<br>Freq-range: 0.1 - 200.0 Hz</td>
                <th>12.3</th>
                <td>LFO1 only on Gate5.</td>
            </tr>
            <tr>
                <td>LFO2</td>
                <td>LFO<br>Freq-range: 0.1 - 200.0 Hz</td>
                <th>32.1</th>
                <td>LFO2 only on Gate6.</td>
            </tr>
            <tr>
                <td>LFG1</td>
                <td>gated LFO<br>Freq-range: 0.1 - 200.0 Hz<br>
                    LFG1 start/stop with Gate1.
                </td>
                <th>198.3</th>
                <td>LFG1 only on Gate5.</td>
            </tr>
            <tr>
                <td>LFG2</td>
                <td>gated LFO<br>Freq-range: 0.1 - 200.0 Hz<br>
                    LFG2 start/stop with Gate2.
                </td>
                <th>0.2</th>
                <td>LFG2 only on Gate6.</td>
            </tr>
            <tr>
                <td>OR</td>
                <td>Logic OR<br>
                    any active state of selected Gate1...4 will set the assigned Gate-Out.<br>
                    (example sets Gate-Out active, if Gate3 or Gate4 are active)
                </td>
                <th>34</th>
                <td>selectable for Gate1...4.<br>
                    assignable to Gate5...8.
                </td>
            </tr>
            <tr>
                <td>XOR</td>
                <td>Logic XOR<br>
                    selected Gate1...4 will only set the assigned Gate-Out, if active states are not equal.<br>
                    (example sets Gate-Out active, if active state of Gate1 is not equal Gate4)
                </td>
                <th>14</th>
                <td>selectable for Gate1...4.<br>
                    assignable to Gate5...8.
                </td>
            </tr>
            <tr>
                <td>AND</td>
                <td>Logic AND<br>
                    selected Gate1...4 will only set the assigned Gate-Out, if all Gates are active.<br>
                    (example sets Gate-Out active, if Gate1 and Gate2 are both active)
                </td>
                <th>12</th>
                <td>selectable for Gate1...4.<br>
                    assignable to Gate5...8.
                </td>
            </tr>
            <tr>
                <td>---</td>
                <td>empty</td>
                <th></th>
                <td>nothing to do.</td>
            </tr>
        </table>
    </td>

LED5...LED8 are dependent on selected function of Gate5...Gate8 and showing the active state. 

### Midi IN

- MIDI-IN **TRS-jack** for Midi RX-messages.  

This input is independent on Midi cable-type:A/B.

### Midi OUT/Thru

- MIDI-OUT **TRS-jack** for Midi TX-messages.  

The output cable-type:A/B can be selected on menu.  

This output is currently fixed to Midi-Thru function internally.

### Midi Clock

- MIDI-Clock **TS-jack** for Midi Clock-message.  

The clock-speed can be changed iternally to Values:  

 1/4, 1/8, 1/16, 1/32, 1/4T, 1/8T, 1/16T, 1/32T.  
 5Volt Puls Out.  

The assigned LED light up (green), if Midi-Clock was received.

### Midi Reset

- MIDI-Reset **TS-jack** for Midi Reset-message.  

The assigned LED light up (red), if Midi-Reset was received.  

Additional the Midi-Clock LED also light up red.


## Adjustment<a name="adjustment"></a>

The adjustment is **required** after new build modul or replacement of active devices like DAC's, MCU or opamps.  

That calibration-data are stored in the MCU USER-EEPROM space and are not erased during flash-data update.  
So it's only required to adjust that modul **one time** under normal circumstances.  

Preconditions:  
- ready build 'MidiQuad' modul.  
- precision voltmeter, range 0 - 8.000 Volt.  
- patchcable for connection to jacks.  
- eurorack power-on for at least 30 minutes.  

The adjustment-state is only available after module power up, if the push-encoder is hold for at least 2 seconds.

- Adjustment-Steps have to be done for all CV-Out's (range:1 - 8) and voltages (0, 2, 4, 6, 8).  
- Put the patchcable to the CV-Out(x) to be measured, run the steps 1-5 and turn the rotary-encoder +/- to get the best matched values.  

![Adjustment-steps](./pictures/menu/MQ_menu_adjustment.png) 

- After adjustment the saved values are available for pitch-voltage correction on midi CV-Out commands.  
- The pitch-voltages are corrected using linear interpolation between two measured values.  


## Settings<a name="settings"></a>

With this menu-part setup of different configuration-parameters are possible.  
All changes are stored in **RAM only** and not saved persistant.  
To recall that changed patch-values they have to be stored -> menu-part: SETTINGS: Load/Save.  

#### Midi Configuration 
![Midi Config](./pictures/menu/MQ_midi_config.png)  
#### Runmode Configuration 
![Run-Mode](./pictures/menu/MQ_runmode.png)  
#### Midi Clocktime Configuration 
![Clock Time](./pictures/menu/MQ_clocktime.png)  
#### Load/Save/Delete Patchdata 
![Load/Save/Delete](./pictures/menu/MQ_LoadSaveDelete.png)  
#### Panic menu 
![Panic](./pictures/menu/MQ_panic.png)  
#### Glide Configuration 
![Glide](./pictures/menu/MQ_glide.png)  
#### Patchdata menu 
![Patchdata](./pictures/menu/MQ_patchdata.png)  
#### Assign CV Configuration 
![Assign CV](./pictures/menu/MQ_menu_assign_CV.png)  
#### Assign Gate Configuration 
![Assign Gate](./pictures/menu/MQ_menu_assign_Gate.png)  


## License<a name="license"></a>
 Hardware:cc by-sa 4.0  
 Software:licensed under GPL-3.0
