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

#ifndef _AON_MEM_REGISTERS_H_
#define _AON_MEM_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define AON_MEM_S_BASE_ADDRESS                                                      MEMMAP_AON_MEM_BASE_ADDRESS
#define AON_MEM_S_END_ADDRESS                                                       MEMMAP_AON_MEM_END_ADDRESS

#define AON_MEM_NS_BASE_ADDRESS                                                     MEMMAP_AON_MEM_NS_BASE_ADDRESS
#define AON_MEM_NS_END_ADDRESS                                                      MEMMAP_AON_MEM_NS_END_ADDRESS

#define AON_MEM_BASE_ADDRESS                                                        AON_MEM_S_BASE_ADDRESS
#define AON_MEM_END_ADDRESS                                                         AON_MEM_S_END_ADDRESS

/* Register RESET_CAUSE */
/* Register AON_MEM_AON_RESET_CAUSE*/
#define AON_MEM_AON_RESET_CAUSE_OFFSET                                              0x10
#define AON_MEM_AON_RESET_CAUSE_SIZE                                 		    32
#define AON_MEM_AON_RESET_CAUSE_RESET                                		    0x0

#ifdef __cplusplus
}
#endif

#endif // _AON_MEM_REGISTERS_H_
