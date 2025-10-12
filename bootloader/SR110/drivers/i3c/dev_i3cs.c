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
 * @file	dev_i3cs.c
 *
 * @brief	This file implements the I3C slave Device
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <stdbool.h>
#include "dev_i3cs.h"
// Type Definitions
#include "typedefs.h"
// Utilities
#include "utils.h"
// Hardware Macros
#include "hw_reg_macro.h"
// Hardware Registers
#include "i3c1_registers.h"
#include "global_registers.h"

/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
#define I3C_CLEAR_INTERRUPTS		(I3C1_INTR_STATUS__BUSOWNER_UPDATED_STS_MASK 		|	\
									 I3C1_INTR_STATUS__IBI_UPDATED_STS_MASK 			| 	\
									 I3C1_INTR_STATUS__READ_REQ_RECV_STS_MASK 			|	\
									 I3C1_INTR_STATUS__DEFSLV_STS_MASK 					|	\
									 I3C1_INTR_STATUS__TRANSFER_ERR_STS_MASK 			|	\
									 I3C1_INTR_STATUS__DYN_ADDR_ASSGN_STS_MASK 			|	\
									 I3C1_INTR_STATUS__CCC_UPDATED_STS_MASK 			|	\
									 I3C1_INTR_STATUS__TRANSFER_ABORT_STS_MASK			|	\
									 I3C1_INTR_STATUS__RESP_READY_STS_MASK				|	\
									 I3C1_INTR_STATUS__CMD_QUEUE_READY_STS_MASK			|	\
									 I3C1_INTR_STATUS__IBI_THLD_STS_MASK 				|	\
									 I3C1_INTR_STATUS__RX_THLD_STS_MASK					|	\
									 I3C1_INTR_STATUS__TX_THLD_STS_MASK)

#define I3C_SET_SLV_INTERRUPTS		(I3C1_INTR_STATUS_EN__READ_REQ_RECV_STS_EN_MASK 	|	\
									 I3C1_INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_MASK 	|	\
									 I3C1_INTR_STATUS_EN__CCC_UPDATED_STS_EN_MASK 		|	\
									 I3C1_INTR_STATUS_EN__RESP_READY_STS_EN_MASK		|	\
									 I3C1_INTR_STATUS_EN__RX_THLD_STS_EN_MASK			|	\
									 I3C1_INTR_STATUS_EN__TX_THLD_STS_EN_MASK)

#define I3C_CONFIG_RESP_BUF_THLD_DEFAULT				0
#define I3C_CONFIG_CMD_EMPTY_BUF_THLD_DEFAULT			1
#define I3C_CONFIG_RX_START_THLD_DEFAULT				0
#define I3C_CONFIG_RX_BUF_THLD_DEFAULT					0
#define I3C_CONFIG_TX_START_THLD_DEFAULT				0
#define I3C_CONFIG_TX_EMPTY_BUF_THLD_DEFAULT			0
#define I3C_CMD_CMD_ATTR_TRANSMIT_WITHOUT_IBI			0
#define I3C_SYNAPTICS_MIPI_MANUFACTUR_ID				0x23C
#define I3C_SLAVE_BCR									0x6
#define I3C_SLAVE_BUS_IDLE_TIME_NS						1000*1000				// 1 ms based on spec in ns
#define NS_IN_SEC										1000*1000*1000
#define GET_PART_NUMBER(ID)								((ID & 0x0ffff000) >> 12)
#define GET_REVISION_ID(ID)								((ID & 0xf0000000) >> 28)



/**
 * @union un_i3c_cmd
 * @brief I3CS command
 *
 */
typedef union un_i3c_cmd {
    uint32_t raw;
    // (Slave) Transfer Command Data Structure
    struct {
        uint32_t cmd_attr	: 3;    // Command Attribute
        uint32_t tid		: 3;    // Transaction ID
        uint32_t			: 10;   // (Reserved)
        uint32_t dl			: 16;   // Data Length
    } st_slv_transfer_cmd;
} un_i3c_cmd_t;

