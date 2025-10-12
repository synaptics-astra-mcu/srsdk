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
 * \file clk_unity_test.c
 *
 * \brief This file contains unit tests for the clock driver
 *
 * \details Test basic functionality: configuration, enable, disable, set rate
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "clk_test.h"
#include "unity.h"

//************************** Function definitions ******************************

/**
 * Wrapper calls for unity
 */

/**
 * \brief	Run init clock tree and check output
 *
 * \return	N.A
 */
static void clk_unity_test_init_tree()
{
    uint32_t rc = clk_test_init_tree();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CLK_TEST_RC_OK, "clk_test_init_tree - failed");
}

/**
 * \brief	Run clock enable disable is_enabled test
 *
 * \return	N.A
 */
static void clk_unity_test_clk_enable_disable()
{
    uint32_t rc = clk_test_clk_enable_disable();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CLK_TEST_RC_OK, "clk_test_enable_disable - failed");
}

/**
 * \brief	Run clock set get mux test
 *
 * \return	N.A
 */
static void clk_unity_test_clk_set_get_mux()
{
    uint32_t rc = clk_test_clk_set_get_mux();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CLK_TEST_RC_OK, "clk_test_set_get_mux - failed");
}

/**
 * \brief	Run clock set get pll config test
 *
 * \return	N.A
 */
static void clk_unity_test_clk_set_get_pll_config()
{
    uint32_t rc = clk_test_clk_set_get_pll_config();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CLK_TEST_RC_OK,
        "clk_test_clk_set_get_pll_config - failed");
}

/**
 * \brief	Run clock set get rate test
 *
 * \return	N.A
 */
static void clk_unity_test_clk_set_get_rate()
{
    uint32_t rc = clk_test_clk_set_get_rate();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CLK_TEST_RC_OK, "clk_test_clk_set_get_rate - failed");
}

/**
 * \brief	Run clock get parent rate test
 *
 * \return	N.A
 */
static void clk_unity_test_clk_get_parent_rate()
{
    uint32_t rc = clk_test_clk_get_rate();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, CLK_TEST_RC_OK, "clk_test_clk_get_parent_rate - failed");
}

/**
 * \brief	Run all the unit tests of the CLK driver
 *
 * \return	pass/fail status
 */
int clk_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("clock test: start");

    RUN_TEST(clk_unity_test_init_tree);               /* Init clk tree */
    RUN_TEST(clk_unity_test_clk_enable_disable);      /* Enable/Disable & is_enabled test */
    RUN_TEST(clk_unity_test_clk_set_get_mux);         /* Set/Get clock mux */
    RUN_TEST(clk_unity_test_clk_set_get_pll_config);  /* Set/Get PLL config */
    RUN_TEST(clk_unity_test_clk_set_get_rate);        /* Set/Get clock rate */
    RUN_TEST(clk_unity_test_clk_get_parent_rate);     /* Get parent clock rate */

    TEST_MESSAGE("clock test: end");

    return UNITY_END();
}

