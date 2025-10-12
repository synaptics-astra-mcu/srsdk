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

#ifndef _UART0_REGISTERS_H_
#define _UART0_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define UART0_S_BASE_ADDRESS                                                        MEMMAP_UART0_BASE_ADDRESS
#define UART0_S_END_ADDRESS                                                         MEMMAP_UART0_END_ADDRESS

#define UART0_NS_BASE_ADDRESS                                                       MEMMAP_UART0_NS_BASE_ADDRESS
#define UART0_NS_END_ADDRESS                                                        MEMMAP_UART0_NS_END_ADDRESS

#define UART0_BASE_ADDRESS                                                          UART0_S_BASE_ADDRESS
#define UART0_END_ADDRESS                                                           UART0_S_END_ADDRESS

/* Register RBR */
#define UART0_RBR_OFFSET                                                            0x0
#define UART0_RBR_SIZE                                                              32
#define UART0_RBR_RESET                                                             0x0

/* Fields for register RBR */

/* Field RSVD_RBR definitions */
#define UART0_RBR__RSVD_RBR_POS                                                     8
#define UART0_RBR__RSVD_RBR_WIDTH                                                   24
#define UART0_RBR__RSVD_RBR_MASK                                                    (0xffffff << UART0_RBR__RSVD_RBR_POS)
#define UART0_RBR__RSVD_RBR_SET(x)                                                  (((x) & 0xffffff ) << UART0_RBR__RSVD_RBR_POS)
#define UART0_RBR__RSVD_RBR_CLEAR                                                   (~UART0_RBR__RSVD_RBR_MASK)
#define UART0_RBR__RSVD_RBR_RESET                                                   0x0

/* Field RBR definitions */
#define UART0_RBR__RBR_POS                                                          0
#define UART0_RBR__RBR_WIDTH                                                        8
#define UART0_RBR__RBR_MASK                                                         (0xff << UART0_RBR__RBR_POS)
#define UART0_RBR__RBR_SET(x)                                                       (((x) & 0xff ) << UART0_RBR__RBR_POS)
#define UART0_RBR__RBR_CLEAR                                                        (~UART0_RBR__RBR_MASK)
#define UART0_RBR__RBR_RESET                                                        0x0

/* Register THR */
#define UART0_THR_OFFSET                                                            0x0
#define UART0_THR_SIZE                                                              32
#define UART0_THR_RESET                                                             0x0

/* Fields for register THR */

/* Field RSVD_THR definitions */
#define UART0_THR__RSVD_THR_POS                                                     8
#define UART0_THR__RSVD_THR_WIDTH                                                   24
#define UART0_THR__RSVD_THR_MASK                                                    (0xffffff << UART0_THR__RSVD_THR_POS)
#define UART0_THR__RSVD_THR_SET(x)                                                  (((x) & 0xffffff ) << UART0_THR__RSVD_THR_POS)
#define UART0_THR__RSVD_THR_CLEAR                                                   (~UART0_THR__RSVD_THR_MASK)
#define UART0_THR__RSVD_THR_RESET                                                   0x0

/* Field THR definitions */
#define UART0_THR__THR_POS                                                          0
#define UART0_THR__THR_WIDTH                                                        8
#define UART0_THR__THR_MASK                                                         (0xff << UART0_THR__THR_POS)
#define UART0_THR__THR_SET(x)                                                       (((x) & 0xff ) << UART0_THR__THR_POS)
#define UART0_THR__THR_CLEAR                                                        (~UART0_THR__THR_MASK)
#define UART0_THR__THR_RESET                                                        0x0

/* Register DLL */
#define UART0_DLL_OFFSET                                                            0x0
#define UART0_DLL_SIZE                                                              32
#define UART0_DLL_RESET                                                             0x0

/* Fields for register DLL */

/* Field RSVD_DLL_31to8 definitions */
#define UART0_DLL__RSVD_DLL_31to8_POS                                               8
#define UART0_DLL__RSVD_DLL_31to8_WIDTH                                             24
#define UART0_DLL__RSVD_DLL_31to8_MASK                                              (0xffffff << UART0_DLL__RSVD_DLL_31to8_POS)
#define UART0_DLL__RSVD_DLL_31to8_SET(x)                                            (((x) & 0xffffff ) << UART0_DLL__RSVD_DLL_31to8_POS)
#define UART0_DLL__RSVD_DLL_31to8_CLEAR                                             (~UART0_DLL__RSVD_DLL_31to8_MASK)
#define UART0_DLL__RSVD_DLL_31to8_RESET                                             0x0

/* Field DLL definitions */
#define UART0_DLL__DLL_POS                                                          0
#define UART0_DLL__DLL_WIDTH                                                        8
#define UART0_DLL__DLL_MASK                                                         (0xff << UART0_DLL__DLL_POS)
#define UART0_DLL__DLL_SET(x)                                                       (((x) & 0xff ) << UART0_DLL__DLL_POS)
#define UART0_DLL__DLL_CLEAR                                                        (~UART0_DLL__DLL_MASK)
#define UART0_DLL__DLL_RESET                                                        0x0

/* Register IER */
#define UART0_IER_OFFSET                                                            0x4
#define UART0_IER_SIZE                                                              32
#define UART0_IER_RESET                                                             0x0

/* Fields for register IER */

/* Field RSVD_IER_31to8 definitions */
#define UART0_IER__RSVD_IER_31to8_POS                                               8
#define UART0_IER__RSVD_IER_31to8_WIDTH                                             24
#define UART0_IER__RSVD_IER_31to8_MASK                                              (0xffffff << UART0_IER__RSVD_IER_31to8_POS)
#define UART0_IER__RSVD_IER_31to8_SET(x)                                            (((x) & 0xffffff ) << UART0_IER__RSVD_IER_31to8_POS)
#define UART0_IER__RSVD_IER_31to8_CLEAR                                             (~UART0_IER__RSVD_IER_31to8_MASK)
#define UART0_IER__RSVD_IER_31to8_RESET                                             0x0

/* Field PTIME definitions */
#define UART0_IER__PTIME_POS                                                        7
#define UART0_IER__PTIME_WIDTH                                                      1
#define UART0_IER__PTIME_MASK                                                       (0x1 << UART0_IER__PTIME_POS)
#define UART0_IER__PTIME_SET(x)                                                     (((x) & 0x1 ) << UART0_IER__PTIME_POS)
#define UART0_IER__PTIME_CLEAR                                                      (~UART0_IER__PTIME_MASK)
#define UART0_IER__PTIME_RESET                                                      0x0

/* Field RSVD_IER_6to5 definitions */
#define UART0_IER__RSVD_IER_6to5_POS                                                5
#define UART0_IER__RSVD_IER_6to5_WIDTH                                              2
#define UART0_IER__RSVD_IER_6to5_MASK                                               (0x3 << UART0_IER__RSVD_IER_6to5_POS)
#define UART0_IER__RSVD_IER_6to5_SET(x)                                             (((x) & 0x3 ) << UART0_IER__RSVD_IER_6to5_POS)
#define UART0_IER__RSVD_IER_6to5_CLEAR                                              (~UART0_IER__RSVD_IER_6to5_MASK)
#define UART0_IER__RSVD_IER_6to5_RESET                                              0x0

/* Field ELCOLR definitions */
#define UART0_IER__ELCOLR_POS                                                       4
#define UART0_IER__ELCOLR_WIDTH                                                     1
#define UART0_IER__ELCOLR_MASK                                                      (0x1 << UART0_IER__ELCOLR_POS)
#define UART0_IER__ELCOLR_SET(x)                                                    (((x) & 0x1 ) << UART0_IER__ELCOLR_POS)
#define UART0_IER__ELCOLR_CLEAR                                                     (~UART0_IER__ELCOLR_MASK)
#define UART0_IER__ELCOLR_RESET                                                     0x0

/* Field EDSSI definitions */
#define UART0_IER__EDSSI_POS                                                        3
#define UART0_IER__EDSSI_WIDTH                                                      1
#define UART0_IER__EDSSI_MASK                                                       (0x1 << UART0_IER__EDSSI_POS)
#define UART0_IER__EDSSI_SET(x)                                                     (((x) & 0x1 ) << UART0_IER__EDSSI_POS)
#define UART0_IER__EDSSI_CLEAR                                                      (~UART0_IER__EDSSI_MASK)
#define UART0_IER__EDSSI_RESET                                                      0x0

/* Field ELSI definitions */
#define UART0_IER__ELSI_POS                                                         2
#define UART0_IER__ELSI_WIDTH                                                       1
#define UART0_IER__ELSI_MASK                                                        (0x1 << UART0_IER__ELSI_POS)
#define UART0_IER__ELSI_SET(x)                                                      (((x) & 0x1 ) << UART0_IER__ELSI_POS)
#define UART0_IER__ELSI_CLEAR                                                       (~UART0_IER__ELSI_MASK)
#define UART0_IER__ELSI_RESET                                                       0x0

/* Field ETBEI definitions */
#define UART0_IER__ETBEI_POS                                                        1
#define UART0_IER__ETBEI_WIDTH                                                      1
#define UART0_IER__ETBEI_MASK                                                       (0x1 << UART0_IER__ETBEI_POS)
#define UART0_IER__ETBEI_SET(x)                                                     (((x) & 0x1 ) << UART0_IER__ETBEI_POS)
#define UART0_IER__ETBEI_CLEAR                                                      (~UART0_IER__ETBEI_MASK)
#define UART0_IER__ETBEI_RESET                                                      0x0

/* Field ERBFI definitions */
#define UART0_IER__ERBFI_POS                                                        0
#define UART0_IER__ERBFI_WIDTH                                                      1
#define UART0_IER__ERBFI_MASK                                                       (0x1 << UART0_IER__ERBFI_POS)
#define UART0_IER__ERBFI_SET(x)                                                     (((x) & 0x1 ) << UART0_IER__ERBFI_POS)
#define UART0_IER__ERBFI_CLEAR                                                      (~UART0_IER__ERBFI_MASK)
#define UART0_IER__ERBFI_RESET                                                      0x0

/* Register DLH */
#define UART0_DLH_OFFSET                                                            0x4
#define UART0_DLH_SIZE                                                              32
#define UART0_DLH_RESET                                                             0x0

/* Fields for register DLH */

/* Field RSVD_DLH definitions */
#define UART0_DLH__RSVD_DLH_POS                                                     8
#define UART0_DLH__RSVD_DLH_WIDTH                                                   24
#define UART0_DLH__RSVD_DLH_MASK                                                    (0xffffff << UART0_DLH__RSVD_DLH_POS)
#define UART0_DLH__RSVD_DLH_SET(x)                                                  (((x) & 0xffffff ) << UART0_DLH__RSVD_DLH_POS)
#define UART0_DLH__RSVD_DLH_CLEAR                                                   (~UART0_DLH__RSVD_DLH_MASK)
#define UART0_DLH__RSVD_DLH_RESET                                                   0x0

/* Field dlh definitions */
#define UART0_DLH__dlh_POS                                                          0
#define UART0_DLH__dlh_WIDTH                                                        8
#define UART0_DLH__dlh_MASK                                                         (0xff << UART0_DLH__dlh_POS)
#define UART0_DLH__dlh_SET(x)                                                       (((x) & 0xff ) << UART0_DLH__dlh_POS)
#define UART0_DLH__dlh_CLEAR                                                        (~UART0_DLH__dlh_MASK)
#define UART0_DLH__dlh_RESET                                                        0x0

/* Register IIR */
#define UART0_IIR_OFFSET                                                            0x8
#define UART0_IIR_SIZE                                                              32
#define UART0_IIR_RESET                                                             0x1

/* Fields for register IIR */

/* Field RSVD_IIR_31to8 definitions */
#define UART0_IIR__RSVD_IIR_31to8_POS                                               8
#define UART0_IIR__RSVD_IIR_31to8_WIDTH                                             24
#define UART0_IIR__RSVD_IIR_31to8_MASK                                              (0xffffff << UART0_IIR__RSVD_IIR_31to8_POS)
#define UART0_IIR__RSVD_IIR_31to8_SET(x)                                            (((x) & 0xffffff ) << UART0_IIR__RSVD_IIR_31to8_POS)
#define UART0_IIR__RSVD_IIR_31to8_CLEAR                                             (~UART0_IIR__RSVD_IIR_31to8_MASK)
#define UART0_IIR__RSVD_IIR_31to8_RESET                                             0x0

/* Field FIFOSE definitions */
#define UART0_IIR__FIFOSE_POS                                                       6
#define UART0_IIR__FIFOSE_WIDTH                                                     2
#define UART0_IIR__FIFOSE_MASK                                                      (0x3 << UART0_IIR__FIFOSE_POS)
#define UART0_IIR__FIFOSE_SET(x)                                                    (((x) & 0x3 ) << UART0_IIR__FIFOSE_POS)
#define UART0_IIR__FIFOSE_CLEAR                                                     (~UART0_IIR__FIFOSE_MASK)
#define UART0_IIR__FIFOSE_RESET                                                     0x0

/* Field RSVD_IIR_5to4 definitions */
#define UART0_IIR__RSVD_IIR_5to4_POS                                                4
#define UART0_IIR__RSVD_IIR_5to4_WIDTH                                              2
#define UART0_IIR__RSVD_IIR_5to4_MASK                                               (0x3 << UART0_IIR__RSVD_IIR_5to4_POS)
#define UART0_IIR__RSVD_IIR_5to4_SET(x)                                             (((x) & 0x3 ) << UART0_IIR__RSVD_IIR_5to4_POS)
#define UART0_IIR__RSVD_IIR_5to4_CLEAR                                              (~UART0_IIR__RSVD_IIR_5to4_MASK)
#define UART0_IIR__RSVD_IIR_5to4_RESET                                              0x0

/* Field IID definitions */
#define UART0_IIR__IID_POS                                                          0
#define UART0_IIR__IID_WIDTH                                                        4
#define UART0_IIR__IID_MASK                                                         (0xf << UART0_IIR__IID_POS)
#define UART0_IIR__IID_SET(x)                                                       (((x) & 0xf ) << UART0_IIR__IID_POS)
#define UART0_IIR__IID_CLEAR                                                        (~UART0_IIR__IID_MASK)
#define UART0_IIR__IID_RESET                                                        0x1

/* Register FCR */
#define UART0_FCR_OFFSET                                                            0x8
#define UART0_FCR_SIZE                                                              32
#define UART0_FCR_RESET                                                             0x0

/* Fields for register FCR */

/* Field RSVD_FCR_31to8 definitions */
#define UART0_FCR__RSVD_FCR_31to8_POS                                               8
#define UART0_FCR__RSVD_FCR_31to8_WIDTH                                             24
#define UART0_FCR__RSVD_FCR_31to8_MASK                                              (0xffffff << UART0_FCR__RSVD_FCR_31to8_POS)
#define UART0_FCR__RSVD_FCR_31to8_SET(x)                                            (((x) & 0xffffff ) << UART0_FCR__RSVD_FCR_31to8_POS)
#define UART0_FCR__RSVD_FCR_31to8_CLEAR                                             (~UART0_FCR__RSVD_FCR_31to8_MASK)
#define UART0_FCR__RSVD_FCR_31to8_RESET                                             0x0

/* Field RT definitions */
#define UART0_FCR__RT_POS                                                           6
#define UART0_FCR__RT_WIDTH                                                         2
#define UART0_FCR__RT_MASK                                                          (0x3 << UART0_FCR__RT_POS)
#define UART0_FCR__RT_SET(x)                                                        (((x) & 0x3 ) << UART0_FCR__RT_POS)
#define UART0_FCR__RT_CLEAR                                                         (~UART0_FCR__RT_MASK)
#define UART0_FCR__RT_RESET                                                         0x0

/* Field TET definitions */
#define UART0_FCR__TET_POS                                                          4
#define UART0_FCR__TET_WIDTH                                                        2
#define UART0_FCR__TET_MASK                                                         (0x3 << UART0_FCR__TET_POS)
#define UART0_FCR__TET_SET(x)                                                       (((x) & 0x3 ) << UART0_FCR__TET_POS)
#define UART0_FCR__TET_CLEAR                                                        (~UART0_FCR__TET_MASK)
#define UART0_FCR__TET_RESET                                                        0x0

