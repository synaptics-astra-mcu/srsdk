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

#ifndef _WATCHDOG_REF_REGISTERS_H_
#define _WATCHDOG_REF_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define WATCHDOG_REF_S_BASE_ADDRESS                                                MEMMAP_SWDREF_BASE_ADDRESS
#define WATCHDOG_REF_S_END_ADDRESS                                                 MEMMAP_SWDREF_END_ADDRESS

#define WATCHDOG_REF_BASE_ADDRESS                                                  WATCHDOG_REF_S_BASE_ADDRESS
#define WATCHDOG_REF_END_ADDRESS                                                   WATCHDOG_REF_S_END_ADDRESS


/* Register WRR*/
#define WATCHDOG_REF_WRR_OFFSET                                                    0x000
#define WATCHDOG_REF_WRR_SIZE                                                      32
#define WATCHDOG_REF_WRR_RESET                                                     0x00000000
/*Fields for register WRR*/

/* Field WRR definitions*/
#define WATCHDOG_REF_WRR__WRR_POS                                                  0
#define WATCHDOG_REF_WRR__WRR_WIDTH                                                32
#define WATCHDOG_REF_WRR__WRR_MASK                                                 (0xffffffff << WATCHDOG_REF_WRR__WRR_POS)
#define WATCHDOG_REF_WRR__WRR_SET(x)                                               (((x) & 0xffffffff ) << WATCHDOG_REF_WRR__WRR_POS)
#define WATCHDOG_REF_WRR__WRR_CLEAR                                                (~WATCHDOG_REF_WRR__WRR_MASK)


#ifdef __cplusplus
}
#endif

#endif // _WATCHDOG_REF_REGISTERS_H_
