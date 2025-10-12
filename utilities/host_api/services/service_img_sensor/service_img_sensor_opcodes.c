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
 * @file service_i2s_opcodes.c
 *
 * @brief This file contains all supported opcodes of i2s service
 */

//****************************** Include files *********************************

#include "service_img_sensor.h"
#include "service_img_sensor_opcodes.h"
#include "hw_reg_macro.h"
#include "img_sensor_common.h"
#include "logger.h"
#include "host_api_utils.h"


//**************************** Function definitions ****************************
/**
 * full header in service_img_sensor_opcodes.h
 */
int service_img_sensor_set_reg_value(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint16_t addr;
		uint8_t val;
	} st_input;
#pragma pack(pop)
	st_input p_st_input;

#pragma pack(push, 1)
	typedef struct output
	{
		sensor_status_e rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_st_input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_img_sensor_set_reg_value: start\n");

	p_output.rc = sensor_set_reg_value(p_st_input.addr, p_st_input.val);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_img_sensor_set_reg_value: end\n");

	return p_output.rc;
}

/**
 * full header in service_img_sensor_opcodes.h
 */
int service_img_sensor_get_reg_value(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint16_t addr;
	} st_input;
#pragma pack(pop)
	st_input p_st_input;

#pragma pack(push, 1)
	typedef struct output
	{
		sensor_status_e rc;
		uint8_t val;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_st_input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_img_sensor_set_reg_value: start\n");

	p_output.rc = sensor_get_reg_value(p_st_input.addr, &p_output.val);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_img_sensor_set_reg_value: end\n");

	return p_output.rc;
}
