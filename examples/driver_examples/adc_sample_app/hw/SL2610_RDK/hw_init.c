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
 * \file    hw_init.c
 *
 * \brief   Board-specific pinmux initialization for the ADC sample application
 *          running on the SL2610 RDK board.
 *
 * The SAR ADC inputs are purely analog – no GPIO pinmux assignment is needed
 * for the analog input channels. This file configures UART (console) and
 * XSPI (flash) pins. The UART mapping is revision-dependent: Rev.A uses
 * GPIO17/GPIO31 for UART0; Rev.B uses GPIO8/GPIO7.
 */

/*******************************************************************************
 *                              Include Files
 ******************************************************************************/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "logger.h"
#include "syna_device.h"
#include "pinmux.h"
#include "board.h"
#include "global.h"
#include "klamath_memmap.h"
#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif /* CONFIG_MODULE_UART_ENABLED */

/*******************************************************************************
 *                              Macro Definitions
 ******************************************************************************/

/* Default electrical config – no pull, slew-rate on */
static pinmux_elec_config_t elec_cfg_default = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

/* I2C electrical config – pull-up, Schmitt trigger */
static pinmux_elec_config_t elec_cfg_i2c = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_8,
    .enable_input        = true,
    .pull_type           = PINMUX_PULL_UP,
    .enable_slew_rate    = false,
    .enable_schmitt_trig = true,
};

/* XSPI electrical config */
static pinmux_elec_config_t elec_cfg_xspi = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_8,
    .enable_input        = true,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = false,
    .enable_schmitt_trig = false,
};

/**
 * Base pin configuration table.
 *
 * I2C pins are included to ensure the IO expander (used for board-level
 * DDR power control) is accessible. UART0 TXD is set for Rev.A as a safe
 * default; the revision-specific remap in app_pinmux_revision_cfg()
 * updates it if running on Rev.B hardware.
 */
static const pinmux_config_all_t default_pins_config_table[] = {
    { .pin_name = GPIO3,  .function = GPIO3__TW1_SCL,    .elec_config = &elec_cfg_i2c    },
    { .pin_name = GPIO4,  .function = GPIO4__TW1_SDA,    .elec_config = &elec_cfg_i2c    },
    { .pin_name = GPIO12, .function = GPIO12__TW0_SCL,   .elec_config = &elec_cfg_i2c    },
    { .pin_name = GPIO13, .function = GPIO13__TW0_SDA,   .elec_config = &elec_cfg_i2c    },
    { .pin_name = GPIO17, .function = GPIO17__URT0_TXD,  .elec_config = &elec_cfg_default },
    { .pin_name = GPIO18, .function = GPIO18__XSPI_CS0n, .elec_config = &elec_cfg_xspi  },
    { .pin_name = GPIO19, .function = GPIO19__XSPI_DATA0,.elec_config = &elec_cfg_xspi  },
    { .pin_name = GPIO20, .function = GPIO20__XSPI_DATA1,.elec_config = &elec_cfg_xspi  },
    { .pin_name = GPIO21, .function = GPIO21__XSPI_DATA2,.elec_config = &elec_cfg_xspi  },
    { .pin_name = GPIO22, .function = GPIO22__XSPI_DATA3,.elec_config = &elec_cfg_xspi  },
    { .pin_name = GPIO23, .function = GPIO23__XSPI_CLK,  .elec_config = &elec_cfg_xspi  },
    { .pin_name = GPIO24, .function = GPIO24__XSPI_CLKn, .elec_config = &elec_cfg_xspi  },
    { .pin_name = GPIO25, .function = GPIO25__XSPI_DQS,  .elec_config = &elec_cfg_xspi  },
};

/*******************************************************************************
 *                             Local Functions
 ******************************************************************************/

/**
 * \brief Apply board-revision-specific UART pinmux overrides.
 *
 * Reads SW_STRAP0 (bit 0) to determine board revision:
 *  - Rev.A (1): UART0 → GPIO17/GPIO31, UART1 → GPIO8/GPIO7
 *  - Rev.B (0): UART0 → GPIO8/GPIO7,   UART1 → GPIO17/GPIO16,
 *               GPIO31 → PDM_DI0
 */
static void app_pinmux_revision_cfg(void)
{
    uint32_t SW_STRAP0 = read_sw_strap() & 0x1;

    if (SW_STRAP0 == RDK_REV_A_BOARD) {
        /* UART0: TX=GPIO17, RX=GPIO31 */
        pinmux_set_pin_function(GPIO17, GPIO17__URT0_TXD);
        pinmux_set_pin_function(GPIO31, GPIO31__URT0_RXD);
        /* UART1: TX=GPIO8, RX=GPIO7 */
        pinmux_set_pin_function(GPIO8, GPIO8__URT1_TXD);
        pinmux_set_pin_function(GPIO7, GPIO7__URT1_RXD);
    } else if (SW_STRAP0 == RDK_REV_B_BOARD) {
        /* UART0: TX=GPIO8, RX=GPIO7 */
        pinmux_set_pin_function(GPIO8, GPIO8__URT0_TXD);
        pinmux_set_pin_function(GPIO7, GPIO7__URT0_RXD);
        /* UART1: TX=GPIO17, RX=GPIO16 */
        pinmux_set_pin_function(GPIO17, GPIO17__URT1_TXD);
        pinmux_set_pin_function(GPIO16, GPIO16__URT1_RXD);
        /* GPIO31 used as PDM data input on Rev.B */
        pinmux_set_pin_function(GPIO31, GPIO31__PDM_DI0);
    }
}

/*******************************************************************************
 *                             Function Definitions
 ******************************************************************************/

void app_hw_mux_init(void)
{
    /* No board-level hardware mux routing needed for this application. */
}

void app_pinmux_init(void)
{
    pinmux_config_all_mult(default_pins_config_table,
        sizeof(default_pins_config_table) / sizeof(default_pins_config_table[0]));

    /* Apply revision-specific UART remaps. */
    app_pinmux_revision_cfg();
}

void app_board_init(void)
{
    app_pinmux_init();
    app_hw_mux_init();
    board_init();
}
