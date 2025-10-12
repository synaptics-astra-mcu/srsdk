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

#ifndef _DMA0_REGISTERS_H_
#define _DMA0_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define DMA0_S_BASE_ADDRESS                                                         MEMMAP_DMA0_BASE_ADDRESS
#define DMA0_S_END_ADDRESS                                                          MEMMAP_DMA0_END_ADDRESS

#define DMA0_NS_BASE_ADDRESS                                                        MEMMAP_DMA0_NS_BASE_ADDRESS
#define DMA0_NS_END_ADDRESS                                                         MEMMAP_DMA0_NS_END_ADDRESS

#define DMA0_BASE_ADDRESS                                                           DMA0_S_BASE_ADDRESS
#define DMA0_END_ADDRESS                                                            DMA0_S_END_ADDRESS


/* Register SCFG_CHSEC0 */
#define DMA0_SCFG_CHSEC0_OFFSET                                                     0x0
#define DMA0_SCFG_CHSEC0_SIZE                                                       32
#define DMA0_SCFG_CHSEC0_RESET                                                      0x0

/* Fields for register SCFG_CHSEC0 */

/* Field SCFGCHSEC0 definitions */
#define DMA0_SCFG_CHSEC0__SCFGCHSEC0_POS                                            0
#define DMA0_SCFG_CHSEC0__SCFGCHSEC0_WIDTH                                          32
#define DMA0_SCFG_CHSEC0__SCFGCHSEC0_MASK                                           (0xffffffff << DMA0_SCFG_CHSEC0__SCFGCHSEC0_POS)
#define DMA0_SCFG_CHSEC0__SCFGCHSEC0_SET(x)                                         (((x) & 0xffffffff ) << DMA0_SCFG_CHSEC0__SCFGCHSEC0_POS)
#define DMA0_SCFG_CHSEC0__SCFGCHSEC0_CLEAR                                          (~DMA0_SCFG_CHSEC0__SCFGCHSEC0_MASK)


/* Register SCFG_TRIGINSEC0 */
#define DMA0_SCFG_TRIGINSEC0_OFFSET                                                 0x8
#define DMA0_SCFG_TRIGINSEC0_SIZE                                                   32
#define DMA0_SCFG_TRIGINSEC0_RESET                                                  0x0

/* Fields for register SCFG_TRIGINSEC0 */

/* Field SCFGTRIGINSEC0 definitions */
#define DMA0_SCFG_TRIGINSEC0__SCFGTRIGINSEC0_POS                                    0
#define DMA0_SCFG_TRIGINSEC0__SCFGTRIGINSEC0_WIDTH                                  32
#define DMA0_SCFG_TRIGINSEC0__SCFGTRIGINSEC0_MASK                                   (0xffffffff << DMA0_SCFG_TRIGINSEC0__SCFGTRIGINSEC0_POS)
#define DMA0_SCFG_TRIGINSEC0__SCFGTRIGINSEC0_SET(x)                                 (((x) & 0xffffffff ) << DMA0_SCFG_TRIGINSEC0__SCFGTRIGINSEC0_POS)
#define DMA0_SCFG_TRIGINSEC0__SCFGTRIGINSEC0_CLEAR                                  (~DMA0_SCFG_TRIGINSEC0__SCFGTRIGINSEC0_MASK)


/* Register SCFG_CTRL */
#define DMA0_SCFG_CTRL_OFFSET                                                       0x40
#define DMA0_SCFG_CTRL_SIZE                                                         32
#define DMA0_SCFG_CTRL_RESET                                                        0x0

/* Fields for register SCFG_CTRL */

/* Field INTREN_SECACCVIO definitions */
#define DMA0_SCFG_CTRL__INTREN_SECACCVIO_POS                                        0
#define DMA0_SCFG_CTRL__INTREN_SECACCVIO_WIDTH                                      1
#define DMA0_SCFG_CTRL__INTREN_SECACCVIO_MASK                                       (0x1 << DMA0_SCFG_CTRL__INTREN_SECACCVIO_POS)
#define DMA0_SCFG_CTRL__INTREN_SECACCVIO_SET(x)                                     (((x) & 0x1 ) << DMA0_SCFG_CTRL__INTREN_SECACCVIO_POS)
#define DMA0_SCFG_CTRL__INTREN_SECACCVIO_CLEAR                                      (~DMA0_SCFG_CTRL__INTREN_SECACCVIO_MASK)

/* Field RSPTYPE_SECACCVIO definitions */
#define DMA0_SCFG_CTRL__RSPTYPE_SECACCVIO_POS                                       1
#define DMA0_SCFG_CTRL__RSPTYPE_SECACCVIO_WIDTH                                     1
#define DMA0_SCFG_CTRL__RSPTYPE_SECACCVIO_MASK                                      (0x1 << DMA0_SCFG_CTRL__RSPTYPE_SECACCVIO_POS)
#define DMA0_SCFG_CTRL__RSPTYPE_SECACCVIO_SET(x)                                    (((x) & 0x1 ) << DMA0_SCFG_CTRL__RSPTYPE_SECACCVIO_POS)
#define DMA0_SCFG_CTRL__RSPTYPE_SECACCVIO_CLEAR                                     (~DMA0_SCFG_CTRL__RSPTYPE_SECACCVIO_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_SCFG_CTRL__RAZWI_0_POS                                                 2
#define DMA0_SCFG_CTRL__RAZWI_0_WIDTH                                               29
#define DMA0_SCFG_CTRL__RAZWI_0_MASK                                                (0x1fffffff << DMA0_SCFG_CTRL__RAZWI_0_POS)
#define DMA0_SCFG_CTRL__RAZWI_0_SET(x)                                              (((x) & 0x1fffffff ) << DMA0_SCFG_CTRL__RAZWI_0_POS)
#define DMA0_SCFG_CTRL__RAZWI_0_CLEAR                                               (~DMA0_SCFG_CTRL__RAZWI_0_MASK)

/* Field SEC_CFG_LCK definitions */
#define DMA0_SCFG_CTRL__SEC_CFG_LCK_POS                                             31
#define DMA0_SCFG_CTRL__SEC_CFG_LCK_WIDTH                                           1
#define DMA0_SCFG_CTRL__SEC_CFG_LCK_MASK                                            (0x1 << DMA0_SCFG_CTRL__SEC_CFG_LCK_POS)
#define DMA0_SCFG_CTRL__SEC_CFG_LCK_SET(x)                                          (((x) & 0x1 ) << DMA0_SCFG_CTRL__SEC_CFG_LCK_POS)
#define DMA0_SCFG_CTRL__SEC_CFG_LCK_CLEAR                                           (~DMA0_SCFG_CTRL__SEC_CFG_LCK_MASK)


/* Register SCFG_INTRSTATUS */
#define DMA0_SCFG_INTRSTATUS_OFFSET                                                 0x44
#define DMA0_SCFG_INTRSTATUS_SIZE                                                   32
#define DMA0_SCFG_INTRSTATUS_RESET                                                  0x0

/* Fields for register SCFG_INTRSTATUS */

/* Field INTR_SECACCVIO definitions */
#define DMA0_SCFG_INTRSTATUS__INTR_SECACCVIO_POS                                    0
#define DMA0_SCFG_INTRSTATUS__INTR_SECACCVIO_WIDTH                                  1
#define DMA0_SCFG_INTRSTATUS__INTR_SECACCVIO_MASK                                   (0x1 << DMA0_SCFG_INTRSTATUS__INTR_SECACCVIO_POS)
#define DMA0_SCFG_INTRSTATUS__INTR_SECACCVIO_SET(x)                                 (((x) & 0x1 ) << DMA0_SCFG_INTRSTATUS__INTR_SECACCVIO_POS)
#define DMA0_SCFG_INTRSTATUS__INTR_SECACCVIO_CLEAR                                  (~DMA0_SCFG_INTRSTATUS__INTR_SECACCVIO_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_SCFG_INTRSTATUS__RAZWI_0_POS                                           1
#define DMA0_SCFG_INTRSTATUS__RAZWI_0_WIDTH                                         15
#define DMA0_SCFG_INTRSTATUS__RAZWI_0_MASK                                          (0x7fff << DMA0_SCFG_INTRSTATUS__RAZWI_0_POS)
#define DMA0_SCFG_INTRSTATUS__RAZWI_0_SET(x)                                        (((x) & 0x7fff ) << DMA0_SCFG_INTRSTATUS__RAZWI_0_POS)
#define DMA0_SCFG_INTRSTATUS__RAZWI_0_CLEAR                                         (~DMA0_SCFG_INTRSTATUS__RAZWI_0_MASK)

/* Field STAT_SECACCVIO definitions */
#define DMA0_SCFG_INTRSTATUS__STAT_SECACCVIO_POS                                    16
#define DMA0_SCFG_INTRSTATUS__STAT_SECACCVIO_WIDTH                                  1
#define DMA0_SCFG_INTRSTATUS__STAT_SECACCVIO_MASK                                   (0x1 << DMA0_SCFG_INTRSTATUS__STAT_SECACCVIO_POS)
#define DMA0_SCFG_INTRSTATUS__STAT_SECACCVIO_SET(x)                                 (((x) & 0x1 ) << DMA0_SCFG_INTRSTATUS__STAT_SECACCVIO_POS)
#define DMA0_SCFG_INTRSTATUS__STAT_SECACCVIO_CLEAR                                  (~DMA0_SCFG_INTRSTATUS__STAT_SECACCVIO_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_SCFG_INTRSTATUS__RAZWI_1_POS                                           17
#define DMA0_SCFG_INTRSTATUS__RAZWI_1_WIDTH                                         15
#define DMA0_SCFG_INTRSTATUS__RAZWI_1_MASK                                          (0x7fff << DMA0_SCFG_INTRSTATUS__RAZWI_1_POS)
#define DMA0_SCFG_INTRSTATUS__RAZWI_1_SET(x)                                        (((x) & 0x7fff ) << DMA0_SCFG_INTRSTATUS__RAZWI_1_POS)
#define DMA0_SCFG_INTRSTATUS__RAZWI_1_CLEAR                                         (~DMA0_SCFG_INTRSTATUS__RAZWI_1_MASK)


/* Register SEC_CHINTRSTATUS0 */
#define DMA0_SEC_CHINTRSTATUS0_OFFSET                                               0x100
#define DMA0_SEC_CHINTRSTATUS0_SIZE                                                 32
#define DMA0_SEC_CHINTRSTATUS0_RESET                                                0x0

/* Fields for register SEC_CHINTRSTATUS0 */

/* Field CHINTRSTATUS0 definitions */
#define DMA0_SEC_CHINTRSTATUS0__CHINTRSTATUS0_POS                                   0
#define DMA0_SEC_CHINTRSTATUS0__CHINTRSTATUS0_WIDTH                                 32
#define DMA0_SEC_CHINTRSTATUS0__CHINTRSTATUS0_MASK                                  (0xffffffff << DMA0_SEC_CHINTRSTATUS0__CHINTRSTATUS0_POS)
#define DMA0_SEC_CHINTRSTATUS0__CHINTRSTATUS0_SET(x)                                (((x) & 0xffffffff ) << DMA0_SEC_CHINTRSTATUS0__CHINTRSTATUS0_POS)
#define DMA0_SEC_CHINTRSTATUS0__CHINTRSTATUS0_CLEAR                                 (~DMA0_SEC_CHINTRSTATUS0__CHINTRSTATUS0_MASK)


/* Register SEC_STATUS */
#define DMA0_SEC_STATUS_OFFSET                                                      0x108
#define DMA0_SEC_STATUS_SIZE                                                        32
#define DMA0_SEC_STATUS_RESET                                                       0x0

/* Fields for register SEC_STATUS */

/* Field INTR_ANYCHINTR definitions */
#define DMA0_SEC_STATUS__INTR_ANYCHINTR_POS                                         0
#define DMA0_SEC_STATUS__INTR_ANYCHINTR_WIDTH                                       1
#define DMA0_SEC_STATUS__INTR_ANYCHINTR_MASK                                        (0x1 << DMA0_SEC_STATUS__INTR_ANYCHINTR_POS)
#define DMA0_SEC_STATUS__INTR_ANYCHINTR_SET(x)                                      (((x) & 0x1 ) << DMA0_SEC_STATUS__INTR_ANYCHINTR_POS)
#define DMA0_SEC_STATUS__INTR_ANYCHINTR_CLEAR                                       (~DMA0_SEC_STATUS__INTR_ANYCHINTR_MASK)

/* Field INTR_ALLCHIDLE definitions */
#define DMA0_SEC_STATUS__INTR_ALLCHIDLE_POS                                         1
#define DMA0_SEC_STATUS__INTR_ALLCHIDLE_WIDTH                                       1
#define DMA0_SEC_STATUS__INTR_ALLCHIDLE_MASK                                        (0x1 << DMA0_SEC_STATUS__INTR_ALLCHIDLE_POS)
#define DMA0_SEC_STATUS__INTR_ALLCHIDLE_SET(x)                                      (((x) & 0x1 ) << DMA0_SEC_STATUS__INTR_ALLCHIDLE_POS)
#define DMA0_SEC_STATUS__INTR_ALLCHIDLE_CLEAR                                       (~DMA0_SEC_STATUS__INTR_ALLCHIDLE_MASK)

/* Field INTR_ALLCHSTOPPED definitions */
#define DMA0_SEC_STATUS__INTR_ALLCHSTOPPED_POS                                      2
#define DMA0_SEC_STATUS__INTR_ALLCHSTOPPED_WIDTH                                    1
#define DMA0_SEC_STATUS__INTR_ALLCHSTOPPED_MASK                                     (0x1 << DMA0_SEC_STATUS__INTR_ALLCHSTOPPED_POS)
#define DMA0_SEC_STATUS__INTR_ALLCHSTOPPED_SET(x)                                   (((x) & 0x1 ) << DMA0_SEC_STATUS__INTR_ALLCHSTOPPED_POS)
#define DMA0_SEC_STATUS__INTR_ALLCHSTOPPED_CLEAR                                    (~DMA0_SEC_STATUS__INTR_ALLCHSTOPPED_MASK)

/* Field INTR_ALLCHPAUSED definitions */
#define DMA0_SEC_STATUS__INTR_ALLCHPAUSED_POS                                       3
#define DMA0_SEC_STATUS__INTR_ALLCHPAUSED_WIDTH                                     1
#define DMA0_SEC_STATUS__INTR_ALLCHPAUSED_MASK                                      (0x1 << DMA0_SEC_STATUS__INTR_ALLCHPAUSED_POS)
#define DMA0_SEC_STATUS__INTR_ALLCHPAUSED_SET(x)                                    (((x) & 0x1 ) << DMA0_SEC_STATUS__INTR_ALLCHPAUSED_POS)
#define DMA0_SEC_STATUS__INTR_ALLCHPAUSED_CLEAR                                     (~DMA0_SEC_STATUS__INTR_ALLCHPAUSED_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_SEC_STATUS__RAZWI_0_POS                                                4
#define DMA0_SEC_STATUS__RAZWI_0_WIDTH                                              13
#define DMA0_SEC_STATUS__RAZWI_0_MASK                                               (0x1fff << DMA0_SEC_STATUS__RAZWI_0_POS)
#define DMA0_SEC_STATUS__RAZWI_0_SET(x)                                             (((x) & 0x1fff ) << DMA0_SEC_STATUS__RAZWI_0_POS)
#define DMA0_SEC_STATUS__RAZWI_0_CLEAR                                              (~DMA0_SEC_STATUS__RAZWI_0_MASK)

/* Field STAT_ALLCHIDLE definitions */
#define DMA0_SEC_STATUS__STAT_ALLCHIDLE_POS                                         17
#define DMA0_SEC_STATUS__STAT_ALLCHIDLE_WIDTH                                       1
#define DMA0_SEC_STATUS__STAT_ALLCHIDLE_MASK                                        (0x1 << DMA0_SEC_STATUS__STAT_ALLCHIDLE_POS)
#define DMA0_SEC_STATUS__STAT_ALLCHIDLE_SET(x)                                      (((x) & 0x1 ) << DMA0_SEC_STATUS__STAT_ALLCHIDLE_POS)
#define DMA0_SEC_STATUS__STAT_ALLCHIDLE_CLEAR                                       (~DMA0_SEC_STATUS__STAT_ALLCHIDLE_MASK)

/* Field STAT_ALLCHSTOPPED definitions */
#define DMA0_SEC_STATUS__STAT_ALLCHSTOPPED_POS                                      18
#define DMA0_SEC_STATUS__STAT_ALLCHSTOPPED_WIDTH                                    1
#define DMA0_SEC_STATUS__STAT_ALLCHSTOPPED_MASK                                     (0x1 << DMA0_SEC_STATUS__STAT_ALLCHSTOPPED_POS)
#define DMA0_SEC_STATUS__STAT_ALLCHSTOPPED_SET(x)                                   (((x) & 0x1 ) << DMA0_SEC_STATUS__STAT_ALLCHSTOPPED_POS)
#define DMA0_SEC_STATUS__STAT_ALLCHSTOPPED_CLEAR                                    (~DMA0_SEC_STATUS__STAT_ALLCHSTOPPED_MASK)

/* Field STAT_ALLCHPAUSED definitions */
#define DMA0_SEC_STATUS__STAT_ALLCHPAUSED_POS                                       19
#define DMA0_SEC_STATUS__STAT_ALLCHPAUSED_WIDTH                                     1
#define DMA0_SEC_STATUS__STAT_ALLCHPAUSED_MASK                                      (0x1 << DMA0_SEC_STATUS__STAT_ALLCHPAUSED_POS)
#define DMA0_SEC_STATUS__STAT_ALLCHPAUSED_SET(x)                                    (((x) & 0x1 ) << DMA0_SEC_STATUS__STAT_ALLCHPAUSED_POS)
#define DMA0_SEC_STATUS__STAT_ALLCHPAUSED_CLEAR                                     (~DMA0_SEC_STATUS__STAT_ALLCHPAUSED_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_SEC_STATUS__RAZWI_1_POS                                                20
#define DMA0_SEC_STATUS__RAZWI_1_WIDTH                                              12
#define DMA0_SEC_STATUS__RAZWI_1_MASK                                               (0xfff << DMA0_SEC_STATUS__RAZWI_1_POS)
#define DMA0_SEC_STATUS__RAZWI_1_SET(x)                                             (((x) & 0xfff ) << DMA0_SEC_STATUS__RAZWI_1_POS)
#define DMA0_SEC_STATUS__RAZWI_1_CLEAR                                              (~DMA0_SEC_STATUS__RAZWI_1_MASK)


/* Register SEC_CTRL */
#define DMA0_SEC_CTRL_OFFSET                                                        0x10c
#define DMA0_SEC_CTRL_SIZE                                                          32
#define DMA0_SEC_CTRL_RESET                                                         0x0

/* Fields for register SEC_CTRL */

/* Field INTREN_ANYCHINTR definitions */
#define DMA0_SEC_CTRL__INTREN_ANYCHINTR_POS                                         0
#define DMA0_SEC_CTRL__INTREN_ANYCHINTR_WIDTH                                       1
#define DMA0_SEC_CTRL__INTREN_ANYCHINTR_MASK                                        (0x1 << DMA0_SEC_CTRL__INTREN_ANYCHINTR_POS)
#define DMA0_SEC_CTRL__INTREN_ANYCHINTR_SET(x)                                      (((x) & 0x1 ) << DMA0_SEC_CTRL__INTREN_ANYCHINTR_POS)
#define DMA0_SEC_CTRL__INTREN_ANYCHINTR_CLEAR                                       (~DMA0_SEC_CTRL__INTREN_ANYCHINTR_MASK)

/* Field INTREN_ALLCHIDLE definitions */
#define DMA0_SEC_CTRL__INTREN_ALLCHIDLE_POS                                         1
#define DMA0_SEC_CTRL__INTREN_ALLCHIDLE_WIDTH                                       1
#define DMA0_SEC_CTRL__INTREN_ALLCHIDLE_MASK                                        (0x1 << DMA0_SEC_CTRL__INTREN_ALLCHIDLE_POS)
#define DMA0_SEC_CTRL__INTREN_ALLCHIDLE_SET(x)                                      (((x) & 0x1 ) << DMA0_SEC_CTRL__INTREN_ALLCHIDLE_POS)
#define DMA0_SEC_CTRL__INTREN_ALLCHIDLE_CLEAR                                       (~DMA0_SEC_CTRL__INTREN_ALLCHIDLE_MASK)

/* Field INTREN_ALLCHSTOPPED definitions */
#define DMA0_SEC_CTRL__INTREN_ALLCHSTOPPED_POS                                      2
#define DMA0_SEC_CTRL__INTREN_ALLCHSTOPPED_WIDTH                                    1
#define DMA0_SEC_CTRL__INTREN_ALLCHSTOPPED_MASK                                     (0x1 << DMA0_SEC_CTRL__INTREN_ALLCHSTOPPED_POS)
#define DMA0_SEC_CTRL__INTREN_ALLCHSTOPPED_SET(x)                                   (((x) & 0x1 ) << DMA0_SEC_CTRL__INTREN_ALLCHSTOPPED_POS)
#define DMA0_SEC_CTRL__INTREN_ALLCHSTOPPED_CLEAR                                    (~DMA0_SEC_CTRL__INTREN_ALLCHSTOPPED_MASK)

/* Field INTREN_ALLCHPAUSED definitions */
#define DMA0_SEC_CTRL__INTREN_ALLCHPAUSED_POS                                       3
#define DMA0_SEC_CTRL__INTREN_ALLCHPAUSED_WIDTH                                     1
#define DMA0_SEC_CTRL__INTREN_ALLCHPAUSED_MASK                                      (0x1 << DMA0_SEC_CTRL__INTREN_ALLCHPAUSED_POS)
#define DMA0_SEC_CTRL__INTREN_ALLCHPAUSED_SET(x)                                    (((x) & 0x1 ) << DMA0_SEC_CTRL__INTREN_ALLCHPAUSED_POS)
#define DMA0_SEC_CTRL__INTREN_ALLCHPAUSED_CLEAR                                     (~DMA0_SEC_CTRL__INTREN_ALLCHPAUSED_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_SEC_CTRL__RAZWI_0_POS                                                  4
#define DMA0_SEC_CTRL__RAZWI_0_WIDTH                                                4
#define DMA0_SEC_CTRL__RAZWI_0_MASK                                                 (0xf << DMA0_SEC_CTRL__RAZWI_0_POS)
#define DMA0_SEC_CTRL__RAZWI_0_SET(x)                                               (((x) & 0xf ) << DMA0_SEC_CTRL__RAZWI_0_POS)
#define DMA0_SEC_CTRL__RAZWI_0_CLEAR                                                (~DMA0_SEC_CTRL__RAZWI_0_MASK)

/* Field ALLCHSTOP definitions */
#define DMA0_SEC_CTRL__ALLCHSTOP_POS                                                8
#define DMA0_SEC_CTRL__ALLCHSTOP_WIDTH                                              1
#define DMA0_SEC_CTRL__ALLCHSTOP_MASK                                               (0x1 << DMA0_SEC_CTRL__ALLCHSTOP_POS)
#define DMA0_SEC_CTRL__ALLCHSTOP_SET(x)                                             (((x) & 0x1 ) << DMA0_SEC_CTRL__ALLCHSTOP_POS)
#define DMA0_SEC_CTRL__ALLCHSTOP_CLEAR                                              (~DMA0_SEC_CTRL__ALLCHSTOP_MASK)

/* Field ALLCHPAUSE definitions */
#define DMA0_SEC_CTRL__ALLCHPAUSE_POS                                               9
#define DMA0_SEC_CTRL__ALLCHPAUSE_WIDTH                                             1
#define DMA0_SEC_CTRL__ALLCHPAUSE_MASK                                              (0x1 << DMA0_SEC_CTRL__ALLCHPAUSE_POS)
#define DMA0_SEC_CTRL__ALLCHPAUSE_SET(x)                                            (((x) & 0x1 ) << DMA0_SEC_CTRL__ALLCHPAUSE_POS)
#define DMA0_SEC_CTRL__ALLCHPAUSE_CLEAR                                             (~DMA0_SEC_CTRL__ALLCHPAUSE_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_SEC_CTRL__RAZWI_1_POS                                                  10
#define DMA0_SEC_CTRL__RAZWI_1_WIDTH                                                17
#define DMA0_SEC_CTRL__RAZWI_1_MASK                                                 (0x1ffff << DMA0_SEC_CTRL__RAZWI_1_POS)
#define DMA0_SEC_CTRL__RAZWI_1_SET(x)                                               (((x) & 0x1ffff ) << DMA0_SEC_CTRL__RAZWI_1_POS)
#define DMA0_SEC_CTRL__RAZWI_1_CLEAR                                                (~DMA0_SEC_CTRL__RAZWI_1_MASK)

/* Field DBGHALTNSRO definitions */
#define DMA0_SEC_CTRL__DBGHALTNSRO_POS                                              27
#define DMA0_SEC_CTRL__DBGHALTNSRO_WIDTH                                            1
#define DMA0_SEC_CTRL__DBGHALTNSRO_MASK                                             (0x1 << DMA0_SEC_CTRL__DBGHALTNSRO_POS)
#define DMA0_SEC_CTRL__DBGHALTNSRO_SET(x)                                           (((x) & 0x1 ) << DMA0_SEC_CTRL__DBGHALTNSRO_POS)
#define DMA0_SEC_CTRL__DBGHALTNSRO_CLEAR                                            (~DMA0_SEC_CTRL__DBGHALTNSRO_MASK)

/* Field DBGHALTEN definitions */
#define DMA0_SEC_CTRL__DBGHALTEN_POS                                                28
#define DMA0_SEC_CTRL__DBGHALTEN_WIDTH                                              1
#define DMA0_SEC_CTRL__DBGHALTEN_MASK                                               (0x1 << DMA0_SEC_CTRL__DBGHALTEN_POS)
#define DMA0_SEC_CTRL__DBGHALTEN_SET(x)                                             (((x) & 0x1 ) << DMA0_SEC_CTRL__DBGHALTEN_POS)
#define DMA0_SEC_CTRL__DBGHALTEN_CLEAR                                              (~DMA0_SEC_CTRL__DBGHALTEN_MASK)

/* Field IDLERETEN definitions */
#define DMA0_SEC_CTRL__IDLERETEN_POS                                                29
#define DMA0_SEC_CTRL__IDLERETEN_WIDTH                                              1
#define DMA0_SEC_CTRL__IDLERETEN_MASK                                               (0x1 << DMA0_SEC_CTRL__IDLERETEN_POS)
#define DMA0_SEC_CTRL__IDLERETEN_SET(x)                                             (((x) & 0x1 ) << DMA0_SEC_CTRL__IDLERETEN_POS)
#define DMA0_SEC_CTRL__IDLERETEN_CLEAR                                              (~DMA0_SEC_CTRL__IDLERETEN_MASK)

/* Field DISMINPWR definitions */
#define DMA0_SEC_CTRL__DISMINPWR_POS                                                30
#define DMA0_SEC_CTRL__DISMINPWR_WIDTH                                              2
#define DMA0_SEC_CTRL__DISMINPWR_MASK                                               (0x3 << DMA0_SEC_CTRL__DISMINPWR_POS)
#define DMA0_SEC_CTRL__DISMINPWR_SET(x)                                             (((x) & 0x3 ) << DMA0_SEC_CTRL__DISMINPWR_POS)
#define DMA0_SEC_CTRL__DISMINPWR_CLEAR                                              (~DMA0_SEC_CTRL__DISMINPWR_MASK)


