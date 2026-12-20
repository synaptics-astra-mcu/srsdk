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

#ifndef _CSI2_DEV_INT_REGISTERS_H_
#define _CSI2_DEV_INT_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define CSI2_DEV_INT_S_BASE_ADDRESS                                                 MEMMAP_CSI2_DEV_BASE_ADDRESS
#define CSI2_DEV_INT_S_END_ADDRESS                                                  MEMMAP_CSI2_DEV_END_ADDRESS

#define CSI2_DEV_INT_NS_BASE_ADDRESS                                                MEMMAP_CSI2_DEV_NS_BASE_ADDRESS
#define CSI2_DEV_INT_NS_END_ADDRESS                                                 MEMMAP_CSI2_DEV_NS_END_ADDRESS

#define CSI2_DEV_INT_BASE_ADDRESS                                                   CSI2_DEV_INT_S_BASE_ADDRESS
#define CSI2_DEV_INT_END_ADDRESS                                                    CSI2_DEV_INT_S_END_ADDRESS

/* Register INT_ST_MAIN */
#define CSI2_DEV_INT_ST_MAIN_OFFSET                                                 0x100
#define CSI2_DEV_INT_ST_MAIN_SIZE                                                   32
#define CSI2_DEV_INT_ST_MAIN_RESET                                                  0x0

/* Fields for register INT_ST_MAIN */

/* Field reserved_31_6 definitions */
#define CSI2_DEV_INT_ST_MAIN__reserved_31_6_POS                                     6
#define CSI2_DEV_INT_ST_MAIN__reserved_31_6_WIDTH                                   26
#define CSI2_DEV_INT_ST_MAIN__reserved_31_6_MASK                                    (0x3ffffff << CSI2_DEV_INT_ST_MAIN__reserved_31_6_POS)
#define CSI2_DEV_INT_ST_MAIN__reserved_31_6_SET(x)                                  (((x) & 0x3ffffff ) << CSI2_DEV_INT_ST_MAIN__reserved_31_6_POS)
#define CSI2_DEV_INT_ST_MAIN__reserved_31_6_CLEAR                                   (~CSI2_DEV_INT_ST_MAIN__reserved_31_6_MASK)
#define CSI2_DEV_INT_ST_MAIN__reserved_31_6_RESET                                   0x0

/* Field reserved_5 definitions */
#define CSI2_DEV_INT_ST_MAIN__reserved_5_POS                                        5
#define CSI2_DEV_INT_ST_MAIN__reserved_5_WIDTH                                      1
#define CSI2_DEV_INT_ST_MAIN__reserved_5_MASK                                       (0x1 << CSI2_DEV_INT_ST_MAIN__reserved_5_POS)
#define CSI2_DEV_INT_ST_MAIN__reserved_5_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_INT_ST_MAIN__reserved_5_POS)
#define CSI2_DEV_INT_ST_MAIN__reserved_5_CLEAR                                      (~CSI2_DEV_INT_ST_MAIN__reserved_5_MASK)
#define CSI2_DEV_INT_ST_MAIN__reserved_5_RESET                                      0x0

/* Field int_st_mt_ipi definitions */
#define CSI2_DEV_INT_ST_MAIN__int_st_mt_ipi_POS                                     4
#define CSI2_DEV_INT_ST_MAIN__int_st_mt_ipi_WIDTH                                   1
#define CSI2_DEV_INT_ST_MAIN__int_st_mt_ipi_MASK                                    (0x1 << CSI2_DEV_INT_ST_MAIN__int_st_mt_ipi_POS)
#define CSI2_DEV_INT_ST_MAIN__int_st_mt_ipi_SET(x)                                  (((x) & 0x1 ) << CSI2_DEV_INT_ST_MAIN__int_st_mt_ipi_POS)
#define CSI2_DEV_INT_ST_MAIN__int_st_mt_ipi_CLEAR                                   (~CSI2_DEV_INT_ST_MAIN__int_st_mt_ipi_MASK)
#define CSI2_DEV_INT_ST_MAIN__int_st_mt_ipi_RESET                                   0x0

/* Field int_st_phy definitions */
#define CSI2_DEV_INT_ST_MAIN__int_st_phy_POS                                        3
#define CSI2_DEV_INT_ST_MAIN__int_st_phy_WIDTH                                      1
#define CSI2_DEV_INT_ST_MAIN__int_st_phy_MASK                                       (0x1 << CSI2_DEV_INT_ST_MAIN__int_st_phy_POS)
#define CSI2_DEV_INT_ST_MAIN__int_st_phy_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_INT_ST_MAIN__int_st_phy_POS)
#define CSI2_DEV_INT_ST_MAIN__int_st_phy_CLEAR                                      (~CSI2_DEV_INT_ST_MAIN__int_st_phy_MASK)
#define CSI2_DEV_INT_ST_MAIN__int_st_phy_RESET                                      0x0

/* Field int_st_ipi definitions */
#define CSI2_DEV_INT_ST_MAIN__int_st_ipi_POS                                        2
#define CSI2_DEV_INT_ST_MAIN__int_st_ipi_WIDTH                                      1
#define CSI2_DEV_INT_ST_MAIN__int_st_ipi_MASK                                       (0x1 << CSI2_DEV_INT_ST_MAIN__int_st_ipi_POS)
#define CSI2_DEV_INT_ST_MAIN__int_st_ipi_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_INT_ST_MAIN__int_st_ipi_POS)
#define CSI2_DEV_INT_ST_MAIN__int_st_ipi_CLEAR                                      (~CSI2_DEV_INT_ST_MAIN__int_st_ipi_MASK)
#define CSI2_DEV_INT_ST_MAIN__int_st_ipi_RESET                                      0x0

/* Field reserved_1 definitions */
#define CSI2_DEV_INT_ST_MAIN__reserved_1_POS                                        1
#define CSI2_DEV_INT_ST_MAIN__reserved_1_WIDTH                                      1
#define CSI2_DEV_INT_ST_MAIN__reserved_1_MASK                                       (0x1 << CSI2_DEV_INT_ST_MAIN__reserved_1_POS)
#define CSI2_DEV_INT_ST_MAIN__reserved_1_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_INT_ST_MAIN__reserved_1_POS)
#define CSI2_DEV_INT_ST_MAIN__reserved_1_CLEAR                                      (~CSI2_DEV_INT_ST_MAIN__reserved_1_MASK)
#define CSI2_DEV_INT_ST_MAIN__reserved_1_RESET                                      0x0

/* Field int_st_vpg definitions */
#define CSI2_DEV_INT_ST_MAIN__int_st_vpg_POS                                        0
#define CSI2_DEV_INT_ST_MAIN__int_st_vpg_WIDTH                                      1
#define CSI2_DEV_INT_ST_MAIN__int_st_vpg_MASK                                       (0x1 << CSI2_DEV_INT_ST_MAIN__int_st_vpg_POS)
#define CSI2_DEV_INT_ST_MAIN__int_st_vpg_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_INT_ST_MAIN__int_st_vpg_POS)
#define CSI2_DEV_INT_ST_MAIN__int_st_vpg_CLEAR                                      (~CSI2_DEV_INT_ST_MAIN__int_st_vpg_MASK)
#define CSI2_DEV_INT_ST_MAIN__int_st_vpg_RESET                                      0x0

/* Register INT_ST_VPG */
#define CSI2_DEV_INT_ST_VPG_OFFSET                                                  0x104
#define CSI2_DEV_INT_ST_VPG_SIZE                                                    32
#define CSI2_DEV_INT_ST_VPG_RESET                                                   0x0

/* Fields for register INT_ST_VPG */

/* Field reserved_31_1 definitions */
#define CSI2_DEV_INT_ST_VPG__reserved_31_1_POS                                      1
#define CSI2_DEV_INT_ST_VPG__reserved_31_1_WIDTH                                    31
#define CSI2_DEV_INT_ST_VPG__reserved_31_1_MASK                                     (0x7fffffff << CSI2_DEV_INT_ST_VPG__reserved_31_1_POS)
#define CSI2_DEV_INT_ST_VPG__reserved_31_1_SET(x)                                   (((x) & 0x7fffffff ) << CSI2_DEV_INT_ST_VPG__reserved_31_1_POS)
#define CSI2_DEV_INT_ST_VPG__reserved_31_1_CLEAR                                    (~CSI2_DEV_INT_ST_VPG__reserved_31_1_MASK)
#define CSI2_DEV_INT_ST_VPG__reserved_31_1_RESET                                    0x0

