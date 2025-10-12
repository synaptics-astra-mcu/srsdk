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

#ifndef _XSPI_CTRL_REGISTERS_H_
#define _XSPI_CTRL_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define XSPI_CTRL_S_BASE_ADDRESS                                                    MEMMAP_XSPI_CTRL_BASE_ADDRESS
#define XSPI_CTRL_S_END_ADDRESS                                                     MEMMAP_XSPI_CTRL_END_ADDRESS

#define XSPI_CTRL_NS_BASE_ADDRESS                                                   MEMMAP_XSPI_CTRL_NS_BASE_ADDRESS
#define XSPI_CTRL_NS_END_ADDRESS                                                    MEMMAP_XSPI_CTRL_NS_END_ADDRESS

#define XSPI_CTRL_BASE_ADDRESS                                                      XSPI_CTRL_S_BASE_ADDRESS
#define XSPI_CTRL_END_ADDRESS                                                       XSPI_CTRL_S_END_ADDRESS


/* Register cmd_reg0 */
#define XSPI_CTRL_cmd_reg0_OFFSET                                                   0x0
#define XSPI_CTRL_cmd_reg0_SIZE                                                     32
#define XSPI_CTRL_cmd_reg0_RESET                                                    0x0

/* Fields for register cmd_reg0 */

/* Field cmd0 definitions */
#define XSPI_CTRL_cmd_reg0__cmd0_POS                                                0
#define XSPI_CTRL_cmd_reg0__cmd0_WIDTH                                              32
#define XSPI_CTRL_cmd_reg0__cmd0_MASK                                               (0xffffffff << XSPI_CTRL_cmd_reg0__cmd0_POS)
#define XSPI_CTRL_cmd_reg0__cmd0_SET(x)                                             (((x) & 0xffffffff ) << XSPI_CTRL_cmd_reg0__cmd0_POS)
#define XSPI_CTRL_cmd_reg0__cmd0_CLEAR                                              (~XSPI_CTRL_cmd_reg0__cmd0_MASK)


/* Register cmd_reg1 */
#define XSPI_CTRL_cmd_reg1_OFFSET                                                   0x4
#define XSPI_CTRL_cmd_reg1_SIZE                                                     32
#define XSPI_CTRL_cmd_reg1_RESET                                                    0x0

/* Fields for register cmd_reg1 */

/* Field cmd1 definitions */
#define XSPI_CTRL_cmd_reg1__cmd1_POS                                                0
#define XSPI_CTRL_cmd_reg1__cmd1_WIDTH                                              32
#define XSPI_CTRL_cmd_reg1__cmd1_MASK                                               (0xffffffff << XSPI_CTRL_cmd_reg1__cmd1_POS)
#define XSPI_CTRL_cmd_reg1__cmd1_SET(x)                                             (((x) & 0xffffffff ) << XSPI_CTRL_cmd_reg1__cmd1_POS)
#define XSPI_CTRL_cmd_reg1__cmd1_CLEAR                                              (~XSPI_CTRL_cmd_reg1__cmd1_MASK)


/* Register cmd_reg2 */
#define XSPI_CTRL_cmd_reg2_OFFSET                                                   0x8
#define XSPI_CTRL_cmd_reg2_SIZE                                                     32
#define XSPI_CTRL_cmd_reg2_RESET                                                    0x0

/* Fields for register cmd_reg2 */

/* Field cmd2 definitions */
#define XSPI_CTRL_cmd_reg2__cmd2_POS                                                0
#define XSPI_CTRL_cmd_reg2__cmd2_WIDTH                                              32
#define XSPI_CTRL_cmd_reg2__cmd2_MASK                                               (0xffffffff << XSPI_CTRL_cmd_reg2__cmd2_POS)
#define XSPI_CTRL_cmd_reg2__cmd2_SET(x)                                             (((x) & 0xffffffff ) << XSPI_CTRL_cmd_reg2__cmd2_POS)
#define XSPI_CTRL_cmd_reg2__cmd2_CLEAR                                              (~XSPI_CTRL_cmd_reg2__cmd2_MASK)


/* Register cmd_reg3 */
#define XSPI_CTRL_cmd_reg3_OFFSET                                                   0xc
#define XSPI_CTRL_cmd_reg3_SIZE                                                     32
#define XSPI_CTRL_cmd_reg3_RESET                                                    0x0

/* Fields for register cmd_reg3 */

/* Field cmd3 definitions */
#define XSPI_CTRL_cmd_reg3__cmd3_POS                                                0
#define XSPI_CTRL_cmd_reg3__cmd3_WIDTH                                              32
#define XSPI_CTRL_cmd_reg3__cmd3_MASK                                               (0xffffffff << XSPI_CTRL_cmd_reg3__cmd3_POS)
#define XSPI_CTRL_cmd_reg3__cmd3_SET(x)                                             (((x) & 0xffffffff ) << XSPI_CTRL_cmd_reg3__cmd3_POS)
#define XSPI_CTRL_cmd_reg3__cmd3_CLEAR                                              (~XSPI_CTRL_cmd_reg3__cmd3_MASK)


/* Register cmd_reg4 */
#define XSPI_CTRL_cmd_reg4_OFFSET                                                   0x10
#define XSPI_CTRL_cmd_reg4_SIZE                                                     32
#define XSPI_CTRL_cmd_reg4_RESET                                                    0x0

/* Fields for register cmd_reg4 */

/* Field cmd4 definitions */
#define XSPI_CTRL_cmd_reg4__cmd4_POS                                                0
#define XSPI_CTRL_cmd_reg4__cmd4_WIDTH                                              32
#define XSPI_CTRL_cmd_reg4__cmd4_MASK                                               (0xffffffff << XSPI_CTRL_cmd_reg4__cmd4_POS)
#define XSPI_CTRL_cmd_reg4__cmd4_SET(x)                                             (((x) & 0xffffffff ) << XSPI_CTRL_cmd_reg4__cmd4_POS)
#define XSPI_CTRL_cmd_reg4__cmd4_CLEAR                                              (~XSPI_CTRL_cmd_reg4__cmd4_MASK)


/* Register cmd_status */
#define XSPI_CTRL_cmd_status_OFFSET                                                 0x44
#define XSPI_CTRL_cmd_status_SIZE                                                   32
#define XSPI_CTRL_cmd_status_RESET                                                  0x0

/* Fields for register cmd_status */

/* Field cmd_status definitions */
#define XSPI_CTRL_cmd_status__cmd_status_POS                                        0
#define XSPI_CTRL_cmd_status__cmd_status_WIDTH                                      32
#define XSPI_CTRL_cmd_status__cmd_status_MASK                                       (0xffffffff << XSPI_CTRL_cmd_status__cmd_status_POS)
#define XSPI_CTRL_cmd_status__cmd_status_SET(x)                                     (((x) & 0xffffffff ) << XSPI_CTRL_cmd_status__cmd_status_POS)
#define XSPI_CTRL_cmd_status__cmd_status_CLEAR                                      (~XSPI_CTRL_cmd_status__cmd_status_MASK)


/* Register ctrl_status */
#define XSPI_CTRL_ctrl_status_OFFSET                                                0x100
#define XSPI_CTRL_ctrl_status_SIZE                                                  32
#define XSPI_CTRL_ctrl_status_RESET                                                 0x0

/* Fields for register ctrl_status */

/* Field sdma_busy definitions */
#define XSPI_CTRL_ctrl_status__sdma_busy_POS                                        0
#define XSPI_CTRL_ctrl_status__sdma_busy_WIDTH                                      1
#define XSPI_CTRL_ctrl_status__sdma_busy_MASK                                       (0x1 << XSPI_CTRL_ctrl_status__sdma_busy_POS)
#define XSPI_CTRL_ctrl_status__sdma_busy_SET(x)                                     (((x) & 0x1 ) << XSPI_CTRL_ctrl_status__sdma_busy_POS)
#define XSPI_CTRL_ctrl_status__sdma_busy_CLEAR                                      (~XSPI_CTRL_ctrl_status__sdma_busy_MASK)

/* Field gcmd_eng_busy definitions */
#define XSPI_CTRL_ctrl_status__gcmd_eng_busy_POS                                    3
#define XSPI_CTRL_ctrl_status__gcmd_eng_busy_WIDTH                                  1
#define XSPI_CTRL_ctrl_status__gcmd_eng_busy_MASK                                   (0x1 << XSPI_CTRL_ctrl_status__gcmd_eng_busy_POS)
#define XSPI_CTRL_ctrl_status__gcmd_eng_busy_SET(x)                                 (((x) & 0x1 ) << XSPI_CTRL_ctrl_status__gcmd_eng_busy_POS)
#define XSPI_CTRL_ctrl_status__gcmd_eng_busy_CLEAR                                  (~XSPI_CTRL_ctrl_status__gcmd_eng_busy_MASK)

/* Field gcmd_eng_mc_busy definitions */
#define XSPI_CTRL_ctrl_status__gcmd_eng_mc_busy_POS                                 4
#define XSPI_CTRL_ctrl_status__gcmd_eng_mc_busy_WIDTH                               1
#define XSPI_CTRL_ctrl_status__gcmd_eng_mc_busy_MASK                                (0x1 << XSPI_CTRL_ctrl_status__gcmd_eng_mc_busy_POS)
#define XSPI_CTRL_ctrl_status__gcmd_eng_mc_busy_SET(x)                              (((x) & 0x1 ) << XSPI_CTRL_ctrl_status__gcmd_eng_mc_busy_POS)
#define XSPI_CTRL_ctrl_status__gcmd_eng_mc_busy_CLEAR                               (~XSPI_CTRL_ctrl_status__gcmd_eng_mc_busy_MASK)

/* Field ctrl_busy definitions */
#define XSPI_CTRL_ctrl_status__ctrl_busy_POS                                        7
#define XSPI_CTRL_ctrl_status__ctrl_busy_WIDTH                                      1
#define XSPI_CTRL_ctrl_status__ctrl_busy_MASK                                       (0x1 << XSPI_CTRL_ctrl_status__ctrl_busy_POS)
#define XSPI_CTRL_ctrl_status__ctrl_busy_SET(x)                                     (((x) & 0x1 ) << XSPI_CTRL_ctrl_status__ctrl_busy_POS)
#define XSPI_CTRL_ctrl_status__ctrl_busy_CLEAR                                      (~XSPI_CTRL_ctrl_status__ctrl_busy_MASK)

/* Field init_comp definitions */
#define XSPI_CTRL_ctrl_status__init_comp_POS                                        16
#define XSPI_CTRL_ctrl_status__init_comp_WIDTH                                      1
#define XSPI_CTRL_ctrl_status__init_comp_MASK                                       (0x1 << XSPI_CTRL_ctrl_status__init_comp_POS)
#define XSPI_CTRL_ctrl_status__init_comp_SET(x)                                     (((x) & 0x1 ) << XSPI_CTRL_ctrl_status__init_comp_POS)
#define XSPI_CTRL_ctrl_status__init_comp_CLEAR                                      (~XSPI_CTRL_ctrl_status__init_comp_MASK)


/* Register intr_status */
#define XSPI_CTRL_intr_status_OFFSET                                                0x110
#define XSPI_CTRL_intr_status_SIZE                                                  32
#define XSPI_CTRL_intr_status_RESET                                                 0x0

/* Fields for register intr_status */

/* Field gp_open_drain_0 definitions */
#define XSPI_CTRL_intr_status__gp_open_drain_0_POS                                  12
#define XSPI_CTRL_intr_status__gp_open_drain_0_WIDTH                                1
#define XSPI_CTRL_intr_status__gp_open_drain_0_MASK                                 (0x1 << XSPI_CTRL_intr_status__gp_open_drain_0_POS)
#define XSPI_CTRL_intr_status__gp_open_drain_0_SET(x)                               (((x) & 0x1 ) << XSPI_CTRL_intr_status__gp_open_drain_0_POS)
#define XSPI_CTRL_intr_status__gp_open_drain_0_CLEAR                                (~XSPI_CTRL_intr_status__gp_open_drain_0_MASK)

/* Field gp_open_drain_1 definitions */
#define XSPI_CTRL_intr_status__gp_open_drain_1_POS                                  13
#define XSPI_CTRL_intr_status__gp_open_drain_1_WIDTH                                1
#define XSPI_CTRL_intr_status__gp_open_drain_1_MASK                                 (0x1 << XSPI_CTRL_intr_status__gp_open_drain_1_POS)
#define XSPI_CTRL_intr_status__gp_open_drain_1_SET(x)                               (((x) & 0x1 ) << XSPI_CTRL_intr_status__gp_open_drain_1_POS)
#define XSPI_CTRL_intr_status__gp_open_drain_1_CLEAR                                (~XSPI_CTRL_intr_status__gp_open_drain_1_MASK)

/* Field gp_open_drain_2 definitions */
#define XSPI_CTRL_intr_status__gp_open_drain_2_POS                                  14
#define XSPI_CTRL_intr_status__gp_open_drain_2_WIDTH                                1
#define XSPI_CTRL_intr_status__gp_open_drain_2_MASK                                 (0x1 << XSPI_CTRL_intr_status__gp_open_drain_2_POS)
#define XSPI_CTRL_intr_status__gp_open_drain_2_SET(x)                               (((x) & 0x1 ) << XSPI_CTRL_intr_status__gp_open_drain_2_POS)
#define XSPI_CTRL_intr_status__gp_open_drain_2_CLEAR                                (~XSPI_CTRL_intr_status__gp_open_drain_2_MASK)

/* Field gp_open_drain_3 definitions */
#define XSPI_CTRL_intr_status__gp_open_drain_3_POS                                  15
#define XSPI_CTRL_intr_status__gp_open_drain_3_WIDTH                                1
#define XSPI_CTRL_intr_status__gp_open_drain_3_MASK                                 (0x1 << XSPI_CTRL_intr_status__gp_open_drain_3_POS)
#define XSPI_CTRL_intr_status__gp_open_drain_3_SET(x)                               (((x) & 0x1 ) << XSPI_CTRL_intr_status__gp_open_drain_3_POS)
#define XSPI_CTRL_intr_status__gp_open_drain_3_CLEAR                                (~XSPI_CTRL_intr_status__gp_open_drain_3_MASK)

