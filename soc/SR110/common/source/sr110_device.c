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
 * \file 	 sr110_device.c
 *
 * \brief	 This file contains Register and fields table (According to: aon_main_registers.h)
 *
 * \details  Structure defines for each register the values of its fields
 */


/*******************************************************************************
*                               Include files
*******************************************************************************/
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "syna_device.h"
#include "global_registers.h"
#include "hw_reg_macro.h"
#include "clk.h"
#include "pinmux.h"
#include "logger.h"
#if CONFIG_MODULE_I2C_ENABLED
#include "i2c.h"
#endif /* CONFIG_MODULE_I2C_ENABLED */
#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif /* CONFIG_MODULE_UART_ENABLED */
#include "hardware_reg.h"
#if CONFIG_MODULE_DMA_ENABLED
#include "dma_registers.h"
#endif /* CONFIG_MODULE_DMA_ENABLED */
#if CONFIG_MODULE_WATCHDOG_ENABLED
#include "watchdog.h"
#endif /* CONFIG_MODULE_WATCHDOG_ENABLED */
#if CONFIG_MODULE_XSPI_FLASH_ENABLED
#include "xspi_init_params.h"
#include "xspic.h"
#endif /* CONFIG_MODULE_XSPI_FLASH_ENABLED */

/*******************************************************************************
*                               IRQ Table
*******************************************************************************/
typedef int (*irq_func_t)(unsigned int param);

typedef struct {
    irq_func_t handler;
    unsigned int param;
} soc_irq_entry_t;

static soc_irq_entry_t g_soc_irq_table[IRQ_NUMBER_OF_INTERRUPTS_ENTRIES];

int soc_register_handler(uint32_t irq, irq_func_t handler, unsigned int param)
{
    if (irq >= IRQ_NUMBER_OF_INTERRUPTS_ENTRIES) {
        return -1;
    }
    g_soc_irq_table[irq].handler = handler;
    g_soc_irq_table[irq].param = param;
    return 0;
}

void soc_irq_arch_init(void)
{
    const uint32_t lowest_prio = ((1UL << __NVIC_PRIO_BITS) - 1UL);

    NVIC_SetPriority(PendSV_IRQn, lowest_prio);
    NVIC_SetPriority(SysTick_IRQn, lowest_prio);
}

/*******************************************************************************
*                               Array Definition
*******************************************************************************/
/**
* \brief Two dimensional array which defines the field value for each register
*/

const uint32_t registers_fields_table[PINMUX_BALL_NAME_LAST][REGISTER_FIELDS] =
{
/*  ball_num	module_base_address	register_offset	   field_offset	  control_register_offset    pinmux_reset_val */
	{I2C_SLV_SDA,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SDA_POS,    GLOBAL_I2C_SLV_SDACNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SDA_RESET},
	{I2C_SLV_SCL,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SCL_POS,    GLOBAL_I2C_SLV_SCLCNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__I2C_SLV_SCL_RESET},
	{I3C_SLV_SDA,	 GLOBAL_BASE_ADDRESS,	 GLOBAL_PINMUX_CNTL_BUS_OFFSET,	   GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SDA_POS,    GLOBAL_I3C_SLV_SDACNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SDA_RESET},
	{I3C_SLV_SCL,	 GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SCL_POS,    GLOBAL_I3C_SLV_SCLCNTL_OFFSET, 	 GLOBAL_PINMUX_CNTL_BUS__I3C_SLV_SCL_RESET},
	{SPI_SLV_MISO,   AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MISO_POS,    AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL_OFFSET,    SPI_SLV_MISO__UART0_TX},
	{SPI_SLV_CS,    AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CS_POS,    AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CS_RESET},
	{SPI_SLV_MOSI,    AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MOSI_POS,	AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL_OFFSET,    SPI_SLV_MOSI__UART0_RX},
	{SPI_SLV_CLK,    AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CLK_POS,    AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CLK_RESET},
	{CIU_VSYNC,    AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__CIU_VSYNC_POS,    AON_MAIN_AON_MAIN_CIU_VSYNCCNTL_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__CIU_VSYNC_RESET},
	{GPIO9,    AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO9_POS,    AON_MAIN_AON_MAIN_GPIO9CNTL_OFFSET, 	GPIO9__JTAG_TDO},
	{GPIO8,    AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO8_POS,    AON_MAIN_AON_MAIN_GPIO8CNTL_OFFSET,    GPIO8__JTAG_TDI},
	{GPIO5,    AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__GPIO5_POS,AON_MAIN_AON_MAIN_GPIO5CNTL_OFFSET,    GPIO5__JTAG_TRSTN},
	{CIU_D3,    AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CIU_D3_POS,    AON_MAIN_AON_MAIN_CIU_D3CNTL_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CIU_D3_RESET},
	{CIU_D6,    LPS_G1_REGS_BASE_ADDRESS,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D6_POS,    LPS_GEAR1_CIU_D6CNTL_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D6_RESET},
	{CIU_D7,    LPS_G1_REGS_BASE_ADDRESS,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D7_POS,    LPS_GEAR1_CIU_D7CNTL_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D7_RESET},
	{GPIO6,    LPS_G1_REGS_BASE_ADDRESS,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO6_POS,    LPS_GEAR1_GPIO6CNTL_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO6_RESET},
	{GPIO7,    LPS_G1_REGS_BASE_ADDRESS,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO7_POS,     LPS_GEAR1_GPIO7CNTL_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO7_RESET},
	{I2C0_MS_SDA,	LPS_G1_REGS_BASE_ADDRESS,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SDA_POS,    LPS_GEAR1_I2C0_MS_SDACNTL_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SDA_RESET},
	{I2C0_MS_SCL,    LPS_G1_REGS_BASE_ADDRESS,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SCL_POS,    LPS_GEAR1_I2C0_MS_SCLCNTL_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SCL_RESET},
	{I2S_DI,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS1_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__I2S_DI_POS,    GLOBAL_I2S_DICNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__I2S_DI_RESET},
	{I2S_DO,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS1_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__I2S_DO_POS, 	GLOBAL_I2S_DOCNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__I2S_DO_RESET},
	{I2S_FSYNC,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS2_OFFSET,    GLOBAL_PINMUX_CNTL_BUS2__I2S_FSYNC_POS,    GLOBAL_I2S_FSYNCCNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS2__I2S_FSYNC_RESET},
	{I2S_BCLK,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS2_OFFSET,    GLOBAL_PINMUX_CNTL_BUS2__I2S_BCLK_POS,    GLOBAL_I2S_BCLKCNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS2__I2S_BCLK_RESET},
	{SPI_MSTR_MOSI,    LPS_G1_REGS_BASE_ADDRESS,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MOSI_POS,    LPS_GEAR1_SPI_MSTR_MOSICNTL_OFFSET,    SPI_MSTR_MOSI__UART1_TX},
	{SPI_MSTR_CLK,    LPS_G1_REGS_BASE_ADDRESS,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CLK_POS,    LPS_GEAR1_SPI_MSTR_CLKCNTL_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CLK_RESET},
	{SPI_MSTR_CS,	LPS_G1_REGS_BASE_ADDRESS,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CS_POS,    LPS_GEAR1_SPI_MSTR_CSCNTL_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CS_RESET},
	{SPI_MSTR_MISO,    LPS_G1_REGS_BASE_ADDRESS,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MISO_POS,    LPS_GEAR1_SPI_MSTR_MISOCNTL_OFFSET,    SPI_MSTR_MISO__UART1_RX},
	{I2C_PMU_SCL,    AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SCL_POS,    AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SCL_RESET},
	{I2C_PMU_SDA,	AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SDA_POS,    AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SDA_RESET},
	{SD0_CMD,     GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__SD0_CMD_POS,    GLOBAL_SD0_CMDCNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__SD0_CMD_RESET},
	{SD0_D0,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__SD0_D0_POS,    GLOBAL_SD0_D0CNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__SD0_D0_RESET},
	{SD0_CLK,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__SD0_CLK_POS,    GLOBAL_SD0_CLKCNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__SD0_CLK_RESET},
	{SD0_D1,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__SD0_D1_POS,    GLOBAL_SD0_D1CNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__SD0_D1_RESET},
	{SD0_D2,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__SD0_D2_POS,    GLOBAL_SD0_D2CNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__SD0_D2_RESET},
	{SD0_D3,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__SD0_D3_POS,    GLOBAL_SD0_D3CNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS__SD0_D3_RESET},
	{JTAG_TMS,    LPS_G1_REGS_BASE_ADDRESS,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TMS_POS,    LPS_GEAR1_JTAG_TMSCNTL_OFFSET,    JTAG_TMS__JTAG_TMS},
	{JTAG_TCK,    LPS_G1_REGS_BASE_ADDRESS,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_OFFSET,    LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TCK_POS,    LPS_GEAR1_JTAG_TCKCNTL_OFFSET,    JTAG_TCK__JTAG_TCK},
	{SD1_CMD,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS1_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__SD1_CMD_POS,    GLOBAL_SD1_CMDCNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__SD1_CMD_RESET},
	{SD1_CLK,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS1_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__SD1_CLK_POS,    GLOBAL_SD1_CLKCNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__SD1_CLK_RESET},
	{SD1_D0,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS1_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__SD1_D0_POS,    GLOBAL_SD1_D0CNTL_OFFSET,    SD1_D0__JTAG_TDI},
	{SD1_D1,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS1_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__SD1_D1_POS,    GLOBAL_SD1_D1CNTL_OFFSET,    SD1_D1__JTAG_TDO},
	{SD1_D2,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS1_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__SD1_D2_POS,    GLOBAL_SD1_D2CNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__SD1_D2_RESET},
	{SD1_D3,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS1_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__SD1_D3_POS,    GLOBAL_SD1_D3CNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__SD1_D3_RESET},
	{RESET_N,    AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__RESET_N_POS,    AON_MAIN_AON_MAIN_RESET_NCNTL_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__RESET_N_RESET},
	{CLK32K_IN_PIN,    AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLK32K_IN_POS,    AON_MAIN_AON_MAIN_CLK32K_INCNTL_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLK32K_IN_RESET},
	{CLKOUT0,    AON_MAIN_BASE_ADDRESS,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1_OFFSET,    AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLKOUT0_POS,    AON_MAIN_AON_MAIN_CLKOUT0CNTL_OFFSET,    CLKOUT0__CLKOUT0},	
	{CAMERA_MUTE,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS1_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__CAMERA_MUTE_POS,    GLOBAL_CAMERA_MUTECNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__CAMERA_MUTE_RESET},
	{AUDIO_MUTE,    GLOBAL_BASE_ADDRESS,    GLOBAL_PINMUX_CNTL_BUS1_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__AUDIO_MUTE_POS,    GLOBAL_AUDIO_MUTECNTL_OFFSET,    GLOBAL_PINMUX_CNTL_BUS1__AUDIO_MUTE_RESET}

};