/* Field vpg_pkt_lost definitions */
#define CSI2_DEV_INT_ST_VPG__vpg_pkt_lost_POS                                       0
#define CSI2_DEV_INT_ST_VPG__vpg_pkt_lost_WIDTH                                     1
#define CSI2_DEV_INT_ST_VPG__vpg_pkt_lost_MASK                                      (0x1 << CSI2_DEV_INT_ST_VPG__vpg_pkt_lost_POS)
#define CSI2_DEV_INT_ST_VPG__vpg_pkt_lost_SET(x)                                    (((x) & 0x1 ) << CSI2_DEV_INT_ST_VPG__vpg_pkt_lost_POS)
#define CSI2_DEV_INT_ST_VPG__vpg_pkt_lost_CLEAR                                     (~CSI2_DEV_INT_ST_VPG__vpg_pkt_lost_MASK)
#define CSI2_DEV_INT_ST_VPG__vpg_pkt_lost_RESET                                     0x0

/* Register INT_ST_IPI */
#define CSI2_DEV_INT_ST_IPI_OFFSET                                                  0x10c
#define CSI2_DEV_INT_ST_IPI_SIZE                                                    32
#define CSI2_DEV_INT_ST_IPI_RESET                                                   0x0

/* Fields for register INT_ST_IPI */

/* Field reserved_31_28 definitions */
#define CSI2_DEV_INT_ST_IPI__reserved_31_28_POS                                     28
#define CSI2_DEV_INT_ST_IPI__reserved_31_28_WIDTH                                   4
#define CSI2_DEV_INT_ST_IPI__reserved_31_28_MASK                                    (0xf << CSI2_DEV_INT_ST_IPI__reserved_31_28_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_31_28_SET(x)                                  (((x) & 0xf ) << CSI2_DEV_INT_ST_IPI__reserved_31_28_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_31_28_CLEAR                                   (~CSI2_DEV_INT_ST_IPI__reserved_31_28_MASK)
#define CSI2_DEV_INT_ST_IPI__reserved_31_28_RESET                                   0x0

/* Field reserved_27 definitions */
#define CSI2_DEV_INT_ST_IPI__reserved_27_POS                                        27
#define CSI2_DEV_INT_ST_IPI__reserved_27_WIDTH                                      1
#define CSI2_DEV_INT_ST_IPI__reserved_27_MASK                                       (0x1 << CSI2_DEV_INT_ST_IPI__reserved_27_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_27_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__reserved_27_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_27_CLEAR                                      (~CSI2_DEV_INT_ST_IPI__reserved_27_MASK)
#define CSI2_DEV_INT_ST_IPI__reserved_27_RESET                                      0x0

/* Field reserved_26 definitions */
#define CSI2_DEV_INT_ST_IPI__reserved_26_POS                                        26
#define CSI2_DEV_INT_ST_IPI__reserved_26_WIDTH                                      1
#define CSI2_DEV_INT_ST_IPI__reserved_26_MASK                                       (0x1 << CSI2_DEV_INT_ST_IPI__reserved_26_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_26_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__reserved_26_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_26_CLEAR                                      (~CSI2_DEV_INT_ST_IPI__reserved_26_MASK)
#define CSI2_DEV_INT_ST_IPI__reserved_26_RESET                                      0x0

/* Field reserved_25 definitions */
#define CSI2_DEV_INT_ST_IPI__reserved_25_POS                                        25
#define CSI2_DEV_INT_ST_IPI__reserved_25_WIDTH                                      1
#define CSI2_DEV_INT_ST_IPI__reserved_25_MASK                                       (0x1 << CSI2_DEV_INT_ST_IPI__reserved_25_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_25_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__reserved_25_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_25_CLEAR                                      (~CSI2_DEV_INT_ST_IPI__reserved_25_MASK)
#define CSI2_DEV_INT_ST_IPI__reserved_25_RESET                                      0x0

/* Field reserved_24 definitions */
#define CSI2_DEV_INT_ST_IPI__reserved_24_POS                                        24
#define CSI2_DEV_INT_ST_IPI__reserved_24_WIDTH                                      1
#define CSI2_DEV_INT_ST_IPI__reserved_24_MASK                                       (0x1 << CSI2_DEV_INT_ST_IPI__reserved_24_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_24_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__reserved_24_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_24_CLEAR                                      (~CSI2_DEV_INT_ST_IPI__reserved_24_MASK)
#define CSI2_DEV_INT_ST_IPI__reserved_24_RESET                                      0x0

/* Field reserved_23_20 definitions */
#define CSI2_DEV_INT_ST_IPI__reserved_23_20_POS                                     20
#define CSI2_DEV_INT_ST_IPI__reserved_23_20_WIDTH                                   4
#define CSI2_DEV_INT_ST_IPI__reserved_23_20_MASK                                    (0xf << CSI2_DEV_INT_ST_IPI__reserved_23_20_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_23_20_SET(x)                                  (((x) & 0xf ) << CSI2_DEV_INT_ST_IPI__reserved_23_20_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_23_20_CLEAR                                   (~CSI2_DEV_INT_ST_IPI__reserved_23_20_MASK)
#define CSI2_DEV_INT_ST_IPI__reserved_23_20_RESET                                   0x0

/* Field ipi3_fifo_underflow definitions */
#define CSI2_DEV_INT_ST_IPI__ipi3_fifo_underflow_POS                                19
#define CSI2_DEV_INT_ST_IPI__ipi3_fifo_underflow_WIDTH                              1
#define CSI2_DEV_INT_ST_IPI__ipi3_fifo_underflow_MASK                               (0x1 << CSI2_DEV_INT_ST_IPI__ipi3_fifo_underflow_POS)
#define CSI2_DEV_INT_ST_IPI__ipi3_fifo_underflow_SET(x)                             (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__ipi3_fifo_underflow_POS)
#define CSI2_DEV_INT_ST_IPI__ipi3_fifo_underflow_CLEAR                              (~CSI2_DEV_INT_ST_IPI__ipi3_fifo_underflow_MASK)
#define CSI2_DEV_INT_ST_IPI__ipi3_fifo_underflow_RESET                              0x0

/* Field ipi3_errline definitions */
#define CSI2_DEV_INT_ST_IPI__ipi3_errline_POS                                       18
#define CSI2_DEV_INT_ST_IPI__ipi3_errline_WIDTH                                     1
#define CSI2_DEV_INT_ST_IPI__ipi3_errline_MASK                                      (0x1 << CSI2_DEV_INT_ST_IPI__ipi3_errline_POS)
#define CSI2_DEV_INT_ST_IPI__ipi3_errline_SET(x)                                    (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__ipi3_errline_POS)
#define CSI2_DEV_INT_ST_IPI__ipi3_errline_CLEAR                                     (~CSI2_DEV_INT_ST_IPI__ipi3_errline_MASK)
#define CSI2_DEV_INT_ST_IPI__ipi3_errline_RESET                                     0x0

/* Field ipi3_fifo_overflow definitions */
#define CSI2_DEV_INT_ST_IPI__ipi3_fifo_overflow_POS                                 17
#define CSI2_DEV_INT_ST_IPI__ipi3_fifo_overflow_WIDTH                               1
#define CSI2_DEV_INT_ST_IPI__ipi3_fifo_overflow_MASK                                (0x1 << CSI2_DEV_INT_ST_IPI__ipi3_fifo_overflow_POS)
#define CSI2_DEV_INT_ST_IPI__ipi3_fifo_overflow_SET(x)                              (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__ipi3_fifo_overflow_POS)
#define CSI2_DEV_INT_ST_IPI__ipi3_fifo_overflow_CLEAR                               (~CSI2_DEV_INT_ST_IPI__ipi3_fifo_overflow_MASK)
#define CSI2_DEV_INT_ST_IPI__ipi3_fifo_overflow_RESET                               0x0

/* Field ipi3_errpixel definitions */
#define CSI2_DEV_INT_ST_IPI__ipi3_errpixel_POS                                      16
#define CSI2_DEV_INT_ST_IPI__ipi3_errpixel_WIDTH                                    1
#define CSI2_DEV_INT_ST_IPI__ipi3_errpixel_MASK                                     (0x1 << CSI2_DEV_INT_ST_IPI__ipi3_errpixel_POS)
#define CSI2_DEV_INT_ST_IPI__ipi3_errpixel_SET(x)                                   (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__ipi3_errpixel_POS)
#define CSI2_DEV_INT_ST_IPI__ipi3_errpixel_CLEAR                                    (~CSI2_DEV_INT_ST_IPI__ipi3_errpixel_MASK)
#define CSI2_DEV_INT_ST_IPI__ipi3_errpixel_RESET                                    0x0

