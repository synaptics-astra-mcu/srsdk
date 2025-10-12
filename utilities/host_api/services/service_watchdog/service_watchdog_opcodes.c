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
 * @file	service_watchdog_opcodes.c
 *
 * @brief	This file contains all supported opcodes of watchdog service
 */

//****************************** Include files *********************************

#include "service_watchdog_opcodes.h"
#include "service_watchdog.h"
#include "watchdog.h"
#include "logger.h"


//**************************** Function definitions ****************************

/**
 * @brief Full header in service_watchdog_opcodes.h
 */
int	service_watchdog_start(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint32_t timeout_seconds;
	} st_input;
#pragma pack(pop)
	st_input p_st_input;

#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_st_input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_watchdog_start: start\n");

	p_output.rc = watchdog_start(p_st_input.timeout_seconds);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_watchdog_start: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_watchdog_opcodes.h
 */
int	service_watchdog_stop(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;
	
	LOG_DEBUG(LOG_MOD_HOST_API,"service_watchdog_stop: start\n");

	p_output.rc = watchdog_stop();

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_watchdog_stop: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_watchdog_opcodes.h
 */
int	service_watchdog_get_status(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
		en_watchdog_status status;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_watchdog_get_status: start\n");

	p_output.rc = watchdog_get_status(&p_output.status);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_watchdog_get_status: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_watchdog_opcodes.h
 */
int	service_watchdog_refresh(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;
	
	LOG_DEBUG(LOG_MOD_HOST_API,"service_watchdog_refresh: start\n");

	p_output.rc = watchdog_refresh();

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_watchdog_refresh: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}
