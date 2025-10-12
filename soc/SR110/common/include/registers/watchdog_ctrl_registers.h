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

#ifndef _WATCHDOG_CTRL_REGISTERS_H_
#define _WATCHDOG_CTRL_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define WATCHDOG_CTRL_S_BASE_ADDRESS                                                MEMMAP_SWDCTRL_BASE_ADDRESS
#define WATCHDOG_CTRL_S_END_ADDRESS                                                 MEMMAP_SWDCTRL_END_ADDRESS

#define WATCHDOG_CTRL_NS_BASE_ADDRESS                                               MEMMAP_NSWDCTRL_BASE_ADDRESS
#define WATCHDOG_CTRL_NS_END_ADDRESS                                                MEMMAP_NSWDCTRL_END_ADDRESS

#define WATCHDOG_CTRL_BASE_ADDRESS                                                  WATCHDOG_CTRL_S_BASE_ADDRESS
#define WATCHDOG_CTRL_END_ADDRESS                                                   WATCHDOG_CTRL_S_END_ADDRESS


/* Register WCS*/
#define WATCHDOG_CTRL_WCS_OFFSET                                                    0x000
#define WATCHDOG_CTRL_WCS_SIZE                                                      32
#define WATCHDOG_CTRL_WCS_RESET                                                     0x0
/*Fields for register WCS*/

/* Field Reserved_31_3 definitions*/
#define WATCHDOG_CTRL_WCS__Reserved_31_6_POS                                        Reserved
#define WATCHDOG_CTRL_WCS__Reserved_31_6_WIDTH                                      29
#define WATCHDOG_CTRL_WCS__Reserved_31_6_MASK                                       (0xff << WATCHDOG_CTRL_WCS__Reserved_31_6_POS)
#define WATCHDOG_CTRL_WCS__Reserved_31_6_SET(x)                                     (((x) & 0xf ) << WATCHDOG_CTRL_WCS__Reserved_31_6_POS)
#define WATCHDOG_CTRL_WCS__Reserved_31_6_CLEAR                                      (~WATCHDOG_CTRL_WCS__Reserved_31_6_MASK)

/* Field Status definitions*/
#define WATCHDOG_CTRL_WCS__Status_POS                                               1
#define WATCHDOG_CTRL_WCS__Status_WIDTH                                             2
#define WATCHDOG_CTRL_WCS__Status_MASK                                              (0x3 << WATCHDOG_CTRL_WCS__Status_POS)
#define WATCHDOG_CTRL_WCS__Status_SET(x)                                            (((x) & 0x3 ) << WATCHDOG_CTRL_WCS__Status_POS)
#define WATCHDOG_CTRL_WCS__Status_CLEAR                                             (~WATCHDOG_CTRL_WCS__Status_MASK)

/* Field Enable definitions*/
#define WATCHDOG_CTRL_WCS__Enable_POS                                               0
#define WATCHDOG_CTRL_WCS__Enable_WIDTH                                             1
#define WATCHDOG_CTRL_WCS__Enable_MASK                                              (0x1 << WATCHDOG_CTRL_WCS__Enable_POS)
#define WATCHDOG_CTRL_WCS__Enable_SET(x)                                            (((x) & 0x1 ) << WATCHDOG_CTRL_WCS__Enable_POS)
#define WATCHDOG_CTRL_WCS__Enable_CLEAR                                             (~WATCHDOG_CTRL_WCS__Enable_MASK)


/* Register WOR*/
#define WATCHDOG_CTRL_WOR_OFFSET                                                    0x008
#define WATCHDOG_CTRL_WOR_SIZE                                                      32
#define WATCHDOG_CTRL_WOR_RESET                                                     0x00000000
/*Fields for register WOR*/

/* Field WOR definitions*/
#define WATCHDOG_CTRL_WOR__WOR_POS                                                  0
#define WATCHDOG_CTRL_WOR__WOR_WIDTH                                                32
#define WATCHDOG_CTRL_WOR__WOR_MASK                                                 (0xffffffff << WATCHDOG_CTRL_WOR__WOR_POS)
#define WATCHDOG_CTRL_WOR__WOR_SET(x)                                               (((x) & 0xffffffff ) << WATCHDOG_CTRL_WOR__WOR_POS)
#define WATCHDOG_CTRL_WOR__WOR_CLEAR                                                (~WATCHDOG_CTRL_WOR__WOR_MASK)


/* Register WCV_LOW*/
#define WATCHDOG_CTRL_WCV_LOW_OFFSET                                                0x010
#define WATCHDOG_CTRL_WCV_LOW_SIZE                                                  32
#define WATCHDOG_CTRL_WCV_LOW_RESET                                                 0x00000000
/*Fields for register WCV_LOW*/

/* Field WCV_LOW definitions*/
#define WATCHDOG_CTRL_WCV_LOW__WCV_LOW_POS                                          0
#define WATCHDOG_CTRL_WCV_LOW__WCV_LOW_WIDTH                                        32
#define WATCHDOG_CTRL_WCV_LOW__WCV_LOW_MASK                                         (0xffffffff << WATCHDOG_CTRL_WCV_LOW__WCV_LOW_POS)
#define WATCHDOG_CTRL_WCV_LOW__WCV_LOW_SET(x)                                       (((x) & 0xffffffff ) << WATCHDOG_CTRL_WCV_LOW__WCV_LOW_POS)
#define WATCHDOG_CTRL_WCV_LOW__WCV_LOW_CLEAR                                        (~WATCHDOG_CTRL_WCV_LOW__WCV_LOW_MASK)


/* Register WCV_HIGH*/
#define WATCHDOG_CTRL_WCV_HIGH_OFFSET                                               0x014
#define WATCHDOG_CTRL_WCV_HIGH_SIZE                                                 32
#define WATCHDOG_CTRL_WCV_HIGH_RESET                                                0x00000000
/*Fields for register WCV_HIGH*/

/* Field WCV_HIGH definitions*/
#define WATCHDOG_CTRL_WCV_HIGH__WCV_HIGH_POS                                        0
#define WATCHDOG_CTRL_WCV_HIGH__WCV_HIGH_WIDTH                                      32
#define WATCHDOG_CTRL_WCV_HIGH__WCV_HIGH_MASK                                       (0xffffffff << WATCHDOG_CTRL_WCV_HIGH__WCV_HIGH_POS)
#define WATCHDOG_CTRL_WCV_HIGH__WCV_HIGH_SET(x)                                     (((x) & 0xffffffff ) << WATCHDOG_CTRL_WCV_HIGH__WCV_HIGH_POS)
#define WATCHDOG_CTRL_WCV_HIGH__WCV_HIGH_CLEAR                                      (~WATCHDOG_CTRL_WCV_HIGH__WCV_HIGH_MASK)


#ifdef __cplusplus
}
#endif

#endif // _WATCHDOG_CTRL_REGISTERS_H_
