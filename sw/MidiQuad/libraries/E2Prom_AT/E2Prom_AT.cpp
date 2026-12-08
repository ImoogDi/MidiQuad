/**
 * @file    E2Prom_AT.cpp
 * @author  ImoogDi
 * @brief   EEPROM (MCU-internal/external) read/write/update.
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

#include <E2Prom_AT.h>

namespace eep_at {

/**
 * @brief constructor for Ce2p_AT class.
 *
 *   This will disable the I2C handling and uses only MCU-internal eeprom
 */
Ce2p_AT::Ce2p_AT(void) :
  _i2c_eeprom(Cfg::I2C_EEPROM_ADDRESS), _I2C_disabled(true)
{
  _I2C_available = false;
  _I2C_eep_size = 0L;
}

/**
 * @brief constructor for Ce2p_AT class.
 * @param [in ]   deviceAddress   I2C device-address
 * @param [in ]   WP_pin          Write-protection pin (default:-1 = unused)
 */
Ce2p_AT::Ce2p_AT(uint8_t deviceAddress, int8_t WP_pin) :
  _i2c_eeprom(deviceAddress), _writeprotect_pin(WP_pin), _I2C_disabled(false)
{
}

/**
 * @brief  start of eeprom-handling.
 * @param [in ]   writeProtectPin default set to: -1 (disabled)
 * @return true on success, else false
 * @warning  has to be called at first !
 */
bool Ce2p_AT::begin(int8_t writeProtectPin)
{
  // if disabled use only internal EEPROM handling
  if (_I2C_disabled) {
    _I2C_available = false;
    return true;
  }
  Wire.begin();
  if (_writeprotect_pin >= 0) {
    // set write-protect pin to LOW:= write possible
    pinMode(_writeprotect_pin, OUTPUT);
    digitalWrite(_writeprotect_pin, LOW);
  }
  // wait a bit before next steps
  unsigned long int waitTimer=millis();
  while ((millis() - waitTimer) < 100L) {
    yield();     //  For OS scheduling
  }
  // check connection of I2C-EEPROM
  _I2C_available = this->isConnected();
  // get current size of I2C-eeprom
  size_external();
  return _I2C_available;
}

/**
 * @brief  return status of I2C connection
 * @return true if connected, else false
 */
bool Ce2p_AT::isConnected(void) {
  if ( _I2C_disabled ) {
    return false;
  }
  // make dummy-read and check error-returnvalue
  _i2c_eeprom.read(0);
  delay(20);
  uint8_t lastError = _i2c_eeprom.getLastError();
  return (lastError == 0) ? true : false;
}

/**
 * @brief  returns size of I2C-EEPROM
 * @return size of I2C-EEPROM or 0 on error
 */
uint32_t Ce2p_AT::size_external(void) {
  _I2C_eep_size = (has_I2C_eep()) ? _i2c_eeprom.length() : 0L;
  return _I2C_eep_size;
}

/**
 * @brief  returns size of MCU internal- and external(I2C) EEPROM
 * @return size of available EEPROM
 */
uint32_t Ce2p_AT::size_sum(void) {
  return this->size_external()+size_internal();
}

/**
 * @brief  reading one EEPROM-byte and storing this to address of 'bytevalue'.
 * @param [in ]   addr      EEPROM-address to be read
 * @param [in ]   bytevalue reverence-address to store the read byte
 * @return bytes actually read, 0 on error
 */
uint8_t Ce2p_AT::read_Byte(const uint16_t addr, uint8_t & bytevalue)
{
  uint8_t bytes = 0;
  if (addr < size_internal()) {
    // read data from internal EEPROM
    bytevalue = EEPROM[addr];
    bytes=1;
  } else {
    // read data from external EEPROM if available
    if ( has_I2C_eep() ) {
      //  address-range: 0 ... _I2C_eep_size-1
      uint16_t I2C_eep_addr = addr - size_internal();
      if (I2C_eep_addr < (uint16_t)_I2C_eep_size) {
        bytevalue = _i2c_eeprom.read(I2C_eep_addr);
        // check error-value -> 0 := No error
        bytes = (_i2c_eeprom.getLastError()) ? 0 : 1;
      }
    }
  }
  return bytes;
}

