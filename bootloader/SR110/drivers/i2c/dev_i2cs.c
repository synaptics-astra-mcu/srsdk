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
 * @file	dev_i2cs.c
 *
 * @brief	This file implements the I2C slave Device
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <stdbool.h>
#include "dev_i2cs.h"
// Type Definitions
#include "typedefs.h"
// Hardware Macros
#include "hw_reg_macro.h"
// Hardware Registers
#include "global_registers.h"
#include "i2cs_registers.h"
// Utilities
#include "utils.h"
// Clock Driver
#include "clk.h"


/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
#define TX_FIFO_MAX_SIZE_IN_BYTES 	(0x3F) 										// I2CS TX Fifo max size in Bytes
#define I2CS_IRQn             		(22) 										// I2CS IRQ number
#define I2C_INT_RD_REQ				(I2CS_IC_INTR_STAT__R_RD_REQ_MASK) 			// I2CS READ Request Interrupt number
#define I2C_INT_SCL_STUCK			(I2CS_IC_INTR_STAT__R_SCL_STUCK_AT_LOW_MASK)// I2CS Clock Stuck Interrupt number

/*----------------------------------------------------------------------------
Variable Definitions
*---------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
static uint32_t p_rx_ready			(void);
static uint32_t p_tx_ready			(void);
static void 	p_enable_clk		(void);
static void 	p_reset_module		(void);
static void		p_set_io_ctrl		(void);
static bool 	p_is_clk_streching	(void);

/*----------------------------------------------------------------------------
 Function definitions
 *---------------------------------------------------------------------------*/

/**
 * @fn uint32_t dev_i2cs_open(void*)
 * @brief Initialize the I2CS module
 * 		  It is not necessary to program any of the *CNT registers if the DW_apb_i2c is enabled to
		  operate only as an I2C slave, since these registers are used only to determine the SCL timing
		  requirements for operation as an I2C master

		  FPGA:
		  core_clock = 10,000,000

		  ASIC pllbypass:
		  core_clock = 6,000,000
		  ASIC pll on:
		  core_clock = 50,000,000

		  speed = 1,000,000

		  high_count 	= core_clock / speed * 33 / 100;
		  low_count 	= core_clock / speed - high_count;
		  hold_count 	= low_count * 30 / 100;


		  i2c_slv_core_clk = 3MHz(pll bypass)
							 50MHz(pll)
		  thus i2cs clk tick time is 333.333nanosec, 0.333us, 0.000333ms(pll bypass)
									 20nanosec, 	 0.02us,  0.00002ms(pll)
		  thus 3,000 ticks  = 1ms(pll bypass)
			   50,000 ticks = 1ms(pll)
 *
 * @param p_param - Pointer for I2CS parameters structure
 * @return APBL_RC_OK or APBL_RC_FAIL
 */
