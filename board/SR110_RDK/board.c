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
#include "logger.h"
#include "syna_device.h"
#include "board.h"
#include "pinmux.h"
#include "uart.h"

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
    [LOGGER_IF_UART_2]          = { .uart_id = UART_COUNT },
    [LOGGER_IF_UART_2_CONSOLE]  = { .uart_id = UART_COUNT },
    [LOGGER_IF_UART_3]          = { .uart_id = UART_COUNT },
    [LOGGER_IF_UART_3_CONSOLE]  = { .uart_id = UART_COUNT },
    [LOGGER_IF_UART_LP]         = { .uart_id = UARTLP},
    [LOGGER_IF_UART_LP_CONSOLE] = { .uart_id = UARTLP},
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
* - For CONFIG_SR110_RDK_REV_B, returns I2C0
* - For CONFIG_SR110_RDK_REV_C / CONFIG_SR110_RDK_REV_E, returns I2C1
*
* \return
* i2c_instance_en - Selected I2C instance identifier (e.g., I2C0).
*/
i2c_instance_en board_get_i2c_instance(void)
{
#if CONFIG_SR110_RDK_REV_C || CONFIG_SR110_RDK_REV_E
    return I2C1;
#else
    return I2C0;
#endif
}

#endif /* CONFIG_MODULE_I2C_ENABLED */

