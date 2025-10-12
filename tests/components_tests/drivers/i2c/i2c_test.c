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
 * \file i2c_test.c
 *
 * \brief   This file contains functions to unit test the I²C master driver
 *
 * \details The tests are divided into 2 types:
 *          positive tests - check functionality, expected to pass
 *          negative tests - check error conditions, expected to fail
 *          extended tests - check functionality for differnt data size and speed
 */


//****************************** Include files *********************************

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "Driver_Common.h"
#include "dev_common.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "hardware_defs.h"
#include "io_access_files.h"
#include "logger.h"
#include "i2c.h"
#include "i2c_test.h"
#include "clk.h"
#include "pinmux.h"

//************************ Local Variable Definitions **************************

i2c_instance_en i2c_id;
static i2c_event_cb_t fp_event_cb;
i2c_speed_en i2c_speed;
i2c_test_rc rc;
static volatile uint32_t i2c_event_flag;   /**< Flag for event occurrence */
static volatile uint32_t i2c_event_type;   /**< Type of event triggered */
TickType_t i2c_timeout_ticks = pdMS_TO_TICKS(2000);
TickType_t start_tick;
/**
 * Controller configuration used for sample app
 */
i2c_controller_config_t i2c_con_config = {
    .ten_bit_addr               = false,
    .speed                      = I2C_SPEED_STANDARD,
    .enable_bus_clear           = false,
    .clear_stuck_sda            = false,
    .scl_stuck_timeout_ms       = 1,
    .sda_stuck_timeout_ms       = 1
};

/** Buffer and config for blocking write */
/* multi data write */
uint8_t block_data[] = {0x02, 0xAA};
i2c_blocking_config_t config = {
    .buf         = block_data,
    .size        = sizeof(block_data),
    .timeout     = 10,
    .send_stop   = false
};

/* single data write */
uint8_t block_data1[] = {0x02};
i2c_blocking_config_t write_config = {
    .buf         = block_data1,
    .size        = sizeof(block_data1),
    .timeout     = 10,
    .send_stop   = true
};

/** Buffer and config for blocking read */
uint8_t read_buffer[1] = {};
i2c_blocking_config_t read_config = {
    .buf        = read_buffer,
    .size       = sizeof(read_buffer),
    .timeout    = 10,
    .send_stop  = true
};

/* Buffer and config for non-blocking write */

static uint8_t reg_addr[] = {0x02};

i2c_nonblocking_config_t xfer_set_reg = {
    .buf = reg_addr,
    .size = sizeof(reg_addr),
    .send_stop = true
};

/** Buffer and config for non-blocking read */
uint8_t read_data[1] = {};
i2c_nonblocking_config_t read_non_block = {
    .buf       = read_data,
    .size      = sizeof(read_data),
    .send_stop = true
};

// Test data arrays for each test case
static uint8_t test_data_1[] = {0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
                                0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                                0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C,
                                0x1D, 0x1E, 0x1F, 0x20, 0x21};

static uint8_t test_data_2[] = {0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
                                0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                                0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C,
                                0x1D, 0x1E, 0x20, 0x1F};

static uint8_t test_data_3[] = {0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
                                0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                                0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C,
                                0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26};

static uint8_t test_data_4[] = {0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
                                0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                                0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C,
                                0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25,
                                0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E,
                                0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
                                0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40,
                                0x41, 0x42, 0x43, 0x44};

static uint8_t test_data_5[] = {0x02, 0x03, 0x04};

static uint8_t test_data_6[] = {0x02, 0xAA};

typedef struct {
    const char *name;
    uint8_t *data;
    size_t size;
} i2c_test_case_t;

static i2c_test_case_t test_cases[NUM_TEST_CASES] = {
    {"Test Case 1", test_data_1, sizeof(test_data_1)},
    {"Test Case 2", test_data_2, sizeof(test_data_2)},
    {"Test Case 3", test_data_3, sizeof(test_data_3)},
    {"Test Case 4", test_data_4, sizeof(test_data_4)},
    {"Test Case 5", test_data_5, sizeof(test_data_5)},
    {"Test Case 6", test_data_6, sizeof(test_data_6)}
};

