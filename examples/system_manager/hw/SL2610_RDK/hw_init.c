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
#include "gpio.h"
#include "board.h"
#include "global.h"
#include "klamath_memmap.h"
#include "logger.h"
#include "hw_init.h"
#include "pm_domain.h"
#include "pm_wakeup.h"
#if CONFIG_MODULE_PMIC_ENABLED
#include "voltage.h"
#include "power_mon.h"
#endif
#if CONFIG_MODULE_IO_EXPANDER_ENABLED
#include "io_expander.h"
#endif
#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif /* CONFIG_MODULE_UART_ENABLED */

/*******************************************************************************
*                          Macro Definitions
*******************************************************************************/
/**
 * @brief GPIO wakeup input configuration.
 *
 * Each entry describes one GPIO line used as a wakeup source. Add new
 * wakeup GPIOs by appending entries to the GPIO wakeup table.
 *
 * Original pinmux function and electrical config are saved before entering
 * low power mode and restored when exiting low power mode.
 */
typedef struct {
    uint32_t port;
    uint32_t pin;
    uint32_t pin_mask;
    pm_wakeup_source_t type;
    pinmux_functions_en function;
    gpio_wakeup_callback_t callback; /**< called from ISR when this pin fires; may be NULL */
    bool allow_by_policy; /* set from PM wakeup configuration */
    bool pin_configured; /* internal use only, initialized to false */
    pinmux_functions_en original_function; /* saved before low power mode */
    pinmux_elec_config_t original_elec_config; /* saved before low power mode */
} gpio_wakeup_cfg_t;

#define GPIO_WAKEUP_PORTS       GPIO_COUNT
#define GPIO_WAKEUP_CFG_PINS    4U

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
{ .pin_name = GPIO12,          .function = GPIO12__TW0_SCL,          .elec_config = &elec_cfg_i2c         },
{ .pin_name = GPIO13,          .function = GPIO13__TW0_SDA,          .elec_config = &elec_cfg_i2c         },
{ .pin_name = GPIO14,          .function = GPIO14__URT1_CTSn,        .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO15,          .function = GPIO15__URT1_RTSn,        .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO18,          .function = GPIO18__XSPI_CS0n,        .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO19,          .function = GPIO19__XSPI_DATA0,       .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO20,          .function = GPIO20__XSPI_DATA1,       .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO21,          .function = GPIO21__XSPI_DATA2,       .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO22,          .function = GPIO22__XSPI_DATA3,       .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO23,          .function = GPIO23__XSPI_CLK,         .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO24,          .function = GPIO24__XSPI_CLKn,        .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO25,          .function = GPIO25__XSPI_DQS,          .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO33,          .function = GPIO33__PWM2,             .elec_config = &elec_cfg_default   },
{ .pin_name = GPIO34,          .function = GPIO34__PWM3,             .elec_config = &elec_cfg_default   },
};

/**
 * @brief GPIO wakeup sources configured by system manager.
 *
 * This table includes all GPIO pins used as wakeup sources, including
 * Wi-Fi/BT wakeup and general GPIO wakeup pins.
 */
static gpio_wakeup_cfg_t gpio_wakeup_cfg_table[GPIO_WAKEUP_PORTS][GPIO_WAKEUP_CFG_PINS] = {
    [GPIO_PORT0] = {
        { .port = GPIO_PORT0, .pin = GPIO1, .pin_mask = GPIO_1, .function = GPIO1__GPIO1, .type = PM_WAKEUP_SOURCE_WIFI, .callback = pm_wakeup_gpio_notify_from_isr },
        { .port = GPIO_PORT0, .pin = GPIO0, .pin_mask = GPIO_0, .function = GPIO0__GPIO0, .type = PM_WAKEUP_SOURCE_WOL, .callback = pm_wakeup_gpio_notify_from_isr },
    },
    [GPIO_PORT2] = {
        { .port = GPIO_PORT2, .pin = GPIO26, .pin_mask = GPIO_26, .function = GPIO26__GPIO26, .type = PM_WAKEUP_SOURCE_BUTTON, .callback = pm_wakeup_gpio_notify_from_isr },
    },
};

