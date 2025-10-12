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

//****************************** Include files *********************************
#include "service_system_opcodes.h"
#include "service_flash_aux.h"
#include "flash_aux.h"
#include "logger.h"
#include "host_api.h"
#include "usb_cdc.h"

//****************************** 	Constants	 *******************************

#define RC_TO_HOST_DATA_ERROR			-2
#define CRC_SIZE						4
#define OFFSET_SIZE						4

#define FLASH_AUX_SIMULATE_MODE 0

//****************************** Static structures *****************************

#pragma pack(push, 1)						// requierd for alignment 

typedef struct write_cmd_input
{
	h_api_header_t header;
	uint32_t offset;
	uint32_t crc;
	uint8_t	data[FLASH_AUX_PAGE_SIZE];
} st_write_cmd_input;

typedef struct read_cmd_input
{
	h_api_header_t 	header;
	uint32_t 		offset;
} st_read_cmd_input;

typedef struct read_flash_id_cmd
{
	h_api_header_t 	header;
	uint32_t 		id;
} st_read_flash_id;

#pragma pack(pop)
#if CONFIG_MODULE_USB_ENABLED
static usb_cdc_performance_mode_t org_usb_perf_mode;
#endif
//**************************** Function definitions ****************************
/**
 * @brief Full header in fw_upadte_service_opcdes.h
 */
int	service_flash_aux_start(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FLASH_AUX_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;
	rc = flash_aux_start();

	ret_header->data_length = FLASH_AUX_RC_SIZE;
	memcpy(p_output + sizeof(h_api_header_t), &rc, FLASH_AUX_RC_SIZE);

	if (rc != FLASH_AUX_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "START ERROR! rc: %ld", rc);
	} else {
#if CONFIG_MODULE_USB_ENABLED
		uint32_t h_api_active_interface = h_api_get_active_interface();
		if (h_api_active_interface == ACTIVE_INTERFACE_USB) {
			org_usb_perf_mode = usb_cdc_get_performance_mode();
			usb_cdc_set_performance_mode(USB_CDC_PERFORMANCE_MODE_DEV_READ_WRITE_HIGH);
		}
#endif
	}
		
	return RC_TO_HOST_API_OK;
}

/**
 * @brief Full header in fw_upadte_service_opcdes.h
 */
int	service_flash_aux_erase_block(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FLASH_AUX_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;
//	st_read_cmd_input *input = (st_read_cmd_input *)p_input;

	LOG_ERROR(LOG_MOD_FLASH_AUX, "Block erase currently not implemented \n");

	rc = FLASH_AUX_RC_NOT_SUPPORTED;
	ret_header->data_length = FLASH_AUX_RC_SIZE;
	memcpy(p_output + sizeof(h_api_header_t), &rc, FLASH_AUX_RC_SIZE);
	return RC_TO_HOST_API_OK;

}

/**
 * @brief Full header in fw_upadte_service_opcdes.h
 */
int	service_flash_aux_erase_sector(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FLASH_AUX_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;
	st_read_cmd_input *input = (st_read_cmd_input *)p_input;
#if !FW_UPDATE_SIMULATE_MODE
	rc = flash_aux_erase(FLASH_AUX_ERASE_SECTOR, input->offset);
#else
	rc = FLASH_AUX_RC_OK;
#endif
	ret_header->data_length = FLASH_AUX_RC_SIZE;
	memcpy(p_output + sizeof(h_api_header_t), &rc, FLASH_AUX_RC_SIZE);

	if(rc != FLASH_AUX_RC_OK)
		LOG_ERROR(LOG_MOD_HOST_API, "ERASE SECTION ERROR! rc: %ld", rc);
	return RC_TO_HOST_API_OK;
}

/**
 * @brief Full header in fw_upadte_service_opcdes.h
 */
