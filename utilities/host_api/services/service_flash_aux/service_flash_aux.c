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
 * @file	service_flash_aux.c
 *
 * @brief	This file contains flash aux service
 */

//****************************** Include files *********************************

#include "host_api.h"
#include "service_flash_aux.h"
#include "service_flash_aux_opcodes.h"
#include "assert.h"


//**************************** Macro definitions *******************************

#define MAX_OPCODES							9
//#define FLASH_AUX_MAX_QUEUE_MESSAGES		1


//*************************** Variable Definitions *****************************

/* HOST_API_SERVICE_ID_SYSTEM handlers */
static h_api_handler_entry_t commands[MAX_OPCODES] =
{
	{FLASH_AUX_OPCODE_START,					service_flash_aux_start},
	{FLASH_AUX_OPCODE_ERASE_BLOCK,				service_flash_aux_erase_block},
	{FLASH_AUX_OPCODE_ERASE_SECTION,			service_flash_aux_erase_sector},
	{FLASH_AUX_OPCODE_WRITE,					service_flash_aux_write},
	{FLASH_AUX_OPCODE_SWITCH_IMAGE,				service_flash_aux_switch_image},
	{FLASH_AUX_OPCODE_READ_PAGE,				service_flash_aux_read_page},
	{FLASH_AUX_OPCODE_READ_FLASH_ID,			service_flash_aux_read_flash_id},
	{FLASH_AUX_OPCODE_INIT_WITHOUT_ATTR,		service_flash_aux_init_without_attr},
	{FLASH_AUX_OPCODE_COMPLETED_SUCCESSFULLY,	service_flash_aux_completed_successfully},
};


//**************************** Function definitions ****************************
//StackType_t  xStackService_fw_update[HOST_API_STACK_DEPTH];
//StaticTask_t xTaskBufferServiceFwUpdate;
//TaskHandle_t service_fw_update_handle;
//QueueHandle_t fw_update_message_queue;


 /*
void service_flash_aux_task(void *pvParameters)
{
    h_api_message_t message;
    h_api_request_handler_t opcode;
	int32_t rc = HOST_API_RC_OK;
	int service_id;

	flash_aux_message_queue = xQueueCreate(FLASH_AUX_MAX_QUEUE_MESSAGES, sizeof(h_api_message_t));

    service_id = h_api_register_service(&flash_aux_message_queue, HOST_API_SERVICE_ID_FLASH_AUX);		// Register the service to receive requests from host
    if (service_id < 0)
    {
    	LOG_ERROR(LOG_MOD_GENERIC, "Service registration failed, rc = %d.\n", service_id);
    }

    while (1)
    {
        if (xQueueReceive(flash_aux_message_queue, &message, portMAX_DELAY) == pdPASS)				// Wait for a new request
        {
            opcode = h_api_find_handler(message.opcode_id, commands, MAX_OPCODES);			// Look for opcode ID in the list and get the callback function
            if (opcode)
                rc = opcode(message.opcode_id, message.p_input, message.p_output);		// Execute the required opcode
            else
            	rc = -1;

            h_api_response_ready(&rc);														// Inform host API that response is ready
        }
    }
}

void service_flash_aux_task_create()
{
	service_flash_aux_handle = xTaskCreateStatic(service_flash_aux_task,        	// Task function
											"Service flash aux task",      	// Task name (for debugging)
											DEFAULT_STACK_DEPTH,   			// Stack depth (in words)
											NULL,                 			// Task parameter
											HOST_API_TASK_PRIORITY, 		// Task priority
											xStackService_flash_aux,          // Stack buffer
											&xTaskBufferServiceFwUpdate     // Task control block (TCB)
										  );
	assert(service_flash_aux_handle != NULL);
}
*/

/**
 * @brief  Executes flash aux service opcodes
 *
 * @return SUCCESS/FAILURE in finding the opcode
 */
int service_flash_aux_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output)
{
	h_api_request_handler_t p_func_opcode;

	p_func_opcode = h_api_find_handler(opcode_id, commands, MAX_OPCODES);
	if (p_func_opcode)
	{
		return p_func_opcode(opcode_id, p_input, p_output);
	}

	return -1;
}
