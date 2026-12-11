/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2025 Synaptics Incorporated
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*     http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*/

#ifndef _XSPI_FLASH_H
#define _XSPI_FLASH_H

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \addtogroup bsp
 *
 * \ref xspic.h implements the commands to communicate with an (Q/X)SPI flash
 * \file xspic.h
 *
 * implements the commands to communicate with an (Q/X)SPI flash
 */

/*! @brief opcode for write status register */
#define XSPI_OP_WRSR              0x01
/*! @brief opcode for page program */
#define XSPI_OP_PP                 0x02
/*! @brief opcode for read */
#define XSPI_OP_RD                 0x03
/*! @brief opcode for write disable */
#define XSPI_OP_WRDI               0x04
/*! @brief opcode for read status register */
#define XSPI_OP_RDSR               0x05
/*! @brief opcode for write enable */
#define XSPI_OP_WREN               0x06
/*! @brief opcode for fast read */
#define XSPI_OP_RDF                0x0B
/*! @brief opcode for read, 4-byte address */
#define XSPI_OP_RD_4B              0x13
/*! @brief opcode for sector erase, or 0xD7 */
#define XSPI_OP_SE                 0x20
/*! @brief opcode for read SFDP */
#define XSPI_OP_RDSFDP             0x5A
/*! @brief opcode for chip erase */
#define XSPI_OP_CE                 0x60
/*! @brief opcode for reset enable */
#define XSPI_OP_RSTEN              0x66
/*! @brief opcode for reset */
#define XSPI_OP_RST                0x99
/*! @brief opcode for read JEDEC id */
#define XSPI_OP_RDID               0x9F
/*! @brief opcode for enable 4-byte address mode */
#define XSPI_OP_EN4B               0xB7
/*! @brief opcode for die erase */
#define XSPI_OP_DIE_ERASE          0xC4
/*! @brief opcode for exit 4-byte address mode */
#define XSPI_OP_EX4B               0xE9

/*! @brief opcode for fast read, DTR (3/4 byte address) */
#define XSPI_OP_RD_1_1_1_DTR       0x0E
/*! @brief opcode for fast read (dual I/O) */
#define XSPI_OP_RD_1_2_2           0xBB
/*! @brief opcode for fast read (dual I/O), DTR (3/4 byte address) */
#define XSPI_OP_RD_1_2_2_DTR       0xBE
/*! @brief opcode for fast read (quad I/O) */
#define XSPI_OP_RD_1_4_4           0xEB
/*! @brief opcode for fast read (quad I/O), DTR (3/4 byte address) */
#define XSPI_OP_RD_1_4_4_DTR       0xEE
/*! @brief opcode for fast read (octa I/O) */
#define XSPI_OP_RD_1_8_8           0xCB
/*! @brief opcode for fast read (octa I/O), DTR (3 4-byte address) */
#define XSPI_OP_RD_1_8_8_DTR       0xFD

/*! @brief opcode for fast read, 4-byte address */
#define XSPI_OP_RD_1_1_1_4B        0x0C
/*! @brief opcode for fast read (dual I/O), 4-byte address */
#define XSPI_OP_RD_1_1_2_4B        0x3C
/*! @brief opcode for fast read (dual I/O), 4-byte address */
#define XSPI_OP_RD_1_2_2_4B        0xBC
/*! @brief opcode for fast read (quad I/O), 4-byte address */
#define XSPI_OP_RD_1_1_4_4B        0x6C
/*! @brief opcode for fast read (quad I/O), 4-byte address */
#define XSPI_OP_RD_1_4_4_4B        0xEC
/*! @brief opcode for fast read (octa I/O), 4-byte address */
#define XSPI_OP_RD_1_1_8_4B        0x7C
/*! @brief opcode for fast read (octa I/O), 4-byte address */
#define XSPI_OP_RD_1_8_8_4B        0xCC

/*! @brief opcode for page program (quad I/O) */
#define XSPI_OP_PP_1_1_4           0x32
/*! @brief opcode for page program (quad I/O) 1bit CMD, 4bit ADDR, 4bit DATA*/
#define XSPI_OP_PP_1_4_4           0x38
/*! @brief opcode for page program (octa I/O) */
#define XSPI_OP_PP_1_1_8           0x82
/*! @brief opcode for page program (octa I/O) */
#define XSPI_OP_PP_1_8_8           0xC2

/*! @brief opcode for page program, 4-byte address */
#define XSPI_OP_PP_1_1_1_4B        0x12
/*! @brief opcode for page program (quad I/O), 4-byte address */
#define XSPI_OP_PP_1_1_4_4B        0x34
/*! @brief opcode for page program (quad I/O), 4-byte address */
#define XSPI_OP_PP_1_4_4_4B        0x3E
/*! @brief opcode for page program (octa I/O), 4-byte address */
#define XSPI_OP_PP_1_1_8_4B        0x84
/*! @brief opcode for page program (octa I/O), 4-byte address */
#define XSPI_OP_PP_1_8_8_4B        0x8E

#define XSPI_OP_ERASE_SECTOR        0x20   //1sector=4KB,0x1000

/*! @brief opcode for erase 32kB sector */
#define XSPI_OP_ERASE_32_BLK        0x52
/*! @brief opcode for erase 64kB sector */
#define XSPI_OP_ERASE_64_BLK        0xD8

#define XSPI_OP_CHIP_ERASE          0x60


#ifdef __cplusplus
}
#endif

#endif
