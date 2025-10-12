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

#ifndef _XSPI_PHY_REGISTERS_H_
#define _XSPI_PHY_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define XSPI_PHY_S_BASE_ADDRESS                                                     MEMMAP_XSPI_PHY_BASE_ADDRESS
#define XSPI_PHY_S_END_ADDRESS                                                      MEMMAP_XSPI_PHY_END_ADDRESS

#define XSPI_PHY_NS_BASE_ADDRESS                                                    MEMMAP_XSPI_PHY_NS_BASE_ADDRESS
#define XSPI_PHY_NS_END_ADDRESS                                                     MEMMAP_XSPI_PHY_NS_END_ADDRESS

#define XSPI_PHY_BASE_ADDRESS                                                       XSPI_PHY_S_BASE_ADDRESS
#define XSPI_PHY_END_ADDRESS                                                        XSPI_PHY_S_END_ADDRESS


/* Register phy_dq_timing_reg */
#define XSPI_PHY_phy_dq_timing_reg_OFFSET                                           0x2000
#define XSPI_PHY_phy_dq_timing_reg_SIZE                                             32
#define XSPI_PHY_phy_dq_timing_reg_RESET                                            0x80000002

/* Fields for register phy_dq_timing_reg */

/* Field data_select_oe_end definitions */
#define XSPI_PHY_phy_dq_timing_reg__data_select_oe_end_POS                          0
#define XSPI_PHY_phy_dq_timing_reg__data_select_oe_end_WIDTH                        3
#define XSPI_PHY_phy_dq_timing_reg__data_select_oe_end_MASK                         (0x7 << XSPI_PHY_phy_dq_timing_reg__data_select_oe_end_POS)
#define XSPI_PHY_phy_dq_timing_reg__data_select_oe_end_SET(x)                       (((x) & 0x7 ) << XSPI_PHY_phy_dq_timing_reg__data_select_oe_end_POS)
#define XSPI_PHY_phy_dq_timing_reg__data_select_oe_end_CLEAR                        (~XSPI_PHY_phy_dq_timing_reg__data_select_oe_end_MASK)

/* Field data_select_oe_start definitions */
#define XSPI_PHY_phy_dq_timing_reg__data_select_oe_start_POS                        4
#define XSPI_PHY_phy_dq_timing_reg__data_select_oe_start_WIDTH                      3
#define XSPI_PHY_phy_dq_timing_reg__data_select_oe_start_MASK                       (0x7 << XSPI_PHY_phy_dq_timing_reg__data_select_oe_start_POS)
#define XSPI_PHY_phy_dq_timing_reg__data_select_oe_start_SET(x)                     (((x) & 0x7 ) << XSPI_PHY_phy_dq_timing_reg__data_select_oe_start_POS)
#define XSPI_PHY_phy_dq_timing_reg__data_select_oe_start_CLEAR                      (~XSPI_PHY_phy_dq_timing_reg__data_select_oe_start_MASK)

/* Field data_select_tsel_end definitions */
#define XSPI_PHY_phy_dq_timing_reg__data_select_tsel_end_POS                        8
#define XSPI_PHY_phy_dq_timing_reg__data_select_tsel_end_WIDTH                      4
#define XSPI_PHY_phy_dq_timing_reg__data_select_tsel_end_MASK                       (0xf << XSPI_PHY_phy_dq_timing_reg__data_select_tsel_end_POS)
#define XSPI_PHY_phy_dq_timing_reg__data_select_tsel_end_SET(x)                     (((x) & 0xf ) << XSPI_PHY_phy_dq_timing_reg__data_select_tsel_end_POS)
#define XSPI_PHY_phy_dq_timing_reg__data_select_tsel_end_CLEAR                      (~XSPI_PHY_phy_dq_timing_reg__data_select_tsel_end_MASK)

/* Field data_select_tsel_start definitions */
#define XSPI_PHY_phy_dq_timing_reg__data_select_tsel_start_POS                      12
#define XSPI_PHY_phy_dq_timing_reg__data_select_tsel_start_WIDTH                    4
#define XSPI_PHY_phy_dq_timing_reg__data_select_tsel_start_MASK                     (0xf << XSPI_PHY_phy_dq_timing_reg__data_select_tsel_start_POS)
#define XSPI_PHY_phy_dq_timing_reg__data_select_tsel_start_SET(x)                   (((x) & 0xf ) << XSPI_PHY_phy_dq_timing_reg__data_select_tsel_start_POS)
#define XSPI_PHY_phy_dq_timing_reg__data_select_tsel_start_CLEAR                    (~XSPI_PHY_phy_dq_timing_reg__data_select_tsel_start_MASK)

/* Field data_clkperiod_delay definitions */
#define XSPI_PHY_phy_dq_timing_reg__data_clkperiod_delay_POS                        16
#define XSPI_PHY_phy_dq_timing_reg__data_clkperiod_delay_WIDTH                      1
#define XSPI_PHY_phy_dq_timing_reg__data_clkperiod_delay_MASK                       (0x1 << XSPI_PHY_phy_dq_timing_reg__data_clkperiod_delay_POS)
#define XSPI_PHY_phy_dq_timing_reg__data_clkperiod_delay_SET(x)                     (((x) & 0x1 ) << XSPI_PHY_phy_dq_timing_reg__data_clkperiod_delay_POS)
#define XSPI_PHY_phy_dq_timing_reg__data_clkperiod_delay_CLEAR                      (~XSPI_PHY_phy_dq_timing_reg__data_clkperiod_delay_MASK)


/* Register phy_dqs_timing_reg */
#define XSPI_PHY_phy_dqs_timing_reg_OFFSET                                          0x2004
#define XSPI_PHY_phy_dqs_timing_reg_SIZE                                            32
#define XSPI_PHY_phy_dqs_timing_reg_RESET                                           0x180004

/* Fields for register phy_dqs_timing_reg */

/* Field dqs_select_tsel_end definitions */
#define XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_end_POS                        8
#define XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_end_WIDTH                      4
#define XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_end_MASK                       (0xf << XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_end_POS)
#define XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_end_SET(x)                     (((x) & 0xf ) << XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_end_POS)
#define XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_end_CLEAR                      (~XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_end_MASK)

/* Field dqs_select_tsel_start definitions */
#define XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_start_POS                      12
#define XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_start_WIDTH                    4
#define XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_start_MASK                     (0xf << XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_start_POS)
#define XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_start_SET(x)                   (((x) & 0xf ) << XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_start_POS)
#define XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_start_CLEAR                    (~XSPI_PHY_phy_dqs_timing_reg__dqs_select_tsel_start_MASK)

/* Field phony_dqs_sel definitions */
#define XSPI_PHY_phy_dqs_timing_reg__phony_dqs_sel_POS                              16
#define XSPI_PHY_phy_dqs_timing_reg__phony_dqs_sel_WIDTH                            1
#define XSPI_PHY_phy_dqs_timing_reg__phony_dqs_sel_MASK                             (0x1 << XSPI_PHY_phy_dqs_timing_reg__phony_dqs_sel_POS)
#define XSPI_PHY_phy_dqs_timing_reg__phony_dqs_sel_SET(x)                           (((x) & 0x1 ) << XSPI_PHY_phy_dqs_timing_reg__phony_dqs_sel_POS)
#define XSPI_PHY_phy_dqs_timing_reg__phony_dqs_sel_CLEAR                            (~XSPI_PHY_phy_dqs_timing_reg__phony_dqs_sel_MASK)

/* Field use_phony_dqs definitions */
#define XSPI_PHY_phy_dqs_timing_reg__use_phony_dqs_POS                              20
#define XSPI_PHY_phy_dqs_timing_reg__use_phony_dqs_WIDTH                            1
#define XSPI_PHY_phy_dqs_timing_reg__use_phony_dqs_MASK                             (0x1 << XSPI_PHY_phy_dqs_timing_reg__use_phony_dqs_POS)
#define XSPI_PHY_phy_dqs_timing_reg__use_phony_dqs_SET(x)                           (((x) & 0x1 ) << XSPI_PHY_phy_dqs_timing_reg__use_phony_dqs_POS)
#define XSPI_PHY_phy_dqs_timing_reg__use_phony_dqs_CLEAR                            (~XSPI_PHY_phy_dqs_timing_reg__use_phony_dqs_MASK)

