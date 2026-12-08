/**
 * @file    HC_74595.h
 * @author  ImoogDi
 * @brief   declaration-file for 'HC_74595.cpp'.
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

#ifndef HC_74595_h
#define HC_74595_h

#include "SPI.h"

/* Enable c-linkage */
#if defined (__cplusplus)
  extern "C" {
#endif

/* ************* Bitpos Position ******************************** */
/**
 * @typedef bitpos_t
 * @brief used as bit-position in byte
 */
typedef uint8_t bitpos_t;
const bitpos_t BIT0_bp = 0; /**<  bitposition 0 in byte */
const bitpos_t BIT1_bp = 1; /**<  bitposition 1 in byte */
const bitpos_t BIT2_bp = 2; /**<  bitposition 2 in byte */
const bitpos_t BIT3_bp = 3; /**<  bitposition 3 in byte */
const bitpos_t BIT4_bp = 4; /**<  bitposition 4 in byte */
const bitpos_t BIT5_bp = 5; /**<  bitposition 5 in byte */
const bitpos_t BIT6_bp = 6; /**<  bitposition 6 in byte */
const bitpos_t BIT7_bp = 7; /**<  bitposition 7 in byte */

/* ************* Bitmask Position ******************************** */
/**
 * @typedef  bitmask_t
 * @brief used as bit-mask for byte
 */
typedef uint8_t bitmask_t;
const bitmask_t BIT0_bm = 0x01; /**<  bitmask (01)hex in byte */
const bitmask_t BIT1_bm = 0x02; /**<  bitmask (02)hex in byte */
const bitmask_t BIT2_bm = 0x04; /**<  bitmask (04)hex in byte */
const bitmask_t BIT3_bm = 0x08; /**<  bitmask (08)hex in byte */
const bitmask_t BIT4_bm = 0x10; /**<  bitmask (10)hex in byte */
const bitmask_t BIT5_bm = 0x20; /**<  bitmask (20)hex in byte */
const bitmask_t BIT6_bm = 0x40; /**<  bitmask (40)hex in byte */
const bitmask_t BIT7_bm = 0x80; /**<  bitmask (80)hex in byte */

/**
 * @brief  Class that handles HC_74595 shiftregister data.
 */
class HC_74595
{
  uint8_t Ctrl_Byte{0};
  public:
    HC_74595(uint8_t SData_pin, uint8_t SClock_pin, uint8_t latch_pin);
    HC_74595(uint8_t latch_pin, uint32_t ClockSpeed = 8000000UL); //SPI - IF
    ~HC_74595(void);
    /**
     * @brief setting bit at position 0...7 in sendbyte.
     * @param [in ]   bitpos bitpos: range 0...7 (dez)
     * @param [in ]   write  write-flag (default=false)
     */
    void BitposSet(const bitpos_t bitpos, bool write = false) {
      HC_74595::Ctrl_Byte |= (1<<bitpos);
      if(write) _sendByte(HC_74595::Ctrl_Byte);
    }
    /**
     * @brief clearing bit at position 0...7 in sendbyte.
     * @param [in ]   bitpos bitpos: range 0...7 (dez)
     * @param [in ]   write  write-flag (default=false)
     */
    void BitposClr(const bitpos_t bitpos, bool write = false) {
      HC_74595::Ctrl_Byte &= (uint8_t)~(1<<bitpos);
      if(write) _sendByte(HC_74595::Ctrl_Byte);
    }
    /**
     * @brief setting bitmask, range: 01...80 (hex)
     * @param [in ]   bitmask bitmask: 01...80 (hex)
     * @param [in ]   write  write-flag (default=false)
     */
    void BitmaskSet(const bitmask_t bitmask, bool write = false) {
      HC_74595::Ctrl_Byte |= bitmask;
      if(write) _sendByte(HC_74595::Ctrl_Byte);
    }
    /**
     * @brief clearing bitmask, range: 01...80 (hex)
     * @param [in ]   bitmask bitmask: 01...80 (hex)
     * @param [in ]   write   write-flag (default=false)
     */
    void BitmaskClr(const bitmask_t bitmask, bool write = false) {
      HC_74595::Ctrl_Byte &= (uint8_t)~bitmask;
      if(write) _sendByte(HC_74595::Ctrl_Byte);
    }

    /**
     * @brief write current byte to interface
     */
    void writeData(void) { _sendByte(HC_74595::Ctrl_Byte); }

    /**
     * @brief write byte to interface.
     * @param [in ]   Ctrlbyte byte to be written
     * @param [in ]   write    write-flag (default=false)
     */
    void writeData(bitmask_t Ctrlbyte, bool write = false) {
      Ctrl_Byte = Ctrlbyte;
      if(write) _sendByte(HC_74595::Ctrl_Byte);
    }

    /**
     * @brief clear byte.
     */
    void ClearData(void) {
      HC_74595::Ctrl_Byte=0;
      _sendByte(HC_74595::Ctrl_Byte);
    }

    /**
     * @brief returns true/false on control-data, masked with bitmask
     * @param [in ]   bitmask bitmask for data to be checked
     * @return true if bit is set, else false
     */
    bool isSet(const bitmask_t bitmask) {
      return (bool)(Ctrl_Byte & bitmask);
    }

    /**
     * @brief get current byte-content.
     * @return sendbyte-content
     */
    const uint8_t GetCtrl_Byte(void) { return Ctrl_Byte; }

  private:
    uint8_t _Port_SData{0};
    uint8_t _Port_SClock{0};
    uint8_t _Port_latch{0};

    void _sendClock();
    void _sendByte(uint8_t myByte);

    uint8_t _bitOrder = MSBFIRST;
    uint8_t _dataMode = SPI_MODE0;
    SPISettings _spiSettings;
};

#if defined (__cplusplus)
} //extern "C"
#endif

#endif

