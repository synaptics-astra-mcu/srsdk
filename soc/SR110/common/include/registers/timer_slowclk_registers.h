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

#ifndef _TIMER_SLOWCLK_REGISTERS_H_
#define _TIMER_SLOWCLK_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define TIMER_SLOWCLK_S_BASE_ADDRESS                                                MEMMAP_TIMER_SLOWCLK_BASE_ADDRESS
#define TIMER_SLOWCLK_S_END_ADDRESS                                                 MEMMAP_TIMER_SLOWCLK_END_ADDRESS

#define TIMER_SLOWCLK_NS_BASE_ADDRESS                                               MEMMAP_TIMER_SLOWCLK_NS_BASE_ADDRESS
#define TIMER_SLOWCLK_NS_END_ADDRESS                                                MEMMAP_TIMER_SLOWCLK_NS_END_ADDRESS

#define TIMER_SLOWCLK_BASE_ADDRESS                                                  TIMER_SLOWCLK_S_BASE_ADDRESS
#define TIMER_SLOWCLK_END_ADDRESS                                                   TIMER_SLOWCLK_S_END_ADDRESS


/* Register CTRL */
#define TIMER_SLOWCLK_CTRL_OFFSET                                                   0x000
#define TIMER_SLOWCLK_CTRL_SIZE                                                     32
#define TIMER_SLOWCLK_CTRL_RESET                                                    0x0

/* Fields for register CTRL */

/* Field Reserved_31_4 definitions */
#define TIMER_SLOWCLK_CTRL__Reserved_31_4_POS                                       Reserved
#define TIMER_SLOWCLK_CTRL__Reserved_31_4_WIDTH                                     4
#define TIMER_SLOWCLK_CTRL__Reserved_31_4_MASK                                      (0xf << TIMER_SLOWCLK_CTRL__Reserved_31_4_POS)
#define TIMER_SLOWCLK_CTRL__Reserved_31_4_SET(x)                                    (((x) & 0xf ) << TIMER_SLOWCLK_CTRL__Reserved_31_4_POS)
#define TIMER_SLOWCLK_CTRL__Reserved_31_4_CLEAR                                     (~TIMER_SLOWCLK_CTRL__Reserved_31_4_MASK)

/* Field TimerIntEn definitions */
#define TIMER_SLOWCLK_CTRL__TimerIntEn_POS                                          3
#define TIMER_SLOWCLK_CTRL__TimerIntEn_WIDTH                                        1
#define TIMER_SLOWCLK_CTRL__TimerIntEn_MASK                                         (0x1 << TIMER_SLOWCLK_CTRL__TimerIntEn_POS)
#define TIMER_SLOWCLK_CTRL__TimerIntEn_SET(x)                                       (((x) & 0x1 ) << TIMER_SLOWCLK_CTRL__TimerIntEn_POS)
#define TIMER_SLOWCLK_CTRL__TimerIntEn_CLEAR                                        (~TIMER_SLOWCLK_CTRL__TimerIntEn_MASK)

/* Field SelectExtClk definitions */
#define TIMER_SLOWCLK_CTRL__SelectExtClk_POS                                        2
#define TIMER_SLOWCLK_CTRL__SelectExtClk_WIDTH                                      1
#define TIMER_SLOWCLK_CTRL__SelectExtClk_MASK                                       (0x1 << TIMER_SLOWCLK_CTRL__SelectExtClk_POS)
#define TIMER_SLOWCLK_CTRL__SelectExtClk_SET(x)                                     (((x) & 0x1 ) << TIMER_SLOWCLK_CTRL__SelectExtClk_POS)
#define TIMER_SLOWCLK_CTRL__SelectExtClk_CLEAR                                      (~TIMER_SLOWCLK_CTRL__SelectExtClk_MASK)

/* Field SelectExtEn definitions */
#define TIMER_SLOWCLK_CTRL__SelectExtEn_POS                                         1
#define TIMER_SLOWCLK_CTRL__SelectExtEn_WIDTH                                       1
#define TIMER_SLOWCLK_CTRL__SelectExtEn_MASK                                        (0x1 << TIMER_SLOWCLK_CTRL__SelectExtEn_POS)
#define TIMER_SLOWCLK_CTRL__SelectExtEn_SET(x)                                      (((x) & 0x1 ) << TIMER_SLOWCLK_CTRL__SelectExtEn_POS)
#define TIMER_SLOWCLK_CTRL__SelectExtEn_CLEAR                                       (~TIMER_SLOWCLK_CTRL__SelectExtEn_MASK)

