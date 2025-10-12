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


#ifndef _SERVICE_UC_MANAGER_OPCODES_H_
#define _SERVICE_UC_MANAGER_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#include "logger.h"


//**************************** Macro definitions *******************************

#define OPCODE_CREATE_USECASE 				0x1
#define OPCODE_START_USECASE 				0x2
#define OPCODE_STOP_USECASE 				0x3
#define OPCODE_RESUME_USECASE 				0x4
#define OPCODE_KILL_USECASE 				0x5
#define OPCODE_CONFIG_USECASE 				0x6

#define OPCODE_GEARSWITCH_USECASE			0x7
#define OPCODE_SENDJPEG_USECASE				0x8
#define OPCODE_CONFIGPROGRAMMER_USECASE     0x9

//*************************** Function Declarations ****************************

int uc_manager_create_usecase(uint8_t id, uint8_t* input_data, uint8_t* output);
int uc_manager_start_usecase(uint8_t id, uint8_t* input_data, uint8_t* output);
int uc_manager_stop_usecase(uint8_t id, uint8_t* input_data, uint8_t* output);
int uc_manager_resume_usecase(uint8_t id, uint8_t* input_data, uint8_t* output);
int uc_manager_kill_usecase(uint8_t id, uint8_t* input_data, uint8_t* output);
int uc_manager_config_usecase(uint8_t id, uint8_t* input_data, uint8_t* output);
int uc_manager_gearswitch_usecase(uint8_t id, uint8_t* input_data, uint8_t* output);
int uc_manager_sendjpeg_usecase(uint8_t id, uint8_t* input_data, uint8_t* output);
int uc_manager_configprogrammer_usecase(uint8_t id, uint8_t* input_data, uint8_t* output);
int32_t uc_auto_stop_usecase(void);

#ifdef __cplusplus
}
#endif
#endif /// _SERVICE_UC_MANAGER_OPCODES_H_

