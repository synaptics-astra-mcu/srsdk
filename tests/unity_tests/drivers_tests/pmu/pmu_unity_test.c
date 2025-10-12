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
 * @file pmu_unity_test.c
 *
 * @brief This file contains unit tests for the PMU 
 *
 * @details Test basic functionality and API for the PMU
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "pmu_test.h"
#include "unity.h"

//************************** Function definitions ******************************

/**
 * Wrapper calls for unity
 */

/**
 * @brief	Test PMU enable function
 *
 * @return	pass/fail status
 */
static void pmu_unity_test_enable(void)
{
    uint32_t rc = pmu_test_enable();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, PMU_TEST_RC_OK, "pmu_test_enable - failed");
}

/**
 * @brief	Test PMU disable function
 *
 * @return	pass/fail status
 */
static void pmu_unity_test_disable(void)
{
    uint32_t rc = pmu_test_disable();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, PMU_TEST_RC_OK, "pmu_test_disable - failed");
}

/**
 * @brief	Test PMU add event tracker function
 *
 * @return	pass/fail status
 */
static void pmu_unity_test_add_event_tracker(void)
{
    uint32_t rc = pmu_test_add_event_tracker();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, PMU_TEST_RC_OK, "pmu_test_add_event_tracker - failed");
}

/**
 * @brief	Test PMU remove event tracker function
 *
 * @return	pass/fail status
 */
static void pmu_unity_test_remove_event_tracker(void)
{
    uint32_t rc = pmu_test_remove_event_tracker();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, PMU_TEST_RC_OK, "pmu_test_remove_event_tracker - failed");
}

/**
 * @brief	Test PMU start function
 *
 * @return	pass/fail status
 */
static void pmu_unity_test_start(void)
{
    uint32_t rc = pmu_test_start();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, PMU_TEST_RC_OK, "pmu_test_start - failed");
}

/**
 * @brief	Test PMU stop function
 *
 * @return	pass/fail status
 */
static void pmu_unity_test_stop(void)
{
    uint32_t rc = pmu_test_stop();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, PMU_TEST_RC_OK, "pmu_test_stop - failed");
}

/**
 * @brief	Test PMU get cycles function
 *
 * @return	pass/fail status
 */
static void pmu_unity_test_get_cycles(void)
{
    uint32_t rc = pmu_test_get_cycles();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, PMU_TEST_RC_OK, "pmu_test_get_cycles - failed");
}

/**
 * @brief	Test PMU get event count function
 *
 * @return	pass/fail status
 */
static void pmu_unity_test_get_event_count(void)
{
    uint32_t rc = pmu_test_get_event_count();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, PMU_TEST_RC_OK, "pmu_test_get_event_count - failed");
}

/**
 * @brief	Run all the unit tests of the PMU driver
 *
 * @return	pass/fail status
 */
int pmu_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("pmu test: start");

    RUN_TEST(pmu_unity_test_enable);				///< Test pmu enable
    RUN_TEST(pmu_unity_test_disable);				///< Test pmu disable
    RUN_TEST(pmu_unity_test_add_event_tracker);		///< Test pmu add event tracker
    RUN_TEST(pmu_unity_test_remove_event_tracker);	///< Test pmu remove event tracker
    RUN_TEST(pmu_unity_test_start);					///< Test pmu start
    RUN_TEST(pmu_unity_test_stop);					///< Test pmu stop
    RUN_TEST(pmu_unity_test_get_cycles);			///< Test pmu get cycles
    RUN_TEST(pmu_unity_test_get_event_count);		///< Test pmu get event count

    TEST_MESSAGE("pmu test: end");
    return UNITY_END();
}
