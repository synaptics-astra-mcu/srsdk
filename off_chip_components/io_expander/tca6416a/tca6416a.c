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
* \file    tca6416a.c
*
* \brief   This file contains API and local functions of the TCA6416A driver.
*
*/

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "tca6416a.h"

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/
/*
* TCA6416A Register definitions
* 16-bit I/O expander - TCA6416A datasheet register map
* https://www.ti.com/lit/ds/symlink/tca6416a.pdf
*/
enum
{
    REG_TCA6416A_INPUT_PORT_0 = 0x00,
    REG_TCA6416A_INPUT_PORT_1 = 0x01,
    REG_TCA6416A_OUTPUT_PORT_0 = 0x02,
    REG_TCA6416A_OUTPUT_PORT_1 = 0x03,
    REG_TCA6416A_POLARITY_INV_PORT_0 = 0x04,
    REG_TCA6416A_POLARITY_INV_PORT_1 = 0x05,
    REG_TCA6416A_CONFIG_PORT_0 = 0x06,
    REG_TCA6416A_CONFIG_PORT_1 = 0x07,
} I2C_EXP_REG_TCA6416A;


/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
 * \brief Set GPIO output for TCA6416A expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_set_tca6416a(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint32_t value = io_exp_configs->value;
    uint32_t port = io_exp_configs->port;
    uint8_t gpio_mask = (1 << gpio_id);
    uint8_t config_reg, output_reg;

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Determine register addresses based on port */
    config_reg = (port) ? REG_TCA6416A_CONFIG_PORT_1 : REG_TCA6416A_CONFIG_PORT_0;
    output_reg = (port) ? REG_TCA6416A_OUTPUT_PORT_1 : REG_TCA6416A_OUTPUT_PORT_0;

    /** Step 1: Set IO direction to output (0 = output, 1 = input for TCA6416A) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, config_reg, gpio_mask, 0, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set TCA6416A IO direction\n");
        return IO_EXP_ERROR;
    }

    /** Step 2: Set output state (1 = high, 0 = low) */
    uint8_t output_value = value ? gpio_mask : 0;
    if (io_expander_set_reg(io_exp_configs->i2c_instance, output_reg, gpio_mask, output_value, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set TCA6416A output state\n");
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * \brief Get GPIO input for TCA6416A expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_input_get_tca6416a(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint32_t port = io_exp_configs->port;
    uint8_t gpio_mask = (1 << gpio_id);
    uint8_t input_reg;

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Determine register addresses based on port */
    input_reg = (port) ? REG_TCA6416A_INPUT_PORT_1 : REG_TCA6416A_INPUT_PORT_0;

    /** Step 1: Read input register */
    if (io_expander_get_reg(io_exp_configs->i2c_instance, input_reg, &gpio_mask, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to read TCA6416A input register\n");
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * \brief Get GPIO output for TCA6416A expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_get_tca6416a(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint32_t port = io_exp_configs->port;
    uint8_t gpio_mask = (1 << gpio_id);
    uint8_t output_reg;

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Determine register addresses based on port */
    output_reg = (port) ? REG_TCA6416A_OUTPUT_PORT_1 : REG_TCA6416A_OUTPUT_PORT_0;

    /** Step 1: Read output register */
    if (io_expander_get_reg(io_exp_configs->i2c_instance, output_reg, &gpio_mask, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to read TCA6416A output register\n");
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}