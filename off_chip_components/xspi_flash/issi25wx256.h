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
 * @file    issi25wx256.h
 *
 * @brief    This file contains internal definitions, variable and function declarations
 *              of the xSPI flash driver
 *
 * @details
 */

#ifndef __ISSI25WX256_H_
#define __ISSI25WX256_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "xspi_registers.h"
#include "flash.h"

enum {
    READ_ID_STR1,
    READ_ID_STR8,
    READ_ID_DTR8,

    READ_DATA_STR1,
    FAST_READ_DATA_STR1,
    READ_DATA_DTR1,
    READ_DATA_STR_1_1_8,
    READ_DATA_STR8,
    READ_DATA_DTR8,

    READ_DATA_4B_STR1,
    FAST_READ_DATA_4B_STR1,
    FAST_READ_DATA_4B_STR_1_1_8,
    READ_DATA_4B_STR8,
    READ_DATA_4B_DTR8,

    PAGE_PROGRAM_STR1,
    PAGE_PROGRAM_STR8,
    PAGE_PROGRAM_DTR8,

    PAGE_PROGRAM_4B_STR1,
    PAGE_PROGRAM_4B_STR_1_1_8,
    PAGE_PROGRAM_4B_STR8,
    PAGE_PROGRAM_4B_DTR8,

    ERASE_SECTOR_STR1,
    ERASE_SECTOR_STR8,
    ERASE_SECTOR_DTR8,

    WRITE_ENABLE_STR1,
    WRITE_ENABLE_STR8,
    WRITE_ENABLE_DTR8,

    ERASE_CHIP,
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
const uint32_t flash_xspic_nor_lut[FLASH_LUT_MAX][6] = {
    [READ_ID_STR1]        = { 0x9F, STR1, STR1, STR1, 0, 0 },
    [READ_ID_STR8]        = { 0x9F, STR1, STR8, STR8, 0, 0 },
    [READ_ID_DTR8]        = { 0x9F, DTR8, DTR8, DTR8, 0, 0 },

    [READ_DATA_STR1]      = { 0x03, STR1, STR1, STR1, 3, 0 },
    [FAST_READ_DATA_STR1] = { 0x0B,STR1, STR1, STR1, 3, 8},
    [READ_DATA_DTR1]      =  {0, 0, 0, 0, 0, 0},
    [READ_DATA_STR8] =       { 0xCB, STR1, STR8, STR8 ,3, 16},
    [READ_DATA_DTR8]      =  { 0xFD, STR1, STR8, DTR8, 4, 16 },

    [READ_DATA_4B_STR1]      = { 0x13, STR1, STR1, STR1, 4, 0 },
    [FAST_READ_DATA_4B_STR1] = { 0x0C, STR1, STR1, STR1, 4, 8},
    [FAST_READ_DATA_4B_STR_1_1_8] = { 0x7C, STR1, STR1, STR8, 4, 8},
    [READ_DATA_4B_STR8]      = { 0xCC, STR1, STR8, STR8, 4, 16 },
    [READ_DATA_4B_DTR8]      = { 0xFD, STR1, DTR8, DTR8, 4, 16 },

    [PAGE_PROGRAM_STR1]   = { 0x02, STR1, STR1, STR1, 3, 0  },
    [PAGE_PROGRAM_STR8]   = { 0xC2, STR1, STR8, STR8, 3, 0  },
    [PAGE_PROGRAM_DTR8]   = { 0xC2, STR1, STR8, STR8, 4, 0  },

    [PAGE_PROGRAM_4B_STR1]   = { 0x12, STR1, STR1, STR1, 4, 0 },
    [PAGE_PROGRAM_4B_STR_1_1_8] = {0x84, STR1, STR1, STR8, 4, 0},
    [PAGE_PROGRAM_4B_STR8]   = { 0x8E, STR1, STR8, STR8, 4, 0 },
    [PAGE_PROGRAM_4B_DTR8]   = { 0x8E, STR1, DTR8, DTR8, 4, 0 },

    [ERASE_SECTOR_STR1]   = { 0x20, STR1, STR1, STR1 },
    [ERASE_SECTOR_STR8]   = { 0x20, STR1, STR8, STR8 },
    [ERASE_SECTOR_DTR8]   = { 0x21, DTR8, DTR8, DTR8 },

    [WRITE_ENABLE_STR1]   = { 0x06, STR1, STR1, STR1 },
    [WRITE_ENABLE_STR8]   = { 0x06, STR1, STR8, STR8 },
    [WRITE_ENABLE_DTR8]   = { 0x06, DTR8, DTR8, DTR8 },

    [ERASE_CHIP]          = { 0xC7, STR1, STR1, STR1 }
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
inline int flash_lut_select(enum io_lines ios, enum data_rate dtr, int base_index)
{
    switch (base_index) {

        case READ_ID_STR1:
            return (ios == IO8 && dtr == DDR) ? READ_ID_DTR8 :
                   (ios == IO8)              ? READ_ID_STR8 : READ_ID_STR1;
        case FAST_READ_DATA_STR1:
            return  (ios == IO8 && dtr == DDR) ? READ_DATA_DTR8 :
                    (ios == IO8 && dtr == SDR) ? READ_DATA_STR8 :
                    (ios == IO1 && dtr == DDR) ? READ_DATA_DTR1 :
                    FAST_READ_DATA_STR1;
        case READ_DATA_STR1:
            return  (ios == IO8 && dtr == DDR) ? READ_DATA_DTR8 :
                    (ios == IO8 && dtr == SDR) ? READ_DATA_STR8 :
                    (ios == IO1 && dtr == DDR) ? READ_DATA_DTR1 :
                    READ_DATA_STR1;
        case PAGE_PROGRAM_STR1:
            return (ios == IO8 && dtr == DDR) ? PAGE_PROGRAM_DTR8 :
                   (ios == IO8)              ? PAGE_PROGRAM_STR8 :
                   (ios == IO4 && dtr == SDR) ? PAGE_PROGRAM_STR1 :
                    PAGE_PROGRAM_STR1;
        case ERASE_SECTOR_STR1:
            return (ios == IO8 && dtr == DDR) ? ERASE_SECTOR_DTR8 :
                   (ios == IO8)              ? ERASE_SECTOR_STR8 : ERASE_SECTOR_STR1;
        case WRITE_ENABLE_STR1:
            return (ios == IO8 && dtr == DDR) ? WRITE_ENABLE_DTR8 :
                   (ios == IO8)              ? WRITE_ENABLE_STR8 : WRITE_ENABLE_STR1;
        case READ_DATA_4B_STR1:
            return (ios == IO8 && dtr == DDR) ? READ_DATA_4B_DTR8 :
                   (ios == IO8)              ? READ_DATA_4B_STR8 : READ_DATA_4B_STR1;
        case PAGE_PROGRAM_4B_STR1:
            return (ios == IO8 && dtr == DDR) ? PAGE_PROGRAM_4B_DTR8 :
                   (ios == IO8)              ? PAGE_PROGRAM_4B_STR8 : PAGE_PROGRAM_4B_STR1;
        default:
            return base_index;
    }
}

#ifdef __cplusplus
}
#endif

#endif    // __ISSI25WX256_H_
