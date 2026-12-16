# MidiQuad
Arduino Nano Every based Midi to CV converter for eurorack-modular synths.  
There are 8 CV- and 8 Gate-Outputs available.  
CV1...CV4 and Gate1...Gate4 are used for pitch- and gate-control.  
CV5...CV8 and Gate5...Gate8 are assignable to different Midi-CC and LFO-types.  
Midi-Clock and Midi-Reset are available on 'Clock'- and 'Reset'-jacks.

**Table of Contents**

- [Introduction](#intro)
- [Construction Guide](./doc/constructionguide.md)
- [MidiQuad-Menu](#menu)
- [Technical data](#technical-data)
- [References](#references)
- [License](#license)

## Introduction<a name="intro"></a>

This eurorack-modul is designed for modular-synthesizers as Midi to CV/Gate converter modul.  
Following active parts are mounted on two stacked PCB-boards:  
 1. Arduino Nano Every.  
 2. 1.3´´ OLED-Display (I2C-interface, SH1106-type).  
 3. Rotary Encoder with switch for menu-handling.  
 4. Optocoppler for decoppling external midi-data from bus.  
 5. EEPROM (I2C-interface) for saving patch-data.  
 6. 4 * 12-bit dual channel DAC-converter.  
 7. Line-driver to handle Midi-Out/Thru and Gate-signals.  
 8. Opamps to amplify the DAC-converter signals.  

The Arduino Nano Every receives Midi-messages and convert them to CV- and Gate-signals.  
The handling of Midi-messages is menu-selectable with 'Run-Mode' and 'MidiChannel'<br>
 (see table below).  

Two 'MIDI-IN' / 'MIDI-OUT' jacks are available for Midi-communications.  
They are designed as TRS-jacks and can handle any type of Midicable (Type A or B).  
On 'MIDI-IN' any TRS midicable-type is allowed.  
The 'MIDI-OUT' cable-type is selectable per menu between Type-A or Type-B.  
This selection is still available after power on.  
<br>
<table>
<tr>
    <th>Run-Mode</th>
    <th>Function</th>
    <th>Comment</th>
</tr>
<tr>
    <td>MonoFirst</td>
    <td>Mono-Mode, first pressed key pitch.</td>
    <td>CV1...CV4 same voltage.<br>
        All Gates same signal.<br>
        One selectable Midi-Channel for all Outputs.
    </td>
</tr>
<tr>
    <td>MonoLast</td>
    <td>Mono-Mode, last pressed key pitch.</td>
    <td>CV1...CV4 same voltage.<br>
        All Gates same signal.<br>
        One selectable Midi-Channel for all Outputs.
    </td>
</tr>
<tr>
    <td>Duo</td>
    <td>Dual-Mode, the odd (CV1,CV3) and even (CV2,CV4)<br>
        outputs works separately with different pitches.
    </td>
    <td>The odd CV1/CV3 with one voltage and<br>
        the even CV2/CV4 with second voltage.<br>
        The Gates are assigned to odd-/even-CV's.<br>
        Different Midi-Channels are selectable for any CV1...CV4-Output.
    </td>
</tr>
<tr>
    <td>Poly3+1</td>
    <td>Poly-Mode for CV1...CV3 and separate CV4.<br>
        pitch-assignment starts with CV1 (first).
    </td>
    <td>CV1...CV3 pitch dependent voltage.<br>
        CV4 diffent pitch from different midi-channel.<br>
        Gates1...3 assigned to CV1...CV3. Gate4 attached to CV4.<br>
        One selectable Midi-Channel for CV1...CV3 and<br>
        another one for CV4.
    </td>
</tr>
<tr>
    <td>Poly4</td>
    <td>Poly-Mode for CV1...CV4<br>
        pitch-assignment starts with CV1 (first).
    </td>
    <td>CV1...CV4 pitch dependent voltage.<br>
        Gates1...4 assigned to CV1...CV4.<br>
        One selectable Midi-Channel for CV1...CV4.
    </td>
</td>
</tr>
<tr>
    <td>Polycycl</td>
    <td>Poly-Mode for CV1...CV4<br>
        pitch-assignment is until CV4 and restarts with CV1<br>
        (round-robbin).
    </td>
    <td>CV1...CV4 pitch dependent voltage.<br>
        Gates1...4 assigned to CV1...CV4.<br>
        One selectable Midi-Channel for CV1...CV4.
    </td>
</tr>
<tr>
    <td>Poly4/x</td>
    <td>Poly-Mode for CV1...CV4<br>
        pitch-assignment depends on channel-assignment.
    </td>
    <td>CV1...CV4 pitch dependent voltage.<br>
        Gates1...4 assigned to CV1...CV4.<br>
        Any selectable Midi-Channel for CV1...CV4.
    </td>
</tr>
</table>
  
All parts are common available and DIY-friendly designed.   
(Details see attached pictures)  

- Modul Frontpanel  
![Modul: MidiQuad Front](./doc/pictures/MidiQuad_Front.png) 

- Modul Backside  
![Modul: MidiQuad Backside](./doc/pictures/MidiQuad_backside.png) 

- Modul Right side  
![Modul: MidiQuad Backside](./doc/pictures/MidiQuad_R_side.png) 

- Modul Left side  
![Modul: MidiQuad Backside](./doc/pictures/MidiQuad_L_side.png) 

## MidiQuad-Menu<a name="menu"></a>
- Menu example: Run-Mode  
![Menu example RM](./doc/pictures/menu/MidiQuad_runmode.png) 

- Menu example: Patchdata  
![Menu example PD](./doc/pictures/menu/MidiQuad_patchdata.png) 

- Menu example: Midi Configuration  
![Menu example PD](./doc/pictures/menu/MidiQuad_midicfg.png) 

details see: [Menuhandling](./doc/menuhandling.md) 


## Technical data<a name="technical-data"></a>

- size:  
  height: 3VP  (133,35mm)  
  width : 14HP ( 70,8mm)  
  depth : 40mm

- power:  
   +5Volt, 0 mA  
  +12Volt, 60 mA  
  -12Volt, 16 mA  

- display:  
    128x64 pixel 1.3inch OLED with I2C interface  

- MCU:  
    Arduino Nano Every (20MHz)

- Electrical features:    
    1.3inch OLED display.  
    Rotary encoder with push-button.  
    8 TS-jacks for CV-Outputs (0...8Volt).  
    8 TS-jacks for Gate-Outputs (0/5Volt).  
    1 TS-jack for Midi 'Clock' (1/4, 1/8, 1/16, 1/32, 1/4T, 1/8T, 1/16T, 1/32T).  
    1 TS-jack for Midi 'Reset' (0/5Volt).  
    1 TRS-jack for MIDI-In  signal, Midi cable-TypeA/B independent.  
    1 TRS-jack for MIDI-Out/Thru signal, Midi cable-TypeA/B selectable.  
    8 green LED's, showing active Gate-signal.  
    1 green/red LED, shows active Midi-Clock. Green flashing=running, red=stopped.  
    1 red LED, shows Midi-Resetsignal.

There are twenty 3.5mm jacks available with following functions.  
<table>
    <tr>
        <th>Jack-Name</th>
        <th>Function</th>
        <th>Comment</th>
    </tr>
    <tr>
        <td>CV1...CV4 (four jacks)</td>
        <td>Control Voltage outputs for<br>
            Midi Pitch1...Pitch4.
        </td>
        <td>Midi-Pitch Voltge in Volt/Octave.<br>
            CV1-Output can drive the Eurorack-bus (jumper selected).<br>
            The assignment is 'Run-Mode' dependent.
        </td>
    </tr>
    <tr>
        <td>Gate1...Gate4 (four jacks)</td>
        <td>Gate outputs attached to<br>
            Midi Pitch1...Pitch4.
        </td>
        <td>Gate Outputs (0/5Volt).<br>
            Gate1-Output can drive the Eurorack-bus (jumper selected).<br>
            The assignment is 'Run-Mode' dependent.
        </td>
    </tr>
    <tr>
        <td>CV5...CV8 (four jacks)</td>
        <td>Control Voltage outputs for<br>
            Midi-CC messages.
        </td>
        <td>following Midi-CC messages are assignable:<br>
            <table>
                <tr>
                    <th>Name</th>
                    <th>Function</th>
                    <th>Comment</th>
                </tr>
                <tr>
                    <td>Vel</td>
                    <td>Velocity</td>
                    <td>0...8Volt</td>
                </tr>
                <tr>
                    <td>Vol</td>
                    <td>Volumne</td>
                    <td>0...8Volt</td>
                </tr>
                <tr>
                    <td>CC1</td>
                    <td>CC1 modulation-message</td>
                    <td>0...8Volt</td>
                </tr>
                <tr>
                    <td>CC1-</td>
                    <td>CC1 modulation-message<br>
                        (only available at CV7, CV8).
                    </td>
                    <td>-2.5...+2.5Volt</td>
                </tr>
                <tr>
                    <td>CAt</td>
                    <td>CC aftertouch</td>
                    <td>0...8Volt</td>
                </tr>
                <tr>
                    <td>CAt-</td>
                    <td>CC aftertouch<br>
                        (only available at CV7, CV8).
                    </td>
                    <td>-2.5...+2.5Volt</td>
                </tr>
                <tr>
                    <td>Expr</td>
                    <td>Expression</td>
                    <td>0...8Volt</td>
                </tr>
            </table>
        </td>
    </tr>
    <tr>
    <td>Gate5...Gate8 (four jacks)</td>
    <td>Gate outputs assignable for<br>
        LFO, gated LFO and Gate-logic.
    </td>
    <td>following Gate-assignments are possible:<br>
        <table>
            <tr>
                <th>Name</th>
                <th>Function</th>
                <th>Comment</th>
            </tr>
            <tr>
                <td>LFO1<br>LFO2</td>
                <td>LFO's<br>Freq-range: 0.1 ... 200Hz.</td>
                <td>LFO1 only for Gate5.<br>
                    LFO2 only for Gate6.
                </td>
            </tr>
            <tr>
                <td>LFG1<br>LFG2</td>
                <td>gated LFO's<br>Freq-range: 0.1 ... 200Hz.<br>
                    LFG1 starts/stopps with Gate1.<br>
                    LFG2 starts/stopps with Gate2.
                </td>
                <td>LFG1 only for Gate5.<br>
                    LFG2 only for Gate6.
                </td>
            </tr>
            <tr>
                <td>OR</td>
                <td>Logic OR</td>
                <td>assignable to Gate1...4.</td>
            </tr>
            <tr>
                <td>XOR</td>
                <td>Logic XOR</td>
                <td>assignable to Gate1...4.</td>
            </tr>
            <tr>
                <td>AND</td>
                <td>Logic AND</td>
                <td>assignable to Gate1...4.</td>
            </tr>
            <tr>
                <td>---</td>
                <td>empty</td>
                <td>nothing to do.</td>
            </tr>
        </table>
    </td>
    </tr>
    <tr>
        <td>Midi Clock jack</td>
        <td>Midi Clock output.<br>
            LED is green flashing if Midi-Clock is available.
        </td>
        <td>Clock-speed changeable.<br>
            Values:1/4, 1/8, 1/16, 1/32, 1/4T, 1/8T, 1/16T, 1/32T.<br>
            5Volt Puls Out.
        </td>
    </tr>
    <tr>
        <td>Midi Reset jack</td>
        <td>Midi Reset output.<br>
            LED is red if Midi-Reset message was send.
        </td>
        <td>5Volt on Reset, else 0Volt.</td>
    </tr>
    <tr>
        <td>MIDI-IN TRS-jack</td>
        <td>Midi message RX-Input.</td>
        <td>This input is independent of cable-type A/B.</td>
    </tr>
    <tr>
        <td>MIDI-OUT TRS-jack</td>
        <td>Midi message TX-Output.<br>
            (currently jumpered as MIDI-THRU output).
        </td>
        <td>The output cable-type A/B can be selected on menu.</td>
    </tr>
    </table>


## References<a name="references"></a>

* [Midi Library](https://github.com/FortySevenEffects/arduino_midi_library)
* [Two Wire serial EEPROM](https://github.com/stefangs/arduino-library-at24cxxx)
* [encoder](http://www.pjrc.com/teensy/td_libs_Encoder.html)
* [Adafruit SH110X display-driver](https://github.com/adafruit/Adafruit_SH110X/actions)
* [midi conversion table](https://musicinformationretrieval.com/content/2_music_representations/midi_conversion_table.html)

## License<a name="license"></a>
> Hardware:cc by-sa 4.0  ([details](https://creativecommons.org/licenses/by-sa/4.0/legalcode.en))  
> Software:licensed under GPL-3.0 ([details](https://www.gnu.org/licenses/gpl-3.0.html.en))
