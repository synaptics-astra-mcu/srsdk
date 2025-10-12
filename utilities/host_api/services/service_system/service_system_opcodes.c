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
 * @file service_system_opcodes.c
 *
 * @brief This file contains all supported opcodes of system service
 */

#if CONFIG_MODULE_HOST_API_ENABLED

//****************************** Include files *********************************

#include "service_system.h"
#include "hw_reg_macro.h"
// #include "app_main.h"
#include "syna_system_init.h"
#include "timers.h"
#include "aon_main_registers.h"
#include "aon.h"

//**************************** Macro definitions *******************************

#define HOST_API_VERSION_MAJOR_MSB				0x0
#define HOST_API_VERSION_MAJOR_LSB				0x4
#define HOST_API_VERSION_MINOR 					0x0
#define HOST_API_VERSION_PATCH 					0x0

#define HOST_API_RESET_DELAY					(100)
//**************************** Function definitions ****************************

int not_first_call = 0;

/**
 * @brief  Reads host API & SRSDK version
 *
 * @return SUCCESS/FAILURE
 */
int system_get_host_api_version(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
//	LOG_DEBUG(LOG_MOD_GENERIC, "Call %s()\n", __func__);

	h_api_header_t* header = (h_api_header_t*)p_output;
	header->data_length = 0x4;
	uint8_t* payload = (uint8_t*)&p_output[sizeof(h_api_header_t)];
	payload[0] = 0;
	payload[1] = SDK_VER_MAJOR;
	payload[2] = SDK_VER_MINOR;
	payload[3] = SDK_VER_REVISION;
	vTaskDelay(10);

	LOG_INFO(LOG_MOD_GENERIC, "SRSDK version is: %d.%d.%d\n", SDK_VER_MAJOR, SDK_VER_MINOR, SDK_VER_REVISION);
	LOG_INFO(LOG_MOD_GENERIC, "Host API version is: %d.%d.%d\n", HOST_API_VERSION_MAJOR_LSB, HOST_API_VERSION_MINOR, HOST_API_VERSION_PATCH);

	if (not_first_call)
		return SERVICE_SYSTEM_RC_OK;

	LOG_INFO(LOG_MOD_GENERIC, "Loaded applications are:\n");

#if (CONFIG_UC_PERSON_CLASSIFICATION_ENABLED)
	LOG_INFO(LOG_MOD_GENERIC, "UC Person Classification\n");
#endif
#if (CONFIG_UC_PERSON_DETECTION_ENABLED)
	LOG_INFO(LOG_MOD_GENERIC, "UC Person Detection\n");
#endif
#if (CONFIG_UC_PERSON_SEGMENTATION_ENABLED)
	LOG_INFO(LOG_MOD_GENERIC, "UC Person Segmentation\n");
#endif
#if (CONFIG_UC_PERSON_POSE_DETECTION_ENABLED)
	LOG_INFO(LOG_MOD_GENERIC, "UC Person Pose detection\n");
#endif
#if (CONFIG_UC_AUDIO_MIC_ENABLED)
	LOG_INFO(LOG_MOD_GENERIC, "UC Audio\n");
#endif
#if (CONFIG_UC_JPEG_PREROLL_ENABLED)
	LOG_INFO(LOG_MOD_GENERIC, "UC JPEG Preroll\n");
#endif

	not_first_call = 1;

	return SERVICE_SYSTEM_RC_OK;
}


/**
 * @brief  Reads from hardware register
 *
 * @return SUCCESS/FAILURE
 */
int system_read_register(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	LOG_DEBUG(LOG_MOD_GENERIC, "Call %s()\n", __func__);

#pragma pack(push, 1)

	typedef struct input
	{
		h_api_header_t	header;
		uint32_t     	address;
	} input_t;

#pragma pack(pop)

	uint32_t value;
	input_t p_st_input;
	memcpy(&p_st_input, p_input, sizeof(input_t));

	value = hw_reg_read(p_st_input.address);
	LOG_DEBUG(LOG_MOD_GENERIC, "address = 0x%x, value = 0x%x\n", p_st_input.address, value);

	h_api_header_t* p_header = (h_api_header_t*)p_output;
	p_header->data_length = sizeof(uint32_t); 								// fill response data length in bytes (return type of hw_reg_read)
	memcpy(&p_output[sizeof(h_api_header_t)], &value, sizeof(uint32_t));	// copy response data to output buffer

	return SERVICE_SYSTEM_RC_OK;
}


/**
 * @brief  Writes to hardware register
 *
 * @return SUCCESS/FAILURE
 */
