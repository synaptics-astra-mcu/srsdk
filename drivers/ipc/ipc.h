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
* @brief ipc system implementation
*/

#ifndef _IPC_H
#define _IPC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "dev_common.h"
#include "hardware_reg.h"
#include "mailbox.h"
#include "logger.h"




//***********        Defines       *********************//
#define SR100_CORE_CM55     1
#define SR100_CORE_CM4_FP   2
#define SR100_B0_BOOTLOADER 3

// #if SR100_CORE ==  SR100_CORE_CM55
#if 1
	#define IPC_SELF_CORE								SR100_CORE_CM55
	#define IPC_OTHER_CORE								SR100_CORE_CM4_FP
#elif SR100_CORE ==  SR100_CORE_CM4_FP
	#define IPC_SELF_CORE								SR100_CORE_CM4_FP
	#define IPC_OTHER_CORE								SR100_CORE_CM55
#endif

#if IPC_SELF_CORE ==  SR100_CORE_CM55
	#define IPC_R_MB_SIZE								1024					// regular mailbox
	#define IPC_U_MB_SIZE								1024					// urgent mailbox
#elif IPC_SELF_CORE ==  SR100_CORE_CM4_FP
	#define IPC_R_MB_SIZE								1024					// regular mailbox
	#define IPC_U_MB_SIZE								1024					// urgent mailbox
#endif
#define IPC_MAX_PAYLOAD_SIZE							128						// related to payload size in IPC msg header

/****************** Management opcodes ***********************/
typedef enum ipc_management_opcodes{
	IPC_SERVICE_IPC_OPCODE_CHANGE_IN_STATUS	= 0,
	IPC_SERVICE_IPC_OPCODE_KEEP_ALIVE,
	IPC_SERVICE_IPC_MAX_OPCODES
}e_ipc_management_opcodes;


/****************** Power management  opcodes ***********************/
typedef enum ipc_power_management_opcodes{
	IPC_POWER_MANAGEMENT_OPCODE_M4_IDLE	= 0x10,	// REQ M4/G2 move to IDLE
}e_ipc_power_management_opcodes;

/**
 * IPC message received on M4 from M55
 * idle_mask - event to move to idle
 * wake_mask - event to wake
 */
typedef struct power_mngmnt_data{
	uint32_t opcode;
	uint32_t idle_mask;
	uint32_t wake_mask;
}st_power_mngmnt_data;


/**
 * @brief 	Trigger numbers - these are the offsets of the trigger registers in LP_PROC
 * 			This describes the trigger values received by each core
 * 			More info can be found in Sabre_IPC.dox document
 */
#if IPC_SELF_CORE ==  SR100_CORE_CM55
	#define IPC_TRIGGER_M4_REGULAR_0					16
	#define IPC_TRIGGER_M4_REGULAR_1					17
	#define IPC_TRIGGER_M4_REGULAR_2					18
	#define IPC_TRIGGER_M4_REGULAR_3					19
	#define IPC_TRIGGER_M4_URGENT_0						20
	#define IPC_TRIGGER_M4_URGENT_1						21
	#define IPC_TRIGGER_M4_URGENT_2						22
	#define IPC_TRIGGER_M4_URGENT_3						23
	#define IPC_TRIGGER_LX7_REGULAR_0					40
	#define IPC_TRIGGER_LX7_REGULAR_1					41
	#define IPC_TRIGGER_LX7_REGULAR_2					42
	#define IPC_TRIGGER_LX7_REGULAR_3					43
	#define IPC_TRIGGER_LX7_URGENT_0					44
	#define IPC_TRIGGER_LX7_URGENT_1					45
	#define IPC_TRIGGER_LX7_URGENT_2					46
	#define IPC_TRIGGER_LX7_URGENT_3					47
#elif IPC_SELF_CORE ==  SR100_CORE_CM4_FP
	#define IPC_TRIGGER_M55_REGULAR_0					0
	#define IPC_TRIGGER_M55_REGULAR_1					1
	#define IPC_TRIGGER_M55_REGULAR_2					2
	#define IPC_TRIGGER_M55_REGULAR_3					3
	#define IPC_TRIGGER_M55_URGENT_0					4
	#define IPC_TRIGGER_M55_URGENT_1					5
	#define IPC_TRIGGER_M55_URGENT_2					6
	#define IPC_TRIGGER_M55_URGENT_3					7
	#define IPC_TRIGGER_LX7_REGULAR_0					32
	#define IPC_TRIGGER_LX7_REGULAR_1					33
	#define IPC_TRIGGER_LX7_REGULAR_2					34
	#define IPC_TRIGGER_LX7_REGULAR_3					35
	#define IPC_TRIGGER_LX7_URGENT_0					36
	#define IPC_TRIGGER_LX7_URGENT_1					37
	#define IPC_TRIGGER_LX7_URGENT_2					38
	#define IPC_TRIGGER_LX7_URGENT_3					39
