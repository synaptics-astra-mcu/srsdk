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
 * @file cache_unity_test.c
 *
 * @brief This file contains unit tests for the Cache driver
 *
 * @details Test basic functionality and API for the Cache
 */

//****************************** Include files *********************************

#include <stdint.h>
#include "cache_test.h"
#include "unity.h"

//************************** Function definitions ******************************

/**
 * Wrapper calls for unity
 */

/**
 * @brief	Test cache enable function
 *
 * @return	pass/fail status
 */
static void cache_unity_test_enable_disable_icache(void)
{
    uint32_t rc = cache_test_enable_disable_icache();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CACHE_TEST_RC_OK, "cache_test_enable_disable_icache - failed");
}

/**
 * @brief	Test cache disable function
 *
 * @return	pass/fail status
 */
static void cache_unity_test_enable_disable_dcache(void)
{
    uint32_t rc = cache_test_enable_disable_dcache();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CACHE_TEST_RC_OK, "cache_test_enable_disable_dcache - failed");
}

/**
 * @brief	Test cache invalidate
 *
 * @return	pass/fail status
 */
static void cache_unity_test_invalidate_addr(void)
{
    uint32_t rc = cache_test_invalidate_addr();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CACHE_TEST_RC_OK, "cache_test_invalidate_addr - failed");
}

/**
 * @brief	Test cache invalidate all
 *
 * @return	pass/fail status
 */
static void cache_unity_test_invalidate_all(void)
{
    uint32_t rc = cache_test_invalidate_all();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CACHE_TEST_RC_OK, "cache_test_invalidate_all - failed");
}

/**
 * @brief	Test cache clean
 *
 * @return	pass/fail status
 */
static void cache_unity_test_clean_addr(void)
{
    uint32_t rc = cache_test_clean_addr();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CACHE_TEST_RC_OK, "cache_test_clean_addr - failed");
}

/**
 * @brief	Test cache clean all
 *
 * @return	pass/fail status
 */
static void cache_unity_test_clean_all(void)
{
    uint32_t rc = cache_test_clean_all();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CACHE_TEST_RC_OK, "cache_test_clean_all - failed");
}

/**
 * @brief	Test cache clean and invalidate
 *
 * @return	pass/fail status
 */
static void cache_unity_test_clean_and_invalidate_addr(void)
{
    uint32_t rc = cache_test_clean_and_invalidate_addr();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CACHE_TEST_RC_OK, "cache_test_clean_and_invalidate_addr - failed");
}

/**
 * @brief	Test cache clean and invalidate all
 *
 * @return	pass/fail status
 */
static void cache_unity_test_clean_and_invalidate_all(void)
{
    uint32_t rc = cache_test_clean_and_invalidate_all();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CACHE_TEST_RC_OK, "cache_test_clean_and_invalidate_all - failed");
}

/**
 * @brief	Run all the unit tests of the Cache driver
 *
 * @return	pass/fail status
 */
int cache_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("cache test: start");

    RUN_TEST(cache_unity_test_enable_disable_icache);		///< Test instruction cache enable/disable
    RUN_TEST(cache_unity_test_enable_disable_dcache);		///< Test data cache enable/disable
    RUN_TEST(cache_unity_test_invalidate_addr);				///< Test cache invalidate address
    RUN_TEST(cache_unity_test_invalidate_all);				///< Test cache invalidate all
    RUN_TEST(cache_unity_test_clean_addr);					///< Test data cache clean address
    RUN_TEST(cache_unity_test_clean_all);					///< Test data cache clean all
    RUN_TEST(cache_unity_test_clean_and_invalidate_addr);	///< Test data cache clean and invalidate address
    RUN_TEST(cache_unity_test_clean_and_invalidate_all);	///< Test data cache clean and invalidate all

    TEST_MESSAGE("cache test: end");
    return UNITY_END();
}
