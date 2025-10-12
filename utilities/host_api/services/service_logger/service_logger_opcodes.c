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

#include "service_logger.h"
#include "service_logger_opcodes.h"
#include "hw_reg_macro.h"
#include "logger.h"
#include "host_api_utils.h"

//****************************** static structure ******************************

typedef struct logger_init_params{
	h_api_header_t 	header;
	int interface;
	int buffer_size;
	int module_enable;
	int level;
	int ascii_mode;
}logger_init_params_t;

//**************************** Function definitions ****************************
/**
 * full header in service_logger_opcodes.h
 */
int service_logger_init_default(uint8_t id, uint8_t* p_input, uint8_t* p_output){
	int32_t rc = LOGGER_RC_OK;
	int interface = (int)p_input[sizeof(h_api_header_t)];
	h_api_header_t* ret_header = (h_api_header_t*)p_output;

	rc = logger_init(interface, LOGGER_BUFFER_DEFAULT_SIZE, LOGGER_ENABLE_ALL_MODULES,  CONFIG_LOG_LVL_LOWEST_AVAILABLE, LOGGER_DEFAULT_MODE);

	ret_header->data_length = sizeof(uint32_t);
	memcpy(p_output + sizeof(h_api_header_t), &rc, sizeof(uint32_t));
	if (rc != LOGGER_RC_OK)
		LOG_ERROR(LOG_MOD_LOGGER, "[%s] Error rc: %d\n", __FUNCTION__ ,rc);
	return LOGGER_RC_OK;
}

/**
 * full header in service_logger_opcodes.h
 */
int service_logger_init_costume(uint8_t id, uint8_t* p_input, uint8_t* p_output){
	int32_t rc = LOGGER_RC_OK;
	logger_init_params_t *params = (logger_init_params_t *)p_input;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;

	rc = logger_init(params->interface, params->buffer_size, params->module_enable , params->level, params->ascii_mode);

	ret_header->data_length = sizeof(uint32_t);
	memcpy(p_output + sizeof(h_api_header_t), &rc, sizeof(uint32_t));
	if (rc != LOGGER_RC_OK)
		LOG_ERROR(LOG_MOD_LOGGER, "[%s] Error rc: %d\n", __FUNCTION__ ,rc);
	return LOGGER_RC_OK;
}

/**
 * full header in service_logger_opcodes.h
 */
int service_logger_uninit(uint8_t id, uint8_t* p_input, uint8_t* p_output){
	int32_t rc = LOGGER_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;

	logger_release();

	ret_header->data_length = sizeof(uint32_t);
	memcpy(p_output + sizeof(h_api_header_t), &rc, sizeof(uint32_t));
	if (rc != LOGGER_RC_OK)
		LOG_ERROR(LOG_MOD_LOGGER, "[%s] Error rc: %d\n", __FUNCTION__ ,rc);
	return LOGGER_RC_OK;
}

/**
 * full header in service_logger_opcodes.h
 */
int service_logger_module_enable(uint8_t id, uint8_t* p_input, uint8_t* p_output){
	int32_t rc = LOGGER_RC_OK;
	uint8_t module_ID = (uint8_t)p_input[sizeof(h_api_header_t)];
	h_api_header_t* ret_header = (h_api_header_t*)p_output;

	rc = logger_en_module(LOGGER_MODULE_SET, module_ID);

	ret_header->data_length = sizeof(uint32_t);
	memcpy(p_output + sizeof(h_api_header_t), &rc, sizeof(uint32_t));
	if (rc != LOGGER_RC_OK)
		LOG_ERROR(LOG_MOD_LOGGER, "[%s] Error rc: %d\n", __FUNCTION__ ,rc);
	return LOGGER_RC_OK;

}

/**
 * full header in service_logger_opcodes.h
 */
int service_logger_module_disable(uint8_t id, uint8_t* p_input, uint8_t* p_output){
	int32_t rc = LOGGER_RC_OK;
	uint8_t module_ID = (uint8_t)p_input[sizeof(h_api_header_t)];
	h_api_header_t* ret_header = (h_api_header_t*)p_output;

	rc = logger_en_module(LOGGER_MODULE_CLEAR, module_ID);

	ret_header->data_length = sizeof(uint32_t);
	memcpy(p_output + sizeof(h_api_header_t), &rc, sizeof(uint32_t));
	if (rc != LOGGER_RC_OK)
		LOG_ERROR(LOG_MOD_LOGGER, "[%s] Error rc: %d\n", __FUNCTION__ ,rc);
	return LOGGER_RC_OK;
}

/**
 * full header in service_logger_opcodes.h
 */
int service_logger_level_filter(uint8_t id, uint8_t* p_input, uint8_t* p_output){
	int32_t rc = LOGGER_RC_OK;
	uint8_t level = (uint8_t)p_input[sizeof(h_api_header_t)];
	h_api_header_t* ret_header = (h_api_header_t*)p_output;

	rc = logger_set_level(level);

	ret_header->data_length = sizeof(uint32_t);
	memcpy(p_output + sizeof(h_api_header_t), &rc, sizeof(uint32_t));
	if (rc != LOGGER_RC_OK)
		LOG_ERROR(LOG_MOD_LOGGER, "[%s] Error rc: %d\n", __FUNCTION__ ,rc);
	return LOGGER_RC_OK;
}

/**
 * full header in service_logger_opcodes.h
 */
int service_logger_get_modules(uint8_t id, uint8_t* p_input, uint8_t* p_output){
	uint32_t *module_list;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;

	module_list = logger_get_modules_list();

	ret_header->data_length = sizeof(uint32_t) * NUMBER_OF_MODULE_WORDS;
	memcpy(p_output + sizeof(h_api_header_t), module_list, sizeof(uint32_t) * NUMBER_OF_MODULE_WORDS);
	return LOGGER_RC_OK;
}

/**
 * full header in service_logger_opcodes.h
 */
int service_logger_get_level(uint8_t id, uint8_t* p_input, uint8_t* p_output){
	int8_t rc = LOGGER_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;

	rc = logger_get_level();

	ret_header->data_length = sizeof(uint8_t);
	memcpy(p_output + sizeof(h_api_header_t), &rc, sizeof(uint8_t));
	return LOGGER_RC_OK;
}
