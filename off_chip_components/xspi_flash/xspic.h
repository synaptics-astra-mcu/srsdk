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

//**************************** Macro definitions *******************************

#define XSPI_FLASH_MAX_FREQ_IN_HZ			10000000

#define MAX_CPU_FREQ_PLL_ON				40
#define MAX_CPU_FREQ_PLL_OFF			40

#define XSPIC_TIMEOUT_MS				(10 * 100)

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
} e_xspic_io_lines;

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
	uint32_t FlashImageOffset;
	uint32_t FlashNumOfSectors;
} st_adjustment_attr;

//*************************** Function Declarations ****************************

/*!
 * @brief initialize xSPI controller
 *
 * This function will initialize the xSPI controller and xSPI PHY
 *
 * @params ptr to num_of_sectors variable
 * 			use_flash_attr=false: initialise xspi controller using default of xspic driver
 * @return	success/failure code and number of sectors in flash
 */
int32_t xspic_init(uint32_t* p_flash_num_of_sectors, bool use_flash_attr);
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
int32_t xspic_stig_cmd_erase(uint32_t offset);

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
 * @brief xspic_direct_enter_xip
 *		  configure flash to work in "continuous READ mode" (enhanced READ)
 * @params none
 * @return ARM_DRIVER_OK if succeeded to switch to XIP mode
 * 		   ARM_DRIVER_ERROR if failed to switch to XIP mode
 */
int32_t xspic_direct_enter_xip(void);

/**
 * @brief xspic_direct_exit_xip
 *		  configure flash to exit "continuous READ mode" (enhanced READ)
 * @params none
 * @return ARM_DRIVER_OK if succeeded to exit XIP mode
 * 		   ARM_DRIVER_ERROR if failed to exit XIP mode
 */
int32_t xspic_direct_exit_xip(void);

/**
 * @brief	xspic_stig_cmd_write_data
 * 			program data to flash in STIG mode
 * @param	addr  offset in flash to write the data
 *  		data  Pointer to a buffer containing the data to be programmed to Flash.
 *			cnt   Number of bytes to write
 * @return	Success/error code
 */
int32_t xspic_stig_cmd_write_data(uint32_t addr, const void *data, uint32_t cnt);


#ifdef __cplusplus
}
#endif

#endif // _XSPIC_H