/* Register SEC_CHPTR */
#define DMA0_SEC_CHPTR_OFFSET                                                       0x114
#define DMA0_SEC_CHPTR_SIZE                                                         32
#define DMA0_SEC_CHPTR_RESET                                                        0x0

/* Fields for register SEC_CHPTR */

/* Field CHPTR definitions */
#define DMA0_SEC_CHPTR__CHPTR_POS                                                   0
#define DMA0_SEC_CHPTR__CHPTR_WIDTH                                                 6
#define DMA0_SEC_CHPTR__CHPTR_MASK                                                  (0x3f << DMA0_SEC_CHPTR__CHPTR_POS)
#define DMA0_SEC_CHPTR__CHPTR_SET(x)                                                (((x) & 0x3f ) << DMA0_SEC_CHPTR__CHPTR_POS)
#define DMA0_SEC_CHPTR__CHPTR_CLEAR                                                 (~DMA0_SEC_CHPTR__CHPTR_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_SEC_CHPTR__RAZWI_0_POS                                                 6
#define DMA0_SEC_CHPTR__RAZWI_0_WIDTH                                               26
#define DMA0_SEC_CHPTR__RAZWI_0_MASK                                                (0x3ffffff << DMA0_SEC_CHPTR__RAZWI_0_POS)
#define DMA0_SEC_CHPTR__RAZWI_0_SET(x)                                              (((x) & 0x3ffffff ) << DMA0_SEC_CHPTR__RAZWI_0_POS)
#define DMA0_SEC_CHPTR__RAZWI_0_CLEAR                                               (~DMA0_SEC_CHPTR__RAZWI_0_MASK)


/* Register SEC_CHCFG */
#define DMA0_SEC_CHCFG_OFFSET                                                       0x118
#define DMA0_SEC_CHCFG_SIZE                                                         32
#define DMA0_SEC_CHCFG_RESET                                                        0x0

/* Fields for register SEC_CHCFG */

/* Field RAZWI_0 definitions */
#define DMA0_SEC_CHCFG__RAZWI_0_POS                                                 0
#define DMA0_SEC_CHCFG__RAZWI_0_WIDTH                                               17
#define DMA0_SEC_CHCFG__RAZWI_0_MASK                                                (0x1ffff << DMA0_SEC_CHCFG__RAZWI_0_POS)
#define DMA0_SEC_CHCFG__RAZWI_0_SET(x)                                              (((x) & 0x1ffff ) << DMA0_SEC_CHCFG__RAZWI_0_POS)
#define DMA0_SEC_CHCFG__RAZWI_0_CLEAR                                               (~DMA0_SEC_CHCFG__RAZWI_0_MASK)

/* Field CHPRIV definitions */
#define DMA0_SEC_CHCFG__CHPRIV_POS                                                  17
#define DMA0_SEC_CHCFG__CHPRIV_WIDTH                                                1
#define DMA0_SEC_CHCFG__CHPRIV_MASK                                                 (0x1 << DMA0_SEC_CHCFG__CHPRIV_POS)
#define DMA0_SEC_CHCFG__CHPRIV_SET(x)                                               (((x) & 0x1 ) << DMA0_SEC_CHCFG__CHPRIV_POS)
#define DMA0_SEC_CHCFG__CHPRIV_CLEAR                                                (~DMA0_SEC_CHCFG__CHPRIV_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_SEC_CHCFG__RAZWI_1_POS                                                 18
#define DMA0_SEC_CHCFG__RAZWI_1_WIDTH                                               14
#define DMA0_SEC_CHCFG__RAZWI_1_MASK                                                (0x3fff << DMA0_SEC_CHCFG__RAZWI_1_POS)
#define DMA0_SEC_CHCFG__RAZWI_1_SET(x)                                              (((x) & 0x3fff ) << DMA0_SEC_CHCFG__RAZWI_1_POS)
#define DMA0_SEC_CHCFG__RAZWI_1_CLEAR                                               (~DMA0_SEC_CHCFG__RAZWI_1_MASK)


/* Register SEC_STATUSPTR */
#define DMA0_SEC_STATUSPTR_OFFSET                                                   0x1f0
#define DMA0_SEC_STATUSPTR_SIZE                                                     32
#define DMA0_SEC_STATUSPTR_RESET                                                    0x0

/* Fields for register SEC_STATUSPTR */

/* Field SECSTATUSPTR definitions */
#define DMA0_SEC_STATUSPTR__SECSTATUSPTR_POS                                        0
#define DMA0_SEC_STATUSPTR__SECSTATUSPTR_WIDTH                                      4
#define DMA0_SEC_STATUSPTR__SECSTATUSPTR_MASK                                       (0xf << DMA0_SEC_STATUSPTR__SECSTATUSPTR_POS)
#define DMA0_SEC_STATUSPTR__SECSTATUSPTR_SET(x)                                     (((x) & 0xf ) << DMA0_SEC_STATUSPTR__SECSTATUSPTR_POS)
#define DMA0_SEC_STATUSPTR__SECSTATUSPTR_CLEAR                                      (~DMA0_SEC_STATUSPTR__SECSTATUSPTR_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_SEC_STATUSPTR__RAZWI_0_POS                                             4
#define DMA0_SEC_STATUSPTR__RAZWI_0_WIDTH                                           28
#define DMA0_SEC_STATUSPTR__RAZWI_0_MASK                                            (0xfffffff << DMA0_SEC_STATUSPTR__RAZWI_0_POS)
#define DMA0_SEC_STATUSPTR__RAZWI_0_SET(x)                                          (((x) & 0xfffffff ) << DMA0_SEC_STATUSPTR__RAZWI_0_POS)
#define DMA0_SEC_STATUSPTR__RAZWI_0_CLEAR                                           (~DMA0_SEC_STATUSPTR__RAZWI_0_MASK)


/* Register SEC_STATUSVAL */
#define DMA0_SEC_STATUSVAL_OFFSET                                                   0x1f4
#define DMA0_SEC_STATUSVAL_SIZE                                                     32
#define DMA0_SEC_STATUSVAL_RESET                                                    0x0

/* Fields for register SEC_STATUSVAL */

/* Field SECSTATUSVAL definitions */
#define DMA0_SEC_STATUSVAL__SECSTATUSVAL_POS                                        0
#define DMA0_SEC_STATUSVAL__SECSTATUSVAL_WIDTH                                      32
#define DMA0_SEC_STATUSVAL__SECSTATUSVAL_MASK                                       (0xffffffff << DMA0_SEC_STATUSVAL__SECSTATUSVAL_POS)
#define DMA0_SEC_STATUSVAL__SECSTATUSVAL_SET(x)                                     (((x) & 0xffffffff ) << DMA0_SEC_STATUSVAL__SECSTATUSVAL_POS)
#define DMA0_SEC_STATUSVAL__SECSTATUSVAL_CLEAR                                      (~DMA0_SEC_STATUSVAL__SECSTATUSVAL_MASK)


/* Register SEC_SIGNALPTR */
#define DMA0_SEC_SIGNALPTR_OFFSET                                                   0x1f8
#define DMA0_SEC_SIGNALPTR_SIZE                                                     32
#define DMA0_SEC_SIGNALPTR_RESET                                                    0x0

/* Fields for register SEC_SIGNALPTR */

/* Field SECSIGNALPTR definitions */
#define DMA0_SEC_SIGNALPTR__SECSIGNALPTR_POS                                        0
#define DMA0_SEC_SIGNALPTR__SECSIGNALPTR_WIDTH                                      4
#define DMA0_SEC_SIGNALPTR__SECSIGNALPTR_MASK                                       (0xf << DMA0_SEC_SIGNALPTR__SECSIGNALPTR_POS)
#define DMA0_SEC_SIGNALPTR__SECSIGNALPTR_SET(x)                                     (((x) & 0xf ) << DMA0_SEC_SIGNALPTR__SECSIGNALPTR_POS)
#define DMA0_SEC_SIGNALPTR__SECSIGNALPTR_CLEAR                                      (~DMA0_SEC_SIGNALPTR__SECSIGNALPTR_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_SEC_SIGNALPTR__RAZWI_0_POS                                             4
#define DMA0_SEC_SIGNALPTR__RAZWI_0_WIDTH                                           28
#define DMA0_SEC_SIGNALPTR__RAZWI_0_MASK                                            (0xfffffff << DMA0_SEC_SIGNALPTR__RAZWI_0_POS)
#define DMA0_SEC_SIGNALPTR__RAZWI_0_SET(x)                                          (((x) & 0xfffffff ) << DMA0_SEC_SIGNALPTR__RAZWI_0_POS)
#define DMA0_SEC_SIGNALPTR__RAZWI_0_CLEAR                                           (~DMA0_SEC_SIGNALPTR__RAZWI_0_MASK)


/* Register SEC_SIGNALVAL */
#define DMA0_SEC_SIGNALVAL_OFFSET                                                   0x1fc
#define DMA0_SEC_SIGNALVAL_SIZE                                                     32
#define DMA0_SEC_SIGNALVAL_RESET                                                    0x0

/* Fields for register SEC_SIGNALVAL */

/* Field SECSIGNALVAL definitions */
#define DMA0_SEC_SIGNALVAL__SECSIGNALVAL_POS                                        0
#define DMA0_SEC_SIGNALVAL__SECSIGNALVAL_WIDTH                                      32
#define DMA0_SEC_SIGNALVAL__SECSIGNALVAL_MASK                                       (0xffffffff << DMA0_SEC_SIGNALVAL__SECSIGNALVAL_POS)
#define DMA0_SEC_SIGNALVAL__SECSIGNALVAL_SET(x)                                     (((x) & 0xffffffff ) << DMA0_SEC_SIGNALVAL__SECSIGNALVAL_POS)
#define DMA0_SEC_SIGNALVAL__SECSIGNALVAL_CLEAR                                      (~DMA0_SEC_SIGNALVAL__SECSIGNALVAL_MASK)


/* Register NSEC_CHINTRSTATUS0 */
#define DMA0_NSEC_CHINTRSTATUS0_OFFSET                                              0x200
#define DMA0_NSEC_CHINTRSTATUS0_SIZE                                                32
#define DMA0_NSEC_CHINTRSTATUS0_RESET                                               0x0

/* Fields for register NSEC_CHINTRSTATUS0 */

/* Field CHINTRSTATUS0 definitions */
#define DMA0_NSEC_CHINTRSTATUS0__CHINTRSTATUS0_POS                                  0
#define DMA0_NSEC_CHINTRSTATUS0__CHINTRSTATUS0_WIDTH                                32
#define DMA0_NSEC_CHINTRSTATUS0__CHINTRSTATUS0_MASK                                 (0xffffffff << DMA0_NSEC_CHINTRSTATUS0__CHINTRSTATUS0_POS)
#define DMA0_NSEC_CHINTRSTATUS0__CHINTRSTATUS0_SET(x)                               (((x) & 0xffffffff ) << DMA0_NSEC_CHINTRSTATUS0__CHINTRSTATUS0_POS)
#define DMA0_NSEC_CHINTRSTATUS0__CHINTRSTATUS0_CLEAR                                (~DMA0_NSEC_CHINTRSTATUS0__CHINTRSTATUS0_MASK)


/* Register NSEC_STATUS */
#define DMA0_NSEC_STATUS_OFFSET                                                     0x208
#define DMA0_NSEC_STATUS_SIZE                                                       32
#define DMA0_NSEC_STATUS_RESET                                                      0x0

/* Fields for register NSEC_STATUS */

/* Field INTR_ANYCHINTR definitions */
#define DMA0_NSEC_STATUS__INTR_ANYCHINTR_POS                                        0
#define DMA0_NSEC_STATUS__INTR_ANYCHINTR_WIDTH                                      1
#define DMA0_NSEC_STATUS__INTR_ANYCHINTR_MASK                                       (0x1 << DMA0_NSEC_STATUS__INTR_ANYCHINTR_POS)
#define DMA0_NSEC_STATUS__INTR_ANYCHINTR_SET(x)                                     (((x) & 0x1 ) << DMA0_NSEC_STATUS__INTR_ANYCHINTR_POS)
#define DMA0_NSEC_STATUS__INTR_ANYCHINTR_CLEAR                                      (~DMA0_NSEC_STATUS__INTR_ANYCHINTR_MASK)

/* Field INTR_ALLCHIDLE definitions */
#define DMA0_NSEC_STATUS__INTR_ALLCHIDLE_POS                                        1
#define DMA0_NSEC_STATUS__INTR_ALLCHIDLE_WIDTH                                      1
#define DMA0_NSEC_STATUS__INTR_ALLCHIDLE_MASK                                       (0x1 << DMA0_NSEC_STATUS__INTR_ALLCHIDLE_POS)
#define DMA0_NSEC_STATUS__INTR_ALLCHIDLE_SET(x)                                     (((x) & 0x1 ) << DMA0_NSEC_STATUS__INTR_ALLCHIDLE_POS)
#define DMA0_NSEC_STATUS__INTR_ALLCHIDLE_CLEAR                                      (~DMA0_NSEC_STATUS__INTR_ALLCHIDLE_MASK)

/* Field INTR_ALLCHSTOPPED definitions */
#define DMA0_NSEC_STATUS__INTR_ALLCHSTOPPED_POS                                     2
#define DMA0_NSEC_STATUS__INTR_ALLCHSTOPPED_WIDTH                                   1
#define DMA0_NSEC_STATUS__INTR_ALLCHSTOPPED_MASK                                    (0x1 << DMA0_NSEC_STATUS__INTR_ALLCHSTOPPED_POS)
#define DMA0_NSEC_STATUS__INTR_ALLCHSTOPPED_SET(x)                                  (((x) & 0x1 ) << DMA0_NSEC_STATUS__INTR_ALLCHSTOPPED_POS)
#define DMA0_NSEC_STATUS__INTR_ALLCHSTOPPED_CLEAR                                   (~DMA0_NSEC_STATUS__INTR_ALLCHSTOPPED_MASK)

/* Field INTR_ALLCHPAUSED definitions */
#define DMA0_NSEC_STATUS__INTR_ALLCHPAUSED_POS                                      3
#define DMA0_NSEC_STATUS__INTR_ALLCHPAUSED_WIDTH                                    1
#define DMA0_NSEC_STATUS__INTR_ALLCHPAUSED_MASK                                     (0x1 << DMA0_NSEC_STATUS__INTR_ALLCHPAUSED_POS)
#define DMA0_NSEC_STATUS__INTR_ALLCHPAUSED_SET(x)                                   (((x) & 0x1 ) << DMA0_NSEC_STATUS__INTR_ALLCHPAUSED_POS)
#define DMA0_NSEC_STATUS__INTR_ALLCHPAUSED_CLEAR                                    (~DMA0_NSEC_STATUS__INTR_ALLCHPAUSED_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_NSEC_STATUS__RAZWI_0_POS                                               4
#define DMA0_NSEC_STATUS__RAZWI_0_WIDTH                                             13
#define DMA0_NSEC_STATUS__RAZWI_0_MASK                                              (0x1fff << DMA0_NSEC_STATUS__RAZWI_0_POS)
#define DMA0_NSEC_STATUS__RAZWI_0_SET(x)                                            (((x) & 0x1fff ) << DMA0_NSEC_STATUS__RAZWI_0_POS)
#define DMA0_NSEC_STATUS__RAZWI_0_CLEAR                                             (~DMA0_NSEC_STATUS__RAZWI_0_MASK)

/* Field STAT_ALLCHIDLE definitions */
#define DMA0_NSEC_STATUS__STAT_ALLCHIDLE_POS                                        17
#define DMA0_NSEC_STATUS__STAT_ALLCHIDLE_WIDTH                                      1
#define DMA0_NSEC_STATUS__STAT_ALLCHIDLE_MASK                                       (0x1 << DMA0_NSEC_STATUS__STAT_ALLCHIDLE_POS)
#define DMA0_NSEC_STATUS__STAT_ALLCHIDLE_SET(x)                                     (((x) & 0x1 ) << DMA0_NSEC_STATUS__STAT_ALLCHIDLE_POS)
#define DMA0_NSEC_STATUS__STAT_ALLCHIDLE_CLEAR                                      (~DMA0_NSEC_STATUS__STAT_ALLCHIDLE_MASK)

/* Field STAT_ALLCHSTOPPED definitions */
#define DMA0_NSEC_STATUS__STAT_ALLCHSTOPPED_POS                                     18
#define DMA0_NSEC_STATUS__STAT_ALLCHSTOPPED_WIDTH                                   1
#define DMA0_NSEC_STATUS__STAT_ALLCHSTOPPED_MASK                                    (0x1 << DMA0_NSEC_STATUS__STAT_ALLCHSTOPPED_POS)
#define DMA0_NSEC_STATUS__STAT_ALLCHSTOPPED_SET(x)                                  (((x) & 0x1 ) << DMA0_NSEC_STATUS__STAT_ALLCHSTOPPED_POS)
#define DMA0_NSEC_STATUS__STAT_ALLCHSTOPPED_CLEAR                                   (~DMA0_NSEC_STATUS__STAT_ALLCHSTOPPED_MASK)

/* Field STAT_ALLCHPAUSED definitions */
#define DMA0_NSEC_STATUS__STAT_ALLCHPAUSED_POS                                      19
#define DMA0_NSEC_STATUS__STAT_ALLCHPAUSED_WIDTH                                    1
#define DMA0_NSEC_STATUS__STAT_ALLCHPAUSED_MASK                                     (0x1 << DMA0_NSEC_STATUS__STAT_ALLCHPAUSED_POS)
#define DMA0_NSEC_STATUS__STAT_ALLCHPAUSED_SET(x)                                   (((x) & 0x1 ) << DMA0_NSEC_STATUS__STAT_ALLCHPAUSED_POS)
#define DMA0_NSEC_STATUS__STAT_ALLCHPAUSED_CLEAR                                    (~DMA0_NSEC_STATUS__STAT_ALLCHPAUSED_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_NSEC_STATUS__RAZWI_1_POS                                               20
#define DMA0_NSEC_STATUS__RAZWI_1_WIDTH                                             12
#define DMA0_NSEC_STATUS__RAZWI_1_MASK                                              (0xfff << DMA0_NSEC_STATUS__RAZWI_1_POS)
#define DMA0_NSEC_STATUS__RAZWI_1_SET(x)                                            (((x) & 0xfff ) << DMA0_NSEC_STATUS__RAZWI_1_POS)
#define DMA0_NSEC_STATUS__RAZWI_1_CLEAR                                             (~DMA0_NSEC_STATUS__RAZWI_1_MASK)


/* Register NSEC_CTRL */
#define DMA0_NSEC_CTRL_OFFSET                                                       0x20c
#define DMA0_NSEC_CTRL_SIZE                                                         32
#define DMA0_NSEC_CTRL_RESET                                                        0x0

/* Fields for register NSEC_CTRL */

/* Field INTREN_ANYCHINTR definitions */
#define DMA0_NSEC_CTRL__INTREN_ANYCHINTR_POS                                        0
#define DMA0_NSEC_CTRL__INTREN_ANYCHINTR_WIDTH                                      1
#define DMA0_NSEC_CTRL__INTREN_ANYCHINTR_MASK                                       (0x1 << DMA0_NSEC_CTRL__INTREN_ANYCHINTR_POS)
#define DMA0_NSEC_CTRL__INTREN_ANYCHINTR_SET(x)                                     (((x) & 0x1 ) << DMA0_NSEC_CTRL__INTREN_ANYCHINTR_POS)
#define DMA0_NSEC_CTRL__INTREN_ANYCHINTR_CLEAR                                      (~DMA0_NSEC_CTRL__INTREN_ANYCHINTR_MASK)

/* Field INTREN_ALLCHIDLE definitions */
#define DMA0_NSEC_CTRL__INTREN_ALLCHIDLE_POS                                        1
#define DMA0_NSEC_CTRL__INTREN_ALLCHIDLE_WIDTH                                      1
#define DMA0_NSEC_CTRL__INTREN_ALLCHIDLE_MASK                                       (0x1 << DMA0_NSEC_CTRL__INTREN_ALLCHIDLE_POS)
#define DMA0_NSEC_CTRL__INTREN_ALLCHIDLE_SET(x)                                     (((x) & 0x1 ) << DMA0_NSEC_CTRL__INTREN_ALLCHIDLE_POS)
#define DMA0_NSEC_CTRL__INTREN_ALLCHIDLE_CLEAR                                      (~DMA0_NSEC_CTRL__INTREN_ALLCHIDLE_MASK)

/* Field INTREN_ALLCHSTOPPED definitions */
#define DMA0_NSEC_CTRL__INTREN_ALLCHSTOPPED_POS                                     2
#define DMA0_NSEC_CTRL__INTREN_ALLCHSTOPPED_WIDTH                                   1
#define DMA0_NSEC_CTRL__INTREN_ALLCHSTOPPED_MASK                                    (0x1 << DMA0_NSEC_CTRL__INTREN_ALLCHSTOPPED_POS)
#define DMA0_NSEC_CTRL__INTREN_ALLCHSTOPPED_SET(x)                                  (((x) & 0x1 ) << DMA0_NSEC_CTRL__INTREN_ALLCHSTOPPED_POS)
#define DMA0_NSEC_CTRL__INTREN_ALLCHSTOPPED_CLEAR                                   (~DMA0_NSEC_CTRL__INTREN_ALLCHSTOPPED_MASK)

/* Field INTREN_ALLCHPAUSED definitions */
#define DMA0_NSEC_CTRL__INTREN_ALLCHPAUSED_POS                                      3
#define DMA0_NSEC_CTRL__INTREN_ALLCHPAUSED_WIDTH                                    1
#define DMA0_NSEC_CTRL__INTREN_ALLCHPAUSED_MASK                                     (0x1 << DMA0_NSEC_CTRL__INTREN_ALLCHPAUSED_POS)
#define DMA0_NSEC_CTRL__INTREN_ALLCHPAUSED_SET(x)                                   (((x) & 0x1 ) << DMA0_NSEC_CTRL__INTREN_ALLCHPAUSED_POS)
#define DMA0_NSEC_CTRL__INTREN_ALLCHPAUSED_CLEAR                                    (~DMA0_NSEC_CTRL__INTREN_ALLCHPAUSED_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_NSEC_CTRL__RAZWI_0_POS                                                 4
#define DMA0_NSEC_CTRL__RAZWI_0_WIDTH                                               4
#define DMA0_NSEC_CTRL__RAZWI_0_MASK                                                (0xf << DMA0_NSEC_CTRL__RAZWI_0_POS)
#define DMA0_NSEC_CTRL__RAZWI_0_SET(x)                                              (((x) & 0xf ) << DMA0_NSEC_CTRL__RAZWI_0_POS)
#define DMA0_NSEC_CTRL__RAZWI_0_CLEAR                                               (~DMA0_NSEC_CTRL__RAZWI_0_MASK)

/* Field ALLCHSTOP definitions */
#define DMA0_NSEC_CTRL__ALLCHSTOP_POS                                               8
#define DMA0_NSEC_CTRL__ALLCHSTOP_WIDTH                                             1
#define DMA0_NSEC_CTRL__ALLCHSTOP_MASK                                              (0x1 << DMA0_NSEC_CTRL__ALLCHSTOP_POS)
#define DMA0_NSEC_CTRL__ALLCHSTOP_SET(x)                                            (((x) & 0x1 ) << DMA0_NSEC_CTRL__ALLCHSTOP_POS)
#define DMA0_NSEC_CTRL__ALLCHSTOP_CLEAR                                             (~DMA0_NSEC_CTRL__ALLCHSTOP_MASK)

/* Field ALLCHPAUSE definitions */
#define DMA0_NSEC_CTRL__ALLCHPAUSE_POS                                              9
#define DMA0_NSEC_CTRL__ALLCHPAUSE_WIDTH                                            1
#define DMA0_NSEC_CTRL__ALLCHPAUSE_MASK                                             (0x1 << DMA0_NSEC_CTRL__ALLCHPAUSE_POS)
#define DMA0_NSEC_CTRL__ALLCHPAUSE_SET(x)                                           (((x) & 0x1 ) << DMA0_NSEC_CTRL__ALLCHPAUSE_POS)
#define DMA0_NSEC_CTRL__ALLCHPAUSE_CLEAR                                            (~DMA0_NSEC_CTRL__ALLCHPAUSE_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_NSEC_CTRL__RAZWI_1_POS                                                 10
#define DMA0_NSEC_CTRL__RAZWI_1_WIDTH                                               17
#define DMA0_NSEC_CTRL__RAZWI_1_MASK                                                (0x1ffff << DMA0_NSEC_CTRL__RAZWI_1_POS)
#define DMA0_NSEC_CTRL__RAZWI_1_SET(x)                                              (((x) & 0x1ffff ) << DMA0_NSEC_CTRL__RAZWI_1_POS)
#define DMA0_NSEC_CTRL__RAZWI_1_CLEAR                                               (~DMA0_NSEC_CTRL__RAZWI_1_MASK)

/* Field DBGHALTNSRO definitions */
#define DMA0_NSEC_CTRL__DBGHALTNSRO_POS                                             27
#define DMA0_NSEC_CTRL__DBGHALTNSRO_WIDTH                                           1
#define DMA0_NSEC_CTRL__DBGHALTNSRO_MASK                                            (0x1 << DMA0_NSEC_CTRL__DBGHALTNSRO_POS)
#define DMA0_NSEC_CTRL__DBGHALTNSRO_SET(x)                                          (((x) & 0x1 ) << DMA0_NSEC_CTRL__DBGHALTNSRO_POS)
#define DMA0_NSEC_CTRL__DBGHALTNSRO_CLEAR                                           (~DMA0_NSEC_CTRL__DBGHALTNSRO_MASK)

/* Field DBGHALTEN definitions */
#define DMA0_NSEC_CTRL__DBGHALTEN_POS                                               28
#define DMA0_NSEC_CTRL__DBGHALTEN_WIDTH                                             1
#define DMA0_NSEC_CTRL__DBGHALTEN_MASK                                              (0x1 << DMA0_NSEC_CTRL__DBGHALTEN_POS)
#define DMA0_NSEC_CTRL__DBGHALTEN_SET(x)                                            (((x) & 0x1 ) << DMA0_NSEC_CTRL__DBGHALTEN_POS)
#define DMA0_NSEC_CTRL__DBGHALTEN_CLEAR                                             (~DMA0_NSEC_CTRL__DBGHALTEN_MASK)

/* Field IDLERETEN definitions */
#define DMA0_NSEC_CTRL__IDLERETEN_POS                                               29
#define DMA0_NSEC_CTRL__IDLERETEN_WIDTH                                             1
#define DMA0_NSEC_CTRL__IDLERETEN_MASK                                              (0x1 << DMA0_NSEC_CTRL__IDLERETEN_POS)
#define DMA0_NSEC_CTRL__IDLERETEN_SET(x)                                            (((x) & 0x1 ) << DMA0_NSEC_CTRL__IDLERETEN_POS)
#define DMA0_NSEC_CTRL__IDLERETEN_CLEAR                                             (~DMA0_NSEC_CTRL__IDLERETEN_MASK)

/* Field DISMINPWR definitions */
#define DMA0_NSEC_CTRL__DISMINPWR_POS                                               30
#define DMA0_NSEC_CTRL__DISMINPWR_WIDTH                                             2
#define DMA0_NSEC_CTRL__DISMINPWR_MASK                                              (0x3 << DMA0_NSEC_CTRL__DISMINPWR_POS)
#define DMA0_NSEC_CTRL__DISMINPWR_SET(x)                                            (((x) & 0x3 ) << DMA0_NSEC_CTRL__DISMINPWR_POS)
#define DMA0_NSEC_CTRL__DISMINPWR_CLEAR                                             (~DMA0_NSEC_CTRL__DISMINPWR_MASK)