/*----------------------------------------------------------------------------
Variable Definitions
*---------------------------------------------------------------------------*/
static bool g_is_i3c_open = false; // is I3CS initialized already flag?

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
static uint32_t p_rx_ready			(void);
static void 	p_enable_clk		(void);
static void 	p_i3c_rst			(void);
static void 	p_slv_pinmux		(void);
static void 	p_set_thld			(void);
static void 	p_set_slv_interrpts	(void);
static void 	p_set_slv_addrs		(uint32_t);
static void 	p_set_slv_pid		(void);
static void 	p_set_slv_timing	(void);
static void		p_set_io_ctrl		(void);

/*----------------------------------------------------------------------------
 Function definitions
 *---------------------------------------------------------------------------*/

/**
 * @fn uint32_t dev_i3cs_open(void*)
 * @brief Initialize the I3CS module
 *
 * @param p_param - Pointer for I3CS parameters structure
 * @return
 */
uint32_t dev_i3cs_open(void *p_param)
{
	uint32_t ret_code = APBL_RC_OK;
	uint32_t addr = *((uint32_t*)p_param);

	p_enable_clk(); 													// enable i3c clocks
	p_set_io_ctrl();
	p_i3c_rst();
	p_slv_pinmux();
	HW_REG_FIELD_CLEAR(I3C1_BASE_ADDRESS, I3C1_DEVICE_CTRL, ENABLE) 	// Ensure I3C is disabled
	p_set_thld();
	p_set_slv_interrpts();
	p_set_slv_timing();
	p_set_slv_addrs(addr);
	p_set_slv_pid();
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_DEVICE_CTRL, ENABLE, 1) // i3c_enable
	g_is_i3c_open = true;

	return ret_code;
}

/**
 * @fn uint32_t dev_i3cs_close(void)
 * @brief De-Init the I3CS module
 *
 * @return APBL_RC_OK or APBL_RC_FAIL
 */
uint32_t dev_i3cs_close(void )
{
	uint32_t ret_code = APBL_RC_OK;

	if (!g_is_i3c_open)
		return ret_code;

	hw_reg_write(I3C1_BASE_ADDRESS + I3C1_INTR_STATUS_EN_OFFSET, 0);					// slave disable interrupts
	hw_reg_write(I3C1_BASE_ADDRESS + I3C1_INTR_SIGNAL_EN_OFFSET, 0);					// slave disable signals
	HW_REG_FIELD_CLEAR(I3C1_BASE_ADDRESS, I3C1_DEVICE_CTRL, ENABLE) 					// disable device
	HW_REG_FIELD_CLEAR(GLOBAL_BASE_ADDRESS, GLOBAL_I3C1_CORE_CLK_CTRL, EN)				// Block disable
	HW_REG_FIELD_CLEAR(GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2, I3C1_CFG_CLK_EN) 		// I3CS APB clock disable prior to mux setting
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PINMUX_CNTL_BUS, I3C_SLV_SDA, 0)		// Set I3C_SLV_SDA MUX as GPIO46
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PINMUX_CNTL_BUS, I3C_SLV_SCL, 0) 	// Set I3C_SLV_SDA MUX as GPIO47

	return ret_code;
}

/**
 * @fn void dev_i3cs_tx_data(void*, uint32_t)
 * @brief Write data into the I3CS TX Fifo
 * 		  This is a blocking function
 *
 * @param p_data - Data pointer
 * @param u32_size - Data size in Bytes
 */