static gpio_wakeup_cfg_t aon_mcu_wakeup_cfg[5] = {
    { .port = GPIO_PORT0, .pin = GPIO7, .pin_mask = GPIO_7, .function = GPIO7__GPIO7, .type = PM_WAKEUP_SOURCE_BUTTON, .callback = pm_domain_gpio_wakeup_callback }
};

static void clear_port_wakeup_gpio_ints(uint32_t port)
{
    uint32_t cfg_idx;

    if (port >= GPIO_WAKEUP_PORTS) {
        return;
    }

    for (cfg_idx = 0U; cfg_idx < GPIO_WAKEUP_CFG_PINS; cfg_idx++) {
        gpio_wakeup_cfg_t *cfg = &gpio_wakeup_cfg_table[port][cfg_idx];

        if (cfg->pin_mask == 0U) {
            continue;
        }

        (void)gpio_pin_enable_int((gpio_instance_en)port, cfg->pin_mask, false);
        (void)gpio_pin_clear_int((gpio_instance_en)port, cfg->pin_mask);
    }

    NVIC_ClearPendingIRQ(PERIF_GPIO0_IRQn + port);
}

static int32_t board_gpio_init_port(uint32_t port)
{
    int32_t rc;
    static uint32_t initialized_port_mask = 0U;
    uint32_t port_bit;

    if (port >= GPIO_COUNT) {
        LOG_ERROR(LOG_MOD_GPIO, "Invalid GPIO port %u\n", port);
        return -1;
    }

    port_bit = (1U << port);

    /* gpio_init resets the entire port, including armed wakeup inputs. */
    if ((initialized_port_mask & port_bit) == 0U) {
        rc = gpio_init(port);
        if (rc != GPIO_OK) {
            LOG_ERROR(LOG_MOD_GPIO, "gpio_init(%u) failed with %d\n", port, rc);
            return -1;
        }
        initialized_port_mask |= port_bit;
    }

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
void app_pinmux_revision_cfg(void)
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
        /* SM_UART1 */
        pinmux_set_pin_function(GPIO7, GPIO7__URT1_RXD);
        pinmux_set_pin_function(GPIO8, GPIO8__URT1_TXD);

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
 * \brief Initializes board level PMIC.
 * \return 0 on success, error code otherwise.
 */
int32_t board_power_init(void)
{
    int32_t ret = 0;
#if CONFIG_MODULE_PMIC_ENABLED
    ret = init_voltage(I2C1, 0x60, 0);

    if (ret == 0)
        LOG_INFO(LOG_MOD_SYSTEM, "VCORE %d mV\n", get_voltage("VCORE", MILLI_VOLTS));
#endif
    return ret;
}

int32_t board_power_status()
{
#if CONFIG_MODULE_PMIC_ENABLED
    power_sample_all(20);
    print_power_sample();
#endif /* CONFIG_MODULE_PMIC_ENABLED */
    return 0;
}

/**
 * \brief Initialize the board pin multiplexing.
 *
 * \details Applies the default pin configuration table by calling
 * `pinmux_config_all_mult()` with `default_pins_config_table`. After the
 * default configuration is applied, this function calls
 * `app_pinmux_revision_cfg()` to make any revision-specific pinmux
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
    app_pinmux_revision_cfg();
}

#define AON_MCU_WAKEUP_CFG_PINS  (sizeof(aon_mcu_wakeup_cfg) / sizeof(aon_mcu_wakeup_cfg[0]))

/**
 * @brief Enable AON GPIO wakeup sources for MCU deep sleep.
 *
 * Iterates over aon_mcu_wakeup_cfg, saves the current pinmux state, and
 * configures each pin as a wakeup input with its associated callback.
 * Called by board_pm before the MCU enters deep sleep.
 */
int32_t pm_board_enable_aon_gpio_wakeup(void)
{
    uint32_t cfg_idx;
    int32_t rc;
    pinmux_status_en pstatus;
    gpio_wakeup_cfg_t *cfg;

    for (cfg_idx = 0U; cfg_idx < AON_MCU_WAKEUP_CFG_PINS; cfg_idx++) {
        cfg = &aon_mcu_wakeup_cfg[cfg_idx];
        if (cfg->pin_mask == 0U) {
            continue;
        }

        /* Save original pinmux function */
        pstatus = pinmux_get_pin_function(cfg->pin, &cfg->original_function);
        if (pstatus != PINMUX_OK) {
            LOG_ERROR(LOG_MOD_GPIO,
                      "aon_wakeup: failed to save pin function pin=%u with %d\n",
                      cfg->pin, pstatus);
            return -1;
        }

        /* Save original electrical configuration */
        pstatus = pinmux_get_pin_elec_config(cfg->pin, &cfg->original_elec_config);
        if (pstatus != PINMUX_OK) {
            LOG_ERROR(LOG_MOD_GPIO,
                      "aon_wakeup: failed to save elec config pin=%u with %d\n",
                      cfg->pin, pstatus);
            return -1;
        }

        rc = board_cfg_gpio_input(cfg->port, cfg->pin, cfg->pin_mask,
                                  cfg->function, true, cfg->callback);
        if (rc != 0) {
            LOG_ERROR(LOG_MOD_GPIO,
                      "aon_wakeup: board_cfg_gpio_input failed (port=%u pin=%u) rc=%d\n",
                      cfg->port, cfg->pin, rc);
            cfg->pin_configured = false;
        } else {
            cfg->pin_configured = true;
            LOG_DEBUG(LOG_MOD_GPIO,
                      "aon_wakeup: enabled AON GPIO wakeup pin (port=%u pin=%u)\n",
                      cfg->port, cfg->pin);
        }
    }
    return 0;
}

/**
 * @brief Disable AON GPIO wakeup sources after MCU deep sleep wakeup.
 *
 * Disables GPIO interrupts and restores the saved pinmux function and
 * electrical configuration for each AON wakeup pin.
 * Called by board_pm after the MCU exits deep sleep.
 */
int32_t pm_board_disable_aon_gpio_wakeup(void)
{
    uint32_t cfg_idx;
    pinmux_status_en pstatus;
    gpio_wakeup_cfg_t *cfg;

    for (cfg_idx = 0U; cfg_idx < AON_MCU_WAKEUP_CFG_PINS; cfg_idx++) {
        cfg = &aon_mcu_wakeup_cfg[cfg_idx];
        if ((cfg->pin_mask == 0U) || (!cfg->pin_configured)) {
            continue;
        }

        cfg->pin_configured = false;

        pstatus = pinmux_set_pin_function(cfg->pin, cfg->original_function);
        if (pstatus != PINMUX_OK) {
            LOG_ERROR(LOG_MOD_GPIO,
                      "aon_wakeup: restore pin function failed pin=%u status %d\n",
                      cfg->pin, pstatus);
        }

        pstatus = pinmux_set_pin_elec_config(cfg->pin, &cfg->original_elec_config);
        if (pstatus != PINMUX_OK) {
            LOG_ERROR(LOG_MOD_GPIO,
                      "aon_wakeup: restore elec config failed pin=%u status %d\n",
                      cfg->pin, pstatus);
        }
        //LOG_DEBUG(LOG_MOD_GPIO,
        //          "aon_wakeup: restored pinmux for AON GPIO wakeup pin (port=%u pin=%u)\n",
        //          cfg->port, cfg->pin);
    }
    return 0;
}

void app_board_init(void)
{
    app_pinmux_init();
    app_hw_mux_init();
    board_init();
    board_power_init();

    pm_wakeup_init();
}

/**
 * @brief Configure a GPIO pin as a wakeup input.
 *
 * Initializes the requested GPIO port once, applies the pinmux and input
 * interrupt configuration once for the selected pin, then enables the GPIO
 * interrupt in both the peripheral and NVIC.
 *
 * @param port GPIO port identifier.
 * @param pin GPIO pin number.
 * @param fn       Pinmux function to be applied.
 * @param callback Optional callback invoked from the ISR when the pin's
 *                 interrupt fires. May be NULL if no notification is needed.
 *
 * @return 0 on success, -1 on failure.
 */
int32_t board_cfg_gpio_input(uint32_t port, uint32_t pin, uint32_t pin_mask,
                             pinmux_functions_en fn, bool int_en, 
                             gpio_wakeup_callback_t callback)
{
    int32_t rc;

    if (board_gpio_init_port(port) != 0) {
        return -1;
    }

    /* Keep the port IRQ masked while (re)programming this wakeup pin. */
    NVIC_ClearPendingIRQ(PERIF_GPIO0_IRQn + port);
    // NVIC_DisableIRQ(PERIF_GPIO0_IRQn + port); // TODO: disable enable_irq for specific port pin to avoid further interrupt

    /* configure GPIO PIN */
    pinmux_elec_config_t elec_cfg_gpio = {
        .drive_str           = PINMUX_DRIVE_STRENGTH_8,
        .enable_input        = true,
        .enable_hold         = false,
        .pull_type           = PINMUX_PULL_UP,
        .enable_slew_rate    = true,
        .enable_schmitt_trig = false,
    };
    pinmux_config_all_t cfg_gpio_pin = {
        .pin_name    = pin,
        .elec_config = &elec_cfg_gpio,
        .function    = fn,
    };
    gpio_pin_config_t pin_cfg = {
        .out_en        = false,
        .int_en        = int_en,
        .int_mask      = false,
        .edge_int      = false,
        .both_edge_int = false,
        .level         = GPIO_INT_LEVEL_LOW,
        .debounce      = false,
    };

    pinmux_config_all(&cfg_gpio_pin);

    rc = gpio_pin_set_config(port, pin_mask, &pin_cfg);
    if (rc != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_set_config() failed for port %u with %d\n", port, rc);
        return -1;
    }

    rc = gpio_pin_clear_int(port, pin_mask);
    if (rc != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_clear_int() failed for port %u with %d\n", port, rc);
        return -1;
    }

    /* Enable GPIO interrupt */
    rc = gpio_pin_enable_int(port, pin_mask, int_en);
    if (rc != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_enable_int() failed for port %u with %d\n", port, rc);
        return -1;
    }


    LOG_DEBUG(LOG_MOD_GPIO, "Configured GPIO wakeup pin (port=%u pin=%u)\n", port, pin);
    return 0;
}

/**
 * @brief Enable wakeup support on the board.
 *
 * Configures all GPIO pins listed in the GPIO wakeup table as wakeup input
 * sources, including Wi-Fi/BT and general GPIO wakeup pins used by the
 * system manager power flow.
 */
int32_t pm_board_enable_gpio_wakeup(void)
{
    uint32_t port_idx;
    uint32_t cfg_idx;
    int32_t rc;
    bool port_has_enabled_cfg;
    pinmux_status_en pstatus;
    gpio_wakeup_cfg_t *cfg;
    const pm_wakeup_src_t *gpio_src;

    gpio_src = pm_wakeup_get(PM_WAKEUP_GPIO);

    /* Now reconfigure the pins for wakeup */
    for (port_idx = 0U; port_idx < GPIO_WAKEUP_PORTS; port_idx++) {
        /* Clear stale wakeup GPIO interrupt state once per port before re-arm. */
        clear_port_wakeup_gpio_ints(port_idx);
        // NVIC_DisableIRQ(PERIF_GPIO0_IRQn + port_idx); // TODO: disable enable_irq for specific port pin to avoid further interrupt

        port_has_enabled_cfg = false;

        for (cfg_idx = 0U; cfg_idx < GPIO_WAKEUP_CFG_PINS; cfg_idx++) {

            cfg = &gpio_wakeup_cfg_table[port_idx][cfg_idx];
            if (cfg->pin_mask == 0U) {
                continue;
            }

            cfg->allow_by_policy = false;
            if ((gpio_src != NULL) && gpio_src->enabled) {
                if (gpio_src->gpio.mode == PM_GPIO_WAKE_SINGLE) {
                    cfg->allow_by_policy = (cfg->pin == gpio_src->gpio.gpio_num);
                } else {
                    cfg->allow_by_policy = ((cfg->pin_mask & gpio_src->gpio.gpio_mask) != 0U);
                }
            }

            if (!cfg->allow_by_policy) {
                cfg->pin_configured = false;
                continue;
            }

            port_has_enabled_cfg = true;

            /* Read and save the original pinmux function */
            pstatus = pinmux_get_pin_function(cfg->pin,
                                              &cfg->original_function);
            if (pstatus != PINMUX_OK) {
                LOG_ERROR(LOG_MOD_GPIO,
                          "failed to save pin function pin=%u with %d\n",
                          cfg->pin,
                          pstatus);
                return -1;
            }

            /* Read and save the original electrical configuration */
            pstatus = pinmux_get_pin_elec_config(cfg->pin,
                                                 &cfg->original_elec_config);
            if (pstatus != PINMUX_OK) {
                LOG_ERROR(LOG_MOD_GPIO,
                          "failed to save pin electrical config for pin=%u with %d\n",
                          cfg->pin,
                          pstatus);
                return -1;
            }

            /* Configure the GPIO pin as input for wakeup */
            rc = board_cfg_gpio_input(cfg->port,
                                      cfg->pin,
                                      cfg->pin_mask,
                                      cfg->function,
                                      true,
                                      cfg->callback);
            if (rc != 0) {
                LOG_ERROR(LOG_MOD_GPIO,
                          "board_cfg_gpio_input failed for wakeup GPIO (port=%u pin=%u) with %d\n",
                          cfg->port,
                          cfg->pin,
                          rc);
                cfg->pin_configured = false;
                port_has_enabled_cfg = false;
            } else {
                cfg->pin_configured = true;
                LOG_DEBUG(LOG_MOD_GPIO, "Enable GPIO wakeup pin (port=%u pin=%u)\n",
                         cfg->port,
                         cfg->pin);
            }
        }

        if (port_has_enabled_cfg) {
            NVIC_ClearPendingIRQ(PERIF_GPIO0_IRQn + port_idx);
            NVIC_EnableIRQ(PERIF_GPIO0_IRQn + port_idx);
        }
    }
    return 0;
}

/**
 * @brief Restore the original pinmux function and electrical config for GPIO wakeup pins.
 *
 * This function restores the original pinmux function and electrical parameters
 * for all configured GPIO wakeup pins after exiting low power mode.
 * Call this function after returning from low power mode.
 *
 * @return 0 on success, -1 if any write operation fails.
 */
int32_t pm_board_disable_gpio_wakeup(void)
{
    uint32_t port_idx;
    uint32_t cfg_idx;
    int32_t rc;
    pinmux_status_en pstatus;
    gpio_wakeup_cfg_t *cfg;

    for (port_idx = 0U; port_idx < GPIO_WAKEUP_PORTS; port_idx++) {
        for (cfg_idx = 0U; cfg_idx < GPIO_WAKEUP_CFG_PINS; cfg_idx++) {

            cfg = &gpio_wakeup_cfg_table[port_idx][cfg_idx];
            if ((cfg->pin_mask == 0U) || (!cfg->pin_configured)) {
                continue;
            }

            rc = gpio_pin_enable_int(cfg->port, cfg->pin_mask, false);
            if (rc != GPIO_OK) {
                LOG_ERROR(LOG_MOD_GPIO,
                          "gpio_pin_enable_int(false) failed for port %u with %d\n",
                          cfg->port,
                          rc);
            }
            rc = gpio_pin_clear_int(cfg->port, cfg->pin_mask);
            if (rc != GPIO_OK) {
                LOG_ERROR(LOG_MOD_GPIO,
                          "gpio_pin_clear_int() failed for port %u with %d\n",
                          cfg->port,
                          rc);
            }
            
            NVIC_ClearPendingIRQ(PERIF_GPIO0_IRQn + port_idx);
            NVIC_DisableIRQ(PERIF_GPIO0_IRQn + port_idx);
            cfg->pin_configured = false;
            cfg->allow_by_policy = false;
            /* Restore the original pinmux function */
            pstatus = pinmux_set_pin_function(cfg->pin, cfg->original_function);
            if (pstatus != PINMUX_OK) {
                LOG_ERROR(LOG_MOD_GPIO,
                            "restore pin function failed pin=%u status %d\n",
                            cfg->pin,
                            pstatus);
            }

            /* Restore the original electrical configuration */
            pstatus = pinmux_set_pin_elec_config(cfg->pin,  &cfg->original_elec_config);
            if (pstatus != PINMUX_OK) {
                LOG_ERROR(LOG_MOD_GPIO,
                            "restore pinmux elec_config failed pin=%u status %d\n",
                            cfg->pin,
                            pstatus);
            }
            LOG_DEBUG(LOG_MOD_GPIO, "Restored pinmux config for GPIO wakeup pin (port=%u pin=%u)\n",
                     cfg->port,
                     cfg->pin);
        }
    }

    return 0;
}


/**
 * @brief Check one wakeup config array for a pending interrupt on gpio_port.
 *
 * Scans up to @p count entries in @p table. If an asserted interrupt is found,
 * clears it, disables it, invokes the per-pin callback, and returns true.
 *
 * @param gpio_port   Port number passed into the ISR.
 * @param table       Array of gpio_wakeup_cfg_t entries to scan.
 * @param count       Number of entries in @p table.
 * @return true if a pending interrupt was found and handled, false otherwise.
 */
static bool scan_wakeup_cfg(int32_t gpio_port,
                             gpio_wakeup_cfg_t *table,
                             uint32_t count)
{
    int32_t rc;
    uint32_t cfg_idx;

    for (cfg_idx = 0U; cfg_idx < count; cfg_idx++) {
        bool stat_gpio = false;
        gpio_wakeup_cfg_t *cfg = &table[cfg_idx];

        if ((cfg->pin_mask == 0U) || (!cfg->pin_configured)) {
            continue;
        }
        /* Only handle pins that belong to the port that fired */
        if ((int32_t)cfg->port != gpio_port) {
            continue;
        }

        if ((rc = gpio_get_pin_int_stat(cfg->port, cfg->pin_mask, false,
                                        &stat_gpio)) != GPIO_OK) {
            continue;
        }

        if (stat_gpio) {
            gpio_pin_clear_int(cfg->port, cfg->pin_mask);
            if ((rc = gpio_pin_enable_int(cfg->port, cfg->pin_mask, false)) != GPIO_OK) {
                LOG_ERROR(LOG_MOD_GPIO,
                          "GPIO handler failed port=%u pin_mask=0x%x status %d\n",
                          cfg->port, cfg->pin_mask, rc);
                return true;
            }
            if (cfg->callback != NULL) {
                cfg->callback(cfg->port, cfg->pin, cfg->type);
            }
            return true;
        }
    }

    return false;
}

static void trigger_wakeup_event(int32_t gpio_port)
{
    if ((gpio_port < 0) || ((uint32_t)gpio_port >= GPIO_WAKEUP_PORTS)) {
        LOG_ERROR(LOG_MOD_GPIO,
                  "Invalid GPIO wakeup port index %d\n",
                  gpio_port);
        return;
    }

    /* Check SM active-mode wakeup table first */
    if (scan_wakeup_cfg(gpio_port,
                        gpio_wakeup_cfg_table[gpio_port],
                        GPIO_WAKEUP_CFG_PINS)) {
        return;
    }

    if ((gpio_port >= 0) && ((uint32_t)gpio_port < GPIO_WAKEUP_PORTS)) {
        /* No configured wakeup pin matched this port IRQ. Clear any pending
         * NVIC state and ensure the port IRQ is enabled before returning. */
        NVIC_ClearPendingIRQ(PERIF_GPIO0_IRQn + gpio_port);
	    NVIC_EnableIRQ(PERIF_GPIO0_IRQn + gpio_port);
        LOG_WARNING(LOG_MOD_GPIO,
                    "Unhandled GPIO wakeup IRQ on port %d; masked port IRQ to avoid storm\n",
                    gpio_port);
    }
}

static void trigger_aon_mcu_wakeup_event(void)
{
    uint32_t cfg_idx;

    for (cfg_idx = 0U; cfg_idx < AON_MCU_WAKEUP_CFG_PINS; cfg_idx++) {
        gpio_wakeup_cfg_t *cfg = &aon_mcu_wakeup_cfg[cfg_idx];

        if (cfg->pin_mask == 0U) {
            continue;
        }

        if (scan_wakeup_cfg((int32_t)cfg->port,
                            aon_mcu_wakeup_cfg,
                            AON_MCU_WAKEUP_CFG_PINS)) {
            return;
        }
    }
}

/**
 * \brief   Handles the GPIO0 interrupt.
 *
 * Clears the interrupt source, disables further GPIO0 interrupts, and marks
 * the Port 0 wakeup source as asserted.
 */
ISR_CODE void PERIF_GPIO0_Handler(void)
{
    LOG_DEBUG(LOG_MOD_GPIO, "g0\n");
    NVIC_DisableIRQ(PERIF_GPIO0_IRQn + GPIO_PORT0);
    trigger_wakeup_event(GPIO_PORT0);
}

/**
 * \brief   Handles the GPIO1 interrupt.
 *
 * Clears the interrupt source, disables further GPIO1 interrupts, and marks
 * GPIO wakeup as asserted.
 */
ISR_CODE void PERIF_GPIO1_Handler(void)
{
    NVIC_DisableIRQ(PERIF_GPIO0_IRQn + GPIO_PORT1);
    trigger_wakeup_event(GPIO_PORT1);
}

/**
 * \brief   Handles the GPIO2 interrupt.
 *
 * Clears the interrupt source, disables further GPIO2 interrupts, and marks
 * GPIO wakeup as asserted.
 */
ISR_CODE void PERIF_GPIO2_Handler(void)
{
    NVIC_DisableIRQ(PERIF_GPIO0_IRQn + GPIO_PORT2);
    LOG_DEBUG(LOG_MOD_GPIO, "g2\n");
    trigger_wakeup_event(GPIO_PORT2);
}

ISR_CODE void GPIO_0_WAKEUP_Handler(void)
{
    NVIC_DisableIRQ(GPIO_WAKE_REQ_0_IRQn);
    trigger_aon_mcu_wakeup_event();
    pinmux_set_pin_function(GPIO7, GPIO7__URT0_RXD);
}

ISR_CODE void GPIO_1_WAKEUP_Handler(void)
{
    NVIC_DisableIRQ(GPIO_WAKE_REQ_1_IRQn);
}

ISR_CODE void GPIO_2_WAKEUP_Handler(void)
{
    NVIC_DisableIRQ(GPIO_WAKE_REQ_2_IRQn);
}

ISR_CODE void GPIO_3_WAKEUP_Handler(void)
{
    NVIC_DisableIRQ(GPIO_WAKE_REQ_3_IRQn);
}

ISR_CODE void GPIO_4_WAKEUP_Handler(void)
{

    NVIC_DisableIRQ(GPIO_WAKE_REQ_4_IRQn);
    /* Fall through to AON MCU deep-sleep wakeup table */
    trigger_aon_mcu_wakeup_event();
}

/**
 * @brief Perform board-specific cold boot flow based on boot source.
 *
 * Determines the boot source and executes the corresponding boot flow
 * such as XSPI or eMMC boot.
 *
 * @return SM_STATUS_OK on success, negative value on failure.
 */
sm_status_en handle_cold_boot_impl(void)
{
    sm_status_en rc = SM_STATUS_OK;
    boot_src_t boot_src;

    config_active_interface(ACTIVE_INTERFACE_LAST);

    /* Check boot source */
    boot_src = read_boot_src();

    if (boot_src == BOOT_SRC_SPI_NOR || boot_src == BOOT_SRC_SPI_NAND) {
        if (!(boot_src == BOOT_SRC_SPI_NAND)) {
#if CONFIG_MODULE_SDIO_ENABLED
            rc = sd_boot_flow();
            if (rc == 0) {
                return rc;
            }
            LOG_INFO(LOG_MOD_SYSTEM, "SD boot flow failed (rc=%d), falling back to XSPI boot flow\n", rc);
#endif /* CONFIG_MODULE_SDIO_ENABLED */
        }
        rc = xspi_boot_flow(boot_src);
    } else if (boot_src == BOOT_SRC_EMMC) {
        rc = emmc_boot_flow();
    } else {
        config_active_interface(ACTIVE_INTERFACE_USB);
    }

    return rc;
}
