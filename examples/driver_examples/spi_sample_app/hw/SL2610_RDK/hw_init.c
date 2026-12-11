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

#include <stdint.h>
#include "board.h"
#include "pinmux.h"
#include "sl2610_device.h"
#include "hw_init.h"

static pinmux_elec_config_t elec_cfg_default = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_7,
    .enable_input        = true,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

static const pinmux_config_all_t controller_pins[] = {
    { .pin_name = GPIO6,  .function = GPIO6__SPI1_SS3n, .elec_config = &elec_cfg_default },
    { .pin_name = GPIO9,  .function = GPIO9__SPI1_SDO,  .elec_config = &elec_cfg_default },
    { .pin_name = GPIO10, .function = GPIO10__SPI1_SCLK, .elec_config = &elec_cfg_default },
    { .pin_name = GPIO11, .function = GPIO11__SPI1_SDI, .elec_config = &elec_cfg_default },
};

static const pinmux_config_all_t peripheral_pins[] = {
    { .pin_name = GPIO6,  .function = GPIO6__SPI1S_SSn, .elec_config = &elec_cfg_default },
    { .pin_name = GPIO9,  .function = GPIO9__SPI1S_SDO, .elec_config = &elec_cfg_default },
    { .pin_name = GPIO10, .function = GPIO10__SPI1S_SCLK, .elec_config = &elec_cfg_default },
    { .pin_name = GPIO11, .function = GPIO11__SPI1S_SDI, .elec_config = &elec_cfg_default },
};

void app_hw_mux_init(void)
{
    /* No additional board-level mux routing is required here. */
}

void app_pinmux_init(void)
{
#if CONFIG_APP_SPI_PERIPHERAL_MODE && !CONFIG_APP_SPI_CONTROLLER_MODE
    pinmux_config_all_mult(peripheral_pins,
                           sizeof(peripheral_pins) / sizeof(peripheral_pins[0]));
#else
    pinmux_config_all_mult(controller_pins,
                           sizeof(controller_pins) / sizeof(controller_pins[0]));
#endif
}

void app_board_init(void)
{
    app_pinmux_init();
    app_hw_mux_init();
    board_init();
}
