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

#ifndef _CSI2_DEV_VPG_REGISTERS_H_
#define _CSI2_DEV_VPG_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define CSI2_DEV_VPG_S_BASE_ADDRESS                                                 MEMMAP_CSI2_DEV_BASE_ADDRESS
#define CSI2_DEV_VPG_S_END_ADDRESS                                                  MEMMAP_CSI2_DEV_END_ADDRESS

#define CSI2_DEV_VPG_NS_BASE_ADDRESS                                                MEMMAP_CSI2_DEV_NS_BASE_ADDRESS
#define CSI2_DEV_VPG_NS_END_ADDRESS                                                 MEMMAP_CSI2_DEV_NS_END_ADDRESS

#define CSI2_DEV_VPG_BASE_ADDRESS                                                   CSI2_DEV_VPG_S_BASE_ADDRESS
#define CSI2_DEV_VPG_END_ADDRESS                                                    CSI2_DEV_VPG_S_END_ADDRESS

/* Register VPG_CTRL */
#define CSI2_DEV_VPG_CTRL_OFFSET                                                    0x200
#define CSI2_DEV_VPG_CTRL_SIZE                                                      32
#define CSI2_DEV_VPG_CTRL_RESET                                                     0x0

/* Fields for register VPG_CTRL */

/* Field reserved_31_1 definitions */
#define CSI2_DEV_VPG_CTRL__reserved_31_1_POS                                        1
#define CSI2_DEV_VPG_CTRL__reserved_31_1_WIDTH                                      31
#define CSI2_DEV_VPG_CTRL__reserved_31_1_MASK                                       (0x7fffffff << CSI2_DEV_VPG_CTRL__reserved_31_1_POS)
#define CSI2_DEV_VPG_CTRL__reserved_31_1_SET(x)                                     (((x) & 0x7fffffff ) << CSI2_DEV_VPG_CTRL__reserved_31_1_POS)
#define CSI2_DEV_VPG_CTRL__reserved_31_1_CLEAR                                      (~CSI2_DEV_VPG_CTRL__reserved_31_1_MASK)
#define CSI2_DEV_VPG_CTRL__reserved_31_1_RESET                                      0x0

/* Field vpg_en definitions */
#define CSI2_DEV_VPG_CTRL__vpg_en_POS                                               0
#define CSI2_DEV_VPG_CTRL__vpg_en_WIDTH                                             1
#define CSI2_DEV_VPG_CTRL__vpg_en_MASK                                              (0x1 << CSI2_DEV_VPG_CTRL__vpg_en_POS)
#define CSI2_DEV_VPG_CTRL__vpg_en_SET(x)                                            (((x) & 0x1 ) << CSI2_DEV_VPG_CTRL__vpg_en_POS)
#define CSI2_DEV_VPG_CTRL__vpg_en_CLEAR                                             (~CSI2_DEV_VPG_CTRL__vpg_en_MASK)
#define CSI2_DEV_VPG_CTRL__vpg_en_RESET                                             0x0

/* Register VPG_STATUS */
#define CSI2_DEV_VPG_STATUS_OFFSET                                                  0x204
#define CSI2_DEV_VPG_STATUS_SIZE                                                    32
#define CSI2_DEV_VPG_STATUS_RESET                                                   0x0

/* Fields for register VPG_STATUS */

/* Field reserved_31_1 definitions */
#define CSI2_DEV_VPG_STATUS__reserved_31_1_POS                                      1
#define CSI2_DEV_VPG_STATUS__reserved_31_1_WIDTH                                    31
#define CSI2_DEV_VPG_STATUS__reserved_31_1_MASK                                     (0x7fffffff << CSI2_DEV_VPG_STATUS__reserved_31_1_POS)
#define CSI2_DEV_VPG_STATUS__reserved_31_1_SET(x)                                   (((x) & 0x7fffffff ) << CSI2_DEV_VPG_STATUS__reserved_31_1_POS)
#define CSI2_DEV_VPG_STATUS__reserved_31_1_CLEAR                                    (~CSI2_DEV_VPG_STATUS__reserved_31_1_MASK)
#define CSI2_DEV_VPG_STATUS__reserved_31_1_RESET                                    0x0

/* Field vpg_active definitions */
#define CSI2_DEV_VPG_STATUS__vpg_active_POS                                         0
#define CSI2_DEV_VPG_STATUS__vpg_active_WIDTH                                       1
#define CSI2_DEV_VPG_STATUS__vpg_active_MASK                                        (0x1 << CSI2_DEV_VPG_STATUS__vpg_active_POS)
#define CSI2_DEV_VPG_STATUS__vpg_active_SET(x)                                      (((x) & 0x1 ) << CSI2_DEV_VPG_STATUS__vpg_active_POS)
#define CSI2_DEV_VPG_STATUS__vpg_active_CLEAR                                       (~CSI2_DEV_VPG_STATUS__vpg_active_MASK)
#define CSI2_DEV_VPG_STATUS__vpg_active_RESET                                       0x0

/* Register VPG_MODE_CFG */
#define CSI2_DEV_VPG_MODE_CFG_OFFSET                                                0x208
#define CSI2_DEV_VPG_MODE_CFG_SIZE                                                  32
#define CSI2_DEV_VPG_MODE_CFG_RESET                                                 0x0

/* Fields for register VPG_MODE_CFG */

