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

#ifndef _CSI2_DEV_PHY_REGISTERS_H_
#define _CSI2_DEV_PHY_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define CSI2_DEV_PHY_S_BASE_ADDRESS                                                 MEMMAP_CSI2_DEV_BASE_ADDRESS
#define CSI2_DEV_PHY_S_END_ADDRESS                                                  MEMMAP_CSI2_DEV_END_ADDRESS

#define CSI2_DEV_PHY_NS_BASE_ADDRESS                                                MEMMAP_CSI2_DEV_NS_BASE_ADDRESS
#define CSI2_DEV_PHY_NS_END_ADDRESS                                                 MEMMAP_CSI2_DEV_NS_END_ADDRESS

#define CSI2_DEV_PHY_BASE_ADDRESS                                                   CSI2_DEV_PHY_S_BASE_ADDRESS
#define CSI2_DEV_PHY_END_ADDRESS                                                    CSI2_DEV_PHY_S_END_ADDRESS

/* Register PHY_RSTZ */
#define CSI2_DEV_PHY_RSTZ_OFFSET                                                    0x300
#define CSI2_DEV_PHY_RSTZ_SIZE                                                      32
#define CSI2_DEV_PHY_RSTZ_RESET                                                     0x0

/* Fields for register PHY_RSTZ */

/* Field reserved_31_5 definitions */
#define CSI2_DEV_PHY_RSTZ__reserved_31_5_POS                                        5
#define CSI2_DEV_PHY_RSTZ__reserved_31_5_WIDTH                                      27
#define CSI2_DEV_PHY_RSTZ__reserved_31_5_MASK                                       (0x7ffffff << CSI2_DEV_PHY_RSTZ__reserved_31_5_POS)
#define CSI2_DEV_PHY_RSTZ__reserved_31_5_SET(x)                                     (((x) & 0x7ffffff ) << CSI2_DEV_PHY_RSTZ__reserved_31_5_POS)
#define CSI2_DEV_PHY_RSTZ__reserved_31_5_CLEAR                                      (~CSI2_DEV_PHY_RSTZ__reserved_31_5_MASK)
#define CSI2_DEV_PHY_RSTZ__reserved_31_5_RESET                                      0x0

/* Field phy_forcetxstopmode definitions */
#define CSI2_DEV_PHY_RSTZ__phy_forcetxstopmode_POS                                  4
#define CSI2_DEV_PHY_RSTZ__phy_forcetxstopmode_WIDTH                                1
#define CSI2_DEV_PHY_RSTZ__phy_forcetxstopmode_MASK                                 (0x1 << CSI2_DEV_PHY_RSTZ__phy_forcetxstopmode_POS)
#define CSI2_DEV_PHY_RSTZ__phy_forcetxstopmode_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_PHY_RSTZ__phy_forcetxstopmode_POS)
#define CSI2_DEV_PHY_RSTZ__phy_forcetxstopmode_CLEAR                                (~CSI2_DEV_PHY_RSTZ__phy_forcetxstopmode_MASK)
#define CSI2_DEV_PHY_RSTZ__phy_forcetxstopmode_RESET                                0x0

/* Field phy_forcepll definitions */
#define CSI2_DEV_PHY_RSTZ__phy_forcepll_POS                                         3
#define CSI2_DEV_PHY_RSTZ__phy_forcepll_WIDTH                                       1
#define CSI2_DEV_PHY_RSTZ__phy_forcepll_MASK                                        (0x1 << CSI2_DEV_PHY_RSTZ__phy_forcepll_POS)
#define CSI2_DEV_PHY_RSTZ__phy_forcepll_SET(x)                                      (((x) & 0x1 ) << CSI2_DEV_PHY_RSTZ__phy_forcepll_POS)
#define CSI2_DEV_PHY_RSTZ__phy_forcepll_CLEAR                                       (~CSI2_DEV_PHY_RSTZ__phy_forcepll_MASK)
#define CSI2_DEV_PHY_RSTZ__phy_forcepll_RESET                                       0x0

/* Field phy_enableclk definitions */
#define CSI2_DEV_PHY_RSTZ__phy_enableclk_POS                                        2
#define CSI2_DEV_PHY_RSTZ__phy_enableclk_WIDTH                                      1
#define CSI2_DEV_PHY_RSTZ__phy_enableclk_MASK                                       (0x1 << CSI2_DEV_PHY_RSTZ__phy_enableclk_POS)
#define CSI2_DEV_PHY_RSTZ__phy_enableclk_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_PHY_RSTZ__phy_enableclk_POS)
#define CSI2_DEV_PHY_RSTZ__phy_enableclk_CLEAR                                      (~CSI2_DEV_PHY_RSTZ__phy_enableclk_MASK)
#define CSI2_DEV_PHY_RSTZ__phy_enableclk_RESET                                      0x0

/* Field phy_rstz definitions */
#define CSI2_DEV_PHY_RSTZ__phy_rstz_POS                                             1
#define CSI2_DEV_PHY_RSTZ__phy_rstz_WIDTH                                           1
#define CSI2_DEV_PHY_RSTZ__phy_rstz_MASK                                            (0x1 << CSI2_DEV_PHY_RSTZ__phy_rstz_POS)
#define CSI2_DEV_PHY_RSTZ__phy_rstz_SET(x)                                          (((x) & 0x1 ) << CSI2_DEV_PHY_RSTZ__phy_rstz_POS)
#define CSI2_DEV_PHY_RSTZ__phy_rstz_CLEAR                                           (~CSI2_DEV_PHY_RSTZ__phy_rstz_MASK)
#define CSI2_DEV_PHY_RSTZ__phy_rstz_RESET                                           0x0

/* Field phy_shutdownz definitions */
#define CSI2_DEV_PHY_RSTZ__phy_shutdownz_POS                                        0
#define CSI2_DEV_PHY_RSTZ__phy_shutdownz_WIDTH                                      1
#define CSI2_DEV_PHY_RSTZ__phy_shutdownz_MASK                                       (0x1 << CSI2_DEV_PHY_RSTZ__phy_shutdownz_POS)
#define CSI2_DEV_PHY_RSTZ__phy_shutdownz_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_PHY_RSTZ__phy_shutdownz_POS)
#define CSI2_DEV_PHY_RSTZ__phy_shutdownz_CLEAR                                      (~CSI2_DEV_PHY_RSTZ__phy_shutdownz_MASK)
#define CSI2_DEV_PHY_RSTZ__phy_shutdownz_RESET                                      0x0

/* Register PHY_IF_CFG */
#define CSI2_DEV_PHY_IF_CFG_OFFSET                                                  0x304
#define CSI2_DEV_PHY_IF_CFG_SIZE                                                    32
#define CSI2_DEV_PHY_IF_CFG_RESET                                                   0x1

/* Fields for register PHY_IF_CFG */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_PHY_IF_CFG__reserved_31_16_POS                                     16
#define CSI2_DEV_PHY_IF_CFG__reserved_31_16_WIDTH                                   16
#define CSI2_DEV_PHY_IF_CFG__reserved_31_16_MASK                                    (0xffff << CSI2_DEV_PHY_IF_CFG__reserved_31_16_POS)
#define CSI2_DEV_PHY_IF_CFG__reserved_31_16_SET(x)                                  (((x) & 0xffff ) << CSI2_DEV_PHY_IF_CFG__reserved_31_16_POS)
#define CSI2_DEV_PHY_IF_CFG__reserved_31_16_CLEAR                                   (~CSI2_DEV_PHY_IF_CFG__reserved_31_16_MASK)
#define CSI2_DEV_PHY_IF_CFG__reserved_31_16_RESET                                   0x0

/* Field phy_stop_wait_time definitions */
#define CSI2_DEV_PHY_IF_CFG__phy_stop_wait_time_POS                                 8
#define CSI2_DEV_PHY_IF_CFG__phy_stop_wait_time_WIDTH                               8
#define CSI2_DEV_PHY_IF_CFG__phy_stop_wait_time_MASK                                (0xff << CSI2_DEV_PHY_IF_CFG__phy_stop_wait_time_POS)
#define CSI2_DEV_PHY_IF_CFG__phy_stop_wait_time_SET(x)                              (((x) & 0xff ) << CSI2_DEV_PHY_IF_CFG__phy_stop_wait_time_POS)
#define CSI2_DEV_PHY_IF_CFG__phy_stop_wait_time_CLEAR                               (~CSI2_DEV_PHY_IF_CFG__phy_stop_wait_time_MASK)
#define CSI2_DEV_PHY_IF_CFG__phy_stop_wait_time_RESET                               0x0

