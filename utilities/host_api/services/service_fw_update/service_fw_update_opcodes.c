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
 * @file service_fw_update_opcodes.c
 *
 * @brief This file contains all supported opcodes of system service
 */

//****************************** Include files *********************************
#include "service_system_opcodes.h"
#include "service_fw_update.h"
#include "fw_update.h"
#include "logger.h"
#include "host_api.h"
#include "usb_cdc.h"
#include "timers.h"
#include "aon.h"
//********************************** Definitions *******************************
#define RC_TO_HOST_DATA_ERROR	(-2)
#define CRC_SIZE				(4)
#define OFFSET_SIZE				(4)
#define FWUS_SIMULATE_MODE 		(0)

//****************************** Type Defs *************************************
#pragma pack(push, 1)	// Required for alignment

/**
 * @struct start_cmd
 * @brief
 * fw update start command
 */
typedef struct start_cmd
{
	h_api_header_t header;
	uint32_t image_id;
} st_start_cmd;

/**
 * @struct write_cmd
 * @brief
 * fw update write command
 */
typedef struct write_cmd
{
	h_api_header_t header;
	uint32_t image_id;
	uint8_t	data[FW_UPDATE_PAGE_SIZE_IN_BYTES];
} st_write_cmd;

/**
 * @struct finish_cmd
 * @brief
 * fw update finish command
 */
typedef struct finish_cmd
{
	h_api_header_t header;
	uint32_t image_id;
} st_finish_cmd;

/**
 * @struct cancel_cmd
 * @brief
 * fw update cancel command
 */
typedef struct cancel_cmd
{
	h_api_header_t header;
	uint32_t image_id;
} st_cancel_cmd;

/**
 * @struct clean_cmd
 * @brief
 * fw update clean command
 */
typedef struct clean_cmd
{
	h_api_header_t header;
	uint32_t image_id;
} st_clean_cmd;

/**
 * @struct info_cmd
 * @brief
 * fw update get info command
 */
typedef struct info_cmd
{
	h_api_header_t header;
	st_fw_update_info st_info;
} st_info_cmd;

/**
 * @struct state_cmd
 * @brief
 * fw update get state command
 */
typedef struct state_cmd
{
	h_api_header_t header;
	uint32_t state;
} st_state_cmd;

/**
 * @struct failure_cmd
 * @brief
 * fw update get failure command
 */
typedef struct failure_cmd
{
	h_api_header_t header;
	uint32_t failure;
} st_failure_cmd;

/**
 * @struct install_cmd
 * @brief
 *fw update install command
 */
typedef struct install_cmd
{
	h_api_header_t header;
	uint32_t auto_reset;
} st_install_cmd;

/**
 * @struct reject_cmd
 * @brief
 * fw update reject command
 */
typedef struct reject_cmd
{
	h_api_header_t header;
	uint32_t auto_reset;
} st_reject_cmd;

/**
 * @struct component_state_cmd
 * @brief
 * fw update get component state command
 */
typedef struct component_state_cmd
{
	h_api_header_t header;
	uint32_t image_id;
} st_component_state_cmd;

/**
 * @struct component_failure_cmd
 * @brief
 * fw update get component failure command
 */
typedef struct component_failure_cmd
{
	h_api_header_t header;
	uint32_t image_id;
} st_component_failure_cmd;

#pragma pack(pop)

//********************************** Variables *********************************
#if CONFIG_MODULE_USB_ENABLED
static usb_cdc_performance_mode_t org_usb_perf_mode;
#endif
TickType_t reset_timer_period = 100;
TimerHandle_t reset_timer_handle;

//**************************** Functions ****************************************

static void p_reset_timer_callback(TimerHandle_t xExpiredTimer);
static void p_trigger_chip_reset(void);
static void p_trigger_reset_timer(void);