//**************************** Function definitions ****************************

/**
 * Callback invoked on I²C event
 */
static void i2c_event_cb(i2c_instance_en id, i2c_event_en event_mask, void* user_data)
{
    LOG_DEBUG(LOG_MOD_GENERIC, "I2C: event 0x%x raised\n", event_mask);
    i2c_event_type = event_mask;
    i2c_event_flag = 1;
}

/**
 * @brief	Configure the I2C master pin muxing
 * @return	none
 */
void i2c_test_config_mux(void)
{
#if CONFIG_MODULE_I2C_M0_ENABLED
    {
        // config I2CM0 pins
        pinmux_set_pin_function(I2C0_MS_SCL, I2C0_MS_SCL__I2C0_MS_SCL);
        pinmux_set_pin_function(I2C0_MS_SDA, I2C0_MS_SDA__I2C0_MS_SDA);
    }

    // config I2CM0 pins attributes
    hw_reg_write(I2C_SDACNTL_ADDRESS, 0xB8);	/// DS=0, IE=1, PE=1, PUD=1, SHCHMIT=1 -> 0xB8
    hw_reg_write(I2C_SCLCNTL_ADDRESS, 0xB8);	/// DS=0, IE=1, PE=1, PUD=1, SHCHMIT=1 -> 0xB8
#endif

#if CONFIG_MODULE_I2C_M1_ENABLED
    {
        // config I2CM1 pins (muxed with UART1)
        pinmux_set_pin_function(SPI_MSTR_MOSI, SPI_MSTR_MOSI__I2C1_MS_SCL);
        pinmux_set_pin_function(SPI_MSTR_MISO, SPI_MSTR_MISO__I2C1_MS_SDA);
    }
#endif

#if CONFIG_MODULE_I2C_S_ENABLED
    {
        // config I2CS pins
        pinmux_set_pin_function(I2C_SLV_SCL, I2C_SLV_SCL__I2C_SLV_SCL);
        pinmux_set_pin_function(I2C_SLV_SDA, I2C_SLV_SDA__I2C_SLV_SDA);

        // config I2CS pins attributes
        /* DS=0, IE=1, PE=1, PUD=1, SHCHMIT=1 -> 0xB8 */
        hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_I2C_SLV_SDACNTL_OFFSET, 0xB8);
        /* DS=0, IE=1, PE=1, PUD=1, SHCHMIT=1 -> 0xB8 */
        hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_I2C_SLV_SCLCNTL_OFFSET, 0xB8);
    }
#endif
}

/**
 * \brief	select the I²C instance and transfer speed to test
 * \return	UART_TEST_RC_OK/FAIL
 */
uint32_t i2c_set_inst_transfer_speed(i2c_instance_en inst_id, i2c_speed_en transfer_speed)
{
    uint32_t rc;
    rc = I2C_TEST_RC_OK;

    i2c_id = inst_id;
    i2c_speed = transfer_speed;

    switch (inst_id) {
#if CONFIG_MODULE_I2C_M0_ENABLED
        case I2CM0:
            fp_event_cb = i2c_event_cb;
            break;
#endif

#if CONFIG_MODULE_I2C_M1_ENABLED
        case I2CM1:
            fp_event_cb = i2c_event_cb;
            break;
#endif

#if CONFIG_MODULE_I2C_S_ENABLED
        case I2CS:
            fp_event_cb = i2c_event_cb;
            break;
#endif

        default:
            rc = I2C_TEST_RC_FAIL;
            break;
    }

    return rc;
}

