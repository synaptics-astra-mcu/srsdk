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
 * @file	dev_xspi.c
 *
 * @brief	This file implements the xSPI Device
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include "syna_device.h"
#include "hardware_reg.h"
#include "dev_xspi.h"
// Utilities
#include "utils.h"
// Type Definitions
#include "typedefs.h"
// Hardware Macros
#include "hw_reg_macro.h"
// Flash Services
#include "xspi_flash_srv.h"

/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------
Variable Definitions
*---------------------------------------------------------------------------*/
extern uint32_t g_flash_offset; // Holds the flash offset for read/write

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------
 Function definitions
 *---------------------------------------------------------------------------*/

/**
 * @brief
 *
 * @param p_param
 * @return
 */

/**
 * @fn uint32_t dev_xspi_open(void*)
 * @brief Initialize the xSPI module
 *
 * @param p_param - Pointer for xSPI parameters structure
 * @return APBL_RC_OK or APBL_RC_FAIL
 */
uint32_t dev_xspi_open(void *p_param)
{
	uint32_t ret_code = APBL_RC_OK;

	ret_code = xspic_init(true);

	return ret_code;
}

/**
 * @fn uint32_t dev_xspi_close(void)
 * @brief De-Init the xSPI module
 *
 * @return APBL_RC_OK or APBL_RC_FAIL
 */
uint32_t dev_xspi_close(void )
{
	uint32_t ret_code = APBL_RC_OK;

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
 * @fn uint32_t dev_xspi_rx_byte(void)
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

/**
 * @fn void track_reset_cause(uint32_t, uint32_t)
 * @brief For platforms with flash, this can write to a flash address
 *
 * @param addr - Address in RAM
 * @param cause - Reset Cause
 */
void track_reset_cause(uint32_t addr, uint32_t cause)
{

}

// EOF
