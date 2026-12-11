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

/*******************************************************************************
*                          function Definitions
*******************************************************************************/

/******************************************************************************
 *                                Pinmux Section
*******************************************************************************/

#define PINMUX_TASK_STACK_DEPTH        2048
#define PINMUX_TASK_PRIORITY           1

static StaticTask_t xTaskBufferPinmux;
static StackType_t xStackPinmux[PINMUX_TASK_STACK_DEPTH];

/**
 * \brief Electrical configuration structures per pin.
 */

// Default electrical config template
static pinmux_elec_config_t elec_cfg_default = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_DISABLED,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

/**
 * \brief Pin configuration table used sat boot-up.
 */
static const pinmux_config_all_t default_pins_config_table[] = {
{ .pin_name = I2C_SLV_SDA,     .function = I2C_SLV_SDA__UART0_TX,    .elec_config = &elec_cfg_default     },
{ .pin_name = I2C_SLV_SCL,     .function = I2C_SLV_SCL__UART0_RX,    .elec_config = &elec_cfg_default     },
{ .pin_name = I3C_SLV_SDA,     .function = I3C_SLV_SDA__GPIO46,      .elec_config = &elec_cfg_default     },
{ .pin_name = I3C_SLV_SCL,     .function = I3C_SLV_SCL__GPIO47,      .elec_config = &elec_cfg_default     },
{ .pin_name = I2C_PMU_SCL,     .function = I2C_PMU_SCL__I2C_PMU_SCL, .elec_config = &elec_cfg_default     },
{ .pin_name = I2C_PMU_SDA,     .function = I2C_PMU_SDA__I2C_PMU_SDA, .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_SLV_MISO,    .function = SPI_SLV_MISO__GPIO0,      .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_SLV_CS,      .function = SPI_SLV_CS__GPIO3,        .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_SLV_MOSI,    .function = SPI_SLV_MOSI__AON_GPI0,   .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_SLV_CLK,     .function = SPI_SLV_CLK__AON_GPO1,    .elec_config = &elec_cfg_default     },
{ .pin_name = RESET_N,         .function = RESET_N__RESET_N,         .elec_config = &elec_cfg_default     },
{ .pin_name = CIU_VSYNC,       .function = CIU_VSYNC__UART0_CTS,     .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO9,           .function = GPIO9__JTAG_TDO,          .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO8,           .function = GPIO8__JTAG_TDI,          .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO5,           .function = GPIO5__JTAG_TRSTN,        .elec_config = &elec_cfg_default     },
{ .pin_name = CIU_D3,          .function = CIU_D3__GPIO10,           .elec_config = &elec_cfg_default     },
{ .pin_name = CLK32K_IN_PIN,   .function = CLK32K_IN_PIN__GPIO40,    .elec_config = &elec_cfg_default     },
{ .pin_name = CLKOUT0,         .function = CLKOUT0__CLKOUT0,         .elec_config = &elec_cfg_default     },
{ .pin_name = SD0_CMD,         .function = SD0_CMD__GPIO25,          .elec_config = &elec_cfg_default     },
{ .pin_name = SD0_D0,          .function = SD0_D0__GPIO27,           .elec_config = &elec_cfg_default     },
{ .pin_name = SD0_CLK,         .function = SD0_CLK__GPIO26,          .elec_config = &elec_cfg_default     },
{ .pin_name = SD0_D1,          .function = SD0_D1__GPIO28,           .elec_config = &elec_cfg_default     },
{ .pin_name = SD0_D2,          .function = SD0_D2__GPIO29,           .elec_config = &elec_cfg_default     },
{ .pin_name = SD0_D3,          .function = SD0_D3__GPIO30,           .elec_config = &elec_cfg_default     },
{ .pin_name = I2C0_MS_SDA,     .function = I2C0_MS_SDA__I2C0_MS_SDA, .elec_config = &elec_cfg_default     },
{ .pin_name = I2C0_MS_SCL,     .function = I2C0_MS_SCL__I2C0_MS_SCL, .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_MSTR_MOSI,   .function = SPI_MSTR_MOSI__UART1_TX,  .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_MSTR_CLK,    .function = SPI_MSTR_CLK__GPIO22,     .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_MSTR_CS,     .function = SPI_MSTR_CS__GPIO21,      .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_MSTR_MISO,   .function = SPI_MSTR_MISO__UART1_RX,  .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO6,           .function = GPIO6__GPIO6,             .elec_config = &elec_cfg_default     },
{ .pin_name = GPIO7,           .function = GPIO7__GPIO7,             .elec_config = &elec_cfg_default     },
{ .pin_name = CAMERA_MUTE,     .function = CAMERA_MUTE__CAMERA_MUTE, .elec_config = &elec_cfg_default     },
{ .pin_name = AUDIO_MUTE,      .function = AUDIO_MUTE__AUDIO_MUTE,   .elec_config = &elec_cfg_default     },
{ .pin_name = SD1_CMD,         .function = SD1_CMD__GPIO34,          .elec_config = &elec_cfg_default     },
{ .pin_name = SD1_CLK,         .function = SD1_CLK__GPIO35,          .elec_config = &elec_cfg_default     },
{ .pin_name = SD1_D0,          .function = SD1_D0__JTAG_TDI,         .elec_config = &elec_cfg_default     },
{ .pin_name = SD1_D1,          .function = SD1_D1__JTAG_TDO,         .elec_config = &elec_cfg_default     },
{ .pin_name = SD1_D2,          .function = SD1_D2__GPIO38,           .elec_config = &elec_cfg_default     },
{ .pin_name = SD1_D3,          .function = SD1_D3__GPIO39,           .elec_config = &elec_cfg_default     },
{ .pin_name = I2S_DI,          .function = I2S_DI__GPIO20,           .elec_config = &elec_cfg_default     },
{ .pin_name = I2S_DO,          .function = I2S_DO__GPIO19,           .elec_config = &elec_cfg_default     },
{ .pin_name = I2S_FSYNC,       .function = I2S_FSYNC__GPIO18,        .elec_config = &elec_cfg_default     },
{ .pin_name = I2S_BCLK,        .function = I2S_BCLK__GPIO17,         .elec_config = &elec_cfg_default     },
};

/**
 * \brief Call this in SDK boot to apply pinmux configuration.
 */
void board_pinmux_init(void)
{
    pinmux_config_all_mult(default_pins_config_table,
                            sizeof(default_pins_config_table) / sizeof(default_pins_config_table[0]));
}

/******************************************************************************
 *                               UART Section
*******************************************************************************/

#if CONFIG_MODULE_UART_ENABLED

/**
 * \brief Check if UART is available for host API
 * \return uart_instance_en UART Instance , UART_COUNT otherwise
 */
uart_instance_en board_get_uart_instance(void)
{
    return UART0; /* UART0 is enabled on EVB board */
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
* - For CONFIG_SR110_EVB, returns I2C0
*
* \return
* i2c_instance_en - Selected I2C instance identifier (e.g., I2C0).
*/
i2c_instance_en board_get_i2c_instance(void)
{
    return I2C0;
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
 * \brief Board specific initialization
 */
void board_init(void)
{
    /*UART mux configuration*/
    board_config_uart_port();

#if CONFIG_MODULE_I2C_ENABLED
    /* mux config for I2C master */
    board_config_i2c_mux();
#endif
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

#endif /* CONFIG_MODULE_IO_EXPANDER_ENABLED */
