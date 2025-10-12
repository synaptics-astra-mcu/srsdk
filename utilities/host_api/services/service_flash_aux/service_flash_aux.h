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
 * @file	service_flash_aux.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the flash auxiliary service
 */

#ifndef _SERVICE_FLASH_AUX_H_
#define _SERVICE_FLASH_AUX_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#include "host_api_utils.h"
#include "service_flash_aux_opcodes.h"


//*************************** Function Declarations ****************************

int service_flash_aux_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output);
//void service_flash_aux_task_create(void);

#ifdef __cplusplus
}
#endif

#endif // __SERVICE_FLASH_AUX_H__

