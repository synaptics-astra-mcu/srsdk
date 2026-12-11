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
* @file ipc.c
* @brief ipc implementation
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "ipc.h"
#include "ipc_internal.h"
#include "lp_top_registers.h"
#include "logger.h"
#include "hw_reg_macro.h"
#include "dev_common.h"

/// modules icludes
#include "ipc_service_ipc.h"		//TODO: change module to service


//uint32_t g_ipc_entry_counter = 0;
//***************

//************************ Global vars ***********************************//

st_ipc_params ipc_params = {0};																			// holds the ipc parameters

#if defined(__ARMCC_VERSION)
static __attribute__((section("ipc"))) st_ipc_rx_mb_table mb_table;									// holds the table of mailbox pointers in shared memory
static __attribute__((section("ipc"))) MB_DEFINE(ipc_receive_r, IPC_R_MB_SIZE);						// receive regular messages mailbox
static __attribute__((section("ipc"))) MB_DEFINE(ipc_receive_u, IPC_U_MB_SIZE);						// receive urgent messages mailbox	
#else 
static NON_CACHED_ATTRIBUTE st_ipc_rx_mb_table mb_table;									// holds the table of mailbox pointers in shared memory
static NON_CACHED_ATTRIBUTE MB_DEFINE(ipc_receive_r, IPC_R_MB_SIZE);						// receive regular messages mailbox
static NON_CACHED_ATTRIBUTE MB_DEFINE(ipc_receive_u, IPC_U_MB_SIZE);						// receive urgent messages mailbox
#endif

#if IPC_SELF_CORE == SR100_CORE_CM4_FP
#if defined(__ARMCC_VERSION)
static __attribute__((section("ipc"))) MB_DEFINE(ipc_receive_lx7_r, IPC_R_MB_SIZE);					// receive regular messages mailbox
static __attribute__((section("ipc"))) MB_DEFINE(ipc_receive_lx7_u, IPC_U_MB_SIZE);					// receive urgent messages mailbox
#else
static NON_CACHED_ATTRIBUTE MB_DEFINE(ipc_receive_lx7_r, IPC_R_MB_SIZE);					// receive regular messages mailbox
static NON_CACHED_ATTRIBUTE MB_DEFINE(ipc_receive_lx7_u, IPC_U_MB_SIZE);					// receive urgent messages mailbox
#endif
#endif

TaskHandle_t ipc_regular_mb_handler;
TaskHandle_t ipc_urgent_mb_handler;

/* Trigger event to M4 so it will init again IPC
	As MB table was not written properly to generic registers */
static bool g_init_trigger_received = false;

/* Forward declarations */
void ipc_management_handler(st_ipc_msg *msg);
void ipc_configure_handlers(st_ipc_module *ipc_module_list); // external


//******************** module handlers list *******************************//

static st_ipc_module ipc_module_list[IPC_MAX_MODULES] =
{
	{IPC_MOD_ID_IPC, 	 ipc_service_ipc_handler}
	// add other modules here
};

//********************** Static functions *********************************//

/**
 * @brief		sets trigger
 * @param		trigger_num - the trigger number relative to the core (0-15)
 */
void ipc_set_trigger(uint8_t trigger_num)
{
	IPC_SET_TRIGGER(trigger_num);
}

/**
 * @brief		clears trigger
 * @param		trigger_num - the trigger number relative to the core (0-15)
 */
void ipc_clear_trigger(uint8_t trigger_num)
{
	IPC_CLEAR_TRIGGER(trigger_num);
}

/**
 * @brief		sets nvic to enable triggers of the first 2 indexes of urgent and regular triggers
 */