/* Field ctrl_idle definitions */
#define XSPI_CTRL_intr_status__ctrl_idle_POS                                        16
#define XSPI_CTRL_intr_status__ctrl_idle_WIDTH                                      1
#define XSPI_CTRL_intr_status__ctrl_idle_MASK                                       (0x1 << XSPI_CTRL_intr_status__ctrl_idle_POS)
#define XSPI_CTRL_intr_status__ctrl_idle_SET(x)                                     (((x) & 0x1 ) << XSPI_CTRL_intr_status__ctrl_idle_POS)
#define XSPI_CTRL_intr_status__ctrl_idle_CLEAR                                      (~XSPI_CTRL_intr_status__ctrl_idle_MASK)

/* Field cmd_ignored definitions */
#define XSPI_CTRL_intr_status__cmd_ignored_POS                                      20
#define XSPI_CTRL_intr_status__cmd_ignored_WIDTH                                    1
#define XSPI_CTRL_intr_status__cmd_ignored_MASK                                     (0x1 << XSPI_CTRL_intr_status__cmd_ignored_POS)
#define XSPI_CTRL_intr_status__cmd_ignored_SET(x)                                   (((x) & 0x1 ) << XSPI_CTRL_intr_status__cmd_ignored_POS)
#define XSPI_CTRL_intr_status__cmd_ignored_CLEAR                                    (~XSPI_CTRL_intr_status__cmd_ignored_MASK)

/* Field sdma_trigg definitions */
#define XSPI_CTRL_intr_status__sdma_trigg_POS                                       21
#define XSPI_CTRL_intr_status__sdma_trigg_WIDTH                                     1
#define XSPI_CTRL_intr_status__sdma_trigg_MASK                                      (0x1 << XSPI_CTRL_intr_status__sdma_trigg_POS)
#define XSPI_CTRL_intr_status__sdma_trigg_SET(x)                                    (((x) & 0x1 ) << XSPI_CTRL_intr_status__sdma_trigg_POS)
#define XSPI_CTRL_intr_status__sdma_trigg_CLEAR                                     (~XSPI_CTRL_intr_status__sdma_trigg_MASK)

/* Field sdma_err definitions */
#define XSPI_CTRL_intr_status__sdma_err_POS                                         22
#define XSPI_CTRL_intr_status__sdma_err_WIDTH                                       1
#define XSPI_CTRL_intr_status__sdma_err_MASK                                        (0x1 << XSPI_CTRL_intr_status__sdma_err_POS)
#define XSPI_CTRL_intr_status__sdma_err_SET(x)                                      (((x) & 0x1 ) << XSPI_CTRL_intr_status__sdma_err_POS)
#define XSPI_CTRL_intr_status__sdma_err_CLEAR                                       (~XSPI_CTRL_intr_status__sdma_err_MASK)

/* Field stig_done definitions */
#define XSPI_CTRL_intr_status__stig_done_POS                                        23
#define XSPI_CTRL_intr_status__stig_done_WIDTH                                      1
#define XSPI_CTRL_intr_status__stig_done_MASK                                       (0x1 << XSPI_CTRL_intr_status__stig_done_POS)
#define XSPI_CTRL_intr_status__stig_done_SET(x)                                     (((x) & 0x1 ) << XSPI_CTRL_intr_status__stig_done_POS)
#define XSPI_CTRL_intr_status__stig_done_CLEAR                                      (~XSPI_CTRL_intr_status__stig_done_MASK)

/* Field dir_crc_err definitions */
#define XSPI_CTRL_intr_status__dir_crc_err_POS                                      24
#define XSPI_CTRL_intr_status__dir_crc_err_WIDTH                                    1
#define XSPI_CTRL_intr_status__dir_crc_err_MASK                                     (0x1 << XSPI_CTRL_intr_status__dir_crc_err_POS)
#define XSPI_CTRL_intr_status__dir_crc_err_SET(x)                                   (((x) & 0x1 ) << XSPI_CTRL_intr_status__dir_crc_err_POS)
#define XSPI_CTRL_intr_status__dir_crc_err_CLEAR                                    (~XSPI_CTRL_intr_status__dir_crc_err_MASK)

/* Field dir_dqs_err definitions */
#define XSPI_CTRL_intr_status__dir_dqs_err_POS                                      25
#define XSPI_CTRL_intr_status__dir_dqs_err_WIDTH                                    1
#define XSPI_CTRL_intr_status__dir_dqs_err_MASK                                     (0x1 << XSPI_CTRL_intr_status__dir_dqs_err_POS)
#define XSPI_CTRL_intr_status__dir_dqs_err_SET(x)                                   (((x) & 0x1 ) << XSPI_CTRL_intr_status__dir_dqs_err_POS)
#define XSPI_CTRL_intr_status__dir_dqs_err_CLEAR                                    (~XSPI_CTRL_intr_status__dir_dqs_err_MASK)

/* Field dir_cmd_err definitions */
#define XSPI_CTRL_intr_status__dir_cmd_err_POS                                      26
#define XSPI_CTRL_intr_status__dir_cmd_err_WIDTH                                    1
#define XSPI_CTRL_intr_status__dir_cmd_err_MASK                                     (0x1 << XSPI_CTRL_intr_status__dir_cmd_err_POS)
#define XSPI_CTRL_intr_status__dir_cmd_err_SET(x)                                   (((x) & 0x1 ) << XSPI_CTRL_intr_status__dir_cmd_err_POS)
#define XSPI_CTRL_intr_status__dir_cmd_err_CLEAR                                    (~XSPI_CTRL_intr_status__dir_cmd_err_MASK)

/* Field dir_ecc_corr_err definitions */
#define XSPI_CTRL_intr_status__dir_ecc_corr_err_POS                                 27
#define XSPI_CTRL_intr_status__dir_ecc_corr_err_WIDTH                               1
#define XSPI_CTRL_intr_status__dir_ecc_corr_err_MASK                                (0x1 << XSPI_CTRL_intr_status__dir_ecc_corr_err_POS)
#define XSPI_CTRL_intr_status__dir_ecc_corr_err_SET(x)                              (((x) & 0x1 ) << XSPI_CTRL_intr_status__dir_ecc_corr_err_POS)
#define XSPI_CTRL_intr_status__dir_ecc_corr_err_CLEAR                               (~XSPI_CTRL_intr_status__dir_ecc_corr_err_MASK)

/* Field dir_dev_err definitions */
#define XSPI_CTRL_intr_status__dir_dev_err_POS                                      28
#define XSPI_CTRL_intr_status__dir_dev_err_WIDTH                                    1
#define XSPI_CTRL_intr_status__dir_dev_err_MASK                                     (0x1 << XSPI_CTRL_intr_status__dir_dev_err_POS)
#define XSPI_CTRL_intr_status__dir_dev_err_SET(x)                                   (((x) & 0x1 ) << XSPI_CTRL_intr_status__dir_dev_err_POS)
#define XSPI_CTRL_intr_status__dir_dev_err_CLEAR                                    (~XSPI_CTRL_intr_status__dir_dev_err_MASK)


/* Register intr_enable */
#define XSPI_CTRL_intr_enable_OFFSET                                                0x114
#define XSPI_CTRL_intr_enable_SIZE                                                  32
#define XSPI_CTRL_intr_enable_RESET                                                 0x0

/* Fields for register intr_enable */

/* Field gp_open_drain_0_en definitions */
#define XSPI_CTRL_intr_enable__gp_open_drain_0_en_POS                               12
#define XSPI_CTRL_intr_enable__gp_open_drain_0_en_WIDTH                             1
#define XSPI_CTRL_intr_enable__gp_open_drain_0_en_MASK                              (0x1 << XSPI_CTRL_intr_enable__gp_open_drain_0_en_POS)
#define XSPI_CTRL_intr_enable__gp_open_drain_0_en_SET(x)                            (((x) & 0x1 ) << XSPI_CTRL_intr_enable__gp_open_drain_0_en_POS)
#define XSPI_CTRL_intr_enable__gp_open_drain_0_en_CLEAR                             (~XSPI_CTRL_intr_enable__gp_open_drain_0_en_MASK)

/* Field gp_open_drain_1_en definitions */
#define XSPI_CTRL_intr_enable__gp_open_drain_1_en_POS                               13
#define XSPI_CTRL_intr_enable__gp_open_drain_1_en_WIDTH                             1
#define XSPI_CTRL_intr_enable__gp_open_drain_1_en_MASK                              (0x1 << XSPI_CTRL_intr_enable__gp_open_drain_1_en_POS)
#define XSPI_CTRL_intr_enable__gp_open_drain_1_en_SET(x)                            (((x) & 0x1 ) << XSPI_CTRL_intr_enable__gp_open_drain_1_en_POS)
#define XSPI_CTRL_intr_enable__gp_open_drain_1_en_CLEAR                             (~XSPI_CTRL_intr_enable__gp_open_drain_1_en_MASK)

/* Field gp_open_drain_2_en definitions */
#define XSPI_CTRL_intr_enable__gp_open_drain_2_en_POS                               14
#define XSPI_CTRL_intr_enable__gp_open_drain_2_en_WIDTH                             1
#define XSPI_CTRL_intr_enable__gp_open_drain_2_en_MASK                              (0x1 << XSPI_CTRL_intr_enable__gp_open_drain_2_en_POS)
#define XSPI_CTRL_intr_enable__gp_open_drain_2_en_SET(x)                            (((x) & 0x1 ) << XSPI_CTRL_intr_enable__gp_open_drain_2_en_POS)
#define XSPI_CTRL_intr_enable__gp_open_drain_2_en_CLEAR                             (~XSPI_CTRL_intr_enable__gp_open_drain_2_en_MASK)

/* Field gp_open_drain_3_en definitions */
#define XSPI_CTRL_intr_enable__gp_open_drain_3_en_POS                               15
#define XSPI_CTRL_intr_enable__gp_open_drain_3_en_WIDTH                             1
#define XSPI_CTRL_intr_enable__gp_open_drain_3_en_MASK                              (0x1 << XSPI_CTRL_intr_enable__gp_open_drain_3_en_POS)
#define XSPI_CTRL_intr_enable__gp_open_drain_3_en_SET(x)                            (((x) & 0x1 ) << XSPI_CTRL_intr_enable__gp_open_drain_3_en_POS)
#define XSPI_CTRL_intr_enable__gp_open_drain_3_en_CLEAR                             (~XSPI_CTRL_intr_enable__gp_open_drain_3_en_MASK)

/* Field ctrl_idle_en definitions */
#define XSPI_CTRL_intr_enable__ctrl_idle_en_POS                                     16
#define XSPI_CTRL_intr_enable__ctrl_idle_en_WIDTH                                   1
#define XSPI_CTRL_intr_enable__ctrl_idle_en_MASK                                    (0x1 << XSPI_CTRL_intr_enable__ctrl_idle_en_POS)
#define XSPI_CTRL_intr_enable__ctrl_idle_en_SET(x)                                  (((x) & 0x1 ) << XSPI_CTRL_intr_enable__ctrl_idle_en_POS)
#define XSPI_CTRL_intr_enable__ctrl_idle_en_CLEAR                                   (~XSPI_CTRL_intr_enable__ctrl_idle_en_MASK)

/* Field cmd_ignored_en definitions */
#define XSPI_CTRL_intr_enable__cmd_ignored_en_POS                                   20
#define XSPI_CTRL_intr_enable__cmd_ignored_en_WIDTH                                 1
#define XSPI_CTRL_intr_enable__cmd_ignored_en_MASK                                  (0x1 << XSPI_CTRL_intr_enable__cmd_ignored_en_POS)
#define XSPI_CTRL_intr_enable__cmd_ignored_en_SET(x)                                (((x) & 0x1 ) << XSPI_CTRL_intr_enable__cmd_ignored_en_POS)
#define XSPI_CTRL_intr_enable__cmd_ignored_en_CLEAR                                 (~XSPI_CTRL_intr_enable__cmd_ignored_en_MASK)

/* Field sdma_trigg_en definitions */
#define XSPI_CTRL_intr_enable__sdma_trigg_en_POS                                    21
#define XSPI_CTRL_intr_enable__sdma_trigg_en_WIDTH                                  1
#define XSPI_CTRL_intr_enable__sdma_trigg_en_MASK                                   (0x1 << XSPI_CTRL_intr_enable__sdma_trigg_en_POS)
#define XSPI_CTRL_intr_enable__sdma_trigg_en_SET(x)                                 (((x) & 0x1 ) << XSPI_CTRL_intr_enable__sdma_trigg_en_POS)
#define XSPI_CTRL_intr_enable__sdma_trigg_en_CLEAR                                  (~XSPI_CTRL_intr_enable__sdma_trigg_en_MASK)

/* Field sdma_err_en definitions */
#define XSPI_CTRL_intr_enable__sdma_err_en_POS                                      22
#define XSPI_CTRL_intr_enable__sdma_err_en_WIDTH                                    1
#define XSPI_CTRL_intr_enable__sdma_err_en_MASK                                     (0x1 << XSPI_CTRL_intr_enable__sdma_err_en_POS)
#define XSPI_CTRL_intr_enable__sdma_err_en_SET(x)                                   (((x) & 0x1 ) << XSPI_CTRL_intr_enable__sdma_err_en_POS)
#define XSPI_CTRL_intr_enable__sdma_err_en_CLEAR                                    (~XSPI_CTRL_intr_enable__sdma_err_en_MASK)

/* Field stig_done_en definitions */
#define XSPI_CTRL_intr_enable__stig_done_en_POS                                     23
#define XSPI_CTRL_intr_enable__stig_done_en_WIDTH                                   1
#define XSPI_CTRL_intr_enable__stig_done_en_MASK                                    (0x1 << XSPI_CTRL_intr_enable__stig_done_en_POS)
#define XSPI_CTRL_intr_enable__stig_done_en_SET(x)                                  (((x) & 0x1 ) << XSPI_CTRL_intr_enable__stig_done_en_POS)
#define XSPI_CTRL_intr_enable__stig_done_en_CLEAR                                   (~XSPI_CTRL_intr_enable__stig_done_en_MASK)