/* Field DMAM definitions */
#define UART0_FCR__DMAM_POS                                                         3
#define UART0_FCR__DMAM_WIDTH                                                       1
#define UART0_FCR__DMAM_MASK                                                        (0x1 << UART0_FCR__DMAM_POS)
#define UART0_FCR__DMAM_SET(x)                                                      (((x) & 0x1 ) << UART0_FCR__DMAM_POS)
#define UART0_FCR__DMAM_CLEAR                                                       (~UART0_FCR__DMAM_MASK)
#define UART0_FCR__DMAM_RESET                                                       0x0

/* Field XFIFOR definitions */
#define UART0_FCR__XFIFOR_POS                                                       2
#define UART0_FCR__XFIFOR_WIDTH                                                     1
#define UART0_FCR__XFIFOR_MASK                                                      (0x1 << UART0_FCR__XFIFOR_POS)
#define UART0_FCR__XFIFOR_SET(x)                                                    (((x) & 0x1 ) << UART0_FCR__XFIFOR_POS)
#define UART0_FCR__XFIFOR_CLEAR                                                     (~UART0_FCR__XFIFOR_MASK)
#define UART0_FCR__XFIFOR_RESET                                                     0x0

/* Field RFIFOR definitions */
#define UART0_FCR__RFIFOR_POS                                                       1
#define UART0_FCR__RFIFOR_WIDTH                                                     1
#define UART0_FCR__RFIFOR_MASK                                                      (0x1 << UART0_FCR__RFIFOR_POS)
#define UART0_FCR__RFIFOR_SET(x)                                                    (((x) & 0x1 ) << UART0_FCR__RFIFOR_POS)
#define UART0_FCR__RFIFOR_CLEAR                                                     (~UART0_FCR__RFIFOR_MASK)
#define UART0_FCR__RFIFOR_RESET                                                     0x0

/* Field FIFOE definitions */
#define UART0_FCR__FIFOE_POS                                                        0
#define UART0_FCR__FIFOE_WIDTH                                                      1
#define UART0_FCR__FIFOE_MASK                                                       (0x1 << UART0_FCR__FIFOE_POS)
#define UART0_FCR__FIFOE_SET(x)                                                     (((x) & 0x1 ) << UART0_FCR__FIFOE_POS)
#define UART0_FCR__FIFOE_CLEAR                                                      (~UART0_FCR__FIFOE_MASK)
#define UART0_FCR__FIFOE_RESET                                                      0x0

/* Register LCR */
#define UART0_LCR_OFFSET                                                            0xc
#define UART0_LCR_SIZE                                                              32
#define UART0_LCR_RESET                                                             0x0

/* Fields for register LCR */

/* Field RSVD_LCR_31to8 definitions */
#define UART0_LCR__RSVD_LCR_31to8_POS                                               8
#define UART0_LCR__RSVD_LCR_31to8_WIDTH                                             24
#define UART0_LCR__RSVD_LCR_31to8_MASK                                              (0xffffff << UART0_LCR__RSVD_LCR_31to8_POS)
#define UART0_LCR__RSVD_LCR_31to8_SET(x)                                            (((x) & 0xffffff ) << UART0_LCR__RSVD_LCR_31to8_POS)
#define UART0_LCR__RSVD_LCR_31to8_CLEAR                                             (~UART0_LCR__RSVD_LCR_31to8_MASK)
#define UART0_LCR__RSVD_LCR_31to8_RESET                                             0x0

/* Field DLAB definitions */
#define UART0_LCR__DLAB_POS                                                         7
#define UART0_LCR__DLAB_WIDTH                                                       1
#define UART0_LCR__DLAB_MASK                                                        (0x1 << UART0_LCR__DLAB_POS)
#define UART0_LCR__DLAB_SET(x)                                                      (((x) & 0x1 ) << UART0_LCR__DLAB_POS)
#define UART0_LCR__DLAB_CLEAR                                                       (~UART0_LCR__DLAB_MASK)
#define UART0_LCR__DLAB_RESET                                                       0x0

/* Field BC definitions */
#define UART0_LCR__BC_POS                                                           6
#define UART0_LCR__BC_WIDTH                                                         1
#define UART0_LCR__BC_MASK                                                          (0x1 << UART0_LCR__BC_POS)
#define UART0_LCR__BC_SET(x)                                                        (((x) & 0x1 ) << UART0_LCR__BC_POS)
#define UART0_LCR__BC_CLEAR                                                         (~UART0_LCR__BC_MASK)
#define UART0_LCR__BC_RESET                                                         0x0

/* Field SP definitions */
#define UART0_LCR__SP_POS                                                           5
#define UART0_LCR__SP_WIDTH                                                         1
#define UART0_LCR__SP_MASK                                                          (0x1 << UART0_LCR__SP_POS)
#define UART0_LCR__SP_SET(x)                                                        (((x) & 0x1 ) << UART0_LCR__SP_POS)
#define UART0_LCR__SP_CLEAR                                                         (~UART0_LCR__SP_MASK)
#define UART0_LCR__SP_RESET                                                         0x0

/* Field EPS definitions */
#define UART0_LCR__EPS_POS                                                          4
#define UART0_LCR__EPS_WIDTH                                                        1
#define UART0_LCR__EPS_MASK                                                         (0x1 << UART0_LCR__EPS_POS)
#define UART0_LCR__EPS_SET(x)                                                       (((x) & 0x1 ) << UART0_LCR__EPS_POS)
#define UART0_LCR__EPS_CLEAR                                                        (~UART0_LCR__EPS_MASK)
#define UART0_LCR__EPS_RESET                                                        0x0

/* Field PEN definitions */
#define UART0_LCR__PEN_POS                                                          3
#define UART0_LCR__PEN_WIDTH                                                        1
#define UART0_LCR__PEN_MASK                                                         (0x1 << UART0_LCR__PEN_POS)
#define UART0_LCR__PEN_SET(x)                                                       (((x) & 0x1 ) << UART0_LCR__PEN_POS)
#define UART0_LCR__PEN_CLEAR                                                        (~UART0_LCR__PEN_MASK)
#define UART0_LCR__PEN_RESET                                                        0x0

/* Field STOP definitions */
#define UART0_LCR__STOP_POS                                                         2
#define UART0_LCR__STOP_WIDTH                                                       1
#define UART0_LCR__STOP_MASK                                                        (0x1 << UART0_LCR__STOP_POS)
#define UART0_LCR__STOP_SET(x)                                                      (((x) & 0x1 ) << UART0_LCR__STOP_POS)
#define UART0_LCR__STOP_CLEAR                                                       (~UART0_LCR__STOP_MASK)
#define UART0_LCR__STOP_RESET                                                       0x0

/* Field DLS definitions */
#define UART0_LCR__DLS_POS                                                          0
#define UART0_LCR__DLS_WIDTH                                                        2
#define UART0_LCR__DLS_MASK                                                         (0x3 << UART0_LCR__DLS_POS)
#define UART0_LCR__DLS_SET(x)                                                       (((x) & 0x3 ) << UART0_LCR__DLS_POS)
#define UART0_LCR__DLS_CLEAR                                                        (~UART0_LCR__DLS_MASK)
#define UART0_LCR__DLS_RESET                                                        0x0

/* Register MCR */
#define UART0_MCR_OFFSET                                                            0x10
#define UART0_MCR_SIZE                                                              32
#define UART0_MCR_RESET                                                             0x0

/* Fields for register MCR */

/* Field RSVD_MCR_31to7 definitions */
#define UART0_MCR__RSVD_MCR_31to7_POS                                               7
#define UART0_MCR__RSVD_MCR_31to7_WIDTH                                             25
#define UART0_MCR__RSVD_MCR_31to7_MASK                                              (0x1ffffff << UART0_MCR__RSVD_MCR_31to7_POS)
#define UART0_MCR__RSVD_MCR_31to7_SET(x)                                            (((x) & 0x1ffffff ) << UART0_MCR__RSVD_MCR_31to7_POS)
#define UART0_MCR__RSVD_MCR_31to7_CLEAR                                             (~UART0_MCR__RSVD_MCR_31to7_MASK)
#define UART0_MCR__RSVD_MCR_31to7_RESET                                             0x0

/* Field SIRE definitions */
#define UART0_MCR__SIRE_POS                                                         6
#define UART0_MCR__SIRE_WIDTH                                                       1
#define UART0_MCR__SIRE_MASK                                                        (0x1 << UART0_MCR__SIRE_POS)
#define UART0_MCR__SIRE_SET(x)                                                      (((x) & 0x1 ) << UART0_MCR__SIRE_POS)
#define UART0_MCR__SIRE_CLEAR                                                       (~UART0_MCR__SIRE_MASK)
#define UART0_MCR__SIRE_RESET                                                       0x0

/* Field AFCE definitions */
#define UART0_MCR__AFCE_POS                                                         5
#define UART0_MCR__AFCE_WIDTH                                                       1
#define UART0_MCR__AFCE_MASK                                                        (0x1 << UART0_MCR__AFCE_POS)
#define UART0_MCR__AFCE_SET(x)                                                      (((x) & 0x1 ) << UART0_MCR__AFCE_POS)
#define UART0_MCR__AFCE_CLEAR                                                       (~UART0_MCR__AFCE_MASK)
#define UART0_MCR__AFCE_RESET                                                       0x0

/* Field LoopBack definitions */
#define UART0_MCR__LoopBack_POS                                                     4
#define UART0_MCR__LoopBack_WIDTH                                                   1
#define UART0_MCR__LoopBack_MASK                                                    (0x1 << UART0_MCR__LoopBack_POS)
#define UART0_MCR__LoopBack_SET(x)                                                  (((x) & 0x1 ) << UART0_MCR__LoopBack_POS)
#define UART0_MCR__LoopBack_CLEAR                                                   (~UART0_MCR__LoopBack_MASK)
#define UART0_MCR__LoopBack_RESET                                                   0x0

/* Field OUT2 definitions */
#define UART0_MCR__OUT2_POS                                                         3
#define UART0_MCR__OUT2_WIDTH                                                       1
#define UART0_MCR__OUT2_MASK                                                        (0x1 << UART0_MCR__OUT2_POS)
#define UART0_MCR__OUT2_SET(x)                                                      (((x) & 0x1 ) << UART0_MCR__OUT2_POS)
#define UART0_MCR__OUT2_CLEAR                                                       (~UART0_MCR__OUT2_MASK)
#define UART0_MCR__OUT2_RESET                                                       0x0

/* Field OUT1 definitions */
#define UART0_MCR__OUT1_POS                                                         2
#define UART0_MCR__OUT1_WIDTH                                                       1
#define UART0_MCR__OUT1_MASK                                                        (0x1 << UART0_MCR__OUT1_POS)
#define UART0_MCR__OUT1_SET(x)                                                      (((x) & 0x1 ) << UART0_MCR__OUT1_POS)
#define UART0_MCR__OUT1_CLEAR                                                       (~UART0_MCR__OUT1_MASK)
#define UART0_MCR__OUT1_RESET                                                       0x0

/* Field RTS definitions */
#define UART0_MCR__RTS_POS                                                          1
#define UART0_MCR__RTS_WIDTH                                                        1
#define UART0_MCR__RTS_MASK                                                         (0x1 << UART0_MCR__RTS_POS)
#define UART0_MCR__RTS_SET(x)                                                       (((x) & 0x1 ) << UART0_MCR__RTS_POS)
#define UART0_MCR__RTS_CLEAR                                                        (~UART0_MCR__RTS_MASK)
#define UART0_MCR__RTS_RESET                                                        0x0

/* Field DTR definitions */
#define UART0_MCR__DTR_POS                                                          0
#define UART0_MCR__DTR_WIDTH                                                        1
#define UART0_MCR__DTR_MASK                                                         (0x1 << UART0_MCR__DTR_POS)
#define UART0_MCR__DTR_SET(x)                                                       (((x) & 0x1 ) << UART0_MCR__DTR_POS)
#define UART0_MCR__DTR_CLEAR                                                        (~UART0_MCR__DTR_MASK)
#define UART0_MCR__DTR_RESET                                                        0x0

/* Register LSR */
#define UART0_LSR_OFFSET                                                            0x14
#define UART0_LSR_SIZE                                                              32
#define UART0_LSR_RESET                                                             0x60

/* Fields for register LSR */

/* Field RSVD_LSR_31to9 definitions */
#define UART0_LSR__RSVD_LSR_31to9_POS                                               9
#define UART0_LSR__RSVD_LSR_31to9_WIDTH                                             23
#define UART0_LSR__RSVD_LSR_31to9_MASK                                              (0x7fffff << UART0_LSR__RSVD_LSR_31to9_POS)
#define UART0_LSR__RSVD_LSR_31to9_SET(x)                                            (((x) & 0x7fffff ) << UART0_LSR__RSVD_LSR_31to9_POS)
#define UART0_LSR__RSVD_LSR_31to9_CLEAR                                             (~UART0_LSR__RSVD_LSR_31to9_MASK)
#define UART0_LSR__RSVD_LSR_31to9_RESET                                             0x0

/* Field RSVD_ADDR_RCVD definitions */
#define UART0_LSR__RSVD_ADDR_RCVD_POS                                               8
#define UART0_LSR__RSVD_ADDR_RCVD_WIDTH                                             1
#define UART0_LSR__RSVD_ADDR_RCVD_MASK                                              (0x1 << UART0_LSR__RSVD_ADDR_RCVD_POS)
#define UART0_LSR__RSVD_ADDR_RCVD_SET(x)                                            (((x) & 0x1 ) << UART0_LSR__RSVD_ADDR_RCVD_POS)
#define UART0_LSR__RSVD_ADDR_RCVD_CLEAR                                             (~UART0_LSR__RSVD_ADDR_RCVD_MASK)
#define UART0_LSR__RSVD_ADDR_RCVD_RESET                                             0x0

/* Field RFE definitions */
#define UART0_LSR__RFE_POS                                                          7
#define UART0_LSR__RFE_WIDTH                                                        1
#define UART0_LSR__RFE_MASK                                                         (0x1 << UART0_LSR__RFE_POS)
#define UART0_LSR__RFE_SET(x)                                                       (((x) & 0x1 ) << UART0_LSR__RFE_POS)
#define UART0_LSR__RFE_CLEAR                                                        (~UART0_LSR__RFE_MASK)
#define UART0_LSR__RFE_RESET                                                        0x0

/* Field TEMT definitions */
#define UART0_LSR__TEMT_POS                                                         6
#define UART0_LSR__TEMT_WIDTH                                                       1
#define UART0_LSR__TEMT_MASK                                                        (0x1 << UART0_LSR__TEMT_POS)
#define UART0_LSR__TEMT_SET(x)                                                      (((x) & 0x1 ) << UART0_LSR__TEMT_POS)
#define UART0_LSR__TEMT_CLEAR                                                       (~UART0_LSR__TEMT_MASK)
#define UART0_LSR__TEMT_RESET                                                       0x1

/* Field THRE definitions */
#define UART0_LSR__THRE_POS                                                         5
#define UART0_LSR__THRE_WIDTH                                                       1
#define UART0_LSR__THRE_MASK                                                        (0x1 << UART0_LSR__THRE_POS)
#define UART0_LSR__THRE_SET(x)                                                      (((x) & 0x1 ) << UART0_LSR__THRE_POS)
#define UART0_LSR__THRE_CLEAR                                                       (~UART0_LSR__THRE_MASK)
#define UART0_LSR__THRE_RESET                                                       0x1

/* Field BI definitions */
#define UART0_LSR__BI_POS                                                           4
#define UART0_LSR__BI_WIDTH                                                         1
#define UART0_LSR__BI_MASK                                                          (0x1 << UART0_LSR__BI_POS)
#define UART0_LSR__BI_SET(x)                                                        (((x) & 0x1 ) << UART0_LSR__BI_POS)
#define UART0_LSR__BI_CLEAR                                                         (~UART0_LSR__BI_MASK)
#define UART0_LSR__BI_RESET                                                         0x0

/* Field FE definitions */
#define UART0_LSR__FE_POS                                                           3
#define UART0_LSR__FE_WIDTH                                                         1
#define UART0_LSR__FE_MASK                                                          (0x1 << UART0_LSR__FE_POS)
#define UART0_LSR__FE_SET(x)                                                        (((x) & 0x1 ) << UART0_LSR__FE_POS)
#define UART0_LSR__FE_CLEAR                                                         (~UART0_LSR__FE_MASK)
#define UART0_LSR__FE_RESET                                                         0x0

