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
 * @file	service_fwu.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the FW update service
 */

#ifndef _SERVICE_FW_UPDATE_H_
#define _SERVICE_FW_UPDATE_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include "host_api_utils.h"
#include "service_fw_update_opcodes.h"

//*************************** Function Declarations ****************************
void service_fw_update_task_create(void);

#ifdef __cplusplus
}
#endif

#endif // _SERVICE_FW_UPDATE_H_
