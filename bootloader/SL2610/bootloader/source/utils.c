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
 * @file    utils.c
 *
 * @brief    This file implements the utilities
 *
 * @details
 */

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <stdarg.h>
#include <stdio.h>
#include "utils.h"
#include "syna_device.h"
#include "uart_registers.h"


/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
#define DBG_MAX_BUFF_SIZE_IN_BYTES                     (256)

/*----------------------------------------------------------------------------
Variable Definitions
*---------------------------------------------------------------------------*/
static char g_dbg_buf[DBG_MAX_BUFF_SIZE_IN_BYTES] = { 0 };

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
static void uart0_tx_data(void* p_data, uint32_t u32_size);
static void uart1_tx_data(void* p_data, uint32_t u32_size);
static void uart2_tx_data(void* p_data, uint32_t u32_size);
static void uart3_tx_data(void* p_data, uint32_t u32_size);

/*----------------------------------------------------------------------------
 Function definitions
 *---------------------------------------------------------------------------*/

#define UART_BAUDRATE       (CONFIG_LOGGER_BAUD_RATE)
#define UART_CLOCK          (25*1000*1000)
#define UART_DIV_CAL        (((UART_CLOCK/16) + (UART_BAUDRATE/2)) / UART_BAUDRATE)
#define UART_DIV            UART_DIV_CAL

/*
* Wait until UART TX FIFO is not full
*/
static void dbg_port_tx_ready(void)
{
	uint32_t status=0;

	do {
		status = *(volatile unsigned int*)(unsigned long)(UART0_BASE_ADDRESS + 0x14);
	} while (!(status&0x20)); //not check the busy bit, just check TX FIFO not full
}

void p_utils_dbg_if_init(void)
{
    static int initialized = 0;
    unsigned int uart_base = UART0_BASE_ADDRESS;

    if (initialized) {
        return;
    }

    dbg_port_tx_ready();

    *(volatile unsigned int*)(unsigned long)(uart_base+0x88) = 0x07;       // software reset
    // LCR & divider
    *(volatile unsigned int*)(unsigned long)(uart_base+0x0C) = *(volatile unsigned int*)(unsigned long)(uart_base+0x0c) | 0x83;
	*(volatile unsigned int*)(uart_base+0x00) = UART_DIV & 0xff;
	*(volatile unsigned int*)(uart_base+0x04) = (UART_DIV>>8) & 0xff;
    *(volatile unsigned int*)(unsigned long)(uart_base+0x0C) = *(volatile unsigned int*)(unsigned long)(uart_base+0x0c) & (~0x80);

    *(volatile unsigned int*)(unsigned long)(uart_base+0x08) = 1; // FIFO Control Register, fifo enabled
    initialized = 1;                                         // mark the UART0 as initialized
}

/**
 * @fn void p_utils_dbg_msg(const char*, ...)
 * @brief Output debug data on UART1
 *
 * @param msg - Data to printout
 */
void p_utils_dbg_msg(const char *msg, ...)
{
    va_list arg_list;

    va_start(arg_list, msg);                         // Prepare a formatted buffer
    vsprintf(g_dbg_buf, msg, arg_list);
    va_end(arg_list);
    uart0_tx_data(g_dbg_buf, strlen(g_dbg_buf));     // Send the formated buffer to UART0 TX Fifo
}

void dbg_msg_loglevel(uint32_t log_level, const char *msg, ...)
{
    if(log_level > 2) {
        return;
    }

    va_list arg_list;

    va_start(arg_list, msg);                         // Prepare a formatted buffer
    vsprintf(g_dbg_buf, msg, arg_list);
    va_end(arg_list);
    uart0_tx_data(g_dbg_buf, strlen(g_dbg_buf));     // Send the formated buffer to UART0 TX Fifo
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

static void _putchar(char ch)
{
	dbg_port_tx_ready();

        if (ch == '\n') {
		hw_reg_write((UART0_BASE_ADDRESS + 0x00), (unsigned int)'\r');
	}
	hw_reg_write((UART0_BASE_ADDRESS + 0x00), (unsigned int)ch);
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
 * @fn void uart0_tx_data(void*, uint32_t)
 * @brief Transmit data over UART0 Tx Fifo
 *
 * @param p_data - Data to transmit
 * @param u32_size - Data size in Bytes
 */
static void uart0_tx_data(void* p_data, uint32_t u32_size)
{
    uint32_t i = 0;
    uint8_t *p_u8_data_buff = (uint8_t*)p_data;     // accessing data in byte format

    while (i < u32_size) {           // write char by char to uart Tx fifo

       _putchar(p_u8_data_buff[i]);
        i++;
    }
}
// EOF