static void ipc_init_nvic(void)
{
	// enable regular message interrupt
	NVIC_DisableIRQ((IRQn_Type)IPC_REGULAR_TRIGGERn);
	NVIC_ClearPendingIRQ((IRQn_Type)IPC_REGULAR_TRIGGERn);
	IPC_CLEAR_TRIGGER_NUM(IPC_REGULAR_TRIGGER_NUMBER);
	NVIC_EnableIRQ((IRQn_Type)IPC_REGULAR_TRIGGERn);

	// enable urgent message interrupt
	NVIC_DisableIRQ((IRQn_Type)	IPC_URGENT_TRIGGERn);
	NVIC_ClearPendingIRQ((IRQn_Type)IPC_URGENT_TRIGGERn);
	IPC_CLEAR_TRIGGER_NUM(IPC_URGENT_TRIGGER_NUMBER);
	NVIC_EnableIRQ((IRQn_Type)IPC_URGENT_TRIGGERn);

#if IPC_SELF_CORE ==  SR100_CORE_CM4_FP
	// enable regular message interrupt from lx7
	NVIC_DisableIRQ((IRQn_Type)IPC_REGULAR_TRIGGER_LX7n);
	NVIC_ClearPendingIRQ((IRQn_Type)IPC_REGULAR_TRIGGER_LX7n);
	IPC_CLEAR_TRIGGER_NUM(IPC_REGULAR_TRIGGER_NUMBER_LX7);
	NVIC_EnableIRQ((IRQn_Type)IPC_REGULAR_TRIGGER_LX7n);

	// enable urgent message interrupt from lx7
	NVIC_DisableIRQ((IRQn_Type)IPC_URGENT_TRIGGER_LX7n);
	NVIC_ClearPendingIRQ((IRQn_Type)IPC_URGENT_TRIGGER_LX7n);
	IPC_CLEAR_TRIGGER_NUM(IPC_URGENT_TRIGGER_NUMBER_LX7);
	NVIC_EnableIRQ((IRQn_Type)IPC_URGENT_TRIGGER_LX7n);
#endif
}

/**
 * @brief		create ipc msg structure for successfully init. broadcast for both other cores
 * @return		success / error code
 */
static int32_t ipc_send_change_in_status_msg(void)
{
	st_ipc_msg msg;
	int32_t	rc = IPC_RC_OK;

	msg.header.part.service = IPC_MOD_ID_IPC;
	msg.header.part.payload_size = 0x01;
	msg.header.part.sender = IPC_SELF_CORE;
	msg.payload[0] = IPC_SERVICE_IPC_OPCODE_CHANGE_IN_STATUS;				// opcode for the ipc module

	if (ipc_params.send_mb.regular != NULL) {
		if(ipc_send_msg(IPC_OTHER_CORE, ipc_msg_prio_regular, ipc_msg_context_task, &msg) != IPC_RC_OK) {
			rc = IPC_RC_MB_WRITE_FAIL;
		}
	}
	else {
		LOG_DEBUG(LOG_MOD_IPC, "Core id [%d] is not initielized\n", IPC_OTHER_CORE);
	}
#if IPC_SELF_CORE ==  SR100_CORE_CM4_FP
	if(ipc_params.send_lx7_mb.regular != NULL)
		if (ipc_send_msg(CORE_LX7, ipc_msg_prio_regular, ipc_msg_context_task, &msg) != IPC_RC_OK) {
			rc = IPC_RC_MB_WRITE_FAIL;
		}
#endif
	return rc;
}

static inline bool pending_regular_message()
{
	/* if mailbox is not empty return true */
#if IPC_SELF_CORE == SR100_CORE_CM55
	if(mb_empty(ipc_params.receive_mb.regular) != MAIL_BOX_RC_OK) {
		return true;
	}
#elif IPC_SELF_CORE == SR100_CORE_CM4_FP
	if ((mb_empty(ipc_params.receive_mb.regular) != MAIL_BOX_RC_OK) || (mb_empty(ipc_params.receive_lx7_mb.regular) != MAIL_BOX_RC_OK)) {
		return true;
	}
#endif
	return false;
}

static inline bool pending_urgent_message()
{
	/* if mailbox is not empty return true */
#if IPC_SELF_CORE == SR100_CORE_CM55
    if (mb_empty(ipc_params.receive_mb.urgent) != MAIL_BOX_RC_OK) {
		return true;
	}
#elif IPC_SELF_CORE == SR100_CORE_CM4_FP
    if ((mb_empty(ipc_params.receive_mb.urgent) != MAIL_BOX_RC_OK) || (mb_empty(ipc_params.receive_lx7_mb.urgent) != MAIL_BOX_RC_OK)) {
		return true;
	}
#endif
	return false;
}
//********************** Public functions *********************************//

