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
 * @file	app_hook.c
 *
 * @brief	This file implements the Application functions during APBL 
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
//
#include "utils.h"
#include "cmsis_compiler.h"
// AON Drv
#include "aon.h"
// Hardware Registers
#include "aon_por_registers.h"
#include "aon_main_registers.h"
#include "global_registers.h"
// Common Driver definitions
#include "Driver_Common.h"
// Hardware Macros
#include "hw_reg_macro.h"
//
#include "app_hook.h"

/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
#define HOOK_GPIO_NUM 		(2)			// GPIO Number
#define HOOK_GPIO_DIR_OUT 	(1)			// GPIO direction as Output
#define HOOK_GPIO_NOP_WAIT 	(100000) 	// num NOP to wait
/*----------------------------------------------------------------------------
Variable Definitions
*---------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
#if CONFIG_APP_HOOK_REF_CODE
static void gpio_init(uint32_t gpio_num, uint8_t direction);
static int32_t por_get_reset_cause(void);
#endif

/*----------------------------------------------------------------------------
 Function definitions
 *---------------------------------------------------------------------------*/

#if CONFIG_APP_HOOK_REF_CODE
/**
 * @brief Initialize GPIO #x as Input or Output
 *
 * @param gpio_num - GPIO number
 * @param direction - Input or Output
 */
static void gpio_init(uint32_t gpio_num, uint8_t direction)
{
	p_utils_enable_gpio(gpio_num, direction); 	// enable gpio and it's direction
	p_utils_clr_gpio(gpio_num);					// clear gpio
}

/**
 * @brief	read reset cause event register
 */
static int32_t por_get_reset_cause(void)
{
	return hw_reg_read(AON_POR_BASE_ADDRESS + AON_POR_POR_REGISTERS_POR_CAUSE_EVENTS_OFFSET);
}

/**
 * @brief	clear reset cause event
 *
 * @param cause_mask - event mask to clear
 */
static int32_t por_clear_reset_cause(uint32_t cause_mask)
{
	if (cause_mask >= AON_POR_RST_CAUSE_LAST) 														// validity check
		return ARM_DRIVER_ERROR_PARAMETER;

	hw_reg_write(AON_POR_BASE_ADDRESS + AON_POR_POR_REGISTERS_POR_CAUSE_EVENTS_OFFSET, cause_mask); // Clear the cause

	return ARM_DRIVER_OK;
}
#endif

/*-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

/**
 * @brief example/reference code for app hook func that:
 * init GPIO
 * set() GPIO #x
 * clear GPIO #x after some delay
 *
 */
uint32_t p_app_hook(void)
{
	uint32_t ret_code = ARM_DRIVER_OK;
#if CONFIG_APP_HOOK_REF_CODE
	uint32_t g3_wake_causes_mask, reset_cause_mask;

	gpio_init(HOOK_GPIO_NUM, HOOK_GPIO_DIR_OUT); 														// init GPIO #2 as Output
	g3_wake_causes_mask = hw_reg_read(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE_OFFSET);// get gear3 wake up causes
	if(g3_wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_CDM_EVENT_MASK) 									// in-case of CDM cause, toggle gpio#2 twice
	{
		p_utils_wait_nop(HOOK_GPIO_NOP_WAIT);

		p_utils_set_gpio(HOOK_GPIO_NUM);
		p_utils_wait_nop(HOOK_GPIO_NOP_WAIT);

		p_utils_clr_gpio(HOOK_GPIO_NUM);
		p_utils_wait_nop(HOOK_GPIO_NOP_WAIT);
	}

	reset_cause_mask = por_get_reset_cause();															// get AON POR cause
	if (reset_cause_mask & AON_POR_RST_EVENT_SW_RESET_MASK) 											// in-case cause is SW RST, toggle gpio#2 four times
	{
		p_utils_wait_nop(HOOK_GPIO_NOP_WAIT);

		p_utils_set_gpio(HOOK_GPIO_NUM);
		p_utils_wait_nop(HOOK_GPIO_NOP_WAIT);

		p_utils_clr_gpio(HOOK_GPIO_NUM);
		p_utils_wait_nop(HOOK_GPIO_NOP_WAIT);

		p_utils_set_gpio(HOOK_GPIO_NUM);
		p_utils_wait_nop(HOOK_GPIO_NOP_WAIT);

		p_utils_clr_gpio(HOOK_GPIO_NUM);
		p_utils_wait_nop(HOOK_GPIO_NOP_WAIT);
	}
#endif
	
	return ret_code;
}

// EOF
