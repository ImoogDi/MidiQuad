/**
 * @file    HC_74595.cpp
 * @author  ImoogDi
 * @brief   shiftregister-handling for MidiQuad app.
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

#include "HC_74595.h"

/**
 * @brief constructor for HC:74595 shiftregister class (bitbang version)
 * @param [in ]   SData_pin  data-in  Pin
 * @param [in ]   SClock_pin clock-in Pin
 * @param [in ]   latch_pin  latch    Pin
 */
HC_74595::HC_74595(uint8_t SData_pin, uint8_t SClock_pin, uint8_t latch_pin):
  Ctrl_Byte{0}
  {
  _Port_SData  = SData_pin;
  _Port_SClock = SClock_pin;
  _Port_latch  = latch_pin;
  digitalWrite(_Port_SData , LOW);
  digitalWrite(_Port_SClock, LOW);
  digitalWrite(_Port_latch , LOW);
  pinMode(_Port_SData , OUTPUT);
  pinMode(_Port_SClock, OUTPUT);
  pinMode(_Port_latch , OUTPUT);
}

/**
 * @brief constructor for HC:74595 shiftregister class (SPI version)
 * @param [in ]   latch_pin   latch Pin
 * @param [in ]   ClockSpeed  SPI clock-speed (default: 8000000UL)
 */
HC_74595::HC_74595(uint8_t latch_pin, uint32_t ClockSpeed):
  _spiSettings(ClockSpeed, _bitOrder, _dataMode), Ctrl_Byte{0}
 {
  _Port_latch  = latch_pin;
  digitalWrite(_Port_latch , LOW);
  pinMode(_Port_latch , OUTPUT);
}

/**
 * @brief destructor for HC:74595 shiftregister class
 */
HC_74595::~HC_74595(void) {
}

/**
 * @brief send byte to interface: SPI or bitbang.
 * @param [in ]   myByte Byte to be send.
 */
void HC_74595::_sendByte(uint8_t myByte) {
  if(_Port_SData && _Port_SClock) {
    // send data with bitbang
    digitalWrite(_Port_latch, LOW);
    //  send data (MSB first)
    for(int i=7;i>=0;i--){
      digitalWrite(_Port_SData,((myByte&(1<<i)))>>i);
      _sendClock();
    }
    // Set data to output storage-register
    digitalWrite(_Port_latch, HIGH);
  } else {
    //send data with SPI-interface
    SPI.beginTransaction(_spiSettings);
    digitalWrite(_Port_latch, LOW);
    SPI.transfer(myByte);
    // Set data to output storage-register
    digitalWrite(_Port_latch, HIGH);
    SPI.endTransaction();
  }
}

/**
 * @brief handle 'sendclock' for bitbang only.
 */
void HC_74595::_sendClock() {
  digitalWrite(_Port_SClock, HIGH);
  delayMicroseconds(1);
  digitalWrite(_Port_SClock, LOW);
  delayMicroseconds(1);
}
