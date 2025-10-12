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

#ifndef _SOC_REGISTERS_H_
#define _SOC_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define SOC_S_BASE_ADDRESS                                                          MEMMAP_SOC_BASE_ADDRESS
#define SOC_S_END_ADDRESS                                                           MEMMAP_SOC_END_ADDRESS

#define SOC_NS_BASE_ADDRESS                                                         MEMMAP_SOC_NS_BASE_ADDRESS
#define SOC_NS_END_ADDRESS                                                          MEMMAP_SOC_NS_END_ADDRESS

#define SOC_BASE_ADDRESS                                                            SOC_S_BASE_ADDRESS
#define SOC_END_ADDRESS                                                             SOC_S_END_ADDRESS


/* Register SOC_REG_CPU_CTRL_0*/
#define SOC_SOC_REG_CPU_CTRL_0_OFFSET                                               0x0
#define SOC_SOC_REG_CPU_CTRL_0_SIZE                                                 32
#define SOC_SOC_REG_CPU_CTRL_0_RESET                                                0xbd

/* Fields for register SOC_REG_CPU_CTRL_0 */

/* Field CPU0RSTREQENRST definitions */
#define SOC_SOC_REG_CPU_CTRL_0__CPU0RSTREQENRST_POS                                 0
#define SOC_SOC_REG_CPU_CTRL_0__CPU0RSTREQENRST_WIDTH                               1
#define SOC_SOC_REG_CPU_CTRL_0__CPU0RSTREQENRST_MASK                                (0x1 << SOC_SOC_REG_CPU_CTRL_0__CPU0RSTREQENRST_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0RSTREQENRST_SET(x)                              (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTRL_0__CPU0RSTREQENRST_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0RSTREQENRST_CLEAR                               (~SOC_SOC_REG_CPU_CTRL_0__CPU0RSTREQENRST_MASK)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0RSTREQENRST_RESET                               0x1

/* Field CPU0WAITRST definitions */
#define SOC_SOC_REG_CPU_CTRL_0__CPU0WAITRST_POS                                     1
#define SOC_SOC_REG_CPU_CTRL_0__CPU0WAITRST_WIDTH                                   1
#define SOC_SOC_REG_CPU_CTRL_0__CPU0WAITRST_MASK                                    (0x1 << SOC_SOC_REG_CPU_CTRL_0__CPU0WAITRST_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0WAITRST_SET(x)                                  (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTRL_0__CPU0WAITRST_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0WAITRST_CLEAR                                   (~SOC_SOC_REG_CPU_CTRL_0__CPU0WAITRST_MASK)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0WAITRST_RESET                                   0x0

/* Field CPU0INTNMIENABLERST definitions */
#define SOC_SOC_REG_CPU_CTRL_0__CPU0INTNMIENABLERST_POS                             2
#define SOC_SOC_REG_CPU_CTRL_0__CPU0INTNMIENABLERST_WIDTH                           1
#define SOC_SOC_REG_CPU_CTRL_0__CPU0INTNMIENABLERST_MASK                            (0x1 << SOC_SOC_REG_CPU_CTRL_0__CPU0INTNMIENABLERST_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0INTNMIENABLERST_SET(x)                          (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTRL_0__CPU0INTNMIENABLERST_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0INTNMIENABLERST_CLEAR                           (~SOC_SOC_REG_CPU_CTRL_0__CPU0INTNMIENABLERST_MASK)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0INTNMIENABLERST_RESET                           0x1

/* Field CPU0EXPNMIENABLERST definitions */
#define SOC_SOC_REG_CPU_CTRL_0__CPU0EXPNMIENABLERST_POS                             3
#define SOC_SOC_REG_CPU_CTRL_0__CPU0EXPNMIENABLERST_WIDTH                           1
#define SOC_SOC_REG_CPU_CTRL_0__CPU0EXPNMIENABLERST_MASK                            (0x1 << SOC_SOC_REG_CPU_CTRL_0__CPU0EXPNMIENABLERST_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0EXPNMIENABLERST_SET(x)                          (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTRL_0__CPU0EXPNMIENABLERST_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0EXPNMIENABLERST_CLEAR                           (~SOC_SOC_REG_CPU_CTRL_0__CPU0EXPNMIENABLERST_MASK)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0EXPNMIENABLERST_RESET                           0x1

/* Field CPU0WAITCLR definitions */
#define SOC_SOC_REG_CPU_CTRL_0__CPU0WAITCLR_POS                                     4
#define SOC_SOC_REG_CPU_CTRL_0__CPU0WAITCLR_WIDTH                                   1
#define SOC_SOC_REG_CPU_CTRL_0__CPU0WAITCLR_MASK                                    (0x1 << SOC_SOC_REG_CPU_CTRL_0__CPU0WAITCLR_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0WAITCLR_SET(x)                                  (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTRL_0__CPU0WAITCLR_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0WAITCLR_CLEAR                                   (~SOC_SOC_REG_CPU_CTRL_0__CPU0WAITCLR_MASK)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0WAITCLR_RESET                                   0x1

/* Field CPU0CFGFPU definitions */
#define SOC_SOC_REG_CPU_CTRL_0__CPU0CFGFPU_POS                                      5
#define SOC_SOC_REG_CPU_CTRL_0__CPU0CFGFPU_WIDTH                                    1
#define SOC_SOC_REG_CPU_CTRL_0__CPU0CFGFPU_MASK                                     (0x1 << SOC_SOC_REG_CPU_CTRL_0__CPU0CFGFPU_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0CFGFPU_SET(x)                                   (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTRL_0__CPU0CFGFPU_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0CFGFPU_CLEAR                                    (~SOC_SOC_REG_CPU_CTRL_0__CPU0CFGFPU_MASK)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0CFGFPU_RESET                                    0x1

/* Field CPU0CFGMVE definitions */
#define SOC_SOC_REG_CPU_CTRL_0__CPU0CFGMVE_POS                                      6
#define SOC_SOC_REG_CPU_CTRL_0__CPU0CFGMVE_WIDTH                                    2
#define SOC_SOC_REG_CPU_CTRL_0__CPU0CFGMVE_MASK                                     (0x3 << SOC_SOC_REG_CPU_CTRL_0__CPU0CFGMVE_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0CFGMVE_SET(x)                                   (((x) & 0x3 ) << SOC_SOC_REG_CPU_CTRL_0__CPU0CFGMVE_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0CFGMVE_CLEAR                                    (~SOC_SOC_REG_CPU_CTRL_0__CPU0CFGMVE_MASK)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0CFGMVE_RESET                                    0x2

/* Field CPU0MPUNSDISABLE definitions */
#define SOC_SOC_REG_CPU_CTRL_0__CPU0MPUNSDISABLE_POS                                8
#define SOC_SOC_REG_CPU_CTRL_0__CPU0MPUNSDISABLE_WIDTH                              1
#define SOC_SOC_REG_CPU_CTRL_0__CPU0MPUNSDISABLE_MASK                               (0x1 << SOC_SOC_REG_CPU_CTRL_0__CPU0MPUNSDISABLE_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0MPUNSDISABLE_SET(x)                             (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTRL_0__CPU0MPUNSDISABLE_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0MPUNSDISABLE_CLEAR                              (~SOC_SOC_REG_CPU_CTRL_0__CPU0MPUNSDISABLE_MASK)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0MPUNSDISABLE_RESET                              0x0

/* Field CPU0MPUSDISABLE definitions */
#define SOC_SOC_REG_CPU_CTRL_0__CPU0MPUSDISABLE_POS                                 9
#define SOC_SOC_REG_CPU_CTRL_0__CPU0MPUSDISABLE_WIDTH                               1
#define SOC_SOC_REG_CPU_CTRL_0__CPU0MPUSDISABLE_MASK                                (0x1 << SOC_SOC_REG_CPU_CTRL_0__CPU0MPUSDISABLE_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0MPUSDISABLE_SET(x)                              (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTRL_0__CPU0MPUSDISABLE_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0MPUSDISABLE_CLEAR                               (~SOC_SOC_REG_CPU_CTRL_0__CPU0MPUSDISABLE_MASK)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0MPUSDISABLE_RESET                               0x0

/* Field CPU0INITL1RSTDIS definitions */
#define SOC_SOC_REG_CPU_CTRL_0__CPU0INITL1RSTDIS_POS                                10
#define SOC_SOC_REG_CPU_CTRL_0__CPU0INITL1RSTDIS_WIDTH                              1
#define SOC_SOC_REG_CPU_CTRL_0__CPU0INITL1RSTDIS_MASK                               (0x1 << SOC_SOC_REG_CPU_CTRL_0__CPU0INITL1RSTDIS_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0INITL1RSTDIS_SET(x)                             (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTRL_0__CPU0INITL1RSTDIS_POS)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0INITL1RSTDIS_CLEAR                              (~SOC_SOC_REG_CPU_CTRL_0__CPU0INITL1RSTDIS_MASK)
#define SOC_SOC_REG_CPU_CTRL_0__CPU0INITL1RSTDIS_RESET                              0x0

/* Field LOCKNSVTOR0 definitions */
#define SOC_SOC_REG_CPU_CTRL_0__LOCKNSVTOR0_POS                                     11
#define SOC_SOC_REG_CPU_CTRL_0__LOCKNSVTOR0_WIDTH                                   1
#define SOC_SOC_REG_CPU_CTRL_0__LOCKNSVTOR0_MASK                                    (0x1 << SOC_SOC_REG_CPU_CTRL_0__LOCKNSVTOR0_POS)
#define SOC_SOC_REG_CPU_CTRL_0__LOCKNSVTOR0_SET(x)                                  (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTRL_0__LOCKNSVTOR0_POS)
#define SOC_SOC_REG_CPU_CTRL_0__LOCKNSVTOR0_CLEAR                                   (~SOC_SOC_REG_CPU_CTRL_0__LOCKNSVTOR0_MASK)
#define SOC_SOC_REG_CPU_CTRL_0__LOCKNSVTOR0_RESET                                   0x0

/* Field LOCKNSMPU0 definitions */
#define SOC_SOC_REG_CPU_CTRL_0__LOCKNSMPU0_POS                                      12
#define SOC_SOC_REG_CPU_CTRL_0__LOCKNSMPU0_WIDTH                                    1
#define SOC_SOC_REG_CPU_CTRL_0__LOCKNSMPU0_MASK                                     (0x1 << SOC_SOC_REG_CPU_CTRL_0__LOCKNSMPU0_POS)
#define SOC_SOC_REG_CPU_CTRL_0__LOCKNSMPU0_SET(x)                                   (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTRL_0__LOCKNSMPU0_POS)
#define SOC_SOC_REG_CPU_CTRL_0__LOCKNSMPU0_CLEAR                                    (~SOC_SOC_REG_CPU_CTRL_0__LOCKNSMPU0_MASK)
#define SOC_SOC_REG_CPU_CTRL_0__LOCKNSMPU0_RESET                                    0x0


/* Register SOC_REG_CPU_CTRL_1*/
#define SOC_SOC_REG_CPU_CTRL_1_OFFSET                                               0x4
#define SOC_SOC_REG_CPU_CTRL_1_SIZE                                                 32
#define SOC_SOC_REG_CPU_CTRL_1_RESET                                                0x220000

/* Fields for register SOC_REG_CPU_CTRL_1 */

