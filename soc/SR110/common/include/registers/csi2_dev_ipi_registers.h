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

#ifndef _CSI2_DEV_IPI_REGISTERS_H_
#define _CSI2_DEV_IPI_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define CSI2_DEV_IPI_S_BASE_ADDRESS                                                 MEMMAP_CSI2_DEV_BASE_ADDRESS
#define CSI2_DEV_IPI_S_END_ADDRESS                                                  MEMMAP_CSI2_DEV_END_ADDRESS

#define CSI2_DEV_IPI_NS_BASE_ADDRESS                                                MEMMAP_CSI2_DEV_NS_BASE_ADDRESS
#define CSI2_DEV_IPI_NS_END_ADDRESS                                                 MEMMAP_CSI2_DEV_NS_END_ADDRESS

#define CSI2_DEV_IPI_BASE_ADDRESS                                                   CSI2_DEV_IPI_S_BASE_ADDRESS
#define CSI2_DEV_IPI_END_ADDRESS                                                    CSI2_DEV_IPI_S_END_ADDRESS

/* Register IPI_PKT_CFG */
#define CSI2_DEV_IPI_PKT_CFG_OFFSET                                                 0x600
#define CSI2_DEV_IPI_PKT_CFG_SIZE                                                   32
#define CSI2_DEV_IPI_PKT_CFG_RESET                                                  0x100

/* Fields for register IPI_PKT_CFG */

/* Field reserved_31_18 definitions */
#define CSI2_DEV_IPI_PKT_CFG__reserved_31_18_POS                                    18
#define CSI2_DEV_IPI_PKT_CFG__reserved_31_18_WIDTH                                  14
#define CSI2_DEV_IPI_PKT_CFG__reserved_31_18_MASK                                   (0x3fff << CSI2_DEV_IPI_PKT_CFG__reserved_31_18_POS)
#define CSI2_DEV_IPI_PKT_CFG__reserved_31_18_SET(x)                                 (((x) & 0x3fff ) << CSI2_DEV_IPI_PKT_CFG__reserved_31_18_POS)
#define CSI2_DEV_IPI_PKT_CFG__reserved_31_18_CLEAR                                  (~CSI2_DEV_IPI_PKT_CFG__reserved_31_18_MASK)
#define CSI2_DEV_IPI_PKT_CFG__reserved_31_18_RESET                                  0x0

/* Field ipi_mode definitions */
#define CSI2_DEV_IPI_PKT_CFG__ipi_mode_POS                                          16
#define CSI2_DEV_IPI_PKT_CFG__ipi_mode_WIDTH                                        2
#define CSI2_DEV_IPI_PKT_CFG__ipi_mode_MASK                                         (0x3 << CSI2_DEV_IPI_PKT_CFG__ipi_mode_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_mode_SET(x)                                       (((x) & 0x3 ) << CSI2_DEV_IPI_PKT_CFG__ipi_mode_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_mode_CLEAR                                        (~CSI2_DEV_IPI_PKT_CFG__ipi_mode_MASK)
#define CSI2_DEV_IPI_PKT_CFG__ipi_mode_RESET                                        0x0

/* Field reserved_15 definitions */
#define CSI2_DEV_IPI_PKT_CFG__reserved_15_POS                                       15
#define CSI2_DEV_IPI_PKT_CFG__reserved_15_WIDTH                                     1
#define CSI2_DEV_IPI_PKT_CFG__reserved_15_MASK                                      (0x1 << CSI2_DEV_IPI_PKT_CFG__reserved_15_POS)
#define CSI2_DEV_IPI_PKT_CFG__reserved_15_SET(x)                                    (((x) & 0x1 ) << CSI2_DEV_IPI_PKT_CFG__reserved_15_POS)
#define CSI2_DEV_IPI_PKT_CFG__reserved_15_CLEAR                                     (~CSI2_DEV_IPI_PKT_CFG__reserved_15_MASK)
#define CSI2_DEV_IPI_PKT_CFG__reserved_15_RESET                                     0x0

/* Field ipi_vcx definitions */
#define CSI2_DEV_IPI_PKT_CFG__ipi_vcx_POS                                           12
#define CSI2_DEV_IPI_PKT_CFG__ipi_vcx_WIDTH                                         3
#define CSI2_DEV_IPI_PKT_CFG__ipi_vcx_MASK                                          (0x7 << CSI2_DEV_IPI_PKT_CFG__ipi_vcx_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_vcx_SET(x)                                        (((x) & 0x7 ) << CSI2_DEV_IPI_PKT_CFG__ipi_vcx_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_vcx_CLEAR                                         (~CSI2_DEV_IPI_PKT_CFG__ipi_vcx_MASK)
#define CSI2_DEV_IPI_PKT_CFG__ipi_vcx_RESET                                         0x0

/* Field ipi_frame_num_mode definitions */
#define CSI2_DEV_IPI_PKT_CFG__ipi_frame_num_mode_POS                                11
#define CSI2_DEV_IPI_PKT_CFG__ipi_frame_num_mode_WIDTH                              1
#define CSI2_DEV_IPI_PKT_CFG__ipi_frame_num_mode_MASK                               (0x1 << CSI2_DEV_IPI_PKT_CFG__ipi_frame_num_mode_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_frame_num_mode_SET(x)                             (((x) & 0x1 ) << CSI2_DEV_IPI_PKT_CFG__ipi_frame_num_mode_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_frame_num_mode_CLEAR                              (~CSI2_DEV_IPI_PKT_CFG__ipi_frame_num_mode_MASK)
#define CSI2_DEV_IPI_PKT_CFG__ipi_frame_num_mode_RESET                              0x0

/* Field ipi_line_num_mode definitions */
#define CSI2_DEV_IPI_PKT_CFG__ipi_line_num_mode_POS                                 9
#define CSI2_DEV_IPI_PKT_CFG__ipi_line_num_mode_WIDTH                               2
#define CSI2_DEV_IPI_PKT_CFG__ipi_line_num_mode_MASK                                (0x3 << CSI2_DEV_IPI_PKT_CFG__ipi_line_num_mode_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_line_num_mode_SET(x)                              (((x) & 0x3 ) << CSI2_DEV_IPI_PKT_CFG__ipi_line_num_mode_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_line_num_mode_CLEAR                               (~CSI2_DEV_IPI_PKT_CFG__ipi_line_num_mode_MASK)
#define CSI2_DEV_IPI_PKT_CFG__ipi_line_num_mode_RESET                               0x0

/* Field ipi_hsync_pkt_en definitions */
#define CSI2_DEV_IPI_PKT_CFG__ipi_hsync_pkt_en_POS                                  8
#define CSI2_DEV_IPI_PKT_CFG__ipi_hsync_pkt_en_WIDTH                                1
#define CSI2_DEV_IPI_PKT_CFG__ipi_hsync_pkt_en_MASK                                 (0x1 << CSI2_DEV_IPI_PKT_CFG__ipi_hsync_pkt_en_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_hsync_pkt_en_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_IPI_PKT_CFG__ipi_hsync_pkt_en_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_hsync_pkt_en_CLEAR                                (~CSI2_DEV_IPI_PKT_CFG__ipi_hsync_pkt_en_MASK)
#define CSI2_DEV_IPI_PKT_CFG__ipi_hsync_pkt_en_RESET                                0x1

/* Field ipi_vc definitions */
#define CSI2_DEV_IPI_PKT_CFG__ipi_vc_POS                                            6
#define CSI2_DEV_IPI_PKT_CFG__ipi_vc_WIDTH                                          2
#define CSI2_DEV_IPI_PKT_CFG__ipi_vc_MASK                                           (0x3 << CSI2_DEV_IPI_PKT_CFG__ipi_vc_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_vc_SET(x)                                         (((x) & 0x3 ) << CSI2_DEV_IPI_PKT_CFG__ipi_vc_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_vc_CLEAR                                          (~CSI2_DEV_IPI_PKT_CFG__ipi_vc_MASK)
#define CSI2_DEV_IPI_PKT_CFG__ipi_vc_RESET                                          0x0

/* Field ipi_dt definitions */
#define CSI2_DEV_IPI_PKT_CFG__ipi_dt_POS                                            0
#define CSI2_DEV_IPI_PKT_CFG__ipi_dt_WIDTH                                          6
#define CSI2_DEV_IPI_PKT_CFG__ipi_dt_MASK                                           (0x3f << CSI2_DEV_IPI_PKT_CFG__ipi_dt_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_dt_SET(x)                                         (((x) & 0x3f ) << CSI2_DEV_IPI_PKT_CFG__ipi_dt_POS)
#define CSI2_DEV_IPI_PKT_CFG__ipi_dt_CLEAR                                          (~CSI2_DEV_IPI_PKT_CFG__ipi_dt_MASK)
#define CSI2_DEV_IPI_PKT_CFG__ipi_dt_RESET                                          0x0

/* Register IPI_PIXELS */
#define CSI2_DEV_IPI_PIXELS_OFFSET                                                  0x604
#define CSI2_DEV_IPI_PIXELS_SIZE                                                    32
#define CSI2_DEV_IPI_PIXELS_RESET                                                   0x0

/* Fields for register IPI_PIXELS */

/* Field reserved_31_17 definitions */
#define CSI2_DEV_IPI_PIXELS__reserved_31_17_POS                                     17
#define CSI2_DEV_IPI_PIXELS__reserved_31_17_WIDTH                                   15
#define CSI2_DEV_IPI_PIXELS__reserved_31_17_MASK                                    (0x7fff << CSI2_DEV_IPI_PIXELS__reserved_31_17_POS)
#define CSI2_DEV_IPI_PIXELS__reserved_31_17_SET(x)                                  (((x) & 0x7fff ) << CSI2_DEV_IPI_PIXELS__reserved_31_17_POS)
#define CSI2_DEV_IPI_PIXELS__reserved_31_17_CLEAR                                   (~CSI2_DEV_IPI_PIXELS__reserved_31_17_MASK)
#define CSI2_DEV_IPI_PIXELS__reserved_31_17_RESET                                   0x0

/* Field ipi_pixels definitions */
#define CSI2_DEV_IPI_PIXELS__ipi_pixels_POS                                         0
#define CSI2_DEV_IPI_PIXELS__ipi_pixels_WIDTH                                       17
#define CSI2_DEV_IPI_PIXELS__ipi_pixels_MASK                                        (0x1ffff << CSI2_DEV_IPI_PIXELS__ipi_pixels_POS)
#define CSI2_DEV_IPI_PIXELS__ipi_pixels_SET(x)                                      (((x) & 0x1ffff ) << CSI2_DEV_IPI_PIXELS__ipi_pixels_POS)
#define CSI2_DEV_IPI_PIXELS__ipi_pixels_CLEAR                                       (~CSI2_DEV_IPI_PIXELS__ipi_pixels_MASK)
#define CSI2_DEV_IPI_PIXELS__ipi_pixels_RESET                                       0x0

/* Register IPI_MAX_FRAME_NUM */
#define CSI2_DEV_IPI_MAX_FRAME_NUM_OFFSET                                           0x608
#define CSI2_DEV_IPI_MAX_FRAME_NUM_SIZE                                             32
#define CSI2_DEV_IPI_MAX_FRAME_NUM_RESET                                            0x0

/* Fields for register IPI_MAX_FRAME_NUM */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_IPI_MAX_FRAME_NUM__reserved_31_16_POS                              16
#define CSI2_DEV_IPI_MAX_FRAME_NUM__reserved_31_16_WIDTH                            16
#define CSI2_DEV_IPI_MAX_FRAME_NUM__reserved_31_16_MASK                             (0xffff << CSI2_DEV_IPI_MAX_FRAME_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI_MAX_FRAME_NUM__reserved_31_16_SET(x)                           (((x) & 0xffff ) << CSI2_DEV_IPI_MAX_FRAME_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI_MAX_FRAME_NUM__reserved_31_16_CLEAR                            (~CSI2_DEV_IPI_MAX_FRAME_NUM__reserved_31_16_MASK)
#define CSI2_DEV_IPI_MAX_FRAME_NUM__reserved_31_16_RESET                            0x0

/* Field ipi_max_frame_num definitions */
#define CSI2_DEV_IPI_MAX_FRAME_NUM__ipi_max_frame_num_POS                           0
#define CSI2_DEV_IPI_MAX_FRAME_NUM__ipi_max_frame_num_WIDTH                         16
#define CSI2_DEV_IPI_MAX_FRAME_NUM__ipi_max_frame_num_MASK                          (0xffff << CSI2_DEV_IPI_MAX_FRAME_NUM__ipi_max_frame_num_POS)
#define CSI2_DEV_IPI_MAX_FRAME_NUM__ipi_max_frame_num_SET(x)                        (((x) & 0xffff ) << CSI2_DEV_IPI_MAX_FRAME_NUM__ipi_max_frame_num_POS)
#define CSI2_DEV_IPI_MAX_FRAME_NUM__ipi_max_frame_num_CLEAR                         (~CSI2_DEV_IPI_MAX_FRAME_NUM__ipi_max_frame_num_MASK)
#define CSI2_DEV_IPI_MAX_FRAME_NUM__ipi_max_frame_num_RESET                         0x0