/* Field reserved_15_12 definitions */
#define CSI2_DEV_INT_ST_IPI__reserved_15_12_POS                                     12
#define CSI2_DEV_INT_ST_IPI__reserved_15_12_WIDTH                                   4
#define CSI2_DEV_INT_ST_IPI__reserved_15_12_MASK                                    (0xf << CSI2_DEV_INT_ST_IPI__reserved_15_12_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_15_12_SET(x)                                  (((x) & 0xf ) << CSI2_DEV_INT_ST_IPI__reserved_15_12_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_15_12_CLEAR                                   (~CSI2_DEV_INT_ST_IPI__reserved_15_12_MASK)
#define CSI2_DEV_INT_ST_IPI__reserved_15_12_RESET                                   0x0

/* Field ipi2_fifo_underflow definitions */
#define CSI2_DEV_INT_ST_IPI__ipi2_fifo_underflow_POS                                11
#define CSI2_DEV_INT_ST_IPI__ipi2_fifo_underflow_WIDTH                              1
#define CSI2_DEV_INT_ST_IPI__ipi2_fifo_underflow_MASK                               (0x1 << CSI2_DEV_INT_ST_IPI__ipi2_fifo_underflow_POS)
#define CSI2_DEV_INT_ST_IPI__ipi2_fifo_underflow_SET(x)                             (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__ipi2_fifo_underflow_POS)
#define CSI2_DEV_INT_ST_IPI__ipi2_fifo_underflow_CLEAR                              (~CSI2_DEV_INT_ST_IPI__ipi2_fifo_underflow_MASK)
#define CSI2_DEV_INT_ST_IPI__ipi2_fifo_underflow_RESET                              0x0

/* Field ipi2_errline definitions */
#define CSI2_DEV_INT_ST_IPI__ipi2_errline_POS                                       10
#define CSI2_DEV_INT_ST_IPI__ipi2_errline_WIDTH                                     1
#define CSI2_DEV_INT_ST_IPI__ipi2_errline_MASK                                      (0x1 << CSI2_DEV_INT_ST_IPI__ipi2_errline_POS)
#define CSI2_DEV_INT_ST_IPI__ipi2_errline_SET(x)                                    (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__ipi2_errline_POS)
#define CSI2_DEV_INT_ST_IPI__ipi2_errline_CLEAR                                     (~CSI2_DEV_INT_ST_IPI__ipi2_errline_MASK)
#define CSI2_DEV_INT_ST_IPI__ipi2_errline_RESET                                     0x0

/* Field ipi2_fifo_overflow definitions */
#define CSI2_DEV_INT_ST_IPI__ipi2_fifo_overflow_POS                                 9
#define CSI2_DEV_INT_ST_IPI__ipi2_fifo_overflow_WIDTH                               1
#define CSI2_DEV_INT_ST_IPI__ipi2_fifo_overflow_MASK                                (0x1 << CSI2_DEV_INT_ST_IPI__ipi2_fifo_overflow_POS)
#define CSI2_DEV_INT_ST_IPI__ipi2_fifo_overflow_SET(x)                              (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__ipi2_fifo_overflow_POS)
#define CSI2_DEV_INT_ST_IPI__ipi2_fifo_overflow_CLEAR                               (~CSI2_DEV_INT_ST_IPI__ipi2_fifo_overflow_MASK)
#define CSI2_DEV_INT_ST_IPI__ipi2_fifo_overflow_RESET                               0x0

/* Field ipi2_errpixel definitions */
#define CSI2_DEV_INT_ST_IPI__ipi2_errpixel_POS                                      8
#define CSI2_DEV_INT_ST_IPI__ipi2_errpixel_WIDTH                                    1
#define CSI2_DEV_INT_ST_IPI__ipi2_errpixel_MASK                                     (0x1 << CSI2_DEV_INT_ST_IPI__ipi2_errpixel_POS)
#define CSI2_DEV_INT_ST_IPI__ipi2_errpixel_SET(x)                                   (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__ipi2_errpixel_POS)
#define CSI2_DEV_INT_ST_IPI__ipi2_errpixel_CLEAR                                    (~CSI2_DEV_INT_ST_IPI__ipi2_errpixel_MASK)
#define CSI2_DEV_INT_ST_IPI__ipi2_errpixel_RESET                                    0x0

/* Field reserved_7_5 definitions */
#define CSI2_DEV_INT_ST_IPI__reserved_7_5_POS                                       5
#define CSI2_DEV_INT_ST_IPI__reserved_7_5_WIDTH                                     3
#define CSI2_DEV_INT_ST_IPI__reserved_7_5_MASK                                      (0x7 << CSI2_DEV_INT_ST_IPI__reserved_7_5_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_7_5_SET(x)                                    (((x) & 0x7 ) << CSI2_DEV_INT_ST_IPI__reserved_7_5_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_7_5_CLEAR                                     (~CSI2_DEV_INT_ST_IPI__reserved_7_5_MASK)
#define CSI2_DEV_INT_ST_IPI__reserved_7_5_RESET                                     0x0

/* Field reserved_4 definitions */
#define CSI2_DEV_INT_ST_IPI__reserved_4_POS                                         4
#define CSI2_DEV_INT_ST_IPI__reserved_4_WIDTH                                       1
#define CSI2_DEV_INT_ST_IPI__reserved_4_MASK                                        (0x1 << CSI2_DEV_INT_ST_IPI__reserved_4_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_4_SET(x)                                      (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__reserved_4_POS)
#define CSI2_DEV_INT_ST_IPI__reserved_4_CLEAR                                       (~CSI2_DEV_INT_ST_IPI__reserved_4_MASK)
#define CSI2_DEV_INT_ST_IPI__reserved_4_RESET                                       0x0

/* Field ipi_fifo_underflow definitions */
#define CSI2_DEV_INT_ST_IPI__ipi_fifo_underflow_POS                                 3
#define CSI2_DEV_INT_ST_IPI__ipi_fifo_underflow_WIDTH                               1
#define CSI2_DEV_INT_ST_IPI__ipi_fifo_underflow_MASK                                (0x1 << CSI2_DEV_INT_ST_IPI__ipi_fifo_underflow_POS)
#define CSI2_DEV_INT_ST_IPI__ipi_fifo_underflow_SET(x)                              (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__ipi_fifo_underflow_POS)
#define CSI2_DEV_INT_ST_IPI__ipi_fifo_underflow_CLEAR                               (~CSI2_DEV_INT_ST_IPI__ipi_fifo_underflow_MASK)
#define CSI2_DEV_INT_ST_IPI__ipi_fifo_underflow_RESET                               0x0

/* Field ipi_errline definitions */
#define CSI2_DEV_INT_ST_IPI__ipi_errline_POS                                        2
#define CSI2_DEV_INT_ST_IPI__ipi_errline_WIDTH                                      1
#define CSI2_DEV_INT_ST_IPI__ipi_errline_MASK                                       (0x1 << CSI2_DEV_INT_ST_IPI__ipi_errline_POS)
#define CSI2_DEV_INT_ST_IPI__ipi_errline_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__ipi_errline_POS)
#define CSI2_DEV_INT_ST_IPI__ipi_errline_CLEAR                                      (~CSI2_DEV_INT_ST_IPI__ipi_errline_MASK)
#define CSI2_DEV_INT_ST_IPI__ipi_errline_RESET                                      0x0

/* Field ipi_fifo_overflow definitions */
#define CSI2_DEV_INT_ST_IPI__ipi_fifo_overflow_POS                                  1
#define CSI2_DEV_INT_ST_IPI__ipi_fifo_overflow_WIDTH                                1
#define CSI2_DEV_INT_ST_IPI__ipi_fifo_overflow_MASK                                 (0x1 << CSI2_DEV_INT_ST_IPI__ipi_fifo_overflow_POS)
#define CSI2_DEV_INT_ST_IPI__ipi_fifo_overflow_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__ipi_fifo_overflow_POS)
#define CSI2_DEV_INT_ST_IPI__ipi_fifo_overflow_CLEAR                                (~CSI2_DEV_INT_ST_IPI__ipi_fifo_overflow_MASK)
#define CSI2_DEV_INT_ST_IPI__ipi_fifo_overflow_RESET                                0x0

/* Field ipi_errpixel definitions */
#define CSI2_DEV_INT_ST_IPI__ipi_errpixel_POS                                       0
#define CSI2_DEV_INT_ST_IPI__ipi_errpixel_WIDTH                                     1
#define CSI2_DEV_INT_ST_IPI__ipi_errpixel_MASK                                      (0x1 << CSI2_DEV_INT_ST_IPI__ipi_errpixel_POS)
#define CSI2_DEV_INT_ST_IPI__ipi_errpixel_SET(x)                                    (((x) & 0x1 ) << CSI2_DEV_INT_ST_IPI__ipi_errpixel_POS)
#define CSI2_DEV_INT_ST_IPI__ipi_errpixel_CLEAR                                     (~CSI2_DEV_INT_ST_IPI__ipi_errpixel_MASK)
#define CSI2_DEV_INT_ST_IPI__ipi_errpixel_RESET                                     0x0