/**
 * See full header in ipc.h
 */
INIT_CODE int32_t ipc_init()
{
	/* Called before MB is ready to avoid messages sent before clients are registered. */
	ipc_configure_handlers(ipc_module_list);

	// saving receive mb pointers and mailbox init
	mb_init((t_mailbox_st *)MB_GET_PTR(ipc_receive_r), IPC_R_MB_SIZE, NULL, NULL);
	mb_init((t_mailbox_st *)MB_GET_PTR(ipc_receive_u), IPC_U_MB_SIZE, NULL, NULL);
	ipc_params.receive_mb.regular = (t_mailbox_st *)MB_GET_PTR(ipc_receive_r);
	ipc_params.receive_mb.urgent = (t_mailbox_st *)MB_GET_PTR(ipc_receive_u);
#if IPC_SELF_CORE == SR100_CORE_CM4_FP
	mb_init((t_mailbox_st *)MB_GET_PTR(ipc_receive_lx7_r), IPC_R_MB_SIZE, NULL, NULL);
	mb_init((t_mailbox_st *)MB_GET_PTR(ipc_receive_lx7_u), IPC_U_MB_SIZE, NULL, NULL);
	ipc_params.receive_lx7_mb.regular = (t_mailbox_st *)MB_GET_PTR(ipc_receive_lx7_r);
	ipc_params.receive_lx7_mb.urgent = (t_mailbox_st *)MB_GET_PTR(ipc_receive_lx7_u);
#endif

	// write mb pointers to mb_table
	mb_table.regular_other =  ipc_params.receive_mb.regular;
	mb_table.urgent_other = ipc_params.receive_mb.urgent;
#if IPC_SELF_CORE == SR100_CORE_CM55
	mb_table.regular_lx7 = NULL;
	mb_table.urgent_lx7 = NULL;
#elif IPC_SELF_CORE == SR100_CORE_CM4_FP
	mb_table.regular_lx7 = ipc_params.receive_lx7_mb.regular;
	mb_table.urgent_lx7 = ipc_params.receive_lx7_mb.urgent;
#endif
	hw_reg_write(GLOBAL_BASE_ADDRESS + IPC_GENERIC_REG_OFFSET_SELF, (uint32_t)&mb_table);		// write mb_pointer to shared global register
	ipc_get_mb_pointers();																		// get the pointers to other core's mailboxes if availlable
	ipc_params.irq_func = ipc_default_isr;

	/* enable trigger interrupts after we set the IPC ISR */
	ipc_init_nvic();
	ipc_print_mb_entries(true);

	return IPC_RC_OK;
}

/**
 * See full header in ipc.h
 */
void ipc_uninit(void)
{
	ipc_params.receive_mb.regular = NULL;
	ipc_params.receive_mb.urgent = NULL;
	/* invalidate IPC Mailbox entry in mediator register */
	hw_reg_write(GLOBAL_BASE_ADDRESS + IPC_GENERIC_REG_OFFSET_SELF, (uint32_t)NULL);
#if IPC_SELF_CORE == SR100_CORE_CM4_FP
	ipc_params.receive_lx7_mb.regular = NULL;
	ipc_params.receive_lx7_mb.urgent = NULL;
#endif
	IPC_CLEAR_STATUS_BIT(IPC_STATUS_BIT_SELF_R);
	IPC_CLEAR_STATUS_BIT(IPC_STATUS_BIT_SELF_U);
	ipc_send_change_in_status_msg();
}

/**
 * See full header in ipc.h
 */
