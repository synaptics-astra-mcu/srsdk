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
* @file service_logger_opcodes.h
* @brief 	host API interface for the logger
* @bug No know bugs.
*/

#ifndef _SERVICE_LOGGER_OPCODES_H_
#define _SERVICE_LOGGER_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#include "logger.h"


//**************************** Macro definitions *******************************

#define OPCODE_LOGGER_DEFAULT_INIT					0x1
#define OPCODE_LOGGER_COSTUME_INIT					0x2
#define OPCODE_LOGGER_UNINIT						0x3
#define OPCODE_LOGGER_MODULE_ENABLE					0x4
#define OPCODE_LOGGER_MODULE_DISABLE				0x5
#define OPCODE_LOGGER_LEVEL_FILTER					0x6
#define OPCODE_LOGGER_GET_MODULES					0x7
#define OPCODE_LOGGER_GET_LEVELS					0x8

//*************************** Function Declarations ****************************

/**
 *  @brief 	Initialize logger with the following default value (all defined in logger.h):
 *  	   	Ascii mode enable, logger mailbox buffer size, modules mask and lowest level to print.
 *  	   	User only defines the interface.
 */
int service_logger_init_default(uint8_t id, uint8_t* p_input, uint8_t* p_output);

/**
 * @brief 	Initialize the logger with user defined values
 */
int service_logger_init_costume(uint8_t id, uint8_t* p_input, uint8_t* p_output);

/**
 * @brief 	Prevent all logs from printing
 */
int service_logger_uninit(uint8_t id, uint8_t* p_input, uint8_t* p_output);

/**
 * @brief	Enable specific module to print (module id defined in logger.h)
 */
int service_logger_module_enable(uint8_t id, uint8_t* p_input, uint8_t* p_output);

/**
 * @brief	Disable specific module to print (module id defined in logger.h)
 */
int service_logger_module_disable(uint8_t id, uint8_t* p_input, uint8_t* p_output);

/**
 * @brief	Prevent print from all logs in lower level then specified
 */
int service_logger_level_filter(uint8_t id, uint8_t* p_input, uint8_t* p_output);

/**
 * @brief	Gives the logger module bitfield array (modules ID defined in logger.h)
 */
int service_logger_get_modules(uint8_t id, uint8_t* p_input, uint8_t* p_output);

/**
 * @brief	Gives back the lowest log level available for print
 */
int service_logger_get_level(uint8_t id, uint8_t* p_input, uint8_t* p_output);

#ifdef __cplusplus
}
#endif
#endif /// _SERVICE_LOGGER_OPCODES_H_

