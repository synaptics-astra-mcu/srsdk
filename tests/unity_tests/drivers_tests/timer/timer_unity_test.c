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
 * @file timer_unity_test.c
 *
 * @brief This file contains unit tests for the Timer driver
 *
 * @details Test basic functionality: initialization, blocking/non-blocking timers, stop, get timer information
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "timer_test.h"
#include "unity.h"

//************************** Function definitions ******************************

/**
 * Wrapper calls for unity
 */

/**
 * @brief	Test initialization function
 *
 * @return	pass/fail status
 */
static void timer_unity_test_init(void)
{
    uint32_t rc = timer_test_init();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_init - failed");
}

/**
 * @brief	Test getting timeout range in clock ticks
 *
 * @return	pass/fail status
 */
static void timer_unity_test_get_timeout_range_ticks(void)
{
    uint32_t rc = timer_test_get_timeout_range_ticks();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_get_timeout_range_ticks - failed");
}

/**
 * @brief	Test getting timeout range in microseconds
 *
 * @return	pass/fail status
 */
static void timer_unity_test_get_timeout_range_us(void)
{
    uint32_t rc = timer_test_get_timeout_range_us();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_get_timeout_range_us - failed");
}

/**
 * @brief	Test getting system count
 *
 * @return	pass/fail status
 */
static void timer_unity_test_get_system_count(void)
{
    uint32_t rc = timer_test_get_system_count();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_get_system_count - failed");
}

/**
 * @brief	Test non-blocking timer in clock ticks
 *
 * @return	pass/fail status
 */
static void timer_unity_test_start_ticks(void)
{
    uint32_t rc = timer_test_start_ticks();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_start_ticks - failed");
}

/**
 * @brief	Test getting status of a timer
 *
 * @return	pass/fail status
 */
static void timer_unity_test_get_status(void)
{
    uint32_t rc = timer_test_get_status();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_get_status - failed");
}

/**
 * @brief	Test getting remaining clock ticks for a timer
 *
 * @return	pass/fail status
 */
static void timer_unity_test_get_remaining_ticks(void)
{
    uint32_t rc = timer_test_get_remaining_ticks();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_get_remaining_ticks - failed");
}

/**
 * @brief	Test stopping a timer
 *
 * @return	pass/fail status
 */
static void timer_unity_test_stop(void)
{
    uint32_t rc = timer_test_stop();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_stop - failed");
}

/**
 * @brief	Test getting timer driver statistics
 *
 * @return	pass/fail status
 */
static void timer_unity_test_get_statistics(void)
{
    uint32_t rc = timer_test_get_statistics();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_get_statistics - failed");
}

/**
 * @brief	Test clearing timer driver statistics
 *
 * @return	pass/fail status
 */
static void timer_unity_test_clear_statistics(void)
{
    uint32_t rc = timer_test_clear_statistics();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_clear_statistics - failed");
}

/**
 * @brief	Test non-blocking timer in microseconds
 *
 * @return	pass/fail status
 */
static void timer_unity_test_start_us(void)
{
    uint32_t rc = timer_test_start_us();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_start_us - failed");
}

/**
 * @brief	Test blocking timer in clock ticks
 *
 * @return	pass/fail status
 */
static void timer_unity_test_wait_ticks(void)
{
    uint32_t rc = timer_test_wait_ticks();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_wait_ticks - failed");
}

/**
 * @brief	Test blocking timer in microseconds
 *
 * @return	pass/fail status
 */
static void timer_unity_test_wait_us(void)
{
    uint32_t rc = timer_test_wait_us();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, TIMER_TEST_RC_OK, "timer_test_wait_us - failed");
}

/**
 * @brief	Run all the unit tests of the Timer driver for all instances
 *
 * @return	pass/fail status
 */
int timer_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("timer test: start");

    RUN_TEST(timer_unity_test_init);							///< Test initialization
    RUN_TEST(timer_unity_test_get_timeout_range_ticks);			///< Test getting timeout valid range in ticks
    RUN_TEST(timer_unity_test_get_timeout_range_us);			///< Test getting timeout valid range in us
    RUN_TEST(timer_unity_test_get_system_count);				///< Test getting system count
    RUN_TEST(timer_unity_test_start_ticks);						///< Test non-blocking timer in ticks
    RUN_TEST(timer_unity_test_get_status);						///< Test getting status of timer
    RUN_TEST(timer_unity_test_get_remaining_ticks);				///< Test getting remaining ticks on timer
    RUN_TEST(timer_unity_test_stop);							///< Test timer stop
    RUN_TEST(timer_unity_test_get_statistics);					///< Test getting timer driver statistics
    RUN_TEST(timer_unity_test_clear_statistics);				///< Test clearing timer driver statistics
    RUN_TEST(timer_unity_test_start_us);						///< Test non-blocking timer in us
    RUN_TEST(timer_unity_test_wait_ticks);						///< Test blocking timer in ticks
    RUN_TEST(timer_unity_test_wait_us);							///< Test blocking timer in us

    TEST_MESSAGE("timer test: end");
    return UNITY_END();
}