/* Field Enable definitions */
#define TIMER_SLOWCLK_CTRL__Enable_POS                                              0
#define TIMER_SLOWCLK_CTRL__Enable_WIDTH                                            1
#define TIMER_SLOWCLK_CTRL__Enable_MASK                                             (0x1 << TIMER_SLOWCLK_CTRL__Enable_POS)
#define TIMER_SLOWCLK_CTRL__Enable_SET(x)                                           (((x) & 0x1 ) << TIMER_SLOWCLK_CTRL__Enable_POS)
#define TIMER_SLOWCLK_CTRL__Enable_CLEAR                                            (~TIMER_SLOWCLK_CTRL__Enable_MASK)


/* Register VALUE */
#define TIMER_SLOWCLK_VALUE_OFFSET                                                  0x004
#define TIMER_SLOWCLK_VALUE_SIZE                                                    32
#define TIMER_SLOWCLK_VALUE_RESET                                                   0x00000000

/* Fields for register VALUE */

/* Field VALUE definitions */
#define TIMER_SLOWCLK_VALUE__VALUE_POS                                              0
#define TIMER_SLOWCLK_VALUE__VALUE_WIDTH                                            32
#define TIMER_SLOWCLK_VALUE__VALUE_MASK                                             (0xffffffff << TIMER_SLOWCLK_VALUE__VALUE_POS)
#define TIMER_SLOWCLK_VALUE__VALUE_SET(x)                                           (((x) & 0xffffffff ) << TIMER_SLOWCLK_VALUE__VALUE_POS)
#define TIMER_SLOWCLK_VALUE__VALUE_CLEAR                                            (~TIMER_SLOWCLK_VALUE__VALUE_MASK)


/* Register RELOAD */
#define TIMER_SLOWCLK_RELOAD_OFFSET                                                 0x008
#define TIMER_SLOWCLK_RELOAD_SIZE                                                   32
#define TIMER_SLOWCLK_RELOAD_RESET                                                  0x00000000

/* Fields for register RELOAD */

/* Field RELOAD definitions */
#define TIMER_SLOWCLK_RELOAD__RELOAD_POS                                            0
#define TIMER_SLOWCLK_RELOAD__RELOAD_WIDTH                                          32
#define TIMER_SLOWCLK_RELOAD__RELOAD_MASK                                           (0xffffffff << TIMER_SLOWCLK_RELOAD__RELOAD_POS)
#define TIMER_SLOWCLK_RELOAD__RELOAD_SET(x)                                         (((x) & 0xffffffff ) << TIMER_SLOWCLK_RELOAD__RELOAD_POS)
#define TIMER_SLOWCLK_RELOAD__RELOAD_CLEAR                                          (~TIMER_SLOWCLK_RELOAD__RELOAD_MASK)


/* Register INTSTATUS */
#define TIMER_SLOWCLK_INTSTATUS_OFFSET                                              0x00C
#define TIMER_SLOWCLK_INTSTATUS_SIZE                                                32
#define TIMER_SLOWCLK_INTSTATUS_RESET                                               0x0

/* Fields for register INTSTATUS */

/* Field Reserved_31_1 definitions */
#define TIMER_SLOWCLK_INTSTATUS__Reserved_31_1_POS                                  Reserved
#define TIMER_SLOWCLK_INTSTATUS__Reserved_31_1_WIDTH                                1
#define TIMER_SLOWCLK_INTSTATUS__Reserved_31_1_MASK                                 (0x1 << TIMER_SLOWCLK_INTSTATUS__Reserved_31_1_POS)
#define TIMER_SLOWCLK_INTSTATUS__Reserved_31_1_SET(x)                               (((x) & 0x1 ) << TIMER_SLOWCLK_INTSTATUS__Reserved_31_1_POS)
#define TIMER_SLOWCLK_INTSTATUS__Reserved_31_1_CLEAR                                (~TIMER_SLOWCLK_INTSTATUS__Reserved_31_1_MASK)