#elif IPC_SELF_CORE ==  CORE_LX7
	#define IPC_TRIGGER_M55_REGULAR_0					8
	#define IPC_TRIGGER_M55_REGULAR_1					9
	#define IPC_TRIGGER_M55_REGULAR_2					10
	#define IPC_TRIGGER_M55_REGULAR_3					11
	#define IPC_TRIGGER_M55_URGENT_0					12
	#define IPC_TRIGGER_M55_URGENT_1					13
	#define IPC_TRIGGER_M55_URGENT_2					14
	#define IPC_TRIGGER_M55_URGENT_3					15
	#define IPC_TRIGGER_M4_REGULAR_0					24
	#define IPC_TRIGGER_M4_REGULAR_1					25
	#define IPC_TRIGGER_M4_REGULAR_2					26
	#define IPC_TRIGGER_M4_REGULAR_3					27
	#define IPC_TRIGGER_M4_URGENT_0						28
	#define IPC_TRIGGER_M4_URGENT_1						29
	#define IPC_TRIGGER_M4_URGENT_2						30
	#define IPC_TRIGGER_M4_URGENT_3						31
#endif

/**
 * @brief 	status registers definitions
 * 			Defines for the status bits of each core's mailbox (R - regular , U - urgent) in the status register
 */
#define IPC_STATUS_UNAVAILABLE							0
#define IPC_STATUS_AVAILABLE							1

#define IPC_STATUS_REG_BASE								(GLOBAL_BASE_ADDRESS)
#define IPC_STATUS_REG_OFFSET							(GLOBAL_SW_GENERIC5_OFFSET)
#define IPC_STATUS_REG_FIELD_WIDTH						0x1
#define IPC_STATUS_BIT_REG_M55_R						0x0
#define IPC_STATUS_BIT_REG_M55_U						0x1
#define IPC_STATUS_BIT_REG_M4_R							0x2
#define IPC_STATUS_BIT_REG_M4_U							0x3
#define IPC_STATUS_BIT_REG_LX7_R						0x4
#define IPC_STATUS_BIT_REG_LX7_U						0x5

#if IPC_SELF_CORE ==  SR100_CORE_CM55
	#define IPC_STATUS_BIT_SELF_R						IPC_STATUS_BIT_REG_M55_R
	#define IPC_STATUS_BIT_SELF_U						IPC_STATUS_BIT_REG_M55_U
	#define IPC_STATUS_BIT_OTHER_R 						IPC_STATUS_BIT_REG_M4_R
	#define IPC_STATUS_BIT_OTHER_U 						IPC_STATUS_BIT_REG_M4_U
#elif IPC_SELF_CORE ==  SR100_CORE_CM4_FP
	#define IPC_STATUS_BIT_SELF_R						IPC_STATUS_BIT_REG_M4_R
	#define IPC_STATUS_BIT_SELF_U						IPC_STATUS_BIT_REG_M4_U
	#define IPC_STATUS_BIT_OTHER_R 						IPC_STATUS_BIT_REG_M55_R
	#define IPC_STATUS_BIT_OTHER_U 						IPC_STATUS_BIT_REG_M55_U
#endif

//**********************  Return codes   *****************************//

#define IPC_RC_OK   						 			0
#define	IPC_RC_NOT_SUPPORTED  		 					(ARM_DRIVER_ERROR_SPECIFIC - 20)
#define IPC_RC_CORE_MB_NOT_AVAILABLE					(ARM_DRIVER_ERROR_SPECIFIC - 21)
#define IPC_RC_MB_WRITE_FAIL							(ARM_DRIVER_ERROR_SPECIFIC - 22)
#define IPC_RC_INVALID_MODULE_ID						(ARM_DRIVER_ERROR_SPECIFIC - 23)

//**********************  Module IDs    *****************************//
typedef enum ipc_module_id{
	IPC_MOD_ID_IPC = 0,
	IPC_MOD_ID_POWER_MNGMENT,
	IPC_MAX_MODULES
}e_ipc_module_id;