uint32_t dev_i2cs_open(void *p_param)
{
	uint32_t ret_code = APBL_RC_OK;
	uint32_t addr = *((uint32_t*)p_param);
	uint8_t high_count = 0, low_count = 0, hold_count = 0;
	uint32_t clk_low_timeout_in_i2cs_clk_units = 0, cpu_clk_freq = 0;

	clk_get_rate(CPU_CLK, &cpu_clk_freq);

	clk_low_timeout_in_i2cs_clk_units = 10000 * 1000; 											// 1sec timeout (based on 10Mhz i2cs core clk)

	high_count = 6; low_count = 8; hold_count = 2;

	p_reset_module();
	p_enable_clk();																				// enable clocks for i2c slv
	p_set_io_ctrl();
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PINMUX_CNTL_BUS, I2C_SLV_SDA, 1)			// Set I2C_SLV_SDA MUX as I2C_SLV_SDA line
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PINMUX_CNTL_BUS, I2C_SLV_SCL, 1)			// Set I2C_SLV_SCL MUX as I2C_SLV_SCL line
	hw_reg_write(I2CS_BASE_ADDRESS + I2CS_IC_ENABLE_OFFSET, 		0); 						// 1. 	Disable the i2cs controller
	//hw_reg_write(I2CS_BASE_ADDRESS + I2CS_IC_FS_SPKLEN_OFFSET, 	3); 						// 	I2C Ultra-Fast mode spike suppression limit. sets the duration, measured in ic_clk cycles, of the longest spike in the SCL or SDA lines that will be filtered out by the spike suppression logic
	hw_reg_write(I2CS_BASE_ADDRESS + I2CS_IC_SAR_OFFSET, 			addr	);					// 2. 	Set slave address
	hw_reg_write(I2CS_BASE_ADDRESS + I2CS_IC_CON_OFFSET, 			(((2 << 1) | (1 << 11)))); 	// 3.  bit #0 		MASTER_MODE 				= 0x0 (DISABLED): Master mode is disabled
																								//		bit #2:1	SPEED 						= 0x2 (FAST): Fast or Fast Plus mode of operation (fast mode (<=400 kbit/s) or fast mode plus (<=1000Kbit/s))
																								// 	bit #3		IC_10BITADDR_SLAVE 			= 0x0 (ADDR_7BITS): Slave 7Bit addressing
																								//		bit #4 		IC_10BITADDR_MASTER 		= 0x0 (ADDR_7BITS): Master 7-bit addressing mode
																								//		bit	#5		IC_RESTART_EN 				= 0x0 (DISABLED): Master restart disabled
																								// 	bit #6 		IC_SLAVE_DISABLE 			= 0x0 (SLAVE_ENABLED): Slave mode is enabled
																								//		bit	#7		STOP_DET_IFADDRESSED 		= 0x0 (DISABLED): slave issues STOP_DET intr always
																								//		bit #8		TX_EMPTY_CTRL 				= 0x0 (DISABLED): Default behaviour of TX_EMPTY interrupt
																								//		bit #9 		RX_FIFO_FULL_HLD_CTRL 		= 0x0 (DISABLED): Overflow when RX_FIFO is full
																								//		bit #10 	STOP_DET_IF_MASTER_ACTIVE 	= 0x0 (DISABLED): Master issues the STOP_DET interrupt irrespective of whether master is active or not
																								// 	bit #11		BUS_CLEAR_FEATURE_CTRL 		= 0x1 (ENABLED): Bus Clear Feature is enabled.
	HW_REG_FIELD_WRITE(	I2CS_BASE_ADDRESS, 														// 4. program clk low timeout to 1sec
						I2CS_IC_SCL_STUCK_AT_LOW_TIMEOUT,
						IC_SCL_STUCK_LOW_TIMEOUT,
						clk_low_timeout_in_i2cs_clk_units)
	HW_REG_FIELD_WRITE(I2CS_BASE_ADDRESS, I2CS_IC_FS_SCL_LCNT, IC_FS_SCL_LCNT, low_count)		// 5. configure setup time
	HW_REG_FIELD_WRITE(I2CS_BASE_ADDRESS, I2CS_IC_FS_SCL_HCNT, IC_FS_SCL_HCNT, high_count)
	HW_REG_FIELD_WRITE(I2CS_BASE_ADDRESS, I2CS_IC_SDA_HOLD, IC_SDA_RX_HOLD, hold_count)
	HW_REG_FIELD_WRITE(I2CS_BASE_ADDRESS, I2CS_IC_SDA_HOLD, IC_SDA_TX_HOLD, hold_count)
	hw_reg_write(I2CS_BASE_ADDRESS + I2CS_IC_ENABLE_OFFSET, 1); 								// 6. 	Enable the i2cs controller
	hw_reg_write(I2CS_BASE_ADDRESS + I2CS_IC_INTR_MASK_OFFSET, 0x0);  							// 7. interrupt mask (enable) all

	return ret_code;
}

/**
 * @fn uint32_t dev_i2cs_close(void)
 * @brief De-Init the I2CS module
 *
 * @return APBL_RC_OK or APBL_RC_FAIL
 */
uint32_t dev_i2cs_close(void )
{
	HW_REG_FIELD_WRITE(I2CS_BASE_ADDRESS, I2CS_IC_ENABLE, ENABLE, 0x0)					// 0x0 (DISABLED): I2C is disabled
	HW_REG_FIELD_CLEAR(GLOBAL_BASE_ADDRESS, GLOBAL_I2C_SLV_CORE_CLK_CTRL, EN)			// Block disable
	HW_REG_FIELD_CLEAR(GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2, I2C_SLV_CFG_CLK_EN) 	// I2CS APB clock disable prior to mux setting
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PINMUX_CNTL_BUS, I2C_SLV_SDA, 0)		// Set I2C_SLV_SDA MUX as GPIO44
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PINMUX_CNTL_BUS, I2C_SLV_SCL, 0)		// Set I2C_SLV_SCL MUX as GPIO45

	return APBL_RC_OK;
}