/* Field INTSTATUS definitions */
#define TIMER_SLOWCLK_INTSTATUS__INTSTATUS_POS                                      0
#define TIMER_SLOWCLK_INTSTATUS__INTSTATUS_WIDTH                                    1
#define TIMER_SLOWCLK_INTSTATUS__INTSTATUS_MASK                                     (0x1 << TIMER_SLOWCLK_INTSTATUS__INTSTATUS_POS)
#define TIMER_SLOWCLK_INTSTATUS__INTSTATUS_SET(x)                                   (((x) & 0x1 ) << TIMER_SLOWCLK_INTSTATUS__INTSTATUS_POS)
#define TIMER_SLOWCLK_INTSTATUS__INTSTATUS_CLEAR                                    (~TIMER_SLOWCLK_INTSTATUS__INTSTATUS_MASK)


/* Register INTCLEAR */
#define TIMER_SLOWCLK_INTCLEAR_OFFSET                                               0x00C
#define TIMER_SLOWCLK_INTCLEAR_SIZE                                                 32
#define TIMER_SLOWCLK_INTCLEAR_RESET                                                0x0

/* Fields for register INTCLEAR */

/* Field Reserved_31_1 definitions */
#define TIMER_SLOWCLK_INTCLEAR__Reserved_31_1_POS                                   Reserved
#define TIMER_SLOWCLK_INTCLEAR__Reserved_31_1_WIDTH                                 1
#define TIMER_SLOWCLK_INTCLEAR__Reserved_31_1_MASK                                  (0x1 << TIMER_SLOWCLK_INTCLEAR__Reserved_31_1_POS)
#define TIMER_SLOWCLK_INTCLEAR__Reserved_31_1_SET(x)                                (((x) & 0x1 ) << TIMER_SLOWCLK_INTCLEAR__Reserved_31_1_POS)
#define TIMER_SLOWCLK_INTCLEAR__Reserved_31_1_CLEAR                                 (~TIMER_SLOWCLK_INTCLEAR__Reserved_31_1_MASK)

/* Field INTCLEAR definitions */
#define TIMER_SLOWCLK_INTCLEAR__INTCLEAR_POS                                        0
#define TIMER_SLOWCLK_INTCLEAR__INTCLEAR_WIDTH                                      1
#define TIMER_SLOWCLK_INTCLEAR__INTCLEAR_MASK                                       (0x1 << TIMER_SLOWCLK_INTCLEAR__INTCLEAR_POS)
#define TIMER_SLOWCLK_INTCLEAR__INTCLEAR_SET(x)                                     (((x) & 0x1 ) << TIMER_SLOWCLK_INTCLEAR__INTCLEAR_POS)
#define TIMER_SLOWCLK_INTCLEAR__INTCLEAR_CLEAR                                      (~TIMER_SLOWCLK_INTCLEAR__INTCLEAR_MASK)


/* Register PID4 */
#define TIMER_SLOWCLK_PID4_OFFSET                                                   0xFD0
#define TIMER_SLOWCLK_PID4_SIZE                                                     32
#define TIMER_SLOWCLK_PID4_RESET                                                    0x04

/* Fields for register PID4 */

/* Field Reserved_31_8 definitions */
#define TIMER_SLOWCLK_PID4__Reserved_31_8_POS                                       Reserved
#define TIMER_SLOWCLK_PID4__Reserved_31_8_WIDTH                                     8
#define TIMER_SLOWCLK_PID4__Reserved_31_8_MASK                                      (0xff << TIMER_SLOWCLK_PID4__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID4__Reserved_31_8_SET(x)                                    (((x) & 0xff ) << TIMER_SLOWCLK_PID4__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID4__Reserved_31_8_CLEAR                                     (~TIMER_SLOWCLK_PID4__Reserved_31_8_MASK)

/* Field Block_count definitions */
#define TIMER_SLOWCLK_PID4__Block_count_POS                                         4
#define TIMER_SLOWCLK_PID4__Block_count_WIDTH                                       4
#define TIMER_SLOWCLK_PID4__Block_count_MASK                                        (0xf << TIMER_SLOWCLK_PID4__Block_count_POS)
#define TIMER_SLOWCLK_PID4__Block_count_SET(x)                                      (((x) & 0xf ) << TIMER_SLOWCLK_PID4__Block_count_POS)
#define TIMER_SLOWCLK_PID4__Block_count_CLEAR                                       (~TIMER_SLOWCLK_PID4__Block_count_MASK)

