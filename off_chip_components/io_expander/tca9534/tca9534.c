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
* \file    tca9534.c
*
* \brief   This file contains API and local functions of the tca9534 driver.
*
*/

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "tca9534.h"
/*******************************************************************************
*                              Type Definitions
*******************************************************************************/
enum
{
    TCA9534_REG_INPUT_DATA = 0,
    TCA9534_REG_OUTPUT_DATA,
    TCA9534_REG_POLARITY_INV,
    TCA9534_REG_DIRECT,
} I2C_EXP_REG_TCA9534;

/*******************************************************************************
*                              Function Declarations
*******************************************************************************/

/**
 * \brief Set GPIO output for TCA9534 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_set_tca9534(io_exp_configs *io_exp_configs)
 {
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint8_t value = io_exp_configs->value;
    uint8_t gpio_mask = (1 << gpio_id);

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    /* Step 1: Set IO direction to output (1 = output, 0 = input) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, TCA9534_REG_DIRECT, gpio_mask, gpio_mask, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set TCA9534 IO direction\n");
        return IO_EXP_ERROR;
    }

    /* Step 2: Set output data (1 = high, 0 = low) */
    if (io_expander_set_reg(io_exp_configs->i2c_instance, TCA9534_REG_OUTPUT_DATA, gpio_mask, value, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to set TCA9534 output data\n");
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * \brief Get GPIO output for TCA9534 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_output_get_tca9534(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint8_t value = io_exp_configs->value;
    uint8_t gpio_mask = (1 << gpio_id);

    /** Initialize and configure I2C */
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    if (io_expander_get_reg(io_exp_configs->i2c_instance, TCA9534_REG_OUTPUT_DATA, &value, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to get TCA9534 output data\n");
        return IO_EXP_ERROR;
    }

    return IO_EXP_OK;
}

/**
 * \brief Get GPIO input for TCA9534 expander
 *
 * \param io_exp_configs Configuration structure
 * \return io_exp_status_en IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en i2c_exp_gpio_input_get_tca9534(io_exp_configs *io_exp_configs)
{
    uint32_t i2c_addr = io_exp_configs->exp_slv_addr;
    uint32_t gpio_id = io_exp_configs->gpio_id;
    uint8_t value = io_exp_configs->value;
    uint8_t gpio_mask = (1 << gpio_id);
    if (io_expander_bus_init(io_exp_configs->i2c_instance) != IO_EXP_OK) {
        return IO_EXP_ERROR_NOT_INITIALIZED;
    }

    if (io_expander_get_reg(io_exp_configs->i2c_instance, TCA9534_REG_INPUT_DATA, &value, DEVICE_NAME) != IO_EXP_OK) {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to get TCA9534 input data\n");
        return IO_EXP_ERROR;
    }

    io_exp_configs->value = (value & gpio_mask) ? 1 : 0;

    return IO_EXP_OK;
}