/**
 * @fn void dev_i2cs_tx_data(void*, uint32_t)
 * @brief Write data into the I2CS TX Fifo
 * 		  This is a blocking function
 *
 * @param p_data - Data pointer
 * @param u32_size - Data size in Bytes
 */
void dev_i2cs_tx_data(void* p_data, uint32_t u32_size)
{
	uint32_t i = 0;
	uint8_t *p_u8_data_buff = (uint8_t*)p_data; 													// accessing data in byte format

	uint32_t int_status = hw_reg_read(I2CS_BASE_ADDRESS + I2CS_IC_RAW_INTR_STAT_OFFSET);			// read the i2cs intr status register
	while (0 == (int_status & I2C_INT_RD_REQ)) 														// polling on RD_REQ interrupt
		int_status = hw_reg_read(I2CS_BASE_ADDRESS + I2CS_IC_RAW_INTR_STAT_OFFSET);

	while (i < u32_size)
	{
		while (!p_tx_ready())	    																// wait until i2cs is ready to send (tx fifo isn't full)
		{

		}
		hw_reg_write(I2CS_BASE_ADDRESS + I2CS_IC_DATA_CMD_OFFSET, (p_u8_data_buff[i++] & 0xFF)); 	// write char by char to i2cs tx fifo
	}
}

/**
 * @fn uint32_t dev_i2cs_rx_byte(void)
 * @brief Read 1-Byte from the I2CS RX Fifo
 * 		  This is a blocking function
 *
 * @return 1-Byte
 */
uint32_t dev_i2cs_rx_byte(void)
{
	while (!p_rx_ready())															// wait until i2cs is ready to receive i.e. rx fifo isn't empty
	{

	}
	return (HW_REG_FIELD_READ(I2CS_BASE_ADDRESS, I2CS_IC_DATA_CMD, DAT) & 0xFF); 	// read data from i2cs rx fifo, return data received
}

/**
 * @fn uint32_t dev_i2cs_rx_word(void)
 * @brief Read 4-Bytes from the I2CS RX Fifo
 *
 * @return 4-Bytes
 */
uint32_t dev_i2cs_rx_word(void)
{
	uint32_t u32_val = 0;

	while (HW_REG_FIELD_READ(I2CS_BASE_ADDRESS, I2CS_IC_RXFLR, RXFLR) < 4)
	{

	}

	u32_val = (HW_REG_FIELD_READ(I2CS_BASE_ADDRESS, I2CS_IC_DATA_CMD, DAT) & 0xFF);
	u32_val |= ((HW_REG_FIELD_READ(I2CS_BASE_ADDRESS, I2CS_IC_DATA_CMD, DAT) & 0xFF) << 8);
	u32_val |= ((HW_REG_FIELD_READ(I2CS_BASE_ADDRESS, I2CS_IC_DATA_CMD, DAT) & 0xFF) << 16);
	u32_val |= ((HW_REG_FIELD_READ(I2CS_BASE_ADDRESS, I2CS_IC_DATA_CMD, DAT) & 0xFF) << 24);

	return u32_val;
}

/**
 * @fn void dev_i2cs_clr_rd_req_int(void)
 * @brief Clear a RD_REQ interrupt over the I2CS module
 *
 */
void dev_i2cs_clr_rd_req_int(void)
{
	hw_reg_read(I2CS_BASE_ADDRESS + I2CS_IC_CLR_RD_REQ_OFFSET); // clear the RD_REQ interrupt
}

/**
 * @fn uint32_t dev_i2cs_is_lock(void)
 * @brief Check the I2CS RX Fifo state
 *
 * @return 0: RX FIFO empty 1: RX FIFO isn't empty
 */
uint32_t dev_i2cs_is_lock(void)
{
	/*
	0: Receive FIFO is empty
	1: Receive FIFO is not empty
	1 means there is data in rx fifo - enough to understand we are locked
	*/
	return (0 != HW_REG_FIELD_READ(I2CS_BASE_ADDRESS, I2CS_IC_STATUS, RFNE));
}

