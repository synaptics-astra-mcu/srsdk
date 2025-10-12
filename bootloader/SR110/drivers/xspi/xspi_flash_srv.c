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
 * @file xspic.c
 *
 * @brief This file contains functions that handle xSPI controller operations
 *
 * @details The SR100 chip contains xSPI controller and xSPI PHY which are used to communicate with the external flash device.
 */

//****************************** Include files *********************************
#include "xspi_flash_srv.h"
// internal common definitions
#include "internal_common.h"
// Devices
#include "xspi_flash.h"
// Utilities
#include "utils.h"
// Hardware Macros
#include "hw_reg_macro.h"
#include "cmsis_compiler.h"
// Clock Driver
#include "clk.h"
// Hardware Registers
#include "xspi_init_params.h"
#include "xspi_ctrl_registers.h"
#include "xspi_phy_registers.h"
// operation codes
#include "opcodes.h"
//
#include "nvm.h"
#include "fw_update.h"
#include "fw_update_cfg.h"
#include "dma.h"

//**************************** Macro definitions *******************************
//
#define MAGIC_NUM 							(0x5500B05B)
#define ROUND_UP_A_DIV_B(a, b)				(((a - 1) / b) + 1)
//
#define RMP_ADDR_EN   						(1) 				//1-enable, 0-disable
//
#define XSPIC_CMD_STATUS_FAILED				(1 << 14)
#define XSPIC_CMD_STATUS_COMPLETED			(1 << 15)
//
#define FLASH_STATUS_REG_WIP_BIT			(0)
#define FLASH_STATUS_REG_WEL_BIT			(1)
//
#define MACRONIX_ID							(0xC2)
#define WINBOND_ID							(0xEF)
#define GIGADEVICE_ID						(0xC8)
//
#define XSPIC_INIT_PLL_OFF_CLK_FREQ 		(3000000)
#define XSPIC_INIT_PLL_ON_CLK_FREQ  		(25000000)
// The System Counter runs on the CPU_CNT_CLK, FPGA: 3MHz, Chip: 24MHz
#define TIMER_TICK_TO_MS(tick,clock_freq)   ((tick * 1000) / clock_freq)
#define TIMER_MS_TO_TICK(ms,clock_freq)     ((ms) * ((clock_freq) / 1000))
//
#define XSPI_FLASH_SECTOR_SIZE 				(0x1000)
//
#define ADJUSTMENT_ATTIRB_A_FLASH_OFFSET 	(0x0)
#define ADJUSTMENT_ATTIRB_B_FLASH_OFFSET	(0x1000)
//
#define XSPIC_PAGE_SIZE_IN_BYTES 			(0x100)
//
#define XSPIC_INTR_MASK ( \
		XSPI_CTRL_intr_enable__intr_en_MASK      | \
		XSPI_CTRL_intr_enable__stig_done_en_MASK | \
		XSPI_CTRL_intr_enable__sdma_err_en_MASK  | \
		XSPI_CTRL_intr_enable__sdma_trigg_en_MASK)
//
#define XSPI_CMD_CFG_READ(cmd, cmd_w, addr, addr_b, addr_w, data_b, data_w, dummy)    \
	cmd_reg[0] =  0;                                \
	cmd_reg[1] =  0x1 | (addr & 0xFF) << 24;	   \
	cmd_reg[2] =  (addr >> 8);					   \
	cmd_reg[3] =  (cmd&0xFF) << 16 |  (addr_b&0x7) <<28;  \
	cmd_reg[4] =  (addr_w & 0x3) | (cmd_w <<8);     \
	glue_reg[0] =  0;                                \
	glue_reg[1] =  0x7F | (data_b>2? 0: 1)<<24;     \
	glue_reg[2] =  (data_b&0xFFFF) << 16;           \
	glue_reg[3] =  (data_b>>16) | (dummy <<20);     \
	glue_reg[4] =  data_w << 8;
//
#define XSPI_CMD_CFG_WRITE(cmd, cmd_w, addr, addr_b, addr_w, data_b, data_w, data0, data1, dummy)    \
	cmd_reg[0] =  0;                                \
	cmd_reg[1] =  (addr & 0xFF) << 24 | data0<<8 | data1<<16;              \
	cmd_reg[2] =  (addr >> 8);                      \
	cmd_reg[3] =  (cmd&0xFF) << 16 | (data_b>2 ? 0 : data_b)<<24 |(addr_b&0x7) <<28;  \
	cmd_reg[4] =  (addr_w & 0x3) | (cmd_w <<8) | ((data_b>2? 1:0)<<28);    \
	if(data_b>2){                                   \
		glue_reg[4] =  (data_w << 8) | (1<<4);      \
		glue_reg[3] =  (data_b>>16) | (dummy <<20); \
		glue_reg[2] =  (data_b&0xFFFF) << 16;       \
		glue_reg[1] =  0x7F ;                       \
		glue_reg[0] =  0;                            \
	}

//*************************** Variable Definitions *****************************
static uint32_t xspi_core_clk_freq;
static uint32_t flash_id = ARM_DRIVER_ERROR;
static st_adjustment_attr g_st_adj_attr;						// structure variable, for flash Adjustment Attributes structure read from flash offset0.
uint8_t flash_srv_buff[FLASH_SRV_RD_MAX_BUFF_SIZE_IN_BYTES]; 	// buffer for flash services operation

//**************************** Function definitions ****************************

/**
 * @fn void xspic_wait_nop(uint32_t)
 * @brief
 *
 * @param num_nop
 */
void xspic_wait_nop(uint32_t num_nop)
{
	uint32_t i;

	for (i = 0; i <num_nop; i++)
		__NOP();
}

/**
 * @fn void xspic_set_interrupts(uint32_t)
 * @brief
 *
 * @param enable
 */
static void xspic_set_interrupts(uint32_t enable)
{
	uint32_t intr;

	intr = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_intr_enable_OFFSET);

	if (enable)
		intr |=  XSPIC_INTR_MASK;
	else
		intr &= ~XSPIC_INTR_MASK;

	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_intr_enable_OFFSET, intr);
}

/**
 * @fn uint32_t xspic_check_interrupts(uint32_t)
 * @brief
 *
 * @param mask
 * @return
 */
static uint32_t xspic_check_interrupts(uint32_t mask)
{
	uint32_t intr;

	intr = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_intr_status_OFFSET);

	if (intr)
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_intr_status_OFFSET, intr);

	return intr & mask;
}

/**
 * @fn void xspic_init_bootstrap(void)
 * @brief
 *
 */
static void xspic_init_bootstrap( void )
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


	// check if need to be changed into 1.5M?
	if( xspi_core_clk_freq == 3000000 )		//PLLBYPS
	{
		hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL_OFFSET, 0x0000ff01);
	}
	else
	{
		hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL_OFFSET, 0x00007801);
	}
}

/**
 * @fn void xspic_trigger_command(uint32_t*)
 * @brief
 *
 * @param cmd
 */
static void xspic_trigger_command(uint32_t *cmd)
{
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg4_OFFSET, cmd[4]);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg3_OFFSET, cmd[3]);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg2_OFFSET, cmd[2]);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg1_OFFSET, cmd[1]);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg0_OFFSET, cmd[0]);
}

/**
 * @fn int32_t xspic_enable_clk(void)
 * @brief
 *
 * @return
 */
static int32_t xspic_enable_clk(void)
{
	int32_t ret = ARM_DRIVER_OK;

	if ((ret=clk_enable(XSPI_CFG_CLK)) != ARM_DRIVER_OK)
		return ret;

	if ((ret=clk_enable(XSPI_CORE_CLK)) != ARM_DRIVER_OK)
		return ret;

	if ((ret=clk_enable(XSPI_AXI_CLK)) != ARM_DRIVER_OK)
		return ret;

	return ret;
}

/**
 * @fn int32_t xspic_disable_clk(void)
 * @brief
 *
 * @return
 */
static int32_t xspic_disable_clk(void)
{
	int32_t ret = ARM_DRIVER_OK;

	if ((ret=clk_disable(XSPI_CFG_CLK)) != ARM_DRIVER_OK)
		return ret;

	if ((ret=clk_disable(XSPI_CORE_CLK)) != ARM_DRIVER_OK)
		return ret;

	if ((ret=clk_disable(XSPI_AXI_CLK)) != ARM_DRIVER_OK)
		return ret;

	return ret;
}

