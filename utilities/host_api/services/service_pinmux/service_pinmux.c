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
 * @file   service_pinmux.c
 *
 * @brief  Pin-mux service wrapper for Host API.
 *
 * @details Calls a single pinmux operation handler implemented
 *          inside pinmux.c. This unified handler routes all
 *          opcodes internally.
 */

#include "host_api.h"
#include "service_pinmux.h"
#include "service_pinmux_opcodes.h"
#include "pinmux.h"

/*===========================================================================
 *                              DEFINES
 *===========================================================================*/

#define ERROR_OPCODE_NOT_FOUND    -1

/*===========================================================================
 *                        SERVICE HANDLER FUNCTION
 *===========================================================================*/

/**
 * @brief   Executes a Pin-mux service opcode via unified handler.
 *
 * @param   opcode_id   One of PINMUX_OPCODE_xxx
 * @param   p_input     Input pointer
 * @param   p_output    Output pointer
 *
 * @return  SUCCESS/FAILURE
 */
int service_pinmux_handler(uint8_t opcode_id,
                           uint8_t *p_input,
                           uint8_t *p_output)
{
    int32_t rc;

    /* Call the unified pinmux opcode handler */
    rc = service_pinmux_operate(opcode_id, p_input, p_output);

    /* Inform host API */
    h_api_response_ready(&rc);

    return rc;
}