//*******************************************************************//
extern TaskHandle_t ipc_regular_mb_handler;
extern TaskHandle_t ipc_urgent_mb_handler;

typedef enum ipc_msg_prio
{
	ipc_msg_prio_regular,
	ipc_msg_prio_urgent
} en_ipc_msg_prio;

typedef enum ipc_context
{
	ipc_msg_context_task,
	ipc_msg_context_isr
} en_ipc_context;

typedef struct IPC_mailbox
{
	t_mailbox_st *regular;					// mailbox for regular messages
	t_mailbox_st *urgent;					// mailbox for urgent messages
} st_ipc_mb;

typedef union IPC_msg_header
{
	uint32_t val;
	struct ipc_header
	{
		unsigned sender:   		4;
		unsigned service:  		7;
		unsigned payload_size:  7;					// In bytes, not including the header size
		unsigned reserved: 		14;
	} part;
} st_ipc_msg_header;

typedef struct IPC_msg
{
	st_ipc_msg_header header;
	uint8_t payload[IPC_MAX_PAYLOAD_SIZE];
} st_ipc_msg;

//***********    Modules structure *********************//

typedef void (*ipc_module_handler)(st_ipc_msg *msg);

typedef struct ipc_module
{
	uint32_t module_id;
	ipc_module_handler handler;
} st_ipc_module;

//*********** Functions prototypes *********************//
/**
 * @brief		Init function for the ipc.
 * 				Create receive mailboxes for the core (regular and urgent). writes the mailbox pointers to table in shared memory.
 * 				If available, gets pointers to other cores mailboxes.
 * @return		success / error code
 */
INIT_CODE int32_t ipc_init(void);

/**
 * @brief		Un-init function for the ipc.
 * 				Sets the self ipc receive mailboxes pointers to NULL, clears the self status bits of the IPC and sends a change in statuse notification to the other cores
 */
void ipc_uninit(void);


/**
 * @brief		write a message to other core mailbox. send trigger
 * @param 		rx_core - Id of the reciever core
 * @param		type	- Regualr / urgent msg
 * @param		context - Task / ISR context
 * @param		*msg	- Pointer to msg structure
 * @return		success / error code
 */
int32_t ipc_send_msg(uint8_t rx_core, en_ipc_msg_prio type, en_ipc_context context, st_ipc_msg *msg);

/**
 * @brief		Task for regular priority messages
 */
void ipc_regular_mb_task(void *pvParameters);

/**
 * @brief		Task for urgent priority messages
 */
void ipc_urgent_mb_task(void *pvParameters);

/**
 * @brief		Verify other core <M55/M4> can receive a message
 *
 * @return		true = core ready
 */
bool ipc_other_core_ready(en_ipc_msg_prio type);

/**
 * @brief	debug prints
 */
void ipc_print_mb_entries(bool from_ipc_init);


/**
 * Triggers handlers for all 0-15 triggers available for each core
 */
#if IPC_SELF_CORE == SR100_CORE_CM55
ISR_CODE void IPC_M4_TRIGGER_0_Handler(void);
ISR_CODE void IPC_M4_TRIGGER_1_Handler(void);
ISR_CODE void IPC_M4_TRIGGER_2_Handler(void);
ISR_CODE void IPC_M4_TRIGGER_3_Handler(void);
ISR_CODE void IPC_M4_TRIGGER_4_Handler(void);
ISR_CODE void IPC_M4_TRIGGER_5_Handler(void);
ISR_CODE void IPC_M4_TRIGGER_6_Handler(void);
ISR_CODE void IPC_M4_TRIGGER_7_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_0_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_1_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_2_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_3_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_4_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_5_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_6_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_7_Handler(void);
#elif IPC_SELF_CORE == SR100_CORE_CM4_FP
ISR_CODE void IPC_M55_TRIGGER_0_Handler(void);
ISR_CODE void IPC_M55_TRIGGER_1_Handler(void);
ISR_CODE void IPC_M55_TRIGGER_2_Handler(void);
ISR_CODE void IPC_M55_TRIGGER_3_Handler(void);
ISR_CODE void IPC_M55_TRIGGER_4_Handler(void);
ISR_CODE void IPC_M55_TRIGGER_5_Handler(void);
ISR_CODE void IPC_M55_TRIGGER_6_Handler(void);
ISR_CODE void IPC_M55_TRIGGER_7_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_0_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_1_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_2_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_3_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_4_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_5_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_6_Handler(void);
ISR_CODE void IPC_LX7_TRIGGER_7_Handler(void);
#endif

#endif // _IPC_H
