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
 * \file uart_unity_test.c
 *
 * \brief This file contains unit tests for the UART driver
 *
 * \details Test basic functionality: configuration, blocking send/receive
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "uart_test.h"
#include "unity.h"
#include "clk.h"
#include "irq.h"
#include "logger.h"
#include "syna_system_init.h"


//************************** Function definitions ******************************

/* Wrapper calls for unity */

/**
 * \brief  Test UART initialization and deinitialization
 * \return pass/fail status
 */
static void uart_unity_test_init_uninit()
{
    uint32_t rc;

    rc = uart_test_init_uninit();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, UART_OK, "uart_test_init_uninit - failed");
}

/**
 * \brief	Test blocking transmission using the selected instance
 * \return	pass/fail status
 */
static void uart_unity_test_tx_blocking(void)
{
    uint32_t rc;

    rc = uart_test_tx_blocking();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, UART_OK, "uart_test_tx_blocking - failed");
}

/**
 * \brief	Test blocking reception using the selected instance
 * \return	pass/fail status
 */
static void uart_unity_test_rx_blocking(void)
{
    uint32_t rc;

    rc = uart_test_rx_blocking();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, UART_OK, "uart_test_rx_blocking - failed");
}

/**
 * \brief	Test blocking transmission using the selected instance
 * \return	pass/fail status
 */
static void uart_unity_test_tx_nonblocking(void)
{
    uint32_t rc;

    rc = uart_test_tx_nonblocking();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, UART_OK, "uart_test_tx_nonblocking - failed");
}

/**
 * \brief	Test blocking reception using the selected instance
 * \return	pass/fail status
 */
static void uart_unity_test_rx_nonblocking(void)
{
    uint32_t rc;

    rc = uart_test_rx_nonblocking();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, UART_OK, "uart_test_rx_nonblocking - failed");
}

/**
 * \brief   Run all UART test cases in one call
 * \return  pass/fail status
 */
static void uart_unity_test_all_cases(void)
{
    uint32_t rc;

    rc = uart_test_run_all_cases();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, UART_OK, "uart_test_run_all_cases - failed");
}

/**
 * \brief   Run invalid params UART test case
 * \return  pass/fail status
 */
static void uart_unity_test_invalid_parameter(void)
{
    uint32_t rc;

    rc = uart_test_invalid_parameter();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, UART_OK, "uart_test_invalid_parameter - failed");
}

/**
 * \brief   Run UART unity tests at a specific baud rate
 * \param   inst_id     UART instance ID
 * \param   baud_rate   Baud rate to configure before running tests
 */
static void uart_run_tests_at_baud(uart_instance_en inst_id, uint32_t baud_rate)
{
    vTaskDelay(100);	/* Wait for some time before running the testcases */

    uart_set_inst_baud_rate(inst_id, baud_rate);
    RUN_TEST(uart_unity_test_init_uninit);
    RUN_TEST(uart_unity_test_all_cases);
    RUN_TEST(uart_unity_test_tx_blocking);
    RUN_TEST(uart_unity_test_tx_nonblocking);
    RUN_TEST(uart_unity_test_rx_blocking);
    RUN_TEST(uart_unity_test_rx_nonblocking);
}

/**
 * \brief	Run the unit tests of the UART driver for a single instance
 * \param	inst_id - UART instance ID
 * \return	none
 */
static void uart_unity_test_instance(uart_instance_en inst_id)
{
    uart_run_tests_at_baud(inst_id, 230400);
    uart_run_tests_at_baud(inst_id, 3000000);
    uart_run_tests_at_baud(inst_id, 3150000);
    uart_run_tests_at_baud(inst_id, 115200);
}

/**
 * \brief	Run all the unit tests of the UART driver for all instances
 *
 * \return	pass/fail status
 */
int uart_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("uart test: start");

    clk_init_tree(CLK_PLL_CFG_HIGH);

    /* initialize clocks and pins */
    uart_test_config_mux();

    /// Test each instance
#if CONFIG_MODULE_UART_1_ENABLED /* UART1 Test with dap cannot be done as of now */
    // TEST_MESSAGE("=== uart1 test ===");
    // uart_unity_test_instance(UART1);
#endif

#if CONFIG_MODULE_UART_0_ENABLED
    TEST_MESSAGE("=== uart0 test ===");
    uart_unity_test_instance(UART0);
#endif

#if CONFIG_MODULE_UART_LP_ENABLED /* we cannot validate LP uart */
    // TEST_MESSAGE("=== lp_uart test ===");
    // uart_unity_test_instance(UARTLP);
#endif
    RUN_TEST(uart_unity_test_invalid_parameter);

    TEST_MESSAGE("uart test: end");

    return UNITY_END();
}
