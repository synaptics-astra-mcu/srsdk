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
#include <stdbool.h>
#include "logger.h"
#include "syna_device.h"
#include "pinmux.h"
#include "board.h"
#include "global.h"
#include "klamath_memmap.h"
#include "logger.h"
#include "hw_init.h"
#if CONFIG_MODULE_IO_EXPANDER_ENABLED
#include "io_expander.h"
#endif
#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif /* CONFIG_MODULE_UART_ENABLED */

/*******************************************************************************
*                          Macro Definitions
*******************************************************************************/

/*******************************************************************************
*                             Static Constants
*******************************************************************************/
/**
 * \brief Electrical configuration structures per pin.
 */
static pinmux_elec_config_t elec_cfg_default = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

static pinmux_elec_config_t elec_cfg_pull_up = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .pull_type           = PINMUX_PULL_UP,
    .enable_slew_rate    = false,
    .enable_schmitt_trig = true,
};

static pinmux_elec_config_t elec_cfg_i2c = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_8,
    .enable_input        = true,
    .pull_type           = PINMUX_PULL_UP,
    .enable_slew_rate    = false,
    .enable_schmitt_trig = true,
};

static pinmux_elec_config_t elec_cfg_xspi = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_8,
    .enable_input        = true,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = false,
    .enable_schmitt_trig = false,
};

/**
 * \brief Pin configuration table used sat boot-up.
 */
static const pinmux_config_all_t default_pins_config_table[] = {
{ .pin_name = GPIO3,           .function = GPIO3__TW1_SCL,           .elec_config = &elec_cfg_i2c     },
{ .pin_name = GPIO4,           .function = GPIO4__TW1_SDA,           .elec_config = &elec_cfg_i2c     },
{ .pin_name = GPIO7,          .function = GPIO7__URT0_RXD,          .elec_config = &elec_cfg_default  },
{ .pin_name = GPIO8,          .function = GPIO8__URT0_TXD,          .elec_config = &elec_cfg_default  },
{ .pin_name = GPIO12,          .function = GPIO12__TW0_SCL,          .elec_config = &elec_cfg_i2c         },
{ .pin_name = GPIO13,          .function = GPIO13__TW0_SDA,          .elec_config = &elec_cfg_i2c         },
{ .pin_name = GPIO18,          .function = GPIO18__XSPI_CS0n,        .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO19,          .function = GPIO19__XSPI_DATA0,       .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO20,          .function = GPIO20__XSPI_DATA1,       .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO21,          .function = GPIO21__XSPI_DATA2,       .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO22,          .function = GPIO22__XSPI_DATA3,       .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO23,          .function = GPIO23__XSPI_CLK,         .elec_config = &elec_cfg_xspi     },
};

/**
 * \brief Initialize the board pin multiplexing.
 *
 * \details Applies the default pin configuration table by calling
 * `pinmux_config_all_mult()` with `default_pins_config_table`. After the
 * default configuration is applied, this function calls
 * `board_pinmux_revision_cfg()` to make any revision-specific pinmux
 * adjustments based on the board's software strap settings.
 */
void board_pinmux_init(void)
{
    pinmux_config_all_mult(default_pins_config_table,
                           sizeof(default_pins_config_table) / sizeof(default_pins_config_table[0]));

}

void bl_board_init(void)
{
    board_pinmux_init();
}
