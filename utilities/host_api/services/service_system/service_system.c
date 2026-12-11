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
 * @file service_system.c
 *
 * @brief This file contains system service
 */

//****************************** Include files *********************************

#include "service_system.h"


//**************************** Macro definitions *******************************

#define MAX_OPCODES						10


//*************************** Variable Definitions *****************************

/* HOST_API_SERVICE_ID_SYSTEM handlers */
static h_api_handler_entry_t commands[MAX_OPCODES] =
{
	{OPCODE_HOST_API_VERSION,			system_get_host_api_version},
	{OPCODE_READ_REGISTER,				system_read_register},
	{OPCODE_WRITE_REGISTER,				system_write_register},
	{OPCODE_GET_LOADED_APPS,			system_get_loaded_apps},
	{OPCODE_TOGGLE_CRC_CHECK, 			system_toggle_crc},
	{OPCODE_READ_PENDING_MESSAGE, 		system_read_pending_message},
	{OPCODE_CONFIG_ACTIVE_INTERFACE,	system_config_active_interface},
	{OPCODE_INITIATE_SW_RESET,			system_initiate_sw_reset},
#if CONFIG_MODULE_I2C_ENABLED
	{OPCODE_WRITE_I2C_REGISTER,         system_write_i2c_register},
	{OPCODE_READ_I2C_REGISTER,          system_read_i2c_register},
#endif /* CONFIG_MODULE_I2C_ENABLED */
};


//**************************** Function definitions ****************************

/**
 * @brief  Executes system service opcodes
 *
 * @return SUCCESS/FAILURE in finding the opcode
 */
int service_system_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output)
{
	h_api_request_handler_t opcode;

	opcode = h_api_find_handler(opcode_id, commands, MAX_OPCODES);
	if (opcode)
	{
		return opcode(opcode_id, p_input, p_output);
	}

	return -1;
}
