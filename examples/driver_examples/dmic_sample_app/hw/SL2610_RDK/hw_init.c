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
/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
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
#if CONFIG_MODULE_GPIO_ENABLED
#include "gpio.h"
#endif /* CONFIG_MODULE_GPIO_ENABLED */

/*******************************************************************************
*                             Static Constants
*******************************************************************************/
/**
 * \brief Electrical configuration structures per pin.
 */
static pinmux_elec_config_t elec_cfg_dmic_clk = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_8,
    .enable_input        = true,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = false,
    .enable_schmitt_trig = false,
};

static pinmux_elec_config_t elec_cfg_dmic_dio = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_8,
    .enable_input        = true,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

/**
 * \brief Pin configuration table used sat boot-up.
 */
static const pinmux_config_all_t default_pins_config_table[] = {
{ .pin_name = GPIO32,          .function = GPIO32__PDM_CLKIO,        .elec_config = &elec_cfg_dmic_clk  },
{ .pin_name = GPIO38,          .function = GPIO38__PDM_DI0,          .elec_config = &elec_cfg_dmic_dio  },
};

/*******************************************************************************
*                          Macro Definitions
*******************************************************************************/
#define GPIO_SAMPLE_OUT_EN_TRUE                           true
#define GPIO_SAMPLE_OUT_EN_FALSE                          false
#define GPIO_SAMPLE_INT_EN_TRUE                           true
#define GPIO_SAMPLE_INT_EN_FALSE                          false
#define GPIO_SAMPLE_INT_MASK_TRUE                         true
#define GPIO_SAMPLE_INT_MASK_FALSE                        false
#define GPIO_SAMPLE_EDGE_INT_TRUE                         true
#define GPIO_SAMPLE_EDGE_INT_FALSE                        false
#define GPIO_SAMPLE_BOTH_EDGE_INT_TRUE                    true
#define GPIO_SAMPLE_BOTH_EDGE_INT_FALSE                   false
#define GPIO_SAMPLE_DEBOUNCE_TRUE                         true
#define GPIO_SAMPLE_DEBOUNCE_FALSE                        false
#define SOC_PINMUX_ELEC_CONFIG(drive, input, hold, pull, slew, schmitt) \
{ \
    .drive_str = (drive), \
    .enable_input = (input), \
    .enable_hold = (hold), \
    .pull_type = (pull), \
    .enable_slew_rate = (slew), \
    .enable_schmitt_trig = (schmitt) \
}

#define SOC_PINMUX_PIN_CONFIG(pin, func, elec_cfg_ptr) \
{ \
    .pin_name = (pin), \
    .function = (func), \
    .elec_config = (elec_cfg_ptr) \
}

#define SOC_PINMUX_DECLARE_ELEC_CONFIG(var_name, drive, input, hold, pull, slew, schmitt) \
static pinmux_elec_config_t var_name = SOC_PINMUX_ELEC_CONFIG(drive, input, hold, pull, slew, schmitt)

#define SOC_PINMUX_DECLARE_PIN_CONFIG(var_name, pin, func, elec_cfg_ptr) \
static pinmux_config_all_t var_name = SOC_PINMUX_PIN_CONFIG(pin, func, elec_cfg_ptr)

/*******************************************************************************
*                          Function Definitions
*******************************************************************************/
/**
 * \brief Configure and enable DMIC power through GPIO37.
 *
 * \details Configures GPIO37 pinmux and GPIO settings to provide
 * power enable control for the DMIC module. The function initializes
 * the GPIO port, configures GPIO37 as an output pin, drives it high,
 * and reads back the pin state for verification.
 *
 * The following sequence is performed:
 * - Configure pinmux settings for GPIO37.
 * - Initialize GPIO Port 3.
 * - Configure GPIO37 as an output.
 * - Drive GPIO37 high to enable DMIC power.
 * - Read back and log the GPIO state.
 *
 * If any GPIO operation fails, an error is logged and the function
 * returns an error status.
 *
 * \return Returns status code:
 * - 0            : DMIC power enabled successfully
 * - GPIO_ERROR   : GPIO configuration or operation failed
 *
 * \note GPIO37 on GPIO Port 3 is used as the DMIC power enable signal.
 */
