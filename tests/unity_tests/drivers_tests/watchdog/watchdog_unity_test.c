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
 * @file watchdog_unity_test.c
 *
 * @brief This file contains unit tests for the Watchdog driver
 *
 * @details Test basic functionality and API for the Watchdog timer
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "watchdog_test.h"
#include "unity.h"

//************************** Function definitions ******************************

/**
 * Wrapper calls for unity
 */

/**
 * @brief	Test watchdog timer start function
 *
 * @return	pass/fail status
 */
static void watchdog_unity_test_start(void)
{
    uint32_t rc = watchdog_test_start();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, WATCHDOG_TEST_RC_OK, "watchdog_test_start - failed");
}

/**
 * @brief	Test watchdog timer stop function
 *
 * @return	pass/fail status
 */
static void watchdog_unity_test_stop(void)
{
    uint32_t rc = watchdog_test_stop();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, WATCHDOG_TEST_RC_OK, "watchdog_test_stop - failed");
}

/**
 * @brief	Test getting the status of the watchdog timer
 *
 * @return	pass/fail status
 */
static void watchdog_unity_test_get_status(void)
{
    uint32_t rc = watchdog_test_get_status();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, WATCHDOG_TEST_RC_OK, "watchdog_test_get_status - failed");
}

/**
 * @brief	Test refreshing the watchdog timer
 *
 * @return	pass/fail status
 */
static void watchdog_unity_test_refresh(void)
{
    uint32_t rc = watchdog_test_refresh();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, WATCHDOG_TEST_RC_OK, "watchdog_test_refresh - failed");
}

/**
 * @brief	Run all the unit tests of the Watchdog driver
 *
 * @return	pass/fail status
 */
int watchdog_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("watchdog test: start");

    RUN_TEST(watchdog_unity_test_start);			///< Test watchdog start
    RUN_TEST(watchdog_unity_test_stop);				///< Test watchdog stop
    RUN_TEST(watchdog_unity_test_get_status);		///< Test getting status of the watchdog timer
    RUN_TEST(watchdog_unity_test_refresh);			///< Test refreshing the watchdog

    TEST_MESSAGE("watchdog test: end");
    return UNITY_END();
}
