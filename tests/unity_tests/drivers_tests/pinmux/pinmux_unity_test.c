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


#include "unity.h"
#include "pinmux.h"
#include "pinmux_test.h"

//************************* Test Wrappers *************************

/**
 * \brief Tests pin function setting using pinmux_set_pin_function().
 *
 * Asserts that the function is set and retrieved correctly.
 */
static void pinmux_unity_test_set_func(void)
{
    uint32_t rc = pinmux_test_set_func();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_test_set_func - failed");
}

/**
 * \brief Tests pin electrical configuration using pinmux_set_pin_elec_param().
 *
 * Asserts that configuration parameters like pull type and hold enable are set
 * and retrieved correctly.
 */
static void pinmux_unity_test_set_config(void)
{
    uint32_t rc = pinmux_test_set_config();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK,  "pinmux_test_set_config failed");
}

/**
 * \brief Tests full pin configuration using pinmux_config_all().
 *
 * Asserts that a full configuration structure is applied successfully.
 */
static void pinmux_unity_test_set_config_all(void)
{
    uint32_t rc = pinmux_test_set_config_all();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_test_set_config_all failed");
}


/**
 * \brief Tests configuration of multiple pins using pinmux_config_all_mult().
 *
 * Asserts that all specified pin configurations are applied without failure.
 */
static void pinmux_unity_test_set_config_all_mult(void)
{
    uint32_t rc = pinmux_test_set_config_all_mult();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_test_set_config_all_mult failed");
}

/**
 * \brief Tests pin function retrieval using pinmux_get_pin_function().
 *
 * Asserts that the retrieved function matches the expected value.
 */
static void pinmux_unity_test_get_func(void)
{
    uint32_t rc = pinmux_test_get_func();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_test_get_func failed");
}

/**
 * \brief Tests pin electrical config retrieval using pinmux_get_pin_elec_param().
 *
 * Asserts that the current configuration matches the expected values.
 */
static void pinmux_unity_test_get_config(void)
{
    uint32_t rc = pinmux_test_get_config();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_unity_test_get_config failed");
}

/**
 * \brief Tests hold enable functionality for a pin.
 *
 * Asserts that the hold setting is enabled, verified, and that GPIO retains state accordingly.
 */
static void pinmux_unity_test_hold_enable(void)
{
    uint32_t rc = pinmux_test_hold_enable();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_unity_test_hold_enable failed");
}

/**
 * \brief Tests drive strength configuration for a pin.
 *
 * Asserts that each drive strength level is set and retrieved successfully.
 */
static void pinmux_unity_test_drive_strength(void)
{
    uint32_t rc = pinmux_test_drive_strength();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_unity_test_drive_strength failed");
}

/**
 * \brief Tests input enable configuration for a pin.
 *
 * Asserts that input enable is set and the GPIO pin can be read correctly.
 */
static void pinmux_unity_test_input_enable(void)
{
    uint32_t rc = pinmux_test_input_enable();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_unity_test_input_enable failed");
}


/**
 * \brief Tests pull-up resistor configuration.
 *
 * Asserts that pull-up is enabled and the GPIO pin reads high.
 */
static void pinmux_unity_test_pull_up(void)
{
    uint32_t rc = pinmux_test_pull_up();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_unity_test_pull_up failed");
}

/**
 * \brief Tests pull-down resistor configuration.
 *
 * Asserts that pull-down is enabled and the GPIO pin reads low.
 */
static void pinmux_unity_test_pull_down(void)
{
    uint32_t rc = pinmux_test_pull_down();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_unity_test_pull_down failed");
}


/**
 * \brief Tests disabling pull resistors on a pin.
 *
 * Asserts that pull is disabled and GPIO input behaves accordingly.
 */
static void pinmux_unity_test_pull_disabled(void)
{
    uint32_t rc = pinmux_test_pull_disabled();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_unity_test_pull_disabled failed");
}

/**
 * \brief Tests slew rate configuration for a pin.
 *
 * Asserts that the slew rate can be enabled and toggled with GPIO output.
 */
static void pinmux_unity_test_slew_rate(void)
{
    uint32_t rc = pinmux_test_slew_rate();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_unity_test_slew_rate failed");
}

/**
 * \brief Tests slew rate configuration for a pin.
 *
 * Asserts that the slew rate can be enabled and toggled with GPIO output.
 */
static void pinmux_unity_test_invalid_parameter(void)
{
    uint32_t rc = pinmux_test_invalid_parameter();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, PINMUX_TEST_RC_OK, "pinmux_test_invalid_parameter failed");
}

/**
 * \brief Entry point for running all Unity tests related to the Pinmux driver.
 *
 * Initializes Unity, runs all individual tests, and prints the test report.
 *
 * \return Number of failed test cases.
 */
int pinmux_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("pin-mux test: start");

    RUN_TEST(pinmux_unity_test_set_func);
    RUN_TEST(pinmux_unity_test_get_func);
    RUN_TEST(pinmux_unity_test_set_config);
    RUN_TEST(pinmux_unity_test_get_config);
    RUN_TEST(pinmux_unity_test_set_config_all);
    RUN_TEST(pinmux_unity_test_set_config_all_mult);
    RUN_TEST(pinmux_unity_test_hold_enable);
    RUN_TEST(pinmux_unity_test_drive_strength);
    RUN_TEST(pinmux_unity_test_input_enable);
    RUN_TEST(pinmux_unity_test_pull_down);
    RUN_TEST(pinmux_unity_test_pull_up);
    RUN_TEST(pinmux_unity_test_pull_disabled);
    RUN_TEST(pinmux_unity_test_slew_rate);
    RUN_TEST(pinmux_unity_test_invalid_parameter);

    TEST_MESSAGE("pin-mux test: End");

    return UNITY_END();
}