/* Field jep106_c_code definitions */
#define TIMER_SLOWCLK_PID4__jep106_c_code_POS                                       0
#define TIMER_SLOWCLK_PID4__jep106_c_code_WIDTH                                     4
#define TIMER_SLOWCLK_PID4__jep106_c_code_MASK                                      (0xf << TIMER_SLOWCLK_PID4__jep106_c_code_POS)
#define TIMER_SLOWCLK_PID4__jep106_c_code_SET(x)                                    (((x) & 0xf ) << TIMER_SLOWCLK_PID4__jep106_c_code_POS)
#define TIMER_SLOWCLK_PID4__jep106_c_code_CLEAR                                     (~TIMER_SLOWCLK_PID4__jep106_c_code_MASK)


/* Register PID5 */
#define TIMER_SLOWCLK_PID5_OFFSET                                                   0xFD4
#define TIMER_SLOWCLK_PID5_SIZE                                                     32
#define TIMER_SLOWCLK_PID5_RESET                                                    0x00

/* Fields for register PID5 */

/* Field Reserved_31_8 definitions */
#define TIMER_SLOWCLK_PID5__Reserved_31_8_POS                                       Reserved
#define TIMER_SLOWCLK_PID5__Reserved_31_8_WIDTH                                     8
#define TIMER_SLOWCLK_PID5__Reserved_31_8_MASK                                      (0xff << TIMER_SLOWCLK_PID5__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID5__Reserved_31_8_SET(x)                                    (((x) & 0xff ) << TIMER_SLOWCLK_PID5__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID5__Reserved_31_8_CLEAR                                     (~TIMER_SLOWCLK_PID5__Reserved_31_8_MASK)

/* Field PID5 definitions */
#define TIMER_SLOWCLK_PID5__PID5_POS                                                0
#define TIMER_SLOWCLK_PID5__PID5_WIDTH                                              8
#define TIMER_SLOWCLK_PID5__PID5_MASK                                               (0xff << TIMER_SLOWCLK_PID5__PID5_POS)
#define TIMER_SLOWCLK_PID5__PID5_SET(x)                                             (((x) & 0xff ) << TIMER_SLOWCLK_PID5__PID5_POS)
#define TIMER_SLOWCLK_PID5__PID5_CLEAR                                              (~TIMER_SLOWCLK_PID5__PID5_MASK)


/* Register PID6 */
#define TIMER_SLOWCLK_PID6_OFFSET                                                   0xFD8
#define TIMER_SLOWCLK_PID6_SIZE                                                     32
#define TIMER_SLOWCLK_PID6_RESET                                                    0x00

/* Fields for register PID6 */

/* Field Reserved_31_8 definitions */
#define TIMER_SLOWCLK_PID6__Reserved_31_8_POS                                       Reserved
#define TIMER_SLOWCLK_PID6__Reserved_31_8_WIDTH                                     8
#define TIMER_SLOWCLK_PID6__Reserved_31_8_MASK                                      (0xff << TIMER_SLOWCLK_PID6__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID6__Reserved_31_8_SET(x)                                    (((x) & 0xff ) << TIMER_SLOWCLK_PID6__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID6__Reserved_31_8_CLEAR                                     (~TIMER_SLOWCLK_PID6__Reserved_31_8_MASK)

/* Field PID6 definitions */
#define TIMER_SLOWCLK_PID6__PID6_POS                                                0
#define TIMER_SLOWCLK_PID6__PID6_WIDTH                                              8
#define TIMER_SLOWCLK_PID6__PID6_MASK                                               (0xff << TIMER_SLOWCLK_PID6__PID6_POS)
#define TIMER_SLOWCLK_PID6__PID6_SET(x)                                             (((x) & 0xff ) << TIMER_SLOWCLK_PID6__PID6_POS)
#define TIMER_SLOWCLK_PID6__PID6_CLEAR                                              (~TIMER_SLOWCLK_PID6__PID6_MASK)


/* Register PID7 */
#define TIMER_SLOWCLK_PID7_OFFSET                                                   0xFDC
#define TIMER_SLOWCLK_PID7_SIZE                                                     32
#define TIMER_SLOWCLK_PID7_RESET                                                    0x00

/* Fields for register PID7 */

/* Field Reserved_31_8 definitions */
#define TIMER_SLOWCLK_PID7__Reserved_31_8_POS                                       Reserved
#define TIMER_SLOWCLK_PID7__Reserved_31_8_WIDTH                                     8
#define TIMER_SLOWCLK_PID7__Reserved_31_8_MASK                                      (0xff << TIMER_SLOWCLK_PID7__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID7__Reserved_31_8_SET(x)                                    (((x) & 0xff ) << TIMER_SLOWCLK_PID7__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID7__Reserved_31_8_CLEAR                                     (~TIMER_SLOWCLK_PID7__Reserved_31_8_MASK)

