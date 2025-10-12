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
* @file ipc.h
* @brief internal header file for the ipc system implementation
*/

#ifndef _IPC_INTERNAL_H
#define _IPC_INTERNAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "hardware_reg.h"
#include "syna_device.h"


/**********************************  Defines  *****************************************/

//TEMP
#define CORE_LX7								3

#if IPC_SELF_CORE ==  SR100_CORE_CM55
	#define IPC_INTERRUPT_BASE_ADDR_SEND		(LP_TOP_BASE_ADDRESS + LP_PROC_TRIGGER0_M4_OFFSET)
	#define IPC_INTERRUPT_BASE_ADDR_RECEIVE		(LP_TOP_BASE_ADDRESS + LP_PROC_TRIGGER0_M55_OFFSET)
	#define	IPC_MEMORY_OFFSET					MEMMAP_LP_MEMA_NS_BASE_ADDRESS				// offset between the M55 memory addr and M4 - when M55 uses M4 addr
	#define IPC_REGULAR_TRIGGER					IPC_TRIGGER_M4_REGULAR_0
	#define IPC_URGENT_TRIGGER					IPC_TRIGGER_M4_URGENT_0
	#define IPC_GENERIC_REG_OFFSET_SELF			GLOBAL_SW_GENERIC1_OFFSET
	#define IPC_GENERIC_REG_OFFSET_OTHER		GLOBAL_SW_GENERIC2_OFFSET
	#define IPC_REGULAR_TRIGGERn				IPC_M4_TRIGGER_0n
	#define IPC_URGENT_TRIGGERn					IPC_M4_TRIGGER_4n

#elif IPC_SELF_CORE ==  SR100_CORE_CM4_FP
	#define IPC_INTERRUPT_BASE_ADDR_SEND		(LP_TOP_BASE_ADDRESS + LP_PROC_TRIGGER0_M55_OFFSET)
	#define IPC_INTERRUPT_BASE_ADDR_RECEIVE		(LP_TOP_BASE_ADDRESS + LP_PROC_TRIGGER0_M4_OFFSET)
	#define	IPC_MEMORY_OFFSET					0 								    // offset between the M55 memory addr and M4 - when M4 uses M55 addr
	#define IPC_REGULAR_TRIGGER		 			IPC_TRIGGER_M55_REGULAR_0
	#define IPC_URGENT_TRIGGER					IPC_TRIGGER_M55_URGENT_0
	#define IPC_GENERIC_REG_OFFSET_SELF			GLOBAL_SW_GENERIC2_OFFSET
	#define IPC_GENERIC_REG_OFFSET_OTHER		GLOBAL_SW_GENERIC1_OFFSET
	#define IPC_REGULAR_TRIGGERn				IPC_M55_TRIGGER_0n
	#define IPC_URGENT_TRIGGERn					IPC_M55_TRIGGER_4n
	#define IPC_REGULAR_TRIGGER_LX7n			IPC_LX7_TRIGGER_0n
	#define IPC_URGENT_TRIGGER_LX7n				IPC_LX7_TRIGGER_4n
#endif

#define IPC_GENERIC_REG_OFFSET_LX7				GLOBAL_SW_GENERIC3_OFFSET

#define IPC_REG_SIZE							sizeof(int32_t)

#define IPC_TRIGGER_REG_POS						LP_PROC_TRIGGER0_M55__M4_EVENT0_POS
#define IPC_TRIGGER_REG_WIDTH					LP_PROC_TRIGGER0_M55__M4_EVENT0_WIDTH

#define IPC_NUM_OF_INTERRUPTS_PER_PRIO			4
#define IPC_NUM_OF_INTERRUPTS_PER_CORE			8

#define IPC_REGULAR_TRIGGER_NUMBER				0		// defines the regular message id relative to the core
#define IPC_URGENT_TRIGGER_NUMBER				4		// defines the urgent message id relative to the core
#define IPC_REGULAR_TRIGGER_NUMBER_LX7			8
#define IPC_URGENT_TRIGGER_NUMBER_LX7			12


typedef enum ipc_tigger_stat
{
	ipc_trigger_stat_clear,
	ipc_trigger_stat_set
} en_ipc_tigger_stat;
/**********************************  Macros  *****************************************/

#define IPC_TRIGGER_ADDR_SEND(trig_num)			(IPC_INTERRUPT_BASE_ADDR_SEND + (IPC_REG_SIZE * trig_num))
#define IPC_TRIGGER_ADDR_RECEIVE(trig_num)		(IPC_INTERRUPT_BASE_ADDR_RECEIVE + (IPC_REG_SIZE * trig_num))

