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
 * @file		service_pwr_mng_opcodes.h
 *
 * @brief		This file contains opcode and function definitions for the host API power manager service
 *
 * @details		Opcodes represent different power management operations like: gear switching, setting different modes and wake up events
 */

#ifndef _SERVICE_PWR_MNG_OPCODES_H_
#define _SERVICE_PWR_MNG_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>


//**************************** Macro definitions *******************************

#define PWR_MNG_OPCODE_G3_G0_WAKE_BY_TIMER							0x01
#define PWR_MNG_OPCODE_G3_G0_WAKE_BY_GPIO							0x02
#define PWR_MNG_OPCODE_G3_G0_G1_WAKE_BY_CDM							0x03
#define PWR_MNG_OPCODE_G3_G0_G1										0x04
#define PWR_MNG_OPCODE_INIT_CAMERA_SENSOR							0x05
#define PWR_MNG_OPCODE_SET_PARAM									0x06
#define PWR_MNG_OPCODE_TRIG_PROGR									0x07
#define PWR_MNG_OPCODE_ENTER_G3_ACTIVE_LOW_POWER					0x08


//*************************** Function Declarations ****************************

/**
 * @brief					Retrieve a value related to power manager configuration
 * @param id				Opcode id
 * @param p_input		Pointer to input data
 * @param p_output			Pointer to store the value
 * @return					Status code: success/failure
 */
int	service_pwr_mng_g3_g0_wake_by_timer(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_pwr_mng_g3_g0_wake_by_gpio(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_pwr_mng_g3_g0_g1_wake_by_cdm(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_pwr_mng_g3_to_g0_to_g1(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_pwr_mng_init_camera_sensor(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_pwr_mng_set_param(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_pwr_mng_trigger_programmer(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_pwr_mng_enter_g3_active_low_power(uint8_t id, uint8_t* p_input, uint8_t* p_output);


#ifdef __cplusplus
}
#endif // __cplusplus

#endif // _SERVICE_PWR_MNG_OPCODES_H_