/*******************************************************************************
*                               Function Definitions
*******************************************************************************/

/**
 * Retrieves the index of the pin name from the registers_fields_table
 * \return index of the specific pin
 */

int16_t pinmux_soc_get_pin_index(pinmux_pin_name_en pin_name)
{
    uint16_t pin_index;

    for (pin_index = 0; pin_index < PINMUX_BALL_NAME_LAST; pin_index++)
    {
        if ((pinmux_pin_name_en)registers_fields_table[pin_index][0] == pin_name)
        {
            return pin_index;
        }
    }

    return PINMUX_ERROR_PIN_NOT_AVAILABLE;
}

 /**
  * Retrieves the registers address for configuring electrical characteristics of the specific pin
  * \param pin_index pin_index for which to get the register address
  * \return uint32_t register address of the pin
 */

uint32_t pinmux_soc_get_elec_config_reg_addr(int16_t pin_index)
{
    if(pin_index < 0 || pin_index >= PINMUX_BALL_NAME_LAST)
    {
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;
    }
    return registers_fields_table[pin_index][MOD_BASE_ADDR] + \
	       registers_fields_table[pin_index][CONTROL_REG_OFFSET];
}

 /**
  * Retrieves the registers address of the specific pin
  * \param pin_index pin_index for which to get the register address
  * \return uint32_t register address of the pin
 */

  uint32_t pinmux_soc_get_register_addr(int16_t pin_index)
 {
    if(pin_index < 0 || pin_index >= PINMUX_BALL_NAME_LAST)
    {
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;
    }
    return registers_fields_table[pin_index][MOD_BASE_ADDR] + \
	           registers_fields_table[pin_index][REG_OFFSET];
 }

 /**
  * Retrieves the field offset of the specific pin
  * \param pin_index pin_index for which to get the field offset
  * \return uint32_t field offset of the pin
 */
 uint32_t pinmux_soc_get_field_offset(int16_t pin_index)
 {
    if(pin_index < 0 || pin_index >= PINMUX_BALL_NAME_LAST)
    {
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;
    }
    return registers_fields_table[pin_index][FIELD_OFFSET];
 }

/**
 * Configures a SWIRE pad (SWIRE_CLK or SWIRE_DATA) to the specified function.
 *
 * This function sets the pinmux for a SWIRE pad by updating the GLOBAL_SWIRE_CTRL register.
 * It powers up the SWIRE block, enables pad override, and assigns the pin function
 * as GPIO, SWIRE, or I2C1 master based on the input.
 *
 * \param pin
 * SWIRE pad to be configured (SWIRE_CLK or SWIRE_DATA).
 *
 * \param function
 * Pin function to be applied to the selected SWIRE pad.
 *
 * \return uint32_t
 * Returns 0 on success, or a non-zero error code on failure.
 */
uint32_t pinmux_set_swire_pin(pinmux_pin_name_en pin, pinmux_functions_en function)
{
    if (pin != SWIRE_CLK && pin != SWIRE_DATA) {
       return PINMUX_ERROR;
    }
    /* Power up SWIRE */
    HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, SWIRE_POWER_DOWN, 0);
    HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, SWIRE_POR_RESETN, 1);

    /* SWIRE control the pads */
    HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, CLK_PAD_CNTL_OVERRIDE, 1);
    HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, DAT_PAD_CNTL_OVERRIDE, 1);

    switch (function) {

    /* GPIO MODE: CLK=GPIO42, DATA=GPIO43 */
    case SWIRE_CLK__GPIO42:
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, CLK_PAD_GPIO_SEL, 1);
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, CLK_PAD_I2C1_MS_SEL, 0);
        break;

    case SWIRE_DATA__GPIO43:
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, DAT_PAD_GPIO_SEL, 1);
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, DAT_PAD_I2C1_MS_SEL, 0);
        break;

    /* I2C1 Controller Mode */
    case SWIRE_CLK__I2C1_MS_SCL:
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, CLK_PAD_I2C1_MS_SEL, 1);
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, CLK_PAD_GPIO_SEL, 0);
        break;

    case SWIRE_DATA__I2C1_MS_SDA:
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, DAT_PAD_I2C1_MS_SEL, 1);
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, DAT_PAD_GPIO_SEL, 0);
        break;

    /* SWIRE Mode */
    case SWIRE_CLK__SWIRE:
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, CLK_PAD_I2C1_MS_SEL, 0);
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, CLK_PAD_GPIO_SEL, 0);
        break;

    case SWIRE_DATA__SWIRE:
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, DAT_PAD_I2C1_MS_SEL, 0);
        HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SWIRE_CTRL, DAT_PAD_GPIO_SEL, 0);
        break;

    /* Invalid SWIRE Function */
        default:
            return PINMUX_ERROR_INVALID_FUNCTION;

    }

    return PINMUX_OK;
}
/*******************************************************************************
* Function Name: software_reset
****************************************************************************//**
*
* Performs a software reset on the specified peripheral by asserting the reset
* bit, waiting for the reset status to be set, and then clearing the bit.
*
* \param reset_bit
* Bit position indicating which peripheral to reset. If `INVALID_RST_BIT`,
* the function exits without performing any action.
*
* \return void
*
*******************************************************************************/

static void software_reset(int8_t reset_bit)
{
    uint32_t reset_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_APB_PERIF_RST_OFFSET;
    uint32_t reset_stat_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_APB_PERIF_RST_STS_OFFSET;
    uint32_t loop_cnt = 0;

    if (reset_bit == INVALID_RST_BIT)
        return;

    hw_reg_write_field(reset_reg_addr, reset_bit, 1, 1);

    while (hw_reg_read_field(reset_stat_reg_addr, reset_bit, 1) == 0)
    {
        if (++loop_cnt > LOOP_GUARD_MAX_COUNT)			/* reached timeout? */
            return;
    }

    hw_reg_write_field(reset_stat_reg_addr, reset_bit, 1, 0);
    hw_reg_write_field(reset_reg_addr, reset_bit, 1, 0);

    return;
}

/*************************************************************************************************/

 #if CONFIG_MODULE_GPIO_ENABLED
/**********************************************************************************
 *                              GPIO Section
**********************************************************************************/

/**
 * \brief	Initialise and reset peripherals corresponding to GPIO driver
 * 
 * \param 	id    GPIO instance id
 * \return	void
 */
void gpio_soc_init(gpio_instance_en id)
{
    uint32_t reset_reg_addr;
    uint32_t reset_stat_reg_addr;

    switch (id) 
    {
        case GPIO_PORT0:
        case GPIO_PORT1:
            reset_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_APB_PERIF_RST_OFFSET;
            reset_stat_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_APB_PERIF_RST_STS_OFFSET;

            hw_reg_write_field(reset_reg_addr, GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_POS, 1, 1);
            hw_reg_write_field(reset_stat_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 0);
            hw_reg_write_field(reset_reg_addr, GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_POS, 1, 0);

            clk_enable(GPIO_CFG_CLK);
            clk_enable(GPIO_DB_CLK);
            break;
        case GPIO_LP_PORT:
            /* reset LP-GPIO clocks */
            HW_REG_FIELD_WRITE(LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_LP_PROC_RST, 
                                                                    LP_GPIO_D_SYNC_RST, 1);
            HW_REG_FIELD_WRITE(LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_LP_PROC_RST, 
                                                                    LP_GPIO_P_SYNC_RST, 1);
            clk_enable(LPP_GPIO_PCLK);
            break;
        default:
            break;
    }
}

