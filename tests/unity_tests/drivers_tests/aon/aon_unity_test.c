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
 * @file aon_unity_test.c
 *
 * @brief This file contains unit tests for the AON driver
 *
 * @details Test basic functionality: configuration, GPIO triggers, gear switching
 */

//****************************** Include files *********************************

#include <stdlib.h>
#include <stdint.h>
#include "aon_test.h"
#include "unity.h"
#include "clk.h"
#include "logger.h"

//************************** Function definitions ******************************

/**
 * Wrapper calls for unity
 */

static void aon_unity_test_timers()
{
    uint32_t rc;

    rc = aon_test_timers();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, AON_TEST_RC_OK, "aon_test_timers - failed");
}

static void aon_unity_test_i2cs()
{
    uint32_t rc;

    rc = aon_test_i2cs();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, AON_TEST_RC_OK, "aon_test_i2cs - failed");
}

static void aon_unity_test_sm()
{
    uint32_t rc;

    rc = aon_test_sm();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, AON_TEST_RC_OK, "aon_test_sm - failed");
}

static void aon_unity_test_gpo()
{
    uint32_t rc;

    rc = aon_test_gpo();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, AON_TEST_RC_OK, "aon_test_gpo - failed");
}

static void aon_unity_test_power_config()
{
    uint32_t rc;

    rc = aon_test_power_config();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, AON_TEST_RC_OK, "aon_test_power_config - failed");
}

static void aon_unity_test_por()
{
    uint32_t rc;

    rc = aon_test_por();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, AON_TEST_RC_OK, "aon_test_por - failed");
}

static void aon_unity_test_force_mode()
{
    uint32_t rc;

    rc = aon_test_force_mode();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, AON_TEST_RC_OK, "aon_test_force_mode - failed");
}

static void aon_unity_test_misc()
{
    uint32_t rc;

    rc = aon_test_misc();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, AON_TEST_RC_OK, "aon_test_misc - failed");
}

/**
 * @brief	Run all the unit tests of the AON driver
 *
 * @return	pass/fail status
 */
int aon_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("AON test: start");

    clk_init_tree(CLK_PLL_CFG_HIGH);

    RUN_TEST(aon_unity_test_timers);						///< test AON timers functionality
    RUN_TEST(aon_unity_test_i2cs);							///< test AON I2C slave functionality
    RUN_TEST(aon_unity_test_sm);							///< test state machine configurations
    RUN_TEST(aon_unity_test_gpo);							///< test AON GPO configurations
    RUN_TEST(aon_unity_test_power_config);					///< test AON I2C power related functions
    RUN_TEST(aon_unity_test_por);							///< test power on reset configurations
    RUN_TEST(aon_unity_test_force_mode);					///< test force mode configurations
    RUN_TEST(aon_unity_test_misc);							///< test miscellaneous functions not covered by other tests

    TEST_MESSAGE("AON test: end");
    return UNITY_END();
}