/* Field dir_crc_err_en definitions */
#define XSPI_CTRL_intr_enable__dir_crc_err_en_POS                                   24
#define XSPI_CTRL_intr_enable__dir_crc_err_en_WIDTH                                 1
#define XSPI_CTRL_intr_enable__dir_crc_err_en_MASK                                  (0x1 << XSPI_CTRL_intr_enable__dir_crc_err_en_POS)
#define XSPI_CTRL_intr_enable__dir_crc_err_en_SET(x)                                (((x) & 0x1 ) << XSPI_CTRL_intr_enable__dir_crc_err_en_POS)
#define XSPI_CTRL_intr_enable__dir_crc_err_en_CLEAR                                 (~XSPI_CTRL_intr_enable__dir_crc_err_en_MASK)

/* Field dir_dqs_err_en definitions */
#define XSPI_CTRL_intr_enable__dir_dqs_err_en_POS                                   25
#define XSPI_CTRL_intr_enable__dir_dqs_err_en_WIDTH                                 1
#define XSPI_CTRL_intr_enable__dir_dqs_err_en_MASK                                  (0x1 << XSPI_CTRL_intr_enable__dir_dqs_err_en_POS)
#define XSPI_CTRL_intr_enable__dir_dqs_err_en_SET(x)                                (((x) & 0x1 ) << XSPI_CTRL_intr_enable__dir_dqs_err_en_POS)
#define XSPI_CTRL_intr_enable__dir_dqs_err_en_CLEAR                                 (~XSPI_CTRL_intr_enable__dir_dqs_err_en_MASK)

/* Field dir_cmd_err_en definitions */
#define XSPI_CTRL_intr_enable__dir_cmd_err_en_POS                                   26
#define XSPI_CTRL_intr_enable__dir_cmd_err_en_WIDTH                                 1
#define XSPI_CTRL_intr_enable__dir_cmd_err_en_MASK                                  (0x1 << XSPI_CTRL_intr_enable__dir_cmd_err_en_POS)
#define XSPI_CTRL_intr_enable__dir_cmd_err_en_SET(x)                                (((x) & 0x1 ) << XSPI_CTRL_intr_enable__dir_cmd_err_en_POS)
#define XSPI_CTRL_intr_enable__dir_cmd_err_en_CLEAR                                 (~XSPI_CTRL_intr_enable__dir_cmd_err_en_MASK)

/* Field dir_ecc_corr_err_en definitions */
#define XSPI_CTRL_intr_enable__dir_ecc_corr_err_en_POS                              27
#define XSPI_CTRL_intr_enable__dir_ecc_corr_err_en_WIDTH                            1
#define XSPI_CTRL_intr_enable__dir_ecc_corr_err_en_MASK                             (0x1 << XSPI_CTRL_intr_enable__dir_ecc_corr_err_en_POS)
#define XSPI_CTRL_intr_enable__dir_ecc_corr_err_en_SET(x)                           (((x) & 0x1 ) << XSPI_CTRL_intr_enable__dir_ecc_corr_err_en_POS)
#define XSPI_CTRL_intr_enable__dir_ecc_corr_err_en_CLEAR                            (~XSPI_CTRL_intr_enable__dir_ecc_corr_err_en_MASK)

/* Field dir_dev_err_en definitions */
#define XSPI_CTRL_intr_enable__dir_dev_err_en_POS                                   28
#define XSPI_CTRL_intr_enable__dir_dev_err_en_WIDTH                                 1
#define XSPI_CTRL_intr_enable__dir_dev_err_en_MASK                                  (0x1 << XSPI_CTRL_intr_enable__dir_dev_err_en_POS)
#define XSPI_CTRL_intr_enable__dir_dev_err_en_SET(x)                                (((x) & 0x1 ) << XSPI_CTRL_intr_enable__dir_dev_err_en_POS)
#define XSPI_CTRL_intr_enable__dir_dev_err_en_CLEAR                                 (~XSPI_CTRL_intr_enable__dir_dev_err_en_MASK)

/* Field intr_en definitions */
#define XSPI_CTRL_intr_enable__intr_en_POS                                          31
#define XSPI_CTRL_intr_enable__intr_en_WIDTH                                        1
#define XSPI_CTRL_intr_enable__intr_en_MASK                                         (0x1 << XSPI_CTRL_intr_enable__intr_en_POS)
#define XSPI_CTRL_intr_enable__intr_en_SET(x)                                       (((x) & 0x1 ) << XSPI_CTRL_intr_enable__intr_en_POS)
#define XSPI_CTRL_intr_enable__intr_en_CLEAR                                        (~XSPI_CTRL_intr_enable__intr_en_MASK)


/* Register ctrl_config */
#define XSPI_CTRL_ctrl_config_OFFSET                                                0x230
#define XSPI_CTRL_ctrl_config_SIZE                                                  32
#define XSPI_CTRL_ctrl_config_RESET                                                 0x10

/* Fields for register ctrl_config */

/* Field work_mode definitions */
#define XSPI_CTRL_ctrl_config__work_mode_POS                                        5
#define XSPI_CTRL_ctrl_config__work_mode_WIDTH                                      1
#define XSPI_CTRL_ctrl_config__work_mode_MASK                                       (0x1 << XSPI_CTRL_ctrl_config__work_mode_POS)
#define XSPI_CTRL_ctrl_config__work_mode_SET(x)                                     (((x) & 0x1 ) << XSPI_CTRL_ctrl_config__work_mode_POS)
#define XSPI_CTRL_ctrl_config__work_mode_CLEAR                                      (~XSPI_CTRL_ctrl_config__work_mode_MASK)


/* Register dma_settings */
#define XSPI_CTRL_dma_settings_OFFSET                                               0x23c
#define XSPI_CTRL_dma_settings_SIZE                                                 32
#define XSPI_CTRL_dma_settings_RESET                                                0x000d0000

/* Fields for register dma_settings */

/* Field sdma_err_rsp definitions */
#define XSPI_CTRL_dma_settings__sdma_err_rsp_POS                                    17
#define XSPI_CTRL_dma_settings__sdma_err_rsp_WIDTH                                  1
#define XSPI_CTRL_dma_settings__sdma_err_rsp_MASK                                   (0x1 << XSPI_CTRL_dma_settings__sdma_err_rsp_POS)
#define XSPI_CTRL_dma_settings__sdma_err_rsp_SET(x)                                 (((x) & 0x1 ) << XSPI_CTRL_dma_settings__sdma_err_rsp_POS)
#define XSPI_CTRL_dma_settings__sdma_err_rsp_CLEAR                                  (~XSPI_CTRL_dma_settings__sdma_err_rsp_MASK)


/* Register sdma_size */
#define XSPI_CTRL_sdma_size_OFFSET                                                  0x240
#define XSPI_CTRL_sdma_size_SIZE                                                    32
#define XSPI_CTRL_sdma_size_RESET                                                   0x0

/* Fields for register sdma_size */

/* Field sdma_size definitions */
#define XSPI_CTRL_sdma_size__sdma_size_POS                                          0
#define XSPI_CTRL_sdma_size__sdma_size_WIDTH                                        32
#define XSPI_CTRL_sdma_size__sdma_size_MASK                                         (0xffffffff << XSPI_CTRL_sdma_size__sdma_size_POS)
#define XSPI_CTRL_sdma_size__sdma_size_SET(x)                                       (((x) & 0xffffffff ) << XSPI_CTRL_sdma_size__sdma_size_POS)
#define XSPI_CTRL_sdma_size__sdma_size_CLEAR                                        (~XSPI_CTRL_sdma_size__sdma_size_MASK)


/* Register sdma_trd_info */
#define XSPI_CTRL_sdma_trd_info_OFFSET                                              0x244
#define XSPI_CTRL_sdma_trd_info_SIZE                                                32
#define XSPI_CTRL_sdma_trd_info_RESET                                               0x0

/* Fields for register sdma_trd_info */

/* Field sdma_dir definitions */
#define XSPI_CTRL_sdma_trd_info__sdma_dir_POS                                       8
#define XSPI_CTRL_sdma_trd_info__sdma_dir_WIDTH                                     1
#define XSPI_CTRL_sdma_trd_info__sdma_dir_MASK                                      (0x1 << XSPI_CTRL_sdma_trd_info__sdma_dir_POS)
#define XSPI_CTRL_sdma_trd_info__sdma_dir_SET(x)                                    (((x) & 0x1 ) << XSPI_CTRL_sdma_trd_info__sdma_dir_POS)
#define XSPI_CTRL_sdma_trd_info__sdma_dir_CLEAR                                     (~XSPI_CTRL_sdma_trd_info__sdma_dir_MASK)


/* Register xip_mode_cfg */
#define XSPI_CTRL_xip_mode_cfg_OFFSET                                               0x388
#define XSPI_CTRL_xip_mode_cfg_SIZE                                                 32
#define XSPI_CTRL_xip_mode_cfg_RESET                                                0xFF0000

/* Fields for register xip_mode_cfg */

/* Field xip_en definitions */
#define XSPI_CTRL_xip_mode_cfg__xip_en_POS                                          0
#define XSPI_CTRL_xip_mode_cfg__xip_en_WIDTH                                        8
#define XSPI_CTRL_xip_mode_cfg__xip_en_MASK                                         (0xff << XSPI_CTRL_xip_mode_cfg__xip_en_POS)
#define XSPI_CTRL_xip_mode_cfg__xip_en_SET(x)                                       (((x) & 0xff ) << XSPI_CTRL_xip_mode_cfg__xip_en_POS)
#define XSPI_CTRL_xip_mode_cfg__xip_en_CLEAR                                        (~XSPI_CTRL_xip_mode_cfg__xip_en_MASK)

/* Field xip_en_mb_val definitions */
#define XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_POS                                   8
#define XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_WIDTH                                 8
#define XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_MASK                                  (0xff << XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_POS)
#define XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_SET(x)                                (((x) & 0xff ) << XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_POS)
#define XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_CLEAR                                 (~XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_MASK)

/* Field xip_dis_mb_val definitions */
#define XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_POS                                  16
#define XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_WIDTH                                8
#define XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_MASK                                 (0xff << XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_POS)
#define XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_SET(x)                               (((x) & 0xff ) << XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_POS)
#define XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_CLEAR                                (~XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_MASK)


/* Register global_seq_cfg */
#define XSPI_CTRL_global_seq_cfg_OFFSET                                             0x390
#define XSPI_CTRL_global_seq_cfg_SIZE                                               32
#define XSPI_CTRL_global_seq_cfg_RESET                                              0x208f

/* Fields for register global_seq_cfg */

/* Field seq_page_size_rd definitions */
#define XSPI_CTRL_global_seq_cfg__seq_page_size_rd_POS                              0
#define XSPI_CTRL_global_seq_cfg__seq_page_size_rd_WIDTH                            4
#define XSPI_CTRL_global_seq_cfg__seq_page_size_rd_MASK                             (0xf << XSPI_CTRL_global_seq_cfg__seq_page_size_rd_POS)
#define XSPI_CTRL_global_seq_cfg__seq_page_size_rd_SET(x)                           (((x) & 0xf ) << XSPI_CTRL_global_seq_cfg__seq_page_size_rd_POS)
#define XSPI_CTRL_global_seq_cfg__seq_page_size_rd_CLEAR                            (~XSPI_CTRL_global_seq_cfg__seq_page_size_rd_MASK)

/* Field seq_page_size_pgm definitions */
#define XSPI_CTRL_global_seq_cfg__seq_page_size_pgm_POS                             4
#define XSPI_CTRL_global_seq_cfg__seq_page_size_pgm_WIDTH                           4
#define XSPI_CTRL_global_seq_cfg__seq_page_size_pgm_MASK                            (0xf << XSPI_CTRL_global_seq_cfg__seq_page_size_pgm_POS)
#define XSPI_CTRL_global_seq_cfg__seq_page_size_pgm_SET(x)                          (((x) & 0xf ) << XSPI_CTRL_global_seq_cfg__seq_page_size_pgm_POS)
#define XSPI_CTRL_global_seq_cfg__seq_page_size_pgm_CLEAR                           (~XSPI_CTRL_global_seq_cfg__seq_page_size_pgm_MASK)

/* Field seq_crc_en definitions */
#define XSPI_CTRL_global_seq_cfg__seq_crc_en_POS                                    8
#define XSPI_CTRL_global_seq_cfg__seq_crc_en_WIDTH                                  1
#define XSPI_CTRL_global_seq_cfg__seq_crc_en_MASK                                   (0x1 << XSPI_CTRL_global_seq_cfg__seq_crc_en_POS)
#define XSPI_CTRL_global_seq_cfg__seq_crc_en_SET(x)                                 (((x) & 0x1 ) << XSPI_CTRL_global_seq_cfg__seq_crc_en_POS)
#define XSPI_CTRL_global_seq_cfg__seq_crc_en_CLEAR                                  (~XSPI_CTRL_global_seq_cfg__seq_crc_en_MASK)

/* Field seq_crc_oe definitions */
#define XSPI_CTRL_global_seq_cfg__seq_crc_oe_POS                                    10
#define XSPI_CTRL_global_seq_cfg__seq_crc_oe_WIDTH                                  1
#define XSPI_CTRL_global_seq_cfg__seq_crc_oe_MASK                                   (0x1 << XSPI_CTRL_global_seq_cfg__seq_crc_oe_POS)
#define XSPI_CTRL_global_seq_cfg__seq_crc_oe_SET(x)                                 (((x) & 0x1 ) << XSPI_CTRL_global_seq_cfg__seq_crc_oe_POS)
#define XSPI_CTRL_global_seq_cfg__seq_crc_oe_CLEAR                                  (~XSPI_CTRL_global_seq_cfg__seq_crc_oe_MASK)

/* Field seq_crc_chunk_size definitions */
#define XSPI_CTRL_global_seq_cfg__seq_crc_chunk_size_POS                            12
#define XSPI_CTRL_global_seq_cfg__seq_crc_chunk_size_WIDTH                          3
#define XSPI_CTRL_global_seq_cfg__seq_crc_chunk_size_MASK                           (0x7 << XSPI_CTRL_global_seq_cfg__seq_crc_chunk_size_POS)
#define XSPI_CTRL_global_seq_cfg__seq_crc_chunk_size_SET(x)                         (((x) & 0x7 ) << XSPI_CTRL_global_seq_cfg__seq_crc_chunk_size_POS)
#define XSPI_CTRL_global_seq_cfg__seq_crc_chunk_size_CLEAR                          (~XSPI_CTRL_global_seq_cfg__seq_crc_chunk_size_MASK)