/**
 * \brief	Test init/deinit of the selected I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_init_uninit(void)
{
    i2c_status_en rc;

    if ((rc = i2c_init(i2c_id)) != I2C_OK) {
        return I2C_TEST_RC_FAIL;
    }

    if ((rc = i2c_deinit(i2c_id)) != I2C_OK) {
        return I2C_TEST_RC_FAIL;
    }

    return I2C_TEST_RC_OK;
}

/**
 * \brief	Test initialize and prepare environment
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_init_setup(void)
{
    i2c_status_en rc;

    if ((rc = i2c_init(i2c_id)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "i2c_init(%d) failed with %d\n", i2c_id, rc);

        return I2C_TEST_RC_FAIL;
    }

    return I2C_TEST_RC_OK;
}

/**
 * \brief	Test de-initialize I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_deinit_setup(void)
{
    i2c_status_en rc;

    if ((rc = i2c_deinit(i2c_id)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "i2c_deinit(%d) failed with %d\n", i2c_id, rc);

        return I2C_TEST_RC_FAIL;
    }

    return I2C_TEST_RC_OK;
}

/**
 * \brief	test enable/disable of the selected I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_enable_disable(void)
{
    i2c_status_en rc;

    if ((rc = i2c_enable(i2c_id)) != I2C_OK) {
        return I2C_TEST_RC_FAIL;
    }

    if ((rc = i2c_disable(i2c_id)) != I2C_OK) {
        return I2C_TEST_RC_FAIL;
    }

    return I2C_TEST_RC_OK;
}

/**
 * \brief	test set/get controller config of the selected I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_set_get_controller_config(void)
{
    i2c_status_en rc;

    i2c_con_config.speed = i2c_speed;
    i2c_controller_config_t i2c_read_con_config;

    if ((rc = i2c_disable(i2c_id)) != I2C_OK) {
        return I2C_TEST_RC_FAIL;
    }

    LOG_INFO(LOG_MOD_I2C_MST, "Configuring controller...\n");
    rc = i2c_controller_set_config(i2c_id, &i2c_con_config);
    if (rc != I2C_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "i2c_controller_set_config - failed");

        return I2C_TEST_RC_FAIL;
    }

    rc = i2c_controller_get_config(i2c_id, &i2c_read_con_config);
    if (rc != I2C_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "i2c_controller_get_config - failed");

        return I2C_TEST_RC_FAIL;
    }

    LOG_INFO(LOG_MOD_GENERIC,"ten_bit_addr: %d, enable_bus_clear:%d, clear_stuck_sda:%d,\
    scl_stuck_timeout_ms:%d, sda_stuck_timeout_ms:%d\n",i2c_read_con_config.ten_bit_addr,\
    i2c_read_con_config.enable_bus_clear,i2c_read_con_config.clear_stuck_sda,
    i2c_read_con_config.scl_stuck_timeout_ms,i2c_read_con_config.sda_stuck_timeout_ms);

    if (i2c_con_config.ten_bit_addr != i2c_read_con_config.ten_bit_addr) {
        return I2C_TEST_RC_FAIL;
    }
    if (i2c_con_config.enable_bus_clear != i2c_read_con_config.enable_bus_clear) {
        return I2C_TEST_RC_FAIL;
    }
    if (i2c_con_config.clear_stuck_sda != i2c_read_con_config.clear_stuck_sda) {
        return I2C_TEST_RC_FAIL;
    }
    if (i2c_con_config.scl_stuck_timeout_ms != i2c_read_con_config.scl_stuck_timeout_ms) {
        return I2C_TEST_RC_FAIL;
    }
    if (i2c_con_config.sda_stuck_timeout_ms != i2c_read_con_config.sda_stuck_timeout_ms) {
        return I2C_TEST_RC_FAIL;
    }

    if ((rc = i2c_enable(i2c_id)) != I2C_OK) {
        return I2C_TEST_RC_FAIL;
    }

    return I2C_TEST_RC_OK;
}


/**
 * \brief	test set/get target config for the selected I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_set_get_target_address(void)
{
    i2c_status_en rc;
    uint32_t address = 0;

    i2c_con_config.speed = i2c_speed;
    i2c_controller_config_t i2c_read_con_config;

    if ((rc = i2c_disable(i2c_id)) != I2C_OK) {
        return I2C_TEST_RC_FAIL;
    }

    /* Set target addresses */
    LOG_INFO(LOG_MOD_GENERIC, "Setting target addresses...\n");

    rc = i2c_controller_set_target_address(i2c_id, I2C_TEST_TARGET_ADDRESS);
    if (rc != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to set I2C target address\n");

        return I2C_TEST_RC_FAIL;
    }

    rc = i2c_controller_get_target_address(i2c_id, &address);
    LOG_INFO(LOG_MOD_GENERIC, "Controller target address: 0x%02X\n", address);
    if (rc != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to get I2C target address\n");

        return I2C_TEST_RC_FAIL;
    }

    if ((rc = i2c_enable(i2c_id)) != I2C_OK) {
        return I2C_TEST_RC_FAIL;
    }

    return I2C_TEST_RC_OK;
}