/* Field PE definitions */
#define UART0_LSR__PE_POS                                                           2
#define UART0_LSR__PE_WIDTH                                                         1
#define UART0_LSR__PE_MASK                                                          (0x1 << UART0_LSR__PE_POS)
#define UART0_LSR__PE_SET(x)                                                        (((x) & 0x1 ) << UART0_LSR__PE_POS)
#define UART0_LSR__PE_CLEAR                                                         (~UART0_LSR__PE_MASK)
#define UART0_LSR__PE_RESET                                                         0x0

/* Field OE definitions */
#define UART0_LSR__OE_POS                                                           1
#define UART0_LSR__OE_WIDTH                                                         1
#define UART0_LSR__OE_MASK                                                          (0x1 << UART0_LSR__OE_POS)
#define UART0_LSR__OE_SET(x)                                                        (((x) & 0x1 ) << UART0_LSR__OE_POS)
#define UART0_LSR__OE_CLEAR                                                         (~UART0_LSR__OE_MASK)
#define UART0_LSR__OE_RESET                                                         0x0

/* Field DR definitions */
#define UART0_LSR__DR_POS                                                           0
#define UART0_LSR__DR_WIDTH                                                         1
#define UART0_LSR__DR_MASK                                                          (0x1 << UART0_LSR__DR_POS)
#define UART0_LSR__DR_SET(x)                                                        (((x) & 0x1 ) << UART0_LSR__DR_POS)
#define UART0_LSR__DR_CLEAR                                                         (~UART0_LSR__DR_MASK)
#define UART0_LSR__DR_RESET                                                         0x0

/* Register MSR */
#define UART0_MSR_OFFSET                                                            0x18
#define UART0_MSR_SIZE                                                              32
#define UART0_MSR_RESET                                                             0x0

/* Fields for register MSR */

/* Field RSVD_MSR_31to8 definitions */
#define UART0_MSR__RSVD_MSR_31to8_POS                                               8
#define UART0_MSR__RSVD_MSR_31to8_WIDTH                                             24
#define UART0_MSR__RSVD_MSR_31to8_MASK                                              (0xffffff << UART0_MSR__RSVD_MSR_31to8_POS)
#define UART0_MSR__RSVD_MSR_31to8_SET(x)                                            (((x) & 0xffffff ) << UART0_MSR__RSVD_MSR_31to8_POS)
#define UART0_MSR__RSVD_MSR_31to8_CLEAR                                             (~UART0_MSR__RSVD_MSR_31to8_MASK)
#define UART0_MSR__RSVD_MSR_31to8_RESET                                             0x0

/* Field DCD definitions */
#define UART0_MSR__DCD_POS                                                          7
#define UART0_MSR__DCD_WIDTH                                                        1
#define UART0_MSR__DCD_MASK                                                         (0x1 << UART0_MSR__DCD_POS)
#define UART0_MSR__DCD_SET(x)                                                       (((x) & 0x1 ) << UART0_MSR__DCD_POS)
#define UART0_MSR__DCD_CLEAR                                                        (~UART0_MSR__DCD_MASK)
#define UART0_MSR__DCD_RESET                                                        0x0

/* Field RI definitions */
#define UART0_MSR__RI_POS                                                           6
#define UART0_MSR__RI_WIDTH                                                         1
#define UART0_MSR__RI_MASK                                                          (0x1 << UART0_MSR__RI_POS)
#define UART0_MSR__RI_SET(x)                                                        (((x) & 0x1 ) << UART0_MSR__RI_POS)
#define UART0_MSR__RI_CLEAR                                                         (~UART0_MSR__RI_MASK)
#define UART0_MSR__RI_RESET                                                         0x0

/* Field DSR definitions */
#define UART0_MSR__DSR_POS                                                          5
#define UART0_MSR__DSR_WIDTH                                                        1
#define UART0_MSR__DSR_MASK                                                         (0x1 << UART0_MSR__DSR_POS)
#define UART0_MSR__DSR_SET(x)                                                       (((x) & 0x1 ) << UART0_MSR__DSR_POS)
#define UART0_MSR__DSR_CLEAR                                                        (~UART0_MSR__DSR_MASK)
#define UART0_MSR__DSR_RESET                                                        0x0

/* Field CTS definitions */
#define UART0_MSR__CTS_POS                                                          4
#define UART0_MSR__CTS_WIDTH                                                        1
#define UART0_MSR__CTS_MASK                                                         (0x1 << UART0_MSR__CTS_POS)
#define UART0_MSR__CTS_SET(x)                                                       (((x) & 0x1 ) << UART0_MSR__CTS_POS)
#define UART0_MSR__CTS_CLEAR                                                        (~UART0_MSR__CTS_MASK)
#define UART0_MSR__CTS_RESET                                                        0x0

/* Field DDCD definitions */
#define UART0_MSR__DDCD_POS                                                         3
#define UART0_MSR__DDCD_WIDTH                                                       1
#define UART0_MSR__DDCD_MASK                                                        (0x1 << UART0_MSR__DDCD_POS)
#define UART0_MSR__DDCD_SET(x)                                                      (((x) & 0x1 ) << UART0_MSR__DDCD_POS)
#define UART0_MSR__DDCD_CLEAR                                                       (~UART0_MSR__DDCD_MASK)
#define UART0_MSR__DDCD_RESET                                                       0x0

/* Field TERI definitions */
#define UART0_MSR__TERI_POS                                                         2
#define UART0_MSR__TERI_WIDTH                                                       1
#define UART0_MSR__TERI_MASK                                                        (0x1 << UART0_MSR__TERI_POS)
#define UART0_MSR__TERI_SET(x)                                                      (((x) & 0x1 ) << UART0_MSR__TERI_POS)
#define UART0_MSR__TERI_CLEAR                                                       (~UART0_MSR__TERI_MASK)
#define UART0_MSR__TERI_RESET                                                       0x0

/* Field DDSR definitions */
#define UART0_MSR__DDSR_POS                                                         1
#define UART0_MSR__DDSR_WIDTH                                                       1
#define UART0_MSR__DDSR_MASK                                                        (0x1 << UART0_MSR__DDSR_POS)
#define UART0_MSR__DDSR_SET(x)                                                      (((x) & 0x1 ) << UART0_MSR__DDSR_POS)
#define UART0_MSR__DDSR_CLEAR                                                       (~UART0_MSR__DDSR_MASK)
#define UART0_MSR__DDSR_RESET                                                       0x0

/* Field DCTS definitions */
#define UART0_MSR__DCTS_POS                                                         0
#define UART0_MSR__DCTS_WIDTH                                                       1
#define UART0_MSR__DCTS_MASK                                                        (0x1 << UART0_MSR__DCTS_POS)
#define UART0_MSR__DCTS_SET(x)                                                      (((x) & 0x1 ) << UART0_MSR__DCTS_POS)
#define UART0_MSR__DCTS_CLEAR                                                       (~UART0_MSR__DCTS_MASK)
#define UART0_MSR__DCTS_RESET                                                       0x0

/* Register SCR */
#define UART0_SCR_OFFSET                                                            0x1c
#define UART0_SCR_SIZE                                                              32
#define UART0_SCR_RESET                                                             0x0

/* Fields for register SCR */

/* Field RSVD_SCR_31to8 definitions */
#define UART0_SCR__RSVD_SCR_31to8_POS                                               8
#define UART0_SCR__RSVD_SCR_31to8_WIDTH                                             24
#define UART0_SCR__RSVD_SCR_31to8_MASK                                              (0xffffff << UART0_SCR__RSVD_SCR_31to8_POS)
#define UART0_SCR__RSVD_SCR_31to8_SET(x)                                            (((x) & 0xffffff ) << UART0_SCR__RSVD_SCR_31to8_POS)
#define UART0_SCR__RSVD_SCR_31to8_CLEAR                                             (~UART0_SCR__RSVD_SCR_31to8_MASK)
#define UART0_SCR__RSVD_SCR_31to8_RESET                                             0x0

/* Field SCR definitions */
#define UART0_SCR__SCR_POS                                                          0
#define UART0_SCR__SCR_WIDTH                                                        8
#define UART0_SCR__SCR_MASK                                                         (0xff << UART0_SCR__SCR_POS)
#define UART0_SCR__SCR_SET(x)                                                       (((x) & 0xff ) << UART0_SCR__SCR_POS)
#define UART0_SCR__SCR_CLEAR                                                        (~UART0_SCR__SCR_MASK)
#define UART0_SCR__SCR_RESET                                                        0x0

/* Register SRBR0 */
#define UART0_SRBR0_OFFSET                                                          0x30
#define UART0_SRBR0_SIZE                                                            32
#define UART0_SRBR0_RESET                                                           0x0

/* Fields for register SRBR0 */

/* Field RSVD_SRBRn definitions */
#define UART0_SRBR0__RSVD_SRBRn_POS                                                 8
#define UART0_SRBR0__RSVD_SRBRn_WIDTH                                               24
#define UART0_SRBR0__RSVD_SRBRn_MASK                                                (0xffffff << UART0_SRBR0__RSVD_SRBRn_POS)
#define UART0_SRBR0__RSVD_SRBRn_SET(x)                                              (((x) & 0xffffff ) << UART0_SRBR0__RSVD_SRBRn_POS)
#define UART0_SRBR0__RSVD_SRBRn_CLEAR                                               (~UART0_SRBR0__RSVD_SRBRn_MASK)
#define UART0_SRBR0__RSVD_SRBRn_RESET                                               0x0

/* Field SRBRn definitions */
#define UART0_SRBR0__SRBRn_POS                                                      0
#define UART0_SRBR0__SRBRn_WIDTH                                                    8
#define UART0_SRBR0__SRBRn_MASK                                                     (0xff << UART0_SRBR0__SRBRn_POS)
#define UART0_SRBR0__SRBRn_SET(x)                                                   (((x) & 0xff ) << UART0_SRBR0__SRBRn_POS)
#define UART0_SRBR0__SRBRn_CLEAR                                                    (~UART0_SRBR0__SRBRn_MASK)
#define UART0_SRBR0__SRBRn_RESET                                                    0x0

/* Register STHR0 */
#define UART0_STHR0_OFFSET                                                          0x30
#define UART0_STHR0_SIZE                                                            32
#define UART0_STHR0_RESET                                                           0x0

/* Fields for register STHR0 */

/* Field RSVD_STHRn definitions */
#define UART0_STHR0__RSVD_STHRn_POS                                                 8
#define UART0_STHR0__RSVD_STHRn_WIDTH                                               24
#define UART0_STHR0__RSVD_STHRn_MASK                                                (0xffffff << UART0_STHR0__RSVD_STHRn_POS)
#define UART0_STHR0__RSVD_STHRn_SET(x)                                              (((x) & 0xffffff ) << UART0_STHR0__RSVD_STHRn_POS)
#define UART0_STHR0__RSVD_STHRn_CLEAR                                               (~UART0_STHR0__RSVD_STHRn_MASK)
#define UART0_STHR0__RSVD_STHRn_RESET                                               0x0

/* Field STHRn definitions */
#define UART0_STHR0__STHRn_POS                                                      0
#define UART0_STHR0__STHRn_WIDTH                                                    8
#define UART0_STHR0__STHRn_MASK                                                     (0xff << UART0_STHR0__STHRn_POS)
#define UART0_STHR0__STHRn_SET(x)                                                   (((x) & 0xff ) << UART0_STHR0__STHRn_POS)
#define UART0_STHR0__STHRn_CLEAR                                                    (~UART0_STHR0__STHRn_MASK)
#define UART0_STHR0__STHRn_RESET                                                    0x0

/* Register SRBR1 */
#define UART0_SRBR1_OFFSET                                                          0x34
#define UART0_SRBR1_SIZE                                                            32
#define UART0_SRBR1_RESET                                                           0x0

/* Fields for register SRBR1 */

/* Field RSVD_SRBR1 definitions */
#define UART0_SRBR1__RSVD_SRBR1_POS                                                 8
#define UART0_SRBR1__RSVD_SRBR1_WIDTH                                               24
#define UART0_SRBR1__RSVD_SRBR1_MASK                                                (0xffffff << UART0_SRBR1__RSVD_SRBR1_POS)
#define UART0_SRBR1__RSVD_SRBR1_SET(x)                                              (((x) & 0xffffff ) << UART0_SRBR1__RSVD_SRBR1_POS)
#define UART0_SRBR1__RSVD_SRBR1_CLEAR                                               (~UART0_SRBR1__RSVD_SRBR1_MASK)
#define UART0_SRBR1__RSVD_SRBR1_RESET                                               0x0

/* Field SRBR1 definitions */
#define UART0_SRBR1__SRBR1_POS                                                      0
#define UART0_SRBR1__SRBR1_WIDTH                                                    8
#define UART0_SRBR1__SRBR1_MASK                                                     (0xff << UART0_SRBR1__SRBR1_POS)
#define UART0_SRBR1__SRBR1_SET(x)                                                   (((x) & 0xff ) << UART0_SRBR1__SRBR1_POS)
#define UART0_SRBR1__SRBR1_CLEAR                                                    (~UART0_SRBR1__SRBR1_MASK)
#define UART0_SRBR1__SRBR1_RESET                                                    0x0

/* Register STHR1 */
#define UART0_STHR1_OFFSET                                                          0x34
#define UART0_STHR1_SIZE                                                            32
#define UART0_STHR1_RESET                                                           0x0

/* Fields for register STHR1 */

/* Field RSVD_STHR1 definitions */
#define UART0_STHR1__RSVD_STHR1_POS                                                 8
#define UART0_STHR1__RSVD_STHR1_WIDTH                                               24
#define UART0_STHR1__RSVD_STHR1_MASK                                                (0xffffff << UART0_STHR1__RSVD_STHR1_POS)
#define UART0_STHR1__RSVD_STHR1_SET(x)                                              (((x) & 0xffffff ) << UART0_STHR1__RSVD_STHR1_POS)
#define UART0_STHR1__RSVD_STHR1_CLEAR                                               (~UART0_STHR1__RSVD_STHR1_MASK)
#define UART0_STHR1__RSVD_STHR1_RESET                                               0x0

/* Field STHR1 definitions */
#define UART0_STHR1__STHR1_POS                                                      0
#define UART0_STHR1__STHR1_WIDTH                                                    8
#define UART0_STHR1__STHR1_MASK                                                     (0xff << UART0_STHR1__STHR1_POS)
#define UART0_STHR1__STHR1_SET(x)                                                   (((x) & 0xff ) << UART0_STHR1__STHR1_POS)
#define UART0_STHR1__STHR1_CLEAR                                                    (~UART0_STHR1__STHR1_MASK)
#define UART0_STHR1__STHR1_RESET                                                    0x0

/* Register SRBR2 */
#define UART0_SRBR2_OFFSET                                                          0x38
#define UART0_SRBR2_SIZE                                                            32
#define UART0_SRBR2_RESET                                                           0x0

/* Fields for register SRBR2 */

/* Field RSVD_SRBR2 definitions */
#define UART0_SRBR2__RSVD_SRBR2_POS                                                 8
#define UART0_SRBR2__RSVD_SRBR2_WIDTH                                               24
#define UART0_SRBR2__RSVD_SRBR2_MASK                                                (0xffffff << UART0_SRBR2__RSVD_SRBR2_POS)
#define UART0_SRBR2__RSVD_SRBR2_SET(x)                                              (((x) & 0xffffff ) << UART0_SRBR2__RSVD_SRBR2_POS)
#define UART0_SRBR2__RSVD_SRBR2_CLEAR                                               (~UART0_SRBR2__RSVD_SRBR2_MASK)
#define UART0_SRBR2__RSVD_SRBR2_RESET                                               0x0

/* Field SRBR2 definitions */
#define UART0_SRBR2__SRBR2_POS                                                      0
#define UART0_SRBR2__SRBR2_WIDTH                                                    8
#define UART0_SRBR2__SRBR2_MASK                                                     (0xff << UART0_SRBR2__SRBR2_POS)
#define UART0_SRBR2__SRBR2_SET(x)                                                   (((x) & 0xff ) << UART0_SRBR2__SRBR2_POS)
#define UART0_SRBR2__SRBR2_CLEAR                                                    (~UART0_SRBR2__SRBR2_MASK)
#define UART0_SRBR2__SRBR2_RESET                                                    0x0

/* Register STHR2 */
#define UART0_STHR2_OFFSET                                                          0x38
#define UART0_STHR2_SIZE                                                            32
#define UART0_STHR2_RESET                                                           0x0