/* Field reserved_31_17 definitions */
#define CSI2_DEV_VPG_MODE_CFG__reserved_31_17_POS                                   17
#define CSI2_DEV_VPG_MODE_CFG__reserved_31_17_WIDTH                                 15
#define CSI2_DEV_VPG_MODE_CFG__reserved_31_17_MASK                                  (0x7fff << CSI2_DEV_VPG_MODE_CFG__reserved_31_17_POS)
#define CSI2_DEV_VPG_MODE_CFG__reserved_31_17_SET(x)                                (((x) & 0x7fff ) << CSI2_DEV_VPG_MODE_CFG__reserved_31_17_POS)
#define CSI2_DEV_VPG_MODE_CFG__reserved_31_17_CLEAR                                 (~CSI2_DEV_VPG_MODE_CFG__reserved_31_17_MASK)
#define CSI2_DEV_VPG_MODE_CFG__reserved_31_17_RESET                                 0x0

/* Field vpg_orientation definitions */
#define CSI2_DEV_VPG_MODE_CFG__vpg_orientation_POS                                  16
#define CSI2_DEV_VPG_MODE_CFG__vpg_orientation_WIDTH                                1
#define CSI2_DEV_VPG_MODE_CFG__vpg_orientation_MASK                                 (0x1 << CSI2_DEV_VPG_MODE_CFG__vpg_orientation_POS)
#define CSI2_DEV_VPG_MODE_CFG__vpg_orientation_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_VPG_MODE_CFG__vpg_orientation_POS)
#define CSI2_DEV_VPG_MODE_CFG__vpg_orientation_CLEAR                                (~CSI2_DEV_VPG_MODE_CFG__vpg_orientation_MASK)
#define CSI2_DEV_VPG_MODE_CFG__vpg_orientation_RESET                                0x0

/* Field reserved_15_1 definitions */
#define CSI2_DEV_VPG_MODE_CFG__reserved_15_1_POS                                    1
#define CSI2_DEV_VPG_MODE_CFG__reserved_15_1_WIDTH                                  15
#define CSI2_DEV_VPG_MODE_CFG__reserved_15_1_MASK                                   (0x7fff << CSI2_DEV_VPG_MODE_CFG__reserved_15_1_POS)
#define CSI2_DEV_VPG_MODE_CFG__reserved_15_1_SET(x)                                 (((x) & 0x7fff ) << CSI2_DEV_VPG_MODE_CFG__reserved_15_1_POS)
#define CSI2_DEV_VPG_MODE_CFG__reserved_15_1_CLEAR                                  (~CSI2_DEV_VPG_MODE_CFG__reserved_15_1_MASK)
#define CSI2_DEV_VPG_MODE_CFG__reserved_15_1_RESET                                  0x0

/* Field vpg_mode definitions */
#define CSI2_DEV_VPG_MODE_CFG__vpg_mode_POS                                         0
#define CSI2_DEV_VPG_MODE_CFG__vpg_mode_WIDTH                                       1
#define CSI2_DEV_VPG_MODE_CFG__vpg_mode_MASK                                        (0x1 << CSI2_DEV_VPG_MODE_CFG__vpg_mode_POS)
#define CSI2_DEV_VPG_MODE_CFG__vpg_mode_SET(x)                                      (((x) & 0x1 ) << CSI2_DEV_VPG_MODE_CFG__vpg_mode_POS)
#define CSI2_DEV_VPG_MODE_CFG__vpg_mode_CLEAR                                       (~CSI2_DEV_VPG_MODE_CFG__vpg_mode_MASK)
#define CSI2_DEV_VPG_MODE_CFG__vpg_mode_RESET                                       0x0

/* Register VPG_PKT_CFG */
#define CSI2_DEV_VPG_PKT_CFG_OFFSET                                                 0x20c
#define CSI2_DEV_VPG_PKT_CFG_SIZE                                                   32
#define CSI2_DEV_VPG_PKT_CFG_RESET                                                  0x0

/* Fields for register VPG_PKT_CFG */

/* Field reserved_31_15 definitions */
#define CSI2_DEV_VPG_PKT_CFG__reserved_31_15_POS                                    15
#define CSI2_DEV_VPG_PKT_CFG__reserved_31_15_WIDTH                                  17
#define CSI2_DEV_VPG_PKT_CFG__reserved_31_15_MASK                                   (0x1ffff << CSI2_DEV_VPG_PKT_CFG__reserved_31_15_POS)
#define CSI2_DEV_VPG_PKT_CFG__reserved_31_15_SET(x)                                 (((x) & 0x1ffff ) << CSI2_DEV_VPG_PKT_CFG__reserved_31_15_POS)
#define CSI2_DEV_VPG_PKT_CFG__reserved_31_15_CLEAR                                  (~CSI2_DEV_VPG_PKT_CFG__reserved_31_15_MASK)
#define CSI2_DEV_VPG_PKT_CFG__reserved_31_15_RESET                                  0x0

/* Field vpg_vcx definitions */
#define CSI2_DEV_VPG_PKT_CFG__vpg_vcx_POS                                           12
#define CSI2_DEV_VPG_PKT_CFG__vpg_vcx_WIDTH                                         3
#define CSI2_DEV_VPG_PKT_CFG__vpg_vcx_MASK                                          (0x7 << CSI2_DEV_VPG_PKT_CFG__vpg_vcx_POS)
#define CSI2_DEV_VPG_PKT_CFG__vpg_vcx_SET(x)                                        (((x) & 0x7 ) << CSI2_DEV_VPG_PKT_CFG__vpg_vcx_POS)
#define CSI2_DEV_VPG_PKT_CFG__vpg_vcx_CLEAR                                         (~CSI2_DEV_VPG_PKT_CFG__vpg_vcx_MASK)
#define CSI2_DEV_VPG_PKT_CFG__vpg_vcx_RESET                                         0x0

