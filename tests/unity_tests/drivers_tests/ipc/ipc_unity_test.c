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
 * @file ipc_unity_test.c
 *
 * @brief This file contains unit tests for the IPC driver
 *
 * @details Test basic functionality: configuration, blocking send/receive
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "unity.h"
#include "ipc_test.h"

//************************** Function definitions ******************************

/**
 * Wrapper calls for unity
 */
static void ipc_unity_test_init()
{
    uint32_t rc =  ipc_test_init();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, IPC_TEST_RC_OK, "ipc_test_init - failed");
}

static void ipc_unity_test_all_triggers()
{
    uint32_t rc =  ipc_test_test_all_triggers();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, IPC_TEST_RC_OK, "ipc_test_test_all_triggers - failed");
}

static void ipc_unity_mb_pointers_validity()
{
    uint32_t rc =  ipc_test_check_mb_pointer_validity();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, IPC_TEST_RC_OK, "ipc_test_check_mb_pointer_validity - failed");
}

/**
 * @brief	Run all the unit tests of the I2C driver for all instances
 *
 * @return	pass/fail status
 */

int ipc_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("ipc test: start");

//	clk_init_tree(CLK_PLL_CFG_HIGH);						///< init the clock driver

    RUN_TEST(ipc_unity_test_init);
///< test for the hardware interruptss
    RUN_TEST(ipc_unity_mb_pointers_validity);
    RUN_TEST(ipc_unity_test_all_triggers);

    TEST_MESSAGE("ipc test: end");
    return UNITY_END();
}
