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
 * \file spi_test.c
 *
 * \brief	This file contains functions to unit test the SPI master driver
 *
 * \details The tests are divided into 2 types:
 *			positive tests - check functionality, expected to pass
 *			negative tests - check error conditions, expected to fail
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include "Driver_Common.h"
#include "dev_common.h"
#include "hw_reg_macro.h"									// taken from Synopsys embarc_osp
#include "hardware_reg.h"									// taken from Synopsys embarc_osp
#include "spi.h"
#include "unity.h"
#include "io_access_files.h"
#include "logger.h"
#include <stdint.h>
#include "spi_test.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "dev_common.h"
#include "board.h"
#include "pinmux.h"

//************************ Local Variable Definitions **************************

static uint32_t controller_tx_data[MAX_TRANSFER_SIZE] SRAM_DATA_ATTRIBUTE;
static uint32_t peripheral_tx_data[MAX_TRANSFER_SIZE] SRAM_DATA_ATTRIBUTE;
static uint32_t controller_rx_data[MAX_TRANSFER_SIZE] SRAM_DATA_ATTRIBUTE = { 0 };
static uint32_t peripheral_rx_data[MAX_TRANSFER_SIZE] SRAM_DATA_ATTRIBUTE = { 0 };

const TickType_t spi_timeout_ticks = pdMS_TO_TICKS(5000);
spi_instance_en spi_id;
spi_sclk_mode_en test_clock_mode = SPI_CPHA0_CPOL0;
spi_xfer_mode_en test_transfer_type = SPI_TRANSMIT_AND_RECEIVE;
uint32_t test_transfer_length = 256;
bool test_controller_non_blocking = false;

spi_xfer_mode_en test_controller_transfer_type;
spi_xfer_mode_en test_peripheral_transfer_type;

static SemaphoreHandle_t spi_c_semaphore;
static StaticSemaphore_t spi_c_semaphore_buf;

static SemaphoreHandle_t spi_p_semaphore;
static StaticSemaphore_t spi_p_semaphore_buf;

static volatile int contr_complete_cb = 0;
static volatile int periph_complete_cb = 0;

//**************************** Function definitions ****************************

/**
 * \brief   SPI controller transfer complete callback.
 *
 * \details Called when a non-blocking controller SPI transfer completes.
 *          Sets completion flag and releases a semaphore to notify tasks.
 *
 * \param   status      SPI transfer status.
 * \param   user_data   Optional user data.
 */
void spi_contr_xfer_complete_cb(spi_transfer_status_en status, void* user_data)
{
    contr_complete_cb = 1;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    LOG_DEBUG(LOG_MOD_SPI, "Transfer Status = %d\n", status);

    if (status == SPI_TRANSFER_DONE) {
        if(xPortIsInsideInterrupt()) {
            xSemaphoreGiveFromISR(spi_c_semaphore, &xHigherPriorityTaskWoken);
        } else {
            xSemaphoreGive(spi_c_semaphore);
        }
    }
}

/**
 * \brief   SPI peripheral transfer complete callback
 *
 * \details Called when a non-blocking peripheral SPI transfer completes.
 *          Sets completion flag and releases a semaphore to notify tasks.
 *
 * \param   status      SPI transfer status
 * \param   user_data   Optional user data
 */
void spi_periph_xfer_complete_cb(spi_transfer_status_en status, void* user_data)
{
    periph_complete_cb = 1;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    LOG_DEBUG(LOG_MOD_SPI, "Transfer Status = %d\n", status);

    if (status == SPI_TRANSFER_DONE) {
        if(xPortIsInsideInterrupt()) {
            xSemaphoreGiveFromISR(spi_p_semaphore, &xHigherPriorityTaskWoken);
        } else {
            xSemaphoreGive(spi_p_semaphore);
        }
    }
}

/**
 * \brief	select the SPI instance to test
 * \return	SPI_TEST_RC_OK/FAIL
 */
void spi_test_set_instance(spi_instance_en inst_id)
{
    spi_id = inst_id;
}

/**
 * \brief	select the SPI clk mode to test
 * \return	SPI_TEST_RC_OK/FAIL
 */
void spi_test_set_clock_mode(spi_sclk_mode_en clk_mode)
{
    test_clock_mode = clk_mode;
}

