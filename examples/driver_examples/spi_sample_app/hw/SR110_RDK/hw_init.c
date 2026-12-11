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

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include "board.h"
#include "FreeRTOS.h"
#include "task.h"
#include "pinmux.h"

/*******************************************************************************
*                           Function Definitions
*******************************************************************************/

#define PINMUX_TASK_STACK_DEPTH        2048
#define PINMUX_TASK_PRIORITY           1

static StaticTask_t xTaskBufferPinmux;
static StackType_t xStackPinmux[PINMUX_TASK_STACK_DEPTH];

/**
 * \brief Electrical configuration structures per pin.
 */

// Default electrical config template
static pinmux_elec_config_t elec_cfg_default = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

static pinmux_elec_config_t elec_cfg_rst_default = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_UP,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

/**
 * \brief Pin configuration table used sat boot-up.
 */
static const pinmux_config_all_t default_pins_config_table[] = {
    { .pin_name = I2C_SLV_SDA,    .function = I2C_SLV_SDA__UART0_TX,         .elec_config = &elec_cfg_default },
    { .pin_name = I2C_SLV_SCL,    .function = I2C_SLV_SCL__UART0_RX,         .elec_config = &elec_cfg_default },
    { .pin_name = GPIO6,          .function = GPIO6__SPI_SLV_CLK,            .elec_config = &elec_cfg_default },
    { .pin_name = GPIO7,          .function = GPIO7__SPI_SLV_MOSI,           .elec_config = &elec_cfg_default },
    { .pin_name = GPIO8,          .function = GPIO8__SPI_SLV_CS,             .elec_config = &elec_cfg_default },
    { .pin_name = GPIO9,          .function = GPIO9__SPI_SLV_MISO,           .elec_config = &elec_cfg_default },
    { .pin_name = SPI_MSTR_MOSI,  .function = SPI_MSTR_MOSI__SPI_MSTR_MOSI,  .elec_config = &elec_cfg_default },
    { .pin_name = SPI_MSTR_CLK,   .function = SPI_MSTR_CLK__SPI_MSTR_CLK,    .elec_config = &elec_cfg_default },
    { .pin_name = SPI_MSTR_CS,    .function = SPI_MSTR_CS__SPI_MSTR_CS,      .elec_config = &elec_cfg_default },
    { .pin_name = SPI_MSTR_MISO,  .function = SPI_MSTR_MISO__SPI_MSTR_MISO,  .elec_config = &elec_cfg_default },
};

/**
 * \brief Call this in SDK boot to apply pinmux configuration.
 */
void app_hw_mux_init(void)
{
    /* UART mux configuration */
    board_config_uart_port();

    /* Chosen port B*/
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_SPI_PORT_CTRL_OFFSET, 0x07);

#if CONFIG_MODULE_I2C_ENABLED
    /* Mux configuration for I2C master */
    board_config_i2c_mux();
#endif
}

void app_pinmux_init(void)
{
    pinmux_config_all_mult(default_pins_config_table,
                            sizeof(default_pins_config_table) / sizeof(default_pins_config_table[0]));
}

void app_board_init(void)
{
    app_pinmux_init();
    app_hw_mux_init();
    board_init();
}
