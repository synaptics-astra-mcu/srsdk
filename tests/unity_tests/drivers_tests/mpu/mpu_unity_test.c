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
 * @file mpu_unity_test.c
 *
 * @brief This file contains unit tests for the MPU driver
 *
 * @details Test basic functionality and API for the MPU
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "mpu_test.h"
#include "unity.h"

//************************** Function definitions ******************************

/**
 * Wrapper calls for unity
 */

/**
 * @brief	Test MPU init function
 *
 * @return	pass/fail status
 */
static void mpu_unity_test_init(void)
{
    uint32_t rc = mpu_test_init();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MPU_TEST_RC_OK, "mpu_test_init - failed");
}

/**
 * @brief	Test MPU enable function
 *
 * @return	pass/fail status
 */
static void mpu_unity_test_enable(void)
{
    uint32_t rc = mpu_test_enable();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MPU_TEST_RC_OK, "mpu_test_enable - failed");
}

/**
 * @brief	Test MPU disable function
 *
 * @return	pass/fail status
 */
static void mpu_unity_test_disable(void)
{
    uint32_t rc = mpu_test_disable();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MPU_TEST_RC_OK, "mpu_test_disable - failed");
}

/**
 * @brief	Test MPU disable and clean function
 *
 * @return	pass/fail status
 */
static void mpu_unity_test_disable_and_clean(void)
{
    uint32_t rc = mpu_test_disable_and_clean();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MPU_TEST_RC_OK, "mpu_test_disable_and_clean - failed");
}

/**
 * @brief	Test MPU enable region function
 *
 * @return	pass/fail status
 */
static void mpu_unity_test_enable_region(void)
{
    uint32_t rc = mpu_test_enable_region();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MPU_TEST_RC_OK, "mpu_test_enable_region - failed");
}

/**
 * @brief	Test MPU disable region function
 *
 * @return	pass/fail status
 */
static void mpu_unity_test_disable_region(void)
{
    uint32_t rc = mpu_test_disable_region();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MPU_TEST_RC_OK, "mpu_test_disable_region - failed");
}

/**
 * @brief	Test MPU dump function
 *
 * @return	pass/fail status
 */
static void mpu_unity_test_dump(void)
{
    uint32_t rc = mpu_test_dump();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MPU_TEST_RC_OK, "mpu_test_dump - failed");
}

/**
 * @brief	Test MPU get memory attribute function
 *
 * @return	pass/fail status
 */
static void mpu_unity_test_get_mem_attr(void)
{
    uint32_t rc = mpu_test_get_mem_attr();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MPU_TEST_RC_OK, "mpu_test_get_mem_attr - failed");
}

/**
 * @brief	Run all the unit tests of the MPU driver
 *
 * @return	pass/fail status
 */
int mpu_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("mpu test: start");

    RUN_TEST(mpu_unity_test_init);                /* Test mpu init */
    RUN_TEST(mpu_unity_test_enable);              /* Test mpu enable */
    RUN_TEST(mpu_unity_test_disable);             /* Test mpu disable */
    RUN_TEST(mpu_unity_test_disable_and_clean);   /* Test mpu disable and clean */
    RUN_TEST(mpu_unity_test_enable_region);       /* Test mpu enable region */
    RUN_TEST(mpu_unity_test_disable_region);      /* Test mpu disable region */
    RUN_TEST(mpu_unity_test_dump);                /* Test mpu dump */
    RUN_TEST(mpu_unity_test_get_mem_attr);        /* Test mpu get memory attribute */

    TEST_MESSAGE("mpu test: end");
    return UNITY_END();
}