/**
 * \brief	test single byte write/read blocking of the selected I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_single_byte_read_write_blocking(void)
{
    i2c_status_en rc;

    LOG_INFO(LOG_MOD_GENERIC, "I2C controller write blocking started\n");

    rc = i2c_controller_write_blocking(i2c_id, &config);
    if (rc == I2C_OK) {
        LOG_INFO(LOG_MOD_GENERIC, "Master write success with status code:%d\n", rc);
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Master write failed with status code:%d\n", rc);

        return I2C_TEST_RC_FAIL;
    }

    rc = i2c_controller_write_blocking(i2c_id, &write_config);
    if (rc == I2C_OK) {
        LOG_INFO(LOG_MOD_GENERIC, "Master write success with status code:%d\n", rc);
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Master write failed with status code:%d\n", rc);

        return I2C_TEST_RC_FAIL;
    }

    LOG_INFO(LOG_MOD_GENERIC, "I2C controller read blocking started\n");

    rc = i2c_controller_read_blocking(i2c_id, &read_config);

    if (rc == I2C_OK) {
        LOG_INFO(LOG_MOD_GENERIC, "Blocking read success with status code: %d\n", rc);
        for (int i = 0; i < read_config.size; i++) {
            LOG_INFO(LOG_MOD_GENERIC, "Read byte [%d]: 0x%02X\n", i, read_config.buf[i]);
        }
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Blocking read failed with status code: %d\n", rc);

        return I2C_TEST_RC_FAIL;
    }

    return I2C_TEST_RC_OK;
}

/**
 * \brief	test single byte write/read non-blocking of the selected I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_single_byte_read_write_non_blocking(void)
{
    i2c_status_en rc;

    i2c_disable(i2c_id);
    i2c_enable(i2c_id);
    i2c_register_callback(i2c_id, i2c_event_cb, NULL);

    LOG_INFO(LOG_MOD_GENERIC, "I2C controller write non-blocking started\n");
    i2c_event_flag = 0;
    i2c_event_type = 0;
    rc = i2c_controller_write_non_blocking(i2c_id, &xfer_set_reg); /* single byte read nonblock */

     /* Wait until ISR sets flag */
    start_tick = xTaskGetTickCount();

    while (!i2c_event_flag) {
        if ((xTaskGetTickCount() - start_tick) > i2c_timeout_ticks) {
            LOG_ERROR(LOG_MOD_I2C_MST, "Timeout waiting for I2C event\n");

            return I2C_TEST_RC_FAIL;
        }
        vTaskDelay(1);
    }

    if (i2c_event_type == I2C_EVENT_ABORT) {
        LOG_ERROR(LOG_MOD_GENERIC, "Non-Blocking write failed due to NACK/invalid address\n");

        return I2C_TEST_RC_FAIL;
    } else if (i2c_event_type == I2C_EVENT_WRITE_COMPLETE) {
        LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking write success with event type: %d\n",\
            i2c_event_type);
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking write with event type: %d\n", i2c_event_type);
    }

    LOG_INFO(LOG_MOD_GENERIC, "I2C controller read non-blocking started\n");
    i2c_event_flag = 0;
    i2c_event_type = 0;
    rc = i2c_controller_read_non_blocking(i2c_id, &read_non_block);

     /* Wait until ISR sets flag */
    start_tick = xTaskGetTickCount();

    while (!i2c_event_flag) {
        if ((xTaskGetTickCount() - start_tick) > i2c_timeout_ticks) {
            LOG_ERROR(LOG_MOD_I2C_MST, "Timeout waiting for I2C event\n");

            return I2C_TEST_RC_FAIL;
        }
        vTaskDelay(1);
    }

    if (i2c_event_type == I2C_EVENT_ABORT) {
        LOG_ERROR(LOG_MOD_GENERIC, "Non-Blocking read failed due to NACK/invalid address\n");

        return I2C_TEST_RC_FAIL;
    } else if (i2c_event_type == I2C_EVENT_READ_COMPLETE) {
        LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking read success with event type: %d\n",\
            i2c_event_type);
        for (int i = 0; i < read_non_block.size; i++) {
            LOG_INFO(LOG_MOD_GENERIC, "Read byte [%d]: 0x%02X\n", i, read_non_block.buf[i]);
        }
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking read with event type: %d\n", i2c_event_type);
    }

    return I2C_TEST_RC_OK;
}

