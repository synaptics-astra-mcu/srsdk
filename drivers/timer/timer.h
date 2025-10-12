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
 * @file	timer.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the Timer driver
 *
 * @details
 */

#ifndef _TIMER_H_
#define _TIMER_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include "Driver_Common.h"  // Required for ARM_DRIVER_ERROR_SPECIFIC definition

//**************************** Macro definitions *******************************

#define TIMER_MAX_NUM_TIMERS                5

// The System Counter runs on the CPU_CNT_CLK, FPGA: 3MHz, Chip: 24MHz
#define TIMER_TICK_TO_MS(tick,clock_freq)   ((tick * 1000) / clock_freq)
#define TIMER_MS_TO_TICK(ms,clock_freq)       ((ms) * ((clock_freq) / 1000))

/// Additional error codes
#define TIMER_ERROR_NOT_INITIALIZED		(ARM_DRIVER_ERROR_SPECIFIC - 20)		///< Timer driver not initialized
#define TIMER_ERROR_INVALID_ID			(ARM_DRIVER_ERROR_SPECIFIC - 21)		///< Invalid Timer ID
#define TIMER_ERROR_INVALID_TIMEOUT		(ARM_DRIVER_ERROR_SPECIFIC - 22)		///< Invalid Timer timeout value
#define TIMER_ERROR_TIMER_BUSY		    (ARM_DRIVER_ERROR_SPECIFIC - 23)		///< All timers are already running (busy)
#define TIMER_ERROR_CLK                 (ARM_DRIVER_ERROR_SPECIFIC - 24)		///< Encountered an issue with clock

//***************************** Type definitions *******************************

/**
 * @brief   en_timer_id - IDs for specific timers
 */
typedef enum
{
    TIMER0,
    TIMER1,
    TIMER2,
    TIMER3,
    TIMER_SLOWCLK,
} en_timer_id;

/**
 * @brief   en_timer_status - timer status
 */
typedef enum
{
    TIMER_UNINITIALIZED,
    TIMER_IDLE,
    TIMER_RUNNING
} en_timer_status;

/**
 * @brief   en_timer_event - possible events that can trigger an interrupt and the timer handler
 */
typedef enum
{
    TIMER_EXPIRED,
    TIMER_CANCELED
} en_timer_event;

/**
 * @brief   pf_timer_cb - timer driver callback function pointer to run when timer interrupt occurs
 */
typedef void (*pf_timer_cb) (en_timer_id timer_id, en_timer_event timer_event);

//*************************** Variable Declarations ****************************

//*************************** Function Declarations ****************************

/**
 * @brief		Start slow timer tick
 * 				we use the slock clock timer as a systick with 1 msec
 * 				we start it only once
 * 				when WFI is enabled with slow clock the count is overwritten
 * 				to the FreeRtOS next wake up
 * @param		timeout_ticks - caller defined timeout value in clock ticks
 * @param		callback_func - caller supplied callback function
 * @param[OUT]	p_timer_id - pointer to timer identification value
 * @return		Success/error code
 */
int32_t timer_start_slow_clk_timer_as_systick(void);

/**
 * @brief	Timer driver initialization
 * @param	none
 * @return	Success/error code
 */
int32_t timer_init(void);

/**
 * @brief		Start a non-blocking timer using clock ticks
 * @param		timeout_ticks - caller defined timeout value in clock ticks
 * @param		callback_func - caller supplied callback function
 * @param[OUT]	p_timer_id - pointer to timer identification value
 * @return		Success/error code
 */
int32_t timer_start_ticks(uint32_t timeout_ticks, pf_timer_cb callback_func, en_timer_id* p_timer_id);

/**
 * @brief		Start slow clock timer non-blocking
 * @param		timeout_ticks - caller defined timeout value in clock ticks
 * @param		callback_func - caller supplied callback function
 * @return		Success/error code
 */
int32_t timer_start_ticks_slowclk(uint32_t timeout_ticks, pf_timer_cb callback_func);

/**
 * @brief		Start a non-blocking timer using us (microseconds)
 * @param		timeout_us - caller defined timeout value in us (microseconds)
 * @param		callback_func - caller supplied callback function
 * @param[OUT]	p_timer_id - pointer to timer identification value
 * @return		Success/error code
 */
int32_t timer_start_us(uint32_t timeout_us, pf_timer_cb callback_func, en_timer_id* p_timer_id);

/**
 * @brief	Start a blocking timer using clock ticks
 * @param	timeout_ticks - caller defined timeout value in clock ticks
 * @return	Success/error code
 */
int32_t timer_wait_ticks(uint32_t timeout_ticks);

