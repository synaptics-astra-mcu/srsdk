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
 * @file	dev_spis.c
 *
 * @brief	This file implements the SPI slave Device
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include "dev_spis.h"
// Type Definitions
#include "typedefs.h"
// Utilities
#include "utils.h"
// Hardware Macros
#include "hw_reg_macro.h"
// Hardware Registers
#include "spis_registers.h"
#include "gpio0_registers.h"
#include "global_registers.h"
#include "aon_main_registers.h"
// RTE
#include "RTE_Components.h"
#include CMSIS_device_header

/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
#define TX_FIFO_MAX_SIZE_IN_BYTES 	(0x100) 			// SPIS TX Fifo max size in Bytes
#define SPIS_IRQn             		(24)				// SPIS IRQ number
#define SPI_GPIO_CS				    (3)					// GPIO number to detect SPI
#define GPIO_3 						(1 << SPI_GPIO_CS) 	// GPIO 3 number


/*----------------------------------------------------------------------------
Variable Definitions
*---------------------------------------------------------------------------*/
uint32_t g_spi_int_occured = 0;		// changed in ISR when interface detections triggered

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
static uint32_t p_rx_ready		(void);
static uint32_t p_tx_ready		(void);
static void 	p_enable_clk	(void);
static void		p_set_io_ctrl	(void);


/*----------------------------------------------------------------------------
 Function definitions
 *---------------------------------------------------------------------------*/

/**
 * @fn uint32_t dev_spis_open(void*)
 * @brief Initialize the SPIS module
 *
 * @param p_param - Pointer for SPIS parameters structure
 * @return APBL_RC_OK or APBL_RC_FAIL
 */
uint32_t dev_spis_open(void *p_param)
{
	uint32_t ret_code = APBL_RC_OK;

	p_enable_clk();																										// enable spi slv clocks
	p_set_io_ctrl();
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS, SPI_SLV_MISO, IOMUX_SPI_SLV_MISO)	// Set SPI_SLV_MISO MUX as SPI_SLV_MISO line
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS, SPI_SLV_MOSI, IOMUX_SPI_SLV_MOSI)	// Set SPI_SLV_MISO MUX as SPI_SLV_MISO line
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS, SPI_SLV_CLK, IOMUX_SPI_SLV_CLK)	// Set SPI_SLV_CLK MUX as SPI_SLV_CLK line
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS, SPI_SLV_CS, IOMUX_SPI_SLV_CS)		// Set SPI_SLV_CS MUX as SPI_SLV_CS line
	HW_REG_FIELD_CLEAR(SPIS_BASE_ADDRESS, SPIS_SSIENR, SSI_EN) 															// disable all spis operations
	HW_REG_FIELD_WRITE(SPIS_BASE_ADDRESS, SPIS_CTRLR0, TMOD, 0) 														// Transfer Mode: 				0x0 Transmit & Receive
	HW_REG_FIELD_WRITE(SPIS_BASE_ADDRESS, SPIS_CTRLR0, SCPOL, 0)														// Serial Clock Polarity: 		0x0 (SCLK_LOW): Inactive state of serial clock is low
	HW_REG_FIELD_WRITE(SPIS_BASE_ADDRESS, SPIS_CTRLR0, SCPH, 0);														// Serial Clock Phase: 		0x0 (SCPH_MIDDLE): Serial clock toggles in middle of first data bit
	HW_REG_FIELD_WRITE(SPIS_BASE_ADDRESS, SPIS_CTRLR0, DFS_32, 7)														// Data Frame Size: 			0x7 (FRAME_08BITS): 8-bit serial data transfer
	HW_REG_FIELD_CLEAR(SPIS_BASE_ADDRESS, SPIS_CTRLR0, SSTE)															// Slave Select Toggle Enable: 0x0 CS will stay low and sclk will run continuously for the duration of the transfer
	HW_REG_FIELD_WRITE(SPIS_BASE_ADDRESS, SPIS_SSIENR, SSI_EN, 1)														// enable all spis operations

	return ret_code;
}

/**
 * @fn uint32_t dev_spis_close(void)
 * @brief De-Init the SPIS module
 *
 * @return APBL_RC_OK or APBL_RC_FAIL
 */