void board_configure_iif_pinmux(void)
{
#if CONFIG_SENSOR_TYPE_SERIAL
    pinmux_set_pin_function(GPIO6, GPIO6__CIU_BCLK);
    pinmux_set_pin_function(GPIO7, GPIO7__CIU_D0);
#else
    pinmux_set_pin_function(CIU_VSYNC, CIU_VSYNC__CIU_VSYNC);
    pinmux_set_pin_function(GPIO5, GPIO5__CIU_HSYNC);
    pinmux_set_pin_function(GPIO6, GPIO6__CIU_BCLK);
    pinmux_set_pin_function(GPIO7, GPIO7__CIU_D0);
    pinmux_set_pin_function(GPIO8, GPIO8__CIU_D1);
    pinmux_set_pin_function(GPIO9, GPIO9__CIU_D2);
    pinmux_set_pin_function(CIU_D3, CIU_D3__CIU_D3);
    pinmux_set_pin_function(SPI_MSTR_CS, SPI_MSTR_CS__CIU_D4);
    pinmux_set_pin_function(SPI_MSTR_CLK, SPI_MSTR_CLK__CIU_D5);
    pinmux_set_pin_function(CIU_D6, CIU_D6__CIU_D6);
    pinmux_set_pin_function(CIU_D7, CIU_D7__CIU_D7);
#endif
}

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

    if(cfg) {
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

/**
 *
 * This function enables or disables the Wi-Fi power regulator by:
 * - Driving a GPIO pin on an external I2C I/O expander.
 * - Reconfiguring the JTAG_TCK pin as GPIO31.
 * - Configuring GPIO31 as an output and driving it low.
 *
 * The I/O expander GPIO (port 0, GPIO 7) is set according to the input value.
 *
 * \param val
 * Regulator control value.
 *
 */
int board_wifi_reg_on(int val)
{
    io_exp_configs i2c_exp_cfg={0};

    i2c_exp_cfg.i2c_instance = board_get_i2c_instance();
    i2c_exp_cfg.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;
    i2c_exp_cfg.expander_type = PI4IOE5V6416;

    i2c_exp_cfg.gpio_id = 7;
    i2c_exp_cfg.port = 0;
    i2c_exp_cfg.value = val ? 1 : 0;
    io_exp_gpio_out_set(&i2c_exp_cfg);


    pinmux_functions_en pin_func;
    pinmux_get_pin_function(JTAG_TCK, &pin_func);

    pinmux_set_pin_function(JTAG_TCK, JTAG_TCK__GPIO31);

    gpio_pin_config_t pin_cfg;
    pin_cfg.out_en        = true;
    pin_cfg.int_en        = false;
    pin_cfg.int_mask      = false;
    pin_cfg.edge_int      = true;
    pin_cfg.both_edge_int = false;
    pin_cfg.level         = 1;
    pin_cfg.debounce      = false;
    gpio_pin_set_config(0, GPIO_31, &pin_cfg);

    gpio_pin_write(0, GPIO_31, 0);

    return 0;
}

/**
 *
 * This callback enables the interrupt for GPIO pin 3 on GPIO instance 0.
 * It retrieves the current GPIO configuration, updates the interrupt enable
 * flag, and writes the configuration back to the hardware.
 *
 * \param data
 * User-provided context pointer (currently unused).
 *
 */
void board_mhd_intr_callback(void * data) {
    gpio_pin_config_t pin_cfg;
    gpio_pin_get_config(0, GPIO_3, &pin_cfg);
    pin_cfg.int_en        = true;
    gpio_pin_set_config(0, GPIO_3, &pin_cfg);
}

/**
 *
 * This function performs the following operations:
 * - Reconfigures the SPI slave chip-select pin as GPIO3 using pinmux.
 * - Configures GPIO3 (instance 0) as an input with edge-triggered interrupt enabled.
 * - Configures GPIO 6 on port 1 of the external I2C IO expander as an input.
 * - Enables interrupt generation for the IO expander GPIO.
 * - Reads and logs the current interrupt status from the IO expander.
 *
 * This API is typically used during board bring-up to enable and verify
 * OOB interrupt signaling between the IO expander and the SoC GPIO.
 *
 */
int32_t board_gpio_oob_handson_1(void)
{
    int32_t rc = ARM_DRIVER_OK;
    io_exp_configs i2c_exp_cfg={0};

    i2c_exp_cfg.i2c_instance = board_get_i2c_instance();
    i2c_exp_cfg.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;
    i2c_exp_cfg.expander_type = PI4IOE5V6416;

    static pinmux_elec_config_t pin_cfg_gpio_3 = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = false,
    .enable_schmitt_trig = false,
    };
    static pinmux_config_all_t cfg_gpio_3=
    {
        .pin_name    = SPI_SLV_CS,
        .elec_config = &pin_cfg_gpio_3,
        .function    = SPI_SLV_CS__GPIO3,
    };
    pinmux_config_all(&cfg_gpio_3);

    gpio_pin_config_t pin_cfg;
    pin_cfg.out_en        = false;
    pin_cfg.int_en        = true;
    pin_cfg.int_mask      = false;
    pin_cfg.edge_int      = true;
    pin_cfg.both_edge_int = false;
    pin_cfg.level         = 1;
    pin_cfg.debounce      = false;
    gpio_pin_set_config(0, GPIO_3, &pin_cfg);

    i2c_exp_cfg.gpio_id = 6;
    i2c_exp_cfg.port = 1;

    if ((rc = io_exp_gpio_input_set(&i2c_exp_cfg)) != ARM_DRIVER_OK)
    {
        LOG_ERROR(LOG_MOD_SYSTEM,"i2c_exp_gpio_inp_set() failed gpio_id:%d! rc = %d\n", i2c_exp_cfg.gpio_id, rc);
    }

    i2c_exp_cfg.gpio_id = 6;
    i2c_exp_cfg.port = 1;

    if ((rc = io_exp_gpio_interrupt_set(&i2c_exp_cfg)) != ARM_DRIVER_OK)
    {
        LOG_ERROR(LOG_MOD_SYSTEM,"io_exp_gpio_interrupt_set() failed gpio_id:%d! rc = %d\n", i2c_exp_cfg.gpio_id, rc);
    }

    i2c_exp_cfg.value = -1;

    if ((rc = io_exp_gpio_interrupt_get(&i2c_exp_cfg)) != ARM_DRIVER_OK)
    {
        LOG_ERROR(LOG_MOD_SYSTEM,"io_exp_gpio_interrupt_get() failed gpio_id:%d! rc = %d\n", i2c_exp_cfg.gpio_id, rc);
    }

    LOG_INFO(LOG_MOD_SYSTEM, "rs.log.9 intr_status=%d\n", i2c_exp_cfg.value);
    return rc;
}

#endif /* CONFIG_MODULE_IO_EXPANDER_ENABLED */