/* Register NSEC_CHPTR */
#define DMA0_NSEC_CHPTR_OFFSET                                                      0x214
#define DMA0_NSEC_CHPTR_SIZE                                                        32
#define DMA0_NSEC_CHPTR_RESET                                                       0x0

/* Fields for register NSEC_CHPTR */

/* Field CHPTR definitions */
#define DMA0_NSEC_CHPTR__CHPTR_POS                                                  0
#define DMA0_NSEC_CHPTR__CHPTR_WIDTH                                                6
#define DMA0_NSEC_CHPTR__CHPTR_MASK                                                 (0x3f << DMA0_NSEC_CHPTR__CHPTR_POS)
#define DMA0_NSEC_CHPTR__CHPTR_SET(x)                                               (((x) & 0x3f ) << DMA0_NSEC_CHPTR__CHPTR_POS)
#define DMA0_NSEC_CHPTR__CHPTR_CLEAR                                                (~DMA0_NSEC_CHPTR__CHPTR_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_NSEC_CHPTR__RAZWI_0_POS                                                6
#define DMA0_NSEC_CHPTR__RAZWI_0_WIDTH                                              26
#define DMA0_NSEC_CHPTR__RAZWI_0_MASK                                               (0x3ffffff << DMA0_NSEC_CHPTR__RAZWI_0_POS)
#define DMA0_NSEC_CHPTR__RAZWI_0_SET(x)                                             (((x) & 0x3ffffff ) << DMA0_NSEC_CHPTR__RAZWI_0_POS)
#define DMA0_NSEC_CHPTR__RAZWI_0_CLEAR                                              (~DMA0_NSEC_CHPTR__RAZWI_0_MASK)


/* Register NSEC_CHCFG */
#define DMA0_NSEC_CHCFG_OFFSET                                                      0x218
#define DMA0_NSEC_CHCFG_SIZE                                                        32
#define DMA0_NSEC_CHCFG_RESET                                                       0x0

/* Fields for register NSEC_CHCFG */

/* Field RAZWI_0 definitions */
#define DMA0_NSEC_CHCFG__RAZWI_0_POS                                                0
#define DMA0_NSEC_CHCFG__RAZWI_0_WIDTH                                              17
#define DMA0_NSEC_CHCFG__RAZWI_0_MASK                                               (0x1ffff << DMA0_NSEC_CHCFG__RAZWI_0_POS)
#define DMA0_NSEC_CHCFG__RAZWI_0_SET(x)                                             (((x) & 0x1ffff ) << DMA0_NSEC_CHCFG__RAZWI_0_POS)
#define DMA0_NSEC_CHCFG__RAZWI_0_CLEAR                                              (~DMA0_NSEC_CHCFG__RAZWI_0_MASK)

/* Field CHPRIV definitions */
#define DMA0_NSEC_CHCFG__CHPRIV_POS                                                 17
#define DMA0_NSEC_CHCFG__CHPRIV_WIDTH                                               1
#define DMA0_NSEC_CHCFG__CHPRIV_MASK                                                (0x1 << DMA0_NSEC_CHCFG__CHPRIV_POS)
#define DMA0_NSEC_CHCFG__CHPRIV_SET(x)                                              (((x) & 0x1 ) << DMA0_NSEC_CHCFG__CHPRIV_POS)
#define DMA0_NSEC_CHCFG__CHPRIV_CLEAR                                               (~DMA0_NSEC_CHCFG__CHPRIV_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_NSEC_CHCFG__RAZWI_1_POS                                                18
#define DMA0_NSEC_CHCFG__RAZWI_1_WIDTH                                              14
#define DMA0_NSEC_CHCFG__RAZWI_1_MASK                                               (0x3fff << DMA0_NSEC_CHCFG__RAZWI_1_POS)
#define DMA0_NSEC_CHCFG__RAZWI_1_SET(x)                                             (((x) & 0x3fff ) << DMA0_NSEC_CHCFG__RAZWI_1_POS)
#define DMA0_NSEC_CHCFG__RAZWI_1_CLEAR                                              (~DMA0_NSEC_CHCFG__RAZWI_1_MASK)


/* Register NSEC_STATUSPTR */
#define DMA0_NSEC_STATUSPTR_OFFSET                                                  0x2f0
#define DMA0_NSEC_STATUSPTR_SIZE                                                    32
#define DMA0_NSEC_STATUSPTR_RESET                                                   0x0

/* Fields for register NSEC_STATUSPTR */

/* Field NSECSTATUSPTR definitions */
#define DMA0_NSEC_STATUSPTR__NSECSTATUSPTR_POS                                      0
#define DMA0_NSEC_STATUSPTR__NSECSTATUSPTR_WIDTH                                    4
#define DMA0_NSEC_STATUSPTR__NSECSTATUSPTR_MASK                                     (0xf << DMA0_NSEC_STATUSPTR__NSECSTATUSPTR_POS)
#define DMA0_NSEC_STATUSPTR__NSECSTATUSPTR_SET(x)                                   (((x) & 0xf ) << DMA0_NSEC_STATUSPTR__NSECSTATUSPTR_POS)
#define DMA0_NSEC_STATUSPTR__NSECSTATUSPTR_CLEAR                                    (~DMA0_NSEC_STATUSPTR__NSECSTATUSPTR_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_NSEC_STATUSPTR__RAZWI_0_POS                                            4
#define DMA0_NSEC_STATUSPTR__RAZWI_0_WIDTH                                          28
#define DMA0_NSEC_STATUSPTR__RAZWI_0_MASK                                           (0xfffffff << DMA0_NSEC_STATUSPTR__RAZWI_0_POS)
#define DMA0_NSEC_STATUSPTR__RAZWI_0_SET(x)                                         (((x) & 0xfffffff ) << DMA0_NSEC_STATUSPTR__RAZWI_0_POS)
#define DMA0_NSEC_STATUSPTR__RAZWI_0_CLEAR                                          (~DMA0_NSEC_STATUSPTR__RAZWI_0_MASK)


/* Register NSEC_STATUSVAL */
#define DMA0_NSEC_STATUSVAL_OFFSET                                                  0x2f4
#define DMA0_NSEC_STATUSVAL_SIZE                                                    32
#define DMA0_NSEC_STATUSVAL_RESET                                                   0x0

/* Fields for register NSEC_STATUSVAL */

/* Field NSECSTATUSVAL definitions */
#define DMA0_NSEC_STATUSVAL__NSECSTATUSVAL_POS                                      0
#define DMA0_NSEC_STATUSVAL__NSECSTATUSVAL_WIDTH                                    32
#define DMA0_NSEC_STATUSVAL__NSECSTATUSVAL_MASK                                     (0xffffffff << DMA0_NSEC_STATUSVAL__NSECSTATUSVAL_POS)
#define DMA0_NSEC_STATUSVAL__NSECSTATUSVAL_SET(x)                                   (((x) & 0xffffffff ) << DMA0_NSEC_STATUSVAL__NSECSTATUSVAL_POS)
#define DMA0_NSEC_STATUSVAL__NSECSTATUSVAL_CLEAR                                    (~DMA0_NSEC_STATUSVAL__NSECSTATUSVAL_MASK)


/* Register NSEC_SIGNALPTR */
#define DMA0_NSEC_SIGNALPTR_OFFSET                                                  0x2f8
#define DMA0_NSEC_SIGNALPTR_SIZE                                                    32
#define DMA0_NSEC_SIGNALPTR_RESET                                                   0x0

/* Fields for register NSEC_SIGNALPTR */

/* Field NSECSIGNALPTR definitions */
#define DMA0_NSEC_SIGNALPTR__NSECSIGNALPTR_POS                                      0
#define DMA0_NSEC_SIGNALPTR__NSECSIGNALPTR_WIDTH                                    4
#define DMA0_NSEC_SIGNALPTR__NSECSIGNALPTR_MASK                                     (0xf << DMA0_NSEC_SIGNALPTR__NSECSIGNALPTR_POS)
#define DMA0_NSEC_SIGNALPTR__NSECSIGNALPTR_SET(x)                                   (((x) & 0xf ) << DMA0_NSEC_SIGNALPTR__NSECSIGNALPTR_POS)
#define DMA0_NSEC_SIGNALPTR__NSECSIGNALPTR_CLEAR                                    (~DMA0_NSEC_SIGNALPTR__NSECSIGNALPTR_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_NSEC_SIGNALPTR__RAZWI_0_POS                                            4
#define DMA0_NSEC_SIGNALPTR__RAZWI_0_WIDTH                                          28
#define DMA0_NSEC_SIGNALPTR__RAZWI_0_MASK                                           (0xfffffff << DMA0_NSEC_SIGNALPTR__RAZWI_0_POS)
#define DMA0_NSEC_SIGNALPTR__RAZWI_0_SET(x)                                         (((x) & 0xfffffff ) << DMA0_NSEC_SIGNALPTR__RAZWI_0_POS)
#define DMA0_NSEC_SIGNALPTR__RAZWI_0_CLEAR                                          (~DMA0_NSEC_SIGNALPTR__RAZWI_0_MASK)


/* Register NSEC_SIGNALVAL */
#define DMA0_NSEC_SIGNALVAL_OFFSET                                                  0x2fc
#define DMA0_NSEC_SIGNALVAL_SIZE                                                    32
#define DMA0_NSEC_SIGNALVAL_RESET                                                   0x0

/* Fields for register NSEC_SIGNALVAL */

/* Field NSECSIGNALVAL definitions */
#define DMA0_NSEC_SIGNALVAL__NSECSIGNALVAL_POS                                      0
#define DMA0_NSEC_SIGNALVAL__NSECSIGNALVAL_WIDTH                                    32
#define DMA0_NSEC_SIGNALVAL__NSECSIGNALVAL_MASK                                     (0xffffffff << DMA0_NSEC_SIGNALVAL__NSECSIGNALVAL_POS)
#define DMA0_NSEC_SIGNALVAL__NSECSIGNALVAL_SET(x)                                   (((x) & 0xffffffff ) << DMA0_NSEC_SIGNALVAL__NSECSIGNALVAL_POS)
#define DMA0_NSEC_SIGNALVAL__NSECSIGNALVAL_CLEAR                                    (~DMA0_NSEC_SIGNALVAL__NSECSIGNALVAL_MASK)


/* Register DMA_BUILDCFG0 */
#define DMA0_DMA_BUILDCFG0_OFFSET                                                   0xfb0
#define DMA0_DMA_BUILDCFG0_SIZE                                                     32
#define DMA0_DMA_BUILDCFG0_RESET                                                    0x38070

/* Fields for register DMA_BUILDCFG0 */

/* Field FRAMETYPE definitions */
#define DMA0_DMA_BUILDCFG0__FRAMETYPE_POS                                           0
#define DMA0_DMA_BUILDCFG0__FRAMETYPE_WIDTH                                         3
#define DMA0_DMA_BUILDCFG0__FRAMETYPE_MASK                                          (0x7 << DMA0_DMA_BUILDCFG0__FRAMETYPE_POS)
#define DMA0_DMA_BUILDCFG0__FRAMETYPE_SET(x)                                        (((x) & 0x7 ) << DMA0_DMA_BUILDCFG0__FRAMETYPE_POS)
#define DMA0_DMA_BUILDCFG0__FRAMETYPE_CLEAR                                         (~DMA0_DMA_BUILDCFG0__FRAMETYPE_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMA_BUILDCFG0__RAZWI_0_POS                                             3
#define DMA0_DMA_BUILDCFG0__RAZWI_0_WIDTH                                           1
#define DMA0_DMA_BUILDCFG0__RAZWI_0_MASK                                            (0x1 << DMA0_DMA_BUILDCFG0__RAZWI_0_POS)
#define DMA0_DMA_BUILDCFG0__RAZWI_0_SET(x)                                          (((x) & 0x1 ) << DMA0_DMA_BUILDCFG0__RAZWI_0_POS)
#define DMA0_DMA_BUILDCFG0__RAZWI_0_CLEAR                                           (~DMA0_DMA_BUILDCFG0__RAZWI_0_MASK)

/* Field NUM_CHANNELS definitions */
#define DMA0_DMA_BUILDCFG0__NUM_CHANNELS_POS                                        4
#define DMA0_DMA_BUILDCFG0__NUM_CHANNELS_WIDTH                                      6
#define DMA0_DMA_BUILDCFG0__NUM_CHANNELS_MASK                                       (0x3f << DMA0_DMA_BUILDCFG0__NUM_CHANNELS_POS)
#define DMA0_DMA_BUILDCFG0__NUM_CHANNELS_SET(x)                                     (((x) & 0x3f ) << DMA0_DMA_BUILDCFG0__NUM_CHANNELS_POS)
#define DMA0_DMA_BUILDCFG0__NUM_CHANNELS_CLEAR                                      (~DMA0_DMA_BUILDCFG0__NUM_CHANNELS_MASK)

/* Field ADDR_WIDTH definitions */
#define DMA0_DMA_BUILDCFG0__ADDR_WIDTH_POS                                          10
#define DMA0_DMA_BUILDCFG0__ADDR_WIDTH_WIDTH                                        6
#define DMA0_DMA_BUILDCFG0__ADDR_WIDTH_MASK                                         (0x3f << DMA0_DMA_BUILDCFG0__ADDR_WIDTH_POS)
#define DMA0_DMA_BUILDCFG0__ADDR_WIDTH_SET(x)                                       (((x) & 0x3f ) << DMA0_DMA_BUILDCFG0__ADDR_WIDTH_POS)
#define DMA0_DMA_BUILDCFG0__ADDR_WIDTH_CLEAR                                        (~DMA0_DMA_BUILDCFG0__ADDR_WIDTH_MASK)

/* Field DATA_WIDTH definitions */
#define DMA0_DMA_BUILDCFG0__DATA_WIDTH_POS                                          16
#define DMA0_DMA_BUILDCFG0__DATA_WIDTH_WIDTH                                        3
#define DMA0_DMA_BUILDCFG0__DATA_WIDTH_MASK                                         (0x7 << DMA0_DMA_BUILDCFG0__DATA_WIDTH_POS)
#define DMA0_DMA_BUILDCFG0__DATA_WIDTH_SET(x)                                       (((x) & 0x7 ) << DMA0_DMA_BUILDCFG0__DATA_WIDTH_POS)
#define DMA0_DMA_BUILDCFG0__DATA_WIDTH_CLEAR                                        (~DMA0_DMA_BUILDCFG0__DATA_WIDTH_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMA_BUILDCFG0__RAZWI_1_POS                                             19
#define DMA0_DMA_BUILDCFG0__RAZWI_1_WIDTH                                           1
#define DMA0_DMA_BUILDCFG0__RAZWI_1_MASK                                            (0x1 << DMA0_DMA_BUILDCFG0__RAZWI_1_POS)
#define DMA0_DMA_BUILDCFG0__RAZWI_1_SET(x)                                          (((x) & 0x1 ) << DMA0_DMA_BUILDCFG0__RAZWI_1_POS)
#define DMA0_DMA_BUILDCFG0__RAZWI_1_CLEAR                                           (~DMA0_DMA_BUILDCFG0__RAZWI_1_MASK)

/* Field CHID_WIDTH definitions */
#define DMA0_DMA_BUILDCFG0__CHID_WIDTH_POS                                          20
#define DMA0_DMA_BUILDCFG0__CHID_WIDTH_WIDTH                                        5
#define DMA0_DMA_BUILDCFG0__CHID_WIDTH_MASK                                         (0x1f << DMA0_DMA_BUILDCFG0__CHID_WIDTH_POS)
#define DMA0_DMA_BUILDCFG0__CHID_WIDTH_SET(x)                                       (((x) & 0x1f ) << DMA0_DMA_BUILDCFG0__CHID_WIDTH_POS)
#define DMA0_DMA_BUILDCFG0__CHID_WIDTH_CLEAR                                        (~DMA0_DMA_BUILDCFG0__CHID_WIDTH_MASK)

/* Field RAZWI_2 definitions */
#define DMA0_DMA_BUILDCFG0__RAZWI_2_POS                                             25
#define DMA0_DMA_BUILDCFG0__RAZWI_2_WIDTH                                           7
#define DMA0_DMA_BUILDCFG0__RAZWI_2_MASK                                            (0x7f << DMA0_DMA_BUILDCFG0__RAZWI_2_POS)
#define DMA0_DMA_BUILDCFG0__RAZWI_2_SET(x)                                          (((x) & 0x7f ) << DMA0_DMA_BUILDCFG0__RAZWI_2_POS)
#define DMA0_DMA_BUILDCFG0__RAZWI_2_CLEAR                                           (~DMA0_DMA_BUILDCFG0__RAZWI_2_MASK)


/* Register DMA_BUILDCFG1 */
#define DMA0_DMA_BUILDCFG1_OFFSET                                                   0xfb4
#define DMA0_DMA_BUILDCFG1_SIZE                                                     32
#define DMA0_DMA_BUILDCFG1_RESET                                                    0x10020

/* Fields for register DMA_BUILDCFG1 */

/* Field NUM_TRIGGER_IN definitions */
#define DMA0_DMA_BUILDCFG1__NUM_TRIGGER_IN_POS                                      0
#define DMA0_DMA_BUILDCFG1__NUM_TRIGGER_IN_WIDTH                                    9
#define DMA0_DMA_BUILDCFG1__NUM_TRIGGER_IN_MASK                                     (0x1ff << DMA0_DMA_BUILDCFG1__NUM_TRIGGER_IN_POS)
#define DMA0_DMA_BUILDCFG1__NUM_TRIGGER_IN_SET(x)                                   (((x) & 0x1ff ) << DMA0_DMA_BUILDCFG1__NUM_TRIGGER_IN_POS)
#define DMA0_DMA_BUILDCFG1__NUM_TRIGGER_IN_CLEAR                                    (~DMA0_DMA_BUILDCFG1__NUM_TRIGGER_IN_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMA_BUILDCFG1__RAZWI_0_POS                                             9
#define DMA0_DMA_BUILDCFG1__RAZWI_0_WIDTH                                           7
#define DMA0_DMA_BUILDCFG1__RAZWI_0_MASK                                            (0x7f << DMA0_DMA_BUILDCFG1__RAZWI_0_POS)
#define DMA0_DMA_BUILDCFG1__RAZWI_0_SET(x)                                          (((x) & 0x7f ) << DMA0_DMA_BUILDCFG1__RAZWI_0_POS)
#define DMA0_DMA_BUILDCFG1__RAZWI_0_CLEAR                                           (~DMA0_DMA_BUILDCFG1__RAZWI_0_MASK)

/* Field HAS_TRIGSEL definitions */
#define DMA0_DMA_BUILDCFG1__HAS_TRIGSEL_POS                                         16
#define DMA0_DMA_BUILDCFG1__HAS_TRIGSEL_WIDTH                                       1
#define DMA0_DMA_BUILDCFG1__HAS_TRIGSEL_MASK                                        (0x1 << DMA0_DMA_BUILDCFG1__HAS_TRIGSEL_POS)
#define DMA0_DMA_BUILDCFG1__HAS_TRIGSEL_SET(x)                                      (((x) & 0x1 ) << DMA0_DMA_BUILDCFG1__HAS_TRIGSEL_POS)
#define DMA0_DMA_BUILDCFG1__HAS_TRIGSEL_CLEAR                                       (~DMA0_DMA_BUILDCFG1__HAS_TRIGSEL_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMA_BUILDCFG1__RAZWI_1_POS                                             17
#define DMA0_DMA_BUILDCFG1__RAZWI_1_WIDTH                                           15
#define DMA0_DMA_BUILDCFG1__RAZWI_1_MASK                                            (0x7fff << DMA0_DMA_BUILDCFG1__RAZWI_1_POS)
#define DMA0_DMA_BUILDCFG1__RAZWI_1_SET(x)                                          (((x) & 0x7fff ) << DMA0_DMA_BUILDCFG1__RAZWI_1_POS)
#define DMA0_DMA_BUILDCFG1__RAZWI_1_CLEAR                                           (~DMA0_DMA_BUILDCFG1__RAZWI_1_MASK)


/* Register DMA_BUILDCFG2 */
#define DMA0_DMA_BUILDCFG2_OFFSET                                                   0xfb8
#define DMA0_DMA_BUILDCFG2_SIZE                                                     32
#define DMA0_DMA_BUILDCFG2_RESET                                                    0x300

/* Fields for register DMA_BUILDCFG2 */

/* Field RAZWI_0 definitions */
#define DMA0_DMA_BUILDCFG2__RAZWI_0_POS                                             0
#define DMA0_DMA_BUILDCFG2__RAZWI_0_WIDTH                                           7
#define DMA0_DMA_BUILDCFG2__RAZWI_0_MASK                                            (0x7f << DMA0_DMA_BUILDCFG2__RAZWI_0_POS)
#define DMA0_DMA_BUILDCFG2__RAZWI_0_SET(x)                                          (((x) & 0x7f ) << DMA0_DMA_BUILDCFG2__RAZWI_0_POS)
#define DMA0_DMA_BUILDCFG2__RAZWI_0_CLEAR                                           (~DMA0_DMA_BUILDCFG2__RAZWI_0_MASK)

/* Field HAS_GPOSEL definitions */
#define DMA0_DMA_BUILDCFG2__HAS_GPOSEL_POS                                          7
#define DMA0_DMA_BUILDCFG2__HAS_GPOSEL_WIDTH                                        1
#define DMA0_DMA_BUILDCFG2__HAS_GPOSEL_MASK                                         (0x1 << DMA0_DMA_BUILDCFG2__HAS_GPOSEL_POS)
#define DMA0_DMA_BUILDCFG2__HAS_GPOSEL_SET(x)                                       (((x) & 0x1 ) << DMA0_DMA_BUILDCFG2__HAS_GPOSEL_POS)
#define DMA0_DMA_BUILDCFG2__HAS_GPOSEL_CLEAR                                        (~DMA0_DMA_BUILDCFG2__HAS_GPOSEL_MASK)

/* Field HAS_TZ definitions */
#define DMA0_DMA_BUILDCFG2__HAS_TZ_POS                                              8
#define DMA0_DMA_BUILDCFG2__HAS_TZ_WIDTH                                            1
#define DMA0_DMA_BUILDCFG2__HAS_TZ_MASK                                             (0x1 << DMA0_DMA_BUILDCFG2__HAS_TZ_POS)
#define DMA0_DMA_BUILDCFG2__HAS_TZ_SET(x)                                           (((x) & 0x1 ) << DMA0_DMA_BUILDCFG2__HAS_TZ_POS)
#define DMA0_DMA_BUILDCFG2__HAS_TZ_CLEAR                                            (~DMA0_DMA_BUILDCFG2__HAS_TZ_MASK)

/* Field HAS_RET definitions */
#define DMA0_DMA_BUILDCFG2__HAS_RET_POS                                             9
#define DMA0_DMA_BUILDCFG2__HAS_RET_WIDTH                                           1
#define DMA0_DMA_BUILDCFG2__HAS_RET_MASK                                            (0x1 << DMA0_DMA_BUILDCFG2__HAS_RET_POS)
#define DMA0_DMA_BUILDCFG2__HAS_RET_SET(x)                                          (((x) & 0x1 ) << DMA0_DMA_BUILDCFG2__HAS_RET_POS)
#define DMA0_DMA_BUILDCFG2__HAS_RET_CLEAR                                           (~DMA0_DMA_BUILDCFG2__HAS_RET_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMA_BUILDCFG2__RAZWI_1_POS                                             10
#define DMA0_DMA_BUILDCFG2__RAZWI_1_WIDTH                                           22
#define DMA0_DMA_BUILDCFG2__RAZWI_1_MASK                                            (0x3fffff << DMA0_DMA_BUILDCFG2__RAZWI_1_POS)
#define DMA0_DMA_BUILDCFG2__RAZWI_1_SET(x)                                          (((x) & 0x3fffff ) << DMA0_DMA_BUILDCFG2__RAZWI_1_POS)
#define DMA0_DMA_BUILDCFG2__RAZWI_1_CLEAR                                           (~DMA0_DMA_BUILDCFG2__RAZWI_1_MASK)


/* Register IIDR */
#define DMA0_IIDR_OFFSET                                                            0xfc8
#define DMA0_IIDR_SIZE                                                              32
#define DMA0_IIDR_RESET                                                             0x3a00043b

/* Fields for register IIDR */

/* Field IMPLEMENTER definitions */
#define DMA0_IIDR__IMPLEMENTER_POS                                                  0
#define DMA0_IIDR__IMPLEMENTER_WIDTH                                                12
#define DMA0_IIDR__IMPLEMENTER_MASK                                                 (0xfff << DMA0_IIDR__IMPLEMENTER_POS)
#define DMA0_IIDR__IMPLEMENTER_SET(x)                                               (((x) & 0xfff ) << DMA0_IIDR__IMPLEMENTER_POS)
#define DMA0_IIDR__IMPLEMENTER_CLEAR                                                (~DMA0_IIDR__IMPLEMENTER_MASK)

/* Field REVISION definitions */
#define DMA0_IIDR__REVISION_POS                                                     12
#define DMA0_IIDR__REVISION_WIDTH                                                   4
#define DMA0_IIDR__REVISION_MASK                                                    (0xf << DMA0_IIDR__REVISION_POS)
#define DMA0_IIDR__REVISION_SET(x)                                                  (((x) & 0xf ) << DMA0_IIDR__REVISION_POS)
#define DMA0_IIDR__REVISION_CLEAR                                                   (~DMA0_IIDR__REVISION_MASK)

/* Field VARIANT definitions */
#define DMA0_IIDR__VARIANT_POS                                                      16
#define DMA0_IIDR__VARIANT_WIDTH                                                    4
#define DMA0_IIDR__VARIANT_MASK                                                     (0xf << DMA0_IIDR__VARIANT_POS)
#define DMA0_IIDR__VARIANT_SET(x)                                                   (((x) & 0xf ) << DMA0_IIDR__VARIANT_POS)
#define DMA0_IIDR__VARIANT_CLEAR                                                    (~DMA0_IIDR__VARIANT_MASK)

/* Field PRODUCTID definitions */
#define DMA0_IIDR__PRODUCTID_POS                                                    20
#define DMA0_IIDR__PRODUCTID_WIDTH                                                  12
#define DMA0_IIDR__PRODUCTID_MASK                                                   (0xfff << DMA0_IIDR__PRODUCTID_POS)
#define DMA0_IIDR__PRODUCTID_SET(x)                                                 (((x) & 0xfff ) << DMA0_IIDR__PRODUCTID_POS)
#define DMA0_IIDR__PRODUCTID_CLEAR                                                  (~DMA0_IIDR__PRODUCTID_MASK)


/* Register AIDR */
#define DMA0_AIDR_OFFSET                                                            0xfcc
#define DMA0_AIDR_SIZE                                                              32
#define DMA0_AIDR_RESET                                                             0x0

/* Fields for register AIDR */

/* Field ARCH_MINOR_REV definitions */
#define DMA0_AIDR__ARCH_MINOR_REV_POS                                               0
#define DMA0_AIDR__ARCH_MINOR_REV_WIDTH                                             4
#define DMA0_AIDR__ARCH_MINOR_REV_MASK                                              (0xf << DMA0_AIDR__ARCH_MINOR_REV_POS)
#define DMA0_AIDR__ARCH_MINOR_REV_SET(x)                                            (((x) & 0xf ) << DMA0_AIDR__ARCH_MINOR_REV_POS)
#define DMA0_AIDR__ARCH_MINOR_REV_CLEAR                                             (~DMA0_AIDR__ARCH_MINOR_REV_MASK)