/* Field vpg_frame_num_mode definitions */
#define CSI2_DEV_VPG_PKT_CFG__vpg_frame_num_mode_POS                                11
#define CSI2_DEV_VPG_PKT_CFG__vpg_frame_num_mode_WIDTH                              1
#define CSI2_DEV_VPG_PKT_CFG__vpg_frame_num_mode_MASK                               (0x1 << CSI2_DEV_VPG_PKT_CFG__vpg_frame_num_mode_POS)
#define CSI2_DEV_VPG_PKT_CFG__vpg_frame_num_mode_SET(x)                             (((x) & 0x1 ) << CSI2_DEV_VPG_PKT_CFG__vpg_frame_num_mode_POS)
#define CSI2_DEV_VPG_PKT_CFG__vpg_frame_num_mode_CLEAR                              (~CSI2_DEV_VPG_PKT_CFG__vpg_frame_num_mode_MASK)
#define CSI2_DEV_VPG_PKT_CFG__vpg_frame_num_mode_RESET                              0x0

/* Field vpg_line_num_mode definitions */
#define CSI2_DEV_VPG_PKT_CFG__vpg_line_num_mode_POS                                 9
#define CSI2_DEV_VPG_PKT_CFG__vpg_line_num_mode_WIDTH                               2
#define CSI2_DEV_VPG_PKT_CFG__vpg_line_num_mode_MASK                                (0x3 << CSI2_DEV_VPG_PKT_CFG__vpg_line_num_mode_POS)
#define CSI2_DEV_VPG_PKT_CFG__vpg_line_num_mode_SET(x)                              (((x) & 0x3 ) << CSI2_DEV_VPG_PKT_CFG__vpg_line_num_mode_POS)
#define CSI2_DEV_VPG_PKT_CFG__vpg_line_num_mode_CLEAR                               (~CSI2_DEV_VPG_PKT_CFG__vpg_line_num_mode_MASK)
#define CSI2_DEV_VPG_PKT_CFG__vpg_line_num_mode_RESET                               0x0

/* Field vpg_hsync_pkt_en definitions */
#define CSI2_DEV_VPG_PKT_CFG__vpg_hsync_pkt_en_POS                                  8
#define CSI2_DEV_VPG_PKT_CFG__vpg_hsync_pkt_en_WIDTH                                1
#define CSI2_DEV_VPG_PKT_CFG__vpg_hsync_pkt_en_MASK                                 (0x1 << CSI2_DEV_VPG_PKT_CFG__vpg_hsync_pkt_en_POS)
#define CSI2_DEV_VPG_PKT_CFG__vpg_hsync_pkt_en_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_VPG_PKT_CFG__vpg_hsync_pkt_en_POS)
#define CSI2_DEV_VPG_PKT_CFG__vpg_hsync_pkt_en_CLEAR                                (~CSI2_DEV_VPG_PKT_CFG__vpg_hsync_pkt_en_MASK)
#define CSI2_DEV_VPG_PKT_CFG__vpg_hsync_pkt_en_RESET                                0x0

/* Field vpg_vc definitions */
#define CSI2_DEV_VPG_PKT_CFG__vpg_vc_POS                                            6
#define CSI2_DEV_VPG_PKT_CFG__vpg_vc_WIDTH                                          2
#define CSI2_DEV_VPG_PKT_CFG__vpg_vc_MASK                                           (0x3 << CSI2_DEV_VPG_PKT_CFG__vpg_vc_POS)
#define CSI2_DEV_VPG_PKT_CFG__vpg_vc_SET(x)                                         (((x) & 0x3 ) << CSI2_DEV_VPG_PKT_CFG__vpg_vc_POS)
#define CSI2_DEV_VPG_PKT_CFG__vpg_vc_CLEAR                                          (~CSI2_DEV_VPG_PKT_CFG__vpg_vc_MASK)
#define CSI2_DEV_VPG_PKT_CFG__vpg_vc_RESET                                          0x0

/* Field vpg_dt definitions */
#define CSI2_DEV_VPG_PKT_CFG__vpg_dt_POS                                            0
#define CSI2_DEV_VPG_PKT_CFG__vpg_dt_WIDTH                                          6
#define CSI2_DEV_VPG_PKT_CFG__vpg_dt_MASK                                           (0x3f << CSI2_DEV_VPG_PKT_CFG__vpg_dt_POS)
#define CSI2_DEV_VPG_PKT_CFG__vpg_dt_SET(x)                                         (((x) & 0x3f ) << CSI2_DEV_VPG_PKT_CFG__vpg_dt_POS)
#define CSI2_DEV_VPG_PKT_CFG__vpg_dt_CLEAR                                          (~CSI2_DEV_VPG_PKT_CFG__vpg_dt_MASK)
#define CSI2_DEV_VPG_PKT_CFG__vpg_dt_RESET                                          0x0

/* Register VPG_PKT_SIZE */
#define CSI2_DEV_VPG_PKT_SIZE_OFFSET                                                0x210
#define CSI2_DEV_VPG_PKT_SIZE_SIZE                                                  32
#define CSI2_DEV_VPG_PKT_SIZE_RESET                                                 0x0

