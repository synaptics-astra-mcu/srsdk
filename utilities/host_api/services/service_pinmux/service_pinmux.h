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

#ifndef _SERVICE_PINMUX_H_
#define _SERVICE_PINMUX_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include "host_api_utils.h"
#include "service_pinmux_opcodes.h"   // Contains opcode definitions

//*************************** Function Declarations ****************************

/**
 * @brief Handle pin-mux service requests coming from Host API.
 *
 * @details This function is the entry point used by the Host API service
 *          layer. It forwards the request to the unified pinmux opcode
 *          handler implemented in pinmux.c (service_pinmux_operate()).
 *
 * @param opcode_id     Operation identifier (one of PINMUX_OPCODE_xxx)
 * @param p_input       Pointer to host-provided input data
 * @param p_output      Pointer to buffer for returning output
 *
 * @return              Status code returned by service_pinmux_operate()
 */
int service_pinmux_handler(uint8_t opcode_id,
                           uint8_t *p_input,
                           uint8_t *p_output);

#ifdef __cplusplus
}
#endif

#endif /* _SERVICE_PINMUX_H_ */