/**
 * \brief	test multi byte write/read blocking of the selected I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_multi_byte_read_write_blocking(uint8_t *buffer, uint32_t size)
{
    i2c_status_en rc;

    write_config.buf = buffer;
    write_config.size = size;

    LOG_INFO(LOG_MOD_GENERIC, "I2C controller write blocking started\n");

    rc = i2c_controller_write_blocking(i2c_id, &write_config);
    if (rc == I2C_OK) {
        LOG_INFO(LOG_MOD_GENERIC, "Master write success with status code:%d\n", rc);
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Master write failed with status code:%d\n", rc);

        return I2C_TEST_RC_FAIL;
    }
    // Rough delay loop instead of vTaskDelay(10)
    for (volatile uint32_t i = 0; i < 100000; ++i) {
        // Do nothing - just waste CPU cycles
    }
    write_config.buf = block_data1;
    write_config.size = 1;
    rc = i2c_controller_write_blocking(i2c_id, &write_config);
    if (rc == I2C_OK) {
        LOG_INFO(LOG_MOD_GENERIC, "Master write success with status code:%d\n", rc);
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Master write failed with status code:%d\n", rc);

        return I2C_TEST_RC_FAIL;
    }

    LOG_INFO(LOG_MOD_GENERIC, "I2C controller read blocking started\n");

    rc = i2c_controller_read_blocking(i2c_id, &read_config);

    if (rc == I2C_OK) {
        LOG_INFO(LOG_MOD_GENERIC, "Blocking read success with status code: %d\n", rc);
        for (int i = 0; i < read_config.size; i++) {
            LOG_INFO(LOG_MOD_GENERIC, "Read byte [%d]: 0x%02X\n", i, read_config.buf[i]);
        }
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Blocking read failed with status code: %d\n", rc);

        return I2C_TEST_RC_FAIL;
    }

    return I2C_TEST_RC_OK;
}

/**
 * \brief	test multi byte write/read non-blocking of the selected I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_multi_byte_read_write_non_blocking(uint8_t *buffer, uint32_t size)
{
    i2c_status_en rc;

    i2c_disable(i2c_id);
    i2c_enable(i2c_id);
    i2c_register_callback(i2c_id, i2c_event_cb, NULL);
    xfer_set_reg.buf = buffer;
    xfer_set_reg.size = size;

    LOG_INFO(LOG_MOD_GENERIC, "I2C controller write non-blocking started\n");
    i2c_event_flag = 0;
    i2c_event_type = 0;
    rc = i2c_controller_write_non_blocking(i2c_id, &xfer_set_reg); /* single byte read nonblock */

     /* Wait until ISR sets flag */
    start_tick = xTaskGetTickCount();

    while (!i2c_event_flag) {
        if ((xTaskGetTickCount() - start_tick) > i2c_timeout_ticks) {
            LOG_ERROR(LOG_MOD_I2C_MST, "Timeout waiting for I2C event\n");

            return I2C_TEST_RC_FAIL;
        }
        vTaskDelay(1);
    }

    if (i2c_event_type == I2C_EVENT_ABORT) {
        LOG_ERROR(LOG_MOD_GENERIC, "Non-Blocking write failed due to NACK/invalid address\n");

        return I2C_TEST_RC_FAIL;
    } else if (i2c_event_type == I2C_EVENT_WRITE_COMPLETE) {
        LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking write success with event type: %d\n",\
            i2c_event_type);
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking write with event type: %d\n", i2c_event_type);
    }

    // Rough delay loop instead of vTaskDelay(10)
    for (volatile uint32_t i = 0; i < 100000; ++i) {
        // Do nothing - just waste CPU cycles
    }
    xfer_set_reg.buf = reg_addr;
    xfer_set_reg.size = 1;

    i2c_event_flag = 0;
    i2c_event_type = 0;
    rc = i2c_controller_write_non_blocking(i2c_id, &xfer_set_reg);

     /* Wait until ISR sets flag */
    start_tick = xTaskGetTickCount();

    while (!i2c_event_flag) {
        if ((xTaskGetTickCount() - start_tick) > i2c_timeout_ticks) {
            LOG_ERROR(LOG_MOD_I2C_MST, "Timeout waiting for I2C event\n");

            return I2C_TEST_RC_FAIL;
        }
        vTaskDelay(1);
    }

    if (i2c_event_type == I2C_EVENT_ABORT) {
        LOG_ERROR(LOG_MOD_GENERIC, "Non-Blocking write failed due to NACK/invalid address\n");

        return I2C_TEST_RC_FAIL;
    } else if (i2c_event_type == I2C_EVENT_WRITE_COMPLETE) {
        LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking write success with event type: %d\n",\
            i2c_event_type);
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking write with event type: %d\n", i2c_event_type);
    }

    LOG_INFO(LOG_MOD_GENERIC, "I2C controller read non-blocking started\n");
    i2c_event_flag = 0;
    i2c_event_type = 0;
    rc = i2c_controller_read_non_blocking(i2c_id, &read_non_block);

     /* Wait until ISR sets flag */
    start_tick = xTaskGetTickCount();

    while (!i2c_event_flag) {
        if ((xTaskGetTickCount() - start_tick) > i2c_timeout_ticks) {
            LOG_ERROR(LOG_MOD_I2C_MST, "Timeout waiting for I2C event\n");

            return I2C_TEST_RC_FAIL;
        }
        vTaskDelay(1);
    }

    if (i2c_event_type == I2C_EVENT_ABORT) {
        LOG_ERROR(LOG_MOD_GENERIC, "Non-Blocking read failed due to NACK/invalid address\n");

        return I2C_TEST_RC_FAIL;
    } else if (i2c_event_type == I2C_EVENT_READ_COMPLETE) {
        LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking read success with event type: %d\n",\
            i2c_event_type);
        for (int i = 0; i < read_non_block.size; i++) {
            LOG_INFO(LOG_MOD_GENERIC, "Read byte [%d]: 0x%02X\n", i, read_non_block.buf[i]);
        }
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking read with event type: %d\n", i2c_event_type);
    }

    return I2C_TEST_RC_OK;
}