/* Field PID7 definitions */
#define TIMER_SLOWCLK_PID7__PID7_POS                                                0
#define TIMER_SLOWCLK_PID7__PID7_WIDTH                                              8
#define TIMER_SLOWCLK_PID7__PID7_MASK                                               (0xff << TIMER_SLOWCLK_PID7__PID7_POS)
#define TIMER_SLOWCLK_PID7__PID7_SET(x)                                             (((x) & 0xff ) << TIMER_SLOWCLK_PID7__PID7_POS)
#define TIMER_SLOWCLK_PID7__PID7_CLEAR                                              (~TIMER_SLOWCLK_PID7__PID7_MASK)


/* Register PID0 */
#define TIMER_SLOWCLK_PID0_OFFSET                                                   0xFE0
#define TIMER_SLOWCLK_PID0_SIZE                                                     32
#define TIMER_SLOWCLK_PID0_RESET                                                    0x22

/* Fields for register PID0 */

/* Field Reserved_31_8 definitions */
#define TIMER_SLOWCLK_PID0__Reserved_31_8_POS                                       Reserved
#define TIMER_SLOWCLK_PID0__Reserved_31_8_WIDTH                                     8
#define TIMER_SLOWCLK_PID0__Reserved_31_8_MASK                                      (0xff << TIMER_SLOWCLK_PID0__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID0__Reserved_31_8_SET(x)                                    (((x) & 0xff ) << TIMER_SLOWCLK_PID0__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID0__Reserved_31_8_CLEAR                                     (~TIMER_SLOWCLK_PID0__Reserved_31_8_MASK)

/* Field PID0 definitions */
#define TIMER_SLOWCLK_PID0__PID0_POS                                                0
#define TIMER_SLOWCLK_PID0__PID0_WIDTH                                              8
#define TIMER_SLOWCLK_PID0__PID0_MASK                                               (0xff << TIMER_SLOWCLK_PID0__PID0_POS)
#define TIMER_SLOWCLK_PID0__PID0_SET(x)                                             (((x) & 0xff ) << TIMER_SLOWCLK_PID0__PID0_POS)
#define TIMER_SLOWCLK_PID0__PID0_CLEAR                                              (~TIMER_SLOWCLK_PID0__PID0_MASK)


/* Register PID1 */
#define TIMER_SLOWCLK_PID1_OFFSET                                                   0xFE4
#define TIMER_SLOWCLK_PID1_SIZE                                                     32
#define TIMER_SLOWCLK_PID1_RESET                                                    0xB8

/* Fields for register PID1 */

/* Field Reserved_31_8 definitions */
#define TIMER_SLOWCLK_PID1__Reserved_31_8_POS                                       Reserved
#define TIMER_SLOWCLK_PID1__Reserved_31_8_WIDTH                                     8
#define TIMER_SLOWCLK_PID1__Reserved_31_8_MASK                                      (0xff << TIMER_SLOWCLK_PID1__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID1__Reserved_31_8_SET(x)                                    (((x) & 0xff ) << TIMER_SLOWCLK_PID1__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID1__Reserved_31_8_CLEAR                                     (~TIMER_SLOWCLK_PID1__Reserved_31_8_MASK)

/* Field jep106_id_3_0 definitions */
#define TIMER_SLOWCLK_PID1__jep106_id_3_0_POS                                       4
#define TIMER_SLOWCLK_PID1__jep106_id_3_0_WIDTH                                     4
#define TIMER_SLOWCLK_PID1__jep106_id_3_0_MASK                                      (0xf << TIMER_SLOWCLK_PID1__jep106_id_3_0_POS)
#define TIMER_SLOWCLK_PID1__jep106_id_3_0_SET(x)                                    (((x) & 0xf ) << TIMER_SLOWCLK_PID1__jep106_id_3_0_POS)
#define TIMER_SLOWCLK_PID1__jep106_id_3_0_CLEAR                                     (~TIMER_SLOWCLK_PID1__jep106_id_3_0_MASK)

