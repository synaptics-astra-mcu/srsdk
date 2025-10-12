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

#ifndef _BCM_REGISTERS_H_
#define _BCM_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define BCM_S_BASE_ADDRESS                                                          MEMMAP_BCM_BASE_ADDRESS
#define BCM_S_END_ADDRESS                                                           MEMMAP_BCM_END_ADDRESS

#define BCM_NS_BASE_ADDRESS                                                         MEMMAP_BCM_NS_BASE_ADDRESS
#define BCM_NS_END_ADDRESS                                                          MEMMAP_BCM_NS_END_ADDRESS

#define BCM_BASE_ADDRESS                                                            BCM_S_BASE_ADDRESS
#define BCM_END_ADDRESS                                                             BCM_S_END_ADDRESS


/* Register CMD_PARAM0*/
#define BCM_CMD_PARAM0_OFFSET                                                       0x0
#define BCM_CMD_PARAM0_SIZE                                                         4
#define BCM_CMD_PARAM0_RESET                                                        0x0

/* Fields for register CMD_PARAM0 */

/* Field CMD_PARAM0 definitions */
#define BCM_CMD_PARAM0__CMD_PARAM0_POS                                              0
#define BCM_CMD_PARAM0__CMD_PARAM0_WIDTH                                            32
#define BCM_CMD_PARAM0__CMD_PARAM0_MASK                                             (0xffffffff << BCM_CMD_PARAM0__CMD_PARAM0_POS)
#define BCM_CMD_PARAM0__CMD_PARAM0_SET(x)                                           (((x) & 0xffffffff ) << BCM_CMD_PARAM0__CMD_PARAM0_POS)
#define BCM_CMD_PARAM0__CMD_PARAM0_CLEAR                                            (~BCM_CMD_PARAM0__CMD_PARAM0_MASK)
#define BCM_CMD_PARAM0__CMD_PARAM0_RESET                                            0


/* Register CMD_PARAM1*/
#define BCM_CMD_PARAM1_OFFSET                                                       0x4
#define BCM_CMD_PARAM1_SIZE                                                         4
#define BCM_CMD_PARAM1_RESET                                                        0x0

/* Fields for register CMD_PARAM1 */

/* Field CMD_PARAM1 definitions */
#define BCM_CMD_PARAM1__CMD_PARAM1_POS                                              0
#define BCM_CMD_PARAM1__CMD_PARAM1_WIDTH                                            32
#define BCM_CMD_PARAM1__CMD_PARAM1_MASK                                             (0xffffffff << BCM_CMD_PARAM1__CMD_PARAM1_POS)
#define BCM_CMD_PARAM1__CMD_PARAM1_SET(x)                                           (((x) & 0xffffffff ) << BCM_CMD_PARAM1__CMD_PARAM1_POS)
#define BCM_CMD_PARAM1__CMD_PARAM1_CLEAR                                            (~BCM_CMD_PARAM1__CMD_PARAM1_MASK)
#define BCM_CMD_PARAM1__CMD_PARAM1_RESET                                            0


/* Register CMD_PARAM2*/
#define BCM_CMD_PARAM2_OFFSET                                                       0x8
#define BCM_CMD_PARAM2_SIZE                                                         4
#define BCM_CMD_PARAM2_RESET                                                        0x0

/* Fields for register CMD_PARAM2 */

/* Field CMD_PARAM2 definitions */
#define BCM_CMD_PARAM2__CMD_PARAM2_POS                                              0
#define BCM_CMD_PARAM2__CMD_PARAM2_WIDTH                                            32
#define BCM_CMD_PARAM2__CMD_PARAM2_MASK                                             (0xffffffff << BCM_CMD_PARAM2__CMD_PARAM2_POS)
#define BCM_CMD_PARAM2__CMD_PARAM2_SET(x)                                           (((x) & 0xffffffff ) << BCM_CMD_PARAM2__CMD_PARAM2_POS)
#define BCM_CMD_PARAM2__CMD_PARAM2_CLEAR                                            (~BCM_CMD_PARAM2__CMD_PARAM2_MASK)
#define BCM_CMD_PARAM2__CMD_PARAM2_RESET                                            0


/* Register CMD_PARAM3*/
#define BCM_CMD_PARAM3_OFFSET                                                       0xc
#define BCM_CMD_PARAM3_SIZE                                                         4
#define BCM_CMD_PARAM3_RESET                                                        0x0

/* Fields for register CMD_PARAM3 */

/* Field CMD_PARAM3 definitions */
#define BCM_CMD_PARAM3__CMD_PARAM3_POS                                              0
#define BCM_CMD_PARAM3__CMD_PARAM3_WIDTH                                            32
#define BCM_CMD_PARAM3__CMD_PARAM3_MASK                                             (0xffffffff << BCM_CMD_PARAM3__CMD_PARAM3_POS)
#define BCM_CMD_PARAM3__CMD_PARAM3_SET(x)                                           (((x) & 0xffffffff ) << BCM_CMD_PARAM3__CMD_PARAM3_POS)
#define BCM_CMD_PARAM3__CMD_PARAM3_CLEAR                                            (~BCM_CMD_PARAM3__CMD_PARAM3_MASK)
#define BCM_CMD_PARAM3__CMD_PARAM3_RESET                                            0


/* Register CMD_PARAM4*/
#define BCM_CMD_PARAM4_OFFSET                                                       0x10
#define BCM_CMD_PARAM4_SIZE                                                         4
#define BCM_CMD_PARAM4_RESET                                                        0x0

/* Fields for register CMD_PARAM4 */

/* Field CMD_PARAM4 definitions */
#define BCM_CMD_PARAM4__CMD_PARAM4_POS                                              0
#define BCM_CMD_PARAM4__CMD_PARAM4_WIDTH                                            32
#define BCM_CMD_PARAM4__CMD_PARAM4_MASK                                             (0xffffffff << BCM_CMD_PARAM4__CMD_PARAM4_POS)
#define BCM_CMD_PARAM4__CMD_PARAM4_SET(x)                                           (((x) & 0xffffffff ) << BCM_CMD_PARAM4__CMD_PARAM4_POS)
#define BCM_CMD_PARAM4__CMD_PARAM4_CLEAR                                            (~BCM_CMD_PARAM4__CMD_PARAM4_MASK)
#define BCM_CMD_PARAM4__CMD_PARAM4_RESET                                            0


/* Register CMD_PARAM5*/
#define BCM_CMD_PARAM5_OFFSET                                                       0x14
#define BCM_CMD_PARAM5_SIZE                                                         4
#define BCM_CMD_PARAM5_RESET                                                        0x0

/* Fields for register CMD_PARAM5 */

/* Field CMD_PARAM5 definitions */
#define BCM_CMD_PARAM5__CMD_PARAM5_POS                                              0
#define BCM_CMD_PARAM5__CMD_PARAM5_WIDTH                                            32
#define BCM_CMD_PARAM5__CMD_PARAM5_MASK                                             (0xffffffff << BCM_CMD_PARAM5__CMD_PARAM5_POS)
#define BCM_CMD_PARAM5__CMD_PARAM5_SET(x)                                           (((x) & 0xffffffff ) << BCM_CMD_PARAM5__CMD_PARAM5_POS)
#define BCM_CMD_PARAM5__CMD_PARAM5_CLEAR                                            (~BCM_CMD_PARAM5__CMD_PARAM5_MASK)
#define BCM_CMD_PARAM5__CMD_PARAM5_RESET                                            0


/* Register CMD_PARAM6*/
#define BCM_CMD_PARAM6_OFFSET                                                       0x18
#define BCM_CMD_PARAM6_SIZE                                                         4
#define BCM_CMD_PARAM6_RESET                                                        0x0

/* Fields for register CMD_PARAM6 */

/* Field CMD_PARAM6 definitions */
#define BCM_CMD_PARAM6__CMD_PARAM6_POS                                              0
#define BCM_CMD_PARAM6__CMD_PARAM6_WIDTH                                            32
#define BCM_CMD_PARAM6__CMD_PARAM6_MASK                                             (0xffffffff << BCM_CMD_PARAM6__CMD_PARAM6_POS)
#define BCM_CMD_PARAM6__CMD_PARAM6_SET(x)                                           (((x) & 0xffffffff ) << BCM_CMD_PARAM6__CMD_PARAM6_POS)
#define BCM_CMD_PARAM6__CMD_PARAM6_CLEAR                                            (~BCM_CMD_PARAM6__CMD_PARAM6_MASK)
#define BCM_CMD_PARAM6__CMD_PARAM6_RESET                                            0


/* Register CMD_PARAM7*/
#define BCM_CMD_PARAM7_OFFSET                                                       0x1c
#define BCM_CMD_PARAM7_SIZE                                                         4
#define BCM_CMD_PARAM7_RESET                                                        0x0

/* Fields for register CMD_PARAM7 */

/* Field CMD_PARAM7 definitions */
#define BCM_CMD_PARAM7__CMD_PARAM7_POS                                              0
#define BCM_CMD_PARAM7__CMD_PARAM7_WIDTH                                            32
#define BCM_CMD_PARAM7__CMD_PARAM7_MASK                                             (0xffffffff << BCM_CMD_PARAM7__CMD_PARAM7_POS)
#define BCM_CMD_PARAM7__CMD_PARAM7_SET(x)                                           (((x) & 0xffffffff ) << BCM_CMD_PARAM7__CMD_PARAM7_POS)
#define BCM_CMD_PARAM7__CMD_PARAM7_CLEAR                                            (~BCM_CMD_PARAM7__CMD_PARAM7_MASK)
#define BCM_CMD_PARAM7__CMD_PARAM7_RESET                                            0


/* Register CMD_PARAM8*/
#define BCM_CMD_PARAM8_OFFSET                                                       0x20
#define BCM_CMD_PARAM8_SIZE                                                         4
#define BCM_CMD_PARAM8_RESET                                                        0x0

/* Fields for register CMD_PARAM8 */

/* Field CMD_PARAM8 definitions */
#define BCM_CMD_PARAM8__CMD_PARAM8_POS                                              0
#define BCM_CMD_PARAM8__CMD_PARAM8_WIDTH                                            32
#define BCM_CMD_PARAM8__CMD_PARAM8_MASK                                             (0xffffffff << BCM_CMD_PARAM8__CMD_PARAM8_POS)
#define BCM_CMD_PARAM8__CMD_PARAM8_SET(x)                                           (((x) & 0xffffffff ) << BCM_CMD_PARAM8__CMD_PARAM8_POS)
#define BCM_CMD_PARAM8__CMD_PARAM8_CLEAR                                            (~BCM_CMD_PARAM8__CMD_PARAM8_MASK)
#define BCM_CMD_PARAM8__CMD_PARAM8_RESET                                            0