/* Field reserved_7_5 definitions */
#define CSI2_DEV_PHY_IF_CFG__reserved_7_5_POS                                       5
#define CSI2_DEV_PHY_IF_CFG__reserved_7_5_WIDTH                                     3
#define CSI2_DEV_PHY_IF_CFG__reserved_7_5_MASK                                      (0x7 << CSI2_DEV_PHY_IF_CFG__reserved_7_5_POS)
#define CSI2_DEV_PHY_IF_CFG__reserved_7_5_SET(x)                                    (((x) & 0x7 ) << CSI2_DEV_PHY_IF_CFG__reserved_7_5_POS)
#define CSI2_DEV_PHY_IF_CFG__reserved_7_5_CLEAR                                     (~CSI2_DEV_PHY_IF_CFG__reserved_7_5_MASK)
#define CSI2_DEV_PHY_IF_CFG__reserved_7_5_RESET                                     0x0

/* Field reserved_4 definitions */
#define CSI2_DEV_PHY_IF_CFG__reserved_4_POS                                         4
#define CSI2_DEV_PHY_IF_CFG__reserved_4_WIDTH                                       1
#define CSI2_DEV_PHY_IF_CFG__reserved_4_MASK                                        (0x1 << CSI2_DEV_PHY_IF_CFG__reserved_4_POS)
#define CSI2_DEV_PHY_IF_CFG__reserved_4_SET(x)                                      (((x) & 0x1 ) << CSI2_DEV_PHY_IF_CFG__reserved_4_POS)
#define CSI2_DEV_PHY_IF_CFG__reserved_4_CLEAR                                       (~CSI2_DEV_PHY_IF_CFG__reserved_4_MASK)
#define CSI2_DEV_PHY_IF_CFG__reserved_4_RESET                                       0x0

/* Field reserved_3 definitions */
#define CSI2_DEV_PHY_IF_CFG__reserved_3_POS                                         3
#define CSI2_DEV_PHY_IF_CFG__reserved_3_WIDTH                                       1
#define CSI2_DEV_PHY_IF_CFG__reserved_3_MASK                                        (0x1 << CSI2_DEV_PHY_IF_CFG__reserved_3_POS)
#define CSI2_DEV_PHY_IF_CFG__reserved_3_SET(x)                                      (((x) & 0x1 ) << CSI2_DEV_PHY_IF_CFG__reserved_3_POS)
#define CSI2_DEV_PHY_IF_CFG__reserved_3_CLEAR                                       (~CSI2_DEV_PHY_IF_CFG__reserved_3_MASK)
#define CSI2_DEV_PHY_IF_CFG__reserved_3_RESET                                       0x0

/* Field lane_en_num definitions */
#define CSI2_DEV_PHY_IF_CFG__lane_en_num_POS                                        0
#define CSI2_DEV_PHY_IF_CFG__lane_en_num_WIDTH                                      3
#define CSI2_DEV_PHY_IF_CFG__lane_en_num_MASK                                       (0x7 << CSI2_DEV_PHY_IF_CFG__lane_en_num_POS)
#define CSI2_DEV_PHY_IF_CFG__lane_en_num_SET(x)                                     (((x) & 0x7 ) << CSI2_DEV_PHY_IF_CFG__lane_en_num_POS)
#define CSI2_DEV_PHY_IF_CFG__lane_en_num_CLEAR                                      (~CSI2_DEV_PHY_IF_CFG__lane_en_num_MASK)
#define CSI2_DEV_PHY_IF_CFG__lane_en_num_RESET                                      0x1

/* Register LPCLK_CTRL */
#define CSI2_DEV_LPCLK_CTRL_OFFSET                                                  0x308
#define CSI2_DEV_LPCLK_CTRL_SIZE                                                    32
#define CSI2_DEV_LPCLK_CTRL_RESET                                                   0x0

/* Fields for register LPCLK_CTRL */

/* Field reserved_31_1 definitions */
#define CSI2_DEV_LPCLK_CTRL__reserved_31_1_POS                                      1
#define CSI2_DEV_LPCLK_CTRL__reserved_31_1_WIDTH                                    31
#define CSI2_DEV_LPCLK_CTRL__reserved_31_1_MASK                                     (0x7fffffff << CSI2_DEV_LPCLK_CTRL__reserved_31_1_POS)
#define CSI2_DEV_LPCLK_CTRL__reserved_31_1_SET(x)                                   (((x) & 0x7fffffff ) << CSI2_DEV_LPCLK_CTRL__reserved_31_1_POS)
#define CSI2_DEV_LPCLK_CTRL__reserved_31_1_CLEAR                                    (~CSI2_DEV_LPCLK_CTRL__reserved_31_1_MASK)
#define CSI2_DEV_LPCLK_CTRL__reserved_31_1_RESET                                    0x0

/* Field phy_txreqclkhs_con definitions */
#define CSI2_DEV_LPCLK_CTRL__phy_txreqclkhs_con_POS                                 0
#define CSI2_DEV_LPCLK_CTRL__phy_txreqclkhs_con_WIDTH                               1
#define CSI2_DEV_LPCLK_CTRL__phy_txreqclkhs_con_MASK                                (0x1 << CSI2_DEV_LPCLK_CTRL__phy_txreqclkhs_con_POS)
#define CSI2_DEV_LPCLK_CTRL__phy_txreqclkhs_con_SET(x)                              (((x) & 0x1 ) << CSI2_DEV_LPCLK_CTRL__phy_txreqclkhs_con_POS)
#define CSI2_DEV_LPCLK_CTRL__phy_txreqclkhs_con_CLEAR                               (~CSI2_DEV_LPCLK_CTRL__phy_txreqclkhs_con_MASK)
#define CSI2_DEV_LPCLK_CTRL__phy_txreqclkhs_con_RESET                               0x0

/* Register PHY_ULPS_CTRL */
#define CSI2_DEV_PHY_ULPS_CTRL_OFFSET                                               0x30c
#define CSI2_DEV_PHY_ULPS_CTRL_SIZE                                                 32
#define CSI2_DEV_PHY_ULPS_CTRL_RESET                                                0x0

/* Fields for register PHY_ULPS_CTRL */

/* Field reserved_31_4 definitions */
#define CSI2_DEV_PHY_ULPS_CTRL__reserved_31_4_POS                                   4
#define CSI2_DEV_PHY_ULPS_CTRL__reserved_31_4_WIDTH                                 28
#define CSI2_DEV_PHY_ULPS_CTRL__reserved_31_4_MASK                                  (0xfffffff << CSI2_DEV_PHY_ULPS_CTRL__reserved_31_4_POS)
#define CSI2_DEV_PHY_ULPS_CTRL__reserved_31_4_SET(x)                                (((x) & 0xfffffff ) << CSI2_DEV_PHY_ULPS_CTRL__reserved_31_4_POS)
#define CSI2_DEV_PHY_ULPS_CTRL__reserved_31_4_CLEAR                                 (~CSI2_DEV_PHY_ULPS_CTRL__reserved_31_4_MASK)
#define CSI2_DEV_PHY_ULPS_CTRL__reserved_31_4_RESET                                 0x0

/* Field phy_txexitulpslan definitions */
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpslan_POS                               3
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpslan_WIDTH                             1
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpslan_MASK                              (0x1 << CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpslan_POS)
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpslan_SET(x)                            (((x) & 0x1 ) << CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpslan_POS)
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpslan_CLEAR                             (~CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpslan_MASK)
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpslan_RESET                             0x0

/* Field phy_txrequlpslan definitions */
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpslan_POS                                2
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpslan_WIDTH                              1
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpslan_MASK                               (0x1 << CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpslan_POS)
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpslan_SET(x)                             (((x) & 0x1 ) << CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpslan_POS)
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpslan_CLEAR                              (~CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpslan_MASK)
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpslan_RESET                              0x0

/* Field phy_txexitulpsclk definitions */
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpsclk_POS                               1
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpsclk_WIDTH                             1
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpsclk_MASK                              (0x1 << CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpsclk_POS)
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpsclk_SET(x)                            (((x) & 0x1 ) << CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpsclk_POS)
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpsclk_CLEAR                             (~CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpsclk_MASK)
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txexitulpsclk_RESET                             0x0