/* Fields for register STHR2 */

/* Field RSVD_STHR2 definitions */
#define UART0_STHR2__RSVD_STHR2_POS                                                 8
#define UART0_STHR2__RSVD_STHR2_WIDTH                                               24
#define UART0_STHR2__RSVD_STHR2_MASK                                                (0xffffff << UART0_STHR2__RSVD_STHR2_POS)
#define UART0_STHR2__RSVD_STHR2_SET(x)                                              (((x) & 0xffffff ) << UART0_STHR2__RSVD_STHR2_POS)
#define UART0_STHR2__RSVD_STHR2_CLEAR                                               (~UART0_STHR2__RSVD_STHR2_MASK)
#define UART0_STHR2__RSVD_STHR2_RESET                                               0x0

/* Field sthr2 definitions */
#define UART0_STHR2__sthr2_POS                                                      0
#define UART0_STHR2__sthr2_WIDTH                                                    8
#define UART0_STHR2__sthr2_MASK                                                     (0xff << UART0_STHR2__sthr2_POS)
#define UART0_STHR2__sthr2_SET(x)                                                   (((x) & 0xff ) << UART0_STHR2__sthr2_POS)
#define UART0_STHR2__sthr2_CLEAR                                                    (~UART0_STHR2__sthr2_MASK)
#define UART0_STHR2__sthr2_RESET                                                    0x0

/* Register SRBR3 */
#define UART0_SRBR3_OFFSET                                                          0x3c
#define UART0_SRBR3_SIZE                                                            32
#define UART0_SRBR3_RESET                                                           0x0

/* Fields for register SRBR3 */

/* Field RSVD_SRBR3 definitions */
#define UART0_SRBR3__RSVD_SRBR3_POS                                                 8
#define UART0_SRBR3__RSVD_SRBR3_WIDTH                                               24
#define UART0_SRBR3__RSVD_SRBR3_MASK                                                (0xffffff << UART0_SRBR3__RSVD_SRBR3_POS)
#define UART0_SRBR3__RSVD_SRBR3_SET(x)                                              (((x) & 0xffffff ) << UART0_SRBR3__RSVD_SRBR3_POS)
#define UART0_SRBR3__RSVD_SRBR3_CLEAR                                               (~UART0_SRBR3__RSVD_SRBR3_MASK)
#define UART0_SRBR3__RSVD_SRBR3_RESET                                               0x0

/* Field SRBR3 definitions */
#define UART0_SRBR3__SRBR3_POS                                                      0
#define UART0_SRBR3__SRBR3_WIDTH                                                    8
#define UART0_SRBR3__SRBR3_MASK                                                     (0xff << UART0_SRBR3__SRBR3_POS)
#define UART0_SRBR3__SRBR3_SET(x)                                                   (((x) & 0xff ) << UART0_SRBR3__SRBR3_POS)
#define UART0_SRBR3__SRBR3_CLEAR                                                    (~UART0_SRBR3__SRBR3_MASK)
#define UART0_SRBR3__SRBR3_RESET                                                    0x0

/* Register STHR3 */
#define UART0_STHR3_OFFSET                                                          0x3c
#define UART0_STHR3_SIZE                                                            32
#define UART0_STHR3_RESET                                                           0x0

/* Fields for register STHR3 */

/* Field RSVD_STHR3 definitions */
#define UART0_STHR3__RSVD_STHR3_POS                                                 8
#define UART0_STHR3__RSVD_STHR3_WIDTH                                               24
#define UART0_STHR3__RSVD_STHR3_MASK                                                (0xffffff << UART0_STHR3__RSVD_STHR3_POS)
#define UART0_STHR3__RSVD_STHR3_SET(x)                                              (((x) & 0xffffff ) << UART0_STHR3__RSVD_STHR3_POS)
#define UART0_STHR3__RSVD_STHR3_CLEAR                                               (~UART0_STHR3__RSVD_STHR3_MASK)
#define UART0_STHR3__RSVD_STHR3_RESET                                               0x0

/* Field sthr3 definitions */
#define UART0_STHR3__sthr3_POS                                                      0
#define UART0_STHR3__sthr3_WIDTH                                                    8
#define UART0_STHR3__sthr3_MASK                                                     (0xff << UART0_STHR3__sthr3_POS)
#define UART0_STHR3__sthr3_SET(x)                                                   (((x) & 0xff ) << UART0_STHR3__sthr3_POS)
#define UART0_STHR3__sthr3_CLEAR                                                    (~UART0_STHR3__sthr3_MASK)
#define UART0_STHR3__sthr3_RESET                                                    0x0

/* Register SRBR4 */
#define UART0_SRBR4_OFFSET                                                          0x40
#define UART0_SRBR4_SIZE                                                            32
#define UART0_SRBR4_RESET                                                           0x0

/* Fields for register SRBR4 */

/* Field RSVD_SRBR4 definitions */
#define UART0_SRBR4__RSVD_SRBR4_POS                                                 8
#define UART0_SRBR4__RSVD_SRBR4_WIDTH                                               24
#define UART0_SRBR4__RSVD_SRBR4_MASK                                                (0xffffff << UART0_SRBR4__RSVD_SRBR4_POS)
#define UART0_SRBR4__RSVD_SRBR4_SET(x)                                              (((x) & 0xffffff ) << UART0_SRBR4__RSVD_SRBR4_POS)
#define UART0_SRBR4__RSVD_SRBR4_CLEAR                                               (~UART0_SRBR4__RSVD_SRBR4_MASK)
#define UART0_SRBR4__RSVD_SRBR4_RESET                                               0x0

/* Field SRBR4 definitions */
#define UART0_SRBR4__SRBR4_POS                                                      0
#define UART0_SRBR4__SRBR4_WIDTH                                                    8
#define UART0_SRBR4__SRBR4_MASK                                                     (0xff << UART0_SRBR4__SRBR4_POS)
#define UART0_SRBR4__SRBR4_SET(x)                                                   (((x) & 0xff ) << UART0_SRBR4__SRBR4_POS)
#define UART0_SRBR4__SRBR4_CLEAR                                                    (~UART0_SRBR4__SRBR4_MASK)
#define UART0_SRBR4__SRBR4_RESET                                                    0x0

/* Register STHR4 */
#define UART0_STHR4_OFFSET                                                          0x40
#define UART0_STHR4_SIZE                                                            32
#define UART0_STHR4_RESET                                                           0x0

/* Fields for register STHR4 */

/* Field RSVD_STHR4 definitions */
#define UART0_STHR4__RSVD_STHR4_POS                                                 8
#define UART0_STHR4__RSVD_STHR4_WIDTH                                               24
#define UART0_STHR4__RSVD_STHR4_MASK                                                (0xffffff << UART0_STHR4__RSVD_STHR4_POS)
#define UART0_STHR4__RSVD_STHR4_SET(x)                                              (((x) & 0xffffff ) << UART0_STHR4__RSVD_STHR4_POS)
#define UART0_STHR4__RSVD_STHR4_CLEAR                                               (~UART0_STHR4__RSVD_STHR4_MASK)
#define UART0_STHR4__RSVD_STHR4_RESET                                               0x0

/* Field sthr4 definitions */
#define UART0_STHR4__sthr4_POS                                                      0
#define UART0_STHR4__sthr4_WIDTH                                                    8
#define UART0_STHR4__sthr4_MASK                                                     (0xff << UART0_STHR4__sthr4_POS)
#define UART0_STHR4__sthr4_SET(x)                                                   (((x) & 0xff ) << UART0_STHR4__sthr4_POS)
#define UART0_STHR4__sthr4_CLEAR                                                    (~UART0_STHR4__sthr4_MASK)
#define UART0_STHR4__sthr4_RESET                                                    0x0

/* Register SRBR5 */
#define UART0_SRBR5_OFFSET                                                          0x44
#define UART0_SRBR5_SIZE                                                            32
#define UART0_SRBR5_RESET                                                           0x0

/* Fields for register SRBR5 */

/* Field RSVD_SRBR5 definitions */
#define UART0_SRBR5__RSVD_SRBR5_POS                                                 8
#define UART0_SRBR5__RSVD_SRBR5_WIDTH                                               24
#define UART0_SRBR5__RSVD_SRBR5_MASK                                                (0xffffff << UART0_SRBR5__RSVD_SRBR5_POS)
#define UART0_SRBR5__RSVD_SRBR5_SET(x)                                              (((x) & 0xffffff ) << UART0_SRBR5__RSVD_SRBR5_POS)
#define UART0_SRBR5__RSVD_SRBR5_CLEAR                                               (~UART0_SRBR5__RSVD_SRBR5_MASK)
#define UART0_SRBR5__RSVD_SRBR5_RESET                                               0x0

/* Field SRBR5 definitions */
#define UART0_SRBR5__SRBR5_POS                                                      0
#define UART0_SRBR5__SRBR5_WIDTH                                                    8
#define UART0_SRBR5__SRBR5_MASK                                                     (0xff << UART0_SRBR5__SRBR5_POS)
#define UART0_SRBR5__SRBR5_SET(x)                                                   (((x) & 0xff ) << UART0_SRBR5__SRBR5_POS)
#define UART0_SRBR5__SRBR5_CLEAR                                                    (~UART0_SRBR5__SRBR5_MASK)
#define UART0_SRBR5__SRBR5_RESET                                                    0x0

/* Register STHR5 */
#define UART0_STHR5_OFFSET                                                          0x44
#define UART0_STHR5_SIZE                                                            32
#define UART0_STHR5_RESET                                                           0x0

/* Fields for register STHR5 */

/* Field RSVD_STHR5 definitions */
#define UART0_STHR5__RSVD_STHR5_POS                                                 8
#define UART0_STHR5__RSVD_STHR5_WIDTH                                               24
#define UART0_STHR5__RSVD_STHR5_MASK                                                (0xffffff << UART0_STHR5__RSVD_STHR5_POS)
#define UART0_STHR5__RSVD_STHR5_SET(x)                                              (((x) & 0xffffff ) << UART0_STHR5__RSVD_STHR5_POS)
#define UART0_STHR5__RSVD_STHR5_CLEAR                                               (~UART0_STHR5__RSVD_STHR5_MASK)
#define UART0_STHR5__RSVD_STHR5_RESET                                               0x0

/* Field sthr5 definitions */
#define UART0_STHR5__sthr5_POS                                                      0
#define UART0_STHR5__sthr5_WIDTH                                                    8
#define UART0_STHR5__sthr5_MASK                                                     (0xff << UART0_STHR5__sthr5_POS)
#define UART0_STHR5__sthr5_SET(x)                                                   (((x) & 0xff ) << UART0_STHR5__sthr5_POS)
#define UART0_STHR5__sthr5_CLEAR                                                    (~UART0_STHR5__sthr5_MASK)
#define UART0_STHR5__sthr5_RESET                                                    0x0

/* Register SRBR6 */
#define UART0_SRBR6_OFFSET                                                          0x48
#define UART0_SRBR6_SIZE                                                            32
#define UART0_SRBR6_RESET                                                           0x0

/* Fields for register SRBR6 */

/* Field RSVD_SRBR6 definitions */
#define UART0_SRBR6__RSVD_SRBR6_POS                                                 8
#define UART0_SRBR6__RSVD_SRBR6_WIDTH                                               24
#define UART0_SRBR6__RSVD_SRBR6_MASK                                                (0xffffff << UART0_SRBR6__RSVD_SRBR6_POS)
#define UART0_SRBR6__RSVD_SRBR6_SET(x)                                              (((x) & 0xffffff ) << UART0_SRBR6__RSVD_SRBR6_POS)
#define UART0_SRBR6__RSVD_SRBR6_CLEAR                                               (~UART0_SRBR6__RSVD_SRBR6_MASK)
#define UART0_SRBR6__RSVD_SRBR6_RESET                                               0x0

/* Field SRBR6 definitions */
#define UART0_SRBR6__SRBR6_POS                                                      0
#define UART0_SRBR6__SRBR6_WIDTH                                                    8
#define UART0_SRBR6__SRBR6_MASK                                                     (0xff << UART0_SRBR6__SRBR6_POS)
#define UART0_SRBR6__SRBR6_SET(x)                                                   (((x) & 0xff ) << UART0_SRBR6__SRBR6_POS)
#define UART0_SRBR6__SRBR6_CLEAR                                                    (~UART0_SRBR6__SRBR6_MASK)
#define UART0_SRBR6__SRBR6_RESET                                                    0x0

/* Register STHR6 */
#define UART0_STHR6_OFFSET                                                          0x48
#define UART0_STHR6_SIZE                                                            32
#define UART0_STHR6_RESET                                                           0x0

/* Fields for register STHR6 */

/* Field RSVD_STHR6 definitions */
#define UART0_STHR6__RSVD_STHR6_POS                                                 8
#define UART0_STHR6__RSVD_STHR6_WIDTH                                               24
#define UART0_STHR6__RSVD_STHR6_MASK                                                (0xffffff << UART0_STHR6__RSVD_STHR6_POS)
#define UART0_STHR6__RSVD_STHR6_SET(x)                                              (((x) & 0xffffff ) << UART0_STHR6__RSVD_STHR6_POS)
#define UART0_STHR6__RSVD_STHR6_CLEAR                                               (~UART0_STHR6__RSVD_STHR6_MASK)
#define UART0_STHR6__RSVD_STHR6_RESET                                               0x0

/* Field sthr6 definitions */
#define UART0_STHR6__sthr6_POS                                                      0
#define UART0_STHR6__sthr6_WIDTH                                                    8
#define UART0_STHR6__sthr6_MASK                                                     (0xff << UART0_STHR6__sthr6_POS)
#define UART0_STHR6__sthr6_SET(x)                                                   (((x) & 0xff ) << UART0_STHR6__sthr6_POS)
#define UART0_STHR6__sthr6_CLEAR                                                    (~UART0_STHR6__sthr6_MASK)
#define UART0_STHR6__sthr6_RESET                                                    0x0

/* Register SRBR7 */
#define UART0_SRBR7_OFFSET                                                          0x4c
#define UART0_SRBR7_SIZE                                                            32
#define UART0_SRBR7_RESET                                                           0x0

/* Fields for register SRBR7 */

/* Field RSVD_SRBR7 definitions */
#define UART0_SRBR7__RSVD_SRBR7_POS                                                 8
#define UART0_SRBR7__RSVD_SRBR7_WIDTH                                               24
#define UART0_SRBR7__RSVD_SRBR7_MASK                                                (0xffffff << UART0_SRBR7__RSVD_SRBR7_POS)
#define UART0_SRBR7__RSVD_SRBR7_SET(x)                                              (((x) & 0xffffff ) << UART0_SRBR7__RSVD_SRBR7_POS)
#define UART0_SRBR7__RSVD_SRBR7_CLEAR                                               (~UART0_SRBR7__RSVD_SRBR7_MASK)
#define UART0_SRBR7__RSVD_SRBR7_RESET                                               0x0

/* Field SRBR7 definitions */
#define UART0_SRBR7__SRBR7_POS                                                      0
#define UART0_SRBR7__SRBR7_WIDTH                                                    8
#define UART0_SRBR7__SRBR7_MASK                                                     (0xff << UART0_SRBR7__SRBR7_POS)
#define UART0_SRBR7__SRBR7_SET(x)                                                   (((x) & 0xff ) << UART0_SRBR7__SRBR7_POS)
#define UART0_SRBR7__SRBR7_CLEAR                                                    (~UART0_SRBR7__SRBR7_MASK)
#define UART0_SRBR7__SRBR7_RESET                                                    0x0

/* Register STHR7 */
#define UART0_STHR7_OFFSET                                                          0x4c
#define UART0_STHR7_SIZE                                                            32
#define UART0_STHR7_RESET                                                           0x0

/* Fields for register STHR7 */

/* Field RSVD_STHR7 definitions */
#define UART0_STHR7__RSVD_STHR7_POS                                                 8
#define UART0_STHR7__RSVD_STHR7_WIDTH                                               24
#define UART0_STHR7__RSVD_STHR7_MASK                                                (0xffffff << UART0_STHR7__RSVD_STHR7_POS)
#define UART0_STHR7__RSVD_STHR7_SET(x)                                              (((x) & 0xffffff ) << UART0_STHR7__RSVD_STHR7_POS)
#define UART0_STHR7__RSVD_STHR7_CLEAR                                               (~UART0_STHR7__RSVD_STHR7_MASK)
#define UART0_STHR7__RSVD_STHR7_RESET                                               0x0

