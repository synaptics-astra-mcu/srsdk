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
 * @file	utils.h
 *
 * @brief	This file contains definitions, variable and function declarations
 * 		 	of the utilities
 *
 * @details
 */

#ifndef _UTILS_H_
#define _UTILS_H_

#ifdef __cplusplus
extern "C" {
#endif

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <stdint.h>

#define SET_WARM_BOOT_IND				1
#define WARM_BOOT_USING_HIBERNATION			0
#define WARM_BOOT_IND					(0x7761726D) /* "warm" */
#define COLD_BOOT_IND					(0x636F6C64) /* "cold" */
/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
// System Tick
#define SYST_CSR SysTick->CTRL 	// SysTick Control & Status Register
#define SYST_RVR SysTick->LOAD 	// SysTick Reload Value Register
#define SYST_CVR SysTick->VAL  	// SysTick Current Value Register
#define SYST_CTRL SysTick->CTRL // SysTick Control Register

#define ROUND_UP_A_DIV_B(a, b) (((a - 1) / b) + 1)

#if 1
	#define SYS_CPU_CNT_CLK (24 * 1000 * 1000)
#else
	#define SYS_CPU_CNT_CLK (3 * 1000 * 1000)
#endif

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
void p_utils_dbg_msg(const char *msg, ...);
void p_utils_wait_nop(uint32_t num_nop);
void p_utils_enable_gpio(uint32_t gpio_num, uint8_t direction);
void p_utils_toggle_gpio(uint32_t gpio_num);
void p_utils_set_gpio(uint32_t gpio_num);
void p_utils_clr_gpio(uint32_t gpio_num);
void p_utils_init_sys_counter(void);
uint32_t p_utils_get_sys_count(void);

#ifdef __cplusplus
}
#endif

#endif /* _UTILS_H_ */
