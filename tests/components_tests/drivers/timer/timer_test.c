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
 * @file	timer_test.c
 *
 * @brief	This file contains functions to unit test the Timer driver
 *
 * @details The tests are divided into 2 types:
 *			positive tests - check functionality, expected to pass
 *			negative tests - check error conditions, expected to fail
 */

//****************************** Include files *********************************

#include <stdint.h>
#include "Driver_Common.h"
#include "timer.h"
#include "timer_internal.h"			// Required for timer_handler_main which is needed to simulate interrupts in FVP
#include "timer_test.h"


//**************************** Macro definitions *******************************

//************************ Local Variable Definitions **************************

//**************************** Function definitions ****************************

/**
 * @brief	Test timer driver initialization
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_init(void)
{
    int32_t rc;

    rc = timer_init();
    if (rc != ARM_DRIVER_OK)
    {
        return TIMER_TEST_RC_FAIL;
    }

    rc = timer_init();
    if (rc != ARM_DRIVER_OK)
    {
        return TIMER_TEST_RC_FAIL;
    }
    
    return TIMER_TEST_RC_OK;
}

/**
 * @brief	Test non-blocking timers in ticks
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_start_ticks(void)
{
    int32_t rc;
    en_timer_id timer_id;
    uint32_t timeout_ticks;

    // #1 - Check for value above maximum
    timeout_ticks = UINT32_MAX;
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER0 - shouldn't pass due to timeout_ticks being too high
    if (rc != TIMER_ERROR_INVALID_TIMEOUT) {return TIMER_TEST_RC_FAIL;}

    // #2 - Check for value below minimum
    timeout_ticks = 0;
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER0 - shouldn't pass due to timeout_ticks being too low
    if (rc != TIMER_ERROR_INVALID_TIMEOUT) {return TIMER_TEST_RC_FAIL;}

    // #3 - Check handling of busy error
    timeout_ticks = 10000;
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER0 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER1 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER2 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER3 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER_SLOWCLK - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // should get busy since all timers are running
    if (rc != TIMER_ERROR_TIMER_BUSY) {return TIMER_TEST_RC_FAIL;}

    timer_test_stop_and_trigger_handlers(); // Manually stop all timers & trigger handlers

    return TIMER_TEST_RC_OK;
}

/**
 * @brief	Test non-blocking timers in us
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_start_us(void)
{
    int32_t rc;
    en_timer_id timer_id;
    uint32_t timeout_us;

    // #1 - Check for value above maximum
    timeout_us = UINT32_MAX;
    rc = timer_start_us(timeout_us, timer_test_callback, &timer_id); // TIMER0 - shouldn't pass due to timeout_us being too high
    if (rc != TIMER_ERROR_INVALID_TIMEOUT) {return TIMER_TEST_RC_FAIL;}

    // #2 - Check for value below minimum
    timeout_us = 0;
    rc = timer_start_us(timeout_us, timer_test_callback, &timer_id); // TIMER0 - shouldn't pass due to timeout_us being too low
    if (rc != TIMER_ERROR_INVALID_TIMEOUT) {return TIMER_TEST_RC_FAIL;}

    // #3 - Check handling of busy error
    timeout_us = 10000;
    rc = timer_start_us(timeout_us, timer_test_callback, &timer_id); // TIMER0 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_us(timeout_us, timer_test_callback, &timer_id); // TIMER1 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_us(timeout_us, timer_test_callback, &timer_id); // TIMER2 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_us(timeout_us, timer_test_callback, &timer_id); // TIMER3 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_us(timeout_us, timer_test_callback, &timer_id); // TIMER_SLOWCLK - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_us(timeout_us, timer_test_callback, &timer_id); // should get busy since all timers are running
    if (rc != TIMER_ERROR_TIMER_BUSY) {return TIMER_TEST_RC_FAIL;}

    timer_test_stop_and_trigger_handlers();	// Manually stop all timers & trigger handlers

    return TIMER_TEST_RC_OK;
}

/**
 * @brief	Test stopping running timers
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_stop(void)
{
    int32_t rc;
    en_timer_id timer_id;
    uint32_t timeout_ticks;

    timeout_ticks = 10000;
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER0 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER1 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER2 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER3 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER_SLOWCLK - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}

    for (timer_id = TIMER0; timer_id < TIMER_MAX_NUM_TIMERS; timer_id++)
    {
        rc = timer_stop(timer_id);
        if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    }

    timer_test_stop_and_trigger_handlers();	// Manually stop all timers & trigger handlers

    return TIMER_TEST_RC_OK;
}

/**
 * @brief	Simulate interrupt triggers for unit tests
 * @param	none
 * @return	Success/error code
 */