/**
 * @fn int service_fw_update_opcode_start(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * handle opcode 0x01
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_start(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;
	st_start_cmd *input = (st_start_cmd*)p_input;

	rc = fw_update_start(input->image_id);											// execute service command
	ret_header->data_length = FW_UPDATE_RC_SIZE_IN_BYTES; 							// set reply data length
	memcpy(p_output + sizeof(h_api_header_t), &rc, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data
	if (rc != FW_UPDATE_RC_OK) 														// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "START ERROR! rc=%ld", rc);
	}
	else
	{
#if CONFIG_MODULE_USB_ENABLED
		uint32_t h_api_active_interface = h_api_get_active_interface();
		if (h_api_active_interface == ACTIVE_INTERFACE_USB)
		{
			org_usb_perf_mode = usb_cdc_get_performance_mode();
			usb_cdc_set_performance_mode(USB_CDC_PERFORMANCE_MODE_DEV_READ_WRITE_HIGH);
		}
#endif
	}

	return RC_TO_HOST_API_OK;
}

/**
 * @fn int service_fw_update_opcode_write(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x02
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_write(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	h_api_header_t *ret_header = (h_api_header_t *)p_output;
#if !FWUS_SIMULATE_MODE
	st_write_cmd *input = (st_write_cmd *)p_input;

	rc = fw_update_write(input->image_id, (input->header.data_length - sizeof(input->image_id)), input->data); // execute service command
#endif
	ret_header->data_length = FW_UPDATE_RC_SIZE_IN_BYTES; 							// set reply data length
	memcpy(&p_output[sizeof(h_api_header_t)], &rc, FW_UPDATE_RC_SIZE_IN_BYTES);		// set reply data
	if (rc != FW_UPDATE_RC_OK) 														// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "WRITE ERROR! rc=%ld\n", rc);
	}

	return RC_TO_HOST_API_OK;
}

/**
 * @fn int service_fw_update_opcode_finish(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x03
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_finish(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;
	st_finish_cmd *input = (st_finish_cmd*)p_input;

	rc = fw_update_finish(input->image_id);											// execute service command
	ret_header->data_length = FW_UPDATE_RC_SIZE_IN_BYTES; 							// set reply data length
	memcpy(p_output + sizeof(h_api_header_t), &rc, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data
	if (rc != FW_UPDATE_RC_OK) 														// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "FINISH ERROR! rc=%ld", rc);
	}

	return RC_TO_HOST_API_OK;
}

/**
 * @fn int service_fw_update_opcode_install(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x04
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_install(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;
	st_install_cmd *input = (st_install_cmd*)p_input;

	rc = fw_update_install(input->auto_reset);										// execute service command
	ret_header->data_length = FW_UPDATE_RC_SIZE_IN_BYTES; 							// set reply data length
	memcpy(p_output + sizeof(h_api_header_t), &rc, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data
	if (rc != FW_UPDATE_RC_OK) 														// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "INSTALL ERROR! rc=%ld", rc);
	}
	else
	{
		if (input->auto_reset)
		{
			p_trigger_reset_timer();												// trigger chip reset
		}
	}

	return RC_TO_HOST_API_OK;
}

/**
 * @fn int service_fw_update_opcode_cancel(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x05
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_cancel(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;
	st_cancel_cmd *input = (st_cancel_cmd*)p_input;

	rc = fw_update_cancel(input->image_id);											// execute service command
	ret_header->data_length = FW_UPDATE_RC_SIZE_IN_BYTES; 							// set reply data length
	memcpy(p_output + sizeof(h_api_header_t), &rc, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data
	if (rc != FW_UPDATE_RC_OK) 														// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "CANCEL ERROR! rc=%ld", rc);
	}

	return RC_TO_HOST_API_OK;
}

/**
 * @fn int service_fw_update_opcode_reboot(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x06
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_reboot(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;

	rc = fw_update_reboot();														// execute service command
	ret_header->data_length = FW_UPDATE_RC_SIZE_IN_BYTES; 							// set reply data length
	memcpy(p_output + sizeof(h_api_header_t), &rc, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data

	if (rc != FW_UPDATE_RC_OK) 														// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "REBOOT ERROR! rc=%ld", rc);
	}
	else
	{
		p_trigger_reset_timer();													// trigger chip reset
	}

	return RC_TO_HOST_API_OK;
}

/**
 * @fn int service_fw_update_opcode_accept(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x07
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_accept(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;

	rc = fw_update_accept();														// execute service command
	ret_header->data_length = FW_UPDATE_RC_SIZE_IN_BYTES; 							// set reply data length
	memcpy(p_output + sizeof(h_api_header_t), &rc, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data
	if (rc != FW_UPDATE_RC_OK) 														// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "ACCEPT ERROR! rc=%ld", rc);
	}

	return RC_TO_HOST_API_OK;
}

/**
 * @fn int service_fw_update_opcode_reject(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x08
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_reject(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;
	st_reject_cmd *input = (st_reject_cmd*)p_input;

	rc = fw_update_reject(input->auto_reset);										// execute service command
	ret_header->data_length = FW_UPDATE_RC_SIZE_IN_BYTES; 							// set reply data length
	memcpy(p_output + sizeof(h_api_header_t), &rc, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data
	if (rc != FW_UPDATE_RC_OK) 														// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "REJECT ERROR! rc=%ld", rc);
	}
	else
	{
		if (input->auto_reset)
		{
			p_trigger_reset_timer();												// trigger chip reset
		}
	}

	return RC_TO_HOST_API_OK;
}

/**
 * @fn int service_fw_update_opcode_clean(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x09
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_clean(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;
	st_clean_cmd *input = (st_clean_cmd*)p_input;

	rc = fw_update_clean(input->image_id);														// execute service command
	ret_header->data_length = FW_UPDATE_RC_SIZE_IN_BYTES; 						// set reply data length
	memcpy(p_output + sizeof(h_api_header_t), &rc, FW_UPDATE_RC_SIZE_IN_BYTES); // set reply data
	if (rc != FW_UPDATE_RC_OK) 													// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "CLEAN ERROR! rc=%ld", rc);
	}

	return RC_TO_HOST_API_OK;
}

/**
 * @fn int service_fw_update_opcode_get_info(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x0A
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_get_info(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	st_info_cmd* ret_msg = (st_info_cmd*)p_output;

	ret_msg->st_info.fw_version = 0; 														// clear version
	ret_msg->st_info.write_max_num_bytes = 0;												// clear max num bytes
	ret_msg->header.data_length = sizeof(st_fw_update_info);								// set reply data length
	rc = fw_update_get_info(&ret_msg->st_info);												// execute service command
	if (rc != FW_UPDATE_RC_OK) 																// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "GET INFO ERROR! rc=%ld", rc);
	}
	memcpy(&p_output[sizeof(h_api_header_t)], &ret_msg->st_info, sizeof(st_fw_update_info)); // set reply data

	return RC_TO_HOST_API_OK;
}

/**
 * @fn int service_fw_update_opcode_get_state(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x0B
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_get_state(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	st_state_cmd* ret_msg = (st_state_cmd*)p_output;

	ret_msg->state = 0; 																		// clear state
	ret_msg->header.data_length = FW_UPDATE_RC_SIZE_IN_BYTES;									// set reply data length
	rc = fw_update_get_state(&ret_msg->state);													// execute service command
	if (rc != FW_UPDATE_RC_OK) 																	// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "GET STATE ERROR! rc=%ld", rc);
	}
	memcpy(&p_output[sizeof(h_api_header_t)], &ret_msg->state, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data

	return RC_TO_HOST_API_OK;
}

/**
 * @fn int service_fw_update_opcode_get_component_state(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x0C
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_get_component_state(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	st_state_cmd* ret_msg = (st_state_cmd*)p_output;
	st_component_state_cmd *input = (st_component_state_cmd*)p_input;

	ret_msg->state = 0; 																		// clear state
	ret_msg->header.data_length = FW_UPDATE_RC_SIZE_IN_BYTES;									// set reply data length
	rc = fw_update_get_component_state(input->image_id, &ret_msg->state);						// execute service command
	if (rc != FW_UPDATE_RC_OK) 																	// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "GET STATE ERROR! rc=%ld", rc);
	}
	memcpy(&p_output[sizeof(h_api_header_t)], &ret_msg->state, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data

	return RC_TO_HOST_API_OK;
}


/**
 * @fn int service_fw_update_opcode_get_failure(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x0D
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_get_failure(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	st_failure_cmd* ret_msg = (st_failure_cmd*)p_output;

	ret_msg->failure = 0; 																		// clear failure cause
	ret_msg->header.data_length = FW_UPDATE_RC_SIZE_IN_BYTES;									// set reply data length
	rc = fw_update_get_failure(&ret_msg->failure);												// execute service command
	if (rc != FW_UPDATE_RC_OK) 																	// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "GET FAILURE ERROR! rc=%ld", rc);
	}
	memcpy(&p_output[sizeof(h_api_header_t)], &ret_msg->failure, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data

	return RC_TO_HOST_API_OK;
}

/**
 * @fn int service_fw_update_opcode_get_component_failure(uint8_t, uint8_t*, uint8_t*)
 * @brief
 * Handle opcode 0x0E
 * @param id
 * @param p_input
 * @param p_output
 * @return
 */