/* Register INT_ST_PHY */
#define CSI2_DEV_INT_ST_PHY_OFFSET                                                  0x110
#define CSI2_DEV_INT_ST_PHY_SIZE                                                    32
#define CSI2_DEV_INT_ST_PHY_RESET                                                   0x0

/* Fields for register INT_ST_PHY */

/* Field reserved_31_3 definitions */
#define CSI2_DEV_INT_ST_PHY__reserved_31_3_POS                                      3
#define CSI2_DEV_INT_ST_PHY__reserved_31_3_WIDTH                                    29
#define CSI2_DEV_INT_ST_PHY__reserved_31_3_MASK                                     (0x1fffffff << CSI2_DEV_INT_ST_PHY__reserved_31_3_POS)
#define CSI2_DEV_INT_ST_PHY__reserved_31_3_SET(x)                                   (((x) & 0x1fffffff ) << CSI2_DEV_INT_ST_PHY__reserved_31_3_POS)
#define CSI2_DEV_INT_ST_PHY__reserved_31_3_CLEAR                                    (~CSI2_DEV_INT_ST_PHY__reserved_31_3_MASK)
#define CSI2_DEV_INT_ST_PHY__reserved_31_3_RESET                                    0x0

/* Field errcontentionlp1 definitions */
#define CSI2_DEV_INT_ST_PHY__errcontentionlp1_POS                                   2
#define CSI2_DEV_INT_ST_PHY__errcontentionlp1_WIDTH                                 1
#define CSI2_DEV_INT_ST_PHY__errcontentionlp1_MASK                                  (0x1 << CSI2_DEV_INT_ST_PHY__errcontentionlp1_POS)
#define CSI2_DEV_INT_ST_PHY__errcontentionlp1_SET(x)                                (((x) & 0x1 ) << CSI2_DEV_INT_ST_PHY__errcontentionlp1_POS)
#define CSI2_DEV_INT_ST_PHY__errcontentionlp1_CLEAR                                 (~CSI2_DEV_INT_ST_PHY__errcontentionlp1_MASK)
#define CSI2_DEV_INT_ST_PHY__errcontentionlp1_RESET                                 0x0

/* Field errcontentionlp0 definitions */
#define CSI2_DEV_INT_ST_PHY__errcontentionlp0_POS                                   1
#define CSI2_DEV_INT_ST_PHY__errcontentionlp0_WIDTH                                 1
#define CSI2_DEV_INT_ST_PHY__errcontentionlp0_MASK                                  (0x1 << CSI2_DEV_INT_ST_PHY__errcontentionlp0_POS)
#define CSI2_DEV_INT_ST_PHY__errcontentionlp0_SET(x)                                (((x) & 0x1 ) << CSI2_DEV_INT_ST_PHY__errcontentionlp0_POS)
#define CSI2_DEV_INT_ST_PHY__errcontentionlp0_CLEAR                                 (~CSI2_DEV_INT_ST_PHY__errcontentionlp0_MASK)
#define CSI2_DEV_INT_ST_PHY__errcontentionlp0_RESET                                 0x0

/* Field to_hs_tx definitions */
#define CSI2_DEV_INT_ST_PHY__to_hs_tx_POS                                           0
#define CSI2_DEV_INT_ST_PHY__to_hs_tx_WIDTH                                         1
#define CSI2_DEV_INT_ST_PHY__to_hs_tx_MASK                                          (0x1 << CSI2_DEV_INT_ST_PHY__to_hs_tx_POS)
#define CSI2_DEV_INT_ST_PHY__to_hs_tx_SET(x)                                        (((x) & 0x1 ) << CSI2_DEV_INT_ST_PHY__to_hs_tx_POS)
#define CSI2_DEV_INT_ST_PHY__to_hs_tx_CLEAR                                         (~CSI2_DEV_INT_ST_PHY__to_hs_tx_MASK)
#define CSI2_DEV_INT_ST_PHY__to_hs_tx_RESET                                         0x0

/* Register INT_ST_MT_IPI */
#define CSI2_DEV_INT_ST_MT_IPI_OFFSET                                               0x11c
#define CSI2_DEV_INT_ST_MT_IPI_SIZE                                                 32
#define CSI2_DEV_INT_ST_MT_IPI_RESET                                                0x0

/* Fields for register INT_ST_MT_IPI */

/* Field reserved_31_1 definitions */
#define CSI2_DEV_INT_ST_MT_IPI__reserved_31_1_POS                                   1
#define CSI2_DEV_INT_ST_MT_IPI__reserved_31_1_WIDTH                                 31
#define CSI2_DEV_INT_ST_MT_IPI__reserved_31_1_MASK                                  (0x7fffffff << CSI2_DEV_INT_ST_MT_IPI__reserved_31_1_POS)
#define CSI2_DEV_INT_ST_MT_IPI__reserved_31_1_SET(x)                                (((x) & 0x7fffffff ) << CSI2_DEV_INT_ST_MT_IPI__reserved_31_1_POS)
#define CSI2_DEV_INT_ST_MT_IPI__reserved_31_1_CLEAR                                 (~CSI2_DEV_INT_ST_MT_IPI__reserved_31_1_MASK)
#define CSI2_DEV_INT_ST_MT_IPI__reserved_31_1_RESET                                 0x0

/* Field mt_ipi_fifo_overflow definitions */
#define CSI2_DEV_INT_ST_MT_IPI__mt_ipi_fifo_overflow_POS                            0
#define CSI2_DEV_INT_ST_MT_IPI__mt_ipi_fifo_overflow_WIDTH                          1
#define CSI2_DEV_INT_ST_MT_IPI__mt_ipi_fifo_overflow_MASK                           (0x1 << CSI2_DEV_INT_ST_MT_IPI__mt_ipi_fifo_overflow_POS)
#define CSI2_DEV_INT_ST_MT_IPI__mt_ipi_fifo_overflow_SET(x)                         (((x) & 0x1 ) << CSI2_DEV_INT_ST_MT_IPI__mt_ipi_fifo_overflow_POS)
#define CSI2_DEV_INT_ST_MT_IPI__mt_ipi_fifo_overflow_CLEAR                          (~CSI2_DEV_INT_ST_MT_IPI__mt_ipi_fifo_overflow_MASK)
#define CSI2_DEV_INT_ST_MT_IPI__mt_ipi_fifo_overflow_RESET                          0x0

/* Register INT_MASK_N_VPG */
#define CSI2_DEV_INT_MASK_N_VPG_OFFSET                                              0x160
#define CSI2_DEV_INT_MASK_N_VPG_SIZE                                                32
#define CSI2_DEV_INT_MASK_N_VPG_RESET                                               0x0

/* Fields for register INT_MASK_N_VPG */

/* Field reserved_31_1 definitions */
#define CSI2_DEV_INT_MASK_N_VPG__reserved_31_1_POS                                  1
#define CSI2_DEV_INT_MASK_N_VPG__reserved_31_1_WIDTH                                31
#define CSI2_DEV_INT_MASK_N_VPG__reserved_31_1_MASK                                 (0x7fffffff << CSI2_DEV_INT_MASK_N_VPG__reserved_31_1_POS)
#define CSI2_DEV_INT_MASK_N_VPG__reserved_31_1_SET(x)                               (((x) & 0x7fffffff ) << CSI2_DEV_INT_MASK_N_VPG__reserved_31_1_POS)
#define CSI2_DEV_INT_MASK_N_VPG__reserved_31_1_CLEAR                                (~CSI2_DEV_INT_MASK_N_VPG__reserved_31_1_MASK)
#define CSI2_DEV_INT_MASK_N_VPG__reserved_31_1_RESET                                0x0

/* Field mask_vpg_pkt_lost definitions */
#define CSI2_DEV_INT_MASK_N_VPG__mask_vpg_pkt_lost_POS                              0
#define CSI2_DEV_INT_MASK_N_VPG__mask_vpg_pkt_lost_WIDTH                            1
#define CSI2_DEV_INT_MASK_N_VPG__mask_vpg_pkt_lost_MASK                             (0x1 << CSI2_DEV_INT_MASK_N_VPG__mask_vpg_pkt_lost_POS)
#define CSI2_DEV_INT_MASK_N_VPG__mask_vpg_pkt_lost_SET(x)                           (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_VPG__mask_vpg_pkt_lost_POS)
#define CSI2_DEV_INT_MASK_N_VPG__mask_vpg_pkt_lost_CLEAR                            (~CSI2_DEV_INT_MASK_N_VPG__mask_vpg_pkt_lost_MASK)
#define CSI2_DEV_INT_MASK_N_VPG__mask_vpg_pkt_lost_RESET                            0x0

