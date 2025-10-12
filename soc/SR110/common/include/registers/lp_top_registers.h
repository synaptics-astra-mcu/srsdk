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

#ifndef _LP_TOP_REGISTERS_H_
#define _LP_TOP_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define LP_TOP_S_BASE_ADDRESS                                                       MEMMAP_LP_TOP_BASE_ADDRESS
#define LP_TOP_S_END_ADDRESS                                                        MEMMAP_LP_TOP_END_ADDRESS

#define LP_TOP_NS_BASE_ADDRESS                                                      MEMMAP_LP_TOP_NS_BASE_ADDRESS
#define LP_TOP_NS_END_ADDRESS                                                       MEMMAP_LP_TOP_NS_END_ADDRESS

#define LP_TOP_BASE_ADDRESS                                                         LP_TOP_S_BASE_ADDRESS
#define LP_TOP_END_ADDRESS                                                          LP_TOP_S_END_ADDRESS


/* Register LP_PROC_SEMA_REQ0*/
#define LP_PROC_SEMA_REQ0_OFFSET                                                    0x0
#define LP_PROC_SEMA_REQ0_SIZE                                                      32
#define LP_PROC_SEMA_REQ0_RESET                                                     0x0

/* Fields for register LP_PROC_SEMA_REQ0 */

/* Field ID definitions */
#define LP_PROC_SEMA_REQ0__ID_POS                                                   0
#define LP_PROC_SEMA_REQ0__ID_WIDTH                                                 4
#define LP_PROC_SEMA_REQ0__ID_MASK                                                  (0xf << LP_PROC_SEMA_REQ0__ID_POS)
#define LP_PROC_SEMA_REQ0__ID_SET(x)                                                (((x) & 0xf ) << LP_PROC_SEMA_REQ0__ID_POS)
#define LP_PROC_SEMA_REQ0__ID_CLEAR                                                 (~LP_PROC_SEMA_REQ0__ID_MASK)
#define LP_PROC_SEMA_REQ0__ID_RESET                                                 0x0


/* Register LP_PROC_SEMA_REL0*/
#define LP_PROC_SEMA_REL0_OFFSET                                                    0x4
#define LP_PROC_SEMA_REL0_SIZE                                                      32
#define LP_PROC_SEMA_REL0_RESET                                                     0x0

/* Fields for register LP_PROC_SEMA_REL0 */

/* Field ID definitions */
#define LP_PROC_SEMA_REL0__ID_POS                                                   0
#define LP_PROC_SEMA_REL0__ID_WIDTH                                                 4
#define LP_PROC_SEMA_REL0__ID_MASK                                                  (0xf << LP_PROC_SEMA_REL0__ID_POS)
#define LP_PROC_SEMA_REL0__ID_SET(x)                                                (((x) & 0xf ) << LP_PROC_SEMA_REL0__ID_POS)
#define LP_PROC_SEMA_REL0__ID_CLEAR                                                 (~LP_PROC_SEMA_REL0__ID_MASK)
#define LP_PROC_SEMA_REL0__ID_RESET                                                 0x0


/* Register LP_PROC_SEMA_REQ1*/
#define LP_PROC_SEMA_REQ1_OFFSET                                                    0x8
#define LP_PROC_SEMA_REQ1_SIZE                                                      32
#define LP_PROC_SEMA_REQ1_RESET                                                     0x0

/* Fields for register LP_PROC_SEMA_REQ1 */

/* Field ID definitions */
#define LP_PROC_SEMA_REQ1__ID_POS                                                   0
#define LP_PROC_SEMA_REQ1__ID_WIDTH                                                 4
#define LP_PROC_SEMA_REQ1__ID_MASK                                                  (0xf << LP_PROC_SEMA_REQ1__ID_POS)
#define LP_PROC_SEMA_REQ1__ID_SET(x)                                                (((x) & 0xf ) << LP_PROC_SEMA_REQ1__ID_POS)
#define LP_PROC_SEMA_REQ1__ID_CLEAR                                                 (~LP_PROC_SEMA_REQ1__ID_MASK)
#define LP_PROC_SEMA_REQ1__ID_RESET                                                 0x0


/* Register LP_PROC_SEMA_REL1*/
#define LP_PROC_SEMA_REL1_OFFSET                                                    0xC
#define LP_PROC_SEMA_REL1_SIZE                                                      32
#define LP_PROC_SEMA_REL1_RESET                                                     0x0

/* Fields for register LP_PROC_SEMA_REL1 */

/* Field ID definitions */
#define LP_PROC_SEMA_REL1__ID_POS                                                   0
#define LP_PROC_SEMA_REL1__ID_WIDTH                                                 4
#define LP_PROC_SEMA_REL1__ID_MASK                                                  (0xf << LP_PROC_SEMA_REL1__ID_POS)
#define LP_PROC_SEMA_REL1__ID_SET(x)                                                (((x) & 0xf ) << LP_PROC_SEMA_REL1__ID_POS)
#define LP_PROC_SEMA_REL1__ID_CLEAR                                                 (~LP_PROC_SEMA_REL1__ID_MASK)
#define LP_PROC_SEMA_REL1__ID_RESET                                                 0x0


/* Register LP_PROC_SEMA_REQ2*/
#define LP_PROC_SEMA_REQ2_OFFSET                                                    0x10
#define LP_PROC_SEMA_REQ2_SIZE                                                      32
#define LP_PROC_SEMA_REQ2_RESET                                                     0x0

/* Fields for register LP_PROC_SEMA_REQ2 */

/* Field ID definitions */
#define LP_PROC_SEMA_REQ2__ID_POS                                                   0
#define LP_PROC_SEMA_REQ2__ID_WIDTH                                                 4
#define LP_PROC_SEMA_REQ2__ID_MASK                                                  (0xf << LP_PROC_SEMA_REQ2__ID_POS)
#define LP_PROC_SEMA_REQ2__ID_SET(x)                                                (((x) & 0xf ) << LP_PROC_SEMA_REQ2__ID_POS)
#define LP_PROC_SEMA_REQ2__ID_CLEAR                                                 (~LP_PROC_SEMA_REQ2__ID_MASK)
#define LP_PROC_SEMA_REQ2__ID_RESET                                                 0x0


/* Register LP_PROC_SEMA_REL2*/
#define LP_PROC_SEMA_REL2_OFFSET                                                    0x14
#define LP_PROC_SEMA_REL2_SIZE                                                      32
#define LP_PROC_SEMA_REL2_RESET                                                     0x0

/* Fields for register LP_PROC_SEMA_REL2 */

/* Field ID definitions */
#define LP_PROC_SEMA_REL2__ID_POS                                                   0
#define LP_PROC_SEMA_REL2__ID_WIDTH                                                 4
#define LP_PROC_SEMA_REL2__ID_MASK                                                  (0xf << LP_PROC_SEMA_REL2__ID_POS)
#define LP_PROC_SEMA_REL2__ID_SET(x)                                                (((x) & 0xf ) << LP_PROC_SEMA_REL2__ID_POS)
#define LP_PROC_SEMA_REL2__ID_CLEAR                                                 (~LP_PROC_SEMA_REL2__ID_MASK)
#define LP_PROC_SEMA_REL2__ID_RESET                                                 0x0


/* Register LP_PROC_SEMA_REQ3*/
#define LP_PROC_SEMA_REQ3_OFFSET                                                    0x18
#define LP_PROC_SEMA_REQ3_SIZE                                                      32
#define LP_PROC_SEMA_REQ3_RESET                                                     0x0

/* Fields for register LP_PROC_SEMA_REQ3 */

/* Field ID definitions */
#define LP_PROC_SEMA_REQ3__ID_POS                                                   0
#define LP_PROC_SEMA_REQ3__ID_WIDTH                                                 4
#define LP_PROC_SEMA_REQ3__ID_MASK                                                  (0xf << LP_PROC_SEMA_REQ3__ID_POS)
#define LP_PROC_SEMA_REQ3__ID_SET(x)                                                (((x) & 0xf ) << LP_PROC_SEMA_REQ3__ID_POS)
#define LP_PROC_SEMA_REQ3__ID_CLEAR                                                 (~LP_PROC_SEMA_REQ3__ID_MASK)
#define LP_PROC_SEMA_REQ3__ID_RESET                                                 0x0


/* Register LP_PROC_SEMA_REL3*/
#define LP_PROC_SEMA_REL3_OFFSET                                                    0x1C
#define LP_PROC_SEMA_REL3_SIZE                                                      32
#define LP_PROC_SEMA_REL3_RESET                                                     0x0

/* Fields for register LP_PROC_SEMA_REL3 */

/* Field ID definitions */
#define LP_PROC_SEMA_REL3__ID_POS                                                   0
#define LP_PROC_SEMA_REL3__ID_WIDTH                                                 4
#define LP_PROC_SEMA_REL3__ID_MASK                                                  (0xf << LP_PROC_SEMA_REL3__ID_POS)
#define LP_PROC_SEMA_REL3__ID_SET(x)                                                (((x) & 0xf ) << LP_PROC_SEMA_REL3__ID_POS)
#define LP_PROC_SEMA_REL3__ID_CLEAR                                                 (~LP_PROC_SEMA_REL3__ID_MASK)
#define LP_PROC_SEMA_REL3__ID_RESET                                                 0x0


/* Register LP_PROC_SEMA_STATUS*/
#define LP_PROC_SEMA_STATUS_OFFSET                                                  0x20
#define LP_PROC_SEMA_STATUS_SIZE                                                    32
#define LP_PROC_SEMA_STATUS_RESET                                                   0x0

/* Fields for register LP_PROC_SEMA_STATUS */

