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
 * @file	mpc_cfg.h
 *
 * @brief	This file implements the memory peripheral configurations
 *
 * @details
 */

#ifndef MPC_CFG_H_
#define MPC_CFG_H_


#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************
#include <stdint.h>
#define CMSIS_device_header "syna_device.h"

//*************************** Function declarations ****************************

/**
 * @brief	    configure the MPC to secure and non secure regions
 * @return	    N/A
 */
int32_t crypto_mpc_init_cfg(void);

#endif /* MPC_CFG_H_ */