/* Register CMD_PARAM9*/
#define BCM_CMD_PARAM9_OFFSET                                                       0x24
#define BCM_CMD_PARAM9_SIZE                                                         4
#define BCM_CMD_PARAM9_RESET                                                        0x0

/* Fields for register CMD_PARAM9 */

/* Field CMD_PARAM9 definitions */
#define BCM_CMD_PARAM9__CMD_PARAM9_POS                                              0
#define BCM_CMD_PARAM9__CMD_PARAM9_WIDTH                                            32
#define BCM_CMD_PARAM9__CMD_PARAM9_MASK                                             (0xffffffff << BCM_CMD_PARAM9__CMD_PARAM9_POS)
#define BCM_CMD_PARAM9__CMD_PARAM9_SET(x)                                           (((x) & 0xffffffff ) << BCM_CMD_PARAM9__CMD_PARAM9_POS)
#define BCM_CMD_PARAM9__CMD_PARAM9_CLEAR                                            (~BCM_CMD_PARAM9__CMD_PARAM9_MASK)
#define BCM_CMD_PARAM9__CMD_PARAM9_RESET                                            0


/* Register CMD_PARAM10*/
#define BCM_CMD_PARAM10_OFFSET                                                      0x28
#define BCM_CMD_PARAM10_SIZE                                                        4
#define BCM_CMD_PARAM10_RESET                                                       0x0

/* Fields for register CMD_PARAM10 */

/* Field CMD_PARAM10 definitions */
#define BCM_CMD_PARAM10__CMD_PARAM10_POS                                            0
#define BCM_CMD_PARAM10__CMD_PARAM10_WIDTH                                          32
#define BCM_CMD_PARAM10__CMD_PARAM10_MASK                                           (0xffffffff << BCM_CMD_PARAM10__CMD_PARAM10_POS)
#define BCM_CMD_PARAM10__CMD_PARAM10_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_PARAM10__CMD_PARAM10_POS)
#define BCM_CMD_PARAM10__CMD_PARAM10_CLEAR                                          (~BCM_CMD_PARAM10__CMD_PARAM10_MASK)
#define BCM_CMD_PARAM10__CMD_PARAM10_RESET                                          0


/* Register CMD_PARAM11*/
#define BCM_CMD_PARAM11_OFFSET                                                      0x2c
#define BCM_CMD_PARAM11_SIZE                                                        4
#define BCM_CMD_PARAM11_RESET                                                       0x0

/* Fields for register CMD_PARAM11 */

/* Field CMD_PARAM11 definitions */
#define BCM_CMD_PARAM11__CMD_PARAM11_POS                                            0
#define BCM_CMD_PARAM11__CMD_PARAM11_WIDTH                                          32
#define BCM_CMD_PARAM11__CMD_PARAM11_MASK                                           (0xffffffff << BCM_CMD_PARAM11__CMD_PARAM11_POS)
#define BCM_CMD_PARAM11__CMD_PARAM11_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_PARAM11__CMD_PARAM11_POS)
#define BCM_CMD_PARAM11__CMD_PARAM11_CLEAR                                          (~BCM_CMD_PARAM11__CMD_PARAM11_MASK)
#define BCM_CMD_PARAM11__CMD_PARAM11_RESET                                          0


/* Register CMD_PARAM12*/
#define BCM_CMD_PARAM12_OFFSET                                                      0x30
#define BCM_CMD_PARAM12_SIZE                                                        4
#define BCM_CMD_PARAM12_RESET                                                       0x0

/* Fields for register CMD_PARAM12 */

/* Field CMD_PARAM12 definitions */
#define BCM_CMD_PARAM12__CMD_PARAM12_POS                                            0
#define BCM_CMD_PARAM12__CMD_PARAM12_WIDTH                                          32
#define BCM_CMD_PARAM12__CMD_PARAM12_MASK                                           (0xffffffff << BCM_CMD_PARAM12__CMD_PARAM12_POS)
#define BCM_CMD_PARAM12__CMD_PARAM12_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_PARAM12__CMD_PARAM12_POS)
#define BCM_CMD_PARAM12__CMD_PARAM12_CLEAR                                          (~BCM_CMD_PARAM12__CMD_PARAM12_MASK)
#define BCM_CMD_PARAM12__CMD_PARAM12_RESET                                          0


/* Register CMD_PARAM13*/
#define BCM_CMD_PARAM13_OFFSET                                                      0x34
#define BCM_CMD_PARAM13_SIZE                                                        4
#define BCM_CMD_PARAM13_RESET                                                       0x0

/* Fields for register CMD_PARAM13 */

/* Field CMD_PARAM13 definitions */
#define BCM_CMD_PARAM13__CMD_PARAM13_POS                                            0
#define BCM_CMD_PARAM13__CMD_PARAM13_WIDTH                                          32
#define BCM_CMD_PARAM13__CMD_PARAM13_MASK                                           (0xffffffff << BCM_CMD_PARAM13__CMD_PARAM13_POS)
#define BCM_CMD_PARAM13__CMD_PARAM13_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_PARAM13__CMD_PARAM13_POS)
#define BCM_CMD_PARAM13__CMD_PARAM13_CLEAR                                          (~BCM_CMD_PARAM13__CMD_PARAM13_MASK)
#define BCM_CMD_PARAM13__CMD_PARAM13_RESET                                          0


/* Register CMD_PARAM14*/
#define BCM_CMD_PARAM14_OFFSET                                                      0x38
#define BCM_CMD_PARAM14_SIZE                                                        4
#define BCM_CMD_PARAM14_RESET                                                       0x0

/* Fields for register CMD_PARAM14 */

/* Field CMD_PARAM14 definitions */
#define BCM_CMD_PARAM14__CMD_PARAM14_POS                                            0
#define BCM_CMD_PARAM14__CMD_PARAM14_WIDTH                                          32
#define BCM_CMD_PARAM14__CMD_PARAM14_MASK                                           (0xffffffff << BCM_CMD_PARAM14__CMD_PARAM14_POS)
#define BCM_CMD_PARAM14__CMD_PARAM14_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_PARAM14__CMD_PARAM14_POS)
#define BCM_CMD_PARAM14__CMD_PARAM14_CLEAR                                          (~BCM_CMD_PARAM14__CMD_PARAM14_MASK)
#define BCM_CMD_PARAM14__CMD_PARAM14_RESET                                          0


/* Register CMD_PARAM15*/
#define BCM_CMD_PARAM15_OFFSET                                                      0x3c
#define BCM_CMD_PARAM15_SIZE                                                        4
#define BCM_CMD_PARAM15_RESET                                                       0x0

/* Fields for register CMD_PARAM15 */

/* Field CMD_PARAM15 definitions */
#define BCM_CMD_PARAM15__CMD_PARAM15_POS                                            0
#define BCM_CMD_PARAM15__CMD_PARAM15_WIDTH                                          32
#define BCM_CMD_PARAM15__CMD_PARAM15_MASK                                           (0xffffffff << BCM_CMD_PARAM15__CMD_PARAM15_POS)
#define BCM_CMD_PARAM15__CMD_PARAM15_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_PARAM15__CMD_PARAM15_POS)
#define BCM_CMD_PARAM15__CMD_PARAM15_CLEAR                                          (~BCM_CMD_PARAM15__CMD_PARAM15_MASK)
#define BCM_CMD_PARAM15__CMD_PARAM15_RESET                                          0


/* Register CMD*/
#define BCM_CMD_OFFSET                                                              0x40
#define BCM_CMD_SIZE                                                                4
#define BCM_CMD_RESET                                                               0x0

/* Fields for register CMD */

/* Field CMD definitions */
#define BCM_CMD__CMD_POS                                                            0
#define BCM_CMD__CMD_WIDTH                                                          16
#define BCM_CMD__CMD_MASK                                                           (0xffff << BCM_CMD__CMD_POS)
#define BCM_CMD__CMD_SET(x)                                                         (((x) & 0xffff ) << BCM_CMD__CMD_POS)
#define BCM_CMD__CMD_CLEAR                                                          (~BCM_CMD__CMD_MASK)
#define BCM_CMD__CMD_RESET                                                          0


/* Register CMD_RET_STATUS*/
#define BCM_CMD_RET_STATUS_OFFSET                                                   0x80
#define BCM_CMD_RET_STATUS_SIZE                                                     4
#define BCM_CMD_RET_STATUS_RESET                                                    0x0

/* Fields for register CMD_RET_STATUS */

/* Field CMD_RET_STATUS definitions */
#define BCM_CMD_RET_STATUS__CMD_RET_STATUS_POS                                      0
#define BCM_CMD_RET_STATUS__CMD_RET_STATUS_WIDTH                                    32
#define BCM_CMD_RET_STATUS__CMD_RET_STATUS_MASK                                     (0xffffffff << BCM_CMD_RET_STATUS__CMD_RET_STATUS_POS)
#define BCM_CMD_RET_STATUS__CMD_RET_STATUS_SET(x)                                   (((x) & 0xffffffff ) << BCM_CMD_RET_STATUS__CMD_RET_STATUS_POS)
#define BCM_CMD_RET_STATUS__CMD_RET_STATUS_CLEAR                                    (~BCM_CMD_RET_STATUS__CMD_RET_STATUS_MASK)
#define BCM_CMD_RET_STATUS__CMD_RET_STATUS_RESET                                    0


/* Register CMD_STATUS0*/
#define BCM_CMD_STATUS0_OFFSET                                                      0x84
#define BCM_CMD_STATUS0_SIZE                                                        4
#define BCM_CMD_STATUS0_RESET                                                       0x0

/* Fields for register CMD_STATUS0 */

/* Field CMD_STATUS0 definitions */
#define BCM_CMD_STATUS0__CMD_STATUS0_POS                                            0
#define BCM_CMD_STATUS0__CMD_STATUS0_WIDTH                                          32
#define BCM_CMD_STATUS0__CMD_STATUS0_MASK                                           (0xffffffff << BCM_CMD_STATUS0__CMD_STATUS0_POS)
#define BCM_CMD_STATUS0__CMD_STATUS0_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_STATUS0__CMD_STATUS0_POS)
#define BCM_CMD_STATUS0__CMD_STATUS0_CLEAR                                          (~BCM_CMD_STATUS0__CMD_STATUS0_MASK)
#define BCM_CMD_STATUS0__CMD_STATUS0_RESET                                          0


/* Register CMD_STATUS1*/
#define BCM_CMD_STATUS1_OFFSET                                                      0x88
#define BCM_CMD_STATUS1_SIZE                                                        4
#define BCM_CMD_STATUS1_RESET                                                       0x0

/* Fields for register CMD_STATUS1 */