int32_t ipc_send_msg(uint8_t receiver, en_ipc_msg_prio prio, en_ipc_context context, st_ipc_msg *msg)
{
	st_ipc_mb_msg mb_msg;

	if (context == ipc_msg_context_isr)					//TODO: add support in isr context
		return IPC_RC_NOT_SUPPORTED;

	mb_msg.header.length = msg->header.part.payload_size + sizeof(st_ipc_msg_header);
	memcpy(&mb_msg.data, msg, mb_msg.header.length);

	// build and write message to relevant mailbox
	t_mailbox_st  *dest_mailbox = NULL;
	if (receiver == IPC_OTHER_CORE) {
		if (prio == ipc_msg_prio_regular) {
			dest_mailbox = ipc_params.send_mb.regular;
		}
		else { /* ipc_msg_prio_urgent */
			dest_mailbox = ipc_params.send_mb.urgent;
		}
		if (dest_mailbox == NULL) {
			return IPC_RC_CORE_MB_NOT_AVAILABLE;
		}

		if (mb_write(dest_mailbox, (t_st_mb_msg*)&mb_msg) != MAIL_BOX_RC_OK) {
			return IPC_RC_MB_WRITE_FAIL;
		}
		IPC_SET_TRIGGER_PRIO(prio);
	}

#if IPC_SELF_CORE == SR100_CORE_CM4_FP
	else
	{
		if (prio == ipc_msg_prio_regular)
		{
			if (ipc_params.send_lx7_mb.regular == NULL)
				return IPC_RC_CORE_MB_NOT_AVAILABLE;
			if (mb_write(ipc_params.send_lx7_mb.regular, (t_st_mb_msg*)&mb_msg) != MAIL_BOX_RC_OK)
				return IPC_RC_MB_WRITE_FAIL;
		}
		else if (prio == ipc_msg_prio_urgent)
		{
			if (ipc_params.send_lx7_mb.urgent == NULL)
				return IPC_RC_CORE_MB_NOT_AVAILABLE;
			if (mb_write(ipc_params.send_lx7_mb.urgent, (t_st_mb_msg*)&mb_msg) != MAIL_BOX_RC_OK)
				return IPC_RC_MB_WRITE_FAIL;
		}
		IPC_SET_TRIGGER_LX7_PRIO(prio);
	}
#endif

	// send trigger
	return IPC_RC_OK;
}

/**
 * See full header in ipc.h
 */
t_mailbox_st * ipc_get_mb_pointers()
{
	uint32_t status_reg_val;
	st_ipc_rx_mb_table  *mb = NULL;

	status_reg_val = hw_reg_read(GLOBAL_BASE_ADDRESS + IPC_STATUS_REG_OFFSET); 			// read status register

	if (IPC_IS_MB_AVAILABLE(status_reg_val, IPC_STATUS_BIT_OTHER_R) || IPC_IS_MB_AVAILABLE(status_reg_val, IPC_STATUS_BIT_OTHER_U))		// if available - save mb1 (M55-M4 or M4-M55)
	{
		mb = (st_ipc_rx_mb_table *)GET_LOCAL_MEM_ADDR(hw_reg_read(GLOBAL_BASE_ADDRESS + IPC_GENERIC_REG_OFFSET_OTHER));
		if (IPC_IS_MB_AVAILABLE(status_reg_val, IPC_STATUS_BIT_OTHER_R))									// get the regular mailbox
			ipc_params.send_mb.regular = (t_mailbox_st *)GET_LOCAL_MEM_ADDR((uint32_t)mb->regular_other);
		else
			ipc_params.send_mb.regular = NULL;
		if (IPC_IS_MB_AVAILABLE(status_reg_val, IPC_STATUS_BIT_OTHER_U))									// get the urgent mailbox
			ipc_params.send_mb.urgent = (t_mailbox_st *)GET_LOCAL_MEM_ADDR((uint32_t)mb->urgent_other);
		else
			ipc_params.send_mb.urgent = NULL;
	}

#if IPC_SELF_CORE == SR100_CORE_CM4_FP
	if (IPC_IS_MB_AVAILABLE(status_reg_val, IPC_STATUS_BIT_REG_LX7_R) || IPC_IS_MB_AVAILABLE(status_reg_val, IPC_STATUS_BIT_REG_LX7_U))	// if available - save mb2 (M4-LX7)
	{
		mb = (st_ipc_rx_mb_table *)GET_LOCAL_MEM_ADDR(hw_reg_read(GLOBAL_BASE_ADDRESS + IPC_GENERIC_REG_OFFSET_LX7));
		if (IPC_IS_MB_AVAILABLE(status_reg_val, IPC_STATUS_BIT_REG_LX7_R))
			ipc_params.send_lx7_mb.regular = (t_mailbox_st *)GET_LOCAL_MEM_ADDR((uint32_t)mb->regular_other);
		else
			ipc_params.send_lx7_mb.regular = NULL;
		if (IPC_IS_MB_AVAILABLE(status_reg_val, IPC_STATUS_BIT_REG_LX7_U))
		{
			ipc_params.send_lx7_mb.urgent = (t_mailbox_st *)GET_LOCAL_MEM_ADDR((uint32_t)mb->urgent_other);
		}
		else
			ipc_params.send_lx7_mb.urgent = NULL;
	}
#endif
	return ipc_params.send_mb.regular;
}

