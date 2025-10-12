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
 * @file service_pwr_mng_opcodes.c
 *
 * @brief This file contains all supported opcodes of power manager service
 */

//****************************** Include files *********************************

#include "logger.h"
#include "service_pwr_mng_opcodes.h"
#include "service_pwr_mng.h"
#include "pwr_mng.h"
#include "programmer_sense.h"
#include "sense_data_flow.h"
#include "lp_sense.h"

//*************************** Variable Definitions *****************************

#pragma pack(push, 1)
typedef struct output
{
	int rc;
} st_output;
#pragma pack(pop)


//**************************** Function definitions ****************************

int	service_pwr_mng_g3_g0_wake_by_timer(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_output output =
	{
		.rc = RC_TO_HOST_API_OK
	};

#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint8_t	timer_instance;
		uint8_t	timer_duration;
	} st_input;
#pragma pack(pop)

	st_input input;

	memcpy(&input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_g3_g0_wake_by_timer %x, timer duration is  %d Sec\n",input.timer_instance, input.timer_duration);

	// This function only returns a value in case of error
	output.rc = pwr_mng_g3_g0_wake_by_timer(input.timer_instance, (uint32_t)(input.timer_duration * 1000));

	// Response data length in bytes
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_g3_g0_wake_by_timer: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

int	service_pwr_mng_g3_g0_wake_by_gpio(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_output output =
	{
		.rc = RC_TO_HOST_API_OK
	};

#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint8_t gpi_num;
		uint8_t gpi_polarity;
	} st_input;
#pragma pack(pop)

	st_input input;

	memcpy(&input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_g3_g0_wake_by_gpio: start\n");

	// This function only returns a value in case of error
	output.rc = pwr_mng_g3_g0_wake_by_gpio(input.gpi_num, input.gpi_polarity );

	// Response data length in bytes
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_g3_g0_wake_by_gpio: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

int	service_pwr_mng_g3_g0_g1_wake_by_cdm(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_output output =
	{
		.rc = RC_TO_HOST_API_OK
	};

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_g3_g0_g1_cdm: start\n");

	// This function only returns a value in case of error
	output.rc = pwr_mng_g3_g0_g1_wake_by_cdm();

	// Response data length in bytes
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_g3_g0_g1_cdm: end\n");

	return output.rc;
}

int	service_pwr_mng_g3_to_g0_to_g1(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_output output =
	{
		.rc = RC_TO_HOST_API_OK
	};

#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint8_t gpi_num;
		uint8_t gpi_polarity;
		uint8_t g1_timeout;
		uint8_t g0_timeout;
	} st_input;
#pragma pack(pop)

	st_input input;

	memcpy(&input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_g3_to_g0_to_g1: start\n");

	// This function only returns a value in case of error
	output.rc = pwr_mng_g3_g0_g1_wake_by_gpio(input.gpi_num, input.gpi_polarity, (uint32_t)(input.g1_timeout * 1000), (uint32_t)(input.g0_timeout * 1000));

	// Response data length in bytes
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_g3_to_g0_to_g1: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

int	service_pwr_mng_init_camera_sensor(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_output output =
	{
		.rc = RC_TO_HOST_API_OK
	};

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_init_camera_sensor: start\n");

	// The function initializes the camera sensor - must be called before function: pwr_mng_g3_g0_g1_wake_by_cdm()
	output.rc = lp_sense_start_sensor();

	// Response data length in bytes
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_init_camera_sensor: end\n");

	return output.rc;
}

int	service_pwr_mng_set_param(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_output output =
	{
		.rc = RC_TO_HOST_API_OK
	};

#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		en_pwr_mng_param_type param;
		uint8_t val;
	} st_input;
#pragma pack(pop)

	st_input input;

	memcpy(&input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_set_param_val: start\n");

	output.rc = pwr_mng_set_param(input.param, input.val);

	// Response data length in bytes
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_set_param_val: end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}

/**
 *  Trigger programmer so SENSE data flow will work / CDM values are updated till we hibernate
 */
int	service_pwr_mng_trigger_programmer(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_output output =
	{
		.rc = RC_TO_HOST_API_OK
	};
#if CONFIG_MODULE_LP_SENSE_ENABLED

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_trigger_programmer: start\n");

	// Added here as IMGP Init set this one to image proc and creates a problem to
	// the LP Sense when working from the core clk
	lp_sense_ipi_clk_sel(LP_SENSE_IMG_SCR_IPI);
	lp_sense_programmer_SW_trigger();

	// Response data length in bytes
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_trigger_programmers: end\n");
#endif
	return output.rc;
}

int	service_pwr_mng_enter_g3_active_low_power(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_output output =
	{
		.rc = RC_TO_HOST_API_OK
	};

#pragma pack(push, 1)
	typedef struct input
	{
		h_api_header_t header;
		uint8_t gpi_num;
		uint8_t gpi_polarity;
	} st_input;
#pragma pack(pop)

	st_input input;

	memcpy(&input, p_input, sizeof(st_input));

	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API,"service_pwr_mng_enter_g3_active_low_power : start\n");

	// This function only returns a value in case of error
	///ethan remove
	//clk_ids_en clk_dis[] = {DMA0_CLK,DMA1_CLK,	MAX_CLOCKS_CLK };
#if CONFIG_MODULE_PWR_MNG_WFI_ENABLED
	output.rc = pwr_mng_enter_g3_active_low_power(NULL /*clk_dis*/);
#endif
	// Response data length in bytes
	ret_data->data_length = sizeof(st_output);
	memcpy(p_output + sizeof(h_api_header_t), &output, sizeof(st_output));

	LOG_DEBUG(LOG_MOD_HOST_API,"pwr_mng_enter_g3_active_low_power : end\n");

	if (output.rc >= 0)
	{
		output.rc = RC_TO_HOST_API_OK;
	}

	return output.rc;
}