/**
 * \brief	wrapper for multi byte write/read blocking of the selected I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_multi_byte_blocking(void)
{
    i2c_status_en rc;
    rc = I2C_OK;

    for (int i = 0; i < NUM_TEST_CASES; i++) {
        LOG_INFO(LOG_MOD_GENERIC, "\nRunning %s  Data Size : %d\n",\
            test_cases[i].name , test_cases[i].size);
        uint32_t result = i2c_test_multi_byte_read_write_blocking(\
            test_cases[i].data, test_cases[i].size);
        if (result == I2C_TEST_RC_OK) {
            LOG_INFO(LOG_MOD_GENERIC,"%s PASSED\n", test_cases[i].name);
        } else {
            LOG_INFO(LOG_MOD_GENERIC,"%s FAILED\n", test_cases[i].name);
            rc = result;
        }
    }

    if (rc !=I2C_OK) {
        return I2C_TEST_RC_FAIL;
    }

    return I2C_TEST_RC_OK;
}

/**
 * \brief	wrapper for multi byte write/read non-blocking of the selected I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_multi_byte_non_blocking(void)
{
    i2c_status_en rc;
    rc = I2C_OK;

    for (int i = 0; i < NUM_TEST_CASES; i++) {
        LOG_INFO(LOG_MOD_GENERIC, "Running %s  Data Size : %d\n",\
            test_cases[i].name , test_cases[i].size);
        uint32_t result = i2c_test_multi_byte_read_write_non_blocking(\
            test_cases[i].data, test_cases[i].size);
        if (result == I2C_TEST_RC_OK) {
            LOG_INFO(LOG_MOD_GENERIC,"%s PASSED\n", test_cases[i].name);
        } else {
            LOG_INFO(LOG_MOD_GENERIC,"%s FAILED\n", test_cases[i].name);
            rc = result;
        }
    }

    if (rc !=I2C_OK) {
        return I2C_TEST_RC_FAIL;
    }

    return I2C_TEST_RC_OK;
}

/**
 * \brief	Test I²C bus scan for the selected I²C instance
 * \return	I2C_TEST_RC_OK/FAIL
 */
