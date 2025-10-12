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
 * @file	service_gpio_opcodes.c
 *
 * @brief	This file contains all supported opcodes of GPIO service
 */

//****************************** Include files *********************************

#include "logger.h"
#include "service_gpio_opcodes.h"
#include "service_gpio.h"
#include "gpio.h"

#define GPIO_HIGH							1
#define GPIO_LOW							0

//*************************** Variable Definitions *****************************

#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint16_t gpio_num;
	} st_input_gpio;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct output
{
	int rc;
} st_output;
#pragma pack(pop)

//**************************** Function definitions ****************************

int	service_gpio_config(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_output output;

#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint16_t gpio_num;
		uint8_t gpio_dir;
		uint8_t pull_state;
	} st_input;
#pragma pack(pop)

	st_input input;

	memcpy(&input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_gpio_config: start\n");

	int32_t rc;
	gpio_pin_config_t cfg;
	uint8_t gpio_id = (input.gpio_num >= 32)? GPIO_PORT1 : GPIO_PORT0;
	cfg.out_en = input.gpio_dir;
	cfg.int_en = false;    
	cfg.int_mask = false;
	cfg.edge_int = true;
	cfg.both_edge_int = false; 
	cfg.level = GPIO_INT_LEVEL_HIGH;
	cfg.debounce = false;

	uint64_t gpio_val = 1U << input.gpio_num;
	if(gpio_id == GPIO_PORT1)
	gpio_val = gpio_val >> 32;

	output.rc = gpio_pin_set_config(gpio_id, gpio_val, &cfg);

	// output.rc = gpio_setup(input.gpio_num, input.gpio_dir, input.pull_state);

	// Response data length in bytes
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_gpio_config: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

int	service_gpio_toggle(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_input_gpio input;
	st_output output;
    uint32_t pin_value;

	memcpy(&input, p_input, sizeof(st_input_gpio));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_gpio_toggle: start\n");

	uint8_t gpio_id = (input.gpio_num >= 32)? GPIO_PORT1 : GPIO_PORT0;
	uint64_t gpio_val = 1U << input.gpio_num;
	if(gpio_id == GPIO_PORT1)
	gpio_val = gpio_val >> 32;
	output.rc = gpio_pin_read(gpio_id, gpio_val,&pin_value);
	if(pin_value)
	{
		gpio_pin_write(gpio_id, gpio_val, GPIO_HIGH);
	}
	else
	{
		gpio_pin_write(gpio_id, gpio_val, GPIO_LOW);
	}
	// output.rc = gpio_toggle(input.gpio_num);

	// Response data length in bytes
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_gpio_toggle: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

int	service_gpio_set(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_output output;

#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint16_t gpio_num;
		uint8_t value;
	} st_input;
#pragma pack(pop)

	st_input input;

	memcpy(&input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_gpio_set: start\n");

	uint8_t gpio_id = (input.gpio_num >= 32)? GPIO_PORT1 : GPIO_PORT0;
	uint64_t gpio_val = 1U << input.gpio_num;
	if(gpio_id == GPIO_PORT1)
	gpio_val = gpio_val >> 32;
	output.rc = gpio_pin_write(gpio_id, gpio_val, input.value);


	// Response data length in bytes
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_gpio_set: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

int	service_gpio_clear(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_input_gpio input;
	st_output output;

	memcpy(&input, p_input, sizeof(st_input_gpio));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_gpio_clear: start\n");

	gpio_pin_config_t cfg;
	
	uint8_t gpio_id = (input.gpio_num >= 32)? GPIO_PORT1 : GPIO_PORT0;
	cfg.out_en = false;
	cfg.int_en = false;    
	cfg.int_mask = false;
	cfg.edge_int = false;
	cfg.both_edge_int = false; 
	cfg.level = GPIO_INT_LEVEL_LOW;
	cfg.debounce = false;
	uint64_t gpio_val = 1U << input.gpio_num;
	if(gpio_id == GPIO_PORT1)
	gpio_val = gpio_val >> 32;
	output.rc = gpio_pin_set_config(gpio_id, gpio_val, &cfg);
	// output.rc = gpio_pin_restore_default(input.gpio_num);

	// Response data length in bytes
	ret_data->data_length = sizeof(st_output);

	LOG_DEBUG(LOG_MOD_HOST_API,"service_gpio_clear: end\n");
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

int	service_gpio_get_val(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_input_gpio input;
	st_output output;
	uint32_t pin_value;


	memcpy(&input, p_input, sizeof(st_input_gpio));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_gpio_get_val: start\n");

	uint8_t gpio_id = (input.gpio_num >= 32)? GPIO_PORT1 : GPIO_PORT0;
	uint64_t gpio_val = 1U << input.gpio_num;
	if(gpio_id == GPIO_PORT1)
	gpio_val = gpio_val >> 32;

	output.rc = gpio_pin_read(gpio_id, gpio_val,&pin_value);

	// gpio_get_value(input.gpio_num, &output.rc);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_gpio_get_val: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

int	service_gpio_get_dir(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_input_gpio input;
	st_output output;

	memcpy(&input, p_input, sizeof(st_input_gpio));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_gpio_get_dir: start\n");

	gpio_pin_config_t cfg;
	uint8_t gpio_id = (input.gpio_num >= 32)? GPIO_PORT1 : GPIO_PORT0;
	uint64_t gpio_val = 1U << input.gpio_num;
	if(gpio_id == GPIO_PORT1)
	gpio_val = gpio_val >> 32;
	gpio_pin_get_config(gpio_id, gpio_val, &cfg);
	output.rc = cfg.out_en;
	// output.rc = GPIO_GET_PIN_DIR(input.gpio_num);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_gpio_get_dir: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}
