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
* \file    pi4ioe5v6416.c
*
* \brief   This file contains API and local functions of the pi4ioe5v6416 driver.
*
*/

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "pi4ioe5v6416.h"
#include "io_expander.h"

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/
/*
* PI4IOE5V6416 Register definitions
* Datasheet: https://www.diodes.com/assets/Datasheets/PI4IOE5V6416.pdf
*/
enum
{
    REG_PI4IOE5V6416_INPUT_DATA_P0 = 0,
    REG_PI4IOE5V6416_INPUT_DATA_P1,
    REG_PI4IOE5V6416_OUTPUT_DATA_P0,
    REG_PI4IOE5V6416_OUTPUT_DATA_P1,
    REG_PI4IOE5V6416_POLARITY_INV_P0,
    REG_PI4IOE5V6416_POLARITY_INV_P1,
    REG_PI4IOE5V6416_DIRECT_P0,
    REG_PI4IOE5V6416_DIRECT_P1,
    REG_PI4IOE5V6416_INPUT_LATCH_P0 = 0x44,
    REG_PI4IOE5V6416_INPUT_LATCH_P1 = 0x45,
    REG_PI4IOE5V6416_PUPD_ENABLE_P0 = 0x46,
    REG_PI4IOE5V6416_PUPD_ENABLE_P1 = 0x47,
    REG_PI4IOE5V6416_PUPD_P0 = 0x48,
    REG_PI4IOE5V6416_PUPD_P1 = 0x49,
    REG_PI4IOE5V6416_INTERRUPT_MASK_P0 = 0x4A,
    REG_PI4IOE5V6416_INTERRUPT_MASK_P1 = 0x4B,
    REG_PI4IOE5V6416_INTERRUPT_STATUS_P0 = 0x4C,
    REG_PI4IOE5V6416_INTERRUPT_STATUS_P1 = 0x4D,
} I2C_EXP_REG_PI4IOE5V6416;

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
 * \brief Set GPIO output for PI4IOE5V6416 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_set_pi4ioe5v6416(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint32_t value = io_exp_configs->value;
    uint32_t port = io_exp_configs->port;
    uint8_t gpio_mask = (1 << gpio_id);
    uint8_t direction_reg, output_reg;

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Determine register addresses based on port */
    direction_reg = (port) ? REG_PI4IOE5V6416_DIRECT_P1 : REG_PI4IOE5V6416_DIRECT_P0;
    output_reg = (port) ? REG_PI4IOE5V6416_OUTPUT_DATA_P1 : REG_PI4IOE5V6416_OUTPUT_DATA_P0;

    /** Step 1: Set IO direction to output (0 = output, 1 = input for PI4IOE5V6416) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, direction_reg, gpio_mask, 0, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set PI4IOE5V6416 IO direction\n");
        return IO_EXP_ERROR;
    }

    /** Step 2: Set output state (1 = high, 0 = low) */
    uint8_t output_value = value ? gpio_mask : 0;
    if (io_expander_set_reg(io_exp_configs->i2c_instance, output_reg, gpio_mask, output_value, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set PI4IOE5V6416 output state\n");
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * \brief Set GPIO Input for PI4IOE5V6416 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_input_set_pi4ioe5v6416(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint32_t value = io_exp_configs->value;
    uint32_t port = io_exp_configs->port;
    uint8_t direction_reg;
    uint8_t gpio_mask = (1 << gpio_id);

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Determine register addresses based on port */
    direction_reg = (port) ? REG_PI4IOE5V6416_DIRECT_P1 : REG_PI4IOE5V6416_DIRECT_P0;

    /** Step 1: Set IO direction to output (0 = output, 1 = input for PI4IOE5V6416) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, direction_reg, gpio_mask, gpio_mask, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set PI4IOE5V6416 IO direction\n");
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * \brief Get GPIO output for PI4IOE5V6416 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_get_pi4ioe5v6416(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint32_t value = io_exp_configs->value;
    uint32_t port = io_exp_configs->port;
    uint8_t gpio_mask = (1 << gpio_id);
    uint8_t direction_reg, output_reg;

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Determine register addresses based on port */
    direction_reg = (port) ? REG_PI4IOE5V6416_DIRECT_P1 : REG_PI4IOE5V6416_DIRECT_P0;
    output_reg = (port) ? REG_PI4IOE5V6416_OUTPUT_DATA_P1 : REG_PI4IOE5V6416_OUTPUT_DATA_P0;

    /** Step 1: Set IO direction to output (0 = output, 1 = input for PI4IOE5V6416) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, direction_reg, gpio_mask, 0, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set PI4IOE5V6416 IO direction\n");
        return IO_EXP_ERROR;
    }

    /** Step 2: Set output state (1 = high, 0 = low) */
    uint8_t output_value = value ? gpio_mask : 0;
    if (io_expander_set_reg(io_exp_configs->i2c_instance, output_reg, gpio_mask, output_value, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set PI4IOE5V6416 output state\n");
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * \brief Get GPIO input for PI4IOE5V6416 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_input_get_pi4ioe5v6416(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint32_t value = io_exp_configs->value;
    uint32_t port = io_exp_configs->port;
    uint8_t gpio_mask = (1 << gpio_id);
    uint8_t direction_reg, output_reg;

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Determine register addresses based on port */
    direction_reg = (port) ? REG_PI4IOE5V6416_DIRECT_P1 : REG_PI4IOE5V6416_DIRECT_P0;
    output_reg = (port) ? REG_PI4IOE5V6416_OUTPUT_DATA_P1 : REG_PI4IOE5V6416_OUTPUT_DATA_P0;

    /** Step 1: Set IO direction to output (0 = output, 1 = input for PI4IOE5V6416) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, direction_reg, gpio_mask, 0, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set PI4IOE5V6416 IO direction\n");
        return IO_EXP_ERROR;
    }

    /** Step 2: Set output state (1 = high, 0 = low) */
    uint8_t output_value = value ? gpio_mask : 0;
    if (io_expander_set_reg(io_exp_configs->i2c_instance, output_reg, gpio_mask, output_value, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set PI4IOE5V6416 output state\n");
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * \brief Set GPIO Interrupt for PI4IOE5V6416 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_interrupt_set_pi4ioe5v6416(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint32_t value = io_exp_configs->value;
    uint32_t port = io_exp_configs->port;
    uint8_t gpio_mask = (1 << gpio_id);
    uint8_t direction_reg, output_reg;

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Determine register addresses based on port */
    direction_reg = (port) ? REG_PI4IOE5V6416_INTERRUPT_MASK_P1 : REG_PI4IOE5V6416_INTERRUPT_MASK_P0;

    /** Step 1: Set IO direction to output (0 = output, 1 = input for PI4IOE5V6416) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, direction_reg, gpio_mask, 0, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set PI4IOE5V6416 IO direction\n");
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * \brief Get GPIO Interrupt for PI4IOE5V6416 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_interrupt_get_pi4ioe5v6416(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t value = io_exp_configs->value;
    uint8_t status_reg;

    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint32_t port    = io_exp_configs->port;
    uint8_t  int_status;
    uint8_t  int_status_reg;

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /** Determine register addresses based on port */
    status_reg = (port) ? REG_PI4IOE5V6416_INTERRUPT_STATUS_P1 : REG_PI4IOE5V6416_INTERRUPT_STATUS_P0;

    /** Step 1: Set IO direction to output (0 = output, 1 = input for PI4IOE5V6416) */
    if (io_expander_get_reg(io_exp_configs->i2c_instance, int_status_reg, &int_status, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set PI4IOE5V6416 IO direction\n");
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}