/* Field ID0 definitions */
#define LP_PROC_SEMA_STATUS__ID0_POS                                                0
#define LP_PROC_SEMA_STATUS__ID0_WIDTH                                              4
#define LP_PROC_SEMA_STATUS__ID0_MASK                                               (0xf << LP_PROC_SEMA_STATUS__ID0_POS)
#define LP_PROC_SEMA_STATUS__ID0_SET(x)                                             (((x) & 0xf ) << LP_PROC_SEMA_STATUS__ID0_POS)
#define LP_PROC_SEMA_STATUS__ID0_CLEAR                                              (~LP_PROC_SEMA_STATUS__ID0_MASK)
#define LP_PROC_SEMA_STATUS__ID0_RESET                                              0x0

/* Field ID1 definitions */
#define LP_PROC_SEMA_STATUS__ID1_POS                                                4
#define LP_PROC_SEMA_STATUS__ID1_WIDTH                                              4
#define LP_PROC_SEMA_STATUS__ID1_MASK                                               (0xf << LP_PROC_SEMA_STATUS__ID1_POS)
#define LP_PROC_SEMA_STATUS__ID1_SET(x)                                             (((x) & 0xf ) << LP_PROC_SEMA_STATUS__ID1_POS)
#define LP_PROC_SEMA_STATUS__ID1_CLEAR                                              (~LP_PROC_SEMA_STATUS__ID1_MASK)
#define LP_PROC_SEMA_STATUS__ID1_RESET                                              0x0

/* Field ID2 definitions */
#define LP_PROC_SEMA_STATUS__ID2_POS                                                8
#define LP_PROC_SEMA_STATUS__ID2_WIDTH                                              4
#define LP_PROC_SEMA_STATUS__ID2_MASK                                               (0xf << LP_PROC_SEMA_STATUS__ID2_POS)
#define LP_PROC_SEMA_STATUS__ID2_SET(x)                                             (((x) & 0xf ) << LP_PROC_SEMA_STATUS__ID2_POS)
#define LP_PROC_SEMA_STATUS__ID2_CLEAR                                              (~LP_PROC_SEMA_STATUS__ID2_MASK)
#define LP_PROC_SEMA_STATUS__ID2_RESET                                              0x0

/* Field ID3 definitions */
#define LP_PROC_SEMA_STATUS__ID3_POS                                                12
#define LP_PROC_SEMA_STATUS__ID3_WIDTH                                              4
#define LP_PROC_SEMA_STATUS__ID3_MASK                                               (0xf << LP_PROC_SEMA_STATUS__ID3_POS)
#define LP_PROC_SEMA_STATUS__ID3_SET(x)                                             (((x) & 0xf ) << LP_PROC_SEMA_STATUS__ID3_POS)
#define LP_PROC_SEMA_STATUS__ID3_CLEAR                                              (~LP_PROC_SEMA_STATUS__ID3_MASK)
#define LP_PROC_SEMA_STATUS__ID3_RESET                                              0x0


/* Register LP_PROC_WDOGCLK*/
#define LP_PROC_WDOGCLK_OFFSET                                                      0x24
#define LP_PROC_WDOGCLK_SIZE                                                        32
#define LP_PROC_WDOGCLK_RESET                                                       0x1

/* Fields for register LP_PROC_WDOGCLK */

/* Field EN definitions */
#define LP_PROC_WDOGCLK__EN_POS                                                     0
#define LP_PROC_WDOGCLK__EN_WIDTH                                                   1
#define LP_PROC_WDOGCLK__EN_MASK                                                    (0x1 << LP_PROC_WDOGCLK__EN_POS)
#define LP_PROC_WDOGCLK__EN_SET(x)                                                  (((x) & 0x1 ) << LP_PROC_WDOGCLK__EN_POS)
#define LP_PROC_WDOGCLK__EN_CLEAR                                                   (~LP_PROC_WDOGCLK__EN_MASK)
#define LP_PROC_WDOGCLK__EN_RESET                                                   0x1


/* Register LP_PROC_TRIGGER0_M55*/
#define LP_PROC_TRIGGER0_M55_OFFSET                                                 0x28
#define LP_PROC_TRIGGER0_M55_SIZE                                                   32
#define LP_PROC_TRIGGER0_M55_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER0_M55 */

/* Field M4_EVENT0 definitions */
#define LP_PROC_TRIGGER0_M55__M4_EVENT0_POS                                         0
#define LP_PROC_TRIGGER0_M55__M4_EVENT0_WIDTH                                       1
#define LP_PROC_TRIGGER0_M55__M4_EVENT0_MASK                                        (0x1 << LP_PROC_TRIGGER0_M55__M4_EVENT0_POS)
#define LP_PROC_TRIGGER0_M55__M4_EVENT0_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER0_M55__M4_EVENT0_POS)
#define LP_PROC_TRIGGER0_M55__M4_EVENT0_CLEAR                                       (~LP_PROC_TRIGGER0_M55__M4_EVENT0_MASK)
#define LP_PROC_TRIGGER0_M55__M4_EVENT0_RESET                                       0x0


/* Register LP_PROC_TRIGGER1_M55*/
#define LP_PROC_TRIGGER1_M55_OFFSET                                                 0x2C
#define LP_PROC_TRIGGER1_M55_SIZE                                                   32
#define LP_PROC_TRIGGER1_M55_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER1_M55 */

/* Field M4_EVENT1 definitions */
#define LP_PROC_TRIGGER1_M55__M4_EVENT1_POS                                         0
#define LP_PROC_TRIGGER1_M55__M4_EVENT1_WIDTH                                       1
#define LP_PROC_TRIGGER1_M55__M4_EVENT1_MASK                                        (0x1 << LP_PROC_TRIGGER1_M55__M4_EVENT1_POS)
#define LP_PROC_TRIGGER1_M55__M4_EVENT1_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER1_M55__M4_EVENT1_POS)
#define LP_PROC_TRIGGER1_M55__M4_EVENT1_CLEAR                                       (~LP_PROC_TRIGGER1_M55__M4_EVENT1_MASK)
#define LP_PROC_TRIGGER1_M55__M4_EVENT1_RESET                                       0x0


/* Register LP_PROC_TRIGGER2_M55*/
#define LP_PROC_TRIGGER2_M55_OFFSET                                                 0x30
#define LP_PROC_TRIGGER2_M55_SIZE                                                   32
#define LP_PROC_TRIGGER2_M55_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER2_M55 */

/* Field M4_EVENT2 definitions */
#define LP_PROC_TRIGGER2_M55__M4_EVENT2_POS                                         0
#define LP_PROC_TRIGGER2_M55__M4_EVENT2_WIDTH                                       1
#define LP_PROC_TRIGGER2_M55__M4_EVENT2_MASK                                        (0x1 << LP_PROC_TRIGGER2_M55__M4_EVENT2_POS)
#define LP_PROC_TRIGGER2_M55__M4_EVENT2_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER2_M55__M4_EVENT2_POS)
#define LP_PROC_TRIGGER2_M55__M4_EVENT2_CLEAR                                       (~LP_PROC_TRIGGER2_M55__M4_EVENT2_MASK)
#define LP_PROC_TRIGGER2_M55__M4_EVENT2_RESET                                       0x0


/* Register LP_PROC_TRIGGER3_M55*/
#define LP_PROC_TRIGGER3_M55_OFFSET                                                 0x34
#define LP_PROC_TRIGGER3_M55_SIZE                                                   32
#define LP_PROC_TRIGGER3_M55_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER3_M55 */

/* Field M4_EVENT3 definitions */
#define LP_PROC_TRIGGER3_M55__M4_EVENT3_POS                                         0
#define LP_PROC_TRIGGER3_M55__M4_EVENT3_WIDTH                                       1
#define LP_PROC_TRIGGER3_M55__M4_EVENT3_MASK                                        (0x1 << LP_PROC_TRIGGER3_M55__M4_EVENT3_POS)
#define LP_PROC_TRIGGER3_M55__M4_EVENT3_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER3_M55__M4_EVENT3_POS)
#define LP_PROC_TRIGGER3_M55__M4_EVENT3_CLEAR                                       (~LP_PROC_TRIGGER3_M55__M4_EVENT3_MASK)
#define LP_PROC_TRIGGER3_M55__M4_EVENT3_RESET                                       0x0


/* Register LP_PROC_TRIGGER4_M55*/
#define LP_PROC_TRIGGER4_M55_OFFSET                                                 0x38
#define LP_PROC_TRIGGER4_M55_SIZE                                                   32
#define LP_PROC_TRIGGER4_M55_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER4_M55 */

/* Field M4_ERROR0 definitions */
#define LP_PROC_TRIGGER4_M55__M4_ERROR0_POS                                         0
#define LP_PROC_TRIGGER4_M55__M4_ERROR0_WIDTH                                       1
#define LP_PROC_TRIGGER4_M55__M4_ERROR0_MASK                                        (0x1 << LP_PROC_TRIGGER4_M55__M4_ERROR0_POS)
#define LP_PROC_TRIGGER4_M55__M4_ERROR0_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER4_M55__M4_ERROR0_POS)
#define LP_PROC_TRIGGER4_M55__M4_ERROR0_CLEAR                                       (~LP_PROC_TRIGGER4_M55__M4_ERROR0_MASK)
#define LP_PROC_TRIGGER4_M55__M4_ERROR0_RESET                                       0x0


/* Register LP_PROC_TRIGGER5_M55*/
#define LP_PROC_TRIGGER5_M55_OFFSET                                                 0x3C
#define LP_PROC_TRIGGER5_M55_SIZE                                                   32
#define LP_PROC_TRIGGER5_M55_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER5_M55 */

/* Field M4_ERROR1 definitions */
#define LP_PROC_TRIGGER5_M55__M4_ERROR1_POS                                         0
#define LP_PROC_TRIGGER5_M55__M4_ERROR1_WIDTH                                       1
#define LP_PROC_TRIGGER5_M55__M4_ERROR1_MASK                                        (0x1 << LP_PROC_TRIGGER5_M55__M4_ERROR1_POS)
#define LP_PROC_TRIGGER5_M55__M4_ERROR1_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER5_M55__M4_ERROR1_POS)
#define LP_PROC_TRIGGER5_M55__M4_ERROR1_CLEAR                                       (~LP_PROC_TRIGGER5_M55__M4_ERROR1_MASK)
#define LP_PROC_TRIGGER5_M55__M4_ERROR1_RESET                                       0x0


