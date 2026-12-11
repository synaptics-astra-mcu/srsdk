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
 * \file	board.c
 *
 * \brief	Contains board related initalizations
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
#if CONFIG_MODULE_PMIC_ENABLED
#include "voltage.h"
#endif
#if CONFIG_MODULE_IO_EXPANDER_ENABLED
#include "io_expander.h"
#endif
#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif /* CONFIG_MODULE_UART_ENABLED */
#if CONFIG_MODULE_DHL_DDR_ENABLED
#include "dhl_lib.h"
#endif /* CONFIG_MODULE_DHL_DDR_ENABLED */

/******************************************************************************
*                             Function definitions
******************************************************************************/
#if CONFIG_MODULE_DHL_DDR_ENABLED
ddr_status_t sys_ddr_read_cfg_sw_strap(uint32_t sw_strap, ddr_hw_param_t *ddr_hw_param)
{
    return DDR_INIT_ERROR_UNSUPPORTED;
}
#endif /* CONFIG_MODULE_DHL_DDR_ENABLED */

/**
 * \brief   Toggles the GPIO on the IO expander.
 *
 * \param   port The port number.
 * \param   gpio The GPIO ID.
 * \param   value The value to set (0 or 1).
 * \return  The result of the GPIO set operation.
 */
static int board_perip_ctrl(uint8_t port, uint8_t gpio, uint8_t value)
{
#if CONFIG_MODULE_IO_EXPANDER_ENABLED
    io_exp_configs exp_gpio_config = {
    .i2c_instance = I2C0,
    .expander_type = FXL6408,
    .exp_slv_addr = 0x43,
    .port = port,
    .gpio_id = gpio,
    .value = value
    };
    return io_exp_gpio_out_set(&exp_gpio_config);
#else
    return -1; /* IO Expander module not enabled */
#endif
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
static void board_pinmux_revision_cfg(void)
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
 * \details Base pinmux configuration is provided by the application through
 * its board-local hardware initialization layer. This board layer applies
 * only the board-revision dependent remaps and preserves this function as a
 * compatibility hook for callers that still invoke board pinmux setup here.
 */
__attribute__((weak)) void board_pinmux_init(void)
{
    /* Base pinmux configuration is now owned by the app layer. */
    board_pinmux_revision_cfg();
}

/**
 * \brief Power on SDRAM (DDR) at board level.
 *
 * \details Controls external GPIOs on the I/O expander (via
 * `board_perip_ctrl`) to enable DDR power rails (VDDM/VTT). The
 * function toggles port 0 GPIOs 2 and 3 low to assert power and logs the
 * result. Any non-zero return from the expander API is treated as an
 * error and reported via the logger.
 */
void board_sdram_poweron(void)
{
    int rc = 0;

    rc = board_perip_ctrl(0, 2, 0);
    rc |= board_perip_ctrl(0, 3, 0);
    if (rc != 0)
        LOG_ERROR(LOG_MOD_SYSTEM, "DDR ON failed\n");
    LOG_DEBUG(LOG_MOD_SYSTEM, "DDR ON\n");
}

/**
 * \brief Power off SDRAM (DDR) at board level.
 *
 * \details Uses the I/O expander (`board_perip_ctrl`) to disable DDR
 * power rails by driving port 0 GPIOs 2 and 3 high. The function logs
 * whether the operation succeeded or failed.
 */
void board_sdram_poweroff(void)
{
    int rc = 0;

    /* ##LPDISPLAY## 1. board level DDR4_VDDM_VTT_OFF */
    rc = board_perip_ctrl(0, 2, 1);
    rc |= board_perip_ctrl(0, 3, 1);
    if (rc != 0)
        LOG_ERROR(LOG_MOD_SYSTEM, "DDR OFF failed\n");
    LOG_DEBUG(LOG_MOD_SYSTEM, "DDR OFF\n");
}

/**
 * \brief Refresh SDRAM power/sequence.
 *
 * \details Performs a targeted toggle of the VTT control GPIO (port 0,
 * GPIO 3) via `board_perip_ctrl` to trigger a refresh/sequence
 * required by board-level DDR management. Logs success or failure.
 */
void board_sdram_refresh(void)
{
    int rc = 0;
    /* VTT off */
    rc = board_perip_ctrl(0, 3, 1);
    if (rc != 0)
        LOG_ERROR(LOG_MOD_SYSTEM, "DDR REFRESH failed\n");
    LOG_DEBUG(LOG_MOD_SYSTEM, "DDR refresh\n");
}

/**
 * \brief Power on SoC core voltage domain.
 *
 * \details Calls `vcore_on("VCORE", true)` to enable the SoC core power
 * domain and logs the action. This is part of bringing the SoC out of a
 * low-power state and must be coordinated with other power sequencing
 * steps elsewhere in the boot flow.
 */
void board_soc_poweron(void)
{
    int rc = 0;

    rc = board_perip_ctrl(0, 4, 0);
    if (rc != 0)
        LOG_ERROR(LOG_MOD_SYSTEM, "Standy off failed\n");

#if CONFIG_MODULE_PMIC_ENABLED
    vcore_on("VCORE", true);
#endif
    LOG_DEBUG(LOG_MOD_SYSTEM, "SoC core power ON\n");
}

/**
 * \brief Power off SoC core voltage domain.
 *
 * \details Calls `vcore_on("VCORE", false)` to disable the SoC core power
 * domain and logs the action. Use this when entering low-power or shutdown
 * sequences; other dependent subsystems should be quiesced prior to
 * calling this function.
 */
void board_soc_poweroff(void)
{
    int rc = 0;
#if CONFIG_MODULE_PMIC_ENABLED
    vcore_on("VCORE", false);
#endif
    rc = board_perip_ctrl(0, 4, 1);
    if (rc != 0)
        LOG_ERROR(LOG_MOD_SYSTEM, "Standy on failed\n");

}

/**
 * \brief Deassert board peripherals as part of boot/initialization flow.
 *
 * \details Placeholder for any peripheral deassertion required during
 * boot. Currently this function logs completion; platform-specific
 * deassert operations may be added here if needed by the board.
 */
void board_peripheral_deassert(void)
{
    /*It will happen as part of bootflow */
    return;
}

/**
 * \brief Assert board peripherals (prepare for power-off).
 *
 * \details Invokes `asoc_chip_ctrl_poweroff()` to apply SoC-level power
 * down register settings and assert peripherals as required during a
 * shutdown/power-off sequence.
 */
void board_peripheral_assert(void)
{
    return;
}

/******************************************************************************
 *                               UART Section
*******************************************************************************/

#if CONFIG_MODULE_UART_ENABLED

/**
 * \brief Check if UART is available for host API
 * \return uart_instance_en UART Instance , UART_COUNT otherwise
 *
 * \note On RDK board, UART0 is shared with DAP chip and is disabled
 */
uart_instance_en board_get_uart_instance(void)
{
    /* UART0 is shared by DAP chip and Application chip in RDK,
       hence UART0 is disabled in RDK */
    return UART_COUNT;
}

/**
 * \brief Logger UART instance look-up table.
 *
 * Format: { uart_id }
 * This table defines the UART instance associated with each logger interface.
 * Interfaces mapped to UART_COUNT indicate that no valid UART instance is available.
 */
logger_uart_info_t logger_uart_map[LOGGER_IF_LAST] = {
    [LOGGER_IF_UART_0]          = { .uart_id = UART0 },
    [LOGGER_IF_UART_1]          = { .uart_id = UART1 },
    [LOGGER_IF_UART_1_CONSOLE]  = { .uart_id = UART1 },
    [LOGGER_IF_UART_2]          = { .uart_id = UART2 },
    [LOGGER_IF_UART_2_CONSOLE]  = { .uart_id = UART2 },
    [LOGGER_IF_UART_3]          = { .uart_id = UART3 },
    [LOGGER_IF_UART_3_CONSOLE]  = { .uart_id = UART3 },
    [LOGGER_IF_UART_LP]         = { .uart_id = UART_COUNT},
    [LOGGER_IF_UART_LP_CONSOLE] = { .uart_id = UART_COUNT},
};

/**
 * \brief	Initialize the UART instances and sets config parameters
 * \return	Success/error status
 */
uint32_t board_uart_init(uart_instance_en id)
{
    uint32_t rc;
    uint32_t achieved_baudrate;
    uart_config_t ctl;

    if ((rc = uart_init(id)) != UART_OK)
        return rc;

    ctl.baud_rate = CONFIG_MODULE_UART_HIGH_BAUD_RATE;
    ctl.flow_control = 0;
    ctl.stop_bits = UART_STOP_BITS_ONE;
    ctl.parity = UART_PARITY_NONE;
    ctl.char_len = UART_CHAR_LEN_EIGHT;

    /* configure to UART mode: 8 bits, no parity, 1 stop bit, no flow control */
    if ((rc = uart_set_configuration(id, &ctl, &achieved_baudrate)) != UART_OK)
        return rc;

    return UART_OK;
}

uart_instance_en board_get_uart_logger_instance(int interface)
{
    if (interface < LOGGER_IF_CONSOLE_TEST || interface >= LOGGER_IF_LAST)
        return UART_COUNT;

    return logger_uart_map[interface].uart_id;
}

#endif /* CONFIG_MODULE_UART_ENABLED */

#if CONFIG_MODULE_I2C_ENABLED

/******************************************************************************
 *                                I2C Section
*******************************************************************************/

/*
* Returns the appropriate I2C instance based on the active board revision
* configuration.
*
* This function abstracts the board-specific I2C instance selection logic.
* - returns I2C0
*
* \return
* i2c_instance_en - Selected I2C instance identifier (e.g., I2C0).
*/
i2c_instance_en board_get_i2c_instance(void)
{
    return I2C0;
}

#endif /* CONFIG_MODULE_I2C_ENABLED */

/******************************************************************************
 *                                Board Init Section
*******************************************************************************/
/**
 * \brief Board-level hardware initialization hook.
 *
 * Default implementation is a no-op. Override in board-specific
 * files if board-level initialization is required.
 */
__attribute__((weak)) void board_init(void)
{
    /* Default: no board-level init required.
     * Override this function for board-specific initialization. */
}

#if CONFIG_MODULE_IO_EXPANDER_ENABLED

/*
* Sets the specified SDIO voltage control signal using the board abstraction
* layer.
*
* This function abstracts board-specific voltage control logic and allows
* the SDIO driver to request voltage changes without knowledge of whether
* the signal is driven via an IO expander or direct GPIO.
*
* \param signal
* sdio_gpio_signal_en - SDIO voltage signal to control.
*
* \param value
* uint8_t - Output value to apply to the voltage control signal.
*/
void board_sdio_set_voltage_signal(sdio_gpio_signal_en signal, uint8_t value)
{
    const sdio_vendor_expander_cfg_t *cfg =
        sdio_get_gpio_cfg(sdio_ioexp_table, SDIO_IOEXP_TABLE_SIZE,
                            SDIO_VENDOR_EXPANDER_TYPE, signal);

    if (cfg) {
        io_exp_configs exp_cfg = {
            .i2c_instance = board_get_i2c_instance(),
            .expander_type = cfg->expander_type,
            .exp_slv_addr = cfg->slave_addr,
            .gpio_id = cfg->gpio_id,
            .value = value,
            .port = cfg->port
        };
        io_exp_gpio_out_set(&exp_cfg);
    }
}

#endif /* CONFIG_MODULE_IO_EXPANDER_ENABLED */

#if CONFIG_MODULE_SDIO_ENABLED

/*
* Selects the SDIO instance to be used for boot operations based on
* board configuration.
*
* \return
* sdio_instance_en - Selected SDIO instance identifier.
*/
sdio_instance_en sd_boot_select_instance(void)
{
    return SDIO1;
}

#endif /* CONFIG_MODULE_SDIO_ENABLED */
