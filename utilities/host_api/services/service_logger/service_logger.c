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
 * @file service_logger.c
 *
 * @brief This file contains logger service
 */

//****************************** Include files *********************************

#include "service_logger.h"
#include "service_logger_opcodes.h"
#include "host_api_utils.h"

//**************************** Macro definitions *******************************

#define MAX_OPCODES						8


//*************************** Variable Definitions *****************************

/* HOST_API_SERVICE_ID_SYSTEM handlers */
static h_api_handler_entry_t commands[MAX_OPCODES] =
{
	{OPCODE_LOGGER_DEFAULT_INIT,			service_logger_init_default},
	{OPCODE_LOGGER_COSTUME_INIT,			service_logger_init_costume},
	{OPCODE_LOGGER_UNINIT,					service_logger_uninit},
	{OPCODE_LOGGER_MODULE_ENABLE,			service_logger_module_enable},
	{OPCODE_LOGGER_MODULE_DISABLE,			service_logger_module_disable},
	{OPCODE_LOGGER_LEVEL_FILTER,			service_logger_level_filter},
	{OPCODE_LOGGER_GET_MODULES,				service_logger_get_modules},
	{OPCODE_LOGGER_GET_LEVELS,				service_logger_get_level}
};

//**************************** Function definitions ****************************

/**
 * @brief  Executes system service opcodes
 *
 * @return SUCCESS/FAILURE in finding the opcode
 */
int service_logger_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output)
{
	h_api_request_handler_t opcode;

	opcode = h_api_find_handler(opcode_id, commands, MAX_OPCODES);
	if (opcode)
	{
		return opcode(opcode_id, p_input, p_output);
	}

	return -1;
}