/* Register LP_PROC_TRIGGER6_M55*/
#define LP_PROC_TRIGGER6_M55_OFFSET                                                 0x40
#define LP_PROC_TRIGGER6_M55_SIZE                                                   32
#define LP_PROC_TRIGGER6_M55_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER6_M55 */

/* Field M4_ERROR2 definitions */
#define LP_PROC_TRIGGER6_M55__M4_ERROR2_POS                                         0
#define LP_PROC_TRIGGER6_M55__M4_ERROR2_WIDTH                                       1
#define LP_PROC_TRIGGER6_M55__M4_ERROR2_MASK                                        (0x1 << LP_PROC_TRIGGER6_M55__M4_ERROR2_POS)
#define LP_PROC_TRIGGER6_M55__M4_ERROR2_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER6_M55__M4_ERROR2_POS)
#define LP_PROC_TRIGGER6_M55__M4_ERROR2_CLEAR                                       (~LP_PROC_TRIGGER6_M55__M4_ERROR2_MASK)
#define LP_PROC_TRIGGER6_M55__M4_ERROR2_RESET                                       0x0


/* Register LP_PROC_TRIGGER7_M55*/
#define LP_PROC_TRIGGER7_M55_OFFSET                                                 0x44
#define LP_PROC_TRIGGER7_M55_SIZE                                                   32
#define LP_PROC_TRIGGER7_M55_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER7_M55 */

/* Field M4_ERROR3 definitions */
#define LP_PROC_TRIGGER7_M55__M4_ERROR3_POS                                         0
#define LP_PROC_TRIGGER7_M55__M4_ERROR3_WIDTH                                       1
#define LP_PROC_TRIGGER7_M55__M4_ERROR3_MASK                                        (0x1 << LP_PROC_TRIGGER7_M55__M4_ERROR3_POS)
#define LP_PROC_TRIGGER7_M55__M4_ERROR3_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER7_M55__M4_ERROR3_POS)
#define LP_PROC_TRIGGER7_M55__M4_ERROR3_CLEAR                                       (~LP_PROC_TRIGGER7_M55__M4_ERROR3_MASK)
#define LP_PROC_TRIGGER7_M55__M4_ERROR3_RESET                                       0x0


/* Register LP_PROC_TRIGGER8_M55*/
#define LP_PROC_TRIGGER8_M55_OFFSET                                                 0x48
#define LP_PROC_TRIGGER8_M55_SIZE                                                   32
#define LP_PROC_TRIGGER8_M55_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER8_M55 */

/* Field LX7_EVENT0 definitions */
#define LP_PROC_TRIGGER8_M55__LX7_EVENT0_POS                                        0
#define LP_PROC_TRIGGER8_M55__LX7_EVENT0_WIDTH                                      1
#define LP_PROC_TRIGGER8_M55__LX7_EVENT0_MASK                                       (0x1 << LP_PROC_TRIGGER8_M55__LX7_EVENT0_POS)
#define LP_PROC_TRIGGER8_M55__LX7_EVENT0_SET(x)                                     (((x) & 0x1 ) << LP_PROC_TRIGGER8_M55__LX7_EVENT0_POS)
#define LP_PROC_TRIGGER8_M55__LX7_EVENT0_CLEAR                                      (~LP_PROC_TRIGGER8_M55__LX7_EVENT0_MASK)
#define LP_PROC_TRIGGER8_M55__LX7_EVENT0_RESET                                      0x0


/* Register LP_PROC_TRIGGER9_M55*/
#define LP_PROC_TRIGGER9_M55_OFFSET                                                 0x4C
#define LP_PROC_TRIGGER9_M55_SIZE                                                   32
#define LP_PROC_TRIGGER9_M55_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER9_M55 */

/* Field LX7_EVENT1 definitions */
#define LP_PROC_TRIGGER9_M55__LX7_EVENT1_POS                                        0
#define LP_PROC_TRIGGER9_M55__LX7_EVENT1_WIDTH                                      1
#define LP_PROC_TRIGGER9_M55__LX7_EVENT1_MASK                                       (0x1 << LP_PROC_TRIGGER9_M55__LX7_EVENT1_POS)
#define LP_PROC_TRIGGER9_M55__LX7_EVENT1_SET(x)                                     (((x) & 0x1 ) << LP_PROC_TRIGGER9_M55__LX7_EVENT1_POS)
#define LP_PROC_TRIGGER9_M55__LX7_EVENT1_CLEAR                                      (~LP_PROC_TRIGGER9_M55__LX7_EVENT1_MASK)
#define LP_PROC_TRIGGER9_M55__LX7_EVENT1_RESET                                      0x0


/* Register LP_PROC_TRIGGER10_M55*/
#define LP_PROC_TRIGGER10_M55_OFFSET                                                0x50
#define LP_PROC_TRIGGER10_M55_SIZE                                                  32
#define LP_PROC_TRIGGER10_M55_RESET                                                 0x0

/* Fields for register LP_PROC_TRIGGER10_M55 */

/* Field LX7_EVENT2 definitions */
#define LP_PROC_TRIGGER10_M55__LX7_EVENT2_POS                                       0
#define LP_PROC_TRIGGER10_M55__LX7_EVENT2_WIDTH                                     1
#define LP_PROC_TRIGGER10_M55__LX7_EVENT2_MASK                                      (0x1 << LP_PROC_TRIGGER10_M55__LX7_EVENT2_POS)
#define LP_PROC_TRIGGER10_M55__LX7_EVENT2_SET(x)                                    (((x) & 0x1 ) << LP_PROC_TRIGGER10_M55__LX7_EVENT2_POS)
#define LP_PROC_TRIGGER10_M55__LX7_EVENT2_CLEAR                                     (~LP_PROC_TRIGGER10_M55__LX7_EVENT2_MASK)
#define LP_PROC_TRIGGER10_M55__LX7_EVENT2_RESET                                     0x0


/* Register LP_PROC_TRIGGER11_M55*/
#define LP_PROC_TRIGGER11_M55_OFFSET                                                0x54
#define LP_PROC_TRIGGER11_M55_SIZE                                                  32
#define LP_PROC_TRIGGER11_M55_RESET                                                 0x0

/* Fields for register LP_PROC_TRIGGER11_M55 */

/* Field LX7_EVENT3 definitions */
#define LP_PROC_TRIGGER11_M55__LX7_EVENT3_POS                                       0
#define LP_PROC_TRIGGER11_M55__LX7_EVENT3_WIDTH                                     1
#define LP_PROC_TRIGGER11_M55__LX7_EVENT3_MASK                                      (0x1 << LP_PROC_TRIGGER11_M55__LX7_EVENT3_POS)
#define LP_PROC_TRIGGER11_M55__LX7_EVENT3_SET(x)                                    (((x) & 0x1 ) << LP_PROC_TRIGGER11_M55__LX7_EVENT3_POS)
#define LP_PROC_TRIGGER11_M55__LX7_EVENT3_CLEAR                                     (~LP_PROC_TRIGGER11_M55__LX7_EVENT3_MASK)
#define LP_PROC_TRIGGER11_M55__LX7_EVENT3_RESET                                     0x0


/* Register LP_PROC_TRIGGER12_M55*/
#define LP_PROC_TRIGGER12_M55_OFFSET                                                0x58
#define LP_PROC_TRIGGER12_M55_SIZE                                                  32
#define LP_PROC_TRIGGER12_M55_RESET                                                 0x0

/* Fields for register LP_PROC_TRIGGER12_M55 */

/* Field LX7_ERROR0 definitions */
#define LP_PROC_TRIGGER12_M55__LX7_ERROR0_POS                                       0
#define LP_PROC_TRIGGER12_M55__LX7_ERROR0_WIDTH                                     1
#define LP_PROC_TRIGGER12_M55__LX7_ERROR0_MASK                                      (0x1 << LP_PROC_TRIGGER12_M55__LX7_ERROR0_POS)
#define LP_PROC_TRIGGER12_M55__LX7_ERROR0_SET(x)                                    (((x) & 0x1 ) << LP_PROC_TRIGGER12_M55__LX7_ERROR0_POS)
#define LP_PROC_TRIGGER12_M55__LX7_ERROR0_CLEAR                                     (~LP_PROC_TRIGGER12_M55__LX7_ERROR0_MASK)
#define LP_PROC_TRIGGER12_M55__LX7_ERROR0_RESET                                     0x0


/* Register LP_PROC_TRIGGER13_M55*/
#define LP_PROC_TRIGGER13_M55_OFFSET                                                0x5C
#define LP_PROC_TRIGGER13_M55_SIZE                                                  32
#define LP_PROC_TRIGGER13_M55_RESET                                                 0x0

/* Fields for register LP_PROC_TRIGGER13_M55 */

/* Field LX7_ERROR1 definitions */
#define LP_PROC_TRIGGER13_M55__LX7_ERROR1_POS                                       0
#define LP_PROC_TRIGGER13_M55__LX7_ERROR1_WIDTH                                     1
#define LP_PROC_TRIGGER13_M55__LX7_ERROR1_MASK                                      (0x1 << LP_PROC_TRIGGER13_M55__LX7_ERROR1_POS)
#define LP_PROC_TRIGGER13_M55__LX7_ERROR1_SET(x)                                    (((x) & 0x1 ) << LP_PROC_TRIGGER13_M55__LX7_ERROR1_POS)
#define LP_PROC_TRIGGER13_M55__LX7_ERROR1_CLEAR                                     (~LP_PROC_TRIGGER13_M55__LX7_ERROR1_MASK)
#define LP_PROC_TRIGGER13_M55__LX7_ERROR1_RESET                                     0x0


