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
{ .pin_name = I2C_SLV_SDA,     .function = I2C_SLV_SDA__UART0_TX,    .elec_config = &elec_cfg_default     },
{ .pin_name = I2C_SLV_SCL,     .function = I2C_SLV_SCL__UART0_RX,    .elec_config = &elec_cfg_default     },
{ .pin_name = I2C_PMU_SCL,     .function = I2C_PMU_SCL__I2C_PMU_SCL, .elec_config = &elec_cfg_default     },
{ .pin_name = I2C_PMU_SDA,     .function = I2C_PMU_SDA__I2C_PMU_SDA, .elec_config = &elec_cfg_default     },
#if CONFIG_SENSOR_PS5416_PARALLEL
{ .pin_name = CLKOUT0,         .function = CLKOUT0__AON_CAMERA_CLK,  .elec_config = &elec_cfg_default     },
#else
{ .pin_name = CLKOUT0,         .function = CLKOUT0__CLKOUT0,         .elec_config = &elec_cfg_default     },
#endif
{ .pin_name = CAMERA_MUTE,     .function = CAMERA_MUTE__CAMERA_MUTE, .elec_config = &elec_cfg_default     },
{ .pin_name = RESET_N,         .function = RESET_N__RESET_N,         .elec_config = &elec_cfg_rst_default },
{ .pin_name = I2C0_MS_SDA,     .function = I2C0_MS_SDA__I2C0_MS_SDA, .elec_config = &elec_cfg_default     },
{ .pin_name = I2C0_MS_SCL,     .function = I2C0_MS_SCL__I2C0_MS_SCL, .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_SLV_MISO,    .function = SPI_SLV_MISO__GPIO0,      .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_SLV_CS,      .function = SPI_SLV_CS__UART_LP_RX,   .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_SLV_MOSI,    .function = SPI_SLV_MOSI__AON_GPI0,   .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_SLV_CLK,     .function = SPI_SLV_CLK__UART_LP_TX,  .elec_config = &elec_cfg_default     },
};

/**
 * \brief Call this in SDK boot to apply pinmux configuration.
 */
void app_hw_mux_init(void)
{
    /* UART mux configuration */
    board_config_uart_port();

#if CONFIG_MODULE_I2C_ENABLED
    /* Mux configuration for I2C master */
    board_config_i2c_mux();
#if CONFIG_SENSOR_PS5416_PARALLEL
    board_config_i2c0_mux();
#endif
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
