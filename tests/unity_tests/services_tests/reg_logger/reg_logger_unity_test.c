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
   * @file reg_logger_test.c
   * 
   * @brief Unit test for reg_logger.c 
   *	write/read multiple entries and validate their content
   *
   * @author Ethan
   * @bug No know bugs.
   * 
 */

#include "reg_logger.h"
#include "reg_logger_test.h"
#include "stdio.h"
#include "unity.h"

/**
 * Wrapper calls for unity
 */
void reg_logger_test_add_validate_multiple_unity()
{
    uint32_t rc = reg_logger_test_add_validate_multiple();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, REG_LOGGER_TEST_RC_OK, "reg_logger_test_add_validate_multiple Error");
}

void reg_logger_test_remove_none_unity()
{
    uint32_t rc = reg_logger_test_remove_none();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, REG_LOGGER_TEST_RC_OK, "reg_logger_test_remove_none Error");
}

void reg_logger_test_add_to_full_unity()
{
    uint32_t rc = reg_logger_test_add_to_full();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, REG_LOGGER_TEST_RC_OK, "reg_logger_test_add_to_full Error");
}

/**
 * @brief  Run all tests of reg logger
 */
int reg_logger_unity_test_main(void)
{
    UNITY_BEGIN();
    RUN_TEST(reg_logger_test_add_validate_multiple_unity);
    RUN_TEST(reg_logger_test_remove_none_unity);
    RUN_TEST(reg_logger_test_add_to_full_unity);
    return(UNITY_END());
}