/* Field seq_crc_ual_chunk_en definitions */
#define XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_en_POS                          16
#define XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_en_WIDTH                        1
#define XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_en_MASK                         (0x1 << XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_en_POS)
#define XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_en_SET(x)                       (((x) & 0x1 ) << XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_en_POS)
#define XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_en_CLEAR                        (~XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_en_MASK)

/* Field seq_crc_ual_chunk_chk definitions */
#define XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_chk_POS                         17
#define XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_chk_WIDTH                       1
#define XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_chk_MASK                        (0x1 << XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_chk_POS)
#define XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_chk_SET(x)                      (((x) & 0x1 ) << XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_chk_POS)
#define XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_chk_CLEAR                       (~XSPI_CTRL_global_seq_cfg__seq_crc_ual_chunk_chk_MASK)

/* Field seq_tcms_en definitions */
#define XSPI_CTRL_global_seq_cfg__seq_tcms_en_POS                                   18
#define XSPI_CTRL_global_seq_cfg__seq_tcms_en_WIDTH                                 1
#define XSPI_CTRL_global_seq_cfg__seq_tcms_en_MASK                                  (0x1 << XSPI_CTRL_global_seq_cfg__seq_tcms_en_POS)
#define XSPI_CTRL_global_seq_cfg__seq_tcms_en_SET(x)                                (((x) & 0x1 ) << XSPI_CTRL_global_seq_cfg__seq_tcms_en_POS)
#define XSPI_CTRL_global_seq_cfg__seq_tcms_en_CLEAR                                 (~XSPI_CTRL_global_seq_cfg__seq_tcms_en_MASK)

/* Field seq_data_swap definitions */
#define XSPI_CTRL_global_seq_cfg__seq_data_swap_POS                                 20
#define XSPI_CTRL_global_seq_cfg__seq_data_swap_WIDTH                               1
#define XSPI_CTRL_global_seq_cfg__seq_data_swap_MASK                                (0x1 << XSPI_CTRL_global_seq_cfg__seq_data_swap_POS)
#define XSPI_CTRL_global_seq_cfg__seq_data_swap_SET(x)                              (((x) & 0x1 ) << XSPI_CTRL_global_seq_cfg__seq_data_swap_POS)
#define XSPI_CTRL_global_seq_cfg__seq_data_swap_CLEAR                               (~XSPI_CTRL_global_seq_cfg__seq_data_swap_MASK)

/* Field seq_type definitions */
#define XSPI_CTRL_global_seq_cfg__seq_type_POS                                      23
#define XSPI_CTRL_global_seq_cfg__seq_type_WIDTH                                    2
#define XSPI_CTRL_global_seq_cfg__seq_type_MASK                                     (0x3 << XSPI_CTRL_global_seq_cfg__seq_type_POS)
#define XSPI_CTRL_global_seq_cfg__seq_type_SET(x)                                   (((x) & 0x3 ) << XSPI_CTRL_global_seq_cfg__seq_type_POS)
#define XSPI_CTRL_global_seq_cfg__seq_type_CLEAR                                    (~XSPI_CTRL_global_seq_cfg__seq_type_MASK)


/* Register global_seq_cfg_1 */
#define XSPI_CTRL_global_seq_cfg_1_OFFSET                                           0x394
#define XSPI_CTRL_global_seq_cfg_1_SIZE                                             32
#define XSPI_CTRL_global_seq_cfg_1_RESET                                            0x0

/* Fields for register global_seq_cfg_1 */

/* Field seq_page_ca_size definitions */
#define XSPI_CTRL_global_seq_cfg_1__seq_page_ca_size_POS                            16
#define XSPI_CTRL_global_seq_cfg_1__seq_page_ca_size_WIDTH                          1
#define XSPI_CTRL_global_seq_cfg_1__seq_page_ca_size_MASK                           (0x1 << XSPI_CTRL_global_seq_cfg_1__seq_page_ca_size_POS)
#define XSPI_CTRL_global_seq_cfg_1__seq_page_ca_size_SET(x)                         (((x) & 0x1 ) << XSPI_CTRL_global_seq_cfg_1__seq_page_ca_size_POS)
#define XSPI_CTRL_global_seq_cfg_1__seq_page_ca_size_CLEAR                          (~XSPI_CTRL_global_seq_cfg_1__seq_page_ca_size_MASK)

/* Field seq_page_per_block definitions */
#define XSPI_CTRL_global_seq_cfg_1__seq_page_per_block_POS                          24
#define XSPI_CTRL_global_seq_cfg_1__seq_page_per_block_WIDTH                        3
#define XSPI_CTRL_global_seq_cfg_1__seq_page_per_block_MASK                         (0x7 << XSPI_CTRL_global_seq_cfg_1__seq_page_per_block_POS)
#define XSPI_CTRL_global_seq_cfg_1__seq_page_per_block_SET(x)                       (((x) & 0x7 ) << XSPI_CTRL_global_seq_cfg_1__seq_page_per_block_POS)
#define XSPI_CTRL_global_seq_cfg_1__seq_page_per_block_CLEAR                        (~XSPI_CTRL_global_seq_cfg_1__seq_page_per_block_MASK)

/* Field seq_plane_cnt definitions */
#define XSPI_CTRL_global_seq_cfg_1__seq_plane_cnt_POS                               28
#define XSPI_CTRL_global_seq_cfg_1__seq_plane_cnt_WIDTH                             2
#define XSPI_CTRL_global_seq_cfg_1__seq_plane_cnt_MASK                              (0x3 << XSPI_CTRL_global_seq_cfg_1__seq_plane_cnt_POS)
#define XSPI_CTRL_global_seq_cfg_1__seq_plane_cnt_SET(x)                            (((x) & 0x3 ) << XSPI_CTRL_global_seq_cfg_1__seq_plane_cnt_POS)
#define XSPI_CTRL_global_seq_cfg_1__seq_plane_cnt_CLEAR                             (~XSPI_CTRL_global_seq_cfg_1__seq_plane_cnt_MASK)


/* Register direct_access_cfg */
#define XSPI_CTRL_direct_access_cfg_OFFSET                                          0x398
#define XSPI_CTRL_direct_access_cfg_SIZE                                            32
#define XSPI_CTRL_direct_access_cfg_RESET                                           0x0

/* Fields for register direct_access_cfg */

/* Field dac_bank_num definitions */
#define XSPI_CTRL_direct_access_cfg__dac_bank_num_POS                               0
#define XSPI_CTRL_direct_access_cfg__dac_bank_num_WIDTH                             3
#define XSPI_CTRL_direct_access_cfg__dac_bank_num_MASK                              (0x7 << XSPI_CTRL_direct_access_cfg__dac_bank_num_POS)
#define XSPI_CTRL_direct_access_cfg__dac_bank_num_SET(x)                            (((x) & 0x7 ) << XSPI_CTRL_direct_access_cfg__dac_bank_num_POS)
#define XSPI_CTRL_direct_access_cfg__dac_bank_num_CLEAR                             (~XSPI_CTRL_direct_access_cfg__dac_bank_num_MASK)

/* Field rwds_cap_en definitions */
#define XSPI_CTRL_direct_access_cfg__rwds_cap_en_POS                                4
#define XSPI_CTRL_direct_access_cfg__rwds_cap_en_WIDTH                              1
#define XSPI_CTRL_direct_access_cfg__rwds_cap_en_MASK                               (0x1 << XSPI_CTRL_direct_access_cfg__rwds_cap_en_POS)
#define XSPI_CTRL_direct_access_cfg__rwds_cap_en_SET(x)                             (((x) & 0x1 ) << XSPI_CTRL_direct_access_cfg__rwds_cap_en_POS)
#define XSPI_CTRL_direct_access_cfg__rwds_cap_en_CLEAR                              (~XSPI_CTRL_direct_access_cfg__rwds_cap_en_MASK)

/* Field mode_bit_xip_en definitions */
#define XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_POS                            8
#define XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_WIDTH                          1
#define XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_MASK                           (0x1 << XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_POS)
#define XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_SET(x)                         (((x) & 0x1 ) << XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_POS)
#define XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_CLEAR                          (~XSPI_CTRL_direct_access_cfg__mode_bit_xip_en_MASK)

/* Field mode_bit_xip_dis definitions */
#define XSPI_CTRL_direct_access_cfg__mode_bit_xip_dis_POS                           9
#define XSPI_CTRL_direct_access_cfg__mode_bit_xip_dis_WIDTH                         1
#define XSPI_CTRL_direct_access_cfg__mode_bit_xip_dis_MASK                          (0x1 << XSPI_CTRL_direct_access_cfg__mode_bit_xip_dis_POS)
#define XSPI_CTRL_direct_access_cfg__mode_bit_xip_dis_SET(x)                        (((x) & 0x1 ) << XSPI_CTRL_direct_access_cfg__mode_bit_xip_dis_POS)
#define XSPI_CTRL_direct_access_cfg__mode_bit_xip_dis_CLEAR                         (~XSPI_CTRL_direct_access_cfg__mode_bit_xip_dis_MASK)

/* Field rmp_addr_en definitions */
#define XSPI_CTRL_direct_access_cfg__rmp_addr_en_POS                                12
#define XSPI_CTRL_direct_access_cfg__rmp_addr_en_WIDTH                              1
#define XSPI_CTRL_direct_access_cfg__rmp_addr_en_MASK                               (0x1 << XSPI_CTRL_direct_access_cfg__rmp_addr_en_POS)
#define XSPI_CTRL_direct_access_cfg__rmp_addr_en_SET(x)                             (((x) & 0x1 ) << XSPI_CTRL_direct_access_cfg__rmp_addr_en_POS)
#define XSPI_CTRL_direct_access_cfg__rmp_addr_en_CLEAR                              (~XSPI_CTRL_direct_access_cfg__rmp_addr_en_MASK)

/* Field dac_addr_mask definitions */
#define XSPI_CTRL_direct_access_cfg__dac_addr_mask_POS                              16
#define XSPI_CTRL_direct_access_cfg__dac_addr_mask_WIDTH                            13
#define XSPI_CTRL_direct_access_cfg__dac_addr_mask_MASK                             (0x1fff << XSPI_CTRL_direct_access_cfg__dac_addr_mask_POS)
#define XSPI_CTRL_direct_access_cfg__dac_addr_mask_SET(x)                           (((x) & 0x1fff ) << XSPI_CTRL_direct_access_cfg__dac_addr_mask_POS)
#define XSPI_CTRL_direct_access_cfg__dac_addr_mask_CLEAR                            (~XSPI_CTRL_direct_access_cfg__dac_addr_mask_MASK)


/* Register direct_access_rmp */
#define XSPI_CTRL_direct_access_rmp_OFFSET                                          0x39c
#define XSPI_CTRL_direct_access_rmp_SIZE                                            32
#define XSPI_CTRL_direct_access_rmp_RESET                                           0x0

/* Fields for register direct_access_rmp */

/* Field rmp_addr_val definitions */
#define XSPI_CTRL_direct_access_rmp__rmp_addr_val_POS                               0
#define XSPI_CTRL_direct_access_rmp__rmp_addr_val_WIDTH                             32
#define XSPI_CTRL_direct_access_rmp__rmp_addr_val_MASK                              (0xffffffff << XSPI_CTRL_direct_access_rmp__rmp_addr_val_POS)
#define XSPI_CTRL_direct_access_rmp__rmp_addr_val_SET(x)                            (((x) & 0xffffffff ) << XSPI_CTRL_direct_access_rmp__rmp_addr_val_POS)
#define XSPI_CTRL_direct_access_rmp__rmp_addr_val_CLEAR                             (~XSPI_CTRL_direct_access_rmp__rmp_addr_val_MASK)


/* Register direct_access_rmp_1 */
#define XSPI_CTRL_direct_access_rmp_1_OFFSET                                        0x3a0
#define XSPI_CTRL_direct_access_rmp_1_SIZE                                          32
#define XSPI_CTRL_direct_access_rmp_1_RESET                                         0x0

/* Fields for register direct_access_rmp_1 */

/* Field rmp_addr_val_1 definitions */
#define XSPI_CTRL_direct_access_rmp_1__rmp_addr_val_1_POS                           0
#define XSPI_CTRL_direct_access_rmp_1__rmp_addr_val_1_WIDTH                         32
#define XSPI_CTRL_direct_access_rmp_1__rmp_addr_val_1_MASK                          (0xffffffff << XSPI_CTRL_direct_access_rmp_1__rmp_addr_val_1_POS)
#define XSPI_CTRL_direct_access_rmp_1__rmp_addr_val_1_SET(x)                        (((x) & 0xffffffff ) << XSPI_CTRL_direct_access_rmp_1__rmp_addr_val_1_POS)
#define XSPI_CTRL_direct_access_rmp_1__rmp_addr_val_1_CLEAR                         (~XSPI_CTRL_direct_access_rmp_1__rmp_addr_val_1_MASK)


/* Register prog_seq_cfg_0 */
#define XSPI_CTRL_prog_seq_cfg_0_OFFSET                                             0x420
#define XSPI_CTRL_prog_seq_cfg_0_SIZE                                               32
#define XSPI_CTRL_prog_seq_cfg_0_RESET                                              0x3002

/* Fields for register prog_seq_cfg_0 */

