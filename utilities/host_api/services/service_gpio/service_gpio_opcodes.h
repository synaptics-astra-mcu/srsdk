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


#ifndef _SERVICE_GPIO_OPCODES_H_
#define _SERVICE_GPIO_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>


//**************************** Macro definitions *******************************

#define GPIO_OPCODE_CONFIG							0x01
#define GPIO_OPCODE_TOGGLE							0x02
#define GPIO_OPCODE_SET								0x03
#define GPIO_OPCODE_CLEAR							0x04
#define GPIO_OPCODE_GET_VAL							0x05
#define GPIO_OPCODE_GET_DIR							0x06


//*************************** Function Declarations ****************************

/**
 * @brief					Configure/retrieve GPIO settings
 * @param id				Opcode id
 * @param p_input		Pointer to input data
 * @param p_output			Pointer to store the value
 * @return					Status code: success/failure
 */
int	service_gpio_config(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_gpio_toggle(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_gpio_set(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_gpio_clear(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_gpio_get_val(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_gpio_get_dir(uint8_t id, uint8_t* p_input, uint8_t* p_output);


#ifdef __cplusplus
}
#endif // __cplusplus

#endif // _SERVICE_GPIO_OPCODES_H_