/* Field CMD_STATUS1 definitions */
#define BCM_CMD_STATUS1__CMD_STATUS1_POS                                            0
#define BCM_CMD_STATUS1__CMD_STATUS1_WIDTH                                          32
#define BCM_CMD_STATUS1__CMD_STATUS1_MASK                                           (0xffffffff << BCM_CMD_STATUS1__CMD_STATUS1_POS)
#define BCM_CMD_STATUS1__CMD_STATUS1_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_STATUS1__CMD_STATUS1_POS)
#define BCM_CMD_STATUS1__CMD_STATUS1_CLEAR                                          (~BCM_CMD_STATUS1__CMD_STATUS1_MASK)
#define BCM_CMD_STATUS1__CMD_STATUS1_RESET                                          0


/* Register CMD_STATUS2*/
#define BCM_CMD_STATUS2_OFFSET                                                      0x8c
#define BCM_CMD_STATUS2_SIZE                                                        4
#define BCM_CMD_STATUS2_RESET                                                       0x0

/* Fields for register CMD_STATUS2 */

/* Field CMD_STATUS2 definitions */
#define BCM_CMD_STATUS2__CMD_STATUS2_POS                                            0
#define BCM_CMD_STATUS2__CMD_STATUS2_WIDTH                                          32
#define BCM_CMD_STATUS2__CMD_STATUS2_MASK                                           (0xffffffff << BCM_CMD_STATUS2__CMD_STATUS2_POS)
#define BCM_CMD_STATUS2__CMD_STATUS2_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_STATUS2__CMD_STATUS2_POS)
#define BCM_CMD_STATUS2__CMD_STATUS2_CLEAR                                          (~BCM_CMD_STATUS2__CMD_STATUS2_MASK)
#define BCM_CMD_STATUS2__CMD_STATUS2_RESET                                          0


/* Register CMD_STATUS3*/
#define BCM_CMD_STATUS3_OFFSET                                                      0x90
#define BCM_CMD_STATUS3_SIZE                                                        4
#define BCM_CMD_STATUS3_RESET                                                       0x0

/* Fields for register CMD_STATUS3 */

/* Field CMD_STATUS3 definitions */
#define BCM_CMD_STATUS3__CMD_STATUS3_POS                                            0
#define BCM_CMD_STATUS3__CMD_STATUS3_WIDTH                                          32
#define BCM_CMD_STATUS3__CMD_STATUS3_MASK                                           (0xffffffff << BCM_CMD_STATUS3__CMD_STATUS3_POS)
#define BCM_CMD_STATUS3__CMD_STATUS3_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_STATUS3__CMD_STATUS3_POS)
#define BCM_CMD_STATUS3__CMD_STATUS3_CLEAR                                          (~BCM_CMD_STATUS3__CMD_STATUS3_MASK)
#define BCM_CMD_STATUS3__CMD_STATUS3_RESET                                          0


/* Register CMD_STATUS4*/
#define BCM_CMD_STATUS4_OFFSET                                                      0x94
#define BCM_CMD_STATUS4_SIZE                                                        4
#define BCM_CMD_STATUS4_RESET                                                       0x0

/* Fields for register CMD_STATUS4 */

/* Field CMD_STATUS4 definitions */
#define BCM_CMD_STATUS4__CMD_STATUS4_POS                                            0
#define BCM_CMD_STATUS4__CMD_STATUS4_WIDTH                                          32
#define BCM_CMD_STATUS4__CMD_STATUS4_MASK                                           (0xffffffff << BCM_CMD_STATUS4__CMD_STATUS4_POS)
#define BCM_CMD_STATUS4__CMD_STATUS4_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_STATUS4__CMD_STATUS4_POS)
#define BCM_CMD_STATUS4__CMD_STATUS4_CLEAR                                          (~BCM_CMD_STATUS4__CMD_STATUS4_MASK)
#define BCM_CMD_STATUS4__CMD_STATUS4_RESET                                          0


/* Register CMD_STATUS5*/
#define BCM_CMD_STATUS5_OFFSET                                                      0x98
#define BCM_CMD_STATUS5_SIZE                                                        4
#define BCM_CMD_STATUS5_RESET                                                       0x0

/* Fields for register CMD_STATUS5 */

/* Field CMD_STATUS5 definitions */
#define BCM_CMD_STATUS5__CMD_STATUS5_POS                                            0
#define BCM_CMD_STATUS5__CMD_STATUS5_WIDTH                                          32
#define BCM_CMD_STATUS5__CMD_STATUS5_MASK                                           (0xffffffff << BCM_CMD_STATUS5__CMD_STATUS5_POS)
#define BCM_CMD_STATUS5__CMD_STATUS5_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_STATUS5__CMD_STATUS5_POS)
#define BCM_CMD_STATUS5__CMD_STATUS5_CLEAR                                          (~BCM_CMD_STATUS5__CMD_STATUS5_MASK)
#define BCM_CMD_STATUS5__CMD_STATUS5_RESET                                          0


/* Register CMD_STATUS6*/
#define BCM_CMD_STATUS6_OFFSET                                                      0x9c
#define BCM_CMD_STATUS6_SIZE                                                        4
#define BCM_CMD_STATUS6_RESET                                                       0x0

/* Fields for register CMD_STATUS6 */

/* Field CMD_STATUS6 definitions */
#define BCM_CMD_STATUS6__CMD_STATUS6_POS                                            0
#define BCM_CMD_STATUS6__CMD_STATUS6_WIDTH                                          32
#define BCM_CMD_STATUS6__CMD_STATUS6_MASK                                           (0xffffffff << BCM_CMD_STATUS6__CMD_STATUS6_POS)
#define BCM_CMD_STATUS6__CMD_STATUS6_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_STATUS6__CMD_STATUS6_POS)
#define BCM_CMD_STATUS6__CMD_STATUS6_CLEAR                                          (~BCM_CMD_STATUS6__CMD_STATUS6_MASK)
#define BCM_CMD_STATUS6__CMD_STATUS6_RESET                                          0


/* Register CMD_STATUS7*/
#define BCM_CMD_STATUS7_OFFSET                                                      0xa0
#define BCM_CMD_STATUS7_SIZE                                                        4
#define BCM_CMD_STATUS7_RESET                                                       0x0

/* Fields for register CMD_STATUS7 */

/* Field CMD_STATUS7 definitions */
#define BCM_CMD_STATUS7__CMD_STATUS7_POS                                            0
#define BCM_CMD_STATUS7__CMD_STATUS7_WIDTH                                          32
#define BCM_CMD_STATUS7__CMD_STATUS7_MASK                                           (0xffffffff << BCM_CMD_STATUS7__CMD_STATUS7_POS)
#define BCM_CMD_STATUS7__CMD_STATUS7_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_STATUS7__CMD_STATUS7_POS)
#define BCM_CMD_STATUS7__CMD_STATUS7_CLEAR                                          (~BCM_CMD_STATUS7__CMD_STATUS7_MASK)
#define BCM_CMD_STATUS7__CMD_STATUS7_RESET                                          0


/* Register CMD_STATUS8*/
#define BCM_CMD_STATUS8_OFFSET                                                      0xa4
#define BCM_CMD_STATUS8_SIZE                                                        4
#define BCM_CMD_STATUS8_RESET                                                       0x0

/* Fields for register CMD_STATUS8 */

/* Field CMD_STATUS8 definitions */
#define BCM_CMD_STATUS8__CMD_STATUS8_POS                                            0
#define BCM_CMD_STATUS8__CMD_STATUS8_WIDTH                                          32
#define BCM_CMD_STATUS8__CMD_STATUS8_MASK                                           (0xffffffff << BCM_CMD_STATUS8__CMD_STATUS8_POS)
#define BCM_CMD_STATUS8__CMD_STATUS8_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_STATUS8__CMD_STATUS8_POS)
#define BCM_CMD_STATUS8__CMD_STATUS8_CLEAR                                          (~BCM_CMD_STATUS8__CMD_STATUS8_MASK)
#define BCM_CMD_STATUS8__CMD_STATUS8_RESET                                          0


/* Register CMD_STATUS9*/
#define BCM_CMD_STATUS9_OFFSET                                                      0xa8
#define BCM_CMD_STATUS9_SIZE                                                        4
#define BCM_CMD_STATUS9_RESET                                                       0x0

/* Fields for register CMD_STATUS9 */

/* Field CMD_STATUS9 definitions */
#define BCM_CMD_STATUS9__CMD_STATUS9_POS                                            0
#define BCM_CMD_STATUS9__CMD_STATUS9_WIDTH                                          32
#define BCM_CMD_STATUS9__CMD_STATUS9_MASK                                           (0xffffffff << BCM_CMD_STATUS9__CMD_STATUS9_POS)
#define BCM_CMD_STATUS9__CMD_STATUS9_SET(x)                                         (((x) & 0xffffffff ) << BCM_CMD_STATUS9__CMD_STATUS9_POS)
#define BCM_CMD_STATUS9__CMD_STATUS9_CLEAR                                          (~BCM_CMD_STATUS9__CMD_STATUS9_MASK)
#define BCM_CMD_STATUS9__CMD_STATUS9_RESET                                          0


/* Register CMD_STATUS10*/
#define BCM_CMD_STATUS10_OFFSET                                                     0xac
#define BCM_CMD_STATUS10_SIZE                                                       4
#define BCM_CMD_STATUS10_RESET                                                      0x0

/* Fields for register CMD_STATUS10 */

/* Field CMD_STATUS10 definitions */
#define BCM_CMD_STATUS10__CMD_STATUS10_POS                                          0
#define BCM_CMD_STATUS10__CMD_STATUS10_WIDTH                                        32
#define BCM_CMD_STATUS10__CMD_STATUS10_MASK                                         (0xffffffff << BCM_CMD_STATUS10__CMD_STATUS10_POS)
#define BCM_CMD_STATUS10__CMD_STATUS10_SET(x)                                       (((x) & 0xffffffff ) << BCM_CMD_STATUS10__CMD_STATUS10_POS)
#define BCM_CMD_STATUS10__CMD_STATUS10_CLEAR                                        (~BCM_CMD_STATUS10__CMD_STATUS10_MASK)
#define BCM_CMD_STATUS10__CMD_STATUS10_RESET                                        0


/* Register CMD_STATUS11*/
#define BCM_CMD_STATUS11_OFFSET                                                     0xb0
#define BCM_CMD_STATUS11_SIZE                                                       4
#define BCM_CMD_STATUS11_RESET                                                      0x0

/* Fields for register CMD_STATUS11 */

/* Field CMD_STATUS11 definitions */
#define BCM_CMD_STATUS11__CMD_STATUS11_POS                                          0
#define BCM_CMD_STATUS11__CMD_STATUS11_WIDTH                                        32
#define BCM_CMD_STATUS11__CMD_STATUS11_MASK                                         (0xffffffff << BCM_CMD_STATUS11__CMD_STATUS11_POS)
#define BCM_CMD_STATUS11__CMD_STATUS11_SET(x)                                       (((x) & 0xffffffff ) << BCM_CMD_STATUS11__CMD_STATUS11_POS)
#define BCM_CMD_STATUS11__CMD_STATUS11_CLEAR                                        (~BCM_CMD_STATUS11__CMD_STATUS11_MASK)
#define BCM_CMD_STATUS11__CMD_STATUS11_RESET                                        0


