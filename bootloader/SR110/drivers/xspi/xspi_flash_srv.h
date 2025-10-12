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
 * @file	xspic.h
 *
 * @brief	This file contains internal definitions, variable and function declarations
 * 		 	of the xSPI controller, used by xSPI flash driver
 *
 * @details
 */

#ifndef _XSPIC_H
#define _XSPIC_H

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include <stdbool.h>
#include "fw_update.h"
#include "nvm.h"

//**************************** Macro definitions *******************************
#define XSPIC_TIMEOUT_MS            	1000
//#define XSPI_XIP_BASE_ADDRESS       	0x3C000000
#define XSPI_FLASH_NUM_OF_SECTORS_MX 	4096  	//128M bit flash; 	512 //16M bit flash
#define XSPI_FLASH_NUM_OF_SECTORS		XSPI_FLASH_NUM_OF_SECTORS_MX

//***************************** Type definitions *******************************

/*!
 * @brief number of I/O lines
 */
typedef enum
{
	IO1 = 0,
	IO2 = 1,
	IO4 = 2,
	IO8 = 3
}e_xspic_io_lines;

typedef enum
{
	DIRECT = 0,
	STIG = 1
}e_xspic_work_mode;

typedef struct
{
	uint32_t dq_timing_reg_val;
	uint32_t dqs_timing_reg_val;
	uint32_t gate_lpbk_ctrl_reg_val;
	uint32_t dll_master_ctrl_reg_val;
	uint32_t dll_slave_ctrl_reg_val;
	uint32_t phy_ctrl_reg_val;
	uint32_t dll_phy_ctrl_reg_val;
} st_phy_parameters;

typedef struct
{
	uint32_t Magic_Number;
	uint32_t Pll_Off_Max_QSPI_Frequency_in_MHz;
	uint32_t Pll_On_Max_QSPI_Frequency_in_MHz;
	uint32_t Support_4_bit;
	uint32_t QuadRead_Num_Dummy_Cycles;
	uint32_t RD_SR1_CMD;								// Command to read SR1, 1 byte returned
	uint32_t RD_SR2_CMD;								// Command to read SR2, 1 byte returned
	uint32_t WR_SR_CMD;									// Command to write Status Register	SR1 or SR2 or SR1+SR2
	uint32_t SR_QE_BIT;									// 0-15, bit number for status registers of 1byte or 2byte size
	uint32_t Enable_QE_CMD;								// Command to enable 4bit mode (not via SR)
	uint32_t Disable_QE_CMD;							// Command to disable 4bit mode (not via SR)
	uint32_t Pll_Off_PHY_Parameters_valid;
	st_phy_parameters PLL_Off_Phy_parameters;
	uint32_t Pll_On_PHY_Parameters_valid;
	st_phy_parameters PLL_On_Phy_parameters;
	uint32_t Delay_after_switch_to_DIRECT_MODE;
	uint32_t Reserved_1;
	uint32_t K0_K1_SPK_A_offset;
	uint32_t K0_K1_SPK_A_size;
	uint32_t K0_K1_SPK_B_offset;
	uint32_t K0_K1_SPK_B_size;
	uint32_t APBL_A_Offset;
	uint32_t APBL_A_size;
	uint32_t APBL_B_Offset;
	uint32_t APBL_B_size;
	uint32_t SDKImage_A_Offset;
	uint32_t SDKImage_B_Offset;
	uint32_t Model_A_Offset;
	uint32_t Model_B_Offset;
	uint32_t NVData_A_Offset;
	uint32_t NVData_B_Offset;
}st_adjustment_attr;

typedef struct
{
	uint32_t reserved_1;
	uint32_t active_image_offse;
}st_NVM;

//*************************** Function Declarations ****************************

uint32_t 	dev_xspi_set_opcode(uint32_t opcode, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4);

/*!
 * @brief initialize xSPI controller
 *
 * This function will initialize the xSPI controller and xSPI PHY
 *
 * @params ptr to num_of_sectors variable
 * 			use_flash_attr=false: initialise xspi controller using default of xspic driver
 * @return	success/failure code and number of sectors in flash
 */
int32_t xspic_init(bool use_flash_attr);
/**
 * @brief xspic_engine_busy
 *		 check gcmd_eng_busy bit in xspi ctrl_status register
 *		 When operating in DIRECT work mode, this bit
 *		 will be set high when the DIRECT CMD Generator
 *		 is busy. Note that no new request on the AXI
 *		 slave interface will be accepted while this is high..
 *		 When operating in STIG work mode, this bit will
 *		 be set while the STIG engine is busy
 * @return true/false
 */
bool xspic_engine_busy(void);

/**
 * @brief xspic_wait_for_engine_idle
 *		 wait XSPIC_TIMEOUT_MS (100ms) for xspi controller engine to get idle
 *		 using xspic_engine_busy() function (gcmd_eng_busy bit in xspi ctrl_status register)
 * @return ARM_DRIVER_OK if engine is idle within 100ms
 * 		   ARM_DRIVER_ERROR if engine is still busy within 100ms
 */
int32_t xspic_wait_for_engine_idle(void);

/**
 * @brief xspic_stig_cmd_erase
 *
 * @params offset: any offtes inside the erased block
 */
int32_t xspic_stig_cmd_erase(uint32_t ers_type, uint32_t offset);

/**
 * @brief xspic_set_ctrl_work_mode
 *
 * @params xSPI controller work mode DIRECT/STIG
 */
int32_t xspic_set_ctrl_work_mode(e_xspic_work_mode ctrl_work_mode);

/**
 * @brief xspic_direct_wel_cfg
 *			define WRITE ENABLE command for flash programming
 * @params none
 */
void xspic_direct_wel_cfg(void);

/**
 * @brief xspic_direct_wel_disable
 *			remove WRITE ENABLE command for flash programming
 * @params none
 */
void xspic_direct_wel_disable(void);

/**
 * @brief xspic_flash_id
 *			return flash id read from flash device during initialization
 * @params none
 */
uint32_t xspic_flash_id(void);

/**
 * @fn void xspic_fetch_from_flash_direct(uint32_t, uint32_t, uint32_t, uint32_t*)
 * @brief
 *
 * @pre
 * @post
 * @param chunk_size_in_bytes
 * @param block_size_in_bytes
 * @param src_flash_offset_in_bytes
 * @param dst_addr
 */
void xspic_fetch_from_flash_direct(uint32_t chunk_size_in_bytes,
								   uint32_t block_size_in_bytes,
								   uint32_t *src_flash_offset_in_bytes,
								   uint32_t *dst_addr);

/** @fn void xspic_set_image_offset(uint32_t)
 * @brief
 *
 * @pre
 * @post
 * @param flash_image_offset
 */
void xspic_set_image_offset(uint32_t flash_image_offset);

/**
 * @fn void xspic_get_adjustment_attr(st_adjustment_attr*)
 * @brief
 *
 * @pre
 * @post
 * @param adj_attr
 */
void xspic_get_adjustment_attr(st_adjustment_attr *adj_attr);

/**
 * @fn uint32_t xspic_stig_write(uint32_t, const void*, uint32_t)
 * @brief
 *
 * @param offset
 * @param buffer
 * @param size_in_bytes
 * @return
 */
uint32_t xspic_stig_write(uint32_t offset, const void *buffer, uint32_t size_in_bytes);

/**
 *
 */
int32_t xspic_wait_for_idle( void );

#ifdef __cplusplus
}
#endif

#endif /* _XSPIC_H */
