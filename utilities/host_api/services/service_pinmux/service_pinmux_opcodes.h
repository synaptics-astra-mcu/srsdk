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

#include <stdint.h>

/*===========================================================================
 *                              OPCODE DEFINITIONS
 *===========================================================================*/

#define PINMUX_OPCODE_GET_MUX_FUNCTION      0x01
#define PINMUX_OPCODE_GET_STRENGTH          0x02
#define PINMUX_OPCODE_GET_PULL_MODE         0x03
#define PINMUX_OPCODE_GET_SCHMITT_TRIG      0x04
#define PINMUX_OPCODE_GET_HOLD_ENABLE       0x05
#define PINMUX_OPCODE_GET_SLEW_RATE         0x06
#define PINMUX_OPCODE_GET_ENABLE_INPUT      0x07

/*===========================================================================
 *                              API DECLARATION
 *===========================================================================*/

/**
 * @brief   Retrieve information related to pin-mux configuration.
 *
 * @param   opcode      Operation identifier (one of PINMUX_OPCODE_xxx)
 * @param   p_input     Pointer to input structure / data
 * @param   p_output    Pointer to output buffer to store result
 *
 * @return  Status code: 0 = success, <0 = failure
 *
 * @note    The internal handling logic for each opcode is implemented
 *          inside pinmux.c. This header provides a single unified API.
 */
int service_pinmux_operate(uint8_t opcode,
                           uint8_t *p_input,
                           uint8_t *p_output);

#ifdef __cplusplus
}
#endif

#endif /* _SERVICE_PINMUX_OPCODES_H_ */