/* Fields for register VPG_PKT_SIZE */

/* Field reserved_31_14 definitions */
#define CSI2_DEV_VPG_PKT_SIZE__reserved_31_14_POS                                   14
#define CSI2_DEV_VPG_PKT_SIZE__reserved_31_14_WIDTH                                 18
#define CSI2_DEV_VPG_PKT_SIZE__reserved_31_14_MASK                                  (0x3ffff << CSI2_DEV_VPG_PKT_SIZE__reserved_31_14_POS)
#define CSI2_DEV_VPG_PKT_SIZE__reserved_31_14_SET(x)                                (((x) & 0x3ffff ) << CSI2_DEV_VPG_PKT_SIZE__reserved_31_14_POS)
#define CSI2_DEV_VPG_PKT_SIZE__reserved_31_14_CLEAR                                 (~CSI2_DEV_VPG_PKT_SIZE__reserved_31_14_MASK)
#define CSI2_DEV_VPG_PKT_SIZE__reserved_31_14_RESET                                 0x0

/* Field vpg_pkt_size definitions */
#define CSI2_DEV_VPG_PKT_SIZE__vpg_pkt_size_POS                                     0
#define CSI2_DEV_VPG_PKT_SIZE__vpg_pkt_size_WIDTH                                   14
#define CSI2_DEV_VPG_PKT_SIZE__vpg_pkt_size_MASK                                    (0x3fff << CSI2_DEV_VPG_PKT_SIZE__vpg_pkt_size_POS)
#define CSI2_DEV_VPG_PKT_SIZE__vpg_pkt_size_SET(x)                                  (((x) & 0x3fff ) << CSI2_DEV_VPG_PKT_SIZE__vpg_pkt_size_POS)
#define CSI2_DEV_VPG_PKT_SIZE__vpg_pkt_size_CLEAR                                   (~CSI2_DEV_VPG_PKT_SIZE__vpg_pkt_size_MASK)
#define CSI2_DEV_VPG_PKT_SIZE__vpg_pkt_size_RESET                                   0x0

/* Register VPG_HSA_TIME */
#define CSI2_DEV_VPG_HSA_TIME_OFFSET                                                0x214
#define CSI2_DEV_VPG_HSA_TIME_SIZE                                                  32
#define CSI2_DEV_VPG_HSA_TIME_RESET                                                 0x0

/* Fields for register VPG_HSA_TIME */

/* Field reserved_31_12 definitions */
#define CSI2_DEV_VPG_HSA_TIME__reserved_31_12_POS                                   12
#define CSI2_DEV_VPG_HSA_TIME__reserved_31_12_WIDTH                                 20
#define CSI2_DEV_VPG_HSA_TIME__reserved_31_12_MASK                                  (0xfffff << CSI2_DEV_VPG_HSA_TIME__reserved_31_12_POS)
#define CSI2_DEV_VPG_HSA_TIME__reserved_31_12_SET(x)                                (((x) & 0xfffff ) << CSI2_DEV_VPG_HSA_TIME__reserved_31_12_POS)
#define CSI2_DEV_VPG_HSA_TIME__reserved_31_12_CLEAR                                 (~CSI2_DEV_VPG_HSA_TIME__reserved_31_12_MASK)
#define CSI2_DEV_VPG_HSA_TIME__reserved_31_12_RESET                                 0x0

/* Field vpg_hsa_time definitions */
#define CSI2_DEV_VPG_HSA_TIME__vpg_hsa_time_POS                                     0
#define CSI2_DEV_VPG_HSA_TIME__vpg_hsa_time_WIDTH                                   12
#define CSI2_DEV_VPG_HSA_TIME__vpg_hsa_time_MASK                                    (0xfff << CSI2_DEV_VPG_HSA_TIME__vpg_hsa_time_POS)
#define CSI2_DEV_VPG_HSA_TIME__vpg_hsa_time_SET(x)                                  (((x) & 0xfff ) << CSI2_DEV_VPG_HSA_TIME__vpg_hsa_time_POS)
#define CSI2_DEV_VPG_HSA_TIME__vpg_hsa_time_CLEAR                                   (~CSI2_DEV_VPG_HSA_TIME__vpg_hsa_time_MASK)
#define CSI2_DEV_VPG_HSA_TIME__vpg_hsa_time_RESET                                   0x0

/* Register VPG_HBP_TIME */
#define CSI2_DEV_VPG_HBP_TIME_OFFSET                                                0x218
#define CSI2_DEV_VPG_HBP_TIME_SIZE                                                  32
#define CSI2_DEV_VPG_HBP_TIME_RESET                                                 0x0

/* Fields for register VPG_HBP_TIME */

/* Field reserved_31_12 definitions */
#define CSI2_DEV_VPG_HBP_TIME__reserved_31_12_POS                                   12
#define CSI2_DEV_VPG_HBP_TIME__reserved_31_12_WIDTH                                 20
#define CSI2_DEV_VPG_HBP_TIME__reserved_31_12_MASK                                  (0xfffff << CSI2_DEV_VPG_HBP_TIME__reserved_31_12_POS)
#define CSI2_DEV_VPG_HBP_TIME__reserved_31_12_SET(x)                                (((x) & 0xfffff ) << CSI2_DEV_VPG_HBP_TIME__reserved_31_12_POS)
#define CSI2_DEV_VPG_HBP_TIME__reserved_31_12_CLEAR                                 (~CSI2_DEV_VPG_HBP_TIME__reserved_31_12_MASK)
#define CSI2_DEV_VPG_HBP_TIME__reserved_31_12_RESET                                 0x0

