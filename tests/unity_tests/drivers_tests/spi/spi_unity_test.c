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
 * \file spi_unity_test.c
 *
 * \brief This file contains unit tests for the SPI driver
 *
 * \details Test basic functionality: configuration, blocking/non-blocking transfer
 */


//****************************** Include files *********************************

#include <stdio.h>
#include <stdint.h>
#include "unity.h"
#include "clk.h"
#include "spi_test.h"
#include "pinmux.h"
#include "syna_system_init.h"
#include "board.h"
#include "syna_device.h"
#include "FreeRTOS.h"
#include "task.h"

//************************** Macro definitions *********************************

#define SPI_TEST_SPI_C                                  1
#define SPI_TEST_SPI_P                                  1
#define DEFAULT_STACK_DEPTH	                            (8 * configMINIMAL_STACK_SIZE)
#define UC_MANAGER_TASK_PRIORITY                        (tskIDLE_PRIORITY + 1)

//************************ Local Variable Definitions **************************

StackType_t  spi_sample_app_stack[DEFAULT_STACK_DEPTH];
StaticTask_t spi_sample_app_taskdef;

//************************** Unity Test Functions ******************************

/**
 * \brief Unity test for SPI initialization and de-initialization.
 * \return	none
 */
static void spi_unity_test_init_uninit(void)
{
    uint32_t rc = spi_test_init_uninit();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, SPI_TEST_RC_OK, "spi_test_init_uninit - failed");
}

/**
 * \brief Unity test for enabling/disabling the SPI peripheral.
 * \return	none
 */
static void spi_unity_test_enable_disable(void)
{
    uint32_t rc = spi_test_enable_disable();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, SPI_TEST_RC_OK, "spi_test_enable_disable - failed");
}

/**
 * \brief Unity test for SPI controller configuration set/get.
 * \return	none
 */
static void spi_unity_test_set_get_config(void)
{
    uint32_t rc = spi_test_set_get_config();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, SPI_TEST_RC_OK, "spi_test_set_get_config - failed");
}

/**
 * \brief Unity test for send/receive in the SPI driver.
 * \return	none
 */
static void spi_unity_test_send_receive(void)
{
    uint32_t rc = spi_test_send_receive();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, SPI_TEST_RC_OK, "spi_test_send_receive - failed");
}

/**
 * \brief Unity test for invalid parameter handling in the SPI driver.
 * \return	none
 */
static void spi_unity_test_invalid_parameter(void)
{
    uint32_t rc = spi_test_invalid_parameter();

    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, SPI_TEST_RC_OK, "spi_test_invalid_parameter - failed");
}

//************************** Test Execution Helper *****************************

/**
 * \brief Run all SPI tests for a specific controller and peripheral transfer mode and length.
 *
 * This function runs SPI transfer tests between a controller and a peripheral
 * using the specified SPI transfer modes and a given data length.
 *
 * \param controller_transfer_type Transfer mode for the controller.
 *        Must be one of the values from \ref spi_xfer_mode_en:
 *        - SPI_TRANSMIT_AND_RECEIVE
 *        - SPI_TRANSMIT_ONLY
 *        - SPI_RECEIVE_ONLY
 *        - SPI_EEPROM_READ
 *
 * \param peripheral_transfer_type Transfer mode for the peripheral.
 *        Must be one of the values from \ref spi_xfer_mode_en:
 *        - SPI_TRANSMIT_AND_RECEIVE
 *        - SPI_TRANSMIT_ONLY
 *        - SPI_RECEIVE_ONLY
 *        - SPI_EEPROM_READ
 *
 * \param transfer_length Length of the SPI data transfer in bytes.
 * \return	none
 */
static void spi_unity_test_transfer_length(spi_xfer_mode_en controller_transfer_type,\
    spi_xfer_mode_en peripheral_transfer_type, uint32_t transfer_length)
{
    char msg[64];

    snprintf(msg, sizeof(msg), "Transfer Length : %d", transfer_length);
    TEST_MESSAGE(msg);

    TEST_MESSAGE("Blocking");
    spi_test_set_params(controller_transfer_type, peripheral_transfer_type, transfer_length,\
        false);
    RUN_TEST(spi_unity_test_send_receive);

    TEST_MESSAGE("Non Blocking");
    spi_test_set_params(controller_transfer_type, peripheral_transfer_type, transfer_length,\
        true);
    RUN_TEST(spi_unity_test_send_receive);

}

/**
 * \brief Wrapper function to run the unity test cases.
 * \param controller_transfer_type Transfer mode for the controller.
 *        Must be one of the values from \ref spi_xfer_mode_en:
 *        - SPI_TRANSMIT_AND_RECEIVE
 *        - SPI_TRANSMIT_ONLY
 *        - SPI_RECEIVE_ONLY
 *        - SPI_EEPROM_READ
 *
 * \param peripheral_transfer_type Transfer mode for the peripheral.
 *        Must be one of the values from \ref spi_xfer_mode_en:
 *        - SPI_TRANSMIT_AND_RECEIVE
 *        - SPI_TRANSMIT_ONLY
 *        - SPI_RECEIVE_ONLY
 *        - SPI_EEPROM_READ
 * \return	none
 */
