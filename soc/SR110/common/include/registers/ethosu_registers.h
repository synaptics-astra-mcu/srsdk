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

#ifndef _ETHOSU_REGISTERS_H_
#define _ETHOSU_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define ETHOSU_S_BASE_ADDRESS                                                       MEMMAP_NPU_BASE_ADDRESS
#define ETHOSU_S_END_ADDRESS                                                        MEMMAP_NPU_END_ADDRESS

#define ETHOSU_NS_BASE_ADDRESS                                                      MEMMAP_NPU_NS_BASE_ADDRESS
#define ETHOSU_NS_END_ADDRESS                                                       MEMMAP_NPU_NS_END_ADDRESS

#define ETHOSU_BASE_ADDRESS                                                         ETHOSU_S_BASE_ADDRESS
#define ETHOSU_END_ADDRESS                                                          ETHOSU_S_END_ADDRESS


#ifdef __cplusplus
}
#endif

#endif // _ETHOSU_REGISTERS_H_