/**
 * @brief reset xSPI controller
 *
 * @return
 */
static void xspic_reset( void )
{
	xspic_disable_clk();
	hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_OFFSET, GLOBAL_PERIF_RST_STS__XSPI_SYNC_RST_MASK);		//xSPI reset

	xspic_wait_nop(20);

	xspic_enable_clk();
	hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_OFFSET, 0);												//xSPI dereset
}


/**
 * @brief xspi controller wait_init_comp
 *
 * @return
 */
static int32_t xspic_wait_init_comp(void)
{
	volatile uint32_t init_comp = 0;

	do
	{
		init_comp = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_STATUS_OFFSET);
	} while (init_comp != GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_MASK);

	if (init_comp != GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_MASK)
	{
		return ARM_DRIVER_ERROR_TIMEOUT;
	}
	else
	{
		return ARM_DRIVER_OK;
	}
}

/**
 * @brief xspic_controller_phy_enter_dll_reset
 *
 * @return
 */
static void xspic_phy_enter_dll_reset(void)
{
	uint32_t rdata;

    rdata = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_dll_phy_ctrl_OFFSET);
    hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_dll_phy_ctrl_OFFSET, rdata & XSPI_CTRL_dll_phy_ctrl__dll_rst_n_CLEAR ); //dll_rst_n,rest dll
}

/**
 * @brief xspic_controller_phy_exit_dll_reset
 *
 * @return
 */
static int32_t xspic_phy_exit_dll_reset(void)
{
	uint32_t rdata;

    rdata = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_dll_phy_ctrl_OFFSET);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_dll_phy_ctrl_OFFSET, rdata | XSPI_CTRL_dll_phy_ctrl__dll_rst_n_MASK);

    rdata = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_obs_reg_0_OFFSET);
    while( !(rdata & XSPI_PHY_phy_dll_obs_reg_0__dll_lock_MASK))
    {																														// 0 - DLL has not locked. 1 - DLL is locked. [/list]
    	rdata = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_obs_reg_0_OFFSET);
    	xspic_wait_nop(1);
    }
    if(!(rdata & XSPI_PHY_phy_dll_obs_reg_0__dll_lock_MASK))
    {
    	return ARM_DRIVER_ERROR_TIMEOUT;
    }
    else
    	return ARM_DRIVER_OK;
    return ARM_DRIVER_OK;
}

/**
 * @fn int32_t xspic_phy_init_overwrite(st_phy_parameters*)
 * @brief
 *
 * @param p_PhyParameters
 * @return
 */
static int32_t xspic_phy_init_overwrite(st_phy_parameters* p_PhyParameters)
{
	xspic_phy_enter_dll_reset();

	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dq_timing_reg_OFFSET, 			p_PhyParameters->dq_timing_reg_val);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dqs_timing_reg_OFFSET, 			p_PhyParameters->dqs_timing_reg_val);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_gate_lpbk_ctrl_reg_OFFSET, 		p_PhyParameters->gate_lpbk_ctrl_reg_val);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_master_ctrl_reg_OFFSET,  	p_PhyParameters->dll_master_ctrl_reg_val);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_slave_ctrl_reg_OFFSET,   	p_PhyParameters->dll_slave_ctrl_reg_val);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_ctrl_reg_OFFSET, 				p_PhyParameters->phy_ctrl_reg_val);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_dll_phy_ctrl_OFFSET, 				p_PhyParameters->dll_phy_ctrl_reg_val);

	return xspic_phy_exit_dll_reset();
}

/**
 * @brief xspi controller PHY init
 *
 * @return
 */
static int32_t xspic_phy_init(void)
{
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_XSPI_CTRL1, DQS_REMOD_EN, 1);

	xspic_phy_enter_dll_reset();

	// Check if need to be changed into 1.5M?
	if( xspi_core_clk_freq == 3000000 )		//PLLBYPS
	{
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dq_timing_reg_OFFSET, 		0x00000101);
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dqs_timing_reg_OFFSET, 		0x700404);
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_gate_lpbk_ctrl_reg_OFFSET, 	0x200030);
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_master_ctrl_reg_OFFSET, 	0x00800000);
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_slave_ctrl_reg_OFFSET, 	0x0000ff01);
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_ctrl_reg_OFFSET, 			0x4000);
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_dll_phy_ctrl_OFFSET, 			0x707);
	}
	else
	{
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dq_timing_reg_OFFSET,	 	0x00000101);
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dqs_timing_reg_OFFSET, 		0x700404);
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_gate_lpbk_ctrl_reg_OFFSET, 	0x200030);
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_master_ctrl_reg_OFFSET, 	0x00800000);
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_slave_ctrl_reg_OFFSET, 	0x00007801);
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_ctrl_reg_OFFSET, 			0x4000);
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_dll_phy_ctrl_OFFSET, 			0x707);	//bit20 dqs_last_data_drop_en
	}
	return xspic_phy_exit_dll_reset();
}

/**
 * @fn void xspic_direct_remap_addr(uint32_t, uint32_t)
 * @brief
 *
 * @param remap_enable
 * @param remap_addr
 */
static void xspic_direct_remap_addr(uint32_t remap_enable, uint32_t remap_addr)
{
	uint32_t reg_val;

	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_global_seq_cfg_OFFSET, 0x8f);			//3:0 4'b1000 - 256B: seq_page_size_rd; 7:4 4'b1000 - 256B,seq_page_size_pgm
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_global_seq_cfg_1_OFFSET, 0);

	reg_val = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_direct_access_cfg_OFFSET);
	reg_val &= (RMP_ADDR_EN <<XSPI_CTRL_direct_access_cfg__rmp_addr_en_POS);
	reg_val |= (remap_enable << XSPI_CTRL_direct_access_cfg__rmp_addr_en_POS);

	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_direct_access_cfg_OFFSET, reg_val); 	//remap
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_direct_access_rmp_OFFSET, remap_addr); 	//remap
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_direct_access_rmp_1_OFFSET, 0); 		//remap
}

/**
 * @fn void xspic_direct_prog_PP_cfg(void)
 * @brief
 *
 */
static void xspic_direct_prog_PP_cfg(void)
{
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_prog_seq_cfg_0_OFFSET,
				0x0<<XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_dummy_cnt_POS |
				IO1<<XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_ios_POS |
				IO1<<XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_ios_POS |
				3 << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_cnt_POS |
				IO1 << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_ios_POS  |
				XSPI_OP_PP<<XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_val_POS); 			//0x3002);

	hw_reg_write(XSPI_CTRL_BASE_ADDRESS +  XSPI_CTRL_prog_seq_cfg_1_OFFSET, 0x0);			//Command extension enable&value

}

/**
 * @fn void xspic_direct_wel_cfg(void)
 * @brief
 *
 */
void xspic_direct_wel_cfg(void)
{
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_we_seq_cfg_0_OFFSET,
		1 << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_en_POS |
		XSPI_OP_WREN);																		//0x1000006
}

/**
 * @fn void xspic_direct_wel_disable(void)
 * @brief
 *
 */
void xspic_direct_wel_disable(void)
{
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_we_seq_cfg_0_OFFSET, 0);
}

/**
 * @fn void xspic_direct_stat_cfg()
 * @brief
 *
 */
void xspic_direct_stat_cfg()
{
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_stat_seq_cfg_0_OFFSET, 0x0);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_stat_seq_cfg_1_OFFSET, 0x0);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_stat_seq_cfg_2_OFFSET, XSPI_OP_RDSR << XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_prog_fail_cmd_val_POS |  XSPI_OP_RDSR);//0x5000005); //
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_stat_seq_cfg_3_OFFSET, 0x0);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_stat_seq_cfg_5_OFFSET, XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_en_MASK);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_stat_seq_cfg_7_OFFSET, 0x0);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_stat_seq_cfg_8_OFFSET, 0x0);
}