int	service_flash_aux_write(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FLASH_AUX_RC_OK;
	h_api_header_t *ret_header = (h_api_header_t *)p_output;
	st_write_cmd_input *input = (st_write_cmd_input *)p_input;
#if !FW_UPDATE_SIMULATE_MODE
	rc = flash_aux_write(input->offset, input->header.data_length - OFFSET_SIZE - CRC_SIZE, input->data, input->crc);
#else
	rc = FLASH_AUX_RC_OK;
#endif

	ret_header->data_length = FLASH_AUX_RC_SIZE;
	memcpy(&p_output[sizeof(h_api_header_t)], &rc, FLASH_AUX_RC_SIZE);

	if (rc != FLASH_AUX_RC_OK)
		LOG_ERROR(LOG_MOD_HOST_API, "WRITING ERROR! rc: %ld\n", rc);
	if(rc == FLASH_AUX_RC_CRC_FAIL_ON_RECEIVE)
		return RC_TO_HOST_DATA_ERROR;
	return RC_TO_HOST_API_OK;
}

/**
 * @brief Full header in fw_upadte_service_opcdes.h
 */
int	service_flash_aux_switch_image(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FLASH_AUX_RC_OK;
	h_api_header_t* ret_data = (h_api_header_t*)p_output;

	rc = flash_aux_reboot();

	// should not get here in case of normal operation
	

	if (rc != FLASH_AUX_RC_OK)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "REBOOT ERROR! rc: %ld", rc);
		ret_data->data_length = FLASH_AUX_RC_SIZE;
		memcpy(&p_output[sizeof(h_api_header_t)], &rc, FLASH_AUX_RC_SIZE);
	}

	return RC_TO_HOST_API_OK;
}

/**
 * @brief Full header in fw_upadte_service_opcdes.h
 */
int	service_flash_aux_read_page(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FLASH_AUX_RC_OK;
	uint8_t data_arr[FLASH_AUX_PAGE_SIZE];
	h_api_header_t* ret_header = (h_api_header_t*)p_output;
	st_read_cmd_input *input = (st_read_cmd_input *)p_input;
#if !FW_UPDATE_SIMULATE_MODE
	rc = flash_aux_read_page(input->offset, FLASH_AUX_PAGE_SIZE, data_arr);
#else
	rc = FLASH_AUX_RC_OK;
#endif
	
	if (rc != FLASH_AUX_RC_OK)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "PAGE READ ERROR!");
		ret_header->data_length = FLASH_AUX_RC_SIZE;
		memcpy(&p_output[sizeof(h_api_header_t)], &rc, FLASH_AUX_RC_SIZE);
		return RC_TO_HOST_API_OK;
	}
	
	// prepare return msg
	ret_header->data_length = FLASH_AUX_PAGE_SIZE * sizeof(uint8_t) ;
	memcpy(&p_output[sizeof(h_api_header_t)], data_arr, FLASH_AUX_PAGE_SIZE * sizeof(uint8_t));
	return RC_TO_HOST_API_OK;
}

int service_flash_aux_read_flash_id(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FLASH_AUX_RC_OK;
	st_read_flash_id* ret_msg = (st_read_flash_id*)p_output;
	ret_msg->id = 0;
	ret_msg->header.data_length = FLASH_AUX_RC_SIZE;

	rc = flash_aux_read_flash_id(&ret_msg->id);

	if (rc != RC_TO_HOST_API_OK)
	{
		LOG_ERROR(LOG_MOD_FLASH_AUX, "Error reading flash id: %ld", rc);
		memset(&p_output[sizeof(h_api_header_t)], 0, FLASH_AUX_RC_SIZE);
		return RC_TO_HOST_API_OK;
	}
	memcpy(&p_output[sizeof(h_api_header_t)], &ret_msg->id, FLASH_AUX_RC_SIZE);
	return RC_TO_HOST_API_OK;
}

int service_flash_aux_init_without_attr(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FLASH_AUX_RC_OK;
	h_api_header_t* ret_msg = (h_api_header_t*)p_output;

	ret_msg->data_length = FLASH_AUX_RC_SIZE;

	rc = flash_aux_init_without_attributes();

	memcpy(&p_output[sizeof(h_api_header_t)], &rc, FLASH_AUX_RC_SIZE);

	return RC_TO_HOST_API_OK;
}

int service_flash_aux_completed_successfully(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FLASH_AUX_RC_OK;
	h_api_header_t* ret_msg = (h_api_header_t*)p_output;

	ret_msg->data_length = FLASH_AUX_RC_SIZE;

	rc = flash_aux_completed_successfully();

	memcpy(&p_output[sizeof(h_api_header_t)], &rc, FLASH_AUX_RC_SIZE);

	return RC_TO_HOST_API_OK;
}
