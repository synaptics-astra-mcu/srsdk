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
 * @file    dev_xspi.c
 *
 * @brief    This file implements the xSPI Device
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <stddef.h>
#include <string.h>
#include "syna_device.h"
#include "dev_xspi.h"
#include "logger.h"
#include "flash.h"
#include "image_parser.h"

/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------
Variable Definitions
*---------------------------------------------------------------------------*/
uint32_t g_flash_offset; // Holds the flash offset for read/write

/*----------------------------------------------------------------------------
 Function Prototypes
*---------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------
 Function definitions
 *---------------------------------------------------------------------------*/

/**
 * @fn uint32_t dev_xspi_open(void*)
 * @brief Initialize the xSPI module
 *
 * @param p_param - Pointer for xSPI parameters structure
 * @return XSPI_OK or APBL_RC_FAIL
 */
uint32_t dev_xspi_open(void *p_param)
{
    int32_t ret_code = 0;
    boot_src_t boot_src = (boot_src_t)p_param;

    ret_code = flash_init(FLASH_INSTANCE_0, 0, boot_src == BOOT_SRC_SPI_NAND ? SPI_NAND : SPI_NOR);
    if (ret_code != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Failed to init flash rc 0x%X\n",ret_code);
        return -1;
    }
    g_flash_offset = 0;
    if (boot_src == BOOT_SRC_SPI_NOR) {
        ret_code = flash_configure_direct_mode(SPI_NOR);
        if (ret_code != 0) {
           LOG_ERROR(LOG_MOD_SYSTEM, "Failed to init xSPI rc 0x%X\n", ret_code);
            return -1;
        }

        if (get_flash_partition_info() != 0) {
            LOG_INFO(LOG_MOD_SYSTEM, "Flash partition magic failed\n");
            return -1;
        }
    } else {
        if (get_nand_partition_info() != 0) {
            LOG_INFO(LOG_MOD_SYSTEM, "NAND partition magic failed\n");
            return -1;
        }
    }
    return ret_code;
}


/**
 * @fn void dev_xspi_tx_data(void*, uint32_t)
 * @brief Write data into the xSPI TX Fifo
 *
 * @param p_data - Data pointer
 * @param u32_size - Data size in Bytes
 */
void dev_xspi_tx_data(void* p_data, uint32_t u32_size)
{
}

/**
 * @brief Read data from the xSPI RX Fifo
 *
 * @param p_data
 * @param u32_size
 * @return uint32_t
 */
uint32_t dev_xspi_rx_data(uint32_t *offset, void* p_data, uint32_t u32_size)
{
    uint32_t i;
    uint32_t *p_rx_data = (uint32_t *)p_data;

    if (p_data == NULL || u32_size == 0 || (*offset == ((uint32_t)-1))) {
        LOG_INFO(LOG_MOD_SYSTEM, "Error Read XSPI invalid param\n");
        return 0;
    }

    for (i = 0; i < u32_size / 4; i++) {
        p_rx_data[i] = *(volatile uint32_t *)(XSPI_XIP_BASE_ADDRESS + *offset);
        *offset += 4;
    }

    if (u32_size % 4) {
        uint8_t *p_rx_byte = (uint8_t *)p_data + (u32_size - (u32_size % 4));
        *p_rx_byte = (*(volatile uint8_t *)(XSPI_XIP_BASE_ADDRESS + *offset)) & 0xFF;
        *offset += 1;
    }

    return u32_size;
}

/**
 * @fn uint32_t dev_xspi_rx_byte(uint32_t *offset)
 * @brief Read 1-Byte from the xSPI RX Fifo
 *
 * @return 1-Byte
 */
uint32_t dev_xspi_rx_byte(void)
{
    uint32_t rx_byte = (*(volatile uint8_t *)(XSPI_XIP_BASE_ADDRESS + g_flash_offset)) & 0xFF;

    g_flash_offset += 1;

    return rx_byte;
}

/**
 * @fn uint32_t dev_xspi_rx_word(void)
 * @brief Read 4-Bytes from the xSPI RX Fifo
 *
 * @return 4-Bytes
 */
uint32_t dev_xspi_rx_word(void)
{
    uint32_t u32_val = *(volatile uint32_t *)(XSPI_XIP_BASE_ADDRESS + g_flash_offset);
    g_flash_offset += 4;
    return u32_val;
}