/* Field ARCH_MAJOR_REV definitions */
#define DMA0_AIDR__ARCH_MAJOR_REV_POS                                               4
#define DMA0_AIDR__ARCH_MAJOR_REV_WIDTH                                             4
#define DMA0_AIDR__ARCH_MAJOR_REV_MASK                                              (0xf << DMA0_AIDR__ARCH_MAJOR_REV_POS)
#define DMA0_AIDR__ARCH_MAJOR_REV_SET(x)                                            (((x) & 0xf ) << DMA0_AIDR__ARCH_MAJOR_REV_POS)
#define DMA0_AIDR__ARCH_MAJOR_REV_CLEAR                                             (~DMA0_AIDR__ARCH_MAJOR_REV_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_AIDR__RAZWI_0_POS                                                      8
#define DMA0_AIDR__RAZWI_0_WIDTH                                                    24
#define DMA0_AIDR__RAZWI_0_MASK                                                     (0xffffff << DMA0_AIDR__RAZWI_0_POS)
#define DMA0_AIDR__RAZWI_0_SET(x)                                                   (((x) & 0xffffff ) << DMA0_AIDR__RAZWI_0_POS)
#define DMA0_AIDR__RAZWI_0_CLEAR                                                    (~DMA0_AIDR__RAZWI_0_MASK)


/* Register PIDR4 */
#define DMA0_PIDR4_OFFSET                                                           0xfd0
#define DMA0_PIDR4_SIZE                                                             32
#define DMA0_PIDR4_RESET                                                            0x4

/* Fields for register PIDR4 */

/* Field DES_2 definitions */
#define DMA0_PIDR4__DES_2_POS                                                       0
#define DMA0_PIDR4__DES_2_WIDTH                                                     4
#define DMA0_PIDR4__DES_2_MASK                                                      (0xf << DMA0_PIDR4__DES_2_POS)
#define DMA0_PIDR4__DES_2_SET(x)                                                    (((x) & 0xf ) << DMA0_PIDR4__DES_2_POS)
#define DMA0_PIDR4__DES_2_CLEAR                                                     (~DMA0_PIDR4__DES_2_MASK)

/* Field SIZE definitions */
#define DMA0_PIDR4__SIZE_POS                                                        4
#define DMA0_PIDR4__SIZE_WIDTH                                                      4
#define DMA0_PIDR4__SIZE_MASK                                                       (0xf << DMA0_PIDR4__SIZE_POS)
#define DMA0_PIDR4__SIZE_SET(x)                                                     (((x) & 0xf ) << DMA0_PIDR4__SIZE_POS)
#define DMA0_PIDR4__SIZE_CLEAR                                                      (~DMA0_PIDR4__SIZE_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_PIDR4__RAZWI_0_POS                                                     8
#define DMA0_PIDR4__RAZWI_0_WIDTH                                                   24
#define DMA0_PIDR4__RAZWI_0_MASK                                                    (0xffffff << DMA0_PIDR4__RAZWI_0_POS)
#define DMA0_PIDR4__RAZWI_0_SET(x)                                                  (((x) & 0xffffff ) << DMA0_PIDR4__RAZWI_0_POS)
#define DMA0_PIDR4__RAZWI_0_CLEAR                                                   (~DMA0_PIDR4__RAZWI_0_MASK)


/* Register PIDR0 */
#define DMA0_PIDR0_OFFSET                                                           0xfe0
#define DMA0_PIDR0_SIZE                                                             32
#define DMA0_PIDR0_RESET                                                            0xa0

/* Fields for register PIDR0 */

/* Field PART_0 definitions */
#define DMA0_PIDR0__PART_0_POS                                                      0
#define DMA0_PIDR0__PART_0_WIDTH                                                    8
#define DMA0_PIDR0__PART_0_MASK                                                     (0xff << DMA0_PIDR0__PART_0_POS)
#define DMA0_PIDR0__PART_0_SET(x)                                                   (((x) & 0xff ) << DMA0_PIDR0__PART_0_POS)
#define DMA0_PIDR0__PART_0_CLEAR                                                    (~DMA0_PIDR0__PART_0_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_PIDR0__RAZWI_0_POS                                                     8
#define DMA0_PIDR0__RAZWI_0_WIDTH                                                   24
#define DMA0_PIDR0__RAZWI_0_MASK                                                    (0xffffff << DMA0_PIDR0__RAZWI_0_POS)
#define DMA0_PIDR0__RAZWI_0_SET(x)                                                  (((x) & 0xffffff ) << DMA0_PIDR0__RAZWI_0_POS)
#define DMA0_PIDR0__RAZWI_0_CLEAR                                                   (~DMA0_PIDR0__RAZWI_0_MASK)


/* Register PIDR1 */
#define DMA0_PIDR1_OFFSET                                                           0xfe4
#define DMA0_PIDR1_SIZE                                                             32
#define DMA0_PIDR1_RESET                                                            0xb3

/* Fields for register PIDR1 */

/* Field PART_1 definitions */
#define DMA0_PIDR1__PART_1_POS                                                      0
#define DMA0_PIDR1__PART_1_WIDTH                                                    4
#define DMA0_PIDR1__PART_1_MASK                                                     (0xf << DMA0_PIDR1__PART_1_POS)
#define DMA0_PIDR1__PART_1_SET(x)                                                   (((x) & 0xf ) << DMA0_PIDR1__PART_1_POS)
#define DMA0_PIDR1__PART_1_CLEAR                                                    (~DMA0_PIDR1__PART_1_MASK)

/* Field DES_0 definitions */
#define DMA0_PIDR1__DES_0_POS                                                       4
#define DMA0_PIDR1__DES_0_WIDTH                                                     4
#define DMA0_PIDR1__DES_0_MASK                                                      (0xf << DMA0_PIDR1__DES_0_POS)
#define DMA0_PIDR1__DES_0_SET(x)                                                    (((x) & 0xf ) << DMA0_PIDR1__DES_0_POS)
#define DMA0_PIDR1__DES_0_CLEAR                                                     (~DMA0_PIDR1__DES_0_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_PIDR1__RAZWI_0_POS                                                     8
#define DMA0_PIDR1__RAZWI_0_WIDTH                                                   24
#define DMA0_PIDR1__RAZWI_0_MASK                                                    (0xffffff << DMA0_PIDR1__RAZWI_0_POS)
#define DMA0_PIDR1__RAZWI_0_SET(x)                                                  (((x) & 0xffffff ) << DMA0_PIDR1__RAZWI_0_POS)
#define DMA0_PIDR1__RAZWI_0_CLEAR                                                   (~DMA0_PIDR1__RAZWI_0_MASK)


/* Register PIDR2 */
#define DMA0_PIDR2_OFFSET                                                           0xfe8
#define DMA0_PIDR2_SIZE                                                             32
#define DMA0_PIDR2_RESET                                                            0xb

/* Fields for register PIDR2 */

/* Field DES_1 definitions */
#define DMA0_PIDR2__DES_1_POS                                                       0
#define DMA0_PIDR2__DES_1_WIDTH                                                     3
#define DMA0_PIDR2__DES_1_MASK                                                      (0x7 << DMA0_PIDR2__DES_1_POS)
#define DMA0_PIDR2__DES_1_SET(x)                                                    (((x) & 0x7 ) << DMA0_PIDR2__DES_1_POS)
#define DMA0_PIDR2__DES_1_CLEAR                                                     (~DMA0_PIDR2__DES_1_MASK)

/* Field JEDEC definitions */
#define DMA0_PIDR2__JEDEC_POS                                                       3
#define DMA0_PIDR2__JEDEC_WIDTH                                                     1
#define DMA0_PIDR2__JEDEC_MASK                                                      (0x1 << DMA0_PIDR2__JEDEC_POS)
#define DMA0_PIDR2__JEDEC_SET(x)                                                    (((x) & 0x1 ) << DMA0_PIDR2__JEDEC_POS)
#define DMA0_PIDR2__JEDEC_CLEAR                                                     (~DMA0_PIDR2__JEDEC_MASK)

/* Field REVISION definitions */
#define DMA0_PIDR2__REVISION_POS                                                    4
#define DMA0_PIDR2__REVISION_WIDTH                                                  4
#define DMA0_PIDR2__REVISION_MASK                                                   (0xf << DMA0_PIDR2__REVISION_POS)
#define DMA0_PIDR2__REVISION_SET(x)                                                 (((x) & 0xf ) << DMA0_PIDR2__REVISION_POS)
#define DMA0_PIDR2__REVISION_CLEAR                                                  (~DMA0_PIDR2__REVISION_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_PIDR2__RAZWI_0_POS                                                     8
#define DMA0_PIDR2__RAZWI_0_WIDTH                                                   24
#define DMA0_PIDR2__RAZWI_0_MASK                                                    (0xffffff << DMA0_PIDR2__RAZWI_0_POS)
#define DMA0_PIDR2__RAZWI_0_SET(x)                                                  (((x) & 0xffffff ) << DMA0_PIDR2__RAZWI_0_POS)
#define DMA0_PIDR2__RAZWI_0_CLEAR                                                   (~DMA0_PIDR2__RAZWI_0_MASK)


/* Register PIDR3 */
#define DMA0_PIDR3_OFFSET                                                           0xfec
#define DMA0_PIDR3_SIZE                                                             32
#define DMA0_PIDR3_RESET                                                            0x0

/* Fields for register PIDR3 */

/* Field CMOD definitions */
#define DMA0_PIDR3__CMOD_POS                                                        0
#define DMA0_PIDR3__CMOD_WIDTH                                                      4
#define DMA0_PIDR3__CMOD_MASK                                                       (0xf << DMA0_PIDR3__CMOD_POS)
#define DMA0_PIDR3__CMOD_SET(x)                                                     (((x) & 0xf ) << DMA0_PIDR3__CMOD_POS)
#define DMA0_PIDR3__CMOD_CLEAR                                                      (~DMA0_PIDR3__CMOD_MASK)

/* Field REVAND definitions */
#define DMA0_PIDR3__REVAND_POS                                                      4
#define DMA0_PIDR3__REVAND_WIDTH                                                    4
#define DMA0_PIDR3__REVAND_MASK                                                     (0xf << DMA0_PIDR3__REVAND_POS)
#define DMA0_PIDR3__REVAND_SET(x)                                                   (((x) & 0xf ) << DMA0_PIDR3__REVAND_POS)
#define DMA0_PIDR3__REVAND_CLEAR                                                    (~DMA0_PIDR3__REVAND_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_PIDR3__RAZWI_0_POS                                                     8
#define DMA0_PIDR3__RAZWI_0_WIDTH                                                   24
#define DMA0_PIDR3__RAZWI_0_MASK                                                    (0xffffff << DMA0_PIDR3__RAZWI_0_POS)
#define DMA0_PIDR3__RAZWI_0_SET(x)                                                  (((x) & 0xffffff ) << DMA0_PIDR3__RAZWI_0_POS)
#define DMA0_PIDR3__RAZWI_0_CLEAR                                                   (~DMA0_PIDR3__RAZWI_0_MASK)


/* Register CIDR0 */
#define DMA0_CIDR0_OFFSET                                                           0xff0
#define DMA0_CIDR0_SIZE                                                             32
#define DMA0_CIDR0_RESET                                                            0xd

/* Fields for register CIDR0 */

/* Field PRMBL_0 definitions */
#define DMA0_CIDR0__PRMBL_0_POS                                                     0
#define DMA0_CIDR0__PRMBL_0_WIDTH                                                   8
#define DMA0_CIDR0__PRMBL_0_MASK                                                    (0xff << DMA0_CIDR0__PRMBL_0_POS)
#define DMA0_CIDR0__PRMBL_0_SET(x)                                                  (((x) & 0xff ) << DMA0_CIDR0__PRMBL_0_POS)
#define DMA0_CIDR0__PRMBL_0_CLEAR                                                   (~DMA0_CIDR0__PRMBL_0_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_CIDR0__RAZWI_0_POS                                                     8
#define DMA0_CIDR0__RAZWI_0_WIDTH                                                   24
#define DMA0_CIDR0__RAZWI_0_MASK                                                    (0xffffff << DMA0_CIDR0__RAZWI_0_POS)
#define DMA0_CIDR0__RAZWI_0_SET(x)                                                  (((x) & 0xffffff ) << DMA0_CIDR0__RAZWI_0_POS)
#define DMA0_CIDR0__RAZWI_0_CLEAR                                                   (~DMA0_CIDR0__RAZWI_0_MASK)


/* Register CIDR1 */
#define DMA0_CIDR1_OFFSET                                                           0xff4
#define DMA0_CIDR1_SIZE                                                             32
#define DMA0_CIDR1_RESET                                                            0xf0

/* Fields for register CIDR1 */

/* Field PRMBL_1 definitions */
#define DMA0_CIDR1__PRMBL_1_POS                                                     0
#define DMA0_CIDR1__PRMBL_1_WIDTH                                                   4
#define DMA0_CIDR1__PRMBL_1_MASK                                                    (0xf << DMA0_CIDR1__PRMBL_1_POS)
#define DMA0_CIDR1__PRMBL_1_SET(x)                                                  (((x) & 0xf ) << DMA0_CIDR1__PRMBL_1_POS)
#define DMA0_CIDR1__PRMBL_1_CLEAR                                                   (~DMA0_CIDR1__PRMBL_1_MASK)

/* Field CLASS definitions */
#define DMA0_CIDR1__CLASS_POS                                                       4
#define DMA0_CIDR1__CLASS_WIDTH                                                     4
#define DMA0_CIDR1__CLASS_MASK                                                      (0xf << DMA0_CIDR1__CLASS_POS)
#define DMA0_CIDR1__CLASS_SET(x)                                                    (((x) & 0xf ) << DMA0_CIDR1__CLASS_POS)
#define DMA0_CIDR1__CLASS_CLEAR                                                     (~DMA0_CIDR1__CLASS_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_CIDR1__RAZWI_0_POS                                                     8
#define DMA0_CIDR1__RAZWI_0_WIDTH                                                   24
#define DMA0_CIDR1__RAZWI_0_MASK                                                    (0xffffff << DMA0_CIDR1__RAZWI_0_POS)
#define DMA0_CIDR1__RAZWI_0_SET(x)                                                  (((x) & 0xffffff ) << DMA0_CIDR1__RAZWI_0_POS)
#define DMA0_CIDR1__RAZWI_0_CLEAR                                                   (~DMA0_CIDR1__RAZWI_0_MASK)


/* Register CIDR2 */
#define DMA0_CIDR2_OFFSET                                                           0xff8
#define DMA0_CIDR2_SIZE                                                             32
#define DMA0_CIDR2_RESET                                                            0x5

/* Fields for register CIDR2 */

/* Field PRMBL_2 definitions */
#define DMA0_CIDR2__PRMBL_2_POS                                                     0
#define DMA0_CIDR2__PRMBL_2_WIDTH                                                   8
#define DMA0_CIDR2__PRMBL_2_MASK                                                    (0xff << DMA0_CIDR2__PRMBL_2_POS)
#define DMA0_CIDR2__PRMBL_2_SET(x)                                                  (((x) & 0xff ) << DMA0_CIDR2__PRMBL_2_POS)
#define DMA0_CIDR2__PRMBL_2_CLEAR                                                   (~DMA0_CIDR2__PRMBL_2_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_CIDR2__RAZWI_0_POS                                                     8
#define DMA0_CIDR2__RAZWI_0_WIDTH                                                   24
#define DMA0_CIDR2__RAZWI_0_MASK                                                    (0xffffff << DMA0_CIDR2__RAZWI_0_POS)
#define DMA0_CIDR2__RAZWI_0_SET(x)                                                  (((x) & 0xffffff ) << DMA0_CIDR2__RAZWI_0_POS)
#define DMA0_CIDR2__RAZWI_0_CLEAR                                                   (~DMA0_CIDR2__RAZWI_0_MASK)


/* Register CIDR3 */
#define DMA0_CIDR3_OFFSET                                                           0xffc
#define DMA0_CIDR3_SIZE                                                             32
#define DMA0_CIDR3_RESET                                                            0xb1

/* Fields for register CIDR3 */

/* Field PRMBL_3 definitions */
#define DMA0_CIDR3__PRMBL_3_POS                                                     0
#define DMA0_CIDR3__PRMBL_3_WIDTH                                                   8
#define DMA0_CIDR3__PRMBL_3_MASK                                                    (0xff << DMA0_CIDR3__PRMBL_3_POS)
#define DMA0_CIDR3__PRMBL_3_SET(x)                                                  (((x) & 0xff ) << DMA0_CIDR3__PRMBL_3_POS)
#define DMA0_CIDR3__PRMBL_3_CLEAR                                                   (~DMA0_CIDR3__PRMBL_3_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_CIDR3__RAZWI_0_POS                                                     8
#define DMA0_CIDR3__RAZWI_0_WIDTH                                                   24
#define DMA0_CIDR3__RAZWI_0_MASK                                                    (0xffffff << DMA0_CIDR3__RAZWI_0_POS)
#define DMA0_CIDR3__RAZWI_0_SET(x)                                                  (((x) & 0xffffff ) << DMA0_CIDR3__RAZWI_0_POS)
#define DMA0_CIDR3__RAZWI_0_CLEAR                                                   (~DMA0_CIDR3__RAZWI_0_MASK)


/* Register DMACH0_CH_CMD */
#define DMA0_DMACH0_CH_CMD_OFFSET                                                   0x1000
#define DMA0_DMACH0_CH_CMD_SIZE                                                     32
#define DMA0_DMACH0_CH_CMD_RESET                                                    0x0

/* Fields for register DMACH0_CH_CMD */

/* Field ENABLECMD definitions */
#define DMA0_DMACH0_CH_CMD__ENABLECMD_POS                                           0
#define DMA0_DMACH0_CH_CMD__ENABLECMD_WIDTH                                         1
#define DMA0_DMACH0_CH_CMD__ENABLECMD_MASK                                          (0x1 << DMA0_DMACH0_CH_CMD__ENABLECMD_POS)
#define DMA0_DMACH0_CH_CMD__ENABLECMD_SET(x)                                        (((x) & 0x1 ) << DMA0_DMACH0_CH_CMD__ENABLECMD_POS)
#define DMA0_DMACH0_CH_CMD__ENABLECMD_CLEAR                                         (~DMA0_DMACH0_CH_CMD__ENABLECMD_MASK)

/* Field CLEARCMD definitions */
#define DMA0_DMACH0_CH_CMD__CLEARCMD_POS                                            1
#define DMA0_DMACH0_CH_CMD__CLEARCMD_WIDTH                                          1
#define DMA0_DMACH0_CH_CMD__CLEARCMD_MASK                                           (0x1 << DMA0_DMACH0_CH_CMD__CLEARCMD_POS)
#define DMA0_DMACH0_CH_CMD__CLEARCMD_SET(x)                                         (((x) & 0x1 ) << DMA0_DMACH0_CH_CMD__CLEARCMD_POS)
#define DMA0_DMACH0_CH_CMD__CLEARCMD_CLEAR                                          (~DMA0_DMACH0_CH_CMD__CLEARCMD_MASK)

/* Field DISABLECMD definitions */
#define DMA0_DMACH0_CH_CMD__DISABLECMD_POS                                          2
#define DMA0_DMACH0_CH_CMD__DISABLECMD_WIDTH                                        1
#define DMA0_DMACH0_CH_CMD__DISABLECMD_MASK                                         (0x1 << DMA0_DMACH0_CH_CMD__DISABLECMD_POS)
#define DMA0_DMACH0_CH_CMD__DISABLECMD_SET(x)                                       (((x) & 0x1 ) << DMA0_DMACH0_CH_CMD__DISABLECMD_POS)
#define DMA0_DMACH0_CH_CMD__DISABLECMD_CLEAR                                        (~DMA0_DMACH0_CH_CMD__DISABLECMD_MASK)

/* Field STOPCMD definitions */
#define DMA0_DMACH0_CH_CMD__STOPCMD_POS                                             3
#define DMA0_DMACH0_CH_CMD__STOPCMD_WIDTH                                           1
#define DMA0_DMACH0_CH_CMD__STOPCMD_MASK                                            (0x1 << DMA0_DMACH0_CH_CMD__STOPCMD_POS)
#define DMA0_DMACH0_CH_CMD__STOPCMD_SET(x)                                          (((x) & 0x1 ) << DMA0_DMACH0_CH_CMD__STOPCMD_POS)
#define DMA0_DMACH0_CH_CMD__STOPCMD_CLEAR                                           (~DMA0_DMACH0_CH_CMD__STOPCMD_MASK)

/* Field PAUSECMD definitions */
#define DMA0_DMACH0_CH_CMD__PAUSECMD_POS                                            4
#define DMA0_DMACH0_CH_CMD__PAUSECMD_WIDTH                                          1
#define DMA0_DMACH0_CH_CMD__PAUSECMD_MASK                                           (0x1 << DMA0_DMACH0_CH_CMD__PAUSECMD_POS)
#define DMA0_DMACH0_CH_CMD__PAUSECMD_SET(x)                                         (((x) & 0x1 ) << DMA0_DMACH0_CH_CMD__PAUSECMD_POS)
#define DMA0_DMACH0_CH_CMD__PAUSECMD_CLEAR                                          (~DMA0_DMACH0_CH_CMD__PAUSECMD_MASK)

/* Field RESUMECMD definitions */
#define DMA0_DMACH0_CH_CMD__RESUMECMD_POS                                           5
#define DMA0_DMACH0_CH_CMD__RESUMECMD_WIDTH                                         1
#define DMA0_DMACH0_CH_CMD__RESUMECMD_MASK                                          (0x1 << DMA0_DMACH0_CH_CMD__RESUMECMD_POS)
#define DMA0_DMACH0_CH_CMD__RESUMECMD_SET(x)                                        (((x) & 0x1 ) << DMA0_DMACH0_CH_CMD__RESUMECMD_POS)
#define DMA0_DMACH0_CH_CMD__RESUMECMD_CLEAR                                         (~DMA0_DMACH0_CH_CMD__RESUMECMD_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_CMD__RAZWI_0_POS                                             6
#define DMA0_DMACH0_CH_CMD__RAZWI_0_WIDTH                                           10
#define DMA0_DMACH0_CH_CMD__RAZWI_0_MASK                                            (0x3ff << DMA0_DMACH0_CH_CMD__RAZWI_0_POS)
#define DMA0_DMACH0_CH_CMD__RAZWI_0_SET(x)                                          (((x) & 0x3ff ) << DMA0_DMACH0_CH_CMD__RAZWI_0_POS)
#define DMA0_DMACH0_CH_CMD__RAZWI_0_CLEAR                                           (~DMA0_DMACH0_CH_CMD__RAZWI_0_MASK)

/* Field SRCSWTRIGINREQ definitions */
#define DMA0_DMACH0_CH_CMD__SRCSWTRIGINREQ_POS                                      16
#define DMA0_DMACH0_CH_CMD__SRCSWTRIGINREQ_WIDTH                                    1
#define DMA0_DMACH0_CH_CMD__SRCSWTRIGINREQ_MASK                                     (0x1 << DMA0_DMACH0_CH_CMD__SRCSWTRIGINREQ_POS)
#define DMA0_DMACH0_CH_CMD__SRCSWTRIGINREQ_SET(x)                                   (((x) & 0x1 ) << DMA0_DMACH0_CH_CMD__SRCSWTRIGINREQ_POS)
#define DMA0_DMACH0_CH_CMD__SRCSWTRIGINREQ_CLEAR                                    (~DMA0_DMACH0_CH_CMD__SRCSWTRIGINREQ_MASK)

/* Field SRCSWTRIGINTYPE definitions */
#define DMA0_DMACH0_CH_CMD__SRCSWTRIGINTYPE_POS                                     17
#define DMA0_DMACH0_CH_CMD__SRCSWTRIGINTYPE_WIDTH                                   2
#define DMA0_DMACH0_CH_CMD__SRCSWTRIGINTYPE_MASK                                    (0x3 << DMA0_DMACH0_CH_CMD__SRCSWTRIGINTYPE_POS)
#define DMA0_DMACH0_CH_CMD__SRCSWTRIGINTYPE_SET(x)                                  (((x) & 0x3 ) << DMA0_DMACH0_CH_CMD__SRCSWTRIGINTYPE_POS)
#define DMA0_DMACH0_CH_CMD__SRCSWTRIGINTYPE_CLEAR                                   (~DMA0_DMACH0_CH_CMD__SRCSWTRIGINTYPE_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMACH0_CH_CMD__RAZWI_1_POS                                             19
#define DMA0_DMACH0_CH_CMD__RAZWI_1_WIDTH                                           1
#define DMA0_DMACH0_CH_CMD__RAZWI_1_MASK                                            (0x1 << DMA0_DMACH0_CH_CMD__RAZWI_1_POS)
#define DMA0_DMACH0_CH_CMD__RAZWI_1_SET(x)                                          (((x) & 0x1 ) << DMA0_DMACH0_CH_CMD__RAZWI_1_POS)
#define DMA0_DMACH0_CH_CMD__RAZWI_1_CLEAR                                           (~DMA0_DMACH0_CH_CMD__RAZWI_1_MASK)

/* Field DESSWTRIGINREQ definitions */
#define DMA0_DMACH0_CH_CMD__DESSWTRIGINREQ_POS                                      20
#define DMA0_DMACH0_CH_CMD__DESSWTRIGINREQ_WIDTH                                    1
#define DMA0_DMACH0_CH_CMD__DESSWTRIGINREQ_MASK                                     (0x1 << DMA0_DMACH0_CH_CMD__DESSWTRIGINREQ_POS)
#define DMA0_DMACH0_CH_CMD__DESSWTRIGINREQ_SET(x)                                   (((x) & 0x1 ) << DMA0_DMACH0_CH_CMD__DESSWTRIGINREQ_POS)
#define DMA0_DMACH0_CH_CMD__DESSWTRIGINREQ_CLEAR                                    (~DMA0_DMACH0_CH_CMD__DESSWTRIGINREQ_MASK)

/* Field DESSWTRIGINTYPE definitions */
#define DMA0_DMACH0_CH_CMD__DESSWTRIGINTYPE_POS                                     21
#define DMA0_DMACH0_CH_CMD__DESSWTRIGINTYPE_WIDTH                                   2
#define DMA0_DMACH0_CH_CMD__DESSWTRIGINTYPE_MASK                                    (0x3 << DMA0_DMACH0_CH_CMD__DESSWTRIGINTYPE_POS)
#define DMA0_DMACH0_CH_CMD__DESSWTRIGINTYPE_SET(x)                                  (((x) & 0x3 ) << DMA0_DMACH0_CH_CMD__DESSWTRIGINTYPE_POS)
#define DMA0_DMACH0_CH_CMD__DESSWTRIGINTYPE_CLEAR                                   (~DMA0_DMACH0_CH_CMD__DESSWTRIGINTYPE_MASK)

/* Field RAZWI_2 definitions */
#define DMA0_DMACH0_CH_CMD__RAZWI_2_POS                                             23
#define DMA0_DMACH0_CH_CMD__RAZWI_2_WIDTH                                           1
#define DMA0_DMACH0_CH_CMD__RAZWI_2_MASK                                            (0x1 << DMA0_DMACH0_CH_CMD__RAZWI_2_POS)
#define DMA0_DMACH0_CH_CMD__RAZWI_2_SET(x)                                          (((x) & 0x1 ) << DMA0_DMACH0_CH_CMD__RAZWI_2_POS)
#define DMA0_DMACH0_CH_CMD__RAZWI_2_CLEAR                                           (~DMA0_DMACH0_CH_CMD__RAZWI_2_MASK)