uint32_t board_dmic_power(void)
{
    gpio_pin_config_t pin_cfg;
    uint32_t pin_value = 1;
    uint32_t rc;

    SOC_PINMUX_DECLARE_ELEC_CONFIG(elec_cfg_gpio, PINMUX_DRIVE_STRENGTH_0, true, false,
                                 PINMUX_PULL_DISABLED, true, false);

    SOC_PINMUX_DECLARE_PIN_CONFIG(cfg_gpio_pins, GPIO0, GPIO0__GPIO0, &elec_cfg_gpio);

    cfg_gpio_pins.pin_name = GPIO37;
    cfg_gpio_pins.function = GPIO37__GPIO37;
    pinmux_config_all(&cfg_gpio_pins);

    LOG_INFO(LOG_MOD_GPIO, "Setting GPIO pin 37\n");

    if ((rc = gpio_init(GPIO_PORT3)) != GPIO_OK)
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_init(GPIO_PORT1) failed with %d\n", rc);
    }

    /* Configure test pins as outputs */
    pin_cfg.out_en        = GPIO_SAMPLE_OUT_EN_TRUE;
    pin_cfg.int_en        = GPIO_SAMPLE_INT_EN_FALSE;
    pin_cfg.int_mask      = GPIO_SAMPLE_INT_MASK_TRUE;
    pin_cfg.edge_int      = GPIO_SAMPLE_EDGE_INT_FALSE;
    pin_cfg.both_edge_int = GPIO_SAMPLE_BOTH_EDGE_INT_FALSE;
    pin_cfg.level         = 1;
    pin_cfg.debounce      = GPIO_SAMPLE_DEBOUNCE_FALSE;

    if ((rc = gpio_pin_set_config(GPIO_PORT3, GPIO_37, &pin_cfg)) != GPIO_OK)
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_set_config() for pin %d failed"
                                " for Port %d with %d\n", 37, 3, rc);
        return GPIO_ERROR;
    }

    /* Write high */
    if ((rc = gpio_pin_write(GPIO_PORT3, GPIO_37, pin_value)) != GPIO_OK)
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_write() for pin %d failed"
                                "for Port %d with %d\n", 37, 3, rc);
        return GPIO_ERROR;
    }

    if ((rc = gpio_pin_read(GPIO_PORT3, GPIO_37, &pin_value)) != GPIO_OK)
    {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_read() for pin %d failed"
                                "for Port %d with %d\n", 37, GPIO_PORT3, rc);
        return GPIO_ERROR;
    }
    LOG_INFO(LOG_MOD_SYSTEM, "GPIO37 State : %d\n",pin_value);

    return 0;

}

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
void board_pinmux_revision_cfg(void)
{

    /* Read SW_STRAP0 for Board revision (LSB of software strap) */
    uint32_t SW_STRAP0 = read_sw_strap() & 0x1;

    pinmux_elec_config_t elec_cfg_strength = {
        .drive_str           = PINMUX_DRIVE_STRENGTH_8,
        .enable_input        = true,
        .pull_type           = PINMUX_PULL_DISABLED,
        .enable_slew_rate    = true,
        .enable_schmitt_trig = false,
    };

    /* Bootstrap driver strength configuration */
    pinmux_set_pin_elec_config(GPIO8, &elec_cfg_strength);
    pinmux_set_pin_elec_config(GPIO9, &elec_cfg_strength);

    /*
    rev.A(reworked): SM_UAT0: SM_GPIO31, SM_GPIO17;  SM_URT1: SM_GPIO7, SM_GPIO8;
    rev.B: SM_UAT0: SM_GPIO7, SM_GPIO8;  SM_URT1: SM_GPIO16, SM_GPIO17;
    */
    if (SW_STRAP0 == RDK_REV_A_BOARD) {
        /* SM_UART0 */
        pinmux_set_pin_function(GPIO17, GPIO17__URT0_TXD);
        pinmux_set_pin_function(GPIO31, GPIO31__URT0_RXD);

    } else if (SW_STRAP0 == RDK_REV_B_BOARD) {
        /* SM_UART0 */
        pinmux_set_pin_function(GPIO8, GPIO8__URT0_TXD);
        pinmux_set_pin_function(GPIO7, GPIO7__URT0_RXD);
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
void app_hw_mux_init(void)
{
    /* No board-specific peripheral mux routing needed for this board. */
}

void app_pinmux_init(void)
{
    pinmux_config_all_mult(default_pins_config_table,
                           sizeof(default_pins_config_table) / sizeof(default_pins_config_table[0]));

    /* re-configure based on RDK board revision */
    board_pinmux_revision_cfg();
}

void app_board_init(void)
{
    app_pinmux_init();
    app_hw_mux_init();
    board_init();
}