/* Register LP_PROC_TRIGGER14_M55*/
#define LP_PROC_TRIGGER14_M55_OFFSET                                                0x60
#define LP_PROC_TRIGGER14_M55_SIZE                                                  32
#define LP_PROC_TRIGGER14_M55_RESET                                                 0x0

/* Fields for register LP_PROC_TRIGGER14_M55 */

/* Field LX7_ERROR2 definitions */
#define LP_PROC_TRIGGER14_M55__LX7_ERROR2_POS                                       0
#define LP_PROC_TRIGGER14_M55__LX7_ERROR2_WIDTH                                     1
#define LP_PROC_TRIGGER14_M55__LX7_ERROR2_MASK                                      (0x1 << LP_PROC_TRIGGER14_M55__LX7_ERROR2_POS)
#define LP_PROC_TRIGGER14_M55__LX7_ERROR2_SET(x)                                    (((x) & 0x1 ) << LP_PROC_TRIGGER14_M55__LX7_ERROR2_POS)
#define LP_PROC_TRIGGER14_M55__LX7_ERROR2_CLEAR                                     (~LP_PROC_TRIGGER14_M55__LX7_ERROR2_MASK)
#define LP_PROC_TRIGGER14_M55__LX7_ERROR2_RESET                                     0x0


/* Register LP_PROC_TRIGGER15_M55*/
#define LP_PROC_TRIGGER15_M55_OFFSET                                                0x64
#define LP_PROC_TRIGGER15_M55_SIZE                                                  32
#define LP_PROC_TRIGGER15_M55_RESET                                                 0x0

/* Fields for register LP_PROC_TRIGGER15_M55 */

/* Field LX7_ERROR3 definitions */
#define LP_PROC_TRIGGER15_M55__LX7_ERROR3_POS                                       0
#define LP_PROC_TRIGGER15_M55__LX7_ERROR3_WIDTH                                     1
#define LP_PROC_TRIGGER15_M55__LX7_ERROR3_MASK                                      (0x1 << LP_PROC_TRIGGER15_M55__LX7_ERROR3_POS)
#define LP_PROC_TRIGGER15_M55__LX7_ERROR3_SET(x)                                    (((x) & 0x1 ) << LP_PROC_TRIGGER15_M55__LX7_ERROR3_POS)
#define LP_PROC_TRIGGER15_M55__LX7_ERROR3_CLEAR                                     (~LP_PROC_TRIGGER15_M55__LX7_ERROR3_MASK)
#define LP_PROC_TRIGGER15_M55__LX7_ERROR3_RESET                                     0x0


/* Register LP_PROC_TRIGGER0_M4*/
#define LP_PROC_TRIGGER0_M4_OFFSET                                                  0x68
#define LP_PROC_TRIGGER0_M4_SIZE                                                    32
#define LP_PROC_TRIGGER0_M4_RESET                                                   0x0

/* Fields for register LP_PROC_TRIGGER0_M4 */

/* Field M55_EVENT0 definitions */
#define LP_PROC_TRIGGER0_M4__M55_EVENT0_POS                                         0
#define LP_PROC_TRIGGER0_M4__M55_EVENT0_WIDTH                                       1
#define LP_PROC_TRIGGER0_M4__M55_EVENT0_MASK                                        (0x1 << LP_PROC_TRIGGER0_M4__M55_EVENT0_POS)
#define LP_PROC_TRIGGER0_M4__M55_EVENT0_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER0_M4__M55_EVENT0_POS)
#define LP_PROC_TRIGGER0_M4__M55_EVENT0_CLEAR                                       (~LP_PROC_TRIGGER0_M4__M55_EVENT0_MASK)
#define LP_PROC_TRIGGER0_M4__M55_EVENT0_RESET                                       0x0


/* Register LP_PROC_TRIGGER1_M4*/
#define LP_PROC_TRIGGER1_M4_OFFSET                                                  0x6C
#define LP_PROC_TRIGGER1_M4_SIZE                                                    32
#define LP_PROC_TRIGGER1_M4_RESET                                                   0x0

/* Fields for register LP_PROC_TRIGGER1_M4 */

/* Field M55_EVENT1 definitions */
#define LP_PROC_TRIGGER1_M4__M55_EVENT1_POS                                         0
#define LP_PROC_TRIGGER1_M4__M55_EVENT1_WIDTH                                       1
#define LP_PROC_TRIGGER1_M4__M55_EVENT1_MASK                                        (0x1 << LP_PROC_TRIGGER1_M4__M55_EVENT1_POS)
#define LP_PROC_TRIGGER1_M4__M55_EVENT1_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER1_M4__M55_EVENT1_POS)
#define LP_PROC_TRIGGER1_M4__M55_EVENT1_CLEAR                                       (~LP_PROC_TRIGGER1_M4__M55_EVENT1_MASK)
#define LP_PROC_TRIGGER1_M4__M55_EVENT1_RESET                                       0x0


/* Register LP_PROC_TRIGGER2_M4*/
#define LP_PROC_TRIGGER2_M4_OFFSET                                                  0x70
#define LP_PROC_TRIGGER2_M4_SIZE                                                    32
#define LP_PROC_TRIGGER2_M4_RESET                                                   0x0

/* Fields for register LP_PROC_TRIGGER2_M4 */

/* Field M55_EVENT2 definitions */
#define LP_PROC_TRIGGER2_M4__M55_EVENT2_POS                                         0
#define LP_PROC_TRIGGER2_M4__M55_EVENT2_WIDTH                                       1
#define LP_PROC_TRIGGER2_M4__M55_EVENT2_MASK                                        (0x1 << LP_PROC_TRIGGER2_M4__M55_EVENT2_POS)
#define LP_PROC_TRIGGER2_M4__M55_EVENT2_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER2_M4__M55_EVENT2_POS)
#define LP_PROC_TRIGGER2_M4__M55_EVENT2_CLEAR                                       (~LP_PROC_TRIGGER2_M4__M55_EVENT2_MASK)
#define LP_PROC_TRIGGER2_M4__M55_EVENT2_RESET                                       0x0


/* Register LP_PROC_TRIGGER3_M4*/
#define LP_PROC_TRIGGER3_M4_OFFSET                                                  0x74
#define LP_PROC_TRIGGER3_M4_SIZE                                                    32
#define LP_PROC_TRIGGER3_M4_RESET                                                   0x0

/* Fields for register LP_PROC_TRIGGER3_M4 */

/* Field M55_EVENT3 definitions */
#define LP_PROC_TRIGGER3_M4__M55_EVENT3_POS                                         0
#define LP_PROC_TRIGGER3_M4__M55_EVENT3_WIDTH                                       1
#define LP_PROC_TRIGGER3_M4__M55_EVENT3_MASK                                        (0x1 << LP_PROC_TRIGGER3_M4__M55_EVENT3_POS)
#define LP_PROC_TRIGGER3_M4__M55_EVENT3_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER3_M4__M55_EVENT3_POS)
#define LP_PROC_TRIGGER3_M4__M55_EVENT3_CLEAR                                       (~LP_PROC_TRIGGER3_M4__M55_EVENT3_MASK)
#define LP_PROC_TRIGGER3_M4__M55_EVENT3_RESET                                       0x0


/* Register LP_PROC_TRIGGER4_M4*/
#define LP_PROC_TRIGGER4_M4_OFFSET                                                  0x78
#define LP_PROC_TRIGGER4_M4_SIZE                                                    32
#define LP_PROC_TRIGGER4_M4_RESET                                                   0x0

/* Fields for register LP_PROC_TRIGGER4_M4 */

/* Field M55_ERROR0 definitions */
#define LP_PROC_TRIGGER4_M4__M55_ERROR0_POS                                         0
#define LP_PROC_TRIGGER4_M4__M55_ERROR0_WIDTH                                       1
#define LP_PROC_TRIGGER4_M4__M55_ERROR0_MASK                                        (0x1 << LP_PROC_TRIGGER4_M4__M55_ERROR0_POS)
#define LP_PROC_TRIGGER4_M4__M55_ERROR0_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER4_M4__M55_ERROR0_POS)
#define LP_PROC_TRIGGER4_M4__M55_ERROR0_CLEAR                                       (~LP_PROC_TRIGGER4_M4__M55_ERROR0_MASK)
#define LP_PROC_TRIGGER4_M4__M55_ERROR0_RESET                                       0x0


/* Register LP_PROC_TRIGGER5_M4*/
#define LP_PROC_TRIGGER5_M4_OFFSET                                                  0x7C
#define LP_PROC_TRIGGER5_M4_SIZE                                                    32
#define LP_PROC_TRIGGER5_M4_RESET                                                   0x0

/* Fields for register LP_PROC_TRIGGER5_M4 */

/* Field M55_ERROR1 definitions */
#define LP_PROC_TRIGGER5_M4__M55_ERROR1_POS                                         0
#define LP_PROC_TRIGGER5_M4__M55_ERROR1_WIDTH                                       1
#define LP_PROC_TRIGGER5_M4__M55_ERROR1_MASK                                        (0x1 << LP_PROC_TRIGGER5_M4__M55_ERROR1_POS)
#define LP_PROC_TRIGGER5_M4__M55_ERROR1_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER5_M4__M55_ERROR1_POS)
#define LP_PROC_TRIGGER5_M4__M55_ERROR1_CLEAR                                       (~LP_PROC_TRIGGER5_M4__M55_ERROR1_MASK)
#define LP_PROC_TRIGGER5_M4__M55_ERROR1_RESET                                       0x0


/* Register LP_PROC_TRIGGER6_M4*/
#define LP_PROC_TRIGGER6_M4_OFFSET                                                  0x80
#define LP_PROC_TRIGGER6_M4_SIZE                                                    32
#define LP_PROC_TRIGGER6_M4_RESET                                                   0x0

/* Fields for register LP_PROC_TRIGGER6_M4 */

