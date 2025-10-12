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
 * @file service_pinmux_opcodes.c
 *
 * @brief This file contains all supported opcodes of pin-mux service
 */

//****************************** Include files *********************************

#include "logger.h"
#include "service_pinmux_opcodes.h"
#include "service_pinmux.h"
#include "pinmux.h"


//*************************** Variable Definitions *****************************

#pragma pack(push, 1)
typedef struct input
{
	h_api_header_t header;
	uint16_t pin_num;
} st_input;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct output
{
	int rc;
} st_output;
#pragma pack(pop)


//**************************** Function definitions ****************************

int	service_pinmux_get_mux_function(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_input input;
	st_output output;

	memcpy(&input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_mux_function: start\n");
	output.rc = pinmux_get_pin_func(input.pin_num);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_mux_function: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

int	service_pinmux_get_is_gpio(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_input input;
	st_output output;

	memcpy(&input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_is_gpio: start\n");
	output.rc = pinmux_get_pin_config(input.pin_num, PINMUX_CMD_IS_GPIO);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_is_gpio: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

int	service_pinmux_get_strength(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_input input;
	st_output output;

	memcpy(&input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_strength: start\n");
	output.rc = pinmux_get_pin_config(input.pin_num, PINMUX_CMD_STRENGTH);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_strength: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

int	service_pinmux_get_pull_mode(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_input input;
	st_output output;

	memcpy(&input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_pull_mode: start\n");
	output.rc = pinmux_get_pin_config(input.pin_num, PINMUX_CMD_PULL_MODE);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));


	LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_pull_mode: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

int	service_pinmux_get_gpio_num(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_input input;
	st_output output;

	memcpy(&input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_gpio_num: start\n");
	output.rc = pinmux_get_pin_config(input.pin_num, PINMUX_CMD_GPIO_NUM);
	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pinmux_get_gpio_num: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}
