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
 * @file	fw_update_internal.h
 *
 * @brief	This file contains internal definitions, variable and function declarations
 * 		 	of the fw update service
 *
 * @details
 */

#ifndef _FW_UPDATE_INTERNAL_H_
#define _FW_UPDATE_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************
#include <stdio.h>

//**************************** Macro definitions *******************************


//***************************** Type definitions *******************************


//*************************** Variable Declarations ****************************


//*************************** Function Declarations ****************************
int32_t	fw_update_post(void);

#ifdef __cplusplus
}
#endif

#endif	// _FW_UPDATE_INTERNAL_H_
