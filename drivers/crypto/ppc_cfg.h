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
 * @file	ppc_cfg.h
 *
 * @brief	This file implements the peripheral configurations
 *
 * @details
 */

#ifndef PPC_CFG_H_
#define PPC_CFG_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>

//*************************** Function declarations ****************************
/**
 * @brief	    configure the PPC to secure and non secure regions
 * @return	    ARM driver return code
 */
int32_t crypto_ppc_init_cfg(void);

#endif /* PPC_CFG_H_ */
