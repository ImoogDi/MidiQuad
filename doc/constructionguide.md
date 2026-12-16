#  MidiQuad
 Construction of MidiQuad 8 channel Midi to CV/Gate eurorack-modul.

**Table of Contents**

- [Preconditions](#preconditions)
- [Construction](#construction)
- [First Switch on](#firstswitchon)
- [License](#license)

## Preconditions<a name="preconditions"></a>

- The PCB-Board's must be available.  
- All BOM-parts must be available for the PCB-Board's<br>
    see BOM-file's:  
    [MidiQuad Backplane](./../hw/Midiquad_backplane/bom/MidiQuad_Backplane.html) and  
    [MidiQuad DA-Board](./../hw/Midiquad_DA_Board/bom/MidiQuad_DA_Board.html).  
- The [Frontpanel](./../hw/Midiquad_backplane/frontpanel/MidiQuad_frontpanel.png) is required for aligned soldering the encoder and all jacks to the PCB-Board.  

### Gerberfiles to order PCB's  

- Backplane :[MidiQuad Backplane](./../hw/Midiquad_backplane/gerber_to_order/MidiQuad_backplane_rev_1_0_66.04x109.22mm_for_JLCPCB.zip)  
- DA-Board  :[MidiQuad DA-Board](./../hw/Midiquad_DA_Board/gerber_to_order/MidiQuad_DA_Board_rev_1_0_66.04x100.33mm_for_JLCPCB.zip)  
- Frontpanel:[Frontpanel](./../hw/Midiquad_backplane/frontpanel/gerber_to_order/MidiQuad_rev_1_0_70.8x128.5mm_for_JLCPCB.zip)


## Construction<a name="construction"></a>

### PCB-Board: MidiQuad 'Backplane'

#### 'Backplane' back side parts (start soldering here) [back side parts](./../hw/Midiquad_backplane/MidiQuad_backplane_bot_parts_mounted.png)

start soldering parts on back side of the Board.  

- place all resistors to the back side and solder them on top side.
- place all diodes to the back side and solder them on top side. Watch the right orientation for all diodes (ring is cathode:K).  
- fit the two 10-position, 1 row pin-sockets J20/J21 to the back side and solder them at the top side. Watch the alignment.  
- fit the 12-position, 1 row pin-socket J22 to the back side and solder it on top side. Watch the alignment.  
- fit the 4-position, 1 row pin-socket J16 to the back side and solder it on top side. Watch the alignment.  

#### 'Backplane' top side parts [top side parts](./../hw/Midiquad_backplane/MidiQuad_backplane_top_parts_mounted.png)

 continue soldering parts on top side of the Board.  

- place all resistors to the top side and solder them on back side. Be aware most of them mounted vertically.  
- place all capacitors to the top side and solder them on back side.  
- place all diodes to the top side and solder them on back side. Watch the right orientation (ring is cathode:K).
- select the right pin-header depending of the used OLED:  
    Details see MidiQuad sheet, page 'Display': [MidiQuad sheet](./../hw/Midiquad_backplane/midiquad_backplane.pdf)  
    1. OLED with I2C interface and **4 pin-header**.  
    2. OLED with modified SPI- to I2C-interface and **7 pin-header** (optional).  
    fit this 1 row pin-header (for U1 OLED) to the top side. Watch the **alignment marked at the PCB** topside.  
    solder the pin-header to the back side.  

 **All following parts have to be aligned to the frontpanel and not yet soldered **  

- fit that rotary-encoder SW1 on PCB top side.  
- fit all 18 jacks (type:TS, model:PJ398SM) on PCB top side.  
- fit 2 jacks J1 & J2 (type:TRS, model:PJ366ST) on PCB top side.  
- place the **frontpanel** on top side parts and **align** them.  
- check alignment and distance to the frontpanel.  
    see: [alignment](./pictures/MidiQuad_PCB_stagging.png)  
- use nuts for the jacks to fix that frontpanel to the PCB-parts.  
- **now solder all parts** on back side and make sure everything is still aligned.  
- **unmount** that frontpanel from backplane again.  
- mount that 1.3'' OLED display with 1 row pin-socket to the U1 pin-header on backplane.  
  Cut that socket a bit to get the right distance to the frontpanel.  
- use two 3mm screws with plastic nuts and washer to fix that display on the backplane.  
    see [mounted OLED](./pictures/MidiQuad_display_fixed.png)  
- fit 8 green 3mm LED's to position 'LED1'...'LED8'. Watch the right orientation.  
- fit 1 two-color 3mm LED (green/red) to position 'LED9'. Watch the right orientation.  
- fit 1 red 3mm LED to position 'LED10'. Watch the right orientation.  
- remount that frontpanel to the backplane again and use nuts for jacks to fix them. 
- align all LED's to the frontpanel and solder them on the backside.  
    see: [alignment](./pictures/MidiQuad_PCB_stagging.png)  


### PCB-Board: MidiQuad 'DA-Board'

#### 'DA-Board' back side parts (start soldering here) [back side parts](./../hw/Midiquad_DA_Board/MidiQuad_DA_bot.png)

start soldering parts on back side of the Board.  

- place all resistors to the back side and solder them on top side. Be aware most of them mounted vertically.  
- place all capacitors to the back side and solder them on top side.  
- place all diodes to the back side and solder them on top side. Watch the right orientation for all diodes (ring is cathode:K).  
- fit the two 10-position, 1 row pin-header J1/J2 to the back side and solder them at the top side. Watch the alignment.  
- fit the 12-position, 1 rows pin-header J3 to the back side and solder it on top side. Watch the alignment.  
- fit the 4-position, 1 rows pin-header K1 to the back side and solder it on top side. Watch the alignment.  

#### 'DA-Board' top side parts [top side parts](./../hw/Midiquad_DA_Board/MidiQuad_DA_top.png)

 continue soldering parts on top side of the Board.  

- place all ceramic capacitors to the top side and solder them on back side.  
- place electrolytic capacitors C2 & C6 to the top side and solder them on back side. Watch the right orientation.  
- place all diodes D11/D12 to the top side and solder them on back side. Watch the right orientation (ring is cathode:K).
- place the inductor L1 to the top side and solder it on back side.  
- fit the two 15-position, 1 row pin-sockets JP5 & JP6 to the top side and solder them at the back side. Watch the alignment.  
- fit the three 14-position DIP-sockets (IC1,IC2,IC3) to the top side and solder them on back side. Watch the right orientation.  
- fit the three 16-position DIP-sockets (IC4 and U2/U4, U3/U5) to the top side and solder them on back side. Watch the right orientation.  
- fit the 8-position DIP-socket (U1) to the top side and solder it on back side. Watch the right orientation.  
- fit the optocoppler OK1 (6N138) or **optional** the U7 (H11L1) to the top side and solder it on back side.  
- fit the 8-position, 2 rows pin-header JP2 (eurorack power) to the top side. Watch the rigth orientation and solder it on back side.  
- fit the 3-position, 1 row pin-header JP1 to the top side and solder it at the back side.  
  use one jumper to bridge the pin-header (middle-pin with Thru-pin).  
    ![Thru-Jumper](./../hw/Midiquad_DA_Board/Jumper_Thru.png)
- fit the two 2-position, 1 row pin-header JP3 & JP4 to the top side and solder them at the back side.  
  use two jumpers to bridge the pin-header (Gate- and CV-pins).  
    ![GateCV-Jumper](./../hw/Midiquad_DA_Board/Jumper_Gate_CV.png)
- fit the three transistors 2N3906 (Q1,Q3,Q4) to the top side and solder them on back side.  
- fit the reference LM4040 (Q6) to the top side and solder it on back side.  
- optional board-extension (if requested):  
    fit the 5-position, 2 rows pin-header JP4 to the top side and solder it on back side.  

## First Switchon<a name="firstswitchon"></a>

 Preconditions:

- Push IC A1 (Arduino Nano Every) into the pin-sockets (JP5/JP6) on the MidiQuad_DA_Board (watch the alignment of Pin1).
- Connect USB-C cable to Arduino Nano Every and the other side to your computer.
- Start the Arduino IDE to programm the MCU with following Tool-configuration:  

<table>
<tr>
    <th>Item</th>
    <th>Detail</th>
</tr>
<tr>
    <td>Board:</td>
    <td>ATmega4809</td>
</tr>
<tr>
    <td>Port:</td>
    <td>/dev/ttyACM0</td>
</tr>
<tr>
    <td>BOD:</td>
    <td>BOD 2.6V</td>
</tr>
<tr>
    <td>Bootloader:</td>
    <td>No bootloader</td>
</tr>
<tr>
    <td>Clock:</td>
    <td>Internal 20 MHz</td>
</tr>
<tr>
    <td>EEPROM:</td>
    <td>EEPROM retained</td>
</tr>
<tr>
    <td>Pinout:</td>
    <td>Nano Every</td>
</tr>
<tr>
    <td>Reset pin:</td>
    <td>Reset</td>
</tr>
<tr>
    <td>Programmer:</td>
    <td>JTAG2UPDI</td>
</tr>
<tr>
    <td>Arduino IDE config:</td>
    <td>https://mcudude.github.io/MegaCoreX/package_MCUdude_MegaCoreX_index.json</td>
</tr>
</table>

- Download sketch to Arduino Nano Every after compilation.  
- Disconnect USB-cable from Arduino Nano Every.  
- Insert all IC's to the DIP-sockets on MidiQuad DA-Board.  
    See [BOM](./../hw/Midiquad_DA_Board/bom/MidiQuad_DA_Board.html) for the correct placement.  
- Connect the MidiQuad DA-Board and Backplane together and mount the frontpanel.  
- Connect one 16pin buscabel between eurorack-bus and the MidiQuad DA-Board (watch the alignment of Pin1 := -12V).
- Switch on the eurorack buspower and watch the startup-sequence of the MidiQuad-Modul: 
    1. All LED's are switched on and off one time.  
    2. Initial display and following configuration-menues are shown. 

- After successful startup the 'Adjustment' of all CV1...CV8-Outputs is required.  
    see: [Menuhandling](./menuhandling.md)


## License<a name="license"></a>
 Hardware:cc by-sa 4.0  
 Software:licensed under GPL-3.0