/* Field SWTRIGOUTACK definitions */
#define DMA0_DMACH0_CH_CMD__SWTRIGOUTACK_POS                                        24
#define DMA0_DMACH0_CH_CMD__SWTRIGOUTACK_WIDTH                                      1
#define DMA0_DMACH0_CH_CMD__SWTRIGOUTACK_MASK                                       (0x1 << DMA0_DMACH0_CH_CMD__SWTRIGOUTACK_POS)
#define DMA0_DMACH0_CH_CMD__SWTRIGOUTACK_SET(x)                                     (((x) & 0x1 ) << DMA0_DMACH0_CH_CMD__SWTRIGOUTACK_POS)
#define DMA0_DMACH0_CH_CMD__SWTRIGOUTACK_CLEAR                                      (~DMA0_DMACH0_CH_CMD__SWTRIGOUTACK_MASK)

/* Field RAZWI_3 definitions */
#define DMA0_DMACH0_CH_CMD__RAZWI_3_POS                                             25
#define DMA0_DMACH0_CH_CMD__RAZWI_3_WIDTH                                           7
#define DMA0_DMACH0_CH_CMD__RAZWI_3_MASK                                            (0x7f << DMA0_DMACH0_CH_CMD__RAZWI_3_POS)
#define DMA0_DMACH0_CH_CMD__RAZWI_3_SET(x)                                          (((x) & 0x7f ) << DMA0_DMACH0_CH_CMD__RAZWI_3_POS)
#define DMA0_DMACH0_CH_CMD__RAZWI_3_CLEAR                                           (~DMA0_DMACH0_CH_CMD__RAZWI_3_MASK)


/* Register DMACH0_CH_STATUS */
#define DMA0_DMACH0_CH_STATUS_OFFSET                                                0x1004
#define DMA0_DMACH0_CH_STATUS_SIZE                                                  32
#define DMA0_DMACH0_CH_STATUS_RESET                                                 0x0

/* Fields for register DMACH0_CH_STATUS */

/* Field INTR_DONE definitions */
#define DMA0_DMACH0_CH_STATUS__INTR_DONE_POS                                        0
#define DMA0_DMACH0_CH_STATUS__INTR_DONE_WIDTH                                      1
#define DMA0_DMACH0_CH_STATUS__INTR_DONE_MASK                                       (0x1 << DMA0_DMACH0_CH_STATUS__INTR_DONE_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_DONE_SET(x)                                     (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__INTR_DONE_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_DONE_CLEAR                                      (~DMA0_DMACH0_CH_STATUS__INTR_DONE_MASK)

/* Field INTR_ERR definitions */
#define DMA0_DMACH0_CH_STATUS__INTR_ERR_POS                                         1
#define DMA0_DMACH0_CH_STATUS__INTR_ERR_WIDTH                                       1
#define DMA0_DMACH0_CH_STATUS__INTR_ERR_MASK                                        (0x1 << DMA0_DMACH0_CH_STATUS__INTR_ERR_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_ERR_SET(x)                                      (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__INTR_ERR_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_ERR_CLEAR                                       (~DMA0_DMACH0_CH_STATUS__INTR_ERR_MASK)

/* Field INTR_DISABLED definitions */
#define DMA0_DMACH0_CH_STATUS__INTR_DISABLED_POS                                    2
#define DMA0_DMACH0_CH_STATUS__INTR_DISABLED_WIDTH                                  1
#define DMA0_DMACH0_CH_STATUS__INTR_DISABLED_MASK                                   (0x1 << DMA0_DMACH0_CH_STATUS__INTR_DISABLED_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_DISABLED_SET(x)                                 (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__INTR_DISABLED_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_DISABLED_CLEAR                                  (~DMA0_DMACH0_CH_STATUS__INTR_DISABLED_MASK)

/* Field INTR_STOPPED definitions */
#define DMA0_DMACH0_CH_STATUS__INTR_STOPPED_POS                                     3
#define DMA0_DMACH0_CH_STATUS__INTR_STOPPED_WIDTH                                   1
#define DMA0_DMACH0_CH_STATUS__INTR_STOPPED_MASK                                    (0x1 << DMA0_DMACH0_CH_STATUS__INTR_STOPPED_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_STOPPED_SET(x)                                  (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__INTR_STOPPED_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_STOPPED_CLEAR                                   (~DMA0_DMACH0_CH_STATUS__INTR_STOPPED_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_STATUS__RAZWI_0_POS                                          4
#define DMA0_DMACH0_CH_STATUS__RAZWI_0_WIDTH                                        4
#define DMA0_DMACH0_CH_STATUS__RAZWI_0_MASK                                         (0xf << DMA0_DMACH0_CH_STATUS__RAZWI_0_POS)
#define DMA0_DMACH0_CH_STATUS__RAZWI_0_SET(x)                                       (((x) & 0xf ) << DMA0_DMACH0_CH_STATUS__RAZWI_0_POS)
#define DMA0_DMACH0_CH_STATUS__RAZWI_0_CLEAR                                        (~DMA0_DMACH0_CH_STATUS__RAZWI_0_MASK)

/* Field INTR_SRCTRIGINWAIT definitions */
#define DMA0_DMACH0_CH_STATUS__INTR_SRCTRIGINWAIT_POS                               8
#define DMA0_DMACH0_CH_STATUS__INTR_SRCTRIGINWAIT_WIDTH                             1
#define DMA0_DMACH0_CH_STATUS__INTR_SRCTRIGINWAIT_MASK                              (0x1 << DMA0_DMACH0_CH_STATUS__INTR_SRCTRIGINWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_SRCTRIGINWAIT_SET(x)                            (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__INTR_SRCTRIGINWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_SRCTRIGINWAIT_CLEAR                             (~DMA0_DMACH0_CH_STATUS__INTR_SRCTRIGINWAIT_MASK)

/* Field INTR_DESTRIGINWAIT definitions */
#define DMA0_DMACH0_CH_STATUS__INTR_DESTRIGINWAIT_POS                               9
#define DMA0_DMACH0_CH_STATUS__INTR_DESTRIGINWAIT_WIDTH                             1
#define DMA0_DMACH0_CH_STATUS__INTR_DESTRIGINWAIT_MASK                              (0x1 << DMA0_DMACH0_CH_STATUS__INTR_DESTRIGINWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_DESTRIGINWAIT_SET(x)                            (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__INTR_DESTRIGINWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_DESTRIGINWAIT_CLEAR                             (~DMA0_DMACH0_CH_STATUS__INTR_DESTRIGINWAIT_MASK)

/* Field INTR_TRIGOUTACKWAIT definitions */
#define DMA0_DMACH0_CH_STATUS__INTR_TRIGOUTACKWAIT_POS                              10
#define DMA0_DMACH0_CH_STATUS__INTR_TRIGOUTACKWAIT_WIDTH                            1
#define DMA0_DMACH0_CH_STATUS__INTR_TRIGOUTACKWAIT_MASK                             (0x1 << DMA0_DMACH0_CH_STATUS__INTR_TRIGOUTACKWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_TRIGOUTACKWAIT_SET(x)                           (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__INTR_TRIGOUTACKWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__INTR_TRIGOUTACKWAIT_CLEAR                            (~DMA0_DMACH0_CH_STATUS__INTR_TRIGOUTACKWAIT_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMACH0_CH_STATUS__RAZWI_1_POS                                          11
#define DMA0_DMACH0_CH_STATUS__RAZWI_1_WIDTH                                        5
#define DMA0_DMACH0_CH_STATUS__RAZWI_1_MASK                                         (0x1f << DMA0_DMACH0_CH_STATUS__RAZWI_1_POS)
#define DMA0_DMACH0_CH_STATUS__RAZWI_1_SET(x)                                       (((x) & 0x1f ) << DMA0_DMACH0_CH_STATUS__RAZWI_1_POS)
#define DMA0_DMACH0_CH_STATUS__RAZWI_1_CLEAR                                        (~DMA0_DMACH0_CH_STATUS__RAZWI_1_MASK)

/* Field STAT_DONE definitions */
#define DMA0_DMACH0_CH_STATUS__STAT_DONE_POS                                        16
#define DMA0_DMACH0_CH_STATUS__STAT_DONE_WIDTH                                      1
#define DMA0_DMACH0_CH_STATUS__STAT_DONE_MASK                                       (0x1 << DMA0_DMACH0_CH_STATUS__STAT_DONE_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_DONE_SET(x)                                     (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__STAT_DONE_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_DONE_CLEAR                                      (~DMA0_DMACH0_CH_STATUS__STAT_DONE_MASK)

/* Field STAT_ERR definitions */
#define DMA0_DMACH0_CH_STATUS__STAT_ERR_POS                                         17
#define DMA0_DMACH0_CH_STATUS__STAT_ERR_WIDTH                                       1
#define DMA0_DMACH0_CH_STATUS__STAT_ERR_MASK                                        (0x1 << DMA0_DMACH0_CH_STATUS__STAT_ERR_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_ERR_SET(x)                                      (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__STAT_ERR_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_ERR_CLEAR                                       (~DMA0_DMACH0_CH_STATUS__STAT_ERR_MASK)

/* Field STAT_DISABLED definitions */
#define DMA0_DMACH0_CH_STATUS__STAT_DISABLED_POS                                    18
#define DMA0_DMACH0_CH_STATUS__STAT_DISABLED_WIDTH                                  1
#define DMA0_DMACH0_CH_STATUS__STAT_DISABLED_MASK                                   (0x1 << DMA0_DMACH0_CH_STATUS__STAT_DISABLED_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_DISABLED_SET(x)                                 (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__STAT_DISABLED_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_DISABLED_CLEAR                                  (~DMA0_DMACH0_CH_STATUS__STAT_DISABLED_MASK)

/* Field STAT_STOPPED definitions */
#define DMA0_DMACH0_CH_STATUS__STAT_STOPPED_POS                                     19
#define DMA0_DMACH0_CH_STATUS__STAT_STOPPED_WIDTH                                   1
#define DMA0_DMACH0_CH_STATUS__STAT_STOPPED_MASK                                    (0x1 << DMA0_DMACH0_CH_STATUS__STAT_STOPPED_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_STOPPED_SET(x)                                  (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__STAT_STOPPED_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_STOPPED_CLEAR                                   (~DMA0_DMACH0_CH_STATUS__STAT_STOPPED_MASK)

/* Field STAT_PAUSED definitions */
#define DMA0_DMACH0_CH_STATUS__STAT_PAUSED_POS                                      20
#define DMA0_DMACH0_CH_STATUS__STAT_PAUSED_WIDTH                                    1
#define DMA0_DMACH0_CH_STATUS__STAT_PAUSED_MASK                                     (0x1 << DMA0_DMACH0_CH_STATUS__STAT_PAUSED_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_PAUSED_SET(x)                                   (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__STAT_PAUSED_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_PAUSED_CLEAR                                    (~DMA0_DMACH0_CH_STATUS__STAT_PAUSED_MASK)

/* Field STAT_RESUMEWAIT definitions */
#define DMA0_DMACH0_CH_STATUS__STAT_RESUMEWAIT_POS                                  21
#define DMA0_DMACH0_CH_STATUS__STAT_RESUMEWAIT_WIDTH                                1
#define DMA0_DMACH0_CH_STATUS__STAT_RESUMEWAIT_MASK                                 (0x1 << DMA0_DMACH0_CH_STATUS__STAT_RESUMEWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_RESUMEWAIT_SET(x)                               (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__STAT_RESUMEWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_RESUMEWAIT_CLEAR                                (~DMA0_DMACH0_CH_STATUS__STAT_RESUMEWAIT_MASK)

/* Field RAZWI_2 definitions */
#define DMA0_DMACH0_CH_STATUS__RAZWI_2_POS                                          22
#define DMA0_DMACH0_CH_STATUS__RAZWI_2_WIDTH                                        2
#define DMA0_DMACH0_CH_STATUS__RAZWI_2_MASK                                         (0x3 << DMA0_DMACH0_CH_STATUS__RAZWI_2_POS)
#define DMA0_DMACH0_CH_STATUS__RAZWI_2_SET(x)                                       (((x) & 0x3 ) << DMA0_DMACH0_CH_STATUS__RAZWI_2_POS)
#define DMA0_DMACH0_CH_STATUS__RAZWI_2_CLEAR                                        (~DMA0_DMACH0_CH_STATUS__RAZWI_2_MASK)

/* Field STAT_SRCTRIGINWAIT definitions */
#define DMA0_DMACH0_CH_STATUS__STAT_SRCTRIGINWAIT_POS                               24
#define DMA0_DMACH0_CH_STATUS__STAT_SRCTRIGINWAIT_WIDTH                             1
#define DMA0_DMACH0_CH_STATUS__STAT_SRCTRIGINWAIT_MASK                              (0x1 << DMA0_DMACH0_CH_STATUS__STAT_SRCTRIGINWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_SRCTRIGINWAIT_SET(x)                            (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__STAT_SRCTRIGINWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_SRCTRIGINWAIT_CLEAR                             (~DMA0_DMACH0_CH_STATUS__STAT_SRCTRIGINWAIT_MASK)

/* Field STAT_DESTRIGINWAIT definitions */
#define DMA0_DMACH0_CH_STATUS__STAT_DESTRIGINWAIT_POS                               25
#define DMA0_DMACH0_CH_STATUS__STAT_DESTRIGINWAIT_WIDTH                             1
#define DMA0_DMACH0_CH_STATUS__STAT_DESTRIGINWAIT_MASK                              (0x1 << DMA0_DMACH0_CH_STATUS__STAT_DESTRIGINWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_DESTRIGINWAIT_SET(x)                            (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__STAT_DESTRIGINWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_DESTRIGINWAIT_CLEAR                             (~DMA0_DMACH0_CH_STATUS__STAT_DESTRIGINWAIT_MASK)

/* Field STAT_TRIGOUTACKWAIT definitions */
#define DMA0_DMACH0_CH_STATUS__STAT_TRIGOUTACKWAIT_POS                              26
#define DMA0_DMACH0_CH_STATUS__STAT_TRIGOUTACKWAIT_WIDTH                            1
#define DMA0_DMACH0_CH_STATUS__STAT_TRIGOUTACKWAIT_MASK                             (0x1 << DMA0_DMACH0_CH_STATUS__STAT_TRIGOUTACKWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_TRIGOUTACKWAIT_SET(x)                           (((x) & 0x1 ) << DMA0_DMACH0_CH_STATUS__STAT_TRIGOUTACKWAIT_POS)
#define DMA0_DMACH0_CH_STATUS__STAT_TRIGOUTACKWAIT_CLEAR                            (~DMA0_DMACH0_CH_STATUS__STAT_TRIGOUTACKWAIT_MASK)

/* Field RAZWI_3 definitions */
#define DMA0_DMACH0_CH_STATUS__RAZWI_3_POS                                          27
#define DMA0_DMACH0_CH_STATUS__RAZWI_3_WIDTH                                        5
#define DMA0_DMACH0_CH_STATUS__RAZWI_3_MASK                                         (0x1f << DMA0_DMACH0_CH_STATUS__RAZWI_3_POS)
#define DMA0_DMACH0_CH_STATUS__RAZWI_3_SET(x)                                       (((x) & 0x1f ) << DMA0_DMACH0_CH_STATUS__RAZWI_3_POS)
#define DMA0_DMACH0_CH_STATUS__RAZWI_3_CLEAR                                        (~DMA0_DMACH0_CH_STATUS__RAZWI_3_MASK)


/* Register DMACH0_CH_INTREN */
#define DMA0_DMACH0_CH_INTREN_OFFSET                                                0x1008
#define DMA0_DMACH0_CH_INTREN_SIZE                                                  32
#define DMA0_DMACH0_CH_INTREN_RESET                                                 0x0

/* Fields for register DMACH0_CH_INTREN */

/* Field INTREN_DONE definitions */
#define DMA0_DMACH0_CH_INTREN__INTREN_DONE_POS                                      0
#define DMA0_DMACH0_CH_INTREN__INTREN_DONE_WIDTH                                    1
#define DMA0_DMACH0_CH_INTREN__INTREN_DONE_MASK                                     (0x1 << DMA0_DMACH0_CH_INTREN__INTREN_DONE_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_DONE_SET(x)                                   (((x) & 0x1 ) << DMA0_DMACH0_CH_INTREN__INTREN_DONE_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_DONE_CLEAR                                    (~DMA0_DMACH0_CH_INTREN__INTREN_DONE_MASK)

/* Field INTREN_ERR definitions */
#define DMA0_DMACH0_CH_INTREN__INTREN_ERR_POS                                       1
#define DMA0_DMACH0_CH_INTREN__INTREN_ERR_WIDTH                                     1
#define DMA0_DMACH0_CH_INTREN__INTREN_ERR_MASK                                      (0x1 << DMA0_DMACH0_CH_INTREN__INTREN_ERR_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_ERR_SET(x)                                    (((x) & 0x1 ) << DMA0_DMACH0_CH_INTREN__INTREN_ERR_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_ERR_CLEAR                                     (~DMA0_DMACH0_CH_INTREN__INTREN_ERR_MASK)

/* Field INTREN_DISABLED definitions */
#define DMA0_DMACH0_CH_INTREN__INTREN_DISABLED_POS                                  2
#define DMA0_DMACH0_CH_INTREN__INTREN_DISABLED_WIDTH                                1
#define DMA0_DMACH0_CH_INTREN__INTREN_DISABLED_MASK                                 (0x1 << DMA0_DMACH0_CH_INTREN__INTREN_DISABLED_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_DISABLED_SET(x)                               (((x) & 0x1 ) << DMA0_DMACH0_CH_INTREN__INTREN_DISABLED_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_DISABLED_CLEAR                                (~DMA0_DMACH0_CH_INTREN__INTREN_DISABLED_MASK)

/* Field INTREN_STOPPED definitions */
#define DMA0_DMACH0_CH_INTREN__INTREN_STOPPED_POS                                   3
#define DMA0_DMACH0_CH_INTREN__INTREN_STOPPED_WIDTH                                 1
#define DMA0_DMACH0_CH_INTREN__INTREN_STOPPED_MASK                                  (0x1 << DMA0_DMACH0_CH_INTREN__INTREN_STOPPED_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_STOPPED_SET(x)                                (((x) & 0x1 ) << DMA0_DMACH0_CH_INTREN__INTREN_STOPPED_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_STOPPED_CLEAR                                 (~DMA0_DMACH0_CH_INTREN__INTREN_STOPPED_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_INTREN__RAZWI_0_POS                                          4
#define DMA0_DMACH0_CH_INTREN__RAZWI_0_WIDTH                                        4
#define DMA0_DMACH0_CH_INTREN__RAZWI_0_MASK                                         (0xf << DMA0_DMACH0_CH_INTREN__RAZWI_0_POS)
#define DMA0_DMACH0_CH_INTREN__RAZWI_0_SET(x)                                       (((x) & 0xf ) << DMA0_DMACH0_CH_INTREN__RAZWI_0_POS)
#define DMA0_DMACH0_CH_INTREN__RAZWI_0_CLEAR                                        (~DMA0_DMACH0_CH_INTREN__RAZWI_0_MASK)

/* Field INTREN_SRCTRIGINWAIT definitions */
#define DMA0_DMACH0_CH_INTREN__INTREN_SRCTRIGINWAIT_POS                             8
#define DMA0_DMACH0_CH_INTREN__INTREN_SRCTRIGINWAIT_WIDTH                           1
#define DMA0_DMACH0_CH_INTREN__INTREN_SRCTRIGINWAIT_MASK                            (0x1 << DMA0_DMACH0_CH_INTREN__INTREN_SRCTRIGINWAIT_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_SRCTRIGINWAIT_SET(x)                          (((x) & 0x1 ) << DMA0_DMACH0_CH_INTREN__INTREN_SRCTRIGINWAIT_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_SRCTRIGINWAIT_CLEAR                           (~DMA0_DMACH0_CH_INTREN__INTREN_SRCTRIGINWAIT_MASK)

/* Field INTREN_DESTRIGINWAIT definitions */
#define DMA0_DMACH0_CH_INTREN__INTREN_DESTRIGINWAIT_POS                             9
#define DMA0_DMACH0_CH_INTREN__INTREN_DESTRIGINWAIT_WIDTH                           1
#define DMA0_DMACH0_CH_INTREN__INTREN_DESTRIGINWAIT_MASK                            (0x1 << DMA0_DMACH0_CH_INTREN__INTREN_DESTRIGINWAIT_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_DESTRIGINWAIT_SET(x)                          (((x) & 0x1 ) << DMA0_DMACH0_CH_INTREN__INTREN_DESTRIGINWAIT_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_DESTRIGINWAIT_CLEAR                           (~DMA0_DMACH0_CH_INTREN__INTREN_DESTRIGINWAIT_MASK)

/* Field INTREN_TRIGOUTACKWAIT definitions */
#define DMA0_DMACH0_CH_INTREN__INTREN_TRIGOUTACKWAIT_POS                            10
#define DMA0_DMACH0_CH_INTREN__INTREN_TRIGOUTACKWAIT_WIDTH                          1
#define DMA0_DMACH0_CH_INTREN__INTREN_TRIGOUTACKWAIT_MASK                           (0x1 << DMA0_DMACH0_CH_INTREN__INTREN_TRIGOUTACKWAIT_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_TRIGOUTACKWAIT_SET(x)                         (((x) & 0x1 ) << DMA0_DMACH0_CH_INTREN__INTREN_TRIGOUTACKWAIT_POS)
#define DMA0_DMACH0_CH_INTREN__INTREN_TRIGOUTACKWAIT_CLEAR                          (~DMA0_DMACH0_CH_INTREN__INTREN_TRIGOUTACKWAIT_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMACH0_CH_INTREN__RAZWI_1_POS                                          11
#define DMA0_DMACH0_CH_INTREN__RAZWI_1_WIDTH                                        21
#define DMA0_DMACH0_CH_INTREN__RAZWI_1_MASK                                         (0x1fffff << DMA0_DMACH0_CH_INTREN__RAZWI_1_POS)
#define DMA0_DMACH0_CH_INTREN__RAZWI_1_SET(x)                                       (((x) & 0x1fffff ) << DMA0_DMACH0_CH_INTREN__RAZWI_1_POS)
#define DMA0_DMACH0_CH_INTREN__RAZWI_1_CLEAR                                        (~DMA0_DMACH0_CH_INTREN__RAZWI_1_MASK)


/* Register DMACH0_CH_CTRL */
#define DMA0_DMACH0_CH_CTRL_OFFSET                                                  0x100c
#define DMA0_DMACH0_CH_CTRL_SIZE                                                    32
#define DMA0_DMACH0_CH_CTRL_RESET                                                   0x200200

/* Fields for register DMACH0_CH_CTRL */

/* Field TRANSIZE definitions */
#define DMA0_DMACH0_CH_CTRL__TRANSIZE_POS                                           0
#define DMA0_DMACH0_CH_CTRL__TRANSIZE_WIDTH                                         3
#define DMA0_DMACH0_CH_CTRL__TRANSIZE_MASK                                          (0x7 << DMA0_DMACH0_CH_CTRL__TRANSIZE_POS)
#define DMA0_DMACH0_CH_CTRL__TRANSIZE_SET(x)                                        (((x) & 0x7 ) << DMA0_DMACH0_CH_CTRL__TRANSIZE_POS)
#define DMA0_DMACH0_CH_CTRL__TRANSIZE_CLEAR                                         (~DMA0_DMACH0_CH_CTRL__TRANSIZE_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_CTRL__RAZWI_0_POS                                            3
#define DMA0_DMACH0_CH_CTRL__RAZWI_0_WIDTH                                          1
#define DMA0_DMACH0_CH_CTRL__RAZWI_0_MASK                                           (0x1 << DMA0_DMACH0_CH_CTRL__RAZWI_0_POS)
#define DMA0_DMACH0_CH_CTRL__RAZWI_0_SET(x)                                         (((x) & 0x1 ) << DMA0_DMACH0_CH_CTRL__RAZWI_0_POS)
#define DMA0_DMACH0_CH_CTRL__RAZWI_0_CLEAR                                          (~DMA0_DMACH0_CH_CTRL__RAZWI_0_MASK)

/* Field CHPRIO definitions */
#define DMA0_DMACH0_CH_CTRL__CHPRIO_POS                                             4
#define DMA0_DMACH0_CH_CTRL__CHPRIO_WIDTH                                           4
#define DMA0_DMACH0_CH_CTRL__CHPRIO_MASK                                            (0xf << DMA0_DMACH0_CH_CTRL__CHPRIO_POS)
#define DMA0_DMACH0_CH_CTRL__CHPRIO_SET(x)                                          (((x) & 0xf ) << DMA0_DMACH0_CH_CTRL__CHPRIO_POS)
#define DMA0_DMACH0_CH_CTRL__CHPRIO_CLEAR                                           (~DMA0_DMACH0_CH_CTRL__CHPRIO_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMACH0_CH_CTRL__RAZWI_1_POS                                            8
#define DMA0_DMACH0_CH_CTRL__RAZWI_1_WIDTH                                          1
#define DMA0_DMACH0_CH_CTRL__RAZWI_1_MASK                                           (0x1 << DMA0_DMACH0_CH_CTRL__RAZWI_1_POS)
#define DMA0_DMACH0_CH_CTRL__RAZWI_1_SET(x)                                         (((x) & 0x1 ) << DMA0_DMACH0_CH_CTRL__RAZWI_1_POS)
#define DMA0_DMACH0_CH_CTRL__RAZWI_1_CLEAR                                          (~DMA0_DMACH0_CH_CTRL__RAZWI_1_MASK)

/* Field XTYPE definitions */
#define DMA0_DMACH0_CH_CTRL__XTYPE_POS                                              9
#define DMA0_DMACH0_CH_CTRL__XTYPE_WIDTH                                            3
#define DMA0_DMACH0_CH_CTRL__XTYPE_MASK                                             (0x7 << DMA0_DMACH0_CH_CTRL__XTYPE_POS)
#define DMA0_DMACH0_CH_CTRL__XTYPE_SET(x)                                           (((x) & 0x7 ) << DMA0_DMACH0_CH_CTRL__XTYPE_POS)
#define DMA0_DMACH0_CH_CTRL__XTYPE_CLEAR                                            (~DMA0_DMACH0_CH_CTRL__XTYPE_MASK)

/* Field YTYPE definitions */
#define DMA0_DMACH0_CH_CTRL__YTYPE_POS                                              12
#define DMA0_DMACH0_CH_CTRL__YTYPE_WIDTH                                            3
#define DMA0_DMACH0_CH_CTRL__YTYPE_MASK                                             (0x7 << DMA0_DMACH0_CH_CTRL__YTYPE_POS)
#define DMA0_DMACH0_CH_CTRL__YTYPE_SET(x)                                           (((x) & 0x7 ) << DMA0_DMACH0_CH_CTRL__YTYPE_POS)
#define DMA0_DMACH0_CH_CTRL__YTYPE_CLEAR                                            (~DMA0_DMACH0_CH_CTRL__YTYPE_MASK)

/* Field RAZWI_2 definitions */
#define DMA0_DMACH0_CH_CTRL__RAZWI_2_POS                                            15
#define DMA0_DMACH0_CH_CTRL__RAZWI_2_WIDTH                                          3
#define DMA0_DMACH0_CH_CTRL__RAZWI_2_MASK                                           (0x7 << DMA0_DMACH0_CH_CTRL__RAZWI_2_POS)
#define DMA0_DMACH0_CH_CTRL__RAZWI_2_SET(x)                                         (((x) & 0x7 ) << DMA0_DMACH0_CH_CTRL__RAZWI_2_POS)
#define DMA0_DMACH0_CH_CTRL__RAZWI_2_CLEAR                                          (~DMA0_DMACH0_CH_CTRL__RAZWI_2_MASK)