/* Register INT_FORCE_VPG */
#define CSI2_DEV_INT_FORCE_VPG_OFFSET                                               0x164
#define CSI2_DEV_INT_FORCE_VPG_SIZE                                                 32
#define CSI2_DEV_INT_FORCE_VPG_RESET                                                0x0

/* Fields for register INT_FORCE_VPG */

/* Field reserved_31_1 definitions */
#define CSI2_DEV_INT_FORCE_VPG__reserved_31_1_POS                                   1
#define CSI2_DEV_INT_FORCE_VPG__reserved_31_1_WIDTH                                 31
#define CSI2_DEV_INT_FORCE_VPG__reserved_31_1_MASK                                  (0x7fffffff << CSI2_DEV_INT_FORCE_VPG__reserved_31_1_POS)
#define CSI2_DEV_INT_FORCE_VPG__reserved_31_1_SET(x)                                (((x) & 0x7fffffff ) << CSI2_DEV_INT_FORCE_VPG__reserved_31_1_POS)
#define CSI2_DEV_INT_FORCE_VPG__reserved_31_1_CLEAR                                 (~CSI2_DEV_INT_FORCE_VPG__reserved_31_1_MASK)
#define CSI2_DEV_INT_FORCE_VPG__reserved_31_1_RESET                                 0x0

/* Field force_vpg_pkt_lost definitions */
#define CSI2_DEV_INT_FORCE_VPG__force_vpg_pkt_lost_POS                              0
#define CSI2_DEV_INT_FORCE_VPG__force_vpg_pkt_lost_WIDTH                            1
#define CSI2_DEV_INT_FORCE_VPG__force_vpg_pkt_lost_MASK                             (0x1 << CSI2_DEV_INT_FORCE_VPG__force_vpg_pkt_lost_POS)
#define CSI2_DEV_INT_FORCE_VPG__force_vpg_pkt_lost_SET(x)                           (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_VPG__force_vpg_pkt_lost_POS)
#define CSI2_DEV_INT_FORCE_VPG__force_vpg_pkt_lost_CLEAR                            (~CSI2_DEV_INT_FORCE_VPG__force_vpg_pkt_lost_MASK)
#define CSI2_DEV_INT_FORCE_VPG__force_vpg_pkt_lost_RESET                            0x0

/* Register INT_MASK_N_IPI */
#define CSI2_DEV_INT_MASK_N_IPI_OFFSET                                              0x170
#define CSI2_DEV_INT_MASK_N_IPI_SIZE                                                32
#define CSI2_DEV_INT_MASK_N_IPI_RESET                                               0x0

/* Fields for register INT_MASK_N_IPI */

/* Field reserved_31_28 definitions */
#define CSI2_DEV_INT_MASK_N_IPI__reserved_31_28_POS                                 28
#define CSI2_DEV_INT_MASK_N_IPI__reserved_31_28_WIDTH                               4
#define CSI2_DEV_INT_MASK_N_IPI__reserved_31_28_MASK                                (0xf << CSI2_DEV_INT_MASK_N_IPI__reserved_31_28_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_31_28_SET(x)                              (((x) & 0xf ) << CSI2_DEV_INT_MASK_N_IPI__reserved_31_28_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_31_28_CLEAR                               (~CSI2_DEV_INT_MASK_N_IPI__reserved_31_28_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_31_28_RESET                               0x0

/* Field reserved_27 definitions */
#define CSI2_DEV_INT_MASK_N_IPI__reserved_27_POS                                    27
#define CSI2_DEV_INT_MASK_N_IPI__reserved_27_WIDTH                                  1
#define CSI2_DEV_INT_MASK_N_IPI__reserved_27_MASK                                   (0x1 << CSI2_DEV_INT_MASK_N_IPI__reserved_27_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_27_SET(x)                                 (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__reserved_27_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_27_CLEAR                                  (~CSI2_DEV_INT_MASK_N_IPI__reserved_27_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_27_RESET                                  0x0

/* Field reserved_26 definitions */
#define CSI2_DEV_INT_MASK_N_IPI__reserved_26_POS                                    26
#define CSI2_DEV_INT_MASK_N_IPI__reserved_26_WIDTH                                  1
#define CSI2_DEV_INT_MASK_N_IPI__reserved_26_MASK                                   (0x1 << CSI2_DEV_INT_MASK_N_IPI__reserved_26_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_26_SET(x)                                 (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__reserved_26_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_26_CLEAR                                  (~CSI2_DEV_INT_MASK_N_IPI__reserved_26_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_26_RESET                                  0x0

/* Field reserved_25 definitions */
#define CSI2_DEV_INT_MASK_N_IPI__reserved_25_POS                                    25
#define CSI2_DEV_INT_MASK_N_IPI__reserved_25_WIDTH                                  1
#define CSI2_DEV_INT_MASK_N_IPI__reserved_25_MASK                                   (0x1 << CSI2_DEV_INT_MASK_N_IPI__reserved_25_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_25_SET(x)                                 (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__reserved_25_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_25_CLEAR                                  (~CSI2_DEV_INT_MASK_N_IPI__reserved_25_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_25_RESET                                  0x0

/* Field reserved_24 definitions */
#define CSI2_DEV_INT_MASK_N_IPI__reserved_24_POS                                    24
#define CSI2_DEV_INT_MASK_N_IPI__reserved_24_WIDTH                                  1
#define CSI2_DEV_INT_MASK_N_IPI__reserved_24_MASK                                   (0x1 << CSI2_DEV_INT_MASK_N_IPI__reserved_24_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_24_SET(x)                                 (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__reserved_24_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_24_CLEAR                                  (~CSI2_DEV_INT_MASK_N_IPI__reserved_24_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_24_RESET                                  0x0

/* Field reserved_23_20 definitions */
#define CSI2_DEV_INT_MASK_N_IPI__reserved_23_20_POS                                 20
#define CSI2_DEV_INT_MASK_N_IPI__reserved_23_20_WIDTH                               4
#define CSI2_DEV_INT_MASK_N_IPI__reserved_23_20_MASK                                (0xf << CSI2_DEV_INT_MASK_N_IPI__reserved_23_20_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_23_20_SET(x)                              (((x) & 0xf ) << CSI2_DEV_INT_MASK_N_IPI__reserved_23_20_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_23_20_CLEAR                               (~CSI2_DEV_INT_MASK_N_IPI__reserved_23_20_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_23_20_RESET                               0x0