/* Field phy_txrequlpsclk definitions */
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpsclk_POS                                0
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpsclk_WIDTH                              1
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpsclk_MASK                               (0x1 << CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpsclk_POS)
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpsclk_SET(x)                             (((x) & 0x1 ) << CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpsclk_POS)
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpsclk_CLEAR                              (~CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpsclk_MASK)
#define CSI2_DEV_PHY_ULPS_CTRL__phy_txrequlpsclk_RESET                              0x0

/* Register CLKMGR_CFG */
#define CSI2_DEV_CLKMGR_CFG_OFFSET                                                  0x310
#define CSI2_DEV_CLKMGR_CFG_SIZE                                                    32
#define CSI2_DEV_CLKMGR_CFG_RESET                                                   0x0

/* Fields for register CLKMGR_CFG */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_CLKMGR_CFG__reserved_31_16_POS                                     16
#define CSI2_DEV_CLKMGR_CFG__reserved_31_16_WIDTH                                   16
#define CSI2_DEV_CLKMGR_CFG__reserved_31_16_MASK                                    (0xffff << CSI2_DEV_CLKMGR_CFG__reserved_31_16_POS)
#define CSI2_DEV_CLKMGR_CFG__reserved_31_16_SET(x)                                  (((x) & 0xffff ) << CSI2_DEV_CLKMGR_CFG__reserved_31_16_POS)
#define CSI2_DEV_CLKMGR_CFG__reserved_31_16_CLEAR                                   (~CSI2_DEV_CLKMGR_CFG__reserved_31_16_MASK)
#define CSI2_DEV_CLKMGR_CFG__reserved_31_16_RESET                                   0x0

/* Field to_clk_division definitions */
#define CSI2_DEV_CLKMGR_CFG__to_clk_division_POS                                    8
#define CSI2_DEV_CLKMGR_CFG__to_clk_division_WIDTH                                  8
#define CSI2_DEV_CLKMGR_CFG__to_clk_division_MASK                                   (0xff << CSI2_DEV_CLKMGR_CFG__to_clk_division_POS)
#define CSI2_DEV_CLKMGR_CFG__to_clk_division_SET(x)                                 (((x) & 0xff ) << CSI2_DEV_CLKMGR_CFG__to_clk_division_POS)
#define CSI2_DEV_CLKMGR_CFG__to_clk_division_CLEAR                                  (~CSI2_DEV_CLKMGR_CFG__to_clk_division_MASK)
#define CSI2_DEV_CLKMGR_CFG__to_clk_division_RESET                                  0x0

/* Field tx_esc_clk_division definitions */
#define CSI2_DEV_CLKMGR_CFG__tx_esc_clk_division_POS                                0
#define CSI2_DEV_CLKMGR_CFG__tx_esc_clk_division_WIDTH                              8
#define CSI2_DEV_CLKMGR_CFG__tx_esc_clk_division_MASK                               (0xff << CSI2_DEV_CLKMGR_CFG__tx_esc_clk_division_POS)
#define CSI2_DEV_CLKMGR_CFG__tx_esc_clk_division_SET(x)                             (((x) & 0xff ) << CSI2_DEV_CLKMGR_CFG__tx_esc_clk_division_POS)
#define CSI2_DEV_CLKMGR_CFG__tx_esc_clk_division_CLEAR                              (~CSI2_DEV_CLKMGR_CFG__tx_esc_clk_division_MASK)
#define CSI2_DEV_CLKMGR_CFG__tx_esc_clk_division_RESET                              0x0

/* Register PHY_CAL */
#define CSI2_DEV_PHY_CAL_OFFSET                                                     0x314
#define CSI2_DEV_PHY_CAL_SIZE                                                       32
#define CSI2_DEV_PHY_CAL_RESET                                                      0x0

/* Fields for register PHY_CAL */

/* Field reserved_31_3 definitions */
#define CSI2_DEV_PHY_CAL__reserved_31_3_POS                                         3
#define CSI2_DEV_PHY_CAL__reserved_31_3_WIDTH                                       29
#define CSI2_DEV_PHY_CAL__reserved_31_3_MASK                                        (0x1fffffff << CSI2_DEV_PHY_CAL__reserved_31_3_POS)
#define CSI2_DEV_PHY_CAL__reserved_31_3_SET(x)                                      (((x) & 0x1fffffff ) << CSI2_DEV_PHY_CAL__reserved_31_3_POS)
#define CSI2_DEV_PHY_CAL__reserved_31_3_CLEAR                                       (~CSI2_DEV_PHY_CAL__reserved_31_3_MASK)
#define CSI2_DEV_PHY_CAL__reserved_31_3_RESET                                       0x0

/* Field phy_eq_level_hs definitions */
#define CSI2_DEV_PHY_CAL__phy_eq_level_hs_POS                                       2
#define CSI2_DEV_PHY_CAL__phy_eq_level_hs_WIDTH                                     1
#define CSI2_DEV_PHY_CAL__phy_eq_level_hs_MASK                                      (0x1 << CSI2_DEV_PHY_CAL__phy_eq_level_hs_POS)
#define CSI2_DEV_PHY_CAL__phy_eq_level_hs_SET(x)                                    (((x) & 0x1 ) << CSI2_DEV_PHY_CAL__phy_eq_level_hs_POS)
#define CSI2_DEV_PHY_CAL__phy_eq_level_hs_CLEAR                                     (~CSI2_DEV_PHY_CAL__phy_eq_level_hs_MASK)
#define CSI2_DEV_PHY_CAL__phy_eq_level_hs_RESET                                     0x0

/* Field phy_eq_active_hs definitions */
#define CSI2_DEV_PHY_CAL__phy_eq_active_hs_POS                                      1
#define CSI2_DEV_PHY_CAL__phy_eq_active_hs_WIDTH                                    1
#define CSI2_DEV_PHY_CAL__phy_eq_active_hs_MASK                                     (0x1 << CSI2_DEV_PHY_CAL__phy_eq_active_hs_POS)
#define CSI2_DEV_PHY_CAL__phy_eq_active_hs_SET(x)                                   (((x) & 0x1 ) << CSI2_DEV_PHY_CAL__phy_eq_active_hs_POS)
#define CSI2_DEV_PHY_CAL__phy_eq_active_hs_CLEAR                                    (~CSI2_DEV_PHY_CAL__phy_eq_active_hs_MASK)
#define CSI2_DEV_PHY_CAL__phy_eq_active_hs_RESET                                    0x0

/* Field phy_cal definitions */
#define CSI2_DEV_PHY_CAL__phy_cal_POS                                               0
#define CSI2_DEV_PHY_CAL__phy_cal_WIDTH                                             1
#define CSI2_DEV_PHY_CAL__phy_cal_MASK                                              (0x1 << CSI2_DEV_PHY_CAL__phy_cal_POS)
#define CSI2_DEV_PHY_CAL__phy_cal_SET(x)                                            (((x) & 0x1 ) << CSI2_DEV_PHY_CAL__phy_cal_POS)
#define CSI2_DEV_PHY_CAL__phy_cal_CLEAR                                             (~CSI2_DEV_PHY_CAL__phy_cal_MASK)
#define CSI2_DEV_PHY_CAL__phy_cal_RESET                                             0x0

/* Register PHY_CAL_STATUS */
#define CSI2_DEV_PHY_CAL_STATUS_OFFSET                                              0x318
#define CSI2_DEV_PHY_CAL_STATUS_SIZE                                                32
#define CSI2_DEV_PHY_CAL_STATUS_RESET                                               0x0

/* Fields for register PHY_CAL_STATUS */

/* Field reserved_31_1 definitions */
#define CSI2_DEV_PHY_CAL_STATUS__reserved_31_1_POS                                  1
#define CSI2_DEV_PHY_CAL_STATUS__reserved_31_1_WIDTH                                31
#define CSI2_DEV_PHY_CAL_STATUS__reserved_31_1_MASK                                 (0x7fffffff << CSI2_DEV_PHY_CAL_STATUS__reserved_31_1_POS)
#define CSI2_DEV_PHY_CAL_STATUS__reserved_31_1_SET(x)                               (((x) & 0x7fffffff ) << CSI2_DEV_PHY_CAL_STATUS__reserved_31_1_POS)
#define CSI2_DEV_PHY_CAL_STATUS__reserved_31_1_CLEAR                                (~CSI2_DEV_PHY_CAL_STATUS__reserved_31_1_MASK)
#define CSI2_DEV_PHY_CAL_STATUS__reserved_31_1_RESET                                0x0