void dev_i3cs_tx_data(void* p_data, uint32_t u32_size)
{
	uint32_t *p_u32_data_buff = (uint32_t*)p_data;										// accessing data in byte format

	if (HW_REG_FIELD_READ(I3C1_BASE_ADDRESS, I3C1_QUEUE_STATUS_LEVEL, RESP_BUF_BLR))
	{
		// read response queue
		hw_reg_read(I3C1_BASE_ADDRESS + I3C1_RESPONSE_QUEUE_PORT_OFFSET);
	}
	// write to fifo
	hw_reg_write(I3C1_BASE_ADDRESS + I3C1_TX_DATA_PORT_OFFSET, *p_u32_data_buff);
}

/**
 * @fn uint32_t dev_i3cs_rx_byte(void)
 * @brief Read 1-Byte from the I3CS RX Fifo
 * 		  This is a blocking function
 * 		  NOT IN USE
 *
 * @return 1-Byte
 */
uint32_t dev_i3cs_rx_byte(void)
{
	uint32_t out;
	while (!p_rx_ready()) // wait until i3cs is ready to receive i.e. rx fifo isn't empty
	{

	}
	hw_reg_read(I3C1_BASE_ADDRESS + I3C1_RESPONSE_QUEUE_PORT_OFFSET);
	out = hw_reg_read(I3C1_BASE_ADDRESS + I3C1_RX_DATA_PORT_OFFSET);
	return (out);
}

/**
 * @fn uint32_t dev_i3cs_rx_word(void)
 * @brief Read 4-Bytes from the I3CS RX Fifo
 *
 * @return 4-Bytes
 */
uint32_t dev_i3cs_rx_word(void)
{
	uint32_t u32_val = 0;
	while (!p_rx_ready())	// wait until i3cs is ready to receive i.e. rx fifo isn't empty
	{

	}
	if (HW_REG_FIELD_READ(I3C1_BASE_ADDRESS, I3C1_QUEUE_STATUS_LEVEL, RESP_BUF_BLR))
	{
		// read response queue
		hw_reg_read(I3C1_BASE_ADDRESS + I3C1_RESPONSE_QUEUE_PORT_OFFSET);
	}
	u32_val = hw_reg_read(I3C1_BASE_ADDRESS + I3C1_RX_DATA_PORT_OFFSET);
	return (u32_val);
}

/**
 * @fn void dev_i3cs_send_tx_response_cmd(void)
 * @brief Send response command from slave to master
 *
 */
void dev_i3cs_send_tx_response_cmd(void)
{
	un_i3c_cmd_t cmd;
	cmd.raw = 0;
	cmd.st_slv_transfer_cmd.cmd_attr = I3C_CMD_CMD_ATTR_TRANSMIT_WITHOUT_IBI;
	cmd.st_slv_transfer_cmd.dl = 8;
	hw_reg_write(I3C1_BASE_ADDRESS + I3C1_COMMAND_QUEUE_PORT_OFFSET, cmd.raw);
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_INTR_STATUS, READ_REQ_RECV_STS, 1) 	// clear the RD_REQ interrupt
}

/**
 * @fn uint32_t dev_i3cs_is_lock(void)
 * @brief Check if the slave is enable, if enabled update rx,tx interrupts
 *
 * @return 1 - enabled, 0 - disabled
 */
uint32_t dev_i3cs_is_lock(void)
{
	/*
	check if the slave is enable
	Enable bit will turn on only when it will get a clock in the clock pin
	*/
	if ((0 != HW_REG_FIELD_READ(I3C1_BASE_ADDRESS, I3C1_DEVICE_CTRL, ENABLE)) && p_rx_ready())
	{
		// Dynamic address valid bit is set to 1 by the master after the master assign dynamic address to the slave
		if(0 == HW_REG_FIELD_READ(I3C1_BASE_ADDRESS, I3C1_DEVICE_ADDR, DYNAMIC_ADDR_VALID))
		{
			HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_INTR_STATUS, CCC_UPDATED_STS, 1)
			HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_INTR_STATUS, DYN_ADDR_ASSGN_STS, 1)
		}
		return 1;
	}
	else
	{
		return 0;
	}
}