/**
 * \brief	select the SPI transfer type and length to test
 * \return	SPI_TEST_RC_OK/FAIL
 */
uint32_t spi_test_set_params(spi_xfer_mode_en contoller_transfer_type,\
    spi_xfer_mode_en peripheral_transfer_type, uint32_t transfer_length, bool ctrl_non_blocking)
{
    uint32_t rc;
    rc = SPI_TEST_RC_OK;

    test_controller_transfer_type = contoller_transfer_type;
    test_peripheral_transfer_type = peripheral_transfer_type;
    test_transfer_length = transfer_length;

    if (ctrl_non_blocking) {
        test_controller_non_blocking = true;
    } else {
        test_controller_non_blocking = false;
    }
    return rc;
}

/**
 * \brief	Test init/deinit of the selected SPI instance
 * \return	SPI_TEST_RC_OK/FAIL
 */
uint32_t spi_test_init_uninit(void)
{
    spi_status_en rc;

    if ((rc = spi_init(spi_id)) != SPI_OK) {
        return SPI_TEST_RC_FAIL;
    }

    if ((rc = spi_deinit(spi_id)) != SPI_OK) {
        return SPI_TEST_RC_FAIL;
    }

    return SPI_TEST_RC_OK;
}

/**
 * \brief	Test initialize and prepare environment
 * \return	SPI_TEST_RC_OK/FAIL
 */
uint32_t spi_init_setup(void)
{
    spi_status_en rc;

    if ((rc = spi_init(spi_id)) != SPI_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "spi_init(%d) failed with %d\n", spi_id, rc);

        return SPI_TEST_RC_FAIL;
    }

    return SPI_TEST_RC_OK;
}

/**
 * \brief	Test de-initialize SPI instance
 * \return	SPI_TEST_RC_OK/FAIL
 */
uint32_t spi_deinit_setup(void)
{
    spi_status_en rc;

    if ((rc = spi_deinit(spi_id)) != SPI_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "spi_deinit(%d) failed with %d\n", spi_id, rc);

        return SPI_TEST_RC_FAIL;
    }

    return SPI_TEST_RC_OK;
}

/**
 * \brief	Test enable/disable of the selected SPI instance
 * \return	SPI_TEST_RC_OK/FAIL
 */
uint32_t spi_test_enable_disable(void)
{
    spi_status_en rc;

    if ((rc = spi_enable(spi_id)) != SPI_OK) {
        return SPI_TEST_RC_FAIL;
    }

    if ((rc = spi_disable(spi_id)) != SPI_OK) {
        return SPI_TEST_RC_FAIL;
    }

    return SPI_TEST_RC_OK;
}

/**
 * \brief	Test set/get controller config of the selected SPI instance
 * \return	SPI_TEST_RC_OK/FAIL
 */
