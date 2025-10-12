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
 * @file service_watchdog.c
 *
 * @brief This file contains watchdog service
 */

//****************************** Include files *********************************

#include "service_watchdog.h"
#include "service_watchdog_opcodes.h"
#include "host_api.h"

//**************************** Macro definitions *******************************

#define MAX_OPCODES						4
#define ERROR_OPCODE_NOT_FOUND			-1

//*************************** Variable Definitions *****************************

/* HOST_API_SERVICE_ID_WATCHDOG handlers */
static h_api_handler_entry_t commands[MAX_OPCODES] =
{
	{WATCHDOG_OPCODE_START,				service_watchdog_start},
	{WATCHDOG_OPCODE_STOP,				service_watchdog_stop},
	{WATCHDOG_OPCODE_GET_STATUS,		service_watchdog_get_status},
	{WATCHDOG_OPCODE_REFRESH,			service_watchdog_refresh},
};


//**************************** Function definitions ****************************

/**
 * @brief  Executes watchdog service opcodes
 *
 * @return SUCCESS/FAILURE in finding the opcode
 */
int service_watchdog_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output)
{
	int32_t rc;
	h_api_request_handler_t opcode;

	opcode = h_api_find_handler(opcode_id, commands, MAX_OPCODES);
	if (opcode)
	{
		rc = opcode(opcode_id, p_input, p_output);
		h_api_response_ready(&rc);
		return rc;
	}

	return ERROR_OPCODE_NOT_FOUND;
}