void timer_test_stop_and_trigger_handlers(void)
{
    en_timer_id timer_id;
    en_timer_status timer_status;


    for (timer_id = TIMER0; timer_id < TIMER_MAX_NUM_TIMERS; timer_id++)
    {
        timer_get_status(timer_id, &timer_status);
        if (timer_status == TIMER_RUNNING)
        {
            timer_stop(timer_id);
        }
    }
}

/**
 * @brief	Test getting a status of a timer
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_get_status(void)
{
    int32_t rc;
    en_timer_id timer_id;
    uint32_t timeout_ticks;
    en_timer_status timer_status;

    // #1 - Check invalid timer id (too low)
    rc = timer_get_status(-1, &timer_status);
    if (rc != TIMER_ERROR_INVALID_ID) {return TIMER_TEST_RC_FAIL;}

    // #2 - Check invalid timer id (too high)
    rc = timer_get_status(100, &timer_status);
    if (rc != TIMER_ERROR_INVALID_ID) {return TIMER_TEST_RC_FAIL;}

    // #3 - Check status of idle timer
    rc = timer_get_status(TIMER0, &timer_status);
    if ((rc != ARM_DRIVER_OK) || (timer_status != TIMER_IDLE)) {return TIMER_TEST_RC_FAIL;}

    // #4 - Check status of a running timer
    timeout_ticks = 10000;
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER0 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_get_status(TIMER0, &timer_status);
    if ((rc != ARM_DRIVER_OK) || (timer_status != TIMER_RUNNING)) {return TIMER_TEST_RC_FAIL;}

    timer_test_stop_and_trigger_handlers();	// Manually stop all timers & trigger handlers

    return TIMER_TEST_RC_OK;
}

/**
 * @brief	Test getting the remaining ticks of a timer
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_get_remaining_ticks(void)
{
    int32_t rc;
    en_timer_id timer_id;
    uint32_t timeout_ticks;
    int32_t  remaining_ticks_1, remaining_ticks_2;

    // #1 - Start a timer and check remaining ticks twice to see that it decreased
    timeout_ticks = 10000;
    rc = timer_start_ticks(timeout_ticks, timer_test_callback, &timer_id); // TIMER0 - should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_get_remaining_ticks(timer_id, &remaining_ticks_1);
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_get_remaining_ticks(timer_id, &remaining_ticks_2);
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}

    if (remaining_ticks_1 == remaining_ticks_2)
    {
        return TIMER_TEST_RC_FAIL; // In a real scenario, this should be a fail since the timer should be counting and changing
    }

    timer_test_stop_and_trigger_handlers();	// Manually stop all timers & trigger handlers

    return TIMER_TEST_RC_OK;
}

/**
 * @brief	Test getting the timeout range in ticks
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_get_timeout_range_ticks(void)
{
    int32_t rc;
    uint32_t min_timeout_ticks, max_timeout_ticks;

    // #1 - Get timeout range
    rc = timer_get_timeout_range_ticks(&min_timeout_ticks, &max_timeout_ticks);
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}

    return TIMER_TEST_RC_OK;
}

/**
 * @brief	Test getting the timeout range in us
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_get_timeout_range_us(void)
{
    int32_t rc;
    uint32_t min_timeout_us, max_timeout_us;

    // #1 - Get timeout range
    rc = timer_get_timeout_range_us(&min_timeout_us, &max_timeout_us);
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    
    return TIMER_TEST_RC_OK;
}

/**
 * @brief	Test getting system count
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_get_system_count(void)
{
    int32_t rc;
    uint32_t syscount_low_1, syscount_low_2;
    uint32_t syscount_high_1, syscount_high_2;

    // #1 - Get system count twice and see that it advanced
    rc = timer_get_system_count(&syscount_low_1, &syscount_high_1);
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}
    rc = timer_get_system_count(&syscount_low_2, &syscount_high_2);
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}

    if ((syscount_low_1 == syscount_low_2) && (syscount_high_1 == syscount_high_2))
    {
        return TIMER_TEST_RC_FAIL; // In a real scenario, this should be a fail since the timer should be counting and changing
    }

    return TIMER_TEST_RC_OK;
}

/**
 * @brief	Test getting timer driver statistics
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_get_statistics(void)
{
    int32_t rc;
    uint32_t count_0, count_1, count_2, count_3, count_4;
    uint16_t busy_count;

    // #1 - Get timer statistics
    rc = timer_get_statistics(&busy_count, &count_0, &count_1, &count_2, &count_3, &count_4);
    if ((rc != ARM_DRIVER_OK) || 
        (!busy_count || !count_0 || !count_1 || !count_2 || !count_3 || !count_4)) 
    {
        return TIMER_TEST_RC_FAIL;
    }

    return TIMER_TEST_RC_OK;
}

/**
 * @brief	Test clearing timer driver statistics
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_clear_statistics(void)
{
    int32_t rc;
    uint32_t count_0, count_1, count_2, count_3, count_4;
    uint16_t busy_count;

    // #1 - Clear timer statistics
    rc = timer_clear_statistics();
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}

    // #2 - Get timer statistics and verify they are all cleared
    rc = timer_get_statistics(&busy_count, &count_0, &count_1, &count_2, &count_3, &count_4);
    if ((rc != ARM_DRIVER_OK) || 
        (busy_count || count_0 || count_1 || count_2 || count_3 || count_4)) 
    {
        return TIMER_TEST_RC_FAIL;
    }

    return TIMER_TEST_RC_OK;
}

/**
 * @brief	timer_test_wait_ticks - Test blocking timers in ticks
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_wait_ticks(void)
{
    int32_t rc;
    uint32_t timeout_ticks;

    // #1 - Check for value above maximum
    timeout_ticks = UINT32_MAX;
    rc = timer_wait_ticks(timeout_ticks); // TIMER0 - shouldn't pass due to timeout_ticks being too high
    if (rc != TIMER_ERROR_INVALID_TIMEOUT) {return TIMER_TEST_RC_FAIL;}

    // #2 - Check for value below minimum
    timeout_ticks = 0;
    rc = timer_wait_ticks(timeout_ticks); // TIMER0 - shouldn't pass due to timeout_ticks being too low
    if (rc != TIMER_ERROR_INVALID_TIMEOUT) {return TIMER_TEST_RC_FAIL;}

    // #3 - Check wait function
    timeout_ticks = 1500;
    rc = timer_wait_ticks(timeout_ticks); // should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}

    return TIMER_TEST_RC_OK;
}

/**
 * @brief	timer_test_wait_us - Test blocking timers in us
 * @param	none
 * @return	Success/error code
 */
