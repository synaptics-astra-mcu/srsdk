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
            reset_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_OFFSET;
            reset_stat_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_STS_OFFSET;

            hw_reg_write_field(reset_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 1);
            hw_reg_write_field(reset_stat_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 0);
            hw_reg_write_field(reset_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 0);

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
            reset_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_OFFSET;
            reset_stat_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_STS_OFFSET;

            hw_reg_write_field(reset_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 1);
            hw_reg_write_field(reset_stat_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 0);
            hw_reg_write_field(reset_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 0);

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
#if CONFIG_MODULE_UART_0_ENABLED
ISR_CODE void PERIF_UART0_Handler(void)
{
    uart_isr(UART0);
}
#endif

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
#if CONFIG_MODULE_UART_1_ENABLED
ISR_CODE void PERIF_UART1_Handler(void)
{
    uart_isr(UART1);
}
#endif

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
    uart_isr(UARTLP);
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
#if CONFIG_MODULE_UART_0_ENABLED
        case UART0:
            software_reset(GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_POS);	/* reset the device*/
            clk_enable(UART0_CFG_CLK);
            break;
#endif

#if CONFIG_MODULE_UART_1_ENABLED
        case UART1:
            software_reset(GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS);	/* reset the device*/
            clk_enable(UART1_CFG_CLK);
            break;
#endif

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
#if CONFIG_MODULE_UART_0_ENABLED
        case UART0:
            software_reset(GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_POS);	/* reset the device*/
            clk_disable(UART0_CFG_CLK);
            break;
#endif

#if CONFIG_MODULE_UART_1_ENABLED
        case UART1:
            software_reset(GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS);	/* reset the device*/
            clk_disable(UART1_CFG_CLK);
            break;
#endif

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
* I2C instance identifier (e.g., I2CM0, I2CM1, I2CS).
*
* \return void
*
*/

extern i2c_status_en i2c_isr(i2c_instance_en id);

void i2c_soc_init(i2c_instance_en id)
{
    switch(id)
    {
        case I2CM0:
            software_reset(GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_POS);
            clk_enable(I2C0_MSTR_CFG_CLK);
            break;
        case I2CM1:
            software_reset(GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_POS);
            clk_enable(I2C1_MSTR_CFG_CLK);
            break;
        case I2CS:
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
* I2C instance identifier (e.g., I2CM0, I2CM1, I2CS).
*
* \return void
*/

void i2c_soc_deinit(i2c_instance_en id)
{
    switch(id)
    {
        case I2CM0:
            software_reset(GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_POS);
            clk_disable(I2C0_MSTR_CFG_CLK);
            break;
        case I2CM1:
            software_reset(GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_POS);
            clk_disable(I2C1_MSTR_CFG_CLK);
            break;
        case I2CS:
            software_reset(GLOBAL_APB_PERIF_RST__I2C_SLV_SYNC_RST_POS);
            clk_disable(I2C_SLV_CFG_CLK);
            break;
        default:
            return;
    }
}


/*
* Interrupt service routine for I2C (I2CM0).
* Invokes the common I2C ISR with I2CLP instance.
*
* \return void
*/
ISR_CODE void PERIF_I2CM0_Handler(void)
{
    i2c_isr(I2CM0);
}

/*
* Interrupt service routine for I2C (I2CM1).
* Invokes the common I2C ISR with I2CLP instance.
*
* \return void
*/
ISR_CODE void PERIF_I2CM1_Handler(void)
{
   i2c_isr(I2CM1);
}

/*
* Interrupt service routine for I2C (I2CS).
* Invokes the common I2C ISR with I2CS instance.
*
* \return void
*/

#if CONFIG_MODULE_I2C_S_ENABLED
ISR_CODE void PERIF_I2CS_Handler(void)
{
    i2c_isr(I2CS);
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
extern void spi_transfer_non_blocking_interrupt(spi_instance_en inst_id);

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
    spi_transfer_non_blocking_interrupt(SPI_C);
}

/**
 * \brief	SPI driver interrupt service routine
 * \details	This function handles all spi interrupt types - receive, transmit, errors
 * \param	none
 * \return	none
 */
ISR_CODE void PERIF_SSI_SPIS_Handler(void)
{
    spi_transfer_non_blocking_interrupt(SPI_P);
}

#endif  /* CONFIG_MODULE_SPI_ENABLED */

/*********************************************************************************************************/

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
 * \brief  DMA0 Channel 0 ISR
 * \details Handles interrupt for DMA0 Channel 0
 */
ISR_CODE void DMA0_Channel0_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 0);
}

/**
 * \brief  DMA0 Channel 1 ISR
 * \details Handles interrupt for DMA0 Channel 1
 */
ISR_CODE void DMA0_Channel1_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 1);
}

/**
 * \brief  DMA0 Channel 2 ISR
 * \details Handles interrupt for DMA0 Channel 2
 */
ISR_CODE void DMA0_Channel2_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 2);
}

/**
 * \brief  DMA0 Channel 3 ISR
 * \details Handles interrupt for DMA0 Channel 3
 */
ISR_CODE void DMA0_Channel3_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 3);
}

/**
 * \brief  DMA0 Channel 4 ISR
 * \details Handles interrupt for DMA0 Channel 4
 */
ISR_CODE void DMA0_Channel4_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 4);
}

/**
 * \brief  DMA0 Channel 5 ISR
 * \details Handles interrupt for DMA0 Channel 5
 */
ISR_CODE void DMA0_Channel5_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 5);
}

/**
 * \brief  DMA0 Channel 6 ISR
 * \details Handles interrupt for DMA0 Channel 6
 */
ISR_CODE void DMA0_Channel6_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 6);
}

/**
 * \brief  DMA0 Channel 7 ISR
 * \details Handles interrupt for DMA0 Channel 7
 */
ISR_CODE void DMA0_Channel7_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 7);
}

/**
 * \brief  DMA1 Channel 0 ISR
 * \details Handles interrupt for DMA1 Channel 0
 */
ISR_CODE void DMA1_Channel0_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 0);
}

/**
 * \brief  DMA1 Channel 1 ISR
 * \details Handles interrupt for DMA1 Channel 1
 */
ISR_CODE void DMA1_Channel1_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 1);
}

/**
 * \brief  DMA1 Channel 2 ISR
 * \details Handles interrupt for DMA1 Channel 2
 */
ISR_CODE void DMA1_Channel2_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 2);
}

/**
 * \brief  DMA1 Channel 3 ISR
 * \details Handles interrupt for DMA1 Channel 3
 */
ISR_CODE void DMA1_Channel3_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 3);
}

/**
 * \brief  DMA1 Channel 4 ISR
 * \details Handles interrupt for DMA1 Channel 4
 */
ISR_CODE void DMA1_Channel4_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 4);
}

/**
 * \brief  DMA1 Channel 5 ISR
 * \details Handles interrupt for DMA1 Channel 5
 */
ISR_CODE void DMA1_Channel5_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 5);
}

/**
 * \brief  DMA1 Channel 6 ISR
 * \details Handles interrupt for DMA1 Channel 6
 */
ISR_CODE void DMA1_Channel6_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 6);
}

/**
 * \brief  DMA1 Channel 7 ISR
 * \details Handles interrupt for DMA1 Channel 7
 */
ISR_CODE void DMA1_Channel7_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 7);
}

#endif /* CONFIG_MODULE_DMA_ENABLED */
