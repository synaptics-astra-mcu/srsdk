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

#include <stdlib.h>
#include <string.h>
#include "xspic.h"
#include "xspi_flash.h"
#include "xspi_flash_internal.h"
//#include "cmsis_armclang.h"
#include "clk.h"
#include "timer.h"
#include "xspi_init_params.h"
#include "xspi_flash_commands.h"
#include "global_registers.h"
#include "xspi_ctrl_registers.h"
#include "xspi_phy_registers.h"
#include "logger.h"
#include "FreeRTOS.h"

//**************************** Macro definitions *******************************

#define MAGIC_OPCODE_ID 			0x5500B05B

#define ROUND_UP_A_DIV_B(a, b)		(((a - 1) / b) + 1)

#define RMP_ADDR_EN   				1 				//1-enable, 0-disable

#define XSPIC_CMD_STATUS_FAILED		(1 << 14)
#define XSPIC_CMD_STATUS_COMPLETED	(1 << 15)

#define XSPIC_INTR_MASK ( \
		XSPI_CTRL_intr_enable__intr_en_MASK      | \
		XSPI_CTRL_intr_enable__stig_done_en_MASK | \
		XSPI_CTRL_intr_enable__sdma_err_en_MASK  | \
		XSPI_CTRL_intr_enable__sdma_trigg_en_MASK)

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

#define FLASH_STATUS_REG_WIP_BIT	0
#define FLASH_STATUS_REG_WEL_BIT	1

#define MACRONIX_ID		0xC2
#define WINBOND_ID		0xEF
#define GIGADEVICE_ID	0xC8

#define XSPIC_INIT_PLL_OFF_CLK_FREQ 3000000
#define XSPIC_INIT_PLL_ON_CLK_FREQ  25000000

#define XIP_en_mb_val_GD 0x20	//(M5-4)=(1,0)
#define XIP_dis_mb_val_GD 0x00	//(M5-4)!=(1,0)

#define XIP_en_mb_val_MX 0xA5
#define XIP_dis_mb_val_MX 0x00

#define XIP_en_mb_val (((flash_id & 0xFF) == MACRONIX_ID) ? XIP_en_mb_val_MX : XIP_en_mb_val_GD )
#define XIP_dis_mb_val (((flash_id & 0xFF) == MACRONIX_ID) ? XIP_dis_mb_val_MX : XIP_dis_mb_val_GD )

static uint32_t timeout_100ms_in_ticks;

static uint32_t xspi_core_clk_freq;

static uint32_t flash_id=0;

//*************************** Variable Definitions *****************************

/**
 * brief structure variable, for flash Adjustment Attributes structure read from flash offset0.
 */
static st_adjustment_attr st_adj_attr;

//**************************** Function definitions ****************************

void xspic_wait_nop(uint32_t num_nop)
{
	uint32_t i;

	for (i = 0; i <num_nop; i++)
		__NOP();
}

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

static uint32_t xspic_check_interrupts(uint32_t mask)
{
	uint32_t intr;

	intr = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_intr_status_OFFSET);

	if (intr)
		hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_intr_status_OFFSET, intr);

	return intr & mask;
}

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


	if( xspi_core_clk_freq == 3000000 )		//PLLBYPS
	{
		hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL_OFFSET, 0x0000ff01);
	}
	else
	{
		hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL_OFFSET, 0x00007801);
	}
}

