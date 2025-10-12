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
 * @file 	service_uc_manager.c
 *
 * @brief 	This is a host API service that manages the available use cases
 *
 * @details The service control of the state of each use case in runtime (start/stop)
 */

//****************************** Include files *********************************

#include "service_uc_manager.h"


//**************************** Macro definitions *******************************

#define MAX_OPCODES 						10
#define MAX_QUEUE_MESSAGES					1
#define UC_MANAGER_SERVICE_ID				6


//*************************** Variable definitions *****************************

static h_api_handler_entry_t commands[MAX_OPCODES] =
{
	{OPCODE_CREATE_USECASE,					uc_manager_create_usecase},
	{OPCODE_START_USECASE,					uc_manager_start_usecase},
	{OPCODE_STOP_USECASE,					uc_manager_stop_usecase},
	{OPCODE_RESUME_USECASE,					uc_manager_resume_usecase},
	{OPCODE_KILL_USECASE,					uc_manager_kill_usecase},
	{OPCODE_CONFIG_USECASE,					uc_manager_config_usecase},
	{OPCODE_GEARSWITCH_USECASE,				uc_manager_gearswitch_usecase},
	{OPCODE_SENDJPEG_USECASE,				uc_manager_sendjpeg_usecase},
	{OPCODE_CONFIGPROGRAMMER_USECASE,       uc_manager_configprogrammer_usecase},
};

QueueHandle_t uc_manager_message_queue;


//**************************** Function definitions ****************************

/**
 * @brief  Executes use case manager service opcodes
 *
 * @return None
 */
void service_uc_manager_task(void *pvParameters)
{
	h_api_message_t message;
	h_api_request_handler_t opcode;
	int32_t rc = HOST_API_RC_OK;
	int service_id;

	LOG_INFO(LOG_MOD_GENERIC, "Usecase manager service started.\n");

	uc_manager_message_queue = xQueueCreate(MAX_QUEUE_MESSAGES, sizeof(h_api_message_t));
    service_id = h_api_register_service(&uc_manager_message_queue, UC_MANAGER_SERVICE_ID);	// Register the service to receive requests from host
    if (service_id < 0)
    {
    	LOG_ERROR(LOG_MOD_GENERIC, "Service registration failed, rc = %d.\n", service_id);
    }

    while (1)
    {
        if (xQueueReceive(uc_manager_message_queue, &message, portMAX_DELAY) == pdPASS)				// Wait for a new request
        {
            opcode = h_api_find_handler(message.opcode_id, commands, MAX_OPCODES);					// Look for opcode ID in the list and get the callback function
            if (opcode)
                rc = opcode(message.opcode_id, message.p_input, message.p_output);				// Execute the required opcode
            else
            	rc = UC_MANAGER_RC_ERROR;

            h_api_response_ready(&rc);																// Inform host API that response is ready
        }
    }
}
