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

#ifndef _WATCHDOG_SLOWCLK_REGISTERS_H_
#define _WATCHDOG_SLOWCLK_REGISTERS_H_

/* CMSDK watchdog (slowclk instance) register map */
#define WATCHDOG_SLOWCLK_S_BASE_ADDRESS                                            MEMMAP_MCU_WD_SLOWCLK_S_BASE_ADDRESS
#define WATCHDOG_SLOWCLK_S_END_ADDRESS                                             MEMMAP_MCU_WD_SLOWCLK_S_END_ADDRESS

#define WATCHDOG_SLOWCLK_NS_BASE_ADDRESS                                           MEMMAP_MCU_WD_SLOWCLK_NS_BASE_ADDRESS
#define WATCHDOG_SLOWCLK_NS_END_ADDRESS                                            MEMMAP_MCU_WD_SLOWCLK_NS_END_ADDRESS

#define WATCHDOG_SLOWCLK_BASE_ADDRESS                                              WATCHDOG_SLOWCLK_S_BASE_ADDRESS
#define WATCHDOG_SLOWCLK_END_ADDRESS                                               WATCHDOG_SLOWCLK_S_END_ADDRESS

#define WATCHDOG_SLOWCLK_LOAD_OFFSET                                               0x000
#define WATCHDOG_SLOWCLK_VALUE_OFFSET                                              0x004
#define WATCHDOG_SLOWCLK_CTRL_OFFSET                                               0x008
#define WATCHDOG_SLOWCLK_INTCLR_OFFSET                                             0x00C

#define WATCHDOG_SLOWCLK_CTRL_INTEN_MASK                                           (1U << 0)
#define WATCHDOG_SLOWCLK_CTRL_RESEN_MASK                                           (1U << 1)

#endif /* _WATCHDOG_SLOWCLK_REGISTERS_H_ */