/* Register CMD_STATUS12*/
#define BCM_CMD_STATUS12_OFFSET                                                     0xb4
#define BCM_CMD_STATUS12_SIZE                                                       4
#define BCM_CMD_STATUS12_RESET                                                      0x0

/* Fields for register CMD_STATUS12 */

/* Field CMD_STATUS12 definitions */
#define BCM_CMD_STATUS12__CMD_STATUS12_POS                                          0
#define BCM_CMD_STATUS12__CMD_STATUS12_WIDTH                                        32
#define BCM_CMD_STATUS12__CMD_STATUS12_MASK                                         (0xffffffff << BCM_CMD_STATUS12__CMD_STATUS12_POS)
#define BCM_CMD_STATUS12__CMD_STATUS12_SET(x)                                       (((x) & 0xffffffff ) << BCM_CMD_STATUS12__CMD_STATUS12_POS)
#define BCM_CMD_STATUS12__CMD_STATUS12_CLEAR                                        (~BCM_CMD_STATUS12__CMD_STATUS12_MASK)
#define BCM_CMD_STATUS12__CMD_STATUS12_RESET                                        0


/* Register CMD_STATUS13*/
#define BCM_CMD_STATUS13_OFFSET                                                     0xb8
#define BCM_CMD_STATUS13_SIZE                                                       4
#define BCM_CMD_STATUS13_RESET                                                      0x0

/* Fields for register CMD_STATUS13 */

/* Field CMD_STATUS13 definitions */
#define BCM_CMD_STATUS13__CMD_STATUS13_POS                                          0
#define BCM_CMD_STATUS13__CMD_STATUS13_WIDTH                                        32
#define BCM_CMD_STATUS13__CMD_STATUS13_MASK                                         (0xffffffff << BCM_CMD_STATUS13__CMD_STATUS13_POS)
#define BCM_CMD_STATUS13__CMD_STATUS13_SET(x)                                       (((x) & 0xffffffff ) << BCM_CMD_STATUS13__CMD_STATUS13_POS)
#define BCM_CMD_STATUS13__CMD_STATUS13_CLEAR                                        (~BCM_CMD_STATUS13__CMD_STATUS13_MASK)
#define BCM_CMD_STATUS13__CMD_STATUS13_RESET                                        0


/* Register CMD_STATUS14*/
#define BCM_CMD_STATUS14_OFFSET                                                     0xbc
#define BCM_CMD_STATUS14_SIZE                                                       4
#define BCM_CMD_STATUS14_RESET                                                      0x0

/* Fields for register CMD_STATUS14 */

/* Field CMD_STATUS14 definitions */
#define BCM_CMD_STATUS14__CMD_STATUS14_POS                                          0
#define BCM_CMD_STATUS14__CMD_STATUS14_WIDTH                                        32
#define BCM_CMD_STATUS14__CMD_STATUS14_MASK                                         (0xffffffff << BCM_CMD_STATUS14__CMD_STATUS14_POS)
#define BCM_CMD_STATUS14__CMD_STATUS14_SET(x)                                       (((x) & 0xffffffff ) << BCM_CMD_STATUS14__CMD_STATUS14_POS)
#define BCM_CMD_STATUS14__CMD_STATUS14_CLEAR                                        (~BCM_CMD_STATUS14__CMD_STATUS14_MASK)
#define BCM_CMD_STATUS14__CMD_STATUS14_RESET                                        0


/* Register CMD_STATUS15*/
#define BCM_CMD_STATUS15_OFFSET                                                     0xc0
#define BCM_CMD_STATUS15_SIZE                                                       4
#define BCM_CMD_STATUS15_RESET                                                      0x0

/* Fields for register CMD_STATUS15 */

/* Field CMD_STATUS15 definitions */
#define BCM_CMD_STATUS15__CMD_STATUS15_POS                                          0
#define BCM_CMD_STATUS15__CMD_STATUS15_WIDTH                                        32
#define BCM_CMD_STATUS15__CMD_STATUS15_MASK                                         (0xffffffff << BCM_CMD_STATUS15__CMD_STATUS15_POS)
#define BCM_CMD_STATUS15__CMD_STATUS15_SET(x)                                       (((x) & 0xffffffff ) << BCM_CMD_STATUS15__CMD_STATUS15_POS)
#define BCM_CMD_STATUS15__CMD_STATUS15_CLEAR                                        (~BCM_CMD_STATUS15__CMD_STATUS15_MASK)
#define BCM_CMD_STATUS15__CMD_STATUS15_RESET                                        0


/* Register CMD_FIFO_STATUS*/
#define BCM_CMD_FIFO_STATUS_OFFSET                                                  0xc4
#define BCM_CMD_FIFO_STATUS_SIZE                                                    4
#define BCM_CMD_FIFO_STATUS_RESET                                                   0x0

/* Fields for register CMD_FIFO_STATUS */

/* Field CMD_CNTR definitions */
#define BCM_CMD_FIFO_STATUS__CMD_CNTR_POS                                           0
#define BCM_CMD_FIFO_STATUS__CMD_CNTR_WIDTH                                         3
#define BCM_CMD_FIFO_STATUS__CMD_CNTR_MASK                                          (0x7 << BCM_CMD_FIFO_STATUS__CMD_CNTR_POS)
#define BCM_CMD_FIFO_STATUS__CMD_CNTR_SET(x)                                        (((x) & 0x7 ) << BCM_CMD_FIFO_STATUS__CMD_CNTR_POS)
#define BCM_CMD_FIFO_STATUS__CMD_CNTR_CLEAR                                         (~BCM_CMD_FIFO_STATUS__CMD_CNTR_MASK)
#define BCM_CMD_FIFO_STATUS__CMD_CNTR_RESET                                         0

/* Field CMD_STATUS definitions */
#define BCM_CMD_FIFO_STATUS__CMD_STATUS_POS                                         8
#define BCM_CMD_FIFO_STATUS__CMD_STATUS_WIDTH                                       8
#define BCM_CMD_FIFO_STATUS__CMD_STATUS_MASK                                        (0xff << BCM_CMD_FIFO_STATUS__CMD_STATUS_POS)
#define BCM_CMD_FIFO_STATUS__CMD_STATUS_SET(x)                                      (((x) & 0xff ) << BCM_CMD_FIFO_STATUS__CMD_STATUS_POS)
#define BCM_CMD_FIFO_STATUS__CMD_STATUS_CLEAR                                       (~BCM_CMD_FIFO_STATUS__CMD_STATUS_MASK)
#define BCM_CMD_FIFO_STATUS__CMD_STATUS_RESET                                       0


/* Register HST_INTERRUPT_RST*/
#define BCM_HST_INTERRUPT_RST_OFFSET                                                0xc8
#define BCM_HST_INTERRUPT_RST_SIZE                                                  4
#define BCM_HST_INTERRUPT_RST_RESET                                                 0x0

/* Fields for register HST_INTERRUPT_RST */

/* Field SP_CMD_CMPLT definitions */
#define BCM_HST_INTERRUPT_RST__SP_CMD_CMPLT_POS                                     0
#define BCM_HST_INTERRUPT_RST__SP_CMD_CMPLT_WIDTH                                   1
#define BCM_HST_INTERRUPT_RST__SP_CMD_CMPLT_MASK                                    (0x1 << BCM_HST_INTERRUPT_RST__SP_CMD_CMPLT_POS)
#define BCM_HST_INTERRUPT_RST__SP_CMD_CMPLT_SET(x)                                  (((x) & 0x1 ) << BCM_HST_INTERRUPT_RST__SP_CMD_CMPLT_POS)
#define BCM_HST_INTERRUPT_RST__SP_CMD_CMPLT_CLEAR                                   (~BCM_HST_INTERRUPT_RST__SP_CMD_CMPLT_MASK)
#define BCM_HST_INTERRUPT_RST__SP_CMD_CMPLT_RESET                                   0

/* Field HST_ADDR_RANGE definitions */
#define BCM_HST_INTERRUPT_RST__HST_ADDR_RANGE_POS                                   16
#define BCM_HST_INTERRUPT_RST__HST_ADDR_RANGE_WIDTH                                 1
#define BCM_HST_INTERRUPT_RST__HST_ADDR_RANGE_MASK                                  (0x1 << BCM_HST_INTERRUPT_RST__HST_ADDR_RANGE_POS)
#define BCM_HST_INTERRUPT_RST__HST_ADDR_RANGE_SET(x)                                (((x) & 0x1 ) << BCM_HST_INTERRUPT_RST__HST_ADDR_RANGE_POS)
#define BCM_HST_INTERRUPT_RST__HST_ADDR_RANGE_CLEAR                                 (~BCM_HST_INTERRUPT_RST__HST_ADDR_RANGE_MASK)
#define BCM_HST_INTERRUPT_RST__HST_ADDR_RANGE_RESET                                 0

/* Field HST_QUEUE_FULL_ACCESS definitions */
#define BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_ACCESS_POS                            17
#define BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_ACCESS_WIDTH                          1
#define BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_ACCESS_MASK                           (0x1 << BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_ACCESS_POS)
#define BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_ACCESS_SET(x)                         (((x) & 0x1 ) << BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_ACCESS_POS)
#define BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_ACCESS_CLEAR                          (~BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_ACCESS_MASK)
#define BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_ACCESS_RESET                          0

/* Field HST_QUEUE_FULL definitions */
#define BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_POS                                   18
#define BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_WIDTH                                 1
#define BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_MASK                                  (0x1 << BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_POS)
#define BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_SET(x)                                (((x) & 0x1 ) << BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_POS)
#define BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_CLEAR                                 (~BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_MASK)
#define BCM_HST_INTERRUPT_RST__HST_QUEUE_FULL_RESET                                 0


/* Register HST_INTERRUPT_MASK*/
#define BCM_HST_INTERRUPT_MASK_OFFSET                                               0xcc
#define BCM_HST_INTERRUPT_MASK_SIZE                                                 4
#define BCM_HST_INTERRUPT_MASK_RESET                                                0xffffffff

/* Fields for register HST_INTERRUPT_MASK */

