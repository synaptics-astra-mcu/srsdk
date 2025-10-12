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
 * @file	service_fwu.c
 *
 * @brief	This file contains fw update service
 */

//****************************** Include files *********************************
#include "host_api.h"
#include "service_fw_update.h"
#include "service_fw_update_opcodes.h"
#include "fw_update_internal.h"
#include "assert.h"
#if CONFIG_SYNA_SERVICE_ENABLED
#include "fw_tasks.h"
#endif

//********************************** Definitions *******************************
#define MAX_OPCODES						(14) 	// FW Update maximum operation codes
#define FW_UPDATE_MAX_QUEUE_MESSAGES	(10) 	// FW Update task maximum queue messages
#define DEFAULT_STACK_DEPTH				(300) 	// FW Update task stack depth

//********************************** Variables *********************************
/* HOST_API_SERVICE_ID_FW_UPDATE handlers */
static h_api_handler_entry_t opcodes_lst[MAX_OPCODES] =
{
	{FW_UPDATE_OPCODE_START,				service_fw_update_opcode_start},
	{FW_UPDATE_OPCODE_WRITE,				service_fw_update_opcode_write},
	{FW_UPDATE_OPCODE_FINISH,				service_fw_update_opcode_finish},
	{FW_UPDATE_OPCODE_INSTALL,				service_fw_update_opcode_install},
	{FW_UPDATE_OPCODE_CANCEL,				service_fw_update_opcode_cancel},
	{FW_UPDATE_OPCODE_REBOOT,				service_fw_update_opcode_reboot},
	{FW_UPDATE_OPCODE_ACCEPT,				service_fw_update_opcode_accept},
	{FW_UPDATE_OPCODE_REJECT,				service_fw_update_opcode_reject},
	{FW_UPDATE_OPCODE_CLEAN,				service_fw_update_opcode_clean},
	{FW_UPDATE_OPCODE_GET_INFO,				service_fw_update_opcode_get_info},
	{FW_UPDATE_OPCODE_GET_STATE,			service_fw_update_opcode_get_state},
	{FW_UPDATE_OPCODE_GET_COMPONENT_STATE,	service_fw_update_opcode_get_component_state},
	{FW_UPDATE_OPCODE_GET_FAILURE,			service_fw_update_opcode_get_failure},
	{FW_UPDATE_OPCODE_GET_COMPONENT_FAILURE,service_fw_update_opcode_get_component_failure},
};

static StackType_t  task_stack_buff[HOST_API_STACK_DEPTH];
static StaticTask_t task_ctrl_blk;
static TaskHandle_t  task_handle;
static QueueHandle_t task_msg_queue;

//**************************** Functions ****************************************
static void service_fw_update_task(void *pvParameters);

//*******************************************************************************

/**
 * @fn void service_fwu_task_create()
 * @brief
 *
 */
void service_fw_update_task_create()
{
	task_handle = xTaskCreateStatic(service_fw_update_task,     // Task function
									"Service FW UPDATE Task",   // Task name (for debugging)
									DEFAULT_STACK_DEPTH,   		// Stack depth (in words)
									NULL,                 		// Task parameter
									FW_UPDATE_TASK_PRIORITY, 	// Task priority
									task_stack_buff,        	// Stack buffer
									&task_ctrl_blk);     		// Task control block (TCB)
	assert(task_handle != NULL);
}

/**
 * @fn void service_fwu_task(void*)
 * @brief Executes fw update service opcodes
 *
 * @param pvParameters
 */
static void service_fw_update_task(void *pvParameters)
{
    h_api_message_t msg;
    h_api_request_handler_t p_func_opcode;
	int32_t rc = HOST_API_RC_OK;
	int srv_id;

	fw_update_post(); 																		// do POST (Power On Self Test) to components whom in fw update TRIAL state
	task_msg_queue = xQueueCreate(FW_UPDATE_MAX_QUEUE_MESSAGES, sizeof(h_api_message_t)); 	// Create a queue capable of containing 10 api_msg items.
	if( task_msg_queue == 0 )
	{
		LOG_ERROR(LOG_MOD_GENERIC, "FW UPDATE TASK Queue create err.\n");					// Queue was not created and must not be used.
	}

    srv_id = h_api_register_service(&task_msg_queue, HOST_API_SERVICE_ID_FW_UPDATE);		// Register the service to receive requests from Host API module
    if (srv_id < 0)
    {
    	LOG_ERROR(LOG_MOD_GENERIC, "FW UPDATE Service Host API registration failed, rc = %d.\n", srv_id);
    }

    LOG_DEBUG(LOG_MOD_GENERIC, "FW UPDATE TASK (srv_id = %d)\n", srv_id);
    while (1)
    {
        if (xQueueReceive(task_msg_queue, &msg, portMAX_DELAY) == pdPASS)					// Wait for a new request
        {
        	p_func_opcode = h_api_find_handler(msg.opcode_id, opcodes_lst, MAX_OPCODES);	// Look for opcode ID in the list and get the callback function
            if (p_func_opcode)
                rc = p_func_opcode(msg.opcode_id, msg.p_input, msg.p_output);			// Execute the required opcode
            else
            	rc = -1;

            h_api_response_ready(&rc);														// Inform Host API that response is ready
        }
    }
}