uint32_t spi_test_set_get_config(void)
{
    spi_status_en rc;
    uint32_t actual_clk_set = 0;
    uint32_t actual_clk_get = 0;

    spi_config_t spi_cfg_set = {
        .spi_controller = true,
        .clock_mode = test_clock_mode,
        .xfer_mode = test_transfer_type,
        .frame_size = SPI_TEST_FRAME_SIZE,
        .toggle_peripheral_select = true,
        .disable_peripheral_out = false,
        .spi_clk_freq_khz = SPI_TEST_CLOCK_FREQ,
        .rx_sample_delay = 0,
    };

    if (spi_id == SPI_P) {
        spi_cfg_set.spi_controller = false;
        spi_cfg_set.toggle_peripheral_select = false;
        spi_cfg_set.disable_peripheral_out = true;
    }

    spi_config_t spi_cfg_get;

    rc = spi_disable(spi_id);
    if (rc != SPI_OK) {
        LOG_ERROR(LOG_MOD_SPI, "spi_disable(%d) failed\n", spi_id);

        return SPI_TEST_RC_FAIL;
    }

    LOG_INFO(LOG_MOD_SPI, "Setting SPI controller configuration...\n");

    rc = spi_set_configuration(spi_id, &spi_cfg_set, &actual_clk_set);
    if (rc != SPI_OK) {
        LOG_ERROR(LOG_MOD_SPI, "spi_set_configuration - failed\n");

        return SPI_TEST_RC_FAIL;
    }

    rc = spi_get_configuration(spi_id, &spi_cfg_get, &actual_clk_get);
    if (rc != SPI_OK) {
        LOG_ERROR(LOG_MOD_SPI, "spi_get_configuration - failed\n");

        return SPI_TEST_RC_FAIL;
    }

    LOG_INFO(LOG_MOD_GENERIC, "Configured: frame_size=%d, clk_mode=%d, xfer_mode=%d, \
        clk_freq=%d kHz\n",
            spi_cfg_get.frame_size, spi_cfg_get.clock_mode,
            spi_cfg_get.xfer_mode, spi_cfg_get.spi_clk_freq_khz);

    // Validate fields
    if (spi_cfg_set.frame_size != spi_cfg_get.frame_size) {
        return SPI_TEST_RC_FAIL;
    }
    if (spi_cfg_set.clock_mode != spi_cfg_get.clock_mode) {
        return SPI_TEST_RC_FAIL;
    }
    if (spi_cfg_set.xfer_mode != spi_cfg_get.xfer_mode) {
        return SPI_TEST_RC_FAIL;
    }
    if (spi_id == SPI_C) {
        if (spi_cfg_set.spi_clk_freq_khz != spi_cfg_get.spi_clk_freq_khz) {
            return SPI_TEST_RC_FAIL;
        }
    }

    rc = spi_enable(spi_id);
    if (rc != SPI_OK) {
        LOG_ERROR(LOG_MOD_SPI, "spi_enable(%d) failed\n", spi_id);

        return SPI_TEST_RC_FAIL;
    }

    return SPI_TEST_RC_OK;
}

/**
 * \brief       Initialize SPI Controller.
 *
 * \details     This function initializes the SPI controller instance.
 *              It sets configuration parameters such as clock polarity, clock phase,
 *              and data frame size, and enables the controller for communication.
 *
 * \return      None.
 */
void controller_init(void)
{
    uint32_t actual_clk = 0;

    LOG_INFO(LOG_MOD_SPI,"CONTROLLER INIT\n");

    /* Init the SPI Controller */
    spi_init(SPI_C);

    spi_disable(SPI_C);

    spi_config_t spi_cfg_controller = {
        .spi_controller = true,
        .clock_mode = test_clock_mode,
        .xfer_mode = test_controller_transfer_type,
        .frame_size = SPI_TEST_FRAME_SIZE,
        .toggle_peripheral_select = true,
        .disable_peripheral_out = false,
        .spi_clk_freq_khz = SPI_TEST_CLOCK_FREQ,
        .rx_sample_delay = 0,
    };

    if (spi_set_configuration(SPI_C, &spi_cfg_controller, &actual_clk) != 0) {
        LOG_ERROR(LOG_MOD_SPI, "SPI set cfg failed\n");
    }

    spi_controller_select_peripheral(SPI_C, SPI_TEST_PERIPHERAL_NUM);

    spi_enable(SPI_C);
}

/**
 * \brief       Initialize SPI Peripheral (peripheral)
 *
 * \details     This function initializes the SPI peripheral (peripheral) instance.
 *              It configures the SPI hardware with appropriate frame settings
 *              and prepares it to receive data from the SPI controller.
 *
 * \return      None
 */
void peripheral_init(void)
{
    uint32_t actual_clk = 0;

    LOG_INFO(LOG_MOD_SPI,"PERIPHERAL INIT\n");

    /* Initialize the Peripheral */
    spi_init(SPI_P);

    spi_disable(SPI_P);

    /* Chosen port B*/
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_SPI_PORT_CTRL_OFFSET, SPI_PORT_SELECT_PORT_B);

    spi_config_t spi_cfg_peripheral = {
        .spi_controller = false,
        .clock_mode = test_clock_mode,
        .xfer_mode = test_peripheral_transfer_type,
        .frame_size = SPI_TEST_FRAME_SIZE,
        .toggle_peripheral_select = false,
        .disable_peripheral_out = true,
        .spi_clk_freq_khz = SPI_TEST_CLOCK_FREQ,
        .rx_sample_delay = 0,
    };

    if (spi_set_configuration(SPI_P, &spi_cfg_peripheral, &actual_clk) != 0) {
        LOG_ERROR(LOG_MOD_SPI, "SPI set cfg failed\n");
    }

    spi_enable(SPI_P);
}

