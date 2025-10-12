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

#ifndef _LPS_CSI2_HOST_REGISTERS_H_
#define _LPS_CSI2_HOST_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define LPS_CSI2_HOST_S_BASE_ADDRESS                                                MEMMAP_LPS_CSI2_HOST_BASE_ADDRESS
#define LPS_CSI2_HOST_S_END_ADDRESS                                                 MEMMAP_LPS_CSI2_HOST_END_ADDRESS

#define LPS_CSI2_HOST_NS_BASE_ADDRESS                                               MEMMAP_LPS_CSI2_HOST_NS_BASE_ADDRESS
#define LPS_CSI2_HOST_NS_END_ADDRESS                                                MEMMAP_LPS_CSI2_HOST_NS_END_ADDRESS

#define LPS_CSI2_HOST_BASE_ADDRESS                                                  LPS_CSI2_HOST_S_BASE_ADDRESS
#define LPS_CSI2_HOST_END_ADDRESS                                                   LPS_CSI2_HOST_S_END_ADDRESS

/* Register VERSION */
#define LPS_CSI2_HOST_VERSION_OFFSET                                                0x0
#define LPS_CSI2_HOST_VERSION_SIZE                                                  32
#define LPS_CSI2_HOST_VERSION_RESET                                                 0x30313534

/* Fields for register VERSION */

/* Field version definitions */
#define LPS_CSI2_HOST_VERSION__version_POS                                          0
#define LPS_CSI2_HOST_VERSION__version_WIDTH                                        32
#define LPS_CSI2_HOST_VERSION__version_MASK                                         (0xffffffff << LPS_CSI2_HOST_VERSION__version_POS)
#define LPS_CSI2_HOST_VERSION__version_SET(x)                                       (((x) & 0xffffffff ) << LPS_CSI2_HOST_VERSION__version_POS)
#define LPS_CSI2_HOST_VERSION__version_CLEAR                                        (~LPS_CSI2_HOST_VERSION__version_MASK)
#define LPS_CSI2_HOST_VERSION__version_RESET                                        0x30313534

/* Register N_LANES */
#define LPS_CSI2_HOST_N_LANES_OFFSET                                                0x4
#define LPS_CSI2_HOST_N_LANES_SIZE                                                  32
#define LPS_CSI2_HOST_N_LANES_RESET                                                 0x1

/* Fields for register N_LANES */

/* Field reserved_31_3 definitions */
#define LPS_CSI2_HOST_N_LANES__reserved_31_3_POS                                    3
#define LPS_CSI2_HOST_N_LANES__reserved_31_3_WIDTH                                  29
#define LPS_CSI2_HOST_N_LANES__reserved_31_3_MASK                                   (0x1fffffff << LPS_CSI2_HOST_N_LANES__reserved_31_3_POS)
#define LPS_CSI2_HOST_N_LANES__reserved_31_3_SET(x)                                 (((x) & 0x1fffffff ) << LPS_CSI2_HOST_N_LANES__reserved_31_3_POS)
#define LPS_CSI2_HOST_N_LANES__reserved_31_3_CLEAR                                  (~LPS_CSI2_HOST_N_LANES__reserved_31_3_MASK)
#define LPS_CSI2_HOST_N_LANES__reserved_31_3_RESET                                  0x0

/* Field n_lanes definitions */
#define LPS_CSI2_HOST_N_LANES__n_lanes_POS                                          0
#define LPS_CSI2_HOST_N_LANES__n_lanes_WIDTH                                        3
#define LPS_CSI2_HOST_N_LANES__n_lanes_MASK                                         (0x7 << LPS_CSI2_HOST_N_LANES__n_lanes_POS)
#define LPS_CSI2_HOST_N_LANES__n_lanes_SET(x)                                       (((x) & 0x7 ) << LPS_CSI2_HOST_N_LANES__n_lanes_POS)
#define LPS_CSI2_HOST_N_LANES__n_lanes_CLEAR                                        (~LPS_CSI2_HOST_N_LANES__n_lanes_MASK)
#define LPS_CSI2_HOST_N_LANES__n_lanes_RESET                                        0x1

/* Register CSI2_RESETN */
#define LPS_CSI2_HOST_CSI2_RESETN_OFFSET                                            0x8
#define LPS_CSI2_HOST_CSI2_RESETN_SIZE                                              32
#define LPS_CSI2_HOST_CSI2_RESETN_RESET                                             0x0

/* Fields for register CSI2_RESETN */

/* Field reserved_31_1 definitions */
#define LPS_CSI2_HOST_CSI2_RESETN__reserved_31_1_POS                                1
#define LPS_CSI2_HOST_CSI2_RESETN__reserved_31_1_WIDTH                              31
#define LPS_CSI2_HOST_CSI2_RESETN__reserved_31_1_MASK                               (0x7fffffff << LPS_CSI2_HOST_CSI2_RESETN__reserved_31_1_POS)
#define LPS_CSI2_HOST_CSI2_RESETN__reserved_31_1_SET(x)                             (((x) & 0x7fffffff ) << LPS_CSI2_HOST_CSI2_RESETN__reserved_31_1_POS)
#define LPS_CSI2_HOST_CSI2_RESETN__reserved_31_1_CLEAR                              (~LPS_CSI2_HOST_CSI2_RESETN__reserved_31_1_MASK)
#define LPS_CSI2_HOST_CSI2_RESETN__reserved_31_1_RESET                              0x0

/* Field csi2_resetn definitions */
#define LPS_CSI2_HOST_CSI2_RESETN__csi2_resetn_POS                                  0
#define LPS_CSI2_HOST_CSI2_RESETN__csi2_resetn_WIDTH                                1
#define LPS_CSI2_HOST_CSI2_RESETN__csi2_resetn_MASK                                 (0x1 << LPS_CSI2_HOST_CSI2_RESETN__csi2_resetn_POS)
#define LPS_CSI2_HOST_CSI2_RESETN__csi2_resetn_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_CSI2_RESETN__csi2_resetn_POS)
#define LPS_CSI2_HOST_CSI2_RESETN__csi2_resetn_CLEAR                                (~LPS_CSI2_HOST_CSI2_RESETN__csi2_resetn_MASK)
#define LPS_CSI2_HOST_CSI2_RESETN__csi2_resetn_RESET                                0x0

/* Register INT_ST_MAIN */
#define LPS_CSI2_HOST_INT_ST_MAIN_OFFSET                                            0xc
#define LPS_CSI2_HOST_INT_ST_MAIN_SIZE                                              32
#define LPS_CSI2_HOST_INT_ST_MAIN_RESET                                             0x0

/* Fields for register INT_ST_MAIN */

/* Field reserved_31_26 definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_31_26_POS                               26
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_31_26_WIDTH                             6
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_31_26_MASK                              (0x3f << LPS_CSI2_HOST_INT_ST_MAIN__reserved_31_26_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_31_26_SET(x)                            (((x) & 0x3f ) << LPS_CSI2_HOST_INT_ST_MAIN__reserved_31_26_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_31_26_CLEAR                             (~LPS_CSI2_HOST_INT_ST_MAIN__reserved_31_26_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_31_26_RESET                             0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_25_POS                                  25
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_25_WIDTH                                1
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_25_MASK                                 (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_25_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_25_CLEAR                                (~LPS_CSI2_HOST_INT_ST_MAIN__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_25_RESET                                0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_24_POS                                  24
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_24_WIDTH                                1
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_24_MASK                                 (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_24_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_24_CLEAR                                (~LPS_CSI2_HOST_INT_ST_MAIN__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_24_RESET                                0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_23_POS                                  23
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_23_WIDTH                                1
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_23_MASK                                 (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_23_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_23_CLEAR                                (~LPS_CSI2_HOST_INT_ST_MAIN__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_23_RESET                                0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_22_POS                                  22
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_22_WIDTH                                1
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_22_MASK                                 (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_22_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_22_CLEAR                                (~LPS_CSI2_HOST_INT_ST_MAIN__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_22_RESET                                0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_21_POS                                  21
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_21_WIDTH                                1
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_21_MASK                                 (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_21_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_21_CLEAR                                (~LPS_CSI2_HOST_INT_ST_MAIN__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_21_RESET                                0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_20_POS                                  20
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_20_WIDTH                                1
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_20_MASK                                 (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_20_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_20_CLEAR                                (~LPS_CSI2_HOST_INT_ST_MAIN__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_20_RESET                                0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_19_POS                                  19
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_19_WIDTH                                1
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_19_MASK                                 (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_19_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_19_CLEAR                                (~LPS_CSI2_HOST_INT_ST_MAIN__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_19_RESET                                0x0

/* Field status_int_st_ipi_fatal definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ipi_fatal_POS                      18
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ipi_fatal_WIDTH                    1
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ipi_fatal_MASK                     (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ipi_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ipi_fatal_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ipi_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ipi_fatal_CLEAR                    (~LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ipi_fatal_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ipi_fatal_RESET                    0x0

/* Field status_int_st_line definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_line_POS                           17
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_line_WIDTH                         1
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_line_MASK                          (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_line_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_line_SET(x)                        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_line_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_line_CLEAR                         (~LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_line_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_line_RESET                         0x0

/* Field status_int_st_phy definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_POS                            16
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_WIDTH                          1
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_MASK                           (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_CLEAR                          (~LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_RESET                          0x0

/* Field reserved_15_8 definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_15_8_POS                                8
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_15_8_WIDTH                              8
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_15_8_MASK                               (0xff << LPS_CSI2_HOST_INT_ST_MAIN__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_15_8_SET(x)                             (((x) & 0xff ) << LPS_CSI2_HOST_INT_ST_MAIN__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_15_8_CLEAR                              (~LPS_CSI2_HOST_INT_ST_MAIN__reserved_15_8_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__reserved_15_8_RESET                              0x0

/* Field status_int_st_ecc_corrected definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ecc_corrected_POS                  7
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ecc_corrected_WIDTH                1
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ecc_corrected_MASK                 (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ecc_corrected_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ecc_corrected_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ecc_corrected_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ecc_corrected_CLEAR                (~LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ecc_corrected_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_ecc_corrected_RESET                0x0

/* Field status_int_st_data_id definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_data_id_POS                        6
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_data_id_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_data_id_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_data_id_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_data_id_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_data_id_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_data_id_CLEAR                      (~LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_data_id_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_data_id_RESET                      0x0

/* Field status_int_st_pld_crc_fatal definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pld_crc_fatal_POS                  5
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pld_crc_fatal_WIDTH                1
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pld_crc_fatal_MASK                 (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pld_crc_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pld_crc_fatal_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pld_crc_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pld_crc_fatal_CLEAR                (~LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pld_crc_fatal_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pld_crc_fatal_RESET                0x0

/* Field status_int_st_crc_frame_fatal definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_crc_frame_fatal_POS                4
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_crc_frame_fatal_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_crc_frame_fatal_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_crc_frame_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_crc_frame_fatal_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_crc_frame_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_crc_frame_fatal_CLEAR              (~LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_crc_frame_fatal_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_crc_frame_fatal_RESET              0x0

/* Field status_int_st_seq_frame_fatal definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_seq_frame_fatal_POS                3
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_seq_frame_fatal_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_seq_frame_fatal_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_seq_frame_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_seq_frame_fatal_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_seq_frame_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_seq_frame_fatal_CLEAR              (~LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_seq_frame_fatal_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_seq_frame_fatal_RESET              0x0

/* Field status_int_st_bndry_frame_fatal definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_bndry_frame_fatal_POS              2
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_bndry_frame_fatal_WIDTH            1
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_bndry_frame_fatal_MASK             (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_bndry_frame_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_bndry_frame_fatal_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_bndry_frame_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_bndry_frame_fatal_CLEAR            (~LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_bndry_frame_fatal_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_bndry_frame_fatal_RESET            0x0

/* Field status_int_st_pkt_fatal definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pkt_fatal_POS                      1
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pkt_fatal_WIDTH                    1
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pkt_fatal_MASK                     (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pkt_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pkt_fatal_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pkt_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pkt_fatal_CLEAR                    (~LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pkt_fatal_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_pkt_fatal_RESET                    0x0

/* Field status_int_st_phy_fatal definitions */
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_fatal_POS                      0
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_fatal_WIDTH                    1
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_fatal_MASK                     (0x1 << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_fatal_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_fatal_POS)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_fatal_CLEAR                    (~LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_fatal_MASK)
#define LPS_CSI2_HOST_INT_ST_MAIN__status_int_st_phy_fatal_RESET                    0x0

/* Register DATA_IDS_1 */
#define LPS_CSI2_HOST_DATA_IDS_1_OFFSET                                             0x10
#define LPS_CSI2_HOST_DATA_IDS_1_SIZE                                               32
#define LPS_CSI2_HOST_DATA_IDS_1_RESET                                              0x0

/* Fields for register DATA_IDS_1 */

/* Field reserved_31_30 definitions */
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_31_30_POS                                30
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_31_30_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_31_30_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_1__reserved_31_30_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_31_30_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_1__reserved_31_30_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_31_30_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_1__reserved_31_30_MASK)
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_31_30_RESET                              0x0

/* Field di3_dt definitions */
#define LPS_CSI2_HOST_DATA_IDS_1__di3_dt_POS                                        24
#define LPS_CSI2_HOST_DATA_IDS_1__di3_dt_WIDTH                                      6
#define LPS_CSI2_HOST_DATA_IDS_1__di3_dt_MASK                                       (0x3f << LPS_CSI2_HOST_DATA_IDS_1__di3_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__di3_dt_SET(x)                                     (((x) & 0x3f ) << LPS_CSI2_HOST_DATA_IDS_1__di3_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__di3_dt_CLEAR                                      (~LPS_CSI2_HOST_DATA_IDS_1__di3_dt_MASK)
#define LPS_CSI2_HOST_DATA_IDS_1__di3_dt_RESET                                      0x0

/* Field reserved_23_22 definitions */
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_23_22_POS                                22
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_23_22_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_23_22_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_1__reserved_23_22_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_23_22_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_1__reserved_23_22_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_23_22_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_1__reserved_23_22_MASK)
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_23_22_RESET                              0x0

/* Field di2_dt definitions */
#define LPS_CSI2_HOST_DATA_IDS_1__di2_dt_POS                                        16
#define LPS_CSI2_HOST_DATA_IDS_1__di2_dt_WIDTH                                      6
#define LPS_CSI2_HOST_DATA_IDS_1__di2_dt_MASK                                       (0x3f << LPS_CSI2_HOST_DATA_IDS_1__di2_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__di2_dt_SET(x)                                     (((x) & 0x3f ) << LPS_CSI2_HOST_DATA_IDS_1__di2_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__di2_dt_CLEAR                                      (~LPS_CSI2_HOST_DATA_IDS_1__di2_dt_MASK)
#define LPS_CSI2_HOST_DATA_IDS_1__di2_dt_RESET                                      0x0

/* Field reserved_15_14 definitions */
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_15_14_POS                                14
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_15_14_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_15_14_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_1__reserved_15_14_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_15_14_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_1__reserved_15_14_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_15_14_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_1__reserved_15_14_MASK)
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_15_14_RESET                              0x0

/* Field di1_dt definitions */
#define LPS_CSI2_HOST_DATA_IDS_1__di1_dt_POS                                        8
#define LPS_CSI2_HOST_DATA_IDS_1__di1_dt_WIDTH                                      6
#define LPS_CSI2_HOST_DATA_IDS_1__di1_dt_MASK                                       (0x3f << LPS_CSI2_HOST_DATA_IDS_1__di1_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__di1_dt_SET(x)                                     (((x) & 0x3f ) << LPS_CSI2_HOST_DATA_IDS_1__di1_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__di1_dt_CLEAR                                      (~LPS_CSI2_HOST_DATA_IDS_1__di1_dt_MASK)
#define LPS_CSI2_HOST_DATA_IDS_1__di1_dt_RESET                                      0x0

/* Field reserved_7_6 definitions */
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_7_6_POS                                  6
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_7_6_WIDTH                                2
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_7_6_MASK                                 (0x3 << LPS_CSI2_HOST_DATA_IDS_1__reserved_7_6_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_7_6_SET(x)                               (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_1__reserved_7_6_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_7_6_CLEAR                                (~LPS_CSI2_HOST_DATA_IDS_1__reserved_7_6_MASK)
#define LPS_CSI2_HOST_DATA_IDS_1__reserved_7_6_RESET                                0x0

/* Field di0_dt definitions */
#define LPS_CSI2_HOST_DATA_IDS_1__di0_dt_POS                                        0
#define LPS_CSI2_HOST_DATA_IDS_1__di0_dt_WIDTH                                      6
#define LPS_CSI2_HOST_DATA_IDS_1__di0_dt_MASK                                       (0x3f << LPS_CSI2_HOST_DATA_IDS_1__di0_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__di0_dt_SET(x)                                     (((x) & 0x3f ) << LPS_CSI2_HOST_DATA_IDS_1__di0_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_1__di0_dt_CLEAR                                      (~LPS_CSI2_HOST_DATA_IDS_1__di0_dt_MASK)
#define LPS_CSI2_HOST_DATA_IDS_1__di0_dt_RESET                                      0x0

/* Register DATA_IDS_2 */
#define LPS_CSI2_HOST_DATA_IDS_2_OFFSET                                             0x14
#define LPS_CSI2_HOST_DATA_IDS_2_SIZE                                               32
#define LPS_CSI2_HOST_DATA_IDS_2_RESET                                              0x0

/* Fields for register DATA_IDS_2 */

/* Field reserved_31_30 definitions */
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_31_30_POS                                30
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_31_30_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_31_30_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_2__reserved_31_30_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_31_30_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_2__reserved_31_30_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_31_30_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_2__reserved_31_30_MASK)
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_31_30_RESET                              0x0

/* Field di7_dt definitions */
#define LPS_CSI2_HOST_DATA_IDS_2__di7_dt_POS                                        24
#define LPS_CSI2_HOST_DATA_IDS_2__di7_dt_WIDTH                                      6
#define LPS_CSI2_HOST_DATA_IDS_2__di7_dt_MASK                                       (0x3f << LPS_CSI2_HOST_DATA_IDS_2__di7_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__di7_dt_SET(x)                                     (((x) & 0x3f ) << LPS_CSI2_HOST_DATA_IDS_2__di7_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__di7_dt_CLEAR                                      (~LPS_CSI2_HOST_DATA_IDS_2__di7_dt_MASK)
#define LPS_CSI2_HOST_DATA_IDS_2__di7_dt_RESET                                      0x0

/* Field reserved_23_22 definitions */
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_23_22_POS                                22
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_23_22_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_23_22_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_2__reserved_23_22_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_23_22_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_2__reserved_23_22_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_23_22_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_2__reserved_23_22_MASK)
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_23_22_RESET                              0x0

/* Field di6_dt definitions */
#define LPS_CSI2_HOST_DATA_IDS_2__di6_dt_POS                                        16
#define LPS_CSI2_HOST_DATA_IDS_2__di6_dt_WIDTH                                      6
#define LPS_CSI2_HOST_DATA_IDS_2__di6_dt_MASK                                       (0x3f << LPS_CSI2_HOST_DATA_IDS_2__di6_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__di6_dt_SET(x)                                     (((x) & 0x3f ) << LPS_CSI2_HOST_DATA_IDS_2__di6_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__di6_dt_CLEAR                                      (~LPS_CSI2_HOST_DATA_IDS_2__di6_dt_MASK)
#define LPS_CSI2_HOST_DATA_IDS_2__di6_dt_RESET                                      0x0

/* Field reserved_15_14 definitions */
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_15_14_POS                                14
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_15_14_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_15_14_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_2__reserved_15_14_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_15_14_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_2__reserved_15_14_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_15_14_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_2__reserved_15_14_MASK)
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_15_14_RESET                              0x0

/* Field di5_dt definitions */
#define LPS_CSI2_HOST_DATA_IDS_2__di5_dt_POS                                        8
#define LPS_CSI2_HOST_DATA_IDS_2__di5_dt_WIDTH                                      6
#define LPS_CSI2_HOST_DATA_IDS_2__di5_dt_MASK                                       (0x3f << LPS_CSI2_HOST_DATA_IDS_2__di5_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__di5_dt_SET(x)                                     (((x) & 0x3f ) << LPS_CSI2_HOST_DATA_IDS_2__di5_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__di5_dt_CLEAR                                      (~LPS_CSI2_HOST_DATA_IDS_2__di5_dt_MASK)
#define LPS_CSI2_HOST_DATA_IDS_2__di5_dt_RESET                                      0x0

/* Field reserved_7_6 definitions */
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_7_6_POS                                  6
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_7_6_WIDTH                                2
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_7_6_MASK                                 (0x3 << LPS_CSI2_HOST_DATA_IDS_2__reserved_7_6_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_7_6_SET(x)                               (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_2__reserved_7_6_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_7_6_CLEAR                                (~LPS_CSI2_HOST_DATA_IDS_2__reserved_7_6_MASK)
#define LPS_CSI2_HOST_DATA_IDS_2__reserved_7_6_RESET                                0x0

/* Field di4_dt definitions */
#define LPS_CSI2_HOST_DATA_IDS_2__di4_dt_POS                                        0
#define LPS_CSI2_HOST_DATA_IDS_2__di4_dt_WIDTH                                      6
#define LPS_CSI2_HOST_DATA_IDS_2__di4_dt_MASK                                       (0x3f << LPS_CSI2_HOST_DATA_IDS_2__di4_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__di4_dt_SET(x)                                     (((x) & 0x3f ) << LPS_CSI2_HOST_DATA_IDS_2__di4_dt_POS)
#define LPS_CSI2_HOST_DATA_IDS_2__di4_dt_CLEAR                                      (~LPS_CSI2_HOST_DATA_IDS_2__di4_dt_MASK)
#define LPS_CSI2_HOST_DATA_IDS_2__di4_dt_RESET                                      0x0

/* Register DATA_IDS_VC_1 */
#define LPS_CSI2_HOST_DATA_IDS_VC_1_OFFSET                                          0x30
#define LPS_CSI2_HOST_DATA_IDS_VC_1_SIZE                                            32
#define LPS_CSI2_HOST_DATA_IDS_VC_1_RESET                                           0x0

/* Fields for register DATA_IDS_VC_1 */

/* Field reserved_31_29 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_31_29_POS                             29
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_31_29_WIDTH                           3
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_31_29_MASK                            (0x7 << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_31_29_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_31_29_SET(x)                          (((x) & 0x7 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_31_29_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_31_29_CLEAR                           (~LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_31_29_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_31_29_RESET                           0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_28_POS                                28
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_28_WIDTH                              1
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_28_MASK                               (0x1 << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_28_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_28_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_28_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_28_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_28_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_28_RESET                              0x0

/* Field di3_vcx_0_1 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vcx_0_1_POS                                26
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vcx_0_1_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vcx_0_1_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vcx_0_1_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vcx_0_1_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vcx_0_1_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vcx_0_1_RESET                              0x0

/* Field di3_vc definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vc_POS                                     24
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vc_WIDTH                                   2
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vc_MASK                                    (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vc_SET(x)                                  (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vc_CLEAR                                   (~LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vc_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di3_vc_RESET                                   0x0

/* Field reserved_23_21 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_23_21_POS                             21
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_23_21_WIDTH                           3
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_23_21_MASK                            (0x7 << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_23_21_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_23_21_SET(x)                          (((x) & 0x7 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_23_21_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_23_21_CLEAR                           (~LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_23_21_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_23_21_RESET                           0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_20_POS                                20
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_20_WIDTH                              1
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_20_MASK                               (0x1 << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_20_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_20_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_20_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_20_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_20_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_20_RESET                              0x0

/* Field di2_vcx_0_1 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vcx_0_1_POS                                18
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vcx_0_1_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vcx_0_1_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vcx_0_1_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vcx_0_1_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vcx_0_1_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vcx_0_1_RESET                              0x0

/* Field di2_vc definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vc_POS                                     16
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vc_WIDTH                                   2
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vc_MASK                                    (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vc_SET(x)                                  (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vc_CLEAR                                   (~LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vc_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di2_vc_RESET                                   0x0

/* Field reserved_15_13 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_15_13_POS                             13
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_15_13_WIDTH                           3
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_15_13_MASK                            (0x7 << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_15_13_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_15_13_SET(x)                          (((x) & 0x7 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_15_13_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_15_13_CLEAR                           (~LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_15_13_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_15_13_RESET                           0x0

/* Field reserved_12 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_12_POS                                12
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_12_WIDTH                              1
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_12_MASK                               (0x1 << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_12_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_12_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_12_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_12_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_12_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_12_RESET                              0x0

/* Field di1_vcx_0_1 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vcx_0_1_POS                                10
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vcx_0_1_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vcx_0_1_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vcx_0_1_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vcx_0_1_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vcx_0_1_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vcx_0_1_RESET                              0x0

/* Field di1_vc definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vc_POS                                     8
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vc_WIDTH                                   2
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vc_MASK                                    (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vc_SET(x)                                  (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vc_CLEAR                                   (~LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vc_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di1_vc_RESET                                   0x0

/* Field reserved_7_5 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_7_5_POS                               5
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_7_5_WIDTH                             3
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_7_5_MASK                              (0x7 << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_7_5_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_7_5_SET(x)                            (((x) & 0x7 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_7_5_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_7_5_CLEAR                             (~LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_7_5_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_7_5_RESET                             0x0

/* Field reserved_4 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_4_POS                                 4
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_4_WIDTH                               1
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_4_MASK                                (0x1 << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_4_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_4_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_4_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_4_CLEAR                               (~LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_4_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__reserved_4_RESET                               0x0

/* Field di0_vcx_0_1 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vcx_0_1_POS                                2
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vcx_0_1_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vcx_0_1_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vcx_0_1_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vcx_0_1_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vcx_0_1_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vcx_0_1_RESET                              0x0

/* Field di0_vc definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vc_POS                                     0
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vc_WIDTH                                   2
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vc_MASK                                    (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vc_SET(x)                                  (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vc_CLEAR                                   (~LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vc_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_1__di0_vc_RESET                                   0x0

/* Register DATA_IDS_VC_2 */
#define LPS_CSI2_HOST_DATA_IDS_VC_2_OFFSET                                          0x34
#define LPS_CSI2_HOST_DATA_IDS_VC_2_SIZE                                            32
#define LPS_CSI2_HOST_DATA_IDS_VC_2_RESET                                           0x0

/* Fields for register DATA_IDS_VC_2 */

/* Field reserved_31_29 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_31_29_POS                             29
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_31_29_WIDTH                           3
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_31_29_MASK                            (0x7 << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_31_29_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_31_29_SET(x)                          (((x) & 0x7 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_31_29_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_31_29_CLEAR                           (~LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_31_29_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_31_29_RESET                           0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_28_POS                                28
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_28_WIDTH                              1
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_28_MASK                               (0x1 << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_28_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_28_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_28_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_28_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_28_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_28_RESET                              0x0

/* Field di7_vcx_0_1 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vcx_0_1_POS                                26
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vcx_0_1_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vcx_0_1_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vcx_0_1_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vcx_0_1_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vcx_0_1_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vcx_0_1_RESET                              0x0

/* Field di7_vc definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vc_POS                                     24
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vc_WIDTH                                   2
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vc_MASK                                    (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vc_SET(x)                                  (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vc_CLEAR                                   (~LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vc_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di7_vc_RESET                                   0x0

/* Field reserved_23_21 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_23_21_POS                             21
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_23_21_WIDTH                           3
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_23_21_MASK                            (0x7 << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_23_21_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_23_21_SET(x)                          (((x) & 0x7 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_23_21_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_23_21_CLEAR                           (~LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_23_21_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_23_21_RESET                           0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_20_POS                                20
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_20_WIDTH                              1
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_20_MASK                               (0x1 << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_20_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_20_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_20_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_20_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_20_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_20_RESET                              0x0

/* Field di6_vcx_0_1 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vcx_0_1_POS                                18
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vcx_0_1_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vcx_0_1_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vcx_0_1_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vcx_0_1_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vcx_0_1_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vcx_0_1_RESET                              0x0

/* Field di6_vc definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vc_POS                                     16
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vc_WIDTH                                   2
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vc_MASK                                    (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vc_SET(x)                                  (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vc_CLEAR                                   (~LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vc_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di6_vc_RESET                                   0x0

/* Field reserved_15_13 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_15_13_POS                             13
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_15_13_WIDTH                           3
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_15_13_MASK                            (0x7 << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_15_13_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_15_13_SET(x)                          (((x) & 0x7 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_15_13_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_15_13_CLEAR                           (~LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_15_13_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_15_13_RESET                           0x0

/* Field reserved_12 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_12_POS                                12
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_12_WIDTH                              1
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_12_MASK                               (0x1 << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_12_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_12_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_12_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_12_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_12_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_12_RESET                              0x0

/* Field di5_vcx_0_1 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vcx_0_1_POS                                10
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vcx_0_1_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vcx_0_1_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vcx_0_1_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vcx_0_1_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vcx_0_1_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vcx_0_1_RESET                              0x0

/* Field di5_vc definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vc_POS                                     8
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vc_WIDTH                                   2
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vc_MASK                                    (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vc_SET(x)                                  (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vc_CLEAR                                   (~LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vc_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di5_vc_RESET                                   0x0

/* Field reserved_7_5 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_7_5_POS                               5
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_7_5_WIDTH                             3
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_7_5_MASK                              (0x7 << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_7_5_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_7_5_SET(x)                            (((x) & 0x7 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_7_5_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_7_5_CLEAR                             (~LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_7_5_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_7_5_RESET                             0x0

/* Field reserved_4 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_4_POS                                 4
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_4_WIDTH                               1
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_4_MASK                                (0x1 << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_4_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_4_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_4_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_4_CLEAR                               (~LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_4_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__reserved_4_RESET                               0x0

/* Field di4_vcx_0_1 definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vcx_0_1_POS                                2
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vcx_0_1_WIDTH                              2
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vcx_0_1_MASK                               (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vcx_0_1_SET(x)                             (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vcx_0_1_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vcx_0_1_CLEAR                              (~LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vcx_0_1_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vcx_0_1_RESET                              0x0

/* Field di4_vc definitions */
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vc_POS                                     0
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vc_WIDTH                                   2
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vc_MASK                                    (0x3 << LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vc_SET(x)                                  (((x) & 0x3 ) << LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vc_POS)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vc_CLEAR                                   (~LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vc_MASK)
#define LPS_CSI2_HOST_DATA_IDS_VC_2__di4_vc_RESET                                   0x0

/* Register PHY_SHUTDOWNZ */
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ_OFFSET                                          0x40
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ_SIZE                                            32
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ_RESET                                           0x0

/* Fields for register PHY_SHUTDOWNZ */

/* Field reserved_31_1 definitions */
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ__reserved_31_1_POS                              1
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ__reserved_31_1_WIDTH                            31
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ__reserved_31_1_MASK                             (0x7fffffff << LPS_CSI2_HOST_PHY_SHUTDOWNZ__reserved_31_1_POS)
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ__reserved_31_1_SET(x)                           (((x) & 0x7fffffff ) << LPS_CSI2_HOST_PHY_SHUTDOWNZ__reserved_31_1_POS)
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ__reserved_31_1_CLEAR                            (~LPS_CSI2_HOST_PHY_SHUTDOWNZ__reserved_31_1_MASK)
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ__reserved_31_1_RESET                            0x0

/* Field phy_shutdownz definitions */
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ__phy_shutdownz_POS                              0
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ__phy_shutdownz_WIDTH                            1
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ__phy_shutdownz_MASK                             (0x1 << LPS_CSI2_HOST_PHY_SHUTDOWNZ__phy_shutdownz_POS)
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ__phy_shutdownz_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_SHUTDOWNZ__phy_shutdownz_POS)
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ__phy_shutdownz_CLEAR                            (~LPS_CSI2_HOST_PHY_SHUTDOWNZ__phy_shutdownz_MASK)
#define LPS_CSI2_HOST_PHY_SHUTDOWNZ__phy_shutdownz_RESET                            0x0

/* Register DPHY_RSTZ */
#define LPS_CSI2_HOST_DPHY_RSTZ_OFFSET                                              0x44
#define LPS_CSI2_HOST_DPHY_RSTZ_SIZE                                                32
#define LPS_CSI2_HOST_DPHY_RSTZ_RESET                                               0x0

/* Fields for register DPHY_RSTZ */

/* Field reserved_31_1 definitions */
#define LPS_CSI2_HOST_DPHY_RSTZ__reserved_31_1_POS                                  1
#define LPS_CSI2_HOST_DPHY_RSTZ__reserved_31_1_WIDTH                                31
#define LPS_CSI2_HOST_DPHY_RSTZ__reserved_31_1_MASK                                 (0x7fffffff << LPS_CSI2_HOST_DPHY_RSTZ__reserved_31_1_POS)
#define LPS_CSI2_HOST_DPHY_RSTZ__reserved_31_1_SET(x)                               (((x) & 0x7fffffff ) << LPS_CSI2_HOST_DPHY_RSTZ__reserved_31_1_POS)
#define LPS_CSI2_HOST_DPHY_RSTZ__reserved_31_1_CLEAR                                (~LPS_CSI2_HOST_DPHY_RSTZ__reserved_31_1_MASK)
#define LPS_CSI2_HOST_DPHY_RSTZ__reserved_31_1_RESET                                0x0

/* Field dphy_rstz definitions */
#define LPS_CSI2_HOST_DPHY_RSTZ__dphy_rstz_POS                                      0
#define LPS_CSI2_HOST_DPHY_RSTZ__dphy_rstz_WIDTH                                    1
#define LPS_CSI2_HOST_DPHY_RSTZ__dphy_rstz_MASK                                     (0x1 << LPS_CSI2_HOST_DPHY_RSTZ__dphy_rstz_POS)
#define LPS_CSI2_HOST_DPHY_RSTZ__dphy_rstz_SET(x)                                   (((x) & 0x1 ) << LPS_CSI2_HOST_DPHY_RSTZ__dphy_rstz_POS)
#define LPS_CSI2_HOST_DPHY_RSTZ__dphy_rstz_CLEAR                                    (~LPS_CSI2_HOST_DPHY_RSTZ__dphy_rstz_MASK)
#define LPS_CSI2_HOST_DPHY_RSTZ__dphy_rstz_RESET                                    0x0

/* Register PHY_RX */
#define LPS_CSI2_HOST_PHY_RX_OFFSET                                                 0x48
#define LPS_CSI2_HOST_PHY_RX_SIZE                                                   32
#define LPS_CSI2_HOST_PHY_RX_RESET                                                  0x10000

/* Fields for register PHY_RX */

/* Field reserved_31_18 definitions */
#define LPS_CSI2_HOST_PHY_RX__reserved_31_18_POS                                    18
#define LPS_CSI2_HOST_PHY_RX__reserved_31_18_WIDTH                                  14
#define LPS_CSI2_HOST_PHY_RX__reserved_31_18_MASK                                   (0x3fff << LPS_CSI2_HOST_PHY_RX__reserved_31_18_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_31_18_SET(x)                                 (((x) & 0x3fff ) << LPS_CSI2_HOST_PHY_RX__reserved_31_18_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_31_18_CLEAR                                  (~LPS_CSI2_HOST_PHY_RX__reserved_31_18_MASK)
#define LPS_CSI2_HOST_PHY_RX__reserved_31_18_RESET                                  0x0

/* Field phy_rxclkactivehs definitions */
#define LPS_CSI2_HOST_PHY_RX__phy_rxclkactivehs_POS                                 17
#define LPS_CSI2_HOST_PHY_RX__phy_rxclkactivehs_WIDTH                               1
#define LPS_CSI2_HOST_PHY_RX__phy_rxclkactivehs_MASK                                (0x1 << LPS_CSI2_HOST_PHY_RX__phy_rxclkactivehs_POS)
#define LPS_CSI2_HOST_PHY_RX__phy_rxclkactivehs_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_RX__phy_rxclkactivehs_POS)
#define LPS_CSI2_HOST_PHY_RX__phy_rxclkactivehs_CLEAR                               (~LPS_CSI2_HOST_PHY_RX__phy_rxclkactivehs_MASK)
#define LPS_CSI2_HOST_PHY_RX__phy_rxclkactivehs_RESET                               0x0

/* Field phy_rxulpsclknot definitions */
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsclknot_POS                                  16
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsclknot_WIDTH                                1
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsclknot_MASK                                 (0x1 << LPS_CSI2_HOST_PHY_RX__phy_rxulpsclknot_POS)
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsclknot_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_RX__phy_rxulpsclknot_POS)
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsclknot_CLEAR                                (~LPS_CSI2_HOST_PHY_RX__phy_rxulpsclknot_MASK)
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsclknot_RESET                                0x1

/* Field reserved_15_8 definitions */
#define LPS_CSI2_HOST_PHY_RX__reserved_15_8_POS                                     8
#define LPS_CSI2_HOST_PHY_RX__reserved_15_8_WIDTH                                   8
#define LPS_CSI2_HOST_PHY_RX__reserved_15_8_MASK                                    (0xff << LPS_CSI2_HOST_PHY_RX__reserved_15_8_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_15_8_SET(x)                                  (((x) & 0xff ) << LPS_CSI2_HOST_PHY_RX__reserved_15_8_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_15_8_CLEAR                                   (~LPS_CSI2_HOST_PHY_RX__reserved_15_8_MASK)
#define LPS_CSI2_HOST_PHY_RX__reserved_15_8_RESET                                   0x0

/* Field reserved_7 definitions */
#define LPS_CSI2_HOST_PHY_RX__reserved_7_POS                                        7
#define LPS_CSI2_HOST_PHY_RX__reserved_7_WIDTH                                      1
#define LPS_CSI2_HOST_PHY_RX__reserved_7_MASK                                       (0x1 << LPS_CSI2_HOST_PHY_RX__reserved_7_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_7_SET(x)                                     (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_RX__reserved_7_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_7_CLEAR                                      (~LPS_CSI2_HOST_PHY_RX__reserved_7_MASK)
#define LPS_CSI2_HOST_PHY_RX__reserved_7_RESET                                      0x0

/* Field reserved_6 definitions */
#define LPS_CSI2_HOST_PHY_RX__reserved_6_POS                                        6
#define LPS_CSI2_HOST_PHY_RX__reserved_6_WIDTH                                      1
#define LPS_CSI2_HOST_PHY_RX__reserved_6_MASK                                       (0x1 << LPS_CSI2_HOST_PHY_RX__reserved_6_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_6_SET(x)                                     (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_RX__reserved_6_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_6_CLEAR                                      (~LPS_CSI2_HOST_PHY_RX__reserved_6_MASK)
#define LPS_CSI2_HOST_PHY_RX__reserved_6_RESET                                      0x0

/* Field reserved_5 definitions */
#define LPS_CSI2_HOST_PHY_RX__reserved_5_POS                                        5
#define LPS_CSI2_HOST_PHY_RX__reserved_5_WIDTH                                      1
#define LPS_CSI2_HOST_PHY_RX__reserved_5_MASK                                       (0x1 << LPS_CSI2_HOST_PHY_RX__reserved_5_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_5_SET(x)                                     (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_RX__reserved_5_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_5_CLEAR                                      (~LPS_CSI2_HOST_PHY_RX__reserved_5_MASK)
#define LPS_CSI2_HOST_PHY_RX__reserved_5_RESET                                      0x0

/* Field reserved_4 definitions */
#define LPS_CSI2_HOST_PHY_RX__reserved_4_POS                                        4
#define LPS_CSI2_HOST_PHY_RX__reserved_4_WIDTH                                      1
#define LPS_CSI2_HOST_PHY_RX__reserved_4_MASK                                       (0x1 << LPS_CSI2_HOST_PHY_RX__reserved_4_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_4_SET(x)                                     (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_RX__reserved_4_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_4_CLEAR                                      (~LPS_CSI2_HOST_PHY_RX__reserved_4_MASK)
#define LPS_CSI2_HOST_PHY_RX__reserved_4_RESET                                      0x0

/* Field reserved_3 definitions */
#define LPS_CSI2_HOST_PHY_RX__reserved_3_POS                                        3
#define LPS_CSI2_HOST_PHY_RX__reserved_3_WIDTH                                      1
#define LPS_CSI2_HOST_PHY_RX__reserved_3_MASK                                       (0x1 << LPS_CSI2_HOST_PHY_RX__reserved_3_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_3_SET(x)                                     (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_RX__reserved_3_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_3_CLEAR                                      (~LPS_CSI2_HOST_PHY_RX__reserved_3_MASK)
#define LPS_CSI2_HOST_PHY_RX__reserved_3_RESET                                      0x0

/* Field reserved_2 definitions */
#define LPS_CSI2_HOST_PHY_RX__reserved_2_POS                                        2
#define LPS_CSI2_HOST_PHY_RX__reserved_2_WIDTH                                      1
#define LPS_CSI2_HOST_PHY_RX__reserved_2_MASK                                       (0x1 << LPS_CSI2_HOST_PHY_RX__reserved_2_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_2_SET(x)                                     (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_RX__reserved_2_POS)
#define LPS_CSI2_HOST_PHY_RX__reserved_2_CLEAR                                      (~LPS_CSI2_HOST_PHY_RX__reserved_2_MASK)
#define LPS_CSI2_HOST_PHY_RX__reserved_2_RESET                                      0x0

/* Field phy_rxulpsesc_1 definitions */
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_1_POS                                   1
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_1_WIDTH                                 1
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_1_MASK                                  (0x1 << LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_1_POS)
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_1_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_1_POS)
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_1_CLEAR                                 (~LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_1_MASK)
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_1_RESET                                 0x0