/* Field use_lpbk_dqs definitions */
#define XSPI_PHY_phy_dqs_timing_reg__use_lpbk_dqs_POS                               21
#define XSPI_PHY_phy_dqs_timing_reg__use_lpbk_dqs_WIDTH                             1
#define XSPI_PHY_phy_dqs_timing_reg__use_lpbk_dqs_MASK                              (0x1 << XSPI_PHY_phy_dqs_timing_reg__use_lpbk_dqs_POS)
#define XSPI_PHY_phy_dqs_timing_reg__use_lpbk_dqs_SET(x)                            (((x) & 0x1 ) << XSPI_PHY_phy_dqs_timing_reg__use_lpbk_dqs_POS)
#define XSPI_PHY_phy_dqs_timing_reg__use_lpbk_dqs_CLEAR                             (~XSPI_PHY_phy_dqs_timing_reg__use_lpbk_dqs_MASK)

/* Field use_ext_lpbk_dqs definitions */
#define XSPI_PHY_phy_dqs_timing_reg__use_ext_lpbk_dqs_POS                           22
#define XSPI_PHY_phy_dqs_timing_reg__use_ext_lpbk_dqs_WIDTH                         1
#define XSPI_PHY_phy_dqs_timing_reg__use_ext_lpbk_dqs_MASK                          (0x1 << XSPI_PHY_phy_dqs_timing_reg__use_ext_lpbk_dqs_POS)
#define XSPI_PHY_phy_dqs_timing_reg__use_ext_lpbk_dqs_SET(x)                        (((x) & 0x1 ) << XSPI_PHY_phy_dqs_timing_reg__use_ext_lpbk_dqs_POS)
#define XSPI_PHY_phy_dqs_timing_reg__use_ext_lpbk_dqs_CLEAR                         (~XSPI_PHY_phy_dqs_timing_reg__use_ext_lpbk_dqs_MASK)


/* Register phy_gate_lpbk_ctrl_reg */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg_OFFSET                                      0x2008
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg_SIZE                                        32
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg_RESET                                       0xd80000

/* Fields for register phy_gate_lpbk_ctrl_reg */