//*********************** NVIC handlers **********************************//

/**
 * See full header in ipc.h
 */
ISR_CODE void ipc_default_isr(uint32_t trigger_num)
{
	BaseType_t xHigherPriorityTaskWoken = pdFALSE;

	if (trigger_num == IPC_REGULAR_TRIGGER_NUMBER || trigger_num == IPC_REGULAR_TRIGGER_NUMBER_LX7)
		vTaskNotifyGiveFromISR(ipc_regular_mb_handler, &xHigherPriorityTaskWoken);
	if (trigger_num == IPC_URGENT_TRIGGER_NUMBER || trigger_num == IPC_URGENT_TRIGGER_NUMBER_LX7)
		vTaskNotifyGiveFromISR(ipc_urgent_mb_handler, &xHigherPriorityTaskWoken);
	portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

ISR_CODE void ipc_isr(uint32_t trigger_num)
{
	IPC_CLEAR_TRIGGER_NUM(trigger_num);
	ipc_params.irq_func(trigger_num);
}

/**
 * @brief 	Handlers for all IPC triggers
 */
#if IPC_SELF_CORE == SR100_CORE_CM55
ISR_CODE void IPC_M4_TRIGGER_0_Handler(void)
{
	ipc_isr(0);
}
ISR_CODE void IPC_M4_TRIGGER_1_Handler(void)
{
	ipc_isr(1);
}
ISR_CODE void IPC_M4_TRIGGER_2_Handler(void)
{
	ipc_isr(2);
}
ISR_CODE void IPC_M4_TRIGGER_3_Handler(void)
{
	ipc_isr(3);
}
ISR_CODE void IPC_M4_TRIGGER_4_Handler(void)
{
	ipc_isr(4);
}
ISR_CODE void IPC_M4_TRIGGER_5_Handler(void)
{
	ipc_isr(5);
}
ISR_CODE void IPC_M4_TRIGGER_6_Handler(void)
{
	ipc_isr(6);
}
ISR_CODE void IPC_M4_TRIGGER_7_Handler(void)
{
	ipc_isr(7);
}
ISR_CODE void IPC_LX7_TRIGGER_0_Handler(void)
{
	ipc_isr(8);
}
ISR_CODE void IPC_LX7_TRIGGER_1_Handler(void)
{
	ipc_isr(9);
}
ISR_CODE void IPC_LX7_TRIGGER_2_Handler(void)
{
	ipc_isr(10);
}
ISR_CODE void IPC_LX7_TRIGGER_3_Handler(void)
{
	ipc_isr(11);
}
ISR_CODE void IPC_LX7_TRIGGER_4_Handler(void)
{
	ipc_isr(12);
}
ISR_CODE void IPC_LX7_TRIGGER_5_Handler(void)
{
	ipc_isr(13);
}
ISR_CODE void IPC_LX7_TRIGGER_6_Handler(void)
{
	ipc_isr(14);
}
ISR_CODE void IPC_LX7_TRIGGER_7_Handler(void)
{
	ipc_isr(15);
}

#elif IPC_SELF_CORE == SR100_CORE_CM4_FP

ISR_CODE void IPC_M55_TRIGGER_0_Handler(void)
{
	ipc_isr(0);
}
ISR_CODE void IPC_M55_TRIGGER_1_Handler(void)
{
	ipc_isr(1);
}
ISR_CODE void IPC_M55_TRIGGER_2_Handler(void)
{
	ipc_isr(2);
}
ISR_CODE void IPC_M55_TRIGGER_3_Handler(void)
{
	ipc_isr(3);
}
ISR_CODE void IPC_M55_TRIGGER_4_Handler(void)
{
	ipc_isr(4);
}
ISR_CODE void IPC_M55_TRIGGER_5_Handler(void)
{
	ipc_isr(5);
}
ISR_CODE void IPC_M55_TRIGGER_6_Handler(void)
{
	ipc_isr(6);
}
ISR_CODE void IPC_M55_TRIGGER_7_Handler(void)
{
	ipc_isr(7);
}
ISR_CODE void IPC_LX7_TRIGGER_0_Handler(void)
{
	ipc_isr(8);
}
ISR_CODE void IPC_LX7_TRIGGER_1_Handler(void)
{
	ipc_isr(9);
}
ISR_CODE void IPC_LX7_TRIGGER_2_Handler(void)
{
	ipc_isr(10);
}
ISR_CODE void IPC_LX7_TRIGGER_3_Handler(void)
{
	ipc_isr(11);
}
ISR_CODE void IPC_LX7_TRIGGER_4_Handler(void)
{
	ipc_isr(12);
}
ISR_CODE void IPC_LX7_TRIGGER_5_Handler(void)
{
	ipc_isr(13);
}
ISR_CODE void IPC_LX7_TRIGGER_6_Handler(void)
{
	ipc_isr(14);
}
ISR_CODE void IPC_LX7_TRIGGER_7_Handler(void)
{
	ipc_isr(15);
}
#endif /* IPC_SELF_CORE == SR100_CORE_CM55 */

/**************** IPC Router task *****************************/

/**
 * @brief		Reads a mailbox msg and send the data to relevant ipc service. executed in calling task context
 * @param 		prio - msg priority
 * @return		success / error code
 */
static int32_t handle_ipc_msg(en_ipc_msg_prio prio)
{
	uint32_t i;
	st_ipc_msg *ipc_msg;
	st_ipc_mb_msg mb_msg;
	int32_t rc = IPC_RC_NOT_SUPPORTED;

	// read IPC msg from the right mailbox
	if (prio == ipc_msg_prio_regular)
		mb_read(ipc_params.receive_mb.regular, (t_st_mb_msg*)&mb_msg, IPC_MAX_PAYLOAD_SIZE);
	else if (prio == ipc_msg_prio_urgent)
		mb_read(ipc_params.receive_mb.urgent, (t_st_mb_msg*)&mb_msg, IPC_MAX_PAYLOAD_SIZE);

	ipc_msg = (st_ipc_msg *)&mb_msg.data;
	LOG_DEBUG(LOG_MOD_IPC, "new IPC msg received from core [%d]\n",ipc_msg->header.part.sender);

	// Test validity of the received module ID
	if (ipc_msg->header.part.service >= IPC_MAX_MODULES)
	{
		LOG_WARNING(LOG_MOD_IPC, "Invalid module id: %d\n", ipc_msg->header.part.service);
		return IPC_RC_INVALID_MODULE_ID;
	}

	// Search and find module handler
	for (i = 0 ; i < IPC_MAX_MODULES ; i++)
	{
		if (ipc_msg->header.part.service == ipc_module_list[i].module_id) {
			LOG_INFO(LOG_MOD_IPC, "Redirecting IPC msg to module ID %d\n", ipc_msg->header.part.service);
			if(ipc_module_list[i].handler)
			{
				ipc_module_list[i].handler(ipc_msg);
				rc = IPC_RC_OK;
			}
			break;
		}
	}
	return rc;
}

// M4 is compiled and M55 wakes from hibernation
// M4 mailbox is invalid so Trigger Init IPC for M4
static void trigger_m4_re_init_ipc(void)
{
#if ((IPC_SELF_CORE == SR100_CORE_CM55) && (CONFIG_MODULE_M4_ACTIVATED == 1))
	if(pwr_mng_g3_wake_from_reset() == false)
	{
		if((ipc_get_mb_pointers() == NULL) )
			ipc_set_trigger(IPC_INIT_TRIGGER_NUMBER);
	}
#endif
}

static void re_init_ipc_ifneeded(void)
{
#if IPC_SELF_CORE == SR100_CORE_CM4_FP
	if(g_init_trigger_received)
	{
		ipc_init();
		g_init_trigger_received = false;
		vTaskDelay(10);
		ipc_send_change_in_status_msg();
		//continue;
	}
#endif
}

/**
 * See full header in ipc.h
 * @brief	task for regular messages - low priority
 */
void ipc_regular_mb_task(void *pvParameters)
{
	IPC_SET_STATUS_BIT(IPC_STATUS_BIT_SELF_R);
	ipc_send_change_in_status_msg();
	trigger_m4_re_init_ipc();

	while (1)
	{
    	ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
		re_init_ipc_ifneeded();
    	// while mb is not empty
	    while (pending_regular_message())
    	{
    		handle_ipc_msg(ipc_msg_prio_regular);
    	}
	}
}

/**
 * See full header in ipc.h
 * @brief	task for urgent messages - high priority
 */
void ipc_urgent_mb_task(void *pvParameters)
{
	IPC_SET_STATUS_BIT(IPC_STATUS_BIT_SELF_U);
	ipc_send_change_in_status_msg();

	while (1)
	{
    	ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
    	// while mb is not empty
		while (pending_urgent_message())
    	{
    		handle_ipc_msg(ipc_msg_prio_urgent);
    	}
	}
}

/**
 * IPC messages targeted to IPC module
 * are handled here
 */
void ipc_management_handler(st_ipc_msg *msg)
{

	if(IPC_SERVICE_IPC_OPCODE_CHANGE_IN_STATUS == msg->payload[0]) {
		LOG_INFO(LOG_MOD_IPC,"Got successfully change in status msg from %d \n", msg->header.part.sender);
		ipc_get_mb_pointers();
	}
	else if(IPC_SERVICE_IPC_OPCODE_KEEP_ALIVE == msg->payload[0]) {
		LOG_INFO(LOG_MOD_IPC,"Got successfully keep alive %d msg from %d   M55=1\n", msg->payload[1] , msg->header.part.sender);
	}
	else {
		LOG_ERROR(LOG_MOD_IPC,"Opcode not valid %d msg from %d   M55=1\n", msg->payload[1] , msg->header.part.sender);
	}
}

bool ipc_other_core_ready(en_ipc_msg_prio type)
{
	bool rc = false;

	if (type == ipc_msg_prio_regular) {
		if (ipc_params.send_mb.regular)
			rc = true;
	}
	else {
		if (ipc_params.send_mb.urgent)
			rc = true;
	}

	return rc;
}

/**
 * @brief	debug prints
 */
void ipc_print_mb_entries(bool from_ipc_init)
{
#if 0
	st_ipc_rx_mb_table *mb_other = (st_ipc_rx_mb_table *)GET_LOCAL_MEM_ADDR(hw_reg_read(GLOBAL_BASE_ADDRESS + IPC_GENERIC_REG_OFFSET_OTHER));
	st_ipc_rx_mb_table *mb_self = (st_ipc_rx_mb_table *)GET_LOCAL_MEM_ADDR(hw_reg_read(GLOBAL_BASE_ADDRESS + IPC_GENERIC_REG_OFFSET_SELF));

	if(from_ipc_init)
		LOG_INFO(LOG_MOD_IPC,"IPC called from IPC INIT  \n");
	else
		LOG_INFO(LOG_MOD_IPC,"IPC AFTER init  \n");

#if IPC_SELF_CORE == SR100_CORE_CM4_FP
	LOG_INFO(LOG_MOD_IPC,"IPC  M4 mb_self    <0x%x>   mb_other <0x%x>\n",  mb_self, mb_other);
	LOG_INFO(LOG_MOD_IPC,"IPC  M4 receive_mb <0x%x>   send_mb <0x%x>\n", ipc_params.receive_mb.regular, ipc_params.send_mb.regular);
#else
	LOG_INFO(LOG_MOD_IPC,"IPC  M55 mb_self    <0x%x>   mb_other <0x%x>\n",  mb_self, mb_other);
	LOG_INFO(LOG_MOD_IPC,"IPC  M55 receive_mb <0x%x>   send_mb <0x%x>\n", ipc_params.receive_mb.regular, ipc_params.send_mb.regular);
#endif
#endif

}