/* Field sthr7 definitions */
#define UART0_STHR7__sthr7_POS                                                      0
#define UART0_STHR7__sthr7_WIDTH                                                    8
#define UART0_STHR7__sthr7_MASK                                                     (0xff << UART0_STHR7__sthr7_POS)
#define UART0_STHR7__sthr7_SET(x)                                                   (((x) & 0xff ) << UART0_STHR7__sthr7_POS)
#define UART0_STHR7__sthr7_CLEAR                                                    (~UART0_STHR7__sthr7_MASK)
#define UART0_STHR7__sthr7_RESET                                                    0x0

/* Register SRBR8 */
#define UART0_SRBR8_OFFSET                                                          0x50
#define UART0_SRBR8_SIZE                                                            32
#define UART0_SRBR8_RESET                                                           0x0

/* Fields for register SRBR8 */

/* Field RSVD_SRBR8 definitions */
#define UART0_SRBR8__RSVD_SRBR8_POS                                                 8
#define UART0_SRBR8__RSVD_SRBR8_WIDTH                                               24
#define UART0_SRBR8__RSVD_SRBR8_MASK                                                (0xffffff << UART0_SRBR8__RSVD_SRBR8_POS)
#define UART0_SRBR8__RSVD_SRBR8_SET(x)                                              (((x) & 0xffffff ) << UART0_SRBR8__RSVD_SRBR8_POS)
#define UART0_SRBR8__RSVD_SRBR8_CLEAR                                               (~UART0_SRBR8__RSVD_SRBR8_MASK)
#define UART0_SRBR8__RSVD_SRBR8_RESET                                               0x0

/* Field SRBR8 definitions */
#define UART0_SRBR8__SRBR8_POS                                                      0
#define UART0_SRBR8__SRBR8_WIDTH                                                    8
#define UART0_SRBR8__SRBR8_MASK                                                     (0xff << UART0_SRBR8__SRBR8_POS)
#define UART0_SRBR8__SRBR8_SET(x)                                                   (((x) & 0xff ) << UART0_SRBR8__SRBR8_POS)
#define UART0_SRBR8__SRBR8_CLEAR                                                    (~UART0_SRBR8__SRBR8_MASK)
#define UART0_SRBR8__SRBR8_RESET                                                    0x0

/* Register STHR8 */
#define UART0_STHR8_OFFSET                                                          0x50
#define UART0_STHR8_SIZE                                                            32
#define UART0_STHR8_RESET                                                           0x0

/* Fields for register STHR8 */

/* Field RSVD_STHR8 definitions */
#define UART0_STHR8__RSVD_STHR8_POS                                                 8
#define UART0_STHR8__RSVD_STHR8_WIDTH                                               24
#define UART0_STHR8__RSVD_STHR8_MASK                                                (0xffffff << UART0_STHR8__RSVD_STHR8_POS)
#define UART0_STHR8__RSVD_STHR8_SET(x)                                              (((x) & 0xffffff ) << UART0_STHR8__RSVD_STHR8_POS)
#define UART0_STHR8__RSVD_STHR8_CLEAR                                               (~UART0_STHR8__RSVD_STHR8_MASK)
#define UART0_STHR8__RSVD_STHR8_RESET                                               0x0

/* Field sthr8 definitions */
#define UART0_STHR8__sthr8_POS                                                      0
#define UART0_STHR8__sthr8_WIDTH                                                    8
#define UART0_STHR8__sthr8_MASK                                                     (0xff << UART0_STHR8__sthr8_POS)
#define UART0_STHR8__sthr8_SET(x)                                                   (((x) & 0xff ) << UART0_STHR8__sthr8_POS)
#define UART0_STHR8__sthr8_CLEAR                                                    (~UART0_STHR8__sthr8_MASK)
#define UART0_STHR8__sthr8_RESET                                                    0x0

/* Register SRBR9 */
#define UART0_SRBR9_OFFSET                                                          0x54
#define UART0_SRBR9_SIZE                                                            32
#define UART0_SRBR9_RESET                                                           0x0

/* Fields for register SRBR9 */

/* Field RSVD_SRBR9 definitions */
#define UART0_SRBR9__RSVD_SRBR9_POS                                                 8
#define UART0_SRBR9__RSVD_SRBR9_WIDTH                                               24
#define UART0_SRBR9__RSVD_SRBR9_MASK                                                (0xffffff << UART0_SRBR9__RSVD_SRBR9_POS)
#define UART0_SRBR9__RSVD_SRBR9_SET(x)                                              (((x) & 0xffffff ) << UART0_SRBR9__RSVD_SRBR9_POS)
#define UART0_SRBR9__RSVD_SRBR9_CLEAR                                               (~UART0_SRBR9__RSVD_SRBR9_MASK)
#define UART0_SRBR9__RSVD_SRBR9_RESET                                               0x0

/* Field SRBR9 definitions */
#define UART0_SRBR9__SRBR9_POS                                                      0
#define UART0_SRBR9__SRBR9_WIDTH                                                    8
#define UART0_SRBR9__SRBR9_MASK                                                     (0xff << UART0_SRBR9__SRBR9_POS)
#define UART0_SRBR9__SRBR9_SET(x)                                                   (((x) & 0xff ) << UART0_SRBR9__SRBR9_POS)
#define UART0_SRBR9__SRBR9_CLEAR                                                    (~UART0_SRBR9__SRBR9_MASK)
#define UART0_SRBR9__SRBR9_RESET                                                    0x0

/* Register STHR9 */
#define UART0_STHR9_OFFSET                                                          0x54
#define UART0_STHR9_SIZE                                                            32
#define UART0_STHR9_RESET                                                           0x0

/* Fields for register STHR9 */

/* Field RSVD_STHR9 definitions */
#define UART0_STHR9__RSVD_STHR9_POS                                                 8
#define UART0_STHR9__RSVD_STHR9_WIDTH                                               24
#define UART0_STHR9__RSVD_STHR9_MASK                                                (0xffffff << UART0_STHR9__RSVD_STHR9_POS)
#define UART0_STHR9__RSVD_STHR9_SET(x)                                              (((x) & 0xffffff ) << UART0_STHR9__RSVD_STHR9_POS)
#define UART0_STHR9__RSVD_STHR9_CLEAR                                               (~UART0_STHR9__RSVD_STHR9_MASK)
#define UART0_STHR9__RSVD_STHR9_RESET                                               0x0

/* Field sthr9 definitions */
#define UART0_STHR9__sthr9_POS                                                      0
#define UART0_STHR9__sthr9_WIDTH                                                    8
#define UART0_STHR9__sthr9_MASK                                                     (0xff << UART0_STHR9__sthr9_POS)
#define UART0_STHR9__sthr9_SET(x)                                                   (((x) & 0xff ) << UART0_STHR9__sthr9_POS)
#define UART0_STHR9__sthr9_CLEAR                                                    (~UART0_STHR9__sthr9_MASK)
#define UART0_STHR9__sthr9_RESET                                                    0x0

/* Register SRBR10 */
#define UART0_SRBR10_OFFSET                                                         0x58
#define UART0_SRBR10_SIZE                                                           32
#define UART0_SRBR10_RESET                                                          0x0

/* Fields for register SRBR10 */

/* Field RSVD_SRBR10 definitions */
#define UART0_SRBR10__RSVD_SRBR10_POS                                               8
#define UART0_SRBR10__RSVD_SRBR10_WIDTH                                             24
#define UART0_SRBR10__RSVD_SRBR10_MASK                                              (0xffffff << UART0_SRBR10__RSVD_SRBR10_POS)
#define UART0_SRBR10__RSVD_SRBR10_SET(x)                                            (((x) & 0xffffff ) << UART0_SRBR10__RSVD_SRBR10_POS)
#define UART0_SRBR10__RSVD_SRBR10_CLEAR                                             (~UART0_SRBR10__RSVD_SRBR10_MASK)
#define UART0_SRBR10__RSVD_SRBR10_RESET                                             0x0

/* Field SRBR10 definitions */
#define UART0_SRBR10__SRBR10_POS                                                    0
#define UART0_SRBR10__SRBR10_WIDTH                                                  8
#define UART0_SRBR10__SRBR10_MASK                                                   (0xff << UART0_SRBR10__SRBR10_POS)
#define UART0_SRBR10__SRBR10_SET(x)                                                 (((x) & 0xff ) << UART0_SRBR10__SRBR10_POS)
#define UART0_SRBR10__SRBR10_CLEAR                                                  (~UART0_SRBR10__SRBR10_MASK)
#define UART0_SRBR10__SRBR10_RESET                                                  0x0

/* Register STHR10 */
#define UART0_STHR10_OFFSET                                                         0x58
#define UART0_STHR10_SIZE                                                           32
#define UART0_STHR10_RESET                                                          0x0

/* Fields for register STHR10 */

/* Field RSVD_STHR10 definitions */
#define UART0_STHR10__RSVD_STHR10_POS                                               8
#define UART0_STHR10__RSVD_STHR10_WIDTH                                             24
#define UART0_STHR10__RSVD_STHR10_MASK                                              (0xffffff << UART0_STHR10__RSVD_STHR10_POS)
#define UART0_STHR10__RSVD_STHR10_SET(x)                                            (((x) & 0xffffff ) << UART0_STHR10__RSVD_STHR10_POS)
#define UART0_STHR10__RSVD_STHR10_CLEAR                                             (~UART0_STHR10__RSVD_STHR10_MASK)
#define UART0_STHR10__RSVD_STHR10_RESET                                             0x0

/* Field sthr10 definitions */
#define UART0_STHR10__sthr10_POS                                                    0
#define UART0_STHR10__sthr10_WIDTH                                                  8
#define UART0_STHR10__sthr10_MASK                                                   (0xff << UART0_STHR10__sthr10_POS)
#define UART0_STHR10__sthr10_SET(x)                                                 (((x) & 0xff ) << UART0_STHR10__sthr10_POS)
#define UART0_STHR10__sthr10_CLEAR                                                  (~UART0_STHR10__sthr10_MASK)
#define UART0_STHR10__sthr10_RESET                                                  0x0

/* Register SRBR11 */
#define UART0_SRBR11_OFFSET                                                         0x5c
#define UART0_SRBR11_SIZE                                                           32
#define UART0_SRBR11_RESET                                                          0x0

/* Fields for register SRBR11 */

/* Field RSVD_SRBR11 definitions */
#define UART0_SRBR11__RSVD_SRBR11_POS                                               8
#define UART0_SRBR11__RSVD_SRBR11_WIDTH                                             24
#define UART0_SRBR11__RSVD_SRBR11_MASK                                              (0xffffff << UART0_SRBR11__RSVD_SRBR11_POS)
#define UART0_SRBR11__RSVD_SRBR11_SET(x)                                            (((x) & 0xffffff ) << UART0_SRBR11__RSVD_SRBR11_POS)
#define UART0_SRBR11__RSVD_SRBR11_CLEAR                                             (~UART0_SRBR11__RSVD_SRBR11_MASK)
#define UART0_SRBR11__RSVD_SRBR11_RESET                                             0x0

/* Field SRBR11 definitions */
#define UART0_SRBR11__SRBR11_POS                                                    0
#define UART0_SRBR11__SRBR11_WIDTH                                                  8
#define UART0_SRBR11__SRBR11_MASK                                                   (0xff << UART0_SRBR11__SRBR11_POS)
#define UART0_SRBR11__SRBR11_SET(x)                                                 (((x) & 0xff ) << UART0_SRBR11__SRBR11_POS)
#define UART0_SRBR11__SRBR11_CLEAR                                                  (~UART0_SRBR11__SRBR11_MASK)
#define UART0_SRBR11__SRBR11_RESET                                                  0x0

/* Register STHR11 */
#define UART0_STHR11_OFFSET                                                         0x5c
#define UART0_STHR11_SIZE                                                           32
#define UART0_STHR11_RESET                                                          0x0

/* Fields for register STHR11 */

/* Field RSVD_STHR11 definitions */
#define UART0_STHR11__RSVD_STHR11_POS                                               8
#define UART0_STHR11__RSVD_STHR11_WIDTH                                             24
#define UART0_STHR11__RSVD_STHR11_MASK                                              (0xffffff << UART0_STHR11__RSVD_STHR11_POS)
#define UART0_STHR11__RSVD_STHR11_SET(x)                                            (((x) & 0xffffff ) << UART0_STHR11__RSVD_STHR11_POS)
#define UART0_STHR11__RSVD_STHR11_CLEAR                                             (~UART0_STHR11__RSVD_STHR11_MASK)
#define UART0_STHR11__RSVD_STHR11_RESET                                             0x0

/* Field sthr11 definitions */
#define UART0_STHR11__sthr11_POS                                                    0
#define UART0_STHR11__sthr11_WIDTH                                                  8
#define UART0_STHR11__sthr11_MASK                                                   (0xff << UART0_STHR11__sthr11_POS)
#define UART0_STHR11__sthr11_SET(x)                                                 (((x) & 0xff ) << UART0_STHR11__sthr11_POS)
#define UART0_STHR11__sthr11_CLEAR                                                  (~UART0_STHR11__sthr11_MASK)
#define UART0_STHR11__sthr11_RESET                                                  0x0

/* Register SRBR12 */
#define UART0_SRBR12_OFFSET                                                         0x60
#define UART0_SRBR12_SIZE                                                           32
#define UART0_SRBR12_RESET                                                          0x0

/* Fields for register SRBR12 */

/* Field RSVD_SRBR12 definitions */
#define UART0_SRBR12__RSVD_SRBR12_POS                                               8
#define UART0_SRBR12__RSVD_SRBR12_WIDTH                                             24
#define UART0_SRBR12__RSVD_SRBR12_MASK                                              (0xffffff << UART0_SRBR12__RSVD_SRBR12_POS)
#define UART0_SRBR12__RSVD_SRBR12_SET(x)                                            (((x) & 0xffffff ) << UART0_SRBR12__RSVD_SRBR12_POS)
#define UART0_SRBR12__RSVD_SRBR12_CLEAR                                             (~UART0_SRBR12__RSVD_SRBR12_MASK)
#define UART0_SRBR12__RSVD_SRBR12_RESET                                             0x0

/* Field SRBR12 definitions */
#define UART0_SRBR12__SRBR12_POS                                                    0
#define UART0_SRBR12__SRBR12_WIDTH                                                  8
#define UART0_SRBR12__SRBR12_MASK                                                   (0xff << UART0_SRBR12__SRBR12_POS)
#define UART0_SRBR12__SRBR12_SET(x)                                                 (((x) & 0xff ) << UART0_SRBR12__SRBR12_POS)
#define UART0_SRBR12__SRBR12_CLEAR                                                  (~UART0_SRBR12__SRBR12_MASK)
#define UART0_SRBR12__SRBR12_RESET                                                  0x0

/* Register STHR12 */
#define UART0_STHR12_OFFSET                                                         0x60
#define UART0_STHR12_SIZE                                                           32
#define UART0_STHR12_RESET                                                          0x0

/* Fields for register STHR12 */

/* Field RSVD_STHR12 definitions */
#define UART0_STHR12__RSVD_STHR12_POS                                               8
#define UART0_STHR12__RSVD_STHR12_WIDTH                                             24
#define UART0_STHR12__RSVD_STHR12_MASK                                              (0xffffff << UART0_STHR12__RSVD_STHR12_POS)
#define UART0_STHR12__RSVD_STHR12_SET(x)                                            (((x) & 0xffffff ) << UART0_STHR12__RSVD_STHR12_POS)
#define UART0_STHR12__RSVD_STHR12_CLEAR                                             (~UART0_STHR12__RSVD_STHR12_MASK)
#define UART0_STHR12__RSVD_STHR12_RESET                                             0x0

/* Field sthr12 definitions */
#define UART0_STHR12__sthr12_POS                                                    0
#define UART0_STHR12__sthr12_WIDTH                                                  8
#define UART0_STHR12__sthr12_MASK                                                   (0xff << UART0_STHR12__sthr12_POS)
#define UART0_STHR12__sthr12_SET(x)                                                 (((x) & 0xff ) << UART0_STHR12__sthr12_POS)
#define UART0_STHR12__sthr12_CLEAR                                                  (~UART0_STHR12__sthr12_MASK)
#define UART0_STHR12__sthr12_RESET                                                  0x0

