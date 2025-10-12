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
 * @file service_timer.c
 *
 * @brief This file contains timer service
 */

//****************************** Include files *********************************

#include "service_timer.h"
#include "service_timer_opcodes.h"
#include "host_api_utils.h"
#include "host_api.h"

//**************************** Macro definitions *******************************

#define MAX_OPCODES						13
#define ERROR_OPCODE_NOT_FOUND			-1

//*************************** Variable Definitions *****************************

/* HOST_API_SERVICE_ID_TIMER handlers */
static h_api_handler_entry_t commands[MAX_OPCODES] =
{
	{TIMER_OPCODE_INIT,						service_timer_init},
	{TIMER_OPCODE_START_TICKS,				service_timer_start_ticks},
	{TIMER_OPCODE_START_US,					service_timer_start_us},
	{TIMER_OPCODE_WAIT_TICKS,				service_timer_wait_ticks},
	{TIMER_OPCODE_WAIT_US,					service_timer_wait_us},
	{TIMER_OPCODE_STOP,						service_timer_stop},
	{TIMER_OPCODE_GET_STATUS,				service_timer_get_status},
	{TIMER_OPCODE_GET_REMAINING_TICKS,		service_timer_get_remaining_ticks},
	{TIMER_OPCODE_GET_TIMEOUT_RANGE_TICKS,	service_timer_get_timeout_range_ticks},
	{TIMER_OPCODE_GET_TIMEOUT_RANGE_US,		service_timer_get_timeout_range_us},
	{TIMER_OPCODE_GET_STATISTICS,			service_timer_get_statistics},
	{TIMER_OPCODE_CLEAR_STATISTICS,			service_timer_clear_statistics},
	{TIMER_OPCODE_GET_SYSTEM_COUNT,			service_timer_get_system_count},
};


//**************************** Function definitions ****************************

/**
 * @brief  Executes timer service opcodes
 *
 * @return SUCCESS/FAILURE in finding the opcode
 */
int service_timer_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output)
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