/**
 * \brief	Deinitialise and reset peripherals corresponding to GPIO driver
 *
 * \param 	id    GPIO instance id
 * \return	void
 */
void gpio_soc_deinit(gpio_instance_en id)
{
    uint32_t reset_reg_addr;
    uint32_t reset_stat_reg_addr;

    switch (id) 
    {
        case GPIO_PORT0:
        case GPIO_PORT1:
            reset_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_APB_PERIF_RST_OFFSET;
            reset_stat_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_APB_PERIF_RST_STS_OFFSET;

            hw_reg_write_field(reset_reg_addr, GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_POS, 1, 1);
            hw_reg_write_field(reset_stat_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 0);
            hw_reg_write_field(reset_reg_addr, GLOBAL_APB_PERIF_RST__GPIO_SYNC_RST_POS, 1, 0);

            clk_disable(GPIO_CFG_CLK);
            clk_disable(GPIO_DB_CLK);
            break;
        case GPIO_LP_PORT:
            /* reset LP-GPIO clocks */
            HW_REG_FIELD_WRITE(LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_LP_PROC_RST, 
                                                                    LP_GPIO_D_SYNC_RST, 1);
            HW_REG_FIELD_WRITE(LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_LP_PROC_RST, 
                                                                    LP_GPIO_P_SYNC_RST, 1);
            clk_disable(LPP_GPIO_PCLK);
            break;
        default:
            break;
    }
}

#endif /* CONFIG_MODULE_GPIO_ENABLED */
/*************************************************************************************************/

#if CONFIG_MODULE_UART_ENABLED
/****************************************************************************************
 *                                    UART Section
****************************************************************************************/

/*******************************************************************************
* Function Name: PERIF_UART0_Handler
****************************************************************************//**
*
* Interrupt service routine for UART0.
* Invokes the common UART ISR with UART0 instance.
*
* \return void
*
*******************************************************************************/
ISR_CODE void PERIF_UART0_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_UART0_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/*******************************************************************************
* Function Name: PERIF_UART1_Handler
****************************************************************************//**
*
* Interrupt service routine for UART1.
* Invokes the common UART ISR with UART1 instance.
*
* \return void
*
*******************************************************************************/
ISR_CODE void PERIF_UART1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_UART1_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/*******************************************************************************
* Function Name: LPP_UART2_Handler
****************************************************************************//**
*
* Interrupt service routine for low-power UART (UARTLP).
* Invokes the common UART ISR with UARTLP instance.
*
* \return void
*
*******************************************************************************/
#if CONFIG_MODULE_UART_LP_ENABLED
ISR_CODE void LPP_UART2_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[LPP_UART2_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}
#endif

/*******************************************************************************
* Function Name: uart_soc_init
****************************************************************************//**
*
* Initializes the UART hardware clocks and performs a software reset for the 
* specified UART instance. This function enables the configuration and core 
* clocks necessary for UART operation.
*
* \param id
* UART instance identifier (e.g., UART0, UART1, UARTLP).
*
* \return void
*
*******************************************************************************/
void uart_soc_init(uart_instance_en id)
{
    switch (id)
    {
        case UART0:
            software_reset(GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_POS);	/* reset the device*/
            clk_enable(UART0_CFG_CLK);
            break;

        case UART1:
            software_reset(GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS);	/* reset the device*/
            clk_enable(UART1_CFG_CLK);
            break;

#if CONFIG_MODULE_UART_LP_ENABLED
        case UARTLP:
            /* reset LP-UART clocks */
            HW_REG_FIELD_WRITE(LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_LP_PROC_RST, 
                                                                    LP_UART_S_SYNC_RST, 1);
            HW_REG_FIELD_WRITE(LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_LP_PROC_RST, 
                                                                    LP_UART_P_SYNC_RST, 1);
            clk_enable(LPP_UART_PCLK);
            break;
#endif

        default:
            return;
    }
}

/*******************************************************************************
* Function Name: uart_soc_deinit
****************************************************************************//**
*
* Deinitializes the specified UART instance by disabling the UART clocks and 
* performing a software reset. This releases the UART hardware and reduces 
* power consumption.
*
* \param id
* UART instance identifier (e.g., UART0, UART1, UARTLP).
*
* \return void
*
*******************************************************************************/
void uart_soc_deinit(uart_instance_en id)
{
    switch (id)
    {
        case UART0:
            software_reset(GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_POS);	/* reset the device*/
            clk_disable(UART0_CFG_CLK);
            break;

        case UART1:
            software_reset(GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS);	/* reset the device*/
            clk_disable(UART1_CFG_CLK);
            break;

#if CONFIG_MODULE_UART_LP_ENABLED
        case UARTLP:
            /* reset LP-UART clocks */
            HW_REG_FIELD_WRITE(LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_LP_PROC_RST, 
                                                                    LP_UART_S_SYNC_RST, 1);
            HW_REG_FIELD_WRITE(LP_CLKRST_BASE_ADDRESS, LP_PROC_CLK_RST_LP_PROC_RST, 
                                                                    LP_UART_P_SYNC_RST, 1);
            clk_disable(LPP_UART_PCLK);
            break;
#endif

        default:
            return;
    }
}

#endif /* CONFIG_MODULE_UART_ENABLED */
/*************************************************************************************************/

#if CONFIG_MODULE_I2C_ENABLED

/******************************************************************************
 *                                    I2C Section
*******************************************************************************/

/*
* Deinitializes the specified I2C instance by disabling the I2C clocks and
* performing a software reset. This releases the I2C hardware and reduces
* power consumption.
*
* \param id
* I2C instance identifier (e.g., I2C0, I2C1, I2C2).
*
* \return void
*
*/

extern i2c_status_en i2c_isr(i2c_instance_en id);

void i2c_soc_init(i2c_instance_en id)
{
    switch(id)
    {
        case I2C0:
            software_reset(GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_POS);
            clk_enable(I2C0_MSTR_CFG_CLK);
            break;
        case I2C1:
            software_reset(GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_POS);
            clk_enable(I2C1_MSTR_CFG_CLK);
            break;
        case I2C2:
            software_reset(GLOBAL_APB_PERIF_RST__I2C_SLV_SYNC_RST_POS);
            clk_enable(I2C_SLV_CFG_CLK);
            break;
        default:
            break;
    }
}

/*
* Deinitializes the specified I2C instance by disabling the I2C clocks and
* performing a software reset. This releases the I2C hardware and reduces
* power consumption.
*
* \param id
* I2C instance identifier (e.g., I2C0, I2C1, I2C2).
*
* \return void
*/

void i2c_soc_deinit(i2c_instance_en id)
{
    switch(id)
    {
        case I2C0:
            software_reset(GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_POS);
            clk_disable(I2C0_MSTR_CFG_CLK);
            break;
        case I2C1:
            software_reset(GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_POS);
            clk_disable(I2C1_MSTR_CFG_CLK);
            break;
        case I2C2:
            software_reset(GLOBAL_APB_PERIF_RST__I2C_SLV_SYNC_RST_POS);
            clk_disable(I2C_SLV_CFG_CLK);
            break;
        default:
            return;
    }
}


/*
* Interrupt service routine for I2C (I2C0).
* Invokes the common I2C ISR with I2CLP instance.
*
* \return void
*/
ISR_CODE void PERIF_I2C0_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_I2C0_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/*
* Interrupt service routine for I2C (I2C1).
* Invokes the common I2C ISR with I2CLP instance.
*
* \return void
*/
ISR_CODE void PERIF_I2C1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_I2C1_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/*
* Interrupt service routine for I2C (I2C2).
* Invokes the common I2C ISR with I2C2 instance.
*
* \return void
*/

#if CONFIG_MODULE_I2C_S_ENABLED
ISR_CODE void PERIF_I2C2_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_I2C2_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}
#endif
#endif /* CONFIG_MODULE_I2C_ENABLED */

/*************************************************************************************************/

#if CONFIG_MODULE_SPI_ENABLED

/****************************************************************************************
 *                                    SPI Section
****************************************************************************************/

/*******************************************************************************
 *                             Function definitions
 *******************************************************************************/

/**
 * \brief   Perform low-level SPI hardware initialization
 * \details Configures SPI control registers, FIFO thresholds, and mode settings
 *          required for proper operation. Assumes clocks are already enabled.
 * \param id
 * SPI instance identifier (e.g., SPI_C, SPI_P).
 * \return  none
 */
void spi_soc_init(spi_instance_en inst_id)
{
    switch (inst_id) {
        case SPI_C:
            software_reset(GLOBAL_APB_PERIF_RST__SPI_MSTR_SYNC_RST_POS);
            clk_enable(SPI_MSTR_CFG_CLK);
            break;
        case SPI_P:
            software_reset(GLOBAL_APB_PERIF_RST__SPI_SLV_SYNC_RST_POS);
            clk_enable(SPI_SLV_CFG_CLK);
            break;
        default:
            break;
    }
}