/* Field M55_ERROR2 definitions */
#define LP_PROC_TRIGGER6_M4__M55_ERROR2_POS                                         0
#define LP_PROC_TRIGGER6_M4__M55_ERROR2_WIDTH                                       1
#define LP_PROC_TRIGGER6_M4__M55_ERROR2_MASK                                        (0x1 << LP_PROC_TRIGGER6_M4__M55_ERROR2_POS)
#define LP_PROC_TRIGGER6_M4__M55_ERROR2_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER6_M4__M55_ERROR2_POS)
#define LP_PROC_TRIGGER6_M4__M55_ERROR2_CLEAR                                       (~LP_PROC_TRIGGER6_M4__M55_ERROR2_MASK)
#define LP_PROC_TRIGGER6_M4__M55_ERROR2_RESET                                       0x0


/* Register LP_PROC_TRIGGER7_M4*/
#define LP_PROC_TRIGGER7_M4_OFFSET                                                  0x84
#define LP_PROC_TRIGGER7_M4_SIZE                                                    32
#define LP_PROC_TRIGGER7_M4_RESET                                                   0x0

/* Fields for register LP_PROC_TRIGGER7_M4 */

/* Field M55_ERROR3 definitions */
#define LP_PROC_TRIGGER7_M4__M55_ERROR3_POS                                         0
#define LP_PROC_TRIGGER7_M4__M55_ERROR3_WIDTH                                       1
#define LP_PROC_TRIGGER7_M4__M55_ERROR3_MASK                                        (0x1 << LP_PROC_TRIGGER7_M4__M55_ERROR3_POS)
#define LP_PROC_TRIGGER7_M4__M55_ERROR3_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER7_M4__M55_ERROR3_POS)
#define LP_PROC_TRIGGER7_M4__M55_ERROR3_CLEAR                                       (~LP_PROC_TRIGGER7_M4__M55_ERROR3_MASK)
#define LP_PROC_TRIGGER7_M4__M55_ERROR3_RESET                                       0x0


/* Register LP_PROC_TRIGGER8_M4*/
#define LP_PROC_TRIGGER8_M4_OFFSET                                                  0x88
#define LP_PROC_TRIGGER8_M4_SIZE                                                    32
#define LP_PROC_TRIGGER8_M4_RESET                                                   0x0

/* Fields for register LP_PROC_TRIGGER8_M4 */

/* Field LX7_EVENT0 definitions */
#define LP_PROC_TRIGGER8_M4__LX7_EVENT0_POS                                         0
#define LP_PROC_TRIGGER8_M4__LX7_EVENT0_WIDTH                                       1
#define LP_PROC_TRIGGER8_M4__LX7_EVENT0_MASK                                        (0x1 << LP_PROC_TRIGGER8_M4__LX7_EVENT0_POS)
#define LP_PROC_TRIGGER8_M4__LX7_EVENT0_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER8_M4__LX7_EVENT0_POS)
#define LP_PROC_TRIGGER8_M4__LX7_EVENT0_CLEAR                                       (~LP_PROC_TRIGGER8_M4__LX7_EVENT0_MASK)
#define LP_PROC_TRIGGER8_M4__LX7_EVENT0_RESET                                       0x0


/* Register LP_PROC_TRIGGER9_M4*/
#define LP_PROC_TRIGGER9_M4_OFFSET                                                  0x8C
#define LP_PROC_TRIGGER9_M4_SIZE                                                    32
#define LP_PROC_TRIGGER9_M4_RESET                                                   0x0

/* Fields for register LP_PROC_TRIGGER9_M4 */

/* Field LX7_EVENT1 definitions */
#define LP_PROC_TRIGGER9_M4__LX7_EVENT1_POS                                         0
#define LP_PROC_TRIGGER9_M4__LX7_EVENT1_WIDTH                                       1
#define LP_PROC_TRIGGER9_M4__LX7_EVENT1_MASK                                        (0x1 << LP_PROC_TRIGGER9_M4__LX7_EVENT1_POS)
#define LP_PROC_TRIGGER9_M4__LX7_EVENT1_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER9_M4__LX7_EVENT1_POS)
#define LP_PROC_TRIGGER9_M4__LX7_EVENT1_CLEAR                                       (~LP_PROC_TRIGGER9_M4__LX7_EVENT1_MASK)
#define LP_PROC_TRIGGER9_M4__LX7_EVENT1_RESET                                       0x0


/* Register LP_PROC_TRIGGER10_M4*/
#define LP_PROC_TRIGGER10_M4_OFFSET                                                 0x90
#define LP_PROC_TRIGGER10_M4_SIZE                                                   32
#define LP_PROC_TRIGGER10_M4_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER10_M4 */

/* Field LX7_EVENT2 definitions */
#define LP_PROC_TRIGGER10_M4__LX7_EVENT2_POS                                        0
#define LP_PROC_TRIGGER10_M4__LX7_EVENT2_WIDTH                                      1
#define LP_PROC_TRIGGER10_M4__LX7_EVENT2_MASK                                       (0x1 << LP_PROC_TRIGGER10_M4__LX7_EVENT2_POS)
#define LP_PROC_TRIGGER10_M4__LX7_EVENT2_SET(x)                                     (((x) & 0x1 ) << LP_PROC_TRIGGER10_M4__LX7_EVENT2_POS)
#define LP_PROC_TRIGGER10_M4__LX7_EVENT2_CLEAR                                      (~LP_PROC_TRIGGER10_M4__LX7_EVENT2_MASK)
#define LP_PROC_TRIGGER10_M4__LX7_EVENT2_RESET                                      0x0


/* Register LP_PROC_TRIGGER11_M4*/
#define LP_PROC_TRIGGER11_M4_OFFSET                                                 0x94
#define LP_PROC_TRIGGER11_M4_SIZE                                                   32
#define LP_PROC_TRIGGER11_M4_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER11_M4 */

/* Field LX7_EVENT3 definitions */
#define LP_PROC_TRIGGER11_M4__LX7_EVENT3_POS                                        0
#define LP_PROC_TRIGGER11_M4__LX7_EVENT3_WIDTH                                      1
#define LP_PROC_TRIGGER11_M4__LX7_EVENT3_MASK                                       (0x1 << LP_PROC_TRIGGER11_M4__LX7_EVENT3_POS)
#define LP_PROC_TRIGGER11_M4__LX7_EVENT3_SET(x)                                     (((x) & 0x1 ) << LP_PROC_TRIGGER11_M4__LX7_EVENT3_POS)
#define LP_PROC_TRIGGER11_M4__LX7_EVENT3_CLEAR                                      (~LP_PROC_TRIGGER11_M4__LX7_EVENT3_MASK)
#define LP_PROC_TRIGGER11_M4__LX7_EVENT3_RESET                                      0x0


/* Register LP_PROC_TRIGGER12_M4*/
#define LP_PROC_TRIGGER12_M4_OFFSET                                                 0x98
#define LP_PROC_TRIGGER12_M4_SIZE                                                   32
#define LP_PROC_TRIGGER12_M4_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER12_M4 */

/* Field LX7_ERROR0 definitions */
#define LP_PROC_TRIGGER12_M4__LX7_ERROR0_POS                                        0
#define LP_PROC_TRIGGER12_M4__LX7_ERROR0_WIDTH                                      1
#define LP_PROC_TRIGGER12_M4__LX7_ERROR0_MASK                                       (0x1 << LP_PROC_TRIGGER12_M4__LX7_ERROR0_POS)
#define LP_PROC_TRIGGER12_M4__LX7_ERROR0_SET(x)                                     (((x) & 0x1 ) << LP_PROC_TRIGGER12_M4__LX7_ERROR0_POS)
#define LP_PROC_TRIGGER12_M4__LX7_ERROR0_CLEAR                                      (~LP_PROC_TRIGGER12_M4__LX7_ERROR0_MASK)
#define LP_PROC_TRIGGER12_M4__LX7_ERROR0_RESET                                      0x0


/* Register LP_PROC_TRIGGER13_M4*/
#define LP_PROC_TRIGGER13_M4_OFFSET                                                 0x9C
#define LP_PROC_TRIGGER13_M4_SIZE                                                   32
#define LP_PROC_TRIGGER13_M4_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER13_M4 */

/* Field LX7_ERROR1 definitions */
#define LP_PROC_TRIGGER13_M4__LX7_ERROR1_POS                                        0
#define LP_PROC_TRIGGER13_M4__LX7_ERROR1_WIDTH                                      1
#define LP_PROC_TRIGGER13_M4__LX7_ERROR1_MASK                                       (0x1 << LP_PROC_TRIGGER13_M4__LX7_ERROR1_POS)
#define LP_PROC_TRIGGER13_M4__LX7_ERROR1_SET(x)                                     (((x) & 0x1 ) << LP_PROC_TRIGGER13_M4__LX7_ERROR1_POS)
#define LP_PROC_TRIGGER13_M4__LX7_ERROR1_CLEAR                                      (~LP_PROC_TRIGGER13_M4__LX7_ERROR1_MASK)
#define LP_PROC_TRIGGER13_M4__LX7_ERROR1_RESET                                      0x0


/* Register LP_PROC_TRIGGER14_M4*/
#define LP_PROC_TRIGGER14_M4_OFFSET                                                 0xA0
#define LP_PROC_TRIGGER14_M4_SIZE                                                   32
#define LP_PROC_TRIGGER14_M4_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER14_M4 */

