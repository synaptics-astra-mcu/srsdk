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
 * @file	hardware_reg.h
 *
 * @brief	This file contains definitions HW register definitions for SR100 peripherals
 *
 * @details
 */

#ifndef _HARDWARE_REG_H_
#define _HARDWARE_REG_H_

#include <stdint.h>

#pragma pack(push, 1)


#include "aon_main_registers.h"
#include "aon_por_registers.h"
#include "aon_i2c_registers.h"
#include "global_registers.h"
#include "dma0_registers.h"
#include "lp_uart_registers.h"
#include "i2cm0_registers.h"
#include "i2cm1_registers.h"
#include "i2cs_registers.h"
#include "sacfg_registers.h"
#include "syscount_ctrl_registers.h"
#include "timer0_registers.h"
#include "timer1_registers.h"
#include "timer2_registers.h"
#include "timer3_registers.h"
#include "timer_slowclk_registers.h"
#include "watchdog_ctrl_registers.h"
#include "watchdog_ref_registers.h"
#include "i2s_registers.h"
#include "aon_main_registers.h"
#include "lps_g1_regs_registers.h"
#include "lps_csi2_host_registers.h"
#include "lps_csi2_host_wrap_registers.h"
#include "lp_clkrst_registers.h"
#include "spis_registers.h"
#include "spim_registers.h"
#include "lp_top_registers.h"

//////////////////// Memory mapping required for mpu and for bootloader ////////////////////
#define ITCM_BASE_ADDRESS					MEMMAP_ITCM_BASE_ADDRESS
#define ITCM_END_ADDRESS					MEMMAP_ITCM_END_ADDRESS
#define ROM_END_ADDRESS						MEMMAP_ROM_END_ADDRESS
#define DTCM_BASE_ADDRESS					MEMMAP_DTCM_BASE_ADDRESS
#define DTCM_END_ADDRESS					MEMMAP_DTCM_END_ADDRESS
#define CPU0_SECCTRL_BASE_ADDRESS			MEMMAP_CPU0_SECCTRL_BASE_ADDRESS
#define XSPI_XIP_BASE_ADDRESS				MEMMAP_XSPI_XIP_BASE_ADDRESS
#define XSPI_XIP_END_ADDRESS				MEMMAP_XSPI_XIP_END_ADDRESS


#define VM0_BASE_ADDRESS					MEMMAP_VM0_BASE_ADDRESS
#define VM0_END_ADDRESS						MEMMAP_VM0_END_ADDRESS
#define VM0_NS_BASE_ADDRESS					MEMMAP_VM0_NS_BASE_ADDRESS
#define VM0_NS_END_ADDRESS					MEMMAP_VM0_NS_END_ADDRESS
#define VM0_MPC_BASE_ADDRESS				MEMMAP_VM0_MPC_BASE_ADDRESS
#define VM1_BASE_ADDRESS					MEMMAP_VM1_BASE_ADDRESS
#define VM1_END_ADDRESS						MEMMAP_VM1_END_ADDRESS
#define VM1_NS_BASE_ADDRESS					MEMMAP_VM1_NS_BASE_ADDRESS
#define VM1_NS_END_ADDRESS					MEMMAP_VM1_NS_END_ADDRESS
#define VM1_MPC_BASE_ADDRESS				MEMMAP_VM1_MPC_BASE_ADDRESS
#define ROM_BASE_ADDRESS					MEMMAP_ROM_BASE_ADDRESS
#define ROM_NS_BASE_ADDRESS					MEMMAP_ROM_NS_BASE_ADDRESS
#define ROM_NS_END_ADDRESS					MEMMAP_ROM_NS_END_ADDRESS
#define ROM_MPC_BASE_ADDRESS				MEMMAP_ROM_MPC_BASE_ADDRESS
#define XSPI_XIP_NS_BASE_ADDRESS			MEMMAP_XSPI_XIP_NS_BASE_ADDRESS
#define XSPI_XIP_NS_END_ADDRESS				MEMMAP_XSPI_XIP_NS_END_ADDRESS
#define XSPI_MPC_BASE_ADDRESS				MEMMAP_XSPI_MPC_BASE_ADDRESS



///////////////////// UART ////////////////////////////

#define UART_REG_ADDR_BY_NUM(block_num, reg)				(UART ## block_num ## _BASE_ADDRESS + UART0_ ## reg ## _OFFSET)
#define UART_REG_ADDR_BY_BASE(base_addr, reg)				(base_addr + UART0_ ## reg ## _OFFSET)


///////////////////// I2CM ////////////////////////////

#define I2CM_REG_ADDR_BY_NUM(block_num, reg)				(I2CM ## block_num ## _BASE_ADDRESS + I2CM0_ ## reg ## _OFFSET)
#define I2C_REG_ADDR_BY_BASE(base_addr, reg)				(base_addr + I2CM0_ ## reg ## _OFFSET)


////////////////////// DMA ////////////////////////////

#define DMA_350_s_BASE_ADDRESS								0x42008000
#define DMA_350_REG_BUILD_CFG1								0x42008000
#define DMA_350_REG_BUILD_CFG0 								0x42008000
#define DMA_350_REG_CHANNEL_BUILD_CFG0 						0x42008000
#define DMA_350_REG_CHANNEL_BUILD_CFG1 						0x42008000

typedef struct
{
	uint32_t	dma_reg_build_cfg1;
} DMA_350_s;


///////////////////// GPIO ////////////////////////////

#define GPIO_REG_ADDR_BY_NUM(block_num, reg)				(GPIO ## block_num ## _BASE_ADDRESS + GPIO0_ ## reg ## _OFFSET)
#define GPIO_REG_ADDR_BY_BASE(base_addr, reg)				(base_addr + GPIO0_ ## reg ## _OFFSET)


///////////////////// SYSCOUNT_CTRL ///////////////////

#define SYSCOUNT_CTRL_REG_ADDR_BY_BASE(base_addr, reg)		(base_addr + SYSCOUNT_CTRL_ ## reg ## _OFFSET)


///////////////////// TIMER ///////////////////////////

#define TIMER_BASE_ADDR_BY_NUM(block_num)					(TIMER ## block_num ## _BASE_ADDRESS)
#define TIMER_REG_ADDR_BY_NUM(block_num, reg)				((TIMER ## block_num ## _BASE_ADDRESS) + TIMER0_ ## reg ## _OFFSET)


///////////////////// WATCHDOG ////////////////////////

#define WATCHDOG_CTRL_REG_ADDR_BY_BASE(base_addr, reg)		(base_addr + WATCHDOG_CTRL_ ## reg ## _OFFSET)
#define WATCHDOG_REF_REG_ADDR_BY_BASE(base_addr, reg)		(base_addr + WATCHDOG_REF_ ## reg ## _OFFSET)



///////////////////// SPI ////////////////////////////

#define SPIM_REG_ADDR_BY_NUM(block_num, reg)				(SPIM ## block_num ## _BASE_ADDRESS + SPIM_ ## reg ## _OFFSET)
#define SPI_REG_ADDR_BY_BASE(base_addr, reg)				(base_addr + SPIM_ ## reg ## _OFFSET)


#pragma pack(pop)

#endif // _HARDWARE_REG_H_