uint32_t dev_spis_close(void )
{
	uint32_t ret_code = APBL_RC_OK;

	NVIC_DisableIRQ(SPIS_IRQn);																			// disable interrupt
	HW_REG_FIELD_CLEAR(GLOBAL_BASE_ADDRESS, GLOBAL_SPI_SLV_SSI_CLK_CTRL, EN)							// Block disable
	HW_REG_FIELD_CLEAR(GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2, SPI_SLV_CFG_CLK_EN) 					// SPI SLV APB clock disable prior to mux setting
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS, SPI_SLV_MISO, 0)	// Set SPI_SLV_MISO MUX as GPIO0
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS, SPI_SLV_MOSI, 0)	// Set SPI_SLV_MISO MUX as GPIO1
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS, SPI_SLV_CLK, 0)	// Set SPI_SLV_CLK MUX as GPIO2
	HW_REG_FIELD_WRITE(AON_MAIN_BASE_ADDRESS, AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS, SPI_SLV_CS, 0)	// Set SPI_SLV_CS MUX as GPIO3
	
	return ret_code;
}

/**
 * @fn void dev_spis_tx_data(void*, uint32_t)
 * @brief Write data into the SPIS TX Fifo
 * 		  This is a blocking function
 *
 * @param p_data - Data pointer
 * @param u32_size - Data size in Bytes
 */
void dev_spis_tx_data(void* p_data, uint32_t u32_size)
{
	uint32_t i = 0;
	uint8_t *p_u8_data_buff = (uint8_t*)p_data;													// accessing data in byte format

	while (i < u32_size)
	{
		if (p_tx_ready())	    																// verify tx fifo is not full before write data
		{
			hw_reg_write(SPIS_BASE_ADDRESS + SPIS_DR0_OFFSET, (p_u8_data_buff[i++] & 0xFF)); 	// write char by char to spis tx fifo
		}
	}
}

/**
 * @fn uint32_t dev_spis_rx_byte(void)
 * @brief Read 1-Byte from the SPIS RX Fifo
 * 		  This is a blocking function
 *
 * @return 1-Byte
 */
uint32_t dev_spis_rx_byte(void)
{
	while (!p_rx_ready())													// wait until spis is ready to receive i.e. rx fifo isn't empty
	{

	}
	return (HW_REG_FIELD_READ(SPIS_BASE_ADDRESS, SPIS_DR0, DR) & 0xFF); 	// read data from spis rx fifo, return data received
}

/**
 * @fn uint32_t dev_spis_rx_word(void)
 * @brief Read 4-Bytes from the SPIS RX Fifo
 *
 * @return 4-Bytes
 */
uint32_t dev_spis_rx_word(void)
{
	uint32_t u32_val = 0;

	while (HW_REG_FIELD_READ(SPIS_BASE_ADDRESS, SPIS_RXFLR, RXTFL) < 4)
	{

	}

	u32_val = (HW_REG_FIELD_READ(SPIS_BASE_ADDRESS, SPIS_DR0, DR) & 0xFF);
	u32_val |= ((HW_REG_FIELD_READ(SPIS_BASE_ADDRESS, SPIS_DR0, DR) & 0xFF) << 8);
	u32_val |= ((HW_REG_FIELD_READ(SPIS_BASE_ADDRESS, SPIS_DR0, DR) & 0xFF) << 16);
	u32_val |= ((HW_REG_FIELD_READ(SPIS_BASE_ADDRESS, SPIS_DR0, DR) & 0xFF) << 24);

	return u32_val;
}

/**
 * @fn uint32_t p_rx_ready(void)
 * @brief Test whether SPIS is ready to receive (RX Fifo isn't empty)
 *
 * @return 1 ready, 0 not ready
 */
static uint32_t p_rx_ready(void)
{
	return (0 != HW_REG_FIELD_READ(SPIS_BASE_ADDRESS, SPIS_RXFLR, RXTFL)); // Receive FIFO Level. Contains the number of valid data entries in the receive FIFO.
}

/**
 * @fn uint32_t p_tx_ready(void)
 * @brief Test whether SPI is ready to send (TX Fifo isn't full)
 *
 * @return 1 ready, 0 not ready
 */
static uint32_t p_tx_ready(void)
{
	return (HW_REG_FIELD_READ(SPIS_BASE_ADDRESS, SPIS_TXFLR, TXTFL) < 0x20); // check the level of the data in the TX fifo (depth is 32 BYTES)
}

/**
 * @fn void p_enable_clk(void)
 * @brief Enable the SPIS clocks
 *
 */
static void p_enable_clk(void)
{
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2, SPI_SLV_CFG_CLK_EN, 1) // spis APB clock enable (after mux setting)
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_SPI_SLV_SSI_CLK_CTRL, EN, 1)		// Block enable
}

/**
 * @fn void p_set_io_ctrl(void)
 * @brief Configure the SPIS IO Control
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
	hw_reg_write(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL_OFFSET, 0x39);
	hw_reg_write(AON_MAIN_BASE_ADDRESS + AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL_OFFSET, 0x39);
}

// EOF
