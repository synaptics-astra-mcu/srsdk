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
* @file     service_img_sensor_opcodes.h
* @brief    host API interface for the img_sensor
* @bug      No known bugs.
*/

#ifndef _SERVICE_IMG_SENSOR_OPCODES_H_
#define _SERVICE_IMG_SENSOR_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#include "img_sensor_common.h"


//**************************** Macro definitions *******************************

#define IMG_SENSOR_OPCODE_SET_REG_VAL               0x1
#define IMG_SENSOR_OPCODE_GET_REG_VAL               0x2

//*************************** Function Declarations ****************************

/**
 *  @brief 	Img Sensor external driver set register value
 */
int service_img_sensor_set_reg_value(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

/**
 * @brief 	Img Sensor external driver get register value
 */
int service_img_sensor_get_reg_value(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);


#ifdef __cplusplus
}
#endif
#endif /// _SERVICE_IMG_SENSOR_OPCODES_H_