/* Field phy_cal_active definitions */
#define CSI2_DEV_PHY_CAL_STATUS__phy_cal_active_POS                                 0
#define CSI2_DEV_PHY_CAL_STATUS__phy_cal_active_WIDTH                               1
#define CSI2_DEV_PHY_CAL_STATUS__phy_cal_active_MASK                                (0x1 << CSI2_DEV_PHY_CAL_STATUS__phy_cal_active_POS)
#define CSI2_DEV_PHY_CAL_STATUS__phy_cal_active_SET(x)                              (((x) & 0x1 ) << CSI2_DEV_PHY_CAL_STATUS__phy_cal_active_POS)
#define CSI2_DEV_PHY_CAL_STATUS__phy_cal_active_CLEAR                               (~CSI2_DEV_PHY_CAL_STATUS__phy_cal_active_MASK)
#define CSI2_DEV_PHY_CAL_STATUS__phy_cal_active_RESET                               0x0

/* Register TO_CNT_CFG */
#define CSI2_DEV_TO_CNT_CFG_OFFSET                                                  0x31c
#define CSI2_DEV_TO_CNT_CFG_SIZE                                                    32
#define CSI2_DEV_TO_CNT_CFG_RESET                                                   0x0

/* Fields for register TO_CNT_CFG */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_TO_CNT_CFG__reserved_31_16_POS                                     16
#define CSI2_DEV_TO_CNT_CFG__reserved_31_16_WIDTH                                   16
#define CSI2_DEV_TO_CNT_CFG__reserved_31_16_MASK                                    (0xffff << CSI2_DEV_TO_CNT_CFG__reserved_31_16_POS)
#define CSI2_DEV_TO_CNT_CFG__reserved_31_16_SET(x)                                  (((x) & 0xffff ) << CSI2_DEV_TO_CNT_CFG__reserved_31_16_POS)
#define CSI2_DEV_TO_CNT_CFG__reserved_31_16_CLEAR                                   (~CSI2_DEV_TO_CNT_CFG__reserved_31_16_MASK)
#define CSI2_DEV_TO_CNT_CFG__reserved_31_16_RESET                                   0x0

/* Field hstx_to_cnt definitions */
#define CSI2_DEV_TO_CNT_CFG__hstx_to_cnt_POS                                        0
#define CSI2_DEV_TO_CNT_CFG__hstx_to_cnt_WIDTH                                      16
#define CSI2_DEV_TO_CNT_CFG__hstx_to_cnt_MASK                                       (0xffff << CSI2_DEV_TO_CNT_CFG__hstx_to_cnt_POS)
#define CSI2_DEV_TO_CNT_CFG__hstx_to_cnt_SET(x)                                     (((x) & 0xffff ) << CSI2_DEV_TO_CNT_CFG__hstx_to_cnt_POS)
#define CSI2_DEV_TO_CNT_CFG__hstx_to_cnt_CLEAR                                      (~CSI2_DEV_TO_CNT_CFG__hstx_to_cnt_MASK)
#define CSI2_DEV_TO_CNT_CFG__hstx_to_cnt_RESET                                      0x0

/* Register PHY_MODE */
#define CSI2_DEV_PHY_MODE_OFFSET                                                    0x320
#define CSI2_DEV_PHY_MODE_SIZE                                                      32
#define CSI2_DEV_PHY_MODE_RESET                                                     0x0

/* Fields for register PHY_MODE */

/* Field reserved_31_6 definitions */
#define CSI2_DEV_PHY_MODE__reserved_31_6_POS                                        6
#define CSI2_DEV_PHY_MODE__reserved_31_6_WIDTH                                      26
#define CSI2_DEV_PHY_MODE__reserved_31_6_MASK                                       (0x3ffffff << CSI2_DEV_PHY_MODE__reserved_31_6_POS)
#define CSI2_DEV_PHY_MODE__reserved_31_6_SET(x)                                     (((x) & 0x3ffffff ) << CSI2_DEV_PHY_MODE__reserved_31_6_POS)
#define CSI2_DEV_PHY_MODE__reserved_31_6_CLEAR                                      (~CSI2_DEV_PHY_MODE__reserved_31_6_MASK)
#define CSI2_DEV_PHY_MODE__reserved_31_6_RESET                                      0x0

/* Field txdatawidthhs definitions */
#define CSI2_DEV_PHY_MODE__txdatawidthhs_POS                                        4
#define CSI2_DEV_PHY_MODE__txdatawidthhs_WIDTH                                      2
#define CSI2_DEV_PHY_MODE__txdatawidthhs_MASK                                       (0x3 << CSI2_DEV_PHY_MODE__txdatawidthhs_POS)
#define CSI2_DEV_PHY_MODE__txdatawidthhs_SET(x)                                     (((x) & 0x3 ) << CSI2_DEV_PHY_MODE__txdatawidthhs_POS)
#define CSI2_DEV_PHY_MODE__txdatawidthhs_CLEAR                                      (~CSI2_DEV_PHY_MODE__txdatawidthhs_MASK)
#define CSI2_DEV_PHY_MODE__txdatawidthhs_RESET                                      0x0

/* Field reserved_3_1 definitions */
#define CSI2_DEV_PHY_MODE__reserved_3_1_POS                                         1
#define CSI2_DEV_PHY_MODE__reserved_3_1_WIDTH                                       3
#define CSI2_DEV_PHY_MODE__reserved_3_1_MASK                                        (0x7 << CSI2_DEV_PHY_MODE__reserved_3_1_POS)
#define CSI2_DEV_PHY_MODE__reserved_3_1_SET(x)                                      (((x) & 0x7 ) << CSI2_DEV_PHY_MODE__reserved_3_1_POS)
#define CSI2_DEV_PHY_MODE__reserved_3_1_CLEAR                                       (~CSI2_DEV_PHY_MODE__reserved_3_1_MASK)
#define CSI2_DEV_PHY_MODE__reserved_3_1_RESET                                       0x0

/* Field reserved_0 definitions */
#define CSI2_DEV_PHY_MODE__reserved_0_POS                                           0
#define CSI2_DEV_PHY_MODE__reserved_0_WIDTH                                         1
#define CSI2_DEV_PHY_MODE__reserved_0_MASK                                          (0x1 << CSI2_DEV_PHY_MODE__reserved_0_POS)
#define CSI2_DEV_PHY_MODE__reserved_0_SET(x)                                        (((x) & 0x1 ) << CSI2_DEV_PHY_MODE__reserved_0_POS)
#define CSI2_DEV_PHY_MODE__reserved_0_CLEAR                                         (~CSI2_DEV_PHY_MODE__reserved_0_MASK)
#define CSI2_DEV_PHY_MODE__reserved_0_RESET                                         0x0

/* Register PHY_TIMING_CALC_CTRL */
#define CSI2_DEV_PHY_TIMING_CALC_CTRL_OFFSET                                        0x328
#define CSI2_DEV_PHY_TIMING_CALC_CTRL_SIZE                                          32
#define CSI2_DEV_PHY_TIMING_CALC_CTRL_RESET                                         0x0

/* Fields for register PHY_TIMING_CALC_CTRL */

/* Field reserved_31_1 definitions */
#define CSI2_DEV_PHY_TIMING_CALC_CTRL__reserved_31_1_POS                            1
#define CSI2_DEV_PHY_TIMING_CALC_CTRL__reserved_31_1_WIDTH                          31
#define CSI2_DEV_PHY_TIMING_CALC_CTRL__reserved_31_1_MASK                           (0x7fffffff << CSI2_DEV_PHY_TIMING_CALC_CTRL__reserved_31_1_POS)
#define CSI2_DEV_PHY_TIMING_CALC_CTRL__reserved_31_1_SET(x)                         (((x) & 0x7fffffff ) << CSI2_DEV_PHY_TIMING_CALC_CTRL__reserved_31_1_POS)
#define CSI2_DEV_PHY_TIMING_CALC_CTRL__reserved_31_1_CLEAR                          (~CSI2_DEV_PHY_TIMING_CALC_CTRL__reserved_31_1_MASK)
#define CSI2_DEV_PHY_TIMING_CALC_CTRL__reserved_31_1_RESET                          0x0

