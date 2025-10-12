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

#include "service_i2s.h"
#include "service_i2s_opcodes.h"
#include "hw_reg_macro.h"
#include "i2s.h"
#include "logger.h"
#include "host_api_utils.h"
#if CONFIG_MODULE_DATA_FLOW_ENABLED
#include "dfm_recorder.h"
#endif

//****************************   Variable definitions  ****************************

static uint32_t* i2s_service_recording_buff;
static uint32_t i2s_service_buff_len;


//**************************** Function definitions ****************************
/**
 * full header in service_i2s_opcodes.h
 */
int service_i2s_init(uint8_t id, uint8_t* p_input_data, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		st_i2s_init init_cfg;
	} st_input;
#pragma pack(pop)
	st_input p_input;

#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_input, p_input_data, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_init: start\n");

	p_output.rc = i2s_init(&p_input.init_cfg);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_init: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * full header in service_i2s_opcodes.h
 */
int service_i2s_uninit(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_uninit: start\n");

	p_output.rc = i2s_uninit();

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_uninit: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * full header in service_i2s_opcodes.h
 */
int service_i2s_start(uint8_t id, uint8_t* p_input_data, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		en_i2s_direction direction;
	} st_input;
#pragma pack(pop)
	st_input p_input;

#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_input, p_input_data, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_start: start\n");

	p_output.rc = i2s_start(p_input.direction, NULL);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_start: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * full header in service_i2s_opcodes.h
 */
int service_i2s_stop(uint8_t id, uint8_t* p_input_data, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		en_i2s_direction direction;
	} st_input;
#pragma pack(pop)
	st_input p_input;

#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_input, p_input_data, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_stop: start\n");

	p_output.rc = i2s_stop(p_input.direction);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_stop: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * full header in service_i2s_opcodes.h
 */
int service_i2s_mute_unmute(uint8_t id, uint8_t* p_input_data, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		en_i2s_direction direction;
	} st_input;
#pragma pack(pop)
	st_input p_input;

#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_input, p_input_data, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_mute_unmute: start\n");

	p_output.rc = i2s_mute_unmute(p_input.direction);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_mute_unmute: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * full header in service_i2s_opcodes.h
 */
int service_i2s_get_status(uint8_t id, uint8_t* p_input_data, uint8_t* p_output_data)
{
	st_i2s_status status;

#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
		en_i2s_status tx_status;
    	en_i2s_status rx_status;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_get_status: start\n");

	p_output.rc = i2s_get_status(&status);
	p_output.rx_status = status.rx_status;
	p_output.tx_status = status.tx_status;

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_get_status: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * full header in service_i2s_opcodes.h
 */
int service_i2s_record(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
		uint32_t* recording_buff;
		uint32_t buff_len;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_record: start\n");

	p_output.rc = i2s_record(&i2s_service_recording_buff, &i2s_service_buff_len);
	p_output.recording_buff = i2s_service_recording_buff;
	p_output.buff_len = i2s_service_buff_len;

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_record: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * full header in service_i2s_opcodes.h
 */
int service_i2s_transmit(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_transmit: start\n");

	p_output.rc = i2s_transmit(i2s_service_recording_buff, i2s_service_buff_len);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_transmit: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * full header in service_i2s_opcodes.h
 */
int service_i2s_sinus_test(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_sinus_test: start\n");

	p_output.rc = i2s_sine_test();

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_sinus_test: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * full header in service_i2s_opcodes.h
 */

int service_i2s_send_recording_usb(uint8_t id, uint8_t* p_input, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_send_recording_usb: start\n");

	p_output.rc = i2s_send_recording_usb();

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_send_recording_usb: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

/**
 * full header in service_i2s_opcodes.h
 */
int service_i2s_stream_rx_usb(uint8_t id, uint8_t* p_input_data, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint8_t seconds;
	} st_input;
#pragma pack(pop)
	st_input p_input;

#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_input, p_input_data, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_stream_rx_usb: start\n");

	p_output.rc = i2s_stream_rx_usb(p_input.seconds);

	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_stream_rx_usb: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}

int service_i2s_stream_audio(uint8_t id, uint8_t* p_input_data, uint8_t* p_output_data)
{
#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint8_t seconds;
	} st_input;
#pragma pack(pop)
	st_input p_input;

#pragma pack(push, 1)
	typedef struct output
	{
		int rc;
	} st_output;
#pragma pack(pop)
	st_output p_output;

	memcpy(&p_input, p_input_data, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output_data;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_stream audio for %d seconds: start\n",p_input.seconds);

	#if CONFIG_MODULE_DATA_FLOW_ENABLED
	//p_output.rc = i2s_stream_rx_usb(p_input.seconds);
	p_output.rc = dfm_enable_record_with_duration(p_input.seconds);
	#endif


	// Prepare return message
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output_data + sizeof(h_api_header_t), &p_output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_i2s_stream_audio: end\n");

	if (p_output.rc >= 0)
	{
		p_output.rc = RC_TO_HOST_API_OK;
	}

	return p_output.rc;
}
