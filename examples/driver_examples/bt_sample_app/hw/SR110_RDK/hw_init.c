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

/*******************************************************************************
*                          function Definitions
*******************************************************************************/

// Default electrical config template
static pinmux_elec_config_t elec_cfg_default = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

/**
 * \brief Pin configuration table used sat boot-up.
 */
static const pinmux_config_all_t default_pins_config_table[] = {
{ .pin_name = I2C_SLV_SDA,     .function = I2C_SLV_SDA__UART0_TX,    .elec_config = &elec_cfg_default     },
{ .pin_name = I2C_SLV_SCL,     .function = I2C_SLV_SCL__UART0_RX,    .elec_config = &elec_cfg_default     },
{ .pin_name = CIU_VSYNC,       .function = CIU_VSYNC__UART0_CTS,     .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO5,           .function = GPIO5__UART0_RTS,         .elec_config = &elec_cfg_default     },
{ .pin_name = SD0_CMD,         .function = SD0_CMD__GPIO25,          .elec_config = &elec_cfg_default     },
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