/* Field Part_number_11_8 definitions */
#define TIMER_SLOWCLK_PID1__Part_number_11_8_POS                                    0
#define TIMER_SLOWCLK_PID1__Part_number_11_8_WIDTH                                  4
#define TIMER_SLOWCLK_PID1__Part_number_11_8_MASK                                   (0xf << TIMER_SLOWCLK_PID1__Part_number_11_8_POS)
#define TIMER_SLOWCLK_PID1__Part_number_11_8_SET(x)                                 (((x) & 0xf ) << TIMER_SLOWCLK_PID1__Part_number_11_8_POS)
#define TIMER_SLOWCLK_PID1__Part_number_11_8_CLEAR                                  (~TIMER_SLOWCLK_PID1__Part_number_11_8_MASK)


/* Register PID2 */
#define TIMER_SLOWCLK_PID2_OFFSET                                                   0xFE8
#define TIMER_SLOWCLK_PID2_SIZE                                                     32
#define TIMER_SLOWCLK_PID2_RESET                                                    0x1B

/* Fields for register PID2 */

/* Field Reserved_31_8 definitions */
#define TIMER_SLOWCLK_PID2__Reserved_31_8_POS                                       Reserved
#define TIMER_SLOWCLK_PID2__Reserved_31_8_WIDTH                                     8
#define TIMER_SLOWCLK_PID2__Reserved_31_8_MASK                                      (0xff << TIMER_SLOWCLK_PID2__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID2__Reserved_31_8_SET(x)                                    (((x) & 0xff ) << TIMER_SLOWCLK_PID2__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID2__Reserved_31_8_CLEAR                                     (~TIMER_SLOWCLK_PID2__Reserved_31_8_MASK)

/* Field Revision definitions */
#define TIMER_SLOWCLK_PID2__Revision_POS                                            4
#define TIMER_SLOWCLK_PID2__Revision_WIDTH                                          4
#define TIMER_SLOWCLK_PID2__Revision_MASK                                           (0xf << TIMER_SLOWCLK_PID2__Revision_POS)
#define TIMER_SLOWCLK_PID2__Revision_SET(x)                                         (((x) & 0xf ) << TIMER_SLOWCLK_PID2__Revision_POS)
#define TIMER_SLOWCLK_PID2__Revision_CLEAR                                          (~TIMER_SLOWCLK_PID2__Revision_MASK)

/* Field jedec_used definitions */
#define TIMER_SLOWCLK_PID2__jedec_used_POS                                          3
#define TIMER_SLOWCLK_PID2__jedec_used_WIDTH                                        1
#define TIMER_SLOWCLK_PID2__jedec_used_MASK                                         (0x1 << TIMER_SLOWCLK_PID2__jedec_used_POS)
#define TIMER_SLOWCLK_PID2__jedec_used_SET(x)                                       (((x) & 0x1 ) << TIMER_SLOWCLK_PID2__jedec_used_POS)
#define TIMER_SLOWCLK_PID2__jedec_used_CLEAR                                        (~TIMER_SLOWCLK_PID2__jedec_used_MASK)

/* Field jep106_id_6_4 definitions */
#define TIMER_SLOWCLK_PID2__jep106_id_6_4_POS                                       0
#define TIMER_SLOWCLK_PID2__jep106_id_6_4_WIDTH                                     3
#define TIMER_SLOWCLK_PID2__jep106_id_6_4_MASK                                      (0x7 << TIMER_SLOWCLK_PID2__jep106_id_6_4_POS)
#define TIMER_SLOWCLK_PID2__jep106_id_6_4_SET(x)                                    (((x) & 0x7 ) << TIMER_SLOWCLK_PID2__jep106_id_6_4_POS)
#define TIMER_SLOWCLK_PID2__jep106_id_6_4_CLEAR                                     (~TIMER_SLOWCLK_PID2__jep106_id_6_4_MASK)


/* Register PID3 */
#define TIMER_SLOWCLK_PID3_OFFSET                                                   0xFEC
#define TIMER_SLOWCLK_PID3_SIZE                                                     32
#define TIMER_SLOWCLK_PID3_RESET                                                    0x00

/* Fields for register PID3 */

/* Field Reserved_31_8 definitions */
#define TIMER_SLOWCLK_PID3__Reserved_31_8_POS                                       Reserved
#define TIMER_SLOWCLK_PID3__Reserved_31_8_WIDTH                                     8
#define TIMER_SLOWCLK_PID3__Reserved_31_8_MASK                                      (0xff << TIMER_SLOWCLK_PID3__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID3__Reserved_31_8_SET(x)                                    (((x) & 0xff ) << TIMER_SLOWCLK_PID3__Reserved_31_8_POS)
#define TIMER_SLOWCLK_PID3__Reserved_31_8_CLEAR                                     (~TIMER_SLOWCLK_PID3__Reserved_31_8_MASK)

