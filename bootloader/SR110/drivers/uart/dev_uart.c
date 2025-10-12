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
 * @file	dev_uart.c
 *
 * @brief	This file implements the Uart Device
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include "dev_uart.h"
// Type Definitions
#include "typedefs.h"
// Utilities
#include "utils.h"
// Hardware Macros
#include "hw_reg_macro.h"
// Hardware Registers
#include "uart0_registers.h"
#include "gpio0_registers.h"
#include "global_registers.h"
#include "aon_main_registers.h"

/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
// convert baudrate to divisor
#define UART_DATABITS_DEFAULT_MASK 	(3) 		// 8 data bits per character
#define IOMUX_UART0_TX 				(0x1) 		// pin mux value for uart0 tx
#define IOMUX_UART0_RX 				(0x1)		// pin mux value for uart0 rx
#define SYNC_BYTE					(0x5A) 		// SYNC Byte

/*----------------------------------------------------------------------------
Variable Definitions
*---------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/

static void	p_set_pinmux			(void);
static void p_sw_reset				(void);
static void p_enable_clk			(void);
static void p_set_fixed_baud_rate	(uint32_t int_div, uint32_t frac_div);
static void p_send_char				(uint8_t chr);
static uint32_t p_rx_ready			(void);
static uint32_t p_tx_ready			(void);
static void	p_set_io_ctrl			(void);

/*----------------------------------------------------------------------------
 Function definitions
 *---------------------------------------------------------------------------*/

/**
 * @fn uint32_t dev_uart_open(void*)
 * @brief Initialize the UART0 module
 *
 * @param p_param - Pointer for UART0 parameters structure
 * @return  APBL_RC_OK or APBL_RC_FAIL
 */
uint32_t dev_uart_open(void *p_param)
{
	uint32_t ret_code = APBL_RC_OK;
	t_st_UART_CFG *p_st_uart_cfg = (t_st_UART_CFG *)p_param;

#if ((FPGA_ENV == 0) && (VELOCE_ENV == 0)) 																	// set uart clock divider selection into 4, means Divide by 8 (to get uart core clock of 50MHz out of cpu core clock of 400MHz)
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_UART0_CORE_CLK_CTRL, SEL, 4)							// Set uart0 divider
#endif

	p_enable_clk();																							// enable uart0 clocks

	p_set_io_ctrl();

	p_set_pinmux(); 																						// set pin mux
	// TODO: probably might be removed as it is relevant only for shadow register
	////////////////////////////////////////////////////////////////////////////////////////////
	p_sw_reset(); 																							// do uart software reset.
	p_utils_wait_nop(10);																					// delay after reset
	////////////////////////////////////////////////////////////////////////////////////////////
	p_set_fixed_baud_rate(p_st_uart_cfg->int_div, p_st_uart_cfg->frac_div);								// set baud rate

	HW_REG_FIELD_CLEAR(UART0_BASE_ADDRESS, UART0_MCR, LoopBack)												// disable loopback
	HW_REG_FIELD_CLEAR(UART0_BASE_ADDRESS, UART0_MCR, AFCE)													// set No Hardware Flow Control
	hw_reg_write(UART0_BASE_ADDRESS + UART0_FCR_OFFSET, UART0_FCR__FIFOE_RESET);							// FIFO (rx+tx) Disable
	hw_reg_write(UART0_BASE_ADDRESS + UART0_FCR_OFFSET, (UART0_FCR__RFIFOR_MASK | UART0_FCR__XFIFOR_MASK));	// FIFO (rx+tx) Reset
	hw_reg_write(UART0_BASE_ADDRESS + UART0_FCR_OFFSET, UART0_FCR__FIFOE_MASK); 							// FIFO (rx+tx) Enable
	p_utils_wait_nop(100);

	return ret_code;
}

/**
 * @fn uint32_t dev_uart_close(void)
 * @brief De-Inuit the UART0 module
 *
 * @return APBL_RC_OK or APBL_RC_FAIL
 */
uint32_t dev_uart_close(void )
{
	uint32_t ret_code = APBL_RC_OK;

	HW_REG_FIELD_CLEAR(GLOBAL_BASE_ADDRESS, GLOBAL_UART0_CORE_CLK_CTRL, EN)								// Block disable
	HW_REG_FIELD_CLEAR(GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2, UART0_CFG_CLK_EN) 						// UART0 APB clock disable prior to mux setting
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS, SPI_SLV_MISO, 0)	// Set SPI_SLV_MISO MUX as GPIO0
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS, SPI_SLV_MOSI, 0)	// Set SPI_SLV_MOSI MUX as GPIO1

	return ret_code;
}