/**
 * @brief configure DIRECT PROGRAM sequence
 *		  The PROGRAM sequence starts by performing the WE (Write Enable) operation, if enabled via the we_seq_cfg_0
 *		  register at offset 0x440. It then sends the command, address and data phase. Each phase can be configured with
 *		  configuration registers prog_seq_cfg_0 (0x0420) and prog_seq_cfg_1 (0x0424). When all data bytes are sent, the
 *		  controller will issue the STAT sub sequence to check if data was successfully stored in the device and to check when the
 *		  device is ready for another command. The STAT sub-sequence can be configured via the stat_seq_cfg_* (from 0x450)
 *		  registers.
 *		  When writing to the flash through the direct interface, directly copy data (or memcpy). Internally, the controller
 *		  needs to send write-enable commands, write the data, and poll for the busy state using read-status.
 *		  The write-enable and read-status are configured through the we_seq_cfg* and stat_seq_cfg* registers
 *		  Note: currently on PP command is supported. (next: support 4PP)
 * @return
 */
void xspic_direct_prog_cfg(void)
{
	// write in direct mode, PP command only (1bit)
	xspic_direct_prog_PP_cfg();

	// Write Enable Latch (WEL) sequence in direct mode
	// - will be configured by API function ProgramData
	// Here, make sure to disable it - set register to 0

	// status check cfg in direct mode
	xspic_direct_stat_cfg();
}

/**
 * @fn void xspic_direct_read_cfg(e_xspic_io_lines, uint32_t)
 * @brief
 *
 * @param bits
 * @param dummy_cnt
 */
static void xspic_direct_read_cfg(e_xspic_io_lines bits, uint32_t dummy_cnt)
{
    switch(bits)
    {
		case IO4:	//dummy_cnt=6
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS +  XSPI_CTRL_read_seq_cfg_0_OFFSET, dummy_cnt<<XSPI_CTRL_read_seq_cfg_0__read_seq_p1_dummy_cnt_POS |
		                                          IO4<<XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_ios_POS |
		                                          IO4<<XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_ios_POS |
		                                          3 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_cnt_POS |
		                                          IO1 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_ios_POS  |
		                                          XSPI_OP_RD_1_4_4);//0x62230EB   4bit data/addr and 3B address
			break;

		case IO2:	//dummy_cnt=4
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS +  XSPI_CTRL_read_seq_cfg_0_OFFSET, dummy_cnt<<XSPI_CTRL_read_seq_cfg_0__read_seq_p1_dummy_cnt_POS |
		                                          IO2<<XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_ios_POS |
		                                          IO2<<XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_ios_POS |
		                                          3 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_cnt_POS |
		                                          IO1 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_ios_POS  |
		                                          XSPI_OP_RD_1_2_2); //0x0003003
			break;

 		case IO1:	//dummy_cnt=0
		default:
    	{
    		hw_reg_write(XSPI_CTRL_BASE_ADDRESS +  XSPI_CTRL_read_seq_cfg_0_OFFSET, dummy_cnt<<XSPI_CTRL_read_seq_cfg_0__read_seq_p1_dummy_cnt_POS |
			                                          IO1<<XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_ios_POS |
			                                          IO1<<XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_ios_POS |
			                                          3 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_cnt_POS |
			                                          IO1 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_ios_POS  |
			                                          XSPI_OP_RD); //0x0003003
    	}

		break;
    }

    hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_read_seq_cfg_1_OFFSET, 0x0);
    hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_read_seq_cfg_2_OFFSET, 0x0);
}

/**
 * @fn int32_t xspic_stig_wait_for_instr_end(void)
 * @brief
 *
 * @return
 */
static int32_t xspic_stig_wait_for_instr_end( void )
{
	uint32_t stig_status = 0;

	do
	{
		stig_status = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_status_OFFSET);
	} while (!stig_status);

	if (!stig_status)
		return ARM_DRIVER_ERROR;
	else
		return ARM_DRIVER_OK;
}

/**
 * @fn int32_t xspic_stig_cmd(uint32_t)
 * @brief
 *
 * @param cmd
 * @return
 */
static int32_t xspic_stig_cmd(uint32_t cmd)
{
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg1_OFFSET, 0x0 );
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg2_OFFSET, 0x0 );
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg3_OFFSET, cmd<<16);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg4_OFFSET,0x0 );
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg0_OFFSET,0x0 );

	return xspic_stig_wait_for_instr_end();
}

/**
 * @fn uint32_t xspic_stig_cmd_write_status(uint32_t, uint32_t, uint8_t, uint8_t)
 * @brief
 *
 * @param status_reg_length
 * @param StatusReg_WriteCommand
 * @param data0
 * @param data1
 * @return
 */
static uint32_t xspic_stig_cmd_write_status(uint32_t status_reg_length, uint32_t StatusReg_WriteCommand, uint8_t data0, uint8_t data1)
{
	uint32_t cmd_reg[5], glue_reg[5];

	XSPI_CMD_CFG_WRITE(StatusReg_WriteCommand, IO1, 0, 0, IO1, status_reg_length, IO1, data0, data1, 0);
	xspic_trigger_command(cmd_reg);

	return xspic_stig_wait_for_instr_end();
}

/**
 * @fn uint32_t xspic_stig_cmd_read_status(uint32_t, uint32_t, uint32_t*)
 * @brief
 *
 * @param status_reg_length
 * @param StatusReg_ReadCommand
 * @param status_reg_value
 * @return
 */
static uint32_t xspic_stig_cmd_read_status(uint32_t status_reg_length, uint32_t StatusReg_ReadCommand, uint32_t* status_reg_value)
{
	uint32_t rdata;
	uint32_t cmd_reg[5], glue_reg[5];

	XSPI_CMD_CFG_READ(StatusReg_ReadCommand, IO1, 0, 0, IO1, status_reg_length, IO1, 0);

	xspic_trigger_command(cmd_reg);
	xspic_trigger_command(glue_reg);

	if( xspic_stig_wait_for_instr_end() != ARM_DRIVER_OK)
	{
 		return ARM_DRIVER_ERROR;
	}

	rdata = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_status_OFFSET);
	*status_reg_value = (rdata >>16) & 0x00FF;

	return ARM_DRIVER_OK;
}

/**
 * @fn int32_t xspic_wait_for_idle(void)
 * @brief
 *
 * @return
 */
int32_t xspic_wait_for_idle( void )
{
	uint32_t status;

	do
	{
		status = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_status_OFFSET); 	// get ctrl_status register
		status &=	XSPI_CTRL_ctrl_status__ctrl_busy_MASK; 								// unmask ctrl_busy pin only

	} while (status != 0);

	if (status != 0)
		return ARM_DRIVER_ERROR;
	else
		return ARM_DRIVER_OK;
}

/**
 * @fn int32_t xspic_set_ctrl_work_mode(e_xspic_work_mode)
 * @brief
 *
 * @param ctrl_work_mode
 * @return
 */
int32_t xspic_set_ctrl_work_mode(e_xspic_work_mode ctrl_work_mode)
{
	if (xspic_wait_for_idle() != ARM_DRIVER_OK)
	{
		return ARM_DRIVER_ERROR;
	}

	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_config_OFFSET, (ctrl_work_mode << XSPI_CTRL_ctrl_config__work_mode_POS));
	//p_utils_wait_nop(1000000);
	return ARM_DRIVER_OK;
}

/**
 * @fn int32_t xspic_stig_cmd_read(uint32_t, uint32_t, uint32_t*)
 * @brief
 *
 * @param xfer_addr
 * @param size
 * @param buff_rd
 * @return
 */
