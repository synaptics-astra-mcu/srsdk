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
 * @file	watchdog_internal.h
 *
 * @brief	This file contains internal definitions, variable and function declarations
 * 		 	of the Watchdog driver
 *
 * @details
 */

#ifndef _WATCHDOG_INTERNAL_H_
#define _WATCHDOG_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "hardware_reg.h"
#include "hw_reg_macro.h"


//**************************** Macro definitions *******************************

#define WATCHDOG_NUM_INTERRUPTS                 2
#define WATCHDOG_MIN_SECONDS                    1
#define WATCHDOG_UART_TX_TIMEOUT                100
#define WATCHDOG_HW_UART_BAUD_RATE			    57600

// The timeout value is unsigned 32-bit, therefore to get the maximum seconds we divide by the clock frequency
#define MAX_DELAY_SECONDS(clk_freq)				((UINT32_MAX) / (clk_freq))
#define SECONDS_TO_TICKS(seconds, clk_freq)		((seconds) * (clk_freq))

#define WATCHDOG_MSG1_PREFIX                    8
#define WATCHDOG_MSG1_LENGTH                    16

#define WATCHDOG_MSG2_PREFIX                    12
#define WATCHDOG_MSG2_LENGTH                    20

#define WATCHDOG_MSG3_PREFIX                35

#define WATCHDOG_MSG3_LENGTH                    38

#define WATCHDOG_HEADER_LENGTH                  17
#define WATCHDOG_FOOTER_LENGTH                  22


//***************************** Type definitions *******************************

//*************************** Variable Declarations ****************************

//*************************** Function Declarations ****************************

void watchdog_init_syscounter(void);
void watchdog_init_syscounter_register_sequence(void);

#ifdef __cplusplus
}
#endif

#endif	// _WATCHDOG_INTERNAL_H_
