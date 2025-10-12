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

#ifndef _SACFG_REGISTERS_H_
#define _SACFG_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define SACFG_S_BASE_ADDRESS                                                        MEMMAP_SACFG_BASE_ADDRESS
#define SACFG_S_END_ADDRESS                                                         MEMMAP_SACFG_END_ADDRESS

#define SACFG_NS_BASE_ADDRESS                                                       MEMMAP_NSACFG_BASE_ADDRESS
#define SACFG_NS_END_ADDRESS                                                        MEMMAP_NSACFG_END_ADDRESS


#define SACFG_BASE_ADDRESS                                                          SACFG_S_BASE_ADDRESS
#define SACFG_END_ADDRESS                                                           SACFG_S_END_ADDRESS

#define NSACFG_BASE_ADDRESS															SACFG_NS_BASE_ADDRESS
#define NSACFG_END_ADDRESS                                                        SACFG_NS_END_ADDRESS


/* Register SPCSECCTRL */
#define SACFG_SPCSECCTRL_OFFSET                                                     0x000
#define SACFG_SPCSECCTRL_SIZE                                                       32
#define SACFG_SPCSECCTRL_RESET                                                      0x0

/* Fields for register SPCSECCTRL */

/* Field SPCSECCFGLOCK definitions */
#define SACFG_SPCSECCTRL__SPCSECCFGLOCK_POS                                         0
#define SACFG_SPCSECCTRL__SPCSECCFGLOCK_WIDTH                                       1
#define SACFG_SPCSECCTRL__SPCSECCFGLOCK_MASK                                        (0x1 << SACFG_SPCSECCTRL__SPCSECCFGLOCK_POS)
#define SACFG_SPCSECCTRL__SPCSECCFGLOCK_SET(x)                                      (((x) & 0x1 ) << SACFG_SPCSECCTRL__SPCSECCFGLOCK_POS)
#define SACFG_SPCSECCTRL__SPCSECCFGLOCK_CLEAR                                       (~SACFG_SPCSECCTRL__SPCSECCFGLOCK_MASK)

/* Field RES0 definitions */
#define SACFG_SPCSECCTRL__RES0_POS                                                  1
#define SACFG_SPCSECCTRL__RES0_WIDTH                                                31
#define SACFG_SPCSECCTRL__RES0_MASK                                                 (0x7fffffff << SACFG_SPCSECCTRL__RES0_POS)
#define SACFG_SPCSECCTRL__RES0_SET(x)                                               (((x) & 0x7fffffff ) << SACFG_SPCSECCTRL__RES0_POS)
#define SACFG_SPCSECCTRL__RES0_CLEAR                                                (~SACFG_SPCSECCTRL__RES0_MASK)


/* Register BUSWAIT */
#define SACFG_BUSWAIT_OFFSET                                                        0x004
#define SACFG_BUSWAIT_SIZE                                                          32
#define SACFG_BUSWAIT_RESET                                                         0x0

/* Fields for register BUSWAIT */

/* Field ACC_WAITN definitions */
#define SACFG_BUSWAIT__ACC_WAITN_POS                                                0
#define SACFG_BUSWAIT__ACC_WAITN_WIDTH                                              1
#define SACFG_BUSWAIT__ACC_WAITN_MASK                                               (0x1 << SACFG_BUSWAIT__ACC_WAITN_POS)
#define SACFG_BUSWAIT__ACC_WAITN_SET(x)                                             (((x) & 0x1 ) << SACFG_BUSWAIT__ACC_WAITN_POS)
#define SACFG_BUSWAIT__ACC_WAITN_CLEAR                                              (~SACFG_BUSWAIT__ACC_WAITN_MASK)

/* Field RES0 definitions */
#define SACFG_BUSWAIT__RES0_POS                                                     1
#define SACFG_BUSWAIT__RES0_WIDTH                                                   15
#define SACFG_BUSWAIT__RES0_MASK                                                    (0x7fff << SACFG_BUSWAIT__RES0_POS)
#define SACFG_BUSWAIT__RES0_SET(x)                                                  (((x) & 0x7fff ) << SACFG_BUSWAIT__RES0_POS)
#define SACFG_BUSWAIT__RES0_CLEAR                                                   (~SACFG_BUSWAIT__RES0_MASK)

/* Field ACC_WAITN_STATUS definitions */
#define SACFG_BUSWAIT__ACC_WAITN_STATUS_POS                                         16
#define SACFG_BUSWAIT__ACC_WAITN_STATUS_WIDTH                                       1
#define SACFG_BUSWAIT__ACC_WAITN_STATUS_MASK                                        (0x1 << SACFG_BUSWAIT__ACC_WAITN_STATUS_POS)
#define SACFG_BUSWAIT__ACC_WAITN_STATUS_SET(x)                                      (((x) & 0x1 ) << SACFG_BUSWAIT__ACC_WAITN_STATUS_POS)
#define SACFG_BUSWAIT__ACC_WAITN_STATUS_CLEAR                                       (~SACFG_BUSWAIT__ACC_WAITN_STATUS_MASK)

/* Field RES1 definitions */
#define SACFG_BUSWAIT__RES1_POS                                                     17
#define SACFG_BUSWAIT__RES1_WIDTH                                                   15
#define SACFG_BUSWAIT__RES1_MASK                                                    (0x7fff << SACFG_BUSWAIT__RES1_POS)
#define SACFG_BUSWAIT__RES1_SET(x)                                                  (((x) & 0x7fff ) << SACFG_BUSWAIT__RES1_POS)
#define SACFG_BUSWAIT__RES1_CLEAR                                                   (~SACFG_BUSWAIT__RES1_MASK)


/* Register SECRESPCFG */
#define SACFG_SECRESPCFG_OFFSET                                                     0x010
#define SACFG_SECRESPCFG_SIZE                                                       32
#define SACFG_SECRESPCFG_RESET                                                      0x0

/* Fields for register SECRESPCFG */

/* Field SECRESPCFG definitions */
#define SACFG_SECRESPCFG__SECRESPCFG_POS                                            0
#define SACFG_SECRESPCFG__SECRESPCFG_WIDTH                                          1
#define SACFG_SECRESPCFG__SECRESPCFG_MASK                                           (0x1 << SACFG_SECRESPCFG__SECRESPCFG_POS)
#define SACFG_SECRESPCFG__SECRESPCFG_SET(x)                                         (((x) & 0x1 ) << SACFG_SECRESPCFG__SECRESPCFG_POS)
#define SACFG_SECRESPCFG__SECRESPCFG_CLEAR                                          (~SACFG_SECRESPCFG__SECRESPCFG_MASK)

/* Field RES0 definitions */
#define SACFG_SECRESPCFG__RES0_POS                                                  1
#define SACFG_SECRESPCFG__RES0_WIDTH                                                31
#define SACFG_SECRESPCFG__RES0_MASK                                                 (0x7fffffff << SACFG_SECRESPCFG__RES0_POS)
#define SACFG_SECRESPCFG__RES0_SET(x)                                               (((x) & 0x7fffffff ) << SACFG_SECRESPCFG__RES0_POS)
#define SACFG_SECRESPCFG__RES0_CLEAR                                                (~SACFG_SECRESPCFG__RES0_MASK)


/* Register NSCCFG */
#define SACFG_NSCCFG_OFFSET                                                         0x014
#define SACFG_NSCCFG_SIZE                                                           32
#define SACFG_NSCCFG_RESET                                                          0x0

/* Fields for register NSCCFG */

/* Field CODENSC definitions */
#define SACFG_NSCCFG__CODENSC_POS                                                   0
#define SACFG_NSCCFG__CODENSC_WIDTH                                                 1
#define SACFG_NSCCFG__CODENSC_MASK                                                  (0x1 << SACFG_NSCCFG__CODENSC_POS)
#define SACFG_NSCCFG__CODENSC_SET(x)                                                (((x) & 0x1 ) << SACFG_NSCCFG__CODENSC_POS)
#define SACFG_NSCCFG__CODENSC_CLEAR                                                 (~SACFG_NSCCFG__CODENSC_MASK)

/* Field RAMNSC definitions */
#define SACFG_NSCCFG__RAMNSC_POS                                                    1
#define SACFG_NSCCFG__RAMNSC_WIDTH                                                  1
#define SACFG_NSCCFG__RAMNSC_MASK                                                   (0x1 << SACFG_NSCCFG__RAMNSC_POS)
#define SACFG_NSCCFG__RAMNSC_SET(x)                                                 (((x) & 0x1 ) << SACFG_NSCCFG__RAMNSC_POS)
#define SACFG_NSCCFG__RAMNSC_CLEAR                                                  (~SACFG_NSCCFG__RAMNSC_MASK)

/* Field RES0 definitions */
#define SACFG_NSCCFG__RES0_POS                                                      2
#define SACFG_NSCCFG__RES0_WIDTH                                                    30
#define SACFG_NSCCFG__RES0_MASK                                                     (0x3fffffff << SACFG_NSCCFG__RES0_POS)
#define SACFG_NSCCFG__RES0_SET(x)                                                   (((x) & 0x3fffffff ) << SACFG_NSCCFG__RES0_POS)
#define SACFG_NSCCFG__RES0_CLEAR                                                    (~SACFG_NSCCFG__RES0_MASK)


/* Register SECMPCINTSTAT */
#define SACFG_SECMPCINTSTAT_OFFSET                                                  0x01C
#define SACFG_SECMPCINTSTAT_SIZE                                                    32
#define SACFG_SECMPCINTSTAT_RESET                                                   0x0

/* Fields for register SECMPCINTSTAT */

/* Field SMPCVM0_STATUS definitions */
#define SACFG_SECMPCINTSTAT__SMPCVM0_STATUS_POS                                     0
#define SACFG_SECMPCINTSTAT__SMPCVM0_STATUS_WIDTH                                   1
#define SACFG_SECMPCINTSTAT__SMPCVM0_STATUS_MASK                                    (0x1 << SACFG_SECMPCINTSTAT__SMPCVM0_STATUS_POS)
#define SACFG_SECMPCINTSTAT__SMPCVM0_STATUS_SET(x)                                  (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__SMPCVM0_STATUS_POS)
#define SACFG_SECMPCINTSTAT__SMPCVM0_STATUS_CLEAR                                   (~SACFG_SECMPCINTSTAT__SMPCVM0_STATUS_MASK)

/* Field SMPCVM1_STATUS definitions */
#define SACFG_SECMPCINTSTAT__SMPCVM1_STATUS_POS                                     1
#define SACFG_SECMPCINTSTAT__SMPCVM1_STATUS_WIDTH                                   1
#define SACFG_SECMPCINTSTAT__SMPCVM1_STATUS_MASK                                    (0x1 << SACFG_SECMPCINTSTAT__SMPCVM1_STATUS_POS)
#define SACFG_SECMPCINTSTAT__SMPCVM1_STATUS_SET(x)                                  (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__SMPCVM1_STATUS_POS)
#define SACFG_SECMPCINTSTAT__SMPCVM1_STATUS_CLEAR                                   (~SACFG_SECMPCINTSTAT__SMPCVM1_STATUS_MASK)

/* Field RES2 definitions */
#define SACFG_SECMPCINTSTAT__RES2_POS                                               2
#define SACFG_SECMPCINTSTAT__RES2_WIDTH                                             14
#define SACFG_SECMPCINTSTAT__RES2_MASK                                              (0x3fff << SACFG_SECMPCINTSTAT__RES2_POS)
#define SACFG_SECMPCINTSTAT__RES2_SET(x)                                            (((x) & 0x3fff ) << SACFG_SECMPCINTSTAT__RES2_POS)
#define SACFG_SECMPCINTSTAT__RES2_CLEAR                                             (~SACFG_SECMPCINTSTAT__RES2_MASK)