static int32_t xspic_stig_cmd_read(uint32_t xfer_addr, uint32_t size, uint32_t * buff_rd)
{
	uint32_t cmd_reg[5], glue_reg[5];
	uint32_t status_val = 0, mode = 0;
	int32_t ret_code = ARM_DRIVER_OK;

	if( xspic_wait_for_idle() != ARM_DRIVER_OK)									// ensure xspi is in idle
		return ARM_DRIVER_ERROR;
	mode = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_config_OFFSET);	// get current mode
	if (mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 							// in case not in STIG mode, switch to STIG mode
		xspic_set_ctrl_work_mode(STIG);
	xspic_set_interrupts(1);
	XSPI_CMD_CFG_READ(0x3, IO1, xfer_addr, 3, IO1, size, IO1, 0);
	xspic_trigger_command(cmd_reg);
	xspic_trigger_command(glue_reg);
	do 																			// wait for transfer command on the bus is finished
	{
		status_val = xspic_check_interrupts(XSPI_CTRL_intr_enable__sdma_err_en_MASK | XSPI_CTRL_intr_enable__sdma_trigg_en_MASK);
	} while (!status_val);
	if (status_val == XSPI_CTRL_intr_enable__sdma_err_en_MASK)					// in case transfer is failed switch back to original mode
	{
		xspic_set_interrupts(0);
		if (mode != XSPI_CTRL_ctrl_config__work_mode_MASK)
			xspic_set_ctrl_work_mode(mode);
 		return ARM_DRIVER_ERROR;
	}
	memcpy(buff_rd, (void*)(XSPI_XIP_BASE_ADDRESS), size); 						// read the data received from the flash
	ret_code = xspic_stig_wait_for_instr_end();									// pending for xSPI controller to complete the operation
	xspic_set_interrupts(0);
	if (mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 							// switch back to original mode
		xspic_set_ctrl_work_mode(mode);

	return ret_code;
}

/**
 * @fn int32_t xspic_stig_cmd_erase(uint32_t, uint32_t)
 * @brief
 *
 * @param ers_type
 * @param offset
 * @return
 */
int32_t xspic_stig_cmd_erase(uint32_t ers_type, uint32_t offset)
{
	uint8_t stig_cmd = XSPI_OP_ERASE_SECTOR;
	uint32_t sr1_value, xspic_work_mode;
	uint32_t cmd_reg[5], glue_reg[5];

	switch (ers_type)
	{
		case 0: 	stig_cmd = XSPI_OP_ERASE_SECTOR; 	break;
		case 1: 	stig_cmd = XSPI_OP_ERASE_32_BLK; 	break;
		case 2: 	stig_cmd = XSPI_OP_ERASE_64_BLK; 	break;
		case 3: 	stig_cmd = XSPI_OP_CHIP_ERASE; 		break;
		default: 	stig_cmd = XSPI_OP_ERASE_SECTOR; 	break;
	}

	if( xspic_wait_for_idle() != ARM_DRIVER_OK) 													// ensure xspi is in idle
		return ARM_DRIVER_ERROR;

	xspic_work_mode = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_config_OFFSET);			// get current mode
	if (xspic_work_mode != XSPI_CTRL_ctrl_config__work_mode_MASK)									// in case not in STIG mode, switch to STIG mode
		xspic_set_ctrl_work_mode(STIG);

	if (xspic_stig_cmd_read_status(1, g_st_adj_attr.RD_SR1_CMD, &sr1_value) != ARM_DRIVER_OK) 		// read status register
		return ARM_DRIVER_ERROR;
	while (!(sr1_value & (1 << FLASH_STATUS_REG_WEL_BIT))) 											// pending for WEL
	{
		if (xspic_stig_cmd(XSPI_OP_WREN) != ARM_DRIVER_OK) 											// issue WEL command to the bus
			return ARM_DRIVER_ERROR;
		if (xspic_stig_cmd_read_status(1, g_st_adj_attr.RD_SR1_CMD, &sr1_value) != ARM_DRIVER_OK)		// read status register
			return ARM_DRIVER_ERROR;
	}

	if (stig_cmd == XSPI_OP_CHIP_ERASE)
	{
		XSPI_CMD_CFG_WRITE(XSPI_OP_CHIP_ERASE, IO1, 0, 0, IO1, 0, IO1, 0, 0, 0); 					// issue chip erase command to the bus
	}
	else
	{
		XSPI_CMD_CFG_WRITE(	stig_cmd, 	// cmd														/// issue sector erase command to the bus
							IO1, 		// cmd_w
							offset, 	// addr
							IO8,		// addr_b
							IO1, 		// addr_w
							0, 			// data_b
							IO1,  		// data_w
							0, 			// data0
							0, 			// data1
							0) 			// dummy
	}
	xspic_trigger_command(cmd_reg);
	xspic_stig_wait_for_instr_end();

	xspic_stig_cmd_read_status(1, g_st_adj_attr.RD_SR1_CMD, &sr1_value); 								// wait till erase completed: read the status reg and poll on WIP bit (write in progress)
	while ((sr1_value & (1 << FLASH_STATUS_REG_WIP_BIT)))
	{
		xspic_stig_cmd_read_status(1, g_st_adj_attr.RD_SR1_CMD, &sr1_value);
	}

	if (xspic_work_mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 									// switch back to original mode
		xspic_set_ctrl_work_mode(xspic_work_mode);

	return ARM_DRIVER_OK;
}

/**
 * @fn int32_t xspic_stig_pp(uint32_t, const void*, uint32_t)
 * @brief page program in 1-bit
 *
 * @param offset
 * @param buffer
 * @param size_in_bytes
 * @return
 */
int32_t xspic_stig_pp(uint32_t offset, const void *buffer, uint32_t size_in_bytes)
{
	uint32_t sr1_value, xspic_work_mode, cmd_reg[5], glue_reg[5], status_val = 0;
	int32_t ret_code = ARM_DRIVER_OK;

	if( size_in_bytes > XSPIC_PAGE_SIZE_IN_BYTES) 												// flash page program is max 256B
		return ARM_DRIVER_ERROR_PARAMETER;

	if( xspic_wait_for_idle() != ARM_DRIVER_OK)													// ensure xspi is in idle
		return ARM_DRIVER_ERROR;

	xspic_work_mode = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_config_OFFSET); 		// get current mode
	if (xspic_work_mode != XSPI_CTRL_ctrl_config__work_mode_MASK)								// in case not in STIG mode, switch to STIG mode
		xspic_set_ctrl_work_mode(STIG);

	if (xspic_stig_cmd_read_status(1, g_st_adj_attr.RD_SR1_CMD, &sr1_value) != ARM_DRIVER_OK) 	// read status register
		return ARM_DRIVER_ERROR;
	while (!(sr1_value & (1 << FLASH_STATUS_REG_WEL_BIT)))										// pending for WEL
	{
		if (xspic_stig_cmd(XSPI_OP_WREN) != ARM_DRIVER_OK)										// issue WEL command to the bus
			return ARM_DRIVER_ERROR;
		if (xspic_stig_cmd_read_status(1, g_st_adj_attr.RD_SR1_CMD, &sr1_value) != ARM_DRIVER_OK)	// read status register
			return ARM_DRIVER_ERROR;
	}

	XSPI_CMD_CFG_WRITE(0x2, IO1, offset, 3, IO1, size_in_bytes, IO1, 0, 0, 0) 					// issue page program command to the bus
	xspic_trigger_command(cmd_reg);
	xspic_trigger_command(glue_reg);

	do 																							// wait for transfer command on the bus is finished
	{
		status_val = xspic_check_interrupts(XSPI_CTRL_intr_enable__sdma_err_en_MASK | XSPI_CTRL_intr_enable__sdma_trigg_en_MASK);

	} while (!status_val);

	if (status_val == 0 || status_val == XSPI_CTRL_intr_enable__sdma_err_en_MASK) 				// in case transfer is failed switch back to original mode
	{
		xspic_set_interrupts(0);
		if (xspic_work_mode != XSPI_CTRL_ctrl_config__work_mode_MASK)
			xspic_set_ctrl_work_mode(xspic_work_mode);
		return ARM_DRIVER_ERROR;
	}

	memcpy((char*)XSPI_XIP_BASE_ADDRESS, buffer, size_in_bytes);
	ret_code = xspic_stig_wait_for_instr_end();
	xspic_set_interrupts(0);

	// wait till program completed: read the status reg and poll on WIP bit (write in progress)
	xspic_stig_cmd_read_status(1, g_st_adj_attr.RD_SR1_CMD, &sr1_value);
	while (sr1_value & (1<< FLASH_STATUS_REG_WIP_BIT))
	{
		xspic_stig_cmd_read_status(1, g_st_adj_attr.RD_SR1_CMD, &sr1_value);
	}

	if (xspic_work_mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 								// switch back to original mode
		xspic_set_ctrl_work_mode(xspic_work_mode);

	return ret_code;
}

/**
 * @fn int32_t xspic_config_QE_bit(bool)
 * @brief
 *
 * @param enable
 * @return
 */
static int32_t xspic_config_QE_bit(bool enable)
{
	uint32_t status_reg_length=0, sr1_value, sr2_value, sts_val;

	sr1_value=0;
	sr2_value=0;
	if (g_st_adj_attr.RD_SR1_CMD)
	{
		status_reg_length = 1;
		if (xspic_stig_cmd_read_status(1, g_st_adj_attr.RD_SR1_CMD, &sr1_value) != ARM_DRIVER_OK)
		{
			return ARM_DRIVER_ERROR;
		}
		if (g_st_adj_attr.SR_QE_BIT <= 7)
		{
			if(enable)
				sr1_value |= 1 << g_st_adj_attr.SR_QE_BIT;
			else
			{
				sr1_value &= ~(1 << g_st_adj_attr.SR_QE_BIT);
			}
		}
	}
	if (g_st_adj_attr.RD_SR2_CMD)
	{
		status_reg_length++;
		if (xspic_stig_cmd_read_status(1, g_st_adj_attr.RD_SR2_CMD, &sr2_value) != ARM_DRIVER_OK)
		{
			return ARM_DRIVER_ERROR;
		}
		if ((g_st_adj_attr.SR_QE_BIT < 16) && (g_st_adj_attr.SR_QE_BIT > 7))
		{
			if (enable)
				sr2_value |= 1 << (g_st_adj_attr.SR_QE_BIT - 8);
			else
			{
				sr2_value &= ~(1 << (g_st_adj_attr.SR_QE_BIT - 8));
			}
		}
	}

	if (g_st_adj_attr.WR_SR_CMD == 0)
	{
		return ARM_DRIVER_ERROR;
	}

	if (xspic_stig_cmd(XSPI_OP_WREN) != ARM_DRIVER_OK)
	{
		return ARM_DRIVER_ERROR;
	}

	if (status_reg_length == 2)
	{
		if (xspic_stig_cmd_write_status(status_reg_length, g_st_adj_attr.WR_SR_CMD,sr2_value,sr1_value) != ARM_DRIVER_OK)
		{
 			return ARM_DRIVER_ERROR;
		}
	}
	else if (status_reg_length == 1)
	{
		uint32_t data0;
		if (g_st_adj_attr.RD_SR2_CMD)
			data0=sr2_value;
		else
			data0=sr1_value;

		if (xspic_stig_cmd_write_status(status_reg_length, g_st_adj_attr.WR_SR_CMD,data0,0) != ARM_DRIVER_OK)
		{
			return ARM_DRIVER_ERROR;
		}
	}

	// wait till write to status register is over: read the status reg and polling on WIP bit (write in progress)
	xspic_stig_cmd_read_status(1, g_st_adj_attr.RD_SR1_CMD, &sts_val);

	while (sts_val & 0x1)
	{
		xspic_stig_cmd_read_status(1, g_st_adj_attr.RD_SR1_CMD, &sts_val);
	}

	if (sts_val & 0x1)
	{
		return ARM_DRIVER_ERROR;
	}

	return ARM_DRIVER_OK;
}

/**
 * @fn int32_t xspic_init_direct(uint32_t, uint32_t)
 * @brief
 *
 * @param current_io
 * @param dummy_cnt
 * @return
 */
static int32_t xspic_init_direct(uint32_t current_io, uint32_t dummy_cnt)
{

	if (xspic_set_ctrl_work_mode(STIG) != ARM_DRIVER_OK)			// move to STIG mode
	{
		return ARM_DRIVER_ERROR;
	}

	if (current_io == IO4)
	{
		if (g_st_adj_attr.Enable_QE_CMD)
		{
			if (xspic_stig_cmd(g_st_adj_attr.Enable_QE_CMD) != ARM_DRIVER_OK)
			{
				return ARM_DRIVER_ERROR;
			}
		}
		else
		{
			if (xspic_config_QE_bit(1) != ARM_DRIVER_OK)
			{
				return ARM_DRIVER_ERROR;
			}
		}
	}
	else
	{
		//current_io == IO1, disable QE bit
		if (g_st_adj_attr.Disable_QE_CMD)														//disable QE bit by command
		{
			if( xspic_stig_cmd(g_st_adj_attr.Disable_QE_CMD) != ARM_DRIVER_OK)
			{
				return ARM_DRIVER_ERROR;
			}
		}
		else
		{
			if (xspic_config_QE_bit(0) != ARM_DRIVER_OK)									//disable QE bit by status register
			{
				return ARM_DRIVER_ERROR;
			}
		}
	}

	xspic_direct_remap_addr(RMP_ADDR_EN, XSPI_XIP_BASE_ADDRESS); 							// re-map to 60M
	xspic_direct_read_cfg(current_io, dummy_cnt);											// prepare for direct mode

	xspic_direct_prog_cfg();																// support PP inly (bits=IO1)
 	if (xspic_set_ctrl_work_mode(DIRECT) != ARM_DRIVER_OK) 									// move into direct mode
	{
		return ARM_DRIVER_ERROR;
	}

	return xspic_wait_for_idle();
}

/**
 * @fn bool xspic_is_magic_number_present(uint32_t)
 * @brief
 *
 * @param offset
 * @return
 */
static bool xspic_is_magic_number_present(uint32_t offset)
{
	return ((*(volatile uint32_t *)(XSPI_XIP_BASE_ADDRESS + offset)) == MAGIC_NUM);
}

/**
 * @brief init IOs strength
 *
 * @return
 */
static void xspic_init_IOs(void)
{
	hw_reg_write( GLOBAL_BASE_ADDRESS + GLOBAL_XSPI_DATA0_CTRL_OFFSET , 0x1B);
    hw_reg_write( GLOBAL_BASE_ADDRESS + GLOBAL_XSPI_DATA1_CTRL_OFFSET , 0x1B);
    hw_reg_write( GLOBAL_BASE_ADDRESS + GLOBAL_XSPI_DATA2_CTRL_OFFSET , 0x1B);
    hw_reg_write( GLOBAL_BASE_ADDRESS + GLOBAL_XSPI_DATA3_CTRL_OFFSET , 0x1B);
    hw_reg_write( GLOBAL_BASE_ADDRESS + GLOBAL_XSPI_DATA4_CTRL_OFFSET , 0x1B);
    hw_reg_write( GLOBAL_BASE_ADDRESS + GLOBAL_XSPI_DATA5_CTRL_OFFSET , 0x1B);
    hw_reg_write( GLOBAL_BASE_ADDRESS + GLOBAL_XSPI_DATA6_CTRL_OFFSET , 0x1B);
    hw_reg_write( GLOBAL_BASE_ADDRESS + GLOBAL_XSPI_DATA7_CTRL_OFFSET , 0x1B);
    hw_reg_write( GLOBAL_BASE_ADDRESS + GLOBAL_XSPI_CLK_CTRL_OFFSET   , 0x1B);
    hw_reg_write( GLOBAL_BASE_ADDRESS + GLOBAL_XSPI_CLK_N_CTRL_OFFSET , 0x1B);
    hw_reg_write( GLOBAL_BASE_ADDRESS + GLOBAL_XSPI_CS0_CTRL_OFFSET   , 0x1B);
}

/**
 * @fn void xspic_set_default_flash_attributes(void)
 * @brief Default attributes for Macronix, GD and WB vendors
 *
 */
static void xspic_set_default_flash_attributes(void)
{
	// Macronix default settings
	g_st_adj_attr.Pll_Off_Max_QSPI_Frequency_in_MHz 				= 0x00000003;	// 1.
	g_st_adj_attr.Pll_On_Max_QSPI_Frequency_in_MHz 					= 0x0000004B;	// 2. 75MHz
	g_st_adj_attr.Support_4_bit 									= 0x00000001;	// 3.
	g_st_adj_attr.QuadRead_Num_Dummy_Cycles 						= 0x00000006;	// 4.
	g_st_adj_attr.RD_SR1_CMD 										= 0x00000005;	// 5.
	g_st_adj_attr.RD_SR2_CMD 										= 0x00000000;	// 6.
	g_st_adj_attr.WR_SR_CMD 										= 0x00000001;	// 7.
	g_st_adj_attr.SR_QE_BIT 										= 0x00000006;	// 8.
	g_st_adj_attr.Enable_QE_CMD 									= 0x00000000;	// 9.
	g_st_adj_attr.Disable_QE_CMD 									= 0x00000000;	// 10.
	g_st_adj_attr.Pll_Off_PHY_Parameters_valid 						= 0x00000000;	// 11. 3MHz These parameters are already in xspic_phy_init
	g_st_adj_attr.PLL_Off_Phy_parameters.dq_timing_reg_val 			= 0x00000101;	// 12.
	g_st_adj_attr.PLL_Off_Phy_parameters.dqs_timing_reg_val 		= 0x00700404;	// 13.
	g_st_adj_attr.PLL_Off_Phy_parameters.gate_lpbk_ctrl_reg_val 	= 0x00200030;	// 14.
	g_st_adj_attr.PLL_Off_Phy_parameters.dll_master_ctrl_reg_val 	= 0x00800000;	// 15.
	g_st_adj_attr.PLL_Off_Phy_parameters.dll_slave_ctrl_reg_val 	= 0x0000FF01;	// 16.
	g_st_adj_attr.PLL_Off_Phy_parameters.phy_ctrl_reg_val 			= 0x00000000;	// 17.
	g_st_adj_attr.PLL_Off_Phy_parameters.dll_phy_ctrl_reg_val 		= 0x00000707;	// 18.
	g_st_adj_attr.Pll_On_PHY_Parameters_valid 						= 0x00000001;	// 19. 75,66MHz
	g_st_adj_attr.PLL_On_Phy_parameters.dq_timing_reg_val 			= 0x00000101;	// 20.
	g_st_adj_attr.PLL_On_Phy_parameters.dqs_timing_reg_val 			= 0x00700404;	// 21.
	g_st_adj_attr.PLL_On_Phy_parameters.gate_lpbk_ctrl_reg_val 		= 0x00200030;	// 22.
	g_st_adj_attr.PLL_On_Phy_parameters.dll_master_ctrl_reg_val 	= 0x0014005f;	// 23.
	g_st_adj_attr.PLL_On_Phy_parameters.dll_slave_ctrl_reg_val 		= 0x00003366;	// 24.
	g_st_adj_attr.PLL_On_Phy_parameters.phy_ctrl_reg_val 			= 0x00004000;	// 25.
	g_st_adj_attr.PLL_On_Phy_parameters.dll_phy_ctrl_reg_val 		= 0x00000707;	// 26.
	g_st_adj_attr.Delay_after_switch_to_DIRECT_MODE 				= 0x00000000;	// 27.
	g_st_adj_attr.Reserved_1 										= 0x00000000;	// 28.
	g_st_adj_attr.K0_K1_SPK_A_offset 								= 0x00002000;	// 29.
	g_st_adj_attr.K0_K1_SPK_A_size 									= 0x00000000;	// 30.
	g_st_adj_attr.K0_K1_SPK_B_offset 								= 0x00026000;	// 31.
	g_st_adj_attr.K0_K1_SPK_B_size 									= 0x00000000;	// 32.
	g_st_adj_attr.APBL_A_Offset 									= 0x00016000;	// 33.
	g_st_adj_attr.APBL_A_size 										= 0x00000000;	// 34.
	g_st_adj_attr.APBL_B_Offset 									= 0x0003A000;	// 35.
	g_st_adj_attr.APBL_B_size 										= 0x00000000;	// 36.
	g_st_adj_attr.SDKImage_A_Offset 								= 0x0004A000;	// 37.
	g_st_adj_attr.SDKImage_B_Offset 								= 0x00338000;	// 38.
	g_st_adj_attr.Model_A_Offset 									= 0x00626000;	// 39.
	g_st_adj_attr.Model_B_Offset 									= 0x00000000;	// 40.
	g_st_adj_attr.NVData_A_Offset 									= 0x00000000;	// 41.
	g_st_adj_attr.NVData_B_Offset 									= 0x00000000;	// 42.

	if( (flash_id & 0xFF) != MACRONIX_ID)							// above parameters are for Macronix flash.
	{																// In case of GD or WB flash, overwrite parameters that are differ
		g_st_adj_attr.RD_SR2_CMD 	= 0x00000035;
		g_st_adj_attr.SR_QE_BIT 	= 0x00000009;
	}

	if((((flash_id & 0xFF) != MACRONIX_ID) 	&&						// in-case unknown flash id (not Macronix and not Winbond and not GigaDevice)
		((flash_id & 0xFF) != WINBOND_ID) 	&& 						// set 1-bit to be on the safe side
		((flash_id & 0xFF) != GIGADEVICE_ID)))
		g_st_adj_attr.Support_4_bit = 0x00000000;
}

/**
 * @fn int32_t xspic_stig_cmd_check_flash_id(void)
 * @brief
 *
 * @return
 */
static int32_t xspic_stig_cmd_check_flash_id(void)
{
	uint32_t cmd_reg[5], glue_reg[5];
	uint32_t status_val = 0, mode = 0;
	int32_t ret_code = ARM_DRIVER_OK;

	if( xspic_wait_for_idle() != ARM_DRIVER_OK)									// ensure in idle
		return ARM_DRIVER_ERROR;

	mode = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_config_OFFSET); 	// read mode
	if (mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 							// switch to STIG mode
		xspic_set_ctrl_work_mode(STIG);

	xspic_set_interrupts(1);													// send RDID opcode over the xSPI bus
	XSPI_CMD_CFG_READ(XSPI_OP_RDID,IO1,0,0,IO1,3, IO1, 0)
	xspic_trigger_command(cmd_reg);
	xspic_trigger_command(glue_reg);
	do																			// wait for transfer to finish
	{
		status_val = xspic_check_interrupts(XSPI_CTRL_intr_enable__sdma_err_en_MASK | XSPI_CTRL_intr_enable__sdma_trigg_en_MASK);
	} while (!status_val);
	if (status_val == XSPI_CTRL_intr_enable__sdma_err_en_MASK) 					// handle bus error
	{
		xspic_set_interrupts(0);
		if (mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 						// switch back to original mode
			xspic_set_ctrl_work_mode((e_xspic_work_mode)mode);
 		return ARM_DRIVER_ERROR;
	}
	flash_id =  *(volatile uint32_t *)(XSPI_XIP_BASE_ADDRESS + 0); 				// read the FLASH response on RDID command
	ret_code = xspic_stig_wait_for_instr_end();									// pending for xSPI controller to complete the operation
	xspic_set_interrupts(0);
	if (mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 							// switch back to original mode
		xspic_set_ctrl_work_mode((e_xspic_work_mode)mode);

	return ret_code;
}

/**
 * @fn int32_t xspic_init(bool)
 * @brief
 *
 * @param use_flash_attr
 * @return
 */
int32_t xspic_init(bool use_flash_attr)
{
	int32_t ret_code = ARM_DRIVER_OK;
	bool b_flash_attr_B = false;
	e_xspic_io_lines current_io = IO1;												// Number of lines used to send command/data/address
	uint32_t dummy_cnt = 0;
	bool valid_flash_image_found = true;
	uint32_t cpu_clk_freq;
	uint32_t configured_xspi_frequency;

	ret_code = xspic_enable_clk(); 													// enable xSPI clocks
	if(ret_code != ARM_DRIVER_OK)
		return ret_code;
	if ((ret_code = clk_get_rate(CPU_CLK, &cpu_clk_freq)) != ARM_DRIVER_OK) 		// get the cpu_clk rate
		return ret_code;
	if(cpu_clk_freq == (BYPASS_BOOT_RATE >> 1))										// is rate suitable for PLLBYP strap?
	{
		if ((ret_code = clk_set_rate(XSPI_CORE_CLK, XSPIC_INIT_PLL_OFF_CLK_FREQ, &xspi_core_clk_freq)) != ARM_DRIVER_OK) // adjust xSPI core clk according to PLLBYP
			return ret_code;
	}
	else																			// is rate suitable for PLL strap?
	{
		if ((ret_code = clk_set_rate(XSPI_CORE_CLK, XSPIC_INIT_PLL_ON_CLK_FREQ, &xspi_core_clk_freq)) != ARM_DRIVER_OK) // adjust xSPI core clk according to PLLBYP
			return ret_code;
	}

	xspic_init_IOs(); 																// set drive strength
	xspic_init_bootstrap();															//
	xspic_reset();																	// reset the xSPI controller
	if ((ret_code = xspic_wait_init_comp()) != ARM_DRIVER_OK) 						// wait for init to complete
		return ret_code;
	if ((ret_code = xspic_phy_init()) != ARM_DRIVER_OK) 							// init the xSPI PHY
		return ret_code;

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if (xspic_stig_cmd_check_flash_id() == ARM_DRIVER_ERROR) 						// read the flash ID via STIG mode
		return ARM_DRIVER_ERROR;													// get out of here in-case flash ID can't be read.
																					// means:
																					// 1. flash isn't connected or
																					// 2. flash is corrupted in some way or
																					// 3. bus error.
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	memset((void*)&g_st_adj_attr, 0, sizeof(g_st_adj_attr)); 						// take care to reset the Adjustment Attributes structure before fetch from flash
	if ((ret_code = xspic_stig_cmd_read(XSPI_XIP_BASE_ADDRESS + ADJUSTMENT_ATTIRB_A_FLASH_OFFSET, // read the Adjustment Attributes from offset 0x0 (Flash_Attributes_A)
										sizeof(g_st_adj_attr),
										(uint32_t *)&g_st_adj_attr)) != ARM_DRIVER_OK)
		return ret_code;
	if (use_flash_attr == false) 													// do we need to skip/ignore the Adjustment Attributes?
	{
		valid_flash_image_found = false;
		xspic_set_default_flash_attributes();										// set default Adjustment Attributes
	}
	else
	{
		if (g_st_adj_attr.Magic_Number != MAGIC_NUM)								// verify we read the Adjustment Attributes successfully (1st word should be MAGIC_NUM)
		{
			if ((ret_code = xspic_stig_cmd_read(XSPI_XIP_BASE_ADDRESS + ADJUSTMENT_ATTIRB_B_FLASH_OFFSET, 	// Read the Adjustment Attributes from offset 0x1000 (Flash_Attributes_B)
												sizeof(g_st_adj_attr),
												(uint32_t *)&g_st_adj_attr)) != ARM_DRIVER_OK)
				return ret_code;
			if (g_st_adj_attr.Magic_Number != MAGIC_NUM)							// verify we read the Adjustment Attributes successfully
			{
				valid_flash_image_found = false;									// mark that valid image can't be found (MAGIC_NUM isn't present at ADJUSTMENT_ATTIRB_A_FLASH_OFFSET and ADJUSTMENT_ATTIRB_B_FLASH_OFFSET)
				xspic_set_default_flash_attributes();								// set default Adjustment Attributes
			}
			else
			{
				b_flash_attr_B = true;												// mark that read Adjustment Attributes succeeded only from Flash_Attributes_B offset
			}
		}
	}

	configured_xspi_frequency = xspi_core_clk_freq;									// save current xspi core clk
	if(cpu_clk_freq == (BYPASS_BOOT_RATE >> 1))										// is rate suitable for PLLBYP strap?
	{
		if ((ret_code = clk_set_rate(XSPI_CORE_CLK, g_st_adj_attr.Pll_Off_Max_QSPI_Frequency_in_MHz * 1000000, &configured_xspi_frequency)) != ARM_DRIVER_OK) 	// adjust xSPI core clk according to PLLBYP
			return ret_code;
	}
	else																			// is rate suitable for PLL strap?
	{
		if ((ret_code = clk_set_rate(XSPI_CORE_CLK, g_st_adj_attr.Pll_On_Max_QSPI_Frequency_in_MHz * 1000000, &configured_xspi_frequency)) != ARM_DRIVER_OK) 	// adjust xSPI core clk according to PLL
			return ret_code;
	}

	if(configured_xspi_frequency != xspi_core_clk_freq)
	{
		if(cpu_clk_freq == BYPASS_BOOT_RATE)										// is rate suitable for PLLBYP strap?
		{
			if (g_st_adj_attr.Pll_Off_PHY_Parameters_valid)
				xspic_phy_init_overwrite(&(g_st_adj_attr.PLL_Off_Phy_parameters)); 	// overwrite PHY according to PLLBYP
		}
		else																		// is rate suitable for PLLB strap?
		{
			if (g_st_adj_attr.Pll_On_PHY_Parameters_valid)
				xspic_phy_init_overwrite(&(g_st_adj_attr.PLL_On_Phy_parameters));	// overwrite PHY according to PLLB
		}
	}

	if (g_st_adj_attr.Support_4_bit) 												// do we need to initialize according to 4bit?
	{
		current_io = IO4;
		dummy_cnt = g_st_adj_attr.QuadRead_Num_Dummy_Cycles;
	}
	else 																			// do we need to initialize according to 1bit?
	{
		current_io = IO1;
		dummy_cnt = 0;
	}

	if ((ret_code = xspic_init_direct(current_io, dummy_cnt)) != ARM_DRIVER_OK) 	// configure xSPI to DIRECT Read and disable DIRECT Write
		return ARM_DRIVER_ERROR;
	if (g_st_adj_attr.Delay_after_switch_to_DIRECT_MODE != 0)
		xspic_wait_nop(g_st_adj_attr.Delay_after_switch_to_DIRECT_MODE); 			// wait till DIRECT mode configuration is done

	if (valid_flash_image_found || (!use_flash_attr)) 								// do we want to re-read the MAGIC_NUM?
	{
		if (!xspic_is_magic_number_present(b_flash_attr_B ? ADJUSTMENT_ATTIRB_B_FLASH_OFFSET : ADJUSTMENT_ATTIRB_A_FLASH_OFFSET)) 	// read MAGIC_NUM with the new xSPI configuration (1-bit / 4-bit).
		{																															// It is not MUST but can give a confidence we are reading valid data.
			return ARM_DRIVER_ERROR;
		}
	}

	return ARM_DRIVER_OK;
}

/**
 * @fn bool xspic_engine_busy(void)
 * @brief
 *
 * @return
 */
bool xspic_engine_busy(void)
{
	uint32_t xspi_ctrl_reg = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_status_OFFSET);

	return ( (xspi_ctrl_reg & XSPI_CTRL_ctrl_status__gcmd_eng_busy_MASK) != 0 );
}

/**
 * @fn int32_t xspic_wait_for_engine_idle(void)
 * @brief
 *
 * @return
 */
int32_t xspic_wait_for_engine_idle(void)
{
	while (xspic_engine_busy())
	{

	}

	if (xspic_engine_busy())
		return ARM_DRIVER_ERROR;
	else
		return ARM_DRIVER_OK;
}

/**
 * @fn uint32_t xspic_flash_id(void)
 * @brief
 *
 * @return
 */
uint32_t xspic_flash_id(void)
{
	return flash_id;
}

/**
 * @fn uint32_t dev_xspi_set_opcode(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
 * @brief
 *
 * @param opcode
 * @param p1
 * @param p2
 * @param p3
 * @param p4
 * @return
 */
uint32_t dev_xspi_set_opcode(uint32_t opcode, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)
{
	uint32_t ret_code = ARM_DRIVER_OK;
	uint32_t offset = p1;
	uint32_t size = p2;

	switch (opcode)
	{
		case FLASH_SRV_INIT: 														// Init flash
		{
			ret_code = xspic_init(true); 											// init
			if(ret_code != ARM_DRIVER_OK)
				return ret_code;
		}
		break;

		case FLASH_SRV_ES: 															// Sector Erase
		{
			if(xspic_engine_busy())													// pending to idle
				return ARM_DRIVER_ERROR;
			ret_code = xspic_stig_cmd_erase(0, offset); 							// erase
			if(ret_code == ARM_DRIVER_OK)
				ret_code = xspic_wait_for_engine_idle();							// pending to idle
		}
		break;

		case FLASH_SRV_PP: 															// Page Program
		{
			if(xspic_engine_busy()) 												// pending to idle
				return ARM_DRIVER_ERROR;
			if(size > FLASH_SRV_PP_MAX_BUFF_SIZE_IN_BYTES) 							// max write size is 256B
				return ARM_DRIVER_ERROR;
			ret_code = xspic_stig_pp(offset, flash_srv_buff, size); 				// copy data from buffer to flash
			if (ARM_DRIVER_OK == ret_code)
			{
				if(xspic_wait_for_engine_idle() == ARM_DRIVER_ERROR)				// pending to idle
					return ARM_DRIVER_ERROR;
			}
		}
		break;

		case FLASH_SRV_READ: 														// Read
		{
			if ( (offset & 0x3) != 0 ) 												// verify address is 4-byte aligned
				return ARM_DRIVER_ERROR;
			if(xspic_engine_busy())													// pending to idle
				return ARM_DRIVER_ERROR;
			if(size > FLASH_SRV_RD_MAX_BUFF_SIZE_IN_BYTES)							// max read size is 512B
				return ARM_DRIVER_ERROR;
			memset(flash_srv_buff, 0, sizeof(flash_srv_buff)); 						// reset the flash service buffer
			memcpy(flash_srv_buff, (char*)(XSPI_XIP_BASE_ADDRESS + offset), size); 	// read from flash
		}
		break;

		case FLASH_SRV_READ_JEDCEC_ID: 												// read JEDEC ID
		{
			ret_code = xspic_flash_id();
		}
		break;

		case FLASH_SRV_CHIP_ERS: 													// Chip Erase
		{
			if(xspic_engine_busy())													// pending to idle
				return ARM_DRIVER_ERROR;
			ret_code = xspic_stig_cmd_erase(3, offset); 							// erase
			if(ret_code == ARM_DRIVER_OK)
				ret_code = xspic_wait_for_engine_idle();							// pending to idle
		}
		break;

		default:
			ret_code = ARM_DRIVER_ERROR;
		break;
	}
	return ret_code;
}

/**
 * @fn void xspic_fetch_from_flash_direct(uint32_t, uint32_t, uint32_t*, uint32_t*)
 * @brief
 *
 * @param chunk_size_in_bytes
 * @param total_size_in_bytes
 * @param src_flash_offset_in_bytes
 * @param dst_addr
 */
void xspic_fetch_from_flash_direct(uint32_t chunk_size_in_bytes,
								   uint32_t total_size_in_bytes,
								   uint32_t *src_flash_offset_in_bytes,
								   uint32_t *dst_addr)
{
	uint32_t i;
	uint32_t bytes_left = total_size_in_bytes;
	uint32_t num_chunks = (bytes_left / chunk_size_in_bytes); 	// how many chunks we have to fetch from flash?

	for (i = 0; i < num_chunks; i++)
	{
		bytes_left -= chunk_size_in_bytes;
		memcpy(dst_addr, (char*)(XSPI_XIP_BASE_ADDRESS + *src_flash_offset_in_bytes), chunk_size_in_bytes); 	// read from flash
		*src_flash_offset_in_bytes += chunk_size_in_bytes;
		dst_addr += (chunk_size_in_bytes / 4);
	}

	if (bytes_left > 0) 										// do we have leftovers to fetch?
	{
		memcpy(dst_addr, (char*)(XSPI_XIP_BASE_ADDRESS + *src_flash_offset_in_bytes), chunk_size_in_bytes); 	// read from flash
		*src_flash_offset_in_bytes += bytes_left;
	}
}

/**
 * @brief	DMA Support for transfer data from Flash to VM (for now TCM doesnt work ok)
 *
 * @param status
 * @return
 */
volatile static uint32_t g_callback_called_done = 0;
void dma_done_callback(dma_instance_en instance, uint32_t channel,
                       uint32_t event, void *user_data)
{
	g_callback_called_done++;
}

static uint32_t g_dma_channel; // allcoate once and save the channel for all uses in APBL
void xspic_fetch_from_flash_dma(uint32_t chunk_size_in_bytes,
								   uint32_t total_size_in_bytes,
								   uint32_t *src_flash_offset_in_bytes,
								   uint32_t *dst_addr)
{
    static uint8_t started      = 0;
    dma_instance_en instance    = DMA_1;
    dma_channel_attr_t attr;
    dma_channel_config_t config;

	if(started==0)
	{
		dma_init(instance);
		started++;

        attr.required_fifo_depth    = DMA_FIFO_DEPTH_16;
        attr.trig_in_sel            = 1;
        attr.privilege              = DMA_PRIVILEGE_PRIVILEGED;
        attr.security               = DMA_SECURITY_SECURE;

		dma_channel_request(instance, &g_dma_channel, &attr);
	}

    config.mode                                         = DMA_TRANSFER_MODE_1D,

    config.config_1d.x_type                             = DMA_OP_CONTINUE,
    config.config_1d.src_addr                           = (uint32_t)(XSPI_XIP_BASE_ADDRESS
                                                                     + *src_flash_offset_in_bytes),
    config.config_1d.dest_addr                          = (uint32_t)dst_addr,
    config.config_1d.transfer_size                      = total_size_in_bytes,
    config.config_1d.unit_size                          = DMA_UNIT_SIZE_1BYTE,
    config.config_1d.src_burst_size                     = DMA_BURST_SIZE_16,
    config.config_1d.dest_burst_size                    = DMA_BURST_SIZE_16,
    config.config_1d.src_x_increment                    = 1,
    config.config_1d.dest_x_increment                   = 1,
    config.config_1d.fill_value                         = 0,
    config.config_1d.template_config.enable_template    = false,
    config.config_1d.link_addr                          = 0,

    config.priority                                     = 0,
    config.src_security                                 = DMA_SECURITY_NON_SECURE,
    config.dest_security                                = DMA_SECURITY_NON_SECURE,
    config.src_privilege                                = DMA_PRIVILEGE_PRIVILEGED,
    config.dest_privilege                               = DMA_PRIVILEGE_PRIVILEGED,

    config.src_trigger.enable                           = 0,
    config.dest_trigger.enable                          = 0,
    config.auto_restart.enable_auto_restart             = false,
    config.reg_reload_type                              = DMA_REG_RELOAD_DISABLED,

    config.callback                                     = dma_done_callback,
    config.user_data                                    = NULL,

	dma_prepare_transfer(instance, g_dma_channel, &config);

    if (dma_enable_ints(DMA_0, g_dma_channel, DMA_INT_DONE_MASK) != DMA_OK) {
        return;
    }

	dma_start_transfer(instance, g_dma_channel);

	while(g_callback_called_done==0);
	g_callback_called_done=0;

}

/**
 * @fn void xspic_get_adjustment_attr(st_adjustment_attr*)
 * @brief
 *
 * @param adj_attr
 */
void xspic_get_adjustment_attr(st_adjustment_attr *adj_attr)
{
	memcpy(adj_attr, &g_st_adj_attr, sizeof(st_adjustment_attr));
}

/**
 * @fn uint32_t xspic_update_active_img_offset_nvm(uint32_t img_offset)
 * @brief Update the active image offset field in the NVM area on the flash
 * 		  1 Read NVM sector to buff
 *		  2 Erase the NVM sector
 *		  3 Update active image offset
 *		  4 Program NVM sector
 */

/**
 * @fn uint32_t xspic_stig_write(uint32_t, const void*, uint32_t)
 * @brief
 *
 * @param offset
 * @param buffer
 * @param size_in_bytes
 * @return
 */
uint32_t xspic_stig_write(uint32_t offset, const void *buffer, uint32_t size_in_bytes)
{
	uint32_t ret_code = ARM_DRIVER_OK, i;
	uint32_t bytes_left = size_in_bytes;
	uint32_t num_chunks = (bytes_left / XSPIC_PAGE_SIZE_IN_BYTES); 	// how many chunks we have to fetch from flash?

	for (i = 0; i < num_chunks; i++)
	{
		bytes_left -= XSPIC_PAGE_SIZE_IN_BYTES;
		if(xspic_engine_busy()) 									// pending to idle
			return ARM_DRIVER_ERROR;
		ret_code = xspic_stig_pp(offset, 							// copy data from buffer to flash
								 buffer,
								 XSPIC_PAGE_SIZE_IN_BYTES);
		if (ARM_DRIVER_OK == ret_code)
		{
			if(xspic_wait_for_engine_idle() == ARM_DRIVER_ERROR) 	// pending to idle
				return ARM_DRIVER_ERROR;
		}
		offset += XSPIC_PAGE_SIZE_IN_BYTES;
		buffer += XSPIC_PAGE_SIZE_IN_BYTES;
	}

	if (bytes_left > 0) 											// do we have leftovers to fetch?
	{
		if(xspic_engine_busy()) 									// pending to idle
			return ARM_DRIVER_ERROR;
		ret_code = xspic_stig_pp(offset, 							// copy data from buffer to flash
								 buffer,
								 bytes_left);
		if (ARM_DRIVER_OK == ret_code)
		{
			if(xspic_wait_for_engine_idle() == ARM_DRIVER_ERROR)	// pending to idle
				return ARM_DRIVER_ERROR;
		}
	}

	return ret_code;
}