uint32_t timer_test_wait_us(void)
{
    int32_t rc;
    uint32_t timeout_us;

    // #1 - Check for value above maximum
    timeout_us = UINT32_MAX;
    rc = timer_wait_us(timeout_us); // TIMER0 - shouldn't pass due to timeout_us being too high
    if (rc != TIMER_ERROR_INVALID_TIMEOUT) {return TIMER_TEST_RC_FAIL;}

    // #2 - Check for value below minimum
    timeout_us = 0;
    rc = timer_wait_us(timeout_us); // TIMER0 - shouldn't pass due to timeout_us being too low
    if (rc != TIMER_ERROR_INVALID_TIMEOUT) {return TIMER_TEST_RC_FAIL;}

    timeout_us = 300;
    rc = timer_wait_us(timeout_us); // should pass
    if (rc != ARM_DRIVER_OK) {return TIMER_TEST_RC_FAIL;}

    return TIMER_TEST_RC_OK;
}

void TIMER0_Handler_Test(void)
{
    timer_handler_main(TIMER0);
}

void TIMER1_Handler_Test(void)
{
    timer_handler_main(TIMER1);
}

void TIMER2_Handler_Test(void)
{
    timer_handler_main(TIMER2);
}

void TIMER3_Handler_Test(void)
{
    timer_handler_main(TIMER3);
}

void SLOWCLK_Timer_Handler_Test(void)
{
    timer_handler_main(TIMER_SLOWCLK);
}

/**
 * @brief	timer_test_callback - an example callback for testing
 * @param	none
 * @return	Success/error code
 */
void timer_test_callback(en_timer_id timer_id, en_timer_event timer_event)
{
    //LOG_DEBUG(LOG_MOD_TIMER, "cb timer_id=%d timer_event=%d\n", timer_id, timer_event);
}
