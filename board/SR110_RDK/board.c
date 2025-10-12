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
/*******************************************************************************
*                          Macro Definitions
*******************************************************************************/

/******************************************************************************
 *                                Pinmux Section
*******************************************************************************/

#define PINMUX_TASK_STACK_DEPTH        2048
#define PINMUX_TASK_PRIORITY           1

static StaticTask_t xTaskBufferPinmux;
static StackType_t xStackPinmux[PINMUX_TASK_STACK_DEPTH];

/**
 * @brief Electrical configuration structures per pin.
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

static pinmux_elec_config_t elec_cfg_rst_default = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_UP,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
};

/**
 * @brief Pin configuration table used sat boot-up.
 */
static const pinmux_config_all_t default_pins_config_table[] = {
{ .pin_name = I2C_SLV_SDA,     .function = I2C_SLV_SDA__GPIO44,      .elec_config = &elec_cfg_default     },
{ .pin_name = I2C_SLV_SCL,     .function = I2C_SLV_SCL__GPIO45,      .elec_config = &elec_cfg_default     },
{ .pin_name = I3C_SLV_SDA,     .function = I3C_SLV_SDA__GPIO46,      .elec_config = &elec_cfg_default     },
{ .pin_name = I3C_SLV_SCL,     .function = I3C_SLV_SCL__GPIO47,      .elec_config = &elec_cfg_default     },
{ .pin_name = I2C_PMU_SCL,     .function = I2C_PMU_SCL__I2C_PMU_SCL, .elec_config = &elec_cfg_default     },
{ .pin_name = I2C_PMU_SDA,     .function = I2C_PMU_SDA__I2C_PMU_SDA, .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_SLV_MISO,    .function = SPI_SLV_MISO__GPIO0,      .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_SLV_CS,      .function = SPI_SLV_CS__GPIO3,        .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_SLV_MOSI,    .function = SPI_SLV_MOSI__AON_GPI0,   .elec_config = &elec_cfg_default     },
{ .pin_name = SPI_SLV_CLK,     .function = SPI_SLV_CLK__AON_GPO1,    .elec_config = &elec_cfg_default     },
{ .pin_name = RESET_N,         .function = RESET_N__RESET_N,         .elec_config = &elec_cfg_rst_default },
{ .pin_name = CIU_VSYNC,       .function = CIU_VSYNC__GPIO4,         .elec_config = &elec_cfg_default     },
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
 * @brief Call this in SDK boot to apply pinmux configuration.
 */
void board_pinmux_init(void)
{
    pinmux_config_all_mult(default_pins_config_table,
                           sizeof(default_pins_config_table) / sizeof(default_pins_config_table[0]));
}

#if CONFIG_MODULE_I2C_ENABLED

/******************************************************************************
 *                                I2C Section
*******************************************************************************/

/*
* Returns the appropriate I2C instance based on the active board revision
* configuration.
*
* This function abstracts the board-specific I2C instance selection logic.
* - For CONFIG_SR110_RDK_REV_B, returns I2CM0
* - For CONFIG_SR110_RDK_REV_C, returns I2CM1
*
* \return
* i2c_instance_en - Selected I2C instance identifier (e.g., I2CM0, I2CM1).
*/
i2c_instance_en board_get_i2c_instance(void)
{
#if CONFIG_SR110_RDK_REV_C
    return I2CM1;
#else
    return I2CM0;
#endif
}

#endif /* CONFIG_MODULE_I2C_ENABLED */
