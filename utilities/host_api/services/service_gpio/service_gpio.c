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
 * @file 	service_gpio.c
 *
 * @brief 	GPIO service
 *
 * @details The service implements all of its supported opcodes and communicates with host API
 */

//****************************** Include files *********************************

#include "host_api.h"
#include "service_gpio.h"
#include "service_gpio_opcodes.h"


//**************************** Macro definitions *******************************

#define MAX_OPCODES						6
#define ERROR_OPCODE_NOT_FOUND		   	(-1)


//*************************** Variable Definitions *****************************

/* HOST_API_SERVICE_ID_GPIO handlers */
static h_api_handler_entry_t commands[MAX_OPCODES] =
{
	{GPIO_OPCODE_CONFIG,						service_gpio_config},
	{GPIO_OPCODE_TOGGLE,						service_gpio_toggle},
	{GPIO_OPCODE_SET,							service_gpio_set},
	{GPIO_OPCODE_CLEAR,							service_gpio_clear},
	{GPIO_OPCODE_GET_VAL,		 				service_gpio_get_val},
	{GPIO_OPCODE_GET_DIR,		 				service_gpio_get_dir}
};


//**************************** Function definitions ****************************

/**
 * @brief  Executes GPIO service opcodes
 *
 * @return SUCCESS/FAILURE in finding the opcode
 */
int service_gpio_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output)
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