/* Field INITSVTOR0RST_31_7 definitions */
#define SOC_SOC_REG_CPU_CTRL_1__INITSVTOR0RST_31_7_POS                              0
#define SOC_SOC_REG_CPU_CTRL_1__INITSVTOR0RST_31_7_WIDTH                            25
#define SOC_SOC_REG_CPU_CTRL_1__INITSVTOR0RST_31_7_MASK                             (0x1ffffff << SOC_SOC_REG_CPU_CTRL_1__INITSVTOR0RST_31_7_POS)
#define SOC_SOC_REG_CPU_CTRL_1__INITSVTOR0RST_31_7_SET(x)                           (((x) & 0x1ffffff ) << SOC_SOC_REG_CPU_CTRL_1__INITSVTOR0RST_31_7_POS)
#define SOC_SOC_REG_CPU_CTRL_1__INITSVTOR0RST_31_7_CLEAR                            (~SOC_SOC_REG_CPU_CTRL_1__INITSVTOR0RST_31_7_MASK)
#define SOC_SOC_REG_CPU_CTRL_1__INITSVTOR0RST_31_7_RESET                            0x220000


/* Register SOC_REG_CPU_CTRL_2*/
#define SOC_SOC_REG_CPU_CTRL_2_OFFSET                                               0x8
#define SOC_SOC_REG_CPU_CTRL_2_SIZE                                                 32
#define SOC_SOC_REG_CPU_CTRL_2_RESET                                                0x0

/* Fields for register SOC_REG_CPU_CTRL_2 */

/* Field CPU0CFGSSTCALIB definitions */
#define SOC_SOC_REG_CPU_CTRL_2__CPU0CFGSSTCALIB_POS                                 0
#define SOC_SOC_REG_CPU_CTRL_2__CPU0CFGSSTCALIB_WIDTH                               25
#define SOC_SOC_REG_CPU_CTRL_2__CPU0CFGSSTCALIB_MASK                                (0x1ffffff << SOC_SOC_REG_CPU_CTRL_2__CPU0CFGSSTCALIB_POS)
#define SOC_SOC_REG_CPU_CTRL_2__CPU0CFGSSTCALIB_SET(x)                              (((x) & 0x1ffffff ) << SOC_SOC_REG_CPU_CTRL_2__CPU0CFGSSTCALIB_POS)
#define SOC_SOC_REG_CPU_CTRL_2__CPU0CFGSSTCALIB_CLEAR                               (~SOC_SOC_REG_CPU_CTRL_2__CPU0CFGSSTCALIB_MASK)
#define SOC_SOC_REG_CPU_CTRL_2__CPU0CFGSSTCALIB_RESET                               0x0


/* Register SOC_REG_CPU_CTRL_3*/
#define SOC_SOC_REG_CPU_CTRL_3_OFFSET                                               0xC
#define SOC_SOC_REG_CPU_CTRL_3_SIZE                                                 32
#define SOC_SOC_REG_CPU_CTRL_3_RESET                                                0x0

/* Fields for register SOC_REG_CPU_CTRL_3 */

/* Field CPU0CFGNSSTCALIB definitions */
#define SOC_SOC_REG_CPU_CTRL_3__CPU0CFGNSSTCALIB_POS                                0
#define SOC_SOC_REG_CPU_CTRL_3__CPU0CFGNSSTCALIB_WIDTH                              25
#define SOC_SOC_REG_CPU_CTRL_3__CPU0CFGNSSTCALIB_MASK                               (0x1ffffff << SOC_SOC_REG_CPU_CTRL_3__CPU0CFGNSSTCALIB_POS)
#define SOC_SOC_REG_CPU_CTRL_3__CPU0CFGNSSTCALIB_SET(x)                             (((x) & 0x1ffffff ) << SOC_SOC_REG_CPU_CTRL_3__CPU0CFGNSSTCALIB_POS)
#define SOC_SOC_REG_CPU_CTRL_3__CPU0CFGNSSTCALIB_CLEAR                              (~SOC_SOC_REG_CPU_CTRL_3__CPU0CFGNSSTCALIB_MASK)
#define SOC_SOC_REG_CPU_CTRL_3__CPU0CFGNSSTCALIB_RESET                              0x0


/* Register SOC_REG_CPU_STAT*/
#define SOC_SOC_REG_CPU_STAT_OFFSET                                                 0x10
#define SOC_SOC_REG_CPU_STAT_SIZE                                                   32
#define SOC_SOC_REG_CPU_STAT_RESET                                                  0x0

/* Fields for register SOC_REG_CPU_STAT */

/* Field CPU0LOCKUP definitions */
#define SOC_SOC_REG_CPU_STAT__CPU0LOCKUP_POS                                        0
#define SOC_SOC_REG_CPU_STAT__CPU0LOCKUP_WIDTH                                      1
#define SOC_SOC_REG_CPU_STAT__CPU0LOCKUP_MASK                                       (0x1 << SOC_SOC_REG_CPU_STAT__CPU0LOCKUP_POS)
#define SOC_SOC_REG_CPU_STAT__CPU0LOCKUP_SET(x)                                     (((x) & 0x1 ) << SOC_SOC_REG_CPU_STAT__CPU0LOCKUP_POS)
#define SOC_SOC_REG_CPU_STAT__CPU0LOCKUP_CLEAR                                      (~SOC_SOC_REG_CPU_STAT__CPU0LOCKUP_MASK)
#define SOC_SOC_REG_CPU_STAT__CPU0LOCKUP_RESET                                      0x0

/* Field CPU0WAITCLRRESP definitions */
#define SOC_SOC_REG_CPU_STAT__CPU0WAITCLRRESP_POS                                   1
#define SOC_SOC_REG_CPU_STAT__CPU0WAITCLRRESP_WIDTH                                 1
#define SOC_SOC_REG_CPU_STAT__CPU0WAITCLRRESP_MASK                                  (0x1 << SOC_SOC_REG_CPU_STAT__CPU0WAITCLRRESP_POS)
#define SOC_SOC_REG_CPU_STAT__CPU0WAITCLRRESP_SET(x)                                (((x) & 0x1 ) << SOC_SOC_REG_CPU_STAT__CPU0WAITCLRRESP_POS)
#define SOC_SOC_REG_CPU_STAT__CPU0WAITCLRRESP_CLEAR                                 (~SOC_SOC_REG_CPU_STAT__CPU0WAITCLRRESP_MASK)
#define SOC_SOC_REG_CPU_STAT__CPU0WAITCLRRESP_RESET                                 0x0


/* Register SOC_REG_CPU_CTI_CTRL*/
#define SOC_SOC_REG_CPU_CTI_CTRL_OFFSET                                             0x14
#define SOC_SOC_REG_CPU_CTI_CTRL_SIZE                                               32
#define SOC_SOC_REG_CPU_CTI_CTRL_RESET                                              0x0

/* Fields for register SOC_REG_CPU_CTI_CTRL */

/* Field CPU0DBGRESTART definitions */
#define SOC_SOC_REG_CPU_CTI_CTRL__CPU0DBGRESTART_POS                                0
#define SOC_SOC_REG_CPU_CTI_CTRL__CPU0DBGRESTART_WIDTH                              1
#define SOC_SOC_REG_CPU_CTI_CTRL__CPU0DBGRESTART_MASK                               (0x1 << SOC_SOC_REG_CPU_CTI_CTRL__CPU0DBGRESTART_POS)
#define SOC_SOC_REG_CPU_CTI_CTRL__CPU0DBGRESTART_SET(x)                             (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTI_CTRL__CPU0DBGRESTART_POS)
#define SOC_SOC_REG_CPU_CTI_CTRL__CPU0DBGRESTART_CLEAR                              (~SOC_SOC_REG_CPU_CTI_CTRL__CPU0DBGRESTART_MASK)
#define SOC_SOC_REG_CPU_CTI_CTRL__CPU0DBGRESTART_RESET                              0x0

/* Field CPU0EDBGRQ definitions */
#define SOC_SOC_REG_CPU_CTI_CTRL__CPU0EDBGRQ_POS                                    1
#define SOC_SOC_REG_CPU_CTI_CTRL__CPU0EDBGRQ_WIDTH                                  1
#define SOC_SOC_REG_CPU_CTI_CTRL__CPU0EDBGRQ_MASK                                   (0x1 << SOC_SOC_REG_CPU_CTI_CTRL__CPU0EDBGRQ_POS)
#define SOC_SOC_REG_CPU_CTI_CTRL__CPU0EDBGRQ_SET(x)                                 (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTI_CTRL__CPU0EDBGRQ_POS)
#define SOC_SOC_REG_CPU_CTI_CTRL__CPU0EDBGRQ_CLEAR                                  (~SOC_SOC_REG_CPU_CTI_CTRL__CPU0EDBGRQ_MASK)
#define SOC_SOC_REG_CPU_CTI_CTRL__CPU0EDBGRQ_RESET                                  0x0


/* Register SOC_REG_CPU_CTI_STAT*/
#define SOC_SOC_REG_CPU_CTI_STAT_OFFSET                                             0x18
#define SOC_SOC_REG_CPU_CTI_STAT_SIZE                                               32
#define SOC_SOC_REG_CPU_CTI_STAT_RESET                                              0x0

/* Fields for register SOC_REG_CPU_CTI_STAT */

/* Field CPU0HALTED definitions */
#define SOC_SOC_REG_CPU_CTI_STAT__CPU0HALTED_POS                                    0
#define SOC_SOC_REG_CPU_CTI_STAT__CPU0HALTED_WIDTH                                  1
#define SOC_SOC_REG_CPU_CTI_STAT__CPU0HALTED_MASK                                   (0x1 << SOC_SOC_REG_CPU_CTI_STAT__CPU0HALTED_POS)
#define SOC_SOC_REG_CPU_CTI_STAT__CPU0HALTED_SET(x)                                 (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTI_STAT__CPU0HALTED_POS)
#define SOC_SOC_REG_CPU_CTI_STAT__CPU0HALTED_CLEAR                                  (~SOC_SOC_REG_CPU_CTI_STAT__CPU0HALTED_MASK)
#define SOC_SOC_REG_CPU_CTI_STAT__CPU0HALTED_RESET                                  0x0

/* Field CPU0DBGRESTARTED definitions */
#define SOC_SOC_REG_CPU_CTI_STAT__CPU0DBGRESTARTED_POS                              1
#define SOC_SOC_REG_CPU_CTI_STAT__CPU0DBGRESTARTED_WIDTH                            1
#define SOC_SOC_REG_CPU_CTI_STAT__CPU0DBGRESTARTED_MASK                             (0x1 << SOC_SOC_REG_CPU_CTI_STAT__CPU0DBGRESTARTED_POS)
#define SOC_SOC_REG_CPU_CTI_STAT__CPU0DBGRESTARTED_SET(x)                           (((x) & 0x1 ) << SOC_SOC_REG_CPU_CTI_STAT__CPU0DBGRESTARTED_POS)
#define SOC_SOC_REG_CPU_CTI_STAT__CPU0DBGRESTARTED_CLEAR                            (~SOC_SOC_REG_CPU_CTI_STAT__CPU0DBGRESTARTED_MASK)
#define SOC_SOC_REG_CPU_CTI_STAT__CPU0DBGRESTARTED_RESET                            0x0


/* Register SOC_REG_DBG_CTRL_0*/
#define SOC_SOC_REG_DBG_CTRL_0_OFFSET                                               0x1C
#define SOC_SOC_REG_DBG_CTRL_0_SIZE                                                 32
#define SOC_SOC_REG_DBG_CTRL_0_RESET                                                0x3f

/* Fields for register SOC_REG_DBG_CTRL_0 */