/* Field LX7_ERROR2 definitions */
#define LP_PROC_TRIGGER14_M4__LX7_ERROR2_POS                                        0
#define LP_PROC_TRIGGER14_M4__LX7_ERROR2_WIDTH                                      1
#define LP_PROC_TRIGGER14_M4__LX7_ERROR2_MASK                                       (0x1 << LP_PROC_TRIGGER14_M4__LX7_ERROR2_POS)
#define LP_PROC_TRIGGER14_M4__LX7_ERROR2_SET(x)                                     (((x) & 0x1 ) << LP_PROC_TRIGGER14_M4__LX7_ERROR2_POS)
#define LP_PROC_TRIGGER14_M4__LX7_ERROR2_CLEAR                                      (~LP_PROC_TRIGGER14_M4__LX7_ERROR2_MASK)
#define LP_PROC_TRIGGER14_M4__LX7_ERROR2_RESET                                      0x0


/* Register LP_PROC_TRIGGER15_M4*/
#define LP_PROC_TRIGGER15_M4_OFFSET                                                 0xA4
#define LP_PROC_TRIGGER15_M4_SIZE                                                   32
#define LP_PROC_TRIGGER15_M4_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER15_M4 */

/* Field LX7_ERROR3 definitions */
#define LP_PROC_TRIGGER15_M4__LX7_ERROR3_POS                                        0
#define LP_PROC_TRIGGER15_M4__LX7_ERROR3_WIDTH                                      1
#define LP_PROC_TRIGGER15_M4__LX7_ERROR3_MASK                                       (0x1 << LP_PROC_TRIGGER15_M4__LX7_ERROR3_POS)
#define LP_PROC_TRIGGER15_M4__LX7_ERROR3_SET(x)                                     (((x) & 0x1 ) << LP_PROC_TRIGGER15_M4__LX7_ERROR3_POS)
#define LP_PROC_TRIGGER15_M4__LX7_ERROR3_CLEAR                                      (~LP_PROC_TRIGGER15_M4__LX7_ERROR3_MASK)
#define LP_PROC_TRIGGER15_M4__LX7_ERROR3_RESET                                      0x0


/* Register LP_PROC_TRIGGER0_LX7*/
#define LP_PROC_TRIGGER0_LX7_OFFSET                                                 0xA8
#define LP_PROC_TRIGGER0_LX7_SIZE                                                   32
#define LP_PROC_TRIGGER0_LX7_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER0_LX7 */

/* Field M4_EVENT0 definitions */
#define LP_PROC_TRIGGER0_LX7__M4_EVENT0_POS                                         0
#define LP_PROC_TRIGGER0_LX7__M4_EVENT0_WIDTH                                       1
#define LP_PROC_TRIGGER0_LX7__M4_EVENT0_MASK                                        (0x1 << LP_PROC_TRIGGER0_LX7__M4_EVENT0_POS)
#define LP_PROC_TRIGGER0_LX7__M4_EVENT0_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER0_LX7__M4_EVENT0_POS)
#define LP_PROC_TRIGGER0_LX7__M4_EVENT0_CLEAR                                       (~LP_PROC_TRIGGER0_LX7__M4_EVENT0_MASK)
#define LP_PROC_TRIGGER0_LX7__M4_EVENT0_RESET                                       0x0


/* Register LP_PROC_TRIGGER1_LX7*/
#define LP_PROC_TRIGGER1_LX7_OFFSET                                                 0xAC
#define LP_PROC_TRIGGER1_LX7_SIZE                                                   32
#define LP_PROC_TRIGGER1_LX7_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER1_LX7 */

/* Field M4_EVENT1 definitions */
#define LP_PROC_TRIGGER1_LX7__M4_EVENT1_POS                                         0
#define LP_PROC_TRIGGER1_LX7__M4_EVENT1_WIDTH                                       1
#define LP_PROC_TRIGGER1_LX7__M4_EVENT1_MASK                                        (0x1 << LP_PROC_TRIGGER1_LX7__M4_EVENT1_POS)
#define LP_PROC_TRIGGER1_LX7__M4_EVENT1_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER1_LX7__M4_EVENT1_POS)
#define LP_PROC_TRIGGER1_LX7__M4_EVENT1_CLEAR                                       (~LP_PROC_TRIGGER1_LX7__M4_EVENT1_MASK)
#define LP_PROC_TRIGGER1_LX7__M4_EVENT1_RESET                                       0x0


/* Register LP_PROC_TRIGGER2_LX7*/
#define LP_PROC_TRIGGER2_LX7_OFFSET                                                 0xB0
#define LP_PROC_TRIGGER2_LX7_SIZE                                                   32
#define LP_PROC_TRIGGER2_LX7_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER2_LX7 */

/* Field M4_EVENT2 definitions */
#define LP_PROC_TRIGGER2_LX7__M4_EVENT2_POS                                         0
#define LP_PROC_TRIGGER2_LX7__M4_EVENT2_WIDTH                                       1
#define LP_PROC_TRIGGER2_LX7__M4_EVENT2_MASK                                        (0x1 << LP_PROC_TRIGGER2_LX7__M4_EVENT2_POS)
#define LP_PROC_TRIGGER2_LX7__M4_EVENT2_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER2_LX7__M4_EVENT2_POS)
#define LP_PROC_TRIGGER2_LX7__M4_EVENT2_CLEAR                                       (~LP_PROC_TRIGGER2_LX7__M4_EVENT2_MASK)
#define LP_PROC_TRIGGER2_LX7__M4_EVENT2_RESET                                       0x0


/* Register LP_PROC_TRIGGER3_LX7*/
#define LP_PROC_TRIGGER3_LX7_OFFSET                                                 0xB4
#define LP_PROC_TRIGGER3_LX7_SIZE                                                   32
#define LP_PROC_TRIGGER3_LX7_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER3_LX7 */

/* Field M4_EVENT3 definitions */
#define LP_PROC_TRIGGER3_LX7__M4_EVENT3_POS                                         0
#define LP_PROC_TRIGGER3_LX7__M4_EVENT3_WIDTH                                       1
#define LP_PROC_TRIGGER3_LX7__M4_EVENT3_MASK                                        (0x1 << LP_PROC_TRIGGER3_LX7__M4_EVENT3_POS)
#define LP_PROC_TRIGGER3_LX7__M4_EVENT3_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER3_LX7__M4_EVENT3_POS)
#define LP_PROC_TRIGGER3_LX7__M4_EVENT3_CLEAR                                       (~LP_PROC_TRIGGER3_LX7__M4_EVENT3_MASK)
#define LP_PROC_TRIGGER3_LX7__M4_EVENT3_RESET                                       0x0


/* Register LP_PROC_TRIGGER4_LX7*/
#define LP_PROC_TRIGGER4_LX7_OFFSET                                                 0xB8
#define LP_PROC_TRIGGER4_LX7_SIZE                                                   32
#define LP_PROC_TRIGGER4_LX7_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER4_LX7 */

/* Field M4_ERROR0 definitions */
#define LP_PROC_TRIGGER4_LX7__M4_ERROR0_POS                                         0
#define LP_PROC_TRIGGER4_LX7__M4_ERROR0_WIDTH                                       1
#define LP_PROC_TRIGGER4_LX7__M4_ERROR0_MASK                                        (0x1 << LP_PROC_TRIGGER4_LX7__M4_ERROR0_POS)
#define LP_PROC_TRIGGER4_LX7__M4_ERROR0_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER4_LX7__M4_ERROR0_POS)
#define LP_PROC_TRIGGER4_LX7__M4_ERROR0_CLEAR                                       (~LP_PROC_TRIGGER4_LX7__M4_ERROR0_MASK)
#define LP_PROC_TRIGGER4_LX7__M4_ERROR0_RESET                                       0x0


/* Register LP_PROC_TRIGGER5_LX7*/
#define LP_PROC_TRIGGER5_LX7_OFFSET                                                 0xBC
#define LP_PROC_TRIGGER5_LX7_SIZE                                                   32
#define LP_PROC_TRIGGER5_LX7_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER5_LX7 */

/* Field M4_ERROR1 definitions */
#define LP_PROC_TRIGGER5_LX7__M4_ERROR1_POS                                         0
#define LP_PROC_TRIGGER5_LX7__M4_ERROR1_WIDTH                                       1
#define LP_PROC_TRIGGER5_LX7__M4_ERROR1_MASK                                        (0x1 << LP_PROC_TRIGGER5_LX7__M4_ERROR1_POS)
#define LP_PROC_TRIGGER5_LX7__M4_ERROR1_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER5_LX7__M4_ERROR1_POS)
#define LP_PROC_TRIGGER5_LX7__M4_ERROR1_CLEAR                                       (~LP_PROC_TRIGGER5_LX7__M4_ERROR1_MASK)
#define LP_PROC_TRIGGER5_LX7__M4_ERROR1_RESET                                       0x0


/* Register LP_PROC_TRIGGER6_LX7*/
#define LP_PROC_TRIGGER6_LX7_OFFSET                                                 0xC0
#define LP_PROC_TRIGGER6_LX7_SIZE                                                   32
#define LP_PROC_TRIGGER6_LX7_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER6_LX7 */

/* Field M4_ERROR2 definitions */
#define LP_PROC_TRIGGER6_LX7__M4_ERROR2_POS                                         0
#define LP_PROC_TRIGGER6_LX7__M4_ERROR2_WIDTH                                       1
#define LP_PROC_TRIGGER6_LX7__M4_ERROR2_MASK                                        (0x1 << LP_PROC_TRIGGER6_LX7__M4_ERROR2_POS)
#define LP_PROC_TRIGGER6_LX7__M4_ERROR2_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER6_LX7__M4_ERROR2_POS)
#define LP_PROC_TRIGGER6_LX7__M4_ERROR2_CLEAR                                       (~LP_PROC_TRIGGER6_LX7__M4_ERROR2_MASK)
#define LP_PROC_TRIGGER6_LX7__M4_ERROR2_RESET                                       0x0


/* Register LP_PROC_TRIGGER7_LX7*/
#define LP_PROC_TRIGGER7_LX7_OFFSET                                                 0xC4
#define LP_PROC_TRIGGER7_LX7_SIZE                                                   32
#define LP_PROC_TRIGGER7_LX7_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER7_LX7 */