/* Field phy_timing_calc_en definitions */
#define CSI2_DEV_PHY_TIMING_CALC_CTRL__phy_timing_calc_en_POS                       0
#define CSI2_DEV_PHY_TIMING_CALC_CTRL__phy_timing_calc_en_WIDTH                     1
#define CSI2_DEV_PHY_TIMING_CALC_CTRL__phy_timing_calc_en_MASK                      (0x1 << CSI2_DEV_PHY_TIMING_CALC_CTRL__phy_timing_calc_en_POS)
#define CSI2_DEV_PHY_TIMING_CALC_CTRL__phy_timing_calc_en_SET(x)                    (((x) & 0x1 ) << CSI2_DEV_PHY_TIMING_CALC_CTRL__phy_timing_calc_en_POS)
#define CSI2_DEV_PHY_TIMING_CALC_CTRL__phy_timing_calc_en_CLEAR                     (~CSI2_DEV_PHY_TIMING_CALC_CTRL__phy_timing_calc_en_MASK)
#define CSI2_DEV_PHY_TIMING_CALC_CTRL__phy_timing_calc_en_RESET                     0x0

/* Register PHY_TIMING_CALC_STATUS */
#define CSI2_DEV_PHY_TIMING_CALC_STATUS_OFFSET                                      0x32c
#define CSI2_DEV_PHY_TIMING_CALC_STATUS_SIZE                                        32
#define CSI2_DEV_PHY_TIMING_CALC_STATUS_RESET                                       0x0

/* Fields for register PHY_TIMING_CALC_STATUS */

/* Field reserved_31_1 definitions */
#define CSI2_DEV_PHY_TIMING_CALC_STATUS__reserved_31_1_POS                          1
#define CSI2_DEV_PHY_TIMING_CALC_STATUS__reserved_31_1_WIDTH                        31
#define CSI2_DEV_PHY_TIMING_CALC_STATUS__reserved_31_1_MASK                         (0x7fffffff << CSI2_DEV_PHY_TIMING_CALC_STATUS__reserved_31_1_POS)
#define CSI2_DEV_PHY_TIMING_CALC_STATUS__reserved_31_1_SET(x)                       (((x) & 0x7fffffff ) << CSI2_DEV_PHY_TIMING_CALC_STATUS__reserved_31_1_POS)
#define CSI2_DEV_PHY_TIMING_CALC_STATUS__reserved_31_1_CLEAR                        (~CSI2_DEV_PHY_TIMING_CALC_STATUS__reserved_31_1_MASK)
#define CSI2_DEV_PHY_TIMING_CALC_STATUS__reserved_31_1_RESET                        0x0

/* Field phy_timing_calc_active definitions */
#define CSI2_DEV_PHY_TIMING_CALC_STATUS__phy_timing_calc_active_POS                 0
#define CSI2_DEV_PHY_TIMING_CALC_STATUS__phy_timing_calc_active_WIDTH               1
#define CSI2_DEV_PHY_TIMING_CALC_STATUS__phy_timing_calc_active_MASK                (0x1 << CSI2_DEV_PHY_TIMING_CALC_STATUS__phy_timing_calc_active_POS)
#define CSI2_DEV_PHY_TIMING_CALC_STATUS__phy_timing_calc_active_SET(x)              (((x) & 0x1 ) << CSI2_DEV_PHY_TIMING_CALC_STATUS__phy_timing_calc_active_POS)
#define CSI2_DEV_PHY_TIMING_CALC_STATUS__phy_timing_calc_active_CLEAR               (~CSI2_DEV_PHY_TIMING_CALC_STATUS__phy_timing_calc_active_MASK)
#define CSI2_DEV_PHY_TIMING_CALC_STATUS__phy_timing_calc_active_RESET               0x0

/* Register PHY_SWITCH_TIME_AUTO */
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO_OFFSET                                        0x330
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO_SIZE                                          32
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO_RESET                                         0x0

/* Fields for register PHY_SWITCH_TIME_AUTO */

/* Field phy_lp2hs_time_auto definitions */
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_lp2hs_time_auto_POS                      16
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_lp2hs_time_auto_WIDTH                    16
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_lp2hs_time_auto_MASK                     (0xffff << CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_lp2hs_time_auto_POS)
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_lp2hs_time_auto_SET(x)                   (((x) & 0xffff ) << CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_lp2hs_time_auto_POS)
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_lp2hs_time_auto_CLEAR                    (~CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_lp2hs_time_auto_MASK)
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_lp2hs_time_auto_RESET                    0x0

/* Field phy_hs2lp_time_auto definitions */
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_hs2lp_time_auto_POS                      0
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_hs2lp_time_auto_WIDTH                    16
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_hs2lp_time_auto_MASK                     (0xffff << CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_hs2lp_time_auto_POS)
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_hs2lp_time_auto_SET(x)                   (((x) & 0xffff ) << CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_hs2lp_time_auto_POS)
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_hs2lp_time_auto_CLEAR                    (~CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_hs2lp_time_auto_MASK)
#define CSI2_DEV_PHY_SWITCH_TIME_AUTO__phy_hs2lp_time_auto_RESET                    0x0

/* Register PHY_STATUS */
#define CSI2_DEV_PHY_STATUS_OFFSET                                                  0x334
#define CSI2_DEV_PHY_STATUS_SIZE                                                    32
#define CSI2_DEV_PHY_STATUS_RESET                                                   0x1

/* Fields for register PHY_STATUS */

/* Field reserved_31_22 definitions */
#define CSI2_DEV_PHY_STATUS__reserved_31_22_POS                                     22
#define CSI2_DEV_PHY_STATUS__reserved_31_22_WIDTH                                   10
#define CSI2_DEV_PHY_STATUS__reserved_31_22_MASK                                    (0x3ff << CSI2_DEV_PHY_STATUS__reserved_31_22_POS)
#define CSI2_DEV_PHY_STATUS__reserved_31_22_SET(x)                                  (((x) & 0x3ff ) << CSI2_DEV_PHY_STATUS__reserved_31_22_POS)
#define CSI2_DEV_PHY_STATUS__reserved_31_22_CLEAR                                   (~CSI2_DEV_PHY_STATUS__reserved_31_22_MASK)
#define CSI2_DEV_PHY_STATUS__reserved_31_22_RESET                                   0x0

/* Field reserved_21 definitions */
#define CSI2_DEV_PHY_STATUS__reserved_21_POS                                        21
#define CSI2_DEV_PHY_STATUS__reserved_21_WIDTH                                      1
#define CSI2_DEV_PHY_STATUS__reserved_21_MASK                                       (0x1 << CSI2_DEV_PHY_STATUS__reserved_21_POS)
#define CSI2_DEV_PHY_STATUS__reserved_21_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__reserved_21_POS)
#define CSI2_DEV_PHY_STATUS__reserved_21_CLEAR                                      (~CSI2_DEV_PHY_STATUS__reserved_21_MASK)
#define CSI2_DEV_PHY_STATUS__reserved_21_RESET                                      0x0

/* Field reserved_20 definitions */
#define CSI2_DEV_PHY_STATUS__reserved_20_POS                                        20
#define CSI2_DEV_PHY_STATUS__reserved_20_WIDTH                                      1
#define CSI2_DEV_PHY_STATUS__reserved_20_MASK                                       (0x1 << CSI2_DEV_PHY_STATUS__reserved_20_POS)
#define CSI2_DEV_PHY_STATUS__reserved_20_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__reserved_20_POS)
#define CSI2_DEV_PHY_STATUS__reserved_20_CLEAR                                      (~CSI2_DEV_PHY_STATUS__reserved_20_MASK)
#define CSI2_DEV_PHY_STATUS__reserved_20_RESET                                      0x0

/* Field reserved_19 definitions */
#define CSI2_DEV_PHY_STATUS__reserved_19_POS                                        19
#define CSI2_DEV_PHY_STATUS__reserved_19_WIDTH                                      1
#define CSI2_DEV_PHY_STATUS__reserved_19_MASK                                       (0x1 << CSI2_DEV_PHY_STATUS__reserved_19_POS)
#define CSI2_DEV_PHY_STATUS__reserved_19_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__reserved_19_POS)
#define CSI2_DEV_PHY_STATUS__reserved_19_CLEAR                                      (~CSI2_DEV_PHY_STATUS__reserved_19_MASK)
#define CSI2_DEV_PHY_STATUS__reserved_19_RESET                                      0x0

/* Field reserved_18 definitions */
#define CSI2_DEV_PHY_STATUS__reserved_18_POS                                        18
#define CSI2_DEV_PHY_STATUS__reserved_18_WIDTH                                      1
#define CSI2_DEV_PHY_STATUS__reserved_18_MASK                                       (0x1 << CSI2_DEV_PHY_STATUS__reserved_18_POS)
#define CSI2_DEV_PHY_STATUS__reserved_18_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__reserved_18_POS)
#define CSI2_DEV_PHY_STATUS__reserved_18_CLEAR                                      (~CSI2_DEV_PHY_STATUS__reserved_18_MASK)
#define CSI2_DEV_PHY_STATUS__reserved_18_RESET                                      0x0

