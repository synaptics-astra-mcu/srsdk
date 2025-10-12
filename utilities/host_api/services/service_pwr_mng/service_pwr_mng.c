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
 * @file 	service_pwr_mng.c
 *
 * @brief 	Power Manager service
 *
 * @details The service implements all of its supported opcodes and communicates with host API
 */

//****************************** Include files *********************************

#include "host_api.h"
#include "service_pwr_mng.h"
#include "service_pwr_mng_opcodes.h"


//**************************** Macro definitions *******************************


#define ERROR_OPCODE_NOT_FOUND		    (-1)


//*************************** Variable Definitions *****************************

/* HOST_API_SERVICE_ID_PWR_MNG handlers */
static h_api_handler_entry_t commands[] =
{
	{PWR_MNG_OPCODE_G3_G0_WAKE_BY_TIMER,					service_pwr_mng_g3_g0_wake_by_timer},
	{PWR_MNG_OPCODE_G3_G0_WAKE_BY_GPIO,						service_pwr_mng_g3_g0_wake_by_gpio},
	{PWR_MNG_OPCODE_G3_G0_G1_WAKE_BY_CDM,					service_pwr_mng_g3_g0_g1_wake_by_cdm},
	{PWR_MNG_OPCODE_G3_G0_G1,								service_pwr_mng_g3_to_g0_to_g1},
	{PWR_MNG_OPCODE_INIT_CAMERA_SENSOR, 					service_pwr_mng_init_camera_sensor}, // TODO: move opcode to relevant service
	{PWR_MNG_OPCODE_SET_PARAM,	 							service_pwr_mng_set_param},
	{PWR_MNG_OPCODE_TRIG_PROGR,	 							service_pwr_mng_trigger_programmer},
	{PWR_MNG_OPCODE_ENTER_G3_ACTIVE_LOW_POWER,				service_pwr_mng_enter_g3_active_low_power},
};


//**************************** Function definitions ****************************

/**
 * @brief  Executes Power manager service opcodes
 *
 * @return SUCCESS/FAILURE in finding the opcode
 */
int service_pwr_mng_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output)
{
	int32_t rc;
	h_api_request_handler_t opcode;

	opcode = h_api_find_handler(opcode_id, commands, (sizeof(commands)/sizeof(h_api_handler_entry_t)) );
	if (opcode)
	{
		rc = opcode(opcode_id, p_input, p_output);
		h_api_response_ready(&rc);
		return rc;
	}

	return ERROR_OPCODE_NOT_FOUND;
}