/* Field M4_ERROR3 definitions */
#define LP_PROC_TRIGGER7_LX7__M4_ERROR3_POS                                         0
#define LP_PROC_TRIGGER7_LX7__M4_ERROR3_WIDTH                                       1
#define LP_PROC_TRIGGER7_LX7__M4_ERROR3_MASK                                        (0x1 << LP_PROC_TRIGGER7_LX7__M4_ERROR3_POS)
#define LP_PROC_TRIGGER7_LX7__M4_ERROR3_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER7_LX7__M4_ERROR3_POS)
#define LP_PROC_TRIGGER7_LX7__M4_ERROR3_CLEAR                                       (~LP_PROC_TRIGGER7_LX7__M4_ERROR3_MASK)
#define LP_PROC_TRIGGER7_LX7__M4_ERROR3_RESET                                       0x0


/* Register LP_PROC_TRIGGER8_LX7*/
#define LP_PROC_TRIGGER8_LX7_OFFSET                                                 0xC8
#define LP_PROC_TRIGGER8_LX7_SIZE                                                   32
#define LP_PROC_TRIGGER8_LX7_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER8_LX7 */

/* Field M55_EVENT0 definitions */
#define LP_PROC_TRIGGER8_LX7__M55_EVENT0_POS                                        0
#define LP_PROC_TRIGGER8_LX7__M55_EVENT0_WIDTH                                      1
#define LP_PROC_TRIGGER8_LX7__M55_EVENT0_MASK                                       (0x1 << LP_PROC_TRIGGER8_LX7__M55_EVENT0_POS)
#define LP_PROC_TRIGGER8_LX7__M55_EVENT0_SET(x)                                     (((x) & 0x1 ) << LP_PROC_TRIGGER8_LX7__M55_EVENT0_POS)
#define LP_PROC_TRIGGER8_LX7__M55_EVENT0_CLEAR                                      (~LP_PROC_TRIGGER8_LX7__M55_EVENT0_MASK)
#define LP_PROC_TRIGGER8_LX7__M55_EVENT0_RESET                                      0x0


/* Register LP_PROC_TRIGGER9_LX7*/
#define LP_PROC_TRIGGER9_LX7_OFFSET                                                 0xCC
#define LP_PROC_TRIGGER9_LX7_SIZE                                                   32
#define LP_PROC_TRIGGER9_LX7_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER9_LX7 */

/* Field M55_EVENT1 definitions */
#define LP_PROC_TRIGGER9_LX7__M55_EVENT1_POS                                        0
#define LP_PROC_TRIGGER9_LX7__M55_EVENT1_WIDTH                                      1
#define LP_PROC_TRIGGER9_LX7__M55_EVENT1_MASK                                       (0x1 << LP_PROC_TRIGGER9_LX7__M55_EVENT1_POS)
#define LP_PROC_TRIGGER9_LX7__M55_EVENT1_SET(x)                                     (((x) & 0x1 ) << LP_PROC_TRIGGER9_LX7__M55_EVENT1_POS)
#define LP_PROC_TRIGGER9_LX7__M55_EVENT1_CLEAR                                      (~LP_PROC_TRIGGER9_LX7__M55_EVENT1_MASK)
#define LP_PROC_TRIGGER9_LX7__M55_EVENT1_RESET                                      0x0


/* Register LP_PROC_TRIGGER10_LX7*/
#define LP_PROC_TRIGGER10_LX7_OFFSET                                                0xD0
#define LP_PROC_TRIGGER10_LX7_SIZE                                                  32
#define LP_PROC_TRIGGER10_LX7_RESET                                                 0x0

/* Fields for register LP_PROC_TRIGGER10_LX7 */

/* Field M55_EVENT2 definitions */
#define LP_PROC_TRIGGER10_LX7__M55_EVENT2_POS                                       0
#define LP_PROC_TRIGGER10_LX7__M55_EVENT2_WIDTH                                     1
#define LP_PROC_TRIGGER10_LX7__M55_EVENT2_MASK                                      (0x1 << LP_PROC_TRIGGER10_LX7__M55_EVENT2_POS)
#define LP_PROC_TRIGGER10_LX7__M55_EVENT2_SET(x)                                    (((x) & 0x1 ) << LP_PROC_TRIGGER10_LX7__M55_EVENT2_POS)
#define LP_PROC_TRIGGER10_LX7__M55_EVENT2_CLEAR                                     (~LP_PROC_TRIGGER10_LX7__M55_EVENT2_MASK)
#define LP_PROC_TRIGGER10_LX7__M55_EVENT2_RESET                                     0x0


/* Register LP_PROC_TRIGGER11_LX7*/
#define LP_PROC_TRIGGER11_LX7_OFFSET                                                0xD4
#define LP_PROC_TRIGGER11_LX7_SIZE                                                  32
#define LP_PROC_TRIGGER11_LX7_RESET                                                 0x0

/* Fields for register LP_PROC_TRIGGER11_LX7 */

/* Field M55_EVENT3 definitions */
#define LP_PROC_TRIGGER11_LX7__M55_EVENT3_POS                                       0
#define LP_PROC_TRIGGER11_LX7__M55_EVENT3_WIDTH                                     1
#define LP_PROC_TRIGGER11_LX7__M55_EVENT3_MASK                                      (0x1 << LP_PROC_TRIGGER11_LX7__M55_EVENT3_POS)
#define LP_PROC_TRIGGER11_LX7__M55_EVENT3_SET(x)                                    (((x) & 0x1 ) << LP_PROC_TRIGGER11_LX7__M55_EVENT3_POS)
#define LP_PROC_TRIGGER11_LX7__M55_EVENT3_CLEAR                                     (~LP_PROC_TRIGGER11_LX7__M55_EVENT3_MASK)
#define LP_PROC_TRIGGER11_LX7__M55_EVENT3_RESET                                     0x0


/* Register LP_PROC_TRIGGER12_LX7*/
#define LP_PROC_TRIGGER12_LX7_OFFSET                                                0xD8
#define LP_PROC_TRIGGER12_LX7_SIZE                                                  32
#define LP_PROC_TRIGGER12_LX7_RESET                                                 0x0

/* Fields for register LP_PROC_TRIGGER12_LX7 */

/* Field M55_ERROR0 definitions */
#define LP_PROC_TRIGGER12_LX7__M55_ERROR0_POS                                       0
#define LP_PROC_TRIGGER12_LX7__M55_ERROR0_WIDTH                                     1
#define LP_PROC_TRIGGER12_LX7__M55_ERROR0_MASK                                      (0x1 << LP_PROC_TRIGGER12_LX7__M55_ERROR0_POS)
#define LP_PROC_TRIGGER12_LX7__M55_ERROR0_SET(x)                                    (((x) & 0x1 ) << LP_PROC_TRIGGER12_LX7__M55_ERROR0_POS)
#define LP_PROC_TRIGGER12_LX7__M55_ERROR0_CLEAR                                     (~LP_PROC_TRIGGER12_LX7__M55_ERROR0_MASK)
#define LP_PROC_TRIGGER12_LX7__M55_ERROR0_RESET                                     0x0


/* Register LP_PROC_TRIGGER13_LX7*/
#define LP_PROC_TRIGGER13_LX7_OFFSET                                                0xDC
#define LP_PROC_TRIGGER13_LX7_SIZE                                                  32
#define LP_PROC_TRIGGER13_LX7_RESET                                                 0x0

/* Fields for register LP_PROC_TRIGGER13_LX7 */

/* Field M55_ERROR1 definitions */
#define LP_PROC_TRIGGER13_LX7__M55_ERROR1_POS                                       0
#define LP_PROC_TRIGGER13_LX7__M55_ERROR1_WIDTH                                     1
#define LP_PROC_TRIGGER13_LX7__M55_ERROR1_MASK                                      (0x1 << LP_PROC_TRIGGER13_LX7__M55_ERROR1_POS)
#define LP_PROC_TRIGGER13_LX7__M55_ERROR1_SET(x)                                    (((x) & 0x1 ) << LP_PROC_TRIGGER13_LX7__M55_ERROR1_POS)
#define LP_PROC_TRIGGER13_LX7__M55_ERROR1_CLEAR                                     (~LP_PROC_TRIGGER13_LX7__M55_ERROR1_MASK)
#define LP_PROC_TRIGGER13_LX7__M55_ERROR1_RESET                                     0x0


/* Register LP_PROC_TRIGGER14_LX7*/
#define LP_PROC_TRIGGER14_LX7_OFFSET                                                0xE0
#define LP_PROC_TRIGGER14_LX7_SIZE                                                  32
#define LP_PROC_TRIGGER14_LX7_RESET                                                 0x0

/* Fields for register LP_PROC_TRIGGER14_LX7 */

/* Field M55_ERROR2 definitions */
#define LP_PROC_TRIGGER14_LX7__M55_ERROR2_POS                                       0
#define LP_PROC_TRIGGER14_LX7__M55_ERROR2_WIDTH                                     1
#define LP_PROC_TRIGGER14_LX7__M55_ERROR2_MASK                                      (0x1 << LP_PROC_TRIGGER14_LX7__M55_ERROR2_POS)
#define LP_PROC_TRIGGER14_LX7__M55_ERROR2_SET(x)                                    (((x) & 0x1 ) << LP_PROC_TRIGGER14_LX7__M55_ERROR2_POS)
#define LP_PROC_TRIGGER14_LX7__M55_ERROR2_CLEAR                                     (~LP_PROC_TRIGGER14_LX7__M55_ERROR2_MASK)
#define LP_PROC_TRIGGER14_LX7__M55_ERROR2_RESET                                     0x0


/* Register LP_PROC_TRIGGER15_LX7*/
#define LP_PROC_TRIGGER15_LX7_OFFSET                                                0xE4
#define LP_PROC_TRIGGER15_LX7_SIZE                                                  32
#define LP_PROC_TRIGGER15_LX7_RESET                                                 0x0