/**
 * @fn void i2cs_Handler(void)
 * @brief I2CS interrupt handler
 *
 */
void i2cs_Handler(void)
{
	// TBD
}

/**
 * @fn uint32_t p_rx_ready(void)
 * @brief Test whether I2CS is ready to receive (RX Fifo isn't empty)
 *
 * @return 1 ready, 0 not ready
 */
static uint32_t p_rx_ready(void)
{
	uint32_t i2cs_addr = I2CS_ADDRESS;

	if (p_is_clk_streching())
	{
		dev_i2cs_open((void*)&i2cs_addr); 										// reset the i2cs ic due to clock stretching
	}

	return (0 != HW_REG_FIELD_READ(I2CS_BASE_ADDRESS, I2CS_IC_RXFLR, RXFLR)); 	// get the number of valid data entries in the rx fifo and ensure it is not empty
}

/**
 * @fn void p_enable_clk(void)
 * @brief Enable the I2CS clocks
 *
 */
static void p_enable_clk(void)
{
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2, I2C_SLV_CFG_CLK_EN, 1) 	// I2CS APB clock enable (after mux setting)
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_I2C_SLV_CORE_CLK_CTRL, EN, 1)		// Block enable
}

/**
 * @fn uint32_t p_tx_ready(void)
 * @brief Test whether I2CS is ready to send (TX Fifo isn't full)
 *
 * @return 1 ready, 0 not ready
 */
static uint32_t p_tx_ready(void)
{
	// get the number of valid data entries in the tx fifo and ensure it is not exceeds the max fifo size
	return (HW_REG_FIELD_READ(I2CS_BASE_ADDRESS, I2CS_IC_TXFLR, TXFLR) < TX_FIFO_MAX_SIZE_IN_BYTES);
}

/**
 * @fn void p_reset_module(void)
 * @brief Reset the I2CS module
 *
 */
static void p_reset_module(void)
{
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_APB_PERIF_RST, 		I2C_SLV_SYNC_RST, 1)	// write 1 to assert reset
	HW_REG_FIELD_READ(GLOBAL_BASE_ADDRESS, 	GLOBAL_APB_PERIF_RST_STS, 	I2C_SLV_SYNC_RST);		// read status bit
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_APB_PERIF_RST, 		I2C_SLV_SYNC_RST, 0)	// write 0 to de-assert reset
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_APB_PERIF_RST_STS, 	I2C_SLV_SYNC_RST, 0) 	// clear status bit to finish the sequence
}

/**
 * @fn void p_set_io_ctrl(void)
 * @brief Configure the I2CS IO Control
 *
 */
static void	p_set_io_ctrl(void)
{
	// DS0=0, DS1=0, HE=0, IE=1, PE=1, PS=1, SL=0, ST0=1, ST1=0 -> 0xB8
	// DS=Drive Strength - Defines Output Pad strength
	// HE=Hold Enable - Enable Bus Hold when this bit is 1 for corresponding pad
	// This field acts as Keeper - means that the input will stay in the last stable value it received, even if there is no external pull up or drive on the line.
	// if keeper is enabled , X state should be not possible.
	// IE=Input Enable
	// PE=Pull Enable - Enable the Pull Down or Up based on PS
	// PS=Pull State - Valid only when when PE=1
	// SL=Slew Rate control enable
	// ST=Schmitt Trigger Enable
	hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_I2C_SLV_SDACNTL_OFFSET, 0xB8);
	hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_I2C_SLV_SCLCNTL_OFFSET, 0xB8);
}

/**
 * @fn bool p_is_clk_streching(void)
 * @brief Check for I2CS Clock Streching situation
 *
 * @return True or False
 */
static bool p_is_clk_streching(void)
{
	bool b_ret = false;
	uint32_t int_raw_status = hw_reg_read(I2CS_BASE_ADDRESS + I2CS_IC_RAW_INTR_STAT_OFFSET); // read the i2cs raw intr status register
	if (int_raw_status & I2C_INT_SCL_STUCK)
		b_ret = true;
	else
		b_ret = false;

	return b_ret;
}

// EOF