uint32_t i2c_test_scan_bus(void)
{
    i2c_status_en rc;
    uint8_t dummy_data = 0x00;
    int found_devices = 0;
    i2c_blocking_config_t scan_write = {
        .buf        = &dummy_data,
        .size       = 1,
        .timeout    = 10,
        .send_stop  = true
    };

    LOG_INFO(LOG_MOD_GENERIC, "Starting I2C address scan on instance %d\n", i2c_id);

    for (uint8_t addr = 0x03; addr <= 0x77; addr++) {
        i2c_disable(i2c_id);
        i2c_controller_set_target_address(i2c_id, addr);
        i2c_enable(i2c_id);
        rc = i2c_controller_write_blocking(i2c_id, &scan_write);
        if (rc == I2C_OK) {
            LOG_INFO(LOG_MOD_GENERIC, "Device found at 0x%02X\n", addr);
            found_devices++;
        } else {
            LOG_DEBUG(LOG_MOD_GENERIC, "No response at 0x%02X\n", addr);
        }
    }

    LOG_INFO(LOG_MOD_GENERIC, "I2C address scan complete. %d devices found.\n", found_devices);

    if (found_devices == 0) {
        return I2C_TEST_RC_FAIL;
    }

    return I2C_TEST_RC_OK;
}

/**
 * \brief   Test I2C API behavior when passed invalid parameters.
 *
 * \details This test verifies that the I2C driver correctly handles or returns error
 *          codes when given invalid arguments. It checks all major API surfaces for
 *          parameter boundary conditions and invalid inputs.
 *
 * \return  I2C_TEST_RC_OK if all invalid parameter checks pass,
 *          otherwise I2C_TEST_RC_FAIL.
 */
