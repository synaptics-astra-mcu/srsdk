/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2026 Synaptics Incorporated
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
 * \file	hw_init.c
 *
 * \brief	Contains pinmux related initalizations
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdbool.h>
#include "syna_device.h"
#include "pinmux.h"
#include "board.h"
#include "fc_platform.h"

/*******************************************************************************
*                          Macro Definitions
*******************************************************************************/

/**
 * @brief Electrical configuration structures per pin.
 */

/* Default electrical config template */
static pinmux_elec_config_t elec_cfg_default = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

/**
 * @brief Pin configuration table used at boot-up.
 */
static const pinmux_config_all_t default_pins_config_table[] = {
{ .pin_name = GPIO16,          .function = GPIO16__URT0_RXD,         .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO17,          .function = GPIO17__URT0_TXD,         .elec_config = &elec_cfg_default     },
};

/**
 * @brief Call this in SDK boot to apply pinmux configuration.
 */
void app_hw_mux_init(void)
{
    /* No board-specific peripheral mux routing needed for this board. */
}

void app_pinmux_init(void)
{
    pinmux_config_all_mult(default_pins_config_table,
        sizeof(default_pins_config_table) / sizeof(default_pins_config_table[0]));
}

void app_board_init(void)
{
    fc_platform_disarm_reset_routes();
    app_pinmux_init();
    app_hw_mux_init();
    board_init();
}