/* Field HST_INTERRUPT_MASK definitions */
#define BCM_HST_INTERRUPT_MASK__HST_INTERRUPT_MASK_POS                              0
#define BCM_HST_INTERRUPT_MASK__HST_INTERRUPT_MASK_WIDTH                            32
#define BCM_HST_INTERRUPT_MASK__HST_INTERRUPT_MASK_MASK                             (0xffffffff << BCM_HST_INTERRUPT_MASK__HST_INTERRUPT_MASK_POS)
#define BCM_HST_INTERRUPT_MASK__HST_INTERRUPT_MASK_SET(x)                           (((x) & 0xffffffff ) << BCM_HST_INTERRUPT_MASK__HST_INTERRUPT_MASK_POS)
#define BCM_HST_INTERRUPT_MASK__HST_INTERRUPT_MASK_CLEAR                            (~BCM_HST_INTERRUPT_MASK__HST_INTERRUPT_MASK_MASK)
#define BCM_HST_INTERRUPT_MASK__HST_INTERRUPT_MASK_RESET                            ffffffff


/* Register HST_EXCEPT_ADDR*/
#define BCM_HST_EXCEPT_ADDR_OFFSET                                                  0xd0
#define BCM_HST_EXCEPT_ADDR_SIZE                                                    4
#define BCM_HST_EXCEPT_ADDR_RESET                                                   0x0

/* Fields for register HST_EXCEPT_ADDR */

/* Field HST_EXCEPT_ADDR definitions */
#define BCM_HST_EXCEPT_ADDR__HST_EXCEPT_ADDR_POS                                    0
#define BCM_HST_EXCEPT_ADDR__HST_EXCEPT_ADDR_WIDTH                                  32
#define BCM_HST_EXCEPT_ADDR__HST_EXCEPT_ADDR_MASK                                   (0xffffffff << BCM_HST_EXCEPT_ADDR__HST_EXCEPT_ADDR_POS)
#define BCM_HST_EXCEPT_ADDR__HST_EXCEPT_ADDR_SET(x)                                 (((x) & 0xffffffff ) << BCM_HST_EXCEPT_ADDR__HST_EXCEPT_ADDR_POS)
#define BCM_HST_EXCEPT_ADDR__HST_EXCEPT_ADDR_CLEAR                                  (~BCM_HST_EXCEPT_ADDR__HST_EXCEPT_ADDR_MASK)
#define BCM_HST_EXCEPT_ADDR__HST_EXCEPT_ADDR_RESET                                  0


/* Register HST_TRUST*/
#define BCM_HST_TRUST_OFFSET                                                        0xd4
#define BCM_HST_TRUST_SIZE                                                          4
#define BCM_HST_TRUST_RESET                                                         0x0

/* Fields for register HST_TRUST */

/* Field HST_TRUST definitions */
#define BCM_HST_TRUST__HST_TRUST_POS                                                0
#define BCM_HST_TRUST__HST_TRUST_WIDTH                                              32
#define BCM_HST_TRUST__HST_TRUST_MASK                                               (0xffffffff << BCM_HST_TRUST__HST_TRUST_POS)
#define BCM_HST_TRUST__HST_TRUST_SET(x)                                             (((x) & 0xffffffff ) << BCM_HST_TRUST__HST_TRUST_POS)
#define BCM_HST_TRUST__HST_TRUST_CLEAR                                              (~BCM_HST_TRUST__HST_TRUST_MASK)
#define BCM_HST_TRUST__HST_TRUST_RESET                                              0


/* Register BCM_ID*/
#define BCM_BCM_ID_OFFSET                                                           0xd8
#define BCM_BCM_ID_SIZE                                                             4
#define BCM_BCM_ID_RESET                                                            0x0

/* Fields for register BCM_ID */

/* Field BCM_ID definitions */
#define BCM_BCM_ID__BCM_ID_POS                                                      0
#define BCM_BCM_ID__BCM_ID_WIDTH                                                    32
#define BCM_BCM_ID__BCM_ID_MASK                                                     (0xffffffff << BCM_BCM_ID__BCM_ID_POS)
#define BCM_BCM_ID__BCM_ID_SET(x)                                                   (((x) & 0xffffffff ) << BCM_BCM_ID__BCM_ID_POS)
#define BCM_BCM_ID__BCM_ID_CLEAR                                                    (~BCM_BCM_ID__BCM_ID_MASK)
#define BCM_BCM_ID__BCM_ID_RESET                                                    0


/* Register BCM_REV*/
#define BCM_BCM_REV_OFFSET                                                          0xdc
#define BCM_BCM_REV_SIZE                                                            4
#define BCM_BCM_REV_RESET                                                           0x0

/* Fields for register BCM_REV */

/* Field BCM_REV definitions */
#define BCM_BCM_REV__BCM_REV_POS                                                    0
#define BCM_BCM_REV__BCM_REV_WIDTH                                                  32
#define BCM_BCM_REV__BCM_REV_MASK                                                   (0xffffffff << BCM_BCM_REV__BCM_REV_POS)
#define BCM_BCM_REV__BCM_REV_SET(x)                                                 (((x) & 0xffffffff ) << BCM_BCM_REV__BCM_REV_POS)
#define BCM_BCM_REV__BCM_REV_CLEAR                                                  (~BCM_BCM_REV__BCM_REV_MASK)
#define BCM_BCM_REV__BCM_REV_RESET                                                  0


/* Register CONTEXT_STATUS*/
#define BCM_CONTEXT_STATUS_OFFSET                                                   0xe0
#define BCM_CONTEXT_STATUS_SIZE                                                     4
#define BCM_CONTEXT_STATUS_RESET                                                    0x0

/* Fields for register CONTEXT_STATUS */

/* Field CONTEXT_STATUS definitions */
#define BCM_CONTEXT_STATUS__CONTEXT_STATUS_POS                                      0
#define BCM_CONTEXT_STATUS__CONTEXT_STATUS_WIDTH                                    32
#define BCM_CONTEXT_STATUS__CONTEXT_STATUS_MASK                                     (0xffffffff << BCM_CONTEXT_STATUS__CONTEXT_STATUS_POS)
#define BCM_CONTEXT_STATUS__CONTEXT_STATUS_SET(x)                                   (((x) & 0xffffffff ) << BCM_CONTEXT_STATUS__CONTEXT_STATUS_POS)
#define BCM_CONTEXT_STATUS__CONTEXT_STATUS_CLEAR                                    (~BCM_CONTEXT_STATUS__CONTEXT_STATUS_MASK)
#define BCM_CONTEXT_STATUS__CONTEXT_STATUS_RESET                                    0


/* Register SP_INTERRUPT_SET*/
#define BCM_SP_INTERRUPT_SET_OFFSET                                                 0x210
#define BCM_SP_INTERRUPT_SET_SIZE                                                   4
#define BCM_SP_INTERRUPT_SET_RESET                                                  0x0

/* Fields for register SP_INTERRUPT_SET */

/* Field ENG_INT definitions */
#define BCM_SP_INTERRUPT_SET__ENG_INT_POS                                           0
#define BCM_SP_INTERRUPT_SET__ENG_INT_WIDTH                                         1
#define BCM_SP_INTERRUPT_SET__ENG_INT_MASK                                          (0x1 << BCM_SP_INTERRUPT_SET__ENG_INT_POS)
#define BCM_SP_INTERRUPT_SET__ENG_INT_SET(x)                                        (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__ENG_INT_POS)
#define BCM_SP_INTERRUPT_SET__ENG_INT_CLEAR                                         (~BCM_SP_INTERRUPT_SET__ENG_INT_MASK)
#define BCM_SP_INTERRUPT_SET__ENG_INT_RESET                                         0

/* Field CMD_REG_OCCUPIED definitions */
#define BCM_SP_INTERRUPT_SET__CMD_REG_OCCUPIED_POS                                  1
#define BCM_SP_INTERRUPT_SET__CMD_REG_OCCUPIED_WIDTH                                1
#define BCM_SP_INTERRUPT_SET__CMD_REG_OCCUPIED_MASK                                 (0x1 << BCM_SP_INTERRUPT_SET__CMD_REG_OCCUPIED_POS)
#define BCM_SP_INTERRUPT_SET__CMD_REG_OCCUPIED_SET(x)                               (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__CMD_REG_OCCUPIED_POS)
#define BCM_SP_INTERRUPT_SET__CMD_REG_OCCUPIED_CLEAR                                (~BCM_SP_INTERRUPT_SET__CMD_REG_OCCUPIED_MASK)
#define BCM_SP_INTERRUPT_SET__CMD_REG_OCCUPIED_RESET                                0

/* Field SYS_ADDR_RANGE definitions */
#define BCM_SP_INTERRUPT_SET__SYS_ADDR_RANGE_POS                                    2
#define BCM_SP_INTERRUPT_SET__SYS_ADDR_RANGE_WIDTH                                  1
#define BCM_SP_INTERRUPT_SET__SYS_ADDR_RANGE_MASK                                   (0x1 << BCM_SP_INTERRUPT_SET__SYS_ADDR_RANGE_POS)
#define BCM_SP_INTERRUPT_SET__SYS_ADDR_RANGE_SET(x)                                 (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__SYS_ADDR_RANGE_POS)
#define BCM_SP_INTERRUPT_SET__SYS_ADDR_RANGE_CLEAR                                  (~BCM_SP_INTERRUPT_SET__SYS_ADDR_RANGE_MASK)
#define BCM_SP_INTERRUPT_SET__SYS_ADDR_RANGE_RESET                                  0

/* Field MEMC_ADDR_RANGE definitions */
#define BCM_SP_INTERRUPT_SET__MEMC_ADDR_RANGE_POS                                   3
#define BCM_SP_INTERRUPT_SET__MEMC_ADDR_RANGE_WIDTH                                 1
#define BCM_SP_INTERRUPT_SET__MEMC_ADDR_RANGE_MASK                                  (0x1 << BCM_SP_INTERRUPT_SET__MEMC_ADDR_RANGE_POS)
#define BCM_SP_INTERRUPT_SET__MEMC_ADDR_RANGE_SET(x)                                (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__MEMC_ADDR_RANGE_POS)
#define BCM_SP_INTERRUPT_SET__MEMC_ADDR_RANGE_CLEAR                                 (~BCM_SP_INTERRUPT_SET__MEMC_ADDR_RANGE_MASK)
#define BCM_SP_INTERRUPT_SET__MEMC_ADDR_RANGE_RESET                                 0

/* Field MEMC_ERR_SBE definitions */
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_SBE_POS                                      4
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_SBE_WIDTH                                    1
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_SBE_MASK                                     (0x1 << BCM_SP_INTERRUPT_SET__MEMC_ERR_SBE_POS)
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_SBE_SET(x)                                   (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__MEMC_ERR_SBE_POS)
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_SBE_CLEAR                                    (~BCM_SP_INTERRUPT_SET__MEMC_ERR_SBE_MASK)
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_SBE_RESET                                    0

/* Field MEMC_ERR_DBE definitions */
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_DBE_POS                                      5
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_DBE_WIDTH                                    1
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_DBE_MASK                                     (0x1 << BCM_SP_INTERRUPT_SET__MEMC_ERR_DBE_POS)
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_DBE_SET(x)                                   (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__MEMC_ERR_DBE_POS)
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_DBE_CLEAR                                    (~BCM_SP_INTERRUPT_SET__MEMC_ERR_DBE_MASK)
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_DBE_RESET                                    0