/* Field mask_ipi3_fifo_underflow definitions */
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_underflow_POS                       19
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_underflow_WIDTH                     1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_underflow_MASK                      (0x1 << CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_underflow_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_underflow_SET(x)                    (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_underflow_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_underflow_CLEAR                     (~CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_underflow_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_underflow_RESET                     0x0

/* Field mask_ipi3_errline definitions */
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errline_POS                              18
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errline_WIDTH                            1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errline_MASK                             (0x1 << CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errline_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errline_SET(x)                           (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errline_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errline_CLEAR                            (~CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errline_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errline_RESET                            0x0

/* Field mask_ipi3_fifo_overflow definitions */
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_overflow_POS                        17
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_overflow_WIDTH                      1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_overflow_MASK                       (0x1 << CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_overflow_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_overflow_SET(x)                     (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_overflow_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_overflow_CLEAR                      (~CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_overflow_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_fifo_overflow_RESET                      0x0

/* Field mask_ipi3_errpixel definitions */
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errpixel_POS                             16
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errpixel_WIDTH                           1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errpixel_MASK                            (0x1 << CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errpixel_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errpixel_SET(x)                          (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errpixel_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errpixel_CLEAR                           (~CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errpixel_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi3_errpixel_RESET                           0x0

/* Field reserved_15_12 definitions */
#define CSI2_DEV_INT_MASK_N_IPI__reserved_15_12_POS                                 12
#define CSI2_DEV_INT_MASK_N_IPI__reserved_15_12_WIDTH                               4
#define CSI2_DEV_INT_MASK_N_IPI__reserved_15_12_MASK                                (0xf << CSI2_DEV_INT_MASK_N_IPI__reserved_15_12_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_15_12_SET(x)                              (((x) & 0xf ) << CSI2_DEV_INT_MASK_N_IPI__reserved_15_12_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_15_12_CLEAR                               (~CSI2_DEV_INT_MASK_N_IPI__reserved_15_12_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_15_12_RESET                               0x0

/* Field mask_ipi2_fifo_underflow definitions */
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_underflow_POS                       11
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_underflow_WIDTH                     1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_underflow_MASK                      (0x1 << CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_underflow_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_underflow_SET(x)                    (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_underflow_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_underflow_CLEAR                     (~CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_underflow_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_underflow_RESET                     0x0

/* Field mask_ipi2_errline definitions */
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errline_POS                              10
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errline_WIDTH                            1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errline_MASK                             (0x1 << CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errline_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errline_SET(x)                           (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errline_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errline_CLEAR                            (~CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errline_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errline_RESET                            0x0

/* Field mask_ipi2_fifo_overflow definitions */
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_overflow_POS                        9
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_overflow_WIDTH                      1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_overflow_MASK                       (0x1 << CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_overflow_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_overflow_SET(x)                     (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_overflow_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_overflow_CLEAR                      (~CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_overflow_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_fifo_overflow_RESET                      0x0

/* Field mask_ipi2_errpixel definitions */
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errpixel_POS                             8
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errpixel_WIDTH                           1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errpixel_MASK                            (0x1 << CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errpixel_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errpixel_SET(x)                          (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errpixel_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errpixel_CLEAR                           (~CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errpixel_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi2_errpixel_RESET                           0x0

/* Field reserved_7_5 definitions */
#define CSI2_DEV_INT_MASK_N_IPI__reserved_7_5_POS                                   5
#define CSI2_DEV_INT_MASK_N_IPI__reserved_7_5_WIDTH                                 3
#define CSI2_DEV_INT_MASK_N_IPI__reserved_7_5_MASK                                  (0x7 << CSI2_DEV_INT_MASK_N_IPI__reserved_7_5_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_7_5_SET(x)                                (((x) & 0x7 ) << CSI2_DEV_INT_MASK_N_IPI__reserved_7_5_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_7_5_CLEAR                                 (~CSI2_DEV_INT_MASK_N_IPI__reserved_7_5_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_7_5_RESET                                 0x0

/* Field reserved_4 definitions */
#define CSI2_DEV_INT_MASK_N_IPI__reserved_4_POS                                     4
#define CSI2_DEV_INT_MASK_N_IPI__reserved_4_WIDTH                                   1
#define CSI2_DEV_INT_MASK_N_IPI__reserved_4_MASK                                    (0x1 << CSI2_DEV_INT_MASK_N_IPI__reserved_4_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_4_SET(x)                                  (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__reserved_4_POS)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_4_CLEAR                                   (~CSI2_DEV_INT_MASK_N_IPI__reserved_4_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__reserved_4_RESET                                   0x0

/* Field mask_ipi_fifo_underflow definitions */
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_underflow_POS                        3
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_underflow_WIDTH                      1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_underflow_MASK                       (0x1 << CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_underflow_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_underflow_SET(x)                     (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_underflow_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_underflow_CLEAR                      (~CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_underflow_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_underflow_RESET                      0x0

/* Field mask_ipi_errline definitions */
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errline_POS                               2
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errline_WIDTH                             1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errline_MASK                              (0x1 << CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errline_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errline_SET(x)                            (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errline_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errline_CLEAR                             (~CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errline_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errline_RESET                             0x0

/* Field mask_ipi_fifo_overflow definitions */
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_overflow_POS                         1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_overflow_WIDTH                       1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_overflow_MASK                        (0x1 << CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_overflow_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_overflow_SET(x)                      (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_overflow_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_overflow_CLEAR                       (~CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_overflow_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_fifo_overflow_RESET                       0x0

/* Field mask_ipi_errpixel definitions */
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errpixel_POS                              0
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errpixel_WIDTH                            1
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errpixel_MASK                             (0x1 << CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errpixel_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errpixel_SET(x)                           (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errpixel_POS)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errpixel_CLEAR                            (~CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errpixel_MASK)
#define CSI2_DEV_INT_MASK_N_IPI__mask_ipi_errpixel_RESET                            0x0

/* Register INT_FORCE_IPI */
#define CSI2_DEV_INT_FORCE_IPI_OFFSET                                               0x174
#define CSI2_DEV_INT_FORCE_IPI_SIZE                                                 32
#define CSI2_DEV_INT_FORCE_IPI_RESET                                                0x0

/* Fields for register INT_FORCE_IPI */

/* Field reserved_31_28 definitions */
#define CSI2_DEV_INT_FORCE_IPI__reserved_31_28_POS                                  28
#define CSI2_DEV_INT_FORCE_IPI__reserved_31_28_WIDTH                                4
#define CSI2_DEV_INT_FORCE_IPI__reserved_31_28_MASK                                 (0xf << CSI2_DEV_INT_FORCE_IPI__reserved_31_28_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_31_28_SET(x)                               (((x) & 0xf ) << CSI2_DEV_INT_FORCE_IPI__reserved_31_28_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_31_28_CLEAR                                (~CSI2_DEV_INT_FORCE_IPI__reserved_31_28_MASK)
#define CSI2_DEV_INT_FORCE_IPI__reserved_31_28_RESET                                0x0

/* Field reserved_27 definitions */
#define CSI2_DEV_INT_FORCE_IPI__reserved_27_POS                                     27
#define CSI2_DEV_INT_FORCE_IPI__reserved_27_WIDTH                                   1
#define CSI2_DEV_INT_FORCE_IPI__reserved_27_MASK                                    (0x1 << CSI2_DEV_INT_FORCE_IPI__reserved_27_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_27_SET(x)                                  (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__reserved_27_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_27_CLEAR                                   (~CSI2_DEV_INT_FORCE_IPI__reserved_27_MASK)
#define CSI2_DEV_INT_FORCE_IPI__reserved_27_RESET                                   0x0

/* Field reserved_26 definitions */
#define CSI2_DEV_INT_FORCE_IPI__reserved_26_POS                                     26
#define CSI2_DEV_INT_FORCE_IPI__reserved_26_WIDTH                                   1
#define CSI2_DEV_INT_FORCE_IPI__reserved_26_MASK                                    (0x1 << CSI2_DEV_INT_FORCE_IPI__reserved_26_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_26_SET(x)                                  (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__reserved_26_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_26_CLEAR                                   (~CSI2_DEV_INT_FORCE_IPI__reserved_26_MASK)
#define CSI2_DEV_INT_FORCE_IPI__reserved_26_RESET                                   0x0

/* Field reserved_25 definitions */
#define CSI2_DEV_INT_FORCE_IPI__reserved_25_POS                                     25
#define CSI2_DEV_INT_FORCE_IPI__reserved_25_WIDTH                                   1
#define CSI2_DEV_INT_FORCE_IPI__reserved_25_MASK                                    (0x1 << CSI2_DEV_INT_FORCE_IPI__reserved_25_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_25_SET(x)                                  (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__reserved_25_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_25_CLEAR                                   (~CSI2_DEV_INT_FORCE_IPI__reserved_25_MASK)
#define CSI2_DEV_INT_FORCE_IPI__reserved_25_RESET                                   0x0

/* Field reserved_24 definitions */
#define CSI2_DEV_INT_FORCE_IPI__reserved_24_POS                                     24
#define CSI2_DEV_INT_FORCE_IPI__reserved_24_WIDTH                                   1
#define CSI2_DEV_INT_FORCE_IPI__reserved_24_MASK                                    (0x1 << CSI2_DEV_INT_FORCE_IPI__reserved_24_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_24_SET(x)                                  (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__reserved_24_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_24_CLEAR                                   (~CSI2_DEV_INT_FORCE_IPI__reserved_24_MASK)
#define CSI2_DEV_INT_FORCE_IPI__reserved_24_RESET                                   0x0

/* Field reserved_23_20 definitions */
#define CSI2_DEV_INT_FORCE_IPI__reserved_23_20_POS                                  20
#define CSI2_DEV_INT_FORCE_IPI__reserved_23_20_WIDTH                                4
#define CSI2_DEV_INT_FORCE_IPI__reserved_23_20_MASK                                 (0xf << CSI2_DEV_INT_FORCE_IPI__reserved_23_20_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_23_20_SET(x)                               (((x) & 0xf ) << CSI2_DEV_INT_FORCE_IPI__reserved_23_20_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_23_20_CLEAR                                (~CSI2_DEV_INT_FORCE_IPI__reserved_23_20_MASK)
#define CSI2_DEV_INT_FORCE_IPI__reserved_23_20_RESET                                0x0

/* Field force_ipi3_fifo_underflow definitions */
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_underflow_POS                       19
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_underflow_WIDTH                     1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_underflow_MASK                      (0x1 << CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_underflow_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_underflow_SET(x)                    (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_underflow_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_underflow_CLEAR                     (~CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_underflow_MASK)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_underflow_RESET                     0x0

/* Field force_ipi3_errline definitions */
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_errline_POS                              18
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_errline_WIDTH                            1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_errline_MASK                             (0x1 << CSI2_DEV_INT_FORCE_IPI__force_ipi3_errline_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_errline_SET(x)                           (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__force_ipi3_errline_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_errline_CLEAR                            (~CSI2_DEV_INT_FORCE_IPI__force_ipi3_errline_MASK)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_errline_RESET                            0x0

/* Field force_ipi3_fifo_overflow definitions */
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_overflow_POS                        17
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_overflow_WIDTH                      1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_overflow_MASK                       (0x1 << CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_overflow_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_overflow_SET(x)                     (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_overflow_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_overflow_CLEAR                      (~CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_overflow_MASK)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_fifo_overflow_RESET                      0x0

/* Field force_ipi3_errpixel definitions */
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_errpixel_POS                             16
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_errpixel_WIDTH                           1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_errpixel_MASK                            (0x1 << CSI2_DEV_INT_FORCE_IPI__force_ipi3_errpixel_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_errpixel_SET(x)                          (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__force_ipi3_errpixel_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_errpixel_CLEAR                           (~CSI2_DEV_INT_FORCE_IPI__force_ipi3_errpixel_MASK)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi3_errpixel_RESET                           0x0

/* Field reserved_15_12 definitions */
#define CSI2_DEV_INT_FORCE_IPI__reserved_15_12_POS                                  12
#define CSI2_DEV_INT_FORCE_IPI__reserved_15_12_WIDTH                                4
#define CSI2_DEV_INT_FORCE_IPI__reserved_15_12_MASK                                 (0xf << CSI2_DEV_INT_FORCE_IPI__reserved_15_12_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_15_12_SET(x)                               (((x) & 0xf ) << CSI2_DEV_INT_FORCE_IPI__reserved_15_12_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_15_12_CLEAR                                (~CSI2_DEV_INT_FORCE_IPI__reserved_15_12_MASK)
#define CSI2_DEV_INT_FORCE_IPI__reserved_15_12_RESET                                0x0

/* Field force_ipi2_fifo_underflow definitions */
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_underflow_POS                       11
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_underflow_WIDTH                     1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_underflow_MASK                      (0x1 << CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_underflow_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_underflow_SET(x)                    (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_underflow_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_underflow_CLEAR                     (~CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_underflow_MASK)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_underflow_RESET                     0x0

/* Field force_ipi2_errline definitions */
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_errline_POS                              10
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_errline_WIDTH                            1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_errline_MASK                             (0x1 << CSI2_DEV_INT_FORCE_IPI__force_ipi2_errline_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_errline_SET(x)                           (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__force_ipi2_errline_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_errline_CLEAR                            (~CSI2_DEV_INT_FORCE_IPI__force_ipi2_errline_MASK)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_errline_RESET                            0x0

/* Field force_ipi2_fifo_overflow definitions */
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_overflow_POS                        9
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_overflow_WIDTH                      1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_overflow_MASK                       (0x1 << CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_overflow_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_overflow_SET(x)                     (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_overflow_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_overflow_CLEAR                      (~CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_overflow_MASK)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_fifo_overflow_RESET                      0x0

/* Field force_ipi2_errpixel definitions */
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_errpixel_POS                             8
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_errpixel_WIDTH                           1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_errpixel_MASK                            (0x1 << CSI2_DEV_INT_FORCE_IPI__force_ipi2_errpixel_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_errpixel_SET(x)                          (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__force_ipi2_errpixel_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_errpixel_CLEAR                           (~CSI2_DEV_INT_FORCE_IPI__force_ipi2_errpixel_MASK)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi2_errpixel_RESET                           0x0

/* Field reserved_7_5 definitions */
#define CSI2_DEV_INT_FORCE_IPI__reserved_7_5_POS                                    5
#define CSI2_DEV_INT_FORCE_IPI__reserved_7_5_WIDTH                                  3
#define CSI2_DEV_INT_FORCE_IPI__reserved_7_5_MASK                                   (0x7 << CSI2_DEV_INT_FORCE_IPI__reserved_7_5_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_7_5_SET(x)                                 (((x) & 0x7 ) << CSI2_DEV_INT_FORCE_IPI__reserved_7_5_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_7_5_CLEAR                                  (~CSI2_DEV_INT_FORCE_IPI__reserved_7_5_MASK)
#define CSI2_DEV_INT_FORCE_IPI__reserved_7_5_RESET                                  0x0

/* Field reserved_4 definitions */
#define CSI2_DEV_INT_FORCE_IPI__reserved_4_POS                                      4
#define CSI2_DEV_INT_FORCE_IPI__reserved_4_WIDTH                                    1
#define CSI2_DEV_INT_FORCE_IPI__reserved_4_MASK                                     (0x1 << CSI2_DEV_INT_FORCE_IPI__reserved_4_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_4_SET(x)                                   (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__reserved_4_POS)
#define CSI2_DEV_INT_FORCE_IPI__reserved_4_CLEAR                                    (~CSI2_DEV_INT_FORCE_IPI__reserved_4_MASK)
#define CSI2_DEV_INT_FORCE_IPI__reserved_4_RESET                                    0x0

/* Field force_ipi_fifo_underflow definitions */
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_underflow_POS                        3
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_underflow_WIDTH                      1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_underflow_MASK                       (0x1 << CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_underflow_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_underflow_SET(x)                     (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_underflow_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_underflow_CLEAR                      (~CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_underflow_MASK)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_underflow_RESET                      0x0

/* Field force_ipi_errline definitions */
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_errline_POS                               2
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_errline_WIDTH                             1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_errline_MASK                              (0x1 << CSI2_DEV_INT_FORCE_IPI__force_ipi_errline_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_errline_SET(x)                            (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__force_ipi_errline_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_errline_CLEAR                             (~CSI2_DEV_INT_FORCE_IPI__force_ipi_errline_MASK)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_errline_RESET                             0x0

/* Field force_ipi_fifo_overflow definitions */
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_overflow_POS                         1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_overflow_WIDTH                       1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_overflow_MASK                        (0x1 << CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_overflow_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_overflow_SET(x)                      (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_overflow_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_overflow_CLEAR                       (~CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_overflow_MASK)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_fifo_overflow_RESET                       0x0

/* Field force_ipi_errpixel definitions */
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_errpixel_POS                              0
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_errpixel_WIDTH                            1
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_errpixel_MASK                             (0x1 << CSI2_DEV_INT_FORCE_IPI__force_ipi_errpixel_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_errpixel_SET(x)                           (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_IPI__force_ipi_errpixel_POS)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_errpixel_CLEAR                            (~CSI2_DEV_INT_FORCE_IPI__force_ipi_errpixel_MASK)
#define CSI2_DEV_INT_FORCE_IPI__force_ipi_errpixel_RESET                            0x0

/* Register INT_MASK_N_PHY */
#define CSI2_DEV_INT_MASK_N_PHY_OFFSET                                              0x178
#define CSI2_DEV_INT_MASK_N_PHY_SIZE                                                32
#define CSI2_DEV_INT_MASK_N_PHY_RESET                                               0x0

/* Fields for register INT_MASK_N_PHY */

/* Field reserved_31_3 definitions */
#define CSI2_DEV_INT_MASK_N_PHY__reserved_31_3_POS                                  3
#define CSI2_DEV_INT_MASK_N_PHY__reserved_31_3_WIDTH                                29
#define CSI2_DEV_INT_MASK_N_PHY__reserved_31_3_MASK                                 (0x1fffffff << CSI2_DEV_INT_MASK_N_PHY__reserved_31_3_POS)
#define CSI2_DEV_INT_MASK_N_PHY__reserved_31_3_SET(x)                               (((x) & 0x1fffffff ) << CSI2_DEV_INT_MASK_N_PHY__reserved_31_3_POS)
#define CSI2_DEV_INT_MASK_N_PHY__reserved_31_3_CLEAR                                (~CSI2_DEV_INT_MASK_N_PHY__reserved_31_3_MASK)
#define CSI2_DEV_INT_MASK_N_PHY__reserved_31_3_RESET                                0x0

/* Field mask_errcontentionlp1 definitions */
#define CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp1_POS                          2
#define CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp1_WIDTH                        1
#define CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp1_MASK                         (0x1 << CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp1_POS)
#define CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp1_SET(x)                       (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp1_POS)
#define CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp1_CLEAR                        (~CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp1_MASK)
#define CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp1_RESET                        0x0

/* Field mask_errcontentionlp0 definitions */
#define CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp0_POS                          1
#define CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp0_WIDTH                        1
#define CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp0_MASK                         (0x1 << CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp0_POS)
#define CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp0_SET(x)                       (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp0_POS)
#define CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp0_CLEAR                        (~CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp0_MASK)
#define CSI2_DEV_INT_MASK_N_PHY__mask_errcontentionlp0_RESET                        0x0

/* Field mask_to_hs_tx definitions */
#define CSI2_DEV_INT_MASK_N_PHY__mask_to_hs_tx_POS                                  0
#define CSI2_DEV_INT_MASK_N_PHY__mask_to_hs_tx_WIDTH                                1
#define CSI2_DEV_INT_MASK_N_PHY__mask_to_hs_tx_MASK                                 (0x1 << CSI2_DEV_INT_MASK_N_PHY__mask_to_hs_tx_POS)
#define CSI2_DEV_INT_MASK_N_PHY__mask_to_hs_tx_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_PHY__mask_to_hs_tx_POS)
#define CSI2_DEV_INT_MASK_N_PHY__mask_to_hs_tx_CLEAR                                (~CSI2_DEV_INT_MASK_N_PHY__mask_to_hs_tx_MASK)
#define CSI2_DEV_INT_MASK_N_PHY__mask_to_hs_tx_RESET                                0x0

/* Register INT_FORCE_PHY */
#define CSI2_DEV_INT_FORCE_PHY_OFFSET                                               0x17c
#define CSI2_DEV_INT_FORCE_PHY_SIZE                                                 32
#define CSI2_DEV_INT_FORCE_PHY_RESET                                                0x0

/* Fields for register INT_FORCE_PHY */

/* Field reserved_31_3 definitions */
#define CSI2_DEV_INT_FORCE_PHY__reserved_31_3_POS                                   3
#define CSI2_DEV_INT_FORCE_PHY__reserved_31_3_WIDTH                                 29
#define CSI2_DEV_INT_FORCE_PHY__reserved_31_3_MASK                                  (0x1fffffff << CSI2_DEV_INT_FORCE_PHY__reserved_31_3_POS)
#define CSI2_DEV_INT_FORCE_PHY__reserved_31_3_SET(x)                                (((x) & 0x1fffffff ) << CSI2_DEV_INT_FORCE_PHY__reserved_31_3_POS)
#define CSI2_DEV_INT_FORCE_PHY__reserved_31_3_CLEAR                                 (~CSI2_DEV_INT_FORCE_PHY__reserved_31_3_MASK)
#define CSI2_DEV_INT_FORCE_PHY__reserved_31_3_RESET                                 0x0

/* Field force_errcontentionlp1 definitions */
#define CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp1_POS                          2
#define CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp1_WIDTH                        1
#define CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp1_MASK                         (0x1 << CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp1_POS)
#define CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp1_SET(x)                       (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp1_POS)
#define CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp1_CLEAR                        (~CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp1_MASK)
#define CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp1_RESET                        0x0

/* Field force_errcontentionlp0 definitions */
#define CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp0_POS                          1
#define CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp0_WIDTH                        1
#define CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp0_MASK                         (0x1 << CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp0_POS)
#define CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp0_SET(x)                       (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp0_POS)
#define CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp0_CLEAR                        (~CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp0_MASK)
#define CSI2_DEV_INT_FORCE_PHY__force_errcontentionlp0_RESET                        0x0

/* Field force_to_hs_tx definitions */
#define CSI2_DEV_INT_FORCE_PHY__force_to_hs_tx_POS                                  0
#define CSI2_DEV_INT_FORCE_PHY__force_to_hs_tx_WIDTH                                1
#define CSI2_DEV_INT_FORCE_PHY__force_to_hs_tx_MASK                                 (0x1 << CSI2_DEV_INT_FORCE_PHY__force_to_hs_tx_POS)
#define CSI2_DEV_INT_FORCE_PHY__force_to_hs_tx_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_PHY__force_to_hs_tx_POS)
#define CSI2_DEV_INT_FORCE_PHY__force_to_hs_tx_CLEAR                                (~CSI2_DEV_INT_FORCE_PHY__force_to_hs_tx_MASK)
#define CSI2_DEV_INT_FORCE_PHY__force_to_hs_tx_RESET                                0x0

/* Register INT_MASK_N_MT_IPI */
#define CSI2_DEV_INT_MASK_N_MT_IPI_OFFSET                                           0x190
#define CSI2_DEV_INT_MASK_N_MT_IPI_SIZE                                             32
#define CSI2_DEV_INT_MASK_N_MT_IPI_RESET                                            0x0

/* Fields for register INT_MASK_N_MT_IPI */

/* Field reserved_31_1 definitions */
#define CSI2_DEV_INT_MASK_N_MT_IPI__reserved_31_1_POS                               1
#define CSI2_DEV_INT_MASK_N_MT_IPI__reserved_31_1_WIDTH                             31
#define CSI2_DEV_INT_MASK_N_MT_IPI__reserved_31_1_MASK                              (0x7fffffff << CSI2_DEV_INT_MASK_N_MT_IPI__reserved_31_1_POS)
#define CSI2_DEV_INT_MASK_N_MT_IPI__reserved_31_1_SET(x)                            (((x) & 0x7fffffff ) << CSI2_DEV_INT_MASK_N_MT_IPI__reserved_31_1_POS)
#define CSI2_DEV_INT_MASK_N_MT_IPI__reserved_31_1_CLEAR                             (~CSI2_DEV_INT_MASK_N_MT_IPI__reserved_31_1_MASK)
#define CSI2_DEV_INT_MASK_N_MT_IPI__reserved_31_1_RESET                             0x0

/* Field mask_mt_ipi_fifo_overflow definitions */
#define CSI2_DEV_INT_MASK_N_MT_IPI__mask_mt_ipi_fifo_overflow_POS                   0
#define CSI2_DEV_INT_MASK_N_MT_IPI__mask_mt_ipi_fifo_overflow_WIDTH                 1
#define CSI2_DEV_INT_MASK_N_MT_IPI__mask_mt_ipi_fifo_overflow_MASK                  (0x1 << CSI2_DEV_INT_MASK_N_MT_IPI__mask_mt_ipi_fifo_overflow_POS)
#define CSI2_DEV_INT_MASK_N_MT_IPI__mask_mt_ipi_fifo_overflow_SET(x)                (((x) & 0x1 ) << CSI2_DEV_INT_MASK_N_MT_IPI__mask_mt_ipi_fifo_overflow_POS)
#define CSI2_DEV_INT_MASK_N_MT_IPI__mask_mt_ipi_fifo_overflow_CLEAR                 (~CSI2_DEV_INT_MASK_N_MT_IPI__mask_mt_ipi_fifo_overflow_MASK)
#define CSI2_DEV_INT_MASK_N_MT_IPI__mask_mt_ipi_fifo_overflow_RESET                 0x0

/* Register INT_FORCE_MT_IPI */
#define CSI2_DEV_INT_FORCE_MT_IPI_OFFSET                                            0x194
#define CSI2_DEV_INT_FORCE_MT_IPI_SIZE                                              32
#define CSI2_DEV_INT_FORCE_MT_IPI_RESET                                             0x0

/* Fields for register INT_FORCE_MT_IPI */

/* Field reserved_31_1 definitions */
#define CSI2_DEV_INT_FORCE_MT_IPI__reserved_31_1_POS                                1
#define CSI2_DEV_INT_FORCE_MT_IPI__reserved_31_1_WIDTH                              31
#define CSI2_DEV_INT_FORCE_MT_IPI__reserved_31_1_MASK                               (0x7fffffff << CSI2_DEV_INT_FORCE_MT_IPI__reserved_31_1_POS)
#define CSI2_DEV_INT_FORCE_MT_IPI__reserved_31_1_SET(x)                             (((x) & 0x7fffffff ) << CSI2_DEV_INT_FORCE_MT_IPI__reserved_31_1_POS)
#define CSI2_DEV_INT_FORCE_MT_IPI__reserved_31_1_CLEAR                              (~CSI2_DEV_INT_FORCE_MT_IPI__reserved_31_1_MASK)
#define CSI2_DEV_INT_FORCE_MT_IPI__reserved_31_1_RESET                              0x0

/* Field force_mt_ipi_fifo_overflow definitions */
#define CSI2_DEV_INT_FORCE_MT_IPI__force_mt_ipi_fifo_overflow_POS                   0
#define CSI2_DEV_INT_FORCE_MT_IPI__force_mt_ipi_fifo_overflow_WIDTH                 1
#define CSI2_DEV_INT_FORCE_MT_IPI__force_mt_ipi_fifo_overflow_MASK                  (0x1 << CSI2_DEV_INT_FORCE_MT_IPI__force_mt_ipi_fifo_overflow_POS)
#define CSI2_DEV_INT_FORCE_MT_IPI__force_mt_ipi_fifo_overflow_SET(x)                (((x) & 0x1 ) << CSI2_DEV_INT_FORCE_MT_IPI__force_mt_ipi_fifo_overflow_POS)
#define CSI2_DEV_INT_FORCE_MT_IPI__force_mt_ipi_fifo_overflow_CLEAR                 (~CSI2_DEV_INT_FORCE_MT_IPI__force_mt_ipi_fifo_overflow_MASK)
#define CSI2_DEV_INT_FORCE_MT_IPI__force_mt_ipi_fifo_overflow_RESET                 0x0


#ifdef __cplusplus
}
#endif

#endif // _CSI2_DEV_INT_REGISTERS_H_