int	service_fw_update_opcode_get_component_failure(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	st_failure_cmd* ret_msg = (st_failure_cmd*)p_output;
	st_component_failure_cmd *input = (st_component_failure_cmd*)p_input;

	ret_msg->failure = 0; 																		// clear failure cause
	ret_msg->header.data_length = FW_UPDATE_RC_SIZE_IN_BYTES;									// set reply data length
	rc = fw_update_get_component_failure(input->image_id, &ret_msg->failure);					// execute service command
	if (rc != FW_UPDATE_RC_OK) 																	// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "GET FAILURE ERROR! rc=%ld", rc);
	}
	memcpy(&p_output[sizeof(h_api_header_t)], &ret_msg->failure, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data

	return RC_TO_HOST_API_OK;
}

/**
 * @fn void p_timer_callback(TimerHandle_t)
 * @brief
 *
 * @param xExpiredTimer
 */
static void p_reset_timer_callback(TimerHandle_t xExpiredTimer)
 {
	UBaseType_t *puxVariableToIncrement;
	TickType_t xTicksToWait = 100;

	puxVariableToIncrement = ( UBaseType_t * ) pvTimerGetTimerID( xExpiredTimer );	// Obtain the address of the variable to increment from the timer ID.
	( *puxVariableToIncrement )++; 													// Increment the variable to show the timer callback has executed.
	if ( *puxVariableToIncrement == 1 ) 												// If this callback has executed the required number of times, stop the timer.
	{

	  xTimerStop( xExpiredTimer, xTicksToWait); 									// This is called from a timer callback so must not block.
	}

	p_trigger_chip_reset(); 														// trigger chip reset
 }

