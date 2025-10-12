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
 * @file hal_common.c
 *
 * @brief This file contains service functions for the SDK HAL drivers
 *
 */

//****************************** Include files *********************************

#include <stdint.h>
#include "global_registers.h"
#include "hw_reg_macro.h"
#include "hal_common.h"
#include "hal_common_internal.h"


//**************************** Function definitions ****************************

/**
 * @brief	See details in hal_common.h
 */
int32_t hal_software_reset(int8_t reset_bit)
{
	uint32_t reset_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_APB_PERIF_RST_OFFSET;
	uint32_t reset_stat_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_APB_PERIF_RST_STS_OFFSET;
	uint32_t loop_cnt = 0;									// loop guard

	if (reset_bit == HAL_INVALID_RST_BIT)
		return HAL_ERROR_UNSUPPORTED;

	/// issue a reset of the device
	hw_reg_write_field(reset_reg_addr, reset_bit, 1, 1);

	/// wait for reset process to complete
	while (hw_reg_read_field(reset_stat_reg_addr, reset_bit, 1) == 0)
	{
		if (++loop_cnt > HAL_LOOP_GUARD_MAX_COUNT)			// reached timeout?
			return HAL_ERROR_TIMEOUT;
	}

	/// clear the bit in the reset and status registers
	hw_reg_write_field(reset_stat_reg_addr, reset_bit, 1, 0);
	hw_reg_write_field(reset_reg_addr, reset_bit, 1, 0);

	return HAL_STATUS_OK;
}
