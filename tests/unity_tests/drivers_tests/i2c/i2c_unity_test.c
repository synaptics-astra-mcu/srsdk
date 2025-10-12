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
 * \file i2c_unity_test.c
 *
 * \brief This file contains unit tests for the I²C driver
 *
 * \details Test basic functionality: configuration, blocking send/receive
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "unity.h"
#include "clk.h"
#include "i2c_test.h"
#include "pinmux.h"

#include "syna_system_init.h"
#include "board.h"

//************************** Constant definitions ******************************

#define I2C_TEST_I2CM0										1
#define I2C_TEST_I2CM1										0
#define I2C_TEST_I2CS										0

//************************** Function definitions ******************************

/**
 * Wrapper calls for unity
 */

/**
 * \brief   Unity test for I2C initialization and de-initialization.
 *
 * This test verifies that the I2C instance can be correctly initialized and uninitialized
 * without errors.
 */
static void i2c_unity_test_init_uninit(void)
{
    uint32_t rc = i2c_test_init_uninit();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, I2C_TEST_RC_OK, "i2c_test_init_uninit - failed");
}

/**
 * \brief   Unity test for enabling and disabling the I2C peripheral.
 *
 * This test checks whether the I2C peripheral can be successfully enabled and disabled.
 */
static void i2c_unity_test_enable_disable(void)
{
    uint32_t rc = i2c_test_enable_disable();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, I2C_TEST_RC_OK, "i2c_test_enable_disable - failed");
}

/**
 * \brief   Unity test for setting and getting I2C controller configuration.
 *
 * This test validates that controller configuration parameters set/get.
 */
static void i2c_unity_test_set_get_controller_config(void)
{
    uint32_t rc = i2c_test_set_get_controller_config();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, I2C_TEST_RC_OK,\
        "i2c_test_set_get_controller_config - failed");
}

/**
 * \brief   Unity test for setting and getting the I2C target address.
 *
 * This test confirms that the target/slave address is correctly set and retrieved.
 */
static void i2c_unity_test_set_get_target_address(void)
{
    uint32_t rc = i2c_test_set_get_target_address();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, I2C_TEST_RC_OK,\
        "i2c_test_set_get_target_address - failed");
}


/**
 * \brief   Unity test for single-byte I2C transfer in blocking mode.
 *
 * This test performs a single-byte write/read using blocking API and verifies data correctness.
 */
static void i2c_unity_test_single_byte_read_write_blocking(void)
{
    uint32_t rc = i2c_test_single_byte_read_write_blocking();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, I2C_TEST_RC_OK,\
        "i2c_test_single_byte_read_write_blocking - failed");
}

/**
 * \brief   Unity test for single-byte I2C transfer in non-blocking mode.
 *
 * This test performs a single-byte write/read using non-blocking API and checks result validity.
 */
static void i2c_unity_test_single_byte_read_write_non_blocking(void)
{
    uint32_t rc = i2c_test_single_byte_read_write_non_blocking();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, I2C_TEST_RC_OK,\
        "i2c_test_single_byte_read_write_non_blocking - failed");
}

/**
 * \brief   Unity test for multi-byte I2C transfer in blocking mode.
 *
 * This test performs a multi-byte transfer using blocking APIs and validates data integrity.
 */
static void i2c_unity_test_multi_byte_blocking(void)
{
    uint32_t rc = i2c_test_multi_byte_blocking();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, I2C_TEST_RC_OK, "i2c_test_multi_byte_blocking - failed");
}

/**
 * \brief   Unity test for multi-byte I2C transfer in non-blocking mode.
 *
 * This test performs a multi-byte transfer using non-blocking APIs and
 * ensures successful data transfer.
 */
static void i2c_unity_test_multi_byte_non_blocking(void)
{
    uint32_t rc = i2c_test_multi_byte_non_blocking();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, I2C_TEST_RC_OK,
        "i2c_test_multi_byte_non_blocking - failed");
}


/**
 * \brief   Unity test for scanning devices on the I2C bus.
 *
 * This test scans the I2C bus to detect connected devices and ensures
 * bus scanning works as expected.
 */
static void i2c_unity_test_scan_bus(void)
{
    uint32_t rc = i2c_test_scan_bus();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, I2C_TEST_RC_OK, "i2c_test_scan_bus - failed");
}

/**
 * \brief   Unity test for invalid parameter handling in the I2C driver.
 *
 * This test verifies that the driver properly handles invalid arguments and
 * returns appropriate errors.
 */
static void i2c_unity_test_invalid_parameter(void)
{
    uint32_t rc = i2c_test_invalid_parameter();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, I2C_TEST_RC_OK, "i2c_test_invalid_parameter - failed");
}

/**
 * \brief   Run I2C unity tests at a specific transfer speed
 * \param   inst_id      I2C instance ID
 * \param   speed        I2C speed (I2C_SPEED_STANDARD / I2C_SPEED_FAST)
 */
static void i2c_run_tests_at_speed(i2c_instance_en inst_id, i2c_speed_en speed)
{
    i2c_set_inst_transfer_speed(inst_id, speed);

    RUN_TEST(i2c_unity_test_init_uninit);
    i2c_init_setup();
    RUN_TEST(i2c_unity_test_enable_disable);
    RUN_TEST(i2c_unity_test_set_get_controller_config);
    RUN_TEST(i2c_unity_test_set_get_target_address);
    RUN_TEST(i2c_unity_test_single_byte_read_write_blocking);
    RUN_TEST(i2c_unity_test_single_byte_read_write_non_blocking);
    RUN_TEST(i2c_unity_test_multi_byte_blocking);
    RUN_TEST(i2c_unity_test_multi_byte_non_blocking);
    RUN_TEST(i2c_unity_test_scan_bus);
    i2c_deinit_setup();
}

/**
 * \brief	Run the unit tests of the I²C driver for a single instance at all supported speeds
 * \param	inst_id - I2C instance ID
 */
static void i2c_unity_test_instance(i2c_instance_en inst_id)
{
    TEST_MESSAGE("I2C test: speed 100 kHz (Standard Mode).");
    i2c_run_tests_at_speed(inst_id, I2C_SPEED_STANDARD);

    TEST_MESSAGE("I2C test: speed 400 kHz (Fast Mode).");
    i2c_run_tests_at_speed(inst_id, I2C_SPEED_FAST);
}

/**
 * \brief	Run all the unit tests of the I²C driver for all instances
 *
 * \return	pass/fail status
 */


int i2c_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("I2C test: start");

    board_pinmux_init();
    clk_init_tree(CLK_PLL_CFG_HIGH);						///< init the clock dsriver

    // initialize pins
    i2c_test_config_mux();

    /// Test each instance
#if I2C_TEST_I2CM0
    TEST_MESSAGE("=== I2CM0 Tests ===");
    i2c_unity_test_instance(I2CM0);
#endif

#if I2C_TEST_I2CM1
    TEST_MESSAGE("=== I2CM1 Tests ===");
    i2c_unity_test_instance(I2CM1);
#endif

#if I2C_TEST_I2CS
    TEST_MESSAGE("=== I2CS test ===");
    /* Testcases to be implemented for I²C Slave interface */
    // i2c_unity_test_instance(I2CS);
#endif

    RUN_TEST(i2c_unity_test_invalid_parameter);

    TEST_MESSAGE("I2C test: end");

    return UNITY_END();
}