/**
 * @brief  writing one byte ('bytevalue') to EEPROM-address.
 * @param [in ]   addr      EEPROM-address to write the byte
 * @param [in ]   bytevalue value to be written
 * @return bytes actually written, 0 on error
 */
uint8_t Ce2p_AT::write_Byte(const uint16_t addr, const uint8_t bytevalue)
{
  uint8_t bytes = 0;
  if (addr < size_internal()) {
    // store data to internal EEPROM
    EEPROM.write(addr, bytevalue);
    bytes=1;
  } else {
    // store data to external EEPROM if available
    if ( has_I2C_eep() ) {
      //  address-range: 0 ... _I2C_eep_size-1
      uint16_t I2C_eep_addr = addr - size_internal();
      if (I2C_eep_addr < (uint16_t)_I2C_eep_size) {
        _i2c_eeprom.write(I2C_eep_addr, bytevalue);
        // check error-value -> 0 := No error
        bytes = (_i2c_eeprom.getLastError()) ? 0 : 1;
      }
    }
  }
  return bytes;
}

/**
 * @brief  update one EEPROM-byte.
 * @param [in ]   addr      EEPROM-address to be updated
 * @param [in ]   bytevalue value
 * @return bytes updated, 0 on error
 */
uint8_t Ce2p_AT::update_Byte(const uint16_t addr, const uint8_t bytevalue)
{
  uint8_t bytes = 0;
  if (addr < size_internal()) {
    // store data to internal EEPROM
    EEPROM.update(addr, bytevalue);
    bytes=1;
  } else {
    // store data to external EEPROM if available
    if ( has_I2C_eep() ) {
      //  address-range: 0 ... _I2C_eep_size-1
      uint16_t I2C_eep_addr = addr - size_internal();
      if (I2C_eep_addr < (uint16_t)_I2C_eep_size) {
        _i2c_eeprom.update(I2C_eep_addr, bytevalue);
        // check error-value -> 0 := No error
        bytes = (_i2c_eeprom.getLastError()) ? 0 : 1;
      }
    }
  }
  return bytes;
}

/**
 * @brief  reading length's EEPROM-bytes and storing them to 'buffer'.
 * @param [in ]   addr      EEPROM-address to be read
 * @param [in ]   buffer    pointer to store the read bytes
 * @param [in ]   length    amount of bytes to be read
 * @return bytes actually read, less then length-bytes or 0 on error
 */
uint16_t Ce2p_AT::read_Block(const uint16_t addr, uint8_t * buffer, const uint16_t length)
{
  if (length == 0) return 0;
  uint16_t bytes = 0;
  uint16_t I2C_address=addr;
  if ((addr+length) <= size_sum()) {
    uint16_t eep_bytes=((addr+length) <= size_internal()) ? length : ((addr < size_internal()) ? (size_internal()-addr):0 );
    uint16_t len = length - eep_bytes;
    if (eep_bytes) {
      EEPtr p_eep = addr;
      for(uint16_t count = eep_bytes; count; --count, ++p_eep) *buffer++ = *p_eep;
      I2C_address += eep_bytes;
      bytes += eep_bytes;
    }
    if ( has_I2C_eep() && len) {
      bytes += _i2c_eeprom.readBuffer(I2C_address, buffer, len);
      // check error-value -> 0 := No error
      bytes = (_i2c_eeprom.getLastError()) ? 0 : bytes;
    }
  }
  return bytes;
}

/**
 * @brief  writing length's bytes from 'buffer' to EEPROM.
 * @param [in ]   addr      EEPROM-startaddress to write the block
 * @param [in ]   buffer    pointer to memory-address for bytes to be written
 * @param [in ]   length    amount of bytes to be written
 * @return bytes actually written, 0 on error
 */