/* Field ECO_rev_num definitions */
#define TIMER_SLOWCLK_PID3__ECO_rev_num_POS                                         4
#define TIMER_SLOWCLK_PID3__ECO_rev_num_WIDTH                                       4
#define TIMER_SLOWCLK_PID3__ECO_rev_num_MASK                                        (0xf << TIMER_SLOWCLK_PID3__ECO_rev_num_POS)
#define TIMER_SLOWCLK_PID3__ECO_rev_num_SET(x)                                      (((x) & 0xf ) << TIMER_SLOWCLK_PID3__ECO_rev_num_POS)
#define TIMER_SLOWCLK_PID3__ECO_rev_num_CLEAR                                       (~TIMER_SLOWCLK_PID3__ECO_rev_num_MASK)

/* Field Cust_mod_num definitions */
#define TIMER_SLOWCLK_PID3__Cust_mod_num_POS                                        0
#define TIMER_SLOWCLK_PID3__Cust_mod_num_WIDTH                                      4
#define TIMER_SLOWCLK_PID3__Cust_mod_num_MASK                                       (0xf << TIMER_SLOWCLK_PID3__Cust_mod_num_POS)
#define TIMER_SLOWCLK_PID3__Cust_mod_num_SET(x)                                     (((x) & 0xf ) << TIMER_SLOWCLK_PID3__Cust_mod_num_POS)
#define TIMER_SLOWCLK_PID3__Cust_mod_num_CLEAR                                      (~TIMER_SLOWCLK_PID3__Cust_mod_num_MASK)


/* Register CID0 */
#define TIMER_SLOWCLK_CID0_OFFSET                                                   0xFF0
#define TIMER_SLOWCLK_CID0_SIZE                                                     32
#define TIMER_SLOWCLK_CID0_RESET                                                    0x0D

/* Fields for register CID0 */

/* Field Reserved_31_8 definitions */
#define TIMER_SLOWCLK_CID0__Reserved_31_8_POS                                       Reserved
#define TIMER_SLOWCLK_CID0__Reserved_31_8_WIDTH                                     8
#define TIMER_SLOWCLK_CID0__Reserved_31_8_MASK                                      (0xff << TIMER_SLOWCLK_CID0__Reserved_31_8_POS)
#define TIMER_SLOWCLK_CID0__Reserved_31_8_SET(x)                                    (((x) & 0xff ) << TIMER_SLOWCLK_CID0__Reserved_31_8_POS)
#define TIMER_SLOWCLK_CID0__Reserved_31_8_CLEAR                                     (~TIMER_SLOWCLK_CID0__Reserved_31_8_MASK)

/* Field CID0 definitions */
#define TIMER_SLOWCLK_CID0__CID0_POS                                                0
#define TIMER_SLOWCLK_CID0__CID0_WIDTH                                              8
#define TIMER_SLOWCLK_CID0__CID0_MASK                                               (0xff << TIMER_SLOWCLK_CID0__CID0_POS)
#define TIMER_SLOWCLK_CID0__CID0_SET(x)                                             (((x) & 0xff ) << TIMER_SLOWCLK_CID0__CID0_POS)
#define TIMER_SLOWCLK_CID0__CID0_CLEAR                                              (~TIMER_SLOWCLK_CID0__CID0_MASK)


/* Register CID1 */
#define TIMER_SLOWCLK_CID1_OFFSET                                                   0xFF4
#define TIMER_SLOWCLK_CID1_SIZE                                                     32
#define TIMER_SLOWCLK_CID1_RESET                                                    0xF0

/* Fields for register CID1 */

/* Field Reserved_31_8 definitions */
#define TIMER_SLOWCLK_CID1__Reserved_31_8_POS                                       Reserved
#define TIMER_SLOWCLK_CID1__Reserved_31_8_WIDTH                                     8
#define TIMER_SLOWCLK_CID1__Reserved_31_8_MASK                                      (0xff << TIMER_SLOWCLK_CID1__Reserved_31_8_POS)
#define TIMER_SLOWCLK_CID1__Reserved_31_8_SET(x)                                    (((x) & 0xff ) << TIMER_SLOWCLK_CID1__Reserved_31_8_POS)
#define TIMER_SLOWCLK_CID1__Reserved_31_8_CLEAR                                     (~TIMER_SLOWCLK_CID1__Reserved_31_8_MASK)