/* Field DBGENSELDIS definitions */
#define SOC_SOC_REG_DBG_CTRL_0__DBGENSELDIS_POS                                     0
#define SOC_SOC_REG_DBG_CTRL_0__DBGENSELDIS_WIDTH                                   1
#define SOC_SOC_REG_DBG_CTRL_0__DBGENSELDIS_MASK                                    (0x1 << SOC_SOC_REG_DBG_CTRL_0__DBGENSELDIS_POS)
#define SOC_SOC_REG_DBG_CTRL_0__DBGENSELDIS_SET(x)                                  (((x) & 0x1 ) << SOC_SOC_REG_DBG_CTRL_0__DBGENSELDIS_POS)
#define SOC_SOC_REG_DBG_CTRL_0__DBGENSELDIS_CLEAR                                   (~SOC_SOC_REG_DBG_CTRL_0__DBGENSELDIS_MASK)
#define SOC_SOC_REG_DBG_CTRL_0__DBGENSELDIS_RESET                                   0x1

/* Field NIDENSELDIS definitions */
#define SOC_SOC_REG_DBG_CTRL_0__NIDENSELDIS_POS                                     1
#define SOC_SOC_REG_DBG_CTRL_0__NIDENSELDIS_WIDTH                                   1
#define SOC_SOC_REG_DBG_CTRL_0__NIDENSELDIS_MASK                                    (0x1 << SOC_SOC_REG_DBG_CTRL_0__NIDENSELDIS_POS)
#define SOC_SOC_REG_DBG_CTRL_0__NIDENSELDIS_SET(x)                                  (((x) & 0x1 ) << SOC_SOC_REG_DBG_CTRL_0__NIDENSELDIS_POS)
#define SOC_SOC_REG_DBG_CTRL_0__NIDENSELDIS_CLEAR                                   (~SOC_SOC_REG_DBG_CTRL_0__NIDENSELDIS_MASK)
#define SOC_SOC_REG_DBG_CTRL_0__NIDENSELDIS_RESET                                   0x1

/* Field SPIDENSELDIS definitions */
#define SOC_SOC_REG_DBG_CTRL_0__SPIDENSELDIS_POS                                    2
#define SOC_SOC_REG_DBG_CTRL_0__SPIDENSELDIS_WIDTH                                  1
#define SOC_SOC_REG_DBG_CTRL_0__SPIDENSELDIS_MASK                                   (0x1 << SOC_SOC_REG_DBG_CTRL_0__SPIDENSELDIS_POS)
#define SOC_SOC_REG_DBG_CTRL_0__SPIDENSELDIS_SET(x)                                 (((x) & 0x1 ) << SOC_SOC_REG_DBG_CTRL_0__SPIDENSELDIS_POS)
#define SOC_SOC_REG_DBG_CTRL_0__SPIDENSELDIS_CLEAR                                  (~SOC_SOC_REG_DBG_CTRL_0__SPIDENSELDIS_MASK)
#define SOC_SOC_REG_DBG_CTRL_0__SPIDENSELDIS_RESET                                  0x1

/* Field SPNIDENSELDIS definitions */
#define SOC_SOC_REG_DBG_CTRL_0__SPNIDENSELDIS_POS                                   3
#define SOC_SOC_REG_DBG_CTRL_0__SPNIDENSELDIS_WIDTH                                 1
#define SOC_SOC_REG_DBG_CTRL_0__SPNIDENSELDIS_MASK                                  (0x1 << SOC_SOC_REG_DBG_CTRL_0__SPNIDENSELDIS_POS)
#define SOC_SOC_REG_DBG_CTRL_0__SPNIDENSELDIS_SET(x)                                (((x) & 0x1 ) << SOC_SOC_REG_DBG_CTRL_0__SPNIDENSELDIS_POS)
#define SOC_SOC_REG_DBG_CTRL_0__SPNIDENSELDIS_CLEAR                                 (~SOC_SOC_REG_DBG_CTRL_0__SPNIDENSELDIS_MASK)
#define SOC_SOC_REG_DBG_CTRL_0__SPNIDENSELDIS_RESET                                 0x1

/* Field DAPACCENSELDIS definitions */
#define SOC_SOC_REG_DBG_CTRL_0__DAPACCENSELDIS_POS                                  4
#define SOC_SOC_REG_DBG_CTRL_0__DAPACCENSELDIS_WIDTH                                1
#define SOC_SOC_REG_DBG_CTRL_0__DAPACCENSELDIS_MASK                                 (0x1 << SOC_SOC_REG_DBG_CTRL_0__DAPACCENSELDIS_POS)
#define SOC_SOC_REG_DBG_CTRL_0__DAPACCENSELDIS_SET(x)                               (((x) & 0x1 ) << SOC_SOC_REG_DBG_CTRL_0__DAPACCENSELDIS_POS)
#define SOC_SOC_REG_DBG_CTRL_0__DAPACCENSELDIS_CLEAR                                (~SOC_SOC_REG_DBG_CTRL_0__DAPACCENSELDIS_MASK)
#define SOC_SOC_REG_DBG_CTRL_0__DAPACCENSELDIS_RESET                                0x1

/* Field DAPDSSACCENSELDIS definitions */
#define SOC_SOC_REG_DBG_CTRL_0__DAPDSSACCENSELDIS_POS                               5
#define SOC_SOC_REG_DBG_CTRL_0__DAPDSSACCENSELDIS_WIDTH                             1
#define SOC_SOC_REG_DBG_CTRL_0__DAPDSSACCENSELDIS_MASK                              (0x1 << SOC_SOC_REG_DBG_CTRL_0__DAPDSSACCENSELDIS_POS)
#define SOC_SOC_REG_DBG_CTRL_0__DAPDSSACCENSELDIS_SET(x)                            (((x) & 0x1 ) << SOC_SOC_REG_DBG_CTRL_0__DAPDSSACCENSELDIS_POS)
#define SOC_SOC_REG_DBG_CTRL_0__DAPDSSACCENSELDIS_CLEAR                             (~SOC_SOC_REG_DBG_CTRL_0__DAPDSSACCENSELDIS_MASK)
#define SOC_SOC_REG_DBG_CTRL_0__DAPDSSACCENSELDIS_RESET                             0x1


/* Register SOC_REG_DBG_CTRL_1*/
#define SOC_SOC_REG_DBG_CTRL_1_OFFSET                                               0x20
#define SOC_SOC_REG_DBG_CTRL_1_SIZE                                                 32
#define SOC_SOC_REG_DBG_CTRL_1_RESET                                                0x0

/* Fields for register SOC_REG_DBG_CTRL_1 */

/* Field DBGENIN definitions */
#define SOC_SOC_REG_DBG_CTRL_1__DBGENIN_POS                                         0
#define SOC_SOC_REG_DBG_CTRL_1__DBGENIN_WIDTH                                       1
#define SOC_SOC_REG_DBG_CTRL_1__DBGENIN_MASK                                        (0x1 << SOC_SOC_REG_DBG_CTRL_1__DBGENIN_POS)
#define SOC_SOC_REG_DBG_CTRL_1__DBGENIN_SET(x)                                      (((x) & 0x1 ) << SOC_SOC_REG_DBG_CTRL_1__DBGENIN_POS)
#define SOC_SOC_REG_DBG_CTRL_1__DBGENIN_CLEAR                                       (~SOC_SOC_REG_DBG_CTRL_1__DBGENIN_MASK)
#define SOC_SOC_REG_DBG_CTRL_1__DBGENIN_RESET                                       0x0

/* Field NIDENIN definitions */
#define SOC_SOC_REG_DBG_CTRL_1__NIDENIN_POS                                         1
#define SOC_SOC_REG_DBG_CTRL_1__NIDENIN_WIDTH                                       1
#define SOC_SOC_REG_DBG_CTRL_1__NIDENIN_MASK                                        (0x1 << SOC_SOC_REG_DBG_CTRL_1__NIDENIN_POS)
#define SOC_SOC_REG_DBG_CTRL_1__NIDENIN_SET(x)                                      (((x) & 0x1 ) << SOC_SOC_REG_DBG_CTRL_1__NIDENIN_POS)
#define SOC_SOC_REG_DBG_CTRL_1__NIDENIN_CLEAR                                       (~SOC_SOC_REG_DBG_CTRL_1__NIDENIN_MASK)
#define SOC_SOC_REG_DBG_CTRL_1__NIDENIN_RESET                                       0x0

/* Field SPIDENIN definitions */
#define SOC_SOC_REG_DBG_CTRL_1__SPIDENIN_POS                                        2
#define SOC_SOC_REG_DBG_CTRL_1__SPIDENIN_WIDTH                                      1
#define SOC_SOC_REG_DBG_CTRL_1__SPIDENIN_MASK                                       (0x1 << SOC_SOC_REG_DBG_CTRL_1__SPIDENIN_POS)
#define SOC_SOC_REG_DBG_CTRL_1__SPIDENIN_SET(x)                                     (((x) & 0x1 ) << SOC_SOC_REG_DBG_CTRL_1__SPIDENIN_POS)
#define SOC_SOC_REG_DBG_CTRL_1__SPIDENIN_CLEAR                                      (~SOC_SOC_REG_DBG_CTRL_1__SPIDENIN_MASK)
#define SOC_SOC_REG_DBG_CTRL_1__SPIDENIN_RESET                                      0x0

/* Field SPNIDENIN definitions */
#define SOC_SOC_REG_DBG_CTRL_1__SPNIDENIN_POS                                       3
#define SOC_SOC_REG_DBG_CTRL_1__SPNIDENIN_WIDTH                                     1
#define SOC_SOC_REG_DBG_CTRL_1__SPNIDENIN_MASK                                      (0x1 << SOC_SOC_REG_DBG_CTRL_1__SPNIDENIN_POS)
#define SOC_SOC_REG_DBG_CTRL_1__SPNIDENIN_SET(x)                                    (((x) & 0x1 ) << SOC_SOC_REG_DBG_CTRL_1__SPNIDENIN_POS)
#define SOC_SOC_REG_DBG_CTRL_1__SPNIDENIN_CLEAR                                     (~SOC_SOC_REG_DBG_CTRL_1__SPNIDENIN_MASK)
#define SOC_SOC_REG_DBG_CTRL_1__SPNIDENIN_RESET                                     0x0

/* Field DAPACCENIN definitions */
#define SOC_SOC_REG_DBG_CTRL_1__DAPACCENIN_POS                                      4
#define SOC_SOC_REG_DBG_CTRL_1__DAPACCENIN_WIDTH                                    1
#define SOC_SOC_REG_DBG_CTRL_1__DAPACCENIN_MASK                                     (0x1 << SOC_SOC_REG_DBG_CTRL_1__DAPACCENIN_POS)
#define SOC_SOC_REG_DBG_CTRL_1__DAPACCENIN_SET(x)                                   (((x) & 0x1 ) << SOC_SOC_REG_DBG_CTRL_1__DAPACCENIN_POS)
#define SOC_SOC_REG_DBG_CTRL_1__DAPACCENIN_CLEAR                                    (~SOC_SOC_REG_DBG_CTRL_1__DAPACCENIN_MASK)
#define SOC_SOC_REG_DBG_CTRL_1__DAPACCENIN_RESET                                    0x0