/* Register SRBR13 */
#define UART0_SRBR13_OFFSET                                                         0x64
#define UART0_SRBR13_SIZE                                                           32
#define UART0_SRBR13_RESET                                                          0x0

/* Fields for register SRBR13 */

/* Field RSVD_SRBR13 definitions */
#define UART0_SRBR13__RSVD_SRBR13_POS                                               8
#define UART0_SRBR13__RSVD_SRBR13_WIDTH                                             24
#define UART0_SRBR13__RSVD_SRBR13_MASK                                              (0xffffff << UART0_SRBR13__RSVD_SRBR13_POS)
#define UART0_SRBR13__RSVD_SRBR13_SET(x)                                            (((x) & 0xffffff ) << UART0_SRBR13__RSVD_SRBR13_POS)
#define UART0_SRBR13__RSVD_SRBR13_CLEAR                                             (~UART0_SRBR13__RSVD_SRBR13_MASK)
#define UART0_SRBR13__RSVD_SRBR13_RESET                                             0x0

/* Field SRBR13 definitions */
#define UART0_SRBR13__SRBR13_POS                                                    0
#define UART0_SRBR13__SRBR13_WIDTH                                                  8
#define UART0_SRBR13__SRBR13_MASK                                                   (0xff << UART0_SRBR13__SRBR13_POS)
#define UART0_SRBR13__SRBR13_SET(x)                                                 (((x) & 0xff ) << UART0_SRBR13__SRBR13_POS)
#define UART0_SRBR13__SRBR13_CLEAR                                                  (~UART0_SRBR13__SRBR13_MASK)
#define UART0_SRBR13__SRBR13_RESET                                                  0x0

/* Register STHR13 */
#define UART0_STHR13_OFFSET                                                         0x64
#define UART0_STHR13_SIZE                                                           32
#define UART0_STHR13_RESET                                                          0x0

/* Fields for register STHR13 */

/* Field RSVD_STHR13 definitions */
#define UART0_STHR13__RSVD_STHR13_POS                                               8
#define UART0_STHR13__RSVD_STHR13_WIDTH                                             24
#define UART0_STHR13__RSVD_STHR13_MASK                                              (0xffffff << UART0_STHR13__RSVD_STHR13_POS)
#define UART0_STHR13__RSVD_STHR13_SET(x)                                            (((x) & 0xffffff ) << UART0_STHR13__RSVD_STHR13_POS)
#define UART0_STHR13__RSVD_STHR13_CLEAR                                             (~UART0_STHR13__RSVD_STHR13_MASK)
#define UART0_STHR13__RSVD_STHR13_RESET                                             0x0

/* Field sthr13 definitions */
#define UART0_STHR13__sthr13_POS                                                    0
#define UART0_STHR13__sthr13_WIDTH                                                  8
#define UART0_STHR13__sthr13_MASK                                                   (0xff << UART0_STHR13__sthr13_POS)
#define UART0_STHR13__sthr13_SET(x)                                                 (((x) & 0xff ) << UART0_STHR13__sthr13_POS)
#define UART0_STHR13__sthr13_CLEAR                                                  (~UART0_STHR13__sthr13_MASK)
#define UART0_STHR13__sthr13_RESET                                                  0x0

/* Register SRBR14 */
#define UART0_SRBR14_OFFSET                                                         0x68
#define UART0_SRBR14_SIZE                                                           32
#define UART0_SRBR14_RESET                                                          0x0

/* Fields for register SRBR14 */

/* Field RSVD_SRBR14 definitions */
#define UART0_SRBR14__RSVD_SRBR14_POS                                               8
#define UART0_SRBR14__RSVD_SRBR14_WIDTH                                             24
#define UART0_SRBR14__RSVD_SRBR14_MASK                                              (0xffffff << UART0_SRBR14__RSVD_SRBR14_POS)
#define UART0_SRBR14__RSVD_SRBR14_SET(x)                                            (((x) & 0xffffff ) << UART0_SRBR14__RSVD_SRBR14_POS)
#define UART0_SRBR14__RSVD_SRBR14_CLEAR                                             (~UART0_SRBR14__RSVD_SRBR14_MASK)
#define UART0_SRBR14__RSVD_SRBR14_RESET                                             0x0

/* Field SRBR14 definitions */
#define UART0_SRBR14__SRBR14_POS                                                    0
#define UART0_SRBR14__SRBR14_WIDTH                                                  8
#define UART0_SRBR14__SRBR14_MASK                                                   (0xff << UART0_SRBR14__SRBR14_POS)
#define UART0_SRBR14__SRBR14_SET(x)                                                 (((x) & 0xff ) << UART0_SRBR14__SRBR14_POS)
#define UART0_SRBR14__SRBR14_CLEAR                                                  (~UART0_SRBR14__SRBR14_MASK)
#define UART0_SRBR14__SRBR14_RESET                                                  0x0

/* Register STHR14 */
#define UART0_STHR14_OFFSET                                                         0x68
#define UART0_STHR14_SIZE                                                           32
#define UART0_STHR14_RESET                                                          0x0

/* Fields for register STHR14 */

/* Field RSVD_STHR14 definitions */
#define UART0_STHR14__RSVD_STHR14_POS                                               8
#define UART0_STHR14__RSVD_STHR14_WIDTH                                             24
#define UART0_STHR14__RSVD_STHR14_MASK                                              (0xffffff << UART0_STHR14__RSVD_STHR14_POS)
#define UART0_STHR14__RSVD_STHR14_SET(x)                                            (((x) & 0xffffff ) << UART0_STHR14__RSVD_STHR14_POS)
#define UART0_STHR14__RSVD_STHR14_CLEAR                                             (~UART0_STHR14__RSVD_STHR14_MASK)
#define UART0_STHR14__RSVD_STHR14_RESET                                             0x0

/* Field sthr14 definitions */
#define UART0_STHR14__sthr14_POS                                                    0
#define UART0_STHR14__sthr14_WIDTH                                                  8
#define UART0_STHR14__sthr14_MASK                                                   (0xff << UART0_STHR14__sthr14_POS)
#define UART0_STHR14__sthr14_SET(x)                                                 (((x) & 0xff ) << UART0_STHR14__sthr14_POS)
#define UART0_STHR14__sthr14_CLEAR                                                  (~UART0_STHR14__sthr14_MASK)
#define UART0_STHR14__sthr14_RESET                                                  0x0

/* Register SRBR15 */
#define UART0_SRBR15_OFFSET                                                         0x6c
#define UART0_SRBR15_SIZE                                                           32
#define UART0_SRBR15_RESET                                                          0x0

/* Fields for register SRBR15 */

/* Field RSVD_SRBR15 definitions */
#define UART0_SRBR15__RSVD_SRBR15_POS                                               8
#define UART0_SRBR15__RSVD_SRBR15_WIDTH                                             24
#define UART0_SRBR15__RSVD_SRBR15_MASK                                              (0xffffff << UART0_SRBR15__RSVD_SRBR15_POS)
#define UART0_SRBR15__RSVD_SRBR15_SET(x)                                            (((x) & 0xffffff ) << UART0_SRBR15__RSVD_SRBR15_POS)
#define UART0_SRBR15__RSVD_SRBR15_CLEAR                                             (~UART0_SRBR15__RSVD_SRBR15_MASK)
#define UART0_SRBR15__RSVD_SRBR15_RESET                                             0x0

/* Field SRBR15 definitions */
#define UART0_SRBR15__SRBR15_POS                                                    0
#define UART0_SRBR15__SRBR15_WIDTH                                                  8
#define UART0_SRBR15__SRBR15_MASK                                                   (0xff << UART0_SRBR15__SRBR15_POS)
#define UART0_SRBR15__SRBR15_SET(x)                                                 (((x) & 0xff ) << UART0_SRBR15__SRBR15_POS)
#define UART0_SRBR15__SRBR15_CLEAR                                                  (~UART0_SRBR15__SRBR15_MASK)
#define UART0_SRBR15__SRBR15_RESET                                                  0x0

/* Register STHR15 */
#define UART0_STHR15_OFFSET                                                         0x6c
#define UART0_STHR15_SIZE                                                           32
#define UART0_STHR15_RESET                                                          0x0

/* Fields for register STHR15 */

/* Field RSVD_STHR15 definitions */
#define UART0_STHR15__RSVD_STHR15_POS                                               8
#define UART0_STHR15__RSVD_STHR15_WIDTH                                             24
#define UART0_STHR15__RSVD_STHR15_MASK                                              (0xffffff << UART0_STHR15__RSVD_STHR15_POS)
#define UART0_STHR15__RSVD_STHR15_SET(x)                                            (((x) & 0xffffff ) << UART0_STHR15__RSVD_STHR15_POS)
#define UART0_STHR15__RSVD_STHR15_CLEAR                                             (~UART0_STHR15__RSVD_STHR15_MASK)
#define UART0_STHR15__RSVD_STHR15_RESET                                             0x0

/* Field STHR15 definitions */
#define UART0_STHR15__STHR15_POS                                                    0
#define UART0_STHR15__STHR15_WIDTH                                                  8
#define UART0_STHR15__STHR15_MASK                                                   (0xff << UART0_STHR15__STHR15_POS)
#define UART0_STHR15__STHR15_SET(x)                                                 (((x) & 0xff ) << UART0_STHR15__STHR15_POS)
#define UART0_STHR15__STHR15_CLEAR                                                  (~UART0_STHR15__STHR15_MASK)
#define UART0_STHR15__STHR15_RESET                                                  0x0

/* Register FAR */
#define UART0_FAR_OFFSET                                                            0x70
#define UART0_FAR_SIZE                                                              32
#define UART0_FAR_RESET                                                             0x0

/* Fields for register FAR */

/* Field RSVD_FAR_31to1 definitions */
#define UART0_FAR__RSVD_FAR_31to1_POS                                               1
#define UART0_FAR__RSVD_FAR_31to1_WIDTH                                             31
#define UART0_FAR__RSVD_FAR_31to1_MASK                                              (0x7fffffff << UART0_FAR__RSVD_FAR_31to1_POS)
#define UART0_FAR__RSVD_FAR_31to1_SET(x)                                            (((x) & 0x7fffffff ) << UART0_FAR__RSVD_FAR_31to1_POS)
#define UART0_FAR__RSVD_FAR_31to1_CLEAR                                             (~UART0_FAR__RSVD_FAR_31to1_MASK)
#define UART0_FAR__RSVD_FAR_31to1_RESET                                             0x0

/* Field FAR definitions */
#define UART0_FAR__FAR_POS                                                          0
#define UART0_FAR__FAR_WIDTH                                                        1
#define UART0_FAR__FAR_MASK                                                         (0x1 << UART0_FAR__FAR_POS)
#define UART0_FAR__FAR_SET(x)                                                       (((x) & 0x1 ) << UART0_FAR__FAR_POS)
#define UART0_FAR__FAR_CLEAR                                                        (~UART0_FAR__FAR_MASK)
#define UART0_FAR__FAR_RESET                                                        0x0

/* Register USR */
#define UART0_USR_OFFSET                                                            0x7c
#define UART0_USR_SIZE                                                              32
#define UART0_USR_RESET                                                             0x6

/* Fields for register USR */

/* Field RSVD_USR_31to5 definitions */
#define UART0_USR__RSVD_USR_31to5_POS                                               5
#define UART0_USR__RSVD_USR_31to5_WIDTH                                             27
#define UART0_USR__RSVD_USR_31to5_MASK                                              (0x7ffffff << UART0_USR__RSVD_USR_31to5_POS)
#define UART0_USR__RSVD_USR_31to5_SET(x)                                            (((x) & 0x7ffffff ) << UART0_USR__RSVD_USR_31to5_POS)
#define UART0_USR__RSVD_USR_31to5_CLEAR                                             (~UART0_USR__RSVD_USR_31to5_MASK)
#define UART0_USR__RSVD_USR_31to5_RESET                                             0x0

/* Field RFF definitions */
#define UART0_USR__RFF_POS                                                          4
#define UART0_USR__RFF_WIDTH                                                        1
#define UART0_USR__RFF_MASK                                                         (0x1 << UART0_USR__RFF_POS)
#define UART0_USR__RFF_SET(x)                                                       (((x) & 0x1 ) << UART0_USR__RFF_POS)
#define UART0_USR__RFF_CLEAR                                                        (~UART0_USR__RFF_MASK)
#define UART0_USR__RFF_RESET                                                        0x0

/* Field RFNE definitions */
#define UART0_USR__RFNE_POS                                                         3
#define UART0_USR__RFNE_WIDTH                                                       1
#define UART0_USR__RFNE_MASK                                                        (0x1 << UART0_USR__RFNE_POS)
#define UART0_USR__RFNE_SET(x)                                                      (((x) & 0x1 ) << UART0_USR__RFNE_POS)
#define UART0_USR__RFNE_CLEAR                                                       (~UART0_USR__RFNE_MASK)
#define UART0_USR__RFNE_RESET                                                       0x0

/* Field TFE definitions */
#define UART0_USR__TFE_POS                                                          2
#define UART0_USR__TFE_WIDTH                                                        1
#define UART0_USR__TFE_MASK                                                         (0x1 << UART0_USR__TFE_POS)
#define UART0_USR__TFE_SET(x)                                                       (((x) & 0x1 ) << UART0_USR__TFE_POS)
#define UART0_USR__TFE_CLEAR                                                        (~UART0_USR__TFE_MASK)
#define UART0_USR__TFE_RESET                                                        0x1

/* Field TFNF definitions */
#define UART0_USR__TFNF_POS                                                         1
#define UART0_USR__TFNF_WIDTH                                                       1
#define UART0_USR__TFNF_MASK                                                        (0x1 << UART0_USR__TFNF_POS)
#define UART0_USR__TFNF_SET(x)                                                      (((x) & 0x1 ) << UART0_USR__TFNF_POS)
#define UART0_USR__TFNF_CLEAR                                                       (~UART0_USR__TFNF_MASK)
#define UART0_USR__TFNF_RESET                                                       0x1

/* Field RSVD_BUSY definitions */
#define UART0_USR__RSVD_BUSY_POS                                                    0
#define UART0_USR__RSVD_BUSY_WIDTH                                                  1
#define UART0_USR__RSVD_BUSY_MASK                                                   (0x1 << UART0_USR__RSVD_BUSY_POS)
#define UART0_USR__RSVD_BUSY_SET(x)                                                 (((x) & 0x1 ) << UART0_USR__RSVD_BUSY_POS)
#define UART0_USR__RSVD_BUSY_CLEAR                                                  (~UART0_USR__RSVD_BUSY_MASK)
#define UART0_USR__RSVD_BUSY_RESET                                                  0x0

/* Register TFL */
#define UART0_TFL_OFFSET                                                            0x80
#define UART0_TFL_SIZE                                                              32
#define UART0_TFL_RESET                                                             0x0

/* Fields for register TFL */

/* Field RSVD_TFL_31toADDR_WIDTH definitions */
#define UART0_TFL__RSVD_TFL_31toADDR_WIDTH_POS                                      7
#define UART0_TFL__RSVD_TFL_31toADDR_WIDTH_WIDTH                                    25
#define UART0_TFL__RSVD_TFL_31toADDR_WIDTH_MASK                                     (0x1ffffff << UART0_TFL__RSVD_TFL_31toADDR_WIDTH_POS)
#define UART0_TFL__RSVD_TFL_31toADDR_WIDTH_SET(x)                                   (((x) & 0x1ffffff ) << UART0_TFL__RSVD_TFL_31toADDR_WIDTH_POS)
#define UART0_TFL__RSVD_TFL_31toADDR_WIDTH_CLEAR                                    (~UART0_TFL__RSVD_TFL_31toADDR_WIDTH_MASK)
#define UART0_TFL__RSVD_TFL_31toADDR_WIDTH_RESET                                    0x0

/* Field tfl definitions */
#define UART0_TFL__tfl_POS                                                          0
#define UART0_TFL__tfl_WIDTH                                                        7
#define UART0_TFL__tfl_MASK                                                         (0x7f << UART0_TFL__tfl_POS)
#define UART0_TFL__tfl_SET(x)                                                       (((x) & 0x7f ) << UART0_TFL__tfl_POS)
#define UART0_TFL__tfl_CLEAR                                                        (~UART0_TFL__tfl_MASK)
#define UART0_TFL__tfl_RESET                                                        0x0

