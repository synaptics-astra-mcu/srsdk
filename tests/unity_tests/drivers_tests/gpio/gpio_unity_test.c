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
 * \file gpio_unity_test.c
 *
 * \brief This file contains unit tests for the GPIO driver
 *
 * \details Test basic functionality: configuration, read/write values, toggle
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "gpio_test.h"
#include "unity.h"
#include "clk.h"

//************************** Function definitions ******************************

/**
 * Wrapper calls for unity
 */

/**
 * \brief	Test the init deinit function
 *
 * \return	pass/fail status
 */
static void gpio_unity_test_init_deinit(void)
{
    uint32_t rc = gpio_test_init_deinit();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, GPIO_TEST_RC_OK, "gpio_test_init_deinit - failed");
}

/**
 * \brief	Test the pin config
 *
 * \return	pass/fail status
 */
static void gpio_unity_test_pin_config(void)
{
    uint32_t rc = gpio_test_pin_config();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, GPIO_TEST_RC_OK, "gpio_test_pin_config - failed");
}

/**
 * \brief	Test the pin Input/output
 *
 * \return	pass/fail status
 */
static void gpio_unity_test_pin_io(void)
{
    uint32_t rc = gpio_test_pin_io();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, GPIO_TEST_RC_OK, "gpio_test_pin_io - failed");
}

/**
 * \brief	Test the port Input/output
 *
 * \return	pass/fail status
 */
static void gpio_unity_test_port_io(void)
{
    uint32_t rc = gpio_test_port_io();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, GPIO_TEST_RC_OK, "gpio_test_port_io - failed");
}

/**
 * \brief	Test the pin level interrupt
 *
 * \return	pass/fail status
 */
static void gpio_unity_test_pin_interrupt(void)
{
    uint32_t rc = gpio_test_pin_interrupt();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, GPIO_TEST_RC_OK, "gpio_test_pin_interrupt - failed");
}

/**
 * \brief	Test the port level interrupt
 *
 * \return	pass/fail status
 */
static void gpio_unity_test_port_interrupt(void)
{
    uint32_t rc = gpio_test_port_interrupt();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, GPIO_TEST_RC_OK, "gpio_test_port_interrupt - failed");
}

/**
 * \brief	Test the port level interrupt
 *
 * \return	pass/fail status
 */
static void gpio_unity_test_toggle(void)
{
    uint32_t rc = gpio_test_toggle();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, GPIO_TEST_RC_OK, "gpio_test_toggle - failed");
}

/**
 * \brief	Test the port level interrupt
 *
 * \return	pass/fail status
 */
static void gpio_unity_test_five_pin_toggle(void)
{
    uint32_t rc = gpio_test_five_pin_toggle();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, GPIO_TEST_RC_OK, "gpio_test_five_pin_toggle - failed");
}

/**
 * \brief	Test the port level interrupt
 *
 * \return	pass/fail status
 */
static void gpio_unity_test_dap_pattern(void)
{
    uint32_t rc = gpio_test_dap_pattern();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, GPIO_TEST_RC_OK, "gpio_test_dap_pattern - failed");
}

/**
 * \brief	Test the port level interrupt
 *
 * \return	pass/fail status
 */
static void gpio_unity_test_invalid_parameter(void)
{
    uint32_t rc = gpio_test_invalid_parameter();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, GPIO_TEST_RC_OK, "gpio_test_invalid_parameter - failed");
}
/**
 * \brief Runs a suite of GPIO Unity tests on a specific port.
 *
 * This function sets the test port using the provided `port_id`,
 * initializes the GPIO driver, runs all standard GPIO test cases,
 * and performs cleanup after testing.
 *
 * \param port_id GPIO port to run the tests on (e.g., GPIO_PORT0, GPIO_PORT1).
 */
static void gpio_unity_test_port(gpio_instance_en port_id)
{
    gpio_set_test_port(port_id);
    RUN_TEST(gpio_unity_test_init_deinit);
    gpio_init_setup();
    RUN_TEST(gpio_unity_test_pin_config);
    RUN_TEST(gpio_unity_test_pin_io);
    RUN_TEST(gpio_unity_test_port_io);
    RUN_TEST(gpio_unity_test_pin_interrupt);
    RUN_TEST(gpio_unity_test_port_interrupt);
    RUN_TEST(gpio_unity_test_toggle);
    gpio_deinit_setup();
}

/**
 * \brief Executes extended GPIO Unity tests on GPIO_PORT0.
 *
 * Runs specific test cases that validate advanced GPIO features
 * like multi-pin toggling and DAP pattern testing.
 * Performs GPIO initialization and cleanup as part of the test flow.
 */
static void gpio_unity_extended_test()
{
    gpio_set_test_port(GPIO_PORT0);
    gpio_init_setup();
    RUN_TEST(gpio_unity_test_five_pin_toggle);
    RUN_TEST(gpio_unity_test_dap_pattern);
    gpio_deinit_setup();

    RUN_TEST(gpio_unity_test_invalid_parameter);
}
/**
 * \brief	Run all the unit tests of the GPIO driver
 *
 * \return	pass/fail status
 */
int gpio_unity_test_main(void)
{
    UNITY_BEGIN();

    gpio_test_setup(); /* pinmux config for gpio pins under test */

    TEST_MESSAGE("gpio test: start");

    TEST_MESSAGE("GPIO Port 0 Tests");
    gpio_unity_test_port(GPIO_PORT0);

    TEST_MESSAGE("GPIO Port 1 Tests");
    gpio_unity_test_port(GPIO_PORT1);

    TEST_MESSAGE("GPIO extended Tests");
    gpio_unity_extended_test();

    TEST_MESSAGE("gpio test: end");

    return UNITY_END();
}
