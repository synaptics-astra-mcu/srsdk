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
 * @file	timer_test.h
 *
 * @brief	This file contains exported definitions and function declarations
 * 		 	of the Timer driver unit test
 *
 * @details
 */

#ifndef _TIMER_TEST_H_
#define _TIMER_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include "timer.h"


//**************************** Macro definitions *******************************

//***************************** Type definitions *******************************

typedef enum
{
    TIMER_TEST_RC_OK = 0,
    TIMER_TEST_RC_FAIL = 1
} en_timer_test_rc;

//*************************** Function Declarations ****************************

/**
 * @brief	Run all the unit tests of the Timer driver
 *
 * @return	pass/fail status
 */
uint32_t	timer_test_init(void);
uint32_t	timer_test_get_timeout_range_ticks(void);
uint32_t	timer_test_get_timeout_range_us(void);
uint32_t	timer_test_get_system_count(void);
uint32_t	timer_test_start_ticks(void);
uint32_t	timer_test_get_status(void);
uint32_t	timer_test_get_remaining_ticks(void);
uint32_t	timer_test_stop(void);
uint32_t	timer_test_get_statistics(void);
uint32_t	timer_test_clear_statistics(void);
uint32_t	timer_test_start_us(void);
uint32_t	timer_test_wait_ticks(void);
uint32_t	timer_test_wait_us(void);

void		timer_test_stop_and_trigger_handlers(void);
void		TIMER0_Handler_Test(void);
void		TIMER1_Handler_Test(void);
void		TIMER2_Handler_Test(void);
void		TIMER3_Handler_Test(void);
void		SLOWCLK_Timer_Handler_Test(void);
void		timer_test_callback(en_timer_id timer_id, en_timer_event timer_event);

#ifdef __cplusplus
}
#endif

#endif	// _UART_TEST_H_