/* Field DAPDSSACCENIN definitions */
#define SOC_SOC_REG_DBG_CTRL_1__DAPDSSACCENIN_POS                                   5
#define SOC_SOC_REG_DBG_CTRL_1__DAPDSSACCENIN_WIDTH                                 1
#define SOC_SOC_REG_DBG_CTRL_1__DAPDSSACCENIN_MASK                                  (0x1 << SOC_SOC_REG_DBG_CTRL_1__DAPDSSACCENIN_POS)
#define SOC_SOC_REG_DBG_CTRL_1__DAPDSSACCENIN_SET(x)                                (((x) & 0x1 ) << SOC_SOC_REG_DBG_CTRL_1__DAPDSSACCENIN_POS)
#define SOC_SOC_REG_DBG_CTRL_1__DAPDSSACCENIN_CLEAR                                 (~SOC_SOC_REG_DBG_CTRL_1__DAPDSSACCENIN_MASK)
#define SOC_SOC_REG_DBG_CTRL_1__DAPDSSACCENIN_RESET                                 0x0


/* Register SOC_REG_DBG_STAT*/
#define SOC_SOC_REG_DBG_STAT_OFFSET                                                 0x24
#define SOC_SOC_REG_DBG_STAT_SIZE                                                   32
#define SOC_SOC_REG_DBG_STAT_RESET                                                  0x0

/* Fields for register SOC_REG_DBG_STAT */

/* Field DBGEN definitions */
#define SOC_SOC_REG_DBG_STAT__DBGEN_POS                                             0
#define SOC_SOC_REG_DBG_STAT__DBGEN_WIDTH                                           1
#define SOC_SOC_REG_DBG_STAT__DBGEN_MASK                                            (0x1 << SOC_SOC_REG_DBG_STAT__DBGEN_POS)
#define SOC_SOC_REG_DBG_STAT__DBGEN_SET(x)                                          (((x) & 0x1 ) << SOC_SOC_REG_DBG_STAT__DBGEN_POS)
#define SOC_SOC_REG_DBG_STAT__DBGEN_CLEAR                                           (~SOC_SOC_REG_DBG_STAT__DBGEN_MASK)
#define SOC_SOC_REG_DBG_STAT__DBGEN_RESET                                           0x0

/* Field NIDEN definitions */
#define SOC_SOC_REG_DBG_STAT__NIDEN_POS                                             1
#define SOC_SOC_REG_DBG_STAT__NIDEN_WIDTH                                           1
#define SOC_SOC_REG_DBG_STAT__NIDEN_MASK                                            (0x1 << SOC_SOC_REG_DBG_STAT__NIDEN_POS)
#define SOC_SOC_REG_DBG_STAT__NIDEN_SET(x)                                          (((x) & 0x1 ) << SOC_SOC_REG_DBG_STAT__NIDEN_POS)
#define SOC_SOC_REG_DBG_STAT__NIDEN_CLEAR                                           (~SOC_SOC_REG_DBG_STAT__NIDEN_MASK)
#define SOC_SOC_REG_DBG_STAT__NIDEN_RESET                                           0x0

/* Field SPIDEN definitions */
#define SOC_SOC_REG_DBG_STAT__SPIDEN_POS                                            2
#define SOC_SOC_REG_DBG_STAT__SPIDEN_WIDTH                                          1
#define SOC_SOC_REG_DBG_STAT__SPIDEN_MASK                                           (0x1 << SOC_SOC_REG_DBG_STAT__SPIDEN_POS)
#define SOC_SOC_REG_DBG_STAT__SPIDEN_SET(x)                                         (((x) & 0x1 ) << SOC_SOC_REG_DBG_STAT__SPIDEN_POS)
#define SOC_SOC_REG_DBG_STAT__SPIDEN_CLEAR                                          (~SOC_SOC_REG_DBG_STAT__SPIDEN_MASK)
#define SOC_SOC_REG_DBG_STAT__SPIDEN_RESET                                          0x0

/* Field SPNIDEN definitions */
#define SOC_SOC_REG_DBG_STAT__SPNIDEN_POS                                           3
#define SOC_SOC_REG_DBG_STAT__SPNIDEN_WIDTH                                         1
#define SOC_SOC_REG_DBG_STAT__SPNIDEN_MASK                                          (0x1 << SOC_SOC_REG_DBG_STAT__SPNIDEN_POS)
#define SOC_SOC_REG_DBG_STAT__SPNIDEN_SET(x)                                        (((x) & 0x1 ) << SOC_SOC_REG_DBG_STAT__SPNIDEN_POS)
#define SOC_SOC_REG_DBG_STAT__SPNIDEN_CLEAR                                         (~SOC_SOC_REG_DBG_STAT__SPNIDEN_MASK)
#define SOC_SOC_REG_DBG_STAT__SPNIDEN_RESET                                         0x0

/* Field DAPACCEN definitions */
#define SOC_SOC_REG_DBG_STAT__DAPACCEN_POS                                          4
#define SOC_SOC_REG_DBG_STAT__DAPACCEN_WIDTH                                        1
#define SOC_SOC_REG_DBG_STAT__DAPACCEN_MASK                                         (0x1 << SOC_SOC_REG_DBG_STAT__DAPACCEN_POS)
#define SOC_SOC_REG_DBG_STAT__DAPACCEN_SET(x)                                       (((x) & 0x1 ) << SOC_SOC_REG_DBG_STAT__DAPACCEN_POS)
#define SOC_SOC_REG_DBG_STAT__DAPACCEN_CLEAR                                        (~SOC_SOC_REG_DBG_STAT__DAPACCEN_MASK)
#define SOC_SOC_REG_DBG_STAT__DAPACCEN_RESET                                        0x0

/* Field DAPDSSACCEN definitions */
#define SOC_SOC_REG_DBG_STAT__DAPDSSACCEN_POS                                       5
#define SOC_SOC_REG_DBG_STAT__DAPDSSACCEN_WIDTH                                     1
#define SOC_SOC_REG_DBG_STAT__DAPDSSACCEN_MASK                                      (0x1 << SOC_SOC_REG_DBG_STAT__DAPDSSACCEN_POS)
#define SOC_SOC_REG_DBG_STAT__DAPDSSACCEN_SET(x)                                    (((x) & 0x1 ) << SOC_SOC_REG_DBG_STAT__DAPDSSACCEN_POS)
#define SOC_SOC_REG_DBG_STAT__DAPDSSACCEN_CLEAR                                     (~SOC_SOC_REG_DBG_STAT__DAPDSSACCEN_MASK)
#define SOC_SOC_REG_DBG_STAT__DAPDSSACCEN_RESET                                     0x0


/* Register SOC_REG_DMA0_CTRL_NS*/
#define SOC_SOC_REG_DMA0_CTRL_NS_OFFSET                                             0x28
#define SOC_SOC_REG_DMA0_CTRL_NS_SIZE                                               32
#define SOC_SOC_REG_DMA0_CTRL_NS_RESET                                              0x0

/* Fields for register SOC_REG_DMA0_CTRL_NS */

/* Field ALLCH_STOP_REQ_NONSEC definitions */
#define SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_STOP_REQ_NONSEC_POS                         0
#define SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_STOP_REQ_NONSEC_WIDTH                       1
#define SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_STOP_REQ_NONSEC_MASK                        (0x1 << SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_STOP_REQ_NONSEC_POS)
#define SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_STOP_REQ_NONSEC_SET(x)                      (((x) & 0x1 ) << SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_STOP_REQ_NONSEC_POS)
#define SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_STOP_REQ_NONSEC_CLEAR                       (~SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_STOP_REQ_NONSEC_MASK)
#define SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_STOP_REQ_NONSEC_RESET                       0x0

/* Field ALLCH_PAUSE_REQ_NONSEC definitions */
#define SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_POS                        1
#define SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_WIDTH                      1
#define SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_MASK                       (0x1 << SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_POS)
#define SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_SET(x)                     (((x) & 0x1 ) << SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_POS)
#define SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_CLEAR                      (~SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_MASK)
#define SOC_SOC_REG_DMA0_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_RESET                      0x0


/* Register SOC_REG_DMA0_CTRL_S*/
#define SOC_SOC_REG_DMA0_CTRL_S_OFFSET                                              0x2C
#define SOC_SOC_REG_DMA0_CTRL_S_SIZE                                                32
#define SOC_SOC_REG_DMA0_CTRL_S_RESET                                               0x0

/* Fields for register SOC_REG_DMA0_CTRL_S */

/* Field ALLCH_STOP_REQ_SEC definitions */
#define SOC_SOC_REG_DMA0_CTRL_S__ALLCH_STOP_REQ_SEC_POS                             0
#define SOC_SOC_REG_DMA0_CTRL_S__ALLCH_STOP_REQ_SEC_WIDTH                           1
#define SOC_SOC_REG_DMA0_CTRL_S__ALLCH_STOP_REQ_SEC_MASK                            (0x1 << SOC_SOC_REG_DMA0_CTRL_S__ALLCH_STOP_REQ_SEC_POS)
#define SOC_SOC_REG_DMA0_CTRL_S__ALLCH_STOP_REQ_SEC_SET(x)                          (((x) & 0x1 ) << SOC_SOC_REG_DMA0_CTRL_S__ALLCH_STOP_REQ_SEC_POS)
#define SOC_SOC_REG_DMA0_CTRL_S__ALLCH_STOP_REQ_SEC_CLEAR                           (~SOC_SOC_REG_DMA0_CTRL_S__ALLCH_STOP_REQ_SEC_MASK)
#define SOC_SOC_REG_DMA0_CTRL_S__ALLCH_STOP_REQ_SEC_RESET                           0x0

/* Field ALLCH_PAUSE_REQ_SEC definitions */
#define SOC_SOC_REG_DMA0_CTRL_S__ALLCH_PAUSE_REQ_SEC_POS                            1
#define SOC_SOC_REG_DMA0_CTRL_S__ALLCH_PAUSE_REQ_SEC_WIDTH                          1
#define SOC_SOC_REG_DMA0_CTRL_S__ALLCH_PAUSE_REQ_SEC_MASK                           (0x1 << SOC_SOC_REG_DMA0_CTRL_S__ALLCH_PAUSE_REQ_SEC_POS)
#define SOC_SOC_REG_DMA0_CTRL_S__ALLCH_PAUSE_REQ_SEC_SET(x)                         (((x) & 0x1 ) << SOC_SOC_REG_DMA0_CTRL_S__ALLCH_PAUSE_REQ_SEC_POS)
#define SOC_SOC_REG_DMA0_CTRL_S__ALLCH_PAUSE_REQ_SEC_CLEAR                          (~SOC_SOC_REG_DMA0_CTRL_S__ALLCH_PAUSE_REQ_SEC_MASK)
#define SOC_SOC_REG_DMA0_CTRL_S__ALLCH_PAUSE_REQ_SEC_RESET                          0x0


/* Register SOC_REG_DMA0_STAT_0_NS*/
#define SOC_SOC_REG_DMA0_STAT_0_NS_OFFSET                                           0x30
#define SOC_SOC_REG_DMA0_STAT_0_NS_SIZE                                             32
#define SOC_SOC_REG_DMA0_STAT_0_NS_RESET                                            0x0

/* Fields for register SOC_REG_DMA0_STAT_0_NS */

/* Field ALLCH_STOP_ACK_NONSEC definitions */
#define SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_POS                       0
#define SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_WIDTH                     1
#define SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_MASK                      (0x1 << SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_SET(x)                    (((x) & 0x1 ) << SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_CLEAR                     (~SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_RESET                     0x0

/* Field ALLCH_PAUSE_ACK_NONSEC definitions */
#define SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_POS                      1
#define SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_WIDTH                    1
#define SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_MASK                     (0x1 << SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_SET(x)                   (((x) & 0x1 ) << SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_CLEAR                    (~SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_RESET                    0x0