/* Fields for register LP_PROC_TRIGGER15_LX7 */

/* Field M55_ERROR3 definitions */
#define LP_PROC_TRIGGER15_LX7__M55_ERROR3_POS                                       0
#define LP_PROC_TRIGGER15_LX7__M55_ERROR3_WIDTH                                     1
#define LP_PROC_TRIGGER15_LX7__M55_ERROR3_MASK                                      (0x1 << LP_PROC_TRIGGER15_LX7__M55_ERROR3_POS)
#define LP_PROC_TRIGGER15_LX7__M55_ERROR3_SET(x)                                    (((x) & 0x1 ) << LP_PROC_TRIGGER15_LX7__M55_ERROR3_POS)
#define LP_PROC_TRIGGER15_LX7__M55_ERROR3_CLEAR                                     (~LP_PROC_TRIGGER15_LX7__M55_ERROR3_MASK)
#define LP_PROC_TRIGGER15_LX7__M55_ERROR3_RESET                                     0x0


/* Register LP_PROC_TRIGGER0_AON*/
#define LP_PROC_TRIGGER0_AON_OFFSET                                                 0xE8
#define LP_PROC_TRIGGER0_AON_SIZE                                                   32
#define LP_PROC_TRIGGER0_AON_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER0_AON */

/* Field M4_EVENT0 definitions */
#define LP_PROC_TRIGGER0_AON__M4_EVENT0_POS                                         0
#define LP_PROC_TRIGGER0_AON__M4_EVENT0_WIDTH                                       1
#define LP_PROC_TRIGGER0_AON__M4_EVENT0_MASK                                        (0x1 << LP_PROC_TRIGGER0_AON__M4_EVENT0_POS)
#define LP_PROC_TRIGGER0_AON__M4_EVENT0_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER0_AON__M4_EVENT0_POS)
#define LP_PROC_TRIGGER0_AON__M4_EVENT0_CLEAR                                       (~LP_PROC_TRIGGER0_AON__M4_EVENT0_MASK)
#define LP_PROC_TRIGGER0_AON__M4_EVENT0_RESET                                       0x0


/* Register LP_PROC_TRIGGER1_AON*/
#define LP_PROC_TRIGGER1_AON_OFFSET                                                 0xEC
#define LP_PROC_TRIGGER1_AON_SIZE                                                   32
#define LP_PROC_TRIGGER1_AON_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER1_AON */

/* Field M4_EVENT1 definitions */
#define LP_PROC_TRIGGER1_AON__M4_EVENT1_POS                                         0
#define LP_PROC_TRIGGER1_AON__M4_EVENT1_WIDTH                                       1
#define LP_PROC_TRIGGER1_AON__M4_EVENT1_MASK                                        (0x1 << LP_PROC_TRIGGER1_AON__M4_EVENT1_POS)
#define LP_PROC_TRIGGER1_AON__M4_EVENT1_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER1_AON__M4_EVENT1_POS)
#define LP_PROC_TRIGGER1_AON__M4_EVENT1_CLEAR                                       (~LP_PROC_TRIGGER1_AON__M4_EVENT1_MASK)
#define LP_PROC_TRIGGER1_AON__M4_EVENT1_RESET                                       0x0


/* Register LP_PROC_TRIGGER2_AON*/
#define LP_PROC_TRIGGER2_AON_OFFSET                                                 0xF0
#define LP_PROC_TRIGGER2_AON_SIZE                                                   32
#define LP_PROC_TRIGGER2_AON_RESET                                                  0x0

/* Fields for register LP_PROC_TRIGGER2_AON */

/* Field M4_EVENT2 definitions */
#define LP_PROC_TRIGGER2_AON__M4_EVENT2_POS                                         0
#define LP_PROC_TRIGGER2_AON__M4_EVENT2_WIDTH                                       1
#define LP_PROC_TRIGGER2_AON__M4_EVENT2_MASK                                        (0x1 << LP_PROC_TRIGGER2_AON__M4_EVENT2_POS)
#define LP_PROC_TRIGGER2_AON__M4_EVENT2_SET(x)                                      (((x) & 0x1 ) << LP_PROC_TRIGGER2_AON__M4_EVENT2_POS)
#define LP_PROC_TRIGGER2_AON__M4_EVENT2_CLEAR                                       (~LP_PROC_TRIGGER2_AON__M4_EVENT2_MASK)
#define LP_PROC_TRIGGER2_AON__M4_EVENT2_RESET                                       0x0


/* Register LP_PROC_LPP_RTC_L*/
#define LP_PROC_LPP_RTC_L_OFFSET                                                    0xF4
#define LP_PROC_LPP_RTC_L_SIZE                                                      32
#define LP_PROC_LPP_RTC_L_RESET                                                     0x0

/* Fields for register LP_PROC_LPP_RTC_L */

/* Field REAL_TIME_CLOCK definitions */
#define LP_PROC_LPP_RTC_L__REAL_TIME_CLOCK_POS                                      0
#define LP_PROC_LPP_RTC_L__REAL_TIME_CLOCK_WIDTH                                    32
#define LP_PROC_LPP_RTC_L__REAL_TIME_CLOCK_MASK                                     (0xffffffff << LP_PROC_LPP_RTC_L__REAL_TIME_CLOCK_POS)
#define LP_PROC_LPP_RTC_L__REAL_TIME_CLOCK_SET(x)                                   (((x) & 0xffffffff ) << LP_PROC_LPP_RTC_L__REAL_TIME_CLOCK_POS)
#define LP_PROC_LPP_RTC_L__REAL_TIME_CLOCK_CLEAR                                    (~LP_PROC_LPP_RTC_L__REAL_TIME_CLOCK_MASK)
#define LP_PROC_LPP_RTC_L__REAL_TIME_CLOCK_RESET                                    0x0


/* Register LP_PROC_LPP_RTC_H*/
#define LP_PROC_LPP_RTC_H_OFFSET                                                    0xF8
#define LP_PROC_LPP_RTC_H_SIZE                                                      32
#define LP_PROC_LPP_RTC_H_RESET                                                     0x0

/* Fields for register LP_PROC_LPP_RTC_H */

/* Field REAL_TIME_CLOCK definitions */
#define LP_PROC_LPP_RTC_H__REAL_TIME_CLOCK_POS                                      0
#define LP_PROC_LPP_RTC_H__REAL_TIME_CLOCK_WIDTH                                    16
#define LP_PROC_LPP_RTC_H__REAL_TIME_CLOCK_MASK                                     (0xffff << LP_PROC_LPP_RTC_H__REAL_TIME_CLOCK_POS)
#define LP_PROC_LPP_RTC_H__REAL_TIME_CLOCK_SET(x)                                   (((x) & 0xffff ) << LP_PROC_LPP_RTC_H__REAL_TIME_CLOCK_POS)
#define LP_PROC_LPP_RTC_H__REAL_TIME_CLOCK_CLEAR                                    (~LP_PROC_LPP_RTC_H__REAL_TIME_CLOCK_MASK)
#define LP_PROC_LPP_RTC_H__REAL_TIME_CLOCK_RESET                                    0x0


/* Register LP_PROC_LPP_WAKE*/
#define LP_PROC_LPP_WAKE_OFFSET                                                     0xFC
#define LP_PROC_LPP_WAKE_SIZE                                                       32
#define LP_PROC_LPP_WAKE_RESET                                                      0x0

/* Fields for register LP_PROC_LPP_WAKE */

/* Field CAUSE definitions */
#define LP_PROC_LPP_WAKE__CAUSE_POS                                                 0
#define LP_PROC_LPP_WAKE__CAUSE_WIDTH                                               32
#define LP_PROC_LPP_WAKE__CAUSE_MASK                                                (0xffffffff << LP_PROC_LPP_WAKE__CAUSE_POS)
#define LP_PROC_LPP_WAKE__CAUSE_SET(x)                                              (((x) & 0xffffffff ) << LP_PROC_LPP_WAKE__CAUSE_POS)
#define LP_PROC_LPP_WAKE__CAUSE_CLEAR                                               (~LP_PROC_LPP_WAKE__CAUSE_MASK)
#define LP_PROC_LPP_WAKE__CAUSE_RESET                                               0x0


/* Register LP_PROC_M4*/
#define LP_PROC_M4_OFFSET                                                           0x100
#define LP_PROC_M4_SIZE                                                             32
#define LP_PROC_M4_RESET                                                            0x0

/* Fields for register LP_PROC_M4 */

/* Field DNOTITRANS definitions */
#define LP_PROC_M4__DNOTITRANS_POS                                                  0
#define LP_PROC_M4__DNOTITRANS_WIDTH                                                1
#define LP_PROC_M4__DNOTITRANS_MASK                                                 (0x1 << LP_PROC_M4__DNOTITRANS_POS)
#define LP_PROC_M4__DNOTITRANS_SET(x)                                               (((x) & 0x1 ) << LP_PROC_M4__DNOTITRANS_POS)
#define LP_PROC_M4__DNOTITRANS_CLEAR                                                (~LP_PROC_M4__DNOTITRANS_MASK)
#define LP_PROC_M4__DNOTITRANS_RESET                                                0x0

/* Field RESERVED definitions */
#define LP_PROC_M4__RESERVED_POS                                                    1
#define LP_PROC_M4__RESERVED_WIDTH                                                  31
#define LP_PROC_M4__RESERVED_MASK                                                   (0x7fffffff << LP_PROC_M4__RESERVED_POS)
#define LP_PROC_M4__RESERVED_SET(x)                                                 (((x) & 0x7fffffff ) << LP_PROC_M4__RESERVED_POS)
#define LP_PROC_M4__RESERVED_CLEAR                                                  (~LP_PROC_M4__RESERVED_MASK)
#define LP_PROC_M4__RESERVED_RESET                                                  0x0


#ifdef __cplusplus
}
#endif

#endif // _LP_TOP_REGISTERS_H_