/**
 * @fn uint32_t p_rx_ready(void)
 * @brief Test whether I3CS is ready to receive (RX Fifo isn't empty)
 *
 * @return 1 -ready, 0- not ready
 */
static uint32_t p_rx_ready(void)
{
	return (0 != HW_REG_FIELD_READ(I3C1_BASE_ADDRESS, I3C1_DATA_BUFFER_STATUS_LEVEL, RX_BUF_BLR));
}

/**
 * @fn void p_enable_clk(void)
 * @brief Enable i3c1 clocks
 *
 */
static void p_enable_clk(void)
{
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_CLK_ENABLE2, I3C1_CFG_CLK_EN, 1) 	// I3C1 APB clock enable (after mux setting)
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_I3C1_CORE_CLK_CTRL, EN, 1)			// Block enable
}

/**
 * @fn void p_hw_rst(void)
 * @brief Reset I3CS HW
 *
 */
static void p_hw_rst(void)
{
	// interrupt disable - reset value is disable -> global_cfg_PERIF_I3C1_CTRL0
	// reset apb
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_APB_PERIF_RST, I3C1_SYNC_RST, 1)
	p_utils_wait_nop(10);
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_APB_PERIF_RST, I3C1_SYNC_RST, 0)
	p_utils_wait_nop(10);	// Block enable
}


/**
 * @fn void p_sw_rst(void)
 * @brief Reset I3CS SW
 *
 */
static void p_sw_rst(void)
{
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_RESET_CTRL, SOFT_RST, 1) 	// Core Software Reset, might be overkill in boot
																			// need to wait for reset complete
	p_utils_wait_nop(10);													// Block enable
}

/**
 * @fn void p_i3c_rst(void)
 * @brief HW & SW reset for I3CS
 *
 */
static void p_i3c_rst(void)
{
	p_hw_rst();
	p_sw_rst();
}

/**
 * @fn void p_slv_pinmux(void)
 * @brief Assign pinmux for I3CS
 *
 */
static void p_slv_pinmux(void)
{
	//i3c_pinmux
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PINMUX_CNTL_BUS, I3C_SLV_SDA, IOMUX_I3C_SLV_SDA)	// Set I3C_SLV_SDA MUX as I3C_SLV_SDA line
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PINMUX_CNTL_BUS, I3C_SLV_SCL, IOMUX_I3C_SLV_SCL) 	// Set I3C_SLV_SDA MUX as I3C_SLV_SCL line
}

/**
 * @fn void p_set_thld(void)
 * @brief Set the queues and interrupts thresholds
 *
 */
static void p_set_thld(void)
{
	// update QUEUE_THLD_CTRL
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_QUEUE_THLD_CTRL, RESP_BUF_THLD, I3C_CONFIG_RESP_BUF_THLD_DEFAULT)
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_QUEUE_THLD_CTRL, CMD_EMPTY_BUF_THLD, I3C_CONFIG_CMD_EMPTY_BUF_THLD_DEFAULT)

	// update DATA_BUFFER_THLD_CTRL
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_DATA_BUFFER_THLD_CTRL, RX_START_THLD, I3C_CONFIG_RX_START_THLD_DEFAULT)
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_DATA_BUFFER_THLD_CTRL, TX_START_THLD, I3C_CONFIG_TX_START_THLD_DEFAULT)
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_DATA_BUFFER_THLD_CTRL, RX_BUF_THLD, I3C_CONFIG_RX_BUF_THLD_DEFAULT)
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_DATA_BUFFER_THLD_CTRL, TX_EMPTY_BUF_THLD, I3C_CONFIG_TX_EMPTY_BUF_THLD_DEFAULT)
}

/**
 * @fn void p_set_slv_interrpts(void)
 * @brief Activate the slave interrupts for i3c1
 *
 */