/* Field prog_seq_p1_cmd_val definitions */
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_val_POS                           0
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_val_WIDTH                         8
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_val_MASK                          (0xff << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_val_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_val_SET(x)                        (((x) & 0xff ) << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_val_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_val_CLEAR                         (~XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_val_MASK)

/* Field prog_seq_p1_cmd_ios definitions */
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_ios_POS                           8
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_ios_WIDTH                         2
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_ios_MASK                          (0x3 << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_ios_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_ios_SET(x)                        (((x) & 0x3 ) << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_ios_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_ios_CLEAR                         (~XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_ios_MASK)

/* Field prog_seq_p1_cmd_edge definitions */
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_edge_POS                          11
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_edge_WIDTH                        1
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_edge_MASK                         (0x1 << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_edge_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_edge_SET(x)                       (((x) & 0x1 ) << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_edge_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_edge_CLEAR                        (~XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_cmd_edge_MASK)

/* Field prog_seq_p1_addr_cnt definitions */
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_cnt_POS                          12
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_cnt_WIDTH                        3
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_cnt_MASK                         (0x7 << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_cnt_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_cnt_SET(x)                       (((x) & 0x7 ) << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_cnt_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_cnt_CLEAR                        (~XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_cnt_MASK)

/* Field prog_seq_p1_addr_ios definitions */
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_ios_POS                          16
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_ios_WIDTH                        2
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_ios_MASK                         (0x3 << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_ios_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_ios_SET(x)                       (((x) & 0x3 ) << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_ios_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_ios_CLEAR                        (~XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_ios_MASK)

/* Field prog_seq_p1_addr_edge definitions */
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_edge_POS                         19
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_edge_WIDTH                       1
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_edge_MASK                        (0x1 << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_edge_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_edge_SET(x)                      (((x) & 0x1 ) << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_edge_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_edge_CLEAR                       (~XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_addr_edge_MASK)

/* Field prog_seq_p1_data_ios definitions */
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_ios_POS                          20
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_ios_WIDTH                        2
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_ios_MASK                         (0x3 << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_ios_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_ios_SET(x)                       (((x) & 0x3 ) << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_ios_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_ios_CLEAR                        (~XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_ios_MASK)

/* Field prog_seq_p1_data_edge definitions */
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_edge_POS                         23
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_edge_WIDTH                       1
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_edge_MASK                        (0x1 << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_edge_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_edge_SET(x)                      (((x) & 0x1 ) << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_edge_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_edge_CLEAR                       (~XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_data_edge_MASK)

/* Field prog_seq_p1_dummy_cnt definitions */
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_dummy_cnt_POS                         24
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_dummy_cnt_WIDTH                       6
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_dummy_cnt_MASK                        (0x3f << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_dummy_cnt_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_dummy_cnt_SET(x)                      (((x) & 0x3f ) << XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_dummy_cnt_POS)
#define XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_dummy_cnt_CLEAR                       (~XSPI_CTRL_prog_seq_cfg_0__prog_seq_p1_dummy_cnt_MASK)


/* Register prog_seq_cfg_1 */
#define XSPI_CTRL_prog_seq_cfg_1_OFFSET                                             0x424
#define XSPI_CTRL_prog_seq_cfg_1_SIZE                                               32
#define XSPI_CTRL_prog_seq_cfg_1_RESET                                              0xfd00

/* Fields for register prog_seq_cfg_1 */

/* Field prog_seq_p1_cmd_ext_en definitions */
#define XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_en_POS                        0
#define XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_en_WIDTH                      1
#define XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_en_MASK                       (0x1 << XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_en_POS)
#define XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_en_SET(x)                     (((x) & 0x1 ) << XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_en_POS)
#define XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_en_CLEAR                      (~XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_en_MASK)

/* Field prog_seq_p1_cmd_ext_val definitions */
#define XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_val_POS                       8
#define XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_val_WIDTH                     8
#define XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_val_MASK                      (0xff << XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_val_POS)
#define XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_val_SET(x)                    (((x) & 0xff ) << XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_val_POS)
#define XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_val_CLEAR                     (~XSPI_CTRL_prog_seq_cfg_1__prog_seq_p1_cmd_ext_val_MASK)


/* Register prog_seq_cfg_2 */
#define XSPI_CTRL_prog_seq_cfg_2_OFFSET                                             0x428
#define XSPI_CTRL_prog_seq_cfg_2_SIZE                                               32
#define XSPI_CTRL_prog_seq_cfg_2_RESET                                              0x2

/* Fields for register prog_seq_cfg_2 */

/* Field prog_seq_p2_mask_cmd_mod definitions */
#define XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_mask_cmd_mod_POS                      2
#define XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_mask_cmd_mod_WIDTH                    1
#define XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_mask_cmd_mod_MASK                     (0x1 << XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_mask_cmd_mod_POS)
#define XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_mask_cmd_mod_SET(x)                   (((x) & 0x1 ) << XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_mask_cmd_mod_POS)
#define XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_mask_cmd_mod_CLEAR                    (~XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_mask_cmd_mod_MASK)

/* Field prog_seq_p2_latency_cnt definitions */
#define XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_latency_cnt_POS                       8
#define XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_latency_cnt_WIDTH                     6
#define XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_latency_cnt_MASK                      (0x3f << XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_latency_cnt_POS)
#define XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_latency_cnt_SET(x)                    (((x) & 0x3f ) << XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_latency_cnt_POS)
#define XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_latency_cnt_CLEAR                     (~XSPI_CTRL_prog_seq_cfg_2__prog_seq_p2_latency_cnt_MASK)


/* Register read_seq_cfg_0 */
#define XSPI_CTRL_read_seq_cfg_0_OFFSET                                             0x430
#define XSPI_CTRL_read_seq_cfg_0_SIZE                                               32
#define XSPI_CTRL_read_seq_cfg_0_RESET                                              0x3003

/* Fields for register read_seq_cfg_0 */

/* Field read_seq_p1_cmd_val definitions */
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_val_POS                           0
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_val_WIDTH                         8
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_val_MASK                          (0xff << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_val_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_val_SET(x)                        (((x) & 0xff ) << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_val_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_val_CLEAR                         (~XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_val_MASK)

/* Field read_seq_p1_cmd_ios definitions */
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_ios_POS                           8
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_ios_WIDTH                         2
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_ios_MASK                          (0x3 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_ios_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_ios_SET(x)                        (((x) & 0x3 ) << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_ios_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_ios_CLEAR                         (~XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_ios_MASK)

/* Field read_seq_p1_cmd_edge definitions */
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_edge_POS                          11
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_edge_WIDTH                        1
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_edge_MASK                         (0x1 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_edge_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_edge_SET(x)                       (((x) & 0x1 ) << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_edge_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_edge_CLEAR                        (~XSPI_CTRL_read_seq_cfg_0__read_seq_p1_cmd_edge_MASK)

/* Field read_seq_p1_addr_cnt definitions */
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_cnt_POS                          12
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_cnt_WIDTH                        3
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_cnt_MASK                         (0x7 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_cnt_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_cnt_SET(x)                       (((x) & 0x7 ) << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_cnt_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_cnt_CLEAR                        (~XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_cnt_MASK)

/* Field read_seq_p1_addr_ios definitions */
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_ios_POS                          16
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_ios_WIDTH                        2
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_ios_MASK                         (0x3 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_ios_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_ios_SET(x)                       (((x) & 0x3 ) << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_ios_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_ios_CLEAR                        (~XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_ios_MASK)

/* Field read_seq_p1_addr_edge definitions */
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_edge_POS                         19
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_edge_WIDTH                       1
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_edge_MASK                        (0x1 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_edge_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_edge_SET(x)                      (((x) & 0x1 ) << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_edge_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_edge_CLEAR                       (~XSPI_CTRL_read_seq_cfg_0__read_seq_p1_addr_edge_MASK)

/* Field read_seq_p1_data_ios definitions */
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_ios_POS                          20
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_ios_WIDTH                        2
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_ios_MASK                         (0x3 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_ios_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_ios_SET(x)                       (((x) & 0x3 ) << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_ios_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_ios_CLEAR                        (~XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_ios_MASK)

/* Field read_seq_p1_data_edge definitions */
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_edge_POS                         23
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_edge_WIDTH                       1
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_edge_MASK                        (0x1 << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_edge_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_edge_SET(x)                      (((x) & 0x1 ) << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_edge_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_edge_CLEAR                       (~XSPI_CTRL_read_seq_cfg_0__read_seq_p1_data_edge_MASK)

/* Field read_seq_p1_dummy_cnt definitions */
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_dummy_cnt_POS                         24
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_dummy_cnt_WIDTH                       6
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_dummy_cnt_MASK                        (0x3f << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_dummy_cnt_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_dummy_cnt_SET(x)                      (((x) & 0x3f ) << XSPI_CTRL_read_seq_cfg_0__read_seq_p1_dummy_cnt_POS)
#define XSPI_CTRL_read_seq_cfg_0__read_seq_p1_dummy_cnt_CLEAR                       (~XSPI_CTRL_read_seq_cfg_0__read_seq_p1_dummy_cnt_MASK)


/* Register read_seq_cfg_1 */
#define XSPI_CTRL_read_seq_cfg_1_OFFSET                                             0x434
#define XSPI_CTRL_read_seq_cfg_1_SIZE                                               32
#define XSPI_CTRL_read_seq_cfg_1_RESET                                              0xfc00

/* Fields for register read_seq_cfg_1 */

/* Field read_seq_p1_cmd_ext_en definitions */
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_POS                        0
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_WIDTH                      1
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_MASK                       (0x1 << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_SET(x)                     (((x) & 0x1 ) << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_CLEAR                      (~XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_MASK)

/* Field read_seq_p1_cmd_ext_val definitions */
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_POS                       8
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_WIDTH                     8
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_MASK                      (0xff << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_SET(x)                    (((x) & 0xff ) << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_CLEAR                     (~XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_MASK)

/* Field read_seq_p1_mb_dummy_cnt definitions */
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_POS                      24
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_WIDTH                    6
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_MASK                     (0x3f << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_SET(x)                   (((x) & 0x3f ) << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_CLEAR                    (~XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_MASK)

/* Field read_seq_p1_mb_en definitions */
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_POS                             31
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_WIDTH                           1
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_MASK                            (0x1 << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_SET(x)                          (((x) & 0x1 ) << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_CLEAR                           (~XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_MASK)


/* Register read_seq_cfg_2 */
#define XSPI_CTRL_read_seq_cfg_2_OFFSET                                             0x438
#define XSPI_CTRL_read_seq_cfg_2_SIZE                                               32
#define XSPI_CTRL_read_seq_cfg_2_RESET                                              0xf0a

/* Fields for register read_seq_cfg_2 */

/* Field read_seq_p2_mask_cmd_mod definitions */
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_POS                      2
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_WIDTH                    1
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_MASK                     (0x1 << XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_POS)
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_SET(x)                   (((x) & 0x1 ) << XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_POS)
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_CLEAR                    (~XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_MASK)

/* Field read_seq_p2_hf_bound_en definitions */
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_POS                       3
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_WIDTH                     1
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_MASK                      (0x1 << XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_POS)
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_SET(x)                    (((x) & 0x1 ) << XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_POS)
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_CLEAR                     (~XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_MASK)

/* Field read_seq_p2_latency_cnt definitions */
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_POS                       8
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_WIDTH                     6
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_MASK                      (0x3f << XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_POS)
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_SET(x)                    (((x) & 0x3f ) << XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_POS)
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_CLEAR                     (~XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_MASK)


/* Register we_seq_cfg_0 */
#define XSPI_CTRL_we_seq_cfg_0_OFFSET                                               0x440
#define XSPI_CTRL_we_seq_cfg_0_SIZE                                                 32
#define XSPI_CTRL_we_seq_cfg_0_RESET                                                0x1f90006

/* Fields for register we_seq_cfg_0 */

/* Field we_seq_p1_cmd_val definitions */
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_POS                               0
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_WIDTH                             8
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_MASK                              (0xff << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_SET(x)                            (((x) & 0xff ) << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_CLEAR                             (~XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_MASK)

/* Field we_seq_p1_cmd_ios definitions */
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_POS                               8
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_WIDTH                             2
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_MASK                              (0x3 << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_SET(x)                            (((x) & 0x3 ) << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_CLEAR                             (~XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_MASK)

/* Field we_seq_p1_cmd_edge definitions */
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_POS                              11
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_WIDTH                            1
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_MASK                             (0x1 << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_SET(x)                           (((x) & 0x1 ) << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_CLEAR                            (~XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_MASK)

/* Field we_seq_p1_cmd_ext_en definitions */
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_en_POS                            15
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_en_WIDTH                          1
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_en_MASK                           (0x1 << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_en_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_en_SET(x)                         (((x) & 0x1 ) << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_en_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_en_CLEAR                          (~XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_en_MASK)

/* Field we_seq_p1_cmd_ext_val definitions */
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_val_POS                           16
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_val_WIDTH                         8
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_val_MASK                          (0xff << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_val_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_val_SET(x)                        (((x) & 0xff ) << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_val_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_val_CLEAR                         (~XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ext_val_MASK)

/* Field we_seq_p1_en definitions */
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_en_POS                                    24
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_en_WIDTH                                  1
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_en_MASK                                   (0x1 << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_en_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_en_SET(x)                                 (((x) & 0x1 ) << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_en_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_en_CLEAR                                  (~XSPI_CTRL_we_seq_cfg_0__we_seq_p1_en_MASK)


/* Register stat_seq_cfg_0 */
#define XSPI_CTRL_stat_seq_cfg_0_OFFSET                                             0x450
#define XSPI_CTRL_stat_seq_cfg_0_SIZE                                               32
#define XSPI_CTRL_stat_seq_cfg_0_RESET                                              0x0

/* Fields for register stat_seq_cfg_0 */

/* Field stat_seq_p1_cmd_ios definitions */
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ios_POS                           0
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ios_WIDTH                         2
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ios_MASK                          (0x3 << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ios_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ios_SET(x)                        (((x) & 0x3 ) << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ios_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ios_CLEAR                         (~XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ios_MASK)

/* Field stat_seq_p1_cmd_edge definitions */
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_edge_POS                          4
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_edge_WIDTH                        1
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_edge_MASK                         (0x1 << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_edge_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_edge_SET(x)                       (((x) & 0x1 ) << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_edge_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_edge_CLEAR                        (~XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_edge_MASK)

/* Field stat_seq_p1_cmd_ext_en definitions */
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ext_en_POS                        5
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ext_en_WIDTH                      1
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ext_en_MASK                       (0x1 << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ext_en_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ext_en_SET(x)                     (((x) & 0x1 ) << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ext_en_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ext_en_CLEAR                      (~XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_cmd_ext_en_MASK)

/* Field stat_seq_p1_addr_cnt definitions */
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_cnt_POS                          8
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_cnt_WIDTH                        2
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_cnt_MASK                         (0x3 << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_cnt_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_cnt_SET(x)                       (((x) & 0x3 ) << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_cnt_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_cnt_CLEAR                        (~XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_cnt_MASK)

/* Field stat_seq_p1_addr_ios definitions */
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_ios_POS                          10
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_ios_WIDTH                        2
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_ios_MASK                         (0x3 << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_ios_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_ios_SET(x)                       (((x) & 0x3 ) << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_ios_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_ios_CLEAR                        (~XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_ios_MASK)

/* Field stat_seq_p1_addr_edge definitions */
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_edge_POS                         12
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_edge_WIDTH                       1
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_edge_MASK                        (0x1 << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_edge_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_edge_SET(x)                      (((x) & 0x1 ) << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_edge_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_edge_CLEAR                       (~XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_addr_edge_MASK)

/* Field stat_seq_p1_data_ios definitions */
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_ios_POS                          20
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_ios_WIDTH                        2
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_ios_MASK                         (0x3 << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_ios_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_ios_SET(x)                       (((x) & 0x3 ) << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_ios_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_ios_CLEAR                        (~XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_ios_MASK)

/* Field stat_seq_p1_data_edge definitions */
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_edge_POS                         22
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_edge_WIDTH                       1
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_edge_MASK                        (0x1 << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_edge_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_edge_SET(x)                      (((x) & 0x1 ) << XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_edge_POS)
#define XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_edge_CLEAR                       (~XSPI_CTRL_stat_seq_cfg_0__stat_seq_p1_data_edge_MASK)


/* Register stat_seq_cfg_1 */
#define XSPI_CTRL_stat_seq_cfg_1_OFFSET                                             0x454
#define XSPI_CTRL_stat_seq_cfg_1_SIZE                                               32
#define XSPI_CTRL_stat_seq_cfg_1_RESET                                              0x0

/* Fields for register stat_seq_cfg_1 */

/* Field stat_seq_p1_dev_rdy_dummy_cnt definitions */
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_dummy_cnt_POS                 0
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_dummy_cnt_WIDTH               6
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_dummy_cnt_MASK                (0x3f << XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_dummy_cnt_POS)
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_dummy_cnt_SET(x)              (((x) & 0x3f ) << XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_dummy_cnt_POS)
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_dummy_cnt_CLEAR               (~XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_dummy_cnt_MASK)

/* Field stat_seq_p1_dev_rdy_addr_en definitions */
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_addr_en_POS                   6
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_addr_en_WIDTH                 1
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_addr_en_MASK                  (0x1 << XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_addr_en_POS)
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_addr_en_SET(x)                (((x) & 0x1 ) << XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_addr_en_POS)
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_addr_en_CLEAR                 (~XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_dev_rdy_addr_en_MASK)

/* Field stat_seq_p1_prog_fail_dummy_cnt definitions */
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_dummy_cnt_POS               16
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_dummy_cnt_WIDTH             6
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_dummy_cnt_MASK              (0x3f << XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_dummy_cnt_POS)
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_dummy_cnt_SET(x)            (((x) & 0x3f ) << XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_dummy_cnt_POS)
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_dummy_cnt_CLEAR             (~XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_dummy_cnt_MASK)

/* Field stat_seq_p1_prog_fail_addr_en definitions */
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_addr_en_POS                 22
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_addr_en_WIDTH               1
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_addr_en_MASK                (0x1 << XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_addr_en_POS)
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_addr_en_SET(x)              (((x) & 0x1 ) << XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_addr_en_POS)
#define XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_addr_en_CLEAR               (~XSPI_CTRL_stat_seq_cfg_1__stat_seq_p1_prog_fail_addr_en_MASK)


/* Register stat_seq_cfg_2 */
#define XSPI_CTRL_stat_seq_cfg_2_OFFSET                                             0x458
#define XSPI_CTRL_stat_seq_cfg_2_SIZE                                               32
#define XSPI_CTRL_stat_seq_cfg_2_RESET                                              0x5050505

/* Fields for register stat_seq_cfg_2 */

/* Field stat_seq_p1_dev_rdy_cmd_val definitions */
#define XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_dev_rdy_cmd_val_POS                   0
#define XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_dev_rdy_cmd_val_WIDTH                 8
#define XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_dev_rdy_cmd_val_MASK                  (0xff << XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_dev_rdy_cmd_val_POS)
#define XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_dev_rdy_cmd_val_SET(x)                (((x) & 0xff ) << XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_dev_rdy_cmd_val_POS)
#define XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_dev_rdy_cmd_val_CLEAR                 (~XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_dev_rdy_cmd_val_MASK)

/* Field stat_seq_p1_prog_fail_cmd_val definitions */
#define XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_prog_fail_cmd_val_POS                 24
#define XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_prog_fail_cmd_val_WIDTH               8
#define XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_prog_fail_cmd_val_MASK                (0xff << XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_prog_fail_cmd_val_POS)
#define XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_prog_fail_cmd_val_SET(x)              (((x) & 0xff ) << XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_prog_fail_cmd_val_POS)
#define XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_prog_fail_cmd_val_CLEAR               (~XSPI_CTRL_stat_seq_cfg_2__stat_seq_p1_prog_fail_cmd_val_MASK)


/* Register stat_seq_cfg_3 */
#define XSPI_CTRL_stat_seq_cfg_3_OFFSET                                             0x45c
#define XSPI_CTRL_stat_seq_cfg_3_SIZE                                               32
#define XSPI_CTRL_stat_seq_cfg_3_RESET                                              0xfafafafa

/* Fields for register stat_seq_cfg_3 */

/* Field stat_seq_p1_dev_rdy_cmd_ext_val definitions */
#define XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_dev_rdy_cmd_ext_val_POS               0
#define XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_dev_rdy_cmd_ext_val_WIDTH             8
#define XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_dev_rdy_cmd_ext_val_MASK              (0xff << XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_dev_rdy_cmd_ext_val_POS)
#define XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_dev_rdy_cmd_ext_val_SET(x)            (((x) & 0xff ) << XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_dev_rdy_cmd_ext_val_POS)
#define XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_dev_rdy_cmd_ext_val_CLEAR             (~XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_dev_rdy_cmd_ext_val_MASK)

/* Field stat_seq_p1_prog_fail_cmd_ext_val definitions */
#define XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_prog_fail_cmd_ext_val_POS             24
#define XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_prog_fail_cmd_ext_val_WIDTH           8
#define XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_prog_fail_cmd_ext_val_MASK            (0xff << XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_prog_fail_cmd_ext_val_POS)
#define XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_prog_fail_cmd_ext_val_SET(x)          (((x) & 0xff ) << XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_prog_fail_cmd_ext_val_POS)
#define XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_prog_fail_cmd_ext_val_CLEAR           (~XSPI_CTRL_stat_seq_cfg_3__stat_seq_p1_prog_fail_cmd_ext_val_MASK)


/* Register stat_seq_cfg_4 */
#define XSPI_CTRL_stat_seq_cfg_4_OFFSET                                             0x460
#define XSPI_CTRL_stat_seq_cfg_4_SIZE                                               32
#define XSPI_CTRL_stat_seq_cfg_4_RESET                                              0xf00

/* Fields for register stat_seq_cfg_4 */

/* Field stat_seq_p2_mask_cmd_mod definitions */
#define XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_mask_cmd_mod_POS                      2
#define XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_mask_cmd_mod_WIDTH                    1
#define XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_mask_cmd_mod_MASK                     (0x1 << XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_mask_cmd_mod_POS)
#define XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_mask_cmd_mod_SET(x)                   (((x) & 0x1 ) << XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_mask_cmd_mod_POS)
#define XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_mask_cmd_mod_CLEAR                    (~XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_mask_cmd_mod_MASK)

/* Field stat_seq_p2_latency_cnt definitions */
#define XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_latency_cnt_POS                       8
#define XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_latency_cnt_WIDTH                     6
#define XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_latency_cnt_MASK                      (0x3f << XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_latency_cnt_POS)
#define XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_latency_cnt_SET(x)                    (((x) & 0x3f ) << XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_latency_cnt_POS)
#define XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_latency_cnt_CLEAR                     (~XSPI_CTRL_stat_seq_cfg_4__stat_seq_p2_latency_cnt_MASK)


/* Register stat_seq_cfg_5 */
#define XSPI_CTRL_stat_seq_cfg_5_OFFSET                                             0x464
#define XSPI_CTRL_stat_seq_cfg_5_SIZE                                               32
#define XSPI_CTRL_stat_seq_cfg_5_RESET                                              0x40

/* Fields for register stat_seq_cfg_5 */

/* Field stat_seq_dev_rdy_idx definitions */
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_idx_POS                          0
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_idx_WIDTH                        4
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_idx_MASK                         (0xf << XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_idx_POS)
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_idx_SET(x)                       (((x) & 0xf ) << XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_idx_POS)
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_idx_CLEAR                        (~XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_idx_MASK)

/* Field stat_seq_dev_rdy_val definitions */
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_val_POS                          4
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_val_WIDTH                        1
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_val_MASK                         (0x1 << XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_val_POS)
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_val_SET(x)                       (((x) & 0x1 ) << XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_val_POS)
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_val_CLEAR                        (~XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_val_MASK)

/* Field stat_seq_dev_rdy_en definitions */
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_en_POS                           6
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_en_WIDTH                         1
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_en_MASK                          (0x1 << XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_en_POS)
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_en_SET(x)                        (((x) & 0x1 ) << XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_en_POS)
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_en_CLEAR                         (~XSPI_CTRL_stat_seq_cfg_5__stat_seq_dev_rdy_en_MASK)

/* Field stat_seq_prog_fail_idx definitions */
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_idx_POS                        24
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_idx_WIDTH                      4
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_idx_MASK                       (0xf << XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_idx_POS)
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_idx_SET(x)                     (((x) & 0xf ) << XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_idx_POS)
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_idx_CLEAR                      (~XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_idx_MASK)

/* Field stat_seq_prog_fail_val definitions */
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_val_POS                        28
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_val_WIDTH                      1
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_val_MASK                       (0x1 << XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_val_POS)
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_val_SET(x)                     (((x) & 0x1 ) << XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_val_POS)
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_val_CLEAR                      (~XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_val_MASK)

/* Field stat_seq_prog_fail_en definitions */
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_en_POS                         30
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_en_WIDTH                       1
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_en_MASK                        (0x1 << XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_en_POS)
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_en_SET(x)                      (((x) & 0x1 ) << XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_en_POS)
#define XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_en_CLEAR                       (~XSPI_CTRL_stat_seq_cfg_5__stat_seq_prog_fail_en_MASK)


/* Register stat_seq_cfg_7 */
#define XSPI_CTRL_stat_seq_cfg_7_OFFSET                                             0x46c
#define XSPI_CTRL_stat_seq_cfg_7_SIZE                                               32
#define XSPI_CTRL_stat_seq_cfg_7_RESET                                              0x0

/* Fields for register stat_seq_cfg_7 */

/* Field stat_seq_dev_rdy_addr definitions */
#define XSPI_CTRL_stat_seq_cfg_7__stat_seq_dev_rdy_addr_POS                         0
#define XSPI_CTRL_stat_seq_cfg_7__stat_seq_dev_rdy_addr_WIDTH                       32
#define XSPI_CTRL_stat_seq_cfg_7__stat_seq_dev_rdy_addr_MASK                        (0xffffffff << XSPI_CTRL_stat_seq_cfg_7__stat_seq_dev_rdy_addr_POS)
#define XSPI_CTRL_stat_seq_cfg_7__stat_seq_dev_rdy_addr_SET(x)                      (((x) & 0xffffffff ) << XSPI_CTRL_stat_seq_cfg_7__stat_seq_dev_rdy_addr_POS)
#define XSPI_CTRL_stat_seq_cfg_7__stat_seq_dev_rdy_addr_CLEAR                       (~XSPI_CTRL_stat_seq_cfg_7__stat_seq_dev_rdy_addr_MASK)


/* Register stat_seq_cfg_8 */
#define XSPI_CTRL_stat_seq_cfg_8_OFFSET                                             0x470
#define XSPI_CTRL_stat_seq_cfg_8_SIZE                                               32
#define XSPI_CTRL_stat_seq_cfg_8_RESET                                              0x0

/* Fields for register stat_seq_cfg_8 */

/* Field stat_seq_prog_fail_addr definitions */
#define XSPI_CTRL_stat_seq_cfg_8__stat_seq_prog_fail_addr_POS                       0
#define XSPI_CTRL_stat_seq_cfg_8__stat_seq_prog_fail_addr_WIDTH                     32
#define XSPI_CTRL_stat_seq_cfg_8__stat_seq_prog_fail_addr_MASK                      (0xffffffff << XSPI_CTRL_stat_seq_cfg_8__stat_seq_prog_fail_addr_POS)
#define XSPI_CTRL_stat_seq_cfg_8__stat_seq_prog_fail_addr_SET(x)                    (((x) & 0xffffffff ) << XSPI_CTRL_stat_seq_cfg_8__stat_seq_prog_fail_addr_POS)
#define XSPI_CTRL_stat_seq_cfg_8__stat_seq_prog_fail_addr_CLEAR                     (~XSPI_CTRL_stat_seq_cfg_8__stat_seq_prog_fail_addr_MASK)


/* Register stat_seq_cfg_10 */
#define XSPI_CTRL_stat_seq_cfg_10_OFFSET                                            0x478
#define XSPI_CTRL_stat_seq_cfg_10_SIZE                                              32
#define XSPI_CTRL_stat_seq_cfg_10_RESET                                             0x0

/* Fields for register stat_seq_cfg_10 */

/* Field stat_seq_ecc_fail_mask definitions */
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_mask_POS                       0
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_mask_WIDTH                     8
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_mask_MASK                      (0xff << XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_mask_POS)
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_mask_SET(x)                    (((x) & 0xff ) << XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_mask_POS)
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_mask_CLEAR                     (~XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_mask_MASK)

/* Field stat_seq_ecc_fail_val definitions */
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_val_POS                        8
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_val_WIDTH                      8
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_val_MASK                       (0xff << XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_val_POS)
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_val_SET(x)                     (((x) & 0xff ) << XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_val_POS)
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_val_CLEAR                      (~XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_val_MASK)

/* Field stat_seq_ecc_corr_val definitions */
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_corr_val_POS                        16
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_corr_val_WIDTH                      8
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_corr_val_MASK                       (0xff << XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_corr_val_POS)
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_corr_val_SET(x)                     (((x) & 0xff ) << XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_corr_val_POS)
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_corr_val_CLEAR                      (~XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_corr_val_MASK)

/* Field stat_seq_ecc_fail_en definitions */
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_en_POS                         31
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_en_WIDTH                       1
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_en_MASK                        (0x1 << XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_en_POS)
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_en_SET(x)                      (((x) & 0x1 ) << XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_en_POS)
#define XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_en_CLEAR                       (~XSPI_CTRL_stat_seq_cfg_10__stat_seq_ecc_fail_en_MASK)


/* Register xspi_ctrl_version */
#define XSPI_CTRL_xspi_ctrl_version_OFFSET                                          0xf00
#define XSPI_CTRL_xspi_ctrl_version_SIZE                                            32
#define XSPI_CTRL_xspi_ctrl_version_RESET                                           0x65230106

/* Fields for register xspi_ctrl_version */

/* Field xspi_ctrl_rev definitions */
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_rev_POS                              0
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_rev_WIDTH                            8
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_rev_MASK                             (0xff << XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_rev_POS)
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_rev_SET(x)                           (((x) & 0xff ) << XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_rev_POS)
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_rev_CLEAR                            (~XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_rev_MASK)

/* Field xspi_ctrl_fix definitions */
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_fix_POS                              8
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_fix_WIDTH                            8
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_fix_MASK                             (0xff << XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_fix_POS)
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_fix_SET(x)                           (((x) & 0xff ) << XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_fix_POS)
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_fix_CLEAR                            (~XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_fix_MASK)

/* Field xspi_ctrl_magic_number definitions */
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_magic_number_POS                     16
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_magic_number_WIDTH                   16
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_magic_number_MASK                    (0xffff << XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_magic_number_POS)
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_magic_number_SET(x)                  (((x) & 0xffff ) << XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_magic_number_POS)
#define XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_magic_number_CLEAR                   (~XSPI_CTRL_xspi_ctrl_version__xspi_ctrl_magic_number_MASK)


/* Register ctrl_features_reg */
#define XSPI_CTRL_ctrl_features_reg_OFFSET                                          0xf04
#define XSPI_CTRL_ctrl_features_reg_SIZE                                            32
#define XSPI_CTRL_ctrl_features_reg_RESET                                           0x03700003

/* Fields for register ctrl_features_reg */

/* Field asf_available definitions */
#define XSPI_CTRL_ctrl_features_reg__asf_available_POS                              12
#define XSPI_CTRL_ctrl_features_reg__asf_available_WIDTH                            1
#define XSPI_CTRL_ctrl_features_reg__asf_available_MASK                             (0x1 << XSPI_CTRL_ctrl_features_reg__asf_available_POS)
#define XSPI_CTRL_ctrl_features_reg__asf_available_SET(x)                           (((x) & 0x1 ) << XSPI_CTRL_ctrl_features_reg__asf_available_POS)
#define XSPI_CTRL_ctrl_features_reg__asf_available_CLEAR                            (~XSPI_CTRL_ctrl_features_reg__asf_available_MASK)

/* Field boot_available definitions */
#define XSPI_CTRL_ctrl_features_reg__boot_available_POS                             16
#define XSPI_CTRL_ctrl_features_reg__boot_available_WIDTH                           1
#define XSPI_CTRL_ctrl_features_reg__boot_available_MASK                            (0x1 << XSPI_CTRL_ctrl_features_reg__boot_available_POS)
#define XSPI_CTRL_ctrl_features_reg__boot_available_SET(x)                          (((x) & 0x1 ) << XSPI_CTRL_ctrl_features_reg__boot_available_POS)
#define XSPI_CTRL_ctrl_features_reg__boot_available_CLEAR                           (~XSPI_CTRL_ctrl_features_reg__boot_available_MASK)

/* Field dma_intf definitions */
#define XSPI_CTRL_ctrl_features_reg__dma_intf_POS                                   18
#define XSPI_CTRL_ctrl_features_reg__dma_intf_WIDTH                                 2
#define XSPI_CTRL_ctrl_features_reg__dma_intf_MASK                                  (0x3 << XSPI_CTRL_ctrl_features_reg__dma_intf_POS)
#define XSPI_CTRL_ctrl_features_reg__dma_intf_SET(x)                                (((x) & 0x3 ) << XSPI_CTRL_ctrl_features_reg__dma_intf_POS)
#define XSPI_CTRL_ctrl_features_reg__dma_intf_CLEAR                                 (~XSPI_CTRL_ctrl_features_reg__dma_intf_MASK)

/* Field dma_addr_width definitions */
#define XSPI_CTRL_ctrl_features_reg__dma_addr_width_POS                             20
#define XSPI_CTRL_ctrl_features_reg__dma_addr_width_WIDTH                           1
#define XSPI_CTRL_ctrl_features_reg__dma_addr_width_MASK                            (0x1 << XSPI_CTRL_ctrl_features_reg__dma_addr_width_POS)
#define XSPI_CTRL_ctrl_features_reg__dma_addr_width_SET(x)                          (((x) & 0x1 ) << XSPI_CTRL_ctrl_features_reg__dma_addr_width_POS)
#define XSPI_CTRL_ctrl_features_reg__dma_addr_width_CLEAR                           (~XSPI_CTRL_ctrl_features_reg__dma_addr_width_MASK)

/* Field dma_data_width definitions */
#define XSPI_CTRL_ctrl_features_reg__dma_data_width_POS                             21
#define XSPI_CTRL_ctrl_features_reg__dma_data_width_WIDTH                           1
#define XSPI_CTRL_ctrl_features_reg__dma_data_width_MASK                            (0x1 << XSPI_CTRL_ctrl_features_reg__dma_data_width_POS)
#define XSPI_CTRL_ctrl_features_reg__dma_data_width_SET(x)                          (((x) & 0x1 ) << XSPI_CTRL_ctrl_features_reg__dma_data_width_POS)
#define XSPI_CTRL_ctrl_features_reg__dma_data_width_CLEAR                           (~XSPI_CTRL_ctrl_features_reg__dma_data_width_MASK)

/* Field sfr_intf definitions */
#define XSPI_CTRL_ctrl_features_reg__sfr_intf_POS                                   22
#define XSPI_CTRL_ctrl_features_reg__sfr_intf_WIDTH                                 2
#define XSPI_CTRL_ctrl_features_reg__sfr_intf_MASK                                  (0x3 << XSPI_CTRL_ctrl_features_reg__sfr_intf_POS)
#define XSPI_CTRL_ctrl_features_reg__sfr_intf_SET(x)                                (((x) & 0x3 ) << XSPI_CTRL_ctrl_features_reg__sfr_intf_POS)
#define XSPI_CTRL_ctrl_features_reg__sfr_intf_CLEAR                                 (~XSPI_CTRL_ctrl_features_reg__sfr_intf_MASK)

/* Field n_banks definitions */
#define XSPI_CTRL_ctrl_features_reg__n_banks_POS                                    24
#define XSPI_CTRL_ctrl_features_reg__n_banks_WIDTH                                  2
#define XSPI_CTRL_ctrl_features_reg__n_banks_MASK                                   (0x3 << XSPI_CTRL_ctrl_features_reg__n_banks_POS)
#define XSPI_CTRL_ctrl_features_reg__n_banks_SET(x)                                 (((x) & 0x3 ) << XSPI_CTRL_ctrl_features_reg__n_banks_POS)
#define XSPI_CTRL_ctrl_features_reg__n_banks_CLEAR                                  (~XSPI_CTRL_ctrl_features_reg__n_banks_MASK)


/* Register wp_settings */
#define XSPI_CTRL_wp_settings_OFFSET                                                0x1000
#define XSPI_CTRL_wp_settings_SIZE                                                  32
#define XSPI_CTRL_wp_settings_RESET                                                 0x1

/* Fields for register wp_settings */

/* Field wp definitions */
#define XSPI_CTRL_wp_settings__wp_POS                                               0
#define XSPI_CTRL_wp_settings__wp_WIDTH                                             1
#define XSPI_CTRL_wp_settings__wp_MASK                                              (0x1 << XSPI_CTRL_wp_settings__wp_POS)
#define XSPI_CTRL_wp_settings__wp_SET(x)                                            (((x) & 0x1 ) << XSPI_CTRL_wp_settings__wp_POS)
#define XSPI_CTRL_wp_settings__wp_CLEAR                                             (~XSPI_CTRL_wp_settings__wp_MASK)

/* Field wp_enable definitions */
#define XSPI_CTRL_wp_settings__wp_enable_POS                                        1
#define XSPI_CTRL_wp_settings__wp_enable_WIDTH                                      1
#define XSPI_CTRL_wp_settings__wp_enable_MASK                                       (0x1 << XSPI_CTRL_wp_settings__wp_enable_POS)
#define XSPI_CTRL_wp_settings__wp_enable_SET(x)                                     (((x) & 0x1 ) << XSPI_CTRL_wp_settings__wp_enable_POS)
#define XSPI_CTRL_wp_settings__wp_enable_CLEAR                                      (~XSPI_CTRL_wp_settings__wp_enable_MASK)


/* Register reset_pin_settings */
#define XSPI_CTRL_reset_pin_settings_OFFSET                                         0x1004
#define XSPI_CTRL_reset_pin_settings_SIZE                                           32
#define XSPI_CTRL_reset_pin_settings_RESET                                          0x00000001

/* Fields for register reset_pin_settings */

/* Field sw_ctrled_hw_rst definitions */
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_POS                          0
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_WIDTH                        1
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_MASK                         (0x1 << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_SET(x)                       (((x) & 0x1 ) << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_CLEAR                        (~XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_MASK)

/* Field rst_dq3_enable definitions */
#define XSPI_CTRL_reset_pin_settings__rst_dq3_enable_POS                            1
#define XSPI_CTRL_reset_pin_settings__rst_dq3_enable_WIDTH                          1
#define XSPI_CTRL_reset_pin_settings__rst_dq3_enable_MASK                           (0x1 << XSPI_CTRL_reset_pin_settings__rst_dq3_enable_POS)
#define XSPI_CTRL_reset_pin_settings__rst_dq3_enable_SET(x)                         (((x) & 0x1 ) << XSPI_CTRL_reset_pin_settings__rst_dq3_enable_POS)
#define XSPI_CTRL_reset_pin_settings__rst_dq3_enable_CLEAR                          (~XSPI_CTRL_reset_pin_settings__rst_dq3_enable_MASK)

/* Field sw_ctrled_hw_rst_option definitions */
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_option_POS                   4
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_option_WIDTH                 1
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_option_MASK                  (0x1 << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_option_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_option_SET(x)                (((x) & 0x1 ) << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_option_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_option_CLEAR                 (~XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_option_MASK)

/* Field sw_ctrled_hw_rst_bank0 definitions */
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank0_POS                    8
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank0_WIDTH                  1
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank0_MASK                   (0x1 << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank0_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank0_SET(x)                 (((x) & 0x1 ) << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank0_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank0_CLEAR                  (~XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank0_MASK)

/* Field sw_ctrled_hw_rst_bank1 definitions */
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank1_POS                    9
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank1_WIDTH                  1
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank1_MASK                   (0x1 << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank1_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank1_SET(x)                 (((x) & 0x1 ) << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank1_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank1_CLEAR                  (~XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank1_MASK)

/* Field sw_ctrled_hw_rst_bank2 definitions */
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank2_POS                    10
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank2_WIDTH                  1
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank2_MASK                   (0x1 << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank2_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank2_SET(x)                 (((x) & 0x1 ) << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank2_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank2_CLEAR                  (~XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank2_MASK)

/* Field sw_ctrled_hw_rst_bank3 definitions */
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank3_POS                    11
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank3_WIDTH                  1
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank3_MASK                   (0x1 << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank3_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank3_SET(x)                 (((x) & 0x1 ) << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank3_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank3_CLEAR                  (~XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank3_MASK)

/* Field sw_ctrled_hw_rst_bank4 definitions */
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank4_POS                    12
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank4_WIDTH                  1
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank4_MASK                   (0x1 << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank4_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank4_SET(x)                 (((x) & 0x1 ) << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank4_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank4_CLEAR                  (~XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank4_MASK)

/* Field sw_ctrled_hw_rst_bank5 definitions */
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank5_POS                    13
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank5_WIDTH                  1
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank5_MASK                   (0x1 << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank5_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank5_SET(x)                 (((x) & 0x1 ) << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank5_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank5_CLEAR                  (~XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank5_MASK)

/* Field sw_ctrled_hw_rst_bank6 definitions */
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank6_POS                    14
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank6_WIDTH                  1
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank6_MASK                   (0x1 << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank6_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank6_SET(x)                 (((x) & 0x1 ) << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank6_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank6_CLEAR                  (~XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank6_MASK)

/* Field sw_ctrled_hw_rst_bank7 definitions */
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank7_POS                    15
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank7_WIDTH                  1
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank7_MASK                   (0x1 << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank7_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank7_SET(x)                 (((x) & 0x1 ) << XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank7_POS)
#define XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank7_CLEAR                  (~XSPI_CTRL_reset_pin_settings__sw_ctrled_hw_rst_bank7_MASK)


/* Register clock_mode_settings */
#define XSPI_CTRL_clock_mode_settings_OFFSET                                        0x1008
#define XSPI_CTRL_clock_mode_settings_SIZE                                          32
#define XSPI_CTRL_clock_mode_settings_RESET                                         0x00000000

/* Fields for register clock_mode_settings */

/* Field spi_clock_mode definitions */
#define XSPI_CTRL_clock_mode_settings__spi_clock_mode_POS                           0
#define XSPI_CTRL_clock_mode_settings__spi_clock_mode_WIDTH                         1
#define XSPI_CTRL_clock_mode_settings__spi_clock_mode_MASK                          (0x1 << XSPI_CTRL_clock_mode_settings__spi_clock_mode_POS)
#define XSPI_CTRL_clock_mode_settings__spi_clock_mode_SET(x)                        (((x) & 0x1 ) << XSPI_CTRL_clock_mode_settings__spi_clock_mode_POS)
#define XSPI_CTRL_clock_mode_settings__spi_clock_mode_CLEAR                         (~XSPI_CTRL_clock_mode_settings__spi_clock_mode_MASK)


/* Register jedec_rst_timing_reg */
#define XSPI_CTRL_jedec_rst_timing_reg_OFFSET                                       0x100c
#define XSPI_CTRL_jedec_rst_timing_reg_SIZE                                         32
#define XSPI_CTRL_jedec_rst_timing_reg_RESET                                        0x00008080

/* Fields for register jedec_rst_timing_reg */

/* Field tCSH_delay definitions */
#define XSPI_CTRL_jedec_rst_timing_reg__tCSH_delay_POS                              0
#define XSPI_CTRL_jedec_rst_timing_reg__tCSH_delay_WIDTH                            8
#define XSPI_CTRL_jedec_rst_timing_reg__tCSH_delay_MASK                             (0xff << XSPI_CTRL_jedec_rst_timing_reg__tCSH_delay_POS)
#define XSPI_CTRL_jedec_rst_timing_reg__tCSH_delay_SET(x)                           (((x) & 0xff ) << XSPI_CTRL_jedec_rst_timing_reg__tCSH_delay_POS)
#define XSPI_CTRL_jedec_rst_timing_reg__tCSH_delay_CLEAR                            (~XSPI_CTRL_jedec_rst_timing_reg__tCSH_delay_MASK)

/* Field tCSL_delay definitions */
#define XSPI_CTRL_jedec_rst_timing_reg__tCSL_delay_POS                              8
#define XSPI_CTRL_jedec_rst_timing_reg__tCSL_delay_WIDTH                            8
#define XSPI_CTRL_jedec_rst_timing_reg__tCSL_delay_MASK                             (0xff << XSPI_CTRL_jedec_rst_timing_reg__tCSL_delay_POS)
#define XSPI_CTRL_jedec_rst_timing_reg__tCSL_delay_SET(x)                           (((x) & 0xff ) << XSPI_CTRL_jedec_rst_timing_reg__tCSL_delay_POS)
#define XSPI_CTRL_jedec_rst_timing_reg__tCSL_delay_CLEAR                            (~XSPI_CTRL_jedec_rst_timing_reg__tCSL_delay_MASK)


/* Register dev_delay_reg */
#define XSPI_CTRL_dev_delay_reg_OFFSET                                              0x1010
#define XSPI_CTRL_dev_delay_reg_SIZE                                                32
#define XSPI_CTRL_dev_delay_reg_RESET                                               0x01000100

/* Fields for register dev_delay_reg */

/* Field cssot_delay definitions */
#define XSPI_CTRL_dev_delay_reg__cssot_delay_POS                                    0
#define XSPI_CTRL_dev_delay_reg__cssot_delay_WIDTH                                  8
#define XSPI_CTRL_dev_delay_reg__cssot_delay_MASK                                   (0xff << XSPI_CTRL_dev_delay_reg__cssot_delay_POS)
#define XSPI_CTRL_dev_delay_reg__cssot_delay_SET(x)                                 (((x) & 0xff ) << XSPI_CTRL_dev_delay_reg__cssot_delay_POS)
#define XSPI_CTRL_dev_delay_reg__cssot_delay_CLEAR                                  (~XSPI_CTRL_dev_delay_reg__cssot_delay_MASK)

/* Field cseot_delay definitions */
#define XSPI_CTRL_dev_delay_reg__cseot_delay_POS                                    8
#define XSPI_CTRL_dev_delay_reg__cseot_delay_WIDTH                                  8
#define XSPI_CTRL_dev_delay_reg__cseot_delay_MASK                                   (0xff << XSPI_CTRL_dev_delay_reg__cseot_delay_POS)
#define XSPI_CTRL_dev_delay_reg__cseot_delay_SET(x)                                 (((x) & 0xff ) << XSPI_CTRL_dev_delay_reg__cseot_delay_POS)
#define XSPI_CTRL_dev_delay_reg__cseot_delay_CLEAR                                  (~XSPI_CTRL_dev_delay_reg__cseot_delay_MASK)

/* Field csda_min_delay definitions */
#define XSPI_CTRL_dev_delay_reg__csda_min_delay_POS                                 24
#define XSPI_CTRL_dev_delay_reg__csda_min_delay_WIDTH                               8
#define XSPI_CTRL_dev_delay_reg__csda_min_delay_MASK                                (0xff << XSPI_CTRL_dev_delay_reg__csda_min_delay_POS)
#define XSPI_CTRL_dev_delay_reg__csda_min_delay_SET(x)                              (((x) & 0xff ) << XSPI_CTRL_dev_delay_reg__csda_min_delay_POS)
#define XSPI_CTRL_dev_delay_reg__csda_min_delay_CLEAR                               (~XSPI_CTRL_dev_delay_reg__csda_min_delay_MASK)


/* Register dev_active_max_reg */
#define XSPI_CTRL_dev_active_max_reg_OFFSET                                         0x1018
#define XSPI_CTRL_dev_active_max_reg_SIZE                                           32
#define XSPI_CTRL_dev_active_max_reg_RESET                                          0x00000080

/* Fields for register dev_active_max_reg */

/* Field dev_active_max definitions */
#define XSPI_CTRL_dev_active_max_reg__dev_active_max_POS                            0
#define XSPI_CTRL_dev_active_max_reg__dev_active_max_WIDTH                          32
#define XSPI_CTRL_dev_active_max_reg__dev_active_max_MASK                           (0xffffffff << XSPI_CTRL_dev_active_max_reg__dev_active_max_POS)
#define XSPI_CTRL_dev_active_max_reg__dev_active_max_SET(x)                         (((x) & 0xffffffff ) << XSPI_CTRL_dev_active_max_reg__dev_active_max_POS)
#define XSPI_CTRL_dev_active_max_reg__dev_active_max_CLEAR                          (~XSPI_CTRL_dev_active_max_reg__dev_active_max_MASK)


/* Register dll_phy_update_cnt */
#define XSPI_CTRL_dll_phy_update_cnt_OFFSET                                         0x1030
#define XSPI_CTRL_dll_phy_update_cnt_SIZE                                           32
#define XSPI_CTRL_dll_phy_update_cnt_RESET                                          0x0

/* Fields for register dll_phy_update_cnt */

/* Field resync_cnt definitions */
#define XSPI_CTRL_dll_phy_update_cnt__resync_cnt_POS                                0
#define XSPI_CTRL_dll_phy_update_cnt__resync_cnt_WIDTH                              32
#define XSPI_CTRL_dll_phy_update_cnt__resync_cnt_MASK                               (0xffffffff << XSPI_CTRL_dll_phy_update_cnt__resync_cnt_POS)
#define XSPI_CTRL_dll_phy_update_cnt__resync_cnt_SET(x)                             (((x) & 0xffffffff ) << XSPI_CTRL_dll_phy_update_cnt__resync_cnt_POS)
#define XSPI_CTRL_dll_phy_update_cnt__resync_cnt_CLEAR                              (~XSPI_CTRL_dll_phy_update_cnt__resync_cnt_MASK)


/* Register dll_phy_ctrl */
#define XSPI_CTRL_dll_phy_ctrl_OFFSET                                               0x1034
#define XSPI_CTRL_dll_phy_ctrl_SIZE                                                 32
#define XSPI_CTRL_dll_phy_ctrl_RESET                                                0x1030707

/* Fields for register dll_phy_ctrl */

/* Field resync_idle_cnt definitions */
#define XSPI_CTRL_dll_phy_ctrl__resync_idle_cnt_POS                                 0
#define XSPI_CTRL_dll_phy_ctrl__resync_idle_cnt_WIDTH                               8
#define XSPI_CTRL_dll_phy_ctrl__resync_idle_cnt_MASK                                (0xff << XSPI_CTRL_dll_phy_ctrl__resync_idle_cnt_POS)
#define XSPI_CTRL_dll_phy_ctrl__resync_idle_cnt_SET(x)                              (((x) & 0xff ) << XSPI_CTRL_dll_phy_ctrl__resync_idle_cnt_POS)
#define XSPI_CTRL_dll_phy_ctrl__resync_idle_cnt_CLEAR                               (~XSPI_CTRL_dll_phy_ctrl__resync_idle_cnt_MASK)

/* Field resync_high_wait_cnt definitions */
#define XSPI_CTRL_dll_phy_ctrl__resync_high_wait_cnt_POS                            8
#define XSPI_CTRL_dll_phy_ctrl__resync_high_wait_cnt_WIDTH                          4
#define XSPI_CTRL_dll_phy_ctrl__resync_high_wait_cnt_MASK                           (0xf << XSPI_CTRL_dll_phy_ctrl__resync_high_wait_cnt_POS)
#define XSPI_CTRL_dll_phy_ctrl__resync_high_wait_cnt_SET(x)                         (((x) & 0xf ) << XSPI_CTRL_dll_phy_ctrl__resync_high_wait_cnt_POS)
#define XSPI_CTRL_dll_phy_ctrl__resync_high_wait_cnt_CLEAR                          (~XSPI_CTRL_dll_phy_ctrl__resync_high_wait_cnt_MASK)

/* Field extended_rd_mode definitions */
#define XSPI_CTRL_dll_phy_ctrl__extended_rd_mode_POS                                16
#define XSPI_CTRL_dll_phy_ctrl__extended_rd_mode_WIDTH                              1
#define XSPI_CTRL_dll_phy_ctrl__extended_rd_mode_MASK                               (0x1 << XSPI_CTRL_dll_phy_ctrl__extended_rd_mode_POS)
#define XSPI_CTRL_dll_phy_ctrl__extended_rd_mode_SET(x)                             (((x) & 0x1 ) << XSPI_CTRL_dll_phy_ctrl__extended_rd_mode_POS)
#define XSPI_CTRL_dll_phy_ctrl__extended_rd_mode_CLEAR                              (~XSPI_CTRL_dll_phy_ctrl__extended_rd_mode_MASK)

/* Field extended_wr_mode definitions */
#define XSPI_CTRL_dll_phy_ctrl__extended_wr_mode_POS                                17
#define XSPI_CTRL_dll_phy_ctrl__extended_wr_mode_WIDTH                              1
#define XSPI_CTRL_dll_phy_ctrl__extended_wr_mode_MASK                               (0x1 << XSPI_CTRL_dll_phy_ctrl__extended_wr_mode_POS)
#define XSPI_CTRL_dll_phy_ctrl__extended_wr_mode_SET(x)                             (((x) & 0x1 ) << XSPI_CTRL_dll_phy_ctrl__extended_wr_mode_POS)
#define XSPI_CTRL_dll_phy_ctrl__extended_wr_mode_CLEAR                              (~XSPI_CTRL_dll_phy_ctrl__extended_wr_mode_MASK)

/* Field dqs_last_data_drop_en definitions */
#define XSPI_CTRL_dll_phy_ctrl__dqs_last_data_drop_en_POS                           20
#define XSPI_CTRL_dll_phy_ctrl__dqs_last_data_drop_en_WIDTH                         1
#define XSPI_CTRL_dll_phy_ctrl__dqs_last_data_drop_en_MASK                          (0x1 << XSPI_CTRL_dll_phy_ctrl__dqs_last_data_drop_en_POS)
#define XSPI_CTRL_dll_phy_ctrl__dqs_last_data_drop_en_SET(x)                        (((x) & 0x1 ) << XSPI_CTRL_dll_phy_ctrl__dqs_last_data_drop_en_POS)
#define XSPI_CTRL_dll_phy_ctrl__dqs_last_data_drop_en_CLEAR                         (~XSPI_CTRL_dll_phy_ctrl__dqs_last_data_drop_en_MASK)

/* Field sdr_edge_active definitions */
#define XSPI_CTRL_dll_phy_ctrl__sdr_edge_active_POS                                 21
#define XSPI_CTRL_dll_phy_ctrl__sdr_edge_active_WIDTH                               1
#define XSPI_CTRL_dll_phy_ctrl__sdr_edge_active_MASK                                (0x1 << XSPI_CTRL_dll_phy_ctrl__sdr_edge_active_POS)
#define XSPI_CTRL_dll_phy_ctrl__sdr_edge_active_SET(x)                              (((x) & 0x1 ) << XSPI_CTRL_dll_phy_ctrl__sdr_edge_active_POS)
#define XSPI_CTRL_dll_phy_ctrl__sdr_edge_active_CLEAR                               (~XSPI_CTRL_dll_phy_ctrl__sdr_edge_active_MASK)

/* Field dll_rst_n definitions */
#define XSPI_CTRL_dll_phy_ctrl__dll_rst_n_POS                                       24
#define XSPI_CTRL_dll_phy_ctrl__dll_rst_n_WIDTH                                     1
#define XSPI_CTRL_dll_phy_ctrl__dll_rst_n_MASK                                      (0x1 << XSPI_CTRL_dll_phy_ctrl__dll_rst_n_POS)
#define XSPI_CTRL_dll_phy_ctrl__dll_rst_n_SET(x)                                    (((x) & 0x1 ) << XSPI_CTRL_dll_phy_ctrl__dll_rst_n_POS)
#define XSPI_CTRL_dll_phy_ctrl__dll_rst_n_CLEAR                                     (~XSPI_CTRL_dll_phy_ctrl__dll_rst_n_MASK)

/* Field dfi_ctrlupd_req definitions */
#define XSPI_CTRL_dll_phy_ctrl__dfi_ctrlupd_req_POS                                 25
#define XSPI_CTRL_dll_phy_ctrl__dfi_ctrlupd_req_WIDTH                               1
#define XSPI_CTRL_dll_phy_ctrl__dfi_ctrlupd_req_MASK                                (0x1 << XSPI_CTRL_dll_phy_ctrl__dfi_ctrlupd_req_POS)
#define XSPI_CTRL_dll_phy_ctrl__dfi_ctrlupd_req_SET(x)                              (((x) & 0x1 ) << XSPI_CTRL_dll_phy_ctrl__dfi_ctrlupd_req_POS)
#define XSPI_CTRL_dll_phy_ctrl__dfi_ctrlupd_req_CLEAR                               (~XSPI_CTRL_dll_phy_ctrl__dfi_ctrlupd_req_MASK)


#ifdef __cplusplus
}
#endif

#endif // _XSPI_CTRL_REGISTERS_H_
