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
 * @file 	service_demo.c
 *
 * @brief 	This is an example for a SR100's host API service
 *
 * @details The service implements all of its supported opcodes and communicates with host API 
 */

//****************************** Include files *********************************

#include "host_api_utils.h"
#include "host_api.h"


//**************************** Macro definitions *******************************

#define DEFAULT_STACK_DEPTH					300
#define DEFAULT_TASK_PRIORITY				(tskIDLE_PRIORITY + 1)

#define MAX_OPCODES 						5
#define MAX_QUEUE_MESSAGES 					1
#define OPCODE_GET_VERSION 					1


//*************************** Variable Definitions *****************************

static h_api_handler_entry_t commands[MAX_OPCODES] =
{
	{OPCODE_GET_VERSION /* <YOUR_OPCODE_ID> */,		NULL /* <YOUR_OPCODE_FUNCTION_POINTER> */},
};


//*************************** Variable Definitions *****************************

//StackType_t  xStackServiceDemo[HOST_API_STACK_DEPTH];
//StaticTask_t xTaskBufferServiceDemo;
//TaskHandle_t service_demo_handle;
QueueHandle_t message_queue;


//**************************** Function definitions ****************************

/**
 * @brief  Executes demo service opcodes
 *
 * @return None
 */
void service_demo_task(void *pvParameters)
{
    h_api_message_t message;
    h_api_request_handler_t opcode;
	int32_t rc = HOST_API_RC_OK;
	int service_id;

	message_queue = xQueueCreate(MAX_QUEUE_MESSAGES, sizeof(h_api_message_t));
    service_id = h_api_register_service(&message_queue, EXTERNAL_SERVICE_REGISTRATION);		// Register the service to receive requests from host
    if (service_id < 0)
    {
    	LOG_ERROR(LOG_MOD_GENERIC, "Service registration failed, rc = %d.\n", service_id);
    }

    while (1)
    {
        if (xQueueReceive(message_queue, &message, portMAX_DELAY) == pdPASS)				// Wait for a new request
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


/**
 * @brief create the demo service task.
 */
/*
static void service_demo_task_create()
{
	service_demo_handle = xTaskCreateStatic(service_demo_task,        	// Task function
											"Service demo task",      	// Task name (for debugging)
											DEFAULT_STACK_DEPTH,   		// Stack depth (in words)
											NULL,                 		// Task parameter
											DEFAULT_TASK_PRIORITY, 		// Task priority
											xStackServiceDemo,          // Stack buffer
											&xTaskBufferServiceDemo     // Task control block (TCB)
										  );
}
*/