uint16_t Ce2p_AT::write_Block(const uint16_t addr,  const uint8_t * buffer, const uint16_t length)
{
  if (length == 0) return 0;
  uint16_t bytes = 0;
  uint16_t I2C_address=addr;
  if ((addr+length) <= size_sum()) {
    uint16_t eep_bytes=((addr+length) <= size_internal()) ? length : ((addr < size_internal()) ? (size_internal()-addr):0 );
    uint16_t len = length - eep_bytes;
    if (eep_bytes) {
      EEPtr p_eep = addr;
      for(uint16_t count = eep_bytes; count; --count, ++p_eep) (*p_eep).update(*buffer++);
      I2C_address += eep_bytes;
      bytes += eep_bytes;
    }
    if ( has_I2C_eep() && len) {
      bytes += _i2c_eeprom.writeBuffer(I2C_address, buffer, len);
      // check error-value -> 0 := No error
      bytes = (_i2c_eeprom.getLastError()) ? 0 : bytes;
    }
  }
  return bytes;
}

/**
 * @brief constructor for Ce2p_user class.
 */
Ce2p_user::Ce2p_user(void)
{
}

/**
 * @brief  reading one USERROW-byte and storing this to address of 'bytevalue'.
 * @param [in ]   addr      USERROW-EEEPROM-address to be read (starting at addr#:256)
 * @param [in ]   bytevalue reverence-address to store the read byte
 * @return bytes actually read, 0 on error
 */
uint8_t Ce2p_user::read(const uint16_t addr, uint8_t & bytevalue)
{
  uint8_t bytes = 0;
  if (addr < Ce2p_user::MAX_USEREEPROM_SIZE) {
    // read data from USERROW EEPROM
    bytevalue = EEPROM[addr+EEPROM.length()];
    bytes=1;
  }
  return bytes;
}

/**
 * @brief  writing one byte ('bytevalue') to USERROW-EEPROM-address.
 * @param [in ]   addr      USERROW-EEPROM-address (starting at addr#:256) to write the byte
 * @param [in ]   bytevalue value to be written
 * @return bytes actually written, 0 on error
 */
uint8_t Ce2p_user::write(const uint16_t addr, const uint8_t bytevalue)
{
  uint8_t bytes = 0;
  if (addr < Ce2p_user::MAX_USEREEPROM_SIZE) {
    // store data to USERROW EEPROM
    EEPROM.write((addr+EEPROM.length()), bytevalue);
    bytes=1;
  }
  return bytes;
}

/**
 * @brief  reading one USERROW-word and storing this to address of 'wordvalue'.
 * @param [in ]   addr      USERROW-EEEPROM-address to be read (starting at addr#:256)
 * @param [in ]   wordvalue reverence-address to store the read word
 * @return bytes actually read, 0 on error
 */
uint8_t Ce2p_user::read(const uint16_t addr, uint16_t & wordvalue)
{
  uint8_t bytes = 0;
  if (addr < Ce2p_user::MAX_USEREEPROM_SIZE) {
    // read data from USERROW EEPROM
    EEPROM.get((addr+EEPROM.length()), wordvalue);
    bytes=2;
  }
  return bytes;
}

/**
 * @brief  writing one word ('wordvalue') to USERROW-EEPROM-address.
 * @param [in ]   addr      USERROW-EEPROM-address (starting at addr#:256) to write the word
 * @param [in ]   wordvalue value to be written
 * @return bytes actually written, 0 on error
 */
uint8_t Ce2p_user::write(const uint16_t addr, const uint16_t wordvalue)
{
  uint8_t bytes = 0;
  if (addr < Ce2p_user::MAX_USEREEPROM_SIZE) {
    // store data to USERROW EEPROM
    EEPROM.put((addr+EEPROM.length()), wordvalue);
    bytes=2;
  }
  return bytes;
}

} //end namespace eep_at