/* Field vpg_hbp_time definitions */
#define CSI2_DEV_VPG_HBP_TIME__vpg_hbp_time_POS                                     0
#define CSI2_DEV_VPG_HBP_TIME__vpg_hbp_time_WIDTH                                   12
#define CSI2_DEV_VPG_HBP_TIME__vpg_hbp_time_MASK                                    (0xfff << CSI2_DEV_VPG_HBP_TIME__vpg_hbp_time_POS)
#define CSI2_DEV_VPG_HBP_TIME__vpg_hbp_time_SET(x)                                  (((x) & 0xfff ) << CSI2_DEV_VPG_HBP_TIME__vpg_hbp_time_POS)
#define CSI2_DEV_VPG_HBP_TIME__vpg_hbp_time_CLEAR                                   (~CSI2_DEV_VPG_HBP_TIME__vpg_hbp_time_MASK)
#define CSI2_DEV_VPG_HBP_TIME__vpg_hbp_time_RESET                                   0x0

/* Register VPG_HLINE_TIME */
#define CSI2_DEV_VPG_HLINE_TIME_OFFSET                                              0x21c
#define CSI2_DEV_VPG_HLINE_TIME_SIZE                                                32
#define CSI2_DEV_VPG_HLINE_TIME_RESET                                               0x0

/* Fields for register VPG_HLINE_TIME */

/* Field reserved_31_15 definitions */
#define CSI2_DEV_VPG_HLINE_TIME__reserved_31_15_POS                                 15
#define CSI2_DEV_VPG_HLINE_TIME__reserved_31_15_WIDTH                               17
#define CSI2_DEV_VPG_HLINE_TIME__reserved_31_15_MASK                                (0x1ffff << CSI2_DEV_VPG_HLINE_TIME__reserved_31_15_POS)
#define CSI2_DEV_VPG_HLINE_TIME__reserved_31_15_SET(x)                              (((x) & 0x1ffff ) << CSI2_DEV_VPG_HLINE_TIME__reserved_31_15_POS)
#define CSI2_DEV_VPG_HLINE_TIME__reserved_31_15_CLEAR                               (~CSI2_DEV_VPG_HLINE_TIME__reserved_31_15_MASK)
#define CSI2_DEV_VPG_HLINE_TIME__reserved_31_15_RESET                               0x0

/* Field vpg_hline_time definitions */
#define CSI2_DEV_VPG_HLINE_TIME__vpg_hline_time_POS                                 0
#define CSI2_DEV_VPG_HLINE_TIME__vpg_hline_time_WIDTH                               15
#define CSI2_DEV_VPG_HLINE_TIME__vpg_hline_time_MASK                                (0x7fff << CSI2_DEV_VPG_HLINE_TIME__vpg_hline_time_POS)
#define CSI2_DEV_VPG_HLINE_TIME__vpg_hline_time_SET(x)                              (((x) & 0x7fff ) << CSI2_DEV_VPG_HLINE_TIME__vpg_hline_time_POS)
#define CSI2_DEV_VPG_HLINE_TIME__vpg_hline_time_CLEAR                               (~CSI2_DEV_VPG_HLINE_TIME__vpg_hline_time_MASK)
#define CSI2_DEV_VPG_HLINE_TIME__vpg_hline_time_RESET                               0x0

/* Register VPG_VSA_LINES */
#define CSI2_DEV_VPG_VSA_LINES_OFFSET                                               0x220
#define CSI2_DEV_VPG_VSA_LINES_SIZE                                                 32
#define CSI2_DEV_VPG_VSA_LINES_RESET                                                0x0

/* Fields for register VPG_VSA_LINES */

/* Field reserved_31_10 definitions */
#define CSI2_DEV_VPG_VSA_LINES__reserved_31_10_POS                                  10
#define CSI2_DEV_VPG_VSA_LINES__reserved_31_10_WIDTH                                22
#define CSI2_DEV_VPG_VSA_LINES__reserved_31_10_MASK                                 (0x3fffff << CSI2_DEV_VPG_VSA_LINES__reserved_31_10_POS)
#define CSI2_DEV_VPG_VSA_LINES__reserved_31_10_SET(x)                               (((x) & 0x3fffff ) << CSI2_DEV_VPG_VSA_LINES__reserved_31_10_POS)
#define CSI2_DEV_VPG_VSA_LINES__reserved_31_10_CLEAR                                (~CSI2_DEV_VPG_VSA_LINES__reserved_31_10_MASK)
#define CSI2_DEV_VPG_VSA_LINES__reserved_31_10_RESET                                0x0

/* Field vpg_vsa_lines definitions */
#define CSI2_DEV_VPG_VSA_LINES__vpg_vsa_lines_POS                                   0
#define CSI2_DEV_VPG_VSA_LINES__vpg_vsa_lines_WIDTH                                 10
#define CSI2_DEV_VPG_VSA_LINES__vpg_vsa_lines_MASK                                  (0x3ff << CSI2_DEV_VPG_VSA_LINES__vpg_vsa_lines_POS)
#define CSI2_DEV_VPG_VSA_LINES__vpg_vsa_lines_SET(x)                                (((x) & 0x3ff ) << CSI2_DEV_VPG_VSA_LINES__vpg_vsa_lines_POS)
#define CSI2_DEV_VPG_VSA_LINES__vpg_vsa_lines_CLEAR                                 (~CSI2_DEV_VPG_VSA_LINES__vpg_vsa_lines_MASK)
#define CSI2_DEV_VPG_VSA_LINES__vpg_vsa_lines_RESET                                 0x0

