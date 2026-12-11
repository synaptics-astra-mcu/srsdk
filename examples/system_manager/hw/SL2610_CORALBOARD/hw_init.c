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
#include "pm_wakeup.h"
#if CONFIG_MODULE_PMIC_ENABLED
#include "voltage.h"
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
{ .pin_name = GPIO24,          .function = GPIO24__XSPI_CLKn,        .elec_config = &elec_cfg_xspi     },
{ .pin_name = GPIO25,          .function = GPIO25__XSPI_DQS,          .elec_config = &elec_cfg_xspi     },
};

/**
 * @brief GPIO wakeup sources configured by system manager.
 *
 * This table includes all GPIO pins used as wakeup sources, including
 * Wi-Fi/BT wakeup and general GPIO wakeup pins.
 */
static gpio_wakeup_cfg_t gpio_wakeup_cfg_table[GPIO_WAKEUP_PORTS][GPIO_WAKEUP_CFG_PINS] = {
    [GPIO_PORT0] = {
        { .port = GPIO_PORT0, .pin = GPIO1, .pin_mask = GPIO_1, .function = GPIO1__GPIO1, .type = PM_WAKEUP_SOURCE_WIFI },
        { .port = GPIO_PORT0, .pin = GPIO0, .pin_mask = GPIO_0, .function = GPIO0__GPIO0, .type = PM_WAKEUP_SOURCE_WOL },
    }
};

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
    /* HW power monitor is not supported */
    return 0;
}

void app_pinmux_init(void)
{
    pinmux_config_all_mult(default_pins_config_table,
                           sizeof(default_pins_config_table) / sizeof(default_pins_config_table[0]));

}