/**
 * \brief Fill SPI test buffers with predefined data patterns.
 *
 * This function populates the controller and peripheral transmit buffers
 * with deterministic test data:
 * - Controller TX buffer is filled with `i * 2`
 * - Peripheral TX buffer is filled with `i * 3`
 *
 * It also clears the receive buffers to zero before a test run.
 */
void fill_test_data(void)
{
    for (int i = 0; i < test_transfer_length; i++) {
        controller_tx_data[i] = i * 2;
        peripheral_tx_data[i] = i * 3;
        controller_rx_data[i] = 0;
        peripheral_rx_data[i] = 0;
    }
}

/**
 * \brief	Configure the SPI master/slave pin muxing
 * \return	none
 */
void spi_test_config_mux(void)
{
    /* Set pin functions SPI_C */
    pinmux_set_pin_function(SPI_MSTR_MISO, SPI_MSTR_MISO__SPI_MSTR_MISO);
    pinmux_set_pin_function(SPI_MSTR_MOSI, SPI_MSTR_MOSI__SPI_MSTR_MOSI);
    pinmux_set_pin_function(SPI_MSTR_CLK, SPI_MSTR_CLK__SPI_MSTR_CLK);
    pinmux_set_pin_function(SPI_MSTR_CS, SPI_MSTR_CS__SPI_MSTR_CS);

    /* Set Pinmux Functions SPI_P */
    pinmux_set_pin_function(GPIO6,GPIO6__SPI_SLV_CLK);
    pinmux_set_pin_function(GPIO7,GPIO7__SPI_SLV_MOSI);
    pinmux_set_pin_function(GPIO8,GPIO8__SPI_SLV_CS);
    pinmux_set_pin_function(GPIO9,GPIO9__SPI_SLV_MISO);
}

/**
 * \brief Initialize and prepare the SPI controller and peripheral for testing.
 *
 * This function performs setup required before starting SPI tests:
 * - Initializes the SPI peripheral and controller.
 * - Fills transmit and receive buffers with test data using \ref fill_test_data.
 */
void spi_test_setup_init(void)
{
    peripheral_init();
    controller_init();
    fill_test_data();
}

/**
 * \brief       Start SPI controller data transfer
 *
 * \details     This function initiates a data transfer from the SPI controller
 *              to the SPI peripheral. Depending on implementation,
 *              this transfer may be blocking or non-blocking.
 *
 * \param       tx_buf   Pointer to the transmit buffer
 * \param       rx_buf   Pointer to the receive buffer
 * \param       len      Number of data units to transfer
 *
 * \return      None
 */
void controller_transfer(uint32_t *tx_buf, uint32_t *rx_buf, int  len)
{
    uint32_t rc;
    static spi_xfer_config_t xfer_controller;
    xfer_controller.tx_buff = tx_buf;
    xfer_controller.rx_buff = rx_buf;
    xfer_controller.xfer_size = len;
    xfer_controller.tx_dummy = 0xff;
    xfer_controller.callback = spi_contr_xfer_complete_cb;
    xfer_controller.wait_for_tx_fifo_drain = false;
    xfer_controller.timeout = SPI_TEST_TRANSFER_TIMEOUT;

    if (test_controller_non_blocking) {
        spi_c_semaphore = xSemaphoreCreateBinaryStatic(&spi_c_semaphore_buf);
        rc = spi_transfer_non_blocking(SPI_C, &xfer_controller);
    } else {
        rc = spi_transfer_blocking(SPI_C, &xfer_controller);
    }

    if (rc != SPI_OK) {
        LOG_DEBUG(LOG_MOD_SPI, "controller_transfer status: %d\n", rc);
    }
}

/**
 * \brief       Start SPI peripheral data transfer.
 *
 * \details     This function initiates a non-blocking data transfer from the SPI peripheral.
 *              It sets up the transfer configuration, provides transmit and receive buffers,
 *              and waits (with timeout) for the transfer to complete using a binary semaphore.
 *
 *              The transfer will continue asynchronously and invoke a callback once complete.
 *              The function blocks until the semaphore is given or timeout occurs.
 *
 * \param       tx_buf   Pointer to the transmit buffer.
 * \param       rx_buf   Pointer to the receive buffer.
 * \param       len      Number of data units to transfer.
 *
 * \return      None.
 */
