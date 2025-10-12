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
 * @file dmem_wrapper_unity_test.c
 *
 * @brief This file contains unit tests for the DMEM
 *
 * @details Test basic functionality: allocation, deallocation, get free memory and other information about the heap
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

#include "dmem_test.h"
#include "unity.h"

//************************** Function definitions ******************************

/**
 * Wrapper calls for unity
 */

/**
 * @brief	Test malloc function
 *
 * @return	pass/fail status
 */
static void dmem_unity_test_malloc(void)
{
    uint32_t rc = dmem_test_malloc();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMEM_TEST_RC_OK, "dmem_unity_test_malloc - failed");
}

/**
 * @brief	Test malloc function
 *
 * @return	pass/fail status
 */
static void dmem_unity_test_aligned_alloc(void)
{
    uint32_t rc = dmem_test_aligned_alloc();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMEM_TEST_RC_OK, "dmem_unity_test_aligned_alloc - failed");
}

/**
 * @brief	Test free function
 *
 * @return	pass/fail status
 */
static void dmem_unity_test_free(void)
{
    uint32_t rc = dmem_test_free();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMEM_TEST_RC_OK, "dmem_unity_test_free - failed");
}

/**
 * @brief	Test calloc function
 *
 * @return	pass/fail status
 */
static void dmem_unity_test_calloc(void)
{
    uint32_t rc = dmem_test_calloc();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMEM_TEST_RC_OK, "dmem_unity_test_calloc - failed");
}

/**
 * @brief	Test get free heap size function
 *
 * @return	pass/fail status
 */
static void dmem_unity_get_free_heap_size(void)
{
    uint32_t rc = dmem_test_get_free_heap_size();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMEM_TEST_RC_OK, "dmem_unity_get_free_heap_size - failed");
}

/**
 * @brief	Test get free heap size function
 *
 * @return	pass/fail status
 */
static void dmem_unity_get_minimum_free_heap_size(void)
{
    uint32_t rc = dmem_test_get_minimum_free_heap_size();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMEM_TEST_RC_OK, "dmem_get_minimum_free_heap_size - failed");
}

/**
 * @brief	Test get heap stats function
 *
 * @return	pass/fail status
 */
static void dmem_unity_get_heap_stats(void)
{
    uint32_t rc = dmem_test_get_heap_stats();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMEM_TEST_RC_OK, "dmem_get_heap_stats - failed");
}

/**
 * @brief	Test dumping heap blocks
 *
 * @return	pass/fail status
 */
static void dmem_unity_dump_heap_blocks(void)
{
    uint32_t rc = dmem_test_dump_heap_blocks();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMEM_TEST_RC_OK, "dmem_test_dump_heap_blocks - failed");
}

/**
 * @brief	Test getting allocated size
 *
 * @return	pass/fail status
 */
static void dmem_unity_get_allocated_size(void)
{
    uint32_t rc = dmem_test_get_allocated_size();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMEM_TEST_RC_OK, "dmem_test_get_allocated_size - failed");
}

/**
 * @brief	Test getting allocated size
 *
 * @return	pass/fail status
 */
static void dmem_unity_get_functions(void)
{
    uint32_t rc = dmem_test_get_functions();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMEM_TEST_RC_OK, "dmem_test_get_functions - failed");
}

/**
 * @brief	Run all the unit tests of the DMEM
 *
 * @return	pass/fail status
 */
int dmem_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("DMEM test: start");

    /// Run the unit tests of the DMEM
    RUN_TEST(dmem_unity_test_malloc);								///< test dynamic allocation
    RUN_TEST(dmem_unity_test_aligned_alloc);						///< test aligned dynamic allocation
    RUN_TEST(dmem_unity_test_free);									///< test releasing memory
    RUN_TEST(dmem_unity_test_calloc);								///< test calloc
    RUN_TEST(dmem_unity_get_free_heap_size);						///< test get free heap size
    RUN_TEST(dmem_unity_get_minimum_free_heap_size); 				///< test get minimum free heap size
    RUN_TEST(dmem_unity_get_heap_stats);							///< test get heap stats
    RUN_TEST(dmem_unity_dump_heap_blocks);							///< test dump heap blocks
    RUN_TEST(dmem_unity_get_allocated_size);						///< test get allocated size
    RUN_TEST(dmem_unity_get_functions);								///< test get free size, minimum free size, largest block

    TEST_MESSAGE("DMEM test: end");
    return UNITY_END();
}