/**
 * @fn void dev_uart_tx_data(void*, uint32_t)
 * @brief Write data into the UART0 TX Fifo
 * 		  This is a blocking function
 *
 * @param p_data - Data pointer
 * @param u32_size - Data size in Bytes
 */
void dev_uart_tx_data(void* p_data, uint32_t u32_size)
{
	uint32_t i = 0;
	uint8_t *p_u8_data_buff = (uint8_t*)p_data;		// accessing data in byte format

	while (i < u32_size) 							// write char by char to uart Tx fifo
	{
		p_send_char((p_u8_data_buff[i++] & 0xFF));
	}
}

/**
 * @fn uint32_t dev_uart_rx_byte(void)
 * @brief Read 1-Byte from the UART0 RX Fifo
 * 		  This is a blocking function
 *
 * @return 1-Byte
 */
uint32_t dev_uart_rx_byte(void)
{
	while (!p_rx_ready())													// wait until uart is ready to receive i.e. Rx fifo isn't empty
	{

	}
	return (HW_REG_FIELD_READ(UART0_BASE_ADDRESS, UART0_RBR, RBR) & 0xFF); 	// read data from uart Rx fifo, return data received
}

/**
 * @fn uint32_t dev_uart_rx_word(void)
 * @brief Read 4-Bytes from the UART0 RX Fifo
 *
 * @return 4-Bytes
 */
uint32_t dev_uart_rx_word(void)
{	uint32_t u32_val = 0;

	while (HW_REG_FIELD_READ(UART0_BASE_ADDRESS, UART0_RFL, rfl) < 4)
	{

	}

	u32_val = (HW_REG_FIELD_READ(UART0_BASE_ADDRESS, UART0_RBR, RBR) & 0xFF);
	u32_val |= ((HW_REG_FIELD_READ(UART0_BASE_ADDRESS, UART0_RBR, RBR) & 0xFF) << 8);
	u32_val |= ((HW_REG_FIELD_READ(UART0_BASE_ADDRESS, UART0_RBR, RBR) & 0xFF) << 16);
	u32_val |= ((HW_REG_FIELD_READ(UART0_BASE_ADDRESS, UART0_RBR, RBR) & 0xFF) << 24);

	return u32_val;
}

/**
 * @fn void p_sw_reset(void)
 * @brief Reset hte UART0 module
 * 		  This register is valid only when the DW_apb_uart is configured to have
 * 		  additional shadow registers implemented (SHADOW = YES).
 *
 */
static void p_sw_reset(void)
{
	hw_reg_write(UART0_BASE_ADDRESS + UART0_SRR_OFFSET, (UART0_SRR__UR_MASK | UART0_SRR__RFR_MASK | UART0_SRR__XFR_MASK));
	/*
	wait until software reset completed
	This indicates that a serial transfer is in progress.
	When cleared indicates that the uart is idle or inactive.
	*/
	while (HW_REG_FIELD_READ(UART0_BASE_ADDRESS, UART0_USR, RSVD_BUSY))
	{

	}
}

/**
 * @fn void p_set_fixed_baud_rate(uint32_t, uint32_t)
 * @brief set uart baudrate
 * 		  baud rate = (sclk) / (16 * int_div)
 * 		  int_div = (sclk) / (baud_rate * 16)
 *
 * @param int_div - Integer divider
 * @param frac_div - Fractional divider
 */
static void p_set_fixed_baud_rate(uint32_t int_div, uint32_t frac_div)
{

	hw_reg_write(UART0_BASE_ADDRESS + UART0_LCR_OFFSET, UART0_LCR__DLAB_MASK);			// enable uart baudrate update
	HW_REG_FIELD_WRITE(UART0_BASE_ADDRESS, UART0_DLL, DLL, (int_div & 0xff)) 			// DLL - Divisor Latch (Low). lower 8-bits of a 16-bit
	HW_REG_FIELD_WRITE(UART0_BASE_ADDRESS, UART0_DLH, dlh, ((int_div >> 8) & 0xff)) 	// DLH - Divisor Latch (High). Upper 8-bits of a 16-bit
	HW_REG_FIELD_WRITE(UART0_BASE_ADDRESS, UART0_DLF, DLF, (frac_div & 0xf))			// DLF - Divisor Latch Fraction
	HW_REG_FIELD_WRITE(UART0_BASE_ADDRESS, UART0_LCR, DLS, UART0_LCR__DLS_MASK)			// Data Length Select: 0x3 (CHAR_8BITS): 8 data bits per character
	HW_REG_FIELD_CLEAR(UART0_BASE_ADDRESS, UART0_LCR, DLAB) 							// disable uart baudrate update
}