/**
 * \brief   Deinitialize SPI hardware
 * \details Resets SPI control and status registers to default state, and disables
 *          interrupts. This function should be called before disabling clocks.
 * \param id
 * SPI instance identifier (e.g., SPI_C, SPI_P).
 * \return  none
 */
void spi_soc_deinit(spi_instance_en inst_id)
{
    switch (inst_id) {
        case SPI_C:
            software_reset(GLOBAL_APB_PERIF_RST__SPI_MSTR_SYNC_RST_POS);
            clk_disable(SPI_MSTR_CFG_CLK);
            break;
        case SPI_P:
            software_reset(GLOBAL_APB_PERIF_RST__SPI_SLV_SYNC_RST_POS);
            clk_disable(SPI_SLV_CFG_CLK);
            break;
        default:
            break;
    }
}

/**
 * \brief	SPI driver interrupt service routine
 * \details	This function handles all spi interrupt types - receive, transmit, errors
 * \param	none
 * \return	none
 */
ISR_CODE void PERIF_SSI_SPIM_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_SSI_SPIM_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief	SPI driver interrupt service routine
 * \details	This function handles all spi interrupt types - receive, transmit, errors
 * \param	none
 * \return	none
 */
ISR_CODE void PERIF_SSI_SPIS_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_SSI_SPIS_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

#endif  /* CONFIG_MODULE_SPI_ENABLED */

/*********************************************************************************************************/

#if CONFIG_MODULE_USB_ENABLED

extern void dcd_int_handler(uint8_t rhport);

/****************************************************************************************
 *                                   USB Section
 * ************************************************************************************/

/*******************************************************************************
* Function Name: PERIF_USB_Handler
****************************************************************************//**
*
* Interrupt service routine for the USB device controller.
* Routes the SoC USB IRQ into the TinyUSB DWC2 device interrupt handler.
*
* \return void
*
*******************************************************************************/
ISR_CODE void PERIF_USB_Handler(void)
{
    dcd_int_handler(0);
}

/*******************************************************************************
 *                             Macro definitions
 *******************************************************************************/

#define   BA_global_perif_rst_usb_sync_rst                   0x0680
#define   B16global_perif_rst_usb_sync_rst                   0x0680
#define   LSb32global_perif_rst_usb_sync_rst                 4
#define   LSb16global_perif_rst_usb_sync_rst                 4
#define   bglobal_perif_rst_usb_sync_rst                     1
#define   MSK32global_perif_rst_usb_sync_rst                 0x00000010
#define   global_perif_rst_usb_sync_rst_assert               0x1
#define   global_perif_rst_usb_sync_rst_deassert             0x0
#define   BA_global_perif_sticky_rst_usb_phy_rstn            0x0688

#define   B16global_perif_sticky_rst_usb_phy_rstn            0x0688
#define   LSb32global_perif_sticky_rst_usb_phy_rstn          0
#define   LSb16global_perif_sticky_rst_usb_phy_rstn          0
#define   bglobal_perif_sticky_rst_usb_phy_rstn              1
#define   MSK32global_perif_sticky_rst_usb_phy_rstn          0x00000001
#define   global_perif_sticky_rst_usb_phy_rstn_asserted      0x0
#define   global_perif_sticky_rst_usb_phy_rstn_deasserted    0x1
#define   BA_global_perif_sticky_rst_usb_mahb_rstn           0x0688

#define   BA_global_perif_sticky_rst_usb_core_rstn           0x0688
#define   B16global_perif_sticky_rst_usb_core_rstn           0x0688
#define   LSb32global_perif_sticky_rst_usb_core_rstn         1
#define   LSb16global_perif_sticky_rst_usb_core_rstn         1
#define   bglobal_perif_sticky_rst_usb_core_rstn             1
#define   MSK32global_perif_sticky_rst_usb_core_rstn         0x00000002
#define   global_perif_sticky_rst_usb_core_rstn_asserted     0x0
#define   global_perif_sticky_rst_usb_core_rstn_deasserted   0x1


#define   B16global_perif_sticky_rst_usb_mahb_rstn           0x0688
#define   LSb32global_perif_sticky_rst_usb_mahb_rstn         2
#define   LSb16global_perif_sticky_rst_usb_mahb_rstn         2
#define   bglobal_perif_sticky_rst_usb_mahb_rstn             1
#define   MSK32global_perif_sticky_rst_usb_mahb_rstn         0x00000004
#define   global_perif_sticky_rst_usb_mahb_rstn_asserted     0x0
#define   global_perif_sticky_rst_usb_mahb_rstn_deasserted   0x1

#define   USB_PHY_CTRL0_OFFSET                               0x0
#define   USB_PHY_CTRL1_OFFSET                               0x4

#define   USB_PHY_CTRL0_VALUE                                0x533DADF0U
#define   USB_PHY_CTRL1_VALUE                                0x20B20018U

/*******************************************************************************
 *                             Variable definitions
 *******************************************************************************/

unsigned int g_usb_phy_ctrl0 = 	0x533DADF0;
unsigned int g_usb_phy_ctrl1 = 	0x20B20018;

/*******************************************************************************
 *                             Function definitions
 *******************************************************************************/

/**
 * \brief   Perform SoC-level USB PHY initialization and reset sequencing.
 * \details Executes the required USB bring-up sequence at the SoC level by:
 *          1) Triggering a USB synchronous reset,
 *          2) Asserting sticky resets for the PHY, core, and M-AHB interface,
 *          3) Programming USB PHY control registers,
 *          4) Releasing the PHY reset while keeping core and M-AHB in reset,
 *          5) Waiting for PHY stabilization (>45 µs),
 *          6) Releasing the core and M-AHB resets.
 *
 *          This sequence ensures the USB PHY is fully initialized and stable
 *          before the USB controller is brought out of reset.
 * \return  0 on successful initialization.
 */
int usb_soc_phy_init(int inst, usb_role_t role)
{
    uint32_t reset_reg_addr        = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_OFFSET;
    uint32_t sticky_reset_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_STICKY_RST_OFFSET;
    uint32_t val;
 
    /* -------------------------------------------------------------- */
    /* 1. Trigger USB sync reset                                     */
    /* -------------------------------------------------------------- */
    hw_reg_write_field(reset_reg_addr,
                    GLOBAL_PERIF_RST__USB_SYNC_RST_POS,
                    GLOBAL_PERIF_RST__USB_SYNC_RST_WIDTH,
                    1);
 
    /* -------------------------------------------------------------- */
    /* 2. Assert sticky resets: PHY, CORE, MAHB                      */
    /* -------------------------------------------------------------- */
    val = hw_reg_read(sticky_reset_reg_addr);
 
    val &= ~(GLOBAL_PERIF_STICKY_RST__USB_PHY_RSTN_MASK  |
            GLOBAL_PERIF_STICKY_RST__USB_CORE_RSTN_MASK |
            GLOBAL_PERIF_STICKY_RST__USB_MAHB_RSTN_MASK);
 
    hw_reg_write(sticky_reset_reg_addr, val);
 
    /* -------------------------------------------------------------- */
    /* 3. Program USB PHY registers                                  */
    /* -------------------------------------------------------------- */
    hw_reg_write(MEMMAP_USB_PHY_REG_BASE + USB_PHY_CTRL0_OFFSET,
                USB_PHY_CTRL0_VALUE);
 
    hw_reg_write(MEMMAP_USB_PHY_REG_BASE + USB_PHY_CTRL1_OFFSET,
                USB_PHY_CTRL1_VALUE);
 
    /* -------------------------------------------------------------- */
    /* 4. Deassert PHY reset only                                    */
    /* -------------------------------------------------------------- */
    val |= GLOBAL_PERIF_STICKY_RST__USB_PHY_RSTN_SET(1);
    hw_reg_write(sticky_reset_reg_addr, val);
 
    /* -------------------------------------------------------------- */
    /* 5. Wait > 45 us (busy wait placeholder)                       */
    /* -------------------------------------------------------------- */
    for (volatile uint32_t i = 0; i < 1000; i++)
        __asm volatile ("nop");
 
    /* -------------------------------------------------------------- */
    /* 6. Deassert CORE + MAHB resets                                */
    /* -------------------------------------------------------------- */
    val |= (GLOBAL_PERIF_STICKY_RST__USB_CORE_RSTN_SET(1) |
            GLOBAL_PERIF_STICKY_RST__USB_MAHB_RSTN_SET(1));
 
    hw_reg_write(sticky_reset_reg_addr, val);
 
    return 0;
}
 
/**
 * \brief   Reset the USB PHY using SoC-specific control register programming.
 * \details Writes the predefined control value to the USB PHY control register
 *          to place the PHY into a known reset or default configuration state.
 *          This function is typically used during early USB bring-up or
 *          recovery sequences.
 * \return  None.
 */
void usb_soc_phy_reset(void)
{
    hw_reg_write(MEMMAP_USB_PHY_REG_BASE + USB_PHY_CTRL1_OFFSET, USB_PHY_CTRL1_VALUE);
}
 