static void xspic_trigger_command(uint32_t *cmd)
{
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg4_OFFSET, cmd[4]);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg3_OFFSET, cmd[3]);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg2_OFFSET, cmd[2]);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg1_OFFSET, cmd[1]);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg0_OFFSET, cmd[0]);
}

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
	uint32_t init_comp;
	uint32_t syscount_low_cur, syscount_high_cur;
	uint32_t start_time;

	timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	start_time = syscount_low_cur;

	do
	{
		init_comp = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_XSPI_STATUS_OFFSET);
		timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	} while ((init_comp != GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_MASK) && ((syscount_low_cur - start_time) < timeout_100ms_in_ticks));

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
	uint32_t syscount_low_cur, syscount_high_cur;
	uint32_t start_time;

    rdata = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_dll_phy_ctrl_OFFSET);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_dll_phy_ctrl_OFFSET, rdata | XSPI_CTRL_dll_phy_ctrl__dll_rst_n_MASK);

	timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	start_time = syscount_low_cur;

    rdata = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_obs_reg_0_OFFSET);
    while( (!(rdata & XSPI_PHY_phy_dll_obs_reg_0__dll_lock_MASK)) && ((syscount_low_cur - start_time) < timeout_100ms_in_ticks))															// Wait until dll_lock
    {																														// 0 - DLL has not locked. 1 - DLL is locked. [/list]
    	rdata = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_obs_reg_0_OFFSET);
    	xspic_wait_nop(1);
    	timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
    }
    if(!(rdata & XSPI_PHY_phy_dll_obs_reg_0__dll_lock_MASK))
    {
    	return ARM_DRIVER_ERROR_TIMEOUT;
    }
    else
    	return ARM_DRIVER_OK;
	
	return ARM_DRIVER_OK;
}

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
		if (( xspi_core_clk_freq == 25000000 ))
		{
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dq_timing_reg_OFFSET,	 	0x00000101);
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dqs_timing_reg_OFFSET, 		0x700404);
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_gate_lpbk_ctrl_reg_OFFSET, 	0x200030);
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_master_ctrl_reg_OFFSET, 	0x00800000);
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_slave_ctrl_reg_OFFSET, 	0x00007801);
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_ctrl_reg_OFFSET, 			0x4000);
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_dll_phy_ctrl_OFFSET, 			0x707);	//bit20 dqs_last_data_drop_en
		}
		else //33MHz
		{
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dq_timing_reg_OFFSET,	 	0x00000101);
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dqs_timing_reg_OFFSET, 		0x700404);
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_gate_lpbk_ctrl_reg_OFFSET, 	0x200030);
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_master_ctrl_reg_OFFSET, 	0x001400ff);
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_dll_slave_ctrl_reg_OFFSET, 	0x00003300);
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_PHY_phy_ctrl_reg_OFFSET, 			0x4000);
			hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_dll_phy_ctrl_OFFSET, 			0x707);	//bit20 dqs_last_data_drop_en
		}
	return xspic_phy_exit_dll_reset();
}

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

void xspic_direct_wel_cfg(void)
{
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_we_seq_cfg_0_OFFSET,
		1 << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_en_POS |
		XSPI_OP_WREN);																		//0x1000006
}

void xspic_direct_wel_disable(void)
{
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_we_seq_cfg_0_OFFSET, 0);
}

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
	xspic_direct_wel_disable();

	// status check cfg in direct mode
	xspic_direct_stat_cfg();
}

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

static int32_t xspic_stig_wait_for_instr_end( void )
{
	uint32_t stig_status = 0;
	uint32_t syscount_low_cur, syscount_high_cur;
	uint32_t start_time;

	timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	start_time = syscount_low_cur;

	do
	{
		stig_status = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_status_OFFSET);
		timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	} while (!(stig_status) && ((syscount_low_cur - start_time) < timeout_100ms_in_ticks));

	if (!stig_status)
	{
		return ARM_DRIVER_ERROR;
	}
	else
	{
		return ARM_DRIVER_OK;
	}
}

static int32_t xspic_stig_cmd(uint32_t cmd)
{
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg1_OFFSET, 0x0 );
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg2_OFFSET, 0x0 );
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg3_OFFSET, cmd<<16);
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg4_OFFSET,0x0 );
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_cmd_reg0_OFFSET,0x0 );

	return xspic_stig_wait_for_instr_end();
}

static uint32_t xspic_stig_cmd_write_status(uint32_t status_reg_length, uint32_t StatusReg_WriteCommand, uint8_t data0, uint8_t data1)
{
	uint32_t cmd_reg[5], glue_reg[5];

	XSPI_CMD_CFG_WRITE(StatusReg_WriteCommand, IO1, 0, 0, IO1, status_reg_length, IO1, data0, data1, 0);
	xspic_trigger_command(cmd_reg);

	return xspic_stig_wait_for_instr_end();
}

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


static int32_t xspic_wait_for_idle( void )
{
	uint32_t status;
	uint32_t syscount_low_cur, syscount_high_cur;
	uint32_t start_time;

	timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	start_time = syscount_low_cur;

	do
	{
		status = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_status_OFFSET); 	// get ctrl_status register
		status &=	XSPI_CTRL_ctrl_status__ctrl_busy_MASK; 								// unmask ctrl_busy pin only
		timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	} while( (status != 0) && ((syscount_low_cur - start_time) < timeout_100ms_in_ticks));

	if (status != 0)
	{
		return ARM_DRIVER_ERROR;
	}
	else
	{
		return ARM_DRIVER_OK;
	}
}

int32_t xspic_set_ctrl_work_mode(e_xspic_work_mode ctrl_work_mode)
{
	if (xspic_wait_for_idle() != ARM_DRIVER_OK)
	{
		return ARM_DRIVER_ERROR;
	}

	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_config_OFFSET, (ctrl_work_mode << XSPI_CTRL_ctrl_config__work_mode_POS));

	return ARM_DRIVER_OK;
}

