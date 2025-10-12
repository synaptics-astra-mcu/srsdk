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


#ifndef _SERVICE_PINMUX_OPCODES_H_
#define _SERVICE_PINMUX_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>


//**************************** Macro definitions *******************************

#define PINMUX_OPCODE_GET_MUX_FUNCTION				0x01
#define PINMUX_OPCODE_GET_IS_GPIO					0x02
#define PINMUX_OPCODE_GET_STRENGTH					0x03
#define PINMUX_OPCODE_GET_PULL_MODE					0x04
#define PINMUX_OPCODE_GET_GPIO_NUM					0x05


//*************************** Function Declarations ****************************

/**
 * @brief					Retrieve a value related to pin-mux configuration
 * @param id				Opcode id
 * @param p_input		Pointer to input data
 * @param p_output			Pointer to store the value
 * @return					Status code: success/failure
 */
int	service_pinmux_get_mux_function(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_pinmux_get_is_gpio(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_pinmux_get_strength(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_pinmux_get_pull_mode(uint8_t id, uint8_t* p_input, uint8_t* p_output);
int	service_pinmux_get_gpio_num(uint8_t id, uint8_t* p_input, uint8_t* p_output);


#ifdef __cplusplus
}
#endif // __cplusplus

#endif // _SERVICE_PINMUX_OPCODES_H_