#define IPC_IS_MB_AVAILABLE(status_val, mb_idx)	((status_val >> mb_idx) & 1)
#define IPC_EVENT_PRIO_TO_NUMBER(prio)			(prio == ipc_msg_prio_regular) ? (IPC_REGULAR_TRIGGER_NUMBER) : (IPC_URGENT_TRIGGER_NUMBER)
#define IPC_EVENT_NUMBER_TO_PRIO(num)			(num < IPC_NUM_OF_INTERRUPTS_PER_PRIO) ? (ipc_msg_prio_regular) : (ipc_msg_prio_urgent)

#define IPC_CLEAR_TRIGGER_PRIO(prio)			ipc_clear_trigger(IPC_EVENT_PRIO_TO_NUMBER(prio))					// clears a trigger by type
#define IPC_SET_TRIGGER_PRIO(prio)				ipc_set_trigger(IPC_EVENT_PRIO_TO_NUMBER(prio))						// sets a trigger by type
#define IPC_CLEAR_TRIGGER_NUM(num)				ipc_clear_trigger(num) 							 					// clears a trigger by number
#define IPC_SET_TRIGGER_NUM(num)				ipc_set_trigger(num)												// sets a trigger by trigger number
#define IPC_SET_TRIGGER_LX7_PRIO(prio)			ipc_set_trigger(IPC_EVENT_PRIO_TO_NUMBER(prio) + IPC_NUM_OF_INTERRUPTS_PER_CORE)
#define IPC_CLEAR_TRIGGER_LX7_PRIO(prio)		ipc_clear_trigger(IPC_EVENT_PRIO_TO_NUMBER(prio) + IPC_NUM_OF_INTERRUPTS_PER_CORE)

#define IPC_SET_STATUS_BIT(x)					hw_reg_write_field(IPC_STATUS_REG_BASE + IPC_STATUS_REG_OFFSET, x, IPC_STATUS_REG_FIELD_WIDTH, IPC_STATUS_AVAILABLE)
#define IPC_CLEAR_STATUS_BIT(x)					hw_reg_write_field(IPC_STATUS_REG_BASE + IPC_STATUS_REG_OFFSET, x, IPC_STATUS_REG_FIELD_WIDTH, IPC_STATUS_UNAVAILABLE)
#define IPC_SET_TRIGGER(x)						hw_reg_write_field(IPC_TRIGGER_ADDR_SEND(x), IPC_TRIGGER_REG_POS, IPC_TRIGGER_REG_WIDTH, ipc_trigger_stat_set)
#define IPC_CLEAR_TRIGGER(x)					hw_reg_write_field(IPC_TRIGGER_ADDR_RECEIVE(x), IPC_TRIGGER_REG_POS, IPC_TRIGGER_REG_WIDTH, ipc_trigger_stat_clear)

#define GET_LOCAL_MEM_ADDR(x)					(x + IPC_MEMORY_OFFSET)

/**********************************  Structs *****************************************/

typedef struct ipc_rx_mb_table
{
	t_mailbox_st	*regular_other;
	t_mailbox_st	*urgent_other;
	t_mailbox_st	*regular_lx7;
	t_mailbox_st	*urgent_lx7;
} st_ipc_rx_mb_table;


typedef void (*ipc_irq_func)(uint32_t trigg_num);

/// holds all parameters of the IPC
typedef struct IPC_params
{
	ipc_irq_func irq_func;
	st_ipc_mb receive_mb;
	st_ipc_mb send_mb;
#if IPC_SELF_CORE == SR100_CORE_CM4_FP
	st_ipc_mb receive_lx7_mb;
	st_ipc_mb send_lx7_mb;				    //only for M4 communication with lx7
#endif
} st_ipc_params;

/// structure for a data read from a IPC mailbox
typedef struct ipc_mb_msg
{
	t_st_mb_msg_header header;
	st_ipc_msg data;
} st_ipc_mb_msg;

/*******************************  Exported vars *****************************************/
extern st_ipc_params ipc_params;

/*********************************  Functions *******************************************/
/**
 * @brief  functions to set / clear a trigger by its number
 */
void ipc_set_trigger(uint8_t trigger_num);
void ipc_clear_trigger(uint8_t trigger_num);

/**
 * @brief		If available, saves mailbox's pointers of other cores to ipc_param structure
 */
void ipc_get_mb_pointers(void);

/**
 * @brief default ISR function for the IPC - wakes the relevant task (urgent / regular) according
 */
ISR_CODE void ipc_default_isr(uint32_t trigger_num);

#endif  // _IPC_INTERNAL_H