void app_board_init(void)
{
    app_pinmux_init();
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
 * @param fn Pinmux function to be applied.
 *
 * @return 0 on success, -1 on failure.
 */
int32_t board_cfg_gpio_input(uint32_t port, uint32_t pin, uint32_t pin_mask, pinmux_functions_en fn)
{
    int32_t rc;
    static uint32_t initialized_port_mask = 0U;
    static uint64_t configured_pinmux_mask = 0ULL;
    uint32_t port_bit;
    uint64_t pinmux_bit;

    port_bit = (1U << port);
    pinmux_bit = (1ULL << pin);

    /* enable GPIO PORT */
    if ((initialized_port_mask & port_bit) == 0U) {
        rc = gpio_init(port);
        if (rc != GPIO_OK) {
            LOG_ERROR(LOG_MOD_GPIO, "gpio_init(%u) failed with %d\n", port, rc);
            return -1;
        }
        initialized_port_mask |= port_bit;
    }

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
        .int_en        = true,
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

    /* Enable GPIO interrupt */
    rc = gpio_pin_enable_int(port, pin_mask, true);
    if (rc != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_enable_int(true) failed for port %u with %d\n", port, rc);
        return -1;
    }

    NVIC_EnableIRQ(PERIF_GPIO0_IRQn+port);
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
    pinmux_status_en pstatus;
    gpio_wakeup_cfg_t *cfg;
    const pm_wakeup_src_t *gpio_src;

    gpio_src = pm_wakeup_get(PM_WAKEUP_GPIO);

    /* Now reconfigure the pins for wakeup */
    for (port_idx = 0U; port_idx < GPIO_WAKEUP_PORTS; port_idx++) {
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
                                      cfg->function);
            if (rc != 0) {
                LOG_ERROR(LOG_MOD_GPIO,
                          "board_cfg_gpio_input failed for wakeup GPIO (port=%u pin=%u) with %d\n",
                          cfg->port,
                          cfg->pin,
                          rc);
                cfg->pin_configured = false;
            } else {
                cfg->pin_configured = true;
                LOG_DEBUG(LOG_MOD_GPIO, "Enable GPIO wakeup pin (port=%u pin=%u)\n",
                         cfg->port,
                         cfg->pin);
            }
        }
    }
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
    pinmux_status_en pstatus;
    gpio_wakeup_cfg_t *cfg;

    for (port_idx = 0U; port_idx < GPIO_WAKEUP_PORTS; port_idx++) {
        for (cfg_idx = 0U; cfg_idx < GPIO_WAKEUP_CFG_PINS; cfg_idx++) {

            cfg = &gpio_wakeup_cfg_table[port_idx][cfg_idx];
            if ((cfg->pin_mask == 0U) || (!cfg->pin_configured)) {
                continue;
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

static void trigger_wakeup_event(int32_t gpio_port)
{
    int32_t rc;
    uint32_t cfg_idx;

    for (cfg_idx = 0U; cfg_idx < GPIO_WAKEUP_CFG_PINS; cfg_idx++) {
        bool stat_gpio = false;
        uint32_t gpio_pin;

        gpio_wakeup_cfg_t *cfg = &gpio_wakeup_cfg_table[gpio_port][cfg_idx];
        if ((cfg->pin_mask == 0U) || (!cfg->pin_configured)) {
            continue;
        }

        gpio_port = cfg->port;
        gpio_pin = cfg->pin_mask;

        if ((rc = gpio_get_pin_int_stat(gpio_port, gpio_pin, false, &stat_gpio)) != GPIO_OK) {
            continue;
        }

        if (stat_gpio) {

            gpio_pin_clear_int(gpio_port, gpio_pin);
            if ((rc = gpio_pin_enable_int(gpio_port, gpio_pin, false)) != GPIO_OK) {
                LOG_ERROR(LOG_MOD_GPIO,
                          "GPIO handler failed port=%u pin_mask=0x%x status %d\n",
                          gpio_port,
                          gpio_pin,
                          rc);
                return;
            }

            /* signal wakeup event to the wakeup task with source context */
            pm_wakeup_gpio_notify_from_isr(cfg->port, cfg->pin, cfg->type);
            return;
        }
    }
}

int32_t sm_gpio_set_output(uint32_t port, uint32_t pin, uint32_t pin_mask, bool level)
{
    int32_t rc;
    static uint32_t initialized_port_mask = 0U;
    static uint64_t configured_pinmux_mask = 0ULL;
    uint32_t port_bit;
    uint64_t pinmux_bit;

    port_bit = (1U << port);
    pinmux_bit = (1ULL << pin);

    /* enable GPIO PORT */
    if ((initialized_port_mask & port_bit) == 0U) {
        rc = gpio_init(port);
        if (rc != GPIO_OK) {
            LOG_ERROR(LOG_MOD_GPIO, "gpio_init(%u) failed with %d\n", port, rc);
            return -1;
        }
        initialized_port_mask |= port_bit;
    }

    /* configure GPIO PIN */
    gpio_pin_config_t pin_cfg = {
        .out_en        = true,
        .int_en        = false,
        .int_mask      = false,
        .edge_int      = false,
        .both_edge_int = false,
        .level         = GPIO_INT_LEVEL_LOW,
        .debounce      = false,
    };

    rc = gpio_pin_set_config(port, pin_mask, &pin_cfg);
    if (rc != GPIO_OK) {
        LOG_ERROR(LOG_MOD_GPIO, "gpio_pin_set_config() failed for port %u with %d\n", port, rc);
        return -1;
    }
    gpio_pin_write(port, pin_mask, level);

    LOG_DEBUG(LOG_MOD_GPIO, "GPIO output (port=%u pin=%u) level %s\n", port, pin, level ? "HIGH" : "LOW");
    return 0;
}


/**
 * \brief   Handles the GPIO0 interrupt.
 *
 * Clears the interrupt source, disables further GPIO0 interrupts, and marks
 * the Port 0 wakeup source as asserted.
 */
ISR_CODE void PERIF_GPIO0_Handler(void)
{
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
    trigger_wakeup_event(GPIO_PORT2);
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
#if CONFIG_APP_SD_BOOT_ENABLED
        if (boot_src == BOOT_SRC_SPI_NOR) {
            rc = sd_boot_flow();
            if (rc == 0) {
                return rc;
            }
            LOG_INFO(LOG_MOD_SYSTEM, "SD boot flow failed (rc=%d), falling back to XSPI boot flow\n", rc);
        }
#endif
        rc = xspi_boot_flow(boot_src);
    } else if (boot_src == BOOT_SRC_EMMC) {
        rc = emmc_boot_flow();
    } else {
        config_active_interface(ACTIVE_INTERFACE_USB);
    }

    return rc;
}