/**
 * \brief   Perform top-level SoC initialization for the USB subsystem.
 * \details Enables the required USB2 core and configuration clocks and
 *          performs SoC-level USB PHY initialization and reset sequencing.
 *          This function must be called before initializing the USB
 *          controller driver.
 * \return  None.
 */
void usb_soc_init(int inst, usb_role_t role)
{
    int32_t ret;
 
    ret = clk_enable(USB2_CORE_CLK);
    if (ret != ARM_DRIVER_OK)
        return;
 
    ret = clk_enable(USB2_CFG_CLK);
    if (ret != ARM_DRIVER_OK)
        return;
 
    usb_soc_phy_init(inst, role);
}

void usb_soc_deinit(int inst)
{
    /* Stub implementation */
}

#endif /* CONFIG_MODULE_USB_ENABLED */

#if CONFIG_MODULE_SDIO_ENABLED

/*******************************************************************************
*                              SDIO Section
*******************************************************************************/

void sdio_soc_init(sdio_instance_en id)
{

    uint32_t base = SDIO_BASE_ADDR_FROM_ID(id);
    uint32_t reset_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_OFFSET;
    uint32_t reset_stat_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_STS_OFFSET;
    uint32_t loop_cnt = 0;
    uint32_t val;
    // electrical config - SDIO
    static pinmux_elec_config_t elec_cfg_sd = {
        .drive_str           = PINMUX_DRIVE_STRENGTH_0,
        .enable_input        = true,
        .enable_hold         = false,
        .pull_type           = PINMUX_PULL_DISABLED,
        .enable_slew_rate    = false,
        .enable_schmitt_trig = false,
    };
    static pinmux_config_all_t cfg_sd=
    {
        .pin_name    = SD0_CMD,
        .elec_config = &elec_cfg_sd,
        .function    = SD0_CMD__SD0_CMD,
    };

    switch(id)
    {
        case SDIO0:
            /* First reset the block at the global level */
            hw_reg_write_field(reset_reg_addr, GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_POS, 1, 1);

            /* wait for reset process to complete  */
            while (hw_reg_read_field(reset_stat_reg_addr,\
                GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_POS, 1) == 0)
            {
                if (++loop_cnt > 10000)
                {
                    /* should not reach this part */
                    LOG_ERROR(LOG_MOD_SDIO, "Reset process failed\n");
                    assert(0);
                }
            }

            /* clear the bit in the reset and status registers */
            hw_reg_write_field(reset_stat_reg_addr, GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_POS, 1, 0);
            hw_reg_write_field(reset_reg_addr, GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_POS, 1, 0);
            vTaskDelay(100);

            /* Next enable the clocks */
            clk_enable(SD0_CORE_CLK);   /* Core CLK - Offset 0x73c */

            clk_enable(SD0_AXI_CLK);    /* AXI CLK - Offset 0x700 */

            clk_enable(SD0_CFG_CLK);    /* APB CLK - Offset 0x704 */

            clk_set_rate(SD0_CORE_CLK, 100000000, NULL);

            /* SD0_CMD */
            pinmux_config_all(&cfg_sd);

            /* SD0_CLK */
            cfg_sd.pin_name = SD0_CLK;
            cfg_sd.function = SD0_CLK__SD0_CLK;
            pinmux_config_all(&cfg_sd);

            /* SD0_D0 */
            cfg_sd.pin_name = SD0_D0;
            cfg_sd.function = SD0_D0__SD0_D0;
            pinmux_config_all(&cfg_sd);

            /* SD0_D1 */
            cfg_sd.pin_name = SD0_D1;
            cfg_sd.function = SD0_D1__SD0_D1;
            pinmux_config_all(&cfg_sd);

            /* SD0_D2 */
            cfg_sd.pin_name = SD0_D2;
            cfg_sd.function = SD0_D2__SD0_D2;
            pinmux_config_all(&cfg_sd);

            /* SD0_D3 */
            cfg_sd.pin_name = SD0_D3;
            cfg_sd.function = SD0_D3__SD0_D3;
            pinmux_config_all(&cfg_sd);

            break;
        case SDIO1:
            /* First reset the block at the global level */
            hw_reg_write_field(reset_reg_addr, GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_POS, 1, 1);

            /* wait for reset process to complete  */
            while (hw_reg_read_field(reset_stat_reg_addr, \
                    GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_POS, 1) == 0)
            {
                if (++loop_cnt > 10000)
                {
                    /* should not reach this part */
                    LOG_ERROR(LOG_MOD_SDIO, "Reset process failed\n");
                    assert(0);
                }
            }

            /* clear the bit in the reset and status registers */
            hw_reg_write_field(reset_stat_reg_addr, GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_POS, 1, 0);
            hw_reg_write_field(reset_reg_addr, GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_POS, 1, 0);
            vTaskDelay(100);

            /* Next enable the clocks */
            clk_enable(SD1_CORE_CLK);   /* Core CLK */

            clk_enable(SD1_AXI_CLK);    /* AXI CLK */

            clk_enable(SD1_CFG_CLK);    /* APB CLK */

            clk_set_rate(SD1_CORE_CLK, 1000000, NULL);

            /* SD1_CMD */
            cfg_sd.pin_name = SD1_CMD;
            cfg_sd.function = SD1_CMD__SD1_CMD;
            pinmux_config_all(&cfg_sd);

            /* SD1_CLK */
            cfg_sd.pin_name = SD1_CLK;
            cfg_sd.function = SD1_CLK__SD1_CLK;
            pinmux_config_all(&cfg_sd);

            /* SD1_D0 */
            cfg_sd.pin_name = SD1_D0;
            cfg_sd.function = SD1_D0__SD1_D0;
            pinmux_config_all(&cfg_sd);

            /* SD1_D1 */
            cfg_sd.pin_name = SD1_D1;
            cfg_sd.function = SD1_D1__SD1_D1;
            pinmux_config_all(&cfg_sd);

            /* SD1_D2 */
            cfg_sd.pin_name = SD1_D2;
            cfg_sd.function = SD1_D2__SD1_D2;
            pinmux_config_all(&cfg_sd);

            /* SD1_D3 */
            cfg_sd.pin_name = SD1_D3;
            cfg_sd.function = SD1_D3__SD1_D3;
            pinmux_config_all(&cfg_sd);

            break;
        default:
            break;
    }
}


void sdio_soc_deinit(sdio_instance_en id)
{

    uint32_t base = SDIO_BASE_ADDR_FROM_ID(id);
    uint32_t reset_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_OFFSET;
    uint32_t reset_stat_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_STS_OFFSET;
    uint32_t loop_cnt = 0;
    uint32_t val;

    switch(id)
    {
        case SDIO0:
            /* First reset the block at the global level */
            hw_reg_write_field(reset_reg_addr, GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_POS, 1, 1);

            /* wait for reset process to complete  */
            while (hw_reg_read_field(reset_stat_reg_addr, \
                    GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_POS, 1) == 0)
            {
                if (++loop_cnt > 10000)
                {
                    /* should not reach this part */
                    LOG_ERROR(LOG_MOD_SDIO, "Reset process failed\n");
                    assert(0);
                }
            }

            /* clear the bit in the reset and status registers */
            hw_reg_write_field(reset_stat_reg_addr, GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_POS, 1, 0);
            hw_reg_write_field(reset_reg_addr, GLOBAL_PERIF_RST_STS__SD0_SYNC_RST_POS, 1, 0);
            vTaskDelay(100);

            /* Next enable the clocks */
            clk_disable(SD0_CORE_CLK);   /* Core CLK - Offset 0x73c */

            clk_disable(SD0_AXI_CLK);    /* AXI CLK - Offset 0x700 */

            clk_disable(SD0_CFG_CLK);    /* APB CLK - Offset 0x704 */
            break;
        case SDIO1:
            /* First reset the block at the global level */
            hw_reg_write_field(reset_reg_addr, GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_POS, 1, 1);

            /* wait for reset process to complete  */
            while (hw_reg_read_field(reset_stat_reg_addr, \
                    GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_POS, 1) == 0)
            {
                if (++loop_cnt > 10000)
                {
                    /* should not reach this part */
                    LOG_ERROR(LOG_MOD_SDIO, "Reset process failed\n");
                    assert(0);
                }
            }

            /* clear the bit in the reset and status registers */
            hw_reg_write_field(reset_stat_reg_addr, GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_POS, 1, 0);
            hw_reg_write_field(reset_reg_addr, GLOBAL_PERIF_RST_STS__SD1_SYNC_RST_POS, 1, 0);
            vTaskDelay(100);

            /* Next enable the clocks */
            clk_disable(SD1_CORE_CLK);   /* Core CLK  */

            clk_disable(SD1_AXI_CLK);    /* AXI CLK  */

            clk_disable(SD1_CFG_CLK);    /* APB CLK */
            break;
        default:
            break;
    }
}

#endif  /*CONFIG_MODULE_SDIO_ENABLED*/


/*************************************************************************************************/
#if CONFIG_MODULE_DMA_ENABLED

/****************************************************************************************
 *                                    DMA Section
****************************************************************************************/