/* Field reserved_17 definitions */
#define CSI2_DEV_PHY_STATUS__reserved_17_POS                                        17
#define CSI2_DEV_PHY_STATUS__reserved_17_WIDTH                                      1
#define CSI2_DEV_PHY_STATUS__reserved_17_MASK                                       (0x1 << CSI2_DEV_PHY_STATUS__reserved_17_POS)
#define CSI2_DEV_PHY_STATUS__reserved_17_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__reserved_17_POS)
#define CSI2_DEV_PHY_STATUS__reserved_17_CLEAR                                      (~CSI2_DEV_PHY_STATUS__reserved_17_MASK)
#define CSI2_DEV_PHY_STATUS__reserved_17_RESET                                      0x0

/* Field reserved_16 definitions */
#define CSI2_DEV_PHY_STATUS__reserved_16_POS                                        16
#define CSI2_DEV_PHY_STATUS__reserved_16_WIDTH                                      1
#define CSI2_DEV_PHY_STATUS__reserved_16_MASK                                       (0x1 << CSI2_DEV_PHY_STATUS__reserved_16_POS)
#define CSI2_DEV_PHY_STATUS__reserved_16_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__reserved_16_POS)
#define CSI2_DEV_PHY_STATUS__reserved_16_CLEAR                                      (~CSI2_DEV_PHY_STATUS__reserved_16_MASK)
#define CSI2_DEV_PHY_STATUS__reserved_16_RESET                                      0x0

/* Field reserved_15 definitions */
#define CSI2_DEV_PHY_STATUS__reserved_15_POS                                        15
#define CSI2_DEV_PHY_STATUS__reserved_15_WIDTH                                      1
#define CSI2_DEV_PHY_STATUS__reserved_15_MASK                                       (0x1 << CSI2_DEV_PHY_STATUS__reserved_15_POS)
#define CSI2_DEV_PHY_STATUS__reserved_15_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__reserved_15_POS)
#define CSI2_DEV_PHY_STATUS__reserved_15_CLEAR                                      (~CSI2_DEV_PHY_STATUS__reserved_15_MASK)
#define CSI2_DEV_PHY_STATUS__reserved_15_RESET                                      0x0

/* Field reserved_14 definitions */
#define CSI2_DEV_PHY_STATUS__reserved_14_POS                                        14
#define CSI2_DEV_PHY_STATUS__reserved_14_WIDTH                                      1
#define CSI2_DEV_PHY_STATUS__reserved_14_MASK                                       (0x1 << CSI2_DEV_PHY_STATUS__reserved_14_POS)
#define CSI2_DEV_PHY_STATUS__reserved_14_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__reserved_14_POS)
#define CSI2_DEV_PHY_STATUS__reserved_14_CLEAR                                      (~CSI2_DEV_PHY_STATUS__reserved_14_MASK)
#define CSI2_DEV_PHY_STATUS__reserved_14_RESET                                      0x0

/* Field reserved_13 definitions */
#define CSI2_DEV_PHY_STATUS__reserved_13_POS                                        13
#define CSI2_DEV_PHY_STATUS__reserved_13_WIDTH                                      1
#define CSI2_DEV_PHY_STATUS__reserved_13_MASK                                       (0x1 << CSI2_DEV_PHY_STATUS__reserved_13_POS)
#define CSI2_DEV_PHY_STATUS__reserved_13_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__reserved_13_POS)
#define CSI2_DEV_PHY_STATUS__reserved_13_CLEAR                                      (~CSI2_DEV_PHY_STATUS__reserved_13_MASK)
#define CSI2_DEV_PHY_STATUS__reserved_13_RESET                                      0x0

/* Field reserved_12 definitions */
#define CSI2_DEV_PHY_STATUS__reserved_12_POS                                        12
#define CSI2_DEV_PHY_STATUS__reserved_12_WIDTH                                      1
#define CSI2_DEV_PHY_STATUS__reserved_12_MASK                                       (0x1 << CSI2_DEV_PHY_STATUS__reserved_12_POS)
#define CSI2_DEV_PHY_STATUS__reserved_12_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__reserved_12_POS)
#define CSI2_DEV_PHY_STATUS__reserved_12_CLEAR                                      (~CSI2_DEV_PHY_STATUS__reserved_12_MASK)
#define CSI2_DEV_PHY_STATUS__reserved_12_RESET                                      0x0

/* Field TxUlpsActiveNot_L2 definitions */
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L2_POS                                 11
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L2_WIDTH                               1
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L2_MASK                                (0x1 << CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L2_POS)
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L2_SET(x)                              (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L2_POS)
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L2_CLEAR                               (~CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L2_MASK)
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L2_RESET                               0x0

/* Field TxStopState_L2 definitions */
#define CSI2_DEV_PHY_STATUS__TxStopState_L2_POS                                     10
#define CSI2_DEV_PHY_STATUS__TxStopState_L2_WIDTH                                   1
#define CSI2_DEV_PHY_STATUS__TxStopState_L2_MASK                                    (0x1 << CSI2_DEV_PHY_STATUS__TxStopState_L2_POS)
#define CSI2_DEV_PHY_STATUS__TxStopState_L2_SET(x)                                  (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__TxStopState_L2_POS)
#define CSI2_DEV_PHY_STATUS__TxStopState_L2_CLEAR                                   (~CSI2_DEV_PHY_STATUS__TxStopState_L2_MASK)
#define CSI2_DEV_PHY_STATUS__TxStopState_L2_RESET                                   0x0

/* Field TxUlpsActiveNot_L1 definitions */
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L1_POS                                 9
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L1_WIDTH                               1
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L1_MASK                                (0x1 << CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L1_POS)
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L1_SET(x)                              (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L1_POS)
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L1_CLEAR                               (~CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L1_MASK)
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L1_RESET                               0x0

/* Field TxStopState_L1 definitions */
#define CSI2_DEV_PHY_STATUS__TxStopState_L1_POS                                     8
#define CSI2_DEV_PHY_STATUS__TxStopState_L1_WIDTH                                   1
#define CSI2_DEV_PHY_STATUS__TxStopState_L1_MASK                                    (0x1 << CSI2_DEV_PHY_STATUS__TxStopState_L1_POS)
#define CSI2_DEV_PHY_STATUS__TxStopState_L1_SET(x)                                  (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__TxStopState_L1_POS)
#define CSI2_DEV_PHY_STATUS__TxStopState_L1_CLEAR                                   (~CSI2_DEV_PHY_STATUS__TxStopState_L1_MASK)
#define CSI2_DEV_PHY_STATUS__TxStopState_L1_RESET                                   0x0

/* Field TxUlpsActiveNot_L0 definitions */
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L0_POS                                 7
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L0_WIDTH                               1
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L0_MASK                                (0x1 << CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L0_POS)
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L0_SET(x)                              (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L0_POS)
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L0_CLEAR                               (~CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L0_MASK)
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_L0_RESET                               0x0

/* Field TxStopState_L0 definitions */
#define CSI2_DEV_PHY_STATUS__TxStopState_L0_POS                                     6
#define CSI2_DEV_PHY_STATUS__TxStopState_L0_WIDTH                                   1
#define CSI2_DEV_PHY_STATUS__TxStopState_L0_MASK                                    (0x1 << CSI2_DEV_PHY_STATUS__TxStopState_L0_POS)
#define CSI2_DEV_PHY_STATUS__TxStopState_L0_SET(x)                                  (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__TxStopState_L0_POS)
#define CSI2_DEV_PHY_STATUS__TxStopState_L0_CLEAR                                   (~CSI2_DEV_PHY_STATUS__TxStopState_L0_MASK)
#define CSI2_DEV_PHY_STATUS__TxStopState_L0_RESET                                   0x0

/* Field TxUlpsActiveNot_Clk definitions */
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_Clk_POS                                5
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_Clk_WIDTH                              1
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_Clk_MASK                               (0x1 << CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_Clk_POS)
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_Clk_SET(x)                             (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_Clk_POS)
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_Clk_CLEAR                              (~CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_Clk_MASK)
#define CSI2_DEV_PHY_STATUS__TxUlpsActiveNot_Clk_RESET                              0x0