/* Register IPI_START_LINE_NUM */
#define CSI2_DEV_IPI_START_LINE_NUM_OFFSET                                          0x60c
#define CSI2_DEV_IPI_START_LINE_NUM_SIZE                                            32
#define CSI2_DEV_IPI_START_LINE_NUM_RESET                                           0x0

/* Fields for register IPI_START_LINE_NUM */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_IPI_START_LINE_NUM__reserved_31_16_POS                             16
#define CSI2_DEV_IPI_START_LINE_NUM__reserved_31_16_WIDTH                           16
#define CSI2_DEV_IPI_START_LINE_NUM__reserved_31_16_MASK                            (0xffff << CSI2_DEV_IPI_START_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI_START_LINE_NUM__reserved_31_16_SET(x)                          (((x) & 0xffff ) << CSI2_DEV_IPI_START_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI_START_LINE_NUM__reserved_31_16_CLEAR                           (~CSI2_DEV_IPI_START_LINE_NUM__reserved_31_16_MASK)
#define CSI2_DEV_IPI_START_LINE_NUM__reserved_31_16_RESET                           0x0

/* Field ipi_start_line_num definitions */
#define CSI2_DEV_IPI_START_LINE_NUM__ipi_start_line_num_POS                         0
#define CSI2_DEV_IPI_START_LINE_NUM__ipi_start_line_num_WIDTH                       16
#define CSI2_DEV_IPI_START_LINE_NUM__ipi_start_line_num_MASK                        (0xffff << CSI2_DEV_IPI_START_LINE_NUM__ipi_start_line_num_POS)
#define CSI2_DEV_IPI_START_LINE_NUM__ipi_start_line_num_SET(x)                      (((x) & 0xffff ) << CSI2_DEV_IPI_START_LINE_NUM__ipi_start_line_num_POS)
#define CSI2_DEV_IPI_START_LINE_NUM__ipi_start_line_num_CLEAR                       (~CSI2_DEV_IPI_START_LINE_NUM__ipi_start_line_num_MASK)
#define CSI2_DEV_IPI_START_LINE_NUM__ipi_start_line_num_RESET                       0x0

/* Register IPI_STEP_LINE_NUM */
#define CSI2_DEV_IPI_STEP_LINE_NUM_OFFSET                                           0x610
#define CSI2_DEV_IPI_STEP_LINE_NUM_SIZE                                             32
#define CSI2_DEV_IPI_STEP_LINE_NUM_RESET                                            0x0

/* Fields for register IPI_STEP_LINE_NUM */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_IPI_STEP_LINE_NUM__reserved_31_16_POS                              16
#define CSI2_DEV_IPI_STEP_LINE_NUM__reserved_31_16_WIDTH                            16
#define CSI2_DEV_IPI_STEP_LINE_NUM__reserved_31_16_MASK                             (0xffff << CSI2_DEV_IPI_STEP_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI_STEP_LINE_NUM__reserved_31_16_SET(x)                           (((x) & 0xffff ) << CSI2_DEV_IPI_STEP_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI_STEP_LINE_NUM__reserved_31_16_CLEAR                            (~CSI2_DEV_IPI_STEP_LINE_NUM__reserved_31_16_MASK)
#define CSI2_DEV_IPI_STEP_LINE_NUM__reserved_31_16_RESET                            0x0

/* Field ipi_step_line_num definitions */
#define CSI2_DEV_IPI_STEP_LINE_NUM__ipi_step_line_num_POS                           0
#define CSI2_DEV_IPI_STEP_LINE_NUM__ipi_step_line_num_WIDTH                         16
#define CSI2_DEV_IPI_STEP_LINE_NUM__ipi_step_line_num_MASK                          (0xffff << CSI2_DEV_IPI_STEP_LINE_NUM__ipi_step_line_num_POS)
#define CSI2_DEV_IPI_STEP_LINE_NUM__ipi_step_line_num_SET(x)                        (((x) & 0xffff ) << CSI2_DEV_IPI_STEP_LINE_NUM__ipi_step_line_num_POS)
#define CSI2_DEV_IPI_STEP_LINE_NUM__ipi_step_line_num_CLEAR                         (~CSI2_DEV_IPI_STEP_LINE_NUM__ipi_step_line_num_MASK)
#define CSI2_DEV_IPI_STEP_LINE_NUM__ipi_step_line_num_RESET                         0x0

/* Register IPI_LINES */
#define CSI2_DEV_IPI_LINES_OFFSET                                                   0x614
#define CSI2_DEV_IPI_LINES_SIZE                                                     32
#define CSI2_DEV_IPI_LINES_RESET                                                    0x0

/* Fields for register IPI_LINES */

/* Field reserved_31_17 definitions */
#define CSI2_DEV_IPI_LINES__reserved_31_17_POS                                      17
#define CSI2_DEV_IPI_LINES__reserved_31_17_WIDTH                                    15
#define CSI2_DEV_IPI_LINES__reserved_31_17_MASK                                     (0x7fff << CSI2_DEV_IPI_LINES__reserved_31_17_POS)
#define CSI2_DEV_IPI_LINES__reserved_31_17_SET(x)                                   (((x) & 0x7fff ) << CSI2_DEV_IPI_LINES__reserved_31_17_POS)
#define CSI2_DEV_IPI_LINES__reserved_31_17_CLEAR                                    (~CSI2_DEV_IPI_LINES__reserved_31_17_MASK)
#define CSI2_DEV_IPI_LINES__reserved_31_17_RESET                                    0x0

/* Field ipi_lines definitions */
#define CSI2_DEV_IPI_LINES__ipi_lines_POS                                           0
#define CSI2_DEV_IPI_LINES__ipi_lines_WIDTH                                         17
#define CSI2_DEV_IPI_LINES__ipi_lines_MASK                                          (0x1ffff << CSI2_DEV_IPI_LINES__ipi_lines_POS)
#define CSI2_DEV_IPI_LINES__ipi_lines_SET(x)                                        (((x) & 0x1ffff ) << CSI2_DEV_IPI_LINES__ipi_lines_POS)
#define CSI2_DEV_IPI_LINES__ipi_lines_CLEAR                                         (~CSI2_DEV_IPI_LINES__ipi_lines_MASK)
#define CSI2_DEV_IPI_LINES__ipi_lines_RESET                                         0x0

/* Register IPI_DATA_SEND_START */
#define CSI2_DEV_IPI_DATA_SEND_START_OFFSET                                         0x618
#define CSI2_DEV_IPI_DATA_SEND_START_SIZE                                           32
#define CSI2_DEV_IPI_DATA_SEND_START_RESET                                          0x0

/* Fields for register IPI_DATA_SEND_START */

/* Field reserved_31_17 definitions */
#define CSI2_DEV_IPI_DATA_SEND_START__reserved_31_17_POS                            17
#define CSI2_DEV_IPI_DATA_SEND_START__reserved_31_17_WIDTH                          15
#define CSI2_DEV_IPI_DATA_SEND_START__reserved_31_17_MASK                           (0x7fff << CSI2_DEV_IPI_DATA_SEND_START__reserved_31_17_POS)
#define CSI2_DEV_IPI_DATA_SEND_START__reserved_31_17_SET(x)                         (((x) & 0x7fff ) << CSI2_DEV_IPI_DATA_SEND_START__reserved_31_17_POS)
#define CSI2_DEV_IPI_DATA_SEND_START__reserved_31_17_CLEAR                          (~CSI2_DEV_IPI_DATA_SEND_START__reserved_31_17_MASK)
#define CSI2_DEV_IPI_DATA_SEND_START__reserved_31_17_RESET                          0x0

/* Field ipi_data_send_start definitions */
#define CSI2_DEV_IPI_DATA_SEND_START__ipi_data_send_start_POS                       0
#define CSI2_DEV_IPI_DATA_SEND_START__ipi_data_send_start_WIDTH                     17
#define CSI2_DEV_IPI_DATA_SEND_START__ipi_data_send_start_MASK                      (0x1ffff << CSI2_DEV_IPI_DATA_SEND_START__ipi_data_send_start_POS)
#define CSI2_DEV_IPI_DATA_SEND_START__ipi_data_send_start_SET(x)                    (((x) & 0x1ffff ) << CSI2_DEV_IPI_DATA_SEND_START__ipi_data_send_start_POS)
#define CSI2_DEV_IPI_DATA_SEND_START__ipi_data_send_start_CLEAR                     (~CSI2_DEV_IPI_DATA_SEND_START__ipi_data_send_start_MASK)
#define CSI2_DEV_IPI_DATA_SEND_START__ipi_data_send_start_RESET                     0x0

/* Register IPI_FIFO_STATUS */
#define CSI2_DEV_IPI_FIFO_STATUS_OFFSET                                             0x61c
#define CSI2_DEV_IPI_FIFO_STATUS_SIZE                                               32
#define CSI2_DEV_IPI_FIFO_STATUS_RESET                                              0x0

/* Fields for register IPI_FIFO_STATUS */

/* Field reserved_31_4 definitions */
#define CSI2_DEV_IPI_FIFO_STATUS__reserved_31_4_POS                                 4
#define CSI2_DEV_IPI_FIFO_STATUS__reserved_31_4_WIDTH                               28
#define CSI2_DEV_IPI_FIFO_STATUS__reserved_31_4_MASK                                (0xfffffff << CSI2_DEV_IPI_FIFO_STATUS__reserved_31_4_POS)
#define CSI2_DEV_IPI_FIFO_STATUS__reserved_31_4_SET(x)                              (((x) & 0xfffffff ) << CSI2_DEV_IPI_FIFO_STATUS__reserved_31_4_POS)
#define CSI2_DEV_IPI_FIFO_STATUS__reserved_31_4_CLEAR                               (~CSI2_DEV_IPI_FIFO_STATUS__reserved_31_4_MASK)
#define CSI2_DEV_IPI_FIFO_STATUS__reserved_31_4_RESET                               0x0

/* Field ipi_pl_fifo_full definitions */
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_full_POS                              3
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_full_WIDTH                            1
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_full_MASK                             (0x1 << CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_full_POS)
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_full_SET(x)                           (((x) & 0x1 ) << CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_full_POS)
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_full_CLEAR                            (~CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_full_MASK)
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_full_RESET                            0x0

/* Field ipi_hd_fifo_full definitions */
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_full_POS                              2
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_full_WIDTH                            1
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_full_MASK                             (0x1 << CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_full_POS)
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_full_SET(x)                           (((x) & 0x1 ) << CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_full_POS)
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_full_CLEAR                            (~CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_full_MASK)
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_full_RESET                            0x0

/* Field ipi_pl_fifo_emptyz definitions */
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_emptyz_POS                            1
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_emptyz_WIDTH                          1
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_emptyz_MASK                           (0x1 << CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_emptyz_POS)
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_emptyz_SET(x)                         (((x) & 0x1 ) << CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_emptyz_POS)
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_emptyz_CLEAR                          (~CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_emptyz_MASK)
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_pl_fifo_emptyz_RESET                          0x0

/* Field ipi_hd_fifo_emptyz definitions */
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_emptyz_POS                            0
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_emptyz_WIDTH                          1
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_emptyz_MASK                           (0x1 << CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_emptyz_POS)
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_emptyz_SET(x)                         (((x) & 0x1 ) << CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_emptyz_POS)
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_emptyz_CLEAR                          (~CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_emptyz_MASK)
#define CSI2_DEV_IPI_FIFO_STATUS__ipi_hd_fifo_emptyz_RESET                          0x0

/* Register IPI2_PKT_CFG */
#define CSI2_DEV_IPI2_PKT_CFG_OFFSET                                                0x680
#define CSI2_DEV_IPI2_PKT_CFG_SIZE                                                  32
#define CSI2_DEV_IPI2_PKT_CFG_RESET                                                 0x100

/* Fields for register IPI2_PKT_CFG */

/* Field reserved_31_18 definitions */
#define CSI2_DEV_IPI2_PKT_CFG__reserved_31_18_POS                                   18
#define CSI2_DEV_IPI2_PKT_CFG__reserved_31_18_WIDTH                                 14
#define CSI2_DEV_IPI2_PKT_CFG__reserved_31_18_MASK                                  (0x3fff << CSI2_DEV_IPI2_PKT_CFG__reserved_31_18_POS)
#define CSI2_DEV_IPI2_PKT_CFG__reserved_31_18_SET(x)                                (((x) & 0x3fff ) << CSI2_DEV_IPI2_PKT_CFG__reserved_31_18_POS)
#define CSI2_DEV_IPI2_PKT_CFG__reserved_31_18_CLEAR                                 (~CSI2_DEV_IPI2_PKT_CFG__reserved_31_18_MASK)
#define CSI2_DEV_IPI2_PKT_CFG__reserved_31_18_RESET                                 0x0