/*******************************************************************************
 *                             Function definitions
 *******************************************************************************/
extern void dma_channel_interrupt_handler(dma_instance_en id, uint32_t channel);

/**
 * \brief   Initialize SoC-specific configurations for the given DMA instance.
 * \details Enables clock and performs a soft reset on the
 *          specified DMA instance.
 *          Also releases the core reset for the DMA controller
 *          to bring it out of reset.
 * \param   id DMA instance identifier (e.g., DMA_0 or DMA_1).
 * \return  None.
 */
void dma_soc_init(dma_instance_en id)
{
    switch (id) {
        case DMA_0:
            clk_enable(DMA0_CLK);
            HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS,  GLOBAL_TOP_STICKY_RST, DMA0_CORE_RSTN, 0x1);
            /* Reset all registers in DMA 0 */
            HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_DMA0_RST, SYNC_RST, 0x1);
            HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_DMA0_RST, SYNC_RST, 0x0);
            break;
        case DMA_1:
            clk_enable(DMA1_CLK);
            HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_TOP_STICKY_RST, DMA1_CORE_RSTN, 0x1);
            /* Reset all registers in DMA 1 */
            HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_DMA1_RST, SYNC_RST, 0x1);
            HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_DMA1_RST, SYNC_RST, 0x0);
            break;
        default:
            break;
    }
}

/**
 * \brief   De-initialize SoC-specific configs for the given DMA instance.
 * \details Disables the clock for the specified DMA instance.
 * \param   id DMA instance identifier (e.g., DMA_0 or DMA_1).
 * \return  None.
 */
void dma_soc_deinit(dma_instance_en id)
{
    switch (id) {
        case DMA_0:
            clk_disable(DMA0_CLK);
            break;
        case DMA_1:
            clk_disable(DMA1_CLK);
            break;
        default:
            break;
    }
}

/**
 * \brief   Unmask DMA peripheral request (stub implementation).
 * \details Placeholder function for enabling peripheral DMA requests.
 *          This implementation performs no operation and ignores all
 *          input parameters.
 *
 * \param   id DMA instance identifier (unused).
 * \param   channel DMA channel index (unused).
 * \param   is_tx Transfer direction (true = TX, false = RX) (unused).
 *
 * \return  None.
 */
void dma_soc_unmask_peripheral_request(dma_instance_en id, uint32_t channel, bool is_tx)
{
    (void)id;
    (void)channel;
    (void)is_tx;
}

/**
 * \brief   Get SoC-specific DMA channel mapping (stub implementation).
 * \details Placeholder function for retrieving DMA channel mapping for a
 *          peripheral. This implementation does not perform any lookup and
 *          always returns false, indicating no valid mapping is available.
 *
 * \param   id DMA instance identifier (unused).
 * \param   periph Peripheral type (unused).
 * \param   periph_instance Peripheral instance index (unused).
 * \param   is_tx Transfer direction (true = TX, false = RX) (unused).
 * \param   channel Pointer to store the mapped DMA channel (unused).
 *
 * \return  false : No mapping available (stub behavior)
 */
bool dma_soc_get_peripheral_mapped_channel(dma_instance_en id, dma_peripheral_type_en periph,
                                           uint32_t periph_instance, bool is_tx,
                                           uint32_t *channel)
{
    (void)id;
    (void)periph;
    (void)periph_instance;
    (void)is_tx;
    (void)channel;
    return false;
}

/**
 * \brief   Get SoC-specific DMA trigger selection (stub implementation).
 * \details Placeholder function for retrieving DMA trigger input selection
 *          for a given peripheral. This implementation does not perform any
 *          lookup and always returns false, indicating no valid mapping is
 *          available.
 *
 * \param   id DMA instance identifier (unused).
 * \param   periph Peripheral type (unused).
 * \param   periph_instance Peripheral instance index (unused).
 * \param   is_tx Transfer direction (true = TX, false = RX) (unused).
 * \param   trig_sel Pointer to store the trigger selection (unused).
 *
 * \return  false : No trigger mapping available (stub behavior)
 */
bool dma_soc_get_peripheral_trigger_sel(dma_instance_en id, dma_peripheral_type_en periph,
                                        uint32_t periph_instance, bool is_tx,
                                        dma_trigger_in_sel_en *trig_sel)
{
    (void)id;
    (void)periph;
    (void)periph_instance;
    (void)is_tx;
    (void)trig_sel;
    return false;
}

/**
 * \brief  DMA0 Channel 0 ISR
 * \details Handles interrupt for DMA0 Channel 0
 */
ISR_CODE void DMA0_Channel0_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA0_CH0_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA0 Channel 1 ISR
 * \details Handles interrupt for DMA0 Channel 1
 */
ISR_CODE void DMA0_Channel1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA0_CH1_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA0 Channel 2 ISR
 * \details Handles interrupt for DMA0 Channel 2
 */
ISR_CODE void DMA0_Channel2_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA0_CH2_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA0 Channel 3 ISR
 * \details Handles interrupt for DMA0 Channel 3
 */
ISR_CODE void DMA0_Channel3_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA0_CH3_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA0 Channel 4 ISR
 * \details Handles interrupt for DMA0 Channel 4
 */
ISR_CODE void DMA0_Channel4_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA0_CH4_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA0 Channel 5 ISR
 * \details Handles interrupt for DMA0 Channel 5
 */
ISR_CODE void DMA0_Channel5_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA0_CH5_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA0 Channel 6 ISR
 * \details Handles interrupt for DMA0 Channel 6
 */
ISR_CODE void DMA0_Channel6_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA0_CH6_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA0 Channel 7 ISR
 * \details Handles interrupt for DMA0 Channel 7
 */
ISR_CODE void DMA0_Channel7_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA0_CH7_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 0 ISR
 * \details Handles interrupt for DMA1 Channel 0
 */
ISR_CODE void DMA1_Channel0_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CH0_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 1 ISR
 * \details Handles interrupt for DMA1 Channel 1
 */
ISR_CODE void DMA1_Channel1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CH1_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 2 ISR
 * \details Handles interrupt for DMA1 Channel 2
 */
ISR_CODE void DMA1_Channel2_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CH2_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 3 ISR
 * \details Handles interrupt for DMA1 Channel 3
 */
ISR_CODE void DMA1_Channel3_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CH3_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 4 ISR
 * \details Handles interrupt for DMA1 Channel 4
 */
ISR_CODE void DMA1_Channel4_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CH4_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 5 ISR
 * \details Handles interrupt for DMA1 Channel 5
 */
ISR_CODE void DMA1_Channel5_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CH5_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 6 ISR
 * \details Handles interrupt for DMA1 Channel 6
 */
ISR_CODE void DMA1_Channel6_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CH6_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 7 ISR
 * \details Handles interrupt for DMA1 Channel 7
 */
ISR_CODE void DMA1_Channel7_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CH7_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

#endif /* CONFIG_MODULE_DMA_ENABLED */


#if CONFIG_MODULE_XSPI_FLASH_ENABLED
/**********************************************************************************
 *                              XSPI Section
**********************************************************************************/

#define FLASH_SOC_ATTR_FALLBACK_PLL_OFF_MHZ (XSPIC_INIT_PLL_OFF_CLK_FREQ / 1000000U)

static uint32_t clk_ids[3] = {XSPI_CFG_CLK, XSPI_CORE_CLK, XSPI_AXI_CLK};

void soc_set_default_flash_attributes(st_adjustment_attr *attr, uint8_t mfg_id)
{
    memset(attr, 0, sizeof(*attr));

    attr->Pll_Off_Max_QSPI_Frequency_in_MHz = FLASH_SOC_ATTR_FALLBACK_PLL_OFF_MHZ;
    attr->Pll_On_Max_QSPI_Frequency_in_MHz = 75;
    attr->Support_4_bit = 1;
    attr->QuadRead_Num_Dummy_Cycles = 6;
    attr->RD_SR1_CMD = 5;
    attr->RD_SR2_CMD = 0;
    attr->WR_SR_CMD = 1;
    attr->SR_QE_BIT = 6;
    attr->Enable_QE_CMD = 0;
    attr->Disable_QE_CMD = 0;

    attr->Pll_Off_PHY_Parameters_valid = 0;
    attr->PLL_Off_Phy_parameters.dq_timing_reg_val = 0x00000101;
    attr->PLL_Off_Phy_parameters.dqs_timing_reg_val = 0x00700404;
    attr->PLL_Off_Phy_parameters.gate_lpbk_ctrl_reg_val = 0x00200030;
    attr->PLL_Off_Phy_parameters.dll_master_ctrl_reg_val = 0x00800000;
    attr->PLL_Off_Phy_parameters.dll_slave_ctrl_reg_val = 0x0000ff01;
    attr->PLL_Off_Phy_parameters.phy_ctrl_reg_val = 0x00000000;
    attr->PLL_Off_Phy_parameters.dll_phy_ctrl_reg_val = 0x00000707;

    attr->Pll_On_PHY_Parameters_valid = 1;
    attr->PLL_On_Phy_parameters.dq_timing_reg_val = 0x00000101;
    attr->PLL_On_Phy_parameters.dqs_timing_reg_val = 0x00700404;
    attr->PLL_On_Phy_parameters.gate_lpbk_ctrl_reg_val = 0x00200030;
    attr->PLL_On_Phy_parameters.dll_master_ctrl_reg_val = 0x0014008e;
    attr->PLL_On_Phy_parameters.dll_slave_ctrl_reg_val = 0x00003322;
    attr->PLL_On_Phy_parameters.phy_ctrl_reg_val = 0x00004000;
    attr->PLL_On_Phy_parameters.dll_phy_ctrl_reg_val = 0x00000707;

    attr->Delay_after_switch_to_DIRECT_MODE = 0;

    if (mfg_id == JEDEC_ID_WINBOND || mfg_id == JEDEC_ID_GIGADEVICE) {
        attr->RD_SR2_CMD = 0x35;
        attr->SR_QE_BIT = 9;
    }
}