void peripheral_transfer(uint32_t *tx_buf, uint32_t *rx_buf, int  len)
{
    uint32_t rc;
    static spi_xfer_config_t xfer_peripheral;
    xfer_peripheral.tx_buff = tx_buf;
    xfer_peripheral.rx_buff = rx_buf;
    xfer_peripheral.xfer_size = len;
    xfer_peripheral.tx_dummy = 0xff;
    xfer_peripheral.callback = spi_periph_xfer_complete_cb;
    xfer_peripheral.wait_for_tx_fifo_drain = false;
    xfer_peripheral.timeout = SPI_TEST_TRANSFER_TIMEOUT;

    spi_p_semaphore = xSemaphoreCreateBinaryStatic(&spi_p_semaphore_buf);
    rc = spi_transfer_non_blocking(SPI_P, &xfer_peripheral);
    if (rc != SPI_OK) {
        LOG_DEBUG(LOG_MOD_SPI, "spi_transfer_non_blocking failed: %d\n", rc);
    }
}

/**
 * \brief Deinitialize and clean up after an SPI test.
 *
 * This function resets SPI-related semaphores,
 * deinitializes both the SPI controller and peripheral.
 * It is typically called after a test completes.
 */
void spi_test_setup_deinit(void)
{
    spi_p_semaphore = NULL;
    spi_c_semaphore = NULL;

    /* Aboritng transfer to clear the unwanted stale Interrupts */
    spi_transfer_abort(SPI_P);
    spi_transfer_abort(SPI_C);

    /* Deinit the SPI Controller */
    spi_disable(SPI_C);
    spi_deinit(SPI_C);

    /* Deinit the SPI Pheripheral */
    spi_disable(SPI_P);
    spi_deinit(SPI_P);
}

/**
 * \brief Validate SPI transfer results between controller and peripheral.
 *
 * This function compares the controller's RX buffer with the peripheral's TX buffer,
 * and the peripheral's RX buffer with the controller's TX buffer, based on the active
 * transfer modes. If any mismatch is found, the function returns failure.
 *
 * \return SPI_TEST_RC_OK if validation passes, otherwise SPI_TEST_RC_FAIL.
 */
