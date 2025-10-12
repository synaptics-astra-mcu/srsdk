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


#ifndef _SERVICE_WATCHDOG_OPCODES_H_
#define _SERVICE_WATCHDOG_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>

//**************************** Macro definitions *******************************

#define WATCHDOG_OPCODE_START                   0x01
#define WATCHDOG_OPCODE_STOP                    0x02
#define WATCHDOG_OPCODE_GET_STATUS				0x03
#define WATCHDOG_OPCODE_REFRESH			    	0x04

//*************************** Function Declarations ****************************
/**
 * @brief
 * @param id
 * @param p_input
 * @param p_output_data
 * @return
 */
int	service_watchdog_start(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_watchdog_stop(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_watchdog_get_status(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_watchdog_refresh(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

#ifdef __cplusplus
}
#endif
#endif /// _SERVICE_WATCHDOG_OPCODES_H_

