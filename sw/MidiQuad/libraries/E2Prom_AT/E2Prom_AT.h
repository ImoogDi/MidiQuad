/**
 * @file    E2Prom_AT.h
 * @author  ImoogDi
 * @brief   declaration-file for 'E2Prom_AT.cpp'.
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

#ifndef E2PROM_AT_h
#define E2PROM_AT_h 1

#if defined(ARDUINO) && ARDUINO >= 100
#include "Arduino.h"
#else
#include "WProgram.h"
#endif

#include <EEPROM.h>
#include <Wire.h>
#include <at24c02.h>
#include <QuadCfg.h>

namespace eep_at {

const uint32_t I2C_EEPROMSIZE_UNKNOWN = 99; /**< const:I2C eepromsize unknown. */

#if defined(MEGACOREX)
  /**
   * @class Ce2p_user.
   * @brief class for USERROW eeprom in Arduino Nano every.
   */
  class Ce2p_user
  {
    const uint8_t MAX_USEREEPROM_SIZE=64;
    public:
      Ce2p_user(void);
      uint8_t read(const uint16_t addr, uint8_t & bytevalue);
      uint8_t read(const uint16_t addr, uint16_t & wordvalue);
      uint8_t write(const uint16_t addr, const uint8_t bytevalue);
      uint8_t write(const uint16_t addr, const uint16_t wordvalue);

    private:
  }; //end Ce2p_user
#else
  #error "MegaCoreX lib required"
#endif // if defined(MEGACOREX)

/**
 * @class Ce2p_AT.
 * @brief class for read/write bytes and byte-blocks to eeprom.
 */
class Ce2p_AT
{
  public:
    Ce2p_AT(void);
    Ce2p_AT(uint8_t deviceAddress, int8_t WP_pin = -1);
    // must be called at first
    bool begin(int8_t writeProtectPin = -1);

    uint8_t  read_Byte(const uint16_t addr, uint8_t & bytevalue);
    uint8_t  write_Byte(const uint16_t addr, const uint8_t bytevalue);
    uint8_t  update_Byte(const uint16_t addr, const uint8_t bytevalue);
    uint16_t read_Block(const uint16_t addr, uint8_t * buffer, const uint16_t length);
    uint16_t write_Block(const uint16_t addr,  const uint8_t * buffer, const uint16_t length);
    uint32_t size_external(void);

    /**
     * @brief Returns size of internal eeprom.
     * @return size of MCU internal eeprom
     */
    inline uint32_t size_internal(void) { return EEPROM.length(); }
    uint32_t size_sum(void);

    /**
     * @brief Returns number of WP Pin.
     * @return Pin-number of WriteProtect Pin
     */
    int8_t WP_pin(void) { return _writeprotect_pin; }

    /**
     * @brief Returns status of I2C interface.
     * @return true if I2C interface is active, else false
     */
    inline bool has_I2C_eep(void) { return _I2C_available; }
    bool     isConnected(void);

  private:
    uint32_t _I2C_eep_size{0L};
    bool _I2C_available{false};
    bool _I2C_disabled{false};
    int8_t _writeprotect_pin{-1};
    AT24C02 _i2c_eeprom;

}; //end Ce2p_AT

} //end namespace eep_at

#endif // end #ifndef E2PROM_AT_h