static void spi_unity_test_transfer_type(spi_xfer_mode_en controller_transfer_type,\
    spi_xfer_mode_en peripheral_transfer_type)
{
    char msg[256];
    const char *xfer_str[] = { "TX+RX", "TX only", "RX only" };

    snprintf(msg, sizeof(msg), "Controller Transfer Type: %s Peripheral Transfer Type: %s",
    xfer_str[controller_transfer_type], xfer_str[peripheral_transfer_type]);

    TEST_MESSAGE(msg);

    // spi_unity_test_transfer_length(controller_transfer_type , peripheral_transfer_type, 8);
    spi_unity_test_transfer_length(controller_transfer_type , peripheral_transfer_type, 256);
    spi_unity_test_transfer_length(controller_transfer_type , peripheral_transfer_type, 512);
    spi_unity_test_transfer_length(controller_transfer_type , peripheral_transfer_type, 1024);
    spi_unity_test_transfer_length(controller_transfer_type , peripheral_transfer_type, 2048);
    spi_unity_test_transfer_length(controller_transfer_type , peripheral_transfer_type, 4096);
}

/**
 * \brief Run all SPI tests for a specific instance.
 * \param inst_id SPI instance ID
 * \return	none
 */
static void spi_unity_test_instance(spi_instance_en inst_id)
{
    spi_test_set_instance(inst_id);

    RUN_TEST(spi_unity_test_init_uninit);
    spi_init_setup();
    RUN_TEST(spi_unity_test_enable_disable);
    RUN_TEST(spi_unity_test_set_get_config);
    spi_deinit_setup();
}

/**
 * \brief Wrapper to run extended SPI test cases for all valid transfer mode combinations.
 *
 * This function iterates through all combinations of controller and peripheral SPI transfer modes
 * (from \ref SPI_TRANSMIT_AND_RECEIVE to \ref SPI_RECEIVE_ONLY), and runs transfer tests
 * for each pair using \ref spi_unity_test_transfer_type.
 *
 * \return	none
 */
void spi_untiy_test_clock_mode()
{
    for (spi_xfer_mode_en controller_mode = SPI_TRANSMIT_AND_RECEIVE;
        controller_mode <= SPI_RECEIVE_ONLY;
        controller_mode = (spi_xfer_mode_en)(controller_mode + 1))
    {
        for (spi_xfer_mode_en peripheral_mode = SPI_TRANSMIT_AND_RECEIVE;
            peripheral_mode <= SPI_RECEIVE_ONLY;
            peripheral_mode = (spi_xfer_mode_en)(peripheral_mode + 1))
        {
            spi_unity_test_transfer_type(controller_mode, peripheral_mode);
        }
    }
}

/**
 * \brief Wrapper to run extended SPI test cases across all clock polarity and phase combinations.
 *
 * This function iterates through all supported SPI clock modes (combinations of CPHA and CPOL),
 * sets each mode using \ref spi_test_set_clock_mode, and runs the extended SPI transfer mode
 * tests via \ref spi_untiy_extended_test. It ensures that all valid combinations of clock
 * polarity/phase and transfer types are exercised.
 *
 * Clock modes tested:
 * - SPI_CPHA0_CPOL0
 * - SPI_CPHA1_CPOL0
 * - SPI_CPHA0_CPOL1
 * - SPI_CPHA1_CPOL1
 *
 * \return void
 */
void spi_untiy_test_extended_test()
{
    char msg[128];
    const char *clk_mode_str[] = { "SPI_CPHA0_CPOL0 ", "SPI_CPHA1_CPOL0", "SPI_CPHA0_CPOL1",\
        "SPI_CPHA1_CPOL1" };

    for (spi_sclk_mode_en clk_mode = SPI_CPHA0_CPOL0; clk_mode <= SPI_CPHA1_CPOL1;
        clk_mode = (spi_sclk_mode_en)(clk_mode + 1))
    {
        snprintf(msg, sizeof(msg), "Test Clock Mode : %s",clk_mode_str[clk_mode]);

        TEST_MESSAGE(msg);

        spi_test_set_clock_mode(clk_mode);
        spi_untiy_test_clock_mode();
    }
}

//************************** Entry Point ***************************************

int spi_unity_test_main(void)
{
    UNITY_BEGIN();
    TEST_MESSAGE("SPI test: start");

    board_pinmux_init();
    clk_init_tree(CLK_PLL_CFG_HIGH);
    spi_test_config_mux();

#if SPI_TEST_SPI_C
    TEST_MESSAGE("=== SPI_C Tests ===");
    spi_unity_test_instance(SPI_C);
#endif

#if SPI_TEST_SPI_P
    TEST_MESSAGE("=== SPI_P Tests ===");
    spi_unity_test_instance(SPI_P);
#endif

    spi_untiy_test_extended_test();

    RUN_TEST(spi_unity_test_invalid_parameter);

    TEST_MESSAGE("SPI test: end");

    return UNITY_END();
}