/* Field TxStopState_Clk definitions */
#define CSI2_DEV_PHY_STATUS__TxStopState_Clk_POS                                    4
#define CSI2_DEV_PHY_STATUS__TxStopState_Clk_WIDTH                                  1
#define CSI2_DEV_PHY_STATUS__TxStopState_Clk_MASK                                   (0x1 << CSI2_DEV_PHY_STATUS__TxStopState_Clk_POS)
#define CSI2_DEV_PHY_STATUS__TxStopState_Clk_SET(x)                                 (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__TxStopState_Clk_POS)
#define CSI2_DEV_PHY_STATUS__TxStopState_Clk_CLEAR                                  (~CSI2_DEV_PHY_STATUS__TxStopState_Clk_MASK)
#define CSI2_DEV_PHY_STATUS__TxStopState_Clk_RESET                                  0x0

/* Field PLL_Lock definitions */
#define CSI2_DEV_PHY_STATUS__PLL_Lock_POS                                           3
#define CSI2_DEV_PHY_STATUS__PLL_Lock_WIDTH                                         1
#define CSI2_DEV_PHY_STATUS__PLL_Lock_MASK                                          (0x1 << CSI2_DEV_PHY_STATUS__PLL_Lock_POS)
#define CSI2_DEV_PHY_STATUS__PLL_Lock_SET(x)                                        (((x) & 0x1 ) << CSI2_DEV_PHY_STATUS__PLL_Lock_POS)
#define CSI2_DEV_PHY_STATUS__PLL_Lock_CLEAR                                         (~CSI2_DEV_PHY_STATUS__PLL_Lock_MASK)
#define CSI2_DEV_PHY_STATUS__PLL_Lock_RESET                                         0x0

/* Field lane_max_num definitions */
#define CSI2_DEV_PHY_STATUS__lane_max_num_POS                                       0
#define CSI2_DEV_PHY_STATUS__lane_max_num_WIDTH                                     3
#define CSI2_DEV_PHY_STATUS__lane_max_num_MASK                                      (0x7 << CSI2_DEV_PHY_STATUS__lane_max_num_POS)
#define CSI2_DEV_PHY_STATUS__lane_max_num_SET(x)                                    (((x) & 0x7 ) << CSI2_DEV_PHY_STATUS__lane_max_num_POS)
#define CSI2_DEV_PHY_STATUS__lane_max_num_CLEAR                                     (~CSI2_DEV_PHY_STATUS__lane_max_num_MASK)
#define CSI2_DEV_PHY_STATUS__lane_max_num_RESET                                     0x1

/* Register PHY0_TST_CTRL0 */
#define CSI2_DEV_PHY0_TST_CTRL0_OFFSET                                              0x338
#define CSI2_DEV_PHY0_TST_CTRL0_SIZE                                                32
#define CSI2_DEV_PHY0_TST_CTRL0_RESET                                               0x1

/* Fields for register PHY0_TST_CTRL0 */

/* Field reserved_31_2 definitions */
#define CSI2_DEV_PHY0_TST_CTRL0__reserved_31_2_POS                                  2
#define CSI2_DEV_PHY0_TST_CTRL0__reserved_31_2_WIDTH                                30
#define CSI2_DEV_PHY0_TST_CTRL0__reserved_31_2_MASK                                 (0x3fffffff << CSI2_DEV_PHY0_TST_CTRL0__reserved_31_2_POS)
#define CSI2_DEV_PHY0_TST_CTRL0__reserved_31_2_SET(x)                               (((x) & 0x3fffffff ) << CSI2_DEV_PHY0_TST_CTRL0__reserved_31_2_POS)
#define CSI2_DEV_PHY0_TST_CTRL0__reserved_31_2_CLEAR                                (~CSI2_DEV_PHY0_TST_CTRL0__reserved_31_2_MASK)
#define CSI2_DEV_PHY0_TST_CTRL0__reserved_31_2_RESET                                0x0

/* Field phy0_testclk definitions */
#define CSI2_DEV_PHY0_TST_CTRL0__phy0_testclk_POS                                   1
#define CSI2_DEV_PHY0_TST_CTRL0__phy0_testclk_WIDTH                                 1
#define CSI2_DEV_PHY0_TST_CTRL0__phy0_testclk_MASK                                  (0x1 << CSI2_DEV_PHY0_TST_CTRL0__phy0_testclk_POS)
#define CSI2_DEV_PHY0_TST_CTRL0__phy0_testclk_SET(x)                                (((x) & 0x1 ) << CSI2_DEV_PHY0_TST_CTRL0__phy0_testclk_POS)
#define CSI2_DEV_PHY0_TST_CTRL0__phy0_testclk_CLEAR                                 (~CSI2_DEV_PHY0_TST_CTRL0__phy0_testclk_MASK)
#define CSI2_DEV_PHY0_TST_CTRL0__phy0_testclk_RESET                                 0x0

/* Field phy0_testclr definitions */
#define CSI2_DEV_PHY0_TST_CTRL0__phy0_testclr_POS                                   0
#define CSI2_DEV_PHY0_TST_CTRL0__phy0_testclr_WIDTH                                 1
#define CSI2_DEV_PHY0_TST_CTRL0__phy0_testclr_MASK                                  (0x1 << CSI2_DEV_PHY0_TST_CTRL0__phy0_testclr_POS)
#define CSI2_DEV_PHY0_TST_CTRL0__phy0_testclr_SET(x)                                (((x) & 0x1 ) << CSI2_DEV_PHY0_TST_CTRL0__phy0_testclr_POS)
#define CSI2_DEV_PHY0_TST_CTRL0__phy0_testclr_CLEAR                                 (~CSI2_DEV_PHY0_TST_CTRL0__phy0_testclr_MASK)
#define CSI2_DEV_PHY0_TST_CTRL0__phy0_testclr_RESET                                 0x1

/* Register PHY0_TST_CTRL1 */
#define CSI2_DEV_PHY0_TST_CTRL1_OFFSET                                              0x33c
#define CSI2_DEV_PHY0_TST_CTRL1_SIZE                                                32
#define CSI2_DEV_PHY0_TST_CTRL1_RESET                                               0x0

/* Fields for register PHY0_TST_CTRL1 */

/* Field reserved_31_17 definitions */
#define CSI2_DEV_PHY0_TST_CTRL1__reserved_31_17_POS                                 17
#define CSI2_DEV_PHY0_TST_CTRL1__reserved_31_17_WIDTH                               15
#define CSI2_DEV_PHY0_TST_CTRL1__reserved_31_17_MASK                                (0x7fff << CSI2_DEV_PHY0_TST_CTRL1__reserved_31_17_POS)
#define CSI2_DEV_PHY0_TST_CTRL1__reserved_31_17_SET(x)                              (((x) & 0x7fff ) << CSI2_DEV_PHY0_TST_CTRL1__reserved_31_17_POS)
#define CSI2_DEV_PHY0_TST_CTRL1__reserved_31_17_CLEAR                               (~CSI2_DEV_PHY0_TST_CTRL1__reserved_31_17_MASK)
#define CSI2_DEV_PHY0_TST_CTRL1__reserved_31_17_RESET                               0x0

/* Field phy0_testen definitions */
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testen_POS                                    16
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testen_WIDTH                                  1
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testen_MASK                                   (0x1 << CSI2_DEV_PHY0_TST_CTRL1__phy0_testen_POS)
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testen_SET(x)                                 (((x) & 0x1 ) << CSI2_DEV_PHY0_TST_CTRL1__phy0_testen_POS)
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testen_CLEAR                                  (~CSI2_DEV_PHY0_TST_CTRL1__phy0_testen_MASK)
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testen_RESET                                  0x0

/* Field phy0_testdout definitions */
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testdout_POS                                  8
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testdout_WIDTH                                8
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testdout_MASK                                 (0xff << CSI2_DEV_PHY0_TST_CTRL1__phy0_testdout_POS)
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testdout_SET(x)                               (((x) & 0xff ) << CSI2_DEV_PHY0_TST_CTRL1__phy0_testdout_POS)
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testdout_CLEAR                                (~CSI2_DEV_PHY0_TST_CTRL1__phy0_testdout_MASK)
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testdout_RESET                                0x0

/* Field phy0_testdin definitions */
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testdin_POS                                   0
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testdin_WIDTH                                 8
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testdin_MASK                                  (0xff << CSI2_DEV_PHY0_TST_CTRL1__phy0_testdin_POS)
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testdin_SET(x)                                (((x) & 0xff ) << CSI2_DEV_PHY0_TST_CTRL1__phy0_testdin_POS)
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testdin_CLEAR                                 (~CSI2_DEV_PHY0_TST_CTRL1__phy0_testdin_MASK)
#define CSI2_DEV_PHY0_TST_CTRL1__phy0_testdin_RESET                                 0x0