/* Field ipi2_mode definitions */
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_mode_POS                                        16
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_mode_WIDTH                                      2
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_mode_MASK                                       (0x3 << CSI2_DEV_IPI2_PKT_CFG__ipi2_mode_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_mode_SET(x)                                     (((x) & 0x3 ) << CSI2_DEV_IPI2_PKT_CFG__ipi2_mode_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_mode_CLEAR                                      (~CSI2_DEV_IPI2_PKT_CFG__ipi2_mode_MASK)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_mode_RESET                                      0x0

/* Field reserved_15 definitions */
#define CSI2_DEV_IPI2_PKT_CFG__reserved_15_POS                                      15
#define CSI2_DEV_IPI2_PKT_CFG__reserved_15_WIDTH                                    1
#define CSI2_DEV_IPI2_PKT_CFG__reserved_15_MASK                                     (0x1 << CSI2_DEV_IPI2_PKT_CFG__reserved_15_POS)
#define CSI2_DEV_IPI2_PKT_CFG__reserved_15_SET(x)                                   (((x) & 0x1 ) << CSI2_DEV_IPI2_PKT_CFG__reserved_15_POS)
#define CSI2_DEV_IPI2_PKT_CFG__reserved_15_CLEAR                                    (~CSI2_DEV_IPI2_PKT_CFG__reserved_15_MASK)
#define CSI2_DEV_IPI2_PKT_CFG__reserved_15_RESET                                    0x0

/* Field ipi2_vcx definitions */
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_vcx_POS                                         12
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_vcx_WIDTH                                       3
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_vcx_MASK                                        (0x7 << CSI2_DEV_IPI2_PKT_CFG__ipi2_vcx_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_vcx_SET(x)                                      (((x) & 0x7 ) << CSI2_DEV_IPI2_PKT_CFG__ipi2_vcx_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_vcx_CLEAR                                       (~CSI2_DEV_IPI2_PKT_CFG__ipi2_vcx_MASK)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_vcx_RESET                                       0x0

/* Field ipi2_frame_num_mode definitions */
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_frame_num_mode_POS                              11
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_frame_num_mode_WIDTH                            1
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_frame_num_mode_MASK                             (0x1 << CSI2_DEV_IPI2_PKT_CFG__ipi2_frame_num_mode_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_frame_num_mode_SET(x)                           (((x) & 0x1 ) << CSI2_DEV_IPI2_PKT_CFG__ipi2_frame_num_mode_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_frame_num_mode_CLEAR                            (~CSI2_DEV_IPI2_PKT_CFG__ipi2_frame_num_mode_MASK)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_frame_num_mode_RESET                            0x0

/* Field ipi2_line_num_mode definitions */
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_line_num_mode_POS                               9
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_line_num_mode_WIDTH                             2
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_line_num_mode_MASK                              (0x3 << CSI2_DEV_IPI2_PKT_CFG__ipi2_line_num_mode_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_line_num_mode_SET(x)                            (((x) & 0x3 ) << CSI2_DEV_IPI2_PKT_CFG__ipi2_line_num_mode_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_line_num_mode_CLEAR                             (~CSI2_DEV_IPI2_PKT_CFG__ipi2_line_num_mode_MASK)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_line_num_mode_RESET                             0x0

/* Field ipi2_hsync_pkt_en definitions */
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_hsync_pkt_en_POS                                8
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_hsync_pkt_en_WIDTH                              1
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_hsync_pkt_en_MASK                               (0x1 << CSI2_DEV_IPI2_PKT_CFG__ipi2_hsync_pkt_en_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_hsync_pkt_en_SET(x)                             (((x) & 0x1 ) << CSI2_DEV_IPI2_PKT_CFG__ipi2_hsync_pkt_en_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_hsync_pkt_en_CLEAR                              (~CSI2_DEV_IPI2_PKT_CFG__ipi2_hsync_pkt_en_MASK)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_hsync_pkt_en_RESET                              0x1

/* Field ipi2_vc definitions */
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_vc_POS                                          6
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_vc_WIDTH                                        2
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_vc_MASK                                         (0x3 << CSI2_DEV_IPI2_PKT_CFG__ipi2_vc_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_vc_SET(x)                                       (((x) & 0x3 ) << CSI2_DEV_IPI2_PKT_CFG__ipi2_vc_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_vc_CLEAR                                        (~CSI2_DEV_IPI2_PKT_CFG__ipi2_vc_MASK)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_vc_RESET                                        0x0

/* Field ipi2_dt definitions */
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_dt_POS                                          0
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_dt_WIDTH                                        6
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_dt_MASK                                         (0x3f << CSI2_DEV_IPI2_PKT_CFG__ipi2_dt_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_dt_SET(x)                                       (((x) & 0x3f ) << CSI2_DEV_IPI2_PKT_CFG__ipi2_dt_POS)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_dt_CLEAR                                        (~CSI2_DEV_IPI2_PKT_CFG__ipi2_dt_MASK)
#define CSI2_DEV_IPI2_PKT_CFG__ipi2_dt_RESET                                        0x0

/* Register IPI2_PIXELS */
#define CSI2_DEV_IPI2_PIXELS_OFFSET                                                 0x684
#define CSI2_DEV_IPI2_PIXELS_SIZE                                                   32
#define CSI2_DEV_IPI2_PIXELS_RESET                                                  0x0

/* Fields for register IPI2_PIXELS */

/* Field reserved_31_17 definitions */
#define CSI2_DEV_IPI2_PIXELS__reserved_31_17_POS                                    17
#define CSI2_DEV_IPI2_PIXELS__reserved_31_17_WIDTH                                  15
#define CSI2_DEV_IPI2_PIXELS__reserved_31_17_MASK                                   (0x7fff << CSI2_DEV_IPI2_PIXELS__reserved_31_17_POS)
#define CSI2_DEV_IPI2_PIXELS__reserved_31_17_SET(x)                                 (((x) & 0x7fff ) << CSI2_DEV_IPI2_PIXELS__reserved_31_17_POS)
#define CSI2_DEV_IPI2_PIXELS__reserved_31_17_CLEAR                                  (~CSI2_DEV_IPI2_PIXELS__reserved_31_17_MASK)
#define CSI2_DEV_IPI2_PIXELS__reserved_31_17_RESET                                  0x0

/* Field ipi2_pixels definitions */
#define CSI2_DEV_IPI2_PIXELS__ipi2_pixels_POS                                       0
#define CSI2_DEV_IPI2_PIXELS__ipi2_pixels_WIDTH                                     17
#define CSI2_DEV_IPI2_PIXELS__ipi2_pixels_MASK                                      (0x1ffff << CSI2_DEV_IPI2_PIXELS__ipi2_pixels_POS)
#define CSI2_DEV_IPI2_PIXELS__ipi2_pixels_SET(x)                                    (((x) & 0x1ffff ) << CSI2_DEV_IPI2_PIXELS__ipi2_pixels_POS)
#define CSI2_DEV_IPI2_PIXELS__ipi2_pixels_CLEAR                                     (~CSI2_DEV_IPI2_PIXELS__ipi2_pixels_MASK)
#define CSI2_DEV_IPI2_PIXELS__ipi2_pixels_RESET                                     0x0

/* Register IPI2_MAX_FRAME_NUM */
#define CSI2_DEV_IPI2_MAX_FRAME_NUM_OFFSET                                          0x688
#define CSI2_DEV_IPI2_MAX_FRAME_NUM_SIZE                                            32
#define CSI2_DEV_IPI2_MAX_FRAME_NUM_RESET                                           0x0

/* Fields for register IPI2_MAX_FRAME_NUM */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_IPI2_MAX_FRAME_NUM__reserved_31_16_POS                             16
#define CSI2_DEV_IPI2_MAX_FRAME_NUM__reserved_31_16_WIDTH                           16
#define CSI2_DEV_IPI2_MAX_FRAME_NUM__reserved_31_16_MASK                            (0xffff << CSI2_DEV_IPI2_MAX_FRAME_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI2_MAX_FRAME_NUM__reserved_31_16_SET(x)                          (((x) & 0xffff ) << CSI2_DEV_IPI2_MAX_FRAME_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI2_MAX_FRAME_NUM__reserved_31_16_CLEAR                           (~CSI2_DEV_IPI2_MAX_FRAME_NUM__reserved_31_16_MASK)
#define CSI2_DEV_IPI2_MAX_FRAME_NUM__reserved_31_16_RESET                           0x0

/* Field ipi2_max_frame_num definitions */
#define CSI2_DEV_IPI2_MAX_FRAME_NUM__ipi2_max_frame_num_POS                         0
#define CSI2_DEV_IPI2_MAX_FRAME_NUM__ipi2_max_frame_num_WIDTH                       16
#define CSI2_DEV_IPI2_MAX_FRAME_NUM__ipi2_max_frame_num_MASK                        (0xffff << CSI2_DEV_IPI2_MAX_FRAME_NUM__ipi2_max_frame_num_POS)
#define CSI2_DEV_IPI2_MAX_FRAME_NUM__ipi2_max_frame_num_SET(x)                      (((x) & 0xffff ) << CSI2_DEV_IPI2_MAX_FRAME_NUM__ipi2_max_frame_num_POS)
#define CSI2_DEV_IPI2_MAX_FRAME_NUM__ipi2_max_frame_num_CLEAR                       (~CSI2_DEV_IPI2_MAX_FRAME_NUM__ipi2_max_frame_num_MASK)
#define CSI2_DEV_IPI2_MAX_FRAME_NUM__ipi2_max_frame_num_RESET                       0x0

/* Register IPI2_START_LINE_NUM */
#define CSI2_DEV_IPI2_START_LINE_NUM_OFFSET                                         0x68c
#define CSI2_DEV_IPI2_START_LINE_NUM_SIZE                                           32
#define CSI2_DEV_IPI2_START_LINE_NUM_RESET                                          0x0

/* Fields for register IPI2_START_LINE_NUM */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_IPI2_START_LINE_NUM__reserved_31_16_POS                            16
#define CSI2_DEV_IPI2_START_LINE_NUM__reserved_31_16_WIDTH                          16
#define CSI2_DEV_IPI2_START_LINE_NUM__reserved_31_16_MASK                           (0xffff << CSI2_DEV_IPI2_START_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI2_START_LINE_NUM__reserved_31_16_SET(x)                         (((x) & 0xffff ) << CSI2_DEV_IPI2_START_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI2_START_LINE_NUM__reserved_31_16_CLEAR                          (~CSI2_DEV_IPI2_START_LINE_NUM__reserved_31_16_MASK)
#define CSI2_DEV_IPI2_START_LINE_NUM__reserved_31_16_RESET                          0x0

/* Field ipi2_start_line_num definitions */
#define CSI2_DEV_IPI2_START_LINE_NUM__ipi2_start_line_num_POS                       0
#define CSI2_DEV_IPI2_START_LINE_NUM__ipi2_start_line_num_WIDTH                     16
#define CSI2_DEV_IPI2_START_LINE_NUM__ipi2_start_line_num_MASK                      (0xffff << CSI2_DEV_IPI2_START_LINE_NUM__ipi2_start_line_num_POS)
#define CSI2_DEV_IPI2_START_LINE_NUM__ipi2_start_line_num_SET(x)                    (((x) & 0xffff ) << CSI2_DEV_IPI2_START_LINE_NUM__ipi2_start_line_num_POS)
#define CSI2_DEV_IPI2_START_LINE_NUM__ipi2_start_line_num_CLEAR                     (~CSI2_DEV_IPI2_START_LINE_NUM__ipi2_start_line_num_MASK)
#define CSI2_DEV_IPI2_START_LINE_NUM__ipi2_start_line_num_RESET                     0x0

/* Register IPI2_STEP_LINE_NUM */
#define CSI2_DEV_IPI2_STEP_LINE_NUM_OFFSET                                          0x690
#define CSI2_DEV_IPI2_STEP_LINE_NUM_SIZE                                            32
#define CSI2_DEV_IPI2_STEP_LINE_NUM_RESET                                           0x0

/* Fields for register IPI2_STEP_LINE_NUM */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_IPI2_STEP_LINE_NUM__reserved_31_16_POS                             16
#define CSI2_DEV_IPI2_STEP_LINE_NUM__reserved_31_16_WIDTH                           16
#define CSI2_DEV_IPI2_STEP_LINE_NUM__reserved_31_16_MASK                            (0xffff << CSI2_DEV_IPI2_STEP_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI2_STEP_LINE_NUM__reserved_31_16_SET(x)                          (((x) & 0xffff ) << CSI2_DEV_IPI2_STEP_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI2_STEP_LINE_NUM__reserved_31_16_CLEAR                           (~CSI2_DEV_IPI2_STEP_LINE_NUM__reserved_31_16_MASK)
#define CSI2_DEV_IPI2_STEP_LINE_NUM__reserved_31_16_RESET                           0x0

/* Field ipi2_step_line_num definitions */
#define CSI2_DEV_IPI2_STEP_LINE_NUM__ipi2_step_line_num_POS                         0
#define CSI2_DEV_IPI2_STEP_LINE_NUM__ipi2_step_line_num_WIDTH                       16
#define CSI2_DEV_IPI2_STEP_LINE_NUM__ipi2_step_line_num_MASK                        (0xffff << CSI2_DEV_IPI2_STEP_LINE_NUM__ipi2_step_line_num_POS)
#define CSI2_DEV_IPI2_STEP_LINE_NUM__ipi2_step_line_num_SET(x)                      (((x) & 0xffff ) << CSI2_DEV_IPI2_STEP_LINE_NUM__ipi2_step_line_num_POS)
#define CSI2_DEV_IPI2_STEP_LINE_NUM__ipi2_step_line_num_CLEAR                       (~CSI2_DEV_IPI2_STEP_LINE_NUM__ipi2_step_line_num_MASK)
#define CSI2_DEV_IPI2_STEP_LINE_NUM__ipi2_step_line_num_RESET                       0x0

/* Register IPI2_LINES */
#define CSI2_DEV_IPI2_LINES_OFFSET                                                  0x694
#define CSI2_DEV_IPI2_LINES_SIZE                                                    32
#define CSI2_DEV_IPI2_LINES_RESET                                                   0x0

/* Fields for register IPI2_LINES */

/* Field reserved_31_17 definitions */
#define CSI2_DEV_IPI2_LINES__reserved_31_17_POS                                     17
#define CSI2_DEV_IPI2_LINES__reserved_31_17_WIDTH                                   15
#define CSI2_DEV_IPI2_LINES__reserved_31_17_MASK                                    (0x7fff << CSI2_DEV_IPI2_LINES__reserved_31_17_POS)
#define CSI2_DEV_IPI2_LINES__reserved_31_17_SET(x)                                  (((x) & 0x7fff ) << CSI2_DEV_IPI2_LINES__reserved_31_17_POS)
#define CSI2_DEV_IPI2_LINES__reserved_31_17_CLEAR                                   (~CSI2_DEV_IPI2_LINES__reserved_31_17_MASK)
#define CSI2_DEV_IPI2_LINES__reserved_31_17_RESET                                   0x0

/* Field ipi2_lines definitions */
#define CSI2_DEV_IPI2_LINES__ipi2_lines_POS                                         0
#define CSI2_DEV_IPI2_LINES__ipi2_lines_WIDTH                                       17
#define CSI2_DEV_IPI2_LINES__ipi2_lines_MASK                                        (0x1ffff << CSI2_DEV_IPI2_LINES__ipi2_lines_POS)
#define CSI2_DEV_IPI2_LINES__ipi2_lines_SET(x)                                      (((x) & 0x1ffff ) << CSI2_DEV_IPI2_LINES__ipi2_lines_POS)
#define CSI2_DEV_IPI2_LINES__ipi2_lines_CLEAR                                       (~CSI2_DEV_IPI2_LINES__ipi2_lines_MASK)
#define CSI2_DEV_IPI2_LINES__ipi2_lines_RESET                                       0x0

/* Register IPI2_DATA_SEND_START */
#define CSI2_DEV_IPI2_DATA_SEND_START_OFFSET                                        0x698
#define CSI2_DEV_IPI2_DATA_SEND_START_SIZE                                          32
#define CSI2_DEV_IPI2_DATA_SEND_START_RESET                                         0x0

/* Fields for register IPI2_DATA_SEND_START */

/* Field reserved_31_17 definitions */
#define CSI2_DEV_IPI2_DATA_SEND_START__reserved_31_17_POS                           17
#define CSI2_DEV_IPI2_DATA_SEND_START__reserved_31_17_WIDTH                         15
#define CSI2_DEV_IPI2_DATA_SEND_START__reserved_31_17_MASK                          (0x7fff << CSI2_DEV_IPI2_DATA_SEND_START__reserved_31_17_POS)
#define CSI2_DEV_IPI2_DATA_SEND_START__reserved_31_17_SET(x)                        (((x) & 0x7fff ) << CSI2_DEV_IPI2_DATA_SEND_START__reserved_31_17_POS)
#define CSI2_DEV_IPI2_DATA_SEND_START__reserved_31_17_CLEAR                         (~CSI2_DEV_IPI2_DATA_SEND_START__reserved_31_17_MASK)
#define CSI2_DEV_IPI2_DATA_SEND_START__reserved_31_17_RESET                         0x0

/* Field ipi2_data_send_start definitions */
#define CSI2_DEV_IPI2_DATA_SEND_START__ipi2_data_send_start_POS                     0
#define CSI2_DEV_IPI2_DATA_SEND_START__ipi2_data_send_start_WIDTH                   17
#define CSI2_DEV_IPI2_DATA_SEND_START__ipi2_data_send_start_MASK                    (0x1ffff << CSI2_DEV_IPI2_DATA_SEND_START__ipi2_data_send_start_POS)
#define CSI2_DEV_IPI2_DATA_SEND_START__ipi2_data_send_start_SET(x)                  (((x) & 0x1ffff ) << CSI2_DEV_IPI2_DATA_SEND_START__ipi2_data_send_start_POS)
#define CSI2_DEV_IPI2_DATA_SEND_START__ipi2_data_send_start_CLEAR                   (~CSI2_DEV_IPI2_DATA_SEND_START__ipi2_data_send_start_MASK)
#define CSI2_DEV_IPI2_DATA_SEND_START__ipi2_data_send_start_RESET                   0x0

/* Register IPI2_FIFO_STATUS */
#define CSI2_DEV_IPI2_FIFO_STATUS_OFFSET                                            0x69c
#define CSI2_DEV_IPI2_FIFO_STATUS_SIZE                                              32
#define CSI2_DEV_IPI2_FIFO_STATUS_RESET                                             0x0

/* Fields for register IPI2_FIFO_STATUS */

/* Field reserved_31_4 definitions */
#define CSI2_DEV_IPI2_FIFO_STATUS__reserved_31_4_POS                                4
#define CSI2_DEV_IPI2_FIFO_STATUS__reserved_31_4_WIDTH                              28
#define CSI2_DEV_IPI2_FIFO_STATUS__reserved_31_4_MASK                               (0xfffffff << CSI2_DEV_IPI2_FIFO_STATUS__reserved_31_4_POS)
#define CSI2_DEV_IPI2_FIFO_STATUS__reserved_31_4_SET(x)                             (((x) & 0xfffffff ) << CSI2_DEV_IPI2_FIFO_STATUS__reserved_31_4_POS)
#define CSI2_DEV_IPI2_FIFO_STATUS__reserved_31_4_CLEAR                              (~CSI2_DEV_IPI2_FIFO_STATUS__reserved_31_4_MASK)
#define CSI2_DEV_IPI2_FIFO_STATUS__reserved_31_4_RESET                              0x0

/* Field ipi2_pl_fifo_full definitions */
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_full_POS                            3
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_full_WIDTH                          1
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_full_MASK                           (0x1 << CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_full_POS)
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_full_SET(x)                         (((x) & 0x1 ) << CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_full_POS)
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_full_CLEAR                          (~CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_full_MASK)
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_full_RESET                          0x0

/* Field ipi2_hd_fifo_full definitions */
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_full_POS                            2
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_full_WIDTH                          1
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_full_MASK                           (0x1 << CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_full_POS)
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_full_SET(x)                         (((x) & 0x1 ) << CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_full_POS)
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_full_CLEAR                          (~CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_full_MASK)
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_full_RESET                          0x0

/* Field ipi2_pl_fifo_emptyz definitions */
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_emptyz_POS                          1
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_emptyz_WIDTH                        1
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_emptyz_MASK                         (0x1 << CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_emptyz_POS)
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_emptyz_SET(x)                       (((x) & 0x1 ) << CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_emptyz_POS)
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_emptyz_CLEAR                        (~CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_emptyz_MASK)
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_pl_fifo_emptyz_RESET                        0x0

/* Field ipi2_hd_fifo_emptyz definitions */
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_emptyz_POS                          0
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_emptyz_WIDTH                        1
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_emptyz_MASK                         (0x1 << CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_emptyz_POS)
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_emptyz_SET(x)                       (((x) & 0x1 ) << CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_emptyz_POS)
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_emptyz_CLEAR                        (~CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_emptyz_MASK)
#define CSI2_DEV_IPI2_FIFO_STATUS__ipi2_hd_fifo_emptyz_RESET                        0x0

/* Register IPI3_PKT_CFG */
#define CSI2_DEV_IPI3_PKT_CFG_OFFSET                                                0x6c0
#define CSI2_DEV_IPI3_PKT_CFG_SIZE                                                  32
#define CSI2_DEV_IPI3_PKT_CFG_RESET                                                 0x100

/* Fields for register IPI3_PKT_CFG */

/* Field reserved_31_18 definitions */
#define CSI2_DEV_IPI3_PKT_CFG__reserved_31_18_POS                                   18
#define CSI2_DEV_IPI3_PKT_CFG__reserved_31_18_WIDTH                                 14
#define CSI2_DEV_IPI3_PKT_CFG__reserved_31_18_MASK                                  (0x3fff << CSI2_DEV_IPI3_PKT_CFG__reserved_31_18_POS)
#define CSI2_DEV_IPI3_PKT_CFG__reserved_31_18_SET(x)                                (((x) & 0x3fff ) << CSI2_DEV_IPI3_PKT_CFG__reserved_31_18_POS)
#define CSI2_DEV_IPI3_PKT_CFG__reserved_31_18_CLEAR                                 (~CSI2_DEV_IPI3_PKT_CFG__reserved_31_18_MASK)
#define CSI2_DEV_IPI3_PKT_CFG__reserved_31_18_RESET                                 0x0

/* Field ipi3_mode definitions */
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_mode_POS                                        16
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_mode_WIDTH                                      2
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_mode_MASK                                       (0x3 << CSI2_DEV_IPI3_PKT_CFG__ipi3_mode_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_mode_SET(x)                                     (((x) & 0x3 ) << CSI2_DEV_IPI3_PKT_CFG__ipi3_mode_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_mode_CLEAR                                      (~CSI2_DEV_IPI3_PKT_CFG__ipi3_mode_MASK)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_mode_RESET                                      0x0

/* Field reserved_15 definitions */
#define CSI2_DEV_IPI3_PKT_CFG__reserved_15_POS                                      15
#define CSI2_DEV_IPI3_PKT_CFG__reserved_15_WIDTH                                    1
#define CSI2_DEV_IPI3_PKT_CFG__reserved_15_MASK                                     (0x1 << CSI2_DEV_IPI3_PKT_CFG__reserved_15_POS)
#define CSI2_DEV_IPI3_PKT_CFG__reserved_15_SET(x)                                   (((x) & 0x1 ) << CSI2_DEV_IPI3_PKT_CFG__reserved_15_POS)
#define CSI2_DEV_IPI3_PKT_CFG__reserved_15_CLEAR                                    (~CSI2_DEV_IPI3_PKT_CFG__reserved_15_MASK)
#define CSI2_DEV_IPI3_PKT_CFG__reserved_15_RESET                                    0x0

/* Field ipi3_vcx definitions */
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_vcx_POS                                         12
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_vcx_WIDTH                                       3
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_vcx_MASK                                        (0x7 << CSI2_DEV_IPI3_PKT_CFG__ipi3_vcx_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_vcx_SET(x)                                      (((x) & 0x7 ) << CSI2_DEV_IPI3_PKT_CFG__ipi3_vcx_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_vcx_CLEAR                                       (~CSI2_DEV_IPI3_PKT_CFG__ipi3_vcx_MASK)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_vcx_RESET                                       0x0

/* Field ipi3_frame_num_mode definitions */
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_frame_num_mode_POS                              11
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_frame_num_mode_WIDTH                            1
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_frame_num_mode_MASK                             (0x1 << CSI2_DEV_IPI3_PKT_CFG__ipi3_frame_num_mode_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_frame_num_mode_SET(x)                           (((x) & 0x1 ) << CSI2_DEV_IPI3_PKT_CFG__ipi3_frame_num_mode_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_frame_num_mode_CLEAR                            (~CSI2_DEV_IPI3_PKT_CFG__ipi3_frame_num_mode_MASK)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_frame_num_mode_RESET                            0x0

/* Field ipi3_line_num_mode definitions */
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_line_num_mode_POS                               9
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_line_num_mode_WIDTH                             2
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_line_num_mode_MASK                              (0x3 << CSI2_DEV_IPI3_PKT_CFG__ipi3_line_num_mode_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_line_num_mode_SET(x)                            (((x) & 0x3 ) << CSI2_DEV_IPI3_PKT_CFG__ipi3_line_num_mode_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_line_num_mode_CLEAR                             (~CSI2_DEV_IPI3_PKT_CFG__ipi3_line_num_mode_MASK)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_line_num_mode_RESET                             0x0

/* Field ipi3_hsync_pkt_en definitions */
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_hsync_pkt_en_POS                                8
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_hsync_pkt_en_WIDTH                              1
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_hsync_pkt_en_MASK                               (0x1 << CSI2_DEV_IPI3_PKT_CFG__ipi3_hsync_pkt_en_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_hsync_pkt_en_SET(x)                             (((x) & 0x1 ) << CSI2_DEV_IPI3_PKT_CFG__ipi3_hsync_pkt_en_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_hsync_pkt_en_CLEAR                              (~CSI2_DEV_IPI3_PKT_CFG__ipi3_hsync_pkt_en_MASK)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_hsync_pkt_en_RESET                              0x1

/* Field ipi3_vc definitions */
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_vc_POS                                          6
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_vc_WIDTH                                        2
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_vc_MASK                                         (0x3 << CSI2_DEV_IPI3_PKT_CFG__ipi3_vc_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_vc_SET(x)                                       (((x) & 0x3 ) << CSI2_DEV_IPI3_PKT_CFG__ipi3_vc_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_vc_CLEAR                                        (~CSI2_DEV_IPI3_PKT_CFG__ipi3_vc_MASK)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_vc_RESET                                        0x0

/* Field ipi3_dt definitions */
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_dt_POS                                          0
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_dt_WIDTH                                        6
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_dt_MASK                                         (0x3f << CSI2_DEV_IPI3_PKT_CFG__ipi3_dt_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_dt_SET(x)                                       (((x) & 0x3f ) << CSI2_DEV_IPI3_PKT_CFG__ipi3_dt_POS)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_dt_CLEAR                                        (~CSI2_DEV_IPI3_PKT_CFG__ipi3_dt_MASK)
#define CSI2_DEV_IPI3_PKT_CFG__ipi3_dt_RESET                                        0x0

/* Register IPI3_PIXELS */
#define CSI2_DEV_IPI3_PIXELS_OFFSET                                                 0x6c4
#define CSI2_DEV_IPI3_PIXELS_SIZE                                                   32
#define CSI2_DEV_IPI3_PIXELS_RESET                                                  0x0

/* Fields for register IPI3_PIXELS */

/* Field reserved_31_17 definitions */
#define CSI2_DEV_IPI3_PIXELS__reserved_31_17_POS                                    17
#define CSI2_DEV_IPI3_PIXELS__reserved_31_17_WIDTH                                  15
#define CSI2_DEV_IPI3_PIXELS__reserved_31_17_MASK                                   (0x7fff << CSI2_DEV_IPI3_PIXELS__reserved_31_17_POS)
#define CSI2_DEV_IPI3_PIXELS__reserved_31_17_SET(x)                                 (((x) & 0x7fff ) << CSI2_DEV_IPI3_PIXELS__reserved_31_17_POS)
#define CSI2_DEV_IPI3_PIXELS__reserved_31_17_CLEAR                                  (~CSI2_DEV_IPI3_PIXELS__reserved_31_17_MASK)
#define CSI2_DEV_IPI3_PIXELS__reserved_31_17_RESET                                  0x0

/* Field ipi3_pixels definitions */
#define CSI2_DEV_IPI3_PIXELS__ipi3_pixels_POS                                       0
#define CSI2_DEV_IPI3_PIXELS__ipi3_pixels_WIDTH                                     17
#define CSI2_DEV_IPI3_PIXELS__ipi3_pixels_MASK                                      (0x1ffff << CSI2_DEV_IPI3_PIXELS__ipi3_pixels_POS)
#define CSI2_DEV_IPI3_PIXELS__ipi3_pixels_SET(x)                                    (((x) & 0x1ffff ) << CSI2_DEV_IPI3_PIXELS__ipi3_pixels_POS)
#define CSI2_DEV_IPI3_PIXELS__ipi3_pixels_CLEAR                                     (~CSI2_DEV_IPI3_PIXELS__ipi3_pixels_MASK)
#define CSI2_DEV_IPI3_PIXELS__ipi3_pixels_RESET                                     0x0

/* Register IPI3_MAX_FRAME_NUM */
#define CSI2_DEV_IPI3_MAX_FRAME_NUM_OFFSET                                          0x6c8
#define CSI2_DEV_IPI3_MAX_FRAME_NUM_SIZE                                            32
#define CSI2_DEV_IPI3_MAX_FRAME_NUM_RESET                                           0x0

/* Fields for register IPI3_MAX_FRAME_NUM */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_IPI3_MAX_FRAME_NUM__reserved_31_16_POS                             16
#define CSI2_DEV_IPI3_MAX_FRAME_NUM__reserved_31_16_WIDTH                           16
#define CSI2_DEV_IPI3_MAX_FRAME_NUM__reserved_31_16_MASK                            (0xffff << CSI2_DEV_IPI3_MAX_FRAME_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI3_MAX_FRAME_NUM__reserved_31_16_SET(x)                          (((x) & 0xffff ) << CSI2_DEV_IPI3_MAX_FRAME_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI3_MAX_FRAME_NUM__reserved_31_16_CLEAR                           (~CSI2_DEV_IPI3_MAX_FRAME_NUM__reserved_31_16_MASK)
#define CSI2_DEV_IPI3_MAX_FRAME_NUM__reserved_31_16_RESET                           0x0

/* Field ipi3_max_frame_num definitions */
#define CSI2_DEV_IPI3_MAX_FRAME_NUM__ipi3_max_frame_num_POS                         0
#define CSI2_DEV_IPI3_MAX_FRAME_NUM__ipi3_max_frame_num_WIDTH                       16
#define CSI2_DEV_IPI3_MAX_FRAME_NUM__ipi3_max_frame_num_MASK                        (0xffff << CSI2_DEV_IPI3_MAX_FRAME_NUM__ipi3_max_frame_num_POS)
#define CSI2_DEV_IPI3_MAX_FRAME_NUM__ipi3_max_frame_num_SET(x)                      (((x) & 0xffff ) << CSI2_DEV_IPI3_MAX_FRAME_NUM__ipi3_max_frame_num_POS)
#define CSI2_DEV_IPI3_MAX_FRAME_NUM__ipi3_max_frame_num_CLEAR                       (~CSI2_DEV_IPI3_MAX_FRAME_NUM__ipi3_max_frame_num_MASK)
#define CSI2_DEV_IPI3_MAX_FRAME_NUM__ipi3_max_frame_num_RESET                       0x0

/* Register IPI3_START_LINE_NUM */
#define CSI2_DEV_IPI3_START_LINE_NUM_OFFSET                                         0x6cc
#define CSI2_DEV_IPI3_START_LINE_NUM_SIZE                                           32
#define CSI2_DEV_IPI3_START_LINE_NUM_RESET                                          0x0

/* Fields for register IPI3_START_LINE_NUM */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_IPI3_START_LINE_NUM__reserved_31_16_POS                            16
#define CSI2_DEV_IPI3_START_LINE_NUM__reserved_31_16_WIDTH                          16
#define CSI2_DEV_IPI3_START_LINE_NUM__reserved_31_16_MASK                           (0xffff << CSI2_DEV_IPI3_START_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI3_START_LINE_NUM__reserved_31_16_SET(x)                         (((x) & 0xffff ) << CSI2_DEV_IPI3_START_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI3_START_LINE_NUM__reserved_31_16_CLEAR                          (~CSI2_DEV_IPI3_START_LINE_NUM__reserved_31_16_MASK)
#define CSI2_DEV_IPI3_START_LINE_NUM__reserved_31_16_RESET                          0x0

/* Field ipi3_start_line_num definitions */
#define CSI2_DEV_IPI3_START_LINE_NUM__ipi3_start_line_num_POS                       0
#define CSI2_DEV_IPI3_START_LINE_NUM__ipi3_start_line_num_WIDTH                     16
#define CSI2_DEV_IPI3_START_LINE_NUM__ipi3_start_line_num_MASK                      (0xffff << CSI2_DEV_IPI3_START_LINE_NUM__ipi3_start_line_num_POS)
#define CSI2_DEV_IPI3_START_LINE_NUM__ipi3_start_line_num_SET(x)                    (((x) & 0xffff ) << CSI2_DEV_IPI3_START_LINE_NUM__ipi3_start_line_num_POS)
#define CSI2_DEV_IPI3_START_LINE_NUM__ipi3_start_line_num_CLEAR                     (~CSI2_DEV_IPI3_START_LINE_NUM__ipi3_start_line_num_MASK)
#define CSI2_DEV_IPI3_START_LINE_NUM__ipi3_start_line_num_RESET                     0x0

/* Register IPI3_STEP_LINE_NUM */
#define CSI2_DEV_IPI3_STEP_LINE_NUM_OFFSET                                          0x6d0
#define CSI2_DEV_IPI3_STEP_LINE_NUM_SIZE                                            32
#define CSI2_DEV_IPI3_STEP_LINE_NUM_RESET                                           0x0

/* Fields for register IPI3_STEP_LINE_NUM */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_IPI3_STEP_LINE_NUM__reserved_31_16_POS                             16
#define CSI2_DEV_IPI3_STEP_LINE_NUM__reserved_31_16_WIDTH                           16
#define CSI2_DEV_IPI3_STEP_LINE_NUM__reserved_31_16_MASK                            (0xffff << CSI2_DEV_IPI3_STEP_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI3_STEP_LINE_NUM__reserved_31_16_SET(x)                          (((x) & 0xffff ) << CSI2_DEV_IPI3_STEP_LINE_NUM__reserved_31_16_POS)
#define CSI2_DEV_IPI3_STEP_LINE_NUM__reserved_31_16_CLEAR                           (~CSI2_DEV_IPI3_STEP_LINE_NUM__reserved_31_16_MASK)
#define CSI2_DEV_IPI3_STEP_LINE_NUM__reserved_31_16_RESET                           0x0

/* Field ipi3_step_line_num definitions */
#define CSI2_DEV_IPI3_STEP_LINE_NUM__ipi3_step_line_num_POS                         0
#define CSI2_DEV_IPI3_STEP_LINE_NUM__ipi3_step_line_num_WIDTH                       16
#define CSI2_DEV_IPI3_STEP_LINE_NUM__ipi3_step_line_num_MASK                        (0xffff << CSI2_DEV_IPI3_STEP_LINE_NUM__ipi3_step_line_num_POS)
#define CSI2_DEV_IPI3_STEP_LINE_NUM__ipi3_step_line_num_SET(x)                      (((x) & 0xffff ) << CSI2_DEV_IPI3_STEP_LINE_NUM__ipi3_step_line_num_POS)
#define CSI2_DEV_IPI3_STEP_LINE_NUM__ipi3_step_line_num_CLEAR                       (~CSI2_DEV_IPI3_STEP_LINE_NUM__ipi3_step_line_num_MASK)
#define CSI2_DEV_IPI3_STEP_LINE_NUM__ipi3_step_line_num_RESET                       0x0

/* Register IPI3_LINES */
#define CSI2_DEV_IPI3_LINES_OFFSET                                                  0x6d4
#define CSI2_DEV_IPI3_LINES_SIZE                                                    32
#define CSI2_DEV_IPI3_LINES_RESET                                                   0x0

/* Fields for register IPI3_LINES */

/* Field reserved_31_17 definitions */
#define CSI2_DEV_IPI3_LINES__reserved_31_17_POS                                     17
#define CSI2_DEV_IPI3_LINES__reserved_31_17_WIDTH                                   15
#define CSI2_DEV_IPI3_LINES__reserved_31_17_MASK                                    (0x7fff << CSI2_DEV_IPI3_LINES__reserved_31_17_POS)
#define CSI2_DEV_IPI3_LINES__reserved_31_17_SET(x)                                  (((x) & 0x7fff ) << CSI2_DEV_IPI3_LINES__reserved_31_17_POS)
#define CSI2_DEV_IPI3_LINES__reserved_31_17_CLEAR                                   (~CSI2_DEV_IPI3_LINES__reserved_31_17_MASK)
#define CSI2_DEV_IPI3_LINES__reserved_31_17_RESET                                   0x0

/* Field ipi3_lines definitions */
#define CSI2_DEV_IPI3_LINES__ipi3_lines_POS                                         0
#define CSI2_DEV_IPI3_LINES__ipi3_lines_WIDTH                                       17
#define CSI2_DEV_IPI3_LINES__ipi3_lines_MASK                                        (0x1ffff << CSI2_DEV_IPI3_LINES__ipi3_lines_POS)
#define CSI2_DEV_IPI3_LINES__ipi3_lines_SET(x)                                      (((x) & 0x1ffff ) << CSI2_DEV_IPI3_LINES__ipi3_lines_POS)
#define CSI2_DEV_IPI3_LINES__ipi3_lines_CLEAR                                       (~CSI2_DEV_IPI3_LINES__ipi3_lines_MASK)
#define CSI2_DEV_IPI3_LINES__ipi3_lines_RESET                                       0x0

/* Register IPI3_DATA_SEND_START */
#define CSI2_DEV_IPI3_DATA_SEND_START_OFFSET                                        0x6d8
#define CSI2_DEV_IPI3_DATA_SEND_START_SIZE                                          32
#define CSI2_DEV_IPI3_DATA_SEND_START_RESET                                         0x0

/* Fields for register IPI3_DATA_SEND_START */

/* Field reserved_31_17 definitions */
#define CSI2_DEV_IPI3_DATA_SEND_START__reserved_31_17_POS                           17
#define CSI2_DEV_IPI3_DATA_SEND_START__reserved_31_17_WIDTH                         15
#define CSI2_DEV_IPI3_DATA_SEND_START__reserved_31_17_MASK                          (0x7fff << CSI2_DEV_IPI3_DATA_SEND_START__reserved_31_17_POS)
#define CSI2_DEV_IPI3_DATA_SEND_START__reserved_31_17_SET(x)                        (((x) & 0x7fff ) << CSI2_DEV_IPI3_DATA_SEND_START__reserved_31_17_POS)
#define CSI2_DEV_IPI3_DATA_SEND_START__reserved_31_17_CLEAR                         (~CSI2_DEV_IPI3_DATA_SEND_START__reserved_31_17_MASK)
#define CSI2_DEV_IPI3_DATA_SEND_START__reserved_31_17_RESET                         0x0

/* Field ipi3_data_send_start definitions */
#define CSI2_DEV_IPI3_DATA_SEND_START__ipi3_data_send_start_POS                     0
#define CSI2_DEV_IPI3_DATA_SEND_START__ipi3_data_send_start_WIDTH                   17
#define CSI2_DEV_IPI3_DATA_SEND_START__ipi3_data_send_start_MASK                    (0x1ffff << CSI2_DEV_IPI3_DATA_SEND_START__ipi3_data_send_start_POS)
#define CSI2_DEV_IPI3_DATA_SEND_START__ipi3_data_send_start_SET(x)                  (((x) & 0x1ffff ) << CSI2_DEV_IPI3_DATA_SEND_START__ipi3_data_send_start_POS)
#define CSI2_DEV_IPI3_DATA_SEND_START__ipi3_data_send_start_CLEAR                   (~CSI2_DEV_IPI3_DATA_SEND_START__ipi3_data_send_start_MASK)
#define CSI2_DEV_IPI3_DATA_SEND_START__ipi3_data_send_start_RESET                   0x0

/* Register IPI3_FIFO_STATUS */
#define CSI2_DEV_IPI3_FIFO_STATUS_OFFSET                                            0x6dc
#define CSI2_DEV_IPI3_FIFO_STATUS_SIZE                                              32
#define CSI2_DEV_IPI3_FIFO_STATUS_RESET                                             0x0

/* Fields for register IPI3_FIFO_STATUS */

/* Field reserved_31_4 definitions */
#define CSI2_DEV_IPI3_FIFO_STATUS__reserved_31_4_POS                                4
#define CSI2_DEV_IPI3_FIFO_STATUS__reserved_31_4_WIDTH                              28
#define CSI2_DEV_IPI3_FIFO_STATUS__reserved_31_4_MASK                               (0xfffffff << CSI2_DEV_IPI3_FIFO_STATUS__reserved_31_4_POS)
#define CSI2_DEV_IPI3_FIFO_STATUS__reserved_31_4_SET(x)                             (((x) & 0xfffffff ) << CSI2_DEV_IPI3_FIFO_STATUS__reserved_31_4_POS)
#define CSI2_DEV_IPI3_FIFO_STATUS__reserved_31_4_CLEAR                              (~CSI2_DEV_IPI3_FIFO_STATUS__reserved_31_4_MASK)
#define CSI2_DEV_IPI3_FIFO_STATUS__reserved_31_4_RESET                              0x0

/* Field ipi3_pl_fifo_full definitions */
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_full_POS                            3
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_full_WIDTH                          1
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_full_MASK                           (0x1 << CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_full_POS)
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_full_SET(x)                         (((x) & 0x1 ) << CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_full_POS)
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_full_CLEAR                          (~CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_full_MASK)
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_full_RESET                          0x0

/* Field ipi3_hd_fifo_full definitions */
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_full_POS                            2
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_full_WIDTH                          1
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_full_MASK                           (0x1 << CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_full_POS)
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_full_SET(x)                         (((x) & 0x1 ) << CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_full_POS)
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_full_CLEAR                          (~CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_full_MASK)
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_full_RESET                          0x0

/* Field ipi3_pl_fifo_emptyz definitions */
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_emptyz_POS                          1
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_emptyz_WIDTH                        1
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_emptyz_MASK                         (0x1 << CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_emptyz_POS)
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_emptyz_SET(x)                       (((x) & 0x1 ) << CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_emptyz_POS)
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_emptyz_CLEAR                        (~CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_emptyz_MASK)
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_pl_fifo_emptyz_RESET                        0x0

/* Field ipi3_hd_fifo_emptyz definitions */
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_emptyz_POS                          0
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_emptyz_WIDTH                        1
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_emptyz_MASK                         (0x1 << CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_emptyz_POS)
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_emptyz_SET(x)                       (((x) & 0x1 ) << CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_emptyz_POS)
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_emptyz_CLEAR                        (~CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_emptyz_MASK)
#define CSI2_DEV_IPI3_FIFO_STATUS__ipi3_hd_fifo_emptyz_RESET                        0x0

/* Register MT_IPI_CFG */
#define CSI2_DEV_MT_IPI_CFG_OFFSET                                                  0x740
#define CSI2_DEV_MT_IPI_CFG_SIZE                                                    32
#define CSI2_DEV_MT_IPI_CFG_RESET                                                   0x0

/* Fields for register MT_IPI_CFG */

/* Field reserved_31_6 definitions */
#define CSI2_DEV_MT_IPI_CFG__reserved_31_6_POS                                      6
#define CSI2_DEV_MT_IPI_CFG__reserved_31_6_WIDTH                                    26
#define CSI2_DEV_MT_IPI_CFG__reserved_31_6_MASK                                     (0x3ffffff << CSI2_DEV_MT_IPI_CFG__reserved_31_6_POS)
#define CSI2_DEV_MT_IPI_CFG__reserved_31_6_SET(x)                                   (((x) & 0x3ffffff ) << CSI2_DEV_MT_IPI_CFG__reserved_31_6_POS)
#define CSI2_DEV_MT_IPI_CFG__reserved_31_6_CLEAR                                    (~CSI2_DEV_MT_IPI_CFG__reserved_31_6_MASK)
#define CSI2_DEV_MT_IPI_CFG__reserved_31_6_RESET                                    0x0

/* Field mt_ipi_df_nr definitions */
#define CSI2_DEV_MT_IPI_CFG__mt_ipi_df_nr_POS                                       4
#define CSI2_DEV_MT_IPI_CFG__mt_ipi_df_nr_WIDTH                                     2
#define CSI2_DEV_MT_IPI_CFG__mt_ipi_df_nr_MASK                                      (0x3 << CSI2_DEV_MT_IPI_CFG__mt_ipi_df_nr_POS)
#define CSI2_DEV_MT_IPI_CFG__mt_ipi_df_nr_SET(x)                                    (((x) & 0x3 ) << CSI2_DEV_MT_IPI_CFG__mt_ipi_df_nr_POS)
#define CSI2_DEV_MT_IPI_CFG__mt_ipi_df_nr_CLEAR                                     (~CSI2_DEV_MT_IPI_CFG__mt_ipi_df_nr_MASK)
#define CSI2_DEV_MT_IPI_CFG__mt_ipi_df_nr_RESET                                     0x0

/* Field reserved_3_1 definitions */
#define CSI2_DEV_MT_IPI_CFG__reserved_3_1_POS                                       1
#define CSI2_DEV_MT_IPI_CFG__reserved_3_1_WIDTH                                     3
#define CSI2_DEV_MT_IPI_CFG__reserved_3_1_MASK                                      (0x7 << CSI2_DEV_MT_IPI_CFG__reserved_3_1_POS)
#define CSI2_DEV_MT_IPI_CFG__reserved_3_1_SET(x)                                    (((x) & 0x7 ) << CSI2_DEV_MT_IPI_CFG__reserved_3_1_POS)
#define CSI2_DEV_MT_IPI_CFG__reserved_3_1_CLEAR                                     (~CSI2_DEV_MT_IPI_CFG__reserved_3_1_MASK)
#define CSI2_DEV_MT_IPI_CFG__reserved_3_1_RESET                                     0x0

/* Field mt_ipi_mode definitions */
#define CSI2_DEV_MT_IPI_CFG__mt_ipi_mode_POS                                        0
#define CSI2_DEV_MT_IPI_CFG__mt_ipi_mode_WIDTH                                      1
#define CSI2_DEV_MT_IPI_CFG__mt_ipi_mode_MASK                                       (0x1 << CSI2_DEV_MT_IPI_CFG__mt_ipi_mode_POS)
#define CSI2_DEV_MT_IPI_CFG__mt_ipi_mode_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_MT_IPI_CFG__mt_ipi_mode_POS)
#define CSI2_DEV_MT_IPI_CFG__mt_ipi_mode_CLEAR                                      (~CSI2_DEV_MT_IPI_CFG__mt_ipi_mode_MASK)
#define CSI2_DEV_MT_IPI_CFG__mt_ipi_mode_RESET                                      0x0

/* Register MT_IPI_DF_TIME */
#define CSI2_DEV_MT_IPI_DF_TIME_OFFSET                                              0x744
#define CSI2_DEV_MT_IPI_DF_TIME_SIZE                                                32
#define CSI2_DEV_MT_IPI_DF_TIME_RESET                                               0x0

/* Fields for register MT_IPI_DF_TIME */

/* Field reserved_31_25 definitions */
#define CSI2_DEV_MT_IPI_DF_TIME__reserved_31_25_POS                                 25
#define CSI2_DEV_MT_IPI_DF_TIME__reserved_31_25_WIDTH                               7
#define CSI2_DEV_MT_IPI_DF_TIME__reserved_31_25_MASK                                (0x7f << CSI2_DEV_MT_IPI_DF_TIME__reserved_31_25_POS)
#define CSI2_DEV_MT_IPI_DF_TIME__reserved_31_25_SET(x)                              (((x) & 0x7f ) << CSI2_DEV_MT_IPI_DF_TIME__reserved_31_25_POS)
#define CSI2_DEV_MT_IPI_DF_TIME__reserved_31_25_CLEAR                               (~CSI2_DEV_MT_IPI_DF_TIME__reserved_31_25_MASK)
#define CSI2_DEV_MT_IPI_DF_TIME__reserved_31_25_RESET                               0x0

/* Field mt_ipi_df_time definitions */
#define CSI2_DEV_MT_IPI_DF_TIME__mt_ipi_df_time_POS                                 0
#define CSI2_DEV_MT_IPI_DF_TIME__mt_ipi_df_time_WIDTH                               25
#define CSI2_DEV_MT_IPI_DF_TIME__mt_ipi_df_time_MASK                                (0x1ffffff << CSI2_DEV_MT_IPI_DF_TIME__mt_ipi_df_time_POS)
#define CSI2_DEV_MT_IPI_DF_TIME__mt_ipi_df_time_SET(x)                              (((x) & 0x1ffffff ) << CSI2_DEV_MT_IPI_DF_TIME__mt_ipi_df_time_POS)
#define CSI2_DEV_MT_IPI_DF_TIME__mt_ipi_df_time_CLEAR                               (~CSI2_DEV_MT_IPI_DF_TIME__mt_ipi_df_time_MASK)
#define CSI2_DEV_MT_IPI_DF_TIME__mt_ipi_df_time_RESET                               0x0

/* Register MT_IPI_FIFO_STATUS */
#define CSI2_DEV_MT_IPI_FIFO_STATUS_OFFSET                                          0x748
#define CSI2_DEV_MT_IPI_FIFO_STATUS_SIZE                                            32
#define CSI2_DEV_MT_IPI_FIFO_STATUS_RESET                                           0x0

/* Fields for register MT_IPI_FIFO_STATUS */

/* Field reserved_31_2 definitions */
#define CSI2_DEV_MT_IPI_FIFO_STATUS__reserved_31_2_POS                              2
#define CSI2_DEV_MT_IPI_FIFO_STATUS__reserved_31_2_WIDTH                            30
#define CSI2_DEV_MT_IPI_FIFO_STATUS__reserved_31_2_MASK                             (0x3fffffff << CSI2_DEV_MT_IPI_FIFO_STATUS__reserved_31_2_POS)
#define CSI2_DEV_MT_IPI_FIFO_STATUS__reserved_31_2_SET(x)                           (((x) & 0x3fffffff ) << CSI2_DEV_MT_IPI_FIFO_STATUS__reserved_31_2_POS)
#define CSI2_DEV_MT_IPI_FIFO_STATUS__reserved_31_2_CLEAR                            (~CSI2_DEV_MT_IPI_FIFO_STATUS__reserved_31_2_MASK)
#define CSI2_DEV_MT_IPI_FIFO_STATUS__reserved_31_2_RESET                            0x0

/* Field mt_ipi_hd_fifo_full definitions */
#define CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_full_POS                        1
#define CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_full_WIDTH                      1
#define CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_full_MASK                       (0x1 << CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_full_POS)
#define CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_full_SET(x)                     (((x) & 0x1 ) << CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_full_POS)
#define CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_full_CLEAR                      (~CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_full_MASK)
#define CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_full_RESET                      0x0

/* Field mt_ipi_hd_fifo_emptyz definitions */
#define CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_emptyz_POS                      0
#define CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_emptyz_WIDTH                    1
#define CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_emptyz_MASK                     (0x1 << CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_emptyz_POS)
#define CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_emptyz_SET(x)                   (((x) & 0x1 ) << CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_emptyz_POS)
#define CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_emptyz_CLEAR                    (~CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_emptyz_MASK)
#define CSI2_DEV_MT_IPI_FIFO_STATUS__mt_ipi_hd_fifo_emptyz_RESET                    0x0

/* Register MT_IPI1_TRANS_CFG */
#define CSI2_DEV_MT_IPI1_TRANS_CFG_OFFSET                                           0x74c
#define CSI2_DEV_MT_IPI1_TRANS_CFG_SIZE                                             32
#define CSI2_DEV_MT_IPI1_TRANS_CFG_RESET                                            0x0

/* Fields for register MT_IPI1_TRANS_CFG */

/* Field reserved_31_15 definitions */
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_31_15_POS                              15
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_31_15_WIDTH                            17
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_31_15_MASK                             (0x1ffff << CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_31_15_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_31_15_SET(x)                           (((x) & 0x1ffff ) << CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_31_15_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_31_15_CLEAR                            (~CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_31_15_MASK)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_31_15_RESET                            0x0

/* Field mt_ipi1_field4_cfg definitions */
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field4_cfg_POS                          12
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field4_cfg_WIDTH                        3
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field4_cfg_MASK                         (0x7 << CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field4_cfg_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field4_cfg_SET(x)                       (((x) & 0x7 ) << CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field4_cfg_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field4_cfg_CLEAR                        (~CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field4_cfg_MASK)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field4_cfg_RESET                        0x0

/* Field reserved_11 definitions */
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_11_POS                                 11
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_11_WIDTH                               1
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_11_MASK                                (0x1 << CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_11_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_11_SET(x)                              (((x) & 0x1 ) << CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_11_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_11_CLEAR                               (~CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_11_MASK)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_11_RESET                               0x0

/* Field mt_ipi1_field3_cfg definitions */
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field3_cfg_POS                          8
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field3_cfg_WIDTH                        3
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field3_cfg_MASK                         (0x7 << CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field3_cfg_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field3_cfg_SET(x)                       (((x) & 0x7 ) << CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field3_cfg_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field3_cfg_CLEAR                        (~CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field3_cfg_MASK)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field3_cfg_RESET                        0x0

/* Field reserved_7 definitions */
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_7_POS                                  7
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_7_WIDTH                                1
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_7_MASK                                 (0x1 << CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_7_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_7_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_7_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_7_CLEAR                                (~CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_7_MASK)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_7_RESET                                0x0

/* Field mt_ipi1_field2_cfg definitions */
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field2_cfg_POS                          4
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field2_cfg_WIDTH                        3
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field2_cfg_MASK                         (0x7 << CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field2_cfg_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field2_cfg_SET(x)                       (((x) & 0x7 ) << CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field2_cfg_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field2_cfg_CLEAR                        (~CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field2_cfg_MASK)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field2_cfg_RESET                        0x0

/* Field reserved_3 definitions */
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_3_POS                                  3
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_3_WIDTH                                1
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_3_MASK                                 (0x1 << CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_3_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_3_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_3_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_3_CLEAR                                (~CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_3_MASK)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__reserved_3_RESET                                0x0

/* Field mt_ipi1_field1_cfg definitions */
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field1_cfg_POS                          0
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field1_cfg_WIDTH                        3
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field1_cfg_MASK                         (0x7 << CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field1_cfg_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field1_cfg_SET(x)                       (((x) & 0x7 ) << CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field1_cfg_POS)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field1_cfg_CLEAR                        (~CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field1_cfg_MASK)
#define CSI2_DEV_MT_IPI1_TRANS_CFG__mt_ipi1_field1_cfg_RESET                        0x0

/* Register MT_IPI2_TRANS_CFG */
#define CSI2_DEV_MT_IPI2_TRANS_CFG_OFFSET                                           0x750
#define CSI2_DEV_MT_IPI2_TRANS_CFG_SIZE                                             32
#define CSI2_DEV_MT_IPI2_TRANS_CFG_RESET                                            0x0

/* Fields for register MT_IPI2_TRANS_CFG */

/* Field reserved_31_15 definitions */
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_31_15_POS                              15
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_31_15_WIDTH                            17
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_31_15_MASK                             (0x1ffff << CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_31_15_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_31_15_SET(x)                           (((x) & 0x1ffff ) << CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_31_15_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_31_15_CLEAR                            (~CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_31_15_MASK)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_31_15_RESET                            0x0

/* Field mt_ipi2_field4_cfg definitions */
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field4_cfg_POS                          12
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field4_cfg_WIDTH                        3
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field4_cfg_MASK                         (0x7 << CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field4_cfg_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field4_cfg_SET(x)                       (((x) & 0x7 ) << CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field4_cfg_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field4_cfg_CLEAR                        (~CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field4_cfg_MASK)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field4_cfg_RESET                        0x0

/* Field reserved_11 definitions */
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_11_POS                                 11
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_11_WIDTH                               1
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_11_MASK                                (0x1 << CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_11_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_11_SET(x)                              (((x) & 0x1 ) << CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_11_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_11_CLEAR                               (~CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_11_MASK)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_11_RESET                               0x0

/* Field mt_ipi2_field3_cfg definitions */
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field3_cfg_POS                          8
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field3_cfg_WIDTH                        3
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field3_cfg_MASK                         (0x7 << CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field3_cfg_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field3_cfg_SET(x)                       (((x) & 0x7 ) << CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field3_cfg_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field3_cfg_CLEAR                        (~CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field3_cfg_MASK)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field3_cfg_RESET                        0x0

/* Field reserved_7 definitions */
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_7_POS                                  7
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_7_WIDTH                                1
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_7_MASK                                 (0x1 << CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_7_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_7_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_7_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_7_CLEAR                                (~CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_7_MASK)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_7_RESET                                0x0

/* Field mt_ipi2_field2_cfg definitions */
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field2_cfg_POS                          4
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field2_cfg_WIDTH                        3
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field2_cfg_MASK                         (0x7 << CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field2_cfg_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field2_cfg_SET(x)                       (((x) & 0x7 ) << CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field2_cfg_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field2_cfg_CLEAR                        (~CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field2_cfg_MASK)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field2_cfg_RESET                        0x0

/* Field reserved_3 definitions */
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_3_POS                                  3
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_3_WIDTH                                1
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_3_MASK                                 (0x1 << CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_3_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_3_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_3_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_3_CLEAR                                (~CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_3_MASK)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__reserved_3_RESET                                0x0

/* Field mt_ipi2_field1_cfg definitions */
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field1_cfg_POS                          0
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field1_cfg_WIDTH                        3
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field1_cfg_MASK                         (0x7 << CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field1_cfg_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field1_cfg_SET(x)                       (((x) & 0x7 ) << CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field1_cfg_POS)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field1_cfg_CLEAR                        (~CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field1_cfg_MASK)
#define CSI2_DEV_MT_IPI2_TRANS_CFG__mt_ipi2_field1_cfg_RESET                        0x0

/* Register MT_IPI3_TRANS_CFG */
#define CSI2_DEV_MT_IPI3_TRANS_CFG_OFFSET                                           0x754
#define CSI2_DEV_MT_IPI3_TRANS_CFG_SIZE                                             32
#define CSI2_DEV_MT_IPI3_TRANS_CFG_RESET                                            0x0

/* Fields for register MT_IPI3_TRANS_CFG */

/* Field reserved_31_15 definitions */
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_31_15_POS                              15
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_31_15_WIDTH                            17
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_31_15_MASK                             (0x1ffff << CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_31_15_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_31_15_SET(x)                           (((x) & 0x1ffff ) << CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_31_15_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_31_15_CLEAR                            (~CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_31_15_MASK)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_31_15_RESET                            0x0

/* Field mt_ipi3_field4_cfg definitions */
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field4_cfg_POS                          12
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field4_cfg_WIDTH                        3
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field4_cfg_MASK                         (0x7 << CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field4_cfg_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field4_cfg_SET(x)                       (((x) & 0x7 ) << CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field4_cfg_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field4_cfg_CLEAR                        (~CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field4_cfg_MASK)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field4_cfg_RESET                        0x0

/* Field reserved_11 definitions */
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_11_POS                                 11
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_11_WIDTH                               1
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_11_MASK                                (0x1 << CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_11_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_11_SET(x)                              (((x) & 0x1 ) << CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_11_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_11_CLEAR                               (~CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_11_MASK)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_11_RESET                               0x0

/* Field mt_ipi3_field3_cfg definitions */
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field3_cfg_POS                          8
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field3_cfg_WIDTH                        3
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field3_cfg_MASK                         (0x7 << CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field3_cfg_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field3_cfg_SET(x)                       (((x) & 0x7 ) << CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field3_cfg_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field3_cfg_CLEAR                        (~CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field3_cfg_MASK)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field3_cfg_RESET                        0x0

/* Field reserved_7 definitions */
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_7_POS                                  7
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_7_WIDTH                                1
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_7_MASK                                 (0x1 << CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_7_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_7_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_7_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_7_CLEAR                                (~CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_7_MASK)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_7_RESET                                0x0

/* Field mt_ipi3_field2_cfg definitions */
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field2_cfg_POS                          4
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field2_cfg_WIDTH                        3
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field2_cfg_MASK                         (0x7 << CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field2_cfg_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field2_cfg_SET(x)                       (((x) & 0x7 ) << CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field2_cfg_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field2_cfg_CLEAR                        (~CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field2_cfg_MASK)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field2_cfg_RESET                        0x0

/* Field reserved_3 definitions */
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_3_POS                                  3
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_3_WIDTH                                1
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_3_MASK                                 (0x1 << CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_3_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_3_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_3_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_3_CLEAR                                (~CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_3_MASK)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__reserved_3_RESET                                0x0

/* Field mt_ipi3_field1_cfg definitions */
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field1_cfg_POS                          0
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field1_cfg_WIDTH                        3
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field1_cfg_MASK                         (0x7 << CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field1_cfg_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field1_cfg_SET(x)                       (((x) & 0x7 ) << CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field1_cfg_POS)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field1_cfg_CLEAR                        (~CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field1_cfg_MASK)
#define CSI2_DEV_MT_IPI3_TRANS_CFG__mt_ipi3_field1_cfg_RESET                        0x0

/* Register IPI1_HSA_HBP_TIME */
#define CSI2_DEV_IPI1_HSA_HBP_TIME_OFFSET                                           0x75c
#define CSI2_DEV_IPI1_HSA_HBP_TIME_SIZE                                             32
#define CSI2_DEV_IPI1_HSA_HBP_TIME_RESET                                            0x0

/* Fields for register IPI1_HSA_HBP_TIME */

/* Field reserved_31_19 definitions */
#define CSI2_DEV_IPI1_HSA_HBP_TIME__reserved_31_19_POS                              19
#define CSI2_DEV_IPI1_HSA_HBP_TIME__reserved_31_19_WIDTH                            13
#define CSI2_DEV_IPI1_HSA_HBP_TIME__reserved_31_19_MASK                             (0x1fff << CSI2_DEV_IPI1_HSA_HBP_TIME__reserved_31_19_POS)
#define CSI2_DEV_IPI1_HSA_HBP_TIME__reserved_31_19_SET(x)                           (((x) & 0x1fff ) << CSI2_DEV_IPI1_HSA_HBP_TIME__reserved_31_19_POS)
#define CSI2_DEV_IPI1_HSA_HBP_TIME__reserved_31_19_CLEAR                            (~CSI2_DEV_IPI1_HSA_HBP_TIME__reserved_31_19_MASK)
#define CSI2_DEV_IPI1_HSA_HBP_TIME__reserved_31_19_RESET                            0x0

/* Field ipi1_hsa_hbp_time definitions */
#define CSI2_DEV_IPI1_HSA_HBP_TIME__ipi1_hsa_hbp_time_POS                           0
#define CSI2_DEV_IPI1_HSA_HBP_TIME__ipi1_hsa_hbp_time_WIDTH                         19
#define CSI2_DEV_IPI1_HSA_HBP_TIME__ipi1_hsa_hbp_time_MASK                          (0x7ffff << CSI2_DEV_IPI1_HSA_HBP_TIME__ipi1_hsa_hbp_time_POS)
#define CSI2_DEV_IPI1_HSA_HBP_TIME__ipi1_hsa_hbp_time_SET(x)                        (((x) & 0x7ffff ) << CSI2_DEV_IPI1_HSA_HBP_TIME__ipi1_hsa_hbp_time_POS)
#define CSI2_DEV_IPI1_HSA_HBP_TIME__ipi1_hsa_hbp_time_CLEAR                         (~CSI2_DEV_IPI1_HSA_HBP_TIME__ipi1_hsa_hbp_time_MASK)
#define CSI2_DEV_IPI1_HSA_HBP_TIME__ipi1_hsa_hbp_time_RESET                         0x0

/* Register IPI1_LP_TIME */
#define CSI2_DEV_IPI1_LP_TIME_OFFSET                                                0x760
#define CSI2_DEV_IPI1_LP_TIME_SIZE                                                  32
#define CSI2_DEV_IPI1_LP_TIME_RESET                                                 0x0

/* Fields for register IPI1_LP_TIME */

/* Field reserved_31_25 definitions */
#define CSI2_DEV_IPI1_LP_TIME__reserved_31_25_POS                                   25
#define CSI2_DEV_IPI1_LP_TIME__reserved_31_25_WIDTH                                 7
#define CSI2_DEV_IPI1_LP_TIME__reserved_31_25_MASK                                  (0x7f << CSI2_DEV_IPI1_LP_TIME__reserved_31_25_POS)
#define CSI2_DEV_IPI1_LP_TIME__reserved_31_25_SET(x)                                (((x) & 0x7f ) << CSI2_DEV_IPI1_LP_TIME__reserved_31_25_POS)
#define CSI2_DEV_IPI1_LP_TIME__reserved_31_25_CLEAR                                 (~CSI2_DEV_IPI1_LP_TIME__reserved_31_25_MASK)
#define CSI2_DEV_IPI1_LP_TIME__reserved_31_25_RESET                                 0x0

/* Field ipi1_lp_time definitions */
#define CSI2_DEV_IPI1_LP_TIME__ipi1_lp_time_POS                                     0
#define CSI2_DEV_IPI1_LP_TIME__ipi1_lp_time_WIDTH                                   25
#define CSI2_DEV_IPI1_LP_TIME__ipi1_lp_time_MASK                                    (0x1ffffff << CSI2_DEV_IPI1_LP_TIME__ipi1_lp_time_POS)
#define CSI2_DEV_IPI1_LP_TIME__ipi1_lp_time_SET(x)                                  (((x) & 0x1ffffff ) << CSI2_DEV_IPI1_LP_TIME__ipi1_lp_time_POS)
#define CSI2_DEV_IPI1_LP_TIME__ipi1_lp_time_CLEAR                                   (~CSI2_DEV_IPI1_LP_TIME__ipi1_lp_time_MASK)
#define CSI2_DEV_IPI1_LP_TIME__ipi1_lp_time_RESET                                   0x0

/* Register IPI2_HSA_HBP_TIME */
#define CSI2_DEV_IPI2_HSA_HBP_TIME_OFFSET                                           0x764
#define CSI2_DEV_IPI2_HSA_HBP_TIME_SIZE                                             32
#define CSI2_DEV_IPI2_HSA_HBP_TIME_RESET                                            0x0

/* Fields for register IPI2_HSA_HBP_TIME */

/* Field reserved_31_19 definitions */
#define CSI2_DEV_IPI2_HSA_HBP_TIME__reserved_31_19_POS                              19
#define CSI2_DEV_IPI2_HSA_HBP_TIME__reserved_31_19_WIDTH                            13
#define CSI2_DEV_IPI2_HSA_HBP_TIME__reserved_31_19_MASK                             (0x1fff << CSI2_DEV_IPI2_HSA_HBP_TIME__reserved_31_19_POS)
#define CSI2_DEV_IPI2_HSA_HBP_TIME__reserved_31_19_SET(x)                           (((x) & 0x1fff ) << CSI2_DEV_IPI2_HSA_HBP_TIME__reserved_31_19_POS)
#define CSI2_DEV_IPI2_HSA_HBP_TIME__reserved_31_19_CLEAR                            (~CSI2_DEV_IPI2_HSA_HBP_TIME__reserved_31_19_MASK)
#define CSI2_DEV_IPI2_HSA_HBP_TIME__reserved_31_19_RESET                            0x0

/* Field ipi2_hsa_hbp_time definitions */
#define CSI2_DEV_IPI2_HSA_HBP_TIME__ipi2_hsa_hbp_time_POS                           0
#define CSI2_DEV_IPI2_HSA_HBP_TIME__ipi2_hsa_hbp_time_WIDTH                         19
#define CSI2_DEV_IPI2_HSA_HBP_TIME__ipi2_hsa_hbp_time_MASK                          (0x7ffff << CSI2_DEV_IPI2_HSA_HBP_TIME__ipi2_hsa_hbp_time_POS)
#define CSI2_DEV_IPI2_HSA_HBP_TIME__ipi2_hsa_hbp_time_SET(x)                        (((x) & 0x7ffff ) << CSI2_DEV_IPI2_HSA_HBP_TIME__ipi2_hsa_hbp_time_POS)
#define CSI2_DEV_IPI2_HSA_HBP_TIME__ipi2_hsa_hbp_time_CLEAR                         (~CSI2_DEV_IPI2_HSA_HBP_TIME__ipi2_hsa_hbp_time_MASK)
#define CSI2_DEV_IPI2_HSA_HBP_TIME__ipi2_hsa_hbp_time_RESET                         0x0

/* Register IPI2_LP_TIME */
#define CSI2_DEV_IPI2_LP_TIME_OFFSET                                                0x768
#define CSI2_DEV_IPI2_LP_TIME_SIZE                                                  32
#define CSI2_DEV_IPI2_LP_TIME_RESET                                                 0x0

/* Fields for register IPI2_LP_TIME */

/* Field reserved_31_25 definitions */
#define CSI2_DEV_IPI2_LP_TIME__reserved_31_25_POS                                   25
#define CSI2_DEV_IPI2_LP_TIME__reserved_31_25_WIDTH                                 7
#define CSI2_DEV_IPI2_LP_TIME__reserved_31_25_MASK                                  (0x7f << CSI2_DEV_IPI2_LP_TIME__reserved_31_25_POS)
#define CSI2_DEV_IPI2_LP_TIME__reserved_31_25_SET(x)                                (((x) & 0x7f ) << CSI2_DEV_IPI2_LP_TIME__reserved_31_25_POS)
#define CSI2_DEV_IPI2_LP_TIME__reserved_31_25_CLEAR                                 (~CSI2_DEV_IPI2_LP_TIME__reserved_31_25_MASK)
#define CSI2_DEV_IPI2_LP_TIME__reserved_31_25_RESET                                 0x0

/* Field ipi2_lp_time definitions */
#define CSI2_DEV_IPI2_LP_TIME__ipi2_lp_time_POS                                     0
#define CSI2_DEV_IPI2_LP_TIME__ipi2_lp_time_WIDTH                                   25
#define CSI2_DEV_IPI2_LP_TIME__ipi2_lp_time_MASK                                    (0x1ffffff << CSI2_DEV_IPI2_LP_TIME__ipi2_lp_time_POS)
#define CSI2_DEV_IPI2_LP_TIME__ipi2_lp_time_SET(x)                                  (((x) & 0x1ffffff ) << CSI2_DEV_IPI2_LP_TIME__ipi2_lp_time_POS)
#define CSI2_DEV_IPI2_LP_TIME__ipi2_lp_time_CLEAR                                   (~CSI2_DEV_IPI2_LP_TIME__ipi2_lp_time_MASK)
#define CSI2_DEV_IPI2_LP_TIME__ipi2_lp_time_RESET                                   0x0

/* Register IPI3_HSA_HBP_TIME */
#define CSI2_DEV_IPI3_HSA_HBP_TIME_OFFSET                                           0x76c
#define CSI2_DEV_IPI3_HSA_HBP_TIME_SIZE                                             32
#define CSI2_DEV_IPI3_HSA_HBP_TIME_RESET                                            0x0

/* Fields for register IPI3_HSA_HBP_TIME */

/* Field reserved_31_19 definitions */
#define CSI2_DEV_IPI3_HSA_HBP_TIME__reserved_31_19_POS                              19
#define CSI2_DEV_IPI3_HSA_HBP_TIME__reserved_31_19_WIDTH                            13
#define CSI2_DEV_IPI3_HSA_HBP_TIME__reserved_31_19_MASK                             (0x1fff << CSI2_DEV_IPI3_HSA_HBP_TIME__reserved_31_19_POS)
#define CSI2_DEV_IPI3_HSA_HBP_TIME__reserved_31_19_SET(x)                           (((x) & 0x1fff ) << CSI2_DEV_IPI3_HSA_HBP_TIME__reserved_31_19_POS)
#define CSI2_DEV_IPI3_HSA_HBP_TIME__reserved_31_19_CLEAR                            (~CSI2_DEV_IPI3_HSA_HBP_TIME__reserved_31_19_MASK)
#define CSI2_DEV_IPI3_HSA_HBP_TIME__reserved_31_19_RESET                            0x0

/* Field ipi3_hsa_hbp_time definitions */
#define CSI2_DEV_IPI3_HSA_HBP_TIME__ipi3_hsa_hbp_time_POS                           0
#define CSI2_DEV_IPI3_HSA_HBP_TIME__ipi3_hsa_hbp_time_WIDTH                         19
#define CSI2_DEV_IPI3_HSA_HBP_TIME__ipi3_hsa_hbp_time_MASK                          (0x7ffff << CSI2_DEV_IPI3_HSA_HBP_TIME__ipi3_hsa_hbp_time_POS)
#define CSI2_DEV_IPI3_HSA_HBP_TIME__ipi3_hsa_hbp_time_SET(x)                        (((x) & 0x7ffff ) << CSI2_DEV_IPI3_HSA_HBP_TIME__ipi3_hsa_hbp_time_POS)
#define CSI2_DEV_IPI3_HSA_HBP_TIME__ipi3_hsa_hbp_time_CLEAR                         (~CSI2_DEV_IPI3_HSA_HBP_TIME__ipi3_hsa_hbp_time_MASK)
#define CSI2_DEV_IPI3_HSA_HBP_TIME__ipi3_hsa_hbp_time_RESET                         0x0

/* Register IPI3_LP_TIME */
#define CSI2_DEV_IPI3_LP_TIME_OFFSET                                                0x770
#define CSI2_DEV_IPI3_LP_TIME_SIZE                                                  32
#define CSI2_DEV_IPI3_LP_TIME_RESET                                                 0x0

/* Fields for register IPI3_LP_TIME */

/* Field reserved_31_25 definitions */
#define CSI2_DEV_IPI3_LP_TIME__reserved_31_25_POS                                   25
#define CSI2_DEV_IPI3_LP_TIME__reserved_31_25_WIDTH                                 7
#define CSI2_DEV_IPI3_LP_TIME__reserved_31_25_MASK                                  (0x7f << CSI2_DEV_IPI3_LP_TIME__reserved_31_25_POS)
#define CSI2_DEV_IPI3_LP_TIME__reserved_31_25_SET(x)                                (((x) & 0x7f ) << CSI2_DEV_IPI3_LP_TIME__reserved_31_25_POS)
#define CSI2_DEV_IPI3_LP_TIME__reserved_31_25_CLEAR                                 (~CSI2_DEV_IPI3_LP_TIME__reserved_31_25_MASK)
#define CSI2_DEV_IPI3_LP_TIME__reserved_31_25_RESET                                 0x0

/* Field ipi3_lp_time definitions */
#define CSI2_DEV_IPI3_LP_TIME__ipi3_lp_time_POS                                     0
#define CSI2_DEV_IPI3_LP_TIME__ipi3_lp_time_WIDTH                                   25
#define CSI2_DEV_IPI3_LP_TIME__ipi3_lp_time_MASK                                    (0x1ffffff << CSI2_DEV_IPI3_LP_TIME__ipi3_lp_time_POS)
#define CSI2_DEV_IPI3_LP_TIME__ipi3_lp_time_SET(x)                                  (((x) & 0x1ffffff ) << CSI2_DEV_IPI3_LP_TIME__ipi3_lp_time_POS)
#define CSI2_DEV_IPI3_LP_TIME__ipi3_lp_time_CLEAR                                   (~CSI2_DEV_IPI3_LP_TIME__ipi3_lp_time_MASK)
#define CSI2_DEV_IPI3_LP_TIME__ipi3_lp_time_RESET                                   0x0


#ifdef __cplusplus
}
#endif

#endif // _CSI2_DEV_IPI_REGISTERS_H_