/* Field SMPCEXP_STATUS16 definitions */
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS16_POS                                   16
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS16_WIDTH                                 1
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS16_MASK                                  (0x1 << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS16_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS16_SET(x)                                (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS16_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS16_CLEAR                                 (~SACFG_SECMPCINTSTAT__SMPCEXP_STATUS16_MASK)

/* Field RES17 definitions */
#define SACFG_SECMPCINTSTAT__RES17_POS                                              17
#define SACFG_SECMPCINTSTAT__RES17_WIDTH                                            1
#define SACFG_SECMPCINTSTAT__RES17_MASK                                             (0x1 << SACFG_SECMPCINTSTAT__RES17_POS)
#define SACFG_SECMPCINTSTAT__RES17_SET(x)                                           (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__RES17_POS)
#define SACFG_SECMPCINTSTAT__RES17_CLEAR                                            (~SACFG_SECMPCINTSTAT__RES17_MASK)

/* Field SMPCEXP_STATUS18 definitions */
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS18_POS                                   18
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS18_WIDTH                                 1
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS18_MASK                                  (0x1 << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS18_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS18_SET(x)                                (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS18_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS18_CLEAR                                 (~SACFG_SECMPCINTSTAT__SMPCEXP_STATUS18_MASK)

/* Field RES19 definitions */
#define SACFG_SECMPCINTSTAT__RES19_POS                                              19
#define SACFG_SECMPCINTSTAT__RES19_WIDTH                                            1
#define SACFG_SECMPCINTSTAT__RES19_MASK                                             (0x1 << SACFG_SECMPCINTSTAT__RES19_POS)
#define SACFG_SECMPCINTSTAT__RES19_SET(x)                                           (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__RES19_POS)
#define SACFG_SECMPCINTSTAT__RES19_CLEAR                                            (~SACFG_SECMPCINTSTAT__RES19_MASK)

/* Field RES20 definitions */
#define SACFG_SECMPCINTSTAT__RES20_POS                                              20
#define SACFG_SECMPCINTSTAT__RES20_WIDTH                                            1
#define SACFG_SECMPCINTSTAT__RES20_MASK                                             (0x1 << SACFG_SECMPCINTSTAT__RES20_POS)
#define SACFG_SECMPCINTSTAT__RES20_SET(x)                                           (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__RES20_POS)
#define SACFG_SECMPCINTSTAT__RES20_CLEAR                                            (~SACFG_SECMPCINTSTAT__RES20_MASK)

/* Field SMPCEXP_STATUS21 definitions */
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS21_POS                                   21
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS21_WIDTH                                 1
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS21_MASK                                  (0x1 << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS21_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS21_SET(x)                                (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS21_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS21_CLEAR                                 (~SACFG_SECMPCINTSTAT__SMPCEXP_STATUS21_MASK)

/* Field RES22 definitions */
#define SACFG_SECMPCINTSTAT__RES22_POS                                              22
#define SACFG_SECMPCINTSTAT__RES22_WIDTH                                            1
#define SACFG_SECMPCINTSTAT__RES22_MASK                                             (0x1 << SACFG_SECMPCINTSTAT__RES22_POS)
#define SACFG_SECMPCINTSTAT__RES22_SET(x)                                           (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__RES22_POS)
#define SACFG_SECMPCINTSTAT__RES22_CLEAR                                            (~SACFG_SECMPCINTSTAT__RES22_MASK)

/* Field SMPCEXP_STATUS23 definitions */
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS23_POS                                   23
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS23_WIDTH                                 1
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS23_MASK                                  (0x1 << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS23_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS23_SET(x)                                (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS23_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS23_CLEAR                                 (~SACFG_SECMPCINTSTAT__SMPCEXP_STATUS23_MASK)

/* Field SMPCEXP_STATUS24 definitions */
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS24_POS                                   24
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS24_WIDTH                                 1
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS24_MASK                                  (0x1 << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS24_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS24_SET(x)                                (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS24_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS24_CLEAR                                 (~SACFG_SECMPCINTSTAT__SMPCEXP_STATUS24_MASK)

/* Field RES25 definitions */
#define SACFG_SECMPCINTSTAT__RES25_POS                                              25
#define SACFG_SECMPCINTSTAT__RES25_WIDTH                                            1
#define SACFG_SECMPCINTSTAT__RES25_MASK                                             (0x1 << SACFG_SECMPCINTSTAT__RES25_POS)
#define SACFG_SECMPCINTSTAT__RES25_SET(x)                                           (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__RES25_POS)
#define SACFG_SECMPCINTSTAT__RES25_CLEAR                                            (~SACFG_SECMPCINTSTAT__RES25_MASK)

/* Field SMPCEXP_STATUS26 definitions */
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS26_POS                                   26
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS26_WIDTH                                 1
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS26_MASK                                  (0x1 << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS26_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS26_SET(x)                                (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS26_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS26_CLEAR                                 (~SACFG_SECMPCINTSTAT__SMPCEXP_STATUS26_MASK)

/* Field RES27 definitions */
#define SACFG_SECMPCINTSTAT__RES27_POS                                              27
#define SACFG_SECMPCINTSTAT__RES27_WIDTH                                            1
#define SACFG_SECMPCINTSTAT__RES27_MASK                                             (0x1 << SACFG_SECMPCINTSTAT__RES27_POS)
#define SACFG_SECMPCINTSTAT__RES27_SET(x)                                           (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__RES27_POS)
#define SACFG_SECMPCINTSTAT__RES27_CLEAR                                            (~SACFG_SECMPCINTSTAT__RES27_MASK)

/* Field RES28 definitions */
#define SACFG_SECMPCINTSTAT__RES28_POS                                              28
#define SACFG_SECMPCINTSTAT__RES28_WIDTH                                            1
#define SACFG_SECMPCINTSTAT__RES28_MASK                                             (0x1 << SACFG_SECMPCINTSTAT__RES28_POS)
#define SACFG_SECMPCINTSTAT__RES28_SET(x)                                           (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__RES28_POS)
#define SACFG_SECMPCINTSTAT__RES28_CLEAR                                            (~SACFG_SECMPCINTSTAT__RES28_MASK)

/* Field SMPCEXP_STATUS29 definitions */
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS29_POS                                   29
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS29_WIDTH                                 1
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS29_MASK                                  (0x1 << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS29_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS29_SET(x)                                (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS29_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS29_CLEAR                                 (~SACFG_SECMPCINTSTAT__SMPCEXP_STATUS29_MASK)

/* Field RES30 definitions */
#define SACFG_SECMPCINTSTAT__RES30_POS                                              30
#define SACFG_SECMPCINTSTAT__RES30_WIDTH                                            1
#define SACFG_SECMPCINTSTAT__RES30_MASK                                             (0x1 << SACFG_SECMPCINTSTAT__RES30_POS)
#define SACFG_SECMPCINTSTAT__RES30_SET(x)                                           (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__RES30_POS)
#define SACFG_SECMPCINTSTAT__RES30_CLEAR                                            (~SACFG_SECMPCINTSTAT__RES30_MASK)

/* Field SMPCEXP_STATUS31 definitions */
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS31_POS                                   31
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS31_WIDTH                                 1
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS31_MASK                                  (0x1 << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS31_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS31_SET(x)                                (((x) & 0x1 ) << SACFG_SECMPCINTSTAT__SMPCEXP_STATUS31_POS)
#define SACFG_SECMPCINTSTAT__SMPCEXP_STATUS31_CLEAR                                 (~SACFG_SECMPCINTSTAT__SMPCEXP_STATUS31_MASK)


/* Register SECPPCINTSTAT */
#define SACFG_SECPPCINTSTAT_OFFSET                                                  0x020
#define SACFG_SECPPCINTSTAT_SIZE                                                    32
#define SACFG_SECPPCINTSTAT_RESET                                                   0x0

/* Fields for register SECPPCINTSTAT */

/* Field SPERIPHPPC0_STATUS definitions */
#define SACFG_SECPPCINTSTAT__SPERIPHPPC0_STATUS_POS                                 0
#define SACFG_SECPPCINTSTAT__SPERIPHPPC0_STATUS_WIDTH                               1
#define SACFG_SECPPCINTSTAT__SPERIPHPPC0_STATUS_MASK                                (0x1 << SACFG_SECPPCINTSTAT__SPERIPHPPC0_STATUS_POS)
#define SACFG_SECPPCINTSTAT__SPERIPHPPC0_STATUS_SET(x)                              (((x) & 0x1 ) << SACFG_SECPPCINTSTAT__SPERIPHPPC0_STATUS_POS)
#define SACFG_SECPPCINTSTAT__SPERIPHPPC0_STATUS_CLEAR                               (~SACFG_SECPPCINTSTAT__SPERIPHPPC0_STATUS_MASK)

/* Field SPERIPHPPC1_STATUS definitions */
#define SACFG_SECPPCINTSTAT__SPERIPHPPC1_STATUS_POS                                 1
#define SACFG_SECPPCINTSTAT__SPERIPHPPC1_STATUS_WIDTH                               1
#define SACFG_SECPPCINTSTAT__SPERIPHPPC1_STATUS_MASK                                (0x1 << SACFG_SECPPCINTSTAT__SPERIPHPPC1_STATUS_POS)
#define SACFG_SECPPCINTSTAT__SPERIPHPPC1_STATUS_SET(x)                              (((x) & 0x1 ) << SACFG_SECPPCINTSTAT__SPERIPHPPC1_STATUS_POS)
#define SACFG_SECPPCINTSTAT__SPERIPHPPC1_STATUS_CLEAR                               (~SACFG_SECPPCINTSTAT__SPERIPHPPC1_STATUS_MASK)

/* Field RES0 definitions */
#define SACFG_SECPPCINTSTAT__RES0_POS                                               2
#define SACFG_SECPPCINTSTAT__RES0_WIDTH                                             2
#define SACFG_SECPPCINTSTAT__RES0_MASK                                              (0x3 << SACFG_SECPPCINTSTAT__RES0_POS)
#define SACFG_SECPPCINTSTAT__RES0_SET(x)                                            (((x) & 0x3 ) << SACFG_SECPPCINTSTAT__RES0_POS)
#define SACFG_SECPPCINTSTAT__RES0_CLEAR                                             (~SACFG_SECPPCINTSTAT__RES0_MASK)

/* Field SPERIPHPPCEXP_STATUS definitions */
#define SACFG_SECPPCINTSTAT__SPERIPHPPCEXP_STATUS_POS                               4
#define SACFG_SECPPCINTSTAT__SPERIPHPPCEXP_STATUS_WIDTH                             4
#define SACFG_SECPPCINTSTAT__SPERIPHPPCEXP_STATUS_MASK                              (0xf << SACFG_SECPPCINTSTAT__SPERIPHPPCEXP_STATUS_POS)
#define SACFG_SECPPCINTSTAT__SPERIPHPPCEXP_STATUS_SET(x)                            (((x) & 0xf ) << SACFG_SECPPCINTSTAT__SPERIPHPPCEXP_STATUS_POS)
#define SACFG_SECPPCINTSTAT__SPERIPHPPCEXP_STATUS_CLEAR                             (~SACFG_SECPPCINTSTAT__SPERIPHPPCEXP_STATUS_MASK)

/* Field RES1 definitions */
#define SACFG_SECPPCINTSTAT__RES1_POS                                               8
#define SACFG_SECPPCINTSTAT__RES1_WIDTH                                             12
#define SACFG_SECPPCINTSTAT__RES1_MASK                                              (0xfff << SACFG_SECPPCINTSTAT__RES1_POS)
#define SACFG_SECPPCINTSTAT__RES1_SET(x)                                            (((x) & 0xfff ) << SACFG_SECPPCINTSTAT__RES1_POS)
#define SACFG_SECPPCINTSTAT__RES1_CLEAR                                             (~SACFG_SECPPCINTSTAT__RES1_MASK)

/* Field SMAINPPCEXP_STATUS definitions */
#define SACFG_SECPPCINTSTAT__SMAINPPCEXP_STATUS_POS                                 20
#define SACFG_SECPPCINTSTAT__SMAINPPCEXP_STATUS_WIDTH                               4
#define SACFG_SECPPCINTSTAT__SMAINPPCEXP_STATUS_MASK                                (0xf << SACFG_SECPPCINTSTAT__SMAINPPCEXP_STATUS_POS)
#define SACFG_SECPPCINTSTAT__SMAINPPCEXP_STATUS_SET(x)                              (((x) & 0xf ) << SACFG_SECPPCINTSTAT__SMAINPPCEXP_STATUS_POS)
#define SACFG_SECPPCINTSTAT__SMAINPPCEXP_STATUS_CLEAR                               (~SACFG_SECPPCINTSTAT__SMAINPPCEXP_STATUS_MASK)

/* Field RES2 definitions */
#define SACFG_SECPPCINTSTAT__RES2_POS                                               24
#define SACFG_SECPPCINTSTAT__RES2_WIDTH                                             8
#define SACFG_SECPPCINTSTAT__RES2_MASK                                              (0xff << SACFG_SECPPCINTSTAT__RES2_POS)
#define SACFG_SECPPCINTSTAT__RES2_SET(x)                                            (((x) & 0xff ) << SACFG_SECPPCINTSTAT__RES2_POS)
#define SACFG_SECPPCINTSTAT__RES2_CLEAR                                             (~SACFG_SECPPCINTSTAT__RES2_MASK)


/* Register SECPPCINTCLR */
#define SACFG_SECPPCINTCLR_OFFSET                                                   0x024
#define SACFG_SECPPCINTCLR_SIZE                                                     32
#define SACFG_SECPPCINTCLR_RESET                                                    0x0

/* Fields for register SECPPCINTCLR */

/* Field SPERIPHPPC0_CLR definitions */
#define SACFG_SECPPCINTCLR__SPERIPHPPC0_CLR_POS                                     0
#define SACFG_SECPPCINTCLR__SPERIPHPPC0_CLR_WIDTH                                   1
#define SACFG_SECPPCINTCLR__SPERIPHPPC0_CLR_MASK                                    (0x1 << SACFG_SECPPCINTCLR__SPERIPHPPC0_CLR_POS)
#define SACFG_SECPPCINTCLR__SPERIPHPPC0_CLR_SET(x)                                  (((x) & 0x1 ) << SACFG_SECPPCINTCLR__SPERIPHPPC0_CLR_POS)
#define SACFG_SECPPCINTCLR__SPERIPHPPC0_CLR_CLEAR                                   (~SACFG_SECPPCINTCLR__SPERIPHPPC0_CLR_MASK)

/* Field SPERIPHPPC1_CLR definitions */
#define SACFG_SECPPCINTCLR__SPERIPHPPC1_CLR_POS                                     1
#define SACFG_SECPPCINTCLR__SPERIPHPPC1_CLR_WIDTH                                   1
#define SACFG_SECPPCINTCLR__SPERIPHPPC1_CLR_MASK                                    (0x1 << SACFG_SECPPCINTCLR__SPERIPHPPC1_CLR_POS)
#define SACFG_SECPPCINTCLR__SPERIPHPPC1_CLR_SET(x)                                  (((x) & 0x1 ) << SACFG_SECPPCINTCLR__SPERIPHPPC1_CLR_POS)
#define SACFG_SECPPCINTCLR__SPERIPHPPC1_CLR_CLEAR                                   (~SACFG_SECPPCINTCLR__SPERIPHPPC1_CLR_MASK)

/* Field RES0 definitions */
#define SACFG_SECPPCINTCLR__RES0_POS                                                2
#define SACFG_SECPPCINTCLR__RES0_WIDTH                                              2
#define SACFG_SECPPCINTCLR__RES0_MASK                                               (0x3 << SACFG_SECPPCINTCLR__RES0_POS)
#define SACFG_SECPPCINTCLR__RES0_SET(x)                                             (((x) & 0x3 ) << SACFG_SECPPCINTCLR__RES0_POS)
#define SACFG_SECPPCINTCLR__RES0_CLEAR                                              (~SACFG_SECPPCINTCLR__RES0_MASK)

/* Field SPERIPHPPCEXP_CLR0 definitions */
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR0_POS                                  4
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR0_WIDTH                                1
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR0_MASK                                 (0x1 << SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR0_POS)
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR0_SET(x)                               (((x) & 0x1 ) << SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR0_POS)
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR0_CLEAR                                (~SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR0_MASK)

/* Field SPERIPHPPCEXP_CLR1 definitions */
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR1_POS                                  5
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR1_WIDTH                                1
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR1_MASK                                 (0x1 << SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR1_POS)
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR1_SET(x)                               (((x) & 0x1 ) << SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR1_POS)
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR1_CLEAR                                (~SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR1_MASK)

/* Field SPERIPHPPCEXP_CLR2 definitions */
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR2_POS                                  6
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR2_WIDTH                                1
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR2_MASK                                 (0x1 << SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR2_POS)
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR2_SET(x)                               (((x) & 0x1 ) << SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR2_POS)
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR2_CLEAR                                (~SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR2_MASK)

/* Field SPERIPHPPCEXP_CLR3 definitions */
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR3_POS                                  7
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR3_WIDTH                                1
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR3_MASK                                 (0x1 << SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR3_POS)
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR3_SET(x)                               (((x) & 0x1 ) << SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR3_POS)
#define SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR3_CLEAR                                (~SACFG_SECPPCINTCLR__SPERIPHPPCEXP_CLR3_MASK)

/* Field RES1 definitions */
#define SACFG_SECPPCINTCLR__RES1_POS                                                8
#define SACFG_SECPPCINTCLR__RES1_WIDTH                                              12
#define SACFG_SECPPCINTCLR__RES1_MASK                                               (0xfff << SACFG_SECPPCINTCLR__RES1_POS)
#define SACFG_SECPPCINTCLR__RES1_SET(x)                                             (((x) & 0xfff ) << SACFG_SECPPCINTCLR__RES1_POS)
#define SACFG_SECPPCINTCLR__RES1_CLEAR                                              (~SACFG_SECPPCINTCLR__RES1_MASK)

/* Field SMAINPPCEXP_CLR0 definitions */
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR0_POS                                    20
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR0_WIDTH                                  1
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR0_MASK                                   (0x1 << SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR0_POS)
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR0_SET(x)                                 (((x) & 0x1 ) << SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR0_POS)
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR0_CLEAR                                  (~SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR0_MASK)

/* Field SMAINPPCEXP_CLR1 definitions */
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR1_POS                                    21
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR1_WIDTH                                  1
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR1_MASK                                   (0x1 << SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR1_POS)
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR1_SET(x)                                 (((x) & 0x1 ) << SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR1_POS)
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR1_CLEAR                                  (~SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR1_MASK)

/* Field SMAINPPCEXP_CLR2 definitions */
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR2_POS                                    22
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR2_WIDTH                                  1
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR2_MASK                                   (0x1 << SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR2_POS)
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR2_SET(x)                                 (((x) & 0x1 ) << SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR2_POS)
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR2_CLEAR                                  (~SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR2_MASK)

/* Field SMAINPPCEXP_CLR3 definitions */
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR3_POS                                    23
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR3_WIDTH                                  1
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR3_MASK                                   (0x1 << SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR3_POS)
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR3_SET(x)                                 (((x) & 0x1 ) << SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR3_POS)
#define SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR3_CLEAR                                  (~SACFG_SECPPCINTCLR__SMAINPPCEXP_CLR3_MASK)

/* Field RES2 definitions */
#define SACFG_SECPPCINTCLR__RES2_POS                                                24
#define SACFG_SECPPCINTCLR__RES2_WIDTH                                              8
#define SACFG_SECPPCINTCLR__RES2_MASK                                               (0xff << SACFG_SECPPCINTCLR__RES2_POS)
#define SACFG_SECPPCINTCLR__RES2_SET(x)                                             (((x) & 0xff ) << SACFG_SECPPCINTCLR__RES2_POS)
#define SACFG_SECPPCINTCLR__RES2_CLEAR                                              (~SACFG_SECPPCINTCLR__RES2_MASK)


/* Register SECPPCINTEN */
#define SACFG_SECPPCINTEN_OFFSET                                                    0x028
#define SACFG_SECPPCINTEN_SIZE                                                      32
#define SACFG_SECPPCINTEN_RESET                                                     0x0

/* Fields for register SECPPCINTEN */

/* Field SPERIPHPPC0_EN definitions */
#define SACFG_SECPPCINTEN__SPERIPHPPC0_EN_POS                                       0
#define SACFG_SECPPCINTEN__SPERIPHPPC0_EN_WIDTH                                     1
#define SACFG_SECPPCINTEN__SPERIPHPPC0_EN_MASK                                      (0x1 << SACFG_SECPPCINTEN__SPERIPHPPC0_EN_POS)
#define SACFG_SECPPCINTEN__SPERIPHPPC0_EN_SET(x)                                    (((x) & 0x1 ) << SACFG_SECPPCINTEN__SPERIPHPPC0_EN_POS)
#define SACFG_SECPPCINTEN__SPERIPHPPC0_EN_CLEAR                                     (~SACFG_SECPPCINTEN__SPERIPHPPC0_EN_MASK)

/* Field SPERIPHPPC1_EN definitions */
#define SACFG_SECPPCINTEN__SPERIPHPPC1_EN_POS                                       1
#define SACFG_SECPPCINTEN__SPERIPHPPC1_EN_WIDTH                                     1
#define SACFG_SECPPCINTEN__SPERIPHPPC1_EN_MASK                                      (0x1 << SACFG_SECPPCINTEN__SPERIPHPPC1_EN_POS)
#define SACFG_SECPPCINTEN__SPERIPHPPC1_EN_SET(x)                                    (((x) & 0x1 ) << SACFG_SECPPCINTEN__SPERIPHPPC1_EN_POS)
#define SACFG_SECPPCINTEN__SPERIPHPPC1_EN_CLEAR                                     (~SACFG_SECPPCINTEN__SPERIPHPPC1_EN_MASK)

/* Field RES0 definitions */
#define SACFG_SECPPCINTEN__RES0_POS                                                 2
#define SACFG_SECPPCINTEN__RES0_WIDTH                                               2
#define SACFG_SECPPCINTEN__RES0_MASK                                                (0x3 << SACFG_SECPPCINTEN__RES0_POS)
#define SACFG_SECPPCINTEN__RES0_SET(x)                                              (((x) & 0x3 ) << SACFG_SECPPCINTEN__RES0_POS)
#define SACFG_SECPPCINTEN__RES0_CLEAR                                               (~SACFG_SECPPCINTEN__RES0_MASK)

/* Field SPERIPHPPCEXP_EN definitions */
#define SACFG_SECPPCINTEN__SPERIPHPPCEXP_EN_POS                                     4
#define SACFG_SECPPCINTEN__SPERIPHPPCEXP_EN_WIDTH                                   4
#define SACFG_SECPPCINTEN__SPERIPHPPCEXP_EN_MASK                                    (0xf << SACFG_SECPPCINTEN__SPERIPHPPCEXP_EN_POS)
#define SACFG_SECPPCINTEN__SPERIPHPPCEXP_EN_SET(x)                                  (((x) & 0xf ) << SACFG_SECPPCINTEN__SPERIPHPPCEXP_EN_POS)
#define SACFG_SECPPCINTEN__SPERIPHPPCEXP_EN_CLEAR                                   (~SACFG_SECPPCINTEN__SPERIPHPPCEXP_EN_MASK)

/* Field RES1 definitions */
#define SACFG_SECPPCINTEN__RES1_POS                                                 8
#define SACFG_SECPPCINTEN__RES1_WIDTH                                               12
#define SACFG_SECPPCINTEN__RES1_MASK                                                (0xfff << SACFG_SECPPCINTEN__RES1_POS)
#define SACFG_SECPPCINTEN__RES1_SET(x)                                              (((x) & 0xfff ) << SACFG_SECPPCINTEN__RES1_POS)
#define SACFG_SECPPCINTEN__RES1_CLEAR                                               (~SACFG_SECPPCINTEN__RES1_MASK)

/* Field SMAINPPCEXP_EN definitions */
#define SACFG_SECPPCINTEN__SMAINPPCEXP_EN_POS                                       20
#define SACFG_SECPPCINTEN__SMAINPPCEXP_EN_WIDTH                                     4
#define SACFG_SECPPCINTEN__SMAINPPCEXP_EN_MASK                                      (0xf << SACFG_SECPPCINTEN__SMAINPPCEXP_EN_POS)
#define SACFG_SECPPCINTEN__SMAINPPCEXP_EN_SET(x)                                    (((x) & 0xf ) << SACFG_SECPPCINTEN__SMAINPPCEXP_EN_POS)
#define SACFG_SECPPCINTEN__SMAINPPCEXP_EN_CLEAR                                     (~SACFG_SECPPCINTEN__SMAINPPCEXP_EN_MASK)

/* Field RES2 definitions */
#define SACFG_SECPPCINTEN__RES2_POS                                                 24
#define SACFG_SECPPCINTEN__RES2_WIDTH                                               8
#define SACFG_SECPPCINTEN__RES2_MASK                                                (0xff << SACFG_SECPPCINTEN__RES2_POS)
#define SACFG_SECPPCINTEN__RES2_SET(x)                                              (((x) & 0xff ) << SACFG_SECPPCINTEN__RES2_POS)
#define SACFG_SECPPCINTEN__RES2_CLEAR                                               (~SACFG_SECPPCINTEN__RES2_MASK)


/* Register SECMSCINTSTAT */
#define SACFG_SECMSCINTSTAT_OFFSET                                                  0x030
#define SACFG_SECMSCINTSTAT_SIZE                                                    32
#define SACFG_SECMSCINTSTAT_RESET                                                   0x0

/* Fields for register SECMSCINTSTAT */

/* Field SMSCEXP_STATUS0 definitions */
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS0_POS                                    0
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS0_WIDTH                                  1
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS0_MASK                                   (0x1 << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS0_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS0_SET(x)                                 (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS0_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS0_CLEAR                                  (~SACFG_SECMSCINTSTAT__SMSCEXP_STATUS0_MASK)

/* Field RES1 definitions */
#define SACFG_SECMSCINTSTAT__RES1_POS                                               1
#define SACFG_SECMSCINTSTAT__RES1_WIDTH                                             1
#define SACFG_SECMSCINTSTAT__RES1_MASK                                              (0x1 << SACFG_SECMSCINTSTAT__RES1_POS)
#define SACFG_SECMSCINTSTAT__RES1_SET(x)                                            (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__RES1_POS)
#define SACFG_SECMSCINTSTAT__RES1_CLEAR                                             (~SACFG_SECMSCINTSTAT__RES1_MASK)

/* Field SMSCEXP_STATUS2 definitions */
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS2_POS                                    2
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS2_WIDTH                                  1
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS2_MASK                                   (0x1 << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS2_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS2_SET(x)                                 (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS2_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS2_CLEAR                                  (~SACFG_SECMSCINTSTAT__SMSCEXP_STATUS2_MASK)

/* Field RES3 definitions */
#define SACFG_SECMSCINTSTAT__RES3_POS                                               3
#define SACFG_SECMSCINTSTAT__RES3_WIDTH                                             1
#define SACFG_SECMSCINTSTAT__RES3_MASK                                              (0x1 << SACFG_SECMSCINTSTAT__RES3_POS)
#define SACFG_SECMSCINTSTAT__RES3_SET(x)                                            (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__RES3_POS)
#define SACFG_SECMSCINTSTAT__RES3_CLEAR                                             (~SACFG_SECMSCINTSTAT__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_SECMSCINTSTAT__RES4_POS                                               4
#define SACFG_SECMSCINTSTAT__RES4_WIDTH                                             1
#define SACFG_SECMSCINTSTAT__RES4_MASK                                              (0x1 << SACFG_SECMSCINTSTAT__RES4_POS)
#define SACFG_SECMSCINTSTAT__RES4_SET(x)                                            (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__RES4_POS)
#define SACFG_SECMSCINTSTAT__RES4_CLEAR                                             (~SACFG_SECMSCINTSTAT__RES4_MASK)

/* Field SMSCEXP_STATUS5 definitions */
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS5_POS                                    5
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS5_WIDTH                                  1
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS5_MASK                                   (0x1 << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS5_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS5_SET(x)                                 (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS5_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS5_CLEAR                                  (~SACFG_SECMSCINTSTAT__SMSCEXP_STATUS5_MASK)

/* Field RES6 definitions */
#define SACFG_SECMSCINTSTAT__RES6_POS                                               6
#define SACFG_SECMSCINTSTAT__RES6_WIDTH                                             1
#define SACFG_SECMSCINTSTAT__RES6_MASK                                              (0x1 << SACFG_SECMSCINTSTAT__RES6_POS)
#define SACFG_SECMSCINTSTAT__RES6_SET(x)                                            (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__RES6_POS)
#define SACFG_SECMSCINTSTAT__RES6_CLEAR                                             (~SACFG_SECMSCINTSTAT__RES6_MASK)

/* Field SMSCEXP_STATUS7 definitions */
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS7_POS                                    7
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS7_WIDTH                                  1
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS7_MASK                                   (0x1 << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS7_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS7_SET(x)                                 (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS7_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS7_CLEAR                                  (~SACFG_SECMSCINTSTAT__SMSCEXP_STATUS7_MASK)

/* Field SMSCEXP_STATUS8 definitions */
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS8_POS                                    8
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS8_WIDTH                                  1
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS8_MASK                                   (0x1 << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS8_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS8_SET(x)                                 (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS8_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS8_CLEAR                                  (~SACFG_SECMSCINTSTAT__SMSCEXP_STATUS8_MASK)

/* Field RES9 definitions */
#define SACFG_SECMSCINTSTAT__RES9_POS                                               9
#define SACFG_SECMSCINTSTAT__RES9_WIDTH                                             1
#define SACFG_SECMSCINTSTAT__RES9_MASK                                              (0x1 << SACFG_SECMSCINTSTAT__RES9_POS)
#define SACFG_SECMSCINTSTAT__RES9_SET(x)                                            (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__RES9_POS)
#define SACFG_SECMSCINTSTAT__RES9_CLEAR                                             (~SACFG_SECMSCINTSTAT__RES9_MASK)

/* Field SMSCEXP_STATUS10 definitions */
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS10_POS                                   10
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS10_WIDTH                                 1
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS10_MASK                                  (0x1 << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS10_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS10_SET(x)                                (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS10_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS10_CLEAR                                 (~SACFG_SECMSCINTSTAT__SMSCEXP_STATUS10_MASK)

/* Field RES11 definitions */
#define SACFG_SECMSCINTSTAT__RES11_POS                                              11
#define SACFG_SECMSCINTSTAT__RES11_WIDTH                                            1
#define SACFG_SECMSCINTSTAT__RES11_MASK                                             (0x1 << SACFG_SECMSCINTSTAT__RES11_POS)
#define SACFG_SECMSCINTSTAT__RES11_SET(x)                                           (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__RES11_POS)
#define SACFG_SECMSCINTSTAT__RES11_CLEAR                                            (~SACFG_SECMSCINTSTAT__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_SECMSCINTSTAT__RES12_POS                                              12
#define SACFG_SECMSCINTSTAT__RES12_WIDTH                                            1
#define SACFG_SECMSCINTSTAT__RES12_MASK                                             (0x1 << SACFG_SECMSCINTSTAT__RES12_POS)
#define SACFG_SECMSCINTSTAT__RES12_SET(x)                                           (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__RES12_POS)
#define SACFG_SECMSCINTSTAT__RES12_CLEAR                                            (~SACFG_SECMSCINTSTAT__RES12_MASK)

/* Field SMSCEXP_STATUS13 definitions */
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS13_POS                                   13
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS13_WIDTH                                 1
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS13_MASK                                  (0x1 << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS13_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS13_SET(x)                                (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS13_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS13_CLEAR                                 (~SACFG_SECMSCINTSTAT__SMSCEXP_STATUS13_MASK)

/* Field RES14 definitions */
#define SACFG_SECMSCINTSTAT__RES14_POS                                              14
#define SACFG_SECMSCINTSTAT__RES14_WIDTH                                            1
#define SACFG_SECMSCINTSTAT__RES14_MASK                                             (0x1 << SACFG_SECMSCINTSTAT__RES14_POS)
#define SACFG_SECMSCINTSTAT__RES14_SET(x)                                           (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__RES14_POS)
#define SACFG_SECMSCINTSTAT__RES14_CLEAR                                            (~SACFG_SECMSCINTSTAT__RES14_MASK)

/* Field SMSCEXP_STATUS15 definitions */
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS15_POS                                   15
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS15_WIDTH                                 1
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS15_MASK                                  (0x1 << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS15_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS15_SET(x)                                (((x) & 0x1 ) << SACFG_SECMSCINTSTAT__SMSCEXP_STATUS15_POS)
#define SACFG_SECMSCINTSTAT__SMSCEXP_STATUS15_CLEAR                                 (~SACFG_SECMSCINTSTAT__SMSCEXP_STATUS15_MASK)

/* Field RES16 definitions */
#define SACFG_SECMSCINTSTAT__RES16_POS                                              16
#define SACFG_SECMSCINTSTAT__RES16_WIDTH                                            16
#define SACFG_SECMSCINTSTAT__RES16_MASK                                             (0xffff << SACFG_SECMSCINTSTAT__RES16_POS)
#define SACFG_SECMSCINTSTAT__RES16_SET(x)                                           (((x) & 0xffff ) << SACFG_SECMSCINTSTAT__RES16_POS)
#define SACFG_SECMSCINTSTAT__RES16_CLEAR                                            (~SACFG_SECMSCINTSTAT__RES16_MASK)


/* Register SECMSCINTCLR */
#define SACFG_SECMSCINTCLR_OFFSET                                                   0x034
#define SACFG_SECMSCINTCLR_SIZE                                                     32
#define SACFG_SECMSCINTCLR_RESET                                                    0x0

/* Fields for register SECMSCINTCLR */

/* Field SMSCEXP_CLR0 definitions */
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR0_POS                                        0
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR0_WIDTH                                      1
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR0_MASK                                       (0x1 << SACFG_SECMSCINTCLR__SMSCEXP_CLR0_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR0_SET(x)                                     (((x) & 0x1 ) << SACFG_SECMSCINTCLR__SMSCEXP_CLR0_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR0_CLEAR                                      (~SACFG_SECMSCINTCLR__SMSCEXP_CLR0_MASK)

/* Field RES1 definitions */
#define SACFG_SECMSCINTCLR__RES1_POS                                                1
#define SACFG_SECMSCINTCLR__RES1_WIDTH                                              1
#define SACFG_SECMSCINTCLR__RES1_MASK                                               (0x1 << SACFG_SECMSCINTCLR__RES1_POS)
#define SACFG_SECMSCINTCLR__RES1_SET(x)                                             (((x) & 0x1 ) << SACFG_SECMSCINTCLR__RES1_POS)
#define SACFG_SECMSCINTCLR__RES1_CLEAR                                              (~SACFG_SECMSCINTCLR__RES1_MASK)

/* Field SMSCEXP_CLR2 definitions */
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR2_POS                                        2
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR2_WIDTH                                      1
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR2_MASK                                       (0x1 << SACFG_SECMSCINTCLR__SMSCEXP_CLR2_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR2_SET(x)                                     (((x) & 0x1 ) << SACFG_SECMSCINTCLR__SMSCEXP_CLR2_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR2_CLEAR                                      (~SACFG_SECMSCINTCLR__SMSCEXP_CLR2_MASK)

/* Field RES3 definitions */
#define SACFG_SECMSCINTCLR__RES3_POS                                                3
#define SACFG_SECMSCINTCLR__RES3_WIDTH                                              1
#define SACFG_SECMSCINTCLR__RES3_MASK                                               (0x1 << SACFG_SECMSCINTCLR__RES3_POS)
#define SACFG_SECMSCINTCLR__RES3_SET(x)                                             (((x) & 0x1 ) << SACFG_SECMSCINTCLR__RES3_POS)
#define SACFG_SECMSCINTCLR__RES3_CLEAR                                              (~SACFG_SECMSCINTCLR__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_SECMSCINTCLR__RES4_POS                                                4
#define SACFG_SECMSCINTCLR__RES4_WIDTH                                              1
#define SACFG_SECMSCINTCLR__RES4_MASK                                               (0x1 << SACFG_SECMSCINTCLR__RES4_POS)
#define SACFG_SECMSCINTCLR__RES4_SET(x)                                             (((x) & 0x1 ) << SACFG_SECMSCINTCLR__RES4_POS)
#define SACFG_SECMSCINTCLR__RES4_CLEAR                                              (~SACFG_SECMSCINTCLR__RES4_MASK)

/* Field SMSCEXP_CLR5 definitions */
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR5_POS                                        5
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR5_WIDTH                                      1
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR5_MASK                                       (0x1 << SACFG_SECMSCINTCLR__SMSCEXP_CLR5_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR5_SET(x)                                     (((x) & 0x1 ) << SACFG_SECMSCINTCLR__SMSCEXP_CLR5_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR5_CLEAR                                      (~SACFG_SECMSCINTCLR__SMSCEXP_CLR5_MASK)

/* Field RES6 definitions */
#define SACFG_SECMSCINTCLR__RES6_POS                                                6
#define SACFG_SECMSCINTCLR__RES6_WIDTH                                              1
#define SACFG_SECMSCINTCLR__RES6_MASK                                               (0x1 << SACFG_SECMSCINTCLR__RES6_POS)
#define SACFG_SECMSCINTCLR__RES6_SET(x)                                             (((x) & 0x1 ) << SACFG_SECMSCINTCLR__RES6_POS)
#define SACFG_SECMSCINTCLR__RES6_CLEAR                                              (~SACFG_SECMSCINTCLR__RES6_MASK)

/* Field SMSCEXP_CLR7 definitions */
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR7_POS                                        7
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR7_WIDTH                                      1
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR7_MASK                                       (0x1 << SACFG_SECMSCINTCLR__SMSCEXP_CLR7_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR7_SET(x)                                     (((x) & 0x1 ) << SACFG_SECMSCINTCLR__SMSCEXP_CLR7_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR7_CLEAR                                      (~SACFG_SECMSCINTCLR__SMSCEXP_CLR7_MASK)

/* Field SMSCEXP_CLR8 definitions */
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR8_POS                                        8
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR8_WIDTH                                      1
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR8_MASK                                       (0x1 << SACFG_SECMSCINTCLR__SMSCEXP_CLR8_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR8_SET(x)                                     (((x) & 0x1 ) << SACFG_SECMSCINTCLR__SMSCEXP_CLR8_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR8_CLEAR                                      (~SACFG_SECMSCINTCLR__SMSCEXP_CLR8_MASK)

/* Field RES9 definitions */
#define SACFG_SECMSCINTCLR__RES9_POS                                                9
#define SACFG_SECMSCINTCLR__RES9_WIDTH                                              1
#define SACFG_SECMSCINTCLR__RES9_MASK                                               (0x1 << SACFG_SECMSCINTCLR__RES9_POS)
#define SACFG_SECMSCINTCLR__RES9_SET(x)                                             (((x) & 0x1 ) << SACFG_SECMSCINTCLR__RES9_POS)
#define SACFG_SECMSCINTCLR__RES9_CLEAR                                              (~SACFG_SECMSCINTCLR__RES9_MASK)

/* Field SMSCEXP_CLR10 definitions */
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR10_POS                                       10
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR10_WIDTH                                     1
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR10_MASK                                      (0x1 << SACFG_SECMSCINTCLR__SMSCEXP_CLR10_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR10_SET(x)                                    (((x) & 0x1 ) << SACFG_SECMSCINTCLR__SMSCEXP_CLR10_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR10_CLEAR                                     (~SACFG_SECMSCINTCLR__SMSCEXP_CLR10_MASK)

/* Field RES11 definitions */
#define SACFG_SECMSCINTCLR__RES11_POS                                               11
#define SACFG_SECMSCINTCLR__RES11_WIDTH                                             1
#define SACFG_SECMSCINTCLR__RES11_MASK                                              (0x1 << SACFG_SECMSCINTCLR__RES11_POS)
#define SACFG_SECMSCINTCLR__RES11_SET(x)                                            (((x) & 0x1 ) << SACFG_SECMSCINTCLR__RES11_POS)
#define SACFG_SECMSCINTCLR__RES11_CLEAR                                             (~SACFG_SECMSCINTCLR__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_SECMSCINTCLR__RES12_POS                                               12
#define SACFG_SECMSCINTCLR__RES12_WIDTH                                             1
#define SACFG_SECMSCINTCLR__RES12_MASK                                              (0x1 << SACFG_SECMSCINTCLR__RES12_POS)
#define SACFG_SECMSCINTCLR__RES12_SET(x)                                            (((x) & 0x1 ) << SACFG_SECMSCINTCLR__RES12_POS)
#define SACFG_SECMSCINTCLR__RES12_CLEAR                                             (~SACFG_SECMSCINTCLR__RES12_MASK)

/* Field SMSCEXP_CLR13 definitions */
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR13_POS                                       13
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR13_WIDTH                                     1
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR13_MASK                                      (0x1 << SACFG_SECMSCINTCLR__SMSCEXP_CLR13_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR13_SET(x)                                    (((x) & 0x1 ) << SACFG_SECMSCINTCLR__SMSCEXP_CLR13_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR13_CLEAR                                     (~SACFG_SECMSCINTCLR__SMSCEXP_CLR13_MASK)

/* Field RES14 definitions */
#define SACFG_SECMSCINTCLR__RES14_POS                                               14
#define SACFG_SECMSCINTCLR__RES14_WIDTH                                             1
#define SACFG_SECMSCINTCLR__RES14_MASK                                              (0x1 << SACFG_SECMSCINTCLR__RES14_POS)
#define SACFG_SECMSCINTCLR__RES14_SET(x)                                            (((x) & 0x1 ) << SACFG_SECMSCINTCLR__RES14_POS)
#define SACFG_SECMSCINTCLR__RES14_CLEAR                                             (~SACFG_SECMSCINTCLR__RES14_MASK)

/* Field SMSCEXP_CLR15 definitions */
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR15_POS                                       15
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR15_WIDTH                                     1
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR15_MASK                                      (0x1 << SACFG_SECMSCINTCLR__SMSCEXP_CLR15_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR15_SET(x)                                    (((x) & 0x1 ) << SACFG_SECMSCINTCLR__SMSCEXP_CLR15_POS)
#define SACFG_SECMSCINTCLR__SMSCEXP_CLR15_CLEAR                                     (~SACFG_SECMSCINTCLR__SMSCEXP_CLR15_MASK)

/* Field RES16 definitions */
#define SACFG_SECMSCINTCLR__RES16_POS                                               16
#define SACFG_SECMSCINTCLR__RES16_WIDTH                                             16
#define SACFG_SECMSCINTCLR__RES16_MASK                                              (0xffff << SACFG_SECMSCINTCLR__RES16_POS)
#define SACFG_SECMSCINTCLR__RES16_SET(x)                                            (((x) & 0xffff ) << SACFG_SECMSCINTCLR__RES16_POS)
#define SACFG_SECMSCINTCLR__RES16_CLEAR                                             (~SACFG_SECMSCINTCLR__RES16_MASK)


/* Register SECMSCINTEN */
#define SACFG_SECMSCINTEN_OFFSET                                                    0x038
#define SACFG_SECMSCINTEN_SIZE                                                      32
#define SACFG_SECMSCINTEN_RESET                                                     0x0

/* Fields for register SECMSCINTEN */

/* Field SMSCEXP_EN0 definitions */
#define SACFG_SECMSCINTEN__SMSCEXP_EN0_POS                                          0
#define SACFG_SECMSCINTEN__SMSCEXP_EN0_WIDTH                                        1
#define SACFG_SECMSCINTEN__SMSCEXP_EN0_MASK                                         (0x1 << SACFG_SECMSCINTEN__SMSCEXP_EN0_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN0_SET(x)                                       (((x) & 0x1 ) << SACFG_SECMSCINTEN__SMSCEXP_EN0_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN0_CLEAR                                        (~SACFG_SECMSCINTEN__SMSCEXP_EN0_MASK)

/* Field RES1 definitions */
#define SACFG_SECMSCINTEN__RES1_POS                                                 1
#define SACFG_SECMSCINTEN__RES1_WIDTH                                               1
#define SACFG_SECMSCINTEN__RES1_MASK                                                (0x1 << SACFG_SECMSCINTEN__RES1_POS)
#define SACFG_SECMSCINTEN__RES1_SET(x)                                              (((x) & 0x1 ) << SACFG_SECMSCINTEN__RES1_POS)
#define SACFG_SECMSCINTEN__RES1_CLEAR                                               (~SACFG_SECMSCINTEN__RES1_MASK)

/* Field SMSCEXP_EN2 definitions */
#define SACFG_SECMSCINTEN__SMSCEXP_EN2_POS                                          2
#define SACFG_SECMSCINTEN__SMSCEXP_EN2_WIDTH                                        1
#define SACFG_SECMSCINTEN__SMSCEXP_EN2_MASK                                         (0x1 << SACFG_SECMSCINTEN__SMSCEXP_EN2_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN2_SET(x)                                       (((x) & 0x1 ) << SACFG_SECMSCINTEN__SMSCEXP_EN2_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN2_CLEAR                                        (~SACFG_SECMSCINTEN__SMSCEXP_EN2_MASK)

/* Field RES3 definitions */
#define SACFG_SECMSCINTEN__RES3_POS                                                 3
#define SACFG_SECMSCINTEN__RES3_WIDTH                                               1
#define SACFG_SECMSCINTEN__RES3_MASK                                                (0x1 << SACFG_SECMSCINTEN__RES3_POS)
#define SACFG_SECMSCINTEN__RES3_SET(x)                                              (((x) & 0x1 ) << SACFG_SECMSCINTEN__RES3_POS)
#define SACFG_SECMSCINTEN__RES3_CLEAR                                               (~SACFG_SECMSCINTEN__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_SECMSCINTEN__RES4_POS                                                 4
#define SACFG_SECMSCINTEN__RES4_WIDTH                                               1
#define SACFG_SECMSCINTEN__RES4_MASK                                                (0x1 << SACFG_SECMSCINTEN__RES4_POS)
#define SACFG_SECMSCINTEN__RES4_SET(x)                                              (((x) & 0x1 ) << SACFG_SECMSCINTEN__RES4_POS)
#define SACFG_SECMSCINTEN__RES4_CLEAR                                               (~SACFG_SECMSCINTEN__RES4_MASK)

/* Field SMSCEXP_EN5 definitions */
#define SACFG_SECMSCINTEN__SMSCEXP_EN5_POS                                          5
#define SACFG_SECMSCINTEN__SMSCEXP_EN5_WIDTH                                        1
#define SACFG_SECMSCINTEN__SMSCEXP_EN5_MASK                                         (0x1 << SACFG_SECMSCINTEN__SMSCEXP_EN5_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN5_SET(x)                                       (((x) & 0x1 ) << SACFG_SECMSCINTEN__SMSCEXP_EN5_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN5_CLEAR                                        (~SACFG_SECMSCINTEN__SMSCEXP_EN5_MASK)

/* Field RES6 definitions */
#define SACFG_SECMSCINTEN__RES6_POS                                                 6
#define SACFG_SECMSCINTEN__RES6_WIDTH                                               1
#define SACFG_SECMSCINTEN__RES6_MASK                                                (0x1 << SACFG_SECMSCINTEN__RES6_POS)
#define SACFG_SECMSCINTEN__RES6_SET(x)                                              (((x) & 0x1 ) << SACFG_SECMSCINTEN__RES6_POS)
#define SACFG_SECMSCINTEN__RES6_CLEAR                                               (~SACFG_SECMSCINTEN__RES6_MASK)

/* Field SMSCEXP_EN7 definitions */
#define SACFG_SECMSCINTEN__SMSCEXP_EN7_POS                                          7
#define SACFG_SECMSCINTEN__SMSCEXP_EN7_WIDTH                                        1
#define SACFG_SECMSCINTEN__SMSCEXP_EN7_MASK                                         (0x1 << SACFG_SECMSCINTEN__SMSCEXP_EN7_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN7_SET(x)                                       (((x) & 0x1 ) << SACFG_SECMSCINTEN__SMSCEXP_EN7_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN7_CLEAR                                        (~SACFG_SECMSCINTEN__SMSCEXP_EN7_MASK)

/* Field SMSCEXP_EN8 definitions */
#define SACFG_SECMSCINTEN__SMSCEXP_EN8_POS                                          8
#define SACFG_SECMSCINTEN__SMSCEXP_EN8_WIDTH                                        1
#define SACFG_SECMSCINTEN__SMSCEXP_EN8_MASK                                         (0x1 << SACFG_SECMSCINTEN__SMSCEXP_EN8_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN8_SET(x)                                       (((x) & 0x1 ) << SACFG_SECMSCINTEN__SMSCEXP_EN8_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN8_CLEAR                                        (~SACFG_SECMSCINTEN__SMSCEXP_EN8_MASK)

/* Field RES9 definitions */
#define SACFG_SECMSCINTEN__RES9_POS                                                 9
#define SACFG_SECMSCINTEN__RES9_WIDTH                                               1
#define SACFG_SECMSCINTEN__RES9_MASK                                                (0x1 << SACFG_SECMSCINTEN__RES9_POS)
#define SACFG_SECMSCINTEN__RES9_SET(x)                                              (((x) & 0x1 ) << SACFG_SECMSCINTEN__RES9_POS)
#define SACFG_SECMSCINTEN__RES9_CLEAR                                               (~SACFG_SECMSCINTEN__RES9_MASK)

/* Field SMSCEXP_EN10 definitions */
#define SACFG_SECMSCINTEN__SMSCEXP_EN10_POS                                         10
#define SACFG_SECMSCINTEN__SMSCEXP_EN10_WIDTH                                       1
#define SACFG_SECMSCINTEN__SMSCEXP_EN10_MASK                                        (0x1 << SACFG_SECMSCINTEN__SMSCEXP_EN10_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN10_SET(x)                                      (((x) & 0x1 ) << SACFG_SECMSCINTEN__SMSCEXP_EN10_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN10_CLEAR                                       (~SACFG_SECMSCINTEN__SMSCEXP_EN10_MASK)

/* Field RES11 definitions */
#define SACFG_SECMSCINTEN__RES11_POS                                                11
#define SACFG_SECMSCINTEN__RES11_WIDTH                                              1
#define SACFG_SECMSCINTEN__RES11_MASK                                               (0x1 << SACFG_SECMSCINTEN__RES11_POS)
#define SACFG_SECMSCINTEN__RES11_SET(x)                                             (((x) & 0x1 ) << SACFG_SECMSCINTEN__RES11_POS)
#define SACFG_SECMSCINTEN__RES11_CLEAR                                              (~SACFG_SECMSCINTEN__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_SECMSCINTEN__RES12_POS                                                12
#define SACFG_SECMSCINTEN__RES12_WIDTH                                              1
#define SACFG_SECMSCINTEN__RES12_MASK                                               (0x1 << SACFG_SECMSCINTEN__RES12_POS)
#define SACFG_SECMSCINTEN__RES12_SET(x)                                             (((x) & 0x1 ) << SACFG_SECMSCINTEN__RES12_POS)
#define SACFG_SECMSCINTEN__RES12_CLEAR                                              (~SACFG_SECMSCINTEN__RES12_MASK)

/* Field SMSCEXP_EN13 definitions */
#define SACFG_SECMSCINTEN__SMSCEXP_EN13_POS                                         13
#define SACFG_SECMSCINTEN__SMSCEXP_EN13_WIDTH                                       1
#define SACFG_SECMSCINTEN__SMSCEXP_EN13_MASK                                        (0x1 << SACFG_SECMSCINTEN__SMSCEXP_EN13_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN13_SET(x)                                      (((x) & 0x1 ) << SACFG_SECMSCINTEN__SMSCEXP_EN13_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN13_CLEAR                                       (~SACFG_SECMSCINTEN__SMSCEXP_EN13_MASK)

/* Field RES14 definitions */
#define SACFG_SECMSCINTEN__RES14_POS                                                14
#define SACFG_SECMSCINTEN__RES14_WIDTH                                              1
#define SACFG_SECMSCINTEN__RES14_MASK                                               (0x1 << SACFG_SECMSCINTEN__RES14_POS)
#define SACFG_SECMSCINTEN__RES14_SET(x)                                             (((x) & 0x1 ) << SACFG_SECMSCINTEN__RES14_POS)
#define SACFG_SECMSCINTEN__RES14_CLEAR                                              (~SACFG_SECMSCINTEN__RES14_MASK)

/* Field SMSCEXP_EN15 definitions */
#define SACFG_SECMSCINTEN__SMSCEXP_EN15_POS                                         15
#define SACFG_SECMSCINTEN__SMSCEXP_EN15_WIDTH                                       1
#define SACFG_SECMSCINTEN__SMSCEXP_EN15_MASK                                        (0x1 << SACFG_SECMSCINTEN__SMSCEXP_EN15_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN15_SET(x)                                      (((x) & 0x1 ) << SACFG_SECMSCINTEN__SMSCEXP_EN15_POS)
#define SACFG_SECMSCINTEN__SMSCEXP_EN15_CLEAR                                       (~SACFG_SECMSCINTEN__SMSCEXP_EN15_MASK)

/* Field RES16 definitions */
#define SACFG_SECMSCINTEN__RES16_POS                                                16
#define SACFG_SECMSCINTEN__RES16_WIDTH                                              16
#define SACFG_SECMSCINTEN__RES16_MASK                                               (0xffff << SACFG_SECMSCINTEN__RES16_POS)
#define SACFG_SECMSCINTEN__RES16_SET(x)                                             (((x) & 0xffff ) << SACFG_SECMSCINTEN__RES16_POS)
#define SACFG_SECMSCINTEN__RES16_CLEAR                                              (~SACFG_SECMSCINTEN__RES16_MASK)


/* Register BRGINTSTAT */
#define SACFG_BRGINTSTAT_OFFSET                                                     0x040
#define SACFG_BRGINTSTAT_SIZE                                                       32
#define SACFG_BRGINTSTAT_RESET                                                      0x0

/* Fields for register BRGINTSTAT */

/* Field BRGEXP_STATUS0 definitions */
#define SACFG_BRGINTSTAT__BRGEXP_STATUS0_POS                                        0
#define SACFG_BRGINTSTAT__BRGEXP_STATUS0_WIDTH                                      1
#define SACFG_BRGINTSTAT__BRGEXP_STATUS0_MASK                                       (0x1 << SACFG_BRGINTSTAT__BRGEXP_STATUS0_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS0_SET(x)                                     (((x) & 0x1 ) << SACFG_BRGINTSTAT__BRGEXP_STATUS0_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS0_CLEAR                                      (~SACFG_BRGINTSTAT__BRGEXP_STATUS0_MASK)

/* Field RES1 definitions */
#define SACFG_BRGINTSTAT__RES1_POS                                                  1
#define SACFG_BRGINTSTAT__RES1_WIDTH                                                1
#define SACFG_BRGINTSTAT__RES1_MASK                                                 (0x1 << SACFG_BRGINTSTAT__RES1_POS)
#define SACFG_BRGINTSTAT__RES1_SET(x)                                               (((x) & 0x1 ) << SACFG_BRGINTSTAT__RES1_POS)
#define SACFG_BRGINTSTAT__RES1_CLEAR                                                (~SACFG_BRGINTSTAT__RES1_MASK)

/* Field BRGEXP_STATUS2 definitions */
#define SACFG_BRGINTSTAT__BRGEXP_STATUS2_POS                                        2
#define SACFG_BRGINTSTAT__BRGEXP_STATUS2_WIDTH                                      1
#define SACFG_BRGINTSTAT__BRGEXP_STATUS2_MASK                                       (0x1 << SACFG_BRGINTSTAT__BRGEXP_STATUS2_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS2_SET(x)                                     (((x) & 0x1 ) << SACFG_BRGINTSTAT__BRGEXP_STATUS2_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS2_CLEAR                                      (~SACFG_BRGINTSTAT__BRGEXP_STATUS2_MASK)

/* Field RES3 definitions */
#define SACFG_BRGINTSTAT__RES3_POS                                                  3
#define SACFG_BRGINTSTAT__RES3_WIDTH                                                1
#define SACFG_BRGINTSTAT__RES3_MASK                                                 (0x1 << SACFG_BRGINTSTAT__RES3_POS)
#define SACFG_BRGINTSTAT__RES3_SET(x)                                               (((x) & 0x1 ) << SACFG_BRGINTSTAT__RES3_POS)
#define SACFG_BRGINTSTAT__RES3_CLEAR                                                (~SACFG_BRGINTSTAT__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_BRGINTSTAT__RES4_POS                                                  4
#define SACFG_BRGINTSTAT__RES4_WIDTH                                                1
#define SACFG_BRGINTSTAT__RES4_MASK                                                 (0x1 << SACFG_BRGINTSTAT__RES4_POS)
#define SACFG_BRGINTSTAT__RES4_SET(x)                                               (((x) & 0x1 ) << SACFG_BRGINTSTAT__RES4_POS)
#define SACFG_BRGINTSTAT__RES4_CLEAR                                                (~SACFG_BRGINTSTAT__RES4_MASK)

/* Field BRGEXP_STATUS5 definitions */
#define SACFG_BRGINTSTAT__BRGEXP_STATUS5_POS                                        5
#define SACFG_BRGINTSTAT__BRGEXP_STATUS5_WIDTH                                      1
#define SACFG_BRGINTSTAT__BRGEXP_STATUS5_MASK                                       (0x1 << SACFG_BRGINTSTAT__BRGEXP_STATUS5_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS5_SET(x)                                     (((x) & 0x1 ) << SACFG_BRGINTSTAT__BRGEXP_STATUS5_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS5_CLEAR                                      (~SACFG_BRGINTSTAT__BRGEXP_STATUS5_MASK)

/* Field RES6 definitions */
#define SACFG_BRGINTSTAT__RES6_POS                                                  6
#define SACFG_BRGINTSTAT__RES6_WIDTH                                                1
#define SACFG_BRGINTSTAT__RES6_MASK                                                 (0x1 << SACFG_BRGINTSTAT__RES6_POS)
#define SACFG_BRGINTSTAT__RES6_SET(x)                                               (((x) & 0x1 ) << SACFG_BRGINTSTAT__RES6_POS)
#define SACFG_BRGINTSTAT__RES6_CLEAR                                                (~SACFG_BRGINTSTAT__RES6_MASK)

/* Field BRGEXP_STATUS7 definitions */
#define SACFG_BRGINTSTAT__BRGEXP_STATUS7_POS                                        7
#define SACFG_BRGINTSTAT__BRGEXP_STATUS7_WIDTH                                      1
#define SACFG_BRGINTSTAT__BRGEXP_STATUS7_MASK                                       (0x1 << SACFG_BRGINTSTAT__BRGEXP_STATUS7_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS7_SET(x)                                     (((x) & 0x1 ) << SACFG_BRGINTSTAT__BRGEXP_STATUS7_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS7_CLEAR                                      (~SACFG_BRGINTSTAT__BRGEXP_STATUS7_MASK)

/* Field BRGEXP_STATUS8 definitions */
#define SACFG_BRGINTSTAT__BRGEXP_STATUS8_POS                                        8
#define SACFG_BRGINTSTAT__BRGEXP_STATUS8_WIDTH                                      1
#define SACFG_BRGINTSTAT__BRGEXP_STATUS8_MASK                                       (0x1 << SACFG_BRGINTSTAT__BRGEXP_STATUS8_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS8_SET(x)                                     (((x) & 0x1 ) << SACFG_BRGINTSTAT__BRGEXP_STATUS8_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS8_CLEAR                                      (~SACFG_BRGINTSTAT__BRGEXP_STATUS8_MASK)

/* Field RES9 definitions */
#define SACFG_BRGINTSTAT__RES9_POS                                                  9
#define SACFG_BRGINTSTAT__RES9_WIDTH                                                1
#define SACFG_BRGINTSTAT__RES9_MASK                                                 (0x1 << SACFG_BRGINTSTAT__RES9_POS)
#define SACFG_BRGINTSTAT__RES9_SET(x)                                               (((x) & 0x1 ) << SACFG_BRGINTSTAT__RES9_POS)
#define SACFG_BRGINTSTAT__RES9_CLEAR                                                (~SACFG_BRGINTSTAT__RES9_MASK)

/* Field BRGEXP_STATUS10 definitions */
#define SACFG_BRGINTSTAT__BRGEXP_STATUS10_POS                                       10
#define SACFG_BRGINTSTAT__BRGEXP_STATUS10_WIDTH                                     1
#define SACFG_BRGINTSTAT__BRGEXP_STATUS10_MASK                                      (0x1 << SACFG_BRGINTSTAT__BRGEXP_STATUS10_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS10_SET(x)                                    (((x) & 0x1 ) << SACFG_BRGINTSTAT__BRGEXP_STATUS10_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS10_CLEAR                                     (~SACFG_BRGINTSTAT__BRGEXP_STATUS10_MASK)

/* Field RES11 definitions */
#define SACFG_BRGINTSTAT__RES11_POS                                                 11
#define SACFG_BRGINTSTAT__RES11_WIDTH                                               1
#define SACFG_BRGINTSTAT__RES11_MASK                                                (0x1 << SACFG_BRGINTSTAT__RES11_POS)
#define SACFG_BRGINTSTAT__RES11_SET(x)                                              (((x) & 0x1 ) << SACFG_BRGINTSTAT__RES11_POS)
#define SACFG_BRGINTSTAT__RES11_CLEAR                                               (~SACFG_BRGINTSTAT__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_BRGINTSTAT__RES12_POS                                                 12
#define SACFG_BRGINTSTAT__RES12_WIDTH                                               1
#define SACFG_BRGINTSTAT__RES12_MASK                                                (0x1 << SACFG_BRGINTSTAT__RES12_POS)
#define SACFG_BRGINTSTAT__RES12_SET(x)                                              (((x) & 0x1 ) << SACFG_BRGINTSTAT__RES12_POS)
#define SACFG_BRGINTSTAT__RES12_CLEAR                                               (~SACFG_BRGINTSTAT__RES12_MASK)

/* Field BRGEXP_STATUS13 definitions */
#define SACFG_BRGINTSTAT__BRGEXP_STATUS13_POS                                       13
#define SACFG_BRGINTSTAT__BRGEXP_STATUS13_WIDTH                                     1
#define SACFG_BRGINTSTAT__BRGEXP_STATUS13_MASK                                      (0x1 << SACFG_BRGINTSTAT__BRGEXP_STATUS13_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS13_SET(x)                                    (((x) & 0x1 ) << SACFG_BRGINTSTAT__BRGEXP_STATUS13_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS13_CLEAR                                     (~SACFG_BRGINTSTAT__BRGEXP_STATUS13_MASK)

/* Field RES14 definitions */
#define SACFG_BRGINTSTAT__RES14_POS                                                 14
#define SACFG_BRGINTSTAT__RES14_WIDTH                                               1
#define SACFG_BRGINTSTAT__RES14_MASK                                                (0x1 << SACFG_BRGINTSTAT__RES14_POS)
#define SACFG_BRGINTSTAT__RES14_SET(x)                                              (((x) & 0x1 ) << SACFG_BRGINTSTAT__RES14_POS)
#define SACFG_BRGINTSTAT__RES14_CLEAR                                               (~SACFG_BRGINTSTAT__RES14_MASK)

/* Field BRGEXP_STATUS15 definitions */
#define SACFG_BRGINTSTAT__BRGEXP_STATUS15_POS                                       15
#define SACFG_BRGINTSTAT__BRGEXP_STATUS15_WIDTH                                     1
#define SACFG_BRGINTSTAT__BRGEXP_STATUS15_MASK                                      (0x1 << SACFG_BRGINTSTAT__BRGEXP_STATUS15_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS15_SET(x)                                    (((x) & 0x1 ) << SACFG_BRGINTSTAT__BRGEXP_STATUS15_POS)
#define SACFG_BRGINTSTAT__BRGEXP_STATUS15_CLEAR                                     (~SACFG_BRGINTSTAT__BRGEXP_STATUS15_MASK)

/* Field RES16 definitions */
#define SACFG_BRGINTSTAT__RES16_POS                                                 16
#define SACFG_BRGINTSTAT__RES16_WIDTH                                               16
#define SACFG_BRGINTSTAT__RES16_MASK                                                (0xffff << SACFG_BRGINTSTAT__RES16_POS)
#define SACFG_BRGINTSTAT__RES16_SET(x)                                              (((x) & 0xffff ) << SACFG_BRGINTSTAT__RES16_POS)
#define SACFG_BRGINTSTAT__RES16_CLEAR                                               (~SACFG_BRGINTSTAT__RES16_MASK)


/* Register BRGINTCLR */
#define SACFG_BRGINTCLR_OFFSET                                                      0x044
#define SACFG_BRGINTCLR_SIZE                                                        32
#define SACFG_BRGINTCLR_RESET                                                       0x0

/* Fields for register BRGINTCLR */

/* Field BRGEXP_CLR0 definitions */
#define SACFG_BRGINTCLR__BRGEXP_CLR0_POS                                            0
#define SACFG_BRGINTCLR__BRGEXP_CLR0_WIDTH                                          1
#define SACFG_BRGINTCLR__BRGEXP_CLR0_MASK                                           (0x1 << SACFG_BRGINTCLR__BRGEXP_CLR0_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR0_SET(x)                                         (((x) & 0x1 ) << SACFG_BRGINTCLR__BRGEXP_CLR0_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR0_CLEAR                                          (~SACFG_BRGINTCLR__BRGEXP_CLR0_MASK)

/* Field RES1 definitions */
#define SACFG_BRGINTCLR__RES1_POS                                                   1
#define SACFG_BRGINTCLR__RES1_WIDTH                                                 1
#define SACFG_BRGINTCLR__RES1_MASK                                                  (0x1 << SACFG_BRGINTCLR__RES1_POS)
#define SACFG_BRGINTCLR__RES1_SET(x)                                                (((x) & 0x1 ) << SACFG_BRGINTCLR__RES1_POS)
#define SACFG_BRGINTCLR__RES1_CLEAR                                                 (~SACFG_BRGINTCLR__RES1_MASK)

/* Field BRGEXP_CLR2 definitions */
#define SACFG_BRGINTCLR__BRGEXP_CLR2_POS                                            2
#define SACFG_BRGINTCLR__BRGEXP_CLR2_WIDTH                                          1
#define SACFG_BRGINTCLR__BRGEXP_CLR2_MASK                                           (0x1 << SACFG_BRGINTCLR__BRGEXP_CLR2_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR2_SET(x)                                         (((x) & 0x1 ) << SACFG_BRGINTCLR__BRGEXP_CLR2_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR2_CLEAR                                          (~SACFG_BRGINTCLR__BRGEXP_CLR2_MASK)

/* Field RES3 definitions */
#define SACFG_BRGINTCLR__RES3_POS                                                   3
#define SACFG_BRGINTCLR__RES3_WIDTH                                                 1
#define SACFG_BRGINTCLR__RES3_MASK                                                  (0x1 << SACFG_BRGINTCLR__RES3_POS)
#define SACFG_BRGINTCLR__RES3_SET(x)                                                (((x) & 0x1 ) << SACFG_BRGINTCLR__RES3_POS)
#define SACFG_BRGINTCLR__RES3_CLEAR                                                 (~SACFG_BRGINTCLR__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_BRGINTCLR__RES4_POS                                                   4
#define SACFG_BRGINTCLR__RES4_WIDTH                                                 1
#define SACFG_BRGINTCLR__RES4_MASK                                                  (0x1 << SACFG_BRGINTCLR__RES4_POS)
#define SACFG_BRGINTCLR__RES4_SET(x)                                                (((x) & 0x1 ) << SACFG_BRGINTCLR__RES4_POS)
#define SACFG_BRGINTCLR__RES4_CLEAR                                                 (~SACFG_BRGINTCLR__RES4_MASK)

/* Field BRGEXP_CLR5 definitions */
#define SACFG_BRGINTCLR__BRGEXP_CLR5_POS                                            5
#define SACFG_BRGINTCLR__BRGEXP_CLR5_WIDTH                                          1
#define SACFG_BRGINTCLR__BRGEXP_CLR5_MASK                                           (0x1 << SACFG_BRGINTCLR__BRGEXP_CLR5_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR5_SET(x)                                         (((x) & 0x1 ) << SACFG_BRGINTCLR__BRGEXP_CLR5_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR5_CLEAR                                          (~SACFG_BRGINTCLR__BRGEXP_CLR5_MASK)

/* Field RES6 definitions */
#define SACFG_BRGINTCLR__RES6_POS                                                   6
#define SACFG_BRGINTCLR__RES6_WIDTH                                                 1
#define SACFG_BRGINTCLR__RES6_MASK                                                  (0x1 << SACFG_BRGINTCLR__RES6_POS)
#define SACFG_BRGINTCLR__RES6_SET(x)                                                (((x) & 0x1 ) << SACFG_BRGINTCLR__RES6_POS)
#define SACFG_BRGINTCLR__RES6_CLEAR                                                 (~SACFG_BRGINTCLR__RES6_MASK)

/* Field BRGEXP_CLR7 definitions */
#define SACFG_BRGINTCLR__BRGEXP_CLR7_POS                                            7
#define SACFG_BRGINTCLR__BRGEXP_CLR7_WIDTH                                          1
#define SACFG_BRGINTCLR__BRGEXP_CLR7_MASK                                           (0x1 << SACFG_BRGINTCLR__BRGEXP_CLR7_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR7_SET(x)                                         (((x) & 0x1 ) << SACFG_BRGINTCLR__BRGEXP_CLR7_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR7_CLEAR                                          (~SACFG_BRGINTCLR__BRGEXP_CLR7_MASK)

/* Field BRGEXP_CLR8 definitions */
#define SACFG_BRGINTCLR__BRGEXP_CLR8_POS                                            8
#define SACFG_BRGINTCLR__BRGEXP_CLR8_WIDTH                                          1
#define SACFG_BRGINTCLR__BRGEXP_CLR8_MASK                                           (0x1 << SACFG_BRGINTCLR__BRGEXP_CLR8_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR8_SET(x)                                         (((x) & 0x1 ) << SACFG_BRGINTCLR__BRGEXP_CLR8_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR8_CLEAR                                          (~SACFG_BRGINTCLR__BRGEXP_CLR8_MASK)

/* Field RES9 definitions */
#define SACFG_BRGINTCLR__RES9_POS                                                   9
#define SACFG_BRGINTCLR__RES9_WIDTH                                                 1
#define SACFG_BRGINTCLR__RES9_MASK                                                  (0x1 << SACFG_BRGINTCLR__RES9_POS)
#define SACFG_BRGINTCLR__RES9_SET(x)                                                (((x) & 0x1 ) << SACFG_BRGINTCLR__RES9_POS)
#define SACFG_BRGINTCLR__RES9_CLEAR                                                 (~SACFG_BRGINTCLR__RES9_MASK)

/* Field BRGEXP_CLR10 definitions */
#define SACFG_BRGINTCLR__BRGEXP_CLR10_POS                                           10
#define SACFG_BRGINTCLR__BRGEXP_CLR10_WIDTH                                         1
#define SACFG_BRGINTCLR__BRGEXP_CLR10_MASK                                          (0x1 << SACFG_BRGINTCLR__BRGEXP_CLR10_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR10_SET(x)                                        (((x) & 0x1 ) << SACFG_BRGINTCLR__BRGEXP_CLR10_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR10_CLEAR                                         (~SACFG_BRGINTCLR__BRGEXP_CLR10_MASK)

/* Field RES11 definitions */
#define SACFG_BRGINTCLR__RES11_POS                                                  11
#define SACFG_BRGINTCLR__RES11_WIDTH                                                1
#define SACFG_BRGINTCLR__RES11_MASK                                                 (0x1 << SACFG_BRGINTCLR__RES11_POS)
#define SACFG_BRGINTCLR__RES11_SET(x)                                               (((x) & 0x1 ) << SACFG_BRGINTCLR__RES11_POS)
#define SACFG_BRGINTCLR__RES11_CLEAR                                                (~SACFG_BRGINTCLR__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_BRGINTCLR__RES12_POS                                                  12
#define SACFG_BRGINTCLR__RES12_WIDTH                                                1
#define SACFG_BRGINTCLR__RES12_MASK                                                 (0x1 << SACFG_BRGINTCLR__RES12_POS)
#define SACFG_BRGINTCLR__RES12_SET(x)                                               (((x) & 0x1 ) << SACFG_BRGINTCLR__RES12_POS)
#define SACFG_BRGINTCLR__RES12_CLEAR                                                (~SACFG_BRGINTCLR__RES12_MASK)

/* Field BRGEXP_CLR13 definitions */
#define SACFG_BRGINTCLR__BRGEXP_CLR13_POS                                           13
#define SACFG_BRGINTCLR__BRGEXP_CLR13_WIDTH                                         1
#define SACFG_BRGINTCLR__BRGEXP_CLR13_MASK                                          (0x1 << SACFG_BRGINTCLR__BRGEXP_CLR13_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR13_SET(x)                                        (((x) & 0x1 ) << SACFG_BRGINTCLR__BRGEXP_CLR13_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR13_CLEAR                                         (~SACFG_BRGINTCLR__BRGEXP_CLR13_MASK)

/* Field RES14 definitions */
#define SACFG_BRGINTCLR__RES14_POS                                                  14
#define SACFG_BRGINTCLR__RES14_WIDTH                                                1
#define SACFG_BRGINTCLR__RES14_MASK                                                 (0x1 << SACFG_BRGINTCLR__RES14_POS)
#define SACFG_BRGINTCLR__RES14_SET(x)                                               (((x) & 0x1 ) << SACFG_BRGINTCLR__RES14_POS)
#define SACFG_BRGINTCLR__RES14_CLEAR                                                (~SACFG_BRGINTCLR__RES14_MASK)

/* Field BRGEXP_CLR15 definitions */
#define SACFG_BRGINTCLR__BRGEXP_CLR15_POS                                           15
#define SACFG_BRGINTCLR__BRGEXP_CLR15_WIDTH                                         1
#define SACFG_BRGINTCLR__BRGEXP_CLR15_MASK                                          (0x1 << SACFG_BRGINTCLR__BRGEXP_CLR15_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR15_SET(x)                                        (((x) & 0x1 ) << SACFG_BRGINTCLR__BRGEXP_CLR15_POS)
#define SACFG_BRGINTCLR__BRGEXP_CLR15_CLEAR                                         (~SACFG_BRGINTCLR__BRGEXP_CLR15_MASK)

/* Field RES16 definitions */
#define SACFG_BRGINTCLR__RES16_POS                                                  16
#define SACFG_BRGINTCLR__RES16_WIDTH                                                16
#define SACFG_BRGINTCLR__RES16_MASK                                                 (0xffff << SACFG_BRGINTCLR__RES16_POS)
#define SACFG_BRGINTCLR__RES16_SET(x)                                               (((x) & 0xffff ) << SACFG_BRGINTCLR__RES16_POS)
#define SACFG_BRGINTCLR__RES16_CLEAR                                                (~SACFG_BRGINTCLR__RES16_MASK)


/* Register BRGINTEN */
#define SACFG_BRGINTEN_OFFSET                                                       0x048
#define SACFG_BRGINTEN_SIZE                                                         32
#define SACFG_BRGINTEN_RESET                                                        0x0

/* Fields for register BRGINTEN */

/* Field BRGEXP_EN0 definitions */
#define SACFG_BRGINTEN__BRGEXP_EN0_POS                                              0
#define SACFG_BRGINTEN__BRGEXP_EN0_WIDTH                                            1
#define SACFG_BRGINTEN__BRGEXP_EN0_MASK                                             (0x1 << SACFG_BRGINTEN__BRGEXP_EN0_POS)
#define SACFG_BRGINTEN__BRGEXP_EN0_SET(x)                                           (((x) & 0x1 ) << SACFG_BRGINTEN__BRGEXP_EN0_POS)
#define SACFG_BRGINTEN__BRGEXP_EN0_CLEAR                                            (~SACFG_BRGINTEN__BRGEXP_EN0_MASK)

/* Field RES1 definitions */
#define SACFG_BRGINTEN__RES1_POS                                                    1
#define SACFG_BRGINTEN__RES1_WIDTH                                                  1
#define SACFG_BRGINTEN__RES1_MASK                                                   (0x1 << SACFG_BRGINTEN__RES1_POS)
#define SACFG_BRGINTEN__RES1_SET(x)                                                 (((x) & 0x1 ) << SACFG_BRGINTEN__RES1_POS)
#define SACFG_BRGINTEN__RES1_CLEAR                                                  (~SACFG_BRGINTEN__RES1_MASK)

/* Field BRGEXP_EN2 definitions */
#define SACFG_BRGINTEN__BRGEXP_EN2_POS                                              2
#define SACFG_BRGINTEN__BRGEXP_EN2_WIDTH                                            1
#define SACFG_BRGINTEN__BRGEXP_EN2_MASK                                             (0x1 << SACFG_BRGINTEN__BRGEXP_EN2_POS)
#define SACFG_BRGINTEN__BRGEXP_EN2_SET(x)                                           (((x) & 0x1 ) << SACFG_BRGINTEN__BRGEXP_EN2_POS)
#define SACFG_BRGINTEN__BRGEXP_EN2_CLEAR                                            (~SACFG_BRGINTEN__BRGEXP_EN2_MASK)

/* Field RES3 definitions */
#define SACFG_BRGINTEN__RES3_POS                                                    3
#define SACFG_BRGINTEN__RES3_WIDTH                                                  1
#define SACFG_BRGINTEN__RES3_MASK                                                   (0x1 << SACFG_BRGINTEN__RES3_POS)
#define SACFG_BRGINTEN__RES3_SET(x)                                                 (((x) & 0x1 ) << SACFG_BRGINTEN__RES3_POS)
#define SACFG_BRGINTEN__RES3_CLEAR                                                  (~SACFG_BRGINTEN__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_BRGINTEN__RES4_POS                                                    4
#define SACFG_BRGINTEN__RES4_WIDTH                                                  1
#define SACFG_BRGINTEN__RES4_MASK                                                   (0x1 << SACFG_BRGINTEN__RES4_POS)
#define SACFG_BRGINTEN__RES4_SET(x)                                                 (((x) & 0x1 ) << SACFG_BRGINTEN__RES4_POS)
#define SACFG_BRGINTEN__RES4_CLEAR                                                  (~SACFG_BRGINTEN__RES4_MASK)

/* Field BRGEXP_EN5 definitions */
#define SACFG_BRGINTEN__BRGEXP_EN5_POS                                              5
#define SACFG_BRGINTEN__BRGEXP_EN5_WIDTH                                            1
#define SACFG_BRGINTEN__BRGEXP_EN5_MASK                                             (0x1 << SACFG_BRGINTEN__BRGEXP_EN5_POS)
#define SACFG_BRGINTEN__BRGEXP_EN5_SET(x)                                           (((x) & 0x1 ) << SACFG_BRGINTEN__BRGEXP_EN5_POS)
#define SACFG_BRGINTEN__BRGEXP_EN5_CLEAR                                            (~SACFG_BRGINTEN__BRGEXP_EN5_MASK)

/* Field RES6 definitions */
#define SACFG_BRGINTEN__RES6_POS                                                    6
#define SACFG_BRGINTEN__RES6_WIDTH                                                  1
#define SACFG_BRGINTEN__RES6_MASK                                                   (0x1 << SACFG_BRGINTEN__RES6_POS)
#define SACFG_BRGINTEN__RES6_SET(x)                                                 (((x) & 0x1 ) << SACFG_BRGINTEN__RES6_POS)
#define SACFG_BRGINTEN__RES6_CLEAR                                                  (~SACFG_BRGINTEN__RES6_MASK)

/* Field BRGEXP_EN7 definitions */
#define SACFG_BRGINTEN__BRGEXP_EN7_POS                                              7
#define SACFG_BRGINTEN__BRGEXP_EN7_WIDTH                                            1
#define SACFG_BRGINTEN__BRGEXP_EN7_MASK                                             (0x1 << SACFG_BRGINTEN__BRGEXP_EN7_POS)
#define SACFG_BRGINTEN__BRGEXP_EN7_SET(x)                                           (((x) & 0x1 ) << SACFG_BRGINTEN__BRGEXP_EN7_POS)
#define SACFG_BRGINTEN__BRGEXP_EN7_CLEAR                                            (~SACFG_BRGINTEN__BRGEXP_EN7_MASK)

/* Field BRGEXP_EN8 definitions */
#define SACFG_BRGINTEN__BRGEXP_EN8_POS                                              8
#define SACFG_BRGINTEN__BRGEXP_EN8_WIDTH                                            1
#define SACFG_BRGINTEN__BRGEXP_EN8_MASK                                             (0x1 << SACFG_BRGINTEN__BRGEXP_EN8_POS)
#define SACFG_BRGINTEN__BRGEXP_EN8_SET(x)                                           (((x) & 0x1 ) << SACFG_BRGINTEN__BRGEXP_EN8_POS)
#define SACFG_BRGINTEN__BRGEXP_EN8_CLEAR                                            (~SACFG_BRGINTEN__BRGEXP_EN8_MASK)

/* Field RES9 definitions */
#define SACFG_BRGINTEN__RES9_POS                                                    9
#define SACFG_BRGINTEN__RES9_WIDTH                                                  1
#define SACFG_BRGINTEN__RES9_MASK                                                   (0x1 << SACFG_BRGINTEN__RES9_POS)
#define SACFG_BRGINTEN__RES9_SET(x)                                                 (((x) & 0x1 ) << SACFG_BRGINTEN__RES9_POS)
#define SACFG_BRGINTEN__RES9_CLEAR                                                  (~SACFG_BRGINTEN__RES9_MASK)

/* Field BRGEXP_EN10 definitions */
#define SACFG_BRGINTEN__BRGEXP_EN10_POS                                             10
#define SACFG_BRGINTEN__BRGEXP_EN10_WIDTH                                           1
#define SACFG_BRGINTEN__BRGEXP_EN10_MASK                                            (0x1 << SACFG_BRGINTEN__BRGEXP_EN10_POS)
#define SACFG_BRGINTEN__BRGEXP_EN10_SET(x)                                          (((x) & 0x1 ) << SACFG_BRGINTEN__BRGEXP_EN10_POS)
#define SACFG_BRGINTEN__BRGEXP_EN10_CLEAR                                           (~SACFG_BRGINTEN__BRGEXP_EN10_MASK)

/* Field RES11 definitions */
#define SACFG_BRGINTEN__RES11_POS                                                   11
#define SACFG_BRGINTEN__RES11_WIDTH                                                 1
#define SACFG_BRGINTEN__RES11_MASK                                                  (0x1 << SACFG_BRGINTEN__RES11_POS)
#define SACFG_BRGINTEN__RES11_SET(x)                                                (((x) & 0x1 ) << SACFG_BRGINTEN__RES11_POS)
#define SACFG_BRGINTEN__RES11_CLEAR                                                 (~SACFG_BRGINTEN__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_BRGINTEN__RES12_POS                                                   12
#define SACFG_BRGINTEN__RES12_WIDTH                                                 1
#define SACFG_BRGINTEN__RES12_MASK                                                  (0x1 << SACFG_BRGINTEN__RES12_POS)
#define SACFG_BRGINTEN__RES12_SET(x)                                                (((x) & 0x1 ) << SACFG_BRGINTEN__RES12_POS)
#define SACFG_BRGINTEN__RES12_CLEAR                                                 (~SACFG_BRGINTEN__RES12_MASK)

/* Field BRGEXP_EN13 definitions */
#define SACFG_BRGINTEN__BRGEXP_EN13_POS                                             13
#define SACFG_BRGINTEN__BRGEXP_EN13_WIDTH                                           1
#define SACFG_BRGINTEN__BRGEXP_EN13_MASK                                            (0x1 << SACFG_BRGINTEN__BRGEXP_EN13_POS)
#define SACFG_BRGINTEN__BRGEXP_EN13_SET(x)                                          (((x) & 0x1 ) << SACFG_BRGINTEN__BRGEXP_EN13_POS)
#define SACFG_BRGINTEN__BRGEXP_EN13_CLEAR                                           (~SACFG_BRGINTEN__BRGEXP_EN13_MASK)

/* Field RES14 definitions */
#define SACFG_BRGINTEN__RES14_POS                                                   14
#define SACFG_BRGINTEN__RES14_WIDTH                                                 1
#define SACFG_BRGINTEN__RES14_MASK                                                  (0x1 << SACFG_BRGINTEN__RES14_POS)
#define SACFG_BRGINTEN__RES14_SET(x)                                                (((x) & 0x1 ) << SACFG_BRGINTEN__RES14_POS)
#define SACFG_BRGINTEN__RES14_CLEAR                                                 (~SACFG_BRGINTEN__RES14_MASK)

/* Field BRGEXP_EN15 definitions */
#define SACFG_BRGINTEN__BRGEXP_EN15_POS                                             15
#define SACFG_BRGINTEN__BRGEXP_EN15_WIDTH                                           1
#define SACFG_BRGINTEN__BRGEXP_EN15_MASK                                            (0x1 << SACFG_BRGINTEN__BRGEXP_EN15_POS)
#define SACFG_BRGINTEN__BRGEXP_EN15_SET(x)                                          (((x) & 0x1 ) << SACFG_BRGINTEN__BRGEXP_EN15_POS)
#define SACFG_BRGINTEN__BRGEXP_EN15_CLEAR                                           (~SACFG_BRGINTEN__BRGEXP_EN15_MASK)

/* Field RES16 definitions */
#define SACFG_BRGINTEN__RES16_POS                                                   16
#define SACFG_BRGINTEN__RES16_WIDTH                                                 16
#define SACFG_BRGINTEN__RES16_MASK                                                  (0xffff << SACFG_BRGINTEN__RES16_POS)
#define SACFG_BRGINTEN__RES16_SET(x)                                                (((x) & 0xffff ) << SACFG_BRGINTEN__RES16_POS)
#define SACFG_BRGINTEN__RES16_CLEAR                                                 (~SACFG_BRGINTEN__RES16_MASK)


/* Register MAINNSPPCEXP0 */
#define SACFG_MAINNSPPCEXP0_OFFSET                                                  0x060
#define SACFG_MAINNSPPCEXP0_SIZE                                                    32
#define SACFG_MAINNSPPCEXP0_RESET                                                   0x0

/* Fields for register MAINNSPPCEXP0 */

/* Field MAINNSPPCEXP00 definitions */
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP00_POS                                     0
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP00_WIDTH                                   1
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP00_MASK                                    (0x1 << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP00_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP00_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP00_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP00_CLEAR                                   (~SACFG_MAINNSPPCEXP0__MAINNSPPCEXP00_MASK)

/* Field RES1 definitions */
#define SACFG_MAINNSPPCEXP0__RES1_POS                                               1
#define SACFG_MAINNSPPCEXP0__RES1_WIDTH                                             1
#define SACFG_MAINNSPPCEXP0__RES1_MASK                                              (0x1 << SACFG_MAINNSPPCEXP0__RES1_POS)
#define SACFG_MAINNSPPCEXP0__RES1_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__RES1_POS)
#define SACFG_MAINNSPPCEXP0__RES1_CLEAR                                             (~SACFG_MAINNSPPCEXP0__RES1_MASK)

/* Field MAINNSPPCEXP02 definitions */
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP02_POS                                     2
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP02_WIDTH                                   1
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP02_MASK                                    (0x1 << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP02_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP02_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP02_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP02_CLEAR                                   (~SACFG_MAINNSPPCEXP0__MAINNSPPCEXP02_MASK)

/* Field RES3 definitions */
#define SACFG_MAINNSPPCEXP0__RES3_POS                                               3
#define SACFG_MAINNSPPCEXP0__RES3_WIDTH                                             1
#define SACFG_MAINNSPPCEXP0__RES3_MASK                                              (0x1 << SACFG_MAINNSPPCEXP0__RES3_POS)
#define SACFG_MAINNSPPCEXP0__RES3_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__RES3_POS)
#define SACFG_MAINNSPPCEXP0__RES3_CLEAR                                             (~SACFG_MAINNSPPCEXP0__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_MAINNSPPCEXP0__RES4_POS                                               4
#define SACFG_MAINNSPPCEXP0__RES4_WIDTH                                             1
#define SACFG_MAINNSPPCEXP0__RES4_MASK                                              (0x1 << SACFG_MAINNSPPCEXP0__RES4_POS)
#define SACFG_MAINNSPPCEXP0__RES4_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__RES4_POS)
#define SACFG_MAINNSPPCEXP0__RES4_CLEAR                                             (~SACFG_MAINNSPPCEXP0__RES4_MASK)

/* Field MAINNSPPCEXP05 definitions */
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP05_POS                                     5
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP05_WIDTH                                   1
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP05_MASK                                    (0x1 << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP05_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP05_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP05_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP05_CLEAR                                   (~SACFG_MAINNSPPCEXP0__MAINNSPPCEXP05_MASK)

/* Field RES6 definitions */
#define SACFG_MAINNSPPCEXP0__RES6_POS                                               6
#define SACFG_MAINNSPPCEXP0__RES6_WIDTH                                             1
#define SACFG_MAINNSPPCEXP0__RES6_MASK                                              (0x1 << SACFG_MAINNSPPCEXP0__RES6_POS)
#define SACFG_MAINNSPPCEXP0__RES6_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__RES6_POS)
#define SACFG_MAINNSPPCEXP0__RES6_CLEAR                                             (~SACFG_MAINNSPPCEXP0__RES6_MASK)

/* Field MAINNSPPCEXP07 definitions */
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP07_POS                                     7
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP07_WIDTH                                   1
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP07_MASK                                    (0x1 << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP07_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP07_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP07_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP07_CLEAR                                   (~SACFG_MAINNSPPCEXP0__MAINNSPPCEXP07_MASK)

/* Field MAINNSPPCEXP08 definitions */
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP08_POS                                     8
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP08_WIDTH                                   1
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP08_MASK                                    (0x1 << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP08_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP08_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP08_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP08_CLEAR                                   (~SACFG_MAINNSPPCEXP0__MAINNSPPCEXP08_MASK)

/* Field RES9 definitions */
#define SACFG_MAINNSPPCEXP0__RES9_POS                                               9
#define SACFG_MAINNSPPCEXP0__RES9_WIDTH                                             1
#define SACFG_MAINNSPPCEXP0__RES9_MASK                                              (0x1 << SACFG_MAINNSPPCEXP0__RES9_POS)
#define SACFG_MAINNSPPCEXP0__RES9_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__RES9_POS)
#define SACFG_MAINNSPPCEXP0__RES9_CLEAR                                             (~SACFG_MAINNSPPCEXP0__RES9_MASK)

/* Field MAINNSPPCEXP010 definitions */
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP010_POS                                    10
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP010_WIDTH                                  1
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP010_MASK                                   (0x1 << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP010_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP010_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP010_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP010_CLEAR                                  (~SACFG_MAINNSPPCEXP0__MAINNSPPCEXP010_MASK)

/* Field RES11 definitions */
#define SACFG_MAINNSPPCEXP0__RES11_POS                                              11
#define SACFG_MAINNSPPCEXP0__RES11_WIDTH                                            1
#define SACFG_MAINNSPPCEXP0__RES11_MASK                                             (0x1 << SACFG_MAINNSPPCEXP0__RES11_POS)
#define SACFG_MAINNSPPCEXP0__RES11_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__RES11_POS)
#define SACFG_MAINNSPPCEXP0__RES11_CLEAR                                            (~SACFG_MAINNSPPCEXP0__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_MAINNSPPCEXP0__RES12_POS                                              12
#define SACFG_MAINNSPPCEXP0__RES12_WIDTH                                            1
#define SACFG_MAINNSPPCEXP0__RES12_MASK                                             (0x1 << SACFG_MAINNSPPCEXP0__RES12_POS)
#define SACFG_MAINNSPPCEXP0__RES12_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__RES12_POS)
#define SACFG_MAINNSPPCEXP0__RES12_CLEAR                                            (~SACFG_MAINNSPPCEXP0__RES12_MASK)

/* Field MAINNSPPCEXP013 definitions */
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP013_POS                                    13
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP013_WIDTH                                  1
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP013_MASK                                   (0x1 << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP013_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP013_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP013_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP013_CLEAR                                  (~SACFG_MAINNSPPCEXP0__MAINNSPPCEXP013_MASK)

/* Field RES14 definitions */
#define SACFG_MAINNSPPCEXP0__RES14_POS                                              14
#define SACFG_MAINNSPPCEXP0__RES14_WIDTH                                            1
#define SACFG_MAINNSPPCEXP0__RES14_MASK                                             (0x1 << SACFG_MAINNSPPCEXP0__RES14_POS)
#define SACFG_MAINNSPPCEXP0__RES14_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__RES14_POS)
#define SACFG_MAINNSPPCEXP0__RES14_CLEAR                                            (~SACFG_MAINNSPPCEXP0__RES14_MASK)

/* Field MAINNSPPCEXP015 definitions */
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP015_POS                                    15
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP015_WIDTH                                  1
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP015_MASK                                   (0x1 << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP015_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP015_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINNSPPCEXP0__MAINNSPPCEXP015_POS)
#define SACFG_MAINNSPPCEXP0__MAINNSPPCEXP015_CLEAR                                  (~SACFG_MAINNSPPCEXP0__MAINNSPPCEXP015_MASK)

/* Field RES16 definitions */
#define SACFG_MAINNSPPCEXP0__RES16_POS                                              16
#define SACFG_MAINNSPPCEXP0__RES16_WIDTH                                            16
#define SACFG_MAINNSPPCEXP0__RES16_MASK                                             (0xffff << SACFG_MAINNSPPCEXP0__RES16_POS)
#define SACFG_MAINNSPPCEXP0__RES16_SET(x)                                           (((x) & 0xffff ) << SACFG_MAINNSPPCEXP0__RES16_POS)
#define SACFG_MAINNSPPCEXP0__RES16_CLEAR                                            (~SACFG_MAINNSPPCEXP0__RES16_MASK)


/* Register MAINNSPPCEXP1 */
#define SACFG_MAINNSPPCEXP1_OFFSET                                                  0x064
#define SACFG_MAINNSPPCEXP1_SIZE                                                    32
#define SACFG_MAINNSPPCEXP1_RESET                                                   0x0

/* Fields for register MAINNSPPCEXP1 */

/* Field MAINNSPPCEXP10 definitions */
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP10_POS                                     0
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP10_WIDTH                                   1
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP10_MASK                                    (0x1 << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP10_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP10_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP10_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP10_CLEAR                                   (~SACFG_MAINNSPPCEXP1__MAINNSPPCEXP10_MASK)

/* Field RES1 definitions */
#define SACFG_MAINNSPPCEXP1__RES1_POS                                               1
#define SACFG_MAINNSPPCEXP1__RES1_WIDTH                                             1
#define SACFG_MAINNSPPCEXP1__RES1_MASK                                              (0x1 << SACFG_MAINNSPPCEXP1__RES1_POS)
#define SACFG_MAINNSPPCEXP1__RES1_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__RES1_POS)
#define SACFG_MAINNSPPCEXP1__RES1_CLEAR                                             (~SACFG_MAINNSPPCEXP1__RES1_MASK)

/* Field MAINNSPPCEXP12 definitions */
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP12_POS                                     2
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP12_WIDTH                                   1
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP12_MASK                                    (0x1 << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP12_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP12_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP12_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP12_CLEAR                                   (~SACFG_MAINNSPPCEXP1__MAINNSPPCEXP12_MASK)

/* Field RES3 definitions */
#define SACFG_MAINNSPPCEXP1__RES3_POS                                               3
#define SACFG_MAINNSPPCEXP1__RES3_WIDTH                                             1
#define SACFG_MAINNSPPCEXP1__RES3_MASK                                              (0x1 << SACFG_MAINNSPPCEXP1__RES3_POS)
#define SACFG_MAINNSPPCEXP1__RES3_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__RES3_POS)
#define SACFG_MAINNSPPCEXP1__RES3_CLEAR                                             (~SACFG_MAINNSPPCEXP1__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_MAINNSPPCEXP1__RES4_POS                                               4
#define SACFG_MAINNSPPCEXP1__RES4_WIDTH                                             1
#define SACFG_MAINNSPPCEXP1__RES4_MASK                                              (0x1 << SACFG_MAINNSPPCEXP1__RES4_POS)
#define SACFG_MAINNSPPCEXP1__RES4_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__RES4_POS)
#define SACFG_MAINNSPPCEXP1__RES4_CLEAR                                             (~SACFG_MAINNSPPCEXP1__RES4_MASK)

/* Field MAINNSPPCEXP15 definitions */
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP15_POS                                     5
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP15_WIDTH                                   1
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP15_MASK                                    (0x1 << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP15_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP15_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP15_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP15_CLEAR                                   (~SACFG_MAINNSPPCEXP1__MAINNSPPCEXP15_MASK)

/* Field RES6 definitions */
#define SACFG_MAINNSPPCEXP1__RES6_POS                                               6
#define SACFG_MAINNSPPCEXP1__RES6_WIDTH                                             1
#define SACFG_MAINNSPPCEXP1__RES6_MASK                                              (0x1 << SACFG_MAINNSPPCEXP1__RES6_POS)
#define SACFG_MAINNSPPCEXP1__RES6_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__RES6_POS)
#define SACFG_MAINNSPPCEXP1__RES6_CLEAR                                             (~SACFG_MAINNSPPCEXP1__RES6_MASK)

/* Field MAINNSPPCEXP17 definitions */
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP17_POS                                     7
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP17_WIDTH                                   1
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP17_MASK                                    (0x1 << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP17_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP17_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP17_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP17_CLEAR                                   (~SACFG_MAINNSPPCEXP1__MAINNSPPCEXP17_MASK)

/* Field MAINNSPPCEXP18 definitions */
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP18_POS                                     8
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP18_WIDTH                                   1
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP18_MASK                                    (0x1 << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP18_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP18_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP18_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP18_CLEAR                                   (~SACFG_MAINNSPPCEXP1__MAINNSPPCEXP18_MASK)

/* Field RES9 definitions */
#define SACFG_MAINNSPPCEXP1__RES9_POS                                               9
#define SACFG_MAINNSPPCEXP1__RES9_WIDTH                                             1
#define SACFG_MAINNSPPCEXP1__RES9_MASK                                              (0x1 << SACFG_MAINNSPPCEXP1__RES9_POS)
#define SACFG_MAINNSPPCEXP1__RES9_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__RES9_POS)
#define SACFG_MAINNSPPCEXP1__RES9_CLEAR                                             (~SACFG_MAINNSPPCEXP1__RES9_MASK)

/* Field MAINNSPPCEXP110 definitions */
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP110_POS                                    10
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP110_WIDTH                                  1
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP110_MASK                                   (0x1 << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP110_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP110_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP110_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP110_CLEAR                                  (~SACFG_MAINNSPPCEXP1__MAINNSPPCEXP110_MASK)

/* Field RES11 definitions */
#define SACFG_MAINNSPPCEXP1__RES11_POS                                              11
#define SACFG_MAINNSPPCEXP1__RES11_WIDTH                                            1
#define SACFG_MAINNSPPCEXP1__RES11_MASK                                             (0x1 << SACFG_MAINNSPPCEXP1__RES11_POS)
#define SACFG_MAINNSPPCEXP1__RES11_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__RES11_POS)
#define SACFG_MAINNSPPCEXP1__RES11_CLEAR                                            (~SACFG_MAINNSPPCEXP1__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_MAINNSPPCEXP1__RES12_POS                                              12
#define SACFG_MAINNSPPCEXP1__RES12_WIDTH                                            1
#define SACFG_MAINNSPPCEXP1__RES12_MASK                                             (0x1 << SACFG_MAINNSPPCEXP1__RES12_POS)
#define SACFG_MAINNSPPCEXP1__RES12_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__RES12_POS)
#define SACFG_MAINNSPPCEXP1__RES12_CLEAR                                            (~SACFG_MAINNSPPCEXP1__RES12_MASK)

/* Field MAINNSPPCEXP113 definitions */
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP113_POS                                    13
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP113_WIDTH                                  1
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP113_MASK                                   (0x1 << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP113_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP113_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP113_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP113_CLEAR                                  (~SACFG_MAINNSPPCEXP1__MAINNSPPCEXP113_MASK)

/* Field RES14 definitions */
#define SACFG_MAINNSPPCEXP1__RES14_POS                                              14
#define SACFG_MAINNSPPCEXP1__RES14_WIDTH                                            1
#define SACFG_MAINNSPPCEXP1__RES14_MASK                                             (0x1 << SACFG_MAINNSPPCEXP1__RES14_POS)
#define SACFG_MAINNSPPCEXP1__RES14_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__RES14_POS)
#define SACFG_MAINNSPPCEXP1__RES14_CLEAR                                            (~SACFG_MAINNSPPCEXP1__RES14_MASK)

/* Field MAINNSPPCEXP115 definitions */
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP115_POS                                    15
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP115_WIDTH                                  1
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP115_MASK                                   (0x1 << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP115_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP115_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINNSPPCEXP1__MAINNSPPCEXP115_POS)
#define SACFG_MAINNSPPCEXP1__MAINNSPPCEXP115_CLEAR                                  (~SACFG_MAINNSPPCEXP1__MAINNSPPCEXP115_MASK)

/* Field RES16 definitions */
#define SACFG_MAINNSPPCEXP1__RES16_POS                                              16
#define SACFG_MAINNSPPCEXP1__RES16_WIDTH                                            16
#define SACFG_MAINNSPPCEXP1__RES16_MASK                                             (0xffff << SACFG_MAINNSPPCEXP1__RES16_POS)
#define SACFG_MAINNSPPCEXP1__RES16_SET(x)                                           (((x) & 0xffff ) << SACFG_MAINNSPPCEXP1__RES16_POS)
#define SACFG_MAINNSPPCEXP1__RES16_CLEAR                                            (~SACFG_MAINNSPPCEXP1__RES16_MASK)


/* Register MAINNSPPCEXP2 */
#define SACFG_MAINNSPPCEXP2_OFFSET                                                  0x068
#define SACFG_MAINNSPPCEXP2_SIZE                                                    32
#define SACFG_MAINNSPPCEXP2_RESET                                                   0x0

/* Fields for register MAINNSPPCEXP2 */

/* Field MAINNSPPCEXP20 definitions */
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP20_POS                                     0
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP20_WIDTH                                   1
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP20_MASK                                    (0x1 << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP20_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP20_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP20_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP20_CLEAR                                   (~SACFG_MAINNSPPCEXP2__MAINNSPPCEXP20_MASK)

/* Field RES1 definitions */
#define SACFG_MAINNSPPCEXP2__RES1_POS                                               1
#define SACFG_MAINNSPPCEXP2__RES1_WIDTH                                             1
#define SACFG_MAINNSPPCEXP2__RES1_MASK                                              (0x1 << SACFG_MAINNSPPCEXP2__RES1_POS)
#define SACFG_MAINNSPPCEXP2__RES1_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__RES1_POS)
#define SACFG_MAINNSPPCEXP2__RES1_CLEAR                                             (~SACFG_MAINNSPPCEXP2__RES1_MASK)

/* Field MAINNSPPCEXP22 definitions */
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP22_POS                                     2
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP22_WIDTH                                   1
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP22_MASK                                    (0x1 << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP22_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP22_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP22_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP22_CLEAR                                   (~SACFG_MAINNSPPCEXP2__MAINNSPPCEXP22_MASK)

/* Field RES3 definitions */
#define SACFG_MAINNSPPCEXP2__RES3_POS                                               3
#define SACFG_MAINNSPPCEXP2__RES3_WIDTH                                             1
#define SACFG_MAINNSPPCEXP2__RES3_MASK                                              (0x1 << SACFG_MAINNSPPCEXP2__RES3_POS)
#define SACFG_MAINNSPPCEXP2__RES3_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__RES3_POS)
#define SACFG_MAINNSPPCEXP2__RES3_CLEAR                                             (~SACFG_MAINNSPPCEXP2__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_MAINNSPPCEXP2__RES4_POS                                               4
#define SACFG_MAINNSPPCEXP2__RES4_WIDTH                                             1
#define SACFG_MAINNSPPCEXP2__RES4_MASK                                              (0x1 << SACFG_MAINNSPPCEXP2__RES4_POS)
#define SACFG_MAINNSPPCEXP2__RES4_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__RES4_POS)
#define SACFG_MAINNSPPCEXP2__RES4_CLEAR                                             (~SACFG_MAINNSPPCEXP2__RES4_MASK)

/* Field MAINNSPPCEXP25 definitions */
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP25_POS                                     5
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP25_WIDTH                                   1
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP25_MASK                                    (0x1 << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP25_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP25_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP25_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP25_CLEAR                                   (~SACFG_MAINNSPPCEXP2__MAINNSPPCEXP25_MASK)

/* Field RES6 definitions */
#define SACFG_MAINNSPPCEXP2__RES6_POS                                               6
#define SACFG_MAINNSPPCEXP2__RES6_WIDTH                                             1
#define SACFG_MAINNSPPCEXP2__RES6_MASK                                              (0x1 << SACFG_MAINNSPPCEXP2__RES6_POS)
#define SACFG_MAINNSPPCEXP2__RES6_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__RES6_POS)
#define SACFG_MAINNSPPCEXP2__RES6_CLEAR                                             (~SACFG_MAINNSPPCEXP2__RES6_MASK)

/* Field MAINNSPPCEXP27 definitions */
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP27_POS                                     7
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP27_WIDTH                                   1
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP27_MASK                                    (0x1 << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP27_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP27_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP27_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP27_CLEAR                                   (~SACFG_MAINNSPPCEXP2__MAINNSPPCEXP27_MASK)

/* Field MAINNSPPCEXP28 definitions */
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP28_POS                                     8
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP28_WIDTH                                   1
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP28_MASK                                    (0x1 << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP28_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP28_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP28_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP28_CLEAR                                   (~SACFG_MAINNSPPCEXP2__MAINNSPPCEXP28_MASK)

/* Field RES9 definitions */
#define SACFG_MAINNSPPCEXP2__RES9_POS                                               9
#define SACFG_MAINNSPPCEXP2__RES9_WIDTH                                             1
#define SACFG_MAINNSPPCEXP2__RES9_MASK                                              (0x1 << SACFG_MAINNSPPCEXP2__RES9_POS)
#define SACFG_MAINNSPPCEXP2__RES9_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__RES9_POS)
#define SACFG_MAINNSPPCEXP2__RES9_CLEAR                                             (~SACFG_MAINNSPPCEXP2__RES9_MASK)

/* Field MAINNSPPCEXP210 definitions */
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP210_POS                                    10
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP210_WIDTH                                  1
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP210_MASK                                   (0x1 << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP210_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP210_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP210_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP210_CLEAR                                  (~SACFG_MAINNSPPCEXP2__MAINNSPPCEXP210_MASK)

/* Field RES11 definitions */
#define SACFG_MAINNSPPCEXP2__RES11_POS                                              11
#define SACFG_MAINNSPPCEXP2__RES11_WIDTH                                            1
#define SACFG_MAINNSPPCEXP2__RES11_MASK                                             (0x1 << SACFG_MAINNSPPCEXP2__RES11_POS)
#define SACFG_MAINNSPPCEXP2__RES11_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__RES11_POS)
#define SACFG_MAINNSPPCEXP2__RES11_CLEAR                                            (~SACFG_MAINNSPPCEXP2__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_MAINNSPPCEXP2__RES12_POS                                              12
#define SACFG_MAINNSPPCEXP2__RES12_WIDTH                                            1
#define SACFG_MAINNSPPCEXP2__RES12_MASK                                             (0x1 << SACFG_MAINNSPPCEXP2__RES12_POS)
#define SACFG_MAINNSPPCEXP2__RES12_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__RES12_POS)
#define SACFG_MAINNSPPCEXP2__RES12_CLEAR                                            (~SACFG_MAINNSPPCEXP2__RES12_MASK)

/* Field MAINNSPPCEXP213 definitions */
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP213_POS                                    13
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP213_WIDTH                                  1
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP213_MASK                                   (0x1 << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP213_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP213_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP213_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP213_CLEAR                                  (~SACFG_MAINNSPPCEXP2__MAINNSPPCEXP213_MASK)

/* Field RES14 definitions */
#define SACFG_MAINNSPPCEXP2__RES14_POS                                              14
#define SACFG_MAINNSPPCEXP2__RES14_WIDTH                                            1
#define SACFG_MAINNSPPCEXP2__RES14_MASK                                             (0x1 << SACFG_MAINNSPPCEXP2__RES14_POS)
#define SACFG_MAINNSPPCEXP2__RES14_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__RES14_POS)
#define SACFG_MAINNSPPCEXP2__RES14_CLEAR                                            (~SACFG_MAINNSPPCEXP2__RES14_MASK)

/* Field MAINNSPPCEXP215 definitions */
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP215_POS                                    15
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP215_WIDTH                                  1
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP215_MASK                                   (0x1 << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP215_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP215_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINNSPPCEXP2__MAINNSPPCEXP215_POS)
#define SACFG_MAINNSPPCEXP2__MAINNSPPCEXP215_CLEAR                                  (~SACFG_MAINNSPPCEXP2__MAINNSPPCEXP215_MASK)

/* Field RES16 definitions */
#define SACFG_MAINNSPPCEXP2__RES16_POS                                              16
#define SACFG_MAINNSPPCEXP2__RES16_WIDTH                                            16
#define SACFG_MAINNSPPCEXP2__RES16_MASK                                             (0xffff << SACFG_MAINNSPPCEXP2__RES16_POS)
#define SACFG_MAINNSPPCEXP2__RES16_SET(x)                                           (((x) & 0xffff ) << SACFG_MAINNSPPCEXP2__RES16_POS)
#define SACFG_MAINNSPPCEXP2__RES16_CLEAR                                            (~SACFG_MAINNSPPCEXP2__RES16_MASK)


/* Register MAINNSPPCEXP3 */
#define SACFG_MAINNSPPCEXP3_OFFSET                                                  0x06C
#define SACFG_MAINNSPPCEXP3_SIZE                                                    32
#define SACFG_MAINNSPPCEXP3_RESET                                                   0x0

/* Fields for register MAINNSPPCEXP3 */

/* Field MAINNSPPCEXP30 definitions */
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP30_POS                                     0
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP30_WIDTH                                   1
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP30_MASK                                    (0x1 << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP30_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP30_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP30_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP30_CLEAR                                   (~SACFG_MAINNSPPCEXP3__MAINNSPPCEXP30_MASK)

/* Field RES1 definitions */
#define SACFG_MAINNSPPCEXP3__RES1_POS                                               1
#define SACFG_MAINNSPPCEXP3__RES1_WIDTH                                             1
#define SACFG_MAINNSPPCEXP3__RES1_MASK                                              (0x1 << SACFG_MAINNSPPCEXP3__RES1_POS)
#define SACFG_MAINNSPPCEXP3__RES1_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__RES1_POS)
#define SACFG_MAINNSPPCEXP3__RES1_CLEAR                                             (~SACFG_MAINNSPPCEXP3__RES1_MASK)

/* Field MAINNSPPCEXP32 definitions */
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP32_POS                                     2
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP32_WIDTH                                   1
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP32_MASK                                    (0x1 << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP32_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP32_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP32_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP32_CLEAR                                   (~SACFG_MAINNSPPCEXP3__MAINNSPPCEXP32_MASK)

/* Field RES3 definitions */
#define SACFG_MAINNSPPCEXP3__RES3_POS                                               3
#define SACFG_MAINNSPPCEXP3__RES3_WIDTH                                             1
#define SACFG_MAINNSPPCEXP3__RES3_MASK                                              (0x1 << SACFG_MAINNSPPCEXP3__RES3_POS)
#define SACFG_MAINNSPPCEXP3__RES3_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__RES3_POS)
#define SACFG_MAINNSPPCEXP3__RES3_CLEAR                                             (~SACFG_MAINNSPPCEXP3__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_MAINNSPPCEXP3__RES4_POS                                               4
#define SACFG_MAINNSPPCEXP3__RES4_WIDTH                                             1
#define SACFG_MAINNSPPCEXP3__RES4_MASK                                              (0x1 << SACFG_MAINNSPPCEXP3__RES4_POS)
#define SACFG_MAINNSPPCEXP3__RES4_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__RES4_POS)
#define SACFG_MAINNSPPCEXP3__RES4_CLEAR                                             (~SACFG_MAINNSPPCEXP3__RES4_MASK)

/* Field MAINNSPPCEXP35 definitions */
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP35_POS                                     5
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP35_WIDTH                                   1
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP35_MASK                                    (0x1 << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP35_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP35_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP35_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP35_CLEAR                                   (~SACFG_MAINNSPPCEXP3__MAINNSPPCEXP35_MASK)

/* Field RES6 definitions */
#define SACFG_MAINNSPPCEXP3__RES6_POS                                               6
#define SACFG_MAINNSPPCEXP3__RES6_WIDTH                                             1
#define SACFG_MAINNSPPCEXP3__RES6_MASK                                              (0x1 << SACFG_MAINNSPPCEXP3__RES6_POS)
#define SACFG_MAINNSPPCEXP3__RES6_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__RES6_POS)
#define SACFG_MAINNSPPCEXP3__RES6_CLEAR                                             (~SACFG_MAINNSPPCEXP3__RES6_MASK)

/* Field MAINNSPPCEXP37 definitions */
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP37_POS                                     7
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP37_WIDTH                                   1
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP37_MASK                                    (0x1 << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP37_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP37_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP37_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP37_CLEAR                                   (~SACFG_MAINNSPPCEXP3__MAINNSPPCEXP37_MASK)

/* Field MAINNSPPCEXP38 definitions */
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP38_POS                                     8
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP38_WIDTH                                   1
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP38_MASK                                    (0x1 << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP38_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP38_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP38_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP38_CLEAR                                   (~SACFG_MAINNSPPCEXP3__MAINNSPPCEXP38_MASK)

/* Field RES9 definitions */
#define SACFG_MAINNSPPCEXP3__RES9_POS                                               9
#define SACFG_MAINNSPPCEXP3__RES9_WIDTH                                             1
#define SACFG_MAINNSPPCEXP3__RES9_MASK                                              (0x1 << SACFG_MAINNSPPCEXP3__RES9_POS)
#define SACFG_MAINNSPPCEXP3__RES9_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__RES9_POS)
#define SACFG_MAINNSPPCEXP3__RES9_CLEAR                                             (~SACFG_MAINNSPPCEXP3__RES9_MASK)

/* Field MAINNSPPCEXP310 definitions */
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP310_POS                                    10
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP310_WIDTH                                  1
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP310_MASK                                   (0x1 << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP310_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP310_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP310_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP310_CLEAR                                  (~SACFG_MAINNSPPCEXP3__MAINNSPPCEXP310_MASK)

/* Field RES11 definitions */
#define SACFG_MAINNSPPCEXP3__RES11_POS                                              11
#define SACFG_MAINNSPPCEXP3__RES11_WIDTH                                            1
#define SACFG_MAINNSPPCEXP3__RES11_MASK                                             (0x1 << SACFG_MAINNSPPCEXP3__RES11_POS)
#define SACFG_MAINNSPPCEXP3__RES11_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__RES11_POS)
#define SACFG_MAINNSPPCEXP3__RES11_CLEAR                                            (~SACFG_MAINNSPPCEXP3__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_MAINNSPPCEXP3__RES12_POS                                              12
#define SACFG_MAINNSPPCEXP3__RES12_WIDTH                                            1
#define SACFG_MAINNSPPCEXP3__RES12_MASK                                             (0x1 << SACFG_MAINNSPPCEXP3__RES12_POS)
#define SACFG_MAINNSPPCEXP3__RES12_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__RES12_POS)
#define SACFG_MAINNSPPCEXP3__RES12_CLEAR                                            (~SACFG_MAINNSPPCEXP3__RES12_MASK)

/* Field MAINNSPPCEXP313 definitions */
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP313_POS                                    13
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP313_WIDTH                                  1
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP313_MASK                                   (0x1 << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP313_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP313_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP313_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP313_CLEAR                                  (~SACFG_MAINNSPPCEXP3__MAINNSPPCEXP313_MASK)

/* Field RES14 definitions */
#define SACFG_MAINNSPPCEXP3__RES14_POS                                              14
#define SACFG_MAINNSPPCEXP3__RES14_WIDTH                                            1
#define SACFG_MAINNSPPCEXP3__RES14_MASK                                             (0x1 << SACFG_MAINNSPPCEXP3__RES14_POS)
#define SACFG_MAINNSPPCEXP3__RES14_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__RES14_POS)
#define SACFG_MAINNSPPCEXP3__RES14_CLEAR                                            (~SACFG_MAINNSPPCEXP3__RES14_MASK)

/* Field MAINNSPPCEXP315 definitions */
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP315_POS                                    15
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP315_WIDTH                                  1
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP315_MASK                                   (0x1 << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP315_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP315_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINNSPPCEXP3__MAINNSPPCEXP315_POS)
#define SACFG_MAINNSPPCEXP3__MAINNSPPCEXP315_CLEAR                                  (~SACFG_MAINNSPPCEXP3__MAINNSPPCEXP315_MASK)

/* Field RES16 definitions */
#define SACFG_MAINNSPPCEXP3__RES16_POS                                              16
#define SACFG_MAINNSPPCEXP3__RES16_WIDTH                                            16
#define SACFG_MAINNSPPCEXP3__RES16_MASK                                             (0xffff << SACFG_MAINNSPPCEXP3__RES16_POS)
#define SACFG_MAINNSPPCEXP3__RES16_SET(x)                                           (((x) & 0xffff ) << SACFG_MAINNSPPCEXP3__RES16_POS)
#define SACFG_MAINNSPPCEXP3__RES16_CLEAR                                            (~SACFG_MAINNSPPCEXP3__RES16_MASK)


/* Register PERIPHNSPPC0 */
#define SACFG_PERIPHNSPPC0_OFFSET                                                   0x070
#define SACFG_PERIPHNSPPC0_SIZE                                                     32
#define SACFG_PERIPHNSPPC0_RESET                                                    0x0

/* Fields for register PERIPHNSPPC0 */

/* Field NS_TIMER0 definitions */
#define SACFG_PERIPHNSPPC0__NS_TIMER0_POS                                           0
#define SACFG_PERIPHNSPPC0__NS_TIMER0_WIDTH                                         1
#define SACFG_PERIPHNSPPC0__NS_TIMER0_MASK                                          (0x1 << SACFG_PERIPHNSPPC0__NS_TIMER0_POS)
#define SACFG_PERIPHNSPPC0__NS_TIMER0_SET(x)                                        (((x) & 0x1 ) << SACFG_PERIPHNSPPC0__NS_TIMER0_POS)
#define SACFG_PERIPHNSPPC0__NS_TIMER0_CLEAR                                         (~SACFG_PERIPHNSPPC0__NS_TIMER0_MASK)

/* Field NS_TIMER1 definitions */
#define SACFG_PERIPHNSPPC0__NS_TIMER1_POS                                           1
#define SACFG_PERIPHNSPPC0__NS_TIMER1_WIDTH                                         1
#define SACFG_PERIPHNSPPC0__NS_TIMER1_MASK                                          (0x1 << SACFG_PERIPHNSPPC0__NS_TIMER1_POS)
#define SACFG_PERIPHNSPPC0__NS_TIMER1_SET(x)                                        (((x) & 0x1 ) << SACFG_PERIPHNSPPC0__NS_TIMER1_POS)
#define SACFG_PERIPHNSPPC0__NS_TIMER1_CLEAR                                         (~SACFG_PERIPHNSPPC0__NS_TIMER1_MASK)

/* Field NS_TIMER2 definitions */
#define SACFG_PERIPHNSPPC0__NS_TIMER2_POS                                           2
#define SACFG_PERIPHNSPPC0__NS_TIMER2_WIDTH                                         1
#define SACFG_PERIPHNSPPC0__NS_TIMER2_MASK                                          (0x1 << SACFG_PERIPHNSPPC0__NS_TIMER2_POS)
#define SACFG_PERIPHNSPPC0__NS_TIMER2_SET(x)                                        (((x) & 0x1 ) << SACFG_PERIPHNSPPC0__NS_TIMER2_POS)
#define SACFG_PERIPHNSPPC0__NS_TIMER2_CLEAR                                         (~SACFG_PERIPHNSPPC0__NS_TIMER2_MASK)

/* Field RES0 definitions */
#define SACFG_PERIPHNSPPC0__RES0_POS                                                3
#define SACFG_PERIPHNSPPC0__RES0_WIDTH                                              2
#define SACFG_PERIPHNSPPC0__RES0_MASK                                               (0x3 << SACFG_PERIPHNSPPC0__RES0_POS)
#define SACFG_PERIPHNSPPC0__RES0_SET(x)                                             (((x) & 0x3 ) << SACFG_PERIPHNSPPC0__RES0_POS)
#define SACFG_PERIPHNSPPC0__RES0_CLEAR                                              (~SACFG_PERIPHNSPPC0__RES0_MASK)

/* Field NS_TIMER3 definitions */
#define SACFG_PERIPHNSPPC0__NS_TIMER3_POS                                           5
#define SACFG_PERIPHNSPPC0__NS_TIMER3_WIDTH                                         1
#define SACFG_PERIPHNSPPC0__NS_TIMER3_MASK                                          (0x1 << SACFG_PERIPHNSPPC0__NS_TIMER3_POS)
#define SACFG_PERIPHNSPPC0__NS_TIMER3_SET(x)                                        (((x) & 0x1 ) << SACFG_PERIPHNSPPC0__NS_TIMER3_POS)
#define SACFG_PERIPHNSPPC0__NS_TIMER3_CLEAR                                         (~SACFG_PERIPHNSPPC0__NS_TIMER3_MASK)

/* Field RES1 definitions */
#define SACFG_PERIPHNSPPC0__RES1_POS                                                6
#define SACFG_PERIPHNSPPC0__RES1_WIDTH                                              26
#define SACFG_PERIPHNSPPC0__RES1_MASK                                               (0x3ffffff << SACFG_PERIPHNSPPC0__RES1_POS)
#define SACFG_PERIPHNSPPC0__RES1_SET(x)                                             (((x) & 0x3ffffff ) << SACFG_PERIPHNSPPC0__RES1_POS)
#define SACFG_PERIPHNSPPC0__RES1_CLEAR                                              (~SACFG_PERIPHNSPPC0__RES1_MASK)


/* Register PERIPHNSPPC1 */
#define SACFG_PERIPHNSPPC1_OFFSET                                                   0x074
#define SACFG_PERIPHNSPPC1_SIZE                                                     32
#define SACFG_PERIPHNSPPC1_RESET                                                    0x0

/* Fields for register PERIPHNSPPC1 */

/* Field NS_SLOWCLK_TIMER definitions */
#define SACFG_PERIPHNSPPC1__NS_SLOWCLK_TIMER_POS                                    0
#define SACFG_PERIPHNSPPC1__NS_SLOWCLK_TIMER_WIDTH                                  1
#define SACFG_PERIPHNSPPC1__NS_SLOWCLK_TIMER_MASK                                   (0x1 << SACFG_PERIPHNSPPC1__NS_SLOWCLK_TIMER_POS)
#define SACFG_PERIPHNSPPC1__NS_SLOWCLK_TIMER_SET(x)                                 (((x) & 0x1 ) << SACFG_PERIPHNSPPC1__NS_SLOWCLK_TIMER_POS)
#define SACFG_PERIPHNSPPC1__NS_SLOWCLK_TIMER_CLEAR                                  (~SACFG_PERIPHNSPPC1__NS_SLOWCLK_TIMER_MASK)

/* Field RES0 definitions */
#define SACFG_PERIPHNSPPC1__RES0_POS                                                1
#define SACFG_PERIPHNSPPC1__RES0_WIDTH                                              31
#define SACFG_PERIPHNSPPC1__RES0_MASK                                               (0x7fffffff << SACFG_PERIPHNSPPC1__RES0_POS)
#define SACFG_PERIPHNSPPC1__RES0_SET(x)                                             (((x) & 0x7fffffff ) << SACFG_PERIPHNSPPC1__RES0_POS)
#define SACFG_PERIPHNSPPC1__RES0_CLEAR                                              (~SACFG_PERIPHNSPPC1__RES0_MASK)


/* Register PERIPHNSPPCEXP0 */
#define SACFG_PERIPHNSPPCEXP0_OFFSET                                                0x080
#define SACFG_PERIPHNSPPCEXP0_SIZE                                                  32
#define SACFG_PERIPHNSPPCEXP0_RESET                                                 0x0

/* Fields for register PERIPHNSPPCEXP0 */

/* Field PERIPHNSPPCEXP00 definitions */
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP00_POS                                 0
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP00_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP00_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP00_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP00_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP00_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP00_CLEAR                               (~SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP00_MASK)

/* Field RES1 definitions */
#define SACFG_PERIPHNSPPCEXP0__RES1_POS                                             1
#define SACFG_PERIPHNSPPCEXP0__RES1_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP0__RES1_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP0__RES1_POS)
#define SACFG_PERIPHNSPPCEXP0__RES1_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__RES1_POS)
#define SACFG_PERIPHNSPPCEXP0__RES1_CLEAR                                           (~SACFG_PERIPHNSPPCEXP0__RES1_MASK)

/* Field PERIPHNSPPCEXP02 definitions */
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP02_POS                                 2
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP02_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP02_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP02_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP02_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP02_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP02_CLEAR                               (~SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP02_MASK)

/* Field RES3 definitions */
#define SACFG_PERIPHNSPPCEXP0__RES3_POS                                             3
#define SACFG_PERIPHNSPPCEXP0__RES3_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP0__RES3_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP0__RES3_POS)
#define SACFG_PERIPHNSPPCEXP0__RES3_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__RES3_POS)
#define SACFG_PERIPHNSPPCEXP0__RES3_CLEAR                                           (~SACFG_PERIPHNSPPCEXP0__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_PERIPHNSPPCEXP0__RES4_POS                                             4
#define SACFG_PERIPHNSPPCEXP0__RES4_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP0__RES4_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP0__RES4_POS)
#define SACFG_PERIPHNSPPCEXP0__RES4_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__RES4_POS)
#define SACFG_PERIPHNSPPCEXP0__RES4_CLEAR                                           (~SACFG_PERIPHNSPPCEXP0__RES4_MASK)

/* Field PERIPHNSPPCEXP05 definitions */
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP05_POS                                 5
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP05_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP05_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP05_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP05_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP05_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP05_CLEAR                               (~SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP05_MASK)

/* Field RES6 definitions */
#define SACFG_PERIPHNSPPCEXP0__RES6_POS                                             6
#define SACFG_PERIPHNSPPCEXP0__RES6_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP0__RES6_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP0__RES6_POS)
#define SACFG_PERIPHNSPPCEXP0__RES6_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__RES6_POS)
#define SACFG_PERIPHNSPPCEXP0__RES6_CLEAR                                           (~SACFG_PERIPHNSPPCEXP0__RES6_MASK)

/* Field PERIPHNSPPCEXP07 definitions */
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP07_POS                                 7
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP07_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP07_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP07_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP07_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP07_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP07_CLEAR                               (~SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP07_MASK)

/* Field PERIPHNSPPCEXP08 definitions */
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP08_POS                                 8
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP08_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP08_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP08_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP08_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP08_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP08_CLEAR                               (~SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP08_MASK)

/* Field RES9 definitions */
#define SACFG_PERIPHNSPPCEXP0__RES9_POS                                             9
#define SACFG_PERIPHNSPPCEXP0__RES9_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP0__RES9_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP0__RES9_POS)
#define SACFG_PERIPHNSPPCEXP0__RES9_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__RES9_POS)
#define SACFG_PERIPHNSPPCEXP0__RES9_CLEAR                                           (~SACFG_PERIPHNSPPCEXP0__RES9_MASK)

/* Field PERIPHNSPPCEXP010 definitions */
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP010_POS                                10
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP010_WIDTH                              1
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP010_MASK                               (0x1 << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP010_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP010_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP010_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP010_CLEAR                              (~SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP010_MASK)

/* Field RES11 definitions */
#define SACFG_PERIPHNSPPCEXP0__RES11_POS                                            11
#define SACFG_PERIPHNSPPCEXP0__RES11_WIDTH                                          1
#define SACFG_PERIPHNSPPCEXP0__RES11_MASK                                           (0x1 << SACFG_PERIPHNSPPCEXP0__RES11_POS)
#define SACFG_PERIPHNSPPCEXP0__RES11_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__RES11_POS)
#define SACFG_PERIPHNSPPCEXP0__RES11_CLEAR                                          (~SACFG_PERIPHNSPPCEXP0__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_PERIPHNSPPCEXP0__RES12_POS                                            12
#define SACFG_PERIPHNSPPCEXP0__RES12_WIDTH                                          1
#define SACFG_PERIPHNSPPCEXP0__RES12_MASK                                           (0x1 << SACFG_PERIPHNSPPCEXP0__RES12_POS)
#define SACFG_PERIPHNSPPCEXP0__RES12_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__RES12_POS)
#define SACFG_PERIPHNSPPCEXP0__RES12_CLEAR                                          (~SACFG_PERIPHNSPPCEXP0__RES12_MASK)

/* Field PERIPHNSPPCEXP013 definitions */
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP013_POS                                13
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP013_WIDTH                              1
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP013_MASK                               (0x1 << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP013_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP013_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP013_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP013_CLEAR                              (~SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP013_MASK)

/* Field RES14 definitions */
#define SACFG_PERIPHNSPPCEXP0__RES14_POS                                            14
#define SACFG_PERIPHNSPPCEXP0__RES14_WIDTH                                          1
#define SACFG_PERIPHNSPPCEXP0__RES14_MASK                                           (0x1 << SACFG_PERIPHNSPPCEXP0__RES14_POS)
#define SACFG_PERIPHNSPPCEXP0__RES14_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__RES14_POS)
#define SACFG_PERIPHNSPPCEXP0__RES14_CLEAR                                          (~SACFG_PERIPHNSPPCEXP0__RES14_MASK)

/* Field PERIPHNSPPCEXP015 definitions */
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP015_POS                                15
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP015_WIDTH                              1
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP015_MASK                               (0x1 << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP015_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP015_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP015_POS)
#define SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP015_CLEAR                              (~SACFG_PERIPHNSPPCEXP0__PERIPHNSPPCEXP015_MASK)

/* Field RES16 definitions */
#define SACFG_PERIPHNSPPCEXP0__RES16_POS                                            16
#define SACFG_PERIPHNSPPCEXP0__RES16_WIDTH                                          16
#define SACFG_PERIPHNSPPCEXP0__RES16_MASK                                           (0xffff << SACFG_PERIPHNSPPCEXP0__RES16_POS)
#define SACFG_PERIPHNSPPCEXP0__RES16_SET(x)                                         (((x) & 0xffff ) << SACFG_PERIPHNSPPCEXP0__RES16_POS)
#define SACFG_PERIPHNSPPCEXP0__RES16_CLEAR                                          (~SACFG_PERIPHNSPPCEXP0__RES16_MASK)


/* Register PERIPHNSPPCEXP1 */
#define SACFG_PERIPHNSPPCEXP1_OFFSET                                                0x084
#define SACFG_PERIPHNSPPCEXP1_SIZE                                                  32
#define SACFG_PERIPHNSPPCEXP1_RESET                                                 0x0

/* Fields for register PERIPHNSPPCEXP1 */

/* Field PERIPHNSPPCEXP10 definitions */
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP10_POS                                 0
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP10_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP10_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP10_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP10_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP10_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP10_CLEAR                               (~SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP10_MASK)

/* Field RES1 definitions */
#define SACFG_PERIPHNSPPCEXP1__RES1_POS                                             1
#define SACFG_PERIPHNSPPCEXP1__RES1_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP1__RES1_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP1__RES1_POS)
#define SACFG_PERIPHNSPPCEXP1__RES1_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__RES1_POS)
#define SACFG_PERIPHNSPPCEXP1__RES1_CLEAR                                           (~SACFG_PERIPHNSPPCEXP1__RES1_MASK)

/* Field PERIPHNSPPCEXP12 definitions */
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP12_POS                                 2
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP12_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP12_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP12_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP12_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP12_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP12_CLEAR                               (~SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP12_MASK)

/* Field RES3 definitions */
#define SACFG_PERIPHNSPPCEXP1__RES3_POS                                             3
#define SACFG_PERIPHNSPPCEXP1__RES3_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP1__RES3_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP1__RES3_POS)
#define SACFG_PERIPHNSPPCEXP1__RES3_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__RES3_POS)
#define SACFG_PERIPHNSPPCEXP1__RES3_CLEAR                                           (~SACFG_PERIPHNSPPCEXP1__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_PERIPHNSPPCEXP1__RES4_POS                                             4
#define SACFG_PERIPHNSPPCEXP1__RES4_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP1__RES4_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP1__RES4_POS)
#define SACFG_PERIPHNSPPCEXP1__RES4_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__RES4_POS)
#define SACFG_PERIPHNSPPCEXP1__RES4_CLEAR                                           (~SACFG_PERIPHNSPPCEXP1__RES4_MASK)

/* Field PERIPHNSPPCEXP15 definitions */
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP15_POS                                 5
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP15_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP15_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP15_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP15_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP15_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP15_CLEAR                               (~SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP15_MASK)

/* Field RES6 definitions */
#define SACFG_PERIPHNSPPCEXP1__RES6_POS                                             6
#define SACFG_PERIPHNSPPCEXP1__RES6_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP1__RES6_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP1__RES6_POS)
#define SACFG_PERIPHNSPPCEXP1__RES6_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__RES6_POS)
#define SACFG_PERIPHNSPPCEXP1__RES6_CLEAR                                           (~SACFG_PERIPHNSPPCEXP1__RES6_MASK)

/* Field PERIPHNSPPCEXP17 definitions */
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP17_POS                                 7
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP17_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP17_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP17_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP17_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP17_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP17_CLEAR                               (~SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP17_MASK)

/* Field PERIPHNSPPCEXP18 definitions */
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP18_POS                                 8
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP18_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP18_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP18_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP18_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP18_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP18_CLEAR                               (~SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP18_MASK)

/* Field RES9 definitions */
#define SACFG_PERIPHNSPPCEXP1__RES9_POS                                             9
#define SACFG_PERIPHNSPPCEXP1__RES9_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP1__RES9_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP1__RES9_POS)
#define SACFG_PERIPHNSPPCEXP1__RES9_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__RES9_POS)
#define SACFG_PERIPHNSPPCEXP1__RES9_CLEAR                                           (~SACFG_PERIPHNSPPCEXP1__RES9_MASK)

/* Field PERIPHNSPPCEXP110 definitions */
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP110_POS                                10
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP110_WIDTH                              1
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP110_MASK                               (0x1 << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP110_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP110_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP110_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP110_CLEAR                              (~SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP110_MASK)

/* Field RES11 definitions */
#define SACFG_PERIPHNSPPCEXP1__RES11_POS                                            11
#define SACFG_PERIPHNSPPCEXP1__RES11_WIDTH                                          1
#define SACFG_PERIPHNSPPCEXP1__RES11_MASK                                           (0x1 << SACFG_PERIPHNSPPCEXP1__RES11_POS)
#define SACFG_PERIPHNSPPCEXP1__RES11_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__RES11_POS)
#define SACFG_PERIPHNSPPCEXP1__RES11_CLEAR                                          (~SACFG_PERIPHNSPPCEXP1__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_PERIPHNSPPCEXP1__RES12_POS                                            12
#define SACFG_PERIPHNSPPCEXP1__RES12_WIDTH                                          1
#define SACFG_PERIPHNSPPCEXP1__RES12_MASK                                           (0x1 << SACFG_PERIPHNSPPCEXP1__RES12_POS)
#define SACFG_PERIPHNSPPCEXP1__RES12_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__RES12_POS)
#define SACFG_PERIPHNSPPCEXP1__RES12_CLEAR                                          (~SACFG_PERIPHNSPPCEXP1__RES12_MASK)

/* Field PERIPHNSPPCEXP113 definitions */
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP113_POS                                13
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP113_WIDTH                              1
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP113_MASK                               (0x1 << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP113_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP113_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP113_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP113_CLEAR                              (~SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP113_MASK)

/* Field RES14 definitions */
#define SACFG_PERIPHNSPPCEXP1__RES14_POS                                            14
#define SACFG_PERIPHNSPPCEXP1__RES14_WIDTH                                          1
#define SACFG_PERIPHNSPPCEXP1__RES14_MASK                                           (0x1 << SACFG_PERIPHNSPPCEXP1__RES14_POS)
#define SACFG_PERIPHNSPPCEXP1__RES14_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__RES14_POS)
#define SACFG_PERIPHNSPPCEXP1__RES14_CLEAR                                          (~SACFG_PERIPHNSPPCEXP1__RES14_MASK)

/* Field PERIPHNSPPCEXP115 definitions */
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP115_POS                                15
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP115_WIDTH                              1
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP115_MASK                               (0x1 << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP115_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP115_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP115_POS)
#define SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP115_CLEAR                              (~SACFG_PERIPHNSPPCEXP1__PERIPHNSPPCEXP115_MASK)

/* Field RES16 definitions */
#define SACFG_PERIPHNSPPCEXP1__RES16_POS                                            16
#define SACFG_PERIPHNSPPCEXP1__RES16_WIDTH                                          16
#define SACFG_PERIPHNSPPCEXP1__RES16_MASK                                           (0xffff << SACFG_PERIPHNSPPCEXP1__RES16_POS)
#define SACFG_PERIPHNSPPCEXP1__RES16_SET(x)                                         (((x) & 0xffff ) << SACFG_PERIPHNSPPCEXP1__RES16_POS)
#define SACFG_PERIPHNSPPCEXP1__RES16_CLEAR                                          (~SACFG_PERIPHNSPPCEXP1__RES16_MASK)


/* Register PERIPHNSPPCEXP2 */
#define SACFG_PERIPHNSPPCEXP2_OFFSET                                                0x088
#define SACFG_PERIPHNSPPCEXP2_SIZE                                                  32
#define SACFG_PERIPHNSPPCEXP2_RESET                                                 0x0

/* Fields for register PERIPHNSPPCEXP2 */

/* Field PERIPHNSPPCEXP20 definitions */
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP20_POS                                 0
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP20_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP20_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP20_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP20_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP20_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP20_CLEAR                               (~SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP20_MASK)

/* Field RES1 definitions */
#define SACFG_PERIPHNSPPCEXP2__RES1_POS                                             1
#define SACFG_PERIPHNSPPCEXP2__RES1_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP2__RES1_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP2__RES1_POS)
#define SACFG_PERIPHNSPPCEXP2__RES1_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__RES1_POS)
#define SACFG_PERIPHNSPPCEXP2__RES1_CLEAR                                           (~SACFG_PERIPHNSPPCEXP2__RES1_MASK)

/* Field PERIPHNSPPCEXP22 definitions */
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP22_POS                                 2
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP22_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP22_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP22_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP22_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP22_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP22_CLEAR                               (~SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP22_MASK)

/* Field RES3 definitions */
#define SACFG_PERIPHNSPPCEXP2__RES3_POS                                             3
#define SACFG_PERIPHNSPPCEXP2__RES3_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP2__RES3_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP2__RES3_POS)
#define SACFG_PERIPHNSPPCEXP2__RES3_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__RES3_POS)
#define SACFG_PERIPHNSPPCEXP2__RES3_CLEAR                                           (~SACFG_PERIPHNSPPCEXP2__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_PERIPHNSPPCEXP2__RES4_POS                                             4
#define SACFG_PERIPHNSPPCEXP2__RES4_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP2__RES4_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP2__RES4_POS)
#define SACFG_PERIPHNSPPCEXP2__RES4_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__RES4_POS)
#define SACFG_PERIPHNSPPCEXP2__RES4_CLEAR                                           (~SACFG_PERIPHNSPPCEXP2__RES4_MASK)

/* Field PERIPHNSPPCEXP25 definitions */
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP25_POS                                 5
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP25_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP25_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP25_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP25_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP25_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP25_CLEAR                               (~SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP25_MASK)

/* Field RES6 definitions */
#define SACFG_PERIPHNSPPCEXP2__RES6_POS                                             6
#define SACFG_PERIPHNSPPCEXP2__RES6_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP2__RES6_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP2__RES6_POS)
#define SACFG_PERIPHNSPPCEXP2__RES6_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__RES6_POS)
#define SACFG_PERIPHNSPPCEXP2__RES6_CLEAR                                           (~SACFG_PERIPHNSPPCEXP2__RES6_MASK)

/* Field PERIPHNSPPCEXP27 definitions */
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP27_POS                                 7
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP27_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP27_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP27_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP27_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP27_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP27_CLEAR                               (~SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP27_MASK)

/* Field PERIPHNSPPCEXP28 definitions */
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP28_POS                                 8
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP28_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP28_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP28_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP28_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP28_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP28_CLEAR                               (~SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP28_MASK)

/* Field RES9 definitions */
#define SACFG_PERIPHNSPPCEXP2__RES9_POS                                             9
#define SACFG_PERIPHNSPPCEXP2__RES9_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP2__RES9_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP2__RES9_POS)
#define SACFG_PERIPHNSPPCEXP2__RES9_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__RES9_POS)
#define SACFG_PERIPHNSPPCEXP2__RES9_CLEAR                                           (~SACFG_PERIPHNSPPCEXP2__RES9_MASK)

/* Field PERIPHNSPPCEXP210 definitions */
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP210_POS                                10
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP210_WIDTH                              1
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP210_MASK                               (0x1 << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP210_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP210_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP210_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP210_CLEAR                              (~SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP210_MASK)

/* Field RES11 definitions */
#define SACFG_PERIPHNSPPCEXP2__RES11_POS                                            11
#define SACFG_PERIPHNSPPCEXP2__RES11_WIDTH                                          1
#define SACFG_PERIPHNSPPCEXP2__RES11_MASK                                           (0x1 << SACFG_PERIPHNSPPCEXP2__RES11_POS)
#define SACFG_PERIPHNSPPCEXP2__RES11_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__RES11_POS)
#define SACFG_PERIPHNSPPCEXP2__RES11_CLEAR                                          (~SACFG_PERIPHNSPPCEXP2__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_PERIPHNSPPCEXP2__RES12_POS                                            12
#define SACFG_PERIPHNSPPCEXP2__RES12_WIDTH                                          1
#define SACFG_PERIPHNSPPCEXP2__RES12_MASK                                           (0x1 << SACFG_PERIPHNSPPCEXP2__RES12_POS)
#define SACFG_PERIPHNSPPCEXP2__RES12_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__RES12_POS)
#define SACFG_PERIPHNSPPCEXP2__RES12_CLEAR                                          (~SACFG_PERIPHNSPPCEXP2__RES12_MASK)

/* Field PERIPHNSPPCEXP213 definitions */
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP213_POS                                13
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP213_WIDTH                              1
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP213_MASK                               (0x1 << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP213_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP213_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP213_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP213_CLEAR                              (~SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP213_MASK)

/* Field RES14 definitions */
#define SACFG_PERIPHNSPPCEXP2__RES14_POS                                            14
#define SACFG_PERIPHNSPPCEXP2__RES14_WIDTH                                          1
#define SACFG_PERIPHNSPPCEXP2__RES14_MASK                                           (0x1 << SACFG_PERIPHNSPPCEXP2__RES14_POS)
#define SACFG_PERIPHNSPPCEXP2__RES14_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__RES14_POS)
#define SACFG_PERIPHNSPPCEXP2__RES14_CLEAR                                          (~SACFG_PERIPHNSPPCEXP2__RES14_MASK)

/* Field PERIPHNSPPCEXP215 definitions */
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP215_POS                                15
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP215_WIDTH                              1
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP215_MASK                               (0x1 << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP215_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP215_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP215_POS)
#define SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP215_CLEAR                              (~SACFG_PERIPHNSPPCEXP2__PERIPHNSPPCEXP215_MASK)

/* Field RES16 definitions */
#define SACFG_PERIPHNSPPCEXP2__RES16_POS                                            16
#define SACFG_PERIPHNSPPCEXP2__RES16_WIDTH                                          16
#define SACFG_PERIPHNSPPCEXP2__RES16_MASK                                           (0xffff << SACFG_PERIPHNSPPCEXP2__RES16_POS)
#define SACFG_PERIPHNSPPCEXP2__RES16_SET(x)                                         (((x) & 0xffff ) << SACFG_PERIPHNSPPCEXP2__RES16_POS)
#define SACFG_PERIPHNSPPCEXP2__RES16_CLEAR                                          (~SACFG_PERIPHNSPPCEXP2__RES16_MASK)


/* Register PERIPHNSPPCEXP3 */
#define SACFG_PERIPHNSPPCEXP3_OFFSET                                                0x08C
#define SACFG_PERIPHNSPPCEXP3_SIZE                                                  32
#define SACFG_PERIPHNSPPCEXP3_RESET                                                 0x0

/* Fields for register PERIPHNSPPCEXP3 */

/* Field PERIPHNSPPCEXP30 definitions */
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP30_POS                                 0
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP30_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP30_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP30_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP30_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP30_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP30_CLEAR                               (~SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP30_MASK)

/* Field RES1 definitions */
#define SACFG_PERIPHNSPPCEXP3__RES1_POS                                             1
#define SACFG_PERIPHNSPPCEXP3__RES1_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP3__RES1_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP3__RES1_POS)
#define SACFG_PERIPHNSPPCEXP3__RES1_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__RES1_POS)
#define SACFG_PERIPHNSPPCEXP3__RES1_CLEAR                                           (~SACFG_PERIPHNSPPCEXP3__RES1_MASK)

/* Field PERIPHNSPPCEXP32 definitions */
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP32_POS                                 2
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP32_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP32_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP32_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP32_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP32_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP32_CLEAR                               (~SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP32_MASK)

/* Field RES3 definitions */
#define SACFG_PERIPHNSPPCEXP3__RES3_POS                                             3
#define SACFG_PERIPHNSPPCEXP3__RES3_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP3__RES3_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP3__RES3_POS)
#define SACFG_PERIPHNSPPCEXP3__RES3_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__RES3_POS)
#define SACFG_PERIPHNSPPCEXP3__RES3_CLEAR                                           (~SACFG_PERIPHNSPPCEXP3__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_PERIPHNSPPCEXP3__RES4_POS                                             4
#define SACFG_PERIPHNSPPCEXP3__RES4_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP3__RES4_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP3__RES4_POS)
#define SACFG_PERIPHNSPPCEXP3__RES4_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__RES4_POS)
#define SACFG_PERIPHNSPPCEXP3__RES4_CLEAR                                           (~SACFG_PERIPHNSPPCEXP3__RES4_MASK)

/* Field PERIPHNSPPCEXP35 definitions */
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP35_POS                                 5
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP35_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP35_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP35_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP35_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP35_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP35_CLEAR                               (~SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP35_MASK)

/* Field RES6 definitions */
#define SACFG_PERIPHNSPPCEXP3__RES6_POS                                             6
#define SACFG_PERIPHNSPPCEXP3__RES6_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP3__RES6_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP3__RES6_POS)
#define SACFG_PERIPHNSPPCEXP3__RES6_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__RES6_POS)
#define SACFG_PERIPHNSPPCEXP3__RES6_CLEAR                                           (~SACFG_PERIPHNSPPCEXP3__RES6_MASK)

/* Field PERIPHNSPPCEXP37 definitions */
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP37_POS                                 7
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP37_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP37_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP37_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP37_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP37_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP37_CLEAR                               (~SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP37_MASK)

/* Field PERIPHNSPPCEXP38 definitions */
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP38_POS                                 8
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP38_WIDTH                               1
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP38_MASK                                (0x1 << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP38_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP38_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP38_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP38_CLEAR                               (~SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP38_MASK)

/* Field RES9 definitions */
#define SACFG_PERIPHNSPPCEXP3__RES9_POS                                             9
#define SACFG_PERIPHNSPPCEXP3__RES9_WIDTH                                           1
#define SACFG_PERIPHNSPPCEXP3__RES9_MASK                                            (0x1 << SACFG_PERIPHNSPPCEXP3__RES9_POS)
#define SACFG_PERIPHNSPPCEXP3__RES9_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__RES9_POS)
#define SACFG_PERIPHNSPPCEXP3__RES9_CLEAR                                           (~SACFG_PERIPHNSPPCEXP3__RES9_MASK)

/* Field PERIPHNSPPCEXP310 definitions */
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP310_POS                                10
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP310_WIDTH                              1
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP310_MASK                               (0x1 << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP310_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP310_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP310_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP310_CLEAR                              (~SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP310_MASK)

/* Field RES11 definitions */
#define SACFG_PERIPHNSPPCEXP3__RES11_POS                                            11
#define SACFG_PERIPHNSPPCEXP3__RES11_WIDTH                                          1
#define SACFG_PERIPHNSPPCEXP3__RES11_MASK                                           (0x1 << SACFG_PERIPHNSPPCEXP3__RES11_POS)
#define SACFG_PERIPHNSPPCEXP3__RES11_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__RES11_POS)
#define SACFG_PERIPHNSPPCEXP3__RES11_CLEAR                                          (~SACFG_PERIPHNSPPCEXP3__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_PERIPHNSPPCEXP3__RES12_POS                                            12
#define SACFG_PERIPHNSPPCEXP3__RES12_WIDTH                                          1
#define SACFG_PERIPHNSPPCEXP3__RES12_MASK                                           (0x1 << SACFG_PERIPHNSPPCEXP3__RES12_POS)
#define SACFG_PERIPHNSPPCEXP3__RES12_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__RES12_POS)
#define SACFG_PERIPHNSPPCEXP3__RES12_CLEAR                                          (~SACFG_PERIPHNSPPCEXP3__RES12_MASK)

/* Field PERIPHNSPPCEXP313 definitions */
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP313_POS                                13
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP313_WIDTH                              1
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP313_MASK                               (0x1 << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP313_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP313_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP313_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP313_CLEAR                              (~SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP313_MASK)

/* Field RES14 definitions */
#define SACFG_PERIPHNSPPCEXP3__RES14_POS                                            14
#define SACFG_PERIPHNSPPCEXP3__RES14_WIDTH                                          1
#define SACFG_PERIPHNSPPCEXP3__RES14_MASK                                           (0x1 << SACFG_PERIPHNSPPCEXP3__RES14_POS)
#define SACFG_PERIPHNSPPCEXP3__RES14_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__RES14_POS)
#define SACFG_PERIPHNSPPCEXP3__RES14_CLEAR                                          (~SACFG_PERIPHNSPPCEXP3__RES14_MASK)

/* Field PERIPHNSPPCEXP315 definitions */
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP315_POS                                15
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP315_WIDTH                              1
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP315_MASK                               (0x1 << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP315_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP315_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP315_POS)
#define SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP315_CLEAR                              (~SACFG_PERIPHNSPPCEXP3__PERIPHNSPPCEXP315_MASK)

/* Field RES16 definitions */
#define SACFG_PERIPHNSPPCEXP3__RES16_POS                                            16
#define SACFG_PERIPHNSPPCEXP3__RES16_WIDTH                                          16
#define SACFG_PERIPHNSPPCEXP3__RES16_MASK                                           (0xffff << SACFG_PERIPHNSPPCEXP3__RES16_POS)
#define SACFG_PERIPHNSPPCEXP3__RES16_SET(x)                                         (((x) & 0xffff ) << SACFG_PERIPHNSPPCEXP3__RES16_POS)
#define SACFG_PERIPHNSPPCEXP3__RES16_CLEAR                                          (~SACFG_PERIPHNSPPCEXP3__RES16_MASK)


/* Register MAINSPPPCEXP0 */
#define SACFG_MAINSPPPCEXP0_OFFSET                                                  0x0A0
#define SACFG_MAINSPPPCEXP0_SIZE                                                    32
#define SACFG_MAINSPPPCEXP0_RESET                                                   0x0

/* Fields for register MAINSPPPCEXP0 */

/* Field MAINSPPPCEXP00 definitions */
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP00_POS                                     0
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP00_WIDTH                                   1
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP00_MASK                                    (0x1 << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP00_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP00_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP00_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP00_CLEAR                                   (~SACFG_MAINSPPPCEXP0__MAINSPPPCEXP00_MASK)

/* Field RES1 definitions */
#define SACFG_MAINSPPPCEXP0__RES1_POS                                               1
#define SACFG_MAINSPPPCEXP0__RES1_WIDTH                                             1
#define SACFG_MAINSPPPCEXP0__RES1_MASK                                              (0x1 << SACFG_MAINSPPPCEXP0__RES1_POS)
#define SACFG_MAINSPPPCEXP0__RES1_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__RES1_POS)
#define SACFG_MAINSPPPCEXP0__RES1_CLEAR                                             (~SACFG_MAINSPPPCEXP0__RES1_MASK)

/* Field MAINSPPPCEXP02 definitions */
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP02_POS                                     2
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP02_WIDTH                                   1
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP02_MASK                                    (0x1 << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP02_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP02_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP02_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP02_CLEAR                                   (~SACFG_MAINSPPPCEXP0__MAINSPPPCEXP02_MASK)

/* Field RES3 definitions */
#define SACFG_MAINSPPPCEXP0__RES3_POS                                               3
#define SACFG_MAINSPPPCEXP0__RES3_WIDTH                                             1
#define SACFG_MAINSPPPCEXP0__RES3_MASK                                              (0x1 << SACFG_MAINSPPPCEXP0__RES3_POS)
#define SACFG_MAINSPPPCEXP0__RES3_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__RES3_POS)
#define SACFG_MAINSPPPCEXP0__RES3_CLEAR                                             (~SACFG_MAINSPPPCEXP0__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_MAINSPPPCEXP0__RES4_POS                                               4
#define SACFG_MAINSPPPCEXP0__RES4_WIDTH                                             1
#define SACFG_MAINSPPPCEXP0__RES4_MASK                                              (0x1 << SACFG_MAINSPPPCEXP0__RES4_POS)
#define SACFG_MAINSPPPCEXP0__RES4_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__RES4_POS)
#define SACFG_MAINSPPPCEXP0__RES4_CLEAR                                             (~SACFG_MAINSPPPCEXP0__RES4_MASK)

/* Field MAINSPPPCEXP05 definitions */
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP05_POS                                     5
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP05_WIDTH                                   1
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP05_MASK                                    (0x1 << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP05_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP05_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP05_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP05_CLEAR                                   (~SACFG_MAINSPPPCEXP0__MAINSPPPCEXP05_MASK)

/* Field RES6 definitions */
#define SACFG_MAINSPPPCEXP0__RES6_POS                                               6
#define SACFG_MAINSPPPCEXP0__RES6_WIDTH                                             1
#define SACFG_MAINSPPPCEXP0__RES6_MASK                                              (0x1 << SACFG_MAINSPPPCEXP0__RES6_POS)
#define SACFG_MAINSPPPCEXP0__RES6_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__RES6_POS)
#define SACFG_MAINSPPPCEXP0__RES6_CLEAR                                             (~SACFG_MAINSPPPCEXP0__RES6_MASK)

/* Field MAINSPPPCEXP07 definitions */
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP07_POS                                     7
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP07_WIDTH                                   1
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP07_MASK                                    (0x1 << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP07_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP07_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP07_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP07_CLEAR                                   (~SACFG_MAINSPPPCEXP0__MAINSPPPCEXP07_MASK)

/* Field MAINSPPPCEXP08 definitions */
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP08_POS                                     8
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP08_WIDTH                                   1
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP08_MASK                                    (0x1 << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP08_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP08_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP08_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP08_CLEAR                                   (~SACFG_MAINSPPPCEXP0__MAINSPPPCEXP08_MASK)

/* Field RES9 definitions */
#define SACFG_MAINSPPPCEXP0__RES9_POS                                               9
#define SACFG_MAINSPPPCEXP0__RES9_WIDTH                                             1
#define SACFG_MAINSPPPCEXP0__RES9_MASK                                              (0x1 << SACFG_MAINSPPPCEXP0__RES9_POS)
#define SACFG_MAINSPPPCEXP0__RES9_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__RES9_POS)
#define SACFG_MAINSPPPCEXP0__RES9_CLEAR                                             (~SACFG_MAINSPPPCEXP0__RES9_MASK)

/* Field MAINSPPPCEXP010 definitions */
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP010_POS                                    10
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP010_WIDTH                                  1
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP010_MASK                                   (0x1 << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP010_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP010_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP010_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP010_CLEAR                                  (~SACFG_MAINSPPPCEXP0__MAINSPPPCEXP010_MASK)

/* Field RES11 definitions */
#define SACFG_MAINSPPPCEXP0__RES11_POS                                              11
#define SACFG_MAINSPPPCEXP0__RES11_WIDTH                                            1
#define SACFG_MAINSPPPCEXP0__RES11_MASK                                             (0x1 << SACFG_MAINSPPPCEXP0__RES11_POS)
#define SACFG_MAINSPPPCEXP0__RES11_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__RES11_POS)
#define SACFG_MAINSPPPCEXP0__RES11_CLEAR                                            (~SACFG_MAINSPPPCEXP0__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_MAINSPPPCEXP0__RES12_POS                                              12
#define SACFG_MAINSPPPCEXP0__RES12_WIDTH                                            1
#define SACFG_MAINSPPPCEXP0__RES12_MASK                                             (0x1 << SACFG_MAINSPPPCEXP0__RES12_POS)
#define SACFG_MAINSPPPCEXP0__RES12_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__RES12_POS)
#define SACFG_MAINSPPPCEXP0__RES12_CLEAR                                            (~SACFG_MAINSPPPCEXP0__RES12_MASK)

/* Field MAINSPPPCEXP013 definitions */
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP013_POS                                    13
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP013_WIDTH                                  1
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP013_MASK                                   (0x1 << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP013_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP013_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP013_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP013_CLEAR                                  (~SACFG_MAINSPPPCEXP0__MAINSPPPCEXP013_MASK)

/* Field RES14 definitions */
#define SACFG_MAINSPPPCEXP0__RES14_POS                                              14
#define SACFG_MAINSPPPCEXP0__RES14_WIDTH                                            1
#define SACFG_MAINSPPPCEXP0__RES14_MASK                                             (0x1 << SACFG_MAINSPPPCEXP0__RES14_POS)
#define SACFG_MAINSPPPCEXP0__RES14_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__RES14_POS)
#define SACFG_MAINSPPPCEXP0__RES14_CLEAR                                            (~SACFG_MAINSPPPCEXP0__RES14_MASK)

/* Field MAINSPPPCEXP015 definitions */
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP015_POS                                    15
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP015_WIDTH                                  1
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP015_MASK                                   (0x1 << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP015_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP015_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINSPPPCEXP0__MAINSPPPCEXP015_POS)
#define SACFG_MAINSPPPCEXP0__MAINSPPPCEXP015_CLEAR                                  (~SACFG_MAINSPPPCEXP0__MAINSPPPCEXP015_MASK)

/* Field RES16 definitions */
#define SACFG_MAINSPPPCEXP0__RES16_POS                                              16
#define SACFG_MAINSPPPCEXP0__RES16_WIDTH                                            16
#define SACFG_MAINSPPPCEXP0__RES16_MASK                                             (0xffff << SACFG_MAINSPPPCEXP0__RES16_POS)
#define SACFG_MAINSPPPCEXP0__RES16_SET(x)                                           (((x) & 0xffff ) << SACFG_MAINSPPPCEXP0__RES16_POS)
#define SACFG_MAINSPPPCEXP0__RES16_CLEAR                                            (~SACFG_MAINSPPPCEXP0__RES16_MASK)


/* Register MAINSPPPCEXP1 */
#define SACFG_MAINSPPPCEXP1_OFFSET                                                  0x0A4
#define SACFG_MAINSPPPCEXP1_SIZE                                                    32
#define SACFG_MAINSPPPCEXP1_RESET                                                   0x0

/* Fields for register MAINSPPPCEXP1 */

/* Field MAINSPPPCEXP10 definitions */
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP10_POS                                     0
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP10_WIDTH                                   1
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP10_MASK                                    (0x1 << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP10_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP10_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP10_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP10_CLEAR                                   (~SACFG_MAINSPPPCEXP1__MAINSPPPCEXP10_MASK)

/* Field RES1 definitions */
#define SACFG_MAINSPPPCEXP1__RES1_POS                                               1
#define SACFG_MAINSPPPCEXP1__RES1_WIDTH                                             1
#define SACFG_MAINSPPPCEXP1__RES1_MASK                                              (0x1 << SACFG_MAINSPPPCEXP1__RES1_POS)
#define SACFG_MAINSPPPCEXP1__RES1_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__RES1_POS)
#define SACFG_MAINSPPPCEXP1__RES1_CLEAR                                             (~SACFG_MAINSPPPCEXP1__RES1_MASK)

/* Field MAINSPPPCEXP12 definitions */
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP12_POS                                     2
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP12_WIDTH                                   1
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP12_MASK                                    (0x1 << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP12_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP12_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP12_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP12_CLEAR                                   (~SACFG_MAINSPPPCEXP1__MAINSPPPCEXP12_MASK)

/* Field RES3 definitions */
#define SACFG_MAINSPPPCEXP1__RES3_POS                                               3
#define SACFG_MAINSPPPCEXP1__RES3_WIDTH                                             1
#define SACFG_MAINSPPPCEXP1__RES3_MASK                                              (0x1 << SACFG_MAINSPPPCEXP1__RES3_POS)
#define SACFG_MAINSPPPCEXP1__RES3_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__RES3_POS)
#define SACFG_MAINSPPPCEXP1__RES3_CLEAR                                             (~SACFG_MAINSPPPCEXP1__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_MAINSPPPCEXP1__RES4_POS                                               4
#define SACFG_MAINSPPPCEXP1__RES4_WIDTH                                             1
#define SACFG_MAINSPPPCEXP1__RES4_MASK                                              (0x1 << SACFG_MAINSPPPCEXP1__RES4_POS)
#define SACFG_MAINSPPPCEXP1__RES4_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__RES4_POS)
#define SACFG_MAINSPPPCEXP1__RES4_CLEAR                                             (~SACFG_MAINSPPPCEXP1__RES4_MASK)

/* Field MAINSPPPCEXP15 definitions */
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP15_POS                                     5
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP15_WIDTH                                   1
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP15_MASK                                    (0x1 << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP15_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP15_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP15_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP15_CLEAR                                   (~SACFG_MAINSPPPCEXP1__MAINSPPPCEXP15_MASK)

/* Field RES6 definitions */
#define SACFG_MAINSPPPCEXP1__RES6_POS                                               6
#define SACFG_MAINSPPPCEXP1__RES6_WIDTH                                             1
#define SACFG_MAINSPPPCEXP1__RES6_MASK                                              (0x1 << SACFG_MAINSPPPCEXP1__RES6_POS)
#define SACFG_MAINSPPPCEXP1__RES6_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__RES6_POS)
#define SACFG_MAINSPPPCEXP1__RES6_CLEAR                                             (~SACFG_MAINSPPPCEXP1__RES6_MASK)

/* Field MAINSPPPCEXP17 definitions */
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP17_POS                                     7
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP17_WIDTH                                   1
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP17_MASK                                    (0x1 << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP17_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP17_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP17_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP17_CLEAR                                   (~SACFG_MAINSPPPCEXP1__MAINSPPPCEXP17_MASK)

/* Field MAINSPPPCEXP18 definitions */
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP18_POS                                     8
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP18_WIDTH                                   1
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP18_MASK                                    (0x1 << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP18_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP18_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP18_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP18_CLEAR                                   (~SACFG_MAINSPPPCEXP1__MAINSPPPCEXP18_MASK)

/* Field RES9 definitions */
#define SACFG_MAINSPPPCEXP1__RES9_POS                                               9
#define SACFG_MAINSPPPCEXP1__RES9_WIDTH                                             1
#define SACFG_MAINSPPPCEXP1__RES9_MASK                                              (0x1 << SACFG_MAINSPPPCEXP1__RES9_POS)
#define SACFG_MAINSPPPCEXP1__RES9_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__RES9_POS)
#define SACFG_MAINSPPPCEXP1__RES9_CLEAR                                             (~SACFG_MAINSPPPCEXP1__RES9_MASK)

/* Field MAINSPPPCEXP110 definitions */
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP110_POS                                    10
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP110_WIDTH                                  1
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP110_MASK                                   (0x1 << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP110_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP110_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP110_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP110_CLEAR                                  (~SACFG_MAINSPPPCEXP1__MAINSPPPCEXP110_MASK)

/* Field RES11 definitions */
#define SACFG_MAINSPPPCEXP1__RES11_POS                                              11
#define SACFG_MAINSPPPCEXP1__RES11_WIDTH                                            1
#define SACFG_MAINSPPPCEXP1__RES11_MASK                                             (0x1 << SACFG_MAINSPPPCEXP1__RES11_POS)
#define SACFG_MAINSPPPCEXP1__RES11_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__RES11_POS)
#define SACFG_MAINSPPPCEXP1__RES11_CLEAR                                            (~SACFG_MAINSPPPCEXP1__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_MAINSPPPCEXP1__RES12_POS                                              12
#define SACFG_MAINSPPPCEXP1__RES12_WIDTH                                            1
#define SACFG_MAINSPPPCEXP1__RES12_MASK                                             (0x1 << SACFG_MAINSPPPCEXP1__RES12_POS)
#define SACFG_MAINSPPPCEXP1__RES12_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__RES12_POS)
#define SACFG_MAINSPPPCEXP1__RES12_CLEAR                                            (~SACFG_MAINSPPPCEXP1__RES12_MASK)

/* Field MAINSPPPCEXP113 definitions */
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP113_POS                                    13
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP113_WIDTH                                  1
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP113_MASK                                   (0x1 << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP113_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP113_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP113_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP113_CLEAR                                  (~SACFG_MAINSPPPCEXP1__MAINSPPPCEXP113_MASK)

/* Field RES14 definitions */
#define SACFG_MAINSPPPCEXP1__RES14_POS                                              14
#define SACFG_MAINSPPPCEXP1__RES14_WIDTH                                            1
#define SACFG_MAINSPPPCEXP1__RES14_MASK                                             (0x1 << SACFG_MAINSPPPCEXP1__RES14_POS)
#define SACFG_MAINSPPPCEXP1__RES14_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__RES14_POS)
#define SACFG_MAINSPPPCEXP1__RES14_CLEAR                                            (~SACFG_MAINSPPPCEXP1__RES14_MASK)

/* Field MAINSPPPCEXP115 definitions */
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP115_POS                                    15
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP115_WIDTH                                  1
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP115_MASK                                   (0x1 << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP115_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP115_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINSPPPCEXP1__MAINSPPPCEXP115_POS)
#define SACFG_MAINSPPPCEXP1__MAINSPPPCEXP115_CLEAR                                  (~SACFG_MAINSPPPCEXP1__MAINSPPPCEXP115_MASK)

/* Field RES16 definitions */
#define SACFG_MAINSPPPCEXP1__RES16_POS                                              16
#define SACFG_MAINSPPPCEXP1__RES16_WIDTH                                            16
#define SACFG_MAINSPPPCEXP1__RES16_MASK                                             (0xffff << SACFG_MAINSPPPCEXP1__RES16_POS)
#define SACFG_MAINSPPPCEXP1__RES16_SET(x)                                           (((x) & 0xffff ) << SACFG_MAINSPPPCEXP1__RES16_POS)
#define SACFG_MAINSPPPCEXP1__RES16_CLEAR                                            (~SACFG_MAINSPPPCEXP1__RES16_MASK)


/* Register MAINSPPPCEXP2 */
#define SACFG_MAINSPPPCEXP2_OFFSET                                                  0x0A8
#define SACFG_MAINSPPPCEXP2_SIZE                                                    32
#define SACFG_MAINSPPPCEXP2_RESET                                                   0x0

/* Fields for register MAINSPPPCEXP2 */

/* Field MAINSPPPCEXP20 definitions */
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP20_POS                                     0
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP20_WIDTH                                   1
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP20_MASK                                    (0x1 << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP20_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP20_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP20_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP20_CLEAR                                   (~SACFG_MAINSPPPCEXP2__MAINSPPPCEXP20_MASK)

/* Field RES1 definitions */
#define SACFG_MAINSPPPCEXP2__RES1_POS                                               1
#define SACFG_MAINSPPPCEXP2__RES1_WIDTH                                             1
#define SACFG_MAINSPPPCEXP2__RES1_MASK                                              (0x1 << SACFG_MAINSPPPCEXP2__RES1_POS)
#define SACFG_MAINSPPPCEXP2__RES1_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__RES1_POS)
#define SACFG_MAINSPPPCEXP2__RES1_CLEAR                                             (~SACFG_MAINSPPPCEXP2__RES1_MASK)

/* Field MAINSPPPCEXP22 definitions */
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP22_POS                                     2
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP22_WIDTH                                   1
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP22_MASK                                    (0x1 << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP22_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP22_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP22_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP22_CLEAR                                   (~SACFG_MAINSPPPCEXP2__MAINSPPPCEXP22_MASK)

/* Field RES3 definitions */
#define SACFG_MAINSPPPCEXP2__RES3_POS                                               3
#define SACFG_MAINSPPPCEXP2__RES3_WIDTH                                             1
#define SACFG_MAINSPPPCEXP2__RES3_MASK                                              (0x1 << SACFG_MAINSPPPCEXP2__RES3_POS)
#define SACFG_MAINSPPPCEXP2__RES3_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__RES3_POS)
#define SACFG_MAINSPPPCEXP2__RES3_CLEAR                                             (~SACFG_MAINSPPPCEXP2__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_MAINSPPPCEXP2__RES4_POS                                               4
#define SACFG_MAINSPPPCEXP2__RES4_WIDTH                                             1
#define SACFG_MAINSPPPCEXP2__RES4_MASK                                              (0x1 << SACFG_MAINSPPPCEXP2__RES4_POS)
#define SACFG_MAINSPPPCEXP2__RES4_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__RES4_POS)
#define SACFG_MAINSPPPCEXP2__RES4_CLEAR                                             (~SACFG_MAINSPPPCEXP2__RES4_MASK)

/* Field MAINSPPPCEXP25 definitions */
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP25_POS                                     5
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP25_WIDTH                                   1
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP25_MASK                                    (0x1 << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP25_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP25_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP25_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP25_CLEAR                                   (~SACFG_MAINSPPPCEXP2__MAINSPPPCEXP25_MASK)

/* Field RES6 definitions */
#define SACFG_MAINSPPPCEXP2__RES6_POS                                               6
#define SACFG_MAINSPPPCEXP2__RES6_WIDTH                                             1
#define SACFG_MAINSPPPCEXP2__RES6_MASK                                              (0x1 << SACFG_MAINSPPPCEXP2__RES6_POS)
#define SACFG_MAINSPPPCEXP2__RES6_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__RES6_POS)
#define SACFG_MAINSPPPCEXP2__RES6_CLEAR                                             (~SACFG_MAINSPPPCEXP2__RES6_MASK)

/* Field MAINSPPPCEXP27 definitions */
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP27_POS                                     7
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP27_WIDTH                                   1
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP27_MASK                                    (0x1 << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP27_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP27_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP27_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP27_CLEAR                                   (~SACFG_MAINSPPPCEXP2__MAINSPPPCEXP27_MASK)

/* Field MAINSPPPCEXP28 definitions */
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP28_POS                                     8
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP28_WIDTH                                   1
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP28_MASK                                    (0x1 << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP28_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP28_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP28_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP28_CLEAR                                   (~SACFG_MAINSPPPCEXP2__MAINSPPPCEXP28_MASK)

/* Field RES9 definitions */
#define SACFG_MAINSPPPCEXP2__RES9_POS                                               9
#define SACFG_MAINSPPPCEXP2__RES9_WIDTH                                             1
#define SACFG_MAINSPPPCEXP2__RES9_MASK                                              (0x1 << SACFG_MAINSPPPCEXP2__RES9_POS)
#define SACFG_MAINSPPPCEXP2__RES9_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__RES9_POS)
#define SACFG_MAINSPPPCEXP2__RES9_CLEAR                                             (~SACFG_MAINSPPPCEXP2__RES9_MASK)

/* Field MAINSPPPCEXP210 definitions */
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP210_POS                                    10
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP210_WIDTH                                  1
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP210_MASK                                   (0x1 << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP210_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP210_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP210_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP210_CLEAR                                  (~SACFG_MAINSPPPCEXP2__MAINSPPPCEXP210_MASK)

/* Field RES11 definitions */
#define SACFG_MAINSPPPCEXP2__RES11_POS                                              11
#define SACFG_MAINSPPPCEXP2__RES11_WIDTH                                            1
#define SACFG_MAINSPPPCEXP2__RES11_MASK                                             (0x1 << SACFG_MAINSPPPCEXP2__RES11_POS)
#define SACFG_MAINSPPPCEXP2__RES11_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__RES11_POS)
#define SACFG_MAINSPPPCEXP2__RES11_CLEAR                                            (~SACFG_MAINSPPPCEXP2__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_MAINSPPPCEXP2__RES12_POS                                              12
#define SACFG_MAINSPPPCEXP2__RES12_WIDTH                                            1
#define SACFG_MAINSPPPCEXP2__RES12_MASK                                             (0x1 << SACFG_MAINSPPPCEXP2__RES12_POS)
#define SACFG_MAINSPPPCEXP2__RES12_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__RES12_POS)
#define SACFG_MAINSPPPCEXP2__RES12_CLEAR                                            (~SACFG_MAINSPPPCEXP2__RES12_MASK)

/* Field MAINSPPPCEXP213 definitions */
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP213_POS                                    13
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP213_WIDTH                                  1
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP213_MASK                                   (0x1 << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP213_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP213_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP213_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP213_CLEAR                                  (~SACFG_MAINSPPPCEXP2__MAINSPPPCEXP213_MASK)

/* Field RES14 definitions */
#define SACFG_MAINSPPPCEXP2__RES14_POS                                              14
#define SACFG_MAINSPPPCEXP2__RES14_WIDTH                                            1
#define SACFG_MAINSPPPCEXP2__RES14_MASK                                             (0x1 << SACFG_MAINSPPPCEXP2__RES14_POS)
#define SACFG_MAINSPPPCEXP2__RES14_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__RES14_POS)
#define SACFG_MAINSPPPCEXP2__RES14_CLEAR                                            (~SACFG_MAINSPPPCEXP2__RES14_MASK)

/* Field MAINSPPPCEXP215 definitions */
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP215_POS                                    15
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP215_WIDTH                                  1
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP215_MASK                                   (0x1 << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP215_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP215_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINSPPPCEXP2__MAINSPPPCEXP215_POS)
#define SACFG_MAINSPPPCEXP2__MAINSPPPCEXP215_CLEAR                                  (~SACFG_MAINSPPPCEXP2__MAINSPPPCEXP215_MASK)

/* Field RES16 definitions */
#define SACFG_MAINSPPPCEXP2__RES16_POS                                              16
#define SACFG_MAINSPPPCEXP2__RES16_WIDTH                                            16
#define SACFG_MAINSPPPCEXP2__RES16_MASK                                             (0xffff << SACFG_MAINSPPPCEXP2__RES16_POS)
#define SACFG_MAINSPPPCEXP2__RES16_SET(x)                                           (((x) & 0xffff ) << SACFG_MAINSPPPCEXP2__RES16_POS)
#define SACFG_MAINSPPPCEXP2__RES16_CLEAR                                            (~SACFG_MAINSPPPCEXP2__RES16_MASK)


/* Register MAINSPPPCEXP3 */
#define SACFG_MAINSPPPCEXP3_OFFSET                                                  0x0AC
#define SACFG_MAINSPPPCEXP3_SIZE                                                    32
#define SACFG_MAINSPPPCEXP3_RESET                                                   0x0

/* Fields for register MAINSPPPCEXP3 */

/* Field MAINSPPPCEXP30 definitions */
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP30_POS                                     0
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP30_WIDTH                                   1
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP30_MASK                                    (0x1 << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP30_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP30_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP30_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP30_CLEAR                                   (~SACFG_MAINSPPPCEXP3__MAINSPPPCEXP30_MASK)

/* Field RES1 definitions */
#define SACFG_MAINSPPPCEXP3__RES1_POS                                               1
#define SACFG_MAINSPPPCEXP3__RES1_WIDTH                                             1
#define SACFG_MAINSPPPCEXP3__RES1_MASK                                              (0x1 << SACFG_MAINSPPPCEXP3__RES1_POS)
#define SACFG_MAINSPPPCEXP3__RES1_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__RES1_POS)
#define SACFG_MAINSPPPCEXP3__RES1_CLEAR                                             (~SACFG_MAINSPPPCEXP3__RES1_MASK)

/* Field MAINSPPPCEXP32 definitions */
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP32_POS                                     2
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP32_WIDTH                                   1
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP32_MASK                                    (0x1 << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP32_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP32_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP32_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP32_CLEAR                                   (~SACFG_MAINSPPPCEXP3__MAINSPPPCEXP32_MASK)

/* Field RES3 definitions */
#define SACFG_MAINSPPPCEXP3__RES3_POS                                               3
#define SACFG_MAINSPPPCEXP3__RES3_WIDTH                                             1
#define SACFG_MAINSPPPCEXP3__RES3_MASK                                              (0x1 << SACFG_MAINSPPPCEXP3__RES3_POS)
#define SACFG_MAINSPPPCEXP3__RES3_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__RES3_POS)
#define SACFG_MAINSPPPCEXP3__RES3_CLEAR                                             (~SACFG_MAINSPPPCEXP3__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_MAINSPPPCEXP3__RES4_POS                                               4
#define SACFG_MAINSPPPCEXP3__RES4_WIDTH                                             1
#define SACFG_MAINSPPPCEXP3__RES4_MASK                                              (0x1 << SACFG_MAINSPPPCEXP3__RES4_POS)
#define SACFG_MAINSPPPCEXP3__RES4_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__RES4_POS)
#define SACFG_MAINSPPPCEXP3__RES4_CLEAR                                             (~SACFG_MAINSPPPCEXP3__RES4_MASK)

/* Field MAINSPPPCEXP35 definitions */
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP35_POS                                     5
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP35_WIDTH                                   1
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP35_MASK                                    (0x1 << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP35_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP35_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP35_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP35_CLEAR                                   (~SACFG_MAINSPPPCEXP3__MAINSPPPCEXP35_MASK)

/* Field RES6 definitions */
#define SACFG_MAINSPPPCEXP3__RES6_POS                                               6
#define SACFG_MAINSPPPCEXP3__RES6_WIDTH                                             1
#define SACFG_MAINSPPPCEXP3__RES6_MASK                                              (0x1 << SACFG_MAINSPPPCEXP3__RES6_POS)
#define SACFG_MAINSPPPCEXP3__RES6_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__RES6_POS)
#define SACFG_MAINSPPPCEXP3__RES6_CLEAR                                             (~SACFG_MAINSPPPCEXP3__RES6_MASK)

/* Field MAINSPPPCEXP37 definitions */
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP37_POS                                     7
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP37_WIDTH                                   1
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP37_MASK                                    (0x1 << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP37_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP37_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP37_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP37_CLEAR                                   (~SACFG_MAINSPPPCEXP3__MAINSPPPCEXP37_MASK)

/* Field MAINSPPPCEXP38 definitions */
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP38_POS                                     8
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP38_WIDTH                                   1
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP38_MASK                                    (0x1 << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP38_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP38_SET(x)                                  (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP38_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP38_CLEAR                                   (~SACFG_MAINSPPPCEXP3__MAINSPPPCEXP38_MASK)

/* Field RES9 definitions */
#define SACFG_MAINSPPPCEXP3__RES9_POS                                               9
#define SACFG_MAINSPPPCEXP3__RES9_WIDTH                                             1
#define SACFG_MAINSPPPCEXP3__RES9_MASK                                              (0x1 << SACFG_MAINSPPPCEXP3__RES9_POS)
#define SACFG_MAINSPPPCEXP3__RES9_SET(x)                                            (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__RES9_POS)
#define SACFG_MAINSPPPCEXP3__RES9_CLEAR                                             (~SACFG_MAINSPPPCEXP3__RES9_MASK)

/* Field MAINSPPPCEXP310 definitions */
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP310_POS                                    10
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP310_WIDTH                                  1
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP310_MASK                                   (0x1 << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP310_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP310_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP310_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP310_CLEAR                                  (~SACFG_MAINSPPPCEXP3__MAINSPPPCEXP310_MASK)

/* Field RES11 definitions */
#define SACFG_MAINSPPPCEXP3__RES11_POS                                              11
#define SACFG_MAINSPPPCEXP3__RES11_WIDTH                                            1
#define SACFG_MAINSPPPCEXP3__RES11_MASK                                             (0x1 << SACFG_MAINSPPPCEXP3__RES11_POS)
#define SACFG_MAINSPPPCEXP3__RES11_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__RES11_POS)
#define SACFG_MAINSPPPCEXP3__RES11_CLEAR                                            (~SACFG_MAINSPPPCEXP3__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_MAINSPPPCEXP3__RES12_POS                                              12
#define SACFG_MAINSPPPCEXP3__RES12_WIDTH                                            1
#define SACFG_MAINSPPPCEXP3__RES12_MASK                                             (0x1 << SACFG_MAINSPPPCEXP3__RES12_POS)
#define SACFG_MAINSPPPCEXP3__RES12_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__RES12_POS)
#define SACFG_MAINSPPPCEXP3__RES12_CLEAR                                            (~SACFG_MAINSPPPCEXP3__RES12_MASK)

/* Field MAINSPPPCEXP313 definitions */
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP313_POS                                    13
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP313_WIDTH                                  1
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP313_MASK                                   (0x1 << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP313_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP313_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP313_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP313_CLEAR                                  (~SACFG_MAINSPPPCEXP3__MAINSPPPCEXP313_MASK)

/* Field RES14 definitions */
#define SACFG_MAINSPPPCEXP3__RES14_POS                                              14
#define SACFG_MAINSPPPCEXP3__RES14_WIDTH                                            1
#define SACFG_MAINSPPPCEXP3__RES14_MASK                                             (0x1 << SACFG_MAINSPPPCEXP3__RES14_POS)
#define SACFG_MAINSPPPCEXP3__RES14_SET(x)                                           (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__RES14_POS)
#define SACFG_MAINSPPPCEXP3__RES14_CLEAR                                            (~SACFG_MAINSPPPCEXP3__RES14_MASK)

/* Field MAINSPPPCEXP315 definitions */
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP315_POS                                    15
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP315_WIDTH                                  1
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP315_MASK                                   (0x1 << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP315_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP315_SET(x)                                 (((x) & 0x1 ) << SACFG_MAINSPPPCEXP3__MAINSPPPCEXP315_POS)
#define SACFG_MAINSPPPCEXP3__MAINSPPPCEXP315_CLEAR                                  (~SACFG_MAINSPPPCEXP3__MAINSPPPCEXP315_MASK)

/* Field RES16 definitions */
#define SACFG_MAINSPPPCEXP3__RES16_POS                                              16
#define SACFG_MAINSPPPCEXP3__RES16_WIDTH                                            16
#define SACFG_MAINSPPPCEXP3__RES16_MASK                                             (0xffff << SACFG_MAINSPPPCEXP3__RES16_POS)
#define SACFG_MAINSPPPCEXP3__RES16_SET(x)                                           (((x) & 0xffff ) << SACFG_MAINSPPPCEXP3__RES16_POS)
#define SACFG_MAINSPPPCEXP3__RES16_CLEAR                                            (~SACFG_MAINSPPPCEXP3__RES16_MASK)


/* Register PERIPHSPPPC0 */
#define SACFG_PERIPHSPPPC0_OFFSET                                                   0x0B0
#define SACFG_PERIPHSPPPC0_SIZE                                                     32
#define SACFG_PERIPHSPPPC0_RESET                                                    0x0

/* Fields for register PERIPHSPPPC0 */

/* Field SP_TIMER0 definitions */
#define SACFG_PERIPHSPPPC0__SP_TIMER0_POS                                           0
#define SACFG_PERIPHSPPPC0__SP_TIMER0_WIDTH                                         1
#define SACFG_PERIPHSPPPC0__SP_TIMER0_MASK                                          (0x1 << SACFG_PERIPHSPPPC0__SP_TIMER0_POS)
#define SACFG_PERIPHSPPPC0__SP_TIMER0_SET(x)                                        (((x) & 0x1 ) << SACFG_PERIPHSPPPC0__SP_TIMER0_POS)
#define SACFG_PERIPHSPPPC0__SP_TIMER0_CLEAR                                         (~SACFG_PERIPHSPPPC0__SP_TIMER0_MASK)

/* Field SP_TIMER1 definitions */
#define SACFG_PERIPHSPPPC0__SP_TIMER1_POS                                           1
#define SACFG_PERIPHSPPPC0__SP_TIMER1_WIDTH                                         1
#define SACFG_PERIPHSPPPC0__SP_TIMER1_MASK                                          (0x1 << SACFG_PERIPHSPPPC0__SP_TIMER1_POS)
#define SACFG_PERIPHSPPPC0__SP_TIMER1_SET(x)                                        (((x) & 0x1 ) << SACFG_PERIPHSPPPC0__SP_TIMER1_POS)
#define SACFG_PERIPHSPPPC0__SP_TIMER1_CLEAR                                         (~SACFG_PERIPHSPPPC0__SP_TIMER1_MASK)

/* Field SP_TIMER2 definitions */
#define SACFG_PERIPHSPPPC0__SP_TIMER2_POS                                           2
#define SACFG_PERIPHSPPPC0__SP_TIMER2_WIDTH                                         1
#define SACFG_PERIPHSPPPC0__SP_TIMER2_MASK                                          (0x1 << SACFG_PERIPHSPPPC0__SP_TIMER2_POS)
#define SACFG_PERIPHSPPPC0__SP_TIMER2_SET(x)                                        (((x) & 0x1 ) << SACFG_PERIPHSPPPC0__SP_TIMER2_POS)
#define SACFG_PERIPHSPPPC0__SP_TIMER2_CLEAR                                         (~SACFG_PERIPHSPPPC0__SP_TIMER2_MASK)

/* Field RES0 definitions */
#define SACFG_PERIPHSPPPC0__RES0_POS                                                3
#define SACFG_PERIPHSPPPC0__RES0_WIDTH                                              2
#define SACFG_PERIPHSPPPC0__RES0_MASK                                               (0x3 << SACFG_PERIPHSPPPC0__RES0_POS)
#define SACFG_PERIPHSPPPC0__RES0_SET(x)                                             (((x) & 0x3 ) << SACFG_PERIPHSPPPC0__RES0_POS)
#define SACFG_PERIPHSPPPC0__RES0_CLEAR                                              (~SACFG_PERIPHSPPPC0__RES0_MASK)

/* Field SP_TIMER3 definitions */
#define SACFG_PERIPHSPPPC0__SP_TIMER3_POS                                           5
#define SACFG_PERIPHSPPPC0__SP_TIMER3_WIDTH                                         1
#define SACFG_PERIPHSPPPC0__SP_TIMER3_MASK                                          (0x1 << SACFG_PERIPHSPPPC0__SP_TIMER3_POS)
#define SACFG_PERIPHSPPPC0__SP_TIMER3_SET(x)                                        (((x) & 0x1 ) << SACFG_PERIPHSPPPC0__SP_TIMER3_POS)
#define SACFG_PERIPHSPPPC0__SP_TIMER3_CLEAR                                         (~SACFG_PERIPHSPPPC0__SP_TIMER3_MASK)

/* Field SP_WATCHDOG_REF definitions */
#define SACFG_PERIPHSPPPC0__SP_WATCHDOG_REF_POS                                     6
#define SACFG_PERIPHSPPPC0__SP_WATCHDOG_REF_WIDTH                                   1
#define SACFG_PERIPHSPPPC0__SP_WATCHDOG_REF_MASK                                    (0x1 << SACFG_PERIPHSPPPC0__SP_WATCHDOG_REF_POS)
#define SACFG_PERIPHSPPPC0__SP_WATCHDOG_REF_SET(x)                                  (((x) & 0x1 ) << SACFG_PERIPHSPPPC0__SP_WATCHDOG_REF_POS)
#define SACFG_PERIPHSPPPC0__SP_WATCHDOG_REF_CLEAR                                   (~SACFG_PERIPHSPPPC0__SP_WATCHDOG_REF_MASK)

/* Field RES1 definitions */
#define SACFG_PERIPHSPPPC0__RES1_POS                                                7
#define SACFG_PERIPHSPPPC0__RES1_WIDTH                                              25
#define SACFG_PERIPHSPPPC0__RES1_MASK                                               (0x1ffffff << SACFG_PERIPHSPPPC0__RES1_POS)
#define SACFG_PERIPHSPPPC0__RES1_SET(x)                                             (((x) & 0x1ffffff ) << SACFG_PERIPHSPPPC0__RES1_POS)
#define SACFG_PERIPHSPPPC0__RES1_CLEAR                                              (~SACFG_PERIPHSPPPC0__RES1_MASK)


/* Register PERIPHSPPPC1 */
#define SACFG_PERIPHSPPPC1_OFFSET                                                   0x0B4
#define SACFG_PERIPHSPPPC1_SIZE                                                     32
#define SACFG_PERIPHSPPPC1_RESET                                                    0x0

/* Fields for register PERIPHSPPPC1 */

/* Field SP_SLOWCLK_TIMER definitions */
#define SACFG_PERIPHSPPPC1__SP_SLOWCLK_TIMER_POS                                    0
#define SACFG_PERIPHSPPPC1__SP_SLOWCLK_TIMER_WIDTH                                  1
#define SACFG_PERIPHSPPPC1__SP_SLOWCLK_TIMER_MASK                                   (0x1 << SACFG_PERIPHSPPPC1__SP_SLOWCLK_TIMER_POS)
#define SACFG_PERIPHSPPPC1__SP_SLOWCLK_TIMER_SET(x)                                 (((x) & 0x1 ) << SACFG_PERIPHSPPPC1__SP_SLOWCLK_TIMER_POS)
#define SACFG_PERIPHSPPPC1__SP_SLOWCLK_TIMER_CLEAR                                  (~SACFG_PERIPHSPPPC1__SP_SLOWCLK_TIMER_MASK)

/* Field RES0 definitions */
#define SACFG_PERIPHSPPPC1__RES0_POS                                                1
#define SACFG_PERIPHSPPPC1__RES0_WIDTH                                              31
#define SACFG_PERIPHSPPPC1__RES0_MASK                                               (0x7fffffff << SACFG_PERIPHSPPPC1__RES0_POS)
#define SACFG_PERIPHSPPPC1__RES0_SET(x)                                             (((x) & 0x7fffffff ) << SACFG_PERIPHSPPPC1__RES0_POS)
#define SACFG_PERIPHSPPPC1__RES0_CLEAR                                              (~SACFG_PERIPHSPPPC1__RES0_MASK)


/* Register PERIPHSPPPCEXP0 */
#define SACFG_PERIPHSPPPCEXP0_OFFSET                                                0x0C0
#define SACFG_PERIPHSPPPCEXP0_SIZE                                                  32
#define SACFG_PERIPHSPPPCEXP0_RESET                                                 0x0

/* Fields for register PERIPHSPPPCEXP0 */

/* Field PERIPHSPPPCEXP00 definitions */
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP00_POS                                 0
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP00_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP00_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP00_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP00_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP00_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP00_CLEAR                               (~SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP00_MASK)

/* Field RES1 definitions */
#define SACFG_PERIPHSPPPCEXP0__RES1_POS                                             1
#define SACFG_PERIPHSPPPCEXP0__RES1_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP0__RES1_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP0__RES1_POS)
#define SACFG_PERIPHSPPPCEXP0__RES1_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__RES1_POS)
#define SACFG_PERIPHSPPPCEXP0__RES1_CLEAR                                           (~SACFG_PERIPHSPPPCEXP0__RES1_MASK)

/* Field PERIPHSPPPCEXP02 definitions */
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP02_POS                                 2
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP02_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP02_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP02_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP02_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP02_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP02_CLEAR                               (~SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP02_MASK)

/* Field RES3 definitions */
#define SACFG_PERIPHSPPPCEXP0__RES3_POS                                             3
#define SACFG_PERIPHSPPPCEXP0__RES3_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP0__RES3_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP0__RES3_POS)
#define SACFG_PERIPHSPPPCEXP0__RES3_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__RES3_POS)
#define SACFG_PERIPHSPPPCEXP0__RES3_CLEAR                                           (~SACFG_PERIPHSPPPCEXP0__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_PERIPHSPPPCEXP0__RES4_POS                                             4
#define SACFG_PERIPHSPPPCEXP0__RES4_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP0__RES4_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP0__RES4_POS)
#define SACFG_PERIPHSPPPCEXP0__RES4_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__RES4_POS)
#define SACFG_PERIPHSPPPCEXP0__RES4_CLEAR                                           (~SACFG_PERIPHSPPPCEXP0__RES4_MASK)

/* Field PERIPHSPPPCEXP05 definitions */
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP05_POS                                 5
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP05_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP05_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP05_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP05_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP05_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP05_CLEAR                               (~SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP05_MASK)

/* Field RES6 definitions */
#define SACFG_PERIPHSPPPCEXP0__RES6_POS                                             6
#define SACFG_PERIPHSPPPCEXP0__RES6_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP0__RES6_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP0__RES6_POS)
#define SACFG_PERIPHSPPPCEXP0__RES6_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__RES6_POS)
#define SACFG_PERIPHSPPPCEXP0__RES6_CLEAR                                           (~SACFG_PERIPHSPPPCEXP0__RES6_MASK)

/* Field PERIPHSPPPCEXP07 definitions */
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP07_POS                                 7
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP07_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP07_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP07_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP07_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP07_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP07_CLEAR                               (~SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP07_MASK)

/* Field PERIPHSPPPCEXP08 definitions */
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP08_POS                                 8
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP08_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP08_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP08_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP08_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP08_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP08_CLEAR                               (~SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP08_MASK)

/* Field RES9 definitions */
#define SACFG_PERIPHSPPPCEXP0__RES9_POS                                             9
#define SACFG_PERIPHSPPPCEXP0__RES9_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP0__RES9_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP0__RES9_POS)
#define SACFG_PERIPHSPPPCEXP0__RES9_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__RES9_POS)
#define SACFG_PERIPHSPPPCEXP0__RES9_CLEAR                                           (~SACFG_PERIPHSPPPCEXP0__RES9_MASK)

/* Field PERIPHSPPPCEXP010 definitions */
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP010_POS                                10
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP010_WIDTH                              1
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP010_MASK                               (0x1 << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP010_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP010_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP010_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP010_CLEAR                              (~SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP010_MASK)

/* Field RES11 definitions */
#define SACFG_PERIPHSPPPCEXP0__RES11_POS                                            11
#define SACFG_PERIPHSPPPCEXP0__RES11_WIDTH                                          1
#define SACFG_PERIPHSPPPCEXP0__RES11_MASK                                           (0x1 << SACFG_PERIPHSPPPCEXP0__RES11_POS)
#define SACFG_PERIPHSPPPCEXP0__RES11_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__RES11_POS)
#define SACFG_PERIPHSPPPCEXP0__RES11_CLEAR                                          (~SACFG_PERIPHSPPPCEXP0__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_PERIPHSPPPCEXP0__RES12_POS                                            12
#define SACFG_PERIPHSPPPCEXP0__RES12_WIDTH                                          1
#define SACFG_PERIPHSPPPCEXP0__RES12_MASK                                           (0x1 << SACFG_PERIPHSPPPCEXP0__RES12_POS)
#define SACFG_PERIPHSPPPCEXP0__RES12_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__RES12_POS)
#define SACFG_PERIPHSPPPCEXP0__RES12_CLEAR                                          (~SACFG_PERIPHSPPPCEXP0__RES12_MASK)

/* Field PERIPHSPPPCEXP013 definitions */
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP013_POS                                13
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP013_WIDTH                              1
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP013_MASK                               (0x1 << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP013_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP013_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP013_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP013_CLEAR                              (~SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP013_MASK)

/* Field RES14 definitions */
#define SACFG_PERIPHSPPPCEXP0__RES14_POS                                            14
#define SACFG_PERIPHSPPPCEXP0__RES14_WIDTH                                          1
#define SACFG_PERIPHSPPPCEXP0__RES14_MASK                                           (0x1 << SACFG_PERIPHSPPPCEXP0__RES14_POS)
#define SACFG_PERIPHSPPPCEXP0__RES14_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__RES14_POS)
#define SACFG_PERIPHSPPPCEXP0__RES14_CLEAR                                          (~SACFG_PERIPHSPPPCEXP0__RES14_MASK)

/* Field PERIPHSPPPCEXP015 definitions */
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP015_POS                                15
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP015_WIDTH                              1
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP015_MASK                               (0x1 << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP015_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP015_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP015_POS)
#define SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP015_CLEAR                              (~SACFG_PERIPHSPPPCEXP0__PERIPHSPPPCEXP015_MASK)

/* Field RES16 definitions */
#define SACFG_PERIPHSPPPCEXP0__RES16_POS                                            16
#define SACFG_PERIPHSPPPCEXP0__RES16_WIDTH                                          16
#define SACFG_PERIPHSPPPCEXP0__RES16_MASK                                           (0xffff << SACFG_PERIPHSPPPCEXP0__RES16_POS)
#define SACFG_PERIPHSPPPCEXP0__RES16_SET(x)                                         (((x) & 0xffff ) << SACFG_PERIPHSPPPCEXP0__RES16_POS)
#define SACFG_PERIPHSPPPCEXP0__RES16_CLEAR                                          (~SACFG_PERIPHSPPPCEXP0__RES16_MASK)


/* Register PERIPHSPPPCEXP1 */
#define SACFG_PERIPHSPPPCEXP1_OFFSET                                                0x0C4
#define SACFG_PERIPHSPPPCEXP1_SIZE                                                  32
#define SACFG_PERIPHSPPPCEXP1_RESET                                                 0x0

/* Fields for register PERIPHSPPPCEXP1 */

/* Field PERIPHSPPPCEXP10 definitions */
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP10_POS                                 0
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP10_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP10_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP10_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP10_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP10_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP10_CLEAR                               (~SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP10_MASK)

/* Field RES1 definitions */
#define SACFG_PERIPHSPPPCEXP1__RES1_POS                                             1
#define SACFG_PERIPHSPPPCEXP1__RES1_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP1__RES1_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP1__RES1_POS)
#define SACFG_PERIPHSPPPCEXP1__RES1_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__RES1_POS)
#define SACFG_PERIPHSPPPCEXP1__RES1_CLEAR                                           (~SACFG_PERIPHSPPPCEXP1__RES1_MASK)

/* Field PERIPHSPPPCEXP12 definitions */
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP12_POS                                 2
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP12_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP12_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP12_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP12_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP12_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP12_CLEAR                               (~SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP12_MASK)

/* Field RES3 definitions */
#define SACFG_PERIPHSPPPCEXP1__RES3_POS                                             3
#define SACFG_PERIPHSPPPCEXP1__RES3_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP1__RES3_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP1__RES3_POS)
#define SACFG_PERIPHSPPPCEXP1__RES3_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__RES3_POS)
#define SACFG_PERIPHSPPPCEXP1__RES3_CLEAR                                           (~SACFG_PERIPHSPPPCEXP1__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_PERIPHSPPPCEXP1__RES4_POS                                             4
#define SACFG_PERIPHSPPPCEXP1__RES4_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP1__RES4_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP1__RES4_POS)
#define SACFG_PERIPHSPPPCEXP1__RES4_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__RES4_POS)
#define SACFG_PERIPHSPPPCEXP1__RES4_CLEAR                                           (~SACFG_PERIPHSPPPCEXP1__RES4_MASK)

/* Field PERIPHSPPPCEXP15 definitions */
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP15_POS                                 5
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP15_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP15_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP15_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP15_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP15_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP15_CLEAR                               (~SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP15_MASK)

/* Field RES6 definitions */
#define SACFG_PERIPHSPPPCEXP1__RES6_POS                                             6
#define SACFG_PERIPHSPPPCEXP1__RES6_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP1__RES6_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP1__RES6_POS)
#define SACFG_PERIPHSPPPCEXP1__RES6_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__RES6_POS)
#define SACFG_PERIPHSPPPCEXP1__RES6_CLEAR                                           (~SACFG_PERIPHSPPPCEXP1__RES6_MASK)

/* Field PERIPHSPPPCEXP17 definitions */
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP17_POS                                 7
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP17_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP17_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP17_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP17_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP17_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP17_CLEAR                               (~SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP17_MASK)

/* Field PERIPHSPPPCEXP18 definitions */
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP18_POS                                 8
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP18_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP18_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP18_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP18_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP18_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP18_CLEAR                               (~SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP18_MASK)

/* Field RES9 definitions */
#define SACFG_PERIPHSPPPCEXP1__RES9_POS                                             9
#define SACFG_PERIPHSPPPCEXP1__RES9_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP1__RES9_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP1__RES9_POS)
#define SACFG_PERIPHSPPPCEXP1__RES9_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__RES9_POS)
#define SACFG_PERIPHSPPPCEXP1__RES9_CLEAR                                           (~SACFG_PERIPHSPPPCEXP1__RES9_MASK)

/* Field PERIPHSPPPCEXP110 definitions */
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP110_POS                                10
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP110_WIDTH                              1
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP110_MASK                               (0x1 << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP110_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP110_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP110_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP110_CLEAR                              (~SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP110_MASK)

/* Field RES11 definitions */
#define SACFG_PERIPHSPPPCEXP1__RES11_POS                                            11
#define SACFG_PERIPHSPPPCEXP1__RES11_WIDTH                                          1
#define SACFG_PERIPHSPPPCEXP1__RES11_MASK                                           (0x1 << SACFG_PERIPHSPPPCEXP1__RES11_POS)
#define SACFG_PERIPHSPPPCEXP1__RES11_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__RES11_POS)
#define SACFG_PERIPHSPPPCEXP1__RES11_CLEAR                                          (~SACFG_PERIPHSPPPCEXP1__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_PERIPHSPPPCEXP1__RES12_POS                                            12
#define SACFG_PERIPHSPPPCEXP1__RES12_WIDTH                                          1
#define SACFG_PERIPHSPPPCEXP1__RES12_MASK                                           (0x1 << SACFG_PERIPHSPPPCEXP1__RES12_POS)
#define SACFG_PERIPHSPPPCEXP1__RES12_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__RES12_POS)
#define SACFG_PERIPHSPPPCEXP1__RES12_CLEAR                                          (~SACFG_PERIPHSPPPCEXP1__RES12_MASK)

/* Field PERIPHSPPPCEXP113 definitions */
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP113_POS                                13
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP113_WIDTH                              1
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP113_MASK                               (0x1 << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP113_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP113_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP113_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP113_CLEAR                              (~SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP113_MASK)

/* Field RES14 definitions */
#define SACFG_PERIPHSPPPCEXP1__RES14_POS                                            14
#define SACFG_PERIPHSPPPCEXP1__RES14_WIDTH                                          1
#define SACFG_PERIPHSPPPCEXP1__RES14_MASK                                           (0x1 << SACFG_PERIPHSPPPCEXP1__RES14_POS)
#define SACFG_PERIPHSPPPCEXP1__RES14_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__RES14_POS)
#define SACFG_PERIPHSPPPCEXP1__RES14_CLEAR                                          (~SACFG_PERIPHSPPPCEXP1__RES14_MASK)

/* Field PERIPHSPPPCEXP115 definitions */
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP115_POS                                15
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP115_WIDTH                              1
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP115_MASK                               (0x1 << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP115_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP115_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP115_POS)
#define SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP115_CLEAR                              (~SACFG_PERIPHSPPPCEXP1__PERIPHSPPPCEXP115_MASK)

/* Field RES16 definitions */
#define SACFG_PERIPHSPPPCEXP1__RES16_POS                                            16
#define SACFG_PERIPHSPPPCEXP1__RES16_WIDTH                                          16
#define SACFG_PERIPHSPPPCEXP1__RES16_MASK                                           (0xffff << SACFG_PERIPHSPPPCEXP1__RES16_POS)
#define SACFG_PERIPHSPPPCEXP1__RES16_SET(x)                                         (((x) & 0xffff ) << SACFG_PERIPHSPPPCEXP1__RES16_POS)
#define SACFG_PERIPHSPPPCEXP1__RES16_CLEAR                                          (~SACFG_PERIPHSPPPCEXP1__RES16_MASK)


/* Register PERIPHSPPPCEXP2 */
#define SACFG_PERIPHSPPPCEXP2_OFFSET                                                0x0C8
#define SACFG_PERIPHSPPPCEXP2_SIZE                                                  32
#define SACFG_PERIPHSPPPCEXP2_RESET                                                 0x0

/* Fields for register PERIPHSPPPCEXP2 */

/* Field PERIPHSPPPCEXP20 definitions */
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP20_POS                                 0
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP20_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP20_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP20_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP20_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP20_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP20_CLEAR                               (~SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP20_MASK)

/* Field RES1 definitions */
#define SACFG_PERIPHSPPPCEXP2__RES1_POS                                             1
#define SACFG_PERIPHSPPPCEXP2__RES1_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP2__RES1_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP2__RES1_POS)
#define SACFG_PERIPHSPPPCEXP2__RES1_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__RES1_POS)
#define SACFG_PERIPHSPPPCEXP2__RES1_CLEAR                                           (~SACFG_PERIPHSPPPCEXP2__RES1_MASK)

/* Field PERIPHSPPPCEXP22 definitions */
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP22_POS                                 2
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP22_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP22_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP22_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP22_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP22_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP22_CLEAR                               (~SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP22_MASK)

/* Field RES3 definitions */
#define SACFG_PERIPHSPPPCEXP2__RES3_POS                                             3
#define SACFG_PERIPHSPPPCEXP2__RES3_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP2__RES3_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP2__RES3_POS)
#define SACFG_PERIPHSPPPCEXP2__RES3_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__RES3_POS)
#define SACFG_PERIPHSPPPCEXP2__RES3_CLEAR                                           (~SACFG_PERIPHSPPPCEXP2__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_PERIPHSPPPCEXP2__RES4_POS                                             4
#define SACFG_PERIPHSPPPCEXP2__RES4_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP2__RES4_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP2__RES4_POS)
#define SACFG_PERIPHSPPPCEXP2__RES4_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__RES4_POS)
#define SACFG_PERIPHSPPPCEXP2__RES4_CLEAR                                           (~SACFG_PERIPHSPPPCEXP2__RES4_MASK)

/* Field PERIPHSPPPCEXP25 definitions */
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP25_POS                                 5
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP25_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP25_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP25_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP25_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP25_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP25_CLEAR                               (~SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP25_MASK)

/* Field RES6 definitions */
#define SACFG_PERIPHSPPPCEXP2__RES6_POS                                             6
#define SACFG_PERIPHSPPPCEXP2__RES6_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP2__RES6_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP2__RES6_POS)
#define SACFG_PERIPHSPPPCEXP2__RES6_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__RES6_POS)
#define SACFG_PERIPHSPPPCEXP2__RES6_CLEAR                                           (~SACFG_PERIPHSPPPCEXP2__RES6_MASK)

/* Field PERIPHSPPPCEXP27 definitions */
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP27_POS                                 7
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP27_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP27_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP27_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP27_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP27_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP27_CLEAR                               (~SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP27_MASK)

/* Field PERIPHSPPPCEXP28 definitions */
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP28_POS                                 8
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP28_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP28_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP28_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP28_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP28_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP28_CLEAR                               (~SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP28_MASK)

/* Field RES9 definitions */
#define SACFG_PERIPHSPPPCEXP2__RES9_POS                                             9
#define SACFG_PERIPHSPPPCEXP2__RES9_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP2__RES9_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP2__RES9_POS)
#define SACFG_PERIPHSPPPCEXP2__RES9_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__RES9_POS)
#define SACFG_PERIPHSPPPCEXP2__RES9_CLEAR                                           (~SACFG_PERIPHSPPPCEXP2__RES9_MASK)

/* Field PERIPHSPPPCEXP210 definitions */
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP210_POS                                10
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP210_WIDTH                              1
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP210_MASK                               (0x1 << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP210_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP210_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP210_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP210_CLEAR                              (~SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP210_MASK)

/* Field RES11 definitions */
#define SACFG_PERIPHSPPPCEXP2__RES11_POS                                            11
#define SACFG_PERIPHSPPPCEXP2__RES11_WIDTH                                          1
#define SACFG_PERIPHSPPPCEXP2__RES11_MASK                                           (0x1 << SACFG_PERIPHSPPPCEXP2__RES11_POS)
#define SACFG_PERIPHSPPPCEXP2__RES11_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__RES11_POS)
#define SACFG_PERIPHSPPPCEXP2__RES11_CLEAR                                          (~SACFG_PERIPHSPPPCEXP2__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_PERIPHSPPPCEXP2__RES12_POS                                            12
#define SACFG_PERIPHSPPPCEXP2__RES12_WIDTH                                          1
#define SACFG_PERIPHSPPPCEXP2__RES12_MASK                                           (0x1 << SACFG_PERIPHSPPPCEXP2__RES12_POS)
#define SACFG_PERIPHSPPPCEXP2__RES12_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__RES12_POS)
#define SACFG_PERIPHSPPPCEXP2__RES12_CLEAR                                          (~SACFG_PERIPHSPPPCEXP2__RES12_MASK)

/* Field PERIPHSPPPCEXP213 definitions */
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP213_POS                                13
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP213_WIDTH                              1
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP213_MASK                               (0x1 << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP213_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP213_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP213_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP213_CLEAR                              (~SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP213_MASK)

/* Field RES14 definitions */
#define SACFG_PERIPHSPPPCEXP2__RES14_POS                                            14
#define SACFG_PERIPHSPPPCEXP2__RES14_WIDTH                                          1
#define SACFG_PERIPHSPPPCEXP2__RES14_MASK                                           (0x1 << SACFG_PERIPHSPPPCEXP2__RES14_POS)
#define SACFG_PERIPHSPPPCEXP2__RES14_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__RES14_POS)
#define SACFG_PERIPHSPPPCEXP2__RES14_CLEAR                                          (~SACFG_PERIPHSPPPCEXP2__RES14_MASK)

/* Field PERIPHSPPPCEXP215 definitions */
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP215_POS                                15
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP215_WIDTH                              1
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP215_MASK                               (0x1 << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP215_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP215_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP215_POS)
#define SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP215_CLEAR                              (~SACFG_PERIPHSPPPCEXP2__PERIPHSPPPCEXP215_MASK)

/* Field RES16 definitions */
#define SACFG_PERIPHSPPPCEXP2__RES16_POS                                            16
#define SACFG_PERIPHSPPPCEXP2__RES16_WIDTH                                          16
#define SACFG_PERIPHSPPPCEXP2__RES16_MASK                                           (0xffff << SACFG_PERIPHSPPPCEXP2__RES16_POS)
#define SACFG_PERIPHSPPPCEXP2__RES16_SET(x)                                         (((x) & 0xffff ) << SACFG_PERIPHSPPPCEXP2__RES16_POS)
#define SACFG_PERIPHSPPPCEXP2__RES16_CLEAR                                          (~SACFG_PERIPHSPPPCEXP2__RES16_MASK)


/* Register PERIPHSPPPCEXP3 */
#define SACFG_PERIPHSPPPCEXP3_OFFSET                                                0x0CC
#define SACFG_PERIPHSPPPCEXP3_SIZE                                                  32
#define SACFG_PERIPHSPPPCEXP3_RESET                                                 0x0

/* Fields for register PERIPHSPPPCEXP3 */

/* Field PERIPHSPPPCEXP30 definitions */
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP30_POS                                 0
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP30_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP30_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP30_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP30_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP30_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP30_CLEAR                               (~SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP30_MASK)

/* Field RES1 definitions */
#define SACFG_PERIPHSPPPCEXP3__RES1_POS                                             1
#define SACFG_PERIPHSPPPCEXP3__RES1_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP3__RES1_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP3__RES1_POS)
#define SACFG_PERIPHSPPPCEXP3__RES1_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__RES1_POS)
#define SACFG_PERIPHSPPPCEXP3__RES1_CLEAR                                           (~SACFG_PERIPHSPPPCEXP3__RES1_MASK)

/* Field PERIPHSPPPCEXP32 definitions */
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP32_POS                                 2
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP32_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP32_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP32_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP32_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP32_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP32_CLEAR                               (~SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP32_MASK)

/* Field RES3 definitions */
#define SACFG_PERIPHSPPPCEXP3__RES3_POS                                             3
#define SACFG_PERIPHSPPPCEXP3__RES3_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP3__RES3_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP3__RES3_POS)
#define SACFG_PERIPHSPPPCEXP3__RES3_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__RES3_POS)
#define SACFG_PERIPHSPPPCEXP3__RES3_CLEAR                                           (~SACFG_PERIPHSPPPCEXP3__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_PERIPHSPPPCEXP3__RES4_POS                                             4
#define SACFG_PERIPHSPPPCEXP3__RES4_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP3__RES4_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP3__RES4_POS)
#define SACFG_PERIPHSPPPCEXP3__RES4_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__RES4_POS)
#define SACFG_PERIPHSPPPCEXP3__RES4_CLEAR                                           (~SACFG_PERIPHSPPPCEXP3__RES4_MASK)

/* Field PERIPHSPPPCEXP35 definitions */
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP35_POS                                 5
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP35_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP35_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP35_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP35_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP35_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP35_CLEAR                               (~SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP35_MASK)

/* Field RES6 definitions */
#define SACFG_PERIPHSPPPCEXP3__RES6_POS                                             6
#define SACFG_PERIPHSPPPCEXP3__RES6_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP3__RES6_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP3__RES6_POS)
#define SACFG_PERIPHSPPPCEXP3__RES6_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__RES6_POS)
#define SACFG_PERIPHSPPPCEXP3__RES6_CLEAR                                           (~SACFG_PERIPHSPPPCEXP3__RES6_MASK)

/* Field PERIPHSPPPCEXP37 definitions */
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP37_POS                                 7
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP37_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP37_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP37_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP37_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP37_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP37_CLEAR                               (~SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP37_MASK)

/* Field PERIPHSPPPCEXP38 definitions */
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP38_POS                                 8
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP38_WIDTH                               1
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP38_MASK                                (0x1 << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP38_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP38_SET(x)                              (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP38_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP38_CLEAR                               (~SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP38_MASK)

/* Field RES9 definitions */
#define SACFG_PERIPHSPPPCEXP3__RES9_POS                                             9
#define SACFG_PERIPHSPPPCEXP3__RES9_WIDTH                                           1
#define SACFG_PERIPHSPPPCEXP3__RES9_MASK                                            (0x1 << SACFG_PERIPHSPPPCEXP3__RES9_POS)
#define SACFG_PERIPHSPPPCEXP3__RES9_SET(x)                                          (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__RES9_POS)
#define SACFG_PERIPHSPPPCEXP3__RES9_CLEAR                                           (~SACFG_PERIPHSPPPCEXP3__RES9_MASK)

/* Field PERIPHSPPPCEXP310 definitions */
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP310_POS                                10
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP310_WIDTH                              1
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP310_MASK                               (0x1 << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP310_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP310_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP310_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP310_CLEAR                              (~SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP310_MASK)

/* Field RES11 definitions */
#define SACFG_PERIPHSPPPCEXP3__RES11_POS                                            11
#define SACFG_PERIPHSPPPCEXP3__RES11_WIDTH                                          1
#define SACFG_PERIPHSPPPCEXP3__RES11_MASK                                           (0x1 << SACFG_PERIPHSPPPCEXP3__RES11_POS)
#define SACFG_PERIPHSPPPCEXP3__RES11_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__RES11_POS)
#define SACFG_PERIPHSPPPCEXP3__RES11_CLEAR                                          (~SACFG_PERIPHSPPPCEXP3__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_PERIPHSPPPCEXP3__RES12_POS                                            12
#define SACFG_PERIPHSPPPCEXP3__RES12_WIDTH                                          1
#define SACFG_PERIPHSPPPCEXP3__RES12_MASK                                           (0x1 << SACFG_PERIPHSPPPCEXP3__RES12_POS)
#define SACFG_PERIPHSPPPCEXP3__RES12_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__RES12_POS)
#define SACFG_PERIPHSPPPCEXP3__RES12_CLEAR                                          (~SACFG_PERIPHSPPPCEXP3__RES12_MASK)

/* Field PERIPHSPPPCEXP313 definitions */
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP313_POS                                13
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP313_WIDTH                              1
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP313_MASK                               (0x1 << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP313_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP313_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP313_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP313_CLEAR                              (~SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP313_MASK)

/* Field RES14 definitions */
#define SACFG_PERIPHSPPPCEXP3__RES14_POS                                            14
#define SACFG_PERIPHSPPPCEXP3__RES14_WIDTH                                          1
#define SACFG_PERIPHSPPPCEXP3__RES14_MASK                                           (0x1 << SACFG_PERIPHSPPPCEXP3__RES14_POS)
#define SACFG_PERIPHSPPPCEXP3__RES14_SET(x)                                         (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__RES14_POS)
#define SACFG_PERIPHSPPPCEXP3__RES14_CLEAR                                          (~SACFG_PERIPHSPPPCEXP3__RES14_MASK)

/* Field PERIPHSPPPCEXP315 definitions */
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP315_POS                                15
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP315_WIDTH                              1
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP315_MASK                               (0x1 << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP315_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP315_SET(x)                             (((x) & 0x1 ) << SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP315_POS)
#define SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP315_CLEAR                              (~SACFG_PERIPHSPPPCEXP3__PERIPHSPPPCEXP315_MASK)

/* Field RES16 definitions */
#define SACFG_PERIPHSPPPCEXP3__RES16_POS                                            16
#define SACFG_PERIPHSPPPCEXP3__RES16_WIDTH                                          16
#define SACFG_PERIPHSPPPCEXP3__RES16_MASK                                           (0xffff << SACFG_PERIPHSPPPCEXP3__RES16_POS)
#define SACFG_PERIPHSPPPCEXP3__RES16_SET(x)                                         (((x) & 0xffff ) << SACFG_PERIPHSPPPCEXP3__RES16_POS)
#define SACFG_PERIPHSPPPCEXP3__RES16_CLEAR                                          (~SACFG_PERIPHSPPPCEXP3__RES16_MASK)


/* Register NSMSCEXP */
#define SACFG_NSMSCEXP_OFFSET                                                       0x0D0
#define SACFG_NSMSCEXP_SIZE                                                         32
#define SACFG_NSMSCEXP_RESET                                                        0xffff

/* Fields for register NSMSCEXP */

/* Field NS_MSCEXP0 definitions */
#define SACFG_NSMSCEXP__NS_MSCEXP0_POS                                              0
#define SACFG_NSMSCEXP__NS_MSCEXP0_WIDTH                                            1
#define SACFG_NSMSCEXP__NS_MSCEXP0_MASK                                             (0x1 << SACFG_NSMSCEXP__NS_MSCEXP0_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP0_SET(x)                                           (((x) & 0x1 ) << SACFG_NSMSCEXP__NS_MSCEXP0_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP0_CLEAR                                            (~SACFG_NSMSCEXP__NS_MSCEXP0_MASK)

/* Field RES1 definitions */
#define SACFG_NSMSCEXP__RES1_POS                                                    1
#define SACFG_NSMSCEXP__RES1_WIDTH                                                  1
#define SACFG_NSMSCEXP__RES1_MASK                                                   (0x1 << SACFG_NSMSCEXP__RES1_POS)
#define SACFG_NSMSCEXP__RES1_SET(x)                                                 (((x) & 0x1 ) << SACFG_NSMSCEXP__RES1_POS)
#define SACFG_NSMSCEXP__RES1_CLEAR                                                  (~SACFG_NSMSCEXP__RES1_MASK)

/* Field NS_MSCEXP2 definitions */
#define SACFG_NSMSCEXP__NS_MSCEXP2_POS                                              2
#define SACFG_NSMSCEXP__NS_MSCEXP2_WIDTH                                            1
#define SACFG_NSMSCEXP__NS_MSCEXP2_MASK                                             (0x1 << SACFG_NSMSCEXP__NS_MSCEXP2_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP2_SET(x)                                           (((x) & 0x1 ) << SACFG_NSMSCEXP__NS_MSCEXP2_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP2_CLEAR                                            (~SACFG_NSMSCEXP__NS_MSCEXP2_MASK)

/* Field RES3 definitions */
#define SACFG_NSMSCEXP__RES3_POS                                                    3
#define SACFG_NSMSCEXP__RES3_WIDTH                                                  1
#define SACFG_NSMSCEXP__RES3_MASK                                                   (0x1 << SACFG_NSMSCEXP__RES3_POS)
#define SACFG_NSMSCEXP__RES3_SET(x)                                                 (((x) & 0x1 ) << SACFG_NSMSCEXP__RES3_POS)
#define SACFG_NSMSCEXP__RES3_CLEAR                                                  (~SACFG_NSMSCEXP__RES3_MASK)

/* Field RES4 definitions */
#define SACFG_NSMSCEXP__RES4_POS                                                    4
#define SACFG_NSMSCEXP__RES4_WIDTH                                                  1
#define SACFG_NSMSCEXP__RES4_MASK                                                   (0x1 << SACFG_NSMSCEXP__RES4_POS)
#define SACFG_NSMSCEXP__RES4_SET(x)                                                 (((x) & 0x1 ) << SACFG_NSMSCEXP__RES4_POS)
#define SACFG_NSMSCEXP__RES4_CLEAR                                                  (~SACFG_NSMSCEXP__RES4_MASK)

/* Field NS_MSCEXP5 definitions */
#define SACFG_NSMSCEXP__NS_MSCEXP5_POS                                              5
#define SACFG_NSMSCEXP__NS_MSCEXP5_WIDTH                                            1
#define SACFG_NSMSCEXP__NS_MSCEXP5_MASK                                             (0x1 << SACFG_NSMSCEXP__NS_MSCEXP5_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP5_SET(x)                                           (((x) & 0x1 ) << SACFG_NSMSCEXP__NS_MSCEXP5_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP5_CLEAR                                            (~SACFG_NSMSCEXP__NS_MSCEXP5_MASK)

/* Field RES6 definitions */
#define SACFG_NSMSCEXP__RES6_POS                                                    6
#define SACFG_NSMSCEXP__RES6_WIDTH                                                  1
#define SACFG_NSMSCEXP__RES6_MASK                                                   (0x1 << SACFG_NSMSCEXP__RES6_POS)
#define SACFG_NSMSCEXP__RES6_SET(x)                                                 (((x) & 0x1 ) << SACFG_NSMSCEXP__RES6_POS)
#define SACFG_NSMSCEXP__RES6_CLEAR                                                  (~SACFG_NSMSCEXP__RES6_MASK)

/* Field NS_MSCEXP7 definitions */
#define SACFG_NSMSCEXP__NS_MSCEXP7_POS                                              7
#define SACFG_NSMSCEXP__NS_MSCEXP7_WIDTH                                            1
#define SACFG_NSMSCEXP__NS_MSCEXP7_MASK                                             (0x1 << SACFG_NSMSCEXP__NS_MSCEXP7_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP7_SET(x)                                           (((x) & 0x1 ) << SACFG_NSMSCEXP__NS_MSCEXP7_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP7_CLEAR                                            (~SACFG_NSMSCEXP__NS_MSCEXP7_MASK)

/* Field NS_MSCEXP8 definitions */
#define SACFG_NSMSCEXP__NS_MSCEXP8_POS                                              8
#define SACFG_NSMSCEXP__NS_MSCEXP8_WIDTH                                            1
#define SACFG_NSMSCEXP__NS_MSCEXP8_MASK                                             (0x1 << SACFG_NSMSCEXP__NS_MSCEXP8_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP8_SET(x)                                           (((x) & 0x1 ) << SACFG_NSMSCEXP__NS_MSCEXP8_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP8_CLEAR                                            (~SACFG_NSMSCEXP__NS_MSCEXP8_MASK)

/* Field RES9 definitions */
#define SACFG_NSMSCEXP__RES9_POS                                                    9
#define SACFG_NSMSCEXP__RES9_WIDTH                                                  1
#define SACFG_NSMSCEXP__RES9_MASK                                                   (0x1 << SACFG_NSMSCEXP__RES9_POS)
#define SACFG_NSMSCEXP__RES9_SET(x)                                                 (((x) & 0x1 ) << SACFG_NSMSCEXP__RES9_POS)
#define SACFG_NSMSCEXP__RES9_CLEAR                                                  (~SACFG_NSMSCEXP__RES9_MASK)

/* Field NS_MSCEXP10 definitions */
#define SACFG_NSMSCEXP__NS_MSCEXP10_POS                                             10
#define SACFG_NSMSCEXP__NS_MSCEXP10_WIDTH                                           1
#define SACFG_NSMSCEXP__NS_MSCEXP10_MASK                                            (0x1 << SACFG_NSMSCEXP__NS_MSCEXP10_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP10_SET(x)                                          (((x) & 0x1 ) << SACFG_NSMSCEXP__NS_MSCEXP10_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP10_CLEAR                                           (~SACFG_NSMSCEXP__NS_MSCEXP10_MASK)

/* Field RES11 definitions */
#define SACFG_NSMSCEXP__RES11_POS                                                   11
#define SACFG_NSMSCEXP__RES11_WIDTH                                                 1
#define SACFG_NSMSCEXP__RES11_MASK                                                  (0x1 << SACFG_NSMSCEXP__RES11_POS)
#define SACFG_NSMSCEXP__RES11_SET(x)                                                (((x) & 0x1 ) << SACFG_NSMSCEXP__RES11_POS)
#define SACFG_NSMSCEXP__RES11_CLEAR                                                 (~SACFG_NSMSCEXP__RES11_MASK)

/* Field RES12 definitions */
#define SACFG_NSMSCEXP__RES12_POS                                                   12
#define SACFG_NSMSCEXP__RES12_WIDTH                                                 1
#define SACFG_NSMSCEXP__RES12_MASK                                                  (0x1 << SACFG_NSMSCEXP__RES12_POS)
#define SACFG_NSMSCEXP__RES12_SET(x)                                                (((x) & 0x1 ) << SACFG_NSMSCEXP__RES12_POS)
#define SACFG_NSMSCEXP__RES12_CLEAR                                                 (~SACFG_NSMSCEXP__RES12_MASK)

/* Field NS_MSCEXP13 definitions */
#define SACFG_NSMSCEXP__NS_MSCEXP13_POS                                             13
#define SACFG_NSMSCEXP__NS_MSCEXP13_WIDTH                                           1
#define SACFG_NSMSCEXP__NS_MSCEXP13_MASK                                            (0x1 << SACFG_NSMSCEXP__NS_MSCEXP13_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP13_SET(x)                                          (((x) & 0x1 ) << SACFG_NSMSCEXP__NS_MSCEXP13_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP13_CLEAR                                           (~SACFG_NSMSCEXP__NS_MSCEXP13_MASK)

/* Field RES14 definitions */
#define SACFG_NSMSCEXP__RES14_POS                                                   14
#define SACFG_NSMSCEXP__RES14_WIDTH                                                 1
#define SACFG_NSMSCEXP__RES14_MASK                                                  (0x1 << SACFG_NSMSCEXP__RES14_POS)
#define SACFG_NSMSCEXP__RES14_SET(x)                                                (((x) & 0x1 ) << SACFG_NSMSCEXP__RES14_POS)
#define SACFG_NSMSCEXP__RES14_CLEAR                                                 (~SACFG_NSMSCEXP__RES14_MASK)

/* Field NS_MSCEXP15 definitions */
#define SACFG_NSMSCEXP__NS_MSCEXP15_POS                                             15
#define SACFG_NSMSCEXP__NS_MSCEXP15_WIDTH                                           1
#define SACFG_NSMSCEXP__NS_MSCEXP15_MASK                                            (0x1 << SACFG_NSMSCEXP__NS_MSCEXP15_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP15_SET(x)                                          (((x) & 0x1 ) << SACFG_NSMSCEXP__NS_MSCEXP15_POS)
#define SACFG_NSMSCEXP__NS_MSCEXP15_CLEAR                                           (~SACFG_NSMSCEXP__NS_MSCEXP15_MASK)

/* Field RES16 definitions */
#define SACFG_NSMSCEXP__RES16_POS                                                   16
#define SACFG_NSMSCEXP__RES16_WIDTH                                                 16
#define SACFG_NSMSCEXP__RES16_MASK                                                  (0xffff << SACFG_NSMSCEXP__RES16_POS)
#define SACFG_NSMSCEXP__RES16_SET(x)                                                (((x) & 0xffff ) << SACFG_NSMSCEXP__RES16_POS)
#define SACFG_NSMSCEXP__RES16_CLEAR                                                 (~SACFG_NSMSCEXP__RES16_MASK)


/* Register PIDR4 */
#define SACFG_PIDR4_OFFSET                                                          0xFD0
#define SACFG_PIDR4_SIZE                                                            32
#define SACFG_PIDR4_RESET                                                           0x4

/* Fields for register PIDR4 */

/* Field DES_2 definitions */
#define SACFG_PIDR4__DES_2_POS                                                      0
#define SACFG_PIDR4__DES_2_WIDTH                                                    4
#define SACFG_PIDR4__DES_2_MASK                                                     (0xf << SACFG_PIDR4__DES_2_POS)
#define SACFG_PIDR4__DES_2_SET(x)                                                   (((x) & 0xf ) << SACFG_PIDR4__DES_2_POS)
#define SACFG_PIDR4__DES_2_CLEAR                                                    (~SACFG_PIDR4__DES_2_MASK)

/* Field SIZE definitions */
#define SACFG_PIDR4__SIZE_POS                                                       4
#define SACFG_PIDR4__SIZE_WIDTH                                                     4
#define SACFG_PIDR4__SIZE_MASK                                                      (0xf << SACFG_PIDR4__SIZE_POS)
#define SACFG_PIDR4__SIZE_SET(x)                                                    (((x) & 0xf ) << SACFG_PIDR4__SIZE_POS)
#define SACFG_PIDR4__SIZE_CLEAR                                                     (~SACFG_PIDR4__SIZE_MASK)

/* Field RES0 definitions */
#define SACFG_PIDR4__RES0_POS                                                       8
#define SACFG_PIDR4__RES0_WIDTH                                                     24
#define SACFG_PIDR4__RES0_MASK                                                      (0xffffff << SACFG_PIDR4__RES0_POS)
#define SACFG_PIDR4__RES0_SET(x)                                                    (((x) & 0xffffff ) << SACFG_PIDR4__RES0_POS)
#define SACFG_PIDR4__RES0_CLEAR                                                     (~SACFG_PIDR4__RES0_MASK)


/* Register PIDR0 */
#define SACFG_PIDR0_OFFSET                                                          0xFE0
#define SACFG_PIDR0_SIZE                                                            32
#define SACFG_PIDR0_RESET                                                           0x52

/* Fields for register PIDR0 */

/* Field PART_0 definitions */
#define SACFG_PIDR0__PART_0_POS                                                     0
#define SACFG_PIDR0__PART_0_WIDTH                                                   8
#define SACFG_PIDR0__PART_0_MASK                                                    (0xff << SACFG_PIDR0__PART_0_POS)
#define SACFG_PIDR0__PART_0_SET(x)                                                  (((x) & 0xff ) << SACFG_PIDR0__PART_0_POS)
#define SACFG_PIDR0__PART_0_CLEAR                                                   (~SACFG_PIDR0__PART_0_MASK)

/* Field RES0 definitions */
#define SACFG_PIDR0__RES0_POS                                                       8
#define SACFG_PIDR0__RES0_WIDTH                                                     24
#define SACFG_PIDR0__RES0_MASK                                                      (0xffffff << SACFG_PIDR0__RES0_POS)
#define SACFG_PIDR0__RES0_SET(x)                                                    (((x) & 0xffffff ) << SACFG_PIDR0__RES0_POS)
#define SACFG_PIDR0__RES0_CLEAR                                                     (~SACFG_PIDR0__RES0_MASK)


/* Register PIDR1 */
#define SACFG_PIDR1_OFFSET                                                          0xFE4
#define SACFG_PIDR1_SIZE                                                            32
#define SACFG_PIDR1_RESET                                                           0xb8

/* Fields for register PIDR1 */

/* Field PART_1 definitions */
#define SACFG_PIDR1__PART_1_POS                                                     0
#define SACFG_PIDR1__PART_1_WIDTH                                                   4
#define SACFG_PIDR1__PART_1_MASK                                                    (0xf << SACFG_PIDR1__PART_1_POS)
#define SACFG_PIDR1__PART_1_SET(x)                                                  (((x) & 0xf ) << SACFG_PIDR1__PART_1_POS)
#define SACFG_PIDR1__PART_1_CLEAR                                                   (~SACFG_PIDR1__PART_1_MASK)

/* Field DES_0 definitions */
#define SACFG_PIDR1__DES_0_POS                                                      4
#define SACFG_PIDR1__DES_0_WIDTH                                                    4
#define SACFG_PIDR1__DES_0_MASK                                                     (0xf << SACFG_PIDR1__DES_0_POS)
#define SACFG_PIDR1__DES_0_SET(x)                                                   (((x) & 0xf ) << SACFG_PIDR1__DES_0_POS)
#define SACFG_PIDR1__DES_0_CLEAR                                                    (~SACFG_PIDR1__DES_0_MASK)

/* Field RES0 definitions */
#define SACFG_PIDR1__RES0_POS                                                       8
#define SACFG_PIDR1__RES0_WIDTH                                                     24
#define SACFG_PIDR1__RES0_MASK                                                      (0xffffff << SACFG_PIDR1__RES0_POS)
#define SACFG_PIDR1__RES0_SET(x)                                                    (((x) & 0xffffff ) << SACFG_PIDR1__RES0_POS)
#define SACFG_PIDR1__RES0_CLEAR                                                     (~SACFG_PIDR1__RES0_MASK)


/* Register PIDR2 */
#define SACFG_PIDR2_OFFSET                                                          0xFE8
#define SACFG_PIDR2_SIZE                                                            32
#define SACFG_PIDR2_RESET                                                           0x2b

/* Fields for register PIDR2 */

/* Field DES_1 definitions */
#define SACFG_PIDR2__DES_1_POS                                                      0
#define SACFG_PIDR2__DES_1_WIDTH                                                    3
#define SACFG_PIDR2__DES_1_MASK                                                     (0x7 << SACFG_PIDR2__DES_1_POS)
#define SACFG_PIDR2__DES_1_SET(x)                                                   (((x) & 0x7 ) << SACFG_PIDR2__DES_1_POS)
#define SACFG_PIDR2__DES_1_CLEAR                                                    (~SACFG_PIDR2__DES_1_MASK)

/* Field JEDEC definitions */
#define SACFG_PIDR2__JEDEC_POS                                                      3
#define SACFG_PIDR2__JEDEC_WIDTH                                                    1
#define SACFG_PIDR2__JEDEC_MASK                                                     (0x1 << SACFG_PIDR2__JEDEC_POS)
#define SACFG_PIDR2__JEDEC_SET(x)                                                   (((x) & 0x1 ) << SACFG_PIDR2__JEDEC_POS)
#define SACFG_PIDR2__JEDEC_CLEAR                                                    (~SACFG_PIDR2__JEDEC_MASK)

/* Field REVISION definitions */
#define SACFG_PIDR2__REVISION_POS                                                   4
#define SACFG_PIDR2__REVISION_WIDTH                                                 4
#define SACFG_PIDR2__REVISION_MASK                                                  (0xf << SACFG_PIDR2__REVISION_POS)
#define SACFG_PIDR2__REVISION_SET(x)                                                (((x) & 0xf ) << SACFG_PIDR2__REVISION_POS)
#define SACFG_PIDR2__REVISION_CLEAR                                                 (~SACFG_PIDR2__REVISION_MASK)

/* Field RES0 definitions */
#define SACFG_PIDR2__RES0_POS                                                       8
#define SACFG_PIDR2__RES0_WIDTH                                                     24
#define SACFG_PIDR2__RES0_MASK                                                      (0xffffff << SACFG_PIDR2__RES0_POS)
#define SACFG_PIDR2__RES0_SET(x)                                                    (((x) & 0xffffff ) << SACFG_PIDR2__RES0_POS)
#define SACFG_PIDR2__RES0_CLEAR                                                     (~SACFG_PIDR2__RES0_MASK)


/* Register PIDR3 */
#define SACFG_PIDR3_OFFSET                                                          0xFEC
#define SACFG_PIDR3_SIZE                                                            32
#define SACFG_PIDR3_RESET                                                           0x0

/* Fields for register PIDR3 */

/* Field CMOD definitions */
#define SACFG_PIDR3__CMOD_POS                                                       0
#define SACFG_PIDR3__CMOD_WIDTH                                                     4
#define SACFG_PIDR3__CMOD_MASK                                                      (0xf << SACFG_PIDR3__CMOD_POS)
#define SACFG_PIDR3__CMOD_SET(x)                                                    (((x) & 0xf ) << SACFG_PIDR3__CMOD_POS)
#define SACFG_PIDR3__CMOD_CLEAR                                                     (~SACFG_PIDR3__CMOD_MASK)

/* Field REVAND definitions */
#define SACFG_PIDR3__REVAND_POS                                                     4
#define SACFG_PIDR3__REVAND_WIDTH                                                   4
#define SACFG_PIDR3__REVAND_MASK                                                    (0xf << SACFG_PIDR3__REVAND_POS)
#define SACFG_PIDR3__REVAND_SET(x)                                                  (((x) & 0xf ) << SACFG_PIDR3__REVAND_POS)
#define SACFG_PIDR3__REVAND_CLEAR                                                   (~SACFG_PIDR3__REVAND_MASK)

/* Field RES0 definitions */
#define SACFG_PIDR3__RES0_POS                                                       8
#define SACFG_PIDR3__RES0_WIDTH                                                     24
#define SACFG_PIDR3__RES0_MASK                                                      (0xffffff << SACFG_PIDR3__RES0_POS)
#define SACFG_PIDR3__RES0_SET(x)                                                    (((x) & 0xffffff ) << SACFG_PIDR3__RES0_POS)
#define SACFG_PIDR3__RES0_CLEAR                                                     (~SACFG_PIDR3__RES0_MASK)


/* Register CIDR0 */
#define SACFG_CIDR0_OFFSET                                                          0xFF0
#define SACFG_CIDR0_SIZE                                                            32
#define SACFG_CIDR0_RESET                                                           0xd

/* Fields for register CIDR0 */

/* Field PRMBL_0 definitions */
#define SACFG_CIDR0__PRMBL_0_POS                                                    0
#define SACFG_CIDR0__PRMBL_0_WIDTH                                                  8
#define SACFG_CIDR0__PRMBL_0_MASK                                                   (0xff << SACFG_CIDR0__PRMBL_0_POS)
#define SACFG_CIDR0__PRMBL_0_SET(x)                                                 (((x) & 0xff ) << SACFG_CIDR0__PRMBL_0_POS)
#define SACFG_CIDR0__PRMBL_0_CLEAR                                                  (~SACFG_CIDR0__PRMBL_0_MASK)

/* Field RES0 definitions */
#define SACFG_CIDR0__RES0_POS                                                       8
#define SACFG_CIDR0__RES0_WIDTH                                                     24
#define SACFG_CIDR0__RES0_MASK                                                      (0xffffff << SACFG_CIDR0__RES0_POS)
#define SACFG_CIDR0__RES0_SET(x)                                                    (((x) & 0xffffff ) << SACFG_CIDR0__RES0_POS)
#define SACFG_CIDR0__RES0_CLEAR                                                     (~SACFG_CIDR0__RES0_MASK)


/* Register CIDR1 */
#define SACFG_CIDR1_OFFSET                                                          0xFF4
#define SACFG_CIDR1_SIZE                                                            32
#define SACFG_CIDR1_RESET                                                           0xf0

/* Fields for register CIDR1 */

/* Field PRMBL_1 definitions */
#define SACFG_CIDR1__PRMBL_1_POS                                                    0
#define SACFG_CIDR1__PRMBL_1_WIDTH                                                  4
#define SACFG_CIDR1__PRMBL_1_MASK                                                   (0xf << SACFG_CIDR1__PRMBL_1_POS)
#define SACFG_CIDR1__PRMBL_1_SET(x)                                                 (((x) & 0xf ) << SACFG_CIDR1__PRMBL_1_POS)
#define SACFG_CIDR1__PRMBL_1_CLEAR                                                  (~SACFG_CIDR1__PRMBL_1_MASK)

/* Field CLASS definitions */
#define SACFG_CIDR1__CLASS_POS                                                      4
#define SACFG_CIDR1__CLASS_WIDTH                                                    4
#define SACFG_CIDR1__CLASS_MASK                                                     (0xf << SACFG_CIDR1__CLASS_POS)
#define SACFG_CIDR1__CLASS_SET(x)                                                   (((x) & 0xf ) << SACFG_CIDR1__CLASS_POS)
#define SACFG_CIDR1__CLASS_CLEAR                                                    (~SACFG_CIDR1__CLASS_MASK)

/* Field RES0 definitions */
#define SACFG_CIDR1__RES0_POS                                                       8
#define SACFG_CIDR1__RES0_WIDTH                                                     24
#define SACFG_CIDR1__RES0_MASK                                                      (0xffffff << SACFG_CIDR1__RES0_POS)
#define SACFG_CIDR1__RES0_SET(x)                                                    (((x) & 0xffffff ) << SACFG_CIDR1__RES0_POS)
#define SACFG_CIDR1__RES0_CLEAR                                                     (~SACFG_CIDR1__RES0_MASK)


/* Register CIDR2 */
#define SACFG_CIDR2_OFFSET                                                          0xFF8
#define SACFG_CIDR2_SIZE                                                            32
#define SACFG_CIDR2_RESET                                                           0x5

/* Fields for register CIDR2 */

/* Field PRMBL_2 definitions */
#define SACFG_CIDR2__PRMBL_2_POS                                                    0
#define SACFG_CIDR2__PRMBL_2_WIDTH                                                  8
#define SACFG_CIDR2__PRMBL_2_MASK                                                   (0xff << SACFG_CIDR2__PRMBL_2_POS)
#define SACFG_CIDR2__PRMBL_2_SET(x)                                                 (((x) & 0xff ) << SACFG_CIDR2__PRMBL_2_POS)
#define SACFG_CIDR2__PRMBL_2_CLEAR                                                  (~SACFG_CIDR2__PRMBL_2_MASK)

/* Field RES0 definitions */
#define SACFG_CIDR2__RES0_POS                                                       8
#define SACFG_CIDR2__RES0_WIDTH                                                     24
#define SACFG_CIDR2__RES0_MASK                                                      (0xffffff << SACFG_CIDR2__RES0_POS)
#define SACFG_CIDR2__RES0_SET(x)                                                    (((x) & 0xffffff ) << SACFG_CIDR2__RES0_POS)
#define SACFG_CIDR2__RES0_CLEAR                                                     (~SACFG_CIDR2__RES0_MASK)


/* Register CIDR3 */
#define SACFG_CIDR3_OFFSET                                                          0xFFC
#define SACFG_CIDR3_SIZE                                                            32
#define SACFG_CIDR3_RESET                                                           0xb1

/* Fields for register CIDR3 */

/* Field PRMBL_3 definitions */
#define SACFG_CIDR3__PRMBL_3_POS                                                    0
#define SACFG_CIDR3__PRMBL_3_WIDTH                                                  8
#define SACFG_CIDR3__PRMBL_3_MASK                                                   (0xff << SACFG_CIDR3__PRMBL_3_POS)
#define SACFG_CIDR3__PRMBL_3_SET(x)                                                 (((x) & 0xff ) << SACFG_CIDR3__PRMBL_3_POS)
#define SACFG_CIDR3__PRMBL_3_CLEAR                                                  (~SACFG_CIDR3__PRMBL_3_MASK)

/* Field RES0 definitions */
#define SACFG_CIDR3__RES0_POS                                                       8
#define SACFG_CIDR3__RES0_WIDTH                                                     24
#define SACFG_CIDR3__RES0_MASK                                                      (0xffffff << SACFG_CIDR3__RES0_POS)
#define SACFG_CIDR3__RES0_SET(x)                                                    (((x) & 0xffffff ) << SACFG_CIDR3__RES0_POS)
#define SACFG_CIDR3__RES0_CLEAR                                                     (~SACFG_CIDR3__RES0_MASK)


#ifdef __cplusplus
}
#endif

#endif // _SACFG_REGISTERS_H_
