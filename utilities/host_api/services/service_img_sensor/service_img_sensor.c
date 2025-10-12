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
 * @file service_img_sensor.c
 *
 * @brief This file contains img_sensor service
 */

//****************************** Include files *********************************

#include "service_img_sensor.h"
#include "service_img_sensor_opcodes.h"
#include "host_api_utils.h"
#include "host_api.h"

//**************************** Macro definitions *******************************

#define MAX_OPCODES						2
#define ERROR_OPCODE_NOT_FOUND			-1

//*************************** Variable Definitions *****************************

/* HOST_API_SERVICE_ID_IMG_SENSOR handlers */
static h_api_handler_entry_t commands[MAX_OPCODES] =
{
	{IMG_SENSOR_OPCODE_SET_REG_VAL,			service_img_sensor_set_reg_value},
	{IMG_SENSOR_OPCODE_GET_REG_VAL,			service_img_sensor_get_reg_value}
};

//**************************** Function definitions ****************************

/**
 * @brief  Executes Image Sensor service opcodes
 *
 * @return SUCCESS/FAILURE in finding the opcode
 */

int service_img_sensor_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output)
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