/* Field REGRELOADTYPE definitions */
#define DMA0_DMACH0_CH_CTRL__REGRELOADTYPE_POS                                      18
#define DMA0_DMACH0_CH_CTRL__REGRELOADTYPE_WIDTH                                    3
#define DMA0_DMACH0_CH_CTRL__REGRELOADTYPE_MASK                                     (0x7 << DMA0_DMACH0_CH_CTRL__REGRELOADTYPE_POS)
#define DMA0_DMACH0_CH_CTRL__REGRELOADTYPE_SET(x)                                   (((x) & 0x7 ) << DMA0_DMACH0_CH_CTRL__REGRELOADTYPE_POS)
#define DMA0_DMACH0_CH_CTRL__REGRELOADTYPE_CLEAR                                    (~DMA0_DMACH0_CH_CTRL__REGRELOADTYPE_MASK)

/* Field DONETYPE definitions */
#define DMA0_DMACH0_CH_CTRL__DONETYPE_POS                                           21
#define DMA0_DMACH0_CH_CTRL__DONETYPE_WIDTH                                         3
#define DMA0_DMACH0_CH_CTRL__DONETYPE_MASK                                          (0x7 << DMA0_DMACH0_CH_CTRL__DONETYPE_POS)
#define DMA0_DMACH0_CH_CTRL__DONETYPE_SET(x)                                        (((x) & 0x7 ) << DMA0_DMACH0_CH_CTRL__DONETYPE_POS)
#define DMA0_DMACH0_CH_CTRL__DONETYPE_CLEAR                                         (~DMA0_DMACH0_CH_CTRL__DONETYPE_MASK)

/* Field DONEPAUSEEN definitions */
#define DMA0_DMACH0_CH_CTRL__DONEPAUSEEN_POS                                        24
#define DMA0_DMACH0_CH_CTRL__DONEPAUSEEN_WIDTH                                      1
#define DMA0_DMACH0_CH_CTRL__DONEPAUSEEN_MASK                                       (0x1 << DMA0_DMACH0_CH_CTRL__DONEPAUSEEN_POS)
#define DMA0_DMACH0_CH_CTRL__DONEPAUSEEN_SET(x)                                     (((x) & 0x1 ) << DMA0_DMACH0_CH_CTRL__DONEPAUSEEN_POS)
#define DMA0_DMACH0_CH_CTRL__DONEPAUSEEN_CLEAR                                      (~DMA0_DMACH0_CH_CTRL__DONEPAUSEEN_MASK)

/* Field USESRCTRIGIN definitions */
#define DMA0_DMACH0_CH_CTRL__USESRCTRIGIN_POS                                       25
#define DMA0_DMACH0_CH_CTRL__USESRCTRIGIN_WIDTH                                     1
#define DMA0_DMACH0_CH_CTRL__USESRCTRIGIN_MASK                                      (0x1 << DMA0_DMACH0_CH_CTRL__USESRCTRIGIN_POS)
#define DMA0_DMACH0_CH_CTRL__USESRCTRIGIN_SET(x)                                    (((x) & 0x1 ) << DMA0_DMACH0_CH_CTRL__USESRCTRIGIN_POS)
#define DMA0_DMACH0_CH_CTRL__USESRCTRIGIN_CLEAR                                     (~DMA0_DMACH0_CH_CTRL__USESRCTRIGIN_MASK)

/* Field USEDESTRIGIN definitions */
#define DMA0_DMACH0_CH_CTRL__USEDESTRIGIN_POS                                       26
#define DMA0_DMACH0_CH_CTRL__USEDESTRIGIN_WIDTH                                     1
#define DMA0_DMACH0_CH_CTRL__USEDESTRIGIN_MASK                                      (0x1 << DMA0_DMACH0_CH_CTRL__USEDESTRIGIN_POS)
#define DMA0_DMACH0_CH_CTRL__USEDESTRIGIN_SET(x)                                    (((x) & 0x1 ) << DMA0_DMACH0_CH_CTRL__USEDESTRIGIN_POS)
#define DMA0_DMACH0_CH_CTRL__USEDESTRIGIN_CLEAR                                     (~DMA0_DMACH0_CH_CTRL__USEDESTRIGIN_MASK)

/* Field USETRIGOUT definitions */
#define DMA0_DMACH0_CH_CTRL__USETRIGOUT_POS                                         27
#define DMA0_DMACH0_CH_CTRL__USETRIGOUT_WIDTH                                       1
#define DMA0_DMACH0_CH_CTRL__USETRIGOUT_MASK                                        (0x1 << DMA0_DMACH0_CH_CTRL__USETRIGOUT_POS)
#define DMA0_DMACH0_CH_CTRL__USETRIGOUT_SET(x)                                      (((x) & 0x1 ) << DMA0_DMACH0_CH_CTRL__USETRIGOUT_POS)
#define DMA0_DMACH0_CH_CTRL__USETRIGOUT_CLEAR                                       (~DMA0_DMACH0_CH_CTRL__USETRIGOUT_MASK)

/* Field RAZWI_3 definitions */
#define DMA0_DMACH0_CH_CTRL__RAZWI_3_POS                                            28
#define DMA0_DMACH0_CH_CTRL__RAZWI_3_WIDTH                                          4
#define DMA0_DMACH0_CH_CTRL__RAZWI_3_MASK                                           (0xf << DMA0_DMACH0_CH_CTRL__RAZWI_3_POS)
#define DMA0_DMACH0_CH_CTRL__RAZWI_3_SET(x)                                         (((x) & 0xf ) << DMA0_DMACH0_CH_CTRL__RAZWI_3_POS)
#define DMA0_DMACH0_CH_CTRL__RAZWI_3_CLEAR                                          (~DMA0_DMACH0_CH_CTRL__RAZWI_3_MASK)


/* Register DMACH0_CH_SRCADDR */
#define DMA0_DMACH0_CH_SRCADDR_OFFSET                                               0x1010
#define DMA0_DMACH0_CH_SRCADDR_SIZE                                                 32
#define DMA0_DMACH0_CH_SRCADDR_RESET                                                0x0

/* Fields for register DMACH0_CH_SRCADDR */

/* Field SRCADDR definitions */
#define DMA0_DMACH0_CH_SRCADDR__SRCADDR_POS                                         0
#define DMA0_DMACH0_CH_SRCADDR__SRCADDR_WIDTH                                       32
#define DMA0_DMACH0_CH_SRCADDR__SRCADDR_MASK                                        (0xffffffff << DMA0_DMACH0_CH_SRCADDR__SRCADDR_POS)
#define DMA0_DMACH0_CH_SRCADDR__SRCADDR_SET(x)                                      (((x) & 0xffffffff ) << DMA0_DMACH0_CH_SRCADDR__SRCADDR_POS)
#define DMA0_DMACH0_CH_SRCADDR__SRCADDR_CLEAR                                       (~DMA0_DMACH0_CH_SRCADDR__SRCADDR_MASK)


/* Register DMACH0_CH_SRCADDRHI */
#define DMA0_DMACH0_CH_SRCADDRHI_OFFSET                                             0x1014
#define DMA0_DMACH0_CH_SRCADDRHI_SIZE                                               32
#define DMA0_DMACH0_CH_SRCADDRHI_RESET                                              0x0

/* Fields for register DMACH0_CH_SRCADDRHI */

/* Field SRCADDRHI definitions */
#define DMA0_DMACH0_CH_SRCADDRHI__SRCADDRHI_POS                                     0
#define DMA0_DMACH0_CH_SRCADDRHI__SRCADDRHI_WIDTH                                   32
#define DMA0_DMACH0_CH_SRCADDRHI__SRCADDRHI_MASK                                    (0xffffffff << DMA0_DMACH0_CH_SRCADDRHI__SRCADDRHI_POS)
#define DMA0_DMACH0_CH_SRCADDRHI__SRCADDRHI_SET(x)                                  (((x) & 0xffffffff ) << DMA0_DMACH0_CH_SRCADDRHI__SRCADDRHI_POS)
#define DMA0_DMACH0_CH_SRCADDRHI__SRCADDRHI_CLEAR                                   (~DMA0_DMACH0_CH_SRCADDRHI__SRCADDRHI_MASK)


/* Register DMACH0_CH_DESADDR */
#define DMA0_DMACH0_CH_DESADDR_OFFSET                                               0x1018
#define DMA0_DMACH0_CH_DESADDR_SIZE                                                 32
#define DMA0_DMACH0_CH_DESADDR_RESET                                                0x0

/* Fields for register DMACH0_CH_DESADDR */

/* Field DESADDR definitions */
#define DMA0_DMACH0_CH_DESADDR__DESADDR_POS                                         0
#define DMA0_DMACH0_CH_DESADDR__DESADDR_WIDTH                                       32
#define DMA0_DMACH0_CH_DESADDR__DESADDR_MASK                                        (0xffffffff << DMA0_DMACH0_CH_DESADDR__DESADDR_POS)
#define DMA0_DMACH0_CH_DESADDR__DESADDR_SET(x)                                      (((x) & 0xffffffff ) << DMA0_DMACH0_CH_DESADDR__DESADDR_POS)
#define DMA0_DMACH0_CH_DESADDR__DESADDR_CLEAR                                       (~DMA0_DMACH0_CH_DESADDR__DESADDR_MASK)


/* Register DMACH0_CH_DESADDRHI */
#define DMA0_DMACH0_CH_DESADDRHI_OFFSET                                             0x101c
#define DMA0_DMACH0_CH_DESADDRHI_SIZE                                               32
#define DMA0_DMACH0_CH_DESADDRHI_RESET                                              0x0

/* Fields for register DMACH0_CH_DESADDRHI */

/* Field DESADDRHI definitions */
#define DMA0_DMACH0_CH_DESADDRHI__DESADDRHI_POS                                     0
#define DMA0_DMACH0_CH_DESADDRHI__DESADDRHI_WIDTH                                   32
#define DMA0_DMACH0_CH_DESADDRHI__DESADDRHI_MASK                                    (0xffffffff << DMA0_DMACH0_CH_DESADDRHI__DESADDRHI_POS)
#define DMA0_DMACH0_CH_DESADDRHI__DESADDRHI_SET(x)                                  (((x) & 0xffffffff ) << DMA0_DMACH0_CH_DESADDRHI__DESADDRHI_POS)
#define DMA0_DMACH0_CH_DESADDRHI__DESADDRHI_CLEAR                                   (~DMA0_DMACH0_CH_DESADDRHI__DESADDRHI_MASK)


/* Register DMACH0_CH_XSIZE */
#define DMA0_DMACH0_CH_XSIZE_OFFSET                                                 0x1020
#define DMA0_DMACH0_CH_XSIZE_SIZE                                                   32
#define DMA0_DMACH0_CH_XSIZE_RESET                                                  0x0

/* Fields for register DMACH0_CH_XSIZE */

/* Field SRCXSIZE definitions */
#define DMA0_DMACH0_CH_XSIZE__SRCXSIZE_POS                                          0
#define DMA0_DMACH0_CH_XSIZE__SRCXSIZE_WIDTH                                        16
#define DMA0_DMACH0_CH_XSIZE__SRCXSIZE_MASK                                         (0xffff << DMA0_DMACH0_CH_XSIZE__SRCXSIZE_POS)
#define DMA0_DMACH0_CH_XSIZE__SRCXSIZE_SET(x)                                       (((x) & 0xffff ) << DMA0_DMACH0_CH_XSIZE__SRCXSIZE_POS)
#define DMA0_DMACH0_CH_XSIZE__SRCXSIZE_CLEAR                                        (~DMA0_DMACH0_CH_XSIZE__SRCXSIZE_MASK)

/* Field DESXSIZE definitions */
#define DMA0_DMACH0_CH_XSIZE__DESXSIZE_POS                                          16
#define DMA0_DMACH0_CH_XSIZE__DESXSIZE_WIDTH                                        16
#define DMA0_DMACH0_CH_XSIZE__DESXSIZE_MASK                                         (0xffff << DMA0_DMACH0_CH_XSIZE__DESXSIZE_POS)
#define DMA0_DMACH0_CH_XSIZE__DESXSIZE_SET(x)                                       (((x) & 0xffff ) << DMA0_DMACH0_CH_XSIZE__DESXSIZE_POS)
#define DMA0_DMACH0_CH_XSIZE__DESXSIZE_CLEAR                                        (~DMA0_DMACH0_CH_XSIZE__DESXSIZE_MASK)


/* Register DMACH0_CH_XSIZEHI */
#define DMA0_DMACH0_CH_XSIZEHI_OFFSET                                               0x1024
#define DMA0_DMACH0_CH_XSIZEHI_SIZE                                                 32
#define DMA0_DMACH0_CH_XSIZEHI_RESET                                                0x0

/* Fields for register DMACH0_CH_XSIZEHI */

/* Field SRCXSIZEHI definitions */
#define DMA0_DMACH0_CH_XSIZEHI__SRCXSIZEHI_POS                                      0
#define DMA0_DMACH0_CH_XSIZEHI__SRCXSIZEHI_WIDTH                                    16
#define DMA0_DMACH0_CH_XSIZEHI__SRCXSIZEHI_MASK                                     (0xffff << DMA0_DMACH0_CH_XSIZEHI__SRCXSIZEHI_POS)
#define DMA0_DMACH0_CH_XSIZEHI__SRCXSIZEHI_SET(x)                                   (((x) & 0xffff ) << DMA0_DMACH0_CH_XSIZEHI__SRCXSIZEHI_POS)
#define DMA0_DMACH0_CH_XSIZEHI__SRCXSIZEHI_CLEAR                                    (~DMA0_DMACH0_CH_XSIZEHI__SRCXSIZEHI_MASK)

/* Field DESXSIZEHI definitions */
#define DMA0_DMACH0_CH_XSIZEHI__DESXSIZEHI_POS                                      16
#define DMA0_DMACH0_CH_XSIZEHI__DESXSIZEHI_WIDTH                                    16
#define DMA0_DMACH0_CH_XSIZEHI__DESXSIZEHI_MASK                                     (0xffff << DMA0_DMACH0_CH_XSIZEHI__DESXSIZEHI_POS)
#define DMA0_DMACH0_CH_XSIZEHI__DESXSIZEHI_SET(x)                                   (((x) & 0xffff ) << DMA0_DMACH0_CH_XSIZEHI__DESXSIZEHI_POS)
#define DMA0_DMACH0_CH_XSIZEHI__DESXSIZEHI_CLEAR                                    (~DMA0_DMACH0_CH_XSIZEHI__DESXSIZEHI_MASK)


/* Register DMACH0_CH_SRCTRANSCFG */
#define DMA0_DMACH0_CH_SRCTRANSCFG_OFFSET                                           0x1028
#define DMA0_DMACH0_CH_SRCTRANSCFG_SIZE                                             32
#define DMA0_DMACH0_CH_SRCTRANSCFG_RESET                                            0xf0400

/* Fields for register DMACH0_CH_SRCTRANSCFG */

