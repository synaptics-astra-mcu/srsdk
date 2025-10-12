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
 * @file	utils.c
 *
 * @brief	This file implements the utilities
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <stdarg.h>
#include "utils.h"
#include "cmsis_compiler.h"
// Devices
#include "dev_uart.h"
// Hardware Registers
#include "uart1_registers.h"
#include "gpio0_registers.h"
#include "syscount_ctrl_registers.h"
// Hardware Macros
#include "hw_reg_macro.h"

/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
#define DBG_MAX_BUFF_SIZE_IN_BYTES 					(256)

/*----------------------------------------------------------------------------
Variable Definitions
*---------------------------------------------------------------------------*/
static char g_dbg_buf[DBG_MAX_BUFF_SIZE_IN_BYTES] = { 0 };

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
static void uart1_tx_data(void* p_data, uint32_t u32_size);

/*----------------------------------------------------------------------------
 Function definitions
 *---------------------------------------------------------------------------*/

/**
 * @fn void p_utils_dbg_msg(const char*, ...)
 * @brief Output debug data on UART1
 *
 * @param msg - Data to printout
 */
void p_utils_dbg_msg(const char *msg, ...)
{
	va_list arg_list;

	p_utils_wait_nop(100000); 						// fixed delay before prints data over UART (to let SPK finish its own prints (SPK & APBL are sharing UART1))
	va_start(arg_list, msg); 						// Prepare a formatted buffer
	vsprintf(g_dbg_buf, msg, arg_list);
	va_end(arg_list);
	uart1_tx_data(g_dbg_buf, strlen(g_dbg_buf)); 	// Send the formated buffer to UART1 TX Fifo
}

/**
 * @fn void p_utils_wait_nop(uint32_t)
 * @brief Delay by using the NOP opcode
 *
 * @param num_nop - Number of NOP iterations
 */
void p_utils_wait_nop(uint32_t num_nop)
{
	volatile uint32_t i;

	for (i = 0; i <num_nop; i++)
		__NOP();
}

/**
 * @fn void p_utils_enable_gpio(uint32_t, uint8_t)
 * @brief Configure GPIO as Input or Output
 *
 * @param gpio_num - GPIO number
 * @param direction - Input or Output
 */
void p_utils_enable_gpio(uint32_t gpio_num, uint8_t direction)
{
	uint32_t reg_value = hw_reg_read(GPIO0_BASE_ADDRESS + GPIO0_SWPORTA_DDR_OFFSET);
	if (direction) 	// Output direction
	   hw_reg_write(GPIO0_BASE_ADDRESS + GPIO0_SWPORTA_DDR_OFFSET, (reg_value | (1 << gpio_num)));
	else 			// Input direction
	   hw_reg_write(GPIO0_BASE_ADDRESS + GPIO0_SWPORTA_DDR_OFFSET, (reg_value & (~(1 << gpio_num))));
}

/**
 * @fn void p_utils_toggle_gpio(uint32_t)
 * @brief Toggle a GPIO state (Low to High and vice versa)
 *
 * @param gpio_num - GPIO number
 */
void p_utils_toggle_gpio(uint32_t gpio_num)
{
	uint32_t reg_value = hw_reg_read(GPIO0_BASE_ADDRESS + GPIO0_SWPORTA_DR_OFFSET);
	reg_value ^= 1 << gpio_num;
	hw_reg_write(GPIO0_BASE_ADDRESS + GPIO0_SWPORTA_DR_OFFSET, reg_value);
}

/**
 * @fn void p_utils_set_gpio(uint32_t)
 * @brief Set a GPIO state
 *
 * @param gpio_num - GPIO number
 */
void p_utils_set_gpio(uint32_t gpio_num)
{
	uint32_t reg_value = hw_reg_read(GPIO0_BASE_ADDRESS + GPIO0_SWPORTA_DR_OFFSET);
	reg_value |= 1 << gpio_num;
	hw_reg_write(GPIO0_BASE_ADDRESS + GPIO0_SWPORTA_DR_OFFSET, reg_value);
}

/**
 * @fn void p_utils_clr_gpio(uint32_t)
 * @brief Clear a GPIO state
 *
 * @param gpio_num - GPIO number
 */
void p_utils_clr_gpio(uint32_t gpio_num)
{
	uint32_t reg_value = hw_reg_read(GPIO0_BASE_ADDRESS + GPIO0_SWPORTA_DR_OFFSET);
	reg_value &= ~(1 << gpio_num);
	hw_reg_write(GPIO0_BASE_ADDRESS + GPIO0_SWPORTA_DR_OFFSET, reg_value);
}

/**
 * @fn void p_utils_init_sys_counter(void)
 * @brief Initialize the System Counter
 *
 */
void p_utils_init_sys_counter(void)
{
	HW_REG_FIELD_WRITE(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, EN, 0)
	hw_reg_write(SYSCOUNT_CTRL_S_BASE_ADDRESS + SYSCOUNT_CTRL_CNTCV_LOW_OFFSET, 0);
	hw_reg_write(SYSCOUNT_CTRL_S_BASE_ADDRESS + SYSCOUNT_CTRL_CNTCV_HIGH_OFFSET, 0);
	HW_REG_FIELD_WRITE(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, INTRMASK, 0)
	HW_REG_FIELD_WRITE(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, SCEN, 0)
	HW_REG_FIELD_WRITE(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, EN, 1)
}

/**
 * @fn uint32_t p_utils_get_sys_count(void)
 * @brief Read the current System Counter value
 *
 * @return 4-Bytes
 */
uint32_t p_utils_get_sys_count(void)
{
	uint32_t u32_val = hw_reg_read(SYSCOUNT_CTRL_S_BASE_ADDRESS + SYSCOUNT_CTRL_CNTCV_LOW_OFFSET);
	return u32_val;
}

/**
 * @fn void uart1_tx_data(void*, uint32_t)
 * @brief Transmit data over UART1 Tx Fifo
 *
 * @param p_data - Data to transmit
 * @param u32_size - Data size in Bytes
 */
static void uart1_tx_data(void* p_data, uint32_t u32_size)
{
	uint32_t i = 0;
	uint8_t *p_u8_data_buff = (uint8_t*)p_data;												// accessing data in byte format

	while (i < u32_size) 																	// write char by char to uart Tx fifo
	{
		hw_reg_write(UART1_BASE_ADDRESS + UART1_THR_OFFSET, (p_u8_data_buff[i++] & 0xFF));	// write char to uart Tx fifo
	}
}

// EOF