/* Field MEMC_ERR_PAR definitions */
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_PAR_POS                                      6
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_PAR_WIDTH                                    1
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_PAR_MASK                                     (0x1 << BCM_SP_INTERRUPT_SET__MEMC_ERR_PAR_POS)
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_PAR_SET(x)                                   (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__MEMC_ERR_PAR_POS)
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_PAR_CLEAR                                    (~BCM_SP_INTERRUPT_SET__MEMC_ERR_PAR_MASK)
#define BCM_SP_INTERRUPT_SET__MEMC_ERR_PAR_RESET                                    0

/* Field BCM_ID_ERR definitions */
#define BCM_SP_INTERRUPT_SET__BCM_ID_ERR_POS                                        7
#define BCM_SP_INTERRUPT_SET__BCM_ID_ERR_WIDTH                                      1
#define BCM_SP_INTERRUPT_SET__BCM_ID_ERR_MASK                                       (0x1 << BCM_SP_INTERRUPT_SET__BCM_ID_ERR_POS)
#define BCM_SP_INTERRUPT_SET__BCM_ID_ERR_SET(x)                                     (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__BCM_ID_ERR_POS)
#define BCM_SP_INTERRUPT_SET__BCM_ID_ERR_CLEAR                                      (~BCM_SP_INTERRUPT_SET__BCM_ID_ERR_MASK)
#define BCM_SP_INTERRUPT_SET__BCM_ID_ERR_RESET                                      0

/* Field HST_ADDR_RANGE definitions */
#define BCM_SP_INTERRUPT_SET__HST_ADDR_RANGE_POS                                    9
#define BCM_SP_INTERRUPT_SET__HST_ADDR_RANGE_WIDTH                                  1
#define BCM_SP_INTERRUPT_SET__HST_ADDR_RANGE_MASK                                   (0x1 << BCM_SP_INTERRUPT_SET__HST_ADDR_RANGE_POS)
#define BCM_SP_INTERRUPT_SET__HST_ADDR_RANGE_SET(x)                                 (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__HST_ADDR_RANGE_POS)
#define BCM_SP_INTERRUPT_SET__HST_ADDR_RANGE_CLEAR                                  (~BCM_SP_INTERRUPT_SET__HST_ADDR_RANGE_MASK)
#define BCM_SP_INTERRUPT_SET__HST_ADDR_RANGE_RESET                                  0

/* Field TRUST_REG_RD definitions */
#define BCM_SP_INTERRUPT_SET__TRUST_REG_RD_POS                                      10
#define BCM_SP_INTERRUPT_SET__TRUST_REG_RD_WIDTH                                    1
#define BCM_SP_INTERRUPT_SET__TRUST_REG_RD_MASK                                     (0x1 << BCM_SP_INTERRUPT_SET__TRUST_REG_RD_POS)
#define BCM_SP_INTERRUPT_SET__TRUST_REG_RD_SET(x)                                   (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__TRUST_REG_RD_POS)
#define BCM_SP_INTERRUPT_SET__TRUST_REG_RD_CLEAR                                    (~BCM_SP_INTERRUPT_SET__TRUST_REG_RD_MASK)
#define BCM_SP_INTERRUPT_SET__TRUST_REG_RD_RESET                                    0

/* Field ENG_SLVERR definitions */
#define BCM_SP_INTERRUPT_SET__ENG_SLVERR_POS                                        11
#define BCM_SP_INTERRUPT_SET__ENG_SLVERR_WIDTH                                      1
#define BCM_SP_INTERRUPT_SET__ENG_SLVERR_MASK                                       (0x1 << BCM_SP_INTERRUPT_SET__ENG_SLVERR_POS)
#define BCM_SP_INTERRUPT_SET__ENG_SLVERR_SET(x)                                     (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__ENG_SLVERR_POS)
#define BCM_SP_INTERRUPT_SET__ENG_SLVERR_CLEAR                                      (~BCM_SP_INTERRUPT_SET__ENG_SLVERR_MASK)
#define BCM_SP_INTERRUPT_SET__ENG_SLVERR_RESET                                      0

/* Field SOC_PWR_MONITOR definitions */
#define BCM_SP_INTERRUPT_SET__SOC_PWR_MONITOR_POS                                   12
#define BCM_SP_INTERRUPT_SET__SOC_PWR_MONITOR_WIDTH                                 1
#define BCM_SP_INTERRUPT_SET__SOC_PWR_MONITOR_MASK                                  (0x1 << BCM_SP_INTERRUPT_SET__SOC_PWR_MONITOR_POS)
#define BCM_SP_INTERRUPT_SET__SOC_PWR_MONITOR_SET(x)                                (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__SOC_PWR_MONITOR_POS)
#define BCM_SP_INTERRUPT_SET__SOC_PWR_MONITOR_CLEAR                                 (~BCM_SP_INTERRUPT_SET__SOC_PWR_MONITOR_MASK)
#define BCM_SP_INTERRUPT_SET__SOC_PWR_MONITOR_RESET                                 0

/* Field SOC_SIDE_CHANNEL definitions */
#define BCM_SP_INTERRUPT_SET__SOC_SIDE_CHANNEL_POS                                  13
#define BCM_SP_INTERRUPT_SET__SOC_SIDE_CHANNEL_WIDTH                                1
#define BCM_SP_INTERRUPT_SET__SOC_SIDE_CHANNEL_MASK                                 (0x1 << BCM_SP_INTERRUPT_SET__SOC_SIDE_CHANNEL_POS)
#define BCM_SP_INTERRUPT_SET__SOC_SIDE_CHANNEL_SET(x)                               (((x) & 0x1 ) << BCM_SP_INTERRUPT_SET__SOC_SIDE_CHANNEL_POS)
#define BCM_SP_INTERRUPT_SET__SOC_SIDE_CHANNEL_CLEAR                                (~BCM_SP_INTERRUPT_SET__SOC_SIDE_CHANNEL_MASK)
#define BCM_SP_INTERRUPT_SET__SOC_SIDE_CHANNEL_RESET                                0


/* Register SP_SRAM_CTRL*/
#define BCM_SP_SRAM_CTRL_OFFSET                                                     0x214
#define BCM_SP_SRAM_CTRL_SIZE                                                       4
#define BCM_SP_SRAM_CTRL_RESET                                                      0x0

/* Fields for register SP_SRAM_CTRL */

/* Field MEMC_REMAP definitions */
#define BCM_SP_SRAM_CTRL__MEMC_REMAP_POS                                            0
#define BCM_SP_SRAM_CTRL__MEMC_REMAP_WIDTH                                          1
#define BCM_SP_SRAM_CTRL__MEMC_REMAP_MASK                                           (0x1 << BCM_SP_SRAM_CTRL__MEMC_REMAP_POS)
#define BCM_SP_SRAM_CTRL__MEMC_REMAP_SET(x)                                         (((x) & 0x1 ) << BCM_SP_SRAM_CTRL__MEMC_REMAP_POS)
#define BCM_SP_SRAM_CTRL__MEMC_REMAP_CLEAR                                          (~BCM_SP_SRAM_CTRL__MEMC_REMAP_MASK)
#define BCM_SP_SRAM_CTRL__MEMC_REMAP_RESET                                          0


/* Register SP_INTERRUPT_RST*/
#define BCM_SP_INTERRUPT_RST_OFFSET                                                 0x218
#define BCM_SP_INTERRUPT_RST_SIZE                                                   4
#define BCM_SP_INTERRUPT_RST_RESET                                                  0x0

/* Fields for register SP_INTERRUPT_RST */

/* Field ENG_INT definitions */
#define BCM_SP_INTERRUPT_RST__ENG_INT_POS                                           0
#define BCM_SP_INTERRUPT_RST__ENG_INT_WIDTH                                         1
#define BCM_SP_INTERRUPT_RST__ENG_INT_MASK                                          (0x1 << BCM_SP_INTERRUPT_RST__ENG_INT_POS)
#define BCM_SP_INTERRUPT_RST__ENG_INT_SET(x)                                        (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__ENG_INT_POS)
#define BCM_SP_INTERRUPT_RST__ENG_INT_CLEAR                                         (~BCM_SP_INTERRUPT_RST__ENG_INT_MASK)
#define BCM_SP_INTERRUPT_RST__ENG_INT_RESET                                         0

/* Field CMD_REG_OCCUPIED definitions */
#define BCM_SP_INTERRUPT_RST__CMD_REG_OCCUPIED_POS                                  1
#define BCM_SP_INTERRUPT_RST__CMD_REG_OCCUPIED_WIDTH                                1
#define BCM_SP_INTERRUPT_RST__CMD_REG_OCCUPIED_MASK                                 (0x1 << BCM_SP_INTERRUPT_RST__CMD_REG_OCCUPIED_POS)
#define BCM_SP_INTERRUPT_RST__CMD_REG_OCCUPIED_SET(x)                               (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__CMD_REG_OCCUPIED_POS)
#define BCM_SP_INTERRUPT_RST__CMD_REG_OCCUPIED_CLEAR                                (~BCM_SP_INTERRUPT_RST__CMD_REG_OCCUPIED_MASK)
#define BCM_SP_INTERRUPT_RST__CMD_REG_OCCUPIED_RESET                                0

/* Field SYS_ADDR_RANGE definitions */
#define BCM_SP_INTERRUPT_RST__SYS_ADDR_RANGE_POS                                    2
#define BCM_SP_INTERRUPT_RST__SYS_ADDR_RANGE_WIDTH                                  1
#define BCM_SP_INTERRUPT_RST__SYS_ADDR_RANGE_MASK                                   (0x1 << BCM_SP_INTERRUPT_RST__SYS_ADDR_RANGE_POS)
#define BCM_SP_INTERRUPT_RST__SYS_ADDR_RANGE_SET(x)                                 (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__SYS_ADDR_RANGE_POS)
#define BCM_SP_INTERRUPT_RST__SYS_ADDR_RANGE_CLEAR                                  (~BCM_SP_INTERRUPT_RST__SYS_ADDR_RANGE_MASK)
#define BCM_SP_INTERRUPT_RST__SYS_ADDR_RANGE_RESET                                  0