/* Field CID1 definitions */
#define TIMER_SLOWCLK_CID1__CID1_POS                                                0
#define TIMER_SLOWCLK_CID1__CID1_WIDTH                                              8
#define TIMER_SLOWCLK_CID1__CID1_MASK                                               (0xff << TIMER_SLOWCLK_CID1__CID1_POS)
#define TIMER_SLOWCLK_CID1__CID1_SET(x)                                             (((x) & 0xff ) << TIMER_SLOWCLK_CID1__CID1_POS)
#define TIMER_SLOWCLK_CID1__CID1_CLEAR                                              (~TIMER_SLOWCLK_CID1__CID1_MASK)


/* Register CID2 */
#define TIMER_SLOWCLK_CID2_OFFSET                                                   0xFF8
#define TIMER_SLOWCLK_CID2_SIZE                                                     32
#define TIMER_SLOWCLK_CID2_RESET                                                    0x05

/* Fields for register CID2 */

/* Field Reserved_31_8 definitions */
#define TIMER_SLOWCLK_CID2__Reserved_31_8_POS                                       Reserved
#define TIMER_SLOWCLK_CID2__Reserved_31_8_WIDTH                                     8
#define TIMER_SLOWCLK_CID2__Reserved_31_8_MASK                                      (0xff << TIMER_SLOWCLK_CID2__Reserved_31_8_POS)
#define TIMER_SLOWCLK_CID2__Reserved_31_8_SET(x)                                    (((x) & 0xff ) << TIMER_SLOWCLK_CID2__Reserved_31_8_POS)
#define TIMER_SLOWCLK_CID2__Reserved_31_8_CLEAR                                     (~TIMER_SLOWCLK_CID2__Reserved_31_8_MASK)

/* Field CID2 definitions */
#define TIMER_SLOWCLK_CID2__CID2_POS                                                0
#define TIMER_SLOWCLK_CID2__CID2_WIDTH                                              8
#define TIMER_SLOWCLK_CID2__CID2_MASK                                               (0xff << TIMER_SLOWCLK_CID2__CID2_POS)
#define TIMER_SLOWCLK_CID2__CID2_SET(x)                                             (((x) & 0xff ) << TIMER_SLOWCLK_CID2__CID2_POS)
#define TIMER_SLOWCLK_CID2__CID2_CLEAR                                              (~TIMER_SLOWCLK_CID2__CID2_MASK)


/* Register CID3 */
#define TIMER_SLOWCLK_CID3_OFFSET                                                   0xFFC
#define TIMER_SLOWCLK_CID3_SIZE                                                     32
#define TIMER_SLOWCLK_CID3_RESET                                                    0xB1

/* Fields for register CID3 */

/* Field Reserved_31_8 definitions */
#define TIMER_SLOWCLK_CID3__Reserved_31_8_POS                                       Reserved
#define TIMER_SLOWCLK_CID3__Reserved_31_8_WIDTH                                     8
#define TIMER_SLOWCLK_CID3__Reserved_31_8_MASK                                      (0xff << TIMER_SLOWCLK_CID3__Reserved_31_8_POS)
#define TIMER_SLOWCLK_CID3__Reserved_31_8_SET(x)                                    (((x) & 0xff ) << TIMER_SLOWCLK_CID3__Reserved_31_8_POS)
#define TIMER_SLOWCLK_CID3__Reserved_31_8_CLEAR                                     (~TIMER_SLOWCLK_CID3__Reserved_31_8_MASK)

/* Field CID3 definitions */
#define TIMER_SLOWCLK_CID3__CID3_POS                                                0
#define TIMER_SLOWCLK_CID3__CID3_WIDTH                                              8
#define TIMER_SLOWCLK_CID3__CID3_MASK                                               (0xff << TIMER_SLOWCLK_CID3__CID3_POS)
#define TIMER_SLOWCLK_CID3__CID3_SET(x)                                             (((x) & 0xff ) << TIMER_SLOWCLK_CID3__CID3_POS)
#define TIMER_SLOWCLK_CID3__CID3_CLEAR                                              (~TIMER_SLOWCLK_CID3__CID3_MASK)


#ifdef __cplusplus
}
#endif

#endif // _TIMER_SLOWCLK_REGISTERS_H_
