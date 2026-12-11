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
 * @brief	This file contains definitions HW register definitions for SM2610 peripherals
 *
 * @details
 */

#ifndef _HARDWARE_REG_H_
#define _HARDWARE_REG_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#pragma pack(push, 1)

#include "global_sec_registers.h"
#include "global_registers.h"
#include "mcs_sec_registers.h"
#include "pll_regs.h"
#include "uart_registers.h"
#include "i2c_registers.h"
#include "ipc_registers.h"
#include "gpio_registers.h"
#include "spi_registers.h"
#include "syscount_ctrl_registers.h"
#include "timer_registers.h"
#include "timer_slowclk_registers.h"
#include "watchdog_ctrl_registers.h"
#include "watchdog_ref_registers.h"
#include "watchdog_slowclk_registers.h"

//////////////////// Memory mapping required for mpu and for bootloader ////////////////////
#define ITCM_BASE_ADDRESS					MEMMAP_MCU_ITCM_SC_BASE_ADDRESS
#define ITCM_END_ADDRESS					MEMMAP_MCU_ITCM_SC_END_ADDRESS
#define ROM_END_ADDRESS						MEMMAP_MCU_ROM_SC_BASE_ADDRESS
#define DTCM_BASE_ADDRESS					MEMMAP_MCU_DTCM_S_BASE_ADDRESS
#define DTCM_END_ADDRESS					MEMMAP_MCU_DTCM_S_END_ADDRESS



///////////////////// UART ////////////////////////////

#define UART_REG_ADDR_BY_NUM(block_num, reg)				(UART ## block_num ## _BASE_ADDRESS + UART0_ ## reg ## _OFFSET)
#define UART_REG_ADDR_BY_BASE(base_addr, reg)				(base_addr + UART0_ ## reg ## _OFFSET)


///////////////////// SYSCOUNT_CTRL ///////////////////

#define SYSCOUNT_CTRL_REG_ADDR_BY_BASE(base_addr, reg)		(base_addr + SYSCOUNT_CTRL_ ## reg ## _OFFSET)


///////////////////// TIMER ///////////////////////////

#define TIMER_BASE_ADDR_BY_NUM(block_num)					(TIMER ## block_num ## _BASE_ADDRESS)
#define TIMER_REG_ADDR_BY_NUM(block_num, reg)				((TIMER ## block_num ## _BASE_ADDRESS) + TIMER0_ ## reg ## _OFFSET)

#pragma pack(pop)

#ifdef __cplusplus
}
#endif

#endif // _HARDWARE_REG_H_