static uint32_t validate_transfer_results(void)
{
    char msg[256];
    const char *xfer_str[] = { "TX+RX", "TX only", "RX only" };

    snprintf(msg, sizeof(msg), "Controller Transfer Type: %s Peripheral Transfer Type: %s",
                xfer_str[test_controller_transfer_type], xfer_str[test_peripheral_transfer_type]);
    LOG_INFO(LOG_MOD_SPI, "%s \n", msg);
    LOG_INFO(LOG_MOD_SPI, "Transfer Length : %d\n", test_transfer_length);
    LOG_INFO(LOG_MOD_SPI, test_controller_non_blocking ? "NON_BLOCKING!!\n" : "BLOCKING!!\n");

    /* Determine validation conditions */
    bool validate_controller_rx = false;
    bool validate_peripheral_rx = false;
    bool test_case_passed = true;

    /* Validate controller RX only if it's in RX or TX+RX and peripheral is in TX or TX+RX */
    if ((test_controller_transfer_type == SPI_RECEIVE_ONLY ||
            test_controller_transfer_type == SPI_TRANSMIT_AND_RECEIVE) &&
        (test_peripheral_transfer_type == SPI_TRANSMIT_ONLY ||
            test_peripheral_transfer_type == SPI_TRANSMIT_AND_RECEIVE)) {
        validate_controller_rx = true;
    }

    /* Validate peripheral RX only if it's in RX or TX+RX and controller is in TX or TX+RX */
    if ((test_peripheral_transfer_type == SPI_RECEIVE_ONLY ||
            test_peripheral_transfer_type == SPI_TRANSMIT_AND_RECEIVE) &&
        (test_controller_transfer_type == SPI_TRANSMIT_ONLY ||
            test_controller_transfer_type == SPI_TRANSMIT_AND_RECEIVE)) {
        validate_peripheral_rx = true;
    }

    if (!validate_controller_rx && !validate_peripheral_rx) {
        LOG_DEBUG(LOG_MOD_SPI, "[SKIPPED] No RX validation applicable for this transfer type.\n");
        return SPI_TEST_RC_OK;
    }

    if (validate_controller_rx) {
        LOG_INFO(LOG_MOD_SPI, "VALIDATING CONTROLLER RX\n");
        int count_controller = 0;
        for (int i = 0; i < test_transfer_length; i++) {
            if (controller_rx_data[i] == peripheral_tx_data[i]) {
                count_controller++;
            } else {
                LOG_ERROR(LOG_MOD_SPI, "MISSING VALUE %d = %x Expected Value = %x\n", i,
                    controller_rx_data[i], peripheral_tx_data[i]);
                test_case_passed = false;
                break;
            }
        }
        LOG_INFO(LOG_MOD_SPI, "Controller Match Count = %x [HEX]\n", count_controller);
    } else {
        LOG_DEBUG(LOG_MOD_SPI, "[SKIPPED] Controller not receiving or Peripheral not transmitting\n");
    }

    if (validate_peripheral_rx) {
        LOG_INFO(LOG_MOD_SPI, "VALIDATING PERIPHERAL RX\n");
        int count_peripheral = 0;
        for (int i = 0; i < test_transfer_length; i++) {
            if (peripheral_rx_data[i] == controller_tx_data[i]) {
                count_peripheral++;
            } else {
                LOG_ERROR(LOG_MOD_SPI, "MISSING VALUE %d = %x Expected Value = %x\n", i,
                    peripheral_rx_data[i], controller_tx_data[i]);
                test_case_passed = false;
                break;
            }
        }
        LOG_INFO(LOG_MOD_SPI, "Peripheral Match Count = %x [HEX]\n", count_peripheral);
    } else {
        LOG_DEBUG(LOG_MOD_SPI, "[SKIPPED] Peripheral not receiving or Controller not transmitting\n");
    }

    return (test_case_passed) ? SPI_TEST_RC_OK : SPI_TEST_RC_FAIL;
}

/**
 * \brief Run a complete SPI send and receive test sequence.
 *
 * This function sets up the SPI controller and peripheral, initiates data transfer
 * (blocking or non-blocking depending on configuration), waits for completion,
 * then validates the results and performs cleanup.
 *
 * \return SPI_TEST_RC_OK if the test passes, otherwise SPI_TEST_RC_FAIL.
 */
uint32_t spi_test_send_receive(void)
{
    uint32_t rc;

    spi_test_setup_init();

    peripheral_transfer(peripheral_tx_data, peripheral_rx_data, test_transfer_length);

    controller_transfer(controller_tx_data, controller_rx_data, test_transfer_length);

    if (test_controller_non_blocking) {
        xSemaphoreTake(spi_p_semaphore, spi_timeout_ticks);
        xSemaphoreTake(spi_c_semaphore, spi_timeout_ticks);
        contr_complete_cb = 0;
        periph_complete_cb = 0;
    } else {
        xSemaphoreTake(spi_p_semaphore, spi_timeout_ticks);
        periph_complete_cb = 0;
    }

    rc = validate_transfer_results();

    spi_test_setup_deinit();

    memset(controller_tx_data, 0, sizeof(controller_tx_data));
    memset(peripheral_tx_data, 0, sizeof(peripheral_tx_data));
    memset(controller_rx_data, 0, sizeof(controller_rx_data));
    memset(peripheral_rx_data, 0, sizeof(peripheral_rx_data));

    return rc;
}

/**
 * \brief Run negative test cases to validate SPI driver error handling.
 *
 * This test ensures the SPI driver correctly handles invalid parameters, such as:
 * - Invalid SPI instance IDs
 * - NULL configuration or transfer pointers
 * - Out-of-range frame sizes
 * - Invalid buffer pointers or transfer sizes
 *
 * It checks both blocking and non-blocking APIs for proper error responses.
 *
 * \return SPI_TEST_RC_OK if all negative tests pass, otherwise SPI_TEST_RC_FAIL.
 */