/* Field SRCMEMATTRLO definitions */
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRLO_POS                                0
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRLO_WIDTH                              4
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRLO_MASK                               (0xf << DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRLO_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRLO_SET(x)                             (((x) & 0xf ) << DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRLO_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRLO_CLEAR                              (~DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRLO_MASK)

/* Field SRCMEMATTRHI definitions */
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRHI_POS                                4
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRHI_WIDTH                              4
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRHI_MASK                               (0xf << DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRHI_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRHI_SET(x)                             (((x) & 0xf ) << DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRHI_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRHI_CLEAR                              (~DMA0_DMACH0_CH_SRCTRANSCFG__SRCMEMATTRHI_MASK)

/* Field SRCSHAREATTR definitions */
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCSHAREATTR_POS                                8
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCSHAREATTR_WIDTH                              2
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCSHAREATTR_MASK                               (0x3 << DMA0_DMACH0_CH_SRCTRANSCFG__SRCSHAREATTR_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCSHAREATTR_SET(x)                             (((x) & 0x3 ) << DMA0_DMACH0_CH_SRCTRANSCFG__SRCSHAREATTR_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCSHAREATTR_CLEAR                              (~DMA0_DMACH0_CH_SRCTRANSCFG__SRCSHAREATTR_MASK)

/* Field SRCNONSECATTR definitions */
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCNONSECATTR_POS                               10
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCNONSECATTR_WIDTH                             1
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCNONSECATTR_MASK                              (0x1 << DMA0_DMACH0_CH_SRCTRANSCFG__SRCNONSECATTR_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCNONSECATTR_SET(x)                            (((x) & 0x1 ) << DMA0_DMACH0_CH_SRCTRANSCFG__SRCNONSECATTR_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCNONSECATTR_CLEAR                             (~DMA0_DMACH0_CH_SRCTRANSCFG__SRCNONSECATTR_MASK)

/* Field SRCPRIVATTR definitions */
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCPRIVATTR_POS                                 11
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCPRIVATTR_WIDTH                               1
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCPRIVATTR_MASK                                (0x1 << DMA0_DMACH0_CH_SRCTRANSCFG__SRCPRIVATTR_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCPRIVATTR_SET(x)                              (((x) & 0x1 ) << DMA0_DMACH0_CH_SRCTRANSCFG__SRCPRIVATTR_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCPRIVATTR_CLEAR                               (~DMA0_DMACH0_CH_SRCTRANSCFG__SRCPRIVATTR_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_0_POS                                     12
#define DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_0_WIDTH                                   4
#define DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_0_MASK                                    (0xf << DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_0_SET(x)                                  (((x) & 0xf ) << DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_0_CLEAR                                   (~DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_0_MASK)

/* Field SRCMAXBURSTLEN definitions */
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMAXBURSTLEN_POS                              16
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMAXBURSTLEN_WIDTH                            4
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMAXBURSTLEN_MASK                             (0xf << DMA0_DMACH0_CH_SRCTRANSCFG__SRCMAXBURSTLEN_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMAXBURSTLEN_SET(x)                           (((x) & 0xf ) << DMA0_DMACH0_CH_SRCTRANSCFG__SRCMAXBURSTLEN_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__SRCMAXBURSTLEN_CLEAR                            (~DMA0_DMACH0_CH_SRCTRANSCFG__SRCMAXBURSTLEN_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_1_POS                                     20
#define DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_1_WIDTH                                   12
#define DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_1_MASK                                    (0xfff << DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_1_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_1_SET(x)                                  (((x) & 0xfff ) << DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_1_POS)
#define DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_1_CLEAR                                   (~DMA0_DMACH0_CH_SRCTRANSCFG__RAZWI_1_MASK)


/* Register DMACH0_CH_DESTRANSCFG */
#define DMA0_DMACH0_CH_DESTRANSCFG_OFFSET                                           0x102c
#define DMA0_DMACH0_CH_DESTRANSCFG_SIZE                                             32
#define DMA0_DMACH0_CH_DESTRANSCFG_RESET                                            0xf0400

/* Fields for register DMACH0_CH_DESTRANSCFG */

/* Field DESMEMATTRLO definitions */
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRLO_POS                                0
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRLO_WIDTH                              4
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRLO_MASK                               (0xf << DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRLO_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRLO_SET(x)                             (((x) & 0xf ) << DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRLO_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRLO_CLEAR                              (~DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRLO_MASK)

/* Field DESMEMATTRHI definitions */
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRHI_POS                                4
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRHI_WIDTH                              4
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRHI_MASK                               (0xf << DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRHI_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRHI_SET(x)                             (((x) & 0xf ) << DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRHI_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRHI_CLEAR                              (~DMA0_DMACH0_CH_DESTRANSCFG__DESMEMATTRHI_MASK)

/* Field DESSHAREATTR definitions */
#define DMA0_DMACH0_CH_DESTRANSCFG__DESSHAREATTR_POS                                8
#define DMA0_DMACH0_CH_DESTRANSCFG__DESSHAREATTR_WIDTH                              2
#define DMA0_DMACH0_CH_DESTRANSCFG__DESSHAREATTR_MASK                               (0x3 << DMA0_DMACH0_CH_DESTRANSCFG__DESSHAREATTR_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__DESSHAREATTR_SET(x)                             (((x) & 0x3 ) << DMA0_DMACH0_CH_DESTRANSCFG__DESSHAREATTR_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__DESSHAREATTR_CLEAR                              (~DMA0_DMACH0_CH_DESTRANSCFG__DESSHAREATTR_MASK)

/* Field DESNONSECATTR definitions */
#define DMA0_DMACH0_CH_DESTRANSCFG__DESNONSECATTR_POS                               10
#define DMA0_DMACH0_CH_DESTRANSCFG__DESNONSECATTR_WIDTH                             1
#define DMA0_DMACH0_CH_DESTRANSCFG__DESNONSECATTR_MASK                              (0x1 << DMA0_DMACH0_CH_DESTRANSCFG__DESNONSECATTR_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__DESNONSECATTR_SET(x)                            (((x) & 0x1 ) << DMA0_DMACH0_CH_DESTRANSCFG__DESNONSECATTR_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__DESNONSECATTR_CLEAR                             (~DMA0_DMACH0_CH_DESTRANSCFG__DESNONSECATTR_MASK)

/* Field DESPRIVATTR definitions */
#define DMA0_DMACH0_CH_DESTRANSCFG__DESPRIVATTR_POS                                 11
#define DMA0_DMACH0_CH_DESTRANSCFG__DESPRIVATTR_WIDTH                               1
#define DMA0_DMACH0_CH_DESTRANSCFG__DESPRIVATTR_MASK                                (0x1 << DMA0_DMACH0_CH_DESTRANSCFG__DESPRIVATTR_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__DESPRIVATTR_SET(x)                              (((x) & 0x1 ) << DMA0_DMACH0_CH_DESTRANSCFG__DESPRIVATTR_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__DESPRIVATTR_CLEAR                               (~DMA0_DMACH0_CH_DESTRANSCFG__DESPRIVATTR_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_0_POS                                     12
#define DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_0_WIDTH                                   4
#define DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_0_MASK                                    (0xf << DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_0_SET(x)                                  (((x) & 0xf ) << DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_0_CLEAR                                   (~DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_0_MASK)

/* Field DESMAXBURSTLEN definitions */
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMAXBURSTLEN_POS                              16
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMAXBURSTLEN_WIDTH                            4
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMAXBURSTLEN_MASK                             (0xf << DMA0_DMACH0_CH_DESTRANSCFG__DESMAXBURSTLEN_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMAXBURSTLEN_SET(x)                           (((x) & 0xf ) << DMA0_DMACH0_CH_DESTRANSCFG__DESMAXBURSTLEN_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__DESMAXBURSTLEN_CLEAR                            (~DMA0_DMACH0_CH_DESTRANSCFG__DESMAXBURSTLEN_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_1_POS                                     20
#define DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_1_WIDTH                                   12
#define DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_1_MASK                                    (0xfff << DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_1_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_1_SET(x)                                  (((x) & 0xfff ) << DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_1_POS)
#define DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_1_CLEAR                                   (~DMA0_DMACH0_CH_DESTRANSCFG__RAZWI_1_MASK)


/* Register DMACH0_CH_XADDRINC */
#define DMA0_DMACH0_CH_XADDRINC_OFFSET                                              0x1030
#define DMA0_DMACH0_CH_XADDRINC_SIZE                                                32
#define DMA0_DMACH0_CH_XADDRINC_RESET                                               0x0

/* Fields for register DMACH0_CH_XADDRINC */

/* Field SRCXADDRINC definitions */
#define DMA0_DMACH0_CH_XADDRINC__SRCXADDRINC_POS                                    0
#define DMA0_DMACH0_CH_XADDRINC__SRCXADDRINC_WIDTH                                  16
#define DMA0_DMACH0_CH_XADDRINC__SRCXADDRINC_MASK                                   (0xffff << DMA0_DMACH0_CH_XADDRINC__SRCXADDRINC_POS)
#define DMA0_DMACH0_CH_XADDRINC__SRCXADDRINC_SET(x)                                 (((x) & 0xffff ) << DMA0_DMACH0_CH_XADDRINC__SRCXADDRINC_POS)
#define DMA0_DMACH0_CH_XADDRINC__SRCXADDRINC_CLEAR                                  (~DMA0_DMACH0_CH_XADDRINC__SRCXADDRINC_MASK)

/* Field DESXADDRINC definitions */
#define DMA0_DMACH0_CH_XADDRINC__DESXADDRINC_POS                                    16
#define DMA0_DMACH0_CH_XADDRINC__DESXADDRINC_WIDTH                                  16
#define DMA0_DMACH0_CH_XADDRINC__DESXADDRINC_MASK                                   (0xffff << DMA0_DMACH0_CH_XADDRINC__DESXADDRINC_POS)
#define DMA0_DMACH0_CH_XADDRINC__DESXADDRINC_SET(x)                                 (((x) & 0xffff ) << DMA0_DMACH0_CH_XADDRINC__DESXADDRINC_POS)
#define DMA0_DMACH0_CH_XADDRINC__DESXADDRINC_CLEAR                                  (~DMA0_DMACH0_CH_XADDRINC__DESXADDRINC_MASK)


/* Register DMACH0_CH_YADDRSTRIDE */
#define DMA0_DMACH0_CH_YADDRSTRIDE_OFFSET                                           0x1034
#define DMA0_DMACH0_CH_YADDRSTRIDE_SIZE                                             32
#define DMA0_DMACH0_CH_YADDRSTRIDE_RESET                                            0x0

/* Fields for register DMACH0_CH_YADDRSTRIDE */

/* Field SRCYADDRSTRIDE definitions */
#define DMA0_DMACH0_CH_YADDRSTRIDE__SRCYADDRSTRIDE_POS                              0
#define DMA0_DMACH0_CH_YADDRSTRIDE__SRCYADDRSTRIDE_WIDTH                            16
#define DMA0_DMACH0_CH_YADDRSTRIDE__SRCYADDRSTRIDE_MASK                             (0xffff << DMA0_DMACH0_CH_YADDRSTRIDE__SRCYADDRSTRIDE_POS)
#define DMA0_DMACH0_CH_YADDRSTRIDE__SRCYADDRSTRIDE_SET(x)                           (((x) & 0xffff ) << DMA0_DMACH0_CH_YADDRSTRIDE__SRCYADDRSTRIDE_POS)
#define DMA0_DMACH0_CH_YADDRSTRIDE__SRCYADDRSTRIDE_CLEAR                            (~DMA0_DMACH0_CH_YADDRSTRIDE__SRCYADDRSTRIDE_MASK)

/* Field DESYADDRSTRIDE definitions */
#define DMA0_DMACH0_CH_YADDRSTRIDE__DESYADDRSTRIDE_POS                              16
#define DMA0_DMACH0_CH_YADDRSTRIDE__DESYADDRSTRIDE_WIDTH                            16
#define DMA0_DMACH0_CH_YADDRSTRIDE__DESYADDRSTRIDE_MASK                             (0xffff << DMA0_DMACH0_CH_YADDRSTRIDE__DESYADDRSTRIDE_POS)
#define DMA0_DMACH0_CH_YADDRSTRIDE__DESYADDRSTRIDE_SET(x)                           (((x) & 0xffff ) << DMA0_DMACH0_CH_YADDRSTRIDE__DESYADDRSTRIDE_POS)
#define DMA0_DMACH0_CH_YADDRSTRIDE__DESYADDRSTRIDE_CLEAR                            (~DMA0_DMACH0_CH_YADDRSTRIDE__DESYADDRSTRIDE_MASK)


/* Register DMACH0_CH_FILLVAL */
#define DMA0_DMACH0_CH_FILLVAL_OFFSET                                               0x1038
#define DMA0_DMACH0_CH_FILLVAL_SIZE                                                 32
#define DMA0_DMACH0_CH_FILLVAL_RESET                                                0x0

/* Fields for register DMACH0_CH_FILLVAL */

/* Field FILLVAL definitions */
#define DMA0_DMACH0_CH_FILLVAL__FILLVAL_POS                                         0
#define DMA0_DMACH0_CH_FILLVAL__FILLVAL_WIDTH                                       32
#define DMA0_DMACH0_CH_FILLVAL__FILLVAL_MASK                                        (0xffffffff << DMA0_DMACH0_CH_FILLVAL__FILLVAL_POS)
#define DMA0_DMACH0_CH_FILLVAL__FILLVAL_SET(x)                                      (((x) & 0xffffffff ) << DMA0_DMACH0_CH_FILLVAL__FILLVAL_POS)
#define DMA0_DMACH0_CH_FILLVAL__FILLVAL_CLEAR                                       (~DMA0_DMACH0_CH_FILLVAL__FILLVAL_MASK)


/* Register DMACH0_CH_YSIZE */
#define DMA0_DMACH0_CH_YSIZE_OFFSET                                                 0x103c
#define DMA0_DMACH0_CH_YSIZE_SIZE                                                   32
#define DMA0_DMACH0_CH_YSIZE_RESET                                                  0x0

/* Fields for register DMACH0_CH_YSIZE */

/* Field SRCYSIZE definitions */
#define DMA0_DMACH0_CH_YSIZE__SRCYSIZE_POS                                          0
#define DMA0_DMACH0_CH_YSIZE__SRCYSIZE_WIDTH                                        16
#define DMA0_DMACH0_CH_YSIZE__SRCYSIZE_MASK                                         (0xffff << DMA0_DMACH0_CH_YSIZE__SRCYSIZE_POS)
#define DMA0_DMACH0_CH_YSIZE__SRCYSIZE_SET(x)                                       (((x) & 0xffff ) << DMA0_DMACH0_CH_YSIZE__SRCYSIZE_POS)
#define DMA0_DMACH0_CH_YSIZE__SRCYSIZE_CLEAR                                        (~DMA0_DMACH0_CH_YSIZE__SRCYSIZE_MASK)

/* Field DESYSIZE definitions */
#define DMA0_DMACH0_CH_YSIZE__DESYSIZE_POS                                          16
#define DMA0_DMACH0_CH_YSIZE__DESYSIZE_WIDTH                                        16
#define DMA0_DMACH0_CH_YSIZE__DESYSIZE_MASK                                         (0xffff << DMA0_DMACH0_CH_YSIZE__DESYSIZE_POS)
#define DMA0_DMACH0_CH_YSIZE__DESYSIZE_SET(x)                                       (((x) & 0xffff ) << DMA0_DMACH0_CH_YSIZE__DESYSIZE_POS)
#define DMA0_DMACH0_CH_YSIZE__DESYSIZE_CLEAR                                        (~DMA0_DMACH0_CH_YSIZE__DESYSIZE_MASK)


/* Register DMACH0_CH_TMPLTCFG */
#define DMA0_DMACH0_CH_TMPLTCFG_OFFSET                                              0x1040
#define DMA0_DMACH0_CH_TMPLTCFG_SIZE                                                32
#define DMA0_DMACH0_CH_TMPLTCFG_RESET                                               0x0

/* Fields for register DMACH0_CH_TMPLTCFG */

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_0_POS                                        0
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_0_WIDTH                                      8
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_0_MASK                                       (0xff << DMA0_DMACH0_CH_TMPLTCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_0_SET(x)                                     (((x) & 0xff ) << DMA0_DMACH0_CH_TMPLTCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_0_CLEAR                                      (~DMA0_DMACH0_CH_TMPLTCFG__RAZWI_0_MASK)

/* Field SRCTMPLTSIZE definitions */
#define DMA0_DMACH0_CH_TMPLTCFG__SRCTMPLTSIZE_POS                                   8
#define DMA0_DMACH0_CH_TMPLTCFG__SRCTMPLTSIZE_WIDTH                                 5
#define DMA0_DMACH0_CH_TMPLTCFG__SRCTMPLTSIZE_MASK                                  (0x1f << DMA0_DMACH0_CH_TMPLTCFG__SRCTMPLTSIZE_POS)
#define DMA0_DMACH0_CH_TMPLTCFG__SRCTMPLTSIZE_SET(x)                                (((x) & 0x1f ) << DMA0_DMACH0_CH_TMPLTCFG__SRCTMPLTSIZE_POS)
#define DMA0_DMACH0_CH_TMPLTCFG__SRCTMPLTSIZE_CLEAR                                 (~DMA0_DMACH0_CH_TMPLTCFG__SRCTMPLTSIZE_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_1_POS                                        13
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_1_WIDTH                                      3
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_1_MASK                                       (0x7 << DMA0_DMACH0_CH_TMPLTCFG__RAZWI_1_POS)
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_1_SET(x)                                     (((x) & 0x7 ) << DMA0_DMACH0_CH_TMPLTCFG__RAZWI_1_POS)
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_1_CLEAR                                      (~DMA0_DMACH0_CH_TMPLTCFG__RAZWI_1_MASK)

/* Field DESTMPLTSIZE definitions */
#define DMA0_DMACH0_CH_TMPLTCFG__DESTMPLTSIZE_POS                                   16
#define DMA0_DMACH0_CH_TMPLTCFG__DESTMPLTSIZE_WIDTH                                 5
#define DMA0_DMACH0_CH_TMPLTCFG__DESTMPLTSIZE_MASK                                  (0x1f << DMA0_DMACH0_CH_TMPLTCFG__DESTMPLTSIZE_POS)
#define DMA0_DMACH0_CH_TMPLTCFG__DESTMPLTSIZE_SET(x)                                (((x) & 0x1f ) << DMA0_DMACH0_CH_TMPLTCFG__DESTMPLTSIZE_POS)
#define DMA0_DMACH0_CH_TMPLTCFG__DESTMPLTSIZE_CLEAR                                 (~DMA0_DMACH0_CH_TMPLTCFG__DESTMPLTSIZE_MASK)

/* Field RAZWI_2 definitions */
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_2_POS                                        21
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_2_WIDTH                                      11
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_2_MASK                                       (0x7ff << DMA0_DMACH0_CH_TMPLTCFG__RAZWI_2_POS)
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_2_SET(x)                                     (((x) & 0x7ff ) << DMA0_DMACH0_CH_TMPLTCFG__RAZWI_2_POS)
#define DMA0_DMACH0_CH_TMPLTCFG__RAZWI_2_CLEAR                                      (~DMA0_DMACH0_CH_TMPLTCFG__RAZWI_2_MASK)


/* Register DMACH0_CH_SRCTMPLT */
#define DMA0_DMACH0_CH_SRCTMPLT_OFFSET                                              0x1044
#define DMA0_DMACH0_CH_SRCTMPLT_SIZE                                                32
#define DMA0_DMACH0_CH_SRCTMPLT_RESET                                               0x1

/* Fields for register DMACH0_CH_SRCTMPLT */

/* Field SRCTMPLTLSB definitions */
#define DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLTLSB_POS                                    0
#define DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLTLSB_WIDTH                                  1
#define DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLTLSB_MASK                                   (0x1 << DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLTLSB_POS)
#define DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLTLSB_SET(x)                                 (((x) & 0x1 ) << DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLTLSB_POS)
#define DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLTLSB_CLEAR                                  (~DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLTLSB_MASK)

/* Field SRCTMPLT definitions */
#define DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLT_POS                                       1
#define DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLT_WIDTH                                     31
#define DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLT_MASK                                      (0x7fffffff << DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLT_POS)
#define DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLT_SET(x)                                    (((x) & 0x7fffffff ) << DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLT_POS)
#define DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLT_CLEAR                                     (~DMA0_DMACH0_CH_SRCTMPLT__SRCTMPLT_MASK)


/* Register DMACH0_CH_DESTMPLT */
#define DMA0_DMACH0_CH_DESTMPLT_OFFSET                                              0x1048
#define DMA0_DMACH0_CH_DESTMPLT_SIZE                                                32
#define DMA0_DMACH0_CH_DESTMPLT_RESET                                               0x1

/* Fields for register DMACH0_CH_DESTMPLT */

/* Field DESTMPLTLSB definitions */
#define DMA0_DMACH0_CH_DESTMPLT__DESTMPLTLSB_POS                                    0
#define DMA0_DMACH0_CH_DESTMPLT__DESTMPLTLSB_WIDTH                                  1
#define DMA0_DMACH0_CH_DESTMPLT__DESTMPLTLSB_MASK                                   (0x1 << DMA0_DMACH0_CH_DESTMPLT__DESTMPLTLSB_POS)
#define DMA0_DMACH0_CH_DESTMPLT__DESTMPLTLSB_SET(x)                                 (((x) & 0x1 ) << DMA0_DMACH0_CH_DESTMPLT__DESTMPLTLSB_POS)
#define DMA0_DMACH0_CH_DESTMPLT__DESTMPLTLSB_CLEAR                                  (~DMA0_DMACH0_CH_DESTMPLT__DESTMPLTLSB_MASK)

/* Field DESTMPLT definitions */
#define DMA0_DMACH0_CH_DESTMPLT__DESTMPLT_POS                                       1
#define DMA0_DMACH0_CH_DESTMPLT__DESTMPLT_WIDTH                                     31
#define DMA0_DMACH0_CH_DESTMPLT__DESTMPLT_MASK                                      (0x7fffffff << DMA0_DMACH0_CH_DESTMPLT__DESTMPLT_POS)
#define DMA0_DMACH0_CH_DESTMPLT__DESTMPLT_SET(x)                                    (((x) & 0x7fffffff ) << DMA0_DMACH0_CH_DESTMPLT__DESTMPLT_POS)
#define DMA0_DMACH0_CH_DESTMPLT__DESTMPLT_CLEAR                                     (~DMA0_DMACH0_CH_DESTMPLT__DESTMPLT_MASK)


/* Register DMACH0_CH_SRCTRIGINCFG */
#define DMA0_DMACH0_CH_SRCTRIGINCFG_OFFSET                                          0x104c
#define DMA0_DMACH0_CH_SRCTRIGINCFG_SIZE                                            32
#define DMA0_DMACH0_CH_SRCTRIGINCFG_RESET                                           0x0

/* Fields for register DMACH0_CH_SRCTRIGINCFG */

/* Field SRCTRIGINSEL definitions */
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINSEL_POS                               0
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINSEL_WIDTH                             8
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINSEL_MASK                              (0xff << DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINSEL_POS)
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINSEL_SET(x)                            (((x) & 0xff ) << DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINSEL_POS)
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINSEL_CLEAR                             (~DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINSEL_MASK)

/* Field SRCTRIGINTYPE definitions */
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINTYPE_POS                              8
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINTYPE_WIDTH                            2
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINTYPE_MASK                             (0x3 << DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINTYPE_POS)
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINTYPE_SET(x)                           (((x) & 0x3 ) << DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINTYPE_POS)
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINTYPE_CLEAR                            (~DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINTYPE_MASK)

/* Field SRCTRIGINMODE definitions */
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINMODE_POS                              10
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINMODE_WIDTH                            2
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINMODE_MASK                             (0x3 << DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINMODE_POS)
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINMODE_SET(x)                           (((x) & 0x3 ) << DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINMODE_POS)
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINMODE_CLEAR                            (~DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINMODE_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_0_POS                                    12
#define DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_0_WIDTH                                  4
#define DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_0_MASK                                   (0xf << DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_0_SET(x)                                 (((x) & 0xf ) << DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_0_CLEAR                                  (~DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_0_MASK)

/* Field SRCTRIGINBLKSIZE definitions */
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINBLKSIZE_POS                           16
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINBLKSIZE_WIDTH                         8
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINBLKSIZE_MASK                          (0xff << DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINBLKSIZE_POS)
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINBLKSIZE_SET(x)                        (((x) & 0xff ) << DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINBLKSIZE_POS)
#define DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINBLKSIZE_CLEAR                         (~DMA0_DMACH0_CH_SRCTRIGINCFG__SRCTRIGINBLKSIZE_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_1_POS                                    24
#define DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_1_WIDTH                                  8
#define DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_1_MASK                                   (0xff << DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_1_POS)
#define DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_1_SET(x)                                 (((x) & 0xff ) << DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_1_POS)
#define DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_1_CLEAR                                  (~DMA0_DMACH0_CH_SRCTRIGINCFG__RAZWI_1_MASK)


/* Register DMACH0_CH_DESTRIGINCFG */
#define DMA0_DMACH0_CH_DESTRIGINCFG_OFFSET                                          0x1050
#define DMA0_DMACH0_CH_DESTRIGINCFG_SIZE                                            32
#define DMA0_DMACH0_CH_DESTRIGINCFG_RESET                                           0x0

/* Fields for register DMACH0_CH_DESTRIGINCFG */

/* Field DESTRIGINSEL definitions */
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINSEL_POS                               0
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINSEL_WIDTH                             8
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINSEL_MASK                              (0xff << DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINSEL_POS)
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINSEL_SET(x)                            (((x) & 0xff ) << DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINSEL_POS)
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINSEL_CLEAR                             (~DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINSEL_MASK)

/* Field DESTRIGINTYPE definitions */
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINTYPE_POS                              8
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINTYPE_WIDTH                            2
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINTYPE_MASK                             (0x3 << DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINTYPE_POS)
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINTYPE_SET(x)                           (((x) & 0x3 ) << DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINTYPE_POS)
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINTYPE_CLEAR                            (~DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINTYPE_MASK)

/* Field DESTRIGINMODE definitions */
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINMODE_POS                              10
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINMODE_WIDTH                            2
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINMODE_MASK                             (0x3 << DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINMODE_POS)
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINMODE_SET(x)                           (((x) & 0x3 ) << DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINMODE_POS)
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINMODE_CLEAR                            (~DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINMODE_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_0_POS                                    12
#define DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_0_WIDTH                                  4
#define DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_0_MASK                                   (0xf << DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_0_SET(x)                                 (((x) & 0xf ) << DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_0_CLEAR                                  (~DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_0_MASK)

/* Field DESTRIGINBLKSIZE definitions */
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINBLKSIZE_POS                           16
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINBLKSIZE_WIDTH                         8
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINBLKSIZE_MASK                          (0xff << DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINBLKSIZE_POS)
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINBLKSIZE_SET(x)                        (((x) & 0xff ) << DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINBLKSIZE_POS)
#define DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINBLKSIZE_CLEAR                         (~DMA0_DMACH0_CH_DESTRIGINCFG__DESTRIGINBLKSIZE_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_1_POS                                    24
#define DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_1_WIDTH                                  8
#define DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_1_MASK                                   (0xff << DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_1_POS)
#define DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_1_SET(x)                                 (((x) & 0xff ) << DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_1_POS)
#define DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_1_CLEAR                                  (~DMA0_DMACH0_CH_DESTRIGINCFG__RAZWI_1_MASK)


/* Register DMACH0_CH_TRIGOUTCFG */
#define DMA0_DMACH0_CH_TRIGOUTCFG_OFFSET                                            0x1054
#define DMA0_DMACH0_CH_TRIGOUTCFG_SIZE                                              32
#define DMA0_DMACH0_CH_TRIGOUTCFG_RESET                                             0x0

/* Fields for register DMACH0_CH_TRIGOUTCFG */

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_0_POS                                      0
#define DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_0_WIDTH                                    8
#define DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_0_MASK                                     (0xff << DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_0_SET(x)                                   (((x) & 0xff ) << DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_0_CLEAR                                    (~DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_0_MASK)

/* Field TRIGOUTTYPE definitions */
#define DMA0_DMACH0_CH_TRIGOUTCFG__TRIGOUTTYPE_POS                                  8
#define DMA0_DMACH0_CH_TRIGOUTCFG__TRIGOUTTYPE_WIDTH                                2
#define DMA0_DMACH0_CH_TRIGOUTCFG__TRIGOUTTYPE_MASK                                 (0x3 << DMA0_DMACH0_CH_TRIGOUTCFG__TRIGOUTTYPE_POS)
#define DMA0_DMACH0_CH_TRIGOUTCFG__TRIGOUTTYPE_SET(x)                               (((x) & 0x3 ) << DMA0_DMACH0_CH_TRIGOUTCFG__TRIGOUTTYPE_POS)
#define DMA0_DMACH0_CH_TRIGOUTCFG__TRIGOUTTYPE_CLEAR                                (~DMA0_DMACH0_CH_TRIGOUTCFG__TRIGOUTTYPE_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_1_POS                                      10
#define DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_1_WIDTH                                    22
#define DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_1_MASK                                     (0x3fffff << DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_1_POS)
#define DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_1_SET(x)                                   (((x) & 0x3fffff ) << DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_1_POS)
#define DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_1_CLEAR                                    (~DMA0_DMACH0_CH_TRIGOUTCFG__RAZWI_1_MASK)


/* Register DMACH0_CH_LINKATTR */
#define DMA0_DMACH0_CH_LINKATTR_OFFSET                                              0x1070
#define DMA0_DMACH0_CH_LINKATTR_SIZE                                                32
#define DMA0_DMACH0_CH_LINKATTR_RESET                                               0x0

/* Fields for register DMACH0_CH_LINKATTR */

/* Field LINKMEMATTRLO definitions */
#define DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRLO_POS                                  0
#define DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRLO_WIDTH                                4
#define DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRLO_MASK                                 (0xf << DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRLO_POS)
#define DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRLO_SET(x)                               (((x) & 0xf ) << DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRLO_POS)
#define DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRLO_CLEAR                                (~DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRLO_MASK)

/* Field LINKMEMATTRHI definitions */
#define DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRHI_POS                                  4
#define DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRHI_WIDTH                                4
#define DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRHI_MASK                                 (0xf << DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRHI_POS)
#define DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRHI_SET(x)                               (((x) & 0xf ) << DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRHI_POS)
#define DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRHI_CLEAR                                (~DMA0_DMACH0_CH_LINKATTR__LINKMEMATTRHI_MASK)

/* Field LINKSHAREATTR definitions */
#define DMA0_DMACH0_CH_LINKATTR__LINKSHAREATTR_POS                                  8
#define DMA0_DMACH0_CH_LINKATTR__LINKSHAREATTR_WIDTH                                2
#define DMA0_DMACH0_CH_LINKATTR__LINKSHAREATTR_MASK                                 (0x3 << DMA0_DMACH0_CH_LINKATTR__LINKSHAREATTR_POS)
#define DMA0_DMACH0_CH_LINKATTR__LINKSHAREATTR_SET(x)                               (((x) & 0x3 ) << DMA0_DMACH0_CH_LINKATTR__LINKSHAREATTR_POS)
#define DMA0_DMACH0_CH_LINKATTR__LINKSHAREATTR_CLEAR                                (~DMA0_DMACH0_CH_LINKATTR__LINKSHAREATTR_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_LINKATTR__RAZWI_0_POS                                        10
#define DMA0_DMACH0_CH_LINKATTR__RAZWI_0_WIDTH                                      22
#define DMA0_DMACH0_CH_LINKATTR__RAZWI_0_MASK                                       (0x3fffff << DMA0_DMACH0_CH_LINKATTR__RAZWI_0_POS)
#define DMA0_DMACH0_CH_LINKATTR__RAZWI_0_SET(x)                                     (((x) & 0x3fffff ) << DMA0_DMACH0_CH_LINKATTR__RAZWI_0_POS)
#define DMA0_DMACH0_CH_LINKATTR__RAZWI_0_CLEAR                                      (~DMA0_DMACH0_CH_LINKATTR__RAZWI_0_MASK)


/* Register DMACH0_CH_AUTOCFG */
#define DMA0_DMACH0_CH_AUTOCFG_OFFSET                                               0x1074
#define DMA0_DMACH0_CH_AUTOCFG_SIZE                                                 32
#define DMA0_DMACH0_CH_AUTOCFG_RESET                                                0x0

/* Fields for register DMACH0_CH_AUTOCFG */

/* Field CMDRESTARTCNT definitions */
#define DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTCNT_POS                                   0
#define DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTCNT_WIDTH                                 16
#define DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTCNT_MASK                                  (0xffff << DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTCNT_POS)
#define DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTCNT_SET(x)                                (((x) & 0xffff ) << DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTCNT_POS)
#define DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTCNT_CLEAR                                 (~DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTCNT_MASK)

/* Field CMDRESTARTINFEN definitions */
#define DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTINFEN_POS                                 16
#define DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTINFEN_WIDTH                               1
#define DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTINFEN_MASK                                (0x1 << DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTINFEN_POS)
#define DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTINFEN_SET(x)                              (((x) & 0x1 ) << DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTINFEN_POS)
#define DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTINFEN_CLEAR                               (~DMA0_DMACH0_CH_AUTOCFG__CMDRESTARTINFEN_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_AUTOCFG__RAZWI_0_POS                                         17
#define DMA0_DMACH0_CH_AUTOCFG__RAZWI_0_WIDTH                                       15
#define DMA0_DMACH0_CH_AUTOCFG__RAZWI_0_MASK                                        (0x7fff << DMA0_DMACH0_CH_AUTOCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_AUTOCFG__RAZWI_0_SET(x)                                      (((x) & 0x7fff ) << DMA0_DMACH0_CH_AUTOCFG__RAZWI_0_POS)
#define DMA0_DMACH0_CH_AUTOCFG__RAZWI_0_CLEAR                                       (~DMA0_DMACH0_CH_AUTOCFG__RAZWI_0_MASK)


/* Register DMACH0_CH_LINKADDR */
#define DMA0_DMACH0_CH_LINKADDR_OFFSET                                              0x1078
#define DMA0_DMACH0_CH_LINKADDR_SIZE                                                32
#define DMA0_DMACH0_CH_LINKADDR_RESET                                               0x0

/* Fields for register DMACH0_CH_LINKADDR */

/* Field LINKADDREN definitions */
#define DMA0_DMACH0_CH_LINKADDR__LINKADDREN_POS                                     0
#define DMA0_DMACH0_CH_LINKADDR__LINKADDREN_WIDTH                                   1
#define DMA0_DMACH0_CH_LINKADDR__LINKADDREN_MASK                                    (0x1 << DMA0_DMACH0_CH_LINKADDR__LINKADDREN_POS)
#define DMA0_DMACH0_CH_LINKADDR__LINKADDREN_SET(x)                                  (((x) & 0x1 ) << DMA0_DMACH0_CH_LINKADDR__LINKADDREN_POS)
#define DMA0_DMACH0_CH_LINKADDR__LINKADDREN_CLEAR                                   (~DMA0_DMACH0_CH_LINKADDR__LINKADDREN_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_LINKADDR__RAZWI_0_POS                                        1
#define DMA0_DMACH0_CH_LINKADDR__RAZWI_0_WIDTH                                      1
#define DMA0_DMACH0_CH_LINKADDR__RAZWI_0_MASK                                       (0x1 << DMA0_DMACH0_CH_LINKADDR__RAZWI_0_POS)
#define DMA0_DMACH0_CH_LINKADDR__RAZWI_0_SET(x)                                     (((x) & 0x1 ) << DMA0_DMACH0_CH_LINKADDR__RAZWI_0_POS)
#define DMA0_DMACH0_CH_LINKADDR__RAZWI_0_CLEAR                                      (~DMA0_DMACH0_CH_LINKADDR__RAZWI_0_MASK)

/* Field LINKADDR definitions */
#define DMA0_DMACH0_CH_LINKADDR__LINKADDR_POS                                       2
#define DMA0_DMACH0_CH_LINKADDR__LINKADDR_WIDTH                                     30
#define DMA0_DMACH0_CH_LINKADDR__LINKADDR_MASK                                      (0x3fffffff << DMA0_DMACH0_CH_LINKADDR__LINKADDR_POS)
#define DMA0_DMACH0_CH_LINKADDR__LINKADDR_SET(x)                                    (((x) & 0x3fffffff ) << DMA0_DMACH0_CH_LINKADDR__LINKADDR_POS)
#define DMA0_DMACH0_CH_LINKADDR__LINKADDR_CLEAR                                     (~DMA0_DMACH0_CH_LINKADDR__LINKADDR_MASK)


/* Register DMACH0_CH_LINKADDRHI */
#define DMA0_DMACH0_CH_LINKADDRHI_OFFSET                                            0x107c
#define DMA0_DMACH0_CH_LINKADDRHI_SIZE                                              32
#define DMA0_DMACH0_CH_LINKADDRHI_RESET                                             0x0

/* Fields for register DMACH0_CH_LINKADDRHI */

/* Field LINKADDRHI definitions */
#define DMA0_DMACH0_CH_LINKADDRHI__LINKADDRHI_POS                                   0
#define DMA0_DMACH0_CH_LINKADDRHI__LINKADDRHI_WIDTH                                 32
#define DMA0_DMACH0_CH_LINKADDRHI__LINKADDRHI_MASK                                  (0xffffffff << DMA0_DMACH0_CH_LINKADDRHI__LINKADDRHI_POS)
#define DMA0_DMACH0_CH_LINKADDRHI__LINKADDRHI_SET(x)                                (((x) & 0xffffffff ) << DMA0_DMACH0_CH_LINKADDRHI__LINKADDRHI_POS)
#define DMA0_DMACH0_CH_LINKADDRHI__LINKADDRHI_CLEAR                                 (~DMA0_DMACH0_CH_LINKADDRHI__LINKADDRHI_MASK)


/* Register DMACH0_CH_WRKREGPTR */
#define DMA0_DMACH0_CH_WRKREGPTR_OFFSET                                             0x1088
#define DMA0_DMACH0_CH_WRKREGPTR_SIZE                                               32
#define DMA0_DMACH0_CH_WRKREGPTR_RESET                                              0x0

/* Fields for register DMACH0_CH_WRKREGPTR */

/* Field WRKREGPTR definitions */
#define DMA0_DMACH0_CH_WRKREGPTR__WRKREGPTR_POS                                     0
#define DMA0_DMACH0_CH_WRKREGPTR__WRKREGPTR_WIDTH                                   4
#define DMA0_DMACH0_CH_WRKREGPTR__WRKREGPTR_MASK                                    (0xf << DMA0_DMACH0_CH_WRKREGPTR__WRKREGPTR_POS)
#define DMA0_DMACH0_CH_WRKREGPTR__WRKREGPTR_SET(x)                                  (((x) & 0xf ) << DMA0_DMACH0_CH_WRKREGPTR__WRKREGPTR_POS)
#define DMA0_DMACH0_CH_WRKREGPTR__WRKREGPTR_CLEAR                                   (~DMA0_DMACH0_CH_WRKREGPTR__WRKREGPTR_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_WRKREGPTR__RAZWI_0_POS                                       4
#define DMA0_DMACH0_CH_WRKREGPTR__RAZWI_0_WIDTH                                     28
#define DMA0_DMACH0_CH_WRKREGPTR__RAZWI_0_MASK                                      (0xfffffff << DMA0_DMACH0_CH_WRKREGPTR__RAZWI_0_POS)
#define DMA0_DMACH0_CH_WRKREGPTR__RAZWI_0_SET(x)                                    (((x) & 0xfffffff ) << DMA0_DMACH0_CH_WRKREGPTR__RAZWI_0_POS)
#define DMA0_DMACH0_CH_WRKREGPTR__RAZWI_0_CLEAR                                     (~DMA0_DMACH0_CH_WRKREGPTR__RAZWI_0_MASK)


/* Register DMACH0_CH_WRKREGVAL */
#define DMA0_DMACH0_CH_WRKREGVAL_OFFSET                                             0x108c
#define DMA0_DMACH0_CH_WRKREGVAL_SIZE                                               32
#define DMA0_DMACH0_CH_WRKREGVAL_RESET                                              0x0

/* Fields for register DMACH0_CH_WRKREGVAL */

/* Field WRKREGVAL definitions */
#define DMA0_DMACH0_CH_WRKREGVAL__WRKREGVAL_POS                                     0
#define DMA0_DMACH0_CH_WRKREGVAL__WRKREGVAL_WIDTH                                   32
#define DMA0_DMACH0_CH_WRKREGVAL__WRKREGVAL_MASK                                    (0xffffffff << DMA0_DMACH0_CH_WRKREGVAL__WRKREGVAL_POS)
#define DMA0_DMACH0_CH_WRKREGVAL__WRKREGVAL_SET(x)                                  (((x) & 0xffffffff ) << DMA0_DMACH0_CH_WRKREGVAL__WRKREGVAL_POS)
#define DMA0_DMACH0_CH_WRKREGVAL__WRKREGVAL_CLEAR                                   (~DMA0_DMACH0_CH_WRKREGVAL__WRKREGVAL_MASK)


/* Register DMACH0_CH_ERRINFO */
#define DMA0_DMACH0_CH_ERRINFO_OFFSET                                               0x1090
#define DMA0_DMACH0_CH_ERRINFO_SIZE                                                 32
#define DMA0_DMACH0_CH_ERRINFO_RESET                                                0x0

/* Fields for register DMACH0_CH_ERRINFO */

/* Field BUSERR definitions */
#define DMA0_DMACH0_CH_ERRINFO__BUSERR_POS                                          0
#define DMA0_DMACH0_CH_ERRINFO__BUSERR_WIDTH                                        1
#define DMA0_DMACH0_CH_ERRINFO__BUSERR_MASK                                         (0x1 << DMA0_DMACH0_CH_ERRINFO__BUSERR_POS)
#define DMA0_DMACH0_CH_ERRINFO__BUSERR_SET(x)                                       (((x) & 0x1 ) << DMA0_DMACH0_CH_ERRINFO__BUSERR_POS)
#define DMA0_DMACH0_CH_ERRINFO__BUSERR_CLEAR                                        (~DMA0_DMACH0_CH_ERRINFO__BUSERR_MASK)

/* Field CFGERR definitions */
#define DMA0_DMACH0_CH_ERRINFO__CFGERR_POS                                          1
#define DMA0_DMACH0_CH_ERRINFO__CFGERR_WIDTH                                        1
#define DMA0_DMACH0_CH_ERRINFO__CFGERR_MASK                                         (0x1 << DMA0_DMACH0_CH_ERRINFO__CFGERR_POS)
#define DMA0_DMACH0_CH_ERRINFO__CFGERR_SET(x)                                       (((x) & 0x1 ) << DMA0_DMACH0_CH_ERRINFO__CFGERR_POS)
#define DMA0_DMACH0_CH_ERRINFO__CFGERR_CLEAR                                        (~DMA0_DMACH0_CH_ERRINFO__CFGERR_MASK)

/* Field SRCTRIGINSELERR definitions */
#define DMA0_DMACH0_CH_ERRINFO__SRCTRIGINSELERR_POS                                 2
#define DMA0_DMACH0_CH_ERRINFO__SRCTRIGINSELERR_WIDTH                               1
#define DMA0_DMACH0_CH_ERRINFO__SRCTRIGINSELERR_MASK                                (0x1 << DMA0_DMACH0_CH_ERRINFO__SRCTRIGINSELERR_POS)
#define DMA0_DMACH0_CH_ERRINFO__SRCTRIGINSELERR_SET(x)                              (((x) & 0x1 ) << DMA0_DMACH0_CH_ERRINFO__SRCTRIGINSELERR_POS)
#define DMA0_DMACH0_CH_ERRINFO__SRCTRIGINSELERR_CLEAR                               (~DMA0_DMACH0_CH_ERRINFO__SRCTRIGINSELERR_MASK)

/* Field DESTRIGINSELERR definitions */
#define DMA0_DMACH0_CH_ERRINFO__DESTRIGINSELERR_POS                                 3
#define DMA0_DMACH0_CH_ERRINFO__DESTRIGINSELERR_WIDTH                               1
#define DMA0_DMACH0_CH_ERRINFO__DESTRIGINSELERR_MASK                                (0x1 << DMA0_DMACH0_CH_ERRINFO__DESTRIGINSELERR_POS)
#define DMA0_DMACH0_CH_ERRINFO__DESTRIGINSELERR_SET(x)                              (((x) & 0x1 ) << DMA0_DMACH0_CH_ERRINFO__DESTRIGINSELERR_POS)
#define DMA0_DMACH0_CH_ERRINFO__DESTRIGINSELERR_CLEAR                               (~DMA0_DMACH0_CH_ERRINFO__DESTRIGINSELERR_MASK)

/* Field TRIGOUTSELERR definitions */
#define DMA0_DMACH0_CH_ERRINFO__TRIGOUTSELERR_POS                                   4
#define DMA0_DMACH0_CH_ERRINFO__TRIGOUTSELERR_WIDTH                                 1
#define DMA0_DMACH0_CH_ERRINFO__TRIGOUTSELERR_MASK                                  (0x1 << DMA0_DMACH0_CH_ERRINFO__TRIGOUTSELERR_POS)
#define DMA0_DMACH0_CH_ERRINFO__TRIGOUTSELERR_SET(x)                                (((x) & 0x1 ) << DMA0_DMACH0_CH_ERRINFO__TRIGOUTSELERR_POS)
#define DMA0_DMACH0_CH_ERRINFO__TRIGOUTSELERR_CLEAR                                 (~DMA0_DMACH0_CH_ERRINFO__TRIGOUTSELERR_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_ERRINFO__RAZWI_0_POS                                         5
#define DMA0_DMACH0_CH_ERRINFO__RAZWI_0_WIDTH                                       11
#define DMA0_DMACH0_CH_ERRINFO__RAZWI_0_MASK                                        (0x7ff << DMA0_DMACH0_CH_ERRINFO__RAZWI_0_POS)
#define DMA0_DMACH0_CH_ERRINFO__RAZWI_0_SET(x)                                      (((x) & 0x7ff ) << DMA0_DMACH0_CH_ERRINFO__RAZWI_0_POS)
#define DMA0_DMACH0_CH_ERRINFO__RAZWI_0_CLEAR                                       (~DMA0_DMACH0_CH_ERRINFO__RAZWI_0_MASK)

/* Field ERRINFO definitions */
#define DMA0_DMACH0_CH_ERRINFO__ERRINFO_POS                                         16
#define DMA0_DMACH0_CH_ERRINFO__ERRINFO_WIDTH                                       16
#define DMA0_DMACH0_CH_ERRINFO__ERRINFO_MASK                                        (0xffff << DMA0_DMACH0_CH_ERRINFO__ERRINFO_POS)
#define DMA0_DMACH0_CH_ERRINFO__ERRINFO_SET(x)                                      (((x) & 0xffff ) << DMA0_DMACH0_CH_ERRINFO__ERRINFO_POS)
#define DMA0_DMACH0_CH_ERRINFO__ERRINFO_CLEAR                                       (~DMA0_DMACH0_CH_ERRINFO__ERRINFO_MASK)


/* Register DMACH0_CH_IIDR */
#define DMA0_DMACH0_CH_IIDR_OFFSET                                                  0x10c8
#define DMA0_DMACH0_CH_IIDR_SIZE                                                    32
#define DMA0_DMACH0_CH_IIDR_RESET                                                   0x3a00043b

/* Fields for register DMACH0_CH_IIDR */

/* Field IMPLEMENTER definitions */
#define DMA0_DMACH0_CH_IIDR__IMPLEMENTER_POS                                        0
#define DMA0_DMACH0_CH_IIDR__IMPLEMENTER_WIDTH                                      12
#define DMA0_DMACH0_CH_IIDR__IMPLEMENTER_MASK                                       (0xfff << DMA0_DMACH0_CH_IIDR__IMPLEMENTER_POS)
#define DMA0_DMACH0_CH_IIDR__IMPLEMENTER_SET(x)                                     (((x) & 0xfff ) << DMA0_DMACH0_CH_IIDR__IMPLEMENTER_POS)
#define DMA0_DMACH0_CH_IIDR__IMPLEMENTER_CLEAR                                      (~DMA0_DMACH0_CH_IIDR__IMPLEMENTER_MASK)

/* Field REVISION definitions */
#define DMA0_DMACH0_CH_IIDR__REVISION_POS                                           12
#define DMA0_DMACH0_CH_IIDR__REVISION_WIDTH                                         4
#define DMA0_DMACH0_CH_IIDR__REVISION_MASK                                          (0xf << DMA0_DMACH0_CH_IIDR__REVISION_POS)
#define DMA0_DMACH0_CH_IIDR__REVISION_SET(x)                                        (((x) & 0xf ) << DMA0_DMACH0_CH_IIDR__REVISION_POS)
#define DMA0_DMACH0_CH_IIDR__REVISION_CLEAR                                         (~DMA0_DMACH0_CH_IIDR__REVISION_MASK)

/* Field VARIANT definitions */
#define DMA0_DMACH0_CH_IIDR__VARIANT_POS                                            16
#define DMA0_DMACH0_CH_IIDR__VARIANT_WIDTH                                          4
#define DMA0_DMACH0_CH_IIDR__VARIANT_MASK                                           (0xf << DMA0_DMACH0_CH_IIDR__VARIANT_POS)
#define DMA0_DMACH0_CH_IIDR__VARIANT_SET(x)                                         (((x) & 0xf ) << DMA0_DMACH0_CH_IIDR__VARIANT_POS)
#define DMA0_DMACH0_CH_IIDR__VARIANT_CLEAR                                          (~DMA0_DMACH0_CH_IIDR__VARIANT_MASK)

/* Field PRODUCTID definitions */
#define DMA0_DMACH0_CH_IIDR__PRODUCTID_POS                                          20
#define DMA0_DMACH0_CH_IIDR__PRODUCTID_WIDTH                                        12
#define DMA0_DMACH0_CH_IIDR__PRODUCTID_MASK                                         (0xfff << DMA0_DMACH0_CH_IIDR__PRODUCTID_POS)
#define DMA0_DMACH0_CH_IIDR__PRODUCTID_SET(x)                                       (((x) & 0xfff ) << DMA0_DMACH0_CH_IIDR__PRODUCTID_POS)
#define DMA0_DMACH0_CH_IIDR__PRODUCTID_CLEAR                                        (~DMA0_DMACH0_CH_IIDR__PRODUCTID_MASK)


/* Register DMACH0_CH_AIDR */
#define DMA0_DMACH0_CH_AIDR_OFFSET                                                  0x10cc
#define DMA0_DMACH0_CH_AIDR_SIZE                                                    32
#define DMA0_DMACH0_CH_AIDR_RESET                                                   0x0

/* Fields for register DMACH0_CH_AIDR */

/* Field ARCH_MINOR_REV definitions */
#define DMA0_DMACH0_CH_AIDR__ARCH_MINOR_REV_POS                                     0
#define DMA0_DMACH0_CH_AIDR__ARCH_MINOR_REV_WIDTH                                   4
#define DMA0_DMACH0_CH_AIDR__ARCH_MINOR_REV_MASK                                    (0xf << DMA0_DMACH0_CH_AIDR__ARCH_MINOR_REV_POS)
#define DMA0_DMACH0_CH_AIDR__ARCH_MINOR_REV_SET(x)                                  (((x) & 0xf ) << DMA0_DMACH0_CH_AIDR__ARCH_MINOR_REV_POS)
#define DMA0_DMACH0_CH_AIDR__ARCH_MINOR_REV_CLEAR                                   (~DMA0_DMACH0_CH_AIDR__ARCH_MINOR_REV_MASK)

/* Field ARCH_MAJOR_REV definitions */
#define DMA0_DMACH0_CH_AIDR__ARCH_MAJOR_REV_POS                                     4
#define DMA0_DMACH0_CH_AIDR__ARCH_MAJOR_REV_WIDTH                                   4
#define DMA0_DMACH0_CH_AIDR__ARCH_MAJOR_REV_MASK                                    (0xf << DMA0_DMACH0_CH_AIDR__ARCH_MAJOR_REV_POS)
#define DMA0_DMACH0_CH_AIDR__ARCH_MAJOR_REV_SET(x)                                  (((x) & 0xf ) << DMA0_DMACH0_CH_AIDR__ARCH_MAJOR_REV_POS)
#define DMA0_DMACH0_CH_AIDR__ARCH_MAJOR_REV_CLEAR                                   (~DMA0_DMACH0_CH_AIDR__ARCH_MAJOR_REV_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_AIDR__RAZWI_0_POS                                            8
#define DMA0_DMACH0_CH_AIDR__RAZWI_0_WIDTH                                          24
#define DMA0_DMACH0_CH_AIDR__RAZWI_0_MASK                                           (0xffffff << DMA0_DMACH0_CH_AIDR__RAZWI_0_POS)
#define DMA0_DMACH0_CH_AIDR__RAZWI_0_SET(x)                                         (((x) & 0xffffff ) << DMA0_DMACH0_CH_AIDR__RAZWI_0_POS)
#define DMA0_DMACH0_CH_AIDR__RAZWI_0_CLEAR                                          (~DMA0_DMACH0_CH_AIDR__RAZWI_0_MASK)


/* Register DMACH0_CH_ISSUECAP */
#define DMA0_DMACH0_CH_ISSUECAP_OFFSET                                              0x10e8
#define DMA0_DMACH0_CH_ISSUECAP_SIZE                                                32
#define DMA0_DMACH0_CH_ISSUECAP_RESET                                               0x7

/* Fields for register DMACH0_CH_ISSUECAP */

/* Field ISSUECAP definitions */
#define DMA0_DMACH0_CH_ISSUECAP__ISSUECAP_POS                                       0
#define DMA0_DMACH0_CH_ISSUECAP__ISSUECAP_WIDTH                                     3
#define DMA0_DMACH0_CH_ISSUECAP__ISSUECAP_MASK                                      (0x7 << DMA0_DMACH0_CH_ISSUECAP__ISSUECAP_POS)
#define DMA0_DMACH0_CH_ISSUECAP__ISSUECAP_SET(x)                                    (((x) & 0x7 ) << DMA0_DMACH0_CH_ISSUECAP__ISSUECAP_POS)
#define DMA0_DMACH0_CH_ISSUECAP__ISSUECAP_CLEAR                                     (~DMA0_DMACH0_CH_ISSUECAP__ISSUECAP_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_ISSUECAP__RAZWI_0_POS                                        3
#define DMA0_DMACH0_CH_ISSUECAP__RAZWI_0_WIDTH                                      29
#define DMA0_DMACH0_CH_ISSUECAP__RAZWI_0_MASK                                       (0x1fffffff << DMA0_DMACH0_CH_ISSUECAP__RAZWI_0_POS)
#define DMA0_DMACH0_CH_ISSUECAP__RAZWI_0_SET(x)                                     (((x) & 0x1fffffff ) << DMA0_DMACH0_CH_ISSUECAP__RAZWI_0_POS)
#define DMA0_DMACH0_CH_ISSUECAP__RAZWI_0_CLEAR                                      (~DMA0_DMACH0_CH_ISSUECAP__RAZWI_0_MASK)


/* Register DMACH0_CH_BUILDCFG0 */
#define DMA0_DMACH0_CH_BUILDCFG0_OFFSET                                             0x10f8
#define DMA0_DMACH0_CH_BUILDCFG0_SIZE                                               32
#define DMA0_DMACH0_CH_BUILDCFG0_RESET                                              0x3ce0000f

/* Fields for register DMACH0_CH_BUILDCFG0 */

/* Field DATA_BUFF_SIZE definitions */
#define DMA0_DMACH0_CH_BUILDCFG0__DATA_BUFF_SIZE_POS                                0
#define DMA0_DMACH0_CH_BUILDCFG0__DATA_BUFF_SIZE_WIDTH                              8
#define DMA0_DMACH0_CH_BUILDCFG0__DATA_BUFF_SIZE_MASK                               (0xff << DMA0_DMACH0_CH_BUILDCFG0__DATA_BUFF_SIZE_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__DATA_BUFF_SIZE_SET(x)                             (((x) & 0xff ) << DMA0_DMACH0_CH_BUILDCFG0__DATA_BUFF_SIZE_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__DATA_BUFF_SIZE_CLEAR                              (~DMA0_DMACH0_CH_BUILDCFG0__DATA_BUFF_SIZE_MASK)

/* Field CMD_BUFF_SIZE definitions */
#define DMA0_DMACH0_CH_BUILDCFG0__CMD_BUFF_SIZE_POS                                 8
#define DMA0_DMACH0_CH_BUILDCFG0__CMD_BUFF_SIZE_WIDTH                               8
#define DMA0_DMACH0_CH_BUILDCFG0__CMD_BUFF_SIZE_MASK                                (0xff << DMA0_DMACH0_CH_BUILDCFG0__CMD_BUFF_SIZE_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__CMD_BUFF_SIZE_SET(x)                              (((x) & 0xff ) << DMA0_DMACH0_CH_BUILDCFG0__CMD_BUFF_SIZE_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__CMD_BUFF_SIZE_CLEAR                               (~DMA0_DMACH0_CH_BUILDCFG0__CMD_BUFF_SIZE_MASK)

/* Field ADDR_WIDTH definitions */
#define DMA0_DMACH0_CH_BUILDCFG0__ADDR_WIDTH_POS                                    16
#define DMA0_DMACH0_CH_BUILDCFG0__ADDR_WIDTH_WIDTH                                  6
#define DMA0_DMACH0_CH_BUILDCFG0__ADDR_WIDTH_MASK                                   (0x3f << DMA0_DMACH0_CH_BUILDCFG0__ADDR_WIDTH_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__ADDR_WIDTH_SET(x)                                 (((x) & 0x3f ) << DMA0_DMACH0_CH_BUILDCFG0__ADDR_WIDTH_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__ADDR_WIDTH_CLEAR                                  (~DMA0_DMACH0_CH_BUILDCFG0__ADDR_WIDTH_MASK)

/* Field DATA_WIDTH definitions */
#define DMA0_DMACH0_CH_BUILDCFG0__DATA_WIDTH_POS                                    22
#define DMA0_DMACH0_CH_BUILDCFG0__DATA_WIDTH_WIDTH                                  3
#define DMA0_DMACH0_CH_BUILDCFG0__DATA_WIDTH_MASK                                   (0x7 << DMA0_DMACH0_CH_BUILDCFG0__DATA_WIDTH_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__DATA_WIDTH_SET(x)                                 (((x) & 0x7 ) << DMA0_DMACH0_CH_BUILDCFG0__DATA_WIDTH_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__DATA_WIDTH_CLEAR                                  (~DMA0_DMACH0_CH_BUILDCFG0__DATA_WIDTH_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_BUILDCFG0__RAZWI_0_POS                                       25
#define DMA0_DMACH0_CH_BUILDCFG0__RAZWI_0_WIDTH                                     1
#define DMA0_DMACH0_CH_BUILDCFG0__RAZWI_0_MASK                                      (0x1 << DMA0_DMACH0_CH_BUILDCFG0__RAZWI_0_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__RAZWI_0_SET(x)                                    (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG0__RAZWI_0_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__RAZWI_0_CLEAR                                     (~DMA0_DMACH0_CH_BUILDCFG0__RAZWI_0_MASK)

/* Field INC_WIDTH definitions */
#define DMA0_DMACH0_CH_BUILDCFG0__INC_WIDTH_POS                                     26
#define DMA0_DMACH0_CH_BUILDCFG0__INC_WIDTH_WIDTH                                   4
#define DMA0_DMACH0_CH_BUILDCFG0__INC_WIDTH_MASK                                    (0xf << DMA0_DMACH0_CH_BUILDCFG0__INC_WIDTH_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__INC_WIDTH_SET(x)                                  (((x) & 0xf ) << DMA0_DMACH0_CH_BUILDCFG0__INC_WIDTH_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__INC_WIDTH_CLEAR                                   (~DMA0_DMACH0_CH_BUILDCFG0__INC_WIDTH_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMACH0_CH_BUILDCFG0__RAZWI_1_POS                                       30
#define DMA0_DMACH0_CH_BUILDCFG0__RAZWI_1_WIDTH                                     2
#define DMA0_DMACH0_CH_BUILDCFG0__RAZWI_1_MASK                                      (0x3 << DMA0_DMACH0_CH_BUILDCFG0__RAZWI_1_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__RAZWI_1_SET(x)                                    (((x) & 0x3 ) << DMA0_DMACH0_CH_BUILDCFG0__RAZWI_1_POS)
#define DMA0_DMACH0_CH_BUILDCFG0__RAZWI_1_CLEAR                                     (~DMA0_DMACH0_CH_BUILDCFG0__RAZWI_1_MASK)


/* Register DMACH0_CH_BUILDCFG1 */
#define DMA0_DMACH0_CH_BUILDCFG1_OFFSET                                             0x10fc
#define DMA0_DMACH0_CH_BUILDCFG1_SIZE                                               32
#define DMA0_DMACH0_CH_BUILDCFG1_RESET                                              0x7bf

/* Fields for register DMACH0_CH_BUILDCFG1 */

/* Field HAS_XSIZEHI definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_XSIZEHI_POS                                   0
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_XSIZEHI_WIDTH                                 1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_XSIZEHI_MASK                                  (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_XSIZEHI_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_XSIZEHI_SET(x)                                (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_XSIZEHI_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_XSIZEHI_CLEAR                                 (~DMA0_DMACH0_CH_BUILDCFG1__HAS_XSIZEHI_MASK)

/* Field HAS_WRAP definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_WRAP_POS                                      1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_WRAP_WIDTH                                    1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_WRAP_MASK                                     (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_WRAP_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_WRAP_SET(x)                                   (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_WRAP_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_WRAP_CLEAR                                    (~DMA0_DMACH0_CH_BUILDCFG1__HAS_WRAP_MASK)

/* Field HAS_2D definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_2D_POS                                        2
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_2D_WIDTH                                      1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_2D_MASK                                       (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_2D_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_2D_SET(x)                                     (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_2D_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_2D_CLEAR                                      (~DMA0_DMACH0_CH_BUILDCFG1__HAS_2D_MASK)

/* Field HAS_TMPLT definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TMPLT_POS                                     3
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TMPLT_WIDTH                                   1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TMPLT_MASK                                    (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_TMPLT_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TMPLT_SET(x)                                  (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_TMPLT_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TMPLT_CLEAR                                   (~DMA0_DMACH0_CH_BUILDCFG1__HAS_TMPLT_MASK)

/* Field HAS_TRIG definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIG_POS                                      4
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIG_WIDTH                                    1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIG_MASK                                     (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIG_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIG_SET(x)                                   (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIG_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIG_CLEAR                                    (~DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIG_MASK)

/* Field HAS_TRIGIN definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGIN_POS                                    5
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGIN_WIDTH                                  1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGIN_MASK                                   (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGIN_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGIN_SET(x)                                 (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGIN_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGIN_CLEAR                                  (~DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGIN_MASK)

/* Field HAS_TRIGOUT definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGOUT_POS                                   6
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGOUT_WIDTH                                 1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGOUT_MASK                                  (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGOUT_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGOUT_SET(x)                                (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGOUT_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGOUT_CLEAR                                 (~DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGOUT_MASK)

/* Field HAS_TRIGSEL definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGSEL_POS                                   7
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGSEL_WIDTH                                 1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGSEL_MASK                                  (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGSEL_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGSEL_SET(x)                                (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGSEL_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGSEL_CLEAR                                 (~DMA0_DMACH0_CH_BUILDCFG1__HAS_TRIGSEL_MASK)

/* Field HAS_CMDLINK definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_CMDLINK_POS                                   8
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_CMDLINK_WIDTH                                 1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_CMDLINK_MASK                                  (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_CMDLINK_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_CMDLINK_SET(x)                                (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_CMDLINK_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_CMDLINK_CLEAR                                 (~DMA0_DMACH0_CH_BUILDCFG1__HAS_CMDLINK_MASK)

/* Field HAS_AUTO definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_AUTO_POS                                      9
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_AUTO_WIDTH                                    1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_AUTO_MASK                                     (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_AUTO_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_AUTO_SET(x)                                   (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_AUTO_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_AUTO_CLEAR                                    (~DMA0_DMACH0_CH_BUILDCFG1__HAS_AUTO_MASK)

/* Field HAS_WRKREG definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_WRKREG_POS                                    10
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_WRKREG_WIDTH                                  1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_WRKREG_MASK                                   (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_WRKREG_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_WRKREG_SET(x)                                 (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_WRKREG_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_WRKREG_CLEAR                                  (~DMA0_DMACH0_CH_BUILDCFG1__HAS_WRKREG_MASK)

/* Field HAS_STREAM definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAM_POS                                    11
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAM_WIDTH                                  1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAM_MASK                                   (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAM_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAM_SET(x)                                 (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAM_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAM_CLEAR                                  (~DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAM_MASK)

/* Field HAS_STREAMSEL definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAMSEL_POS                                 12
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAMSEL_WIDTH                               1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAMSEL_MASK                                (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAMSEL_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAMSEL_SET(x)                              (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAMSEL_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAMSEL_CLEAR                               (~DMA0_DMACH0_CH_BUILDCFG1__HAS_STREAMSEL_MASK)

/* Field RAZWI_0 definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__RAZWI_0_POS                                       13
#define DMA0_DMACH0_CH_BUILDCFG1__RAZWI_0_WIDTH                                     5
#define DMA0_DMACH0_CH_BUILDCFG1__RAZWI_0_MASK                                      (0x1f << DMA0_DMACH0_CH_BUILDCFG1__RAZWI_0_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__RAZWI_0_SET(x)                                    (((x) & 0x1f ) << DMA0_DMACH0_CH_BUILDCFG1__RAZWI_0_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__RAZWI_0_CLEAR                                     (~DMA0_DMACH0_CH_BUILDCFG1__RAZWI_0_MASK)

/* Field HAS_GPOSEL definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_GPOSEL_POS                                    18
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_GPOSEL_WIDTH                                  1
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_GPOSEL_MASK                                   (0x1 << DMA0_DMACH0_CH_BUILDCFG1__HAS_GPOSEL_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_GPOSEL_SET(x)                                 (((x) & 0x1 ) << DMA0_DMACH0_CH_BUILDCFG1__HAS_GPOSEL_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__HAS_GPOSEL_CLEAR                                  (~DMA0_DMACH0_CH_BUILDCFG1__HAS_GPOSEL_MASK)

/* Field RAZWI_1 definitions */
#define DMA0_DMACH0_CH_BUILDCFG1__RAZWI_1_POS                                       19
#define DMA0_DMACH0_CH_BUILDCFG1__RAZWI_1_WIDTH                                     13
#define DMA0_DMACH0_CH_BUILDCFG1__RAZWI_1_MASK                                      (0x1fff << DMA0_DMACH0_CH_BUILDCFG1__RAZWI_1_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__RAZWI_1_SET(x)                                    (((x) & 0x1fff ) << DMA0_DMACH0_CH_BUILDCFG1__RAZWI_1_POS)
#define DMA0_DMACH0_CH_BUILDCFG1__RAZWI_1_CLEAR                                     (~DMA0_DMACH0_CH_BUILDCFG1__RAZWI_1_MASK)


#ifdef __cplusplus
}
#endif

#endif // _DMA0_REGISTERS_H_
