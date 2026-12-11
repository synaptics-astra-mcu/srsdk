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
#include "gpio.h"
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
{ .pin_name = GPIO2,           .function = GPIO2__I2S2_MCLK,         .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO3,           .function = GPIO3__TW1_SCL,           .elec_config = &elec_cfg_i2c     },
{ .pin_name = GPIO4,           .function = GPIO4__TW1_SDA,           .elec_config = &elec_cfg_i2c     },
{ .pin_name = GPIO12,          .function = GPIO12__TW0_SCL,          .elec_config = &elec_cfg_i2c         },
{ .pin_name = GPIO13,          .function = GPIO13__TW0_SDA,          .elec_config = &elec_cfg_i2c         },
{ .pin_name = GPIO14,          .function = GPIO14__URT1_CTSn,        .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO15,          .function = GPIO15__URT1_RTSn,        .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO17,          .function = GPIO17__URT0_TXD,         .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO18,          .function = GPIO18__XSPI_CS0n,        .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO19,          .function = GPIO19__XSPI_DATA0,       .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO20,          .function = GPIO20__XSPI_DATA1,       .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO21,          .function = GPIO21__XSPI_DATA2,       .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO22,          .function = GPIO22__XSPI_DATA3,       .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO23,          .function = GPIO23__XSPI_CLK,         .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO24,          .function = GPIO24__XSPI_CLKn,        .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO25,          .function = GPIO25__XSPI_DQS,          .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO26,           .function = GPIO26__GPIO26,         .elec_config = &elec_cfg_pull_up   },
{ .pin_name = GPIO33,          .function = GPIO33__PWM2,             .elec_config = &elec_cfg_default   },
{ .pin_name = GPIO34,          .function = GPIO34__PWM3,             .elec_config = &elec_cfg_default   },
};


/**
 * \brief Configure pinmux based on board revision straps.
 *
 * \details Reads the least-significant software strap bit (SW_STRAP0) by
 * calling `read_sw_strap()` and masking bit 0. This bit selects the RDK
 * board revision. The function programs pin multiplexing to match the
 * hardware wiring for each supported revision:
 * - `RDK_REV_A_BOARD`: UART0 uses GPIO17/31 and UART1 uses GPIO8/7.
 * - `RDK_REV_B_BOARD`: UART0 uses GPIO8/7 and UART1 uses GPIO17/16; GPIO31
 *   is configured as PDM data input.
 *
 * If the strap value is unrecognized, no changes are made.
 *
 * \note Uses `RDK_REV_A_BOARD` and `RDK_REV_B_BOARD` symbolic constants and
 * the helper `pinmux_set_pin_function()` to update pin functions.
 */
void app_pinmux_revision_cfg(void)
{

    /* Read SW_STRAP0 for Board revision (LSB of software strap) */
    uint32_t SW_STRAP0 = read_sw_strap() & 0x1;

    /*
    rev.A(reworked): SM_UAT0: SM_GPIO31, SM_GPIO17;  SM_URT1: SM_GPIO7, SM_GPIO8;
    rev.B: SM_UAT0: SM_GPIO7, SM_GPIO8;  SM_URT1: SM_GPIO16, SM_GPIO17;
    */
    if (SW_STRAP0 == RDK_REV_A_BOARD) {
        /* SM_UART0 */
        pinmux_set_pin_function(GPIO17, GPIO17__URT0_TXD);
        pinmux_set_pin_function(GPIO31, GPIO31__URT0_RXD);

        /* SM_UART1 */
        pinmux_set_pin_function(GPIO8, GPIO8__URT1_TXD);
        pinmux_set_pin_function(GPIO7, GPIO7__URT1_RXD);

    } else if (SW_STRAP0 == RDK_REV_B_BOARD) {
        /* SM_UART0 */
        pinmux_set_pin_function(GPIO8, GPIO8__URT0_TXD);
        pinmux_set_pin_function(GPIO7, GPIO7__URT0_RXD);
        /* SM_UART1 */
        pinmux_set_pin_function(GPIO17, GPIO17__URT1_TXD);
        pinmux_set_pin_function(GPIO16, GPIO16__URT1_RXD);
        /* GPIO31 as PDM */
        pinmux_set_pin_function(GPIO31, GPIO31__PDM_DI0);
    } else {
        /* Unknown board revision, do nothing */
    }

}

/**
 * \brief Initialize the board pin multiplexing.
 *
 * \details Applies the default pin configuration table by calling
 * `pinmux_config_all_mult()` with `default_pins_config_table`. After the
 * default configuration is applied, this function calls
 * `board_pinmux_revision_cfg()` to make any revision-specific pinmux
 * adjustments based on the board's software strap settings.
 */
void app_pinmux_init(void)
{
    pinmux_config_all_mult(default_pins_config_table,
                           sizeof(default_pins_config_table) / sizeof(default_pins_config_table[0]));

    /* re-configure based on RDK board revision */
    app_pinmux_revision_cfg();
}

/**
 * \brief Unmute the onboard DAC.
 *
 * \details Configures the GPIO pin connected to the DAC mute control
 * (GPIO2_26) as an output and drives it HIGH to unmute the DAC.
 * This ensures the audio input path is enabled for capture operations.
 */
void board_unmute_dac(void)
{
    gpio_pin_config_t mute_cfg = { .out_en = true };

    gpio_init(GPIO_PORT2);
    gpio_pin_set_config(GPIO_PORT2, GPIO_26, &mute_cfg);
    gpio_pin_write(GPIO_PORT2, GPIO_26, 1);  /* HIGH = unmute */
}