static int32_t xspic_stig_cmd_read(uint32_t xfer_addr, uint32_t size, uint32_t * buff_rd)
{
	uint32_t cmd_reg[5], glue_reg[5];
	uint32_t syscount_low_cur, syscount_high_cur;
	uint32_t start_time;
	uint32_t status_val = 0, mode = 0;
	int32_t ret_code = ARM_DRIVER_OK;

	if( xspic_wait_for_idle() != ARM_DRIVER_OK)
		return ARM_DRIVER_ERROR;

	mode = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_config_OFFSET);

	if (mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 							/* switch to STIG mode */
		xspic_set_ctrl_work_mode(STIG);

	xspic_set_interrupts(1);
	XSPI_CMD_CFG_READ(0x3, IO1, xfer_addr, 3, IO1, size, IO1, 0); 				///XSPI_CMD_CFG_READ(cmd, cmd_w, addr, addr_b, addr_w, data_b, data_w, dummy)
	xspic_trigger_command(cmd_reg);
	xspic_trigger_command(glue_reg);

	/* wait for transfer to finish */
	timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	start_time = syscount_low_cur;

	do
	{
		status_val = xspic_check_interrupts(XSPI_CTRL_intr_enable__sdma_err_en_MASK | XSPI_CTRL_intr_enable__sdma_trigg_en_MASK);
		timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	} while( (!status_val) && ((syscount_low_cur - start_time) < timeout_100ms_in_ticks));

	if (status_val == 0 || status_val == XSPI_CTRL_intr_enable__sdma_err_en_MASK)
	{
		xspic_set_interrupts(0);
		if (mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 					/* switch to original mode */
			xspic_set_ctrl_work_mode(mode);
 		return ARM_DRIVER_ERROR;
	}

	memcpy(buff_rd, (void*)(xfer_addr), size);
	ret_code = xspic_stig_wait_for_instr_end();
	xspic_set_interrupts(0);

	if (mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 						/* switch to original mode */
		xspic_set_ctrl_work_mode(mode);

	return ret_code;
}

int32_t xspic_stig_cmd_erase(uint32_t offset)
{
	uint8_t stig_cmd = XSPI_OP_ERASE_SECTOR;
	uint32_t sr1_value, xspic_work_mode;
	uint32_t syscount_low_cur, syscount_high_cur;
	uint32_t start_time;
	uint32_t cmd_reg[5], glue_reg[5];

	if( xspic_wait_for_idle() != ARM_DRIVER_OK)
		return ARM_DRIVER_ERROR;

	// switch to STIG mode if not in STIG
	xspic_work_mode = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_config_OFFSET);

	if (xspic_work_mode != XSPI_CTRL_ctrl_config__work_mode_MASK)
		xspic_set_ctrl_work_mode(STIG);

	if (xspic_stig_cmd_read_status(1, st_adj_attr.RD_SR1_CMD, &sr1_value) != ARM_DRIVER_OK)
		return ARM_DRIVER_ERROR;

	while (!(sr1_value & (1<< FLASH_STATUS_REG_WEL_BIT)))
	{
		if (xspic_stig_cmd(XSPI_OP_WREN) != ARM_DRIVER_OK)
			return ARM_DRIVER_ERROR;

		if (xspic_stig_cmd_read_status(1, st_adj_attr.RD_SR1_CMD, &sr1_value) != ARM_DRIVER_OK)
			return ARM_DRIVER_ERROR;
	}

	//XSPI_CMD_CFG_WRITE(cmd,      cmd_w, addr,   addr_b, addr_w, data_b, data_w, data0, data1, dummy)
	XSPI_CMD_CFG_WRITE( stig_cmd,  IO1,   offset, IO8,    IO1,    0,      IO1,      0,     0,     0)
	xspic_trigger_command(cmd_reg);
	xspic_stig_wait_for_instr_end();

	// wait till erase completed: read the status reg and poll on WIP bit (write in progress)
	xspic_stig_cmd_read_status(1, st_adj_attr.RD_SR1_CMD, &sr1_value);

	timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	start_time = syscount_low_cur;

	while ((sr1_value & (1<< FLASH_STATUS_REG_WIP_BIT)) && ((syscount_low_cur - start_time) < timeout_100ms_in_ticks))
	{
		xspic_stig_cmd_read_status(1, st_adj_attr.RD_SR1_CMD, &sr1_value);
		timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	}

	if (sr1_value & (1<< FLASH_STATUS_REG_WIP_BIT))
	{
		return ARM_DRIVER_ERROR;
	}

	// switch back to original mode
	if (xspic_work_mode != XSPI_CTRL_ctrl_config__work_mode_MASK)
		xspic_set_ctrl_work_mode(xspic_work_mode);

	return ARM_DRIVER_OK;
}

static int32_t xspic_config_QE_bit(bool enable)
{
	uint32_t status_reg_length=0, sr1_value, sr2_value, sts_val;
	uint32_t syscount_low_cur, syscount_high_cur;
	uint32_t start_time;

	sr1_value=0;
	sr2_value=0;
	if (st_adj_attr.RD_SR1_CMD)
	{
		status_reg_length = 1;
		if (xspic_stig_cmd_read_status(1, st_adj_attr.RD_SR1_CMD, &sr1_value) != ARM_DRIVER_OK)
		{
			return ARM_DRIVER_ERROR;
		}
		if (st_adj_attr.SR_QE_BIT <= 7)
		{
			if(enable)
				sr1_value |= 1 << st_adj_attr.SR_QE_BIT;
			else
			{
				sr1_value &= ~(1 << st_adj_attr.SR_QE_BIT);
			}
		}
	}
	if (st_adj_attr.RD_SR2_CMD)
	{
		status_reg_length++;
		if (xspic_stig_cmd_read_status(1, st_adj_attr.RD_SR2_CMD, &sr2_value) != ARM_DRIVER_OK)
		{
			return ARM_DRIVER_ERROR;
		}
		if ((st_adj_attr.SR_QE_BIT < 16) && (st_adj_attr.SR_QE_BIT > 7))
		{
			if (enable)
				sr2_value |= 1 << (st_adj_attr.SR_QE_BIT - 8);
			else
			{
				sr2_value &= ~(1 << (st_adj_attr.SR_QE_BIT - 8));
			}
		}
	}

	if (st_adj_attr.WR_SR_CMD == 0)
	{
		return ARM_DRIVER_ERROR;
	}

	if (xspic_stig_cmd(XSPI_OP_WREN) != ARM_DRIVER_OK)
	{
		return ARM_DRIVER_ERROR;
	}

	if (status_reg_length == 2)
	{
		if (xspic_stig_cmd_write_status(status_reg_length, st_adj_attr.WR_SR_CMD,sr2_value,sr1_value) != ARM_DRIVER_OK)
		{
 			return ARM_DRIVER_ERROR;
		}
	}
	else if (status_reg_length == 1)
	{
		uint32_t data0;
		if (st_adj_attr.RD_SR2_CMD)
			data0=sr2_value;
		else
			data0=sr1_value;

		if (xspic_stig_cmd_write_status(status_reg_length, st_adj_attr.WR_SR_CMD,data0,0) != ARM_DRIVER_OK)
		{
			return ARM_DRIVER_ERROR;
		}
	}

	// wait till write to status register is over: read the status reg and polling on WIP bit (write in progress)
	xspic_stig_cmd_read_status(1, st_adj_attr.RD_SR1_CMD, &sts_val);
	timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	start_time = syscount_low_cur;

	while ((sts_val & 0x1) && ((syscount_low_cur - start_time) < timeout_100ms_in_ticks))
	{
		xspic_stig_cmd_read_status(1, st_adj_attr.RD_SR1_CMD, &sts_val);
		timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	}

	if (sts_val & 0x1)
	{
		return ARM_DRIVER_ERROR;
	}

	return ARM_DRIVER_OK;
}

static int32_t xspic_init_direct(uint32_t current_io, uint32_t dummy_cnt)
{

	if (xspic_set_ctrl_work_mode(STIG) != ARM_DRIVER_OK)			/// move to STIG mode
	{
		return ARM_DRIVER_ERROR;
	}

	if (current_io == IO4)
	{
		if (st_adj_attr.Enable_QE_CMD)
		{
			if (xspic_stig_cmd(st_adj_attr.Enable_QE_CMD) != ARM_DRIVER_OK)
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
		if (st_adj_attr.Disable_QE_CMD)														//disable QE bit by command
		{
			if( xspic_stig_cmd(st_adj_attr.Disable_QE_CMD) != ARM_DRIVER_OK)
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

	xspic_direct_remap_addr(RMP_ADDR_EN, XSPI_XIP_BASE_ADDRESS); 							/// re-map to 60M
	xspic_direct_read_cfg(current_io, dummy_cnt);											/// prepare for direct mode

	xspic_direct_prog_cfg();																/// support PP inly (bits=IO1)
 	if (xspic_set_ctrl_work_mode(DIRECT) != ARM_DRIVER_OK) 									/// move into direct mode
	{
		return ARM_DRIVER_ERROR;
	}

	return xspic_wait_for_idle();
}



static bool xspic_is_magic_number_present(void)
{
	return ((*(volatile uint32_t *)(XSPI_XIP_BASE_ADDRESS + 0)) == MAGIC_OPCODE_ID);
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

static void xspic_set_default_flash_attributes(void)
{
	st_adj_attr.Pll_Off_Max_QSPI_Frequency_in_MHz = 3;
	st_adj_attr.Pll_On_Max_QSPI_Frequency_in_MHz = 75;
	st_adj_attr.Support_4_bit= 1;
	st_adj_attr.QuadRead_Num_Dummy_Cycles = 6;
	st_adj_attr.RD_SR1_CMD = 5;
	st_adj_attr.RD_SR2_CMD = 0;
	st_adj_attr.WR_SR_CMD = 1;
	st_adj_attr.SR_QE_BIT = 6;
	st_adj_attr.Enable_QE_CMD = 0;
	st_adj_attr.Disable_QE_CMD = 0;
	st_adj_attr.Pll_Off_PHY_Parameters_valid = 0;								//3MHz	These parameters are already in xspic_phy_init
	st_adj_attr.PLL_Off_Phy_parameters.dq_timing_reg_val = 0x00000101;
	st_adj_attr.PLL_Off_Phy_parameters.dqs_timing_reg_val = 0x00700404;
	st_adj_attr.PLL_Off_Phy_parameters.gate_lpbk_ctrl_reg_val = 0x00200030;
	st_adj_attr.PLL_Off_Phy_parameters.dll_master_ctrl_reg_val = 0x00800000;
	st_adj_attr.PLL_Off_Phy_parameters.dll_slave_ctrl_reg_val = 0x0000ff01;
	st_adj_attr.PLL_Off_Phy_parameters.phy_ctrl_reg_val = 0;
	st_adj_attr.PLL_Off_Phy_parameters.dll_phy_ctrl_reg_val = 0x00000707;
	st_adj_attr.Pll_On_PHY_Parameters_valid = 1;								//75,66MHz
	st_adj_attr.PLL_On_Phy_parameters.dq_timing_reg_val = 0x00000101;
	st_adj_attr.PLL_On_Phy_parameters.dqs_timing_reg_val = 0x00700404;
	st_adj_attr.PLL_On_Phy_parameters.gate_lpbk_ctrl_reg_val = 0x00200030;
	st_adj_attr.PLL_On_Phy_parameters.dll_master_ctrl_reg_val = 0x0014008e;
	st_adj_attr.PLL_On_Phy_parameters.dll_slave_ctrl_reg_val = 0x00003322;
	st_adj_attr.PLL_On_Phy_parameters.phy_ctrl_reg_val = 0x00004000;
	st_adj_attr.PLL_On_Phy_parameters.dll_phy_ctrl_reg_val = 0x00000707;
	st_adj_attr.Delay_after_switch_to_DIRECT_MODE = 0x0;
	st_adj_attr.FlashImageOffset = 4*1024;
	st_adj_attr.FlashNumOfSectors = XSPI_FLASH_NUM_OF_SECTORS_MX;

	//above parameters are for Macronix flash
	//In case of Giga device or WB flash, update parameters that differ
	if( (flash_id & 0xFF) != 0xC2 )		//Giga device or WB
	{
		st_adj_attr.RD_SR2_CMD = 0x35;
		st_adj_attr.SR_QE_BIT = 9;
	}
}

static int32_t xspic_stig_cmd_check_flash_id(void)
{
	uint32_t cmd_reg[5], glue_reg[5];
	uint32_t syscount_low_cur, syscount_high_cur;
	uint32_t start_time;
	uint32_t status_val = 0, mode = 0;
	int32_t ret_code = ARM_DRIVER_OK;

	if( xspic_wait_for_idle() != ARM_DRIVER_OK)
		return ARM_DRIVER_ERROR;

	mode = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_config_OFFSET);

	if (mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 							/* switch to STIG mode */
		xspic_set_ctrl_work_mode(STIG);

	xspic_set_interrupts(1);
	XSPI_CMD_CFG_READ(XSPI_OP_RDID,IO1,0,0,IO1,3, IO1, 0); 				///XSPI_CMD_CFG_READ(cmd, cmd_w, addr, addr_b, addr_w, data_b, data_w, dummy)
	xspic_trigger_command(cmd_reg);
	xspic_trigger_command(glue_reg);

	/* wait for transfer to finish */
	timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	start_time = syscount_low_cur;

	do
	{
		status_val = xspic_check_interrupts(XSPI_CTRL_intr_enable__sdma_err_en_MASK | XSPI_CTRL_intr_enable__sdma_trigg_en_MASK);
		timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	} while( (!status_val) && ((syscount_low_cur - start_time) < timeout_100ms_in_ticks));

	if (status_val == 0 || status_val == XSPI_CTRL_intr_enable__sdma_err_en_MASK)
	{
		xspic_set_interrupts(0);
		if (mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 					/* switch to original mode */
			xspic_set_ctrl_work_mode(mode);
 		return ARM_DRIVER_ERROR;
	}

	flash_id =  *(volatile uint32_t *)(XSPI_XIP_BASE_ADDRESS + 0);

	ret_code = xspic_stig_wait_for_instr_end();
	xspic_set_interrupts(0);

	if (mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 						/* switch to original mode */
		xspic_set_ctrl_work_mode(mode);

	if ((ret_code != ARM_DRIVER_OK) || (((flash_id & 0xFF) != MACRONIX_ID) && ((flash_id & 0xFF) != WINBOND_ID) && ((flash_id & 0xFF) != GIGADEVICE_ID)))
	{
		LOG_WARNING(LOG_MOD_XSPI, "!!!! xspic check_flash_id: failed to read flash ID !!!!\n");
		return XSPI_FLASH_ERROR_NO_FLASH;
	}
	else
	{
		LOG_INFO(LOG_MOD_XSPI, "xspic check_flash_id: 0x%x \n", flash_id);
		if((flash_id & 0xFF) == MACRONIX_ID)
			LOG_INFO(LOG_MOD_XSPI, "flash : Macronix\n");
		else if ((flash_id & 0xFF) == WINBOND_ID)
			LOG_INFO(LOG_MOD_XSPI, "flash : Winbond\n");
		else if ((flash_id & 0xFF) == GIGADEVICE_ID)
			LOG_INFO(LOG_MOD_XSPI, "flash : GigaDevice\n");
	}

	return ARM_DRIVER_OK;
}

int32_t xspic_init(uint32_t* p_flash_num_of_sectors, bool use_flash_attr)
{
	int32_t ret_code = ARM_DRIVER_OK;
	e_xspic_io_lines current_io = IO1;	//Number of lines used to send command/data/address
	uint32_t dummy_cnt = 0;
	bool valid_flash_image_found=true;
	uint32_t cpu_cnt_clk_freq, configured_xspi_frequency, cpu_clk_freq;

	//convert and store 100ms to ticks
	if ((ret_code=clk_get_rate(CPU_CNT_CLK, &cpu_cnt_clk_freq)) != ARM_DRIVER_OK)
		return ret_code;
	timeout_100ms_in_ticks = TIMER_MS_TO_TICK(XSPIC_TIMEOUT_MS, cpu_cnt_clk_freq);

	xspic_enable_clk();

	if ((ret_code=clk_get_rate(CPU_CLK, &cpu_clk_freq)) != ARM_DRIVER_OK)
		return ret_code;

	if(cpu_clk_freq  == BYPASS_BOOT_RATE)	//PLL OFF
	{
		if ((ret_code=clk_set_rate(XSPI_CORE_CLK, XSPIC_INIT_PLL_OFF_CLK_FREQ, &xspi_core_clk_freq)) != ARM_DRIVER_OK)
			return ret_code;
	}
	else						//PLL ON
	{
		if ((ret_code=clk_set_rate(XSPI_CORE_CLK, XSPIC_INIT_PLL_ON_CLK_FREQ, &xspi_core_clk_freq)) != ARM_DRIVER_OK)
			return ret_code;
	}
	LOG_INFO(LOG_MOD_XSPI, "Start XSPI (phy init, read id) with xspi_core_clk_freq %dMHz\n", xspi_core_clk_freq/1000000);

	xspic_init_IOs();

	memset((void*)&st_adj_attr, 0, sizeof(st_adj_attr));

	xspic_init_bootstrap();

	xspic_reset();

	if ((ret_code=xspic_wait_init_comp()) != ARM_DRIVER_OK)
		return ret_code;

	if ((ret_code=xspic_phy_init()) != ARM_DRIVER_OK)
		return ret_code;

	if (xspic_stig_cmd_check_flash_id() == XSPI_FLASH_ERROR_NO_FLASH)
		return XSPI_FLASH_ERROR_NO_FLASH;

	if ((ret_code=xspic_stig_cmd_read(XSPI_XIP_BASE_ADDRESS+0, sizeof(st_adj_attr), (uint32_t *)&st_adj_attr)) != ARM_DRIVER_OK)
		return ret_code;

	if ((st_adj_attr.Magic_Number != MAGIC_OPCODE_ID) || (use_flash_attr==false))
	{
		valid_flash_image_found = false;
		xspic_set_default_flash_attributes();

		LOG_INFO(LOG_MOD_XSPI, "Initializing XSPI with FW default flash attributes\n");
	}
	else
	{
		LOG_INFO(LOG_MOD_XSPI, "MAGIC number found, initialized with attributes from flash\n");
	}

	configured_xspi_frequency = xspi_core_clk_freq;
	if(cpu_clk_freq  == BYPASS_BOOT_RATE)	//PLL OFF
	{
		if ((ret_code=clk_set_rate(XSPI_CORE_CLK, st_adj_attr.Pll_Off_Max_QSPI_Frequency_in_MHz * 1000000, &configured_xspi_frequency)) != ARM_DRIVER_OK)
			return ret_code;
	}
	else
	{
		if ((ret_code=clk_set_rate(XSPI_CORE_CLK, st_adj_attr.Pll_On_Max_QSPI_Frequency_in_MHz * 1000000, &configured_xspi_frequency)) != ARM_DRIVER_OK)
			return ret_code;
	}

	if(configured_xspi_frequency != xspi_core_clk_freq)
	{
		if(cpu_clk_freq  == BYPASS_BOOT_RATE)	//PLL OFF
		{
			if (st_adj_attr.Pll_Off_PHY_Parameters_valid)
				xspic_phy_init_overwrite(&(st_adj_attr.PLL_Off_Phy_parameters));
		}
		else
		{
			if (st_adj_attr.Pll_On_PHY_Parameters_valid)
				xspic_phy_init_overwrite(&(st_adj_attr.PLL_On_Phy_parameters));
		}
	}

	LOG_INFO(LOG_MOD_XSPI, "XSPI, configured_xspi_frequency %dMHz\n", configured_xspi_frequency/1000000);

	// Initialize DIRECT mode 1bit or 4bit
	if (st_adj_attr.Support_4_bit)
	{
		current_io = IO4;
		dummy_cnt = st_adj_attr.QuadRead_Num_Dummy_Cycles;
	}
	else
	{
		current_io = IO1;
		dummy_cnt = 0;
	}

	if ((ret_code=xspic_init_direct(current_io, dummy_cnt)) != ARM_DRIVER_OK) 	/// config direct read and disable direct write
		return ARM_DRIVER_ERROR;

	if (st_adj_attr.Delay_after_switch_to_DIRECT_MODE != 0)
		xspic_wait_nop(st_adj_attr.Delay_after_switch_to_DIRECT_MODE);

	//try to read MAGIC number with new configuration. It is not MUST but can give a confidence we are reading valid data
	if (valid_flash_image_found)
	{
		if (!xspic_is_magic_number_present())
		{
			return XSPI_FLASH_ERROR_NO_MAGIC_NUM;
		}
	}

	*p_flash_num_of_sectors = st_adj_attr.FlashNumOfSectors;

	return ARM_DRIVER_OK;
}


bool xspic_engine_busy(void)
{
	uint32_t xspi_ctrl_reg = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_status_OFFSET);

	return ( (xspi_ctrl_reg & XSPI_CTRL_ctrl_status__gcmd_eng_busy_MASK) != 0 );
}



int32_t xspic_wait_for_engine_idle(void)
{
	uint32_t syscount_low_cur, syscount_high_cur;
	uint32_t start_time;

	timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	start_time = syscount_low_cur;

	while (xspic_engine_busy() && ((syscount_low_cur - start_time) < timeout_100ms_in_ticks))
	{
		timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	}

	if (xspic_engine_busy())
		return ARM_DRIVER_ERROR;
	else
		return ARM_DRIVER_OK;
}

uint32_t xspic_flash_id(void)
{
	return flash_id;
}

int32_t xspic_direct_enter_xip(void)
{
	volatile uint32_t rdata;

	//Enable sending mode bits (0x84000000)
	// and set num dummy cycles to 4= 6 - 2 mode bits
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_read_seq_cfg_1_OFFSET,
			(1<<XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_POS) |
			((st_adj_attr.QuadRead_Num_Dummy_Cycles- 2)<<XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_POS) );

    hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_xip_mode_cfg_OFFSET,
    		XIP_en_mb_val<<XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_POS | XIP_dis_mb_val<<XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_POS);

	rdata = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_direct_access_cfg_OFFSET);
	rdata &= ~(0x3<< XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_POS);
	rdata |= 1<< XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_POS;
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_direct_access_cfg_OFFSET, rdata);

	rdata = hw_reg_read(XSPI_XIP_BASE_ADDRESS);   //read on AXI to trigger XIP enter.

	rdata = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_xip_mode_cfg_OFFSET);   //check XIP_EN bit
	LOG_INFO(LOG_MOD_XSPI, "xip_mode_cfg=0x%x\n", rdata);
	if(rdata & 0xFF)
	{
		LOG_INFO(LOG_MOD_XSPI, "enter XIP\n");
		return ARM_DRIVER_OK;
	}
	else
	{
		LOG_INFO(LOG_MOD_XSPI, "failed to enter XIP\n");
		return ARM_DRIVER_ERROR;
	}
}

int32_t xspic_direct_exit_xip(void)
{
	volatile uint32_t rdata;

	rdata = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_direct_access_cfg_OFFSET);
	rdata &= ~(0x3<< XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_POS);
	rdata |= 1<< XSPI_CTRL_direct_access_cfg__mode_bit_xip_dis_POS;
	hw_reg_write(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_direct_access_cfg_OFFSET, rdata);

	rdata = hw_reg_read(XSPI_XIP_BASE_ADDRESS);  //read on AXI to trigger XIP exit.

	rdata = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_xip_mode_cfg_OFFSET);   //check XIP_EN bit
	LOG_INFO(LOG_MOD_XSPI, "xip_mode_cfg=0x%x\n", rdata);
	if(!(rdata & 0xFF))
	{
		LOG_INFO(LOG_MOD_XSPI, "exit XIP\n");
		return ARM_DRIVER_OK;
	}
	else
	{
		LOG_INFO(LOG_MOD_XSPI, "failed to exit XIP\n");
		return ARM_DRIVER_ERROR;
	}

}