/**
 * @fn uint32_t p_tx_ready(void)
 * @brief Test whether UART0 is ready to send (TX Fifo isn't full)
 *
 * @return 1 ready, 0 not ready
 */
static uint32_t p_tx_ready(void)
{
	/*
	 Transmit FIFO Not Full.
	 This bit is only valid when FIFO_STAT == YES.
	 This is used to indicate that the transmit FIFO is not full.
	 This bit is cleared when the TX FIFO is full.
	 */
	return (0 != HW_REG_FIELD_READ(UART0_BASE_ADDRESS, UART0_USR, TFNF));
	//return (0 == HW_REG_FIELD_READ(UART0_BASE_ADDRESS, UART0_TFL, tfl)); // This indicates the number of data entries in the transmit FIFO.
}

/**
 * @fn uint32_t p_rx_ready(void)
 * @brief Test whether UART0 is ready to receive (RX Fifo isn't empty)
 *
 * @return 1 ready, 0 not ready
 */
static uint32_t p_rx_ready(void)
{
	/*
	Receive FIFO Not Empty.
	This bit is only valid when FIFO_STAT == YES.
	This is used to indicate that the receive FIFO contains one or more entries.
	This bit is cleared when the RX FIFO is empty.
	*/
	return (0 != HW_REG_FIELD_READ(UART0_BASE_ADDRESS, UART0_USR, RFNE));
}

/**
 * @fn void p_enable_clk(void)
 * @brief Enable uart0 clocks
 *
 */
static void p_enable_clk(void)
{
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2, UART0_CFG_CLK_EN, 1) 	// UART0 APB clock enable (after mux setting)
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_UART0_CORE_CLK_CTRL, EN, 1)			// Block enable
}

/**
 * @fn void p_send_char(uint8_t)
 * @brief Write char to UART0 TX Fifo
 * 		  This is a blocking function
 *
 * @param chr - Byte to write into the UART0 TX Fifo
 */
static void p_send_char(uint8_t chr)
{
	while (!p_tx_ready())	    								// wait until uart is ready to send (tx fifo isn't full)
	{

	}
	hw_reg_write(UART0_BASE_ADDRESS + UART0_THR_OFFSET, chr);	// write char to uart Tx fifo

	/////////////////////////////////////////////////////////////////////////////////////////////////
	// TODO: DEBUG ONLY - SHOULD BE REMOVED
	//p_utils_wait_nop(250);
	/////////////////////////////////////////////////////////////////////////////////////////////////
}

/**
 * @fn void p_set_pinmux(void)
 * @brief Configure the UART0 PIN MUX
 *
 */
static void	p_set_pinmux(void)
{
	// UART #0 via SPI_SLV pads
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS, SPI_SLV_MISO, 1) 	// Set SPI_SLV_MISO MUX as UART_TX line
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS, SPI_SLV_MOSI, 1) 	// Set SPI_SLV_MOSI MUX as UART_RX line
}

/**
 * @fn void p_set_io_ctrl(void)
 * @brief Configure the UART0 IO control
 *
 */
static void	p_set_io_ctrl(void)
{
	// DS0=1, DS1=0, HE=0, IE=1, PE=1, PS=1, SL=0, ST0=0, ST1=0 -> 0x39
	// DS=Drive Strength - Defines Output Pad strength
	// HE=Hold Enable - Enable Bus Hold when this bit is 1 for corresponding pad
	// This field acts as Keeper - means that the input will stay in the last stable value it received, even if there is no external pull up or drive on the line.
	// if keeper is enabled , X state should be not possible.
	// IE=Input Enable
	// PE=Pull Enable - Enable the Pull Down or Up based on PS
	// PS=Pull State - Valid only when when PE=1
	// SL=Slew Rate control enable
	// ST=Schmitt Trigger Enable
	hw_reg_write(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL_OFFSET, 0x39);
}

// EOF
