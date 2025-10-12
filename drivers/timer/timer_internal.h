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
 * @file	timer_internal.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the Timer driver
 *
 * @details
 */

#ifndef _TIMER_INTERNAL_H_
#define _TIMER_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"

//**************************** Macro definitions *******************************

#define TIMER_NUM_SYSTEM_TIMERS             4
#define TIMER_NUM_CMSDK_TIMERS              1
#define TIMER_MIN_US                        50          // On FPGA this is currently the minimum time, revisit this value on chip
#define TIMER_MAX_TICKS                     (INT32_MAX)
#define TIMER_MAX_WAIT                      2           // Defines up to how many loop arounds are acceptable for wait syscount low value

#define TIMER_SYSTEM_TIMER_ENABLE_IMASK         0x3 // CNTP_CTL.IMASK = 1 & CNTP_CTL.ENABLE = 1
#define TIMER_SYSTEM_TIMER_DISABLE              0x2 // CNTP_CTL.IMASK = 1 & CNTP_CTL.ENABLE = 0
#define TIMER_SYSTEM_TIMER_DISABLE_IMASK        0x1 // CNTP_CTL.IMASK = 0 & CNTP_CTL.ENABLE = 1
#define TIMER_CMSDK_TIMER_CLEAR_TIMERINTEN      0x1 // TimerIntEn = 0 & Enable = 1

// The timebased Timer register field CNTP_TVAL defines the timeout value and is signed 32-bit
// The clock frequency divided by 1,000,000 gives us the number of ticks per us
#define MAX_DELAY_US(clock_freq)        (TIMER_MAX_TICKS / (clock_freq / 1000000))
#define US_TO_TICK(us,clock_freq)       ((us) * ((clock_freq) / 1000000))
#define TIMER_OVERHEAD_CPU_TICKS        700 // Amount of overhead ticks in CPU_CLK ticks
#define TIMER_CLK_RATIO                 0.125 // CPU_CNT_CLK is 1/8 of CPU_CLK
#define TIMER_OVERHEAD_TICKS            ((TIMER_OVERHEAD_CPU_TICKS) * (TIMER_CLK_RATIO))

//***************************** Type definitions *******************************

/// Struct that contains information for each individual timer
typedef struct
{
    volatile en_timer_status status;
    uint32_t usage_count;
    en_timer_event event;
    pf_timer_cb callback;
} timer_configuration_t;

//*************************** Variable Declarations ****************************

//*************************** Function Declarations ****************************

/**
 * @brief	Timer driver main handler function which handles interrupts
 * @param	timer_id - timer identification value
 * @return	None
 */
void    timer_handler_main(en_timer_id timer_id);

#ifdef __cplusplus
}
#endif

#endif	// _TIMER_INTERNAL_H_