/* Register SOC_REG_DMA0_STAT_0_S*/
#define SOC_SOC_REG_DMA0_STAT_0_S_OFFSET                                            0x34
#define SOC_SOC_REG_DMA0_STAT_0_S_SIZE                                              32
#define SOC_SOC_REG_DMA0_STAT_0_S_RESET                                             0x0

/* Fields for register SOC_REG_DMA0_STAT_0_S */

/* Field ALLCH_STOP_ACK_SEC definitions */
#define SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_STOP_ACK_SEC_POS                           0
#define SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_STOP_ACK_SEC_WIDTH                         1
#define SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_STOP_ACK_SEC_MASK                          (0x1 << SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_STOP_ACK_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_STOP_ACK_SEC_SET(x)                        (((x) & 0x1 ) << SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_STOP_ACK_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_STOP_ACK_SEC_CLEAR                         (~SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_STOP_ACK_SEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_STOP_ACK_SEC_RESET                         0x0

/* Field ALLCH_PAUSE_ACK_SEC definitions */
#define SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_PAUSE_ACK_SEC_POS                          1
#define SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_PAUSE_ACK_SEC_WIDTH                        1
#define SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_PAUSE_ACK_SEC_MASK                         (0x1 << SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_PAUSE_ACK_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_PAUSE_ACK_SEC_SET(x)                       (((x) & 0x1 ) << SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_PAUSE_ACK_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_PAUSE_ACK_SEC_CLEAR                        (~SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_PAUSE_ACK_SEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_0_S__ALLCH_PAUSE_ACK_SEC_RESET                        0x0


/* Register SOC_REG_DMA0_STAT_1_NS*/
#define SOC_SOC_REG_DMA0_STAT_1_NS_OFFSET                                           0x38
#define SOC_SOC_REG_DMA0_STAT_1_NS_SIZE                                             32
#define SOC_SOC_REG_DMA0_STAT_1_NS_RESET                                            0x0

/* Fields for register SOC_REG_DMA0_STAT_1_NS */