/* Register VPG_VBP_LINES */
#define CSI2_DEV_VPG_VBP_LINES_OFFSET                                               0x224
#define CSI2_DEV_VPG_VBP_LINES_SIZE                                                 32
#define CSI2_DEV_VPG_VBP_LINES_RESET                                                0x0

/* Fields for register VPG_VBP_LINES */

/* Field reserved_31_10 definitions */
#define CSI2_DEV_VPG_VBP_LINES__reserved_31_10_POS                                  10
#define CSI2_DEV_VPG_VBP_LINES__reserved_31_10_WIDTH                                22
#define CSI2_DEV_VPG_VBP_LINES__reserved_31_10_MASK                                 (0x3fffff << CSI2_DEV_VPG_VBP_LINES__reserved_31_10_POS)
#define CSI2_DEV_VPG_VBP_LINES__reserved_31_10_SET(x)                               (((x) & 0x3fffff ) << CSI2_DEV_VPG_VBP_LINES__reserved_31_10_POS)
#define CSI2_DEV_VPG_VBP_LINES__reserved_31_10_CLEAR                                (~CSI2_DEV_VPG_VBP_LINES__reserved_31_10_MASK)
#define CSI2_DEV_VPG_VBP_LINES__reserved_31_10_RESET                                0x0

/* Field vpg_vbp_lines definitions */
#define CSI2_DEV_VPG_VBP_LINES__vpg_vbp_lines_POS                                   0
#define CSI2_DEV_VPG_VBP_LINES__vpg_vbp_lines_WIDTH                                 10
#define CSI2_DEV_VPG_VBP_LINES__vpg_vbp_lines_MASK                                  (0x3ff << CSI2_DEV_VPG_VBP_LINES__vpg_vbp_lines_POS)
#define CSI2_DEV_VPG_VBP_LINES__vpg_vbp_lines_SET(x)                                (((x) & 0x3ff ) << CSI2_DEV_VPG_VBP_LINES__vpg_vbp_lines_POS)
#define CSI2_DEV_VPG_VBP_LINES__vpg_vbp_lines_CLEAR                                 (~CSI2_DEV_VPG_VBP_LINES__vpg_vbp_lines_MASK)
#define CSI2_DEV_VPG_VBP_LINES__vpg_vbp_lines_RESET                                 0x0

/* Register VPG_VFP_LINES */
#define CSI2_DEV_VPG_VFP_LINES_OFFSET                                               0x228
#define CSI2_DEV_VPG_VFP_LINES_SIZE                                                 32
#define CSI2_DEV_VPG_VFP_LINES_RESET                                                0x0

/* Fields for register VPG_VFP_LINES */

/* Field reserved_31_10 definitions */
#define CSI2_DEV_VPG_VFP_LINES__reserved_31_10_POS                                  10
#define CSI2_DEV_VPG_VFP_LINES__reserved_31_10_WIDTH                                22
#define CSI2_DEV_VPG_VFP_LINES__reserved_31_10_MASK                                 (0x3fffff << CSI2_DEV_VPG_VFP_LINES__reserved_31_10_POS)
#define CSI2_DEV_VPG_VFP_LINES__reserved_31_10_SET(x)                               (((x) & 0x3fffff ) << CSI2_DEV_VPG_VFP_LINES__reserved_31_10_POS)
#define CSI2_DEV_VPG_VFP_LINES__reserved_31_10_CLEAR                                (~CSI2_DEV_VPG_VFP_LINES__reserved_31_10_MASK)
#define CSI2_DEV_VPG_VFP_LINES__reserved_31_10_RESET                                0x0

/* Field vpg_vfp_lines definitions */
#define CSI2_DEV_VPG_VFP_LINES__vpg_vfp_lines_POS                                   0
#define CSI2_DEV_VPG_VFP_LINES__vpg_vfp_lines_WIDTH                                 10
#define CSI2_DEV_VPG_VFP_LINES__vpg_vfp_lines_MASK                                  (0x3ff << CSI2_DEV_VPG_VFP_LINES__vpg_vfp_lines_POS)
#define CSI2_DEV_VPG_VFP_LINES__vpg_vfp_lines_SET(x)                                (((x) & 0x3ff ) << CSI2_DEV_VPG_VFP_LINES__vpg_vfp_lines_POS)
#define CSI2_DEV_VPG_VFP_LINES__vpg_vfp_lines_CLEAR                                 (~CSI2_DEV_VPG_VFP_LINES__vpg_vfp_lines_MASK)
#define CSI2_DEV_VPG_VFP_LINES__vpg_vfp_lines_RESET                                 0x0

/* Register VPG_ACT_LINES */
#define CSI2_DEV_VPG_ACT_LINES_OFFSET                                               0x22c
#define CSI2_DEV_VPG_ACT_LINES_SIZE                                                 32
#define CSI2_DEV_VPG_ACT_LINES_RESET                                                0x0

/* Fields for register VPG_ACT_LINES */