void PERIF_XSPI_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_XSPI_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

static int32_t xspi_enable_clk()
{
    int32_t ret;

    for (int32_t i = 0; i < 3; i++) {
        if ((ret = clk_enable(clk_ids[i])) != 0)
            return ret;
    }

    return 0;
}

static int32_t xspi_disable_clk()
{
    int32_t ret;

    for(int32_t i = 0; i < 3; i++) {
        if ((ret = clk_disable(clk_ids[i])) != 0)
            return ret;
    }

    return ret;
}

static void xspi_init_bootstrap()
{
    hw_reg_write( GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_RB_VALID_TIME_OFFSET , INIT_RB_VALID_TIME);
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_CTRL0_OFFSET,
            (INIT_INHIBIT << (GLOBAL_PERIF_XSPI_CTRL0__INHIBIT_POS)) |
            (INIT_WP_ENABLE<<(GLOBAL_PERIF_XSPI_CTRL0__WP_EN_POS)) |
            (INIT_SW_CTRLED_HW_RST_OPTION<<(GLOBAL_PERIF_XSPI_CTRL0__SW_CTRL_HW_RST_POS)) |
            (INIT_RST_DQ3_ENABLE<<(GLOBAL_PERIF_XSPI_CTRL0__RST_DQ3_ENABLE_POS)) |
            (INIT_SEQ_TYPE<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_TYPE_POS)) |
            (INIT_SEQ_DATA_SWAP<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_DATA_SWAP_POS)) |
            (INIT_SEQ_CRC_EN<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_EN_POS)) |
            (INIT_SEQ_CRC_OE<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_OE_POS)) |
            (INIT_SEQ_CRC_CHUNK_SIZE<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_CHUNK_SIZE_POS)) |
            (INIT_SEQ_CRC_UAL_CHUNK_EN<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_EN_POS)) |
            (INIT_SEQ_CRC_UAL_CHUNK_CHK<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_CHK_POS))
            );
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_CTRL3_OFFSET,
            (INIT_READ_SEQ_P1_CMD_VAL<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_VAL_POS)) |
            (INIT_READ_SEQ_P1_CMD_IOS<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_IOS_POS)) |
            (INIT_READ_SEQ_P1_CMD_EDGE<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_EDGE_POS)) |
            (INIT_READ_SEQ_P1_ADDR_CNT<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_CNT_POS)) |
            (INIT_READ_SEQ_P1_ADDR_IOS<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_IOS_POS)) |
            (INIT_READ_SEQ_P1_ADDR_EDGE<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_EDGE_POS)) |
            (INIT_READ_SEQ_P1_DATA_IOS<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_IOS_POS)) |
            (INIT_READ_SEQ_P1_DATA_EDGE<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_EDGE_POS))
            );
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_CTRL2_OFFSET,
            (INIT_READ_SEQ_P1_MB_EN<<(GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_PL_MB_EN_POS)) |
            (INIT_READ_SEQ_P1_MB_DUMMY_CNT<<(GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_MB_DUMMY_CNT_POS)) |
            (INIT_READ_SEQ_P1_DUMMY_CNT<<(GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_DUMMY_CNT_POS)) |
            (INIT_READ_SEQ_P1_CMD_EXT_EN<<(GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_EN_POS)) |
            (INIT_READ_SEQ_P1_CMD_EXT_VAL<<(GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_VAL_POS))
            );

    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_PHY_DQ_TIMING_OFFSET, 0x00000101);
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_PHY_DQS_TIMING_OFFSET, 0x700404);
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL_OFFSET, 0x200030);
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL_OFFSET, 0x00800000);


    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL_OFFSET, 0x0000ff01);
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL_OFFSET, 0x00007801);
}

/**
 * @brief reset xSPI controller
 *
 * @return
 */
static void xspi_reset(void)
{
    uint32_t gbl_base = GLOBAL_BASE_ADDRESS;
    xspi_disable_clk();

    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_OFFSET, GLOBAL_PERIF_RST_STS__XSPI_SYNC_RST_MASK);		//xSPI reset

    // wait for 200 cycles
    for (volatile uint32_t i = 0; i < (200); i++) {
        __NOP();
    }

    xspi_enable_clk();
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_OFFSET, 0);												//xSPI dereset
}

/**
 * @brief xspi controller wait_init_comp
 *
 * @return
 */
static int32_t xspi_wait_init_comp(void )
{
    uint32_t init_comp;
    uint32_t gbl_base = GLOBAL_BASE_ADDRESS;

    do {
        init_comp = hw_reg_read(gbl_base + GLOBAL_PERIF_XSPI_STATUS_OFFSET);
    } while ((init_comp != GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_MASK));

    if (init_comp != GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_MASK)
        return -1;

    return 0;
}

/*******************************************************************************
* Function Name: xspi_soc_init
********************************************************************************
* Initializes the XSPI hardware clocks and performs a software reset for the
* specified XSPI instance. This function enables the configuration and core
* clocks necessary for XSPI operation.
* \param None
* \return void
*   *****************************************************************************/
int32_t xspi_soc_init()
{
    int32_t ret_code = 0;
    uint32_t xspi_clk_freq, xspi_core_clk_freq;

    xspi_enable_clk();
    if ((ret_code = clk_get_rate(CPU_CLK, &xspi_clk_freq)) != 0)
        return ret_code;

    if (xspi_clk_freq == XSPIC_INPUT_CLK_PLL_OFF) {   //PLL OFF
        if ((ret_code = clk_set_rate(XSPI_CORE_CLK, XSPIC_INIT_PLL_OFF_CLK_FREQ, &xspi_core_clk_freq)) != 0)
            return ret_code;
    } else {    //PLL ON
        if ((ret_code = clk_set_rate(XSPI_CORE_CLK, XSPIC_INIT_PLL_ON_CLK_FREQ, &xspi_core_clk_freq)) != 0)
            return ret_code;
    }

    xspi_init_bootstrap();
    xspi_reset();

    if ((ret_code = xspi_wait_init_comp()) != 0)
        return ret_code;

    return ret_code;
}

/*******************************************************************************
* Function Name: soc_memcpy
********************************************************************************
* Copies data from the source buffer to the mapped memory region at the
* specified base address.
* \param mem_base Base address of the mapped memory region
* \param data     Source buffer pointer
* \param size     Number of bytes to copy
* \return void
*******************************************************************************/
void soc_memcpy(uint32_t mem_base, const void *data, uint32_t size)
{
    memcpy((char *)mem_base, data, size);
}

#endif /* CONFIG_MODULE_XSPI_FLASH_ENABLED */

#if CONFIG_MODULE_WATCHDOG_ENABLED

/*******************************************************************************
 *                                  Watchdog Section
 *******************************************************************************/

/*
 * get_active_sp - Returns the active stack pointer (MSP or PSP) at ISR entry.
 * Must be always_inline to ensure LR still holds the EXC_RETURN value read by the asm.
 */
static __inline __attribute__((always_inline)) uint32_t get_active_sp(void)
{
    uint32_t sp;
    /* EXC_RETURN[2]: 0 = MSP was active, 1 = PSP was active */
    __asm__ volatile(
        "TST LR, #4\n\t"
        "ITE EQ\n\t"
        "MRSEQ R0, MSP\n\t"
        "MRSNE R0, PSP\n\t"
        "MOV %0, R0" : "=r"(sp)
    );
    return sp;
}

ISR_CODE void NMI_Handler(void) /* Called when watchdog timer expires the first time (NonMaskableInt_IRQn)   */
{
    watchdog_isr_handler(0, get_active_sp());
}

