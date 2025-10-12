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


#ifndef _SERVICE_TIMER_OPCODES_H_
#define _SERVICE_TIMER_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>

//**************************** Macro definitions *******************************

#define TIMER_OPCODE_INIT                       0x01
#define TIMER_OPCODE_START_TICKS                0x02
#define TIMER_OPCODE_START_US                   0x03
#define TIMER_OPCODE_WAIT_TICKS                 0x04
#define TIMER_OPCODE_WAIT_US                    0x05
#define TIMER_OPCODE_STOP                       0x06
#define TIMER_OPCODE_GET_STATUS                 0x07
#define TIMER_OPCODE_GET_REMAINING_TICKS        0x08
#define TIMER_OPCODE_GET_TIMEOUT_RANGE_TICKS    0x09
#define TIMER_OPCODE_GET_TIMEOUT_RANGE_US       0x0A
#define TIMER_OPCODE_GET_STATISTICS             0x0B
#define TIMER_OPCODE_CLEAR_STATISTICS           0x0C
#define TIMER_OPCODE_GET_SYSTEM_COUNT           0x0D

//*************************** Function Declarations ****************************
/**
 * @brief
 * @param id
 * @param p_input
 * @param p_output_data
 * @return
 */
int	service_timer_init(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_timer_start_ticks(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_timer_start_us(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_timer_wait_ticks(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_timer_wait_us(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_timer_stop(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_timer_get_status(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_timer_get_remaining_ticks(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_timer_get_timeout_range_ticks(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_timer_get_timeout_range_us(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_timer_get_statistics(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_timer_clear_statistics(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);
int	service_timer_get_system_count(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

#ifdef __cplusplus
}
#endif
#endif /// _SERVICE_TIMER_OPCODES_H_

