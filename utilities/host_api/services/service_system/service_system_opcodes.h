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


#ifndef _SERVICE_SYSTEM_OPCODES_H_
#define _SERVICE_SYSTEM_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#include "host_api.h"
#include "logger.h"


//**************************** Macro definitions *******************************

#define SERVICE_SYSTEM_RC_OK				0

#define OPCODE_TOGGLE_CRC_CHECK				0x0
#define OPCODE_HOST_API_VERSION				0x1
#define OPCODE_READ_REGISTER				0x2
#define OPCODE_WRITE_REGISTER				0x3
#define OPCODE_READ_PENDING_MESSAGE			0x4
#define OPCODE_CONFIG_ACTIVE_INTERFACE		0x5
#define OPCODE_GET_LOADED_APPS				0x6
#define OPCODE_INITIATE_SW_RESET			0x7
#define OPCODE_WRITE_I2C_REGISTER           0x8
#define OPCODE_READ_I2C_REGISTER            0x9


//*************************** Function Declarations ****************************

int system_get_host_api_version(uint8_t id, uint8_t* input_data, uint8_t* output);
int system_read_register(uint8_t id, uint8_t* input_data, uint8_t* output);
int system_write_register(uint8_t id, uint8_t* input_data, uint8_t* output);
int system_get_loaded_apps(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int system_toggle_crc(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int system_read_pending_message(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int system_config_active_interface(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int system_initiate_sw_reset(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int system_read_i2c_register(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int system_write_i2c_register(uint8_t id, uint8_t* p_input, uint8_t* p_output);

#ifdef __cplusplus
}
#endif
#endif /// _SERVICE_SYSTEM_OPCODES_H_