ISR_CODE void WATCHDOG0_Handler(void)
{
    int32_t irq = (int32_t)WATCHDOG0_IRQn;
    volatile uint32_t sp;

    /*
        The content of LR (link register / return address) is not preserved and is pushed onto the stack.
        Instead, it contains a special value known as EXC_RETURN which describes the current stack frame in use

        The possible values:
        0xFFFFFFF1    Handler Mode                        MSP
        0xFFFFFFF9    Thread Mode                            MSP
        0xFFFFFFFD    Thread Mode                            PSP
        0xFFFFFFE1    Handler Mode (FPU Extended Frame)    MSP
        0xFFFFFFE9    Thread Mode (FPU Extended Frame)    MSP
        0xFFFFFFED    Thread Mode (FPU Extended Frame)    PSP

        We will check EXC_RETURN[2] specifically -
        * 0 -> active stack was the MSP
        * 1 -> active stack was the PSP

        The following assembly routine does the following:
        * Checks EXC_RETURN[2] and sets condition flags
        * Moves the MSP into R0 if EXC_RETURN[2] == 0
        * Moves the PSP into R0 if EXC_RETURN[2] == 1
        * Moves the correct stack pointer from R0 to local variable sp which will be passed on to the watchdog_hook

        Within the original stack, the return address resides within sp[6] (sp + 0x18)
    */
    __asm__ volatile(
        "TST LR, #4\n\t"
        "ITE EQ\n\t"
        "MRSEQ R0, MSP\n\t"
        "MRSNE R0, PSP\n\t"
        "MOV %0, R0" : "=r"(sp)
    );
    watchdog_set_isr_sp(sp);

    if (irq >= 0) {
        soc_irq_entry_t *e = &g_soc_irq_table[(uint32_t)irq];
        if (e->handler) {
            e->handler(e->param);
            return;
        } else {
            while(1); /* Default Hanlder */
        }
    }

    watchdog_isr_handler(0, sp);
}

ISR_CODE void WATCHDOG0_Rst_Handler(void)
{
    int32_t irq = (int32_t)WATCHDOG0_RST_IRQn;
    if (irq > 0) {
        soc_irq_entry_t *e = &g_soc_irq_table[(uint32_t)irq];
        if (e->handler) {
            e->handler(e->param);
            return;
        } else {
            while(1); /* Default Hanlder */
        }
    }

    /* WATCHDOG0_RST_IRQn is not used on SR110 */
}


static int32_t uart_send_buffers(uart_instance_en id, void* p_arr)
{
    void **regs = (void **)p_arr;
    char watchdog_str[45];
    uint32_t achieved_baudrate = 0;
    int32_t rc = 0;
    bool wait_for_tx_fifo_drain = true;

    /* ------- UART enable ----------*/

    if ((rc = uart_init(id)) != UART_OK) {
        return UART_ERROR;
    }

    uart_config_t cfg = {
        .baud_rate    = WATCHDOG_HW_UART_BAUD_RATE,
        .flow_control = 0,
        .stop_bits    = UART_STOP_BITS_ONE,
        .parity       = UART_PARITY_NONE,
        .char_len     = UART_CHAR_LEN_EIGHT
    };


    /* configure to UART mode: 8 bits, no parity, 1 stop bit, no flow control */
    if ((rc = uart_set_configuration(id, &cfg, &achieved_baudrate)) != UART_OK) {
        return UART_ERROR;
    }

    strcpy(watchdog_str, "Watchdog Expired!");
    uart_put_blocking(id, watchdog_str, WATCHDOG_HEADER_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    /* Print Registers r0-r15 */
    strcpy(watchdog_str, "\nr0 : 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[0]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr1 : 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[1]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr2 : 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[2]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr3 : 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[3]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr4 : 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[4]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr5 : 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[5]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr6 : 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[6]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr7 : 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[7]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr8 : 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[8]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr9 : 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[9]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr10: 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[10]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr11: 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[11]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr12: 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)regs[12]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr13(SP): 0x"); /* r13 = SP */
    sprintf(&watchdog_str[WATCHDOG_MSG2_PREFIX], "%08x", (unsigned int)regs[13]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG2_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr14(LR): 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG2_PREFIX], "%08x", (uint32_t)regs[14]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG2_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    strcpy(watchdog_str, "\nr15(PC): 0x");
    sprintf(&watchdog_str[WATCHDOG_MSG2_PREFIX], "%08x", (unsigned int)regs[15]);
    uart_put_blocking(id, watchdog_str, WATCHDOG_MSG2_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);

    /* Global Register (0x58130000) */
    strcpy(watchdog_str, "\nEnd of watchdog_hook\n");
    uart_put_blocking(id, watchdog_str, WATCHDOG_FOOTER_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, wait_for_tx_fifo_drain);
    return UART_OK;
}

static void handle_watchdog_events(void* p_wdg)
{
    if (p_wdg == NULL) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "handle_watchdog_events: NULL event pointer\n");
        return;
    }

    wdg_event_t *w_event = (wdg_event_t *)p_wdg;

    switch (w_event->event_id) {
        case E_WATCHDOG_START:
            break;
        case E_WATCHDOG_STOP:
            break;
        case E_WATCHDOG_REFRESH:
            break;
        case E_WATCHDOG_REBOOT:
            watchdog_hook((void *)w_event);
            break;
        default:
            LOG_WARNING(LOG_MOD_WATCHDOG, "handle_watchdog_events: unknown event id %d\n", w_event->event_id);
            break;
    }
}

int32_t wdg_driver_event(e_driver_event event_id, void *msg)
{
    switch (event_id)
    {
        case DRIVER_EVENT_MSG:
            handle_watchdog_events(msg);
            break;
        case DRIVER_EVENT_HW_RESET:
            break;
        case DRIVER_EVENT_GBL_INIT:
            break;
        case DRIVER_EVENT_GBL_DEINIT:
            break;
        default:
            return -1;
    }
    return 0;
}

ISR_CODE __attribute__((weak)) void watchdog_hook(void* event)
{
    wdg_event_t* w_event = (wdg_event_t *)event;
    uint32_t *sp = (uint32_t *)w_event->p_msg;
    void *regs[16];

    __asm__("mov %0, r0" : "=r"(regs[0]));
    __asm__("mov %0, r1" : "=r"(regs[1]));
    __asm__("mov %0, r2" : "=r"(regs[2]));
    __asm__("mov %0, r3" : "=r"(regs[3]));
    __asm__("mov %0, r4" : "=r"(regs[4]));
    __asm__("mov %0, r5" : "=r"(regs[5]));
    __asm__("mov %0, r6" : "=r"(regs[6]));
    __asm__("mov %0, r7" : "=r"(regs[7]));
    __asm__("mov %0, r8" : "=r"(regs[8]));
    __asm__("mov %0, r9" : "=r"(regs[9]));
    __asm__("mov %0, r10" : "=r"(regs[10]));
    __asm__("mov %0, r11" : "=r"(regs[11]));
    __asm__("mov %0, r12" : "=r"(regs[12]));
    __asm__("mov %0, r13" : "=r"(regs[13]));
    __asm__("mov %0, r15" : "=r"(regs[15]));
    regs[14] = (void*)sp[6];

#if CONFIG_MODULE_UART_0_ENABLED
    uart_send_buffers(UART0, (void *)regs);
#endif /* CONFIG_MODULE_UART_0_ENABLED */

#if CONFIG_MODULE_UART_1_ENABLED
    uart_send_buffers(UART1, (void *)regs);
#endif /* CONFIG_MODULE_UART_1_ENABLED */

#if CONFIG_MODULE_UART_2_ENABLED
    uart_send_buffers(UART2, (void *)regs);
#endif /* CONFIG_MODULE_UART_2_ENABLED */

#if CONFIG_MODULE_UART_3_ENABLED
    uart_send_buffers(UART3, (void *)regs);
#endif /* CONFIG_MODULE_UART_3_ENABLED */

    while(1)
    {
        /* Ensure that the watchdog reset happens here since we won't attempt recovery, only debug. */
        /* Otherwise, we will enter NMI again and again endlessly until reset */
    }
}

#endif  /* CONFIG_MODULE_WATCHDOG_ENABLED*/
/*************************************************************************************************/

#if CONFIG_MODULE_TIMER_ENABLED
/****************************************************************************************
 *                                   TIMER Section
 * ************************************************************************************/
/*----------------------------------------------------------------------------
  TIMER ISR Handlers
 *----------------------------------------------------------------------------*/
ISR_CODE void TIMER0_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[TIMER0_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void TIMER1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[TIMER1_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void TIMER2_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[TIMER2_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void TIMER3_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[TIMER3_AON_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void SLOWCLK_Timer_Handler(void)
{
#if CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK
    uint32_t ulPreviousMask;

    ulPreviousMask = portSET_INTERRUPT_MASK_FROM_ISR();
    {
    /* Increment the RTOS tick. */
        if( xTaskIncrementTick() != pdFALSE )
        {
            /* Pend a context switch. */
            portNVIC_INT_CTRL_REG = portNVIC_PENDSVSET_BIT;
        }
    }
    /* Acl Slow timer interrupt at APB */
    hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS  + TIMER_SLOWCLK_INTCLEAR_OFFSET, 1);

    /* Clear Pendind in IRQ */
    NVIC_ClearPendingIRQ(SLOWCLK_TIMER_IRQn);

    /* Clear mask interrupt */
    portCLEAR_INTERRUPT_MASK_FROM_ISR( ulPreviousMask );
#else
    timer_isr_handler(4);
#endif
}

#endif /* CONFIG_MODULE_TIMER_ENABLED */

/*************************************************************************************************/