/* Register RFL */
#define UART0_RFL_OFFSET                                                            0x84
#define UART0_RFL_SIZE                                                              32
#define UART0_RFL_RESET                                                             0x0

/* Fields for register RFL */

/* Field RSVD_RFL_31toADDR_WIDTH definitions */
#define UART0_RFL__RSVD_RFL_31toADDR_WIDTH_POS                                      7
#define UART0_RFL__RSVD_RFL_31toADDR_WIDTH_WIDTH                                    25
#define UART0_RFL__RSVD_RFL_31toADDR_WIDTH_MASK                                     (0x1ffffff << UART0_RFL__RSVD_RFL_31toADDR_WIDTH_POS)
#define UART0_RFL__RSVD_RFL_31toADDR_WIDTH_SET(x)                                   (((x) & 0x1ffffff ) << UART0_RFL__RSVD_RFL_31toADDR_WIDTH_POS)
#define UART0_RFL__RSVD_RFL_31toADDR_WIDTH_CLEAR                                    (~UART0_RFL__RSVD_RFL_31toADDR_WIDTH_MASK)
#define UART0_RFL__RSVD_RFL_31toADDR_WIDTH_RESET                                    0x0

/* Field rfl definitions */
#define UART0_RFL__rfl_POS                                                          0
#define UART0_RFL__rfl_WIDTH                                                        7
#define UART0_RFL__rfl_MASK                                                         (0x7f << UART0_RFL__rfl_POS)
#define UART0_RFL__rfl_SET(x)                                                       (((x) & 0x7f ) << UART0_RFL__rfl_POS)
#define UART0_RFL__rfl_CLEAR                                                        (~UART0_RFL__rfl_MASK)
#define UART0_RFL__rfl_RESET                                                        0x0

/* Register SRR */
#define UART0_SRR_OFFSET                                                            0x88
#define UART0_SRR_SIZE                                                              32
#define UART0_SRR_RESET                                                             0x0

/* Fields for register SRR */

/* Field RSVD_SRR_31to3 definitions */
#define UART0_SRR__RSVD_SRR_31to3_POS                                               3
#define UART0_SRR__RSVD_SRR_31to3_WIDTH                                             29
#define UART0_SRR__RSVD_SRR_31to3_MASK                                              (0x1fffffff << UART0_SRR__RSVD_SRR_31to3_POS)
#define UART0_SRR__RSVD_SRR_31to3_SET(x)                                            (((x) & 0x1fffffff ) << UART0_SRR__RSVD_SRR_31to3_POS)
#define UART0_SRR__RSVD_SRR_31to3_CLEAR                                             (~UART0_SRR__RSVD_SRR_31to3_MASK)
#define UART0_SRR__RSVD_SRR_31to3_RESET                                             0x0

/* Field XFR definitions */
#define UART0_SRR__XFR_POS                                                          2
#define UART0_SRR__XFR_WIDTH                                                        1
#define UART0_SRR__XFR_MASK                                                         (0x1 << UART0_SRR__XFR_POS)
#define UART0_SRR__XFR_SET(x)                                                       (((x) & 0x1 ) << UART0_SRR__XFR_POS)
#define UART0_SRR__XFR_CLEAR                                                        (~UART0_SRR__XFR_MASK)
#define UART0_SRR__XFR_RESET                                                        0x0

/* Field RFR definitions */
#define UART0_SRR__RFR_POS                                                          1
#define UART0_SRR__RFR_WIDTH                                                        1
#define UART0_SRR__RFR_MASK                                                         (0x1 << UART0_SRR__RFR_POS)
#define UART0_SRR__RFR_SET(x)                                                       (((x) & 0x1 ) << UART0_SRR__RFR_POS)
#define UART0_SRR__RFR_CLEAR                                                        (~UART0_SRR__RFR_MASK)
#define UART0_SRR__RFR_RESET                                                        0x0

/* Field UR definitions */
#define UART0_SRR__UR_POS                                                           0
#define UART0_SRR__UR_WIDTH                                                         1
#define UART0_SRR__UR_MASK                                                          (0x1 << UART0_SRR__UR_POS)
#define UART0_SRR__UR_SET(x)                                                        (((x) & 0x1 ) << UART0_SRR__UR_POS)
#define UART0_SRR__UR_CLEAR                                                         (~UART0_SRR__UR_MASK)
#define UART0_SRR__UR_RESET                                                         0x0

/* Register SRTS */
#define UART0_SRTS_OFFSET                                                           0x8c
#define UART0_SRTS_SIZE                                                             32
#define UART0_SRTS_RESET                                                            0x0

/* Fields for register SRTS */

/* Field RSVD_SRTS_31to1 definitions */
#define UART0_SRTS__RSVD_SRTS_31to1_POS                                             1
#define UART0_SRTS__RSVD_SRTS_31to1_WIDTH                                           31
#define UART0_SRTS__RSVD_SRTS_31to1_MASK                                            (0x7fffffff << UART0_SRTS__RSVD_SRTS_31to1_POS)
#define UART0_SRTS__RSVD_SRTS_31to1_SET(x)                                          (((x) & 0x7fffffff ) << UART0_SRTS__RSVD_SRTS_31to1_POS)
#define UART0_SRTS__RSVD_SRTS_31to1_CLEAR                                           (~UART0_SRTS__RSVD_SRTS_31to1_MASK)
#define UART0_SRTS__RSVD_SRTS_31to1_RESET                                           0x0

/* Field SRTS definitions */
#define UART0_SRTS__SRTS_POS                                                        0
#define UART0_SRTS__SRTS_WIDTH                                                      1
#define UART0_SRTS__SRTS_MASK                                                       (0x1 << UART0_SRTS__SRTS_POS)
#define UART0_SRTS__SRTS_SET(x)                                                     (((x) & 0x1 ) << UART0_SRTS__SRTS_POS)
#define UART0_SRTS__SRTS_CLEAR                                                      (~UART0_SRTS__SRTS_MASK)
#define UART0_SRTS__SRTS_RESET                                                      0x0

/* Register SBCR */
#define UART0_SBCR_OFFSET                                                           0x90
#define UART0_SBCR_SIZE                                                             32
#define UART0_SBCR_RESET                                                            0x0

/* Fields for register SBCR */

/* Field RSVD_SBCR_31to1 definitions */
#define UART0_SBCR__RSVD_SBCR_31to1_POS                                             1
#define UART0_SBCR__RSVD_SBCR_31to1_WIDTH                                           31
#define UART0_SBCR__RSVD_SBCR_31to1_MASK                                            (0x7fffffff << UART0_SBCR__RSVD_SBCR_31to1_POS)
#define UART0_SBCR__RSVD_SBCR_31to1_SET(x)                                          (((x) & 0x7fffffff ) << UART0_SBCR__RSVD_SBCR_31to1_POS)
#define UART0_SBCR__RSVD_SBCR_31to1_CLEAR                                           (~UART0_SBCR__RSVD_SBCR_31to1_MASK)
#define UART0_SBCR__RSVD_SBCR_31to1_RESET                                           0x0

/* Field SBCB definitions */
#define UART0_SBCR__SBCB_POS                                                        0
#define UART0_SBCR__SBCB_WIDTH                                                      1
#define UART0_SBCR__SBCB_MASK                                                       (0x1 << UART0_SBCR__SBCB_POS)
#define UART0_SBCR__SBCB_SET(x)                                                     (((x) & 0x1 ) << UART0_SBCR__SBCB_POS)
#define UART0_SBCR__SBCB_CLEAR                                                      (~UART0_SBCR__SBCB_MASK)
#define UART0_SBCR__SBCB_RESET                                                      0x0

/* Register SDMAM */
#define UART0_SDMAM_OFFSET                                                          0x94
#define UART0_SDMAM_SIZE                                                            32
#define UART0_SDMAM_RESET                                                           0x0

/* Fields for register SDMAM */

/* Field RSVD_SDMAM_31to1 definitions */
#define UART0_SDMAM__RSVD_SDMAM_31to1_POS                                           1
#define UART0_SDMAM__RSVD_SDMAM_31to1_WIDTH                                         31
#define UART0_SDMAM__RSVD_SDMAM_31to1_MASK                                          (0x7fffffff << UART0_SDMAM__RSVD_SDMAM_31to1_POS)
#define UART0_SDMAM__RSVD_SDMAM_31to1_SET(x)                                        (((x) & 0x7fffffff ) << UART0_SDMAM__RSVD_SDMAM_31to1_POS)
#define UART0_SDMAM__RSVD_SDMAM_31to1_CLEAR                                         (~UART0_SDMAM__RSVD_SDMAM_31to1_MASK)
#define UART0_SDMAM__RSVD_SDMAM_31to1_RESET                                         0x0

/* Field SDMAM definitions */
#define UART0_SDMAM__SDMAM_POS                                                      0
#define UART0_SDMAM__SDMAM_WIDTH                                                    1
#define UART0_SDMAM__SDMAM_MASK                                                     (0x1 << UART0_SDMAM__SDMAM_POS)
#define UART0_SDMAM__SDMAM_SET(x)                                                   (((x) & 0x1 ) << UART0_SDMAM__SDMAM_POS)
#define UART0_SDMAM__SDMAM_CLEAR                                                    (~UART0_SDMAM__SDMAM_MASK)
#define UART0_SDMAM__SDMAM_RESET                                                    0x0

/* Register SFE */
#define UART0_SFE_OFFSET                                                            0x98
#define UART0_SFE_SIZE                                                              32
#define UART0_SFE_RESET                                                             0x0

/* Fields for register SFE */

/* Field RSVD_SFE_31to1 definitions */
#define UART0_SFE__RSVD_SFE_31to1_POS                                               1
#define UART0_SFE__RSVD_SFE_31to1_WIDTH                                             31
#define UART0_SFE__RSVD_SFE_31to1_MASK                                              (0x7fffffff << UART0_SFE__RSVD_SFE_31to1_POS)
#define UART0_SFE__RSVD_SFE_31to1_SET(x)                                            (((x) & 0x7fffffff ) << UART0_SFE__RSVD_SFE_31to1_POS)
#define UART0_SFE__RSVD_SFE_31to1_CLEAR                                             (~UART0_SFE__RSVD_SFE_31to1_MASK)
#define UART0_SFE__RSVD_SFE_31to1_RESET                                             0x0

/* Field SFE definitions */
#define UART0_SFE__SFE_POS                                                          0
#define UART0_SFE__SFE_WIDTH                                                        1
#define UART0_SFE__SFE_MASK                                                         (0x1 << UART0_SFE__SFE_POS)
#define UART0_SFE__SFE_SET(x)                                                       (((x) & 0x1 ) << UART0_SFE__SFE_POS)
#define UART0_SFE__SFE_CLEAR                                                        (~UART0_SFE__SFE_MASK)
#define UART0_SFE__SFE_RESET                                                        0x0

/* Register SRT */
#define UART0_SRT_OFFSET                                                            0x9c
#define UART0_SRT_SIZE                                                              32
#define UART0_SRT_RESET                                                             0x0

/* Fields for register SRT */

/* Field RSVD_SRT_31to2 definitions */
#define UART0_SRT__RSVD_SRT_31to2_POS                                               2
#define UART0_SRT__RSVD_SRT_31to2_WIDTH                                             30
#define UART0_SRT__RSVD_SRT_31to2_MASK                                              (0x3fffffff << UART0_SRT__RSVD_SRT_31to2_POS)
#define UART0_SRT__RSVD_SRT_31to2_SET(x)                                            (((x) & 0x3fffffff ) << UART0_SRT__RSVD_SRT_31to2_POS)
#define UART0_SRT__RSVD_SRT_31to2_CLEAR                                             (~UART0_SRT__RSVD_SRT_31to2_MASK)
#define UART0_SRT__RSVD_SRT_31to2_RESET                                             0x0

/* Field SRT definitions */
#define UART0_SRT__SRT_POS                                                          0
#define UART0_SRT__SRT_WIDTH                                                        2
#define UART0_SRT__SRT_MASK                                                         (0x3 << UART0_SRT__SRT_POS)
#define UART0_SRT__SRT_SET(x)                                                       (((x) & 0x3 ) << UART0_SRT__SRT_POS)
#define UART0_SRT__SRT_CLEAR                                                        (~UART0_SRT__SRT_MASK)
#define UART0_SRT__SRT_RESET                                                        0x0

/* Register STET */
#define UART0_STET_OFFSET                                                           0xa0
#define UART0_STET_SIZE                                                             32
#define UART0_STET_RESET                                                            0x0

/* Fields for register STET */

/* Field RSVD_STET_31to2 definitions */
#define UART0_STET__RSVD_STET_31to2_POS                                             2
#define UART0_STET__RSVD_STET_31to2_WIDTH                                           30
#define UART0_STET__RSVD_STET_31to2_MASK                                            (0x3fffffff << UART0_STET__RSVD_STET_31to2_POS)
#define UART0_STET__RSVD_STET_31to2_SET(x)                                          (((x) & 0x3fffffff ) << UART0_STET__RSVD_STET_31to2_POS)
#define UART0_STET__RSVD_STET_31to2_CLEAR                                           (~UART0_STET__RSVD_STET_31to2_MASK)
#define UART0_STET__RSVD_STET_31to2_RESET                                           0x0

/* Field STET definitions */
#define UART0_STET__STET_POS                                                        0
#define UART0_STET__STET_WIDTH                                                      2
#define UART0_STET__STET_MASK                                                       (0x3 << UART0_STET__STET_POS)
#define UART0_STET__STET_SET(x)                                                     (((x) & 0x3 ) << UART0_STET__STET_POS)
#define UART0_STET__STET_CLEAR                                                      (~UART0_STET__STET_MASK)
#define UART0_STET__STET_RESET                                                      0x0

/* Register HTX */
#define UART0_HTX_OFFSET                                                            0xa4
#define UART0_HTX_SIZE                                                              32
#define UART0_HTX_RESET                                                             0x0

/* Fields for register HTX */

/* Field RSVD_HTX_31to1 definitions */
#define UART0_HTX__RSVD_HTX_31to1_POS                                               1
#define UART0_HTX__RSVD_HTX_31to1_WIDTH                                             31
#define UART0_HTX__RSVD_HTX_31to1_MASK                                              (0x7fffffff << UART0_HTX__RSVD_HTX_31to1_POS)
#define UART0_HTX__RSVD_HTX_31to1_SET(x)                                            (((x) & 0x7fffffff ) << UART0_HTX__RSVD_HTX_31to1_POS)
#define UART0_HTX__RSVD_HTX_31to1_CLEAR                                             (~UART0_HTX__RSVD_HTX_31to1_MASK)
#define UART0_HTX__RSVD_HTX_31to1_RESET                                             0x0

/* Field HTX definitions */
#define UART0_HTX__HTX_POS                                                          0
#define UART0_HTX__HTX_WIDTH                                                        1
#define UART0_HTX__HTX_MASK                                                         (0x1 << UART0_HTX__HTX_POS)
#define UART0_HTX__HTX_SET(x)                                                       (((x) & 0x1 ) << UART0_HTX__HTX_POS)
#define UART0_HTX__HTX_CLEAR                                                        (~UART0_HTX__HTX_MASK)
#define UART0_HTX__HTX_RESET                                                        0x0

/* Register DMASA */
#define UART0_DMASA_OFFSET                                                          0xa8
#define UART0_DMASA_SIZE                                                            32
#define UART0_DMASA_RESET                                                           0x0

/* Fields for register DMASA */

/* Field RSVD_DMASA_31to1 definitions */
#define UART0_DMASA__RSVD_DMASA_31to1_POS                                           1
#define UART0_DMASA__RSVD_DMASA_31to1_WIDTH                                         31
#define UART0_DMASA__RSVD_DMASA_31to1_MASK                                          (0x7fffffff << UART0_DMASA__RSVD_DMASA_31to1_POS)
#define UART0_DMASA__RSVD_DMASA_31to1_SET(x)                                        (((x) & 0x7fffffff ) << UART0_DMASA__RSVD_DMASA_31to1_POS)
#define UART0_DMASA__RSVD_DMASA_31to1_CLEAR                                         (~UART0_DMASA__RSVD_DMASA_31to1_MASK)
#define UART0_DMASA__RSVD_DMASA_31to1_RESET                                         0x0