int system_write_register(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	LOG_DEBUG(LOG_MOD_GENERIC, "Call %s()\n", __func__);

#pragma pack(push, 1)

	typedef struct input
	{
		h_api_header_t	header;
		uint32_t     	address;
		uint32_t     	value;
	} input_t;

#pragma pack(pop)

	input_t p_st_input;
	memcpy(&p_st_input, p_input, sizeof(input_t));

	hw_reg_write(p_st_input.address, p_st_input.value);
	LOG_DEBUG(LOG_MOD_GENERIC, "address = 0x%x, value = 0x%x\n", p_st_input.address, p_st_input.value);

	h_api_header_t* header = (h_api_header_t*)p_output;
	header->data_length = 0;												// fill response data length in bytes (return type of hw_reg_write)

	return SERVICE_SYSTEM_RC_OK;
}


/**
 * @brief  Reads host API version
 *
 * @return SUCCESS/FAILURE
 */
int system_get_loaded_apps(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
//	LOG_DEBUG(LOG_MOD_GENERIC, "Call %s()\n", __func__);

	h_api_header_t* header = (h_api_header_t*)p_output;
	header->data_length = 0x0;
	vTaskDelay(10);

	LOG_INFO(LOG_MOD_GENERIC, "\nLoaded applications are:\n");

#if (CONFIG_UC_PERSON_CLASSIFICATION_ENABLED)
	LOG_INFO(LOG_MOD_GENERIC, "UC Person Classification\n");
#endif
#if (CONFIG_UC_PERSON_DETECTION_ENABLED)
	LOG_INFO(LOG_MOD_GENERIC, "UC Person Detection\n");
#endif
#if (CONFIG_UC_PERSON_SEGMENTATION_ENABLED)
	LOG_INFO(LOG_MOD_GENERIC, "UC Person Segmentation\n");
#endif
#if (CONFIG_UC_PERSON_POSE_DETECTION_ENABLED)
	LOG_INFO(LOG_MOD_GENERIC, "UC Person Pose detection\n");
#endif
#if (CONFIG_UC_JPEG_PREROLL_ENABLED)
	LOG_INFO(LOG_MOD_GENERIC, "UC JPEG Preroll\n");
#endif
#if (CONFIG_UC_AUDIO_MIC_ENABLED)
	LOG_INFO(LOG_MOD_GENERIC, "UC Audio\n");
#endif
	return SERVICE_SYSTEM_RC_OK;
}

int system_toggle_crc(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	h_api_header_t* header = (h_api_header_t*)p_output;

	header->data_length = 0x0;
	internal_opcode_toggle_crc();

	return SERVICE_SYSTEM_RC_OK;
}

int system_read_pending_message(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	h_api_header_t* header = (h_api_header_t*)p_output;

	header->data_length = 0x0;
	internal_opcode_read_pending_message();

	return SERVICE_SYSTEM_RC_OK;
}

int sytem_config_active_interface(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	h_api_header_t* header = (h_api_header_t*)p_output;
	uint32_t req_interface = (uint32_t)p_input[sizeof(h_api_header_t)];

	header->data_length = 0x0;
	internal_opcode_config_active_interface(req_interface);

	return SERVICE_SYSTEM_RC_OK;
}

static void sytem_initiate_sw_reset_timer_cb(TimerHandle_t xTimer)
{
	aon_por_set_reset_events(AON_POR_RST_EVENT_SW_RESET_MASK);
	hw_reg_write((GLOBAL_BASE_ADDRESS + GLOBAL_RESET_TRIGGER_OFFSET), 1);

}

static void sytem_initiate_sw_reset_with_timer(uint32_t timer_period_ms)
{
	TimerHandle_t  timer_handle = xTimerCreate(	"Timer1",             		// Text name for the task.  Helps debugging only.  Not used by FreeRTOS.
								timer_period_ms, 							// The period of the timer in ticks.
								pdFALSE,            						// The timer will not auto-reload itself when they expire.
								NULL,
								sytem_initiate_sw_reset_timer_cb);  					// The function to execute when the timer expires.

	if ( timer_handle == NULL ) 											// ensure timer created
	{
		LOG_ERROR(LOG_MOD_GENERIC, "CREATE TIMER ERROR!");					// The timer was not created.
	}
	else
	{
	  if ( xTimerStart( timer_handle, 0 ) != pdPASS )						// Start the timer
	  {
		  LOG_ERROR(LOG_MOD_GENERIC, "START TIMER ERROR!");					// The timer could not be set into the Active state
	  }
	  else
	  {
		  LOG_INFO(LOG_MOD_GENERIC, "Chip Reset in %d MS !!!!\n", timer_period_ms);
	  }
	}
}

/**
 * @fn void sytem_initiate_sw_reset(uint8_t id, uint8_t* p_input, uint8_t* p_output)
 * @brief
 *
 */
int sytem_initiate_sw_reset(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	h_api_header_t* header = (h_api_header_t*)p_output;
	uint32_t req_interface = (uint32_t)p_input[sizeof(h_api_header_t)];

	sytem_initiate_sw_reset_with_timer(HOST_API_RESET_DELAY);

	header->data_length = 0x0;

	return SERVICE_SYSTEM_RC_OK;
}

#endif // CONFIG_MODULE_HOST_API_ENABLED
