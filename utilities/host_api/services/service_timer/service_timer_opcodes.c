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
 * @file service_timer_opcodes.c
 *
 * @brief This file contains all supported opcodes of timer service
 */

//****************************** Include files *********************************
#include "service_timer_opcodes.h"
#include "service_timer.h"
#include "timer.h"
#include "logger.h"


//**************************** Function definitions ****************************
/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_init(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;
	
	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_init: start\n");

	p_output.rc = timer_init();

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_init: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_start_ticks(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint32_t timeout_ticks;
	} st_input;
#pragma pack(pop)
	st_input p_st_input;

#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
		en_timer_id timer_id;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_st_input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_start_ticks: start\n");

	p_output.rc = timer_start_ticks(p_st_input.timeout_ticks, NULL, &p_output.timer_id);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_start_ticks: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_start_us(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint32_t timeout_us;
	} st_input;
#pragma pack(pop)
	st_input p_st_input;

#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
		en_timer_id timer_id;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_st_input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_start_us: start\n");

	p_output.rc = timer_start_us(p_st_input.timeout_us, NULL, &p_output.timer_id);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_start_us: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_wait_ticks(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint32_t timeout_ticks;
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

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_wait_ticks: start\n");

	p_output.rc = timer_wait_ticks(p_st_input.timeout_ticks);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_wait_ticks: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_wait_us(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint32_t timeout_us;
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

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_wait_us: start\n");

	p_output.rc = timer_wait_us(p_st_input.timeout_us);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_wait_us: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_stop(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		en_timer_id timer_id;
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

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_stop: start\n");

	p_output.rc = timer_stop(p_st_input.timer_id);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_stop: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_get_status(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		en_timer_id timer_id;
	} st_input;
#pragma pack(pop)
	st_input p_st_input;

#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
		en_timer_status timer_status;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_st_input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_get_status: start\n");

	p_output.rc = timer_get_status(p_st_input.timer_id, &p_output.timer_status);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_get_status: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_get_remaining_ticks(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		en_timer_id timer_id;
	} st_input;
#pragma pack(pop)
	st_input p_st_input;

#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
		int32_t remaining_ticks;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_st_input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_get_remaining_ticks: start\n");

	p_output.rc = timer_get_remaining_ticks(p_st_input.timer_id, &p_output.remaining_ticks);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_get_remaining_ticks: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_get_timeout_range_ticks(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
		uint32_t min_timeout_ticks;
		uint32_t max_timeout_ticks;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_get_timeout_range_ticks: start\n");

	p_output.rc = timer_get_timeout_range_ticks(&p_output.min_timeout_ticks, &p_output.max_timeout_ticks);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_get_timeout_range_ticks: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_get_timeout_range_us(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
		uint32_t min_timeout_us;
		uint32_t max_timeout_us;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_get_timeout_range_us: start\n");

	p_output.rc = timer_get_timeout_range_us(&p_output.min_timeout_us, &p_output.max_timeout_us);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_get_timeout_range_us: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_get_statistics(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
		uint16_t busy_count;
		uint32_t count_0;
		uint32_t count_1;
		uint32_t count_2;
		uint32_t count_3;
		uint32_t count_4;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_get_statistics: start\n");

	p_output.rc = timer_get_statistics(&p_output.busy_count, &p_output.count_0, &p_output.count_1, &p_output.count_2, &p_output.count_3, &p_output.count_4);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_get_statistics: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_clear_statistics(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;
	
	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_clear_statistics: start\n");

	p_output.rc = timer_clear_statistics();

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_clear_statistics: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * @brief Full header in service_timer_opcodes.h
 */
int	service_timer_get_system_count(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
		uint32_t syscount_low;
		uint32_t syscount_high;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_get_system_count: start\n");

	p_output.rc = timer_get_system_count(&p_output.syscount_low, &p_output.syscount_high);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_timer_get_system_count: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}