/* Field phy_rxulpsesc_0 definitions */
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_0_POS                                   0
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_0_WIDTH                                 1
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_0_MASK                                  (0x1 << LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_0_POS)
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_0_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_0_POS)
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_0_CLEAR                                 (~LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_0_MASK)
#define LPS_CSI2_HOST_PHY_RX__phy_rxulpsesc_0_RESET                                 0x0

/* Register PHY_STOPSTATE */
#define LPS_CSI2_HOST_PHY_STOPSTATE_OFFSET                                          0x4c
#define LPS_CSI2_HOST_PHY_STOPSTATE_SIZE                                            32
#define LPS_CSI2_HOST_PHY_STOPSTATE_RESET                                           0x0

/* Fields for register PHY_STOPSTATE */

/* Field reserved_31_17 definitions */
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_31_17_POS                             17
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_31_17_WIDTH                           15
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_31_17_MASK                            (0x7fff << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_31_17_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_31_17_SET(x)                          (((x) & 0x7fff ) << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_31_17_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_31_17_CLEAR                           (~LPS_CSI2_HOST_PHY_STOPSTATE__reserved_31_17_MASK)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_31_17_RESET                           0x0

/* Field phy_stopstateclk definitions */
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstateclk_POS                           16
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstateclk_WIDTH                         1
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstateclk_MASK                          (0x1 << LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstateclk_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstateclk_SET(x)                        (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstateclk_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstateclk_CLEAR                         (~LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstateclk_MASK)
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstateclk_RESET                         0x0

/* Field reserved_15_8 definitions */
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_15_8_POS                              8
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_15_8_WIDTH                            8
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_15_8_MASK                             (0xff << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_15_8_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_15_8_SET(x)                           (((x) & 0xff ) << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_15_8_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_15_8_CLEAR                            (~LPS_CSI2_HOST_PHY_STOPSTATE__reserved_15_8_MASK)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_15_8_RESET                            0x0

/* Field reserved_7 definitions */
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_7_POS                                 7
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_7_WIDTH                               1
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_7_MASK                                (0x1 << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_7_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_7_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_7_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_7_CLEAR                               (~LPS_CSI2_HOST_PHY_STOPSTATE__reserved_7_MASK)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_7_RESET                               0x0

/* Field reserved_6 definitions */
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_6_POS                                 6
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_6_WIDTH                               1
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_6_MASK                                (0x1 << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_6_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_6_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_6_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_6_CLEAR                               (~LPS_CSI2_HOST_PHY_STOPSTATE__reserved_6_MASK)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_6_RESET                               0x0

/* Field reserved_5 definitions */
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_5_POS                                 5
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_5_WIDTH                               1
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_5_MASK                                (0x1 << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_5_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_5_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_5_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_5_CLEAR                               (~LPS_CSI2_HOST_PHY_STOPSTATE__reserved_5_MASK)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_5_RESET                               0x0

/* Field reserved_4 definitions */
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_4_POS                                 4
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_4_WIDTH                               1
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_4_MASK                                (0x1 << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_4_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_4_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_4_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_4_CLEAR                               (~LPS_CSI2_HOST_PHY_STOPSTATE__reserved_4_MASK)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_4_RESET                               0x0

/* Field reserved_3 definitions */
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_3_POS                                 3
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_3_WIDTH                               1
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_3_MASK                                (0x1 << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_3_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_3_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_3_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_3_CLEAR                               (~LPS_CSI2_HOST_PHY_STOPSTATE__reserved_3_MASK)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_3_RESET                               0x0

/* Field reserved_2 definitions */
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_2_POS                                 2
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_2_WIDTH                               1
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_2_MASK                                (0x1 << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_2_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_2_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_STOPSTATE__reserved_2_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_2_CLEAR                               (~LPS_CSI2_HOST_PHY_STOPSTATE__reserved_2_MASK)
#define LPS_CSI2_HOST_PHY_STOPSTATE__reserved_2_RESET                               0x0

/* Field phy_stopstatedata_1 definitions */
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_1_POS                        1
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_1_WIDTH                      1
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_1_MASK                       (0x1 << LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_1_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_1_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_1_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_1_CLEAR                      (~LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_1_MASK)
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_1_RESET                      0x0

/* Field phy_stopstatedata_0 definitions */
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_0_POS                        0
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_0_WIDTH                      1
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_0_MASK                       (0x1 << LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_0_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_0_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_0_POS)
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_0_CLEAR                      (~LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_0_MASK)
#define LPS_CSI2_HOST_PHY_STOPSTATE__phy_stopstatedata_0_RESET                      0x0

/* Register PHY_TEST_CTRL0 */
#define LPS_CSI2_HOST_PHY_TEST_CTRL0_OFFSET                                         0x50
#define LPS_CSI2_HOST_PHY_TEST_CTRL0_SIZE                                           32
#define LPS_CSI2_HOST_PHY_TEST_CTRL0_RESET                                          0x1

/* Fields for register PHY_TEST_CTRL0 */

/* Field reserved_31_2 definitions */
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__reserved_31_2_POS                             2
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__reserved_31_2_WIDTH                           30
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__reserved_31_2_MASK                            (0x3fffffff << LPS_CSI2_HOST_PHY_TEST_CTRL0__reserved_31_2_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__reserved_31_2_SET(x)                          (((x) & 0x3fffffff ) << LPS_CSI2_HOST_PHY_TEST_CTRL0__reserved_31_2_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__reserved_31_2_CLEAR                           (~LPS_CSI2_HOST_PHY_TEST_CTRL0__reserved_31_2_MASK)
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__reserved_31_2_RESET                           0x0

/* Field phy_testclk definitions */
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclk_POS                               1
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclk_WIDTH                             1
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclk_MASK                              (0x1 << LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclk_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclk_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclk_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclk_CLEAR                             (~LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclk_MASK)
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclk_RESET                             0x0

/* Field phy_testclr definitions */
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclr_POS                               0
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclr_WIDTH                             1
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclr_MASK                              (0x1 << LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclr_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclr_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclr_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclr_CLEAR                             (~LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclr_MASK)
#define LPS_CSI2_HOST_PHY_TEST_CTRL0__phy_testclr_RESET                             0x1

/* Register PHY_TEST_CTRL1 */
#define LPS_CSI2_HOST_PHY_TEST_CTRL1_OFFSET                                         0x54
#define LPS_CSI2_HOST_PHY_TEST_CTRL1_SIZE                                           32
#define LPS_CSI2_HOST_PHY_TEST_CTRL1_RESET                                          0x0

/* Fields for register PHY_TEST_CTRL1 */

/* Field reserved_31_17 definitions */
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__reserved_31_17_POS                            17
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__reserved_31_17_WIDTH                          15
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__reserved_31_17_MASK                           (0x7fff << LPS_CSI2_HOST_PHY_TEST_CTRL1__reserved_31_17_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__reserved_31_17_SET(x)                         (((x) & 0x7fff ) << LPS_CSI2_HOST_PHY_TEST_CTRL1__reserved_31_17_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__reserved_31_17_CLEAR                          (~LPS_CSI2_HOST_PHY_TEST_CTRL1__reserved_31_17_MASK)
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__reserved_31_17_RESET                          0x0

/* Field phy_testen definitions */
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testen_POS                                16
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testen_WIDTH                              1
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testen_MASK                               (0x1 << LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testen_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testen_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testen_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testen_CLEAR                              (~LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testen_MASK)
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testen_RESET                              0x0

/* Field phy_testdout definitions */
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdout_POS                              8
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdout_WIDTH                            8
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdout_MASK                             (0xff << LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdout_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdout_SET(x)                           (((x) & 0xff ) << LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdout_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdout_CLEAR                            (~LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdout_MASK)
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdout_RESET                            0x0

/* Field phy_testdin definitions */
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdin_POS                               0
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdin_WIDTH                             8
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdin_MASK                              (0xff << LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdin_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdin_SET(x)                            (((x) & 0xff ) << LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdin_POS)
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdin_CLEAR                             (~LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdin_MASK)
#define LPS_CSI2_HOST_PHY_TEST_CTRL1__phy_testdin_RESET                             0x0

/* Register PPI_PG_PATTERN_VRES */
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES_OFFSET                                    0x60
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES_SIZE                                      32
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES_RESET                                     0x0

/* Fields for register PPI_PG_PATTERN_VRES */

/* Field reserved_31_16 definitions */
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__reserved_31_16_POS                       16
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__reserved_31_16_WIDTH                     16
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__reserved_31_16_MASK                      (0xffff << LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__reserved_31_16_POS)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__reserved_31_16_SET(x)                    (((x) & 0xffff ) << LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__reserved_31_16_POS)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__reserved_31_16_CLEAR                     (~LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__reserved_31_16_MASK)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__reserved_31_16_RESET                     0x0

/* Field ppi_pg_pattern_vres definitions */
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__ppi_pg_pattern_vres_POS                  0
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__ppi_pg_pattern_vres_WIDTH                16
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__ppi_pg_pattern_vres_MASK                 (0xffff << LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__ppi_pg_pattern_vres_POS)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__ppi_pg_pattern_vres_SET(x)               (((x) & 0xffff ) << LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__ppi_pg_pattern_vres_POS)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__ppi_pg_pattern_vres_CLEAR                (~LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__ppi_pg_pattern_vres_MASK)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_VRES__ppi_pg_pattern_vres_RESET                0x0

/* Register PPI_PG_PATTERN_HRES */
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES_OFFSET                                    0x64
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES_SIZE                                      32
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES_RESET                                     0x0

/* Fields for register PPI_PG_PATTERN_HRES */

/* Field reserved_31_26 definitions */
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__reserved_31_26_POS                       26
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__reserved_31_26_WIDTH                     6
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__reserved_31_26_MASK                      (0x3f << LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__reserved_31_26_POS)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__reserved_31_26_SET(x)                    (((x) & 0x3f ) << LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__reserved_31_26_POS)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__reserved_31_26_CLEAR                     (~LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__reserved_31_26_MASK)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__reserved_31_26_RESET                     0x0

/* Field ppi_pg_pkt2pkt_time definitions */
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pkt2pkt_time_POS                  16
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pkt2pkt_time_WIDTH                10
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pkt2pkt_time_MASK                 (0x3ff << LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pkt2pkt_time_POS)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pkt2pkt_time_SET(x)               (((x) & 0x3ff ) << LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pkt2pkt_time_POS)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pkt2pkt_time_CLEAR                (~LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pkt2pkt_time_MASK)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pkt2pkt_time_RESET                0x0

/* Field ppi_pg_pattern_hres definitions */
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pattern_hres_POS                  0
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pattern_hres_WIDTH                16
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pattern_hres_MASK                 (0xffff << LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pattern_hres_POS)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pattern_hres_SET(x)               (((x) & 0xffff ) << LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pattern_hres_POS)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pattern_hres_CLEAR                (~LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pattern_hres_MASK)
#define LPS_CSI2_HOST_PPI_PG_PATTERN_HRES__ppi_pg_pattern_hres_RESET                0x0

/* Register PPI_PG_CONFIG */
#define LPS_CSI2_HOST_PPI_PG_CONFIG_OFFSET                                          0x68
#define LPS_CSI2_HOST_PPI_PG_CONFIG_SIZE                                            32
#define LPS_CSI2_HOST_PPI_PG_CONFIG_RESET                                           0x0

/* Fields for register PPI_PG_CONFIG */

/* Field reserved_31_19 definitions */
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_31_19_POS                             19
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_31_19_WIDTH                           13
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_31_19_MASK                            (0x1fff << LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_31_19_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_31_19_SET(x)                          (((x) & 0x1fff ) << LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_31_19_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_31_19_CLEAR                           (~LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_31_19_MASK)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_31_19_RESET                           0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_18_POS                                18
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_18_WIDTH                              1
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_18_MASK                               (0x1 << LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_18_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_18_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_18_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_18_CLEAR                              (~LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_18_MASK)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_18_RESET                              0x0

/* Field ppi_pg_vcx_0_1 definitions */
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vcx_0_1_POS                             16
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vcx_0_1_WIDTH                           2
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vcx_0_1_MASK                            (0x3 << LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vcx_0_1_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vcx_0_1_SET(x)                          (((x) & 0x3 ) << LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vcx_0_1_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vcx_0_1_CLEAR                           (~LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vcx_0_1_MASK)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vcx_0_1_RESET                           0x0

/* Field ppi_pg_vc definitions */
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vc_POS                                  14
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vc_WIDTH                                2
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vc_MASK                                 (0x3 << LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vc_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vc_SET(x)                               (((x) & 0x3 ) << LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vc_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vc_CLEAR                                (~LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vc_MASK)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_vc_RESET                                0x0

/* Field ppi_pg_datatype definitions */
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_datatype_POS                            8
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_datatype_WIDTH                          6
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_datatype_MASK                           (0x3f << LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_datatype_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_datatype_SET(x)                         (((x) & 0x3f ) << LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_datatype_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_datatype_CLEAR                          (~LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_datatype_MASK)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_datatype_RESET                          0x0

/* Field reserved_7_1 definitions */
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_7_1_POS                               1
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_7_1_WIDTH                             7
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_7_1_MASK                              (0x7f << LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_7_1_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_7_1_SET(x)                            (((x) & 0x7f ) << LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_7_1_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_7_1_CLEAR                             (~LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_7_1_MASK)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__reserved_7_1_RESET                             0x0

/* Field ppi_pg_pattern definitions */
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_pattern_POS                             0
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_pattern_WIDTH                           1
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_pattern_MASK                            (0x1 << LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_pattern_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_pattern_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_pattern_POS)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_pattern_CLEAR                           (~LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_pattern_MASK)
#define LPS_CSI2_HOST_PPI_PG_CONFIG__ppi_pg_pattern_RESET                           0x0

/* Register PPI_PG_ENABLE */
#define LPS_CSI2_HOST_PPI_PG_ENABLE_OFFSET                                          0x6c
#define LPS_CSI2_HOST_PPI_PG_ENABLE_SIZE                                            32
#define LPS_CSI2_HOST_PPI_PG_ENABLE_RESET                                           0x0

/* Fields for register PPI_PG_ENABLE */

/* Field reserved_31_1 definitions */
#define LPS_CSI2_HOST_PPI_PG_ENABLE__reserved_31_1_POS                              1
#define LPS_CSI2_HOST_PPI_PG_ENABLE__reserved_31_1_WIDTH                            31
#define LPS_CSI2_HOST_PPI_PG_ENABLE__reserved_31_1_MASK                             (0x7fffffff << LPS_CSI2_HOST_PPI_PG_ENABLE__reserved_31_1_POS)
#define LPS_CSI2_HOST_PPI_PG_ENABLE__reserved_31_1_SET(x)                           (((x) & 0x7fffffff ) << LPS_CSI2_HOST_PPI_PG_ENABLE__reserved_31_1_POS)
#define LPS_CSI2_HOST_PPI_PG_ENABLE__reserved_31_1_CLEAR                            (~LPS_CSI2_HOST_PPI_PG_ENABLE__reserved_31_1_MASK)
#define LPS_CSI2_HOST_PPI_PG_ENABLE__reserved_31_1_RESET                            0x0

/* Field ppi_pg_enable definitions */
#define LPS_CSI2_HOST_PPI_PG_ENABLE__ppi_pg_enable_POS                              0
#define LPS_CSI2_HOST_PPI_PG_ENABLE__ppi_pg_enable_WIDTH                            1
#define LPS_CSI2_HOST_PPI_PG_ENABLE__ppi_pg_enable_MASK                             (0x1 << LPS_CSI2_HOST_PPI_PG_ENABLE__ppi_pg_enable_POS)
#define LPS_CSI2_HOST_PPI_PG_ENABLE__ppi_pg_enable_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_PPI_PG_ENABLE__ppi_pg_enable_POS)
#define LPS_CSI2_HOST_PPI_PG_ENABLE__ppi_pg_enable_CLEAR                            (~LPS_CSI2_HOST_PPI_PG_ENABLE__ppi_pg_enable_MASK)
#define LPS_CSI2_HOST_PPI_PG_ENABLE__ppi_pg_enable_RESET                            0x0

/* Register PPI_PG_STATUS */
#define LPS_CSI2_HOST_PPI_PG_STATUS_OFFSET                                          0x70
#define LPS_CSI2_HOST_PPI_PG_STATUS_SIZE                                            32
#define LPS_CSI2_HOST_PPI_PG_STATUS_RESET                                           0x0

/* Fields for register PPI_PG_STATUS */

/* Field reserved_31_1 definitions */
#define LPS_CSI2_HOST_PPI_PG_STATUS__reserved_31_1_POS                              1
#define LPS_CSI2_HOST_PPI_PG_STATUS__reserved_31_1_WIDTH                            31
#define LPS_CSI2_HOST_PPI_PG_STATUS__reserved_31_1_MASK                             (0x7fffffff << LPS_CSI2_HOST_PPI_PG_STATUS__reserved_31_1_POS)
#define LPS_CSI2_HOST_PPI_PG_STATUS__reserved_31_1_SET(x)                           (((x) & 0x7fffffff ) << LPS_CSI2_HOST_PPI_PG_STATUS__reserved_31_1_POS)
#define LPS_CSI2_HOST_PPI_PG_STATUS__reserved_31_1_CLEAR                            (~LPS_CSI2_HOST_PPI_PG_STATUS__reserved_31_1_MASK)
#define LPS_CSI2_HOST_PPI_PG_STATUS__reserved_31_1_RESET                            0x0

/* Field ppi_pg_status definitions */
#define LPS_CSI2_HOST_PPI_PG_STATUS__ppi_pg_status_POS                              0
#define LPS_CSI2_HOST_PPI_PG_STATUS__ppi_pg_status_WIDTH                            1
#define LPS_CSI2_HOST_PPI_PG_STATUS__ppi_pg_status_MASK                             (0x1 << LPS_CSI2_HOST_PPI_PG_STATUS__ppi_pg_status_POS)
#define LPS_CSI2_HOST_PPI_PG_STATUS__ppi_pg_status_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_PPI_PG_STATUS__ppi_pg_status_POS)
#define LPS_CSI2_HOST_PPI_PG_STATUS__ppi_pg_status_CLEAR                            (~LPS_CSI2_HOST_PPI_PG_STATUS__ppi_pg_status_MASK)
#define LPS_CSI2_HOST_PPI_PG_STATUS__ppi_pg_status_RESET                            0x0

/* Register IPI_MODE */
#define LPS_CSI2_HOST_IPI_MODE_OFFSET                                               0x80
#define LPS_CSI2_HOST_IPI_MODE_SIZE                                                 32
#define LPS_CSI2_HOST_IPI_MODE_RESET                                                0x0

/* Fields for register IPI_MODE */

/* Field reserved_31_25 definitions */
#define LPS_CSI2_HOST_IPI_MODE__reserved_31_25_POS                                  25
#define LPS_CSI2_HOST_IPI_MODE__reserved_31_25_WIDTH                                7
#define LPS_CSI2_HOST_IPI_MODE__reserved_31_25_MASK                                 (0x7f << LPS_CSI2_HOST_IPI_MODE__reserved_31_25_POS)
#define LPS_CSI2_HOST_IPI_MODE__reserved_31_25_SET(x)                               (((x) & 0x7f ) << LPS_CSI2_HOST_IPI_MODE__reserved_31_25_POS)
#define LPS_CSI2_HOST_IPI_MODE__reserved_31_25_CLEAR                                (~LPS_CSI2_HOST_IPI_MODE__reserved_31_25_MASK)
#define LPS_CSI2_HOST_IPI_MODE__reserved_31_25_RESET                                0x0

/* Field ipi_enable definitions */
#define LPS_CSI2_HOST_IPI_MODE__ipi_enable_POS                                      24
#define LPS_CSI2_HOST_IPI_MODE__ipi_enable_WIDTH                                    1
#define LPS_CSI2_HOST_IPI_MODE__ipi_enable_MASK                                     (0x1 << LPS_CSI2_HOST_IPI_MODE__ipi_enable_POS)
#define LPS_CSI2_HOST_IPI_MODE__ipi_enable_SET(x)                                   (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_MODE__ipi_enable_POS)
#define LPS_CSI2_HOST_IPI_MODE__ipi_enable_CLEAR                                    (~LPS_CSI2_HOST_IPI_MODE__ipi_enable_MASK)
#define LPS_CSI2_HOST_IPI_MODE__ipi_enable_RESET                                    0x0

/* Field reserved_23_17 definitions */
#define LPS_CSI2_HOST_IPI_MODE__reserved_23_17_POS                                  17
#define LPS_CSI2_HOST_IPI_MODE__reserved_23_17_WIDTH                                7
#define LPS_CSI2_HOST_IPI_MODE__reserved_23_17_MASK                                 (0x7f << LPS_CSI2_HOST_IPI_MODE__reserved_23_17_POS)
#define LPS_CSI2_HOST_IPI_MODE__reserved_23_17_SET(x)                               (((x) & 0x7f ) << LPS_CSI2_HOST_IPI_MODE__reserved_23_17_POS)
#define LPS_CSI2_HOST_IPI_MODE__reserved_23_17_CLEAR                                (~LPS_CSI2_HOST_IPI_MODE__reserved_23_17_MASK)
#define LPS_CSI2_HOST_IPI_MODE__reserved_23_17_RESET                                0x0

/* Field ipi_cut_through definitions */
#define LPS_CSI2_HOST_IPI_MODE__ipi_cut_through_POS                                 16
#define LPS_CSI2_HOST_IPI_MODE__ipi_cut_through_WIDTH                               1
#define LPS_CSI2_HOST_IPI_MODE__ipi_cut_through_MASK                                (0x1 << LPS_CSI2_HOST_IPI_MODE__ipi_cut_through_POS)
#define LPS_CSI2_HOST_IPI_MODE__ipi_cut_through_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_MODE__ipi_cut_through_POS)
#define LPS_CSI2_HOST_IPI_MODE__ipi_cut_through_CLEAR                               (~LPS_CSI2_HOST_IPI_MODE__ipi_cut_through_MASK)
#define LPS_CSI2_HOST_IPI_MODE__ipi_cut_through_RESET                               0x0

/* Field reserved_15_9 definitions */
#define LPS_CSI2_HOST_IPI_MODE__reserved_15_9_POS                                   9
#define LPS_CSI2_HOST_IPI_MODE__reserved_15_9_WIDTH                                 7
#define LPS_CSI2_HOST_IPI_MODE__reserved_15_9_MASK                                  (0x7f << LPS_CSI2_HOST_IPI_MODE__reserved_15_9_POS)
#define LPS_CSI2_HOST_IPI_MODE__reserved_15_9_SET(x)                                (((x) & 0x7f ) << LPS_CSI2_HOST_IPI_MODE__reserved_15_9_POS)
#define LPS_CSI2_HOST_IPI_MODE__reserved_15_9_CLEAR                                 (~LPS_CSI2_HOST_IPI_MODE__reserved_15_9_MASK)
#define LPS_CSI2_HOST_IPI_MODE__reserved_15_9_RESET                                 0x0

/* Field ipi_color_com definitions */
#define LPS_CSI2_HOST_IPI_MODE__ipi_color_com_POS                                   8
#define LPS_CSI2_HOST_IPI_MODE__ipi_color_com_WIDTH                                 1
#define LPS_CSI2_HOST_IPI_MODE__ipi_color_com_MASK                                  (0x1 << LPS_CSI2_HOST_IPI_MODE__ipi_color_com_POS)
#define LPS_CSI2_HOST_IPI_MODE__ipi_color_com_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_MODE__ipi_color_com_POS)
#define LPS_CSI2_HOST_IPI_MODE__ipi_color_com_CLEAR                                 (~LPS_CSI2_HOST_IPI_MODE__ipi_color_com_MASK)
#define LPS_CSI2_HOST_IPI_MODE__ipi_color_com_RESET                                 0x0

/* Field reserved_7_1 definitions */
#define LPS_CSI2_HOST_IPI_MODE__reserved_7_1_POS                                    1
#define LPS_CSI2_HOST_IPI_MODE__reserved_7_1_WIDTH                                  7
#define LPS_CSI2_HOST_IPI_MODE__reserved_7_1_MASK                                   (0x7f << LPS_CSI2_HOST_IPI_MODE__reserved_7_1_POS)
#define LPS_CSI2_HOST_IPI_MODE__reserved_7_1_SET(x)                                 (((x) & 0x7f ) << LPS_CSI2_HOST_IPI_MODE__reserved_7_1_POS)
#define LPS_CSI2_HOST_IPI_MODE__reserved_7_1_CLEAR                                  (~LPS_CSI2_HOST_IPI_MODE__reserved_7_1_MASK)
#define LPS_CSI2_HOST_IPI_MODE__reserved_7_1_RESET                                  0x0

/* Field ipi_mode definitions */
#define LPS_CSI2_HOST_IPI_MODE__ipi_mode_POS                                        0
#define LPS_CSI2_HOST_IPI_MODE__ipi_mode_WIDTH                                      1
#define LPS_CSI2_HOST_IPI_MODE__ipi_mode_MASK                                       (0x1 << LPS_CSI2_HOST_IPI_MODE__ipi_mode_POS)
#define LPS_CSI2_HOST_IPI_MODE__ipi_mode_SET(x)                                     (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_MODE__ipi_mode_POS)
#define LPS_CSI2_HOST_IPI_MODE__ipi_mode_CLEAR                                      (~LPS_CSI2_HOST_IPI_MODE__ipi_mode_MASK)
#define LPS_CSI2_HOST_IPI_MODE__ipi_mode_RESET                                      0x0

/* Register IPI_VCID */
#define LPS_CSI2_HOST_IPI_VCID_OFFSET                                               0x84
#define LPS_CSI2_HOST_IPI_VCID_SIZE                                                 32
#define LPS_CSI2_HOST_IPI_VCID_RESET                                                0x0

/* Fields for register IPI_VCID */

/* Field reserved_31_5 definitions */
#define LPS_CSI2_HOST_IPI_VCID__reserved_31_5_POS                                   5
#define LPS_CSI2_HOST_IPI_VCID__reserved_31_5_WIDTH                                 27
#define LPS_CSI2_HOST_IPI_VCID__reserved_31_5_MASK                                  (0x7ffffff << LPS_CSI2_HOST_IPI_VCID__reserved_31_5_POS)
#define LPS_CSI2_HOST_IPI_VCID__reserved_31_5_SET(x)                                (((x) & 0x7ffffff ) << LPS_CSI2_HOST_IPI_VCID__reserved_31_5_POS)
#define LPS_CSI2_HOST_IPI_VCID__reserved_31_5_CLEAR                                 (~LPS_CSI2_HOST_IPI_VCID__reserved_31_5_MASK)
#define LPS_CSI2_HOST_IPI_VCID__reserved_31_5_RESET                                 0x0

/* Field reserved_4 definitions */
#define LPS_CSI2_HOST_IPI_VCID__reserved_4_POS                                      4
#define LPS_CSI2_HOST_IPI_VCID__reserved_4_WIDTH                                    1
#define LPS_CSI2_HOST_IPI_VCID__reserved_4_MASK                                     (0x1 << LPS_CSI2_HOST_IPI_VCID__reserved_4_POS)
#define LPS_CSI2_HOST_IPI_VCID__reserved_4_SET(x)                                   (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_VCID__reserved_4_POS)
#define LPS_CSI2_HOST_IPI_VCID__reserved_4_CLEAR                                    (~LPS_CSI2_HOST_IPI_VCID__reserved_4_MASK)
#define LPS_CSI2_HOST_IPI_VCID__reserved_4_RESET                                    0x0

/* Field ipi_vcx_0_1 definitions */
#define LPS_CSI2_HOST_IPI_VCID__ipi_vcx_0_1_POS                                     2
#define LPS_CSI2_HOST_IPI_VCID__ipi_vcx_0_1_WIDTH                                   2
#define LPS_CSI2_HOST_IPI_VCID__ipi_vcx_0_1_MASK                                    (0x3 << LPS_CSI2_HOST_IPI_VCID__ipi_vcx_0_1_POS)
#define LPS_CSI2_HOST_IPI_VCID__ipi_vcx_0_1_SET(x)                                  (((x) & 0x3 ) << LPS_CSI2_HOST_IPI_VCID__ipi_vcx_0_1_POS)
#define LPS_CSI2_HOST_IPI_VCID__ipi_vcx_0_1_CLEAR                                   (~LPS_CSI2_HOST_IPI_VCID__ipi_vcx_0_1_MASK)
#define LPS_CSI2_HOST_IPI_VCID__ipi_vcx_0_1_RESET                                   0x0

/* Field ip_vcid definitions */
#define LPS_CSI2_HOST_IPI_VCID__ip_vcid_POS                                         0
#define LPS_CSI2_HOST_IPI_VCID__ip_vcid_WIDTH                                       2
#define LPS_CSI2_HOST_IPI_VCID__ip_vcid_MASK                                        (0x3 << LPS_CSI2_HOST_IPI_VCID__ip_vcid_POS)
#define LPS_CSI2_HOST_IPI_VCID__ip_vcid_SET(x)                                      (((x) & 0x3 ) << LPS_CSI2_HOST_IPI_VCID__ip_vcid_POS)
#define LPS_CSI2_HOST_IPI_VCID__ip_vcid_CLEAR                                       (~LPS_CSI2_HOST_IPI_VCID__ip_vcid_MASK)
#define LPS_CSI2_HOST_IPI_VCID__ip_vcid_RESET                                       0x0

/* Register IPI_DATA_TYPE */
#define LPS_CSI2_HOST_IPI_DATA_TYPE_OFFSET                                          0x88
#define LPS_CSI2_HOST_IPI_DATA_TYPE_SIZE                                            32
#define LPS_CSI2_HOST_IPI_DATA_TYPE_RESET                                           0x0

/* Fields for register IPI_DATA_TYPE */

/* Field reserved_31_9 definitions */
#define LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_31_9_POS                              9
#define LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_31_9_WIDTH                            23
#define LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_31_9_MASK                             (0x7fffff << LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_31_9_POS)
#define LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_31_9_SET(x)                           (((x) & 0x7fffff ) << LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_31_9_POS)
#define LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_31_9_CLEAR                            (~LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_31_9_MASK)
#define LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_31_9_RESET                            0x0

/* Field embedded_data definitions */
#define LPS_CSI2_HOST_IPI_DATA_TYPE__embedded_data_POS                              8
#define LPS_CSI2_HOST_IPI_DATA_TYPE__embedded_data_WIDTH                            1
#define LPS_CSI2_HOST_IPI_DATA_TYPE__embedded_data_MASK                             (0x1 << LPS_CSI2_HOST_IPI_DATA_TYPE__embedded_data_POS)
#define LPS_CSI2_HOST_IPI_DATA_TYPE__embedded_data_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_DATA_TYPE__embedded_data_POS)
#define LPS_CSI2_HOST_IPI_DATA_TYPE__embedded_data_CLEAR                            (~LPS_CSI2_HOST_IPI_DATA_TYPE__embedded_data_MASK)
#define LPS_CSI2_HOST_IPI_DATA_TYPE__embedded_data_RESET                            0x0

/* Field reserved_7_6 definitions */
#define LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_7_6_POS                               6
#define LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_7_6_WIDTH                             2
#define LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_7_6_MASK                              (0x3 << LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_7_6_POS)
#define LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_7_6_SET(x)                            (((x) & 0x3 ) << LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_7_6_POS)
#define LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_7_6_CLEAR                             (~LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_7_6_MASK)
#define LPS_CSI2_HOST_IPI_DATA_TYPE__reserved_7_6_RESET                             0x0

/* Field ipi_data_type definitions */
#define LPS_CSI2_HOST_IPI_DATA_TYPE__ipi_data_type_POS                              0
#define LPS_CSI2_HOST_IPI_DATA_TYPE__ipi_data_type_WIDTH                            6
#define LPS_CSI2_HOST_IPI_DATA_TYPE__ipi_data_type_MASK                             (0x3f << LPS_CSI2_HOST_IPI_DATA_TYPE__ipi_data_type_POS)
#define LPS_CSI2_HOST_IPI_DATA_TYPE__ipi_data_type_SET(x)                           (((x) & 0x3f ) << LPS_CSI2_HOST_IPI_DATA_TYPE__ipi_data_type_POS)
#define LPS_CSI2_HOST_IPI_DATA_TYPE__ipi_data_type_CLEAR                            (~LPS_CSI2_HOST_IPI_DATA_TYPE__ipi_data_type_MASK)
#define LPS_CSI2_HOST_IPI_DATA_TYPE__ipi_data_type_RESET                            0x0

/* Register IPI_MEM_FLUSH */
#define LPS_CSI2_HOST_IPI_MEM_FLUSH_OFFSET                                          0x8c
#define LPS_CSI2_HOST_IPI_MEM_FLUSH_SIZE                                            32
#define LPS_CSI2_HOST_IPI_MEM_FLUSH_RESET                                           0x0

/* Fields for register IPI_MEM_FLUSH */

/* Field reserved_31_9 definitions */
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_31_9_POS                              9
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_31_9_WIDTH                            23
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_31_9_MASK                             (0x7fffff << LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_31_9_POS)
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_31_9_SET(x)                           (((x) & 0x7fffff ) << LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_31_9_POS)
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_31_9_CLEAR                            (~LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_31_9_MASK)
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_31_9_RESET                            0x0

/* Field ipi_auto_flush definitions */
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_auto_flush_POS                             8
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_auto_flush_WIDTH                           1
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_auto_flush_MASK                            (0x1 << LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_auto_flush_POS)
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_auto_flush_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_auto_flush_POS)
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_auto_flush_CLEAR                           (~LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_auto_flush_MASK)
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_auto_flush_RESET                           0x0

/* Field reserved_7_1 definitions */
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_7_1_POS                               1
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_7_1_WIDTH                             7
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_7_1_MASK                              (0x7f << LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_7_1_POS)
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_7_1_SET(x)                            (((x) & 0x7f ) << LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_7_1_POS)
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_7_1_CLEAR                             (~LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_7_1_MASK)
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__reserved_7_1_RESET                             0x0

/* Field ipi_flush definitions */
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_flush_POS                                  0
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_flush_WIDTH                                1
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_flush_MASK                                 (0x1 << LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_flush_POS)
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_flush_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_flush_POS)
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_flush_CLEAR                                (~LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_flush_MASK)
#define LPS_CSI2_HOST_IPI_MEM_FLUSH__ipi_flush_RESET                                0x0

/* Register IPI_HSA_TIME */
#define LPS_CSI2_HOST_IPI_HSA_TIME_OFFSET                                           0x90
#define LPS_CSI2_HOST_IPI_HSA_TIME_SIZE                                             32
#define LPS_CSI2_HOST_IPI_HSA_TIME_RESET                                            0x0

/* Fields for register IPI_HSA_TIME */

/* Field reserved_31_12 definitions */
#define LPS_CSI2_HOST_IPI_HSA_TIME__reserved_31_12_POS                              12
#define LPS_CSI2_HOST_IPI_HSA_TIME__reserved_31_12_WIDTH                            20
#define LPS_CSI2_HOST_IPI_HSA_TIME__reserved_31_12_MASK                             (0xfffff << LPS_CSI2_HOST_IPI_HSA_TIME__reserved_31_12_POS)
#define LPS_CSI2_HOST_IPI_HSA_TIME__reserved_31_12_SET(x)                           (((x) & 0xfffff ) << LPS_CSI2_HOST_IPI_HSA_TIME__reserved_31_12_POS)
#define LPS_CSI2_HOST_IPI_HSA_TIME__reserved_31_12_CLEAR                            (~LPS_CSI2_HOST_IPI_HSA_TIME__reserved_31_12_MASK)
#define LPS_CSI2_HOST_IPI_HSA_TIME__reserved_31_12_RESET                            0x0

/* Field ipi_hsa_time definitions */
#define LPS_CSI2_HOST_IPI_HSA_TIME__ipi_hsa_time_POS                                0
#define LPS_CSI2_HOST_IPI_HSA_TIME__ipi_hsa_time_WIDTH                              12
#define LPS_CSI2_HOST_IPI_HSA_TIME__ipi_hsa_time_MASK                               (0xfff << LPS_CSI2_HOST_IPI_HSA_TIME__ipi_hsa_time_POS)
#define LPS_CSI2_HOST_IPI_HSA_TIME__ipi_hsa_time_SET(x)                             (((x) & 0xfff ) << LPS_CSI2_HOST_IPI_HSA_TIME__ipi_hsa_time_POS)
#define LPS_CSI2_HOST_IPI_HSA_TIME__ipi_hsa_time_CLEAR                              (~LPS_CSI2_HOST_IPI_HSA_TIME__ipi_hsa_time_MASK)
#define LPS_CSI2_HOST_IPI_HSA_TIME__ipi_hsa_time_RESET                              0x0

/* Register IPI_HBP_TIME */
#define LPS_CSI2_HOST_IPI_HBP_TIME_OFFSET                                           0x94
#define LPS_CSI2_HOST_IPI_HBP_TIME_SIZE                                             32
#define LPS_CSI2_HOST_IPI_HBP_TIME_RESET                                            0x0

/* Fields for register IPI_HBP_TIME */

/* Field reserved_31_12 definitions */
#define LPS_CSI2_HOST_IPI_HBP_TIME__reserved_31_12_POS                              12
#define LPS_CSI2_HOST_IPI_HBP_TIME__reserved_31_12_WIDTH                            20
#define LPS_CSI2_HOST_IPI_HBP_TIME__reserved_31_12_MASK                             (0xfffff << LPS_CSI2_HOST_IPI_HBP_TIME__reserved_31_12_POS)
#define LPS_CSI2_HOST_IPI_HBP_TIME__reserved_31_12_SET(x)                           (((x) & 0xfffff ) << LPS_CSI2_HOST_IPI_HBP_TIME__reserved_31_12_POS)
#define LPS_CSI2_HOST_IPI_HBP_TIME__reserved_31_12_CLEAR                            (~LPS_CSI2_HOST_IPI_HBP_TIME__reserved_31_12_MASK)
#define LPS_CSI2_HOST_IPI_HBP_TIME__reserved_31_12_RESET                            0x0

/* Field ipi_hbp_time definitions */
#define LPS_CSI2_HOST_IPI_HBP_TIME__ipi_hbp_time_POS                                0
#define LPS_CSI2_HOST_IPI_HBP_TIME__ipi_hbp_time_WIDTH                              12
#define LPS_CSI2_HOST_IPI_HBP_TIME__ipi_hbp_time_MASK                               (0xfff << LPS_CSI2_HOST_IPI_HBP_TIME__ipi_hbp_time_POS)
#define LPS_CSI2_HOST_IPI_HBP_TIME__ipi_hbp_time_SET(x)                             (((x) & 0xfff ) << LPS_CSI2_HOST_IPI_HBP_TIME__ipi_hbp_time_POS)
#define LPS_CSI2_HOST_IPI_HBP_TIME__ipi_hbp_time_CLEAR                              (~LPS_CSI2_HOST_IPI_HBP_TIME__ipi_hbp_time_MASK)
#define LPS_CSI2_HOST_IPI_HBP_TIME__ipi_hbp_time_RESET                              0x0

/* Register IPI_HSD_TIME */
#define LPS_CSI2_HOST_IPI_HSD_TIME_OFFSET                                           0x98
#define LPS_CSI2_HOST_IPI_HSD_TIME_SIZE                                             32
#define LPS_CSI2_HOST_IPI_HSD_TIME_RESET                                            0x0

/* Fields for register IPI_HSD_TIME */

/* Field reserved_31_12 definitions */
#define LPS_CSI2_HOST_IPI_HSD_TIME__reserved_31_12_POS                              12
#define LPS_CSI2_HOST_IPI_HSD_TIME__reserved_31_12_WIDTH                            20
#define LPS_CSI2_HOST_IPI_HSD_TIME__reserved_31_12_MASK                             (0xfffff << LPS_CSI2_HOST_IPI_HSD_TIME__reserved_31_12_POS)
#define LPS_CSI2_HOST_IPI_HSD_TIME__reserved_31_12_SET(x)                           (((x) & 0xfffff ) << LPS_CSI2_HOST_IPI_HSD_TIME__reserved_31_12_POS)
#define LPS_CSI2_HOST_IPI_HSD_TIME__reserved_31_12_CLEAR                            (~LPS_CSI2_HOST_IPI_HSD_TIME__reserved_31_12_MASK)
#define LPS_CSI2_HOST_IPI_HSD_TIME__reserved_31_12_RESET                            0x0

/* Field ipi_hsd_time definitions */
#define LPS_CSI2_HOST_IPI_HSD_TIME__ipi_hsd_time_POS                                0
#define LPS_CSI2_HOST_IPI_HSD_TIME__ipi_hsd_time_WIDTH                              12
#define LPS_CSI2_HOST_IPI_HSD_TIME__ipi_hsd_time_MASK                               (0xfff << LPS_CSI2_HOST_IPI_HSD_TIME__ipi_hsd_time_POS)
#define LPS_CSI2_HOST_IPI_HSD_TIME__ipi_hsd_time_SET(x)                             (((x) & 0xfff ) << LPS_CSI2_HOST_IPI_HSD_TIME__ipi_hsd_time_POS)
#define LPS_CSI2_HOST_IPI_HSD_TIME__ipi_hsd_time_CLEAR                              (~LPS_CSI2_HOST_IPI_HSD_TIME__ipi_hsd_time_MASK)
#define LPS_CSI2_HOST_IPI_HSD_TIME__ipi_hsd_time_RESET                              0x0

/* Register IPI_HLINE_TIME */
#define LPS_CSI2_HOST_IPI_HLINE_TIME_OFFSET                                         0x9c
#define LPS_CSI2_HOST_IPI_HLINE_TIME_SIZE                                           32
#define LPS_CSI2_HOST_IPI_HLINE_TIME_RESET                                          0x0

/* Fields for register IPI_HLINE_TIME */

/* Field reserved_31_15 definitions */
#define LPS_CSI2_HOST_IPI_HLINE_TIME__reserved_31_15_POS                            15
#define LPS_CSI2_HOST_IPI_HLINE_TIME__reserved_31_15_WIDTH                          17
#define LPS_CSI2_HOST_IPI_HLINE_TIME__reserved_31_15_MASK                           (0x1ffff << LPS_CSI2_HOST_IPI_HLINE_TIME__reserved_31_15_POS)
#define LPS_CSI2_HOST_IPI_HLINE_TIME__reserved_31_15_SET(x)                         (((x) & 0x1ffff ) << LPS_CSI2_HOST_IPI_HLINE_TIME__reserved_31_15_POS)
#define LPS_CSI2_HOST_IPI_HLINE_TIME__reserved_31_15_CLEAR                          (~LPS_CSI2_HOST_IPI_HLINE_TIME__reserved_31_15_MASK)
#define LPS_CSI2_HOST_IPI_HLINE_TIME__reserved_31_15_RESET                          0x0

/* Field ipi_hline_time definitions */
#define LPS_CSI2_HOST_IPI_HLINE_TIME__ipi_hline_time_POS                            0
#define LPS_CSI2_HOST_IPI_HLINE_TIME__ipi_hline_time_WIDTH                          15
#define LPS_CSI2_HOST_IPI_HLINE_TIME__ipi_hline_time_MASK                           (0x7fff << LPS_CSI2_HOST_IPI_HLINE_TIME__ipi_hline_time_POS)
#define LPS_CSI2_HOST_IPI_HLINE_TIME__ipi_hline_time_SET(x)                         (((x) & 0x7fff ) << LPS_CSI2_HOST_IPI_HLINE_TIME__ipi_hline_time_POS)
#define LPS_CSI2_HOST_IPI_HLINE_TIME__ipi_hline_time_CLEAR                          (~LPS_CSI2_HOST_IPI_HLINE_TIME__ipi_hline_time_MASK)
#define LPS_CSI2_HOST_IPI_HLINE_TIME__ipi_hline_time_RESET                          0x0

/* Register IPI_SOFTRSTN */
#define LPS_CSI2_HOST_IPI_SOFTRSTN_OFFSET                                           0xa0
#define LPS_CSI2_HOST_IPI_SOFTRSTN_SIZE                                             32
#define LPS_CSI2_HOST_IPI_SOFTRSTN_RESET                                            0x1

/* Fields for register IPI_SOFTRSTN */

/* Field reserved_31_29 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_31_29_POS                              29
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_31_29_WIDTH                            3
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_31_29_MASK                             (0x7 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_31_29_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_31_29_SET(x)                           (((x) & 0x7 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_31_29_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_31_29_CLEAR                            (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_31_29_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_31_29_RESET                            0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_28_POS                                 28
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_28_WIDTH                               1
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_28_MASK                                (0x1 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_28_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_28_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_28_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_28_CLEAR                               (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_28_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_28_RESET                               0x0

/* Field reserved_27_25 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_27_25_POS                              25
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_27_25_WIDTH                            3
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_27_25_MASK                             (0x7 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_27_25_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_27_25_SET(x)                           (((x) & 0x7 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_27_25_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_27_25_CLEAR                            (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_27_25_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_27_25_RESET                            0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_24_POS                                 24
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_24_WIDTH                               1
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_24_MASK                                (0x1 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_24_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_24_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_24_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_24_CLEAR                               (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_24_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_24_RESET                               0x0

/* Field reserved_23_21 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_23_21_POS                              21
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_23_21_WIDTH                            3
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_23_21_MASK                             (0x7 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_23_21_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_23_21_SET(x)                           (((x) & 0x7 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_23_21_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_23_21_CLEAR                            (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_23_21_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_23_21_RESET                            0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_20_POS                                 20
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_20_WIDTH                               1
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_20_MASK                                (0x1 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_20_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_20_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_20_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_20_CLEAR                               (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_20_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_20_RESET                               0x0

/* Field reserved_19_17 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_19_17_POS                              17
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_19_17_WIDTH                            3
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_19_17_MASK                             (0x7 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_19_17_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_19_17_SET(x)                           (((x) & 0x7 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_19_17_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_19_17_CLEAR                            (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_19_17_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_19_17_RESET                            0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_16_POS                                 16
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_16_WIDTH                               1
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_16_MASK                                (0x1 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_16_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_16_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_16_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_16_CLEAR                               (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_16_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_16_RESET                               0x0

/* Field reserved_15_13 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_15_13_POS                              13
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_15_13_WIDTH                            3
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_15_13_MASK                             (0x7 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_15_13_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_15_13_SET(x)                           (((x) & 0x7 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_15_13_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_15_13_CLEAR                            (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_15_13_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_15_13_RESET                            0x0

/* Field reserved_12 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_12_POS                                 12
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_12_WIDTH                               1
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_12_MASK                                (0x1 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_12_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_12_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_12_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_12_CLEAR                               (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_12_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_12_RESET                               0x0

/* Field reserved_11_9 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_11_9_POS                               9
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_11_9_WIDTH                             3
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_11_9_MASK                              (0x7 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_11_9_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_11_9_SET(x)                            (((x) & 0x7 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_11_9_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_11_9_CLEAR                             (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_11_9_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_11_9_RESET                             0x0

/* Field reserved_8 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_8_POS                                  8
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_8_WIDTH                                1
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_8_MASK                                 (0x1 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_8_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_8_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_8_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_8_CLEAR                                (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_8_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_8_RESET                                0x0

/* Field reserved_7_5 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_7_5_POS                                5
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_7_5_WIDTH                              3
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_7_5_MASK                               (0x7 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_7_5_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_7_5_SET(x)                             (((x) & 0x7 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_7_5_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_7_5_CLEAR                              (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_7_5_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_7_5_RESET                              0x0

/* Field reserved_4 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_4_POS                                  4
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_4_WIDTH                                1
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_4_MASK                                 (0x1 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_4_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_4_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_4_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_4_CLEAR                                (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_4_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_4_RESET                                0x0

/* Field reserved_3_1 definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_3_1_POS                                1
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_3_1_WIDTH                              3
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_3_1_MASK                               (0x7 << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_3_1_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_3_1_SET(x)                             (((x) & 0x7 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_3_1_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_3_1_CLEAR                              (~LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_3_1_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__reserved_3_1_RESET                              0x0

/* Field ipi_softrstn definitions */
#define LPS_CSI2_HOST_IPI_SOFTRSTN__ipi_softrstn_POS                                0
#define LPS_CSI2_HOST_IPI_SOFTRSTN__ipi_softrstn_WIDTH                              1
#define LPS_CSI2_HOST_IPI_SOFTRSTN__ipi_softrstn_MASK                               (0x1 << LPS_CSI2_HOST_IPI_SOFTRSTN__ipi_softrstn_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__ipi_softrstn_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_SOFTRSTN__ipi_softrstn_POS)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__ipi_softrstn_CLEAR                              (~LPS_CSI2_HOST_IPI_SOFTRSTN__ipi_softrstn_MASK)
#define LPS_CSI2_HOST_IPI_SOFTRSTN__ipi_softrstn_RESET                              0x1

/* Register IPI_ADV_FEATURES */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES_OFFSET                                       0xac
#define LPS_CSI2_HOST_IPI_ADV_FEATURES_SIZE                                         32
#define LPS_CSI2_HOST_IPI_ADV_FEATURES_RESET                                        0x0

/* Fields for register IPI_ADV_FEATURES */

/* Field reserved_31_25 definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_31_25_POS                          25
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_31_25_WIDTH                        7
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_31_25_MASK                         (0x7f << LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_31_25_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_31_25_SET(x)                       (((x) & 0x7f ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_31_25_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_31_25_CLEAR                        (~LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_31_25_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_31_25_RESET                        0x0

/* Field ipi_sync_event_mode definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_sync_event_mode_POS                     24
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_sync_event_mode_WIDTH                   1
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_sync_event_mode_MASK                    (0x1 << LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_sync_event_mode_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_sync_event_mode_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_sync_event_mode_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_sync_event_mode_CLEAR                   (~LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_sync_event_mode_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_sync_event_mode_RESET                   0x0

/* Field reserved_23_22 definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_23_22_POS                          22
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_23_22_WIDTH                        2
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_23_22_MASK                         (0x3 << LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_23_22_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_23_22_SET(x)                       (((x) & 0x3 ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_23_22_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_23_22_CLEAR                        (~LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_23_22_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_23_22_RESET                        0x0

/* Field en_embedded definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_embedded_POS                             21
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_embedded_WIDTH                           1
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_embedded_MASK                            (0x1 << LPS_CSI2_HOST_IPI_ADV_FEATURES__en_embedded_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_embedded_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__en_embedded_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_embedded_CLEAR                           (~LPS_CSI2_HOST_IPI_ADV_FEATURES__en_embedded_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_embedded_RESET                           0x0

/* Field en_blanking definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_blanking_POS                             20
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_blanking_WIDTH                           1
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_blanking_MASK                            (0x1 << LPS_CSI2_HOST_IPI_ADV_FEATURES__en_blanking_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_blanking_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__en_blanking_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_blanking_CLEAR                           (~LPS_CSI2_HOST_IPI_ADV_FEATURES__en_blanking_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_blanking_RESET                           0x0

/* Field en_null definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_null_POS                                 19
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_null_WIDTH                               1
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_null_MASK                                (0x1 << LPS_CSI2_HOST_IPI_ADV_FEATURES__en_null_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_null_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__en_null_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_null_CLEAR                               (~LPS_CSI2_HOST_IPI_ADV_FEATURES__en_null_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_null_RESET                               0x0

/* Field en_line_start definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_line_start_POS                           18
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_line_start_WIDTH                         1
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_line_start_MASK                          (0x1 << LPS_CSI2_HOST_IPI_ADV_FEATURES__en_line_start_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_line_start_SET(x)                        (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__en_line_start_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_line_start_CLEAR                         (~LPS_CSI2_HOST_IPI_ADV_FEATURES__en_line_start_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_line_start_RESET                         0x0

/* Field en_video definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_video_POS                                17
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_video_WIDTH                              1
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_video_MASK                               (0x1 << LPS_CSI2_HOST_IPI_ADV_FEATURES__en_video_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_video_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__en_video_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_video_CLEAR                              (~LPS_CSI2_HOST_IPI_ADV_FEATURES__en_video_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__en_video_RESET                              0x0

/* Field line_event_selection definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__line_event_selection_POS                    16
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__line_event_selection_WIDTH                  1
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__line_event_selection_MASK                   (0x1 << LPS_CSI2_HOST_IPI_ADV_FEATURES__line_event_selection_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__line_event_selection_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__line_event_selection_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__line_event_selection_CLEAR                  (~LPS_CSI2_HOST_IPI_ADV_FEATURES__line_event_selection_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__line_event_selection_RESET                  0x0

/* Field reserved_15_14 definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_15_14_POS                          14
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_15_14_WIDTH                        2
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_15_14_MASK                         (0x3 << LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_15_14_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_15_14_SET(x)                       (((x) & 0x3 ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_15_14_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_15_14_CLEAR                        (~LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_15_14_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_15_14_RESET                        0x0

/* Field ipi_dt definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_POS                                  8
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_WIDTH                                6
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_MASK                                 (0x3f << LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_SET(x)                               (((x) & 0x3f ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_CLEAR                                (~LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_RESET                                0x0

/* Field reserved_7_1 definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_7_1_POS                            1
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_7_1_WIDTH                          7
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_7_1_MASK                           (0x7f << LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_7_1_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_7_1_SET(x)                         (((x) & 0x7f ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_7_1_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_7_1_CLEAR                          (~LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_7_1_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__reserved_7_1_RESET                          0x0

/* Field ipi_dt_overwrite definitions */
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_overwrite_POS                        0
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_overwrite_WIDTH                      1
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_overwrite_MASK                       (0x1 << LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_overwrite_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_overwrite_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_overwrite_POS)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_overwrite_CLEAR                      (~LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_overwrite_MASK)
#define LPS_CSI2_HOST_IPI_ADV_FEATURES__ipi_dt_overwrite_RESET                      0x0

/* Register IPI_VSA_LINES */
#define LPS_CSI2_HOST_IPI_VSA_LINES_OFFSET                                          0xb0
#define LPS_CSI2_HOST_IPI_VSA_LINES_SIZE                                            32
#define LPS_CSI2_HOST_IPI_VSA_LINES_RESET                                           0x0

/* Fields for register IPI_VSA_LINES */

/* Field reserved_31_10 definitions */
#define LPS_CSI2_HOST_IPI_VSA_LINES__reserved_31_10_POS                             10
#define LPS_CSI2_HOST_IPI_VSA_LINES__reserved_31_10_WIDTH                           22
#define LPS_CSI2_HOST_IPI_VSA_LINES__reserved_31_10_MASK                            (0x3fffff << LPS_CSI2_HOST_IPI_VSA_LINES__reserved_31_10_POS)
#define LPS_CSI2_HOST_IPI_VSA_LINES__reserved_31_10_SET(x)                          (((x) & 0x3fffff ) << LPS_CSI2_HOST_IPI_VSA_LINES__reserved_31_10_POS)
#define LPS_CSI2_HOST_IPI_VSA_LINES__reserved_31_10_CLEAR                           (~LPS_CSI2_HOST_IPI_VSA_LINES__reserved_31_10_MASK)
#define LPS_CSI2_HOST_IPI_VSA_LINES__reserved_31_10_RESET                           0x0

/* Field ipi_vsa_lines definitions */
#define LPS_CSI2_HOST_IPI_VSA_LINES__ipi_vsa_lines_POS                              0
#define LPS_CSI2_HOST_IPI_VSA_LINES__ipi_vsa_lines_WIDTH                            10
#define LPS_CSI2_HOST_IPI_VSA_LINES__ipi_vsa_lines_MASK                             (0x3ff << LPS_CSI2_HOST_IPI_VSA_LINES__ipi_vsa_lines_POS)
#define LPS_CSI2_HOST_IPI_VSA_LINES__ipi_vsa_lines_SET(x)                           (((x) & 0x3ff ) << LPS_CSI2_HOST_IPI_VSA_LINES__ipi_vsa_lines_POS)
#define LPS_CSI2_HOST_IPI_VSA_LINES__ipi_vsa_lines_CLEAR                            (~LPS_CSI2_HOST_IPI_VSA_LINES__ipi_vsa_lines_MASK)
#define LPS_CSI2_HOST_IPI_VSA_LINES__ipi_vsa_lines_RESET                            0x0

/* Register IPI_VBP_LINES */
#define LPS_CSI2_HOST_IPI_VBP_LINES_OFFSET                                          0xb4
#define LPS_CSI2_HOST_IPI_VBP_LINES_SIZE                                            32
#define LPS_CSI2_HOST_IPI_VBP_LINES_RESET                                           0x0

/* Fields for register IPI_VBP_LINES */

/* Field reserved_31_10 definitions */
#define LPS_CSI2_HOST_IPI_VBP_LINES__reserved_31_10_POS                             10
#define LPS_CSI2_HOST_IPI_VBP_LINES__reserved_31_10_WIDTH                           22
#define LPS_CSI2_HOST_IPI_VBP_LINES__reserved_31_10_MASK                            (0x3fffff << LPS_CSI2_HOST_IPI_VBP_LINES__reserved_31_10_POS)
#define LPS_CSI2_HOST_IPI_VBP_LINES__reserved_31_10_SET(x)                          (((x) & 0x3fffff ) << LPS_CSI2_HOST_IPI_VBP_LINES__reserved_31_10_POS)
#define LPS_CSI2_HOST_IPI_VBP_LINES__reserved_31_10_CLEAR                           (~LPS_CSI2_HOST_IPI_VBP_LINES__reserved_31_10_MASK)
#define LPS_CSI2_HOST_IPI_VBP_LINES__reserved_31_10_RESET                           0x0

/* Field ipi_vbp_lines definitions */
#define LPS_CSI2_HOST_IPI_VBP_LINES__ipi_vbp_lines_POS                              0
#define LPS_CSI2_HOST_IPI_VBP_LINES__ipi_vbp_lines_WIDTH                            10
#define LPS_CSI2_HOST_IPI_VBP_LINES__ipi_vbp_lines_MASK                             (0x3ff << LPS_CSI2_HOST_IPI_VBP_LINES__ipi_vbp_lines_POS)
#define LPS_CSI2_HOST_IPI_VBP_LINES__ipi_vbp_lines_SET(x)                           (((x) & 0x3ff ) << LPS_CSI2_HOST_IPI_VBP_LINES__ipi_vbp_lines_POS)
#define LPS_CSI2_HOST_IPI_VBP_LINES__ipi_vbp_lines_CLEAR                            (~LPS_CSI2_HOST_IPI_VBP_LINES__ipi_vbp_lines_MASK)
#define LPS_CSI2_HOST_IPI_VBP_LINES__ipi_vbp_lines_RESET                            0x0

/* Register IPI_VFP_LINES */
#define LPS_CSI2_HOST_IPI_VFP_LINES_OFFSET                                          0xb8
#define LPS_CSI2_HOST_IPI_VFP_LINES_SIZE                                            32
#define LPS_CSI2_HOST_IPI_VFP_LINES_RESET                                           0x0

/* Fields for register IPI_VFP_LINES */

/* Field reserved_31_10 definitions */
#define LPS_CSI2_HOST_IPI_VFP_LINES__reserved_31_10_POS                             10
#define LPS_CSI2_HOST_IPI_VFP_LINES__reserved_31_10_WIDTH                           22
#define LPS_CSI2_HOST_IPI_VFP_LINES__reserved_31_10_MASK                            (0x3fffff << LPS_CSI2_HOST_IPI_VFP_LINES__reserved_31_10_POS)
#define LPS_CSI2_HOST_IPI_VFP_LINES__reserved_31_10_SET(x)                          (((x) & 0x3fffff ) << LPS_CSI2_HOST_IPI_VFP_LINES__reserved_31_10_POS)
#define LPS_CSI2_HOST_IPI_VFP_LINES__reserved_31_10_CLEAR                           (~LPS_CSI2_HOST_IPI_VFP_LINES__reserved_31_10_MASK)
#define LPS_CSI2_HOST_IPI_VFP_LINES__reserved_31_10_RESET                           0x0

/* Field ipi_vfp_lines definitions */
#define LPS_CSI2_HOST_IPI_VFP_LINES__ipi_vfp_lines_POS                              0
#define LPS_CSI2_HOST_IPI_VFP_LINES__ipi_vfp_lines_WIDTH                            10
#define LPS_CSI2_HOST_IPI_VFP_LINES__ipi_vfp_lines_MASK                             (0x3ff << LPS_CSI2_HOST_IPI_VFP_LINES__ipi_vfp_lines_POS)
#define LPS_CSI2_HOST_IPI_VFP_LINES__ipi_vfp_lines_SET(x)                           (((x) & 0x3ff ) << LPS_CSI2_HOST_IPI_VFP_LINES__ipi_vfp_lines_POS)
#define LPS_CSI2_HOST_IPI_VFP_LINES__ipi_vfp_lines_CLEAR                            (~LPS_CSI2_HOST_IPI_VFP_LINES__ipi_vfp_lines_MASK)
#define LPS_CSI2_HOST_IPI_VFP_LINES__ipi_vfp_lines_RESET                            0x0

/* Register IPI_VACTIVE_LINES */
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES_OFFSET                                      0xbc
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES_SIZE                                        32
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES_RESET                                       0x0

/* Fields for register IPI_VACTIVE_LINES */

/* Field reserved_31_14 definitions */
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES__reserved_31_14_POS                         14
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES__reserved_31_14_WIDTH                       18
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES__reserved_31_14_MASK                        (0x3ffff << LPS_CSI2_HOST_IPI_VACTIVE_LINES__reserved_31_14_POS)
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES__reserved_31_14_SET(x)                      (((x) & 0x3ffff ) << LPS_CSI2_HOST_IPI_VACTIVE_LINES__reserved_31_14_POS)
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES__reserved_31_14_CLEAR                       (~LPS_CSI2_HOST_IPI_VACTIVE_LINES__reserved_31_14_MASK)
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES__reserved_31_14_RESET                       0x0

/* Field ipi_vactive_lines definitions */
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES__ipi_vactive_lines_POS                      0
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES__ipi_vactive_lines_WIDTH                    14
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES__ipi_vactive_lines_MASK                     (0x3fff << LPS_CSI2_HOST_IPI_VACTIVE_LINES__ipi_vactive_lines_POS)
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES__ipi_vactive_lines_SET(x)                   (((x) & 0x3fff ) << LPS_CSI2_HOST_IPI_VACTIVE_LINES__ipi_vactive_lines_POS)
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES__ipi_vactive_lines_CLEAR                    (~LPS_CSI2_HOST_IPI_VACTIVE_LINES__ipi_vactive_lines_MASK)
#define LPS_CSI2_HOST_IPI_VACTIVE_LINES__ipi_vactive_lines_RESET                    0x0

/* Register VC_EXTENSION */
#define LPS_CSI2_HOST_VC_EXTENSION_OFFSET                                           0xc8
#define LPS_CSI2_HOST_VC_EXTENSION_SIZE                                             32
#define LPS_CSI2_HOST_VC_EXTENSION_RESET                                            0x0

/* Fields for register VC_EXTENSION */

/* Field reserved_31_1 definitions */
#define LPS_CSI2_HOST_VC_EXTENSION__reserved_31_1_POS                               1
#define LPS_CSI2_HOST_VC_EXTENSION__reserved_31_1_WIDTH                             31
#define LPS_CSI2_HOST_VC_EXTENSION__reserved_31_1_MASK                              (0x7fffffff << LPS_CSI2_HOST_VC_EXTENSION__reserved_31_1_POS)
#define LPS_CSI2_HOST_VC_EXTENSION__reserved_31_1_SET(x)                            (((x) & 0x7fffffff ) << LPS_CSI2_HOST_VC_EXTENSION__reserved_31_1_POS)
#define LPS_CSI2_HOST_VC_EXTENSION__reserved_31_1_CLEAR                             (~LPS_CSI2_HOST_VC_EXTENSION__reserved_31_1_MASK)
#define LPS_CSI2_HOST_VC_EXTENSION__reserved_31_1_RESET                             0x0

/* Field vcx definitions */
#define LPS_CSI2_HOST_VC_EXTENSION__vcx_POS                                         0
#define LPS_CSI2_HOST_VC_EXTENSION__vcx_WIDTH                                       1
#define LPS_CSI2_HOST_VC_EXTENSION__vcx_MASK                                        (0x1 << LPS_CSI2_HOST_VC_EXTENSION__vcx_POS)
#define LPS_CSI2_HOST_VC_EXTENSION__vcx_SET(x)                                      (((x) & 0x1 ) << LPS_CSI2_HOST_VC_EXTENSION__vcx_POS)
#define LPS_CSI2_HOST_VC_EXTENSION__vcx_CLEAR                                       (~LPS_CSI2_HOST_VC_EXTENSION__vcx_MASK)
#define LPS_CSI2_HOST_VC_EXTENSION__vcx_RESET                                       0x0

/* Register PHY_CAL */
#define LPS_CSI2_HOST_PHY_CAL_OFFSET                                                0xcc
#define LPS_CSI2_HOST_PHY_CAL_SIZE                                                  32
#define LPS_CSI2_HOST_PHY_CAL_RESET                                                 0x0

/* Fields for register PHY_CAL */

/* Field reserved_31_1 definitions */
#define LPS_CSI2_HOST_PHY_CAL__reserved_31_1_POS                                    1
#define LPS_CSI2_HOST_PHY_CAL__reserved_31_1_WIDTH                                  31
#define LPS_CSI2_HOST_PHY_CAL__reserved_31_1_MASK                                   (0x7fffffff << LPS_CSI2_HOST_PHY_CAL__reserved_31_1_POS)
#define LPS_CSI2_HOST_PHY_CAL__reserved_31_1_SET(x)                                 (((x) & 0x7fffffff ) << LPS_CSI2_HOST_PHY_CAL__reserved_31_1_POS)
#define LPS_CSI2_HOST_PHY_CAL__reserved_31_1_CLEAR                                  (~LPS_CSI2_HOST_PHY_CAL__reserved_31_1_MASK)
#define LPS_CSI2_HOST_PHY_CAL__reserved_31_1_RESET                                  0x0

/* Field rxskewcalhs definitions */
#define LPS_CSI2_HOST_PHY_CAL__rxskewcalhs_POS                                      0
#define LPS_CSI2_HOST_PHY_CAL__rxskewcalhs_WIDTH                                    1
#define LPS_CSI2_HOST_PHY_CAL__rxskewcalhs_MASK                                     (0x1 << LPS_CSI2_HOST_PHY_CAL__rxskewcalhs_POS)
#define LPS_CSI2_HOST_PHY_CAL__rxskewcalhs_SET(x)                                   (((x) & 0x1 ) << LPS_CSI2_HOST_PHY_CAL__rxskewcalhs_POS)
#define LPS_CSI2_HOST_PHY_CAL__rxskewcalhs_CLEAR                                    (~LPS_CSI2_HOST_PHY_CAL__rxskewcalhs_MASK)
#define LPS_CSI2_HOST_PHY_CAL__rxskewcalhs_RESET                                    0x0

/* Register INT_ST_PHY_FATAL */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL_OFFSET                                       0xe0
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL_SIZE                                         32
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL_RESET                                        0x0

/* Fields for register INT_ST_PHY_FATAL */

/* Field reserved_31_19 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_31_19_POS                          19
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_31_19_WIDTH                        13
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_31_19_MASK                         (0x1fff << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_31_19_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_31_19_SET(x)                       (((x) & 0x1fff ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_31_19_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_31_19_CLEAR                        (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_31_19_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_31_19_RESET                        0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_18_POS                             18
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_18_WIDTH                           1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_18_MASK                            (0x1 << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_18_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_18_CLEAR                           (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_18_RESET                           0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_17_POS                             17
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_17_WIDTH                           1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_17_MASK                            (0x1 << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_17_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_17_CLEAR                           (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_17_RESET                           0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_16_POS                             16
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_16_WIDTH                           1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_16_MASK                            (0x1 << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_16_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_16_CLEAR                           (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_16_RESET                           0x0

/* Field reserved_15_9 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_15_9_POS                           9
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_15_9_WIDTH                         7
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_15_9_MASK                          (0x7f << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_15_9_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_15_9_SET(x)                        (((x) & 0x7f ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_15_9_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_15_9_CLEAR                         (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_15_9_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_15_9_RESET                         0x0

/* Field reserved_8 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_8_POS                              8
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_8_WIDTH                            1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_8_MASK                             (0x1 << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_8_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_8_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_8_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_8_CLEAR                            (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_8_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_8_RESET                            0x0

/* Field reserved_7 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_7_POS                              7
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_7_WIDTH                            1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_7_MASK                             (0x1 << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_7_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_7_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_7_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_7_CLEAR                            (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_7_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_7_RESET                            0x0

/* Field reserved_6 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_6_POS                              6
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_6_WIDTH                            1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_6_MASK                             (0x1 << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_6_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_6_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_6_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_6_CLEAR                            (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_6_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_6_RESET                            0x0

/* Field reserved_5 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_5_POS                              5
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_5_WIDTH                            1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_5_MASK                             (0x1 << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_5_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_5_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_5_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_5_CLEAR                            (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_5_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_5_RESET                            0x0

/* Field reserved_4 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_4_POS                              4
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_4_WIDTH                            1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_4_MASK                             (0x1 << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_4_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_4_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_4_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_4_CLEAR                            (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_4_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_4_RESET                            0x0

/* Field reserved_3 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_3_POS                              3
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_3_WIDTH                            1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_3_MASK                             (0x1 << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_3_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_3_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_3_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_3_CLEAR                            (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_3_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_3_RESET                            0x0

/* Field reserved_2 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_2_POS                              2
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_2_WIDTH                            1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_2_MASK                             (0x1 << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_2_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_2_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_2_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_2_CLEAR                            (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_2_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__reserved_2_RESET                            0x0

/* Field phy_errsotsynchs_1 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_1_POS                      1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_1_WIDTH                    1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_1_MASK                     (0x1 << LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_1_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_1_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_1_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_1_CLEAR                    (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_1_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_1_RESET                    0x0

/* Field phy_errsotsynchs_0 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_0_POS                      0
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_0_WIDTH                    1
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_0_MASK                     (0x1 << LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_0_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_0_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_0_POS)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_0_CLEAR                    (~LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_0_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY_FATAL__phy_errsotsynchs_0_RESET                    0x0

/* Register INT_MSK_PHY_FATAL */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL_OFFSET                                      0xe4
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL_SIZE                                        32
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL_RESET                                       0x0

/* Fields for register INT_MSK_PHY_FATAL */

/* Field reserved_31_19 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_31_19_POS                         19
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_31_19_WIDTH                       13
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_31_19_MASK                        (0x1fff << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_31_19_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_31_19_SET(x)                      (((x) & 0x1fff ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_31_19_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_31_19_CLEAR                       (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_31_19_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_31_19_RESET                       0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_18_POS                            18
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_18_WIDTH                          1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_18_MASK                           (0x1 << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_18_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_18_CLEAR                          (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_18_RESET                          0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_17_POS                            17
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_17_WIDTH                          1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_17_MASK                           (0x1 << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_17_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_17_CLEAR                          (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_17_RESET                          0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_16_POS                            16
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_16_WIDTH                          1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_16_MASK                           (0x1 << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_16_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_16_CLEAR                          (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_16_RESET                          0x0

/* Field reserved_15_9 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_15_9_POS                          9
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_15_9_WIDTH                        7
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_15_9_MASK                         (0x7f << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_15_9_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_15_9_SET(x)                       (((x) & 0x7f ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_15_9_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_15_9_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_15_9_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_15_9_RESET                        0x0

/* Field reserved_8 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_8_POS                             8
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_8_WIDTH                           1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_8_MASK                            (0x1 << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_8_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_8_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_8_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_8_CLEAR                           (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_8_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_8_RESET                           0x0

/* Field reserved_7 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_7_POS                             7
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_7_WIDTH                           1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_7_MASK                            (0x1 << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_7_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_7_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_7_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_7_CLEAR                           (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_7_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_7_RESET                           0x0

/* Field reserved_6 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_6_POS                             6
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_6_WIDTH                           1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_6_MASK                            (0x1 << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_6_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_6_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_6_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_6_CLEAR                           (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_6_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_6_RESET                           0x0

/* Field reserved_5 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_5_POS                             5
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_5_WIDTH                           1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_5_MASK                            (0x1 << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_5_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_5_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_5_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_5_CLEAR                           (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_5_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_5_RESET                           0x0

/* Field reserved_4 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_4_POS                             4
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_4_WIDTH                           1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_4_MASK                            (0x1 << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_4_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_4_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_4_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_4_CLEAR                           (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_4_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_4_RESET                           0x0

/* Field reserved_3 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_3_POS                             3
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_3_WIDTH                           1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_3_MASK                            (0x1 << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_3_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_3_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_3_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_3_CLEAR                           (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_3_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_3_RESET                           0x0

/* Field reserved_2 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_2_POS                             2
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_2_WIDTH                           1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_2_MASK                            (0x1 << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_2_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_2_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_2_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_2_CLEAR                           (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_2_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__reserved_2_RESET                           0x0

/* Field mask_phy_errsotsynchs_1 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_1_POS                1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_1_WIDTH              1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_1_MASK               (0x1 << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_1_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_1_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_1_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_1_CLEAR              (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_1_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_1_RESET              0x0

/* Field mask_phy_errsotsynchs_0 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_0_POS                0
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_0_WIDTH              1
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_0_MASK               (0x1 << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_0_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_0_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_0_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_0_CLEAR              (~LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_0_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY_FATAL__mask_phy_errsotsynchs_0_RESET              0x0

/* Register INT_FORCE_PHY_FATAL */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL_OFFSET                                    0xe8
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL_SIZE                                      32
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL_RESET                                     0x0

/* Fields for register INT_FORCE_PHY_FATAL */

/* Field reserved_31_19 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_31_19_POS                       19
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_31_19_WIDTH                     13
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_31_19_MASK                      (0x1fff << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_31_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_31_19_SET(x)                    (((x) & 0x1fff ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_31_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_31_19_CLEAR                     (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_31_19_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_31_19_RESET                     0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_18_POS                          18
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_18_WIDTH                        1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_18_MASK                         (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_18_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_18_CLEAR                        (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_18_RESET                        0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_17_POS                          17
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_17_WIDTH                        1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_17_MASK                         (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_17_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_17_CLEAR                        (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_17_RESET                        0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_16_POS                          16
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_16_WIDTH                        1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_16_MASK                         (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_16_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_16_CLEAR                        (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_16_RESET                        0x0

/* Field reserved_15_9 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_15_9_POS                        9
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_15_9_WIDTH                      7
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_15_9_MASK                       (0x7f << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_15_9_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_15_9_SET(x)                     (((x) & 0x7f ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_15_9_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_15_9_CLEAR                      (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_15_9_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_15_9_RESET                      0x0

/* Field reserved_8 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_8_POS                           8
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_8_WIDTH                         1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_8_MASK                          (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_8_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_8_SET(x)                        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_8_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_8_CLEAR                         (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_8_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_8_RESET                         0x0

/* Field reserved_7 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_7_POS                           7
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_7_WIDTH                         1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_7_MASK                          (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_7_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_7_SET(x)                        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_7_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_7_CLEAR                         (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_7_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_7_RESET                         0x0

/* Field reserved_6 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_6_POS                           6
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_6_WIDTH                         1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_6_MASK                          (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_6_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_6_SET(x)                        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_6_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_6_CLEAR                         (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_6_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_6_RESET                         0x0

/* Field reserved_5 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_5_POS                           5
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_5_WIDTH                         1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_5_MASK                          (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_5_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_5_SET(x)                        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_5_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_5_CLEAR                         (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_5_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_5_RESET                         0x0

/* Field reserved_4 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_4_POS                           4
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_4_WIDTH                         1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_4_MASK                          (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_4_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_4_SET(x)                        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_4_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_4_CLEAR                         (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_4_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_4_RESET                         0x0

/* Field reserved_3 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_3_POS                           3
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_3_WIDTH                         1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_3_MASK                          (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_3_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_3_SET(x)                        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_3_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_3_CLEAR                         (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_3_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_3_RESET                         0x0

/* Field reserved_2 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_2_POS                           2
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_2_WIDTH                         1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_2_MASK                          (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_2_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_2_SET(x)                        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_2_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_2_CLEAR                         (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_2_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__reserved_2_RESET                         0x0

/* Field force_phy_errsotsynchs_1 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_1_POS             1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_1_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_1_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_1_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_1_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_1_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_1_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_1_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_1_RESET           0x0

/* Field force_phy_errsotsynchs_0 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_0_POS             0
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_0_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_0_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_0_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_0_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_0_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_0_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_0_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY_FATAL__force_phy_errsotsynchs_0_RESET           0x0

/* Register INT_ST_PKT_FATAL */
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL_OFFSET                                       0xf0
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL_SIZE                                         32
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL_RESET                                        0x0

/* Fields for register INT_ST_PKT_FATAL */

/* Field reserved_31_2 definitions */
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__reserved_31_2_POS                           2
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__reserved_31_2_WIDTH                         30
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__reserved_31_2_MASK                          (0x3fffffff << LPS_CSI2_HOST_INT_ST_PKT_FATAL__reserved_31_2_POS)
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__reserved_31_2_SET(x)                        (((x) & 0x3fffffff ) << LPS_CSI2_HOST_INT_ST_PKT_FATAL__reserved_31_2_POS)
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__reserved_31_2_CLEAR                         (~LPS_CSI2_HOST_INT_ST_PKT_FATAL__reserved_31_2_MASK)
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__reserved_31_2_RESET                         0x0

/* Field shorter_payload definitions */
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__shorter_payload_POS                         1
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__shorter_payload_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__shorter_payload_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PKT_FATAL__shorter_payload_POS)
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__shorter_payload_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PKT_FATAL__shorter_payload_POS)
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__shorter_payload_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PKT_FATAL__shorter_payload_MASK)
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__shorter_payload_RESET                       0x0

/* Field err_ecc_double definitions */
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__err_ecc_double_POS                          0
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__err_ecc_double_WIDTH                        1
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__err_ecc_double_MASK                         (0x1 << LPS_CSI2_HOST_INT_ST_PKT_FATAL__err_ecc_double_POS)
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__err_ecc_double_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PKT_FATAL__err_ecc_double_POS)
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__err_ecc_double_CLEAR                        (~LPS_CSI2_HOST_INT_ST_PKT_FATAL__err_ecc_double_MASK)
#define LPS_CSI2_HOST_INT_ST_PKT_FATAL__err_ecc_double_RESET                        0x0

/* Register INT_MSK_PKT_FATAL */
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL_OFFSET                                      0xf4
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL_SIZE                                        32
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL_RESET                                       0x0

/* Fields for register INT_MSK_PKT_FATAL */

/* Field reserved_31_2 definitions */
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__reserved_31_2_POS                          2
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__reserved_31_2_WIDTH                        30
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__reserved_31_2_MASK                         (0x3fffffff << LPS_CSI2_HOST_INT_MSK_PKT_FATAL__reserved_31_2_POS)
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__reserved_31_2_SET(x)                       (((x) & 0x3fffffff ) << LPS_CSI2_HOST_INT_MSK_PKT_FATAL__reserved_31_2_POS)
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__reserved_31_2_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_PKT_FATAL__reserved_31_2_MASK)
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__reserved_31_2_RESET                        0x0

/* Field mask_shorter_payload definitions */
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_shorter_payload_POS                   1
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_shorter_payload_WIDTH                 1
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_shorter_payload_MASK                  (0x1 << LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_shorter_payload_POS)
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_shorter_payload_SET(x)                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_shorter_payload_POS)
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_shorter_payload_CLEAR                 (~LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_shorter_payload_MASK)
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_shorter_payload_RESET                 0x0

/* Field mask_err_ecc_double definitions */
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_err_ecc_double_POS                    0
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_err_ecc_double_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_err_ecc_double_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_err_ecc_double_POS)
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_err_ecc_double_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_err_ecc_double_POS)
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_err_ecc_double_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_err_ecc_double_MASK)
#define LPS_CSI2_HOST_INT_MSK_PKT_FATAL__mask_err_ecc_double_RESET                  0x0

/* Register INT_FORCE_PKT_FATAL */
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL_OFFSET                                    0xf8
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL_SIZE                                      32
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL_RESET                                     0x0

/* Fields for register INT_FORCE_PKT_FATAL */

/* Field reserved_31_2 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__reserved_31_2_POS                        2
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__reserved_31_2_WIDTH                      30
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__reserved_31_2_MASK                       (0x3fffffff << LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__reserved_31_2_POS)
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__reserved_31_2_SET(x)                     (((x) & 0x3fffffff ) << LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__reserved_31_2_POS)
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__reserved_31_2_CLEAR                      (~LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__reserved_31_2_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__reserved_31_2_RESET                      0x0

/* Field force_shorter_payload definitions */
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_shorter_payload_POS                1
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_shorter_payload_WIDTH              1
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_shorter_payload_MASK               (0x1 << LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_shorter_payload_POS)
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_shorter_payload_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_shorter_payload_POS)
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_shorter_payload_CLEAR              (~LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_shorter_payload_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_shorter_payload_RESET              0x0

/* Field force_err_ecc_double definitions */
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_err_ecc_double_POS                 0
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_err_ecc_double_WIDTH               1
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_err_ecc_double_MASK                (0x1 << LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_err_ecc_double_POS)
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_err_ecc_double_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_err_ecc_double_POS)
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_err_ecc_double_CLEAR               (~LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_err_ecc_double_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PKT_FATAL__force_err_ecc_double_RESET               0x0

/* Register INT_ST_PHY */
#define LPS_CSI2_HOST_INT_ST_PHY_OFFSET                                             0x110
#define LPS_CSI2_HOST_INT_ST_PHY_SIZE                                               32
#define LPS_CSI2_HOST_INT_ST_PHY_RESET                                              0x0

/* Fields for register INT_ST_PHY */

/* Field reserved_31_24 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_31_24_POS                                24
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_31_24_WIDTH                              8
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_31_24_MASK                               (0xff << LPS_CSI2_HOST_INT_ST_PHY__reserved_31_24_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_31_24_SET(x)                             (((x) & 0xff ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_31_24_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_31_24_CLEAR                              (~LPS_CSI2_HOST_INT_ST_PHY__reserved_31_24_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_31_24_RESET                              0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_23_POS                                   23
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_23_WIDTH                                 1
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_23_MASK                                  (0x1 << LPS_CSI2_HOST_INT_ST_PHY__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_23_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_23_CLEAR                                 (~LPS_CSI2_HOST_INT_ST_PHY__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_23_RESET                                 0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_22_POS                                   22
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_22_WIDTH                                 1
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_22_MASK                                  (0x1 << LPS_CSI2_HOST_INT_ST_PHY__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_22_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_22_CLEAR                                 (~LPS_CSI2_HOST_INT_ST_PHY__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_22_RESET                                 0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_21_POS                                   21
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_21_WIDTH                                 1
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_21_MASK                                  (0x1 << LPS_CSI2_HOST_INT_ST_PHY__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_21_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_21_CLEAR                                 (~LPS_CSI2_HOST_INT_ST_PHY__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_21_RESET                                 0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_20_POS                                   20
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_20_WIDTH                                 1
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_20_MASK                                  (0x1 << LPS_CSI2_HOST_INT_ST_PHY__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_20_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_20_CLEAR                                 (~LPS_CSI2_HOST_INT_ST_PHY__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_20_RESET                                 0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_19_POS                                   19
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_19_WIDTH                                 1
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_19_MASK                                  (0x1 << LPS_CSI2_HOST_INT_ST_PHY__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_19_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_19_CLEAR                                 (~LPS_CSI2_HOST_INT_ST_PHY__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_19_RESET                                 0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_18_POS                                   18
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_18_WIDTH                                 1
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_18_MASK                                  (0x1 << LPS_CSI2_HOST_INT_ST_PHY__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_18_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_18_CLEAR                                 (~LPS_CSI2_HOST_INT_ST_PHY__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_18_RESET                                 0x0

/* Field phy_erresc_1 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_1_POS                                  17
#define LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_1_WIDTH                                1
#define LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_1_MASK                                 (0x1 << LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_1_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_1_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_1_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_1_CLEAR                                (~LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_1_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_1_RESET                                0x0

/* Field phy_erresc_0 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_0_POS                                  16
#define LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_0_WIDTH                                1
#define LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_0_MASK                                 (0x1 << LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_0_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_0_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_0_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_0_CLEAR                                (~LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_0_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__phy_erresc_0_RESET                                0x0

/* Field reserved_15_8 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_15_8_POS                                 8
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_15_8_WIDTH                               8
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_15_8_MASK                                (0xff << LPS_CSI2_HOST_INT_ST_PHY__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_15_8_SET(x)                              (((x) & 0xff ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_15_8_CLEAR                               (~LPS_CSI2_HOST_INT_ST_PHY__reserved_15_8_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_15_8_RESET                               0x0

/* Field reserved_7 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_7_POS                                    7
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_7_WIDTH                                  1
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_7_MASK                                   (0x1 << LPS_CSI2_HOST_INT_ST_PHY__reserved_7_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_7_SET(x)                                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_7_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_7_CLEAR                                  (~LPS_CSI2_HOST_INT_ST_PHY__reserved_7_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_7_RESET                                  0x0

/* Field reserved_6 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_6_POS                                    6
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_6_WIDTH                                  1
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_6_MASK                                   (0x1 << LPS_CSI2_HOST_INT_ST_PHY__reserved_6_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_6_SET(x)                                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_6_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_6_CLEAR                                  (~LPS_CSI2_HOST_INT_ST_PHY__reserved_6_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_6_RESET                                  0x0

/* Field reserved_5 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_5_POS                                    5
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_5_WIDTH                                  1
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_5_MASK                                   (0x1 << LPS_CSI2_HOST_INT_ST_PHY__reserved_5_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_5_SET(x)                                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_5_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_5_CLEAR                                  (~LPS_CSI2_HOST_INT_ST_PHY__reserved_5_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_5_RESET                                  0x0

/* Field reserved_4 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_4_POS                                    4
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_4_WIDTH                                  1
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_4_MASK                                   (0x1 << LPS_CSI2_HOST_INT_ST_PHY__reserved_4_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_4_SET(x)                                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_4_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_4_CLEAR                                  (~LPS_CSI2_HOST_INT_ST_PHY__reserved_4_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_4_RESET                                  0x0

/* Field reserved_3 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_3_POS                                    3
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_3_WIDTH                                  1
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_3_MASK                                   (0x1 << LPS_CSI2_HOST_INT_ST_PHY__reserved_3_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_3_SET(x)                                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_3_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_3_CLEAR                                  (~LPS_CSI2_HOST_INT_ST_PHY__reserved_3_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_3_RESET                                  0x0

/* Field reserved_2 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_2_POS                                    2
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_2_WIDTH                                  1
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_2_MASK                                   (0x1 << LPS_CSI2_HOST_INT_ST_PHY__reserved_2_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_2_SET(x)                                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__reserved_2_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_2_CLEAR                                  (~LPS_CSI2_HOST_INT_ST_PHY__reserved_2_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__reserved_2_RESET                                  0x0

/* Field phy_errsoths_1 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_1_POS                                1
#define LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_1_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_1_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_1_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_1_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_1_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_1_CLEAR                              (~LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_1_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_1_RESET                              0x0

/* Field phy_errsoths_0 definitions */
#define LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_0_POS                                0
#define LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_0_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_0_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_0_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_0_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_0_POS)
#define LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_0_CLEAR                              (~LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_0_MASK)
#define LPS_CSI2_HOST_INT_ST_PHY__phy_errsoths_0_RESET                              0x0

/* Register INT_MSK_PHY */
#define LPS_CSI2_HOST_INT_MSK_PHY_OFFSET                                            0x114
#define LPS_CSI2_HOST_INT_MSK_PHY_SIZE                                              32
#define LPS_CSI2_HOST_INT_MSK_PHY_RESET                                             0x0

/* Fields for register INT_MSK_PHY */

/* Field reserved_31_24 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_31_24_POS                               24
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_31_24_WIDTH                             8
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_31_24_MASK                              (0xff << LPS_CSI2_HOST_INT_MSK_PHY__reserved_31_24_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_31_24_SET(x)                            (((x) & 0xff ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_31_24_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_31_24_CLEAR                             (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_31_24_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_31_24_RESET                             0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_23_POS                                  23
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_23_WIDTH                                1
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_23_MASK                                 (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_23_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_23_CLEAR                                (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_23_RESET                                0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_22_POS                                  22
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_22_WIDTH                                1
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_22_MASK                                 (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_22_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_22_CLEAR                                (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_22_RESET                                0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_21_POS                                  21
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_21_WIDTH                                1
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_21_MASK                                 (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_21_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_21_CLEAR                                (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_21_RESET                                0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_20_POS                                  20
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_20_WIDTH                                1
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_20_MASK                                 (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_20_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_20_CLEAR                                (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_20_RESET                                0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_19_POS                                  19
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_19_WIDTH                                1
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_19_MASK                                 (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_19_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_19_CLEAR                                (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_19_RESET                                0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_18_POS                                  18
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_18_WIDTH                                1
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_18_MASK                                 (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_18_SET(x)                               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_18_CLEAR                                (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_18_RESET                                0x0

/* Field mask_phy_erresc_1 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_1_POS                            17
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_1_WIDTH                          1
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_1_MASK                           (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_1_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_1_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_1_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_1_CLEAR                          (~LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_1_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_1_RESET                          0x0

/* Field mask_phy_erresc_0 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_0_POS                            16
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_0_WIDTH                          1
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_0_MASK                           (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_0_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_0_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_0_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_0_CLEAR                          (~LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_0_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_erresc_0_RESET                          0x0

/* Field reserved_15_8 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_15_8_POS                                8
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_15_8_WIDTH                              8
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_15_8_MASK                               (0xff << LPS_CSI2_HOST_INT_MSK_PHY__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_15_8_SET(x)                             (((x) & 0xff ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_15_8_CLEAR                              (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_15_8_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_15_8_RESET                              0x0

/* Field reserved_7 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_7_POS                                   7
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_7_WIDTH                                 1
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_7_MASK                                  (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__reserved_7_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_7_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_7_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_7_CLEAR                                 (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_7_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_7_RESET                                 0x0

/* Field reserved_6 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_6_POS                                   6
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_6_WIDTH                                 1
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_6_MASK                                  (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__reserved_6_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_6_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_6_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_6_CLEAR                                 (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_6_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_6_RESET                                 0x0

/* Field reserved_5 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_5_POS                                   5
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_5_WIDTH                                 1
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_5_MASK                                  (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__reserved_5_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_5_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_5_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_5_CLEAR                                 (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_5_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_5_RESET                                 0x0

/* Field reserved_4 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_4_POS                                   4
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_4_WIDTH                                 1
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_4_MASK                                  (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__reserved_4_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_4_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_4_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_4_CLEAR                                 (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_4_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_4_RESET                                 0x0

/* Field reserved_3 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_3_POS                                   3
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_3_WIDTH                                 1
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_3_MASK                                  (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__reserved_3_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_3_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_3_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_3_CLEAR                                 (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_3_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_3_RESET                                 0x0

/* Field reserved_2 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_2_POS                                   2
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_2_WIDTH                                 1
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_2_MASK                                  (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__reserved_2_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_2_SET(x)                                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__reserved_2_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_2_CLEAR                                 (~LPS_CSI2_HOST_INT_MSK_PHY__reserved_2_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__reserved_2_RESET                                 0x0

/* Field mask_phy_errsoths_1 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_1_POS                          1
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_1_WIDTH                        1
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_1_MASK                         (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_1_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_1_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_1_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_1_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_1_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_1_RESET                        0x0

/* Field mask_phy_errsoths_0 definitions */
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_0_POS                          0
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_0_WIDTH                        1
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_0_MASK                         (0x1 << LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_0_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_0_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_0_POS)
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_0_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_0_MASK)
#define LPS_CSI2_HOST_INT_MSK_PHY__mask_phy_errsoths_0_RESET                        0x0

/* Register INT_FORCE_PHY */
#define LPS_CSI2_HOST_INT_FORCE_PHY_OFFSET                                          0x118
#define LPS_CSI2_HOST_INT_FORCE_PHY_SIZE                                            32
#define LPS_CSI2_HOST_INT_FORCE_PHY_RESET                                           0x0

/* Fields for register INT_FORCE_PHY */

/* Field reserved_31_24 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_31_24_POS                             24
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_31_24_WIDTH                           8
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_31_24_MASK                            (0xff << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_31_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_31_24_SET(x)                          (((x) & 0xff ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_31_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_31_24_CLEAR                           (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_31_24_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_31_24_RESET                           0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_23_POS                                23
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_23_WIDTH                              1
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_23_MASK                               (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_23_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_23_CLEAR                              (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_23_RESET                              0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_22_POS                                22
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_22_WIDTH                              1
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_22_MASK                               (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_22_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_22_CLEAR                              (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_22_RESET                              0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_21_POS                                21
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_21_WIDTH                              1
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_21_MASK                               (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_21_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_21_CLEAR                              (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_21_RESET                              0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_20_POS                                20
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_20_WIDTH                              1
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_20_MASK                               (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_20_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_20_CLEAR                              (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_20_RESET                              0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_19_POS                                19
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_19_WIDTH                              1
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_19_MASK                               (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_19_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_19_CLEAR                              (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_19_RESET                              0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_18_POS                                18
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_18_WIDTH                              1
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_18_MASK                               (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_18_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_18_CLEAR                              (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_18_RESET                              0x0

/* Field force_phy_erresc_1 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_1_POS                         17
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_1_WIDTH                       1
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_1_MASK                        (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_1_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_1_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_1_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_1_CLEAR                       (~LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_1_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_1_RESET                       0x0

/* Field force_phy_erresc_0 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_0_POS                         16
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_0_WIDTH                       1
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_0_MASK                        (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_0_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_0_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_0_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_0_CLEAR                       (~LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_0_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_erresc_0_RESET                       0x0

/* Field reserved_15_8 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_15_8_POS                              8
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_15_8_WIDTH                            8
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_15_8_MASK                             (0xff << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_15_8_SET(x)                           (((x) & 0xff ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_15_8_CLEAR                            (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_15_8_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_15_8_RESET                            0x0

/* Field reserved_7 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_7_POS                                 7
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_7_WIDTH                               1
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_7_MASK                                (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_7_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_7_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_7_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_7_CLEAR                               (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_7_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_7_RESET                               0x0

/* Field reserved_6 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_6_POS                                 6
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_6_WIDTH                               1
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_6_MASK                                (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_6_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_6_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_6_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_6_CLEAR                               (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_6_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_6_RESET                               0x0

/* Field reserved_5 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_5_POS                                 5
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_5_WIDTH                               1
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_5_MASK                                (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_5_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_5_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_5_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_5_CLEAR                               (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_5_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_5_RESET                               0x0

/* Field reserved_4 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_4_POS                                 4
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_4_WIDTH                               1
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_4_MASK                                (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_4_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_4_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_4_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_4_CLEAR                               (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_4_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_4_RESET                               0x0

/* Field reserved_3 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_3_POS                                 3
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_3_WIDTH                               1
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_3_MASK                                (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_3_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_3_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_3_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_3_CLEAR                               (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_3_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_3_RESET                               0x0

/* Field reserved_2 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_2_POS                                 2
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_2_WIDTH                               1
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_2_MASK                                (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_2_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_2_SET(x)                              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__reserved_2_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_2_CLEAR                               (~LPS_CSI2_HOST_INT_FORCE_PHY__reserved_2_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__reserved_2_RESET                               0x0

/* Field force_phy_errsoths_1 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_1_POS                       1
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_1_WIDTH                     1
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_1_MASK                      (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_1_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_1_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_1_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_1_CLEAR                     (~LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_1_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_1_RESET                     0x0

/* Field force_phy_errsoths_0 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_0_POS                       0
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_0_WIDTH                     1
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_0_MASK                      (0x1 << LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_0_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_0_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_0_POS)
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_0_CLEAR                     (~LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_0_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PHY__force_phy_errsoths_0_RESET                     0x0

/* Register INT_ST_LINE */
#define LPS_CSI2_HOST_INT_ST_LINE_OFFSET                                            0x130
#define LPS_CSI2_HOST_INT_ST_LINE_SIZE                                              32
#define LPS_CSI2_HOST_INT_ST_LINE_RESET                                             0x0

/* Fields for register INT_ST_LINE */

/* Field reserved_31_24 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__reserved_31_24_POS                               24
#define LPS_CSI2_HOST_INT_ST_LINE__reserved_31_24_WIDTH                             8
#define LPS_CSI2_HOST_INT_ST_LINE__reserved_31_24_MASK                              (0xff << LPS_CSI2_HOST_INT_ST_LINE__reserved_31_24_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__reserved_31_24_SET(x)                            (((x) & 0xff ) << LPS_CSI2_HOST_INT_ST_LINE__reserved_31_24_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__reserved_31_24_CLEAR                             (~LPS_CSI2_HOST_INT_ST_LINE__reserved_31_24_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__reserved_31_24_RESET                             0x0

/* Field err_l_seq_di7 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di7_POS                                23
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di7_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di7_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di7_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di7_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di7_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di7_CLEAR                              (~LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di7_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di7_RESET                              0x0

/* Field err_l_seq_di6 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di6_POS                                22
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di6_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di6_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di6_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di6_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di6_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di6_CLEAR                              (~LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di6_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di6_RESET                              0x0

/* Field err_l_seq_di5 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di5_POS                                21
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di5_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di5_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di5_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di5_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di5_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di5_CLEAR                              (~LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di5_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di5_RESET                              0x0

/* Field err_l_seq_di4 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di4_POS                                20
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di4_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di4_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di4_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di4_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di4_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di4_CLEAR                              (~LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di4_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di4_RESET                              0x0

/* Field err_l_seq_di3 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di3_POS                                19
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di3_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di3_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di3_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di3_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di3_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di3_CLEAR                              (~LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di3_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di3_RESET                              0x0

/* Field err_l_seq_di2 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di2_POS                                18
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di2_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di2_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di2_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di2_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di2_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di2_CLEAR                              (~LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di2_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di2_RESET                              0x0

/* Field err_l_seq_di1 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di1_POS                                17
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di1_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di1_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di1_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di1_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di1_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di1_CLEAR                              (~LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di1_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di1_RESET                              0x0

/* Field err_l_seq_di0 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di0_POS                                16
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di0_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di0_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di0_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di0_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di0_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di0_CLEAR                              (~LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di0_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_seq_di0_RESET                              0x0

/* Field reserved_15_8 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__reserved_15_8_POS                                8
#define LPS_CSI2_HOST_INT_ST_LINE__reserved_15_8_WIDTH                              8
#define LPS_CSI2_HOST_INT_ST_LINE__reserved_15_8_MASK                               (0xff << LPS_CSI2_HOST_INT_ST_LINE__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__reserved_15_8_SET(x)                             (((x) & 0xff ) << LPS_CSI2_HOST_INT_ST_LINE__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__reserved_15_8_CLEAR                              (~LPS_CSI2_HOST_INT_ST_LINE__reserved_15_8_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__reserved_15_8_RESET                              0x0

/* Field err_l_bndry_match_di7 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di7_POS                        7
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di7_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di7_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di7_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di7_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di7_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di7_CLEAR                      (~LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di7_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di7_RESET                      0x0

/* Field err_l_bndry_match_di6 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di6_POS                        6
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di6_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di6_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di6_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di6_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di6_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di6_CLEAR                      (~LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di6_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di6_RESET                      0x0

/* Field err_l_bndry_match_di5 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di5_POS                        5
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di5_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di5_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di5_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di5_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di5_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di5_CLEAR                      (~LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di5_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di5_RESET                      0x0

/* Field err_l_bndry_match_di4 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di4_POS                        4
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di4_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di4_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di4_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di4_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di4_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di4_CLEAR                      (~LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di4_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di4_RESET                      0x0

/* Field err_l_bndry_match_di3 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di3_POS                        3
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di3_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di3_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di3_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di3_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di3_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di3_CLEAR                      (~LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di3_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di3_RESET                      0x0

/* Field err_l_bndry_match_di2 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di2_POS                        2
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di2_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di2_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di2_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di2_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di2_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di2_CLEAR                      (~LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di2_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di2_RESET                      0x0

/* Field err_l_bndry_match_di1 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di1_POS                        1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di1_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di1_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di1_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di1_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di1_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di1_CLEAR                      (~LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di1_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di1_RESET                      0x0

/* Field err_l_bndry_match_di0 definitions */
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di0_POS                        0
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di0_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di0_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di0_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di0_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di0_POS)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di0_CLEAR                      (~LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di0_MASK)
#define LPS_CSI2_HOST_INT_ST_LINE__err_l_bndry_match_di0_RESET                      0x0

/* Register INT_MSK_LINE */
#define LPS_CSI2_HOST_INT_MSK_LINE_OFFSET                                           0x134
#define LPS_CSI2_HOST_INT_MSK_LINE_SIZE                                             32
#define LPS_CSI2_HOST_INT_MSK_LINE_RESET                                            0x0

/* Fields for register INT_MSK_LINE */

/* Field reserved_31_24 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__reserved_31_24_POS                              24
#define LPS_CSI2_HOST_INT_MSK_LINE__reserved_31_24_WIDTH                            8
#define LPS_CSI2_HOST_INT_MSK_LINE__reserved_31_24_MASK                             (0xff << LPS_CSI2_HOST_INT_MSK_LINE__reserved_31_24_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__reserved_31_24_SET(x)                           (((x) & 0xff ) << LPS_CSI2_HOST_INT_MSK_LINE__reserved_31_24_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__reserved_31_24_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_LINE__reserved_31_24_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__reserved_31_24_RESET                            0x0

/* Field mask_err_l_seq_di7 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di7_POS                          23
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di7_WIDTH                        1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di7_MASK                         (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di7_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di7_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di7_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di7_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di7_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di7_RESET                        0x0

/* Field mask_err_l_seq_di6 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di6_POS                          22
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di6_WIDTH                        1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di6_MASK                         (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di6_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di6_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di6_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di6_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di6_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di6_RESET                        0x0

/* Field mask_err_l_seq_di5 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di5_POS                          21
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di5_WIDTH                        1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di5_MASK                         (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di5_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di5_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di5_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di5_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di5_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di5_RESET                        0x0

/* Field mask_err_l_seq_di4 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di4_POS                          20
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di4_WIDTH                        1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di4_MASK                         (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di4_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di4_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di4_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di4_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di4_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di4_RESET                        0x0

/* Field mask_err_l_seq_di3 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di3_POS                          19
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di3_WIDTH                        1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di3_MASK                         (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di3_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di3_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di3_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di3_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di3_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di3_RESET                        0x0

/* Field mask_err_l_seq_di2 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di2_POS                          18
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di2_WIDTH                        1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di2_MASK                         (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di2_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di2_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di2_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di2_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di2_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di2_RESET                        0x0

/* Field mask_err_l_seq_di1 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di1_POS                          17
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di1_WIDTH                        1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di1_MASK                         (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di1_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di1_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di1_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di1_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di1_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di1_RESET                        0x0

/* Field mask_err_l_seq_di0 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di0_POS                          16
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di0_WIDTH                        1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di0_MASK                         (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di0_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di0_SET(x)                       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di0_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di0_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di0_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_seq_di0_RESET                        0x0

/* Field reserved_15_8 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__reserved_15_8_POS                               8
#define LPS_CSI2_HOST_INT_MSK_LINE__reserved_15_8_WIDTH                             8
#define LPS_CSI2_HOST_INT_MSK_LINE__reserved_15_8_MASK                              (0xff << LPS_CSI2_HOST_INT_MSK_LINE__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__reserved_15_8_SET(x)                            (((x) & 0xff ) << LPS_CSI2_HOST_INT_MSK_LINE__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__reserved_15_8_CLEAR                             (~LPS_CSI2_HOST_INT_MSK_LINE__reserved_15_8_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__reserved_15_8_RESET                             0x0

/* Field mask_err_l_bndry_match_di7 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di7_POS                  7
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di7_WIDTH                1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di7_MASK                 (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di7_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di7_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di7_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di7_CLEAR                (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di7_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di7_RESET                0x0

/* Field mask_err_l_bndry_match_di6 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di6_POS                  6
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di6_WIDTH                1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di6_MASK                 (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di6_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di6_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di6_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di6_CLEAR                (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di6_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di6_RESET                0x0

/* Field mask_err_l_bndry_match_di5 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di5_POS                  5
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di5_WIDTH                1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di5_MASK                 (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di5_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di5_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di5_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di5_CLEAR                (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di5_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di5_RESET                0x0

/* Field mask_err_l_bndry_match_di4 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di4_POS                  4
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di4_WIDTH                1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di4_MASK                 (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di4_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di4_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di4_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di4_CLEAR                (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di4_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di4_RESET                0x0

/* Field mask_err_l_bndry_match_di3 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di3_POS                  3
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di3_WIDTH                1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di3_MASK                 (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di3_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di3_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di3_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di3_CLEAR                (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di3_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di3_RESET                0x0

/* Field mask_err_l_bndry_match_di2 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di2_POS                  2
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di2_WIDTH                1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di2_MASK                 (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di2_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di2_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di2_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di2_CLEAR                (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di2_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di2_RESET                0x0

/* Field mask_err_l_bndry_match_di1 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di1_POS                  1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di1_WIDTH                1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di1_MASK                 (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di1_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di1_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di1_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di1_CLEAR                (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di1_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di1_RESET                0x0

/* Field mask_err_l_bndry_match_di0 definitions */
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di0_POS                  0
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di0_WIDTH                1
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di0_MASK                 (0x1 << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di0_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di0_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di0_POS)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di0_CLEAR                (~LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di0_MASK)
#define LPS_CSI2_HOST_INT_MSK_LINE__mask_err_l_bndry_match_di0_RESET                0x0

/* Register INT_FORCE_LINE */
#define LPS_CSI2_HOST_INT_FORCE_LINE_OFFSET                                         0x138
#define LPS_CSI2_HOST_INT_FORCE_LINE_SIZE                                           32
#define LPS_CSI2_HOST_INT_FORCE_LINE_RESET                                          0x0

/* Fields for register INT_FORCE_LINE */

/* Field reserved_31_24 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__reserved_31_24_POS                            24
#define LPS_CSI2_HOST_INT_FORCE_LINE__reserved_31_24_WIDTH                          8
#define LPS_CSI2_HOST_INT_FORCE_LINE__reserved_31_24_MASK                           (0xff << LPS_CSI2_HOST_INT_FORCE_LINE__reserved_31_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__reserved_31_24_SET(x)                         (((x) & 0xff ) << LPS_CSI2_HOST_INT_FORCE_LINE__reserved_31_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__reserved_31_24_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_LINE__reserved_31_24_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__reserved_31_24_RESET                          0x0

/* Field force_err_l_seq_di7 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di7_POS                       23
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di7_WIDTH                     1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di7_MASK                      (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di7_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di7_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di7_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di7_CLEAR                     (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di7_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di7_RESET                     0x0

/* Field force_err_l_seq_di6 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di6_POS                       22
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di6_WIDTH                     1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di6_MASK                      (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di6_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di6_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di6_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di6_CLEAR                     (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di6_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di6_RESET                     0x0

/* Field force_err_l_seq_di5 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di5_POS                       21
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di5_WIDTH                     1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di5_MASK                      (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di5_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di5_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di5_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di5_CLEAR                     (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di5_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di5_RESET                     0x0

/* Field force_err_l_seq_di4 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di4_POS                       20
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di4_WIDTH                     1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di4_MASK                      (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di4_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di4_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di4_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di4_CLEAR                     (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di4_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di4_RESET                     0x0

/* Field force_err_l_seq_di3 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di3_POS                       19
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di3_WIDTH                     1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di3_MASK                      (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di3_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di3_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di3_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di3_CLEAR                     (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di3_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di3_RESET                     0x0

/* Field force_err_l_seq_di2 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di2_POS                       18
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di2_WIDTH                     1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di2_MASK                      (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di2_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di2_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di2_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di2_CLEAR                     (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di2_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di2_RESET                     0x0

/* Field force_err_l_seq_di1 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di1_POS                       17
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di1_WIDTH                     1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di1_MASK                      (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di1_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di1_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di1_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di1_CLEAR                     (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di1_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di1_RESET                     0x0

/* Field force_err_l_seq_di0 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di0_POS                       16
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di0_WIDTH                     1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di0_MASK                      (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di0_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di0_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di0_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di0_CLEAR                     (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di0_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_seq_di0_RESET                     0x0

/* Field reserved_15_8 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__reserved_15_8_POS                             8
#define LPS_CSI2_HOST_INT_FORCE_LINE__reserved_15_8_WIDTH                           8
#define LPS_CSI2_HOST_INT_FORCE_LINE__reserved_15_8_MASK                            (0xff << LPS_CSI2_HOST_INT_FORCE_LINE__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__reserved_15_8_SET(x)                          (((x) & 0xff ) << LPS_CSI2_HOST_INT_FORCE_LINE__reserved_15_8_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__reserved_15_8_CLEAR                           (~LPS_CSI2_HOST_INT_FORCE_LINE__reserved_15_8_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__reserved_15_8_RESET                           0x0

/* Field force_err_l_bndry_match_di7 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di7_POS               7
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di7_WIDTH             1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di7_MASK              (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di7_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di7_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di7_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di7_CLEAR             (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di7_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di7_RESET             0x0

/* Field force_err_l_bndry_match_di6 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di6_POS               6
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di6_WIDTH             1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di6_MASK              (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di6_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di6_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di6_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di6_CLEAR             (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di6_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di6_RESET             0x0

/* Field force_err_l_bndry_match_di5 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di5_POS               5
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di5_WIDTH             1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di5_MASK              (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di5_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di5_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di5_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di5_CLEAR             (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di5_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di5_RESET             0x0

/* Field force_err_l_bndry_match_di4 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di4_POS               4
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di4_WIDTH             1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di4_MASK              (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di4_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di4_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di4_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di4_CLEAR             (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di4_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di4_RESET             0x0

/* Field force_err_l_bndry_match_di3 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di3_POS               3
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di3_WIDTH             1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di3_MASK              (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di3_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di3_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di3_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di3_CLEAR             (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di3_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di3_RESET             0x0

/* Field force_err_l_bndry_match_di2 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di2_POS               2
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di2_WIDTH             1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di2_MASK              (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di2_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di2_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di2_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di2_CLEAR             (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di2_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di2_RESET             0x0

/* Field force_err_l_bndry_match_di1 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di1_POS               1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di1_WIDTH             1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di1_MASK              (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di1_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di1_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di1_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di1_CLEAR             (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di1_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di1_RESET             0x0

/* Field force_err_l_bndry_match_di0 definitions */
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di0_POS               0
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di0_WIDTH             1
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di0_MASK              (0x1 << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di0_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di0_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di0_POS)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di0_CLEAR             (~LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di0_MASK)
#define LPS_CSI2_HOST_INT_FORCE_LINE__force_err_l_bndry_match_di0_RESET             0x0

/* Register INT_ST_IPI_FATAL */
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL_OFFSET                                       0x140
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL_SIZE                                         32
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL_RESET                                        0x0

/* Fields for register INT_ST_IPI_FATAL */

/* Field reserved_31_7 definitions */
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__reserved_31_7_POS                           7
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__reserved_31_7_WIDTH                         25
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__reserved_31_7_MASK                          (0x1ffffff << LPS_CSI2_HOST_INT_ST_IPI_FATAL__reserved_31_7_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__reserved_31_7_SET(x)                        (((x) & 0x1ffffff ) << LPS_CSI2_HOST_INT_ST_IPI_FATAL__reserved_31_7_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__reserved_31_7_CLEAR                         (~LPS_CSI2_HOST_INT_ST_IPI_FATAL__reserved_31_7_MASK)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__reserved_31_7_RESET                         0x0

/* Field int_pulse_delay_overflow definitions */
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_pulse_delay_overflow_POS                6
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_pulse_delay_overflow_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_pulse_delay_overflow_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_pulse_delay_overflow_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_pulse_delay_overflow_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_pulse_delay_overflow_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_pulse_delay_overflow_CLEAR              (~LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_pulse_delay_overflow_MASK)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_pulse_delay_overflow_RESET              0x0

/* Field int_event_fifo_overflow definitions */
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_event_fifo_overflow_POS                 5
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_event_fifo_overflow_WIDTH               1
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_event_fifo_overflow_MASK                (0x1 << LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_event_fifo_overflow_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_event_fifo_overflow_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_event_fifo_overflow_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_event_fifo_overflow_CLEAR               (~LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_event_fifo_overflow_MASK)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__int_event_fifo_overflow_RESET               0x0

/* Field pixel_if_hline_err definitions */
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_hline_err_POS                      4
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_hline_err_WIDTH                    1
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_hline_err_MASK                     (0x1 << LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_hline_err_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_hline_err_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_hline_err_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_hline_err_CLEAR                    (~LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_hline_err_MASK)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_hline_err_RESET                    0x0

/* Field pixel_if_fifo_nempty_fs definitions */
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_nempty_fs_POS                 3
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_nempty_fs_WIDTH               1
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_nempty_fs_MASK                (0x1 << LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_nempty_fs_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_nempty_fs_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_nempty_fs_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_nempty_fs_CLEAR               (~LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_nempty_fs_MASK)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_nempty_fs_RESET               0x0

/* Field pixel_if_frame_sync_err definitions */
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_frame_sync_err_POS                 2
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_frame_sync_err_WIDTH               1
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_frame_sync_err_MASK                (0x1 << LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_frame_sync_err_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_frame_sync_err_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_frame_sync_err_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_frame_sync_err_CLEAR               (~LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_frame_sync_err_MASK)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_frame_sync_err_RESET               0x0

/* Field pixel_if_fifo_overflow definitions */
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_overflow_POS                  1
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_overflow_WIDTH                1
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_overflow_MASK                 (0x1 << LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_overflow_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_overflow_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_overflow_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_overflow_CLEAR                (~LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_overflow_MASK)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_overflow_RESET                0x0

/* Field pixel_if_fifo_underflow definitions */
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_underflow_POS                 0
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_underflow_WIDTH               1
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_underflow_MASK                (0x1 << LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_underflow_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_underflow_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_underflow_POS)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_underflow_CLEAR               (~LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_underflow_MASK)
#define LPS_CSI2_HOST_INT_ST_IPI_FATAL__pixel_if_fifo_underflow_RESET               0x0

/* Register INT_MSK_IPI_FATAL */
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL_OFFSET                                      0x144
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL_SIZE                                        32
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL_RESET                                       0x0

/* Fields for register INT_MSK_IPI_FATAL */

/* Field reserved_31_7 definitions */
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__reserved_31_7_POS                          7
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__reserved_31_7_WIDTH                        25
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__reserved_31_7_MASK                         (0x1ffffff << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__reserved_31_7_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__reserved_31_7_SET(x)                       (((x) & 0x1ffffff ) << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__reserved_31_7_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__reserved_31_7_CLEAR                        (~LPS_CSI2_HOST_INT_MSK_IPI_FATAL__reserved_31_7_MASK)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__reserved_31_7_RESET                        0x0

/* Field msk_int_pulse_delay_overflow definitions */
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_pulse_delay_overflow_POS           6
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_pulse_delay_overflow_WIDTH         1
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_pulse_delay_overflow_MASK          (0x1 << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_pulse_delay_overflow_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_pulse_delay_overflow_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_pulse_delay_overflow_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_pulse_delay_overflow_CLEAR         (~LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_pulse_delay_overflow_MASK)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_pulse_delay_overflow_RESET         0x0

/* Field msk_int_event_fifo_overflow definitions */
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_event_fifo_overflow_POS            5
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_event_fifo_overflow_WIDTH          1
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_event_fifo_overflow_MASK           (0x1 << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_event_fifo_overflow_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_event_fifo_overflow_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_event_fifo_overflow_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_event_fifo_overflow_CLEAR          (~LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_event_fifo_overflow_MASK)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_int_event_fifo_overflow_RESET          0x0

/* Field msk_pixel_if_hline_err definitions */
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_hline_err_POS                 4
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_hline_err_WIDTH               1
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_hline_err_MASK                (0x1 << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_hline_err_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_hline_err_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_hline_err_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_hline_err_CLEAR               (~LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_hline_err_MASK)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_hline_err_RESET               0x0

/* Field msk_pixel_if_fifo_nempty_fs definitions */
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_nempty_fs_POS            3
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_nempty_fs_WIDTH          1
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_nempty_fs_MASK           (0x1 << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_nempty_fs_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_nempty_fs_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_nempty_fs_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_nempty_fs_CLEAR          (~LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_nempty_fs_MASK)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_nempty_fs_RESET          0x0

/* Field msk_frame_sync_err definitions */
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_frame_sync_err_POS                     2
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_frame_sync_err_WIDTH                   1
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_frame_sync_err_MASK                    (0x1 << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_frame_sync_err_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_frame_sync_err_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_frame_sync_err_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_frame_sync_err_CLEAR                   (~LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_frame_sync_err_MASK)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_frame_sync_err_RESET                   0x0

/* Field msk_pixel_if_fifo_overflow definitions */
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_overflow_POS             1
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_overflow_WIDTH           1
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_overflow_MASK            (0x1 << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_overflow_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_overflow_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_overflow_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_overflow_CLEAR           (~LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_overflow_MASK)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_overflow_RESET           0x0

/* Field msk_pixel_if_fifo_underflow definitions */
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_underflow_POS            0
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_underflow_WIDTH          1
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_underflow_MASK           (0x1 << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_underflow_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_underflow_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_underflow_POS)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_underflow_CLEAR          (~LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_underflow_MASK)
#define LPS_CSI2_HOST_INT_MSK_IPI_FATAL__msk_pixel_if_fifo_underflow_RESET          0x0

/* Register INT_FORCE_IPI_FATAL */
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL_OFFSET                                    0x148
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL_SIZE                                      32
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL_RESET                                     0x0

/* Fields for register INT_FORCE_IPI_FATAL */

/* Field reserved_31_7 definitions */
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__reserved_31_7_POS                        7
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__reserved_31_7_WIDTH                      25
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__reserved_31_7_MASK                       (0x1ffffff << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__reserved_31_7_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__reserved_31_7_SET(x)                     (((x) & 0x1ffffff ) << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__reserved_31_7_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__reserved_31_7_CLEAR                      (~LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__reserved_31_7_MASK)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__reserved_31_7_RESET                      0x0

/* Field force_int_pulse_delay_overflow definitions */
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_pulse_delay_overflow_POS       6
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_pulse_delay_overflow_WIDTH     1
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_pulse_delay_overflow_MASK      (0x1 << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_pulse_delay_overflow_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_pulse_delay_overflow_SET(x)    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_pulse_delay_overflow_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_pulse_delay_overflow_CLEAR     (~LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_pulse_delay_overflow_MASK)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_pulse_delay_overflow_RESET     0x0

/* Field force_int_event_fifo_overflow definitions */
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_event_fifo_overflow_POS        5
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_event_fifo_overflow_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_event_fifo_overflow_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_event_fifo_overflow_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_event_fifo_overflow_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_event_fifo_overflow_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_event_fifo_overflow_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_event_fifo_overflow_MASK)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_int_event_fifo_overflow_RESET      0x0

/* Field force_pixel_if_hline_err definitions */
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_hline_err_POS             4
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_hline_err_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_hline_err_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_hline_err_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_hline_err_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_hline_err_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_hline_err_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_hline_err_MASK)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_hline_err_RESET           0x0

/* Field force_pixel_if_fifo_nempty_fs definitions */
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_nempty_fs_POS        3
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_nempty_fs_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_nempty_fs_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_nempty_fs_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_nempty_fs_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_nempty_fs_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_nempty_fs_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_nempty_fs_MASK)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_nempty_fs_RESET      0x0

/* Field force_frame_sync_err definitions */
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_frame_sync_err_POS                 2
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_frame_sync_err_WIDTH               1
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_frame_sync_err_MASK                (0x1 << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_frame_sync_err_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_frame_sync_err_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_frame_sync_err_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_frame_sync_err_CLEAR               (~LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_frame_sync_err_MASK)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_frame_sync_err_RESET               0x0

/* Field force_pixel_if_fifo_overflow definitions */
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_overflow_POS         1
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_overflow_WIDTH       1
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_overflow_MASK        (0x1 << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_overflow_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_overflow_SET(x)      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_overflow_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_overflow_CLEAR       (~LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_overflow_MASK)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_overflow_RESET       0x0

/* Field force_pixel_if_fifo_underflow definitions */
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_underflow_POS        0
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_underflow_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_underflow_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_underflow_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_underflow_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_underflow_POS)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_underflow_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_underflow_MASK)
#define LPS_CSI2_HOST_INT_FORCE_IPI_FATAL__force_pixel_if_fifo_underflow_RESET      0x0

/* Register INT_ST_BNDRY_FRAME_FATAL */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL_OFFSET                               0x280
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL_SIZE                                 32
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL_RESET                                0x0

/* Fields for register INT_ST_BNDRY_FRAME_FATAL */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_31_POS                     31
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_31_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_31_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_31_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_31_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_31_RESET                   0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_30_POS                     30
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_30_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_30_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_30_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_30_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_30_RESET                   0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_29_POS                     29
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_29_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_29_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_29_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_29_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_29_RESET                   0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_28_POS                     28
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_28_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_28_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_28_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_28_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_28_RESET                   0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_27_POS                     27
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_27_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_27_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_27_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_27_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_27_RESET                   0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_26_POS                     26
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_26_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_26_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_26_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_26_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_26_RESET                   0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_25_POS                     25
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_25_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_25_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_25_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_25_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_25_RESET                   0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_24_POS                     24
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_24_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_24_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_24_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_24_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_24_RESET                   0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_23_POS                     23
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_23_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_23_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_23_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_23_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_23_RESET                   0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_22_POS                     22
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_22_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_22_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_22_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_22_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_22_RESET                   0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_21_POS                     21
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_21_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_21_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_21_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_21_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_21_RESET                   0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_20_POS                     20
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_20_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_20_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_20_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_20_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_20_RESET                   0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_19_POS                     19
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_19_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_19_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_19_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_19_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_19_RESET                   0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_18_POS                     18
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_18_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_18_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_18_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_18_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_18_RESET                   0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_17_POS                     17
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_17_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_17_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_17_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_17_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_17_RESET                   0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_16_POS                     16
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_16_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_16_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_16_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_16_CLEAR                   (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__reserved_16_RESET                   0x0

/* Field err_f_bndry_match_vc15 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_POS          15
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_WIDTH        1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_MASK         (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_CLEAR        (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_RESET        0x0

/* Field err_f_bndry_match_vc14 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_POS          14
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_WIDTH        1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_MASK         (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_CLEAR        (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_RESET        0x0

/* Field err_f_bndry_match_vc13 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_POS          13
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_WIDTH        1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_MASK         (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_CLEAR        (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_RESET        0x0

/* Field err_f_bndry_match_vc12 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_POS          12
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_WIDTH        1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_MASK         (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_CLEAR        (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_RESET        0x0

/* Field err_f_bndry_match_vc11 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_POS          11
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_WIDTH        1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_MASK         (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_CLEAR        (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_RESET        0x0

/* Field err_f_bndry_match_vc10 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_POS          10
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_WIDTH        1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_MASK         (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_CLEAR        (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_RESET        0x0

/* Field err_f_bndry_match_vc9 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_POS           9
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_WIDTH         1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_MASK          (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_CLEAR         (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_RESET         0x0

/* Field err_f_bndry_match_vc8 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_POS           8
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_WIDTH         1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_MASK          (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_CLEAR         (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_RESET         0x0

/* Field err_f_bndry_match_vc7 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_POS           7
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_WIDTH         1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_MASK          (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_CLEAR         (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_RESET         0x0

/* Field err_f_bndry_match_vc6 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_POS           6
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_WIDTH         1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_MASK          (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_CLEAR         (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_RESET         0x0

/* Field err_f_bndry_match_vc5 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_POS           5
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_WIDTH         1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_MASK          (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_CLEAR         (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_RESET         0x0

/* Field err_f_bndry_match_vc4 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_POS           4
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_WIDTH         1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_MASK          (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_CLEAR         (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_RESET         0x0

/* Field err_f_bndry_match_vc3 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_POS           3
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_WIDTH         1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_MASK          (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_CLEAR         (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_RESET         0x0

/* Field err_f_bndry_match_vc2 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_POS           2
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_WIDTH         1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_MASK          (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_CLEAR         (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_RESET         0x0

/* Field err_f_bndry_match_vc1 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_POS           1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_WIDTH         1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_MASK          (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_CLEAR         (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_RESET         0x0

/* Field err_f_bndry_match_vc0 definitions */
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_POS           0
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_WIDTH         1
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_MASK          (0x1 << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_POS)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_CLEAR         (~LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_MASK)
#define LPS_CSI2_HOST_INT_ST_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_RESET         0x0

/* Register INT_MSK_BNDRY_FRAME_FATAL */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL_OFFSET                              0x284
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL_SIZE                                32
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL_RESET                               0x0

/* Fields for register INT_MSK_BNDRY_FRAME_FATAL */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_31_POS                    31
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_31_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_31_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_31_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_31_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_31_RESET                  0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_30_POS                    30
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_30_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_30_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_30_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_30_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_30_RESET                  0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_29_POS                    29
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_29_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_29_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_29_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_29_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_29_RESET                  0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_28_POS                    28
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_28_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_28_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_28_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_28_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_28_RESET                  0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_27_POS                    27
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_27_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_27_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_27_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_27_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_27_RESET                  0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_26_POS                    26
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_26_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_26_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_26_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_26_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_26_RESET                  0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_25_POS                    25
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_25_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_25_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_25_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_25_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_25_RESET                  0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_24_POS                    24
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_24_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_24_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_24_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_24_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_24_RESET                  0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_23_POS                    23
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_23_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_23_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_23_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_23_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_23_RESET                  0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_22_POS                    22
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_22_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_22_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_22_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_22_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_22_RESET                  0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_21_POS                    21
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_21_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_21_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_21_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_21_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_21_RESET                  0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_20_POS                    20
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_20_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_20_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_20_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_20_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_20_RESET                  0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_19_POS                    19
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_19_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_19_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_19_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_19_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_19_RESET                  0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_18_POS                    18
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_18_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_18_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_18_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_18_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_18_RESET                  0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_17_POS                    17
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_17_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_17_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_17_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_17_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_17_RESET                  0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_16_POS                    16
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_16_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_16_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_16_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_16_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__reserved_16_RESET                  0x0

/* Field err_f_bndry_match_vc15 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_POS         15
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_WIDTH       1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_MASK        (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_SET(x)      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_CLEAR       (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_RESET       0x0

/* Field err_f_bndry_match_vc14 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_POS         14
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_WIDTH       1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_MASK        (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_SET(x)      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_CLEAR       (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_RESET       0x0

/* Field err_f_bndry_match_vc13 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_POS         13
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_WIDTH       1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_MASK        (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_SET(x)      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_CLEAR       (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_RESET       0x0

/* Field err_f_bndry_match_vc12 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_POS         12
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_WIDTH       1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_MASK        (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_SET(x)      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_CLEAR       (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_RESET       0x0

/* Field err_f_bndry_match_vc11 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_POS         11
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_WIDTH       1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_MASK        (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_SET(x)      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_CLEAR       (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_RESET       0x0

/* Field err_f_bndry_match_vc10 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_POS         10
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_WIDTH       1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_MASK        (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_SET(x)      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_CLEAR       (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_RESET       0x0

/* Field err_f_bndry_match_vc9 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_POS          9
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_WIDTH        1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_MASK         (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_CLEAR        (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_RESET        0x0

/* Field err_f_bndry_match_vc8 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_POS          8
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_WIDTH        1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_MASK         (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_CLEAR        (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_RESET        0x0

/* Field err_f_bndry_match_vc7 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_POS          7
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_WIDTH        1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_MASK         (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_CLEAR        (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_RESET        0x0

/* Field err_f_bndry_match_vc6 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_POS          6
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_WIDTH        1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_MASK         (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_CLEAR        (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_RESET        0x0

/* Field err_f_bndry_match_vc5 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_POS          5
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_WIDTH        1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_MASK         (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_CLEAR        (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_RESET        0x0

/* Field err_f_bndry_match_vc4 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_POS          4
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_WIDTH        1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_MASK         (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_CLEAR        (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_RESET        0x0

/* Field err_f_bndry_match_vc3 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_POS          3
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_WIDTH        1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_MASK         (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_CLEAR        (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_RESET        0x0

/* Field err_f_bndry_match_vc2 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_POS          2
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_WIDTH        1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_MASK         (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_CLEAR        (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_RESET        0x0

/* Field err_f_bndry_match_vc1 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_POS          1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_WIDTH        1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_MASK         (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_CLEAR        (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_RESET        0x0

/* Field err_f_bndry_match_vc0 definitions */
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_POS          0
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_WIDTH        1
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_MASK         (0x1 << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_SET(x)       (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_POS)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_CLEAR        (~LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_MASK)
#define LPS_CSI2_HOST_INT_MSK_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_RESET        0x0

/* Register INT_FORCE_BNDRY_FRAME_FATAL */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL_OFFSET                            0x288
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL_SIZE                              32
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL_RESET                             0x0

/* Fields for register INT_FORCE_BNDRY_FRAME_FATAL */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_31_POS                  31
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_31_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_31_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_31_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_31_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_31_RESET                0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_30_POS                  30
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_30_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_30_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_30_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_30_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_30_RESET                0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_29_POS                  29
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_29_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_29_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_29_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_29_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_29_RESET                0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_28_POS                  28
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_28_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_28_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_28_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_28_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_28_RESET                0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_27_POS                  27
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_27_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_27_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_27_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_27_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_27_RESET                0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_26_POS                  26
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_26_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_26_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_26_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_26_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_26_RESET                0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_25_POS                  25
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_25_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_25_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_25_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_25_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_25_RESET                0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_24_POS                  24
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_24_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_24_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_24_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_24_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_24_RESET                0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_23_POS                  23
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_23_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_23_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_23_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_23_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_23_RESET                0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_22_POS                  22
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_22_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_22_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_22_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_22_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_22_RESET                0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_21_POS                  21
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_21_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_21_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_21_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_21_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_21_RESET                0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_20_POS                  20
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_20_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_20_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_20_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_20_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_20_RESET                0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_19_POS                  19
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_19_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_19_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_19_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_19_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_19_RESET                0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_18_POS                  18
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_18_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_18_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_18_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_18_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_18_RESET                0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_17_POS                  17
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_17_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_17_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_17_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_17_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_17_RESET                0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_16_POS                  16
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_16_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_16_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_16_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_16_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__reserved_16_RESET                0x0

/* Field err_f_bndry_match_vc15 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_POS       15
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_WIDTH     1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_MASK      (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_SET(x)    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_CLEAR     (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc15_RESET     0x0

/* Field err_f_bndry_match_vc14 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_POS       14
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_WIDTH     1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_MASK      (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_SET(x)    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_CLEAR     (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc14_RESET     0x0

/* Field err_f_bndry_match_vc13 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_POS       13
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_WIDTH     1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_MASK      (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_SET(x)    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_CLEAR     (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc13_RESET     0x0

/* Field err_f_bndry_match_vc12 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_POS       12
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_WIDTH     1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_MASK      (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_SET(x)    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_CLEAR     (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc12_RESET     0x0

/* Field err_f_bndry_match_vc11 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_POS       11
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_WIDTH     1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_MASK      (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_SET(x)    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_CLEAR     (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc11_RESET     0x0

/* Field err_f_bndry_match_vc10 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_POS       10
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_WIDTH     1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_MASK      (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_SET(x)    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_CLEAR     (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc10_RESET     0x0

/* Field err_f_bndry_match_vc9 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_POS        9
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc9_RESET      0x0

/* Field err_f_bndry_match_vc8 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_POS        8
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc8_RESET      0x0

/* Field err_f_bndry_match_vc7 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_POS        7
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc7_RESET      0x0

/* Field err_f_bndry_match_vc6 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_POS        6
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc6_RESET      0x0

/* Field err_f_bndry_match_vc5 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_POS        5
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc5_RESET      0x0

/* Field err_f_bndry_match_vc4 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_POS        4
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc4_RESET      0x0

/* Field err_f_bndry_match_vc3 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_POS        3
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc3_RESET      0x0

/* Field err_f_bndry_match_vc2 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_POS        2
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc2_RESET      0x0

/* Field err_f_bndry_match_vc1 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_POS        1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc1_RESET      0x0

/* Field err_f_bndry_match_vc0 definitions */
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_POS        0
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_WIDTH      1
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_MASK       (0x1 << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_SET(x)     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_POS)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_CLEAR      (~LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_MASK)
#define LPS_CSI2_HOST_INT_FORCE_BNDRY_FRAME_FATAL__err_f_bndry_match_vc0_RESET      0x0

/* Register INT_ST_SEQ_FRAME_FATAL */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL_OFFSET                                 0x290
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL_SIZE                                   32
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL_RESET                                  0x0

/* Fields for register INT_ST_SEQ_FRAME_FATAL */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_31_POS                       31
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_31_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_31_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_31_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_31_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_31_RESET                     0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_30_POS                       30
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_30_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_30_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_30_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_30_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_30_RESET                     0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_29_POS                       29
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_29_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_29_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_29_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_29_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_29_RESET                     0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_28_POS                       28
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_28_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_28_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_28_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_28_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_28_RESET                     0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_27_POS                       27
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_27_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_27_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_27_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_27_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_27_RESET                     0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_26_POS                       26
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_26_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_26_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_26_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_26_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_26_RESET                     0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_25_POS                       25
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_25_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_25_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_25_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_25_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_25_RESET                     0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_24_POS                       24
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_24_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_24_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_24_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_24_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_24_RESET                     0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_23_POS                       23
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_23_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_23_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_23_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_23_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_23_RESET                     0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_22_POS                       22
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_22_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_22_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_22_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_22_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_22_RESET                     0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_21_POS                       21
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_21_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_21_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_21_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_21_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_21_RESET                     0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_20_POS                       20
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_20_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_20_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_20_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_20_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_20_RESET                     0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_19_POS                       19
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_19_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_19_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_19_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_19_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_19_RESET                     0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_18_POS                       18
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_18_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_18_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_18_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_18_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_18_RESET                     0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_17_POS                       17
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_17_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_17_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_17_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_17_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_17_RESET                     0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_16_POS                       16
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_16_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_16_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_16_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_16_CLEAR                     (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__reserved_16_RESET                     0x0

/* Field err_f_seq_vc15 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc15_POS                    15
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc15_WIDTH                  1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc15_MASK                   (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc15_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc15_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc15_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc15_CLEAR                  (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc15_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc15_RESET                  0x0

/* Field err_f_seq_vc14 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc14_POS                    14
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc14_WIDTH                  1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc14_MASK                   (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc14_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc14_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc14_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc14_CLEAR                  (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc14_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc14_RESET                  0x0

/* Field err_f_seq_vc13 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc13_POS                    13
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc13_WIDTH                  1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc13_MASK                   (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc13_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc13_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc13_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc13_CLEAR                  (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc13_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc13_RESET                  0x0

/* Field err_f_seq_vc12 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc12_POS                    12
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc12_WIDTH                  1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc12_MASK                   (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc12_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc12_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc12_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc12_CLEAR                  (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc12_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc12_RESET                  0x0

/* Field err_f_seq_vc11 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc11_POS                    11
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc11_WIDTH                  1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc11_MASK                   (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc11_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc11_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc11_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc11_CLEAR                  (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc11_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc11_RESET                  0x0

/* Field err_f_seq_vc10 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc10_POS                    10
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc10_WIDTH                  1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc10_MASK                   (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc10_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc10_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc10_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc10_CLEAR                  (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc10_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc10_RESET                  0x0

/* Field err_f_seq_vc9 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc9_POS                     9
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc9_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc9_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc9_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc9_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc9_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc9_CLEAR                   (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc9_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc9_RESET                   0x0

/* Field err_f_seq_vc8 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc8_POS                     8
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc8_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc8_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc8_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc8_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc8_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc8_CLEAR                   (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc8_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc8_RESET                   0x0

/* Field err_f_seq_vc7 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc7_POS                     7
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc7_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc7_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc7_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc7_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc7_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc7_CLEAR                   (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc7_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc7_RESET                   0x0

/* Field err_f_seq_vc6 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc6_POS                     6
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc6_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc6_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc6_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc6_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc6_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc6_CLEAR                   (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc6_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc6_RESET                   0x0

/* Field err_f_seq_vc5 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc5_POS                     5
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc5_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc5_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc5_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc5_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc5_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc5_CLEAR                   (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc5_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc5_RESET                   0x0

/* Field err_f_seq_vc4 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc4_POS                     4
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc4_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc4_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc4_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc4_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc4_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc4_CLEAR                   (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc4_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc4_RESET                   0x0

/* Field err_f_seq_vc3 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc3_POS                     3
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc3_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc3_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc3_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc3_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc3_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc3_CLEAR                   (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc3_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc3_RESET                   0x0

/* Field err_f_seq_vc2 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc2_POS                     2
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc2_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc2_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc2_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc2_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc2_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc2_CLEAR                   (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc2_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc2_RESET                   0x0

/* Field err_f_seq_vc1 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc1_POS                     1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc1_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc1_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc1_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc1_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc1_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc1_CLEAR                   (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc1_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc1_RESET                   0x0

/* Field err_f_seq_vc0 definitions */
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc0_POS                     0
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc0_WIDTH                   1
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc0_MASK                    (0x1 << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc0_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc0_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc0_POS)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc0_CLEAR                   (~LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc0_MASK)
#define LPS_CSI2_HOST_INT_ST_SEQ_FRAME_FATAL__err_f_seq_vc0_RESET                   0x0

/* Register INT_MSK_SEQ_FRAME_FATAL */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL_OFFSET                                0x294
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL_SIZE                                  32
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL_RESET                                 0x0

/* Fields for register INT_MSK_SEQ_FRAME_FATAL */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_31_POS                      31
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_31_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_31_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_31_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_31_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_31_RESET                    0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_30_POS                      30
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_30_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_30_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_30_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_30_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_30_RESET                    0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_29_POS                      29
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_29_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_29_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_29_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_29_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_29_RESET                    0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_28_POS                      28
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_28_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_28_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_28_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_28_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_28_RESET                    0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_27_POS                      27
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_27_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_27_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_27_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_27_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_27_RESET                    0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_26_POS                      26
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_26_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_26_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_26_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_26_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_26_RESET                    0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_25_POS                      25
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_25_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_25_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_25_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_25_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_25_RESET                    0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_24_POS                      24
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_24_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_24_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_24_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_24_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_24_RESET                    0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_23_POS                      23
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_23_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_23_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_23_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_23_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_23_RESET                    0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_22_POS                      22
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_22_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_22_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_22_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_22_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_22_RESET                    0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_21_POS                      21
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_21_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_21_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_21_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_21_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_21_RESET                    0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_20_POS                      20
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_20_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_20_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_20_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_20_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_20_RESET                    0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_19_POS                      19
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_19_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_19_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_19_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_19_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_19_RESET                    0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_18_POS                      18
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_18_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_18_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_18_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_18_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_18_RESET                    0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_17_POS                      17
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_17_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_17_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_17_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_17_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_17_RESET                    0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_16_POS                      16
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_16_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_16_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_16_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_16_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__reserved_16_RESET                    0x0

/* Field err_f_seq_vc15 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc15_POS                   15
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc15_WIDTH                 1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc15_MASK                  (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc15_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc15_SET(x)                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc15_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc15_CLEAR                 (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc15_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc15_RESET                 0x0

/* Field err_f_seq_vc14 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc14_POS                   14
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc14_WIDTH                 1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc14_MASK                  (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc14_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc14_SET(x)                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc14_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc14_CLEAR                 (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc14_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc14_RESET                 0x0

/* Field err_f_seq_vc13 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc13_POS                   13
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc13_WIDTH                 1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc13_MASK                  (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc13_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc13_SET(x)                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc13_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc13_CLEAR                 (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc13_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc13_RESET                 0x0

/* Field err_f_seq_vc12 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc12_POS                   12
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc12_WIDTH                 1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc12_MASK                  (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc12_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc12_SET(x)                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc12_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc12_CLEAR                 (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc12_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc12_RESET                 0x0

/* Field err_f_seq_vc11 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc11_POS                   11
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc11_WIDTH                 1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc11_MASK                  (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc11_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc11_SET(x)                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc11_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc11_CLEAR                 (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc11_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc11_RESET                 0x0

/* Field err_f_seq_vc10 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc10_POS                   10
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc10_WIDTH                 1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc10_MASK                  (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc10_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc10_SET(x)                (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc10_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc10_CLEAR                 (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc10_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc10_RESET                 0x0

/* Field err_f_seq_vc9 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc9_POS                    9
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc9_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc9_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc9_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc9_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc9_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc9_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc9_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc9_RESET                  0x0

/* Field err_f_seq_vc8 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc8_POS                    8
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc8_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc8_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc8_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc8_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc8_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc8_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc8_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc8_RESET                  0x0

/* Field err_f_seq_vc7 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc7_POS                    7
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc7_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc7_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc7_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc7_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc7_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc7_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc7_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc7_RESET                  0x0

/* Field err_f_seq_vc6 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc6_POS                    6
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc6_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc6_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc6_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc6_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc6_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc6_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc6_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc6_RESET                  0x0

/* Field err_f_seq_vc5 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc5_POS                    5
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc5_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc5_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc5_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc5_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc5_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc5_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc5_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc5_RESET                  0x0

/* Field err_f_seq_vc4 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc4_POS                    4
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc4_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc4_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc4_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc4_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc4_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc4_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc4_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc4_RESET                  0x0

/* Field err_f_seq_vc3 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc3_POS                    3
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc3_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc3_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc3_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc3_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc3_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc3_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc3_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc3_RESET                  0x0

/* Field err_f_seq_vc2 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc2_POS                    2
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc2_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc2_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc2_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc2_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc2_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc2_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc2_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc2_RESET                  0x0

/* Field err_f_seq_vc1 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc1_POS                    1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc1_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc1_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc1_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc1_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc1_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc1_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc1_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc1_RESET                  0x0

/* Field err_f_seq_vc0 definitions */
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc0_POS                    0
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc0_WIDTH                  1
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc0_MASK                   (0x1 << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc0_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc0_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc0_POS)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc0_CLEAR                  (~LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc0_MASK)
#define LPS_CSI2_HOST_INT_MSK_SEQ_FRAME_FATAL__err_f_seq_vc0_RESET                  0x0

/* Register INT_FORCE_SEQ_FRAME_FATAL */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL_OFFSET                              0x298
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL_SIZE                                32
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL_RESET                               0x0

/* Fields for register INT_FORCE_SEQ_FRAME_FATAL */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_31_POS                    31
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_31_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_31_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_31_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_31_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_31_RESET                  0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_30_POS                    30
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_30_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_30_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_30_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_30_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_30_RESET                  0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_29_POS                    29
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_29_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_29_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_29_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_29_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_29_RESET                  0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_28_POS                    28
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_28_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_28_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_28_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_28_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_28_RESET                  0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_27_POS                    27
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_27_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_27_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_27_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_27_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_27_RESET                  0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_26_POS                    26
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_26_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_26_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_26_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_26_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_26_RESET                  0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_25_POS                    25
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_25_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_25_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_25_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_25_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_25_RESET                  0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_24_POS                    24
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_24_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_24_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_24_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_24_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_24_RESET                  0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_23_POS                    23
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_23_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_23_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_23_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_23_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_23_RESET                  0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_22_POS                    22
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_22_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_22_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_22_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_22_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_22_RESET                  0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_21_POS                    21
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_21_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_21_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_21_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_21_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_21_RESET                  0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_20_POS                    20
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_20_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_20_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_20_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_20_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_20_RESET                  0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_19_POS                    19
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_19_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_19_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_19_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_19_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_19_RESET                  0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_18_POS                    18
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_18_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_18_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_18_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_18_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_18_RESET                  0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_17_POS                    17
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_17_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_17_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_17_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_17_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_17_RESET                  0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_16_POS                    16
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_16_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_16_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_16_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_16_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__reserved_16_RESET                  0x0

/* Field err_f_seq_vc15 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc15_POS                 15
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc15_WIDTH               1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc15_MASK                (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc15_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc15_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc15_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc15_CLEAR               (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc15_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc15_RESET               0x0

/* Field err_f_seq_vc14 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc14_POS                 14
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc14_WIDTH               1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc14_MASK                (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc14_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc14_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc14_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc14_CLEAR               (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc14_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc14_RESET               0x0

/* Field err_f_seq_vc13 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc13_POS                 13
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc13_WIDTH               1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc13_MASK                (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc13_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc13_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc13_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc13_CLEAR               (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc13_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc13_RESET               0x0

/* Field err_f_seq_vc12 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc12_POS                 12
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc12_WIDTH               1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc12_MASK                (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc12_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc12_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc12_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc12_CLEAR               (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc12_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc12_RESET               0x0

/* Field err_f_seq_vc11 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc11_POS                 11
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc11_WIDTH               1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc11_MASK                (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc11_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc11_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc11_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc11_CLEAR               (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc11_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc11_RESET               0x0

/* Field err_f_seq_vc10 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc10_POS                 10
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc10_WIDTH               1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc10_MASK                (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc10_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc10_SET(x)              (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc10_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc10_CLEAR               (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc10_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc10_RESET               0x0

/* Field err_f_seq_vc9 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc9_POS                  9
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc9_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc9_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc9_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc9_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc9_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc9_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc9_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc9_RESET                0x0

/* Field err_f_seq_vc8 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc8_POS                  8
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc8_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc8_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc8_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc8_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc8_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc8_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc8_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc8_RESET                0x0

/* Field err_f_seq_vc7 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc7_POS                  7
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc7_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc7_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc7_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc7_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc7_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc7_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc7_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc7_RESET                0x0

/* Field err_f_seq_vc6 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc6_POS                  6
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc6_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc6_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc6_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc6_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc6_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc6_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc6_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc6_RESET                0x0

/* Field err_f_seq_vc5 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc5_POS                  5
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc5_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc5_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc5_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc5_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc5_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc5_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc5_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc5_RESET                0x0

/* Field err_f_seq_vc4 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc4_POS                  4
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc4_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc4_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc4_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc4_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc4_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc4_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc4_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc4_RESET                0x0

/* Field err_f_seq_vc3 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc3_POS                  3
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc3_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc3_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc3_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc3_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc3_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc3_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc3_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc3_RESET                0x0

/* Field err_f_seq_vc2 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc2_POS                  2
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc2_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc2_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc2_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc2_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc2_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc2_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc2_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc2_RESET                0x0

/* Field err_f_seq_vc1 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc1_POS                  1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc1_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc1_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc1_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc1_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc1_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc1_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc1_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc1_RESET                0x0

/* Field err_f_seq_vc0 definitions */
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc0_POS                  0
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc0_WIDTH                1
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc0_MASK                 (0x1 << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc0_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc0_SET(x)               (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc0_POS)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc0_CLEAR                (~LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc0_MASK)
#define LPS_CSI2_HOST_INT_FORCE_SEQ_FRAME_FATAL__err_f_seq_vc0_RESET                0x0

/* Register INT_ST_CRC_FRAME_FATAL */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL_OFFSET                                 0x2a0
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL_SIZE                                   32
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL_RESET                                  0x0

/* Fields for register INT_ST_CRC_FRAME_FATAL */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_31_POS                       31
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_31_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_31_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_31_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_31_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_31_RESET                     0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_30_POS                       30
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_30_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_30_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_30_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_30_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_30_RESET                     0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_29_POS                       29
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_29_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_29_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_29_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_29_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_29_RESET                     0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_28_POS                       28
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_28_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_28_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_28_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_28_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_28_RESET                     0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_27_POS                       27
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_27_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_27_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_27_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_27_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_27_RESET                     0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_26_POS                       26
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_26_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_26_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_26_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_26_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_26_RESET                     0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_25_POS                       25
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_25_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_25_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_25_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_25_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_25_RESET                     0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_24_POS                       24
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_24_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_24_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_24_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_24_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_24_RESET                     0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_23_POS                       23
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_23_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_23_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_23_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_23_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_23_RESET                     0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_22_POS                       22
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_22_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_22_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_22_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_22_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_22_RESET                     0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_21_POS                       21
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_21_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_21_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_21_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_21_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_21_RESET                     0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_20_POS                       20
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_20_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_20_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_20_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_20_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_20_RESET                     0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_19_POS                       19
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_19_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_19_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_19_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_19_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_19_RESET                     0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_18_POS                       18
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_18_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_18_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_18_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_18_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_18_RESET                     0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_17_POS                       17
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_17_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_17_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_17_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_17_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_17_RESET                     0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_16_POS                       16
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_16_WIDTH                     1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_16_MASK                      (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_16_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_16_CLEAR                     (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__reserved_16_RESET                     0x0

/* Field err_frame_data_vc15 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc15_POS               15
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc15_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc15_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc15_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc15_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc15_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc15_CLEAR             (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc15_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc15_RESET             0x0

/* Field err_frame_data_vc14 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc14_POS               14
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc14_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc14_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc14_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc14_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc14_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc14_CLEAR             (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc14_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc14_RESET             0x0

/* Field err_frame_data_vc13 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc13_POS               13
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc13_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc13_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc13_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc13_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc13_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc13_CLEAR             (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc13_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc13_RESET             0x0

/* Field err_frame_data_vc12 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc12_POS               12
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc12_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc12_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc12_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc12_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc12_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc12_CLEAR             (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc12_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc12_RESET             0x0

/* Field err_frame_data_vc11 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc11_POS               11
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc11_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc11_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc11_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc11_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc11_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc11_CLEAR             (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc11_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc11_RESET             0x0

/* Field err_frame_data_vc10 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc10_POS               10
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc10_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc10_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc10_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc10_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc10_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc10_CLEAR             (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc10_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc10_RESET             0x0

/* Field err_frame_data_vc9 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc9_POS                9
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc9_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc9_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc9_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc9_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc9_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc9_CLEAR              (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc9_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc9_RESET              0x0

/* Field err_frame_data_vc8 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc8_POS                8
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc8_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc8_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc8_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc8_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc8_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc8_CLEAR              (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc8_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc8_RESET              0x0

/* Field err_frame_data_vc7 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc7_POS                7
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc7_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc7_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc7_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc7_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc7_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc7_CLEAR              (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc7_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc7_RESET              0x0

/* Field err_frame_data_vc6 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc6_POS                6
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc6_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc6_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc6_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc6_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc6_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc6_CLEAR              (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc6_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc6_RESET              0x0

/* Field err_frame_data_vc5 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc5_POS                5
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc5_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc5_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc5_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc5_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc5_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc5_CLEAR              (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc5_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc5_RESET              0x0

/* Field err_frame_data_vc4 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc4_POS                4
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc4_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc4_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc4_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc4_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc4_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc4_CLEAR              (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc4_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc4_RESET              0x0

/* Field err_frame_data_vc3 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc3_POS                3
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc3_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc3_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc3_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc3_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc3_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc3_CLEAR              (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc3_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc3_RESET              0x0

/* Field err_frame_data_vc2 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc2_POS                2
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc2_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc2_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc2_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc2_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc2_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc2_CLEAR              (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc2_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc2_RESET              0x0

/* Field err_frame_data_vc1 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc1_POS                1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc1_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc1_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc1_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc1_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc1_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc1_CLEAR              (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc1_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc1_RESET              0x0

/* Field err_frame_data_vc0 definitions */
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc0_POS                0
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc0_WIDTH              1
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc0_MASK               (0x1 << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc0_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc0_SET(x)             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc0_POS)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc0_CLEAR              (~LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc0_MASK)
#define LPS_CSI2_HOST_INT_ST_CRC_FRAME_FATAL__err_frame_data_vc0_RESET              0x0

/* Register INT_MSK_CRC_FRAME_FATAL */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL_OFFSET                                0x2a4
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL_SIZE                                  32
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL_RESET                                 0x0

/* Fields for register INT_MSK_CRC_FRAME_FATAL */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_31_POS                      31
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_31_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_31_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_31_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_31_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_31_RESET                    0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_30_POS                      30
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_30_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_30_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_30_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_30_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_30_RESET                    0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_29_POS                      29
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_29_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_29_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_29_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_29_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_29_RESET                    0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_28_POS                      28
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_28_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_28_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_28_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_28_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_28_RESET                    0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_27_POS                      27
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_27_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_27_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_27_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_27_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_27_RESET                    0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_26_POS                      26
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_26_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_26_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_26_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_26_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_26_RESET                    0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_25_POS                      25
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_25_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_25_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_25_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_25_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_25_RESET                    0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_24_POS                      24
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_24_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_24_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_24_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_24_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_24_RESET                    0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_23_POS                      23
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_23_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_23_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_23_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_23_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_23_RESET                    0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_22_POS                      22
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_22_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_22_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_22_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_22_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_22_RESET                    0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_21_POS                      21
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_21_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_21_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_21_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_21_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_21_RESET                    0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_20_POS                      20
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_20_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_20_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_20_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_20_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_20_RESET                    0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_19_POS                      19
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_19_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_19_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_19_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_19_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_19_RESET                    0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_18_POS                      18
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_18_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_18_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_18_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_18_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_18_RESET                    0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_17_POS                      17
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_17_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_17_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_17_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_17_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_17_RESET                    0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_16_POS                      16
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_16_WIDTH                    1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_16_MASK                     (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_16_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_16_CLEAR                    (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__reserved_16_RESET                    0x0

/* Field err_frame_data_vc15 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc15_POS              15
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc15_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc15_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc15_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc15_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc15_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc15_CLEAR            (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc15_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc15_RESET            0x0

/* Field err_frame_data_vc14 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc14_POS              14
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc14_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc14_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc14_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc14_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc14_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc14_CLEAR            (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc14_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc14_RESET            0x0

/* Field err_frame_data_vc13 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc13_POS              13
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc13_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc13_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc13_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc13_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc13_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc13_CLEAR            (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc13_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc13_RESET            0x0

/* Field err_frame_data_vc12 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc12_POS              12
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc12_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc12_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc12_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc12_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc12_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc12_CLEAR            (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc12_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc12_RESET            0x0

/* Field err_frame_data_vc11 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc11_POS              11
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc11_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc11_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc11_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc11_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc11_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc11_CLEAR            (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc11_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc11_RESET            0x0

/* Field err_frame_data_vc10 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc10_POS              10
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc10_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc10_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc10_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc10_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc10_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc10_CLEAR            (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc10_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc10_RESET            0x0

/* Field err_frame_data_vc9 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc9_POS               9
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc9_WIDTH             1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc9_MASK              (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc9_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc9_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc9_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc9_CLEAR             (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc9_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc9_RESET             0x0

/* Field err_frame_data_vc8 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc8_POS               8
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc8_WIDTH             1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc8_MASK              (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc8_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc8_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc8_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc8_CLEAR             (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc8_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc8_RESET             0x0

/* Field err_frame_data_vc7 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc7_POS               7
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc7_WIDTH             1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc7_MASK              (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc7_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc7_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc7_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc7_CLEAR             (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc7_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc7_RESET             0x0

/* Field err_frame_data_vc6 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc6_POS               6
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc6_WIDTH             1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc6_MASK              (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc6_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc6_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc6_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc6_CLEAR             (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc6_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc6_RESET             0x0

/* Field err_frame_data_vc5 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc5_POS               5
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc5_WIDTH             1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc5_MASK              (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc5_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc5_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc5_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc5_CLEAR             (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc5_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc5_RESET             0x0

/* Field err_frame_data_vc4 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc4_POS               4
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc4_WIDTH             1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc4_MASK              (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc4_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc4_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc4_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc4_CLEAR             (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc4_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc4_RESET             0x0

/* Field err_frame_data_vc3 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc3_POS               3
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc3_WIDTH             1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc3_MASK              (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc3_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc3_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc3_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc3_CLEAR             (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc3_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc3_RESET             0x0

/* Field err_frame_data_vc2 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc2_POS               2
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc2_WIDTH             1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc2_MASK              (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc2_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc2_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc2_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc2_CLEAR             (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc2_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc2_RESET             0x0

/* Field err_frame_data_vc1 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc1_POS               1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc1_WIDTH             1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc1_MASK              (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc1_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc1_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc1_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc1_CLEAR             (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc1_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc1_RESET             0x0

/* Field err_frame_data_vc0 definitions */
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc0_POS               0
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc0_WIDTH             1
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc0_MASK              (0x1 << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc0_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc0_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc0_POS)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc0_CLEAR             (~LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc0_MASK)
#define LPS_CSI2_HOST_INT_MSK_CRC_FRAME_FATAL__err_frame_data_vc0_RESET             0x0

/* Register INT_FORCE_CRC_FRAME_FATAL */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL_OFFSET                              0x2a8
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL_SIZE                                32
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL_RESET                               0x0

/* Fields for register INT_FORCE_CRC_FRAME_FATAL */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_31_POS                    31
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_31_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_31_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_31_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_31_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_31_RESET                  0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_30_POS                    30
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_30_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_30_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_30_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_30_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_30_RESET                  0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_29_POS                    29
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_29_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_29_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_29_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_29_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_29_RESET                  0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_28_POS                    28
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_28_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_28_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_28_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_28_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_28_RESET                  0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_27_POS                    27
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_27_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_27_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_27_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_27_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_27_RESET                  0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_26_POS                    26
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_26_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_26_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_26_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_26_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_26_RESET                  0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_25_POS                    25
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_25_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_25_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_25_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_25_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_25_RESET                  0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_24_POS                    24
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_24_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_24_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_24_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_24_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_24_RESET                  0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_23_POS                    23
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_23_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_23_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_23_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_23_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_23_RESET                  0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_22_POS                    22
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_22_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_22_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_22_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_22_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_22_RESET                  0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_21_POS                    21
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_21_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_21_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_21_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_21_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_21_RESET                  0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_20_POS                    20
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_20_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_20_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_20_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_20_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_20_RESET                  0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_19_POS                    19
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_19_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_19_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_19_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_19_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_19_RESET                  0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_18_POS                    18
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_18_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_18_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_18_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_18_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_18_RESET                  0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_17_POS                    17
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_17_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_17_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_17_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_17_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_17_RESET                  0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_16_POS                    16
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_16_WIDTH                  1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_16_MASK                   (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_16_SET(x)                 (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_16_CLEAR                  (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__reserved_16_RESET                  0x0

/* Field err_frame_data_vc15 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc15_POS            15
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc15_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc15_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc15_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc15_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc15_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc15_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc15_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc15_RESET          0x0

/* Field err_frame_data_vc14 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc14_POS            14
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc14_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc14_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc14_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc14_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc14_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc14_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc14_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc14_RESET          0x0

/* Field err_frame_data_vc13 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc13_POS            13
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc13_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc13_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc13_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc13_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc13_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc13_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc13_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc13_RESET          0x0

/* Field err_frame_data_vc12 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc12_POS            12
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc12_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc12_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc12_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc12_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc12_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc12_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc12_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc12_RESET          0x0

/* Field err_frame_data_vc11 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc11_POS            11
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc11_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc11_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc11_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc11_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc11_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc11_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc11_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc11_RESET          0x0

/* Field err_frame_data_vc10 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc10_POS            10
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc10_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc10_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc10_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc10_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc10_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc10_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc10_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc10_RESET          0x0

/* Field err_frame_data_vc9 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc9_POS             9
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc9_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc9_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc9_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc9_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc9_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc9_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc9_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc9_RESET           0x0

/* Field err_frame_data_vc8 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc8_POS             8
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc8_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc8_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc8_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc8_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc8_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc8_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc8_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc8_RESET           0x0

/* Field err_frame_data_vc7 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc7_POS             7
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc7_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc7_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc7_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc7_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc7_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc7_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc7_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc7_RESET           0x0

/* Field err_frame_data_vc6 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc6_POS             6
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc6_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc6_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc6_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc6_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc6_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc6_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc6_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc6_RESET           0x0

/* Field err_frame_data_vc5 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc5_POS             5
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc5_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc5_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc5_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc5_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc5_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc5_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc5_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc5_RESET           0x0

/* Field err_frame_data_vc4 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc4_POS             4
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc4_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc4_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc4_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc4_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc4_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc4_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc4_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc4_RESET           0x0

/* Field err_frame_data_vc3 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc3_POS             3
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc3_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc3_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc3_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc3_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc3_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc3_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc3_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc3_RESET           0x0

/* Field err_frame_data_vc2 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc2_POS             2
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc2_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc2_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc2_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc2_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc2_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc2_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc2_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc2_RESET           0x0

/* Field err_frame_data_vc1 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc1_POS             1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc1_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc1_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc1_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc1_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc1_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc1_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc1_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc1_RESET           0x0

/* Field err_frame_data_vc0 definitions */
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc0_POS             0
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc0_WIDTH           1
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc0_MASK            (0x1 << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc0_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc0_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc0_POS)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc0_CLEAR           (~LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc0_MASK)
#define LPS_CSI2_HOST_INT_FORCE_CRC_FRAME_FATAL__err_frame_data_vc0_RESET           0x0

/* Register INT_ST_PLD_CRC_FATAL */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL_OFFSET                                   0x2b0
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL_SIZE                                     32
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL_RESET                                    0x0

/* Fields for register INT_ST_PLD_CRC_FATAL */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_31_POS                         31
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_31_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_31_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_31_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_31_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_31_RESET                       0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_30_POS                         30
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_30_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_30_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_30_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_30_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_30_RESET                       0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_29_POS                         29
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_29_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_29_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_29_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_29_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_29_RESET                       0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_28_POS                         28
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_28_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_28_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_28_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_28_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_28_RESET                       0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_27_POS                         27
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_27_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_27_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_27_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_27_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_27_RESET                       0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_26_POS                         26
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_26_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_26_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_26_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_26_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_26_RESET                       0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_25_POS                         25
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_25_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_25_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_25_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_25_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_25_RESET                       0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_24_POS                         24
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_24_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_24_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_24_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_24_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_24_RESET                       0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_23_POS                         23
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_23_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_23_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_23_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_23_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_23_RESET                       0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_22_POS                         22
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_22_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_22_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_22_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_22_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_22_RESET                       0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_21_POS                         21
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_21_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_21_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_21_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_21_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_21_RESET                       0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_20_POS                         20
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_20_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_20_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_20_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_20_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_20_RESET                       0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_19_POS                         19
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_19_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_19_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_19_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_19_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_19_RESET                       0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_18_POS                         18
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_18_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_18_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_18_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_18_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_18_RESET                       0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_17_POS                         17
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_17_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_17_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_17_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_17_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_17_RESET                       0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_16_POS                         16
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_16_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_16_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_16_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_16_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__reserved_16_RESET                       0x0

/* Field err_crc_vc15 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc15_POS                        15
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc15_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc15_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc15_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc15_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc15_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc15_CLEAR                      (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc15_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc15_RESET                      0x0

/* Field err_crc_vc14 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc14_POS                        14
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc14_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc14_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc14_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc14_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc14_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc14_CLEAR                      (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc14_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc14_RESET                      0x0

/* Field err_crc_vc13 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc13_POS                        13
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc13_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc13_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc13_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc13_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc13_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc13_CLEAR                      (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc13_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc13_RESET                      0x0

/* Field err_crc_vc12 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc12_POS                        12
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc12_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc12_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc12_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc12_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc12_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc12_CLEAR                      (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc12_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc12_RESET                      0x0

/* Field err_crc_vc11 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc11_POS                        11
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc11_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc11_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc11_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc11_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc11_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc11_CLEAR                      (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc11_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc11_RESET                      0x0

/* Field err_crc_vc10 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc10_POS                        10
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc10_WIDTH                      1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc10_MASK                       (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc10_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc10_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc10_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc10_CLEAR                      (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc10_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc10_RESET                      0x0

/* Field err_crc_vc9 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc9_POS                         9
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc9_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc9_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc9_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc9_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc9_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc9_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc9_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc9_RESET                       0x0

/* Field err_crc_vc8 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc8_POS                         8
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc8_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc8_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc8_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc8_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc8_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc8_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc8_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc8_RESET                       0x0

/* Field err_crc_vc7 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc7_POS                         7
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc7_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc7_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc7_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc7_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc7_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc7_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc7_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc7_RESET                       0x0

/* Field err_crc_vc6 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc6_POS                         6
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc6_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc6_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc6_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc6_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc6_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc6_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc6_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc6_RESET                       0x0

/* Field err_crc_vc5 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc5_POS                         5
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc5_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc5_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc5_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc5_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc5_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc5_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc5_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc5_RESET                       0x0

/* Field err_crc_vc4 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc4_POS                         4
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc4_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc4_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc4_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc4_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc4_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc4_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc4_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc4_RESET                       0x0

/* Field err_crc_vc3 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc3_POS                         3
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc3_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc3_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc3_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc3_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc3_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc3_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc3_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc3_RESET                       0x0

/* Field err_crc_vc2 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc2_POS                         2
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc2_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc2_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc2_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc2_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc2_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc2_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc2_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc2_RESET                       0x0

/* Field err_crc_vc1 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc1_POS                         1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc1_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc1_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc1_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc1_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc1_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc1_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc1_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc1_RESET                       0x0

/* Field err_crc_vc0 definitions */
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc0_POS                         0
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc0_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc0_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc0_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc0_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc0_POS)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc0_CLEAR                       (~LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc0_MASK)
#define LPS_CSI2_HOST_INT_ST_PLD_CRC_FATAL__err_crc_vc0_RESET                       0x0

/* Register INT_MSK_PLD_CRC_FATAL */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL_OFFSET                                  0x2b4
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL_SIZE                                    32
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL_RESET                                   0x0

/* Fields for register INT_MSK_PLD_CRC_FATAL */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_31_POS                        31
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_31_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_31_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_31_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_31_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_31_RESET                      0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_30_POS                        30
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_30_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_30_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_30_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_30_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_30_RESET                      0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_29_POS                        29
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_29_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_29_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_29_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_29_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_29_RESET                      0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_28_POS                        28
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_28_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_28_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_28_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_28_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_28_RESET                      0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_27_POS                        27
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_27_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_27_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_27_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_27_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_27_RESET                      0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_26_POS                        26
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_26_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_26_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_26_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_26_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_26_RESET                      0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_25_POS                        25
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_25_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_25_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_25_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_25_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_25_RESET                      0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_24_POS                        24
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_24_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_24_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_24_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_24_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_24_RESET                      0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_23_POS                        23
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_23_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_23_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_23_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_23_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_23_RESET                      0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_22_POS                        22
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_22_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_22_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_22_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_22_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_22_RESET                      0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_21_POS                        21
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_21_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_21_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_21_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_21_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_21_RESET                      0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_20_POS                        20
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_20_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_20_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_20_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_20_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_20_RESET                      0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_19_POS                        19
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_19_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_19_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_19_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_19_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_19_RESET                      0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_18_POS                        18
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_18_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_18_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_18_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_18_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_18_RESET                      0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_17_POS                        17
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_17_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_17_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_17_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_17_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_17_RESET                      0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_16_POS                        16
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_16_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_16_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_16_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_16_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__reserved_16_RESET                      0x0

/* Field err_crc_vc15 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc15_POS                       15
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc15_WIDTH                     1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc15_MASK                      (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc15_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc15_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc15_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc15_CLEAR                     (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc15_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc15_RESET                     0x0

/* Field err_crc_vc14 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc14_POS                       14
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc14_WIDTH                     1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc14_MASK                      (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc14_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc14_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc14_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc14_CLEAR                     (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc14_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc14_RESET                     0x0

/* Field err_crc_vc13 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc13_POS                       13
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc13_WIDTH                     1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc13_MASK                      (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc13_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc13_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc13_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc13_CLEAR                     (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc13_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc13_RESET                     0x0

/* Field err_crc_vc12 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc12_POS                       12
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc12_WIDTH                     1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc12_MASK                      (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc12_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc12_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc12_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc12_CLEAR                     (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc12_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc12_RESET                     0x0

/* Field err_crc_vc11 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc11_POS                       11
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc11_WIDTH                     1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc11_MASK                      (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc11_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc11_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc11_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc11_CLEAR                     (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc11_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc11_RESET                     0x0

/* Field err_crc_vc10 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc10_POS                       10
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc10_WIDTH                     1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc10_MASK                      (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc10_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc10_SET(x)                    (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc10_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc10_CLEAR                     (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc10_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc10_RESET                     0x0

/* Field err_crc_vc9 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc9_POS                        9
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc9_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc9_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc9_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc9_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc9_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc9_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc9_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc9_RESET                      0x0

/* Field err_crc_vc8 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc8_POS                        8
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc8_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc8_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc8_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc8_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc8_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc8_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc8_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc8_RESET                      0x0

/* Field err_crc_vc7 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc7_POS                        7
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc7_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc7_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc7_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc7_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc7_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc7_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc7_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc7_RESET                      0x0

/* Field err_crc_vc6 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc6_POS                        6
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc6_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc6_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc6_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc6_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc6_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc6_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc6_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc6_RESET                      0x0

/* Field err_crc_vc5 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc5_POS                        5
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc5_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc5_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc5_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc5_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc5_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc5_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc5_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc5_RESET                      0x0

/* Field err_crc_vc4 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc4_POS                        4
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc4_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc4_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc4_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc4_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc4_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc4_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc4_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc4_RESET                      0x0

/* Field err_crc_vc3 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc3_POS                        3
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc3_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc3_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc3_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc3_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc3_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc3_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc3_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc3_RESET                      0x0

/* Field err_crc_vc2 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc2_POS                        2
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc2_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc2_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc2_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc2_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc2_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc2_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc2_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc2_RESET                      0x0

/* Field err_crc_vc1 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc1_POS                        1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc1_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc1_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc1_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc1_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc1_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc1_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc1_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc1_RESET                      0x0

/* Field err_crc_vc0 definitions */
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc0_POS                        0
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc0_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc0_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc0_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc0_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc0_POS)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc0_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc0_MASK)
#define LPS_CSI2_HOST_INT_MSK_PLD_CRC_FATAL__err_crc_vc0_RESET                      0x0

/* Register INT_FORCE_PLD_CRC_FATAL */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL_OFFSET                                0x2b8
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL_SIZE                                  32
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL_RESET                                 0x0

/* Fields for register INT_FORCE_PLD_CRC_FATAL */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_31_POS                      31
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_31_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_31_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_31_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_31_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_31_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_31_RESET                    0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_30_POS                      30
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_30_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_30_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_30_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_30_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_30_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_30_RESET                    0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_29_POS                      29
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_29_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_29_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_29_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_29_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_29_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_29_RESET                    0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_28_POS                      28
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_28_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_28_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_28_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_28_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_28_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_28_RESET                    0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_27_POS                      27
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_27_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_27_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_27_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_27_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_27_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_27_RESET                    0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_26_POS                      26
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_26_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_26_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_26_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_26_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_26_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_26_RESET                    0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_25_POS                      25
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_25_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_25_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_25_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_25_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_25_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_25_RESET                    0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_24_POS                      24
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_24_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_24_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_24_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_24_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_24_RESET                    0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_23_POS                      23
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_23_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_23_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_23_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_23_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_23_RESET                    0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_22_POS                      22
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_22_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_22_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_22_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_22_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_22_RESET                    0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_21_POS                      21
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_21_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_21_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_21_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_21_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_21_RESET                    0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_20_POS                      20
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_20_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_20_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_20_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_20_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_20_RESET                    0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_19_POS                      19
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_19_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_19_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_19_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_19_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_19_RESET                    0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_18_POS                      18
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_18_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_18_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_18_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_18_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_18_RESET                    0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_17_POS                      17
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_17_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_17_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_17_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_17_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_17_RESET                    0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_16_POS                      16
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_16_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_16_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_16_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_16_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__reserved_16_RESET                    0x0

/* Field err_crc_vc15 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc15_POS                     15
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc15_WIDTH                   1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc15_MASK                    (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc15_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc15_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc15_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc15_CLEAR                   (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc15_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc15_RESET                   0x0

/* Field err_crc_vc14 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc14_POS                     14
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc14_WIDTH                   1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc14_MASK                    (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc14_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc14_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc14_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc14_CLEAR                   (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc14_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc14_RESET                   0x0

/* Field err_crc_vc13 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc13_POS                     13
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc13_WIDTH                   1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc13_MASK                    (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc13_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc13_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc13_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc13_CLEAR                   (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc13_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc13_RESET                   0x0

/* Field err_crc_vc12 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc12_POS                     12
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc12_WIDTH                   1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc12_MASK                    (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc12_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc12_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc12_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc12_CLEAR                   (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc12_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc12_RESET                   0x0

/* Field err_crc_vc11 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc11_POS                     11
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc11_WIDTH                   1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc11_MASK                    (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc11_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc11_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc11_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc11_CLEAR                   (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc11_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc11_RESET                   0x0

/* Field err_crc_vc10 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc10_POS                     10
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc10_WIDTH                   1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc10_MASK                    (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc10_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc10_SET(x)                  (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc10_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc10_CLEAR                   (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc10_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc10_RESET                   0x0

/* Field err_crc_vc9 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc9_POS                      9
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc9_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc9_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc9_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc9_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc9_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc9_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc9_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc9_RESET                    0x0

/* Field err_crc_vc8 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc8_POS                      8
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc8_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc8_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc8_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc8_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc8_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc8_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc8_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc8_RESET                    0x0

/* Field err_crc_vc7 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc7_POS                      7
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc7_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc7_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc7_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc7_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc7_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc7_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc7_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc7_RESET                    0x0

/* Field err_crc_vc6 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc6_POS                      6
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc6_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc6_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc6_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc6_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc6_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc6_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc6_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc6_RESET                    0x0

/* Field err_crc_vc5 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc5_POS                      5
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc5_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc5_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc5_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc5_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc5_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc5_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc5_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc5_RESET                    0x0

/* Field err_crc_vc4 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc4_POS                      4
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc4_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc4_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc4_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc4_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc4_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc4_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc4_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc4_RESET                    0x0

/* Field err_crc_vc3 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc3_POS                      3
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc3_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc3_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc3_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc3_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc3_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc3_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc3_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc3_RESET                    0x0

/* Field err_crc_vc2 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc2_POS                      2
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc2_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc2_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc2_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc2_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc2_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc2_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc2_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc2_RESET                    0x0

/* Field err_crc_vc1 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc1_POS                      1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc1_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc1_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc1_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc1_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc1_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc1_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc1_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc1_RESET                    0x0

/* Field err_crc_vc0 definitions */
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc0_POS                      0
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc0_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc0_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc0_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc0_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc0_POS)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc0_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc0_MASK)
#define LPS_CSI2_HOST_INT_FORCE_PLD_CRC_FATAL__err_crc_vc0_RESET                    0x0

/* Register INT_ST_DATA_ID */
#define LPS_CSI2_HOST_INT_ST_DATA_ID_OFFSET                                         0x2c0
#define LPS_CSI2_HOST_INT_ST_DATA_ID_SIZE                                           32
#define LPS_CSI2_HOST_INT_ST_DATA_ID_RESET                                          0x0

/* Fields for register INT_ST_DATA_ID */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_31_POS                               31
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_31_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_31_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_31_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_31_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_31_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_31_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_31_RESET                             0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_30_POS                               30
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_30_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_30_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_30_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_30_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_30_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_30_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_30_RESET                             0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_29_POS                               29
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_29_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_29_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_29_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_29_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_29_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_29_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_29_RESET                             0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_28_POS                               28
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_28_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_28_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_28_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_28_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_28_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_28_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_28_RESET                             0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_27_POS                               27
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_27_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_27_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_27_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_27_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_27_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_27_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_27_RESET                             0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_26_POS                               26
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_26_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_26_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_26_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_26_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_26_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_26_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_26_RESET                             0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_25_POS                               25
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_25_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_25_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_25_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_25_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_25_RESET                             0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_24_POS                               24
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_24_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_24_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_24_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_24_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_24_RESET                             0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_23_POS                               23
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_23_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_23_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_23_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_23_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_23_RESET                             0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_22_POS                               22
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_22_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_22_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_22_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_22_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_22_RESET                             0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_21_POS                               21
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_21_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_21_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_21_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_21_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_21_RESET                             0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_20_POS                               20
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_20_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_20_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_20_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_20_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_20_RESET                             0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_19_POS                               19
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_19_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_19_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_19_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_19_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_19_RESET                             0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_18_POS                               18
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_18_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_18_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_18_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_18_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_18_RESET                             0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_17_POS                               17
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_17_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_17_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_17_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_17_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_17_RESET                             0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_16_POS                               16
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_16_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_16_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_16_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_16_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__reserved_16_RESET                             0x0

/* Field err_id_vc15 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc15_POS                               15
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc15_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc15_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc15_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc15_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc15_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc15_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc15_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc15_RESET                             0x0

/* Field err_id_vc14 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc14_POS                               14
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc14_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc14_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc14_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc14_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc14_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc14_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc14_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc14_RESET                             0x0

/* Field err_id_vc13 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc13_POS                               13
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc13_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc13_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc13_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc13_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc13_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc13_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc13_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc13_RESET                             0x0

/* Field err_id_vc12 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc12_POS                               12
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc12_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc12_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc12_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc12_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc12_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc12_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc12_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc12_RESET                             0x0

/* Field err_id_vc11 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc11_POS                               11
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc11_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc11_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc11_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc11_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc11_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc11_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc11_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc11_RESET                             0x0

/* Field err_id_vc10 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc10_POS                               10
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc10_WIDTH                             1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc10_MASK                              (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc10_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc10_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc10_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc10_CLEAR                             (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc10_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc10_RESET                             0x0

/* Field err_id_vc9 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc9_POS                                9
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc9_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc9_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc9_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc9_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc9_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc9_CLEAR                              (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc9_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc9_RESET                              0x0

/* Field err_id_vc8 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc8_POS                                8
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc8_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc8_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc8_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc8_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc8_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc8_CLEAR                              (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc8_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc8_RESET                              0x0

/* Field err_id_vc7 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc7_POS                                7
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc7_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc7_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc7_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc7_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc7_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc7_CLEAR                              (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc7_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc7_RESET                              0x0

/* Field err_id_vc6 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc6_POS                                6
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc6_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc6_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc6_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc6_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc6_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc6_CLEAR                              (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc6_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc6_RESET                              0x0

/* Field err_id_vc5 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc5_POS                                5
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc5_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc5_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc5_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc5_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc5_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc5_CLEAR                              (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc5_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc5_RESET                              0x0

/* Field err_id_vc4 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc4_POS                                4
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc4_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc4_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc4_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc4_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc4_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc4_CLEAR                              (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc4_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc4_RESET                              0x0

/* Field err_id_vc3 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc3_POS                                3
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc3_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc3_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc3_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc3_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc3_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc3_CLEAR                              (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc3_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc3_RESET                              0x0

/* Field err_id_vc2 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc2_POS                                2
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc2_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc2_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc2_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc2_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc2_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc2_CLEAR                              (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc2_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc2_RESET                              0x0

/* Field err_id_vc1 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc1_POS                                1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc1_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc1_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc1_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc1_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc1_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc1_CLEAR                              (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc1_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc1_RESET                              0x0

/* Field err_id_vc0 definitions */
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc0_POS                                0
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc0_WIDTH                              1
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc0_MASK                               (0x1 << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc0_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc0_SET(x)                             (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc0_POS)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc0_CLEAR                              (~LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc0_MASK)
#define LPS_CSI2_HOST_INT_ST_DATA_ID__err_id_vc0_RESET                              0x0

/* Register INT_MSK_DATA_ID */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID_OFFSET                                        0x2c4
#define LPS_CSI2_HOST_INT_MSK_DATA_ID_SIZE                                          32
#define LPS_CSI2_HOST_INT_MSK_DATA_ID_RESET                                         0x0

/* Fields for register INT_MSK_DATA_ID */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_31_POS                              31
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_31_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_31_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_31_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_31_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_31_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_31_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_31_RESET                            0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_30_POS                              30
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_30_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_30_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_30_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_30_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_30_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_30_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_30_RESET                            0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_29_POS                              29
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_29_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_29_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_29_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_29_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_29_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_29_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_29_RESET                            0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_28_POS                              28
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_28_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_28_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_28_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_28_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_28_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_28_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_28_RESET                            0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_27_POS                              27
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_27_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_27_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_27_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_27_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_27_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_27_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_27_RESET                            0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_26_POS                              26
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_26_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_26_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_26_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_26_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_26_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_26_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_26_RESET                            0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_25_POS                              25
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_25_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_25_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_25_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_25_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_25_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_25_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_25_RESET                            0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_24_POS                              24
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_24_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_24_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_24_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_24_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_24_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_24_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_24_RESET                            0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_23_POS                              23
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_23_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_23_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_23_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_23_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_23_RESET                            0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_22_POS                              22
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_22_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_22_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_22_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_22_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_22_RESET                            0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_21_POS                              21
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_21_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_21_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_21_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_21_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_21_RESET                            0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_20_POS                              20
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_20_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_20_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_20_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_20_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_20_RESET                            0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_19_POS                              19
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_19_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_19_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_19_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_19_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_19_RESET                            0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_18_POS                              18
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_18_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_18_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_18_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_18_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_18_RESET                            0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_17_POS                              17
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_17_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_17_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_17_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_17_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_17_RESET                            0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_16_POS                              16
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_16_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_16_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_16_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_16_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__reserved_16_RESET                            0x0

/* Field err_id_vc15 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc15_POS                              15
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc15_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc15_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc15_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc15_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc15_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc15_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc15_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc15_RESET                            0x0

/* Field err_id_vc14 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc14_POS                              14
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc14_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc14_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc14_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc14_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc14_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc14_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc14_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc14_RESET                            0x0

/* Field err_id_vc13 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc13_POS                              13
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc13_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc13_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc13_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc13_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc13_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc13_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc13_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc13_RESET                            0x0

/* Field err_id_vc12 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc12_POS                              12
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc12_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc12_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc12_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc12_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc12_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc12_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc12_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc12_RESET                            0x0

/* Field err_id_vc11 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc11_POS                              11
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc11_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc11_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc11_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc11_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc11_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc11_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc11_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc11_RESET                            0x0

/* Field err_id_vc10 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc10_POS                              10
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc10_WIDTH                            1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc10_MASK                             (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc10_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc10_SET(x)                           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc10_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc10_CLEAR                            (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc10_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc10_RESET                            0x0

/* Field err_id_vc9 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc9_POS                               9
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc9_WIDTH                             1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc9_MASK                              (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc9_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc9_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc9_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc9_CLEAR                             (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc9_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc9_RESET                             0x0

/* Field err_id_vc8 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc8_POS                               8
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc8_WIDTH                             1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc8_MASK                              (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc8_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc8_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc8_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc8_CLEAR                             (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc8_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc8_RESET                             0x0

/* Field err_id_vc7 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc7_POS                               7
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc7_WIDTH                             1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc7_MASK                              (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc7_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc7_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc7_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc7_CLEAR                             (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc7_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc7_RESET                             0x0

/* Field err_id_vc6 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc6_POS                               6
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc6_WIDTH                             1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc6_MASK                              (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc6_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc6_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc6_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc6_CLEAR                             (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc6_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc6_RESET                             0x0

/* Field err_id_vc5 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc5_POS                               5
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc5_WIDTH                             1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc5_MASK                              (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc5_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc5_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc5_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc5_CLEAR                             (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc5_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc5_RESET                             0x0

/* Field err_id_vc4 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc4_POS                               4
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc4_WIDTH                             1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc4_MASK                              (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc4_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc4_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc4_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc4_CLEAR                             (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc4_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc4_RESET                             0x0

/* Field err_id_vc3 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc3_POS                               3
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc3_WIDTH                             1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc3_MASK                              (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc3_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc3_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc3_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc3_CLEAR                             (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc3_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc3_RESET                             0x0

/* Field err_id_vc2 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc2_POS                               2
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc2_WIDTH                             1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc2_MASK                              (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc2_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc2_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc2_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc2_CLEAR                             (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc2_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc2_RESET                             0x0

/* Field err_id_vc1 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc1_POS                               1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc1_WIDTH                             1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc1_MASK                              (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc1_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc1_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc1_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc1_CLEAR                             (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc1_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc1_RESET                             0x0

/* Field err_id_vc0 definitions */
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc0_POS                               0
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc0_WIDTH                             1
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc0_MASK                              (0x1 << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc0_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc0_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc0_POS)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc0_CLEAR                             (~LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc0_MASK)
#define LPS_CSI2_HOST_INT_MSK_DATA_ID__err_id_vc0_RESET                             0x0

/* Register INT_FORCE_DATA_ID */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID_OFFSET                                      0x2c8
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID_SIZE                                        32
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID_RESET                                       0x0

/* Fields for register INT_FORCE_DATA_ID */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_31_POS                            31
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_31_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_31_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_31_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_31_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_31_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_31_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_31_RESET                          0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_30_POS                            30
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_30_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_30_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_30_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_30_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_30_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_30_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_30_RESET                          0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_29_POS                            29
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_29_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_29_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_29_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_29_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_29_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_29_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_29_RESET                          0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_28_POS                            28
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_28_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_28_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_28_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_28_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_28_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_28_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_28_RESET                          0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_27_POS                            27
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_27_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_27_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_27_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_27_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_27_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_27_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_27_RESET                          0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_26_POS                            26
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_26_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_26_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_26_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_26_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_26_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_26_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_26_RESET                          0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_25_POS                            25
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_25_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_25_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_25_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_25_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_25_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_25_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_25_RESET                          0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_24_POS                            24
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_24_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_24_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_24_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_24_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_24_RESET                          0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_23_POS                            23
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_23_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_23_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_23_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_23_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_23_RESET                          0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_22_POS                            22
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_22_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_22_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_22_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_22_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_22_RESET                          0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_21_POS                            21
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_21_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_21_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_21_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_21_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_21_RESET                          0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_20_POS                            20
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_20_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_20_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_20_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_20_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_20_RESET                          0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_19_POS                            19
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_19_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_19_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_19_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_19_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_19_RESET                          0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_18_POS                            18
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_18_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_18_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_18_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_18_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_18_RESET                          0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_17_POS                            17
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_17_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_17_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_17_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_17_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_17_RESET                          0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_16_POS                            16
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_16_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_16_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_16_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_16_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__reserved_16_RESET                          0x0

/* Field err_id_vc15 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc15_POS                            15
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc15_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc15_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc15_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc15_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc15_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc15_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc15_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc15_RESET                          0x0

/* Field err_id_vc14 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc14_POS                            14
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc14_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc14_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc14_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc14_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc14_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc14_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc14_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc14_RESET                          0x0

/* Field err_id_vc13 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc13_POS                            13
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc13_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc13_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc13_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc13_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc13_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc13_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc13_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc13_RESET                          0x0

/* Field err_id_vc12 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc12_POS                            12
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc12_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc12_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc12_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc12_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc12_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc12_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc12_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc12_RESET                          0x0

/* Field err_id_vc11 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc11_POS                            11
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc11_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc11_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc11_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc11_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc11_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc11_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc11_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc11_RESET                          0x0

/* Field err_id_vc10 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc10_POS                            10
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc10_WIDTH                          1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc10_MASK                           (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc10_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc10_SET(x)                         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc10_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc10_CLEAR                          (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc10_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc10_RESET                          0x0

/* Field err_id_vc9 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc9_POS                             9
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc9_WIDTH                           1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc9_MASK                            (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc9_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc9_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc9_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc9_CLEAR                           (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc9_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc9_RESET                           0x0

/* Field err_id_vc8 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc8_POS                             8
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc8_WIDTH                           1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc8_MASK                            (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc8_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc8_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc8_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc8_CLEAR                           (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc8_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc8_RESET                           0x0

/* Field err_id_vc7 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc7_POS                             7
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc7_WIDTH                           1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc7_MASK                            (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc7_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc7_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc7_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc7_CLEAR                           (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc7_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc7_RESET                           0x0

/* Field err_id_vc6 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc6_POS                             6
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc6_WIDTH                           1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc6_MASK                            (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc6_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc6_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc6_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc6_CLEAR                           (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc6_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc6_RESET                           0x0

/* Field err_id_vc5 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc5_POS                             5
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc5_WIDTH                           1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc5_MASK                            (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc5_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc5_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc5_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc5_CLEAR                           (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc5_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc5_RESET                           0x0

/* Field err_id_vc4 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc4_POS                             4
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc4_WIDTH                           1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc4_MASK                            (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc4_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc4_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc4_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc4_CLEAR                           (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc4_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc4_RESET                           0x0

/* Field err_id_vc3 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc3_POS                             3
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc3_WIDTH                           1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc3_MASK                            (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc3_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc3_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc3_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc3_CLEAR                           (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc3_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc3_RESET                           0x0

/* Field err_id_vc2 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc2_POS                             2
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc2_WIDTH                           1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc2_MASK                            (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc2_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc2_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc2_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc2_CLEAR                           (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc2_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc2_RESET                           0x0

/* Field err_id_vc1 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc1_POS                             1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc1_WIDTH                           1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc1_MASK                            (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc1_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc1_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc1_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc1_CLEAR                           (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc1_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc1_RESET                           0x0

/* Field err_id_vc0 definitions */
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc0_POS                             0
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc0_WIDTH                           1
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc0_MASK                            (0x1 << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc0_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc0_SET(x)                          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc0_POS)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc0_CLEAR                           (~LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc0_MASK)
#define LPS_CSI2_HOST_INT_FORCE_DATA_ID__err_id_vc0_RESET                           0x0

/* Register INT_ST_ECC_CORRECTED */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED_OFFSET                                   0x2d0
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED_SIZE                                     32
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED_RESET                                    0x0

/* Fields for register INT_ST_ECC_CORRECTED */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_31_POS                         31
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_31_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_31_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_31_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_31_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_31_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_31_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_31_RESET                       0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_30_POS                         30
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_30_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_30_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_30_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_30_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_30_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_30_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_30_RESET                       0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_29_POS                         29
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_29_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_29_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_29_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_29_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_29_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_29_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_29_RESET                       0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_28_POS                         28
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_28_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_28_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_28_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_28_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_28_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_28_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_28_RESET                       0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_27_POS                         27
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_27_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_27_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_27_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_27_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_27_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_27_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_27_RESET                       0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_26_POS                         26
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_26_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_26_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_26_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_26_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_26_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_26_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_26_RESET                       0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_25_POS                         25
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_25_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_25_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_25_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_25_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_25_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_25_RESET                       0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_24_POS                         24
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_24_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_24_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_24_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_24_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_24_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_24_RESET                       0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_23_POS                         23
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_23_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_23_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_23_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_23_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_23_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_23_RESET                       0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_22_POS                         22
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_22_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_22_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_22_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_22_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_22_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_22_RESET                       0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_21_POS                         21
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_21_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_21_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_21_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_21_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_21_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_21_RESET                       0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_20_POS                         20
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_20_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_20_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_20_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_20_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_20_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_20_RESET                       0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_19_POS                         19
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_19_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_19_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_19_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_19_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_19_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_19_RESET                       0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_18_POS                         18
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_18_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_18_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_18_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_18_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_18_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_18_RESET                       0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_17_POS                         17
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_17_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_17_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_17_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_17_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_17_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_17_RESET                       0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_16_POS                         16
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_16_WIDTH                       1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_16_MASK                        (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_16_SET(x)                      (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_16_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_16_CLEAR                       (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__reserved_16_RESET                       0x0

/* Field err_ecc_corrected_vc15 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc15_POS              15
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc15_WIDTH            1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc15_MASK             (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc15_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc15_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc15_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc15_CLEAR            (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc15_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc15_RESET            0x0

/* Field err_ecc_corrected_vc14 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc14_POS              14
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc14_WIDTH            1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc14_MASK             (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc14_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc14_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc14_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc14_CLEAR            (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc14_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc14_RESET            0x0

/* Field err_ecc_corrected_vc13 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc13_POS              13
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc13_WIDTH            1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc13_MASK             (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc13_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc13_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc13_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc13_CLEAR            (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc13_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc13_RESET            0x0

/* Field err_ecc_corrected_vc12 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc12_POS              12
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc12_WIDTH            1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc12_MASK             (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc12_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc12_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc12_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc12_CLEAR            (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc12_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc12_RESET            0x0

/* Field err_ecc_corrected_vc11 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc11_POS              11
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc11_WIDTH            1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc11_MASK             (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc11_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc11_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc11_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc11_CLEAR            (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc11_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc11_RESET            0x0

/* Field err_ecc_corrected_vc10 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc10_POS              10
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc10_WIDTH            1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc10_MASK             (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc10_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc10_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc10_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc10_CLEAR            (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc10_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc10_RESET            0x0

/* Field err_ecc_corrected_vc9 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc9_POS               9
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc9_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc9_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc9_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc9_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc9_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc9_CLEAR             (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc9_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc9_RESET             0x0

/* Field err_ecc_corrected_vc8 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc8_POS               8
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc8_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc8_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc8_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc8_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc8_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc8_CLEAR             (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc8_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc8_RESET             0x0

/* Field err_ecc_corrected_vc7 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc7_POS               7
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc7_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc7_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc7_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc7_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc7_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc7_CLEAR             (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc7_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc7_RESET             0x0

/* Field err_ecc_corrected_vc6 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc6_POS               6
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc6_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc6_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc6_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc6_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc6_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc6_CLEAR             (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc6_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc6_RESET             0x0

/* Field err_ecc_corrected_vc5 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc5_POS               5
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc5_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc5_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc5_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc5_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc5_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc5_CLEAR             (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc5_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc5_RESET             0x0

/* Field err_ecc_corrected_vc4 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc4_POS               4
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc4_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc4_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc4_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc4_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc4_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc4_CLEAR             (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc4_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc4_RESET             0x0

/* Field err_ecc_corrected_vc3 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc3_POS               3
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc3_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc3_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc3_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc3_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc3_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc3_CLEAR             (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc3_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc3_RESET             0x0

/* Field err_ecc_corrected_vc2 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc2_POS               2
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc2_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc2_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc2_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc2_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc2_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc2_CLEAR             (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc2_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc2_RESET             0x0

/* Field err_ecc_corrected_vc1 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc1_POS               1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc1_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc1_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc1_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc1_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc1_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc1_CLEAR             (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc1_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc1_RESET             0x0

/* Field err_ecc_corrected_vc0 definitions */
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc0_POS               0
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc0_WIDTH             1
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc0_MASK              (0x1 << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc0_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc0_SET(x)            (((x) & 0x1 ) << LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc0_POS)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc0_CLEAR             (~LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc0_MASK)
#define LPS_CSI2_HOST_INT_ST_ECC_CORRECTED__err_ecc_corrected_vc0_RESET             0x0

/* Register INT_MSK_ECC_CORRECTED */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED_OFFSET                                  0x2d4
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED_SIZE                                    32
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED_RESET                                   0x0

/* Fields for register INT_MSK_ECC_CORRECTED */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_31_POS                        31
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_31_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_31_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_31_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_31_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_31_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_31_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_31_RESET                      0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_30_POS                        30
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_30_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_30_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_30_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_30_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_30_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_30_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_30_RESET                      0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_29_POS                        29
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_29_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_29_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_29_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_29_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_29_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_29_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_29_RESET                      0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_28_POS                        28
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_28_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_28_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_28_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_28_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_28_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_28_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_28_RESET                      0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_27_POS                        27
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_27_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_27_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_27_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_27_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_27_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_27_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_27_RESET                      0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_26_POS                        26
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_26_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_26_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_26_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_26_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_26_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_26_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_26_RESET                      0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_25_POS                        25
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_25_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_25_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_25_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_25_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_25_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_25_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_25_RESET                      0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_24_POS                        24
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_24_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_24_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_24_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_24_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_24_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_24_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_24_RESET                      0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_23_POS                        23
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_23_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_23_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_23_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_23_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_23_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_23_RESET                      0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_22_POS                        22
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_22_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_22_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_22_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_22_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_22_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_22_RESET                      0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_21_POS                        21
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_21_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_21_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_21_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_21_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_21_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_21_RESET                      0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_20_POS                        20
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_20_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_20_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_20_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_20_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_20_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_20_RESET                      0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_19_POS                        19
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_19_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_19_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_19_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_19_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_19_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_19_RESET                      0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_18_POS                        18
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_18_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_18_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_18_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_18_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_18_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_18_RESET                      0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_17_POS                        17
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_17_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_17_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_17_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_17_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_17_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_17_RESET                      0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_16_POS                        16
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_16_WIDTH                      1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_16_MASK                       (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_16_SET(x)                     (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_16_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_16_CLEAR                      (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__reserved_16_RESET                      0x0

/* Field err_ecc_corrected_vc15 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc15_POS             15
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc15_WIDTH           1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc15_MASK            (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc15_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc15_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc15_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc15_CLEAR           (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc15_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc15_RESET           0x0

/* Field err_ecc_corrected_vc14 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc14_POS             14
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc14_WIDTH           1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc14_MASK            (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc14_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc14_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc14_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc14_CLEAR           (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc14_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc14_RESET           0x0

/* Field err_ecc_corrected_vc13 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc13_POS             13
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc13_WIDTH           1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc13_MASK            (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc13_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc13_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc13_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc13_CLEAR           (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc13_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc13_RESET           0x0

/* Field err_ecc_corrected_vc12 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc12_POS             12
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc12_WIDTH           1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc12_MASK            (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc12_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc12_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc12_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc12_CLEAR           (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc12_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc12_RESET           0x0

/* Field err_ecc_corrected_vc11 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc11_POS             11
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc11_WIDTH           1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc11_MASK            (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc11_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc11_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc11_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc11_CLEAR           (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc11_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc11_RESET           0x0

/* Field err_ecc_corrected_vc10 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc10_POS             10
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc10_WIDTH           1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc10_MASK            (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc10_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc10_SET(x)          (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc10_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc10_CLEAR           (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc10_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc10_RESET           0x0

/* Field err_ecc_corrected_vc9 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc9_POS              9
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc9_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc9_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc9_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc9_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc9_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc9_CLEAR            (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc9_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc9_RESET            0x0

/* Field err_ecc_corrected_vc8 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc8_POS              8
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc8_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc8_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc8_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc8_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc8_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc8_CLEAR            (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc8_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc8_RESET            0x0

/* Field err_ecc_corrected_vc7 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc7_POS              7
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc7_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc7_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc7_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc7_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc7_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc7_CLEAR            (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc7_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc7_RESET            0x0

/* Field err_ecc_corrected_vc6 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc6_POS              6
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc6_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc6_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc6_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc6_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc6_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc6_CLEAR            (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc6_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc6_RESET            0x0

/* Field err_ecc_corrected_vc5 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc5_POS              5
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc5_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc5_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc5_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc5_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc5_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc5_CLEAR            (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc5_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc5_RESET            0x0

/* Field err_ecc_corrected_vc4 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc4_POS              4
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc4_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc4_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc4_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc4_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc4_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc4_CLEAR            (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc4_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc4_RESET            0x0

/* Field err_ecc_corrected_vc3 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc3_POS              3
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc3_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc3_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc3_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc3_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc3_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc3_CLEAR            (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc3_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc3_RESET            0x0

/* Field err_ecc_corrected_vc2 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc2_POS              2
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc2_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc2_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc2_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc2_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc2_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc2_CLEAR            (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc2_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc2_RESET            0x0

/* Field err_ecc_corrected_vc1 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc1_POS              1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc1_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc1_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc1_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc1_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc1_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc1_CLEAR            (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc1_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc1_RESET            0x0

/* Field err_ecc_corrected_vc0 definitions */
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc0_POS              0
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc0_WIDTH            1
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc0_MASK             (0x1 << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc0_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc0_SET(x)           (((x) & 0x1 ) << LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc0_POS)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc0_CLEAR            (~LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc0_MASK)
#define LPS_CSI2_HOST_INT_MSK_ECC_CORRECTED__err_ecc_corrected_vc0_RESET            0x0

/* Register INT_FORCE_ECC_CORRECTED */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED_OFFSET                                0x2d8
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED_SIZE                                  32
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED_RESET                                 0x0

/* Fields for register INT_FORCE_ECC_CORRECTED */

/* Field reserved_31 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_31_POS                      31
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_31_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_31_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_31_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_31_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_31_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_31_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_31_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_31_RESET                    0x0

/* Field reserved_30 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_30_POS                      30
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_30_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_30_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_30_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_30_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_30_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_30_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_30_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_30_RESET                    0x0

/* Field reserved_29 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_29_POS                      29
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_29_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_29_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_29_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_29_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_29_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_29_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_29_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_29_RESET                    0x0

/* Field reserved_28 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_28_POS                      28
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_28_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_28_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_28_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_28_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_28_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_28_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_28_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_28_RESET                    0x0

/* Field reserved_27 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_27_POS                      27
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_27_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_27_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_27_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_27_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_27_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_27_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_27_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_27_RESET                    0x0

/* Field reserved_26 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_26_POS                      26
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_26_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_26_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_26_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_26_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_26_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_26_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_26_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_26_RESET                    0x0

/* Field reserved_25 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_25_POS                      25
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_25_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_25_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_25_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_25_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_25_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_25_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_25_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_25_RESET                    0x0

/* Field reserved_24 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_24_POS                      24
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_24_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_24_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_24_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_24_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_24_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_24_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_24_RESET                    0x0

/* Field reserved_23 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_23_POS                      23
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_23_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_23_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_23_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_23_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_23_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_23_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_23_RESET                    0x0

/* Field reserved_22 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_22_POS                      22
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_22_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_22_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_22_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_22_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_22_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_22_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_22_RESET                    0x0

/* Field reserved_21 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_21_POS                      21
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_21_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_21_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_21_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_21_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_21_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_21_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_21_RESET                    0x0

/* Field reserved_20 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_20_POS                      20
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_20_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_20_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_20_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_20_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_20_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_20_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_20_RESET                    0x0

/* Field reserved_19 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_19_POS                      19
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_19_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_19_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_19_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_19_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_19_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_19_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_19_RESET                    0x0

/* Field reserved_18 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_18_POS                      18
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_18_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_18_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_18_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_18_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_18_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_18_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_18_RESET                    0x0

/* Field reserved_17 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_17_POS                      17
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_17_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_17_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_17_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_17_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_17_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_17_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_17_RESET                    0x0

/* Field reserved_16 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_16_POS                      16
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_16_WIDTH                    1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_16_MASK                     (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_16_SET(x)                   (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_16_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_16_CLEAR                    (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_16_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__reserved_16_RESET                    0x0

/* Field err_ecc_corrected_vc15 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc15_POS           15
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc15_WIDTH         1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc15_MASK          (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc15_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc15_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc15_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc15_CLEAR         (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc15_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc15_RESET         0x0

/* Field err_ecc_corrected_vc14 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc14_POS           14
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc14_WIDTH         1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc14_MASK          (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc14_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc14_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc14_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc14_CLEAR         (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc14_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc14_RESET         0x0

/* Field err_ecc_corrected_vc13 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc13_POS           13
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc13_WIDTH         1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc13_MASK          (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc13_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc13_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc13_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc13_CLEAR         (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc13_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc13_RESET         0x0

/* Field err_ecc_corrected_vc12 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc12_POS           12
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc12_WIDTH         1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc12_MASK          (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc12_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc12_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc12_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc12_CLEAR         (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc12_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc12_RESET         0x0

/* Field err_ecc_corrected_vc11 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc11_POS           11
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc11_WIDTH         1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc11_MASK          (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc11_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc11_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc11_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc11_CLEAR         (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc11_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc11_RESET         0x0

/* Field err_ecc_corrected_vc10 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc10_POS           10
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc10_WIDTH         1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc10_MASK          (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc10_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc10_SET(x)        (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc10_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc10_CLEAR         (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc10_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc10_RESET         0x0

/* Field err_ecc_corrected_vc9 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc9_POS            9
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc9_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc9_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc9_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc9_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc9_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc9_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc9_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc9_RESET          0x0

/* Field err_ecc_corrected_vc8 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc8_POS            8
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc8_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc8_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc8_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc8_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc8_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc8_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc8_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc8_RESET          0x0

/* Field err_ecc_corrected_vc7 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc7_POS            7
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc7_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc7_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc7_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc7_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc7_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc7_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc7_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc7_RESET          0x0

/* Field err_ecc_corrected_vc6 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc6_POS            6
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc6_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc6_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc6_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc6_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc6_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc6_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc6_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc6_RESET          0x0

/* Field err_ecc_corrected_vc5 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc5_POS            5
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc5_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc5_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc5_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc5_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc5_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc5_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc5_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc5_RESET          0x0

/* Field err_ecc_corrected_vc4 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc4_POS            4
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc4_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc4_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc4_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc4_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc4_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc4_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc4_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc4_RESET          0x0

/* Field err_ecc_corrected_vc3 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc3_POS            3
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc3_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc3_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc3_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc3_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc3_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc3_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc3_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc3_RESET          0x0

/* Field err_ecc_corrected_vc2 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc2_POS            2
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc2_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc2_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc2_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc2_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc2_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc2_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc2_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc2_RESET          0x0

/* Field err_ecc_corrected_vc1 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc1_POS            1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc1_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc1_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc1_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc1_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc1_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc1_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc1_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc1_RESET          0x0

/* Field err_ecc_corrected_vc0 definitions */
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc0_POS            0
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc0_WIDTH          1
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc0_MASK           (0x1 << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc0_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc0_SET(x)         (((x) & 0x1 ) << LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc0_POS)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc0_CLEAR          (~LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc0_MASK)
#define LPS_CSI2_HOST_INT_FORCE_ECC_CORRECTED__err_ecc_corrected_vc0_RESET          0x0

/* Register SCRAMBLING */
#define LPS_CSI2_HOST_SCRAMBLING_OFFSET                                             0x300
#define LPS_CSI2_HOST_SCRAMBLING_SIZE                                               32
#define LPS_CSI2_HOST_SCRAMBLING_RESET                                              0x0

/* Fields for register SCRAMBLING */

/* Field reserved_31_1 definitions */
#define LPS_CSI2_HOST_SCRAMBLING__reserved_31_1_POS                                 1
#define LPS_CSI2_HOST_SCRAMBLING__reserved_31_1_WIDTH                               31
#define LPS_CSI2_HOST_SCRAMBLING__reserved_31_1_MASK                                (0x7fffffff << LPS_CSI2_HOST_SCRAMBLING__reserved_31_1_POS)
#define LPS_CSI2_HOST_SCRAMBLING__reserved_31_1_SET(x)                              (((x) & 0x7fffffff ) << LPS_CSI2_HOST_SCRAMBLING__reserved_31_1_POS)
#define LPS_CSI2_HOST_SCRAMBLING__reserved_31_1_CLEAR                               (~LPS_CSI2_HOST_SCRAMBLING__reserved_31_1_MASK)
#define LPS_CSI2_HOST_SCRAMBLING__reserved_31_1_RESET                               0x0

/* Field scramble_enable definitions */
#define LPS_CSI2_HOST_SCRAMBLING__scramble_enable_POS                               0
#define LPS_CSI2_HOST_SCRAMBLING__scramble_enable_WIDTH                             1
#define LPS_CSI2_HOST_SCRAMBLING__scramble_enable_MASK                              (0x1 << LPS_CSI2_HOST_SCRAMBLING__scramble_enable_POS)
#define LPS_CSI2_HOST_SCRAMBLING__scramble_enable_SET(x)                            (((x) & 0x1 ) << LPS_CSI2_HOST_SCRAMBLING__scramble_enable_POS)
#define LPS_CSI2_HOST_SCRAMBLING__scramble_enable_CLEAR                             (~LPS_CSI2_HOST_SCRAMBLING__scramble_enable_MASK)
#define LPS_CSI2_HOST_SCRAMBLING__scramble_enable_RESET                             0x0

/* Register SCRAMBLING_SEED1 */
#define LPS_CSI2_HOST_SCRAMBLING_SEED1_OFFSET                                       0x304
#define LPS_CSI2_HOST_SCRAMBLING_SEED1_SIZE                                         32
#define LPS_CSI2_HOST_SCRAMBLING_SEED1_RESET                                        0x1008

/* Fields for register SCRAMBLING_SEED1 */

/* Field reserved_31_16 definitions */
#define LPS_CSI2_HOST_SCRAMBLING_SEED1__reserved_31_16_POS                          16
#define LPS_CSI2_HOST_SCRAMBLING_SEED1__reserved_31_16_WIDTH                        16
#define LPS_CSI2_HOST_SCRAMBLING_SEED1__reserved_31_16_MASK                         (0xffff << LPS_CSI2_HOST_SCRAMBLING_SEED1__reserved_31_16_POS)
#define LPS_CSI2_HOST_SCRAMBLING_SEED1__reserved_31_16_SET(x)                       (((x) & 0xffff ) << LPS_CSI2_HOST_SCRAMBLING_SEED1__reserved_31_16_POS)
#define LPS_CSI2_HOST_SCRAMBLING_SEED1__reserved_31_16_CLEAR                        (~LPS_CSI2_HOST_SCRAMBLING_SEED1__reserved_31_16_MASK)
#define LPS_CSI2_HOST_SCRAMBLING_SEED1__reserved_31_16_RESET                        0x0

/* Field scramble_seed_lane1 definitions */
#define LPS_CSI2_HOST_SCRAMBLING_SEED1__scramble_seed_lane1_POS                     0
#define LPS_CSI2_HOST_SCRAMBLING_SEED1__scramble_seed_lane1_WIDTH                   16
#define LPS_CSI2_HOST_SCRAMBLING_SEED1__scramble_seed_lane1_MASK                    (0xffff << LPS_CSI2_HOST_SCRAMBLING_SEED1__scramble_seed_lane1_POS)
#define LPS_CSI2_HOST_SCRAMBLING_SEED1__scramble_seed_lane1_SET(x)                  (((x) & 0xffff ) << LPS_CSI2_HOST_SCRAMBLING_SEED1__scramble_seed_lane1_POS)
#define LPS_CSI2_HOST_SCRAMBLING_SEED1__scramble_seed_lane1_CLEAR                   (~LPS_CSI2_HOST_SCRAMBLING_SEED1__scramble_seed_lane1_MASK)
#define LPS_CSI2_HOST_SCRAMBLING_SEED1__scramble_seed_lane1_RESET                   0x1008

/* Register SCRAMBLING_SEED2 */
#define LPS_CSI2_HOST_SCRAMBLING_SEED2_OFFSET                                       0x308
#define LPS_CSI2_HOST_SCRAMBLING_SEED2_SIZE                                         32
#define LPS_CSI2_HOST_SCRAMBLING_SEED2_RESET                                        0x1188

/* Fields for register SCRAMBLING_SEED2 */

/* Field reserved_31_16 definitions */
#define LPS_CSI2_HOST_SCRAMBLING_SEED2__reserved_31_16_POS                          16
#define LPS_CSI2_HOST_SCRAMBLING_SEED2__reserved_31_16_WIDTH                        16
#define LPS_CSI2_HOST_SCRAMBLING_SEED2__reserved_31_16_MASK                         (0xffff << LPS_CSI2_HOST_SCRAMBLING_SEED2__reserved_31_16_POS)
#define LPS_CSI2_HOST_SCRAMBLING_SEED2__reserved_31_16_SET(x)                       (((x) & 0xffff ) << LPS_CSI2_HOST_SCRAMBLING_SEED2__reserved_31_16_POS)
#define LPS_CSI2_HOST_SCRAMBLING_SEED2__reserved_31_16_CLEAR                        (~LPS_CSI2_HOST_SCRAMBLING_SEED2__reserved_31_16_MASK)
#define LPS_CSI2_HOST_SCRAMBLING_SEED2__reserved_31_16_RESET                        0x0

/* Field scramble_seed_lane2 definitions */
#define LPS_CSI2_HOST_SCRAMBLING_SEED2__scramble_seed_lane2_POS                     0
#define LPS_CSI2_HOST_SCRAMBLING_SEED2__scramble_seed_lane2_WIDTH                   16
#define LPS_CSI2_HOST_SCRAMBLING_SEED2__scramble_seed_lane2_MASK                    (0xffff << LPS_CSI2_HOST_SCRAMBLING_SEED2__scramble_seed_lane2_POS)
#define LPS_CSI2_HOST_SCRAMBLING_SEED2__scramble_seed_lane2_SET(x)                  (((x) & 0xffff ) << LPS_CSI2_HOST_SCRAMBLING_SEED2__scramble_seed_lane2_POS)
#define LPS_CSI2_HOST_SCRAMBLING_SEED2__scramble_seed_lane2_CLEAR                   (~LPS_CSI2_HOST_SCRAMBLING_SEED2__scramble_seed_lane2_MASK)
#define LPS_CSI2_HOST_SCRAMBLING_SEED2__scramble_seed_lane2_RESET                   0x1188


#ifdef __cplusplus
}
#endif

#endif // _LPS_CSI2_HOST_REGISTERS_H_