/**
 * @fn void p_trigger_reset_timer(void)
 * @brief
 *
 */
static void p_trigger_reset_timer(void)
{
	if ( reset_timer_handle == NULL ) 											// do we need to create timer?
	{
		reset_timer_handle = xTimerCreate(	"T1",             					// Text name for the task.  Helps debugging only.  Not used by FreeRTOS.
								reset_timer_period, 							// The period of the timer in ticks.
								pdFALSE,            							// The timer will not auto-reload itself when they expire.
								NULL,        									// A variable incremented by the software timer's callback function
								p_reset_timer_callback);  						// The function to execute when the timer expires.
	}

	if ( reset_timer_handle == NULL ) 											// ensure timer created
	{
		LOG_ERROR(LOG_MOD_HOST_API, "CREATE RESET TIMER ERROR!");	// The timer was not created.
	}
	else
	{
	  if ( xTimerStart( reset_timer_handle, 0 ) != pdPASS )						// Start the timer
	  {
		  LOG_ERROR(LOG_MOD_HOST_API, "START RESET TIMER ERROR!");	// The timer could not be set into the Active state
	  }
	}
}

/**
 * @fn void p_chip_reset(void)
 * @brief
 *
 */
static void p_trigger_chip_reset(void)
{
	aon_por_set_reset_events(AON_POR_RST_EVENT_SW_RESET_MASK);
	hw_reg_write((GLOBAL_BASE_ADDRESS + GLOBAL_RESET_TRIGGER_OFFSET), 1);
}