static void p_set_slv_interrpts(void)
{
	//clear all interrupts before enabling them -> might be overkill in boot
	hw_reg_write(I3C1_BASE_ADDRESS + I3C1_INTR_STATUS_OFFSET, I3C_CLEAR_INTERRUPTS);
	// set slave interrupts
	hw_reg_write(I3C1_BASE_ADDRESS + I3C1_INTR_STATUS_EN_OFFSET, I3C_SET_SLV_INTERRUPTS);
	hw_reg_write(I3C1_BASE_ADDRESS + I3C1_INTR_SIGNAL_EN_OFFSET, I3C_SET_SLV_INTERRUPTS);
}

/**
 * @fn void p_set_slv_pid(void)
 * @brief Set Synaptics Provisional ID and Bus Characteristic Register
 *
 */
static void p_set_slv_pid(void)
{
	uint32_t global_product_id, part_id, rev_id;

	// set  Provisional ID
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_SLV_MIPI_ID_VALUE, SLV_MIPI_MFG_ID, I3C_SYNAPTICS_MIPI_MANUFACTUR_ID)
	// get product id from global register
	global_product_id = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_PRODUCTID_OFFSET);
	// extract part id and revision id from the product id
	part_id = GET_PART_NUMBER(global_product_id);
	rev_id = GET_REVISION_ID(global_product_id);
	// update PID values in I3C1
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_SLV_PID_VALUE, SLV_PART_ID, part_id)
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_SLV_PID_VALUE, SLV_INST_ID, rev_id)
	// set 	Bus Characteristic Register
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_DEV_CHAR_TABLE1_LOC3, BCR, I3C_SLAVE_BCR)
}

/**
 * @fn void p_set_slv_addrs(uint32_t)
 * @brief Assign slave static address
 *
 * @param addr - address
 */
static void p_set_slv_addrs(uint32_t addr)
{
	// Static Address
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_DEVICE_ADDR, STATIC_ADDR, addr) 		// set the slave address
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_DEVICE_ADDR, STATIC_ADDR_VALID, 1)
	// Disable dynamic address
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_DEVICE_ADDR, DYNAMIC_ADDR_VALID, 0)
}

/**
 * @fn void p_set_slv_timing()
 * @brief
 *
 */
static void p_set_slv_timing(void)
{
	uint32_t i3c_clk = 0, bus_idle_time_cnt;
	float ns_per_tick;

	i3c_clk = 13333333;		// 13.33Mhz

	ns_per_tick = NS_IN_SEC / i3c_clk;
	// 1ms in ticks
	bus_idle_time_cnt = (uint32_t) (I3C_SLAVE_BUS_IDLE_TIME_NS / ns_per_tick);
	// slave timing init
	HW_REG_FIELD_WRITE(I3C1_BASE_ADDRESS, I3C1_BUS_IDLE_TIMING, BUS_IDLE_TIME, bus_idle_time_cnt)
}

/**
 * @fn void p_set_io_ctrl(void)
 * @brief Configure the I3CS IO Control
 *
 */
static void	p_set_io_ctrl(void)
{
	/// DS0=0, DS1=0, HE=0, IE=1, PE=1, PS=1, SL=0, ST0=1, ST1=0 -> 0xB8
	/// DS=Drive Strength - Defines Output Pad strength
	/// HE=Hold Enable - Enable Bus Hold when this bit is 1 for corresponding pad
	/// This field acts as Keeper - means that the input will stay in the last stable value it received, even if there is no external pull up or drive on the line.
	/// if keeper is enabled , X state should be not possible.
	/// IE=Input Enable
	/// PE=Pull Enable - Enable the Pull Down or Up based on PS
	/// PS=Pull State - Valid only when when PE=1
	/// SL=Slew Rate control enable
	/// ST=Schmitt Trigger Enable

	hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_I3C_SLV_SDACNTL_OFFSET, 0xB8);
	hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_I3C_SLV_SCLCNTL_OFFSET, 0xB8);
}

// EOF
