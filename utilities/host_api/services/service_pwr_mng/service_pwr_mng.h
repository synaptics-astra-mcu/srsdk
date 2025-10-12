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
 * @file		service_pwr_mng.h
 *
 * @brief		This header file provides a handler for power manager service opcodes
 */

#ifndef _SERVICE_PWR_MNG_H_
#define _SERVICE_PWR_MNG_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include "host_api_utils.h"
#include "service_pwr_mng_opcodes.h"


//*************************** Function Declarations ****************************

/**
 * @brief Handle power manager service requests
 *
 * @param opcode_id     Opcode id
 * @param p_input  Pointer to the input data
 * @param p_output      Pointer to the output buffer
 *
 * @return 				Status code: success/failure
 */
int service_pwr_mng_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output);


#ifdef __cplusplus
}
#endif // __cplusplus

#endif // _SERVICE_PWR_MNG_H_