uint32_t spi_test_invalid_parameter(void)
{
    uint32_t rc = SPI_TEST_RC_OK;
    spi_status_en ret;
    spi_instance_en valid_inst = SPI_C;
    spi_config_t valid_config = {
        .spi_controller = true,
        .clock_mode = test_clock_mode,
        .xfer_mode = test_controller_transfer_type,
        .frame_size = SPI_TEST_FRAME_SIZE,
        .toggle_peripheral_select = true,
        .disable_peripheral_out = false,
        .spi_clk_freq_khz = SPI_TEST_CLOCK_FREQ,
        .rx_sample_delay = 0,
    };
    uint32_t dummy_clk = 0;

    /*----------------------------------------------------*
    *                Null pointer checks                  *
    *-----------------------------------------------------*/

    if ((ret = spi_set_configuration(valid_inst, NULL, &dummy_clk)) != SPI_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_SPI, "spi_set_configuration() null config failed: %d\n", ret);
        rc = SPI_TEST_RC_FAIL;
    }

    if ((ret = spi_get_configuration(valid_inst, NULL, &dummy_clk)) != SPI_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_SPI, "spi_get_configuration() null config failed: %d\n", ret);
        rc = SPI_TEST_RC_FAIL;
    }

    /*----------------------------------------------------*
    *                Invalid config values                *
    *-----------------------------------------------------*/

    spi_config_t invalid_config = valid_config;

    /*  below MIN_FRAME_SIZE */
    invalid_config.frame_size = 0;
    if ((ret = spi_set_configuration(valid_inst, &invalid_config,
        &dummy_clk)) != SPI_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_SPI, "spi_set_configuration() invalid frame size failed: %d\n", ret);
        rc = SPI_TEST_RC_FAIL;
    }

    /* above MAX_FRAME_SIZE */
    invalid_config.frame_size = 100;
    if ((ret = spi_set_configuration(valid_inst, &invalid_config,
        &dummy_clk)) != SPI_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_SPI, "spi_set_configuration() invalid frame size:%d failed: %d\n",
            invalid_config.frame_size, ret);
        rc = SPI_TEST_RC_FAIL;
    }

    /*----------------------------------------------------*
    *       Invalid params for blocking Transfer          *
    *-----------------------------------------------------*/

    static spi_xfer_config_t valid_xfer;
    valid_xfer.tx_buff = controller_tx_data;
    valid_xfer.rx_buff = controller_rx_data;
    valid_xfer.xfer_size = test_transfer_length;
    valid_xfer.tx_dummy = 0xff;
    valid_xfer.callback = spi_contr_xfer_complete_cb;
    valid_xfer.wait_for_tx_fifo_drain = false;
    valid_xfer.timeout = SPI_TEST_TRANSFER_TIMEOUT;

    spi_xfer_config_t invalid_xfer = valid_xfer;

    /* Null transfer pointer */
    if ((ret = spi_transfer_blocking(valid_inst, NULL)) != SPI_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_SPI, "spi_transfer_blocking() null xfer failed: %d\n", ret);
        rc = SPI_TEST_RC_FAIL;
    }

    /* tx_buff and rx_buff both NULL */
    invalid_xfer.tx_buff = NULL;
    invalid_xfer.rx_buff = NULL;
    if ((ret = spi_transfer_blocking(valid_inst, &invalid_xfer)) != SPI_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_SPI, "spi_transfer_blocking() null tx/rx failed: %d\n", ret);
        rc = SPI_TEST_RC_FAIL;
    }

    invalid_xfer = valid_xfer; /* Reset invalid config for next test */

    /*----------------------------------------------------*
    *     Invalid params for Non blocking Transfer        *
    *-----------------------------------------------------*/

    /* tx_buff and rx_buff both NULL */
    invalid_xfer.tx_buff = NULL;
    invalid_xfer.rx_buff = NULL;
    if ((ret = spi_transfer_non_blocking(valid_inst, &invalid_xfer)) != SPI_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_SPI, "spi_transfer_non_blocking() null tx/rx failed: %d\n", ret);
        rc = SPI_TEST_RC_FAIL;
    }

    /* xfer_size = 0 */
    invalid_xfer = valid_xfer;
    invalid_xfer.xfer_size = 0;
    if ((ret = spi_transfer_non_blocking(valid_inst, &invalid_xfer)) != SPI_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_SPI, "spi_transfer_non_blocking() zero size failed: %d\n", ret);
        rc = SPI_TEST_RC_FAIL;
    }

    return rc;
}