/**
 * @brief	Start a blocking timer using us (microseconds)
 * @param	timeout_us - caller defined timeout value in us (microseconds)
 * @return	Success/error code
 */
int32_t timer_wait_us(uint32_t timeout_us);

/**
 * @brief	Stop a running timer
 * @param	timer_id - timer identification value
 * @return	Success/error code
 */
int32_t timer_stop(en_timer_id timer_id);

/**
 * @brief		Get the status of a specific timer
 * @param		timer_id - timer identification value
 * @param[OUT]	p_timer_status - pointer to timer status
 * @return		Success/error code
 */
int32_t timer_get_status(en_timer_id timer_id, en_timer_status* p_timer_status);

/**
 * @brief		Get the remaining clock ticks of a specific timer
 * @param		timer_id - timer identification value
 * @param[OUT]	p_remaining_ticks - pointer to remaining clock ticks value
 * @return		Success/error code
 */
int32_t timer_get_remaining_ticks(en_timer_id timer_id, int32_t* p_remaining_ticks);

/**
 * @brief		Get the range of timeout values in clock ticks
 * @param[OUT]	p_min_timeout_ticks - pointer to minimum timeout clock ticks value
 * @param[OUT]	p_max_timeout_ticks - pointer to maximum timeout clock ticks value
 * @return		Success/error code
 */
int32_t timer_get_timeout_range_ticks(uint32_t* p_min_timeout_ticks, uint32_t* p_max_timeout_ticks);

/**
 * @brief		Get the range of timeout values in us (microseconds)
 * @param[OUT]	p_min_timeout_us - pointer to minimum timeout us (microseconds)
 * @param[OUT]	p_max_timeout_us - pointer to maximum timeout us (microseconds)
 * @return		Success/error code
 */
int32_t timer_get_timeout_range_us(uint32_t* p_min_timeout_us, uint32_t* p_max_timeout_us);

/**
 * @brief		Get statistics from the timer driver
 * @details     Busy count - the amount of times all timers were busy when a new timer request was initiated
 *              Usage count - the amount of times a timer was run (provided for each timer separately)
 * @param[OUT]	p_busy_count - pointer to busy count
 * @param[OUT]	p_count_0 - pointer to usage count for TIMER0
 * @param[OUT]	p_count_1 - pointer to usage count for TIMER1
 * @param[OUT]	p_count_2 - pointer to usage count for TIMER2
 * @param[OUT]	p_count_3 - pointer to usage count for TIMER3
 * @param[OUT]	p_count_4 - pointer to usage count for TIMER_SLOWCLK
 * @return		none
 */
int32_t timer_get_statistics(uint16_t* p_busy_count, uint32_t* p_count_0, uint32_t* p_count_1, uint32_t* p_count_2, uint32_t* p_count_3, uint32_t* p_count_4);

/**
 * @brief	Clear statistics from the timer driver
 * @param	none
 * @return	Success/error code
 */
int32_t timer_clear_statistics(void);

/**
 * @brief		Get the current system count
 * @param[OUT]	p_syscount_low - pointer to system count (low)
 * @param[OUT]	p_syscount_high - pointer to system count (high)
 * @return		Success/error code
 */
int32_t timer_get_system_count(uint32_t* p_syscount_low, uint32_t* p_syscount_high);

/**
 * @brief	TIMER0_Handler - TIMER0 interrupt handler
 * @details	Triggered by TIMER0_IRQn and specified in __VECTOR_TABLE
 * @param	none
 * @return	None
 */
void TIMER0_Handler(void);

/**
 * @brief	TIMER1_Handler - TIMER1 interrupt handler
 * @details	Triggered by TIMER1_IRQn and specified in __VECTOR_TABLE
 * @param	none
 * @return	None
 */
void TIMER1_Handler(void);

/**
 * @brief	TIMER2_Handler - TIMER2 interrupt handler
 * @details	Triggered by TIMER2_IRQn and specified in __VECTOR_TABLE
 * @param	none
 * @return	None
 */
void TIMER2_Handler(void);

/**
 * @brief	TIMER3_Handler - TIMER3 interrupt handler
 * @details	Triggered by TIMER3_AON_IRQn and specified in __VECTOR_TABLE
 * @param	none
 * @return	None
 */
void TIMER3_Handler(void);

/**
 * @brief	SLOWCLK_Timer_Handler - TIMER_SLOWCLK interrupt handler
 * @details	Triggered by SLOWCLK_TIMER_IRQn and specified in __VECTOR_TABLE
 * @param	none
 * @return	None
 */
void SLOWCLK_Timer_Handler(void);

#ifdef __cplusplus
}
#endif

#endif	// _TIMER_H_