uint32_t i2c_test_invalid_parameter(void)
{
    i2c_status_en rc;
    uint8_t dummy_data = 0x5A;
    uint32_t target = 0;
    i2c_blocking_config_t valid_xfer = {
        .buf = &dummy_data,
        .size = 1,
        .timeout = 10,
        .send_stop = true
    };
    i2c_blocking_config_t null_buf = {
        .buf = NULL,
        .size = 1,
        .timeout = 10,
        .send_stop = true
    };
    i2c_blocking_config_t zero_size = {
        .buf = &dummy_data,
        .size = 0,
        .timeout = 10,
        .send_stop = true
    };
    i2c_nonblocking_config_t valid_nonblocking = {
        .buf = &dummy_data,
        .size = 1,
        .send_stop = true
    };
    i2c_nonblocking_config_t null_buf_nonblocking = {
        .buf = NULL,
        .size = 1,
        .send_stop = true
    };
    i2c_nonblocking_config_t zero_size_nonblocking = {
        .buf = &dummy_data,
        .size = 0,
        .send_stop = true
    };

    /* NULL pointer in controller_set_config */
    rc = i2c_controller_set_config(I2C_TEST_VALID_INSTANCE, NULL);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_set_config() with NULL - failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* NULL pointer in controller_get_config */
    rc = i2c_controller_get_config(I2C_TEST_VALID_INSTANCE, NULL);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_get_config() with NULL - failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* Test: NULL transfer config */
    rc = i2c_controller_write_blocking(I2C_TEST_VALID_INSTANCE, NULL);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_write_blocking() with NULL config failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* Test: NULL buffer in config */
    rc = i2c_controller_write_blocking(I2C_TEST_VALID_INSTANCE, &null_buf);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_write_blocking() with NULL buf failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* Test: Zero transfer size */
    rc = i2c_controller_write_blocking(I2C_TEST_VALID_INSTANCE, &zero_size);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_write_blocking() with zero size failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* Blocking read API invalid tests */

    /* Test: NULL transfer config */
    rc = i2c_controller_read_blocking(I2C_TEST_VALID_INSTANCE, NULL);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_read_blocking() with NULL config failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* Test: NULL buffer in config */
    rc = i2c_controller_read_blocking(I2C_TEST_VALID_INSTANCE, &null_buf);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_read_blocking() with NULL buf failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* Test: Zero transfer size */
    rc = i2c_controller_read_blocking(I2C_TEST_VALID_INSTANCE, &zero_size);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_read_blocking() with zero size failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* Non-blocking write API invalid tests */

    /* Test: NULL transfer config */
    rc = i2c_controller_write_non_blocking(I2C_TEST_VALID_INSTANCE, NULL);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_write_non_blocking() with NULL cfg failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* Test: NULL buffer in config */
    rc = i2c_controller_write_non_blocking(I2C_TEST_VALID_INSTANCE, &null_buf_nonblocking);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_write_non_blocking() with NULL buf failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* Test: Zero transfer size */
    rc = i2c_controller_write_non_blocking(I2C_TEST_VALID_INSTANCE, &zero_size_nonblocking);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_write_non_blocking() with zero size failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* Non-blocking read API invalid tests */

    /* Test: NULL transfer config */
    rc = i2c_controller_read_non_blocking(I2C_TEST_VALID_INSTANCE, NULL);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_read_non_blocking() with NULL cfg failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* Test: NULL buffer in config */
    rc = i2c_controller_read_non_blocking(I2C_TEST_VALID_INSTANCE, &null_buf_nonblocking);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_read_non_blocking() with NULL buf - failed\n");

        return I2C_TEST_RC_FAIL;
    }

    /* Test: Zero transfer size */
    rc = i2c_controller_read_non_blocking(I2C_TEST_VALID_INSTANCE, &zero_size_nonblocking);
    if (rc != I2C_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_I2C_MST, "i2c_controller_read_non_blocking() with zero size - failed\n");

        return I2C_TEST_RC_FAIL;
    }

    return I2C_TEST_RC_OK;
}