/* Register TX_REG_CSI_EPD_EN_SSP */
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP_OFFSET                                       0x348
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP_SIZE                                         32
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP_RESET                                        0x0

/* Fields for register TX_REG_CSI_EPD_EN_SSP */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__reserved_31_16_POS                          16
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__reserved_31_16_WIDTH                        16
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__reserved_31_16_MASK                         (0xffff << CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__reserved_31_16_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__reserved_31_16_SET(x)                       (((x) & 0xffff ) << CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__reserved_31_16_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__reserved_31_16_CLEAR                        (~CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__reserved_31_16_MASK)
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__reserved_31_16_RESET                        0x0

/* Field epd_en definitions */
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_en_POS                                  15
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_en_WIDTH                                1
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_en_MASK                                 (0x1 << CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_en_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_en_SET(x)                               (((x) & 0x1 ) << CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_en_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_en_CLEAR                                (~CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_en_MASK)
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_en_RESET                                0x0

/* Field epd_ssp_num definitions */
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_ssp_num_POS                             0
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_ssp_num_WIDTH                           15
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_ssp_num_MASK                            (0x7fff << CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_ssp_num_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_ssp_num_SET(x)                          (((x) & 0x7fff ) << CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_ssp_num_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_ssp_num_CLEAR                           (~CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_ssp_num_MASK)
#define CSI2_DEV_TX_REG_CSI_EPD_EN_SSP__epd_ssp_num_RESET                           0x0

/* Register TX_REG_CSI_EPD_OP_SLP */
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP_OFFSET                                       0x34c
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP_SIZE                                         32
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP_RESET                                        0x0

/* Fields for register TX_REG_CSI_EPD_OP_SLP */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__reserved_31_16_POS                          16
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__reserved_31_16_WIDTH                        16
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__reserved_31_16_MASK                         (0xffff << CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__reserved_31_16_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__reserved_31_16_SET(x)                       (((x) & 0xffff ) << CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__reserved_31_16_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__reserved_31_16_CLEAR                        (~CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__reserved_31_16_MASK)
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__reserved_31_16_RESET                        0x0

/* Field epd_op_dphy definitions */
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_op_dphy_POS                             15
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_op_dphy_WIDTH                           1
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_op_dphy_MASK                            (0x1 << CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_op_dphy_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_op_dphy_SET(x)                          (((x) & 0x1 ) << CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_op_dphy_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_op_dphy_CLEAR                           (~CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_op_dphy_MASK)
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_op_dphy_RESET                           0x0

/* Field epd_slp_num definitions */
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_slp_num_POS                             0
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_slp_num_WIDTH                           15
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_slp_num_MASK                            (0x7fff << CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_slp_num_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_slp_num_SET(x)                          (((x) & 0x7fff ) << CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_slp_num_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_slp_num_CLEAR                           (~CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_slp_num_MASK)
#define CSI2_DEV_TX_REG_CSI_EPD_OP_SLP__epd_slp_num_RESET                           0x0

/* Register TX_REG_CSI_EPD_MISC_OPTIONS */
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS_OFFSET                                 0x350
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS_SIZE                                   32
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS_RESET                                  0x0

/* Fields for register TX_REG_CSI_EPD_MISC_OPTIONS */

/* Field reserved_31_8 definitions */
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_31_8_POS                     8
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_31_8_WIDTH                   24
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_31_8_MASK                    (0xffffff << CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_31_8_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_31_8_SET(x)                  (((x) & 0xffffff ) << CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_31_8_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_31_8_CLEAR                   (~CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_31_8_MASK)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_31_8_RESET                   0x0

/* Field epd_spa_wo_pdq_en definitions */
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_wo_pdq_en_POS                 7
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_wo_pdq_en_WIDTH               1
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_wo_pdq_en_MASK                (0x1 << CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_wo_pdq_en_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_wo_pdq_en_SET(x)              (((x) & 0x1 ) << CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_wo_pdq_en_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_wo_pdq_en_CLEAR               (~CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_wo_pdq_en_MASK)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_wo_pdq_en_RESET               0x0

/* Field eotp_en definitions */
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__eotp_en_POS                           6
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__eotp_en_WIDTH                         1
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__eotp_en_MASK                          (0x1 << CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__eotp_en_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__eotp_en_SET(x)                        (((x) & 0x1 ) << CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__eotp_en_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__eotp_en_CLEAR                         (~CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__eotp_en_MASK)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__eotp_en_RESET                         0x0

/* Field epd_spa_len_op2 definitions */
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_len_op2_POS                   4
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_len_op2_WIDTH                 2
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_len_op2_MASK                  (0x3 << CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_len_op2_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_len_op2_SET(x)                (((x) & 0x3 ) << CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_len_op2_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_len_op2_CLEAR                 (~CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_len_op2_MASK)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__epd_spa_len_op2_RESET                 0x0

/* Field reserved_3_0 definitions */
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_3_0_POS                      0
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_3_0_WIDTH                    4
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_3_0_MASK                     (0xf << CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_3_0_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_3_0_SET(x)                   (((x) & 0xf ) << CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_3_0_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_3_0_CLEAR                    (~CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_3_0_MASK)
#define CSI2_DEV_TX_REG_CSI_EPD_MISC_OPTIONS__reserved_3_0_RESET                    0x0

/* Register TX_REG_CSI_EPD_MAX */
#define CSI2_DEV_TX_REG_CSI_EPD_MAX_OFFSET                                          0x354
#define CSI2_DEV_TX_REG_CSI_EPD_MAX_SIZE                                            32
#define CSI2_DEV_TX_REG_CSI_EPD_MAX_RESET                                           0x0

/* Fields for register TX_REG_CSI_EPD_MAX */

/* Field epd_spacer_max definitions */
#define CSI2_DEV_TX_REG_CSI_EPD_MAX__epd_spacer_max_POS                             0
#define CSI2_DEV_TX_REG_CSI_EPD_MAX__epd_spacer_max_WIDTH                           32
#define CSI2_DEV_TX_REG_CSI_EPD_MAX__epd_spacer_max_MASK                            (0xffffffff << CSI2_DEV_TX_REG_CSI_EPD_MAX__epd_spacer_max_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_MAX__epd_spacer_max_SET(x)                          (((x) & 0xffffffff ) << CSI2_DEV_TX_REG_CSI_EPD_MAX__epd_spacer_max_POS)
#define CSI2_DEV_TX_REG_CSI_EPD_MAX__epd_spacer_max_CLEAR                           (~CSI2_DEV_TX_REG_CSI_EPD_MAX__epd_spacer_max_MASK)
#define CSI2_DEV_TX_REG_CSI_EPD_MAX__epd_spacer_max_RESET                           0x0

/* Register PHY_HS_IDLE_TIME_AUTO */
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO_OFFSET                                       0x35c
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO_SIZE                                         32
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO_RESET                                        0x0

/* Fields for register PHY_HS_IDLE_TIME_AUTO */

/* Field reserved_31_16 definitions */
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__reserved_31_16_POS                          16
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__reserved_31_16_WIDTH                        16
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__reserved_31_16_MASK                         (0xffff << CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__reserved_31_16_POS)
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__reserved_31_16_SET(x)                       (((x) & 0xffff ) << CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__reserved_31_16_POS)
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__reserved_31_16_CLEAR                        (~CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__reserved_31_16_MASK)
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__reserved_31_16_RESET                        0x0

/* Field phy_hs_idle_time_auto definitions */
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__phy_hs_idle_time_auto_POS                   0
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__phy_hs_idle_time_auto_WIDTH                 16
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__phy_hs_idle_time_auto_MASK                  (0xffff << CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__phy_hs_idle_time_auto_POS)
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__phy_hs_idle_time_auto_SET(x)                (((x) & 0xffff ) << CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__phy_hs_idle_time_auto_POS)
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__phy_hs_idle_time_auto_CLEAR                 (~CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__phy_hs_idle_time_auto_MASK)
#define CSI2_DEV_PHY_HS_IDLE_TIME_AUTO__phy_hs_idle_time_auto_RESET                 0x0


#ifdef __cplusplus
}
#endif

#endif // _CSI2_DEV_PHY_REGISTERS_H_
