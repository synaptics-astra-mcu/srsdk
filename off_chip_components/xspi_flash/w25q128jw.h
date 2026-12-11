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

/**
 * @file    w25q128jw.h
 *
 * @brief    This file contains internal definitions, variable and function declarations
 *              of the xSPI flash driver
 *
 * @details
 */

#ifndef __W25Q128JW_H_
#define __W25Q128JW_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "xspi_registers.h"
#include "flash.h"

/**
 * \brief Flash LUT (Look-Up Table) indices for different operations.
 *
 * This enumeration defines indices for the flash command look-up table
 * supporting different I/O modes and data rates.
 */
enum {
    READ_ID_STR1,

    READ_DATA_STR1,
    READ_DATA_DTR1,
    FAST_READ_DATA_STR1,
    FAST_READ_DATA_STR2,
    READ_DATA_DTR2,
    FAST_READ_DATA_STR4,
    READ_DATA_DTR4,

    FAST_READ_DATA_STR_1_1_2,
    FAST_READ_DATA_STR_1_1_4,
    READ_DATA_4B_STR1,

    PAGE_PROGRAM_STR1,
    PAGE_PROGRAM_STR4,
    PAGE_PROGRAM_4B_STR1,
    RDSR1,
    RDSR2,
    RDSR3,
    WRSR1,
    WRSR2,
    WRSR3,
    ERASE_SECTOR_STR1,
    ERASE_BLOCK_32K_STR1,
    ERASE_BLOCK_64K_STR1,
    ERASE_CHIP,
    WRITE_ENABLE_STR1,
    WRITE_ENABLE_STR8,
    WRITE_ENABLE_DTR8,
    FLASH_LUT_MAX
};

/*******************************************************************************
*                            Variable declarations
*******************************************************************************/

/**
 * \brief Flash command look-up table.
 *
 * Format: { opcode, cmd_mode, addr_mode, data_mode }
 * This table contains flash commands for different I/O modes and data rates.
 */
static const uint32_t flash_xspic_nor_lut[FLASH_LUT_MAX][6] = {
    [READ_ID_STR1]        = { 0x9F, STR1, STR1, STR1, 0, 0 },
    [READ_DATA_STR1]      = { 0x03, STR1, STR1, STR1, 3, 0 },   //working
    [READ_DATA_DTR1]      =  {0, 0, 0, 0, 0, 0},                // DTR1
    [FAST_READ_DATA_STR1] = { 0x0B, STR1, STR1, STR1, 3, 8 },   //working
    [FAST_READ_DATA_STR2] = { 0xBB, STR1, STR2, STR2, 3, 4 },
    [READ_DATA_DTR2]      =  {0, 0, 0, 0, 0, 0},                // DTR2
    [FAST_READ_DATA_STR4] = { 0xEB, STR1, STR4, STR4, 3, 6 },   //working
    [READ_DATA_DTR4]      =  {0, 0, 0, 0, 0, 0},                // DTR4

    [FAST_READ_DATA_STR_1_1_2] = { 0x3B, STR1, STR1, STR2, 3, 8 },   //working
    [FAST_READ_DATA_STR_1_1_4] = { 0x6B, STR1, STR1, STR4, 3, 8 },

    [PAGE_PROGRAM_STR1]   = { 0x02, STR1, STR1, STR1, 3, 0  },
    [PAGE_PROGRAM_STR4]   = { 0x32, STR1, STR1, STR4, 3, 0  },

    [RDSR1]               = {0x05, STR1, STR1, STR1, 0, 0},
    [RDSR2]               = {0x35, STR1, STR1, STR1, 0, 0},
    [RDSR3]               = {0x15, STR1, STR1, STR1, 0, 0},
    [WRSR1]               = {0x01, STR1, STR1, STR1, 0, 0},
    [WRSR2]               = {0x31, STR1, STR1, STR1, 0, 0},
    [WRSR3]               = {0x11, STR1, STR1, STR1, 0, 0},
    [ERASE_SECTOR_STR1]   = { 0x20, STR1, STR1, STR1, 3, 0 },
    [ERASE_BLOCK_32K_STR1]   = { 0x52, STR1, STR1, STR1, 3, 0 },
    [ERASE_BLOCK_64K_STR1]   = { 0xD8, STR1, STR8, STR8, 3, 0 },
    [ERASE_CHIP]          = { 0xC7, STR1, STR1, STR1, 3, 0 },
    [WRITE_ENABLE_STR1]   = { 0x06, STR1, STR1, STR1, 0, 0 },
    [WRITE_ENABLE_STR8]   = { 0x06, STR1, STR8, STR8, 0, 0 },
    [WRITE_ENABLE_DTR8]   = { 0x06, DTR8, DTR8, DTR8, 0, 0 },

};