/* Field gate_cfg definitions */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_POS                               0
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_WIDTH                             4
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_MASK                              (0xf << XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_SET(x)                            (((x) & 0xf ) << XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_CLEAR                             (~XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_MASK)

/* Field gate_cfg_close definitions */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_close_POS                         4
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_close_WIDTH                       2
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_close_MASK                        (0x3 << XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_close_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_close_SET(x)                      (((x) & 0x3 ) << XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_close_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_close_CLEAR                       (~XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_close_MASK)

/* Field gate_cfg_always_on definitions */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_always_on_POS                     6
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_always_on_WIDTH                   1
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_always_on_MASK                    (0x1 << XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_always_on_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_always_on_SET(x)                  (((x) & 0x1 ) << XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_always_on_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_always_on_CLEAR                   (~XSPI_PHY_phy_gate_lpbk_ctrl_reg__gate_cfg_always_on_MASK)

/* Field lpbk_en definitions */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_en_POS                                8
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_en_WIDTH                              1
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_en_MASK                               (0x1 << XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_en_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_en_SET(x)                             (((x) & 0x1 ) << XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_en_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_en_CLEAR                              (~XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_en_MASK)

/* Field lpbk_internal definitions */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_internal_POS                          9
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_internal_WIDTH                        1
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_internal_MASK                         (0x1 << XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_internal_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_internal_SET(x)                       (((x) & 0x1 ) << XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_internal_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_internal_CLEAR                        (~XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_internal_MASK)

/* Field loopback_control definitions */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__loopback_control_POS                       10
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__loopback_control_WIDTH                     2
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__loopback_control_MASK                      (0x3 << XSPI_PHY_phy_gate_lpbk_ctrl_reg__loopback_control_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__loopback_control_SET(x)                    (((x) & 0x3 ) << XSPI_PHY_phy_gate_lpbk_ctrl_reg__loopback_control_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__loopback_control_CLEAR                     (~XSPI_PHY_phy_gate_lpbk_ctrl_reg__loopback_control_MASK)

/* Field lpbk_fail_muxsel definitions */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_fail_muxsel_POS                       12
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_fail_muxsel_WIDTH                     1
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_fail_muxsel_MASK                      (0x1 << XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_fail_muxsel_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_fail_muxsel_SET(x)                    (((x) & 0x1 ) << XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_fail_muxsel_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_fail_muxsel_CLEAR                     (~XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_fail_muxsel_MASK)

/* Field lpbk_err_check_timing definitions */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_err_check_timing_POS                  13
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_err_check_timing_WIDTH                3
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_err_check_timing_MASK                 (0x7 << XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_err_check_timing_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_err_check_timing_SET(x)               (((x) & 0x7 ) << XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_err_check_timing_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_err_check_timing_CLEAR                (~XSPI_PHY_phy_gate_lpbk_ctrl_reg__lpbk_err_check_timing_MASK)

/* Field rd_del_sel_empty definitions */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_empty_POS                       16
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_empty_WIDTH                     1
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_empty_MASK                      (0x1 << XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_empty_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_empty_SET(x)                    (((x) & 0x1 ) << XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_empty_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_empty_CLEAR                     (~XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_empty_MASK)

/* Field underrun_suppress definitions */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__underrun_suppress_POS                      18
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__underrun_suppress_WIDTH                    1
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__underrun_suppress_MASK                     (0x1 << XSPI_PHY_phy_gate_lpbk_ctrl_reg__underrun_suppress_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__underrun_suppress_SET(x)                   (((x) & 0x1 ) << XSPI_PHY_phy_gate_lpbk_ctrl_reg__underrun_suppress_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__underrun_suppress_CLEAR                    (~XSPI_PHY_phy_gate_lpbk_ctrl_reg__underrun_suppress_MASK)

/* Field rd_del_sel definitions */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_POS                             19
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_WIDTH                           5
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_MASK                            (0x1f << XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_SET(x)                          (((x) & 0x1f ) << XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_CLEAR                           (~XSPI_PHY_phy_gate_lpbk_ctrl_reg__rd_del_sel_MASK)

/* Field sync_method definitions */
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__sync_method_POS                            31
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__sync_method_WIDTH                          1
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__sync_method_MASK                           (0x1 << XSPI_PHY_phy_gate_lpbk_ctrl_reg__sync_method_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__sync_method_SET(x)                         (((x) & 0x1 ) << XSPI_PHY_phy_gate_lpbk_ctrl_reg__sync_method_POS)
#define XSPI_PHY_phy_gate_lpbk_ctrl_reg__sync_method_CLEAR                          (~XSPI_PHY_phy_gate_lpbk_ctrl_reg__sync_method_MASK)


/* Register phy_dll_master_ctrl_reg */
#define XSPI_PHY_phy_dll_master_ctrl_reg_OFFSET                                     0x200c
#define XSPI_PHY_phy_dll_master_ctrl_reg_SIZE                                       32
#define XSPI_PHY_phy_dll_master_ctrl_reg_RESET                                      0x800000

/* Fields for register phy_dll_master_ctrl_reg */

/* Field param_dll_start_point definitions */
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_start_point_POS                 0
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_start_point_WIDTH               8
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_start_point_MASK                (0xff << XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_start_point_POS)
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_start_point_SET(x)              (((x) & 0xff ) << XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_start_point_POS)
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_start_point_CLEAR               (~XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_start_point_MASK)

/* Field param_dll_lock_num definitions */
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_lock_num_POS                    16
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_lock_num_WIDTH                  3
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_lock_num_MASK                   (0x7 << XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_lock_num_POS)
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_lock_num_SET(x)                 (((x) & 0x7 ) << XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_lock_num_POS)
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_lock_num_CLEAR                  (~XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_lock_num_MASK)

/* Field param_phase_detect_sel definitions */
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_phase_detect_sel_POS                20
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_phase_detect_sel_WIDTH              3
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_phase_detect_sel_MASK               (0x7 << XSPI_PHY_phy_dll_master_ctrl_reg__param_phase_detect_sel_POS)
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_phase_detect_sel_SET(x)             (((x) & 0x7 ) << XSPI_PHY_phy_dll_master_ctrl_reg__param_phase_detect_sel_POS)
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_phase_detect_sel_CLEAR              (~XSPI_PHY_phy_dll_master_ctrl_reg__param_phase_detect_sel_MASK)

/* Field param_dll_bypass_mode definitions */
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_bypass_mode_POS                 23
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_bypass_mode_WIDTH               1
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_bypass_mode_MASK                (0x1 << XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_bypass_mode_POS)
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_bypass_mode_SET(x)              (((x) & 0x1 ) << XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_bypass_mode_POS)
#define XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_bypass_mode_CLEAR               (~XSPI_PHY_phy_dll_master_ctrl_reg__param_dll_bypass_mode_MASK)


/* Register phy_dll_slave_ctrl_reg */
#define XSPI_PHY_phy_dll_slave_ctrl_reg_OFFSET                                      0x2010
#define XSPI_PHY_phy_dll_slave_ctrl_reg_SIZE                                        32
#define XSPI_PHY_phy_dll_slave_ctrl_reg_RESET                                       0x0

/* Fields for register phy_dll_slave_ctrl_reg */

/* Field read_dqs_delay definitions */
#define XSPI_PHY_phy_dll_slave_ctrl_reg__read_dqs_delay_POS                         0
#define XSPI_PHY_phy_dll_slave_ctrl_reg__read_dqs_delay_WIDTH                       8
#define XSPI_PHY_phy_dll_slave_ctrl_reg__read_dqs_delay_MASK                        (0xff << XSPI_PHY_phy_dll_slave_ctrl_reg__read_dqs_delay_POS)
#define XSPI_PHY_phy_dll_slave_ctrl_reg__read_dqs_delay_SET(x)                      (((x) & 0xff ) << XSPI_PHY_phy_dll_slave_ctrl_reg__read_dqs_delay_POS)
#define XSPI_PHY_phy_dll_slave_ctrl_reg__read_dqs_delay_CLEAR                       (~XSPI_PHY_phy_dll_slave_ctrl_reg__read_dqs_delay_MASK)

/* Field clk_wr_delay definitions */
#define XSPI_PHY_phy_dll_slave_ctrl_reg__clk_wr_delay_POS                           8
#define XSPI_PHY_phy_dll_slave_ctrl_reg__clk_wr_delay_WIDTH                         8
#define XSPI_PHY_phy_dll_slave_ctrl_reg__clk_wr_delay_MASK                          (0xff << XSPI_PHY_phy_dll_slave_ctrl_reg__clk_wr_delay_POS)
#define XSPI_PHY_phy_dll_slave_ctrl_reg__clk_wr_delay_SET(x)                        (((x) & 0xff ) << XSPI_PHY_phy_dll_slave_ctrl_reg__clk_wr_delay_POS)
#define XSPI_PHY_phy_dll_slave_ctrl_reg__clk_wr_delay_CLEAR                         (~XSPI_PHY_phy_dll_slave_ctrl_reg__clk_wr_delay_MASK)


/* Register phy_ie_timing_reg */
#define XSPI_PHY_phy_ie_timing_reg_OFFSET                                           0x2014
#define XSPI_PHY_phy_ie_timing_reg_SIZE                                             32
#define XSPI_PHY_phy_ie_timing_reg_RESET                                            0x00100000

/* Fields for register phy_ie_timing_reg */

/* Field rddata_en_ie_dly definitions */
#define XSPI_PHY_phy_ie_timing_reg__rddata_en_ie_dly_POS                            0
#define XSPI_PHY_phy_ie_timing_reg__rddata_en_ie_dly_WIDTH                          4
#define XSPI_PHY_phy_ie_timing_reg__rddata_en_ie_dly_MASK                           (0xf << XSPI_PHY_phy_ie_timing_reg__rddata_en_ie_dly_POS)
#define XSPI_PHY_phy_ie_timing_reg__rddata_en_ie_dly_SET(x)                         (((x) & 0xf ) << XSPI_PHY_phy_ie_timing_reg__rddata_en_ie_dly_POS)
#define XSPI_PHY_phy_ie_timing_reg__rddata_en_ie_dly_CLEAR                          (~XSPI_PHY_phy_ie_timing_reg__rddata_en_ie_dly_MASK)

/* Field dqs_ie_stop definitions */
#define XSPI_PHY_phy_ie_timing_reg__dqs_ie_stop_POS                                 4
#define XSPI_PHY_phy_ie_timing_reg__dqs_ie_stop_WIDTH                               3
#define XSPI_PHY_phy_ie_timing_reg__dqs_ie_stop_MASK                                (0x7 << XSPI_PHY_phy_ie_timing_reg__dqs_ie_stop_POS)
#define XSPI_PHY_phy_ie_timing_reg__dqs_ie_stop_SET(x)                              (((x) & 0x7 ) << XSPI_PHY_phy_ie_timing_reg__dqs_ie_stop_POS)
#define XSPI_PHY_phy_ie_timing_reg__dqs_ie_stop_CLEAR                               (~XSPI_PHY_phy_ie_timing_reg__dqs_ie_stop_MASK)

/* Field dqs_ie_start definitions */
#define XSPI_PHY_phy_ie_timing_reg__dqs_ie_start_POS                                8
#define XSPI_PHY_phy_ie_timing_reg__dqs_ie_start_WIDTH                              3
#define XSPI_PHY_phy_ie_timing_reg__dqs_ie_start_MASK                               (0x7 << XSPI_PHY_phy_ie_timing_reg__dqs_ie_start_POS)
#define XSPI_PHY_phy_ie_timing_reg__dqs_ie_start_SET(x)                             (((x) & 0x7 ) << XSPI_PHY_phy_ie_timing_reg__dqs_ie_start_POS)
#define XSPI_PHY_phy_ie_timing_reg__dqs_ie_start_CLEAR                              (~XSPI_PHY_phy_ie_timing_reg__dqs_ie_start_MASK)

/* Field dq_ie_stop definitions */
#define XSPI_PHY_phy_ie_timing_reg__dq_ie_stop_POS                                  12
#define XSPI_PHY_phy_ie_timing_reg__dq_ie_stop_WIDTH                                3
#define XSPI_PHY_phy_ie_timing_reg__dq_ie_stop_MASK                                 (0x7 << XSPI_PHY_phy_ie_timing_reg__dq_ie_stop_POS)
#define XSPI_PHY_phy_ie_timing_reg__dq_ie_stop_SET(x)                               (((x) & 0x7 ) << XSPI_PHY_phy_ie_timing_reg__dq_ie_stop_POS)
#define XSPI_PHY_phy_ie_timing_reg__dq_ie_stop_CLEAR                                (~XSPI_PHY_phy_ie_timing_reg__dq_ie_stop_MASK)

/* Field dq_ie_start definitions */
#define XSPI_PHY_phy_ie_timing_reg__dq_ie_start_POS                                 16
#define XSPI_PHY_phy_ie_timing_reg__dq_ie_start_WIDTH                               3
#define XSPI_PHY_phy_ie_timing_reg__dq_ie_start_MASK                                (0x7 << XSPI_PHY_phy_ie_timing_reg__dq_ie_start_POS)
#define XSPI_PHY_phy_ie_timing_reg__dq_ie_start_SET(x)                              (((x) & 0x7 ) << XSPI_PHY_phy_ie_timing_reg__dq_ie_start_POS)
#define XSPI_PHY_phy_ie_timing_reg__dq_ie_start_CLEAR                               (~XSPI_PHY_phy_ie_timing_reg__dq_ie_start_MASK)

/* Field ie_always_on definitions */
#define XSPI_PHY_phy_ie_timing_reg__ie_always_on_POS                                20
#define XSPI_PHY_phy_ie_timing_reg__ie_always_on_WIDTH                              1
#define XSPI_PHY_phy_ie_timing_reg__ie_always_on_MASK                               (0x1 << XSPI_PHY_phy_ie_timing_reg__ie_always_on_POS)
#define XSPI_PHY_phy_ie_timing_reg__ie_always_on_SET(x)                             (((x) & 0x1 ) << XSPI_PHY_phy_ie_timing_reg__ie_always_on_POS)
#define XSPI_PHY_phy_ie_timing_reg__ie_always_on_CLEAR                              (~XSPI_PHY_phy_ie_timing_reg__ie_always_on_MASK)


/* Register phy_obs_reg_0 */
#define XSPI_PHY_phy_obs_reg_0_OFFSET                                               0x2018
#define XSPI_PHY_phy_obs_reg_0_SIZE                                                 32
#define XSPI_PHY_phy_obs_reg_0_RESET                                                0x0

/* Fields for register phy_obs_reg_0 */

/* Field lpbk_status definitions */
#define XSPI_PHY_phy_obs_reg_0__lpbk_status_POS                                     0
#define XSPI_PHY_phy_obs_reg_0__lpbk_status_WIDTH                                   2
#define XSPI_PHY_phy_obs_reg_0__lpbk_status_MASK                                    (0x3 << XSPI_PHY_phy_obs_reg_0__lpbk_status_POS)
#define XSPI_PHY_phy_obs_reg_0__lpbk_status_SET(x)                                  (((x) & 0x3 ) << XSPI_PHY_phy_obs_reg_0__lpbk_status_POS)
#define XSPI_PHY_phy_obs_reg_0__lpbk_status_CLEAR                                   (~XSPI_PHY_phy_obs_reg_0__lpbk_status_MASK)

/* Field lpbk_dq_data definitions */
#define XSPI_PHY_phy_obs_reg_0__lpbk_dq_data_POS                                    8
#define XSPI_PHY_phy_obs_reg_0__lpbk_dq_data_WIDTH                                  16
#define XSPI_PHY_phy_obs_reg_0__lpbk_dq_data_MASK                                   (0xffff << XSPI_PHY_phy_obs_reg_0__lpbk_dq_data_POS)
#define XSPI_PHY_phy_obs_reg_0__lpbk_dq_data_SET(x)                                 (((x) & 0xffff ) << XSPI_PHY_phy_obs_reg_0__lpbk_dq_data_POS)
#define XSPI_PHY_phy_obs_reg_0__lpbk_dq_data_CLEAR                                  (~XSPI_PHY_phy_obs_reg_0__lpbk_dq_data_MASK)

/* Field dqs_underrun definitions */
#define XSPI_PHY_phy_obs_reg_0__dqs_underrun_POS                                    24
#define XSPI_PHY_phy_obs_reg_0__dqs_underrun_WIDTH                                  1
#define XSPI_PHY_phy_obs_reg_0__dqs_underrun_MASK                                   (0x1 << XSPI_PHY_phy_obs_reg_0__dqs_underrun_POS)
#define XSPI_PHY_phy_obs_reg_0__dqs_underrun_SET(x)                                 (((x) & 0x1 ) << XSPI_PHY_phy_obs_reg_0__dqs_underrun_POS)
#define XSPI_PHY_phy_obs_reg_0__dqs_underrun_CLEAR                                  (~XSPI_PHY_phy_obs_reg_0__dqs_underrun_MASK)

/* Field dqs_overflow definitions */
#define XSPI_PHY_phy_obs_reg_0__dqs_overflow_POS                                    25
#define XSPI_PHY_phy_obs_reg_0__dqs_overflow_WIDTH                                  1
#define XSPI_PHY_phy_obs_reg_0__dqs_overflow_MASK                                   (0x1 << XSPI_PHY_phy_obs_reg_0__dqs_overflow_POS)
#define XSPI_PHY_phy_obs_reg_0__dqs_overflow_SET(x)                                 (((x) & 0x1 ) << XSPI_PHY_phy_obs_reg_0__dqs_overflow_POS)
#define XSPI_PHY_phy_obs_reg_0__dqs_overflow_CLEAR                                  (~XSPI_PHY_phy_obs_reg_0__dqs_overflow_MASK)


/* Register phy_dll_obs_reg_0 */
#define XSPI_PHY_phy_dll_obs_reg_0_OFFSET                                           0x201c
#define XSPI_PHY_phy_dll_obs_reg_0_SIZE                                             32
#define XSPI_PHY_phy_dll_obs_reg_0_RESET                                            0x0

/* Fields for register phy_dll_obs_reg_0 */

/* Field dll_lock definitions */
#define XSPI_PHY_phy_dll_obs_reg_0__dll_lock_POS                                    0
#define XSPI_PHY_phy_dll_obs_reg_0__dll_lock_WIDTH                                  1
#define XSPI_PHY_phy_dll_obs_reg_0__dll_lock_MASK                                   (0x1 << XSPI_PHY_phy_dll_obs_reg_0__dll_lock_POS)
#define XSPI_PHY_phy_dll_obs_reg_0__dll_lock_SET(x)                                 (((x) & 0x1 ) << XSPI_PHY_phy_dll_obs_reg_0__dll_lock_POS)
#define XSPI_PHY_phy_dll_obs_reg_0__dll_lock_CLEAR                                  (~XSPI_PHY_phy_dll_obs_reg_0__dll_lock_MASK)

/* Field dll_locked_mode definitions */
#define XSPI_PHY_phy_dll_obs_reg_0__dll_locked_mode_POS                             1
#define XSPI_PHY_phy_dll_obs_reg_0__dll_locked_mode_WIDTH                           2
#define XSPI_PHY_phy_dll_obs_reg_0__dll_locked_mode_MASK                            (0x3 << XSPI_PHY_phy_dll_obs_reg_0__dll_locked_mode_POS)
#define XSPI_PHY_phy_dll_obs_reg_0__dll_locked_mode_SET(x)                          (((x) & 0x3 ) << XSPI_PHY_phy_dll_obs_reg_0__dll_locked_mode_POS)
#define XSPI_PHY_phy_dll_obs_reg_0__dll_locked_mode_CLEAR                           (~XSPI_PHY_phy_dll_obs_reg_0__dll_locked_mode_MASK)

/* Field dll_unlock_cnt definitions */
#define XSPI_PHY_phy_dll_obs_reg_0__dll_unlock_cnt_POS                              3
#define XSPI_PHY_phy_dll_obs_reg_0__dll_unlock_cnt_WIDTH                            5
#define XSPI_PHY_phy_dll_obs_reg_0__dll_unlock_cnt_MASK                             (0x1f << XSPI_PHY_phy_dll_obs_reg_0__dll_unlock_cnt_POS)
#define XSPI_PHY_phy_dll_obs_reg_0__dll_unlock_cnt_SET(x)                           (((x) & 0x1f ) << XSPI_PHY_phy_dll_obs_reg_0__dll_unlock_cnt_POS)
#define XSPI_PHY_phy_dll_obs_reg_0__dll_unlock_cnt_CLEAR                            (~XSPI_PHY_phy_dll_obs_reg_0__dll_unlock_cnt_MASK)

/* Field dll_lock_value definitions */
#define XSPI_PHY_phy_dll_obs_reg_0__dll_lock_value_POS                              8
#define XSPI_PHY_phy_dll_obs_reg_0__dll_lock_value_WIDTH                            8
#define XSPI_PHY_phy_dll_obs_reg_0__dll_lock_value_MASK                             (0xff << XSPI_PHY_phy_dll_obs_reg_0__dll_lock_value_POS)
#define XSPI_PHY_phy_dll_obs_reg_0__dll_lock_value_SET(x)                           (((x) & 0xff ) << XSPI_PHY_phy_dll_obs_reg_0__dll_lock_value_POS)
#define XSPI_PHY_phy_dll_obs_reg_0__dll_lock_value_CLEAR                            (~XSPI_PHY_phy_dll_obs_reg_0__dll_lock_value_MASK)

/* Field lock_dec_dbg definitions */
#define XSPI_PHY_phy_dll_obs_reg_0__lock_dec_dbg_POS                                16
#define XSPI_PHY_phy_dll_obs_reg_0__lock_dec_dbg_WIDTH                              8
#define XSPI_PHY_phy_dll_obs_reg_0__lock_dec_dbg_MASK                               (0xff << XSPI_PHY_phy_dll_obs_reg_0__lock_dec_dbg_POS)
#define XSPI_PHY_phy_dll_obs_reg_0__lock_dec_dbg_SET(x)                             (((x) & 0xff ) << XSPI_PHY_phy_dll_obs_reg_0__lock_dec_dbg_POS)
#define XSPI_PHY_phy_dll_obs_reg_0__lock_dec_dbg_CLEAR                              (~XSPI_PHY_phy_dll_obs_reg_0__lock_dec_dbg_MASK)

/* Field lock_inc_dbg definitions */
#define XSPI_PHY_phy_dll_obs_reg_0__lock_inc_dbg_POS                                24
#define XSPI_PHY_phy_dll_obs_reg_0__lock_inc_dbg_WIDTH                              8
#define XSPI_PHY_phy_dll_obs_reg_0__lock_inc_dbg_MASK                               (0xff << XSPI_PHY_phy_dll_obs_reg_0__lock_inc_dbg_POS)
#define XSPI_PHY_phy_dll_obs_reg_0__lock_inc_dbg_SET(x)                             (((x) & 0xff ) << XSPI_PHY_phy_dll_obs_reg_0__lock_inc_dbg_POS)
#define XSPI_PHY_phy_dll_obs_reg_0__lock_inc_dbg_CLEAR                              (~XSPI_PHY_phy_dll_obs_reg_0__lock_inc_dbg_MASK)


/* Register phy_dll_obs_reg_1 */
#define XSPI_PHY_phy_dll_obs_reg_1_OFFSET                                           0x2020
#define XSPI_PHY_phy_dll_obs_reg_1_SIZE                                             32
#define XSPI_PHY_phy_dll_obs_reg_1_RESET                                            0x0

/* Fields for register phy_dll_obs_reg_1 */

/* Field decoder_out_rd definitions */
#define XSPI_PHY_phy_dll_obs_reg_1__decoder_out_rd_POS                              0
#define XSPI_PHY_phy_dll_obs_reg_1__decoder_out_rd_WIDTH                            8
#define XSPI_PHY_phy_dll_obs_reg_1__decoder_out_rd_MASK                             (0xff << XSPI_PHY_phy_dll_obs_reg_1__decoder_out_rd_POS)
#define XSPI_PHY_phy_dll_obs_reg_1__decoder_out_rd_SET(x)                           (((x) & 0xff ) << XSPI_PHY_phy_dll_obs_reg_1__decoder_out_rd_POS)
#define XSPI_PHY_phy_dll_obs_reg_1__decoder_out_rd_CLEAR                            (~XSPI_PHY_phy_dll_obs_reg_1__decoder_out_rd_MASK)

/* Field decoder_out_wr definitions */
#define XSPI_PHY_phy_dll_obs_reg_1__decoder_out_wr_POS                              16
#define XSPI_PHY_phy_dll_obs_reg_1__decoder_out_wr_WIDTH                            8
#define XSPI_PHY_phy_dll_obs_reg_1__decoder_out_wr_MASK                             (0xff << XSPI_PHY_phy_dll_obs_reg_1__decoder_out_wr_POS)
#define XSPI_PHY_phy_dll_obs_reg_1__decoder_out_wr_SET(x)                           (((x) & 0xff ) << XSPI_PHY_phy_dll_obs_reg_1__decoder_out_wr_POS)
#define XSPI_PHY_phy_dll_obs_reg_1__decoder_out_wr_CLEAR                            (~XSPI_PHY_phy_dll_obs_reg_1__decoder_out_wr_MASK)


/* Register phy_static_togg_reg */
#define XSPI_PHY_phy_static_togg_reg_OFFSET                                         0x2028
#define XSPI_PHY_phy_static_togg_reg_SIZE                                           32
#define XSPI_PHY_phy_static_togg_reg_RESET                                          0x0

/* Fields for register phy_static_togg_reg */

/* Field static_tog_clk_div definitions */
#define XSPI_PHY_phy_static_togg_reg__static_tog_clk_div_POS                        0
#define XSPI_PHY_phy_static_togg_reg__static_tog_clk_div_WIDTH                      16
#define XSPI_PHY_phy_static_togg_reg__static_tog_clk_div_MASK                       (0xffff << XSPI_PHY_phy_static_togg_reg__static_tog_clk_div_POS)
#define XSPI_PHY_phy_static_togg_reg__static_tog_clk_div_SET(x)                     (((x) & 0xffff ) << XSPI_PHY_phy_static_togg_reg__static_tog_clk_div_POS)
#define XSPI_PHY_phy_static_togg_reg__static_tog_clk_div_CLEAR                      (~XSPI_PHY_phy_static_togg_reg__static_tog_clk_div_MASK)

/* Field static_togg_global_enable definitions */
#define XSPI_PHY_phy_static_togg_reg__static_togg_global_enable_POS                 16
#define XSPI_PHY_phy_static_togg_reg__static_togg_global_enable_WIDTH               1
#define XSPI_PHY_phy_static_togg_reg__static_togg_global_enable_MASK                (0x1 << XSPI_PHY_phy_static_togg_reg__static_togg_global_enable_POS)
#define XSPI_PHY_phy_static_togg_reg__static_togg_global_enable_SET(x)              (((x) & 0x1 ) << XSPI_PHY_phy_static_togg_reg__static_togg_global_enable_POS)
#define XSPI_PHY_phy_static_togg_reg__static_togg_global_enable_CLEAR               (~XSPI_PHY_phy_static_togg_reg__static_togg_global_enable_MASK)

/* Field static_togg_enable definitions */
#define XSPI_PHY_phy_static_togg_reg__static_togg_enable_POS                        20
#define XSPI_PHY_phy_static_togg_reg__static_togg_enable_WIDTH                      3
#define XSPI_PHY_phy_static_togg_reg__static_togg_enable_MASK                       (0x7 << XSPI_PHY_phy_static_togg_reg__static_togg_enable_POS)
#define XSPI_PHY_phy_static_togg_reg__static_togg_enable_SET(x)                     (((x) & 0x7 ) << XSPI_PHY_phy_static_togg_reg__static_togg_enable_POS)
#define XSPI_PHY_phy_static_togg_reg__static_togg_enable_CLEAR                      (~XSPI_PHY_phy_static_togg_reg__static_togg_enable_MASK)


/* Register phy_wr_deskew_pd_ctrl_0_reg */
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg_OFFSET                                 0x2034
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg_SIZE                                   32
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg_RESET                                  0x0

/* Fields for register phy_wr_deskew_pd_ctrl_0_reg */

/* Field dq_phase_detect_sel definitions */
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_phase_detect_sel_POS               0
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_phase_detect_sel_WIDTH             3
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_phase_detect_sel_MASK              (0x7 << XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_phase_detect_sel_POS)
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_phase_detect_sel_SET(x)            (((x) & 0x7 ) << XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_phase_detect_sel_POS)
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_phase_detect_sel_CLEAR             (~XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_phase_detect_sel_MASK)

/* Field dq_sw_half_cycle_shift definitions */
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_half_cycle_shift_POS            4
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_half_cycle_shift_WIDTH          1
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_half_cycle_shift_MASK           (0x1 << XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_half_cycle_shift_POS)
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_half_cycle_shift_SET(x)         (((x) & 0x1 ) << XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_half_cycle_shift_POS)
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_half_cycle_shift_CLEAR          (~XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_half_cycle_shift_MASK)

/* Field dq_en_sw_half_cycle definitions */
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_en_sw_half_cycle_POS               5
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_en_sw_half_cycle_WIDTH             1
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_en_sw_half_cycle_MASK              (0x1 << XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_en_sw_half_cycle_POS)
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_en_sw_half_cycle_SET(x)            (((x) & 0x1 ) << XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_en_sw_half_cycle_POS)
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_en_sw_half_cycle_CLEAR             (~XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_en_sw_half_cycle_MASK)

/* Field dq_sw_dq_phase_bypass definitions */
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_dq_phase_bypass_POS             6
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_dq_phase_bypass_WIDTH           1
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_dq_phase_bypass_MASK            (0x1 << XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_dq_phase_bypass_POS)
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_dq_phase_bypass_SET(x)          (((x) & 0x1 ) << XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_dq_phase_bypass_POS)
#define XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_dq_phase_bypass_CLEAR           (~XSPI_PHY_phy_wr_deskew_pd_ctrl_0_reg__dq_sw_dq_phase_bypass_MASK)


/* Register phy_version_reg */
#define XSPI_PHY_phy_version_reg_OFFSET                                             0x2070
#define XSPI_PHY_phy_version_reg_SIZE                                               32
#define XSPI_PHY_phy_version_reg_RESET                                              0x61820007

/* Fields for register phy_version_reg */

/* Field phy_rev definitions */
#define XSPI_PHY_phy_version_reg__phy_rev_POS                                       0
#define XSPI_PHY_phy_version_reg__phy_rev_WIDTH                                     8
#define XSPI_PHY_phy_version_reg__phy_rev_MASK                                      (0xff << XSPI_PHY_phy_version_reg__phy_rev_POS)
#define XSPI_PHY_phy_version_reg__phy_rev_SET(x)                                    (((x) & 0xff ) << XSPI_PHY_phy_version_reg__phy_rev_POS)
#define XSPI_PHY_phy_version_reg__phy_rev_CLEAR                                     (~XSPI_PHY_phy_version_reg__phy_rev_MASK)

/* Field phy_fix definitions */
#define XSPI_PHY_phy_version_reg__phy_fix_POS                                       8
#define XSPI_PHY_phy_version_reg__phy_fix_WIDTH                                     8
#define XSPI_PHY_phy_version_reg__phy_fix_MASK                                      (0xff << XSPI_PHY_phy_version_reg__phy_fix_POS)
#define XSPI_PHY_phy_version_reg__phy_fix_SET(x)                                    (((x) & 0xff ) << XSPI_PHY_phy_version_reg__phy_fix_POS)
#define XSPI_PHY_phy_version_reg__phy_fix_CLEAR                                     (~XSPI_PHY_phy_version_reg__phy_fix_MASK)

/* Field combo_phy_magic_number definitions */
#define XSPI_PHY_phy_version_reg__combo_phy_magic_number_POS                        16
#define XSPI_PHY_phy_version_reg__combo_phy_magic_number_WIDTH                      16
#define XSPI_PHY_phy_version_reg__combo_phy_magic_number_MASK                       (0xffff << XSPI_PHY_phy_version_reg__combo_phy_magic_number_POS)
#define XSPI_PHY_phy_version_reg__combo_phy_magic_number_SET(x)                     (((x) & 0xffff ) << XSPI_PHY_phy_version_reg__combo_phy_magic_number_POS)
#define XSPI_PHY_phy_version_reg__combo_phy_magic_number_CLEAR                      (~XSPI_PHY_phy_version_reg__combo_phy_magic_number_MASK)


/* Register phy_features_reg */
#define XSPI_PHY_phy_features_reg_OFFSET                                            0x2074
#define XSPI_PHY_phy_features_reg_SIZE                                              32
#define XSPI_PHY_phy_features_reg_RESET                                             0x19e8

/* Fields for register phy_features_reg */

/* Field onfi_40 definitions */
#define XSPI_PHY_phy_features_reg__onfi_40_POS                                      0
#define XSPI_PHY_phy_features_reg__onfi_40_WIDTH                                    1
#define XSPI_PHY_phy_features_reg__onfi_40_MASK                                     (0x1 << XSPI_PHY_phy_features_reg__onfi_40_POS)
#define XSPI_PHY_phy_features_reg__onfi_40_SET(x)                                   (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__onfi_40_POS)
#define XSPI_PHY_phy_features_reg__onfi_40_CLEAR                                    (~XSPI_PHY_phy_features_reg__onfi_40_MASK)

/* Field onfi_41 definitions */
#define XSPI_PHY_phy_features_reg__onfi_41_POS                                      1
#define XSPI_PHY_phy_features_reg__onfi_41_WIDTH                                    1
#define XSPI_PHY_phy_features_reg__onfi_41_MASK                                     (0x1 << XSPI_PHY_phy_features_reg__onfi_41_POS)
#define XSPI_PHY_phy_features_reg__onfi_41_SET(x)                                   (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__onfi_41_POS)
#define XSPI_PHY_phy_features_reg__onfi_41_CLEAR                                    (~XSPI_PHY_phy_features_reg__onfi_41_MASK)

/* Field sdr_16bit definitions */
#define XSPI_PHY_phy_features_reg__sdr_16bit_POS                                    2
#define XSPI_PHY_phy_features_reg__sdr_16bit_WIDTH                                  1
#define XSPI_PHY_phy_features_reg__sdr_16bit_MASK                                   (0x1 << XSPI_PHY_phy_features_reg__sdr_16bit_POS)
#define XSPI_PHY_phy_features_reg__sdr_16bit_SET(x)                                 (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__sdr_16bit_POS)
#define XSPI_PHY_phy_features_reg__sdr_16bit_CLEAR                                  (~XSPI_PHY_phy_features_reg__sdr_16bit_MASK)

/* Field xspi definitions */
#define XSPI_PHY_phy_features_reg__xspi_POS                                         3
#define XSPI_PHY_phy_features_reg__xspi_WIDTH                                       1
#define XSPI_PHY_phy_features_reg__xspi_MASK                                        (0x1 << XSPI_PHY_phy_features_reg__xspi_POS)
#define XSPI_PHY_phy_features_reg__xspi_SET(x)                                      (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__xspi_POS)
#define XSPI_PHY_phy_features_reg__xspi_CLEAR                                       (~XSPI_PHY_phy_features_reg__xspi_MASK)

/* Field sd_emmc definitions */
#define XSPI_PHY_phy_features_reg__sd_emmc_POS                                      4
#define XSPI_PHY_phy_features_reg__sd_emmc_WIDTH                                    1
#define XSPI_PHY_phy_features_reg__sd_emmc_MASK                                     (0x1 << XSPI_PHY_phy_features_reg__sd_emmc_POS)
#define XSPI_PHY_phy_features_reg__sd_emmc_SET(x)                                   (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__sd_emmc_POS)
#define XSPI_PHY_phy_features_reg__sd_emmc_CLEAR                                    (~XSPI_PHY_phy_features_reg__sd_emmc_MASK)

/* Field bank_num definitions */
#define XSPI_PHY_phy_features_reg__bank_num_POS                                     5
#define XSPI_PHY_phy_features_reg__bank_num_WIDTH                                   2
#define XSPI_PHY_phy_features_reg__bank_num_MASK                                    (0x3 << XSPI_PHY_phy_features_reg__bank_num_POS)
#define XSPI_PHY_phy_features_reg__bank_num_SET(x)                                  (((x) & 0x3 ) << XSPI_PHY_phy_features_reg__bank_num_POS)
#define XSPI_PHY_phy_features_reg__bank_num_CLEAR                                   (~XSPI_PHY_phy_features_reg__bank_num_MASK)

/* Field dll_tap_num definitions */
#define XSPI_PHY_phy_features_reg__dll_tap_num_POS                                  7
#define XSPI_PHY_phy_features_reg__dll_tap_num_WIDTH                                1
#define XSPI_PHY_phy_features_reg__dll_tap_num_MASK                                 (0x1 << XSPI_PHY_phy_features_reg__dll_tap_num_POS)
#define XSPI_PHY_phy_features_reg__dll_tap_num_SET(x)                               (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__dll_tap_num_POS)
#define XSPI_PHY_phy_features_reg__dll_tap_num_CLEAR                                (~XSPI_PHY_phy_features_reg__dll_tap_num_MASK)

/* Field aging definitions */
#define XSPI_PHY_phy_features_reg__aging_POS                                        8
#define XSPI_PHY_phy_features_reg__aging_WIDTH                                      1
#define XSPI_PHY_phy_features_reg__aging_MASK                                       (0x1 << XSPI_PHY_phy_features_reg__aging_POS)
#define XSPI_PHY_phy_features_reg__aging_SET(x)                                     (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__aging_POS)
#define XSPI_PHY_phy_features_reg__aging_CLEAR                                      (~XSPI_PHY_phy_features_reg__aging_MASK)

/* Field dfi_clock_ratio definitions */
#define XSPI_PHY_phy_features_reg__dfi_clock_ratio_POS                              9
#define XSPI_PHY_phy_features_reg__dfi_clock_ratio_WIDTH                            1
#define XSPI_PHY_phy_features_reg__dfi_clock_ratio_MASK                             (0x1 << XSPI_PHY_phy_features_reg__dfi_clock_ratio_POS)
#define XSPI_PHY_phy_features_reg__dfi_clock_ratio_SET(x)                           (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__dfi_clock_ratio_POS)
#define XSPI_PHY_phy_features_reg__dfi_clock_ratio_CLEAR                            (~XSPI_PHY_phy_features_reg__dfi_clock_ratio_MASK)

/* Field per_bit_deskew definitions */
#define XSPI_PHY_phy_features_reg__per_bit_deskew_POS                               10
#define XSPI_PHY_phy_features_reg__per_bit_deskew_WIDTH                             1
#define XSPI_PHY_phy_features_reg__per_bit_deskew_MASK                              (0x1 << XSPI_PHY_phy_features_reg__per_bit_deskew_POS)
#define XSPI_PHY_phy_features_reg__per_bit_deskew_SET(x)                            (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__per_bit_deskew_POS)
#define XSPI_PHY_phy_features_reg__per_bit_deskew_CLEAR                             (~XSPI_PHY_phy_features_reg__per_bit_deskew_MASK)

/* Field reg_intf definitions */
#define XSPI_PHY_phy_features_reg__reg_intf_POS                                     11
#define XSPI_PHY_phy_features_reg__reg_intf_WIDTH                                   1
#define XSPI_PHY_phy_features_reg__reg_intf_MASK                                    (0x1 << XSPI_PHY_phy_features_reg__reg_intf_POS)
#define XSPI_PHY_phy_features_reg__reg_intf_SET(x)                                  (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__reg_intf_POS)
#define XSPI_PHY_phy_features_reg__reg_intf_CLEAR                                   (~XSPI_PHY_phy_features_reg__reg_intf_MASK)

/* Field ext_lpbk_dqs definitions */
#define XSPI_PHY_phy_features_reg__ext_lpbk_dqs_POS                                 12
#define XSPI_PHY_phy_features_reg__ext_lpbk_dqs_WIDTH                               1
#define XSPI_PHY_phy_features_reg__ext_lpbk_dqs_MASK                                (0x1 << XSPI_PHY_phy_features_reg__ext_lpbk_dqs_POS)
#define XSPI_PHY_phy_features_reg__ext_lpbk_dqs_SET(x)                              (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__ext_lpbk_dqs_POS)
#define XSPI_PHY_phy_features_reg__ext_lpbk_dqs_CLEAR                               (~XSPI_PHY_phy_features_reg__ext_lpbk_dqs_MASK)

/* Field jtag_sup definitions */
#define XSPI_PHY_phy_features_reg__jtag_sup_POS                                     13
#define XSPI_PHY_phy_features_reg__jtag_sup_WIDTH                                   1
#define XSPI_PHY_phy_features_reg__jtag_sup_MASK                                    (0x1 << XSPI_PHY_phy_features_reg__jtag_sup_POS)
#define XSPI_PHY_phy_features_reg__jtag_sup_SET(x)                                  (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__jtag_sup_POS)
#define XSPI_PHY_phy_features_reg__jtag_sup_CLEAR                                   (~XSPI_PHY_phy_features_reg__jtag_sup_MASK)

/* Field pll_sup definitions */
#define XSPI_PHY_phy_features_reg__pll_sup_POS                                      14
#define XSPI_PHY_phy_features_reg__pll_sup_WIDTH                                    1
#define XSPI_PHY_phy_features_reg__pll_sup_MASK                                     (0x1 << XSPI_PHY_phy_features_reg__pll_sup_POS)
#define XSPI_PHY_phy_features_reg__pll_sup_SET(x)                                   (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__pll_sup_POS)
#define XSPI_PHY_phy_features_reg__pll_sup_CLEAR                                    (~XSPI_PHY_phy_features_reg__pll_sup_MASK)

/* Field asf_sup definitions */
#define XSPI_PHY_phy_features_reg__asf_sup_POS                                      15
#define XSPI_PHY_phy_features_reg__asf_sup_WIDTH                                    1
#define XSPI_PHY_phy_features_reg__asf_sup_MASK                                     (0x1 << XSPI_PHY_phy_features_reg__asf_sup_POS)
#define XSPI_PHY_phy_features_reg__asf_sup_SET(x)                                   (((x) & 0x1 ) << XSPI_PHY_phy_features_reg__asf_sup_POS)
#define XSPI_PHY_phy_features_reg__asf_sup_CLEAR                                    (~XSPI_PHY_phy_features_reg__asf_sup_MASK)


/* Register phy_ctrl_reg */
#define XSPI_PHY_phy_ctrl_reg_OFFSET                                                0x2080
#define XSPI_PHY_phy_ctrl_reg_SIZE                                                  32
#define XSPI_PHY_phy_ctrl_reg_RESET                                                 0x4180

/* Fields for register phy_ctrl_reg */

/* Field ctrl_clkperiod_delay definitions */
#define XSPI_PHY_phy_ctrl_reg__ctrl_clkperiod_delay_POS                             0
#define XSPI_PHY_phy_ctrl_reg__ctrl_clkperiod_delay_WIDTH                           1
#define XSPI_PHY_phy_ctrl_reg__ctrl_clkperiod_delay_MASK                            (0x1 << XSPI_PHY_phy_ctrl_reg__ctrl_clkperiod_delay_POS)
#define XSPI_PHY_phy_ctrl_reg__ctrl_clkperiod_delay_SET(x)                          (((x) & 0x1 ) << XSPI_PHY_phy_ctrl_reg__ctrl_clkperiod_delay_POS)
#define XSPI_PHY_phy_ctrl_reg__ctrl_clkperiod_delay_CLEAR                           (~XSPI_PHY_phy_ctrl_reg__ctrl_clkperiod_delay_MASK)

/* Field phony_dqs_timing definitions */
#define XSPI_PHY_phy_ctrl_reg__phony_dqs_timing_POS                                 4
#define XSPI_PHY_phy_ctrl_reg__phony_dqs_timing_WIDTH                               5
#define XSPI_PHY_phy_ctrl_reg__phony_dqs_timing_MASK                                (0x1f << XSPI_PHY_phy_ctrl_reg__phony_dqs_timing_POS)
#define XSPI_PHY_phy_ctrl_reg__phony_dqs_timing_SET(x)                              (((x) & 0x1f ) << XSPI_PHY_phy_ctrl_reg__phony_dqs_timing_POS)
#define XSPI_PHY_phy_ctrl_reg__phony_dqs_timing_CLEAR                               (~XSPI_PHY_phy_ctrl_reg__phony_dqs_timing_MASK)


/* Register phy_tsel_reg */
#define XSPI_PHY_phy_tsel_reg_OFFSET                                                0x2084
#define XSPI_PHY_phy_tsel_reg_SIZE                                                  32
#define XSPI_PHY_phy_tsel_reg_RESET                                                 0x0

/* Fields for register phy_tsel_reg */

/* Field tsel_rd_value_dqs definitions */
#define XSPI_PHY_phy_tsel_reg__tsel_rd_value_dqs_POS                                8
#define XSPI_PHY_phy_tsel_reg__tsel_rd_value_dqs_WIDTH                              4
#define XSPI_PHY_phy_tsel_reg__tsel_rd_value_dqs_MASK                               (0xf << XSPI_PHY_phy_tsel_reg__tsel_rd_value_dqs_POS)
#define XSPI_PHY_phy_tsel_reg__tsel_rd_value_dqs_SET(x)                             (((x) & 0xf ) << XSPI_PHY_phy_tsel_reg__tsel_rd_value_dqs_POS)
#define XSPI_PHY_phy_tsel_reg__tsel_rd_value_dqs_CLEAR                              (~XSPI_PHY_phy_tsel_reg__tsel_rd_value_dqs_MASK)

/* Field tsel_off_value_dqs definitions */
#define XSPI_PHY_phy_tsel_reg__tsel_off_value_dqs_POS                               12
#define XSPI_PHY_phy_tsel_reg__tsel_off_value_dqs_WIDTH                             4
#define XSPI_PHY_phy_tsel_reg__tsel_off_value_dqs_MASK                              (0xf << XSPI_PHY_phy_tsel_reg__tsel_off_value_dqs_POS)
#define XSPI_PHY_phy_tsel_reg__tsel_off_value_dqs_SET(x)                            (((x) & 0xf ) << XSPI_PHY_phy_tsel_reg__tsel_off_value_dqs_POS)
#define XSPI_PHY_phy_tsel_reg__tsel_off_value_dqs_CLEAR                             (~XSPI_PHY_phy_tsel_reg__tsel_off_value_dqs_MASK)

/* Field tsel_rd_value_data definitions */
#define XSPI_PHY_phy_tsel_reg__tsel_rd_value_data_POS                               16
#define XSPI_PHY_phy_tsel_reg__tsel_rd_value_data_WIDTH                             4
#define XSPI_PHY_phy_tsel_reg__tsel_rd_value_data_MASK                              (0xf << XSPI_PHY_phy_tsel_reg__tsel_rd_value_data_POS)
#define XSPI_PHY_phy_tsel_reg__tsel_rd_value_data_SET(x)                            (((x) & 0xf ) << XSPI_PHY_phy_tsel_reg__tsel_rd_value_data_POS)
#define XSPI_PHY_phy_tsel_reg__tsel_rd_value_data_CLEAR                             (~XSPI_PHY_phy_tsel_reg__tsel_rd_value_data_MASK)

/* Field tsel_off_value_data definitions */
#define XSPI_PHY_phy_tsel_reg__tsel_off_value_data_POS                              20
#define XSPI_PHY_phy_tsel_reg__tsel_off_value_data_WIDTH                            4
#define XSPI_PHY_phy_tsel_reg__tsel_off_value_data_MASK                             (0xf << XSPI_PHY_phy_tsel_reg__tsel_off_value_data_POS)
#define XSPI_PHY_phy_tsel_reg__tsel_off_value_data_SET(x)                           (((x) & 0xf ) << XSPI_PHY_phy_tsel_reg__tsel_off_value_data_POS)
#define XSPI_PHY_phy_tsel_reg__tsel_off_value_data_CLEAR                            (~XSPI_PHY_phy_tsel_reg__tsel_off_value_data_MASK)


/* Register phy_gpio_ctrl_0 */
#define XSPI_PHY_phy_gpio_ctrl_0_OFFSET                                             0x2088
#define XSPI_PHY_phy_gpio_ctrl_0_SIZE                                               32
#define XSPI_PHY_phy_gpio_ctrl_0_RESET                                              0x0

/* Fields for register phy_gpio_ctrl_0 */

/* Field phy_gpio_ctrl_0_value definitions */
#define XSPI_PHY_phy_gpio_ctrl_0__phy_gpio_ctrl_0_value_POS                         0
#define XSPI_PHY_phy_gpio_ctrl_0__phy_gpio_ctrl_0_value_WIDTH                       32
#define XSPI_PHY_phy_gpio_ctrl_0__phy_gpio_ctrl_0_value_MASK                        (0xffffffff << XSPI_PHY_phy_gpio_ctrl_0__phy_gpio_ctrl_0_value_POS)
#define XSPI_PHY_phy_gpio_ctrl_0__phy_gpio_ctrl_0_value_SET(x)                      (((x) & 0xffffffff ) << XSPI_PHY_phy_gpio_ctrl_0__phy_gpio_ctrl_0_value_POS)
#define XSPI_PHY_phy_gpio_ctrl_0__phy_gpio_ctrl_0_value_CLEAR                       (~XSPI_PHY_phy_gpio_ctrl_0__phy_gpio_ctrl_0_value_MASK)


/* Register phy_gpio_ctrl_1 */
#define XSPI_PHY_phy_gpio_ctrl_1_OFFSET                                             0x208c
#define XSPI_PHY_phy_gpio_ctrl_1_SIZE                                               32
#define XSPI_PHY_phy_gpio_ctrl_1_RESET                                              0x0

/* Fields for register phy_gpio_ctrl_1 */

/* Field phy_gpio_ctrl_1_value definitions */
#define XSPI_PHY_phy_gpio_ctrl_1__phy_gpio_ctrl_1_value_POS                         0
#define XSPI_PHY_phy_gpio_ctrl_1__phy_gpio_ctrl_1_value_WIDTH                       32
#define XSPI_PHY_phy_gpio_ctrl_1__phy_gpio_ctrl_1_value_MASK                        (0xffffffff << XSPI_PHY_phy_gpio_ctrl_1__phy_gpio_ctrl_1_value_POS)
#define XSPI_PHY_phy_gpio_ctrl_1__phy_gpio_ctrl_1_value_SET(x)                      (((x) & 0xffffffff ) << XSPI_PHY_phy_gpio_ctrl_1__phy_gpio_ctrl_1_value_POS)
#define XSPI_PHY_phy_gpio_ctrl_1__phy_gpio_ctrl_1_value_CLEAR                       (~XSPI_PHY_phy_gpio_ctrl_1__phy_gpio_ctrl_1_value_MASK)


/* Register phy_gpio_status_0 */
#define XSPI_PHY_phy_gpio_status_0_OFFSET                                           0x2090
#define XSPI_PHY_phy_gpio_status_0_SIZE                                             32
#define XSPI_PHY_phy_gpio_status_0_RESET                                            0x0

/* Fields for register phy_gpio_status_0 */

/* Field phy_gpio_status_0_value definitions */
#define XSPI_PHY_phy_gpio_status_0__phy_gpio_status_0_value_POS                     0
#define XSPI_PHY_phy_gpio_status_0__phy_gpio_status_0_value_WIDTH                   32
#define XSPI_PHY_phy_gpio_status_0__phy_gpio_status_0_value_MASK                    (0xffffffff << XSPI_PHY_phy_gpio_status_0__phy_gpio_status_0_value_POS)
#define XSPI_PHY_phy_gpio_status_0__phy_gpio_status_0_value_SET(x)                  (((x) & 0xffffffff ) << XSPI_PHY_phy_gpio_status_0__phy_gpio_status_0_value_POS)
#define XSPI_PHY_phy_gpio_status_0__phy_gpio_status_0_value_CLEAR                   (~XSPI_PHY_phy_gpio_status_0__phy_gpio_status_0_value_MASK)


/* Register phy_gpio_status_1 */
#define XSPI_PHY_phy_gpio_status_1_OFFSET                                           0x2094
#define XSPI_PHY_phy_gpio_status_1_SIZE                                             32
#define XSPI_PHY_phy_gpio_status_1_RESET                                            0x0

/* Fields for register phy_gpio_status_1 */

/* Field phy_gpio_status_1_value definitions */
#define XSPI_PHY_phy_gpio_status_1__phy_gpio_status_1_value_POS                     0
#define XSPI_PHY_phy_gpio_status_1__phy_gpio_status_1_value_WIDTH                   32
#define XSPI_PHY_phy_gpio_status_1__phy_gpio_status_1_value_MASK                    (0xffffffff << XSPI_PHY_phy_gpio_status_1__phy_gpio_status_1_value_POS)
#define XSPI_PHY_phy_gpio_status_1__phy_gpio_status_1_value_SET(x)                  (((x) & 0xffffffff ) << XSPI_PHY_phy_gpio_status_1__phy_gpio_status_1_value_POS)
#define XSPI_PHY_phy_gpio_status_1__phy_gpio_status_1_value_CLEAR                   (~XSPI_PHY_phy_gpio_status_1__phy_gpio_status_1_value_MASK)


#ifdef __cplusplus
}
#endif

#endif // _XSPI_PHY_REGISTERS_H_