int32_t xspic_stig_cmd_write_data(uint32_t addr, const void *data, uint32_t cnt)
{
	uint32_t sr1_value, xspic_work_mode, cmd_reg[5], glue_reg[5], status_val = 0;
	int32_t ret_code = ARM_DRIVER_OK;
	uint32_t syscount_low_cur, syscount_high_cur;
	uint32_t start_time;

	if( cnt > XSPI_FLASH_PAGE_SIZE)
		return ARM_DRIVER_ERROR_PARAMETER;

	if( xspic_wait_for_idle() != ARM_DRIVER_OK)													// ensure xspi is in idle
		return ARM_DRIVER_ERROR;

	xspic_work_mode = hw_reg_read(XSPI_CTRL_BASE_ADDRESS + XSPI_CTRL_ctrl_config_OFFSET); 		// get current mode
	if (xspic_work_mode != XSPI_CTRL_ctrl_config__work_mode_MASK)								// in case not in STIG mode, switch to STIG mode
		xspic_set_ctrl_work_mode(STIG);

	if (xspic_stig_cmd_read_status(1, st_adj_attr.RD_SR1_CMD, &sr1_value) != ARM_DRIVER_OK) 	// read status register
		return ARM_DRIVER_ERROR;
	while (!(sr1_value & (1 << FLASH_STATUS_REG_WEL_BIT)))										// pending for WEL
	{
		if (xspic_stig_cmd(XSPI_OP_WREN) != ARM_DRIVER_OK)										// issue WEL command to the bus
			return ARM_DRIVER_ERROR;
		if (xspic_stig_cmd_read_status(1, st_adj_attr.RD_SR1_CMD, &sr1_value) != ARM_DRIVER_OK)	// read status register
			return ARM_DRIVER_ERROR;
	}

	XSPI_CMD_CFG_WRITE(0x2, IO1, addr, 3, IO1, cnt, IO1, 0, 0, 0) 					// issue page program command to the bus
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

	memcpy((char*)XSPI_XIP_BASE_ADDRESS, data, cnt);
	ret_code = xspic_stig_wait_for_instr_end();
	xspic_set_interrupts(0);

	// wait till program completed: read the status reg and poll on WIP bit (write in progress)
	xspic_stig_cmd_read_status(1, st_adj_attr.RD_SR1_CMD, &sr1_value);

	timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	start_time = syscount_low_cur;

	while ((sr1_value & (1<< FLASH_STATUS_REG_WIP_BIT)) && ((syscount_low_cur - start_time) < timeout_100ms_in_ticks))
	{
		xspic_stig_cmd_read_status(1, st_adj_attr.RD_SR1_CMD, &sr1_value);
		timer_get_system_count(&syscount_low_cur, &syscount_high_cur);
	}

	if (sr1_value & (1<< FLASH_STATUS_REG_WIP_BIT))
	{
		return ARM_DRIVER_ERROR;
	}

	if (xspic_work_mode != XSPI_CTRL_ctrl_config__work_mode_MASK) 								// switch back to original mode
		xspic_set_ctrl_work_mode(xspic_work_mode);

	return ret_code;
}