/* Field MEMC_ADDR_RANGE definitions */
#define BCM_SP_INTERRUPT_RST__MEMC_ADDR_RANGE_POS                                   3
#define BCM_SP_INTERRUPT_RST__MEMC_ADDR_RANGE_WIDTH                                 1
#define BCM_SP_INTERRUPT_RST__MEMC_ADDR_RANGE_MASK                                  (0x1 << BCM_SP_INTERRUPT_RST__MEMC_ADDR_RANGE_POS)
#define BCM_SP_INTERRUPT_RST__MEMC_ADDR_RANGE_SET(x)                                (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__MEMC_ADDR_RANGE_POS)
#define BCM_SP_INTERRUPT_RST__MEMC_ADDR_RANGE_CLEAR                                 (~BCM_SP_INTERRUPT_RST__MEMC_ADDR_RANGE_MASK)
#define BCM_SP_INTERRUPT_RST__MEMC_ADDR_RANGE_RESET                                 0

/* Field MEMC_ERR_SBE definitions */
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_SBE_POS                                      4
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_SBE_WIDTH                                    1
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_SBE_MASK                                     (0x1 << BCM_SP_INTERRUPT_RST__MEMC_ERR_SBE_POS)
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_SBE_SET(x)                                   (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__MEMC_ERR_SBE_POS)
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_SBE_CLEAR                                    (~BCM_SP_INTERRUPT_RST__MEMC_ERR_SBE_MASK)
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_SBE_RESET                                    0

/* Field MEMC_ERR_DBE definitions */
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_DBE_POS                                      5
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_DBE_WIDTH                                    1
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_DBE_MASK                                     (0x1 << BCM_SP_INTERRUPT_RST__MEMC_ERR_DBE_POS)
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_DBE_SET(x)                                   (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__MEMC_ERR_DBE_POS)
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_DBE_CLEAR                                    (~BCM_SP_INTERRUPT_RST__MEMC_ERR_DBE_MASK)
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_DBE_RESET                                    0

/* Field MEMC_ERR_PAR definitions */
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_PAR_POS                                      6
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_PAR_WIDTH                                    1
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_PAR_MASK                                     (0x1 << BCM_SP_INTERRUPT_RST__MEMC_ERR_PAR_POS)
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_PAR_SET(x)                                   (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__MEMC_ERR_PAR_POS)
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_PAR_CLEAR                                    (~BCM_SP_INTERRUPT_RST__MEMC_ERR_PAR_MASK)
#define BCM_SP_INTERRUPT_RST__MEMC_ERR_PAR_RESET                                    0

/* Field BCM_ID_ERR definitions */
#define BCM_SP_INTERRUPT_RST__BCM_ID_ERR_POS                                        7
#define BCM_SP_INTERRUPT_RST__BCM_ID_ERR_WIDTH                                      1
#define BCM_SP_INTERRUPT_RST__BCM_ID_ERR_MASK                                       (0x1 << BCM_SP_INTERRUPT_RST__BCM_ID_ERR_POS)
#define BCM_SP_INTERRUPT_RST__BCM_ID_ERR_SET(x)                                     (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__BCM_ID_ERR_POS)
#define BCM_SP_INTERRUPT_RST__BCM_ID_ERR_CLEAR                                      (~BCM_SP_INTERRUPT_RST__BCM_ID_ERR_MASK)
#define BCM_SP_INTERRUPT_RST__BCM_ID_ERR_RESET                                      0

/* Field HST_ADDR_RANGE definitions */
#define BCM_SP_INTERRUPT_RST__HST_ADDR_RANGE_POS                                    9
#define BCM_SP_INTERRUPT_RST__HST_ADDR_RANGE_WIDTH                                  1
#define BCM_SP_INTERRUPT_RST__HST_ADDR_RANGE_MASK                                   (0x1 << BCM_SP_INTERRUPT_RST__HST_ADDR_RANGE_POS)
#define BCM_SP_INTERRUPT_RST__HST_ADDR_RANGE_SET(x)                                 (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__HST_ADDR_RANGE_POS)
#define BCM_SP_INTERRUPT_RST__HST_ADDR_RANGE_CLEAR                                  (~BCM_SP_INTERRUPT_RST__HST_ADDR_RANGE_MASK)
#define BCM_SP_INTERRUPT_RST__HST_ADDR_RANGE_RESET                                  0

/* Field TRUST_REG_RD definitions */
#define BCM_SP_INTERRUPT_RST__TRUST_REG_RD_POS                                      10
#define BCM_SP_INTERRUPT_RST__TRUST_REG_RD_WIDTH                                    1
#define BCM_SP_INTERRUPT_RST__TRUST_REG_RD_MASK                                     (0x1 << BCM_SP_INTERRUPT_RST__TRUST_REG_RD_POS)
#define BCM_SP_INTERRUPT_RST__TRUST_REG_RD_SET(x)                                   (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__TRUST_REG_RD_POS)
#define BCM_SP_INTERRUPT_RST__TRUST_REG_RD_CLEAR                                    (~BCM_SP_INTERRUPT_RST__TRUST_REG_RD_MASK)
#define BCM_SP_INTERRUPT_RST__TRUST_REG_RD_RESET                                    0

/* Field ENG_SLVERR definitions */
#define BCM_SP_INTERRUPT_RST__ENG_SLVERR_POS                                        11
#define BCM_SP_INTERRUPT_RST__ENG_SLVERR_WIDTH                                      1
#define BCM_SP_INTERRUPT_RST__ENG_SLVERR_MASK                                       (0x1 << BCM_SP_INTERRUPT_RST__ENG_SLVERR_POS)
#define BCM_SP_INTERRUPT_RST__ENG_SLVERR_SET(x)                                     (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__ENG_SLVERR_POS)
#define BCM_SP_INTERRUPT_RST__ENG_SLVERR_CLEAR                                      (~BCM_SP_INTERRUPT_RST__ENG_SLVERR_MASK)
#define BCM_SP_INTERRUPT_RST__ENG_SLVERR_RESET                                      0

/* Field SOC_PWR_MONITOR definitions */
#define BCM_SP_INTERRUPT_RST__SOC_PWR_MONITOR_POS                                   12
#define BCM_SP_INTERRUPT_RST__SOC_PWR_MONITOR_WIDTH                                 1
#define BCM_SP_INTERRUPT_RST__SOC_PWR_MONITOR_MASK                                  (0x1 << BCM_SP_INTERRUPT_RST__SOC_PWR_MONITOR_POS)
#define BCM_SP_INTERRUPT_RST__SOC_PWR_MONITOR_SET(x)                                (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__SOC_PWR_MONITOR_POS)
#define BCM_SP_INTERRUPT_RST__SOC_PWR_MONITOR_CLEAR                                 (~BCM_SP_INTERRUPT_RST__SOC_PWR_MONITOR_MASK)
#define BCM_SP_INTERRUPT_RST__SOC_PWR_MONITOR_RESET                                 0

/* Field SOC_SIDE_CHANNEL definitions */
#define BCM_SP_INTERRUPT_RST__SOC_SIDE_CHANNEL_POS                                  13
#define BCM_SP_INTERRUPT_RST__SOC_SIDE_CHANNEL_WIDTH                                1
#define BCM_SP_INTERRUPT_RST__SOC_SIDE_CHANNEL_MASK                                 (0x1 << BCM_SP_INTERRUPT_RST__SOC_SIDE_CHANNEL_POS)
#define BCM_SP_INTERRUPT_RST__SOC_SIDE_CHANNEL_SET(x)                               (((x) & 0x1 ) << BCM_SP_INTERRUPT_RST__SOC_SIDE_CHANNEL_POS)
#define BCM_SP_INTERRUPT_RST__SOC_SIDE_CHANNEL_CLEAR                                (~BCM_SP_INTERRUPT_RST__SOC_SIDE_CHANNEL_MASK)
#define BCM_SP_INTERRUPT_RST__SOC_SIDE_CHANNEL_RESET                                0


/* Register SP_INTERRUPT_MASK*/
#define BCM_SP_INTERRUPT_MASK_OFFSET                                                0x21c
#define BCM_SP_INTERRUPT_MASK_SIZE                                                  4
#define BCM_SP_INTERRUPT_MASK_RESET                                                 0xffffffff

/* Fields for register SP_INTERRUPT_MASK */

/* Field SP_INTERRUPT_MASK definitions */
#define BCM_SP_INTERRUPT_MASK__SP_INTERRUPT_MASK_POS                                0
#define BCM_SP_INTERRUPT_MASK__SP_INTERRUPT_MASK_WIDTH                              32
#define BCM_SP_INTERRUPT_MASK__SP_INTERRUPT_MASK_MASK                               (0xffffffff << BCM_SP_INTERRUPT_MASK__SP_INTERRUPT_MASK_POS)
#define BCM_SP_INTERRUPT_MASK__SP_INTERRUPT_MASK_SET(x)                             (((x) & 0xffffffff ) << BCM_SP_INTERRUPT_MASK__SP_INTERRUPT_MASK_POS)
#define BCM_SP_INTERRUPT_MASK__SP_INTERRUPT_MASK_CLEAR                              (~BCM_SP_INTERRUPT_MASK__SP_INTERRUPT_MASK_MASK)
#define BCM_SP_INTERRUPT_MASK__SP_INTERRUPT_MASK_RESET                              ffffffff


/* Register SP_CONTROL*/
#define BCM_SP_CONTROL_OFFSET                                                       0x220
#define BCM_SP_CONTROL_SIZE                                                         4
#define BCM_SP_CONTROL_RESET                                                        0x1

/* Fields for register SP_CONTROL */

/* Field CMD_REG_OCCUPIED definitions */
#define BCM_SP_CONTROL__CMD_REG_OCCUPIED_POS                                        0
#define BCM_SP_CONTROL__CMD_REG_OCCUPIED_WIDTH                                      1
#define BCM_SP_CONTROL__CMD_REG_OCCUPIED_MASK                                       (0x1 << BCM_SP_CONTROL__CMD_REG_OCCUPIED_POS)
#define BCM_SP_CONTROL__CMD_REG_OCCUPIED_SET(x)                                     (((x) & 0x1 ) << BCM_SP_CONTROL__CMD_REG_OCCUPIED_POS)
#define BCM_SP_CONTROL__CMD_REG_OCCUPIED_CLEAR                                      (~BCM_SP_CONTROL__CMD_REG_OCCUPIED_MASK)
#define BCM_SP_CONTROL__CMD_REG_OCCUPIED_RESET                                      0

/* Field SP_INT_TO_HST definitions */
#define BCM_SP_CONTROL__SP_INT_TO_HST_POS                                           1
#define BCM_SP_CONTROL__SP_INT_TO_HST_WIDTH                                         1
#define BCM_SP_CONTROL__SP_INT_TO_HST_MASK                                          (0x1 << BCM_SP_CONTROL__SP_INT_TO_HST_POS)
#define BCM_SP_CONTROL__SP_INT_TO_HST_SET(x)                                        (((x) & 0x1 ) << BCM_SP_CONTROL__SP_INT_TO_HST_POS)
#define BCM_SP_CONTROL__SP_INT_TO_HST_CLEAR                                         (~BCM_SP_CONTROL__SP_INT_TO_HST_MASK)
#define BCM_SP_CONTROL__SP_INT_TO_HST_RESET                                         0

