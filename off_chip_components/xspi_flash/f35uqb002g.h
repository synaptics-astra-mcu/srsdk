/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2025 Synaptics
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
 * @file    f35uqb002g_nand.h
 *
 * @brief   SPI NAND command definitions and LUT for xSPI driver
 *
 * @details
 *          This file contains LUT definitions and helpers for
 *          SPI NAND operations with the following opcodes:
 *          - Read ID
 *          - Page Read to Cache
 *          - Cache Read
 *          - Get Feature
 *          - Set Feature
 *          - Write Enable
 *          - Write Disable
 *          - Block Erase
 *          - Program Load
 *          - Program Execute
 */

#ifndef __F35UQB002G_H_
#define __F35UQB002G_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "xspi_registers.h"
#include "flash.h"

/*******************************************************************************
*                            NAND LUT Indices
*******************************************************************************/

/**
 * \brief SPI NAND command LUT indices
 */
enum {
    NAND_READ_ID,

    NAND_PAGE_READ_TO_CACHE,   /* 0x13 : Page → Cache */
    NAND_CACHE_READ_STR1,      /* 0x03 : Cache → Buffer */

    NAND_GET_FEATURE,          /* 0x0F */
    NAND_SET_FEATURE,          /* 0x1F */

    NAND_WRITE_ENABLE,         /* 0x06 */
    NAND_WRITE_DISABLE,        /* 0x04 */

    NAND_BLOCK_ERASE,          /* 0xD8 */
    NAND_PROGRAM_LOAD,         /* 0x02 */
    NAND_PROGRAM_EXECUTE,      /* 0x10 */

    NAND_LUT_MAX
};

/*******************************************************************************
*                            NAND Command LUT
*******************************************************************************/

/**
 * Format:
 * { opcode, cmd_mode, addr_mode, data_mode, addr_bytes, dummy_cycles }
 */
static const uint32_t flash_xspic_nand_lut[NAND_LUT_MAX][6] = {

    [NAND_READ_ID] = {
        0x9F, STR1, STR1, STR1, 0, 8
    },

    /* Page Read → Cache (row/page address) */
    [NAND_PAGE_READ_TO_CACHE] = {
        0x13, STR1, STR1, STR1, 3, 8
    },

    /* Cache Read (column address) */
    [NAND_CACHE_READ_STR1] = {
        0x03, STR1, STR1, STR1, 2, 8
    },

    /* Get Feature */
    [NAND_GET_FEATURE] = {
        0x0F, STR1, STR1, STR1, 1, 8
    },

    /* Set Feature */
    [NAND_SET_FEATURE] = {
        0x1F, STR1, STR1, STR1, 1, 8
    },

    /* Write Enable */
    [NAND_WRITE_ENABLE] = {
        0x06, STR1, STR1, STR1, 0, 0
    },

    [NAND_WRITE_DISABLE] = {
        0x04, STR1, STR1, STR1, 0, 0
    },

    /* Block Erase */
    [NAND_BLOCK_ERASE] = {
        0xD8, STR1, STR1, STR1, 3, 7
    },

    /* Program Data Load */
    [NAND_PROGRAM_LOAD] = {
        0x02, STR1, STR1, STR1, 2, 0
    },

    [NAND_PROGRAM_EXECUTE] = {
        0x10, STR1, STR1, STR1, 3, 7
    },
};

/*******************************************************************************
*                            LUT → Command Macro
*******************************************************************************/

/**
 * \brief Populate xspi_cmd_cfg_t from NAND LUT
 *
 * This macro mirrors the NOR driver pattern:
 *   const uint32_t *lut = flash_xspic_*_lut[idx];
 */
#define NAND_CMD_FROM_LUT(cfg, idx)          \
    do {                                    \
        memset(cfg, 0, sizeof(*cfg));       \
        const uint32_t *lut = flash_xspic_nand_lut[(idx)]; \
        (cfg)->stig_cmd     = lut[0];       \
        (cfg)->cmd_mode     = lut[1];       \
        (cfg)->addr_mode    = lut[2];       \
        (cfg)->data_mode    = lut[3];       \
        (cfg)->addr_bytes   = lut[4];       \
        (cfg)->dummy_count  = lut[5];       \
    } while (0)

/*******************************************************************************
*                            NAND Feature Registers
*******************************************************************************/

#define NAND_FEATURE_ADDR_STATUS     0xC0   /* OIP bit */
#define NAND_FEATURE_ADDR_IO         0xB0   /* QE bit */

/* IO feature bits */
#define NAND_FEATURE_QE              (1 << 0)

#ifdef __cplusplus
}
#endif

#endif /* __F35UQB002G_H_ */