/*******************************************************************************
*                             Function Definitions
*******************************************************************************/

/**
 * \brief Select appropriate LUT index based on I/O mode and data rate.
 * \param ios I/O lines configuration.
 * \param dtr Data rate configuration.
 * \param base_index Base LUT index.
 * \return Selected LUT index.
 */
static inline int flash_lut_select(enum io_lines ios, enum data_rate dtr, int base_index)
{
    switch (base_index) {
        case READ_ID_STR1:
            return READ_ID_STR1;
        case FAST_READ_DATA_STR1:
            return  (ios == IO4 && dtr == DDR) ? READ_DATA_DTR4 :
                    (ios == IO4 && dtr == SDR) ? FAST_READ_DATA_STR4 :
                    (ios == IO2 && dtr == DDR) ? READ_DATA_DTR2 :
                    (ios == IO2 && dtr == SDR) ? FAST_READ_DATA_STR2 :
                    (ios == IO1 && dtr == DDR) ? READ_DATA_DTR1 :
                    FAST_READ_DATA_STR1;
        case READ_DATA_STR1:
            return  (ios == IO4 && dtr == DDR) ? READ_DATA_DTR4 :
                    (ios == IO4 && dtr == SDR) ? FAST_READ_DATA_STR4 :
                    (ios == IO2 && dtr == DDR) ? READ_DATA_DTR2 :
                    (ios == IO2 && dtr == SDR) ? FAST_READ_DATA_STR2 :
                    (ios == IO1 && dtr == DDR) ? READ_DATA_DTR1 :
                    READ_DATA_STR1;

        case PAGE_PROGRAM_STR1:
            return (ios == IO4 && dtr == SDR) ? PAGE_PROGRAM_STR4 :
                   (ios == IO2 && dtr == SDR) ? PAGE_PROGRAM_STR1 :
                    PAGE_PROGRAM_STR1;
        case ERASE_SECTOR_STR1:
            return ERASE_SECTOR_STR1;
        case WRITE_ENABLE_STR1:
            return (ios == IO8 && dtr == DDR) ? WRITE_ENABLE_DTR8 :
                   (ios == IO8)               ? WRITE_ENABLE_STR8 : WRITE_ENABLE_STR1;
        default:
            return base_index;
    }
}

static inline int flash_sts_reg_select(int reg, int base_index)
{
    switch (base_index) {
        case RDSR1:
            return (reg == 3) ? RDSR3 :
                   (reg == 2) ? RDSR2 :
                   RDSR1;
        case WRSR1:
            return (reg == 3) ? WRSR3 :
                   (reg == 2) ? WRSR2 :
                   WRSR1;
        default:
            return base_index;
    }
}

#ifdef FLASH_REG_RD_SELECT
#undef FLASH_REG_RD_SELECT
#endif

#ifdef FLASH_REG_WR_SELECT
#undef FLASH_REG_WR_SELECT
#endif

#define FLASH_REG_RD_SELECT(reg)      flash_sts_reg_select(reg, RDSR1)
#define FLASH_REG_WR_SELECT(reg)      flash_sts_reg_select(reg, WRSR1)

#ifdef __cplusplus
}
#endif

#endif    // __W25Q128JW_H_