/* Field DMASA definitions */
#define UART0_DMASA__DMASA_POS                                                      0
#define UART0_DMASA__DMASA_WIDTH                                                    1
#define UART0_DMASA__DMASA_MASK                                                     (0x1 << UART0_DMASA__DMASA_POS)
#define UART0_DMASA__DMASA_SET(x)                                                   (((x) & 0x1 ) << UART0_DMASA__DMASA_POS)
#define UART0_DMASA__DMASA_CLEAR                                                    (~UART0_DMASA__DMASA_MASK)
#define UART0_DMASA__DMASA_RESET                                                    0x0

/* Register DLF */
#define UART0_DLF_OFFSET                                                            0xc0
#define UART0_DLF_SIZE                                                              32
#define UART0_DLF_RESET                                                             0x0

/* Fields for register DLF */

/* Field RSVD_DLF definitions */
#define UART0_DLF__RSVD_DLF_POS                                                     4
#define UART0_DLF__RSVD_DLF_WIDTH                                                   28
#define UART0_DLF__RSVD_DLF_MASK                                                    (0xfffffff << UART0_DLF__RSVD_DLF_POS)
#define UART0_DLF__RSVD_DLF_SET(x)                                                  (((x) & 0xfffffff ) << UART0_DLF__RSVD_DLF_POS)
#define UART0_DLF__RSVD_DLF_CLEAR                                                   (~UART0_DLF__RSVD_DLF_MASK)
#define UART0_DLF__RSVD_DLF_RESET                                                   0x0

/* Field DLF definitions */
#define UART0_DLF__DLF_POS                                                          0
#define UART0_DLF__DLF_WIDTH                                                        4
#define UART0_DLF__DLF_MASK                                                         (0xf << UART0_DLF__DLF_POS)
#define UART0_DLF__DLF_SET(x)                                                       (((x) & 0xf ) << UART0_DLF__DLF_POS)
#define UART0_DLF__DLF_CLEAR                                                        (~UART0_DLF__DLF_MASK)
#define UART0_DLF__DLF_RESET                                                        0x0

/* Register REG_TIMEOUT_RST */
#define UART0_REG_TIMEOUT_RST_OFFSET                                                0xd4
#define UART0_REG_TIMEOUT_RST_SIZE                                                  32
#define UART0_REG_TIMEOUT_RST_RESET                                                 0x8

/* Fields for register REG_TIMEOUT_RST */

/* Field RSVD_REG_TIMEOUT_RST definitions */
#define UART0_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_POS                             4
#define UART0_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_WIDTH                           28
#define UART0_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_MASK                            (0xfffffff << UART0_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_POS)
#define UART0_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_SET(x)                          (((x) & 0xfffffff ) << UART0_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_POS)
#define UART0_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_CLEAR                           (~UART0_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_MASK)
#define UART0_REG_TIMEOUT_RST__RSVD_REG_TIMEOUT_RST_RESET                           0x0

/* Field REG_TIMEOUT_RST definitions */
#define UART0_REG_TIMEOUT_RST__REG_TIMEOUT_RST_POS                                  0
#define UART0_REG_TIMEOUT_RST__REG_TIMEOUT_RST_WIDTH                                4
#define UART0_REG_TIMEOUT_RST__REG_TIMEOUT_RST_MASK                                 (0xf << UART0_REG_TIMEOUT_RST__REG_TIMEOUT_RST_POS)
#define UART0_REG_TIMEOUT_RST__REG_TIMEOUT_RST_SET(x)                               (((x) & 0xf ) << UART0_REG_TIMEOUT_RST__REG_TIMEOUT_RST_POS)
#define UART0_REG_TIMEOUT_RST__REG_TIMEOUT_RST_CLEAR                                (~UART0_REG_TIMEOUT_RST__REG_TIMEOUT_RST_MASK)
#define UART0_REG_TIMEOUT_RST__REG_TIMEOUT_RST_RESET                                0x8

/* Register CPR */
#define UART0_CPR_OFFSET                                                            0xf4
#define UART0_CPR_SIZE                                                              32
#define UART0_CPR_RESET                                                             0x43d32

/* Fields for register CPR */

/* Field RSVD_CPR_31to24 definitions */
#define UART0_CPR__RSVD_CPR_31to24_POS                                              24
#define UART0_CPR__RSVD_CPR_31to24_WIDTH                                            8
#define UART0_CPR__RSVD_CPR_31to24_MASK                                             (0xff << UART0_CPR__RSVD_CPR_31to24_POS)
#define UART0_CPR__RSVD_CPR_31to24_SET(x)                                           (((x) & 0xff ) << UART0_CPR__RSVD_CPR_31to24_POS)
#define UART0_CPR__RSVD_CPR_31to24_CLEAR                                            (~UART0_CPR__RSVD_CPR_31to24_MASK)
#define UART0_CPR__RSVD_CPR_31to24_RESET                                            0x0

/* Field FIFO_MODE definitions */
#define UART0_CPR__FIFO_MODE_POS                                                    16
#define UART0_CPR__FIFO_MODE_WIDTH                                                  8
#define UART0_CPR__FIFO_MODE_MASK                                                   (0xff << UART0_CPR__FIFO_MODE_POS)
#define UART0_CPR__FIFO_MODE_SET(x)                                                 (((x) & 0xff ) << UART0_CPR__FIFO_MODE_POS)
#define UART0_CPR__FIFO_MODE_CLEAR                                                  (~UART0_CPR__FIFO_MODE_MASK)
#define UART0_CPR__FIFO_MODE_RESET                                                  0x4

/* Field RSVD_CPR_15to14 definitions */
#define UART0_CPR__RSVD_CPR_15to14_POS                                              14
#define UART0_CPR__RSVD_CPR_15to14_WIDTH                                            2
#define UART0_CPR__RSVD_CPR_15to14_MASK                                             (0x3 << UART0_CPR__RSVD_CPR_15to14_POS)
#define UART0_CPR__RSVD_CPR_15to14_SET(x)                                           (((x) & 0x3 ) << UART0_CPR__RSVD_CPR_15to14_POS)
#define UART0_CPR__RSVD_CPR_15to14_CLEAR                                            (~UART0_CPR__RSVD_CPR_15to14_MASK)
#define UART0_CPR__RSVD_CPR_15to14_RESET                                            0x0

/* Field DMA_EXTRA definitions */
#define UART0_CPR__DMA_EXTRA_POS                                                    13
#define UART0_CPR__DMA_EXTRA_WIDTH                                                  1
#define UART0_CPR__DMA_EXTRA_MASK                                                   (0x1 << UART0_CPR__DMA_EXTRA_POS)
#define UART0_CPR__DMA_EXTRA_SET(x)                                                 (((x) & 0x1 ) << UART0_CPR__DMA_EXTRA_POS)
#define UART0_CPR__DMA_EXTRA_CLEAR                                                  (~UART0_CPR__DMA_EXTRA_MASK)
#define UART0_CPR__DMA_EXTRA_RESET                                                  0x1

/* Field UART_ADD_ENCODED_PARAMS definitions */
#define UART0_CPR__UART_ADD_ENCODED_PARAMS_POS                                      12
#define UART0_CPR__UART_ADD_ENCODED_PARAMS_WIDTH                                    1
#define UART0_CPR__UART_ADD_ENCODED_PARAMS_MASK                                     (0x1 << UART0_CPR__UART_ADD_ENCODED_PARAMS_POS)
#define UART0_CPR__UART_ADD_ENCODED_PARAMS_SET(x)                                   (((x) & 0x1 ) << UART0_CPR__UART_ADD_ENCODED_PARAMS_POS)
#define UART0_CPR__UART_ADD_ENCODED_PARAMS_CLEAR                                    (~UART0_CPR__UART_ADD_ENCODED_PARAMS_MASK)
#define UART0_CPR__UART_ADD_ENCODED_PARAMS_RESET                                    0x1

/* Field SHADOW definitions */
#define UART0_CPR__SHADOW_POS                                                       11
#define UART0_CPR__SHADOW_WIDTH                                                     1
#define UART0_CPR__SHADOW_MASK                                                      (0x1 << UART0_CPR__SHADOW_POS)
#define UART0_CPR__SHADOW_SET(x)                                                    (((x) & 0x1 ) << UART0_CPR__SHADOW_POS)
#define UART0_CPR__SHADOW_CLEAR                                                     (~UART0_CPR__SHADOW_MASK)
#define UART0_CPR__SHADOW_RESET                                                     0x1

/* Field FIFO_STAT definitions */
#define UART0_CPR__FIFO_STAT_POS                                                    10
#define UART0_CPR__FIFO_STAT_WIDTH                                                  1
#define UART0_CPR__FIFO_STAT_MASK                                                   (0x1 << UART0_CPR__FIFO_STAT_POS)
#define UART0_CPR__FIFO_STAT_SET(x)                                                 (((x) & 0x1 ) << UART0_CPR__FIFO_STAT_POS)
#define UART0_CPR__FIFO_STAT_CLEAR                                                  (~UART0_CPR__FIFO_STAT_MASK)
#define UART0_CPR__FIFO_STAT_RESET                                                  0x1

/* Field FIFO_ACCESS definitions */
#define UART0_CPR__FIFO_ACCESS_POS                                                  9
#define UART0_CPR__FIFO_ACCESS_WIDTH                                                1
#define UART0_CPR__FIFO_ACCESS_MASK                                                 (0x1 << UART0_CPR__FIFO_ACCESS_POS)
#define UART0_CPR__FIFO_ACCESS_SET(x)                                               (((x) & 0x1 ) << UART0_CPR__FIFO_ACCESS_POS)
#define UART0_CPR__FIFO_ACCESS_CLEAR                                                (~UART0_CPR__FIFO_ACCESS_MASK)
#define UART0_CPR__FIFO_ACCESS_RESET                                                0x0

/* Field ADDITIONAL_FEAT definitions */
#define UART0_CPR__ADDITIONAL_FEAT_POS                                              8
#define UART0_CPR__ADDITIONAL_FEAT_WIDTH                                            1
#define UART0_CPR__ADDITIONAL_FEAT_MASK                                             (0x1 << UART0_CPR__ADDITIONAL_FEAT_POS)
#define UART0_CPR__ADDITIONAL_FEAT_SET(x)                                           (((x) & 0x1 ) << UART0_CPR__ADDITIONAL_FEAT_POS)
#define UART0_CPR__ADDITIONAL_FEAT_CLEAR                                            (~UART0_CPR__ADDITIONAL_FEAT_MASK)
#define UART0_CPR__ADDITIONAL_FEAT_RESET                                            0x1

/* Field SIR_LP_MODE definitions */
#define UART0_CPR__SIR_LP_MODE_POS                                                  7
#define UART0_CPR__SIR_LP_MODE_WIDTH                                                1
#define UART0_CPR__SIR_LP_MODE_MASK                                                 (0x1 << UART0_CPR__SIR_LP_MODE_POS)
#define UART0_CPR__SIR_LP_MODE_SET(x)                                               (((x) & 0x1 ) << UART0_CPR__SIR_LP_MODE_POS)
#define UART0_CPR__SIR_LP_MODE_CLEAR                                                (~UART0_CPR__SIR_LP_MODE_MASK)
#define UART0_CPR__SIR_LP_MODE_RESET                                                0x0

/* Field SIR_MODE definitions */
#define UART0_CPR__SIR_MODE_POS                                                     6
#define UART0_CPR__SIR_MODE_WIDTH                                                   1
#define UART0_CPR__SIR_MODE_MASK                                                    (0x1 << UART0_CPR__SIR_MODE_POS)
#define UART0_CPR__SIR_MODE_SET(x)                                                  (((x) & 0x1 ) << UART0_CPR__SIR_MODE_POS)
#define UART0_CPR__SIR_MODE_CLEAR                                                   (~UART0_CPR__SIR_MODE_MASK)
#define UART0_CPR__SIR_MODE_RESET                                                   0x0

/* Field THRE_MODE definitions */
#define UART0_CPR__THRE_MODE_POS                                                    5
#define UART0_CPR__THRE_MODE_WIDTH                                                  1
#define UART0_CPR__THRE_MODE_MASK                                                   (0x1 << UART0_CPR__THRE_MODE_POS)
#define UART0_CPR__THRE_MODE_SET(x)                                                 (((x) & 0x1 ) << UART0_CPR__THRE_MODE_POS)
#define UART0_CPR__THRE_MODE_CLEAR                                                  (~UART0_CPR__THRE_MODE_MASK)
#define UART0_CPR__THRE_MODE_RESET                                                  0x1

/* Field AFCE_MODE definitions */
#define UART0_CPR__AFCE_MODE_POS                                                    4
#define UART0_CPR__AFCE_MODE_WIDTH                                                  1
#define UART0_CPR__AFCE_MODE_MASK                                                   (0x1 << UART0_CPR__AFCE_MODE_POS)
#define UART0_CPR__AFCE_MODE_SET(x)                                                 (((x) & 0x1 ) << UART0_CPR__AFCE_MODE_POS)
#define UART0_CPR__AFCE_MODE_CLEAR                                                  (~UART0_CPR__AFCE_MODE_MASK)
#define UART0_CPR__AFCE_MODE_RESET                                                  0x1

/* Field RSVD_CPR_3to2 definitions */
#define UART0_CPR__RSVD_CPR_3to2_POS                                                2
#define UART0_CPR__RSVD_CPR_3to2_WIDTH                                              2
#define UART0_CPR__RSVD_CPR_3to2_MASK                                               (0x3 << UART0_CPR__RSVD_CPR_3to2_POS)
#define UART0_CPR__RSVD_CPR_3to2_SET(x)                                             (((x) & 0x3 ) << UART0_CPR__RSVD_CPR_3to2_POS)
#define UART0_CPR__RSVD_CPR_3to2_CLEAR                                              (~UART0_CPR__RSVD_CPR_3to2_MASK)
#define UART0_CPR__RSVD_CPR_3to2_RESET                                              0x0

/* Field APB_DATA_WIDTH definitions */
#define UART0_CPR__APB_DATA_WIDTH_POS                                               0
#define UART0_CPR__APB_DATA_WIDTH_WIDTH                                             2
#define UART0_CPR__APB_DATA_WIDTH_MASK                                              (0x3 << UART0_CPR__APB_DATA_WIDTH_POS)
#define UART0_CPR__APB_DATA_WIDTH_SET(x)                                            (((x) & 0x3 ) << UART0_CPR__APB_DATA_WIDTH_POS)
#define UART0_CPR__APB_DATA_WIDTH_CLEAR                                             (~UART0_CPR__APB_DATA_WIDTH_MASK)
#define UART0_CPR__APB_DATA_WIDTH_RESET                                             0x2

/* Register UCV */
#define UART0_UCV_OFFSET                                                            0xf8
#define UART0_UCV_SIZE                                                              32
#define UART0_UCV_RESET                                                             0x3430332a

/* Fields for register UCV */

/* Field UART_Component_Version definitions */
#define UART0_UCV__UART_Component_Version_POS                                       0
#define UART0_UCV__UART_Component_Version_WIDTH                                     32
#define UART0_UCV__UART_Component_Version_MASK                                      (0xffffffff << UART0_UCV__UART_Component_Version_POS)
#define UART0_UCV__UART_Component_Version_SET(x)                                    (((x) & 0xffffffff ) << UART0_UCV__UART_Component_Version_POS)
#define UART0_UCV__UART_Component_Version_CLEAR                                     (~UART0_UCV__UART_Component_Version_MASK)
#define UART0_UCV__UART_Component_Version_RESET                                     0x3430332a

/* Register CTR */
#define UART0_CTR_OFFSET                                                            0xfc
#define UART0_CTR_SIZE                                                              32
#define UART0_CTR_RESET                                                             0x44570110

/* Fields for register CTR */

/* Field Peripheral_ID definitions */
#define UART0_CTR__Peripheral_ID_POS                                                0
#define UART0_CTR__Peripheral_ID_WIDTH                                              32
#define UART0_CTR__Peripheral_ID_MASK                                               (0xffffffff << UART0_CTR__Peripheral_ID_POS)
#define UART0_CTR__Peripheral_ID_SET(x)                                             (((x) & 0xffffffff ) << UART0_CTR__Peripheral_ID_POS)
#define UART0_CTR__Peripheral_ID_CLEAR                                              (~UART0_CTR__Peripheral_ID_MASK)
#define UART0_CTR__Peripheral_ID_RESET                                              0x44570110


#ifdef __cplusplus
}
#endif

#endif // _UART0_REGISTERS_H_
