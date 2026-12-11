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
 * @file	io_expander_helper.c
 *
 * @brief	Helper functions for IO expander
 *
 *
 * @details
 */

/****************************** Include files ********************************/

#include "io_expander_helper.h"

/**************************Function definitions **********************************/

/**
 * \brief Common helper function to set IO expander register with mask
 *
 * \param i2c_instance I2C instance
 * \param reg Register address
 * \param mask Bit mask
 * \param value Value to set
 * \param device_name Device name for error logging (optional, can be NULL)
 * \return int32_t IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en io_expander_set_reg(i2c_instance_en i2c_instance, uint8_t reg, uint8_t mask, uint8_t value, const char *device_name)
{
    i2c_status_en ret;
    uint8_t reg_value = 0;
    const char *dev_name = device_name ? device_name : "IO_EXPANDER";

    /* Local write/read configs and buffers */
    uint8_t wr_buf[2] = {0};
    i2c_blocking_config_t wr = {
        .buf = wr_buf,
        .size = 1,
        .timeout = 10,
        .send_stop = true,
    };
    uint8_t rd_buf[1] = {0};
    i2c_blocking_config_t rd = {
        .buf = rd_buf,
        .size = 1,
        .timeout = 100,
        .send_stop = true,
    };

    /** Read current register value */
    wr_buf[0] = reg;
    wr.size = 1;
    if ((ret = i2c_controller_write_blocking(i2c_instance, &wr)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s register read write failed: %d\n", dev_name, ret);
        return IO_EXP_ERROR_I2C_FAIL;
    }

    rd.size = 1;
    if ((ret = i2c_controller_read_blocking(i2c_instance, &rd)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s register read failed: %d\n", dev_name, ret);
        return IO_EXP_ERROR_I2C_FAIL;
    }

    reg_value = rd_buf[0];

    /** Modify register value */
    reg_value &= ~mask;
    reg_value |= (value & mask);

    /** Write back modified value */
    wr_buf[0] = reg;
    wr_buf[1] = reg_value;
    wr.size = 2;

    if ((ret = i2c_controller_write_blocking(i2c_instance, &wr)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s register write failed: %d\n", dev_name, ret);
        return IO_EXP_ERROR_I2C_FAIL;
    }

    return IO_EXP_OK;
}

/**
 * \brief Common helper function to get IO expander register value
 *
 * \param i2c_instance I2C instance
 * \param reg Register address
 * \param reg_value Pointer to store the read register value
 * \param device_name Device name for error logging (optional, can be NULL)
 * \return int32_t IO_EXP_OK on success, IO_EXP_ERROR on failure
 */
io_exp_status_en io_expander_get_reg(i2c_instance_en i2c_instance, uint8_t reg, uint8_t *reg_value, const char *device_name)
{
    i2c_status_en ret;
    const char *dev_name = device_name ? device_name : "IO_EXPANDER";

    /* Validate input parameters */
    if (reg_value == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s invalid parameter: reg_value is NULL\n", dev_name);
        return IO_EXP_ERROR_INVALID_PARAM;
    }

    /* Local write/read configs and buffers */
    uint8_t wr_buf[1] = {0};
    i2c_blocking_config_t wr = {
        .buf = wr_buf,
        .size = 1,
        .timeout = 10,
        .send_stop = true,
    };
    uint8_t rd_buf[1] = {0};
    i2c_blocking_config_t rd = {
        .buf = rd_buf,
        .size = 1,
        .timeout = 100,
        .send_stop = true,
    };

    /** Write register address */
    wr_buf[0] = reg;
    wr.size = 1;
    if ((ret = i2c_controller_write_blocking(i2c_instance, &wr)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s register address write failed: %d\n", dev_name, ret);
        return IO_EXP_ERROR_I2C_FAIL;
    }

    /** Read register value */
    rd.size = 1;
    if ((ret = i2c_controller_read_blocking(i2c_instance, &rd)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s register read failed: %d\n", dev_name, ret);
        return IO_EXP_ERROR_I2C_FAIL;
    }

    /* Return the read value */
    *reg_value = rd_buf[0];

    return IO_EXP_OK;
}
