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
 * @file io_expander.c
 *
 * @brief
 *
 * @details
 */

//****************************** Include files *********************************


#include "syna_device.h"
#include "io_expander.h"
#include "i2c.h"
#include "logger.h"

//************************ types s*************************

enum
{
    TCA9534_REG_INPUT_DATA = 0,
    TCA9534_REG_OUTPUT_DATA,
    TCA9534_REG_POLARITY_INV,
    TCA9534_REG_DIRECT,
} I2C_EXP_REG_TCA9534;


/*
* Datasheet https://www.diodes.com/assets/Datasheets/PI4IOE5V6416.pdf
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
} I2C_EXP_REG_PI4IOE5V6416;

extern i2c_controller_config_t i2c_c_config;

/* Controller Configuration */
i2c_controller_config_t i2c_c_config =
{
    .ten_bit_addr               = false,
    .speed                      = I2C_SPEED_FAST,
    .enable_bus_clear           = false,
    .clear_stuck_sda            = false,
    .scl_stuck_timeout_ms       = 1,
    .sda_stuck_timeout_ms       = 1
};


/* Write buffer for blocking write */
uint8_t data[8] = {};
static i2c_blocking_config_t config =
{
    .buf         = data,
    .size        = sizeof(data),
    .timeout  = 10,
    .send_stop   = true,
};

/* Read buffer for blocking read */
uint8_t read_buf[8] = {};
static i2c_blocking_config_t read_config =
{
    .buf        = read_buf,
    .size       = sizeof(read_buf),
    .timeout = 100,
    .send_stop  = true,
};

