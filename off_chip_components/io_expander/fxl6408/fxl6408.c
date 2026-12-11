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
* \file    fxl6408.c
*
* \brief   This file contains API and local functions of the fxl6408 driver.
*
*/

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "fxl6408.h"

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/
/*
* FXL6408 Register definitions
* Datasheet: https://www.onsemi.com/pdf/datasheet/fxl6408-d.pdf
*/
enum
{
    FXL6408_DEVICE_ID_CTRL = 0x01,
    FXL6408_IO_DIR = 0x03,
    FXL6408_OUTPUT_STATE = 0x05,
    FXL6408_OUTPUT_HIGHZ = 0x07,
    FXL6408_INPUT_DF_STATE = 0x09,
    FXL6408_PULL_ENABLE = 0x0B,
    FXL6408_PULL_DOWN_UP = 0x0D,
    FXL6408_INPUT_STATUS = 0x0F,
    FXL6408_INT_MASK = 0x11,
    FXL6408_INT_STATUS = 0x13,
} I2C_EXP_REG_FXL6408;

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

 /**
  * \brief Set GPIO output for FXL6408 expander
  *
  * \param i2c_expander_configs Configuration structure
  * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
  */
io_exp_status_en i2c_exp_gpio_output_set_fxl6408(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint32_t value = io_exp_configs->value;
    uint8_t gpio_mask = (1 << gpio_id);

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Step 1: Set IO direction to output (1 = output, 0 = input) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, FXL6408_IO_DIR, gpio_mask, gpio_mask, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set FXL6408 IO direction\n");
        return IO_EXP_ERROR;
    }

    /** Step 2: Set output state (1 = high, 0 = low) */
    uint8_t output_value = value ? gpio_mask : 0;
    if (io_expander_set_reg(io_exp_configs->i2c_instance, FXL6408_OUTPUT_STATE, gpio_mask, output_value, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set FXL6408 output state\n");
        return IO_EXP_ERROR;
    }

    /** Step 3: Enable output (0 = enable output, 1 = high-Z) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, FXL6408_OUTPUT_HIGHZ, gpio_mask, 0, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to enable FXL6408 output\n");
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * \brief Get GPIO input for FXL6408 expander
 *
 * This function reads the input status of a specific GPIO pin on the FXL6408 expander.
 * The function configures the specified GPIO as input and reads its current state.
 *
 * \param i2c_expander_configs Configuration structure containing:
 *                            - i2c_instance: I2C instance to use
 *                            - exp_slv_addr: FXL6408 I2C slave address
 *                            - gpio_id: GPIO pin number (0-7)
 *                            - value: (output) Will contain the read value (0 or 1)
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_input_get_fxl6408(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint8_t gpio_mask = (1 << gpio_id);
    uint8_t input_status = 0;

    /* Validate input parameters */
    if (io_exp_configs == NULL) {
        LOG_ERROR(LOG_MOD_I2C_MST, "FXL6408: Invalid configuration pointer\n");
        return IO_EXP_ERROR_INVALID_PARAM;
    }

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Step 1: Set IO direction to input (0 = input, 1 = output) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, FXL6408_IO_DIR, gpio_mask, 0, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "FXL6408: Failed to set IO direction to input\n");
        return IO_EXP_ERROR;
    }

    /** Step 2: Read input status register */
    if (io_expander_get_reg(io_exp_configs->i2c_instance, FXL6408_INPUT_STATUS, &input_status, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "FXL6408: Failed to read input status\n");
        return IO_EXP_ERROR;
    }

    /** Step 3: Extract the specific GPIO bit and store in value field */
    io_exp_configs->value = (input_status & gpio_mask) ? 1 : 0;

    LOG_DEBUG(LOG_MOD_I2C_MST, "FXL6408: GPIO%d input value = %d (status=0x%02X)\n",
              gpio_id, io_exp_configs->value, input_status);

    return IO_EXP_OK;
}