/* Field CH_ENABLED_NONSEC definitions */
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_ENABLED_NONSEC_POS                           0
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_ENABLED_NONSEC_WIDTH                         8
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_ENABLED_NONSEC_MASK                          (0xff << SOC_SOC_REG_DMA0_STAT_1_NS__CH_ENABLED_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_ENABLED_NONSEC_SET(x)                        (((x) & 0xff ) << SOC_SOC_REG_DMA0_STAT_1_NS__CH_ENABLED_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_ENABLED_NONSEC_CLEAR                         (~SOC_SOC_REG_DMA0_STAT_1_NS__CH_ENABLED_NONSEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_ENABLED_NONSEC_RESET                         0x0

/* Field CH_ERR_NONSEC definitions */
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_ERR_NONSEC_POS                               8
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_ERR_NONSEC_WIDTH                             8
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_ERR_NONSEC_MASK                              (0xff << SOC_SOC_REG_DMA0_STAT_1_NS__CH_ERR_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_ERR_NONSEC_SET(x)                            (((x) & 0xff ) << SOC_SOC_REG_DMA0_STAT_1_NS__CH_ERR_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_ERR_NONSEC_CLEAR                             (~SOC_SOC_REG_DMA0_STAT_1_NS__CH_ERR_NONSEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_ERR_NONSEC_RESET                             0x0

/* Field CH_STOPPED_NONSEC definitions */
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_STOPPED_NONSEC_POS                           16
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_STOPPED_NONSEC_WIDTH                         8
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_STOPPED_NONSEC_MASK                          (0xff << SOC_SOC_REG_DMA0_STAT_1_NS__CH_STOPPED_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_STOPPED_NONSEC_SET(x)                        (((x) & 0xff ) << SOC_SOC_REG_DMA0_STAT_1_NS__CH_STOPPED_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_STOPPED_NONSEC_CLEAR                         (~SOC_SOC_REG_DMA0_STAT_1_NS__CH_STOPPED_NONSEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_STOPPED_NONSEC_RESET                         0x0

/* Field CH_PAUSED_NONSEC definitions */
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_PAUSED_NONSEC_POS                            24
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_PAUSED_NONSEC_WIDTH                          8
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_PAUSED_NONSEC_MASK                           (0xff << SOC_SOC_REG_DMA0_STAT_1_NS__CH_PAUSED_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_PAUSED_NONSEC_SET(x)                         (((x) & 0xff ) << SOC_SOC_REG_DMA0_STAT_1_NS__CH_PAUSED_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_PAUSED_NONSEC_CLEAR                          (~SOC_SOC_REG_DMA0_STAT_1_NS__CH_PAUSED_NONSEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_1_NS__CH_PAUSED_NONSEC_RESET                          0x0


/* Register SOC_REG_DMA0_STAT_1_S*/
#define SOC_SOC_REG_DMA0_STAT_1_S_OFFSET                                            0x3C
#define SOC_SOC_REG_DMA0_STAT_1_S_SIZE                                              32
#define SOC_SOC_REG_DMA0_STAT_1_S_RESET                                             0x0

/* Fields for register SOC_REG_DMA0_STAT_1_S */

/* Field CH_ENABLED_SEC definitions */
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_ENABLED_SEC_POS                               0
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_ENABLED_SEC_WIDTH                             8
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_ENABLED_SEC_MASK                              (0xff << SOC_SOC_REG_DMA0_STAT_1_S__CH_ENABLED_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_ENABLED_SEC_SET(x)                            (((x) & 0xff ) << SOC_SOC_REG_DMA0_STAT_1_S__CH_ENABLED_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_ENABLED_SEC_CLEAR                             (~SOC_SOC_REG_DMA0_STAT_1_S__CH_ENABLED_SEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_ENABLED_SEC_RESET                             0x0

/* Field CH_ERR_SEC definitions */
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_ERR_SEC_POS                                   8
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_ERR_SEC_WIDTH                                 8
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_ERR_SEC_MASK                                  (0xff << SOC_SOC_REG_DMA0_STAT_1_S__CH_ERR_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_ERR_SEC_SET(x)                                (((x) & 0xff ) << SOC_SOC_REG_DMA0_STAT_1_S__CH_ERR_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_ERR_SEC_CLEAR                                 (~SOC_SOC_REG_DMA0_STAT_1_S__CH_ERR_SEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_ERR_SEC_RESET                                 0x0

/* Field CH_STOPPED_SEC definitions */
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_STOPPED_SEC_POS                               16
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_STOPPED_SEC_WIDTH                             8
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_STOPPED_SEC_MASK                              (0xff << SOC_SOC_REG_DMA0_STAT_1_S__CH_STOPPED_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_STOPPED_SEC_SET(x)                            (((x) & 0xff ) << SOC_SOC_REG_DMA0_STAT_1_S__CH_STOPPED_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_STOPPED_SEC_CLEAR                             (~SOC_SOC_REG_DMA0_STAT_1_S__CH_STOPPED_SEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_STOPPED_SEC_RESET                             0x0

/* Field CH_PAUSED_SEC definitions */
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_PAUSED_SEC_POS                                24
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_PAUSED_SEC_WIDTH                              8
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_PAUSED_SEC_MASK                               (0xff << SOC_SOC_REG_DMA0_STAT_1_S__CH_PAUSED_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_PAUSED_SEC_SET(x)                             (((x) & 0xff ) << SOC_SOC_REG_DMA0_STAT_1_S__CH_PAUSED_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_PAUSED_SEC_CLEAR                              (~SOC_SOC_REG_DMA0_STAT_1_S__CH_PAUSED_SEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_1_S__CH_PAUSED_SEC_RESET                              0x0


/* Register SOC_REG_DMA0_STAT_2_NS*/
#define SOC_SOC_REG_DMA0_STAT_2_NS_OFFSET                                           0x40
#define SOC_SOC_REG_DMA0_STAT_2_NS_SIZE                                             32
#define SOC_SOC_REG_DMA0_STAT_2_NS_RESET                                            0x0

/* Fields for register SOC_REG_DMA0_STAT_2_NS */

/* Field CH_PRIV_NONSEC definitions */
#define SOC_SOC_REG_DMA0_STAT_2_NS__CH_PRIV_NONSEC_POS                              0
#define SOC_SOC_REG_DMA0_STAT_2_NS__CH_PRIV_NONSEC_WIDTH                            8
#define SOC_SOC_REG_DMA0_STAT_2_NS__CH_PRIV_NONSEC_MASK                             (0xff << SOC_SOC_REG_DMA0_STAT_2_NS__CH_PRIV_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_2_NS__CH_PRIV_NONSEC_SET(x)                           (((x) & 0xff ) << SOC_SOC_REG_DMA0_STAT_2_NS__CH_PRIV_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_2_NS__CH_PRIV_NONSEC_CLEAR                            (~SOC_SOC_REG_DMA0_STAT_2_NS__CH_PRIV_NONSEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_2_NS__CH_PRIV_NONSEC_RESET                            0x0


/* Register SOC_REG_DMA0_STAT_2_S*/
#define SOC_SOC_REG_DMA0_STAT_2_S_OFFSET                                            0x44
#define SOC_SOC_REG_DMA0_STAT_2_S_SIZE                                              32
#define SOC_SOC_REG_DMA0_STAT_2_S_RESET                                             0x0

/* Fields for register SOC_REG_DMA0_STAT_2_S */

/* Field CH_PRIV_SEC definitions */
#define SOC_SOC_REG_DMA0_STAT_2_S__CH_PRIV_SEC_POS                                  0
#define SOC_SOC_REG_DMA0_STAT_2_S__CH_PRIV_SEC_WIDTH                                8
#define SOC_SOC_REG_DMA0_STAT_2_S__CH_PRIV_SEC_MASK                                 (0xff << SOC_SOC_REG_DMA0_STAT_2_S__CH_PRIV_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_2_S__CH_PRIV_SEC_SET(x)                               (((x) & 0xff ) << SOC_SOC_REG_DMA0_STAT_2_S__CH_PRIV_SEC_POS)
#define SOC_SOC_REG_DMA0_STAT_2_S__CH_PRIV_SEC_CLEAR                                (~SOC_SOC_REG_DMA0_STAT_2_S__CH_PRIV_SEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_2_S__CH_PRIV_SEC_RESET                                0x0

/* Field CH_NONSEC definitions */
#define SOC_SOC_REG_DMA0_STAT_2_S__CH_NONSEC_POS                                    8
#define SOC_SOC_REG_DMA0_STAT_2_S__CH_NONSEC_WIDTH                                  8
#define SOC_SOC_REG_DMA0_STAT_2_S__CH_NONSEC_MASK                                   (0xff << SOC_SOC_REG_DMA0_STAT_2_S__CH_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_2_S__CH_NONSEC_SET(x)                                 (((x) & 0xff ) << SOC_SOC_REG_DMA0_STAT_2_S__CH_NONSEC_POS)
#define SOC_SOC_REG_DMA0_STAT_2_S__CH_NONSEC_CLEAR                                  (~SOC_SOC_REG_DMA0_STAT_2_S__CH_NONSEC_MASK)
#define SOC_SOC_REG_DMA0_STAT_2_S__CH_NONSEC_RESET                                  0x0


/* Register SOC_REG_DMA0_BOOT_0_S*/
#define SOC_SOC_REG_DMA0_BOOT_0_S_OFFSET                                            0x48
#define SOC_SOC_REG_DMA0_BOOT_0_S_SIZE                                              32
#define SOC_SOC_REG_DMA0_BOOT_0_S_RESET                                             0x0

/* Fields for register SOC_REG_DMA0_BOOT_0_S */

/* Field BOOT_EN definitions */
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_EN_POS                                      0
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_EN_WIDTH                                    1
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_EN_MASK                                     (0x1 << SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_EN_POS)
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_EN_SET(x)                                   (((x) & 0x1 ) << SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_EN_POS)
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_EN_CLEAR                                    (~SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_EN_MASK)
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_EN_RESET                                    0x0

/* Field BOOT_MEMATTR definitions */
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_MEMATTR_POS                                 1
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_MEMATTR_WIDTH                               8
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_MEMATTR_MASK                                (0xff << SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_MEMATTR_POS)
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_MEMATTR_SET(x)                              (((x) & 0xff ) << SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_MEMATTR_POS)
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_MEMATTR_CLEAR                               (~SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_MEMATTR_MASK)
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_MEMATTR_RESET                               0x0

/* Field BOOT_SHAREATTR definitions */
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_SHAREATTR_POS                               9
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_SHAREATTR_WIDTH                             2
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_SHAREATTR_MASK                              (0x3 << SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_SHAREATTR_POS)
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_SHAREATTR_SET(x)                            (((x) & 0x3 ) << SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_SHAREATTR_POS)
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_SHAREATTR_CLEAR                             (~SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_SHAREATTR_MASK)
#define SOC_SOC_REG_DMA0_BOOT_0_S__BOOT_SHAREATTR_RESET                             0x0


/* Register SOC_REG_DMA0_BOOT_1_S*/
#define SOC_SOC_REG_DMA0_BOOT_1_S_OFFSET                                            0x4C
#define SOC_SOC_REG_DMA0_BOOT_1_S_SIZE                                              32
#define SOC_SOC_REG_DMA0_BOOT_1_S_RESET                                             0x0

/* Fields for register SOC_REG_DMA0_BOOT_1_S */

/* Field BOOT_ADDR definitions */
#define SOC_SOC_REG_DMA0_BOOT_1_S__BOOT_ADDR_POS                                    0
#define SOC_SOC_REG_DMA0_BOOT_1_S__BOOT_ADDR_WIDTH                                  31
#define SOC_SOC_REG_DMA0_BOOT_1_S__BOOT_ADDR_MASK                                   (0x7fffffff << SOC_SOC_REG_DMA0_BOOT_1_S__BOOT_ADDR_POS)
#define SOC_SOC_REG_DMA0_BOOT_1_S__BOOT_ADDR_SET(x)                                 (((x) & 0x7fffffff ) << SOC_SOC_REG_DMA0_BOOT_1_S__BOOT_ADDR_POS)
#define SOC_SOC_REG_DMA0_BOOT_1_S__BOOT_ADDR_CLEAR                                  (~SOC_SOC_REG_DMA0_BOOT_1_S__BOOT_ADDR_MASK)
#define SOC_SOC_REG_DMA0_BOOT_1_S__BOOT_ADDR_RESET                                  0x0


/* Register SOC_REG_DMA0_CLK_CTRL*/
#define SOC_SOC_REG_DMA0_CLK_CTRL_OFFSET                                            0x50
#define SOC_SOC_REG_DMA0_CLK_CTRL_SIZE                                              32
#define SOC_SOC_REG_DMA0_CLK_CTRL_RESET                                             0x0

/* Fields for register SOC_REG_DMA0_CLK_CTRL */

/* Field CLK_FORCE definitions */
#define SOC_SOC_REG_DMA0_CLK_CTRL__CLK_FORCE_POS                                    0
#define SOC_SOC_REG_DMA0_CLK_CTRL__CLK_FORCE_WIDTH                                  1
#define SOC_SOC_REG_DMA0_CLK_CTRL__CLK_FORCE_MASK                                   (0x1 << SOC_SOC_REG_DMA0_CLK_CTRL__CLK_FORCE_POS)
#define SOC_SOC_REG_DMA0_CLK_CTRL__CLK_FORCE_SET(x)                                 (((x) & 0x1 ) << SOC_SOC_REG_DMA0_CLK_CTRL__CLK_FORCE_POS)
#define SOC_SOC_REG_DMA0_CLK_CTRL__CLK_FORCE_CLEAR                                  (~SOC_SOC_REG_DMA0_CLK_CTRL__CLK_FORCE_MASK)
#define SOC_SOC_REG_DMA0_CLK_CTRL__CLK_FORCE_RESET                                  0x0

/* Field ENTRY_DELAY definitions */
#define SOC_SOC_REG_DMA0_CLK_CTRL__ENTRY_DELAY_POS                                  1
#define SOC_SOC_REG_DMA0_CLK_CTRL__ENTRY_DELAY_WIDTH                                8
#define SOC_SOC_REG_DMA0_CLK_CTRL__ENTRY_DELAY_MASK                                 (0xff << SOC_SOC_REG_DMA0_CLK_CTRL__ENTRY_DELAY_POS)
#define SOC_SOC_REG_DMA0_CLK_CTRL__ENTRY_DELAY_SET(x)                               (((x) & 0xff ) << SOC_SOC_REG_DMA0_CLK_CTRL__ENTRY_DELAY_POS)
#define SOC_SOC_REG_DMA0_CLK_CTRL__ENTRY_DELAY_CLEAR                                (~SOC_SOC_REG_DMA0_CLK_CTRL__ENTRY_DELAY_MASK)
#define SOC_SOC_REG_DMA0_CLK_CTRL__ENTRY_DELAY_RESET                                0x0


/* Register SOC_REG_DMA0_TRIG_EN*/
#define SOC_SOC_REG_DMA0_TRIG_EN_OFFSET                                             0x54
#define SOC_SOC_REG_DMA0_TRIG_EN_SIZE                                               32
#define SOC_SOC_REG_DMA0_TRIG_EN_RESET                                              0x0

/* Fields for register SOC_REG_DMA0_TRIG_EN */

/* Field ENABLE definitions */
#define SOC_SOC_REG_DMA0_TRIG_EN__ENABLE_POS                                        0
#define SOC_SOC_REG_DMA0_TRIG_EN__ENABLE_WIDTH                                      32
#define SOC_SOC_REG_DMA0_TRIG_EN__ENABLE_MASK                                       (0xffffffff << SOC_SOC_REG_DMA0_TRIG_EN__ENABLE_POS)
#define SOC_SOC_REG_DMA0_TRIG_EN__ENABLE_SET(x)                                     (((x) & 0xffffffff ) << SOC_SOC_REG_DMA0_TRIG_EN__ENABLE_POS)
#define SOC_SOC_REG_DMA0_TRIG_EN__ENABLE_CLEAR                                      (~SOC_SOC_REG_DMA0_TRIG_EN__ENABLE_MASK)
#define SOC_SOC_REG_DMA0_TRIG_EN__ENABLE_RESET                                      0x0


/* Register SOC_REG_DMA1_CTRL_NS*/
#define SOC_SOC_REG_DMA1_CTRL_NS_OFFSET                                             0x58
#define SOC_SOC_REG_DMA1_CTRL_NS_SIZE                                               32
#define SOC_SOC_REG_DMA1_CTRL_NS_RESET                                              0x0

/* Fields for register SOC_REG_DMA1_CTRL_NS */

/* Field ALLCH_STOP_REQ_NONSEC definitions */
#define SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_STOP_REQ_NONSEC_POS                         0
#define SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_STOP_REQ_NONSEC_WIDTH                       1
#define SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_STOP_REQ_NONSEC_MASK                        (0x1 << SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_STOP_REQ_NONSEC_POS)
#define SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_STOP_REQ_NONSEC_SET(x)                      (((x) & 0x1 ) << SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_STOP_REQ_NONSEC_POS)
#define SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_STOP_REQ_NONSEC_CLEAR                       (~SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_STOP_REQ_NONSEC_MASK)
#define SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_STOP_REQ_NONSEC_RESET                       0x0

/* Field ALLCH_PAUSE_REQ_NONSEC definitions */
#define SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_POS                        1
#define SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_WIDTH                      1
#define SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_MASK                       (0x1 << SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_POS)
#define SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_SET(x)                     (((x) & 0x1 ) << SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_POS)
#define SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_CLEAR                      (~SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_MASK)
#define SOC_SOC_REG_DMA1_CTRL_NS__ALLCH_PAUSE_REQ_NONSEC_RESET                      0x0


/* Register SOC_REG_DMA1_CTRL_S*/
#define SOC_SOC_REG_DMA1_CTRL_S_OFFSET                                              0x5C
#define SOC_SOC_REG_DMA1_CTRL_S_SIZE                                                32
#define SOC_SOC_REG_DMA1_CTRL_S_RESET                                               0x0

/* Fields for register SOC_REG_DMA1_CTRL_S */

/* Field ALLCH_STOP_REQ_SEC definitions */
#define SOC_SOC_REG_DMA1_CTRL_S__ALLCH_STOP_REQ_SEC_POS                             0
#define SOC_SOC_REG_DMA1_CTRL_S__ALLCH_STOP_REQ_SEC_WIDTH                           1
#define SOC_SOC_REG_DMA1_CTRL_S__ALLCH_STOP_REQ_SEC_MASK                            (0x1 << SOC_SOC_REG_DMA1_CTRL_S__ALLCH_STOP_REQ_SEC_POS)
#define SOC_SOC_REG_DMA1_CTRL_S__ALLCH_STOP_REQ_SEC_SET(x)                          (((x) & 0x1 ) << SOC_SOC_REG_DMA1_CTRL_S__ALLCH_STOP_REQ_SEC_POS)
#define SOC_SOC_REG_DMA1_CTRL_S__ALLCH_STOP_REQ_SEC_CLEAR                           (~SOC_SOC_REG_DMA1_CTRL_S__ALLCH_STOP_REQ_SEC_MASK)
#define SOC_SOC_REG_DMA1_CTRL_S__ALLCH_STOP_REQ_SEC_RESET                           0x0

/* Field ALLCH_PAUSE_REQ_SEC definitions */
#define SOC_SOC_REG_DMA1_CTRL_S__ALLCH_PAUSE_REQ_SEC_POS                            1
#define SOC_SOC_REG_DMA1_CTRL_S__ALLCH_PAUSE_REQ_SEC_WIDTH                          1
#define SOC_SOC_REG_DMA1_CTRL_S__ALLCH_PAUSE_REQ_SEC_MASK                           (0x1 << SOC_SOC_REG_DMA1_CTRL_S__ALLCH_PAUSE_REQ_SEC_POS)
#define SOC_SOC_REG_DMA1_CTRL_S__ALLCH_PAUSE_REQ_SEC_SET(x)                         (((x) & 0x1 ) << SOC_SOC_REG_DMA1_CTRL_S__ALLCH_PAUSE_REQ_SEC_POS)
#define SOC_SOC_REG_DMA1_CTRL_S__ALLCH_PAUSE_REQ_SEC_CLEAR                          (~SOC_SOC_REG_DMA1_CTRL_S__ALLCH_PAUSE_REQ_SEC_MASK)
#define SOC_SOC_REG_DMA1_CTRL_S__ALLCH_PAUSE_REQ_SEC_RESET                          0x0


/* Register SOC_REG_DMA1_STAT_0_NS*/
#define SOC_SOC_REG_DMA1_STAT_0_NS_OFFSET                                           0x60
#define SOC_SOC_REG_DMA1_STAT_0_NS_SIZE                                             32
#define SOC_SOC_REG_DMA1_STAT_0_NS_RESET                                            0x0

/* Fields for register SOC_REG_DMA1_STAT_0_NS */

/* Field ALLCH_STOP_ACK_NONSEC definitions */
#define SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_POS                       0
#define SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_WIDTH                     1
#define SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_MASK                      (0x1 << SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_SET(x)                    (((x) & 0x1 ) << SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_CLEAR                     (~SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_STOP_ACK_NONSEC_RESET                     0x0

/* Field ALLCH_PAUSE_ACK_NONSEC definitions */
#define SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_POS                      1
#define SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_WIDTH                    1
#define SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_MASK                     (0x1 << SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_SET(x)                   (((x) & 0x1 ) << SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_CLEAR                    (~SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_0_NS__ALLCH_PAUSE_ACK_NONSEC_RESET                    0x0


/* Register SOC_REG_DMA1_STAT_0_S*/
#define SOC_SOC_REG_DMA1_STAT_0_S_OFFSET                                            0x64
#define SOC_SOC_REG_DMA1_STAT_0_S_SIZE                                              32
#define SOC_SOC_REG_DMA1_STAT_0_S_RESET                                             0x0

/* Fields for register SOC_REG_DMA1_STAT_0_S */

/* Field ALLCH_STOP_ACK_SEC definitions */
#define SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_STOP_ACK_SEC_POS                           0
#define SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_STOP_ACK_SEC_WIDTH                         1
#define SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_STOP_ACK_SEC_MASK                          (0x1 << SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_STOP_ACK_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_STOP_ACK_SEC_SET(x)                        (((x) & 0x1 ) << SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_STOP_ACK_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_STOP_ACK_SEC_CLEAR                         (~SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_STOP_ACK_SEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_STOP_ACK_SEC_RESET                         0x0

/* Field ALLCH_PAUSE_ACK_SEC definitions */
#define SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_PAUSE_ACK_SEC_POS                          1
#define SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_PAUSE_ACK_SEC_WIDTH                        1
#define SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_PAUSE_ACK_SEC_MASK                         (0x1 << SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_PAUSE_ACK_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_PAUSE_ACK_SEC_SET(x)                       (((x) & 0x1 ) << SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_PAUSE_ACK_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_PAUSE_ACK_SEC_CLEAR                        (~SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_PAUSE_ACK_SEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_0_S__ALLCH_PAUSE_ACK_SEC_RESET                        0x0


/* Register SOC_REG_DMA1_STAT_1_NS*/
#define SOC_SOC_REG_DMA1_STAT_1_NS_OFFSET                                           0x68
#define SOC_SOC_REG_DMA1_STAT_1_NS_SIZE                                             32
#define SOC_SOC_REG_DMA1_STAT_1_NS_RESET                                            0x0

/* Fields for register SOC_REG_DMA1_STAT_1_NS */

/* Field CH_ENABLED_NONSEC definitions */
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_ENABLED_NONSEC_POS                           0
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_ENABLED_NONSEC_WIDTH                         8
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_ENABLED_NONSEC_MASK                          (0xff << SOC_SOC_REG_DMA1_STAT_1_NS__CH_ENABLED_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_ENABLED_NONSEC_SET(x)                        (((x) & 0xff ) << SOC_SOC_REG_DMA1_STAT_1_NS__CH_ENABLED_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_ENABLED_NONSEC_CLEAR                         (~SOC_SOC_REG_DMA1_STAT_1_NS__CH_ENABLED_NONSEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_ENABLED_NONSEC_RESET                         0x0

/* Field CH_ERR_NONSEC definitions */
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_ERR_NONSEC_POS                               8
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_ERR_NONSEC_WIDTH                             8
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_ERR_NONSEC_MASK                              (0xff << SOC_SOC_REG_DMA1_STAT_1_NS__CH_ERR_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_ERR_NONSEC_SET(x)                            (((x) & 0xff ) << SOC_SOC_REG_DMA1_STAT_1_NS__CH_ERR_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_ERR_NONSEC_CLEAR                             (~SOC_SOC_REG_DMA1_STAT_1_NS__CH_ERR_NONSEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_ERR_NONSEC_RESET                             0x0

/* Field CH_STOPPED_NONSEC definitions */
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_STOPPED_NONSEC_POS                           16
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_STOPPED_NONSEC_WIDTH                         8
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_STOPPED_NONSEC_MASK                          (0xff << SOC_SOC_REG_DMA1_STAT_1_NS__CH_STOPPED_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_STOPPED_NONSEC_SET(x)                        (((x) & 0xff ) << SOC_SOC_REG_DMA1_STAT_1_NS__CH_STOPPED_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_STOPPED_NONSEC_CLEAR                         (~SOC_SOC_REG_DMA1_STAT_1_NS__CH_STOPPED_NONSEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_STOPPED_NONSEC_RESET                         0x0

/* Field CH_PAUSED_NONSEC definitions */
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_PAUSED_NONSEC_POS                            24
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_PAUSED_NONSEC_WIDTH                          8
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_PAUSED_NONSEC_MASK                           (0xff << SOC_SOC_REG_DMA1_STAT_1_NS__CH_PAUSED_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_PAUSED_NONSEC_SET(x)                         (((x) & 0xff ) << SOC_SOC_REG_DMA1_STAT_1_NS__CH_PAUSED_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_PAUSED_NONSEC_CLEAR                          (~SOC_SOC_REG_DMA1_STAT_1_NS__CH_PAUSED_NONSEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_1_NS__CH_PAUSED_NONSEC_RESET                          0x0


/* Register SOC_REG_DMA1_STAT_1_S*/
#define SOC_SOC_REG_DMA1_STAT_1_S_OFFSET                                            0x6C
#define SOC_SOC_REG_DMA1_STAT_1_S_SIZE                                              32
#define SOC_SOC_REG_DMA1_STAT_1_S_RESET                                             0x0

/* Fields for register SOC_REG_DMA1_STAT_1_S */

/* Field CH_ENABLED_SEC definitions */
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_ENABLED_SEC_POS                               0
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_ENABLED_SEC_WIDTH                             8
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_ENABLED_SEC_MASK                              (0xff << SOC_SOC_REG_DMA1_STAT_1_S__CH_ENABLED_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_ENABLED_SEC_SET(x)                            (((x) & 0xff ) << SOC_SOC_REG_DMA1_STAT_1_S__CH_ENABLED_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_ENABLED_SEC_CLEAR                             (~SOC_SOC_REG_DMA1_STAT_1_S__CH_ENABLED_SEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_ENABLED_SEC_RESET                             0x0

/* Field CH_ERR_SEC definitions */
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_ERR_SEC_POS                                   8
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_ERR_SEC_WIDTH                                 8
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_ERR_SEC_MASK                                  (0xff << SOC_SOC_REG_DMA1_STAT_1_S__CH_ERR_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_ERR_SEC_SET(x)                                (((x) & 0xff ) << SOC_SOC_REG_DMA1_STAT_1_S__CH_ERR_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_ERR_SEC_CLEAR                                 (~SOC_SOC_REG_DMA1_STAT_1_S__CH_ERR_SEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_ERR_SEC_RESET                                 0x0

/* Field CH_STOPPED_SEC definitions */
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_STOPPED_SEC_POS                               16
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_STOPPED_SEC_WIDTH                             8
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_STOPPED_SEC_MASK                              (0xff << SOC_SOC_REG_DMA1_STAT_1_S__CH_STOPPED_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_STOPPED_SEC_SET(x)                            (((x) & 0xff ) << SOC_SOC_REG_DMA1_STAT_1_S__CH_STOPPED_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_STOPPED_SEC_CLEAR                             (~SOC_SOC_REG_DMA1_STAT_1_S__CH_STOPPED_SEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_STOPPED_SEC_RESET                             0x0

/* Field CH_PAUSED_SEC definitions */
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_PAUSED_SEC_POS                                24
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_PAUSED_SEC_WIDTH                              8
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_PAUSED_SEC_MASK                               (0xff << SOC_SOC_REG_DMA1_STAT_1_S__CH_PAUSED_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_PAUSED_SEC_SET(x)                             (((x) & 0xff ) << SOC_SOC_REG_DMA1_STAT_1_S__CH_PAUSED_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_PAUSED_SEC_CLEAR                              (~SOC_SOC_REG_DMA1_STAT_1_S__CH_PAUSED_SEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_1_S__CH_PAUSED_SEC_RESET                              0x0


/* Register SOC_REG_DMA1_STAT_2_NS*/
#define SOC_SOC_REG_DMA1_STAT_2_NS_OFFSET                                           0x70
#define SOC_SOC_REG_DMA1_STAT_2_NS_SIZE                                             32
#define SOC_SOC_REG_DMA1_STAT_2_NS_RESET                                            0x0

/* Fields for register SOC_REG_DMA1_STAT_2_NS */

/* Field CH_PRIV_NONSEC definitions */
#define SOC_SOC_REG_DMA1_STAT_2_NS__CH_PRIV_NONSEC_POS                              0
#define SOC_SOC_REG_DMA1_STAT_2_NS__CH_PRIV_NONSEC_WIDTH                            8
#define SOC_SOC_REG_DMA1_STAT_2_NS__CH_PRIV_NONSEC_MASK                             (0xff << SOC_SOC_REG_DMA1_STAT_2_NS__CH_PRIV_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_2_NS__CH_PRIV_NONSEC_SET(x)                           (((x) & 0xff ) << SOC_SOC_REG_DMA1_STAT_2_NS__CH_PRIV_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_2_NS__CH_PRIV_NONSEC_CLEAR                            (~SOC_SOC_REG_DMA1_STAT_2_NS__CH_PRIV_NONSEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_2_NS__CH_PRIV_NONSEC_RESET                            0x0


/* Register SOC_REG_DMA1_STAT_2_S*/
#define SOC_SOC_REG_DMA1_STAT_2_S_OFFSET                                            0x74
#define SOC_SOC_REG_DMA1_STAT_2_S_SIZE                                              32
#define SOC_SOC_REG_DMA1_STAT_2_S_RESET                                             0x0

/* Fields for register SOC_REG_DMA1_STAT_2_S */

/* Field CH_PRIV_SEC definitions */
#define SOC_SOC_REG_DMA1_STAT_2_S__CH_PRIV_SEC_POS                                  0
#define SOC_SOC_REG_DMA1_STAT_2_S__CH_PRIV_SEC_WIDTH                                8
#define SOC_SOC_REG_DMA1_STAT_2_S__CH_PRIV_SEC_MASK                                 (0xff << SOC_SOC_REG_DMA1_STAT_2_S__CH_PRIV_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_2_S__CH_PRIV_SEC_SET(x)                               (((x) & 0xff ) << SOC_SOC_REG_DMA1_STAT_2_S__CH_PRIV_SEC_POS)
#define SOC_SOC_REG_DMA1_STAT_2_S__CH_PRIV_SEC_CLEAR                                (~SOC_SOC_REG_DMA1_STAT_2_S__CH_PRIV_SEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_2_S__CH_PRIV_SEC_RESET                                0x0

/* Field CH_NONSEC definitions */
#define SOC_SOC_REG_DMA1_STAT_2_S__CH_NONSEC_POS                                    8
#define SOC_SOC_REG_DMA1_STAT_2_S__CH_NONSEC_WIDTH                                  8
#define SOC_SOC_REG_DMA1_STAT_2_S__CH_NONSEC_MASK                                   (0xff << SOC_SOC_REG_DMA1_STAT_2_S__CH_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_2_S__CH_NONSEC_SET(x)                                 (((x) & 0xff ) << SOC_SOC_REG_DMA1_STAT_2_S__CH_NONSEC_POS)
#define SOC_SOC_REG_DMA1_STAT_2_S__CH_NONSEC_CLEAR                                  (~SOC_SOC_REG_DMA1_STAT_2_S__CH_NONSEC_MASK)
#define SOC_SOC_REG_DMA1_STAT_2_S__CH_NONSEC_RESET                                  0x0


/* Register SOC_REG_DMA1_BOOT_0_S*/
#define SOC_SOC_REG_DMA1_BOOT_0_S_OFFSET                                            0x78
#define SOC_SOC_REG_DMA1_BOOT_0_S_SIZE                                              32
#define SOC_SOC_REG_DMA1_BOOT_0_S_RESET                                             0x0

/* Fields for register SOC_REG_DMA1_BOOT_0_S */

/* Field BOOT_EN definitions */
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_EN_POS                                      0
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_EN_WIDTH                                    1
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_EN_MASK                                     (0x1 << SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_EN_POS)
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_EN_SET(x)                                   (((x) & 0x1 ) << SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_EN_POS)
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_EN_CLEAR                                    (~SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_EN_MASK)
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_EN_RESET                                    0x0

/* Field BOOT_MEMATTR definitions */
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_MEMATTR_POS                                 1
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_MEMATTR_WIDTH                               8
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_MEMATTR_MASK                                (0xff << SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_MEMATTR_POS)
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_MEMATTR_SET(x)                              (((x) & 0xff ) << SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_MEMATTR_POS)
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_MEMATTR_CLEAR                               (~SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_MEMATTR_MASK)
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_MEMATTR_RESET                               0x0

/* Field BOOT_SHAREATTR definitions */
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_SHAREATTR_POS                               9
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_SHAREATTR_WIDTH                             2
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_SHAREATTR_MASK                              (0x3 << SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_SHAREATTR_POS)
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_SHAREATTR_SET(x)                            (((x) & 0x3 ) << SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_SHAREATTR_POS)
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_SHAREATTR_CLEAR                             (~SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_SHAREATTR_MASK)
#define SOC_SOC_REG_DMA1_BOOT_0_S__BOOT_SHAREATTR_RESET                             0x0


/* Register SOC_REG_DMA1_BOOT_1_S*/
#define SOC_SOC_REG_DMA1_BOOT_1_S_OFFSET                                            0x7C
#define SOC_SOC_REG_DMA1_BOOT_1_S_SIZE                                              32
#define SOC_SOC_REG_DMA1_BOOT_1_S_RESET                                             0x0

/* Fields for register SOC_REG_DMA1_BOOT_1_S */

/* Field BOOT_ADDR definitions */
#define SOC_SOC_REG_DMA1_BOOT_1_S__BOOT_ADDR_POS                                    0
#define SOC_SOC_REG_DMA1_BOOT_1_S__BOOT_ADDR_WIDTH                                  31
#define SOC_SOC_REG_DMA1_BOOT_1_S__BOOT_ADDR_MASK                                   (0x7fffffff << SOC_SOC_REG_DMA1_BOOT_1_S__BOOT_ADDR_POS)
#define SOC_SOC_REG_DMA1_BOOT_1_S__BOOT_ADDR_SET(x)                                 (((x) & 0x7fffffff ) << SOC_SOC_REG_DMA1_BOOT_1_S__BOOT_ADDR_POS)
#define SOC_SOC_REG_DMA1_BOOT_1_S__BOOT_ADDR_CLEAR                                  (~SOC_SOC_REG_DMA1_BOOT_1_S__BOOT_ADDR_MASK)
#define SOC_SOC_REG_DMA1_BOOT_1_S__BOOT_ADDR_RESET                                  0x0


/* Register SOC_REG_DMA1_CLK_CTRL*/
#define SOC_SOC_REG_DMA1_CLK_CTRL_OFFSET                                            0x80
#define SOC_SOC_REG_DMA1_CLK_CTRL_SIZE                                              32
#define SOC_SOC_REG_DMA1_CLK_CTRL_RESET                                             0x0

/* Fields for register SOC_REG_DMA1_CLK_CTRL */

/* Field CLK_FORCE definitions */
#define SOC_SOC_REG_DMA1_CLK_CTRL__CLK_FORCE_POS                                    0
#define SOC_SOC_REG_DMA1_CLK_CTRL__CLK_FORCE_WIDTH                                  1
#define SOC_SOC_REG_DMA1_CLK_CTRL__CLK_FORCE_MASK                                   (0x1 << SOC_SOC_REG_DMA1_CLK_CTRL__CLK_FORCE_POS)
#define SOC_SOC_REG_DMA1_CLK_CTRL__CLK_FORCE_SET(x)                                 (((x) & 0x1 ) << SOC_SOC_REG_DMA1_CLK_CTRL__CLK_FORCE_POS)
#define SOC_SOC_REG_DMA1_CLK_CTRL__CLK_FORCE_CLEAR                                  (~SOC_SOC_REG_DMA1_CLK_CTRL__CLK_FORCE_MASK)
#define SOC_SOC_REG_DMA1_CLK_CTRL__CLK_FORCE_RESET                                  0x0

/* Field ENTRY_DELAY definitions */
#define SOC_SOC_REG_DMA1_CLK_CTRL__ENTRY_DELAY_POS                                  1
#define SOC_SOC_REG_DMA1_CLK_CTRL__ENTRY_DELAY_WIDTH                                8
#define SOC_SOC_REG_DMA1_CLK_CTRL__ENTRY_DELAY_MASK                                 (0xff << SOC_SOC_REG_DMA1_CLK_CTRL__ENTRY_DELAY_POS)
#define SOC_SOC_REG_DMA1_CLK_CTRL__ENTRY_DELAY_SET(x)                               (((x) & 0xff ) << SOC_SOC_REG_DMA1_CLK_CTRL__ENTRY_DELAY_POS)
#define SOC_SOC_REG_DMA1_CLK_CTRL__ENTRY_DELAY_CLEAR                                (~SOC_SOC_REG_DMA1_CLK_CTRL__ENTRY_DELAY_MASK)
#define SOC_SOC_REG_DMA1_CLK_CTRL__ENTRY_DELAY_RESET                                0x0


/* Register SOC_REG_DMA1_TRIG_EN*/
#define SOC_SOC_REG_DMA1_TRIG_EN_OFFSET                                             0x84
#define SOC_SOC_REG_DMA1_TRIG_EN_SIZE                                               32
#define SOC_SOC_REG_DMA1_TRIG_EN_RESET                                              0x0

/* Fields for register SOC_REG_DMA1_TRIG_EN */

/* Field ENABLE definitions */
#define SOC_SOC_REG_DMA1_TRIG_EN__ENABLE_POS                                        0
#define SOC_SOC_REG_DMA1_TRIG_EN__ENABLE_WIDTH                                      32
#define SOC_SOC_REG_DMA1_TRIG_EN__ENABLE_MASK                                       (0xffffffff << SOC_SOC_REG_DMA1_TRIG_EN__ENABLE_POS)
#define SOC_SOC_REG_DMA1_TRIG_EN__ENABLE_SET(x)                                     (((x) & 0xffffffff ) << SOC_SOC_REG_DMA1_TRIG_EN__ENABLE_POS)
#define SOC_SOC_REG_DMA1_TRIG_EN__ENABLE_CLEAR                                      (~SOC_SOC_REG_DMA1_TRIG_EN__ENABLE_MASK)
#define SOC_SOC_REG_DMA1_TRIG_EN__ENABLE_RESET                                      0x0


/* Register SOC_REG_NPU_CTRL_S*/
#define SOC_SOC_REG_NPU_CTRL_S_OFFSET                                               0x88
#define SOC_SOC_REG_NPU_CTRL_S_SIZE                                                 32
#define SOC_SOC_REG_NPU_CTRL_S_RESET                                                0x0

/* Fields for register SOC_REG_NPU_CTRL_S */

/* Field PORPL definitions */
#define SOC_SOC_REG_NPU_CTRL_S__PORPL_POS                                           0
#define SOC_SOC_REG_NPU_CTRL_S__PORPL_WIDTH                                         1
#define SOC_SOC_REG_NPU_CTRL_S__PORPL_MASK                                          (0x1 << SOC_SOC_REG_NPU_CTRL_S__PORPL_POS)
#define SOC_SOC_REG_NPU_CTRL_S__PORPL_SET(x)                                        (((x) & 0x1 ) << SOC_SOC_REG_NPU_CTRL_S__PORPL_POS)
#define SOC_SOC_REG_NPU_CTRL_S__PORPL_CLEAR                                         (~SOC_SOC_REG_NPU_CTRL_S__PORPL_MASK)
#define SOC_SOC_REG_NPU_CTRL_S__PORPL_RESET                                         0x0

/* Field PORSL definitions */
#define SOC_SOC_REG_NPU_CTRL_S__PORSL_POS                                           1
#define SOC_SOC_REG_NPU_CTRL_S__PORSL_WIDTH                                         1
#define SOC_SOC_REG_NPU_CTRL_S__PORSL_MASK                                          (0x1 << SOC_SOC_REG_NPU_CTRL_S__PORSL_POS)
#define SOC_SOC_REG_NPU_CTRL_S__PORSL_SET(x)                                        (((x) & 0x1 ) << SOC_SOC_REG_NPU_CTRL_S__PORSL_POS)
#define SOC_SOC_REG_NPU_CTRL_S__PORSL_CLEAR                                         (~SOC_SOC_REG_NPU_CTRL_S__PORSL_MASK)
#define SOC_SOC_REG_NPU_CTRL_S__PORSL_RESET                                         0x0


/* Register SOC_REG_SEC_MPROT*/
#define SOC_SOC_REG_SEC_MPROT_OFFSET                                                0x8C
#define SOC_SOC_REG_SEC_MPROT_SIZE                                                  32
#define SOC_SOC_REG_SEC_MPROT_RESET                                                 0x0

/* Fields for register SOC_REG_SEC_MPROT */

/* Field SDIO0 definitions */
#define SOC_SOC_REG_SEC_MPROT__SDIO0_POS                                            0
#define SOC_SOC_REG_SEC_MPROT__SDIO0_WIDTH                                          1
#define SOC_SOC_REG_SEC_MPROT__SDIO0_MASK                                           (0x1 << SOC_SOC_REG_SEC_MPROT__SDIO0_POS)
#define SOC_SOC_REG_SEC_MPROT__SDIO0_SET(x)                                         (((x) & 0x1 ) << SOC_SOC_REG_SEC_MPROT__SDIO0_POS)
#define SOC_SOC_REG_SEC_MPROT__SDIO0_CLEAR                                          (~SOC_SOC_REG_SEC_MPROT__SDIO0_MASK)
#define SOC_SOC_REG_SEC_MPROT__SDIO0_RESET                                          0x0

/* Field SDIO1 definitions */
#define SOC_SOC_REG_SEC_MPROT__SDIO1_POS                                            1
#define SOC_SOC_REG_SEC_MPROT__SDIO1_WIDTH                                          1
#define SOC_SOC_REG_SEC_MPROT__SDIO1_MASK                                           (0x1 << SOC_SOC_REG_SEC_MPROT__SDIO1_POS)
#define SOC_SOC_REG_SEC_MPROT__SDIO1_SET(x)                                         (((x) & 0x1 ) << SOC_SOC_REG_SEC_MPROT__SDIO1_POS)
#define SOC_SOC_REG_SEC_MPROT__SDIO1_CLEAR                                          (~SOC_SOC_REG_SEC_MPROT__SDIO1_MASK)
#define SOC_SOC_REG_SEC_MPROT__SDIO1_RESET                                          0x0


#ifdef __cplusplus
}
#endif

#endif // _SOC_REGISTERS_H_
