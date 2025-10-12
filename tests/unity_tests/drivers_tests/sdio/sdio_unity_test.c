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
 * \file sdio_unity_test.c
 *
 * \brief This file contains unit tests for the sdio driver
 *
 * \details Test basic functionality: configuration, blocking read/write for
 * different clock speeds.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h> 
#include "unity.h"
#include "sdio_test.h"

#define DEFAULT_STACK_DEPTH	                            (8 * configMINIMAL_STACK_SIZE)
#define UC_MANAGER_TASK_PRIORITY                        (tskIDLE_PRIORITY + 1)
StackType_t  sdio_unity_stack[DEFAULT_STACK_DEPTH];
StaticTask_t sdio_unity_taskdef;

/* Wrapper calls for unity */

/**
 * \brief Test function to initialize the sdio host.
 *
 * \return pass/fail status.
 */
static void sdio_unity_test_host_init(void)
{
    uint32_t rc = sdio_test_init();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, SDIO_TEST_RC_OK, "SDIO Host Init Failed");
}

/**
 * \brief Test function to configure the sdio host.
 *
 * \return pass/fail status.
 */
static void sdio_unity_test_host_config(void)
{
    uint32_t rc = sdio_test_config();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, SDIO_TEST_RC_OK, "SDIO Host Config Failed");
}

/**
 * \brief Test function to Initializes a card if it is connected.
 *
 * \return pass/fail status
 */
static void sdio_unity_test_card_init(void)
{
    uint32_t rc = sdio_test_card_init();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, SDIO_TEST_RC_OK, "SDIO Card Init Failed");
}

/**
 * \brief Test function to prepare data.
 *
 * \return pass/fail status.
 */
static void sdio_unity_test_prepare_data(void)
{
    uint32_t rc = sdio_test_prepare_data();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, SDIO_TEST_RC_OK, "SDIO Prepare Data Failed ");
}

/**
 * \brief Test function to write data.
 *
 * \return pass/fail status.
 */
static void sdio_unity_test_write_data(void)
{
    uint32_t rc= sdio_test_write();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, SDIO_TEST_RC_OK, "SDIO_Write Failed");
}

/**
 * \brief Test function to read and verify the the written data.
 *
 * \return pass/fail status.
 */
static void sdio_unity_test_read_and_verify(void)
{
    uint32_t rc = sdio_test_read_and_verify();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, SDIO_TEST_RC_OK, "SDIO Read & Verify Failed");
}

/**
 * \brief Test invalid params handling in sdio.
 *
 * \return pass/fail status.
 */
static void sdio_unity_test_invalid_parameter(void)
{
    uint32_t rc = sdio_test_invalid_parameter();

    TEST_ASSERT_EQUAL_INT_MESSAGE(rc, SDIO_TEST_RC_OK, "sdio_test_invalid_parameter Failed");
}

/**
 * \brief   Run SDIO unity tests at a specific clock frequency
 * \param   freq_mhz  Frequency in MHz (e.g., 25, 50, 100)
 */
static void sdio_run_tests_at_freq(uint32_t freq_mhz)
{
    sdio_test_set_config(freq_mhz);
    RUN_TEST(sdio_unity_test_host_init);
    RUN_TEST(sdio_unity_test_host_config);
    RUN_TEST(sdio_unity_test_card_init);
    RUN_TEST(sdio_unity_test_prepare_data);
    RUN_TEST(sdio_unity_test_write_data);
    RUN_TEST(sdio_unity_test_read_and_verify);
}

/**
 * \brief	Run all the unit tests of the SDIO driver for all instances
 *
 * \return	pass/fail status
 */
void sdio_unity_test_main_task(void)
{
    UNITY_BEGIN();

    TEST_MESSAGE("Starting SDIO Unity Tests.");

    TEST_MESSAGE("Running Tests for 25Mhz");
    sdio_run_tests_at_freq(25);

    TEST_MESSAGE("Running Tests for 50Mhz");
    sdio_run_tests_at_freq(50);

    TEST_MESSAGE("Running Tests for 100Mhz");
    sdio_run_tests_at_freq(100);

    RUN_TEST(sdio_unity_test_invalid_parameter);

    TEST_MESSAGE("SDIO Unity Tests Completed.");

    UNITY_END();
    vTaskDelete(NULL);
}

int sdio_unity_test_main(void)
{
    xTaskCreateStatic((void*)sdio_unity_test_main_task,         /*Task function*/
                        "Sdio Unity Test",                      /*Task name (for debugging)*/
                        DEFAULT_STACK_DEPTH,                    /*Stack depth (in words)*/
                        NULL,                                   /*Task parameter*/
                        UC_MANAGER_TASK_PRIORITY+2,             /*Task priority*/
                        sdio_unity_stack,                       /*Stack buffer*/
                        &sdio_unity_taskdef                     /*Task control block (TCB)*/
    );

    return 0;
}