/* Field reserved_31_14 definitions */
#define CSI2_DEV_VPG_ACT_LINES__reserved_31_14_POS                                  14
#define CSI2_DEV_VPG_ACT_LINES__reserved_31_14_WIDTH                                18
#define CSI2_DEV_VPG_ACT_LINES__reserved_31_14_MASK                                 (0x3ffff << CSI2_DEV_VPG_ACT_LINES__reserved_31_14_POS)
#define CSI2_DEV_VPG_ACT_LINES__reserved_31_14_SET(x)                               (((x) & 0x3ffff ) << CSI2_DEV_VPG_ACT_LINES__reserved_31_14_POS)
#define CSI2_DEV_VPG_ACT_LINES__reserved_31_14_CLEAR                                (~CSI2_DEV_VPG_ACT_LINES__reserved_31_14_MASK)
#define CSI2_DEV_VPG_ACT_LINES__reserved_31_14_RESET                                0x0

/* Field vpg_act_lines definitions */
#define CSI2_DEV_VPG_ACT_LINES__vpg_act_lines_POS                                   0
#define CSI2_DEV_VPG_ACT_LINES__vpg_act_lines_WIDTH                                 14
#define CSI2_DEV_VPG_ACT_LINES__vpg_act_lines_MASK                                  (0x3fff << CSI2_DEV_VPG_ACT_LINES__vpg_act_lines_POS)
#define CSI2_DEV_VPG_ACT_LINES__vpg_act_lines_SET(x)                                (((x) & 0x3fff ) << CSI2_DEV_VPG_ACT_LINES__vpg_act_lines_POS)
#define CSI2_DEV_VPG_ACT_LINES__vpg_act_lines_CLEAR                                 (~CSI2_DEV_VPG_ACT_LINES__vpg_act_lines_MASK)
#define CSI2_DEV_VPG_ACT_LINES__vpg_act_lines_RESET                                 0x0

/* Register VPG_MAX_FRAME_NUM */
#define CSI2_DEV_VPG_MAX_FRAME_NUM_OFFSET                                           0x230
#define CSI2_DEV_VPG_MAX_FRAME_NUM_SIZE                                             32
#define CSI2_DEV_VPG_MAX_FRAME_NUM_RESET                                            0x0

/* Fields for register VPG_MAX_FRAME_NUM */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_VPG_MAX_FRAME_NUM__reserved_31_16_POS                              16
#define CSI2_DEV_VPG_MAX_FRAME_NUM__reserved_31_16_WIDTH                            16
#define CSI2_DEV_VPG_MAX_FRAME_NUM__reserved_31_16_MASK                             (0xffff << CSI2_DEV_VPG_MAX_FRAME_NUM__reserved_31_16_POS)
#define CSI2_DEV_VPG_MAX_FRAME_NUM__reserved_31_16_SET(x)                           (((x) & 0xffff ) << CSI2_DEV_VPG_MAX_FRAME_NUM__reserved_31_16_POS)
#define CSI2_DEV_VPG_MAX_FRAME_NUM__reserved_31_16_CLEAR                            (~CSI2_DEV_VPG_MAX_FRAME_NUM__reserved_31_16_MASK)
#define CSI2_DEV_VPG_MAX_FRAME_NUM__reserved_31_16_RESET                            0x0

/* Field vpg_max_frame_num definitions */
#define CSI2_DEV_VPG_MAX_FRAME_NUM__vpg_max_frame_num_POS                           0
#define CSI2_DEV_VPG_MAX_FRAME_NUM__vpg_max_frame_num_WIDTH                         16
#define CSI2_DEV_VPG_MAX_FRAME_NUM__vpg_max_frame_num_MASK                          (0xffff << CSI2_DEV_VPG_MAX_FRAME_NUM__vpg_max_frame_num_POS)
#define CSI2_DEV_VPG_MAX_FRAME_NUM__vpg_max_frame_num_SET(x)                        (((x) & 0xffff ) << CSI2_DEV_VPG_MAX_FRAME_NUM__vpg_max_frame_num_POS)
#define CSI2_DEV_VPG_MAX_FRAME_NUM__vpg_max_frame_num_CLEAR                         (~CSI2_DEV_VPG_MAX_FRAME_NUM__vpg_max_frame_num_MASK)
#define CSI2_DEV_VPG_MAX_FRAME_NUM__vpg_max_frame_num_RESET                         0x0

/* Register VPG_START_LINE_NUM */
#define CSI2_DEV_VPG_START_LINE_NUM_OFFSET                                          0x234
#define CSI2_DEV_VPG_START_LINE_NUM_SIZE                                            32
#define CSI2_DEV_VPG_START_LINE_NUM_RESET                                           0x0

/* Fields for register VPG_START_LINE_NUM */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_VPG_START_LINE_NUM__reserved_31_16_POS                             16
#define CSI2_DEV_VPG_START_LINE_NUM__reserved_31_16_WIDTH                           16
#define CSI2_DEV_VPG_START_LINE_NUM__reserved_31_16_MASK                            (0xffff << CSI2_DEV_VPG_START_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_VPG_START_LINE_NUM__reserved_31_16_SET(x)                          (((x) & 0xffff ) << CSI2_DEV_VPG_START_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_VPG_START_LINE_NUM__reserved_31_16_CLEAR                           (~CSI2_DEV_VPG_START_LINE_NUM__reserved_31_16_MASK)
#define CSI2_DEV_VPG_START_LINE_NUM__reserved_31_16_RESET                           0x0