/* Field MASK_SP_INT definitions */
#define BCM_SP_CONTROL__MASK_SP_INT_POS                                             2
#define BCM_SP_CONTROL__MASK_SP_INT_WIDTH                                           1
#define BCM_SP_CONTROL__MASK_SP_INT_MASK                                            (0x1 << BCM_SP_CONTROL__MASK_SP_INT_POS)
#define BCM_SP_CONTROL__MASK_SP_INT_SET(x)                                          (((x) & 0x1 ) << BCM_SP_CONTROL__MASK_SP_INT_POS)
#define BCM_SP_CONTROL__MASK_SP_INT_CLEAR                                           (~BCM_SP_CONTROL__MASK_SP_INT_MASK)
#define BCM_SP_CONTROL__MASK_SP_INT_RESET                                           0

/* Field SEC_ACCESS_CTRL definitions */
#define BCM_SP_CONTROL__SEC_ACCESS_CTRL_POS                                         3
#define BCM_SP_CONTROL__SEC_ACCESS_CTRL_WIDTH                                       1
#define BCM_SP_CONTROL__SEC_ACCESS_CTRL_MASK                                        (0x1 << BCM_SP_CONTROL__SEC_ACCESS_CTRL_POS)
#define BCM_SP_CONTROL__SEC_ACCESS_CTRL_SET(x)                                      (((x) & 0x1 ) << BCM_SP_CONTROL__SEC_ACCESS_CTRL_POS)
#define BCM_SP_CONTROL__SEC_ACCESS_CTRL_CLEAR                                       (~BCM_SP_CONTROL__SEC_ACCESS_CTRL_MASK)
#define BCM_SP_CONTROL__SEC_ACCESS_CTRL_RESET                                       1

/* Field RST_MAILBOX definitions */
#define BCM_SP_CONTROL__RST_MAILBOX_POS                                             4
#define BCM_SP_CONTROL__RST_MAILBOX_WIDTH                                           1
#define BCM_SP_CONTROL__RST_MAILBOX_MASK                                            (0x1 << BCM_SP_CONTROL__RST_MAILBOX_POS)
#define BCM_SP_CONTROL__RST_MAILBOX_SET(x)                                          (((x) & 0x1 ) << BCM_SP_CONTROL__RST_MAILBOX_POS)
#define BCM_SP_CONTROL__RST_MAILBOX_CLEAR                                           (~BCM_SP_CONTROL__RST_MAILBOX_MASK)
#define BCM_SP_CONTROL__RST_MAILBOX_RESET                                           0


/* Register SP_EXCEPT_ADDR*/
#define BCM_SP_EXCEPT_ADDR_OFFSET                                                   0x224
#define BCM_SP_EXCEPT_ADDR_SIZE                                                     4
#define BCM_SP_EXCEPT_ADDR_RESET                                                    0x0

/* Fields for register SP_EXCEPT_ADDR */

/* Field SP_EXCEPT_ADDR definitions */
#define BCM_SP_EXCEPT_ADDR__SP_EXCEPT_ADDR_POS                                      0
#define BCM_SP_EXCEPT_ADDR__SP_EXCEPT_ADDR_WIDTH                                    32
#define BCM_SP_EXCEPT_ADDR__SP_EXCEPT_ADDR_MASK                                     (0xffffffff << BCM_SP_EXCEPT_ADDR__SP_EXCEPT_ADDR_POS)
#define BCM_SP_EXCEPT_ADDR__SP_EXCEPT_ADDR_SET(x)                                   (((x) & 0xffffffff ) << BCM_SP_EXCEPT_ADDR__SP_EXCEPT_ADDR_POS)
#define BCM_SP_EXCEPT_ADDR__SP_EXCEPT_ADDR_CLEAR                                    (~BCM_SP_EXCEPT_ADDR__SP_EXCEPT_ADDR_MASK)
#define BCM_SP_EXCEPT_ADDR__SP_EXCEPT_ADDR_RESET                                    0


/* Register SP_EXCEPT_DATA*/
#define BCM_SP_EXCEPT_DATA_OFFSET                                                   0x228
#define BCM_SP_EXCEPT_DATA_SIZE                                                     4
#define BCM_SP_EXCEPT_DATA_RESET                                                    0x0

/* Fields for register SP_EXCEPT_DATA */

/* Field SP_EXCEPT_DATA definitions */
#define BCM_SP_EXCEPT_DATA__SP_EXCEPT_DATA_POS                                      0
#define BCM_SP_EXCEPT_DATA__SP_EXCEPT_DATA_WIDTH                                    32
#define BCM_SP_EXCEPT_DATA__SP_EXCEPT_DATA_MASK                                     (0xffffffff << BCM_SP_EXCEPT_DATA__SP_EXCEPT_DATA_POS)
#define BCM_SP_EXCEPT_DATA__SP_EXCEPT_DATA_SET(x)                                   (((x) & 0xffffffff ) << BCM_SP_EXCEPT_DATA__SP_EXCEPT_DATA_POS)
#define BCM_SP_EXCEPT_DATA__SP_EXCEPT_DATA_CLEAR                                    (~BCM_SP_EXCEPT_DATA__SP_EXCEPT_DATA_MASK)
#define BCM_SP_EXCEPT_DATA__SP_EXCEPT_DATA_RESET                                    0


/* Register SP_EXCEPT_PAR*/
#define BCM_SP_EXCEPT_PAR_OFFSET                                                    0x22c
#define BCM_SP_EXCEPT_PAR_SIZE                                                      4
#define BCM_SP_EXCEPT_PAR_RESET                                                     0x0

/* Fields for register SP_EXCEPT_PAR */

/* Field SP_EXCEPT_PAR definitions */
#define BCM_SP_EXCEPT_PAR__SP_EXCEPT_PAR_POS                                        0
#define BCM_SP_EXCEPT_PAR__SP_EXCEPT_PAR_WIDTH                                      32
#define BCM_SP_EXCEPT_PAR__SP_EXCEPT_PAR_MASK                                       (0xffffffff << BCM_SP_EXCEPT_PAR__SP_EXCEPT_PAR_POS)
#define BCM_SP_EXCEPT_PAR__SP_EXCEPT_PAR_SET(x)                                     (((x) & 0xffffffff ) << BCM_SP_EXCEPT_PAR__SP_EXCEPT_PAR_POS)
#define BCM_SP_EXCEPT_PAR__SP_EXCEPT_PAR_CLEAR                                      (~BCM_SP_EXCEPT_PAR__SP_EXCEPT_PAR_MASK)
#define BCM_SP_EXCEPT_PAR__SP_EXCEPT_PAR_RESET                                      0


/* Register HST_INTERRUPT_SET*/
#define BCM_HST_INTERRUPT_SET_OFFSET                                                0x234
#define BCM_HST_INTERRUPT_SET_SIZE                                                  4
#define BCM_HST_INTERRUPT_SET_RESET                                                 0x0

/* Fields for register HST_INTERRUPT_SET */

/* Field SP_CMD_CMPLT definitions */
#define BCM_HST_INTERRUPT_SET__SP_CMD_CMPLT_POS                                     0
#define BCM_HST_INTERRUPT_SET__SP_CMD_CMPLT_WIDTH                                   1
#define BCM_HST_INTERRUPT_SET__SP_CMD_CMPLT_MASK                                    (0x1 << BCM_HST_INTERRUPT_SET__SP_CMD_CMPLT_POS)
#define BCM_HST_INTERRUPT_SET__SP_CMD_CMPLT_SET(x)                                  (((x) & 0x1 ) << BCM_HST_INTERRUPT_SET__SP_CMD_CMPLT_POS)
#define BCM_HST_INTERRUPT_SET__SP_CMD_CMPLT_CLEAR                                   (~BCM_HST_INTERRUPT_SET__SP_CMD_CMPLT_MASK)
#define BCM_HST_INTERRUPT_SET__SP_CMD_CMPLT_RESET                                   0

/* Field HST_ADDR_RANGE definitions */
#define BCM_HST_INTERRUPT_SET__HST_ADDR_RANGE_POS                                   16
#define BCM_HST_INTERRUPT_SET__HST_ADDR_RANGE_WIDTH                                 1
#define BCM_HST_INTERRUPT_SET__HST_ADDR_RANGE_MASK                                  (0x1 << BCM_HST_INTERRUPT_SET__HST_ADDR_RANGE_POS)
#define BCM_HST_INTERRUPT_SET__HST_ADDR_RANGE_SET(x)                                (((x) & 0x1 ) << BCM_HST_INTERRUPT_SET__HST_ADDR_RANGE_POS)
#define BCM_HST_INTERRUPT_SET__HST_ADDR_RANGE_CLEAR                                 (~BCM_HST_INTERRUPT_SET__HST_ADDR_RANGE_MASK)
#define BCM_HST_INTERRUPT_SET__HST_ADDR_RANGE_RESET                                 0

/* Field HST_QUEUE_FULL_ACCESS definitions */
#define BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_ACCESS_POS                            17
#define BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_ACCESS_WIDTH                          1
#define BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_ACCESS_MASK                           (0x1 << BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_ACCESS_POS)
#define BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_ACCESS_SET(x)                         (((x) & 0x1 ) << BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_ACCESS_POS)
#define BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_ACCESS_CLEAR                          (~BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_ACCESS_MASK)
#define BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_ACCESS_RESET                          0

/* Field HST_QUEUE_FULL definitions */
#define BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_POS                                   18
#define BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_WIDTH                                 1
#define BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_MASK                                  (0x1 << BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_POS)
#define BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_SET(x)                                (((x) & 0x1 ) << BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_POS)
#define BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_CLEAR                                 (~BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_MASK)
#define BCM_HST_INTERRUPT_SET__HST_QUEUE_FULL_RESET                                 0


/* Register SP_TL*/
#define BCM_SP_TL_OFFSET                                                            0x248
#define BCM_SP_TL_SIZE                                                              4
#define BCM_SP_TL_RESET                                                             0x0

/* Fields for register SP_TL */

/* Field SP_TL definitions */
#define BCM_SP_TL__SP_TL_POS                                                        0
#define BCM_SP_TL__SP_TL_WIDTH                                                      32
#define BCM_SP_TL__SP_TL_MASK                                                       (0xffffffff << BCM_SP_TL__SP_TL_POS)
#define BCM_SP_TL__SP_TL_SET(x)                                                     (((x) & 0xffffffff ) << BCM_SP_TL__SP_TL_POS)
#define BCM_SP_TL__SP_TL_CLEAR                                                      (~BCM_SP_TL__SP_TL_MASK)
#define BCM_SP_TL__SP_TL_RESET                                                      0


#ifdef __cplusplus
}
#endif

#endif // _BCM_REGISTERS_H_