/**
 * \brief Get GPIO output state for FXL6408 expander
 *
 * This function reads the current output state of a specific GPIO pin on the FXL6408 expander.
 * The function reads from the OUTPUT_STATE register to get the configured output value.
 *
 * \param io_exp_configs Configuration structure containing:
 *                            - i2c_instance: I2C instance to use
 *                            - exp_slv_addr: FXL6408 I2C slave address
 *                            - gpio_id: GPIO pin number (0-7)
 *                            - value: (output) Will contain the output state (0 or 1)
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_get_fxl6408(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint8_t gpio_mask = (1 << gpio_id);
    uint8_t output_state = 0;

    /* Validate input parameters */
    if (io_exp_configs == NULL) {
        LOG_ERROR(LOG_MOD_I2C_MST, "FXL6408: Invalid configuration pointer\n");
        return IO_EXP_ERROR_INVALID_PARAM;
    }

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Read output state register */
    if (io_expander_get_reg(io_exp_configs->i2c_instance, FXL6408_OUTPUT_STATE, &output_state, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "FXL6408: Failed to read output state\n");
        return IO_EXP_ERROR;
    }

    /** Extract the specific GPIO bit and store in value field */
    io_exp_configs->value = (output_state & gpio_mask) ? 1 : 0;

    LOG_DEBUG(LOG_MOD_I2C_MST, "FXL6408: GPIO%d output state = %d (register=0x%02X)\n",
              gpio_id, io_exp_configs->value, output_state);

    return IO_EXP_OK;
}

/**
 * \brief Enable GPIO interrupt for FXL6408 expander
 *
 * This function enables interrupt for a specific GPIO pin on the FXL6408 expander.
 * It configures the GPIO as input and enables interrupt by clearing the corresponding
 * bit in the interrupt mask register.
 *
 * \param io_exp_configs Configuration structure containing:
 *                            - i2c_instance: I2C instance to use
 *                            - exp_slv_addr: FXL6408 I2C slave address
 *                            - gpio_id: GPIO pin number (0-7)
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_interrupt_enable_fxl6408(io_exp_configs *io_exp_configs)
{
    uint32_t gpio_id;
    uint8_t gpio_mask;
    uint32_t i2c_addr;

    if (!io_exp_configs) {
        LOG_ERROR(LOG_MOD_GENERIC, "FXL6408: Invalid configuration pointer\n");
        return IO_EXP_ERROR_INVALID_PARAM;
    }

    gpio_id = io_exp_configs->gpio_id;
    i2c_addr = io_exp_configs->exp_slv_addr;

    if (gpio_id > MAX_GPIO_ID) {
        LOG_ERROR(LOG_MOD_GENERIC, "FXL6408: Invalid GPIO ID %d (must be 0-7)\n", gpio_id);
        return IO_EXP_ERROR_INVALID_PARAM;
    }

    gpio_mask = (1 << gpio_id);

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Configure GPIO as input (required for interrupt) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, FXL6408_IO_DIR, gpio_mask, 0, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "FXL6408: Failed to configure GPIO%d as input\n", gpio_id);
        return IO_EXP_ERROR;
    }

    /** Enable interrupt by clearing the mask bit (0 = interrupt enabled) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, FXL6408_INT_MASK, gpio_mask, 0, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "FXL6408: Failed to enable interrupt for GPIO%d\n", gpio_id);
        return IO_EXP_ERROR;
    }

    LOG_INFO(LOG_MOD_GENERIC, "FXL6408: GPIO%d interrupt enabled successfully\n", gpio_id);

    return IO_EXP_OK;
}

/**
 * \brief Disable GPIO interrupt for FXL6408 expander
 *
 * This function disables interrupt for a specific GPIO pin on the FXL6408 expander.
 * It disables interrupt by setting the corresponding bit in the interrupt mask register.
 *
 * \param io_exp_configs Configuration structure containing:
 *                            - i2c_instance: I2C instance to use
 *                            - exp_slv_addr: FXL6408 I2C slave address
 *                            - gpio_id: GPIO pin number (0-7)
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_interrupt_disable_fxl6408(io_exp_configs *io_exp_configs)
{
    uint32_t gpio_id;
    uint8_t gpio_mask;
    uint32_t i2c_addr;

    if (!io_exp_configs) {
        LOG_ERROR(LOG_MOD_GENERIC, "FXL6408: Invalid configuration pointer\n");
        return IO_EXP_ERROR_INVALID_PARAM;
    }

    gpio_id = io_exp_configs->gpio_id;
    i2c_addr = io_exp_configs->exp_slv_addr;

    if (gpio_id > MAX_GPIO_ID) {
        LOG_ERROR(LOG_MOD_GENERIC, "FXL6408: Invalid GPIO ID %d (must be 0-7)\n", gpio_id);
        return IO_EXP_ERROR_INVALID_PARAM;
    }

    gpio_mask = (1 << gpio_id);

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Disable interrupt by setting the mask bit (1 = interrupt disabled) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, FXL6408_INT_MASK, gpio_mask, gpio_mask, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "FXL6408: Failed to disable interrupt for GPIO%d\n", gpio_id);
        return IO_EXP_ERROR;
    }

    LOG_INFO(LOG_MOD_GENERIC, "FXL6408: GPIO%d interrupt disabled successfully\n", gpio_id);

    return IO_EXP_OK;
}