/* Field vpg_start_line_num definitions */
#define CSI2_DEV_VPG_START_LINE_NUM__vpg_start_line_num_POS                         0
#define CSI2_DEV_VPG_START_LINE_NUM__vpg_start_line_num_WIDTH                       16
#define CSI2_DEV_VPG_START_LINE_NUM__vpg_start_line_num_MASK                        (0xffff << CSI2_DEV_VPG_START_LINE_NUM__vpg_start_line_num_POS)
#define CSI2_DEV_VPG_START_LINE_NUM__vpg_start_line_num_SET(x)                      (((x) & 0xffff ) << CSI2_DEV_VPG_START_LINE_NUM__vpg_start_line_num_POS)
#define CSI2_DEV_VPG_START_LINE_NUM__vpg_start_line_num_CLEAR                       (~CSI2_DEV_VPG_START_LINE_NUM__vpg_start_line_num_MASK)
#define CSI2_DEV_VPG_START_LINE_NUM__vpg_start_line_num_RESET                       0x0

/* Register VPG_STEP_LINE_NUM */
#define CSI2_DEV_VPG_STEP_LINE_NUM_OFFSET                                           0x238
#define CSI2_DEV_VPG_STEP_LINE_NUM_SIZE                                             32
#define CSI2_DEV_VPG_STEP_LINE_NUM_RESET                                            0x0

/* Fields for register VPG_STEP_LINE_NUM */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_VPG_STEP_LINE_NUM__reserved_31_16_POS                              16
#define CSI2_DEV_VPG_STEP_LINE_NUM__reserved_31_16_WIDTH                            16
#define CSI2_DEV_VPG_STEP_LINE_NUM__reserved_31_16_MASK                             (0xffff << CSI2_DEV_VPG_STEP_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_VPG_STEP_LINE_NUM__reserved_31_16_SET(x)                           (((x) & 0xffff ) << CSI2_DEV_VPG_STEP_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_VPG_STEP_LINE_NUM__reserved_31_16_CLEAR                            (~CSI2_DEV_VPG_STEP_LINE_NUM__reserved_31_16_MASK)
#define CSI2_DEV_VPG_STEP_LINE_NUM__reserved_31_16_RESET                            0x0

/* Field vpg_step_line_num definitions */
#define CSI2_DEV_VPG_STEP_LINE_NUM__vpg_step_line_num_POS                           0
#define CSI2_DEV_VPG_STEP_LINE_NUM__vpg_step_line_num_WIDTH                         16
#define CSI2_DEV_VPG_STEP_LINE_NUM__vpg_step_line_num_MASK                          (0xffff << CSI2_DEV_VPG_STEP_LINE_NUM__vpg_step_line_num_POS)
#define CSI2_DEV_VPG_STEP_LINE_NUM__vpg_step_line_num_SET(x)                        (((x) & 0xffff ) << CSI2_DEV_VPG_STEP_LINE_NUM__vpg_step_line_num_POS)
#define CSI2_DEV_VPG_STEP_LINE_NUM__vpg_step_line_num_CLEAR                         (~CSI2_DEV_VPG_STEP_LINE_NUM__vpg_step_line_num_MASK)
#define CSI2_DEV_VPG_STEP_LINE_NUM__vpg_step_line_num_RESET                         0x0

/* Register VPG_BK_LINES */
#define CSI2_DEV_VPG_BK_LINES_OFFSET                                                0x23c
#define CSI2_DEV_VPG_BK_LINES_SIZE                                                  32
#define CSI2_DEV_VPG_BK_LINES_RESET                                                 0x0

/* Fields for register VPG_BK_LINES */

/* Field reserved_31_10 definitions */
#define CSI2_DEV_VPG_BK_LINES__reserved_31_10_POS                                   10
#define CSI2_DEV_VPG_BK_LINES__reserved_31_10_WIDTH                                 22
#define CSI2_DEV_VPG_BK_LINES__reserved_31_10_MASK                                  (0x3fffff << CSI2_DEV_VPG_BK_LINES__reserved_31_10_POS)
#define CSI2_DEV_VPG_BK_LINES__reserved_31_10_SET(x)                                (((x) & 0x3fffff ) << CSI2_DEV_VPG_BK_LINES__reserved_31_10_POS)
#define CSI2_DEV_VPG_BK_LINES__reserved_31_10_CLEAR                                 (~CSI2_DEV_VPG_BK_LINES__reserved_31_10_MASK)
#define CSI2_DEV_VPG_BK_LINES__reserved_31_10_RESET                                 0x0

/* Field vpg_bk_lines definitions */
#define CSI2_DEV_VPG_BK_LINES__vpg_bk_lines_POS                                     0
#define CSI2_DEV_VPG_BK_LINES__vpg_bk_lines_WIDTH                                   10
#define CSI2_DEV_VPG_BK_LINES__vpg_bk_lines_MASK                                    (0x3ff << CSI2_DEV_VPG_BK_LINES__vpg_bk_lines_POS)
#define CSI2_DEV_VPG_BK_LINES__vpg_bk_lines_SET(x)                                  (((x) & 0x3ff ) << CSI2_DEV_VPG_BK_LINES__vpg_bk_lines_POS)
#define CSI2_DEV_VPG_BK_LINES__vpg_bk_lines_CLEAR                                   (~CSI2_DEV_VPG_BK_LINES__vpg_bk_lines_MASK)
#define CSI2_DEV_VPG_BK_LINES__vpg_bk_lines_RESET                                   0x0


#ifdef __cplusplus
}
#endif

#endif // _CSI2_DEV_VPG_REGISTERS_H_