/**
* @brief  Set 1 of the 8 bit GPIO
*
* @param   i2c_addr  I2C address
* @param   gpio_id
* @param   value    0 or 1
*/
int32_t i2c_exp_gpio_output_set_pi4ioe5v6416(i2c_expander_configs *i2c_expander_configs)
{
    uint32_t i2c_addr = IO_EXPANDER_SLV_ADDR;
    uint32_t gpio_id = i2c_expander_configs->gpio_id;
    uint32_t value = i2c_expander_configs->value;
    uint32_t port = i2c_expander_configs->port;
    uint8_t wbuf[8];
    uint8_t rbuf[8];
    uint8_t direct;
    uint8_t output_data;

    i2c_status_en ret;
    uint32_t addr = 0;
    if ((ret = i2c_init(board_get_i2c_instance())) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Failed to init I2C Master 0\n");
    }
    i2c_disable(board_get_i2c_instance());
    i2c_controller_set_config(board_get_i2c_instance(), &i2c_c_config);
    /* Set target addresses */
    i2c_controller_set_target_address(board_get_i2c_instance(), i2c_addr);
    if (i2c_controller_get_target_address(board_get_i2c_instance(), &i2c_addr) == I2C_OK) {
    /* Print it in hexadecimal (most common for I2C addresses) */
    LOG_INFO(LOG_MOD_GENERIC, "Controller target address: 0x%02X\n", i2c_addr);
    }
    else {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to get I2C target address\n");
    }
    i2c_enable(board_get_i2c_instance());
    /* read direction */
    data[0] = (port) ? REG_PI4IOE5V6416_DIRECT_P1 : REG_PI4IOE5V6416_DIRECT_P0;
    /* write register to read address */
    config.size = 1;
    if ((ret = i2c_controller_write_blocking(board_get_i2c_instance(), &config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Master write failed: %d\n",ret);
    }
    read_config.size = 1;

    /* Blocking Read */
    if ((ret = i2c_controller_read_blocking(board_get_i2c_instance(), &read_config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Blocking read failed: %d\n", ret);
    }

    direct = read_buf[0];

    /* set direction to output */
    direct &= ~(1 << gpio_id);
    data[0] = (port) ? REG_PI4IOE5V6416_DIRECT_P1 : REG_PI4IOE5V6416_DIRECT_P0;
    data[1] = direct;

    config.size = 2;

    /* Blocking Write */
    if ((ret = i2c_controller_write_blocking(board_get_i2c_instance(), &config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Master write failed %d\n", ret);
    }

    /* read output data */
    data[0] = (port) ? REG_PI4IOE5V6416_OUTPUT_DATA_P1 : REG_PI4IOE5V6416_OUTPUT_DATA_P0;
    config.size = 1;

    /* Blocking Write */
    if ((ret = i2c_controller_write_blocking(board_get_i2c_instance(), &config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Master write failed: %d\n", ret);
    }

    /* write register to read address */
    read_config.size = 1;

    /* Blocking Read */
    if ((ret = i2c_controller_read_blocking(board_get_i2c_instance(), &read_config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Blocking read failed: %d\n", ret);
    }
    output_data = read_buf[0];

    /* set output data */
    if (value)
        output_data |= (1 << gpio_id);
    else
        output_data &= ~(1 << gpio_id);

    data[0] = (port) ? REG_PI4IOE5V6416_OUTPUT_DATA_P1 : REG_PI4IOE5V6416_OUTPUT_DATA_P0;
    data[1] = output_data;

    /* write register to read address */
    config.size = 2;

    /* Blocking Write */
    if ((ret = i2c_controller_write_blocking(board_get_i2c_instance(), &config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Master write failed: %d \n",ret);
    }
    return ARM_DRIVER_OK;
}

/**
 * @brief	Set 1 of the 8 bit GPIO
 *
 * @param   i2c_addr	I2C address
 * @param   gpio_id
 * @param   value		0 or 1
 */
int32_t i2c_exp_gpio_output_set_tca9534(i2c_expander_configs *i2c_expander_configs)
{
    uint32_t i2c_addr = IO_EXPANDER_SLV_ADDR;
    uint32_t gpio_id = i2c_expander_configs->gpio_id;
    uint32_t value = i2c_expander_configs->value;
    uint8_t wbuf[8];
    uint8_t rbuf[8];
    uint8_t direct;

    uint8_t output_data;
    i2c_status_en ret;
    uint32_t addr = 0;

    if ((ret = i2c_init(board_get_i2c_instance())) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to init I2C Master 0\n");
    }
    i2c_disable(board_get_i2c_instance());

    /* Controller Configuration */
    LOG_INFO(LOG_MOD_GENERIC, "Configuring controller...\n");
    i2c_controller_set_config(board_get_i2c_instance(), &i2c_c_config);

    /* Set target addresses */
    i2c_controller_set_target_address(board_get_i2c_instance(), i2c_addr);
    if (i2c_controller_get_target_address(board_get_i2c_instance(), &i2c_addr) == I2C_OK) {
    /* Print it in hexadecimal (most common for I2C addresses) */
    LOG_INFO(LOG_MOD_GENERIC, "Controller target address: 0x%02X\n", i2c_addr);
    }
    else {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to get I2C target address\n");
    }

    /* Enable interfaces */
    i2c_enable(board_get_i2c_instance());

    /* Blocking Write */
    data[0] = TCA9534_REG_OUTPUT_DATA;

    config.size = 1;
    if ((ret = i2c_controller_write_blocking(board_get_i2c_instance(), &config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Master write failed: %d\n", ret);
    }

    /* Blocking Read */
    read_config.size = 1;
    if ((ret = i2c_controller_read_blocking(board_get_i2c_instance(), &read_config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Blocking read failed: %d\n", ret);
    }
    output_data = read_buf[0];
    /* set output data */
    if (value)
        output_data |= (1 << gpio_id);
    else
        output_data &= ~(1 << gpio_id);

    data[0] = TCA9534_REG_OUTPUT_DATA;
    data[1] = output_data;

    config.size = 2;
    if ((ret = i2c_controller_write_blocking(board_get_i2c_instance(), &config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Master write failed: %d\n", ret);
    }

    /* Blocking Write */
    data[0] = TCA9534_REG_DIRECT;

    config.size = 1;
    if ((ret = i2c_controller_write_blocking(board_get_i2c_instance(), &config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Master write failed: %d\n", ret);
    }

    /* Blocking Read */
    read_config.size = 1;

    if ((ret = i2c_controller_read_blocking(board_get_i2c_instance(), &read_config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Blocking read failed: %d\n", ret);
    }

    direct = read_buf[0];
    direct &= ~(1 << gpio_id);

    data[0] = TCA9534_REG_DIRECT;
    data[1] = direct;


    config.size = 2;
    if ((ret = i2c_controller_write_blocking(board_get_i2c_instance(), &config)) != I2C_OK)
    {
        LOG_ERROR(LOG_MOD_I2C_MST, "Master write failed: %d\n", ret);
    }
    return ARM_DRIVER_OK;
}

uint32_t i2c_exp_gpio_output_set(i2c_expander_configs *i2c_exp_cfg)
{
#if CONFIG_BOARD_SR110_RDK
	/* This should be moved to I2C vendor based
	check in future for better scalabality */
	// i2c pins from expander
	if(i2c_exp_gpio_output_set_pi4ioe5v6416(i2c_exp_cfg) != ARM_DRIVER_OK)
	{
		return ARM_DRIVER_ERROR;
	}
#else
	// i2c pins from expander
	if(i2c_exp_gpio_output_set_tca9534(i2c_exp_cfg) != ARM_DRIVER_OK)
	{
		return ARM_DRIVER_ERROR;
	};
#endif
    return ARM_DRIVER_OK;
}
