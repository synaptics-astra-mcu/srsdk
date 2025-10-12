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

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "logger_unity_test.h"
#include "unity.h"
#include "logger.h"
#include "uart.h"
#include "uart_test.h"
#include "assert.h"
#include "clk.h"
#include "syna_system_init.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"

void logger_unity_test_init()
{
    uint32_t rc = logger_test_init();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_OK, "logger_test_init - fail");
}

void logger_unity_test_neg_init()
{
    uint32_t rc = logger_test_neg_init();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_FAIL, "logger_test_neg_init - fail");
}

void logger_unity_test_log_release()
{
    uint32_t rc = logger_test_log_release();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_OK, "logger_test_log_release - fail");
}

void logger_unity_test_set_get_module()
{
    uint32_t rc = logger_test_set_get_modules();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_OK, "logger_test_set_get_modules - fail");
}

void logger_unity_test_neg_set_levels()
{
    uint32_t rc = logger_test_neg_set_levels();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_FAIL, "logger_test_neg_set_levels - fail");
}

void logger_unity_test_set_get_levels()
{
    uint32_t rc = logger_test_set_get_levels();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_OK, "logger_test_set_get_levels - fail");
}
void logger_unity_test_all_levels_print()
{
    uint32_t rc = logger_test_all_levels_print();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_OK, "logger_test_all_levels_print - fail");
}

void logger_unity_test_new_line()
{
    uint32_t rc = logger_test_new_line();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_OK, "logger_test_new_line - fail");
}

void logger_unity_test_module_filtering()
{
    uint32_t rc = logger_test_modules_filtering();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_OK, "logger_test_modules_filtering - fail");
}

void logger_unity_test_level_filtering()
{
    uint32_t rc = logger_test_level_filtering();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_OK, "logger_test_level_filtering - fail");
}

void logger_unity_test_max_prints()
{
    uint32_t rc = logger_test_max_prints();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_OK, "logger_test_max_prints - fail");
}

void logger_unity_test_huge_msg()
{
    uint32_t rc = logger_test_huge_msg();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_OK, "logger_test_huge_msg - fail");
}

void logger_unity_test_test_uart()
{
    uint32_t rc = logger_test_uart();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, LOGGER_TEST_RC_OK, "logger_test_uart - fail");
}

int logger_unity_test_main()
{
    logger_test_set_buffer_pointer();
    // sys_clk_init();
    // sys_uart_init();
    UNITY_BEGIN();
    RUN_TEST(logger_unity_test_init);
    RUN_TEST(logger_unity_test_neg_init);
    RUN_TEST(logger_unity_test_log_release);
    RUN_TEST(logger_unity_test_set_get_module);
    RUN_TEST(logger_unity_test_neg_set_levels);
    RUN_TEST(logger_unity_test_set_get_levels);
    RUN_TEST(logger_unity_test_all_levels_print);
    RUN_TEST(logger_unity_test_new_line);
    RUN_TEST(logger_unity_test_module_filtering);
    RUN_TEST(logger_unity_test_level_filtering);
    RUN_TEST(logger_unity_test_max_prints);
    RUN_TEST(logger_unity_test_huge_msg);
    RUN_TEST(logger_unity_test_test_uart);

    // clean all fw modules before continuing to the next tests
    logger_release();											/*release logger*/ 

    return(UNITY_END());
}
