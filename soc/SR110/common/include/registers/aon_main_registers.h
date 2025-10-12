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

#ifndef _AON_MAIN_REGISTERS_H_
#define _AON_MAIN_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define AON_MAIN_S_BASE_ADDRESS                                                     MEMMAP_AON_MAIN_BASE_ADDRESS
#define AON_MAIN_S_END_ADDRESS                                                      MEMMAP_AON_MAIN_END_ADDRESS

#define AON_MAIN_NS_BASE_ADDRESS                                                    MEMMAP_AON_MAIN_NS_BASE_ADDRESS
#define AON_MAIN_NS_END_ADDRESS                                                     MEMMAP_AON_MAIN_NS_END_ADDRESS

#define AON_MAIN_BASE_ADDRESS                                                       AON_MAIN_S_BASE_ADDRESS
#define AON_MAIN_END_ADDRESS                                                        AON_MAIN_S_END_ADDRESS


/* Register AON_MAIN_AON_CONFIG*/
#define AON_MAIN_AON_MAIN_AON_CONFIG_OFFSET                                         0x0
#define AON_MAIN_AON_MAIN_AON_CONFIG_SIZE                                           32
#define AON_MAIN_AON_MAIN_AON_CONFIG_RESET                                          0xe1c

/* Fields for register AON_MAIN_AON_CONFIG */

/* Field ANA_LDO_GEAR1_MODE definitions */
#define AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_GEAR1_MODE_POS                        0
#define AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_GEAR1_MODE_WIDTH                      2
#define AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_GEAR1_MODE_MASK                       (0x3 << AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_GEAR1_MODE_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_GEAR1_MODE_SET(x)                     (((x) & 0x3 ) << AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_GEAR1_MODE_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_GEAR1_MODE_CLEAR                      (~AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_GEAR1_MODE_MASK)
#define AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_GEAR1_MODE_RESET                      0x0

/* Field ANA_LDO_IGNORE_DONE definitions */
#define AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_IGNORE_DONE_POS                       2
#define AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_IGNORE_DONE_WIDTH                     1
#define AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_IGNORE_DONE_MASK                      (0x1 << AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_IGNORE_DONE_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_IGNORE_DONE_SET(x)                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_IGNORE_DONE_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_IGNORE_DONE_CLEAR                     (~AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_IGNORE_DONE_MASK)
#define AON_MAIN_AON_MAIN_AON_CONFIG__ANA_LDO_IGNORE_DONE_RESET                     0x1

/* Field LP_LDO_IGNORE_DONE definitions */
#define AON_MAIN_AON_MAIN_AON_CONFIG__LP_LDO_IGNORE_DONE_POS                        3
#define AON_MAIN_AON_MAIN_AON_CONFIG__LP_LDO_IGNORE_DONE_WIDTH                      1
#define AON_MAIN_AON_MAIN_AON_CONFIG__LP_LDO_IGNORE_DONE_MASK                       (0x1 << AON_MAIN_AON_MAIN_AON_CONFIG__LP_LDO_IGNORE_DONE_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__LP_LDO_IGNORE_DONE_SET(x)                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_AON_CONFIG__LP_LDO_IGNORE_DONE_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__LP_LDO_IGNORE_DONE_CLEAR                      (~AON_MAIN_AON_MAIN_AON_CONFIG__LP_LDO_IGNORE_DONE_MASK)
#define AON_MAIN_AON_MAIN_AON_CONFIG__LP_LDO_IGNORE_DONE_RESET                      0x1

/* Field AON_1ST_WU definitions */
#define AON_MAIN_AON_MAIN_AON_CONFIG__AON_1ST_WU_POS                                4
#define AON_MAIN_AON_MAIN_AON_CONFIG__AON_1ST_WU_WIDTH                              1
#define AON_MAIN_AON_MAIN_AON_CONFIG__AON_1ST_WU_MASK                               (0x1 << AON_MAIN_AON_MAIN_AON_CONFIG__AON_1ST_WU_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__AON_1ST_WU_SET(x)                             (((x) & 0x1 ) << AON_MAIN_AON_MAIN_AON_CONFIG__AON_1ST_WU_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__AON_1ST_WU_CLEAR                              (~AON_MAIN_AON_MAIN_AON_CONFIG__AON_1ST_WU_MASK)
#define AON_MAIN_AON_MAIN_AON_CONFIG__AON_1ST_WU_RESET                              0x1

/* Field AONSLEEPCLKSOURCE definitions */
#define AON_MAIN_AON_MAIN_AON_CONFIG__AONSLEEPCLKSOURCE_POS                         5
#define AON_MAIN_AON_MAIN_AON_CONFIG__AONSLEEPCLKSOURCE_WIDTH                       1
#define AON_MAIN_AON_MAIN_AON_CONFIG__AONSLEEPCLKSOURCE_MASK                        (0x1 << AON_MAIN_AON_MAIN_AON_CONFIG__AONSLEEPCLKSOURCE_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__AONSLEEPCLKSOURCE_SET(x)                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_AON_CONFIG__AONSLEEPCLKSOURCE_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__AONSLEEPCLKSOURCE_CLEAR                       (~AON_MAIN_AON_MAIN_AON_CONFIG__AONSLEEPCLKSOURCE_MASK)
#define AON_MAIN_AON_MAIN_AON_CONFIG__AONSLEEPCLKSOURCE_RESET                       0x0

/* Field LPP_SECURITY definitions */
#define AON_MAIN_AON_MAIN_AON_CONFIG__LPP_SECURITY_POS                              6
#define AON_MAIN_AON_MAIN_AON_CONFIG__LPP_SECURITY_WIDTH                            1
#define AON_MAIN_AON_MAIN_AON_CONFIG__LPP_SECURITY_MASK                             (0x1 << AON_MAIN_AON_MAIN_AON_CONFIG__LPP_SECURITY_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__LPP_SECURITY_SET(x)                           (((x) & 0x1 ) << AON_MAIN_AON_MAIN_AON_CONFIG__LPP_SECURITY_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__LPP_SECURITY_CLEAR                            (~AON_MAIN_AON_MAIN_AON_CONFIG__LPP_SECURITY_MASK)
#define AON_MAIN_AON_MAIN_AON_CONFIG__LPP_SECURITY_RESET                            0x0

/* Field MAIN_DEBUG_EN definitions */
#define AON_MAIN_AON_MAIN_AON_CONFIG__MAIN_DEBUG_EN_POS                             7
#define AON_MAIN_AON_MAIN_AON_CONFIG__MAIN_DEBUG_EN_WIDTH                           1
#define AON_MAIN_AON_MAIN_AON_CONFIG__MAIN_DEBUG_EN_MASK                            (0x1 << AON_MAIN_AON_MAIN_AON_CONFIG__MAIN_DEBUG_EN_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__MAIN_DEBUG_EN_SET(x)                          (((x) & 0x1 ) << AON_MAIN_AON_MAIN_AON_CONFIG__MAIN_DEBUG_EN_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__MAIN_DEBUG_EN_CLEAR                           (~AON_MAIN_AON_MAIN_AON_CONFIG__MAIN_DEBUG_EN_MASK)
#define AON_MAIN_AON_MAIN_AON_CONFIG__MAIN_DEBUG_EN_RESET                           0x0

/* Field LPP_DEBUG_MODE definitions */
#define AON_MAIN_AON_MAIN_AON_CONFIG__LPP_DEBUG_MODE_POS                            8
#define AON_MAIN_AON_MAIN_AON_CONFIG__LPP_DEBUG_MODE_WIDTH                          2
#define AON_MAIN_AON_MAIN_AON_CONFIG__LPP_DEBUG_MODE_MASK                           (0x3 << AON_MAIN_AON_MAIN_AON_CONFIG__LPP_DEBUG_MODE_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__LPP_DEBUG_MODE_SET(x)                         (((x) & 0x3 ) << AON_MAIN_AON_MAIN_AON_CONFIG__LPP_DEBUG_MODE_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__LPP_DEBUG_MODE_CLEAR                          (~AON_MAIN_AON_MAIN_AON_CONFIG__LPP_DEBUG_MODE_MASK)
#define AON_MAIN_AON_MAIN_AON_CONFIG__LPP_DEBUG_MODE_RESET                          0x2

/* Field DEBUG_WAIT_DURATION definitions */
#define AON_MAIN_AON_MAIN_AON_CONFIG__DEBUG_WAIT_DURATION_POS                       10
#define AON_MAIN_AON_MAIN_AON_CONFIG__DEBUG_WAIT_DURATION_WIDTH                     2
#define AON_MAIN_AON_MAIN_AON_CONFIG__DEBUG_WAIT_DURATION_MASK                      (0x3 << AON_MAIN_AON_MAIN_AON_CONFIG__DEBUG_WAIT_DURATION_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__DEBUG_WAIT_DURATION_SET(x)                    (((x) & 0x3 ) << AON_MAIN_AON_MAIN_AON_CONFIG__DEBUG_WAIT_DURATION_POS)
#define AON_MAIN_AON_MAIN_AON_CONFIG__DEBUG_WAIT_DURATION_CLEAR                     (~AON_MAIN_AON_MAIN_AON_CONFIG__DEBUG_WAIT_DURATION_MASK)
#define AON_MAIN_AON_MAIN_AON_CONFIG__DEBUG_WAIT_DURATION_RESET                     0x3


/* Register AON_MAIN_CAM_SM_CFG*/
#define AON_MAIN_AON_MAIN_CAM_SM_CFG_OFFSET                                         0x4
#define AON_MAIN_AON_MAIN_CAM_SM_CFG_SIZE                                           32
#define AON_MAIN_AON_MAIN_CAM_SM_CFG_RESET                                          0x1440

/* Fields for register AON_MAIN_CAM_SM_CFG */

/* Field CAMERA_SM definitions */
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAMERA_SM_POS                                 0
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAMERA_SM_WIDTH                               2
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAMERA_SM_MASK                                (0x3 << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAMERA_SM_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAMERA_SM_SET(x)                              (((x) & 0x3 ) << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAMERA_SM_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAMERA_SM_CLEAR                               (~AON_MAIN_AON_MAIN_CAM_SM_CFG__CAMERA_SM_MASK)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAMERA_SM_RESET                               0x0

/* Field CAM_CLK_CNF definitions */
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_CNF_POS                               2
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_CNF_WIDTH                             1
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_CNF_MASK                              (0x1 << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_CNF_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_CNF_SET(x)                            (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_CNF_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_CNF_CLEAR                             (~AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_CNF_MASK)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_CNF_RESET                             0x0

/* Field CAM_CLK_POL definitions */
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_POL_POS                               3
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_POL_WIDTH                             1
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_POL_MASK                              (0x1 << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_POL_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_POL_SET(x)                            (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_POL_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_POL_CLEAR                             (~AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_POL_MASK)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_POL_RESET                             0x0

/* Field CAM_CLK_DIV definitions */
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DIV_POS                               4
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DIV_WIDTH                             2
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DIV_MASK                              (0x3 << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DIV_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DIV_SET(x)                            (((x) & 0x3 ) << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DIV_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DIV_CLEAR                             (~AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DIV_MASK)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DIV_RESET                             0x0

/* Field CAM_CLK_DELAY definitions */
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DELAY_POS                             6
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DELAY_WIDTH                           2
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DELAY_MASK                            (0x3 << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DELAY_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DELAY_SET(x)                          (((x) & 0x3 ) << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DELAY_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DELAY_CLEAR                           (~AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DELAY_MASK)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_CLK_DELAY_RESET                           0x1

/* Field CAM_ENABLE_CNF definitions */
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_CNF_POS                            8
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_CNF_WIDTH                          1
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_CNF_MASK                           (0x1 << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_CNF_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_CNF_SET(x)                         (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_CNF_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_CNF_CLEAR                          (~AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_CNF_MASK)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_CNF_RESET                          0x0

/* Field CAM_ENABLE_POL definitions */
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_POL_POS                            9
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_POL_WIDTH                          1
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_POL_MASK                           (0x1 << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_POL_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_POL_SET(x)                         (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_POL_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_POL_CLEAR                          (~AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_POL_MASK)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_POL_RESET                          0x0

/* Field CAM_ENABLE_DELAY definitions */
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DELAY_POS                          10
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DELAY_WIDTH                        2
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DELAY_MASK                         (0x3 << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DELAY_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DELAY_SET(x)                       (((x) & 0x3 ) << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DELAY_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DELAY_CLEAR                        (~AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DELAY_MASK)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DELAY_RESET                        0x1

/* Field CAM_ENABLE_DURATION definitions */
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DURATION_POS                       12
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DURATION_WIDTH                     2
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DURATION_MASK                      (0x3 << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DURATION_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DURATION_SET(x)                    (((x) & 0x3 ) << AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DURATION_POS)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DURATION_CLEAR                     (~AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DURATION_MASK)
#define AON_MAIN_AON_MAIN_CAM_SM_CFG__CAM_ENABLE_DURATION_RESET                     0x1


/* Register AON_MAIN_MAIN_SOC_TRIGGERS*/
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS_OFFSET                                  0x8
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS_SIZE                                    32
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS_RESET                                   0x0

/* Fields for register AON_MAIN_MAIN_SOC_TRIGGERS */

/* Field TRIGGER1 definitions */
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER1_POS                           0
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER1_WIDTH                         1
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER1_MASK                          (0x1 << AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER1_POS)
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER1_SET(x)                        (((x) & 0x1 ) << AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER1_POS)
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER1_CLEAR                         (~AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER1_MASK)
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER1_RESET                         0x0

/* Field TRIGGER2 definitions */
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER2_POS                           1
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER2_WIDTH                         1
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER2_MASK                          (0x1 << AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER2_POS)
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER2_SET(x)                        (((x) & 0x1 ) << AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER2_POS)
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER2_CLEAR                         (~AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER2_MASK)
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER2_RESET                         0x0

/* Field TRIGGER3 definitions */
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER3_POS                           2
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER3_WIDTH                         1
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER3_MASK                          (0x1 << AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER3_POS)
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER3_SET(x)                        (((x) & 0x1 ) << AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER3_POS)
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER3_CLEAR                         (~AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER3_MASK)
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER3_RESET                         0x0

/* Field TRIGGER4 definitions */
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER4_POS                           3
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER4_WIDTH                         1
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER4_MASK                          (0x1 << AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER4_POS)
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER4_SET(x)                        (((x) & 0x1 ) << AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER4_POS)
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER4_CLEAR                         (~AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER4_MASK)
#define AON_MAIN_AON_MAIN_MAIN_SOC_TRIGGERS__TRIGGER4_RESET                         0x0


/* Register AON_MAIN_MAIN_TIMER_CONTROL*/
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL_OFFSET                                 0xC
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL_SIZE                                   32
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL_RESET                                  0x0

/* Fields for register AON_MAIN_MAIN_TIMER_CONTROL */

/* Field GEAR1_TIMEOUT definitions */
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__GEAR1_TIMEOUT_POS                     0
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__GEAR1_TIMEOUT_WIDTH                   1
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__GEAR1_TIMEOUT_MASK                    (0x1 << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__GEAR1_TIMEOUT_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__GEAR1_TIMEOUT_SET(x)                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__GEAR1_TIMEOUT_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__GEAR1_TIMEOUT_CLEAR                   (~AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__GEAR1_TIMEOUT_MASK)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__GEAR1_TIMEOUT_RESET                   0x0

/* Field ENABLE_IMAGECAPTURE_EVENT definitions */
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_IMAGECAPTURE_EVENT_POS         1
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_IMAGECAPTURE_EVENT_WIDTH       1
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_IMAGECAPTURE_EVENT_MASK        (0x1 << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_IMAGECAPTURE_EVENT_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_IMAGECAPTURE_EVENT_SET(x)      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_IMAGECAPTURE_EVENT_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_IMAGECAPTURE_EVENT_CLEAR       (~AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_IMAGECAPTURE_EVENT_MASK)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_IMAGECAPTURE_EVENT_RESET       0x0

/* Field MODE_TIMER1 definitions */
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__MODE_TIMER1_POS                       2
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__MODE_TIMER1_WIDTH                     1
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__MODE_TIMER1_MASK                      (0x1 << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__MODE_TIMER1_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__MODE_TIMER1_SET(x)                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__MODE_TIMER1_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__MODE_TIMER1_CLEAR                     (~AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__MODE_TIMER1_MASK)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__MODE_TIMER1_RESET                     0x0

/* Field ENABLE_TIMER1 definitions */
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER1_POS                     3
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER1_WIDTH                   1
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER1_MASK                    (0x1 << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER1_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER1_SET(x)                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER1_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER1_CLEAR                   (~AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER1_MASK)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER1_RESET                   0x0

/* Field ENABLE_TIMER2 definitions */
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER2_POS                     4
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER2_WIDTH                   1
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER2_MASK                    (0x1 << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER2_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER2_SET(x)                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER2_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER2_CLEAR                   (~AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER2_MASK)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER2_RESET                   0x0

/* Field ENABLE_TIMER3 definitions */
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER3_POS                     5
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER3_WIDTH                   1
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER3_MASK                    (0x1 << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER3_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER3_SET(x)                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER3_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER3_CLEAR                   (~AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER3_MASK)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_TIMER3_RESET                   0x0

/* Field ENABLE_RTC definitions */
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_RTC_POS                        6
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_RTC_WIDTH                      1
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_RTC_MASK                       (0x1 << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_RTC_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_RTC_SET(x)                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_RTC_POS)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_RTC_CLEAR                      (~AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_RTC_MASK)
#define AON_MAIN_AON_MAIN_MAIN_TIMER_CONTROL__ENABLE_RTC_RESET                      0x0


/* Register AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION*/
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION_OFFSET                      0x10
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION_SIZE                        32
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION_RESET                       0x0

/* Fields for register AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION */

/* Field GEAR1_TIMEOUT_VALUE definitions */
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION__GEAR1_TIMEOUT_VALUE_POS    0
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION__GEAR1_TIMEOUT_VALUE_WIDTH  20
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION__GEAR1_TIMEOUT_VALUE_MASK   (0xfffff << AON_MAIN_AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION__GEAR1_TIMEOUT_VALUE_POS)
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION__GEAR1_TIMEOUT_VALUE_SET(x) (((x) & 0xfffff ) << AON_MAIN_AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION__GEAR1_TIMEOUT_VALUE_POS)
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION__GEAR1_TIMEOUT_VALUE_CLEAR  (~AON_MAIN_AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION__GEAR1_TIMEOUT_VALUE_MASK)
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_TIMEOUT_DURATION__GEAR1_TIMEOUT_VALUE_RESET  0x0


/* Register AON_MAIN_TIMER1_DURATION*/
#define AON_MAIN_AON_MAIN_TIMER1_DURATION_OFFSET                                    0x14
#define AON_MAIN_AON_MAIN_TIMER1_DURATION_SIZE                                      32
#define AON_MAIN_AON_MAIN_TIMER1_DURATION_RESET                                     0x0

/* Fields for register AON_MAIN_TIMER1_DURATION */

/* Field VALUE definitions */
#define AON_MAIN_AON_MAIN_TIMER1_DURATION__VALUE_POS                                0
#define AON_MAIN_AON_MAIN_TIMER1_DURATION__VALUE_WIDTH                              20
#define AON_MAIN_AON_MAIN_TIMER1_DURATION__VALUE_MASK                               (0xfffff << AON_MAIN_AON_MAIN_TIMER1_DURATION__VALUE_POS)
#define AON_MAIN_AON_MAIN_TIMER1_DURATION__VALUE_SET(x)                             (((x) & 0xfffff ) << AON_MAIN_AON_MAIN_TIMER1_DURATION__VALUE_POS)
#define AON_MAIN_AON_MAIN_TIMER1_DURATION__VALUE_CLEAR                              (~AON_MAIN_AON_MAIN_TIMER1_DURATION__VALUE_MASK)
#define AON_MAIN_AON_MAIN_TIMER1_DURATION__VALUE_RESET                              0x0


/* Register AON_MAIN_TIMER2_DURATION*/
#define AON_MAIN_AON_MAIN_TIMER2_DURATION_OFFSET                                    0x18
#define AON_MAIN_AON_MAIN_TIMER2_DURATION_SIZE                                      32
#define AON_MAIN_AON_MAIN_TIMER2_DURATION_RESET                                     0x0

/* Fields for register AON_MAIN_TIMER2_DURATION */

/* Field VALUE definitions */
#define AON_MAIN_AON_MAIN_TIMER2_DURATION__VALUE_POS                                0
#define AON_MAIN_AON_MAIN_TIMER2_DURATION__VALUE_WIDTH                              32
#define AON_MAIN_AON_MAIN_TIMER2_DURATION__VALUE_MASK                               (0xffffffff << AON_MAIN_AON_MAIN_TIMER2_DURATION__VALUE_POS)
#define AON_MAIN_AON_MAIN_TIMER2_DURATION__VALUE_SET(x)                             (((x) & 0xffffffff ) << AON_MAIN_AON_MAIN_TIMER2_DURATION__VALUE_POS)
#define AON_MAIN_AON_MAIN_TIMER2_DURATION__VALUE_CLEAR                              (~AON_MAIN_AON_MAIN_TIMER2_DURATION__VALUE_MASK)
#define AON_MAIN_AON_MAIN_TIMER2_DURATION__VALUE_RESET                              0x0


/* Register AON_MAIN_TIMER3_DURATION*/
#define AON_MAIN_AON_MAIN_TIMER3_DURATION_OFFSET                                    0x1C
#define AON_MAIN_AON_MAIN_TIMER3_DURATION_SIZE                                      32
#define AON_MAIN_AON_MAIN_TIMER3_DURATION_RESET                                     0x0

/* Fields for register AON_MAIN_TIMER3_DURATION */

/* Field VALUE definitions */
#define AON_MAIN_AON_MAIN_TIMER3_DURATION__VALUE_POS                                0
#define AON_MAIN_AON_MAIN_TIMER3_DURATION__VALUE_WIDTH                              32
#define AON_MAIN_AON_MAIN_TIMER3_DURATION__VALUE_MASK                               (0xffffffff << AON_MAIN_AON_MAIN_TIMER3_DURATION__VALUE_POS)
#define AON_MAIN_AON_MAIN_TIMER3_DURATION__VALUE_SET(x)                             (((x) & 0xffffffff ) << AON_MAIN_AON_MAIN_TIMER3_DURATION__VALUE_POS)
#define AON_MAIN_AON_MAIN_TIMER3_DURATION__VALUE_CLEAR                              (~AON_MAIN_AON_MAIN_TIMER3_DURATION__VALUE_MASK)
#define AON_MAIN_AON_MAIN_TIMER3_DURATION__VALUE_RESET                              0x0


/* Register AON_MAIN_TIMER1_VALUE*/
#define AON_MAIN_AON_MAIN_TIMER1_VALUE_OFFSET                                       0x20
#define AON_MAIN_AON_MAIN_TIMER1_VALUE_SIZE                                         32
#define AON_MAIN_AON_MAIN_TIMER1_VALUE_RESET                                        0x0

/* Fields for register AON_MAIN_TIMER1_VALUE */

/* Field VALUE definitions */
#define AON_MAIN_AON_MAIN_TIMER1_VALUE__VALUE_POS                                   0
#define AON_MAIN_AON_MAIN_TIMER1_VALUE__VALUE_WIDTH                                 20
#define AON_MAIN_AON_MAIN_TIMER1_VALUE__VALUE_MASK                                  (0xfffff << AON_MAIN_AON_MAIN_TIMER1_VALUE__VALUE_POS)
#define AON_MAIN_AON_MAIN_TIMER1_VALUE__VALUE_SET(x)                                (((x) & 0xfffff ) << AON_MAIN_AON_MAIN_TIMER1_VALUE__VALUE_POS)
#define AON_MAIN_AON_MAIN_TIMER1_VALUE__VALUE_CLEAR                                 (~AON_MAIN_AON_MAIN_TIMER1_VALUE__VALUE_MASK)
#define AON_MAIN_AON_MAIN_TIMER1_VALUE__VALUE_RESET                                 0x0


/* Register AON_MAIN_TIMER2_VALUE*/
#define AON_MAIN_AON_MAIN_TIMER2_VALUE_OFFSET                                       0x24
#define AON_MAIN_AON_MAIN_TIMER2_VALUE_SIZE                                         32
#define AON_MAIN_AON_MAIN_TIMER2_VALUE_RESET                                        0x0

/* Fields for register AON_MAIN_TIMER2_VALUE */

/* Field VALUE definitions */
#define AON_MAIN_AON_MAIN_TIMER2_VALUE__VALUE_POS                                   0
#define AON_MAIN_AON_MAIN_TIMER2_VALUE__VALUE_WIDTH                                 32
#define AON_MAIN_AON_MAIN_TIMER2_VALUE__VALUE_MASK                                  (0xffffffff << AON_MAIN_AON_MAIN_TIMER2_VALUE__VALUE_POS)
#define AON_MAIN_AON_MAIN_TIMER2_VALUE__VALUE_SET(x)                                (((x) & 0xffffffff ) << AON_MAIN_AON_MAIN_TIMER2_VALUE__VALUE_POS)
#define AON_MAIN_AON_MAIN_TIMER2_VALUE__VALUE_CLEAR                                 (~AON_MAIN_AON_MAIN_TIMER2_VALUE__VALUE_MASK)
#define AON_MAIN_AON_MAIN_TIMER2_VALUE__VALUE_RESET                                 0x0


/* Register AON_MAIN_TIMER3_VALUE*/
#define AON_MAIN_AON_MAIN_TIMER3_VALUE_OFFSET                                       0x28
#define AON_MAIN_AON_MAIN_TIMER3_VALUE_SIZE                                         32
#define AON_MAIN_AON_MAIN_TIMER3_VALUE_RESET                                        0x0

/* Fields for register AON_MAIN_TIMER3_VALUE */

/* Field VALUE definitions */
#define AON_MAIN_AON_MAIN_TIMER3_VALUE__VALUE_POS                                   0
#define AON_MAIN_AON_MAIN_TIMER3_VALUE__VALUE_WIDTH                                 32
#define AON_MAIN_AON_MAIN_TIMER3_VALUE__VALUE_MASK                                  (0xffffffff << AON_MAIN_AON_MAIN_TIMER3_VALUE__VALUE_POS)
#define AON_MAIN_AON_MAIN_TIMER3_VALUE__VALUE_SET(x)                                (((x) & 0xffffffff ) << AON_MAIN_AON_MAIN_TIMER3_VALUE__VALUE_POS)
#define AON_MAIN_AON_MAIN_TIMER3_VALUE__VALUE_CLEAR                                 (~AON_MAIN_AON_MAIN_TIMER3_VALUE__VALUE_MASK)
#define AON_MAIN_AON_MAIN_TIMER3_VALUE__VALUE_RESET                                 0x0


/* Register AON_MAIN_RTC_VALUELSB*/
#define AON_MAIN_AON_MAIN_RTC_VALUELSB_OFFSET                                       0x2C
#define AON_MAIN_AON_MAIN_RTC_VALUELSB_SIZE                                         32
#define AON_MAIN_AON_MAIN_RTC_VALUELSB_RESET                                        0x0

/* Fields for register AON_MAIN_RTC_VALUELSB */

/* Field VALUE definitions */
#define AON_MAIN_AON_MAIN_RTC_VALUELSB__VALUE_POS                                   0
#define AON_MAIN_AON_MAIN_RTC_VALUELSB__VALUE_WIDTH                                 32
#define AON_MAIN_AON_MAIN_RTC_VALUELSB__VALUE_MASK                                  (0xffffffff << AON_MAIN_AON_MAIN_RTC_VALUELSB__VALUE_POS)
#define AON_MAIN_AON_MAIN_RTC_VALUELSB__VALUE_SET(x)                                (((x) & 0xffffffff ) << AON_MAIN_AON_MAIN_RTC_VALUELSB__VALUE_POS)
#define AON_MAIN_AON_MAIN_RTC_VALUELSB__VALUE_CLEAR                                 (~AON_MAIN_AON_MAIN_RTC_VALUELSB__VALUE_MASK)
#define AON_MAIN_AON_MAIN_RTC_VALUELSB__VALUE_RESET                                 0x0


/* Register AON_MAIN_RTC_VALUEMSB*/
#define AON_MAIN_AON_MAIN_RTC_VALUEMSB_OFFSET                                       0x30
#define AON_MAIN_AON_MAIN_RTC_VALUEMSB_SIZE                                         32
#define AON_MAIN_AON_MAIN_RTC_VALUEMSB_RESET                                        0x0

/* Fields for register AON_MAIN_RTC_VALUEMSB */

/* Field VALUE definitions */
#define AON_MAIN_AON_MAIN_RTC_VALUEMSB__VALUE_POS                                   0
#define AON_MAIN_AON_MAIN_RTC_VALUEMSB__VALUE_WIDTH                                 16
#define AON_MAIN_AON_MAIN_RTC_VALUEMSB__VALUE_MASK                                  (0xffff << AON_MAIN_AON_MAIN_RTC_VALUEMSB__VALUE_POS)
#define AON_MAIN_AON_MAIN_RTC_VALUEMSB__VALUE_SET(x)                                (((x) & 0xffff ) << AON_MAIN_AON_MAIN_RTC_VALUEMSB__VALUE_POS)
#define AON_MAIN_AON_MAIN_RTC_VALUEMSB__VALUE_CLEAR                                 (~AON_MAIN_AON_MAIN_RTC_VALUEMSB__VALUE_MASK)
#define AON_MAIN_AON_MAIN_RTC_VALUEMSB__VALUE_RESET                                 0x0


/* Register AON_MAIN_IMAGECAPTURE_EVENT_VALUE*/
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_EVENT_VALUE_OFFSET                           0x34
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_EVENT_VALUE_SIZE                             32
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_EVENT_VALUE_RESET                            0x0

/* Fields for register AON_MAIN_IMAGECAPTURE_EVENT_VALUE */

/* Field VALUE definitions */
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_EVENT_VALUE__VALUE_POS                       0
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_EVENT_VALUE__VALUE_WIDTH                     16
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_EVENT_VALUE__VALUE_MASK                      (0xffff << AON_MAIN_AON_MAIN_IMAGECAPTURE_EVENT_VALUE__VALUE_POS)
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_EVENT_VALUE__VALUE_SET(x)                    (((x) & 0xffff ) << AON_MAIN_AON_MAIN_IMAGECAPTURE_EVENT_VALUE__VALUE_POS)
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_EVENT_VALUE__VALUE_CLEAR                     (~AON_MAIN_AON_MAIN_IMAGECAPTURE_EVENT_VALUE__VALUE_MASK)
#define AON_MAIN_AON_MAIN_IMAGECAPTURE_EVENT_VALUE__VALUE_RESET                     0x0


/* Register AON_MAIN_POR_MASK_EVENTS*/
#define AON_MAIN_AON_MAIN_POR_MASK_EVENTS_OFFSET                                    0x38
#define AON_MAIN_AON_MAIN_POR_MASK_EVENTS_SIZE                                      32
#define AON_MAIN_AON_MAIN_POR_MASK_EVENTS_RESET                                     0xfff

/* Fields for register AON_MAIN_POR_MASK_EVENTS */

/* Field VALUE definitions */
#define AON_MAIN_AON_MAIN_POR_MASK_EVENTS__VALUE_POS                                0
#define AON_MAIN_AON_MAIN_POR_MASK_EVENTS__VALUE_WIDTH                              12
#define AON_MAIN_AON_MAIN_POR_MASK_EVENTS__VALUE_MASK                               (0xfff << AON_MAIN_AON_MAIN_POR_MASK_EVENTS__VALUE_POS)
#define AON_MAIN_AON_MAIN_POR_MASK_EVENTS__VALUE_SET(x)                             (((x) & 0xfff ) << AON_MAIN_AON_MAIN_POR_MASK_EVENTS__VALUE_POS)
#define AON_MAIN_AON_MAIN_POR_MASK_EVENTS__VALUE_CLEAR                              (~AON_MAIN_AON_MAIN_POR_MASK_EVENTS__VALUE_MASK)
#define AON_MAIN_AON_MAIN_POR_MASK_EVENTS__VALUE_RESET                              0xFFF


/* Register AON_MAIN_I2C_MASK_EVENTS*/
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS_OFFSET                                    0x3C
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS_SIZE                                      32
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS_RESET                                     0x7f

/* Fields for register AON_MAIN_I2C_MASK_EVENTS */

/* Field I2C_ADDR_MATCH_WAKE definitions */
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_WAKE_POS                  0
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_WAKE_WIDTH                1
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_WAKE_MASK                 (0x1 << AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_WAKE_POS)
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_WAKE_SET(x)               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_WAKE_POS)
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_WAKE_CLEAR                (~AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_WAKE_MASK)
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_WAKE_RESET                0x1

/* Field I2C_ADDR_MATCH_IDLE definitions */
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_IDLE_POS                  1
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_IDLE_WIDTH                6
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_IDLE_MASK                 (0x3f << AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_IDLE_POS)
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_IDLE_SET(x)               (((x) & 0x3f ) << AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_IDLE_POS)
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_IDLE_CLEAR                (~AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_IDLE_MASK)
#define AON_MAIN_AON_MAIN_I2C_MASK_EVENTS__I2C_ADDR_MATCH_IDLE_RESET                0x3F


/* Register AON_MAIN_IMAGE_CAPTURE_MASK_WAKE*/
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_WAKE_OFFSET                            0x40
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_WAKE_SIZE                              32
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_WAKE_RESET                             0xffffff

/* Fields for register AON_MAIN_IMAGE_CAPTURE_MASK_WAKE */

/* Field IMAGECAPTURE_WAKE definitions */
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_WAKE__IMAGECAPTURE_WAKE_POS            0
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_WAKE__IMAGECAPTURE_WAKE_WIDTH          24
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_WAKE__IMAGECAPTURE_WAKE_MASK           (0xffffff << AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_WAKE__IMAGECAPTURE_WAKE_POS)
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_WAKE__IMAGECAPTURE_WAKE_SET(x)         (((x) & 0xffffff ) << AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_WAKE__IMAGECAPTURE_WAKE_POS)
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_WAKE__IMAGECAPTURE_WAKE_CLEAR          (~AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_WAKE__IMAGECAPTURE_WAKE_MASK)
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_WAKE__IMAGECAPTURE_WAKE_RESET          0xFFFFFF


/* Register AON_MAIN_IMAGE_CAPTURE_MASK_IDLE*/
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_IDLE_OFFSET                            0x44
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_IDLE_SIZE                              32
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_IDLE_RESET                             0x7ff

/* Fields for register AON_MAIN_IMAGE_CAPTURE_MASK_IDLE */

/* Field IMAGECAPTURE_IDLE definitions */
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_IDLE__IMAGECAPTURE_IDLE_POS            0
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_IDLE__IMAGECAPTURE_IDLE_WIDTH          11
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_IDLE__IMAGECAPTURE_IDLE_MASK           (0x7ff << AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_IDLE__IMAGECAPTURE_IDLE_POS)
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_IDLE__IMAGECAPTURE_IDLE_SET(x)         (((x) & 0x7ff ) << AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_IDLE__IMAGECAPTURE_IDLE_POS)
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_IDLE__IMAGECAPTURE_IDLE_CLEAR          (~AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_IDLE__IMAGECAPTURE_IDLE_MASK)
#define AON_MAIN_AON_MAIN_IMAGE_CAPTURE_MASK_IDLE__IMAGECAPTURE_IDLE_RESET          0x7FF


/* Register AON_MAIN_LPPROC_WAKE_CAUSE*/
#define AON_MAIN_AON_MAIN_LPPROC_WAKE_CAUSE_OFFSET                                  0x48
#define AON_MAIN_AON_MAIN_LPPROC_WAKE_CAUSE_SIZE                                    32
#define AON_MAIN_AON_MAIN_LPPROC_WAKE_CAUSE_RESET                                   0x0

/* Fields for register AON_MAIN_LPPROC_WAKE_CAUSE */

/* Field LPP_WAKE definitions */
#define AON_MAIN_AON_MAIN_LPPROC_WAKE_CAUSE__LPP_WAKE_POS                           0
#define AON_MAIN_AON_MAIN_LPPROC_WAKE_CAUSE__LPP_WAKE_WIDTH                         30
#define AON_MAIN_AON_MAIN_LPPROC_WAKE_CAUSE__LPP_WAKE_MASK                          (0x3fffffff << AON_MAIN_AON_MAIN_LPPROC_WAKE_CAUSE__LPP_WAKE_POS)
#define AON_MAIN_AON_MAIN_LPPROC_WAKE_CAUSE__LPP_WAKE_SET(x)                        (((x) & 0x3fffffff ) << AON_MAIN_AON_MAIN_LPPROC_WAKE_CAUSE__LPP_WAKE_POS)
#define AON_MAIN_AON_MAIN_LPPROC_WAKE_CAUSE__LPP_WAKE_CLEAR                         (~AON_MAIN_AON_MAIN_LPPROC_WAKE_CAUSE__LPP_WAKE_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_WAKE_CAUSE__LPP_WAKE_RESET                         0x0


/* Register AON_MAIN_LPPROC_MASK_WAKE*/
#define AON_MAIN_AON_MAIN_LPPROC_MASK_WAKE_OFFSET                                   0x4C
#define AON_MAIN_AON_MAIN_LPPROC_MASK_WAKE_SIZE                                     32
#define AON_MAIN_AON_MAIN_LPPROC_MASK_WAKE_RESET                                    0x3fffffff

/* Fields for register AON_MAIN_LPPROC_MASK_WAKE */

/* Field LPP_WAKE definitions */
#define AON_MAIN_AON_MAIN_LPPROC_MASK_WAKE__LPP_WAKE_POS                            0
#define AON_MAIN_AON_MAIN_LPPROC_MASK_WAKE__LPP_WAKE_WIDTH                          30
#define AON_MAIN_AON_MAIN_LPPROC_MASK_WAKE__LPP_WAKE_MASK                           (0x3fffffff << AON_MAIN_AON_MAIN_LPPROC_MASK_WAKE__LPP_WAKE_POS)
#define AON_MAIN_AON_MAIN_LPPROC_MASK_WAKE__LPP_WAKE_SET(x)                         (((x) & 0x3fffffff ) << AON_MAIN_AON_MAIN_LPPROC_MASK_WAKE__LPP_WAKE_POS)
#define AON_MAIN_AON_MAIN_LPPROC_MASK_WAKE__LPP_WAKE_CLEAR                          (~AON_MAIN_AON_MAIN_LPPROC_MASK_WAKE__LPP_WAKE_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_MASK_WAKE__LPP_WAKE_RESET                          0x3FFFFFFF


/* Register AON_MAIN_LPPROC_MASK_IDLE*/
#define AON_MAIN_AON_MAIN_LPPROC_MASK_IDLE_OFFSET                                   0x50
#define AON_MAIN_AON_MAIN_LPPROC_MASK_IDLE_SIZE                                     32
#define AON_MAIN_AON_MAIN_LPPROC_MASK_IDLE_RESET                                    0xff

/* Fields for register AON_MAIN_LPPROC_MASK_IDLE */

/* Field LPP_IDLE definitions */
#define AON_MAIN_AON_MAIN_LPPROC_MASK_IDLE__LPP_IDLE_POS                            0
#define AON_MAIN_AON_MAIN_LPPROC_MASK_IDLE__LPP_IDLE_WIDTH                          8
#define AON_MAIN_AON_MAIN_LPPROC_MASK_IDLE__LPP_IDLE_MASK                           (0xff << AON_MAIN_AON_MAIN_LPPROC_MASK_IDLE__LPP_IDLE_POS)
#define AON_MAIN_AON_MAIN_LPPROC_MASK_IDLE__LPP_IDLE_SET(x)                         (((x) & 0xff ) << AON_MAIN_AON_MAIN_LPPROC_MASK_IDLE__LPP_IDLE_POS)
#define AON_MAIN_AON_MAIN_LPPROC_MASK_IDLE__LPP_IDLE_CLEAR                          (~AON_MAIN_AON_MAIN_LPPROC_MASK_IDLE__LPP_IDLE_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_MASK_IDLE__LPP_IDLE_RESET                          0xFF


/* Register AON_MAIN_MAIN_WAKE_CAUSE*/
#define AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE_OFFSET                                    0x54
#define AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE_SIZE                                      32
#define AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE_RESET                                     0x0

/* Fields for register AON_MAIN_MAIN_WAKE_CAUSE */

/* Field MAIN_WAKE_CAUSE definitions */
#define AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE__MAIN_WAKE_CAUSE_POS                      0
#define AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE__MAIN_WAKE_CAUSE_WIDTH                    31
#define AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE__MAIN_WAKE_CAUSE_MASK                     (0x7fffffff << AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE__MAIN_WAKE_CAUSE_POS)
#define AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE__MAIN_WAKE_CAUSE_SET(x)                   (((x) & 0x7fffffff ) << AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE__MAIN_WAKE_CAUSE_POS)
#define AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE__MAIN_WAKE_CAUSE_CLEAR                    (~AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE__MAIN_WAKE_CAUSE_MASK)
#define AON_MAIN_AON_MAIN_MAIN_WAKE_CAUSE__MAIN_WAKE_CAUSE_RESET                    0x0


/* Register AON_MAIN_MAIN_MASK_WAKE*/
#define AON_MAIN_AON_MAIN_MAIN_MASK_WAKE_OFFSET                                     0x58
#define AON_MAIN_AON_MAIN_MAIN_MASK_WAKE_SIZE                                       32
#define AON_MAIN_AON_MAIN_MAIN_MASK_WAKE_RESET                                      0x7fffffff

/* Fields for register AON_MAIN_MAIN_MASK_WAKE */

/* Field MAIN_WAKE definitions */
#define AON_MAIN_AON_MAIN_MAIN_MASK_WAKE__MAIN_WAKE_POS                             0
#define AON_MAIN_AON_MAIN_MAIN_MASK_WAKE__MAIN_WAKE_WIDTH                           31
#define AON_MAIN_AON_MAIN_MAIN_MASK_WAKE__MAIN_WAKE_MASK                            (0x7fffffff << AON_MAIN_AON_MAIN_MAIN_MASK_WAKE__MAIN_WAKE_POS)
#define AON_MAIN_AON_MAIN_MAIN_MASK_WAKE__MAIN_WAKE_SET(x)                          (((x) & 0x7fffffff ) << AON_MAIN_AON_MAIN_MAIN_MASK_WAKE__MAIN_WAKE_POS)
#define AON_MAIN_AON_MAIN_MAIN_MASK_WAKE__MAIN_WAKE_CLEAR                           (~AON_MAIN_AON_MAIN_MAIN_MASK_WAKE__MAIN_WAKE_MASK)
#define AON_MAIN_AON_MAIN_MAIN_MASK_WAKE__MAIN_WAKE_RESET                           0x7FFFFFFF


/* Register AON_MAIN_MAIN_MASK_IDLE*/
#define AON_MAIN_AON_MAIN_MAIN_MASK_IDLE_OFFSET                                     0x5C
#define AON_MAIN_AON_MAIN_MAIN_MASK_IDLE_SIZE                                       32
#define AON_MAIN_AON_MAIN_MAIN_MASK_IDLE_RESET                                      0xff

/* Fields for register AON_MAIN_MAIN_MASK_IDLE */

/* Field MAIN_IDLE definitions */
#define AON_MAIN_AON_MAIN_MAIN_MASK_IDLE__MAIN_IDLE_POS                             0
#define AON_MAIN_AON_MAIN_MAIN_MASK_IDLE__MAIN_IDLE_WIDTH                           8
#define AON_MAIN_AON_MAIN_MAIN_MASK_IDLE__MAIN_IDLE_MASK                            (0xff << AON_MAIN_AON_MAIN_MAIN_MASK_IDLE__MAIN_IDLE_POS)
#define AON_MAIN_AON_MAIN_MAIN_MASK_IDLE__MAIN_IDLE_SET(x)                          (((x) & 0xff ) << AON_MAIN_AON_MAIN_MAIN_MASK_IDLE__MAIN_IDLE_POS)
#define AON_MAIN_AON_MAIN_MAIN_MASK_IDLE__MAIN_IDLE_CLEAR                           (~AON_MAIN_AON_MAIN_MAIN_MASK_IDLE__MAIN_IDLE_MASK)
#define AON_MAIN_AON_MAIN_MAIN_MASK_IDLE__MAIN_IDLE_RESET                           0xFF


/* Register AON_MAIN_LP_GPIO_EVENT_CONTROL*/
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL_OFFSET                              0x60
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL_SIZE                                32
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL_RESET                               0x0

/* Fields for register AON_MAIN_LP_GPIO_EVENT_CONTROL */

/* Field GPO0_EVENT definitions */
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_EVENT_POS                     0
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_EVENT_WIDTH                   4
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_EVENT_MASK                    (0xf << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_EVENT_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_EVENT_SET(x)                  (((x) & 0xf ) << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_EVENT_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_EVENT_CLEAR                   (~AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_EVENT_MASK)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_EVENT_RESET                   0x0

/* Field GPO0_PULSE_WIDTH definitions */
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_PULSE_WIDTH_POS               4
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_PULSE_WIDTH_WIDTH             4
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_PULSE_WIDTH_MASK              (0xf << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_PULSE_WIDTH_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_PULSE_WIDTH_SET(x)            (((x) & 0xf ) << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_PULSE_WIDTH_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_PULSE_WIDTH_CLEAR             (~AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_PULSE_WIDTH_MASK)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_PULSE_WIDTH_RESET             0x0

/* Field GPO0_POLARITY definitions */
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_POLARITY_POS                  8
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_POLARITY_WIDTH                1
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_POLARITY_MASK                 (0x1 << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_POLARITY_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_POLARITY_SET(x)               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_POLARITY_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_POLARITY_CLEAR                (~AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_POLARITY_MASK)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO0_POLARITY_RESET                0x0

/* Field GPO1_EVENT definitions */
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_EVENT_POS                     9
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_EVENT_WIDTH                   4
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_EVENT_MASK                    (0xf << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_EVENT_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_EVENT_SET(x)                  (((x) & 0xf ) << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_EVENT_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_EVENT_CLEAR                   (~AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_EVENT_MASK)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_EVENT_RESET                   0x0

/* Field GPO1_PULSE_WIDTH definitions */
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_PULSE_WIDTH_POS               13
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_PULSE_WIDTH_WIDTH             4
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_PULSE_WIDTH_MASK              (0xf << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_PULSE_WIDTH_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_PULSE_WIDTH_SET(x)            (((x) & 0xf ) << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_PULSE_WIDTH_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_PULSE_WIDTH_CLEAR             (~AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_PULSE_WIDTH_MASK)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_PULSE_WIDTH_RESET             0x0

/* Field GPO1_POLARITY definitions */
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_POLARITY_POS                  17
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_POLARITY_WIDTH                1
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_POLARITY_MASK                 (0x1 << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_POLARITY_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_POLARITY_SET(x)               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_POLARITY_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_POLARITY_CLEAR                (~AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_POLARITY_MASK)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO1_POLARITY_RESET                0x0

/* Field GPO2_MUXOUT definitions */
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_MUXOUT_POS                    18
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_MUXOUT_WIDTH                  4
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_MUXOUT_MASK                   (0xf << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_MUXOUT_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_MUXOUT_SET(x)                 (((x) & 0xf ) << AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_MUXOUT_POS)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_MUXOUT_CLEAR                  (~AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_MUXOUT_MASK)
#define AON_MAIN_AON_MAIN_LP_GPIO_EVENT_CONTROL__GPO2_MUXOUT_RESET                  0x0


/* Register AON_MAIN_LPPROC_SLEEP*/
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP_OFFSET                                       0x64
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP_SIZE                                         32
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP_RESET                                        0x0

/* Fields for register AON_MAIN_LPPROC_SLEEP */

/* Field LPP0_1 definitions */
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_1_POS                                  0
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_1_WIDTH                                2
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_1_MASK                                 (0x3 << AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_1_POS)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_1_SET(x)                               (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_1_POS)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_1_CLEAR                                (~AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_1_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_1_RESET                                0x0

/* Field LPP0_2 definitions */
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_2_POS                                  2
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_2_WIDTH                                2
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_2_MASK                                 (0x3 << AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_2_POS)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_2_SET(x)                               (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_2_POS)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_2_CLEAR                                (~AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_2_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_2_RESET                                0x0

/* Field LPP0_3 definitions */
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_3_POS                                  4
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_3_WIDTH                                2
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_3_MASK                                 (0x3 << AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_3_POS)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_3_SET(x)                               (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_3_POS)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_3_CLEAR                                (~AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_3_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_3_RESET                                0x0

/* Field LPP0_4 definitions */
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_4_POS                                  6
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_4_WIDTH                                2
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_4_MASK                                 (0x3 << AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_4_POS)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_4_SET(x)                               (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_4_POS)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_4_CLEAR                                (~AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_4_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP0_4_RESET                                0x0

/* Field LPP1_1 definitions */
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_1_POS                                  8
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_1_WIDTH                                2
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_1_MASK                                 (0x3 << AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_1_POS)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_1_SET(x)                               (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_1_POS)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_1_CLEAR                                (~AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_1_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_1_RESET                                0x0

/* Field LPP1_2 definitions */
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_2_POS                                  10
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_2_WIDTH                                2
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_2_MASK                                 (0x3 << AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_2_POS)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_2_SET(x)                               (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_2_POS)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_2_CLEAR                                (~AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_2_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_SLEEP__LPP1_2_RESET                                0x0


/* Register AON_MAIN_LPPROC_ACTIVE*/
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE_OFFSET                                      0x68
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE_SIZE                                        32
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE_RESET                                       0xaaa

/* Fields for register AON_MAIN_LPPROC_ACTIVE */

/* Field LPPM0_1 definitions */
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_1_POS                                0
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_1_WIDTH                              2
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_1_MASK                               (0x3 << AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_1_POS)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_1_SET(x)                             (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_1_POS)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_1_CLEAR                              (~AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_1_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_1_RESET                              0x2

/* Field LPPM0_2 definitions */
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_2_POS                                2
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_2_WIDTH                              2
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_2_MASK                               (0x3 << AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_2_POS)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_2_SET(x)                             (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_2_POS)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_2_CLEAR                              (~AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_2_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_2_RESET                              0x2

/* Field LPPM0_3 definitions */
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_3_POS                                4
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_3_WIDTH                              2
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_3_MASK                               (0x3 << AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_3_POS)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_3_SET(x)                             (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_3_POS)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_3_CLEAR                              (~AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_3_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_3_RESET                              0x2

/* Field LPPM0_4 definitions */
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_4_POS                                6
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_4_WIDTH                              2
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_4_MASK                               (0x3 << AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_4_POS)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_4_SET(x)                             (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_4_POS)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_4_CLEAR                              (~AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_4_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM0_4_RESET                              0x2

/* Field LPPM1_1 definitions */
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_1_POS                                8
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_1_WIDTH                              2
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_1_MASK                               (0x3 << AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_1_POS)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_1_SET(x)                             (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_1_POS)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_1_CLEAR                              (~AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_1_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_1_RESET                              0x2

/* Field LPPM1_2 definitions */
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_2_POS                                10
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_2_WIDTH                              2
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_2_MASK                               (0x3 << AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_2_POS)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_2_SET(x)                             (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_2_POS)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_2_CLEAR                              (~AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_2_MASK)
#define AON_MAIN_AON_MAIN_LPPROC_ACTIVE__LPPM1_2_RESET                              0x2


/* Register AON_MAIN_LPSENSE_SLEEP*/
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP_OFFSET                                      0x6C
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP_SIZE                                        32
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP_RESET                                       0x0

/* Fields for register AON_MAIN_LPSENSE_SLEEP */

/* Field LPSM0_1 definitions */
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_1_POS                                0
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_1_WIDTH                              2
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_1_MASK                               (0x3 << AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_1_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_1_SET(x)                             (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_1_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_1_CLEAR                              (~AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_1_MASK)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_1_RESET                              0x0

/* Field LPSM0_2 definitions */
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_2_POS                                2
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_2_WIDTH                              2
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_2_MASK                               (0x3 << AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_2_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_2_SET(x)                             (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_2_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_2_CLEAR                              (~AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_2_MASK)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_2_RESET                              0x0

/* Field LPSM0_3 definitions */
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_3_POS                                4
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_3_WIDTH                              2
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_3_MASK                               (0x3 << AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_3_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_3_SET(x)                             (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_3_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_3_CLEAR                              (~AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_3_MASK)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM0_3_RESET                              0x0

/* Field LPSM_CDM definitions */
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_CDM_POS                               6
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_CDM_WIDTH                             2
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_CDM_MASK                              (0x3 << AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_CDM_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_CDM_SET(x)                            (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_CDM_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_CDM_CLEAR                             (~AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_CDM_MASK)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_CDM_RESET                             0x0

/* Field LPSM_STATISTICS definitions */
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_STATISTICS_POS                        8
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_STATISTICS_WIDTH                      2
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_STATISTICS_MASK                       (0x3 << AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_STATISTICS_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_STATISTICS_SET(x)                     (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_STATISTICS_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_STATISTICS_CLEAR                      (~AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_STATISTICS_MASK)
#define AON_MAIN_AON_MAIN_LPSENSE_SLEEP__LPSM_STATISTICS_RESET                      0x0


/* Register AON_MAIN_LPSENSE_ACTIVE*/
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE_OFFSET                                     0x70
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE_SIZE                                       32
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE_RESET                                      0x2aa

/* Fields for register AON_MAIN_LPSENSE_ACTIVE */

/* Field LPSM0_1 definitions */
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_1_POS                               0
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_1_WIDTH                             2
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_1_MASK                              (0x3 << AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_1_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_1_SET(x)                            (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_1_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_1_CLEAR                             (~AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_1_MASK)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_1_RESET                             0x2

/* Field LPSM0_2 definitions */
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_2_POS                               2
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_2_WIDTH                             2
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_2_MASK                              (0x3 << AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_2_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_2_SET(x)                            (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_2_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_2_CLEAR                             (~AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_2_MASK)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_2_RESET                             0x2

/* Field LPSM0_3 definitions */
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_3_POS                               4
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_3_WIDTH                             2
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_3_MASK                              (0x3 << AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_3_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_3_SET(x)                            (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_3_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_3_CLEAR                             (~AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_3_MASK)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM0_3_RESET                             0x2

/* Field LPSM_CDM definitions */
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_CDM_POS                              6
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_CDM_WIDTH                            2
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_CDM_MASK                             (0x3 << AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_CDM_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_CDM_SET(x)                           (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_CDM_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_CDM_CLEAR                            (~AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_CDM_MASK)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_CDM_RESET                            0x2

/* Field LPSM_STATISTICS definitions */
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_STATISTICS_POS                       8
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_STATISTICS_WIDTH                     2
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_STATISTICS_MASK                      (0x3 << AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_STATISTICS_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_STATISTICS_SET(x)                    (((x) & 0x3 ) << AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_STATISTICS_POS)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_STATISTICS_CLEAR                     (~AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_STATISTICS_MASK)
#define AON_MAIN_AON_MAIN_LPSENSE_ACTIVE__LPSM_STATISTICS_RESET                     0x2


/* Register AON_MAIN_ANALOG_STATUS*/
#define AON_MAIN_AON_MAIN_ANALOG_STATUS_OFFSET                                      0x74
#define AON_MAIN_AON_MAIN_ANALOG_STATUS_SIZE                                        32
#define AON_MAIN_AON_MAIN_ANALOG_STATUS_RESET                                       0x0

/* Fields for register AON_MAIN_ANALOG_STATUS */

/* Field ANA_RDBK definitions */
#define AON_MAIN_AON_MAIN_ANALOG_STATUS__ANA_RDBK_POS                               0
#define AON_MAIN_AON_MAIN_ANALOG_STATUS__ANA_RDBK_WIDTH                             32
#define AON_MAIN_AON_MAIN_ANALOG_STATUS__ANA_RDBK_MASK                              (0xffffffff << AON_MAIN_AON_MAIN_ANALOG_STATUS__ANA_RDBK_POS)
#define AON_MAIN_AON_MAIN_ANALOG_STATUS__ANA_RDBK_SET(x)                            (((x) & 0xffffffff ) << AON_MAIN_AON_MAIN_ANALOG_STATUS__ANA_RDBK_POS)
#define AON_MAIN_AON_MAIN_ANALOG_STATUS__ANA_RDBK_CLEAR                             (~AON_MAIN_AON_MAIN_ANALOG_STATUS__ANA_RDBK_MASK)
#define AON_MAIN_AON_MAIN_ANALOG_STATUS__ANA_RDBK_RESET                             0x0


/* Register AON_MAIN_FORCE_RESOURCE*/
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE_OFFSET                                     0x78
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE_SIZE                                       32
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE_RESET                                      0x20288404

/* Fields for register AON_MAIN_FORCE_RESOURCE */

/* Field GEAR1_MODE definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR1_MODE_POS                            0
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR1_MODE_WIDTH                          1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR1_MODE_MASK                           (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR1_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR1_MODE_SET(x)                         (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR1_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR1_MODE_CLEAR                          (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR1_MODE_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR1_MODE_RESET                          0x0

/* Field GEAR2_MODE definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR2_MODE_POS                            1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR2_MODE_WIDTH                          1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR2_MODE_MASK                           (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR2_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR2_MODE_SET(x)                         (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR2_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR2_MODE_CLEAR                          (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR2_MODE_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__GEAR2_MODE_RESET                          0x0

/* Field MAIN_SYS definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__MAIN_SYS_POS                              2
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__MAIN_SYS_WIDTH                            1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__MAIN_SYS_MASK                             (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__MAIN_SYS_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__MAIN_SYS_SET(x)                           (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__MAIN_SYS_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__MAIN_SYS_CLEAR                            (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__MAIN_SYS_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__MAIN_SYS_RESET                            0x1

/* Field LDO_ANA_MODE definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_ANA_MODE_POS                          3
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_ANA_MODE_WIDTH                        2
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_ANA_MODE_MASK                         (0x3 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_ANA_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_ANA_MODE_SET(x)                       (((x) & 0x3 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_ANA_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_ANA_MODE_CLEAR                        (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_ANA_MODE_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_ANA_MODE_RESET                        0x0

/* Field LDO_AON_MODE definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_AON_MODE_POS                          5
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_AON_MODE_WIDTH                        2
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_AON_MODE_MASK                         (0x3 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_AON_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_AON_MODE_SET(x)                       (((x) & 0x3 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_AON_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_AON_MODE_CLEAR                        (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_AON_MODE_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_AON_MODE_RESET                        0x0

/* Field LDO_1V8_MODE definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_1V8_MODE_POS                          7
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_1V8_MODE_WIDTH                        2
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_1V8_MODE_MASK                         (0x3 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_1V8_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_1V8_MODE_SET(x)                       (((x) & 0x3 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_1V8_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_1V8_MODE_CLEAR                        (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_1V8_MODE_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LDO_1V8_MODE_RESET                        0x0

/* Field HPRC_MODE definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__HPRC_MODE_POS                             9
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__HPRC_MODE_WIDTH                           2
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__HPRC_MODE_MASK                            (0x3 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__HPRC_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__HPRC_MODE_SET(x)                          (((x) & 0x3 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__HPRC_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__HPRC_MODE_CLEAR                           (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__HPRC_MODE_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__HPRC_MODE_RESET                           0x2

/* Field STRAP0 definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP0_POS                                11
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP0_WIDTH                              1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP0_MASK                               (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP0_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP0_SET(x)                             (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP0_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP0_CLEAR                              (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP0_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP0_RESET                              0x0

/* Field STRAP1 definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP1_POS                                12
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP1_WIDTH                              1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP1_MASK                               (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP1_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP1_SET(x)                             (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP1_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP1_CLEAR                              (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP1_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP1_RESET                              0x0

/* Field TEST definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__TEST_POS                                  13
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__TEST_WIDTH                                1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__TEST_MASK                                 (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__TEST_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__TEST_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__TEST_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__TEST_CLEAR                                (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__TEST_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__TEST_RESET                                0x0

/* Field STRAP_OVRWRITE definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP_OVRWRITE_POS                        14
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP_OVRWRITE_WIDTH                      1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP_OVRWRITE_MASK                       (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP_OVRWRITE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP_OVRWRITE_SET(x)                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP_OVRWRITE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP_OVRWRITE_CLEAR                      (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP_OVRWRITE_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__STRAP_OVRWRITE_RESET                      0x0

/* Field XTAL_MODE definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_MODE_POS                             15
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_MODE_WIDTH                           2
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_MODE_MASK                            (0x3 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_MODE_SET(x)                          (((x) & 0x3 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_MODE_CLEAR                           (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_MODE_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_MODE_RESET                           0x1

/* Field XTAL_DRIVE definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_DRIVE_POS                            17
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_DRIVE_WIDTH                          3
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_DRIVE_MASK                           (0x7 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_DRIVE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_DRIVE_SET(x)                         (((x) & 0x7 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_DRIVE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_DRIVE_CLEAR                          (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_DRIVE_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_DRIVE_RESET                          0x4

/* Field XTAL_WAIT definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_WAIT_POS                             20
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_WAIT_WIDTH                           2
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_WAIT_MASK                            (0x3 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_WAIT_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_WAIT_SET(x)                          (((x) & 0x3 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_WAIT_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_WAIT_CLEAR                           (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_WAIT_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__XTAL_WAIT_RESET                           0x2

/* Field LP_PROGRAMMER_SM definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LP_PROGRAMMER_SM_POS                      22
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LP_PROGRAMMER_SM_WIDTH                    1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LP_PROGRAMMER_SM_MASK                     (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__LP_PROGRAMMER_SM_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LP_PROGRAMMER_SM_SET(x)                   (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__LP_PROGRAMMER_SM_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LP_PROGRAMMER_SM_CLEAR                    (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__LP_PROGRAMMER_SM_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LP_PROGRAMMER_SM_RESET                    0x0

/* Field FORCE_ISOLATORS_GEAR1 definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR1_POS                 23
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR1_WIDTH               1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR1_MASK                (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR1_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR1_SET(x)              (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR1_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR1_CLEAR               (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR1_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR1_RESET               0x0

/* Field FORCE_ISOLATORS_GEAR2 definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR2_POS                 24
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR2_WIDTH               1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR2_MASK                (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR2_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR2_SET(x)              (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR2_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR2_CLEAR               (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR2_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_ISOLATORS_GEAR2_RESET               0x0

/* Field FORCE_POWER_SW_GEAR1 definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR1_POS                  25
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR1_WIDTH                1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR1_MASK                 (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR1_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR1_SET(x)               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR1_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR1_CLEAR                (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR1_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR1_RESET                0x0

/* Field FORCE_POWER_SW_GEAR2 definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR2_POS                  26
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR2_WIDTH                1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR2_MASK                 (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR2_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR2_SET(x)               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR2_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR2_CLEAR                (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR2_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_POWER_SW_GEAR2_RESET                0x0

/* Field FORCE_PVT_POWER_SW definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_PVT_POWER_SW_POS                    27
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_PVT_POWER_SW_WIDTH                  1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_PVT_POWER_SW_MASK                   (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_PVT_POWER_SW_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_PVT_POWER_SW_SET(x)                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_PVT_POWER_SW_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_PVT_POWER_SW_CLEAR                  (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_PVT_POWER_SW_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_PVT_POWER_SW_RESET                  0x0

/* Field FORCE_SIM_SHRTCLK definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_SIM_SHRTCLK_POS                     28
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_SIM_SHRTCLK_WIDTH                   1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_SIM_SHRTCLK_MASK                    (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_SIM_SHRTCLK_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_SIM_SHRTCLK_SET(x)                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_SIM_SHRTCLK_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_SIM_SHRTCLK_CLEAR                   (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_SIM_SHRTCLK_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__FORCE_SIM_SHRTCLK_RESET                   0x0

/* Field LPRC_MODE definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LPRC_MODE_POS                             29
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LPRC_MODE_WIDTH                           1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LPRC_MODE_MASK                            (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__LPRC_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LPRC_MODE_SET(x)                          (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__LPRC_MODE_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LPRC_MODE_CLEAR                           (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__LPRC_MODE_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__LPRC_MODE_RESET                           0x1

/* Field I2C_G1_POWERUP_EN definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_G1_POWERUP_EN_POS                     30
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_G1_POWERUP_EN_WIDTH                   1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_G1_POWERUP_EN_MASK                    (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_G1_POWERUP_EN_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_G1_POWERUP_EN_SET(x)                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_G1_POWERUP_EN_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_G1_POWERUP_EN_CLEAR                   (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_G1_POWERUP_EN_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_G1_POWERUP_EN_RESET                   0x0

/* Field I2C_STATISTIC_LOCK_EN definitions */
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_STATISTIC_LOCK_EN_POS                 31
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_STATISTIC_LOCK_EN_WIDTH               1
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_STATISTIC_LOCK_EN_MASK                (0x1 << AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_STATISTIC_LOCK_EN_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_STATISTIC_LOCK_EN_SET(x)              (((x) & 0x1 ) << AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_STATISTIC_LOCK_EN_POS)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_STATISTIC_LOCK_EN_CLEAR               (~AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_STATISTIC_LOCK_EN_MASK)
#define AON_MAIN_AON_MAIN_FORCE_RESOURCE__I2C_STATISTIC_LOCK_EN_RESET               0x0


/* Register AON_MAIN_GEAR_CNFG*/
#define AON_MAIN_AON_MAIN_GEAR_CNFG_OFFSET                                          0x7C
#define AON_MAIN_AON_MAIN_GEAR_CNFG_SIZE                                            32
#define AON_MAIN_AON_MAIN_GEAR_CNFG_RESET                                           0xfcfc

/* Fields for register AON_MAIN_GEAR_CNFG */

/* Field CFG_PS_B_PD_CNCT_HIBER definitions */
#define AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_PS_B_PD_CNCT_HIBER_POS                     0
#define AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_PS_B_PD_CNCT_HIBER_WIDTH                   2
#define AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_PS_B_PD_CNCT_HIBER_MASK                    (0x3 << AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_PS_B_PD_CNCT_HIBER_POS)
#define AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_PS_B_PD_CNCT_HIBER_SET(x)                  (((x) & 0x3 ) << AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_PS_B_PD_CNCT_HIBER_POS)
#define AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_PS_B_PD_CNCT_HIBER_CLEAR                   (~AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_PS_B_PD_CNCT_HIBER_MASK)
#define AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_PS_B_PD_CNCT_HIBER_RESET                   0x0

/* Field GEAR1_SWTCH_WAIT definitions */
#define AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR1_SWTCH_WAIT_POS                           2
#define AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR1_SWTCH_WAIT_WIDTH                         6
#define AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR1_SWTCH_WAIT_MASK                          (0x3f << AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR1_SWTCH_WAIT_POS)
#define AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR1_SWTCH_WAIT_SET(x)                        (((x) & 0x3f ) << AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR1_SWTCH_WAIT_POS)
#define AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR1_SWTCH_WAIT_CLEAR                         (~AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR1_SWTCH_WAIT_MASK)
#define AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR1_SWTCH_WAIT_RESET                         0x3F

/* Field CFG_GEAR2_BUCK_VDD_PD definitions */
#define AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_GEAR2_BUCK_VDD_PD_POS                      8
#define AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_GEAR2_BUCK_VDD_PD_WIDTH                    2
#define AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_GEAR2_BUCK_VDD_PD_MASK                     (0x3 << AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_GEAR2_BUCK_VDD_PD_POS)
#define AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_GEAR2_BUCK_VDD_PD_SET(x)                   (((x) & 0x3 ) << AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_GEAR2_BUCK_VDD_PD_POS)
#define AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_GEAR2_BUCK_VDD_PD_CLEAR                    (~AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_GEAR2_BUCK_VDD_PD_MASK)
#define AON_MAIN_AON_MAIN_GEAR_CNFG__CFG_GEAR2_BUCK_VDD_PD_RESET                    0x0

/* Field GEAR2_SWTCH_WAIT definitions */
#define AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR2_SWTCH_WAIT_POS                           10
#define AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR2_SWTCH_WAIT_WIDTH                         6
#define AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR2_SWTCH_WAIT_MASK                          (0x3f << AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR2_SWTCH_WAIT_POS)
#define AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR2_SWTCH_WAIT_SET(x)                        (((x) & 0x3f ) << AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR2_SWTCH_WAIT_POS)
#define AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR2_SWTCH_WAIT_CLEAR                         (~AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR2_SWTCH_WAIT_MASK)
#define AON_MAIN_AON_MAIN_GEAR_CNFG__GEAR2_SWTCH_WAIT_RESET                         0x3F


/* Register AON_MAIN_AON_MEM_CTRL*/
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL_OFFSET                                       0x80
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL_SIZE                                         32
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL_RESET                                        0x3b83

/* Fields for register AON_MAIN_AON_MEM_CTRL */

/* Field EMA definitions */
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMA_POS                                     0
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMA_WIDTH                                   3
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMA_MASK                                    (0x7 << AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMA_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMA_SET(x)                                  (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMA_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMA_CLEAR                                   (~AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMA_MASK)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMA_RESET                                   0x3

/* Field EMAW definitions */
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAW_POS                                    3
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAW_WIDTH                                  2
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAW_MASK                                   (0x3 << AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAW_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAW_SET(x)                                 (((x) & 0x3 ) << AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAW_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAW_CLEAR                                  (~AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAW_MASK)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAW_RESET                                  0x0

/* Field EMAS definitions */
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAS_POS                                    5
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAS_WIDTH                                  1
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAS_MASK                                   (0x1 << AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAS_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAS_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAS_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAS_CLEAR                                  (~AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAS_MASK)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__EMAS_RESET                                  0x0

/* Field PGEN definitions */
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__PGEN_POS                                    6
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__PGEN_WIDTH                                  1
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__PGEN_MASK                                   (0x1 << AON_MAIN_AON_MAIN_AON_MEM_CTRL__PGEN_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__PGEN_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_AON_MEM_CTRL__PGEN_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__PGEN_CLEAR                                  (~AON_MAIN_AON_MAIN_AON_MEM_CTRL__PGEN_MASK)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__PGEN_RESET                                  0x0

/* Field RET1N definitions */
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET1N_POS                                   7
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET1N_WIDTH                                 1
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET1N_MASK                                  (0x1 << AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET1N_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET1N_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET1N_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET1N_CLEAR                                 (~AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET1N_MASK)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET1N_RESET                                 0x1

/* Field RET2N definitions */
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET2N_POS                                   8
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET2N_WIDTH                                 1
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET2N_MASK                                  (0x1 << AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET2N_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET2N_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET2N_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET2N_CLEAR                                 (~AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET2N_MASK)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RET2N_RESET                                 0x1

/* Field RAWL definitions */
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWL_POS                                    9
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWL_WIDTH                                  1
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWL_MASK                                   (0x1 << AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWL_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWL_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWL_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWL_CLEAR                                  (~AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWL_MASK)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWL_RESET                                  0x1

/* Field RAWLM definitions */
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWLM_POS                                   10
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWLM_WIDTH                                 2
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWLM_MASK                                  (0x3 << AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWLM_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWLM_SET(x)                                (((x) & 0x3 ) << AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWLM_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWLM_CLEAR                                 (~AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWLM_MASK)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__RAWLM_RESET                                 0x2

/* Field WABL definitions */
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABL_POS                                    12
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABL_WIDTH                                  1
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABL_MASK                                   (0x1 << AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABL_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABL_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABL_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABL_CLEAR                                  (~AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABL_MASK)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABL_RESET                                  0x1

/* Field WABLM definitions */
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABLM_POS                                   13
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABLM_WIDTH                                 3
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABLM_MASK                                  (0x7 << AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABLM_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABLM_SET(x)                                (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABLM_POS)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABLM_CLEAR                                 (~AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABLM_MASK)
#define AON_MAIN_AON_MAIN_AON_MEM_CTRL__WABLM_RESET                                 0x1


/* Register AON_MAIN_LDO_CONFIGURATION*/
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION_OFFSET                                  0x84
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION_SIZE                                    32
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION_RESET                                   0x1774

/* Fields for register AON_MAIN_LDO_CONFIGURATION */

/* Field LDO_AON_TRIM_BUCK_ON definitions */
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_TRIM_BUCK_ON_POS               0
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_TRIM_BUCK_ON_WIDTH             4
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_TRIM_BUCK_ON_MASK              (0xf << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_TRIM_BUCK_ON_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_TRIM_BUCK_ON_SET(x)            (((x) & 0xf ) << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_TRIM_BUCK_ON_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_TRIM_BUCK_ON_CLEAR             (~AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_TRIM_BUCK_ON_MASK)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_TRIM_BUCK_ON_RESET             0x4

/* Field SPARE_4_7 definitions */
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_4_7_POS                          4
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_4_7_WIDTH                        4
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_4_7_MASK                         (0xf << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_4_7_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_4_7_SET(x)                       (((x) & 0xf ) << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_4_7_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_4_7_CLEAR                        (~AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_4_7_MASK)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_4_7_RESET                        0x7

/* Field SPARE_8_11 definitions */
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_8_11_POS                         8
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_8_11_WIDTH                       4
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_8_11_MASK                        (0xf << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_8_11_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_8_11_SET(x)                      (((x) & 0xf ) << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_8_11_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_8_11_CLEAR                       (~AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_8_11_MASK)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__SPARE_8_11_RESET                       0x7

/* Field LDO_AON_EN definitions */
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_EN_POS                         12
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_EN_WIDTH                       1
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_EN_MASK                        (0x1 << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_EN_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_EN_SET(x)                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_EN_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_EN_CLEAR                       (~AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_EN_MASK)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_EN_RESET                       0x1

/* Field LDO_AON_BLEADER definitions */
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_BLEADER_POS                    13
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_BLEADER_WIDTH                  1
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_BLEADER_MASK                   (0x1 << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_BLEADER_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_BLEADER_SET(x)                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_BLEADER_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_BLEADER_CLEAR                  (~AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_BLEADER_MASK)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_AON_BLEADER_RESET                  0x0

/* Field LDO_ANA_BLEADER definitions */
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_ANA_BLEADER_POS                    14
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_ANA_BLEADER_WIDTH                  1
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_ANA_BLEADER_MASK                   (0x1 << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_ANA_BLEADER_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_ANA_BLEADER_SET(x)                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_ANA_BLEADER_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_ANA_BLEADER_CLEAR                  (~AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_ANA_BLEADER_MASK)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_ANA_BLEADER_RESET                  0x0

/* Field LDO_18_BLEADER definitions */
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_18_BLEADER_POS                     15
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_18_BLEADER_WIDTH                   1
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_18_BLEADER_MASK                    (0x1 << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_18_BLEADER_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_18_BLEADER_SET(x)                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_18_BLEADER_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_18_BLEADER_CLEAR                   (~AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_18_BLEADER_MASK)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__LDO_18_BLEADER_RESET                   0x0

/* Field BUCK_0P9 definitions */
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__BUCK_0P9_POS                           16
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__BUCK_0P9_WIDTH                         1
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__BUCK_0P9_MASK                          (0x1 << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__BUCK_0P9_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__BUCK_0P9_SET(x)                        (((x) & 0x1 ) << AON_MAIN_AON_MAIN_LDO_CONFIGURATION__BUCK_0P9_POS)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__BUCK_0P9_CLEAR                         (~AON_MAIN_AON_MAIN_LDO_CONFIGURATION__BUCK_0P9_MASK)
#define AON_MAIN_AON_MAIN_LDO_CONFIGURATION__BUCK_0P9_RESET                         0x0


/* Register AON_MAIN_PMU_CNTL1*/
#define AON_MAIN_AON_MAIN_PMU_CNTL1_OFFSET                                          0x88
#define AON_MAIN_AON_MAIN_PMU_CNTL1_SIZE                                            32
#define AON_MAIN_AON_MAIN_PMU_CNTL1_RESET                                           0x9f1b777

/* Fields for register AON_MAIN_PMU_CNTL1 */

/* Field VDD_AON_LDO_TRIM definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_LDO_TRIM_POS                           0
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_LDO_TRIM_WIDTH                         4
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_LDO_TRIM_MASK                          (0xf << AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_LDO_TRIM_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_LDO_TRIM_SET(x)                        (((x) & 0xf ) << AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_LDO_TRIM_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_LDO_TRIM_CLEAR                         (~AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_LDO_TRIM_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_LDO_TRIM_RESET                         0x7

/* Field VDD_ANA_LDO_TRIM definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_ANA_LDO_TRIM_POS                           4
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_ANA_LDO_TRIM_WIDTH                         4
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_ANA_LDO_TRIM_MASK                          (0xf << AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_ANA_LDO_TRIM_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_ANA_LDO_TRIM_SET(x)                        (((x) & 0xf ) << AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_ANA_LDO_TRIM_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_ANA_LDO_TRIM_CLEAR                         (~AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_ANA_LDO_TRIM_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_ANA_LDO_TRIM_RESET                         0x7

/* Field VCC18_LDO_TRIM definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VCC18_LDO_TRIM_POS                             8
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VCC18_LDO_TRIM_WIDTH                           4
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VCC18_LDO_TRIM_MASK                            (0xf << AON_MAIN_AON_MAIN_PMU_CNTL1__VCC18_LDO_TRIM_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VCC18_LDO_TRIM_SET(x)                          (((x) & 0xf ) << AON_MAIN_AON_MAIN_PMU_CNTL1__VCC18_LDO_TRIM_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VCC18_LDO_TRIM_CLEAR                           (~AON_MAIN_AON_MAIN_PMU_CNTL1__VCC18_LDO_TRIM_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VCC18_LDO_TRIM_RESET                           0x7

/* Field LPRC_IBIAS definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_IBIAS_POS                                 12
#define AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_IBIAS_WIDTH                               3
#define AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_IBIAS_MASK                                (0x7 << AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_IBIAS_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_IBIAS_SET(x)                              (((x) & 0x7 ) << AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_IBIAS_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_IBIAS_CLEAR                               (~AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_IBIAS_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_IBIAS_RESET                               0x3

/* Field LPRC_CSEL definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_CSEL_POS                                  15
#define AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_CSEL_WIDTH                                4
#define AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_CSEL_MASK                                 (0xf << AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_CSEL_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_CSEL_SET(x)                               (((x) & 0xf ) << AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_CSEL_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_CSEL_CLEAR                                (~AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_CSEL_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__LPRC_CSEL_RESET                                0x3

/* Field VDD_AON_DISCHARGE definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_DISCHARGE_POS                          19
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_DISCHARGE_WIDTH                        1
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_DISCHARGE_MASK                         (0x1 << AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_DISCHARGE_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_DISCHARGE_SET(x)                       (((x) & 0x1 ) << AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_DISCHARGE_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_DISCHARGE_CLEAR                        (~AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_DISCHARGE_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__VDD_AON_DISCHARGE_RESET                        0x0

/* Field HPRC_CSEL definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_CSEL_POS                                  20
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_CSEL_WIDTH                                6
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_CSEL_MASK                                 (0x3f << AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_CSEL_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_CSEL_SET(x)                               (((x) & 0x3f ) << AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_CSEL_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_CSEL_CLEAR                                (~AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_CSEL_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_CSEL_RESET                                0x1F

/* Field HPRC_ADD_CURRENT definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_ADD_CURRENT_POS                           26
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_ADD_CURRENT_WIDTH                         1
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_ADD_CURRENT_MASK                          (0x1 << AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_ADD_CURRENT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_ADD_CURRENT_SET(x)                        (((x) & 0x1 ) << AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_ADD_CURRENT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_ADD_CURRENT_CLEAR                         (~AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_ADD_CURRENT_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_ADD_CURRENT_RESET                         0x0

/* Field HPRC_VREFEN definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_VREFEN_POS                                27
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_VREFEN_WIDTH                              1
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_VREFEN_MASK                               (0x1 << AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_VREFEN_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_VREFEN_SET(x)                             (((x) & 0x1 ) << AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_VREFEN_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_VREFEN_CLEAR                              (~AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_VREFEN_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__HPRC_VREFEN_RESET                              0x1

/* Field PMU_CNTL1_SPARE definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL1__PMU_CNTL1_SPARE_POS                            28
#define AON_MAIN_AON_MAIN_PMU_CNTL1__PMU_CNTL1_SPARE_WIDTH                          4
#define AON_MAIN_AON_MAIN_PMU_CNTL1__PMU_CNTL1_SPARE_MASK                           (0xf << AON_MAIN_AON_MAIN_PMU_CNTL1__PMU_CNTL1_SPARE_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__PMU_CNTL1_SPARE_SET(x)                         (((x) & 0xf ) << AON_MAIN_AON_MAIN_PMU_CNTL1__PMU_CNTL1_SPARE_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__PMU_CNTL1_SPARE_CLEAR                          (~AON_MAIN_AON_MAIN_PMU_CNTL1__PMU_CNTL1_SPARE_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL1__PMU_CNTL1_SPARE_RESET                          0x0


/* Register AON_MAIN_PMU_CNTL2*/
#define AON_MAIN_AON_MAIN_PMU_CNTL2_OFFSET                                          0x8C
#define AON_MAIN_AON_MAIN_PMU_CNTL2_SIZE                                            32
#define AON_MAIN_AON_MAIN_PMU_CNTL2_RESET                                           0x6f6f03aa

/* Fields for register AON_MAIN_PMU_CNTL2 */

/* Field SW_NRT definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NRT_POS                                     0
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NRT_WIDTH                                   2
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NRT_MASK                                    (0x3 << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NRT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NRT_SET(x)                                  (((x) & 0x3 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NRT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NRT_CLEAR                                   (~AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NRT_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NRT_RESET                                   0x2

/* Field SW_NFT definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NFT_POS                                     2
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NFT_WIDTH                                   2
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NFT_MASK                                    (0x3 << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NFT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NFT_SET(x)                                  (((x) & 0x3 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NFT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NFT_CLEAR                                   (~AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NFT_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NFT_RESET                                   0x2

/* Field SW_PRT definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PRT_POS                                     4
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PRT_WIDTH                                   2
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PRT_MASK                                    (0x3 << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PRT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PRT_SET(x)                                  (((x) & 0x3 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PRT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PRT_CLEAR                                   (~AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PRT_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PRT_RESET                                   0x2

/* Field SW_PFT definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PFT_POS                                     6
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PFT_WIDTH                                   2
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PFT_MASK                                    (0x3 << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PFT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PFT_SET(x)                                  (((x) & 0x3 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PFT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PFT_CLEAR                                   (~AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PFT_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PFT_RESET                                   0x2

/* Field SW_PSW_BANK1 definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PSW_BANK1_POS                               8
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PSW_BANK1_WIDTH                             1
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PSW_BANK1_MASK                              (0x1 << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PSW_BANK1_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PSW_BANK1_SET(x)                            (((x) & 0x1 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PSW_BANK1_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PSW_BANK1_CLEAR                             (~AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PSW_BANK1_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_PSW_BANK1_RESET                             0x1

/* Field SW_NSW_BANK1 definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NSW_BANK1_POS                               9
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NSW_BANK1_WIDTH                             1
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NSW_BANK1_MASK                              (0x1 << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NSW_BANK1_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NSW_BANK1_SET(x)                            (((x) & 0x1 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NSW_BANK1_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NSW_BANK1_CLEAR                             (~AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NSW_BANK1_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_NSW_BANK1_RESET                             0x1

/* Field SW_OVERLBYPASS definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_OVERLBYPASS_POS                             10
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_OVERLBYPASS_WIDTH                           1
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_OVERLBYPASS_MASK                            (0x1 << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_OVERLBYPASS_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_OVERLBYPASS_SET(x)                          (((x) & 0x1 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__SW_OVERLBYPASS_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_OVERLBYPASS_CLEAR                           (~AON_MAIN_AON_MAIN_PMU_CNTL2__SW_OVERLBYPASS_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__SW_OVERLBYPASS_RESET                           0x0

/* Field TIMER_SPARE_12_11 definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__TIMER_SPARE_12_11_POS                          11
#define AON_MAIN_AON_MAIN_PMU_CNTL2__TIMER_SPARE_12_11_WIDTH                        2
#define AON_MAIN_AON_MAIN_PMU_CNTL2__TIMER_SPARE_12_11_MASK                         (0x3 << AON_MAIN_AON_MAIN_PMU_CNTL2__TIMER_SPARE_12_11_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__TIMER_SPARE_12_11_SET(x)                       (((x) & 0x3 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__TIMER_SPARE_12_11_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__TIMER_SPARE_12_11_CLEAR                        (~AON_MAIN_AON_MAIN_PMU_CNTL2__TIMER_SPARE_12_11_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__TIMER_SPARE_12_11_RESET                        0x0

/* Field OS_GNDAB_DISCHARGE definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDAB_DISCHARGE_POS                         13
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDAB_DISCHARGE_WIDTH                       1
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDAB_DISCHARGE_MASK                        (0x1 << AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDAB_DISCHARGE_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDAB_DISCHARGE_SET(x)                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDAB_DISCHARGE_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDAB_DISCHARGE_CLEAR                       (~AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDAB_DISCHARGE_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDAB_DISCHARGE_RESET                       0x0

/* Field OS_GNDA_GNDB definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDA_GNDB_POS                               14
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDA_GNDB_WIDTH                             1
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDA_GNDB_MASK                              (0x1 << AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDA_GNDB_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDA_GNDB_SET(x)                            (((x) & 0x1 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDA_GNDB_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDA_GNDB_CLEAR                             (~AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDA_GNDB_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_GNDA_GNDB_RESET                             0x0

/* Field OS_VDDAONB_VDD definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_VDDAONB_VDD_POS                             15
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_VDDAONB_VDD_WIDTH                           1
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_VDDAONB_VDD_MASK                            (0x1 << AON_MAIN_AON_MAIN_PMU_CNTL2__OS_VDDAONB_VDD_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_VDDAONB_VDD_SET(x)                          (((x) & 0x1 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__OS_VDDAONB_VDD_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_VDDAONB_VDD_CLEAR                           (~AON_MAIN_AON_MAIN_PMU_CNTL2__OS_VDDAONB_VDD_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OS_VDDAONB_VDD_RESET                           0x0

/* Field OFFTIMERDAC definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERDAC_POS                                16
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERDAC_WIDTH                              5
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERDAC_MASK                               (0x1f << AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERDAC_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERDAC_SET(x)                             (((x) & 0x1f ) << AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERDAC_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERDAC_CLEAR                              (~AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERDAC_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERDAC_RESET                              0xF

/* Field OFFTIMERCAP definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERCAP_POS                                21
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERCAP_WIDTH                              3
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERCAP_MASK                               (0x7 << AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERCAP_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERCAP_SET(x)                             (((x) & 0x7 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERCAP_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERCAP_CLEAR                              (~AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERCAP_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__OFFTIMERCAP_RESET                              0x3

/* Field ONTIMERDAC definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERDAC_POS                                 24
#define AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERDAC_WIDTH                               5
#define AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERDAC_MASK                                (0x1f << AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERDAC_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERDAC_SET(x)                              (((x) & 0x1f ) << AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERDAC_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERDAC_CLEAR                               (~AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERDAC_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERDAC_RESET                               0xF

/* Field ONTIMERCAP definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERCAP_POS                                 29
#define AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERCAP_WIDTH                               3
#define AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERCAP_MASK                                (0x7 << AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERCAP_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERCAP_SET(x)                              (((x) & 0x7 ) << AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERCAP_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERCAP_CLEAR                               (~AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERCAP_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL2__ONTIMERCAP_RESET                               0x3


/* Register AON_MAIN_PMU_CNTL3*/
#define AON_MAIN_AON_MAIN_PMU_CNTL3_OFFSET                                          0x90
#define AON_MAIN_AON_MAIN_PMU_CNTL3_SIZE                                            32
#define AON_MAIN_AON_MAIN_PMU_CNTL3_RESET                                           0x837300

/* Fields for register AON_MAIN_PMU_CNTL3 */

/* Field BC_CMP_POFFSET definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_POFFSET_POS                             0
#define AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_POFFSET_WIDTH                           2
#define AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_POFFSET_MASK                            (0x3 << AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_POFFSET_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_POFFSET_SET(x)                          (((x) & 0x3 ) << AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_POFFSET_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_POFFSET_CLEAR                           (~AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_POFFSET_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_POFFSET_RESET                           0x0

/* Field BC_CMP_NOFFSET definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_NOFFSET_POS                             2
#define AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_NOFFSET_WIDTH                           2
#define AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_NOFFSET_MASK                            (0x3 << AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_NOFFSET_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_NOFFSET_SET(x)                          (((x) & 0x3 ) << AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_NOFFSET_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_NOFFSET_CLEAR                           (~AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_NOFFSET_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__BC_CMP_NOFFSET_RESET                           0x0

/* Field OCD_CLIMIT definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_CLIMIT_POS                                 4
#define AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_CLIMIT_WIDTH                               3
#define AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_CLIMIT_MASK                                (0x7 << AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_CLIMIT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_CLIMIT_SET(x)                              (((x) & 0x7 ) << AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_CLIMIT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_CLIMIT_CLEAR                               (~AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_CLIMIT_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_CLIMIT_RESET                               0x0

/* Field OCD_EXTANDE_LIMIT definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_EXTANDE_LIMIT_POS                          7
#define AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_EXTANDE_LIMIT_WIDTH                        1
#define AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_EXTANDE_LIMIT_MASK                         (0x1 << AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_EXTANDE_LIMIT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_EXTANDE_LIMIT_SET(x)                       (((x) & 0x1 ) << AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_EXTANDE_LIMIT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_EXTANDE_LIMIT_CLEAR                        (~AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_EXTANDE_LIMIT_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__OCD_EXTANDE_LIMIT_RESET                        0x0

/* Field ERR_COMP_GAIN definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL3__ERR_COMP_GAIN_POS                              8
#define AON_MAIN_AON_MAIN_PMU_CNTL3__ERR_COMP_GAIN_WIDTH                            3
#define AON_MAIN_AON_MAIN_PMU_CNTL3__ERR_COMP_GAIN_MASK                             (0x7 << AON_MAIN_AON_MAIN_PMU_CNTL3__ERR_COMP_GAIN_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__ERR_COMP_GAIN_SET(x)                           (((x) & 0x7 ) << AON_MAIN_AON_MAIN_PMU_CNTL3__ERR_COMP_GAIN_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__ERR_COMP_GAIN_CLEAR                            (~AON_MAIN_AON_MAIN_PMU_CNTL3__ERR_COMP_GAIN_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__ERR_COMP_GAIN_RESET                            0x3

/* Field VDD0_DISCHARGE definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VDD0_DISCHARGE_POS                             11
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VDD0_DISCHARGE_WIDTH                           1
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VDD0_DISCHARGE_MASK                            (0x1 << AON_MAIN_AON_MAIN_PMU_CNTL3__VDD0_DISCHARGE_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VDD0_DISCHARGE_SET(x)                          (((x) & 0x1 ) << AON_MAIN_AON_MAIN_PMU_CNTL3__VDD0_DISCHARGE_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VDD0_DISCHARGE_CLEAR                           (~AON_MAIN_AON_MAIN_PMU_CNTL3__VDD0_DISCHARGE_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VDD0_DISCHARGE_RESET                           0x0

/* Field VSESNSE_LPF definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VSESNSE_LPF_POS                                12
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VSESNSE_LPF_WIDTH                              4
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VSESNSE_LPF_MASK                               (0xf << AON_MAIN_AON_MAIN_PMU_CNTL3__VSESNSE_LPF_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VSESNSE_LPF_SET(x)                             (((x) & 0xf ) << AON_MAIN_AON_MAIN_PMU_CNTL3__VSESNSE_LPF_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VSESNSE_LPF_CLEAR                              (~AON_MAIN_AON_MAIN_PMU_CNTL3__VSESNSE_LPF_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VSESNSE_LPF_RESET                              0x7

/* Field VOUT definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_POS                                       16
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_WIDTH                                     3
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_MASK                                      (0x7 << AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_SET(x)                                    (((x) & 0x7 ) << AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_CLEAR                                     (~AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_RESET                                     0x3

/* Field VOUT_CALIB definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_CALIB_POS                                 19
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_CALIB_WIDTH                               5
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_CALIB_MASK                                (0x1f << AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_CALIB_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_CALIB_SET(x)                              (((x) & 0x1f ) << AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_CALIB_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_CALIB_CLEAR                               (~AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_CALIB_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__VOUT_CALIB_RESET                               0x10

/* Field SPARE_31_24 definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL3__SPARE_31_24_POS                                24
#define AON_MAIN_AON_MAIN_PMU_CNTL3__SPARE_31_24_WIDTH                              8
#define AON_MAIN_AON_MAIN_PMU_CNTL3__SPARE_31_24_MASK                               (0xff << AON_MAIN_AON_MAIN_PMU_CNTL3__SPARE_31_24_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__SPARE_31_24_SET(x)                             (((x) & 0xff ) << AON_MAIN_AON_MAIN_PMU_CNTL3__SPARE_31_24_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__SPARE_31_24_CLEAR                              (~AON_MAIN_AON_MAIN_PMU_CNTL3__SPARE_31_24_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL3__SPARE_31_24_RESET                              0x0


/* Register AON_MAIN_PMU_CNTL4*/
#define AON_MAIN_AON_MAIN_PMU_CNTL4_OFFSET                                          0x94
#define AON_MAIN_AON_MAIN_PMU_CNTL4_SIZE                                            32
#define AON_MAIN_AON_MAIN_PMU_CNTL4_RESET                                           0x0

/* Fields for register AON_MAIN_PMU_CNTL4 */

/* Field PMU_CNTL_4 definitions */
#define AON_MAIN_AON_MAIN_PMU_CNTL4__PMU_CNTL_4_POS                                 0
#define AON_MAIN_AON_MAIN_PMU_CNTL4__PMU_CNTL_4_WIDTH                               32
#define AON_MAIN_AON_MAIN_PMU_CNTL4__PMU_CNTL_4_MASK                                (0xffffffff << AON_MAIN_AON_MAIN_PMU_CNTL4__PMU_CNTL_4_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL4__PMU_CNTL_4_SET(x)                              (((x) & 0xffffffff ) << AON_MAIN_AON_MAIN_PMU_CNTL4__PMU_CNTL_4_POS)
#define AON_MAIN_AON_MAIN_PMU_CNTL4__PMU_CNTL_4_CLEAR                               (~AON_MAIN_AON_MAIN_PMU_CNTL4__PMU_CNTL_4_MASK)
#define AON_MAIN_AON_MAIN_PMU_CNTL4__PMU_CNTL_4_RESET                               0x0


/* Register AON_MAIN_POR_CNTL*/
#define AON_MAIN_AON_MAIN_POR_CNTL_OFFSET                                           0x98
#define AON_MAIN_AON_MAIN_POR_CNTL_SIZE                                             32
#define AON_MAIN_AON_MAIN_POR_CNTL_RESET                                            0xee

/* Fields for register AON_MAIN_POR_CNTL */

/* Field POR_VBG_BUF_DIV_TRIM definitions */
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_BUF_DIV_TRIM_POS                        0
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_BUF_DIV_TRIM_WIDTH                      5
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_BUF_DIV_TRIM_MASK                       (0x1f << AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_BUF_DIV_TRIM_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_BUF_DIV_TRIM_SET(x)                     (((x) & 0x1f ) << AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_BUF_DIV_TRIM_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_BUF_DIV_TRIM_CLEAR                      (~AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_BUF_DIV_TRIM_MASK)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_BUF_DIV_TRIM_RESET                      0xE

/* Field POR_SPARE0_1 definitions */
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE0_1_POS                                5
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE0_1_WIDTH                              1
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE0_1_MASK                               (0x1 << AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE0_1_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE0_1_SET(x)                             (((x) & 0x1 ) << AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE0_1_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE0_1_CLEAR                              (~AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE0_1_MASK)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE0_1_RESET                              0x1

/* Field POR_VBG_EN_EXT_SW definitions */
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_EXT_SW_POS                           6
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_EXT_SW_WIDTH                         1
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_EXT_SW_MASK                          (0x1 << AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_EXT_SW_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_EXT_SW_SET(x)                        (((x) & 0x1 ) << AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_EXT_SW_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_EXT_SW_CLEAR                         (~AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_EXT_SW_MASK)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_EXT_SW_RESET                         0x1

/* Field POR_VBG_EN definitions */
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_POS                                  7
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_WIDTH                                1
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_MASK                                 (0x1 << AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_CLEAR                                (~AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_MASK)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_VBG_EN_RESET                                0x1

/* Field POR_SPARE1_0 definitions */
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE1_0_POS                                8
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE1_0_WIDTH                              2
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE1_0_MASK                               (0x3 << AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE1_0_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE1_0_SET(x)                             (((x) & 0x3 ) << AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE1_0_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE1_0_CLEAR                              (~AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE1_0_MASK)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE1_0_RESET                              0x0

/* Field POR_CLR_PMU_EN definitions */
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_CLR_PMU_EN_POS                              10
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_CLR_PMU_EN_WIDTH                            1
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_CLR_PMU_EN_MASK                             (0x1 << AON_MAIN_AON_MAIN_POR_CNTL__POR_CLR_PMU_EN_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_CLR_PMU_EN_SET(x)                           (((x) & 0x1 ) << AON_MAIN_AON_MAIN_POR_CNTL__POR_CLR_PMU_EN_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_CLR_PMU_EN_CLEAR                            (~AON_MAIN_AON_MAIN_POR_CNTL__POR_CLR_PMU_EN_MASK)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_CLR_PMU_EN_RESET                            0x0

/* Field POR_SPARE2_0 definitions */
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE2_0_POS                                11
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE2_0_WIDTH                              1
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE2_0_MASK                               (0x1 << AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE2_0_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE2_0_SET(x)                             (((x) & 0x1 ) << AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE2_0_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE2_0_CLEAR                              (~AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE2_0_MASK)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE2_0_RESET                              0x0

/* Field PVT_MUX_SEL definitions */
#define AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_SEL_POS                                 12
#define AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_SEL_WIDTH                               3
#define AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_SEL_MASK                                (0x7 << AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_SEL_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_SEL_SET(x)                              (((x) & 0x7 ) << AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_SEL_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_SEL_CLEAR                               (~AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_SEL_MASK)
#define AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_SEL_RESET                               0x0

/* Field PVT_MUX_EN definitions */
#define AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_EN_POS                                  15
#define AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_EN_WIDTH                                1
#define AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_EN_MASK                                 (0x1 << AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_EN_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_EN_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_EN_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_EN_CLEAR                                (~AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_EN_MASK)
#define AON_MAIN_AON_MAIN_POR_CNTL__PVT_MUX_EN_RESET                                0x0

/* Field FORCE_OTP_SHUT definitions */
#define AON_MAIN_AON_MAIN_POR_CNTL__FORCE_OTP_SHUT_POS                              16
#define AON_MAIN_AON_MAIN_POR_CNTL__FORCE_OTP_SHUT_WIDTH                            1
#define AON_MAIN_AON_MAIN_POR_CNTL__FORCE_OTP_SHUT_MASK                             (0x1 << AON_MAIN_AON_MAIN_POR_CNTL__FORCE_OTP_SHUT_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__FORCE_OTP_SHUT_SET(x)                           (((x) & 0x1 ) << AON_MAIN_AON_MAIN_POR_CNTL__FORCE_OTP_SHUT_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__FORCE_OTP_SHUT_CLEAR                            (~AON_MAIN_AON_MAIN_POR_CNTL__FORCE_OTP_SHUT_MASK)
#define AON_MAIN_AON_MAIN_POR_CNTL__FORCE_OTP_SHUT_RESET                            0x0

/* Field POR_SPARE3_0 definitions */
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE3_0_POS                                17
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE3_0_WIDTH                              15
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE3_0_MASK                               (0x7fff << AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE3_0_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE3_0_SET(x)                             (((x) & 0x7fff ) << AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE3_0_POS)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE3_0_CLEAR                              (~AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE3_0_MASK)
#define AON_MAIN_AON_MAIN_POR_CNTL__POR_SPARE3_0_RESET                              0x0


/* Register AON_MAIN_CALIBRATION*/
#define AON_MAIN_AON_MAIN_CALIBRATION_OFFSET                                        0x9C
#define AON_MAIN_AON_MAIN_CALIBRATION_SIZE                                          32
#define AON_MAIN_AON_MAIN_CALIBRATION_RESET                                         0x0

/* Fields for register AON_MAIN_CALIBRATION */

/* Field I2C_CLIBRATION definitions */
#define AON_MAIN_AON_MAIN_CALIBRATION__I2C_CLIBRATION_POS                           0
#define AON_MAIN_AON_MAIN_CALIBRATION__I2C_CLIBRATION_WIDTH                         4
#define AON_MAIN_AON_MAIN_CALIBRATION__I2C_CLIBRATION_MASK                          (0xf << AON_MAIN_AON_MAIN_CALIBRATION__I2C_CLIBRATION_POS)
#define AON_MAIN_AON_MAIN_CALIBRATION__I2C_CLIBRATION_SET(x)                        (((x) & 0xf ) << AON_MAIN_AON_MAIN_CALIBRATION__I2C_CLIBRATION_POS)
#define AON_MAIN_AON_MAIN_CALIBRATION__I2C_CLIBRATION_CLEAR                         (~AON_MAIN_AON_MAIN_CALIBRATION__I2C_CLIBRATION_MASK)
#define AON_MAIN_AON_MAIN_CALIBRATION__I2C_CLIBRATION_RESET                         0x0

/* Field BG_CALIBRATION definitions */
#define AON_MAIN_AON_MAIN_CALIBRATION__BG_CALIBRATION_POS                           4
#define AON_MAIN_AON_MAIN_CALIBRATION__BG_CALIBRATION_WIDTH                         4
#define AON_MAIN_AON_MAIN_CALIBRATION__BG_CALIBRATION_MASK                          (0xf << AON_MAIN_AON_MAIN_CALIBRATION__BG_CALIBRATION_POS)
#define AON_MAIN_AON_MAIN_CALIBRATION__BG_CALIBRATION_SET(x)                        (((x) & 0xf ) << AON_MAIN_AON_MAIN_CALIBRATION__BG_CALIBRATION_POS)
#define AON_MAIN_AON_MAIN_CALIBRATION__BG_CALIBRATION_CLEAR                         (~AON_MAIN_AON_MAIN_CALIBRATION__BG_CALIBRATION_MASK)
#define AON_MAIN_AON_MAIN_CALIBRATION__BG_CALIBRATION_RESET                         0x0


/* Register AON_MAIN_SYSPLL0_CTRLA*/
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA_OFFSET                                      0xA0
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA_SIZE                                        32
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA_RESET                                       0x1902f00

/* Fields for register AON_MAIN_SYSPLL0_CTRLA */

/* Field RESET definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__RESET_POS                                  0
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__RESET_WIDTH                                1
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__RESET_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__RESET_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__RESET_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__RESET_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__RESET_CLEAR                                (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__RESET_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__RESET_RESET                                0x0

/* Field BYPASS definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_POS                                 1
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_WIDTH                               4
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_MASK                                (0xf << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_SET(x)                              (((x) & 0xf ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_CLEAR                               (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__BYPASS_RESET                               0x0

/* Field DACPD definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DACPD_POS                                  5
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DACPD_WIDTH                                1
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DACPD_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DACPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DACPD_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DACPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DACPD_CLEAR                                (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DACPD_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DACPD_RESET                                0x0

/* Field DSMPD definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DSMPD_POS                                  6
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DSMPD_WIDTH                                1
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DSMPD_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DSMPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DSMPD_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DSMPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DSMPD_CLEAR                                (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DSMPD_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__DSMPD_RESET                                0x0

/* Field FOUTPOSTDIVPD definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTPOSTDIVPD_POS                          7
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTPOSTDIVPD_WIDTH                        4
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTPOSTDIVPD_MASK                         (0xf << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTPOSTDIVPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTPOSTDIVPD_SET(x)                       (((x) & 0xf ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTPOSTDIVPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTPOSTDIVPD_CLEAR                        (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTPOSTDIVPD_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTPOSTDIVPD_RESET                        0xE

/* Field FOUTVCOPD definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTVCOPD_POS                              11
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTVCOPD_WIDTH                            1
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTVCOPD_MASK                             (0x1 << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTVCOPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTVCOPD_SET(x)                           (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTVCOPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTVCOPD_CLEAR                            (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTVCOPD_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FOUTVCOPD_RESET                            0x1

/* Field REFDIV definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__REFDIV_POS                                 12
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__REFDIV_WIDTH                               6
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__REFDIV_MASK                                (0x3f << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__REFDIV_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__REFDIV_SET(x)                              (((x) & 0x3f ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__REFDIV_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__REFDIV_CLEAR                               (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__REFDIV_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__REFDIV_RESET                               0x2

/* Field FBDIV definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FBDIV_POS                                  18
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FBDIV_WIDTH                                12
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FBDIV_MASK                                 (0xfff << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FBDIV_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FBDIV_SET(x)                               (((x) & 0xfff ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FBDIV_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FBDIV_CLEAR                                (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FBDIV_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLA__FBDIV_RESET                                0x64


/* Register AON_MAIN_SYSPLL0_CTRLD*/
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLD_OFFSET                                      0xA4
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLD_SIZE                                        32
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLD_RESET                                       0x0

/* Fields for register AON_MAIN_SYSPLL0_CTRLD */

/* Field FRAC definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLD__FRAC_POS                                   0
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLD__FRAC_WIDTH                                 24
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLD__FRAC_MASK                                  (0xffffff << AON_MAIN_AON_MAIN_SYSPLL0_CTRLD__FRAC_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLD__FRAC_SET(x)                                (((x) & 0xffffff ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLD__FRAC_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLD__FRAC_CLEAR                                 (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLD__FRAC_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLD__FRAC_RESET                                 0x0


/* Register AON_MAIN_SYSPLL0_CTRLE*/
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE_OFFSET                                      0xA8
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE_SIZE                                        32
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE_RESET                                       0x432

/* Fields for register AON_MAIN_SYSPLL0_CTRLE */

/* Field POSTDIV0 definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV0_POS                               0
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV0_WIDTH                             4
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV0_MASK                              (0xf << AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV0_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV0_SET(x)                            (((x) & 0xf ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV0_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV0_CLEAR                             (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV0_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV0_RESET                             0x2

/* Field POSTDIV1 definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV1_POS                               4
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV1_WIDTH                             4
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV1_MASK                              (0xf << AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV1_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV1_SET(x)                            (((x) & 0xf ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV1_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV1_CLEAR                             (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV1_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV1_RESET                             0x3

/* Field POSTDIV2 definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV2_POS                               8
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV2_WIDTH                             4
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV2_MASK                              (0xf << AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV2_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV2_SET(x)                            (((x) & 0xf ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV2_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV2_CLEAR                             (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV2_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV2_RESET                             0x4

/* Field POSTDIV3 definitions */
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV3_POS                               12
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV3_WIDTH                             4
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV3_MASK                              (0xf << AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV3_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV3_SET(x)                            (((x) & 0xf ) << AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV3_POS)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV3_CLEAR                             (~AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV3_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL0_CTRLE__POSTDIV3_RESET                             0x0


/* Register AON_MAIN_SYSPLL1_CTRLA*/
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA_OFFSET                                      0xAC
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA_SIZE                                        32
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA_RESET                                       0x1902f00

/* Fields for register AON_MAIN_SYSPLL1_CTRLA */

/* Field RESET definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__RESET_POS                                  0
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__RESET_WIDTH                                1
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__RESET_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__RESET_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__RESET_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__RESET_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__RESET_CLEAR                                (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__RESET_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__RESET_RESET                                0x0

/* Field BYPASS definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__BYPASS_POS                                 1
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__BYPASS_WIDTH                               4
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__BYPASS_MASK                                (0xf << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__BYPASS_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__BYPASS_SET(x)                              (((x) & 0xf ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__BYPASS_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__BYPASS_CLEAR                               (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__BYPASS_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__BYPASS_RESET                               0x0

/* Field DACPD definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DACPD_POS                                  5
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DACPD_WIDTH                                1
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DACPD_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DACPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DACPD_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DACPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DACPD_CLEAR                                (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DACPD_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DACPD_RESET                                0x0

/* Field DSMPD definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DSMPD_POS                                  6
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DSMPD_WIDTH                                1
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DSMPD_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DSMPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DSMPD_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DSMPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DSMPD_CLEAR                                (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DSMPD_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__DSMPD_RESET                                0x0

/* Field FOUTPOSTDIVPD definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTPOSTDIVPD_POS                          7
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTPOSTDIVPD_WIDTH                        4
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTPOSTDIVPD_MASK                         (0xf << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTPOSTDIVPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTPOSTDIVPD_SET(x)                       (((x) & 0xf ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTPOSTDIVPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTPOSTDIVPD_CLEAR                        (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTPOSTDIVPD_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTPOSTDIVPD_RESET                        0xE

/* Field FOUTVCOPD definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTVCOPD_POS                              11
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTVCOPD_WIDTH                            1
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTVCOPD_MASK                             (0x1 << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTVCOPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTVCOPD_SET(x)                           (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTVCOPD_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTVCOPD_CLEAR                            (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTVCOPD_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FOUTVCOPD_RESET                            0x1

/* Field REFDIV definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__REFDIV_POS                                 12
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__REFDIV_WIDTH                               6
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__REFDIV_MASK                                (0x3f << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__REFDIV_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__REFDIV_SET(x)                              (((x) & 0x3f ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__REFDIV_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__REFDIV_CLEAR                               (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__REFDIV_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__REFDIV_RESET                               0x2

/* Field FBDIV definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FBDIV_POS                                  18
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FBDIV_WIDTH                                12
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FBDIV_MASK                                 (0xfff << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FBDIV_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FBDIV_SET(x)                               (((x) & 0xfff ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FBDIV_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FBDIV_CLEAR                                (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FBDIV_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLA__FBDIV_RESET                                0x64


/* Register AON_MAIN_SYSPLL1_CTRLD*/
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLD_OFFSET                                      0xB0
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLD_SIZE                                        32
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLD_RESET                                       0x0

/* Fields for register AON_MAIN_SYSPLL1_CTRLD */

/* Field FRAC definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLD__FRAC_POS                                   0
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLD__FRAC_WIDTH                                 24
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLD__FRAC_MASK                                  (0xffffff << AON_MAIN_AON_MAIN_SYSPLL1_CTRLD__FRAC_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLD__FRAC_SET(x)                                (((x) & 0xffffff ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLD__FRAC_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLD__FRAC_CLEAR                                 (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLD__FRAC_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLD__FRAC_RESET                                 0x0


/* Register AON_MAIN_SYSPLL1_CTRLE*/
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE_OFFSET                                      0xB4
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE_SIZE                                        32
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE_RESET                                       0x432

/* Fields for register AON_MAIN_SYSPLL1_CTRLE */

/* Field POSTDIV0 definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV0_POS                               0
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV0_WIDTH                             4
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV0_MASK                              (0xf << AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV0_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV0_SET(x)                            (((x) & 0xf ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV0_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV0_CLEAR                             (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV0_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV0_RESET                             0x2

/* Field POSTDIV1 definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV1_POS                               4
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV1_WIDTH                             4
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV1_MASK                              (0xf << AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV1_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV1_SET(x)                            (((x) & 0xf ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV1_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV1_CLEAR                             (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV1_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV1_RESET                             0x3

/* Field POSTDIV2 definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV2_POS                               8
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV2_WIDTH                             4
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV2_MASK                              (0xf << AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV2_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV2_SET(x)                            (((x) & 0xf ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV2_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV2_CLEAR                             (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV2_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV2_RESET                             0x4

/* Field POSTDIV3 definitions */
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV3_POS                               12
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV3_WIDTH                             4
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV3_MASK                              (0xf << AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV3_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV3_SET(x)                            (((x) & 0xf ) << AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV3_POS)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV3_CLEAR                             (~AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV3_MASK)
#define AON_MAIN_AON_MAIN_SYSPLL1_CTRLE__POSTDIV3_RESET                             0x0


/* Register AON_MAIN_AON_PINMUX_CNTL_BUS*/
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_OFFSET                                0xC0
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_SIZE                                  32
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS_RESET                                 0x0

/* Fields for register AON_MAIN_AON_PINMUX_CNTL_BUS */

/* Field I2C_PMU_SCL definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SCL_POS                      0
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SCL_WIDTH                    3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SCL_MASK                     (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SCL_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SCL_SET(x)                   (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SCL_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SCL_CLEAR                    (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SCL_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SCL_RESET                    0x0

/* Field I2C_PMU_SDA definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SDA_POS                      3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SDA_WIDTH                    3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SDA_MASK                     (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SDA_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SDA_SET(x)                   (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SDA_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SDA_CLEAR                    (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SDA_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__I2C_PMU_SDA_RESET                    0x0

/* Field SPI_SLV_MISO definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MISO_POS                     6
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MISO_WIDTH                   3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MISO_MASK                    (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MISO_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MISO_SET(x)                  (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MISO_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MISO_CLEAR                   (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MISO_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MISO_RESET                   0x0

/* Field SPI_SLV_CS definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CS_POS                       9
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CS_WIDTH                     3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CS_MASK                      (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CS_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CS_SET(x)                    (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CS_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CS_CLEAR                     (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CS_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CS_RESET                     0x0

/* Field SPI_SLV_MOSI definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MOSI_POS                     12
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MOSI_WIDTH                   3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MOSI_MASK                    (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MOSI_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MOSI_SET(x)                  (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MOSI_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MOSI_CLEAR                   (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MOSI_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_MOSI_RESET                   0x0

/* Field SPI_SLV_CLK definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CLK_POS                      15
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CLK_WIDTH                    3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CLK_MASK                     (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CLK_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CLK_SET(x)                   (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CLK_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CLK_CLEAR                    (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CLK_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__SPI_SLV_CLK_RESET                    0x0

/* Field RESET_N definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__RESET_N_POS                          18
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__RESET_N_WIDTH                        3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__RESET_N_MASK                         (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__RESET_N_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__RESET_N_SET(x)                       (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__RESET_N_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__RESET_N_CLEAR                        (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__RESET_N_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__RESET_N_RESET                        0x0

/* Field CIU_VSYNC definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__CIU_VSYNC_POS                        21
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__CIU_VSYNC_WIDTH                      3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__CIU_VSYNC_MASK                       (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__CIU_VSYNC_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__CIU_VSYNC_SET(x)                     (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__CIU_VSYNC_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__CIU_VSYNC_CLEAR                      (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__CIU_VSYNC_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__CIU_VSYNC_RESET                      0x0

/* Field GPIO9 definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO9_POS                            24
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO9_WIDTH                          3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO9_MASK                           (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO9_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO9_SET(x)                         (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO9_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO9_CLEAR                          (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO9_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO9_RESET                          0x0

/* Field GPIO8 definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO8_POS                            27
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO8_WIDTH                          3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO8_MASK                           (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO8_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO8_SET(x)                         (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO8_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO8_CLEAR                          (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO8_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS__GPIO8_RESET                          0x0


/* Register AON_MAIN_AON_PINMUX_CNTL_BUS1*/
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1_OFFSET                               0xC4
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1_SIZE                                 32
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1_RESET                                0x0

/* Fields for register AON_MAIN_AON_PINMUX_CNTL_BUS1 */

/* Field GPIO5 definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__GPIO5_POS                           0
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__GPIO5_WIDTH                         3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__GPIO5_MASK                          (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__GPIO5_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__GPIO5_SET(x)                        (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__GPIO5_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__GPIO5_CLEAR                         (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__GPIO5_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__GPIO5_RESET                         0x0

/* Field CIU_D3 definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CIU_D3_POS                          3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CIU_D3_WIDTH                        3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CIU_D3_MASK                         (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CIU_D3_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CIU_D3_SET(x)                       (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CIU_D3_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CIU_D3_CLEAR                        (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CIU_D3_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CIU_D3_RESET                        0x0

/* Field CLK32K_IN definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLK32K_IN_POS                       6
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLK32K_IN_WIDTH                     3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLK32K_IN_MASK                      (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLK32K_IN_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLK32K_IN_SET(x)                    (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLK32K_IN_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLK32K_IN_CLEAR                     (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLK32K_IN_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLK32K_IN_RESET                     0x0

/* Field CLKOUT0 definitions */
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLKOUT0_POS                         9
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLKOUT0_WIDTH                       3
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLKOUT0_MASK                        (0x7 << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLKOUT0_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLKOUT0_SET(x)                      (((x) & 0x7 ) << AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLKOUT0_POS)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLKOUT0_CLEAR                       (~AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLKOUT0_MASK)
#define AON_MAIN_AON_MAIN_AON_PINMUX_CNTL_BUS1__CLKOUT0_RESET                       0x0


/* Register AON_MAIN_I2C_PMU_SCLCNTL*/
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL_OFFSET                                    0xC8
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL_SIZE                                      32
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL_RESET                                     0x38

/* Fields for register AON_MAIN_I2C_PMU_SCLCNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS0_POS                                  0
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS0_WIDTH                                1
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS0_MASK                                 (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS0_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS0_CLEAR                                (~AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS0_RESET                                0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS1_POS                                  1
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS1_WIDTH                                1
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS1_MASK                                 (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS1_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS1_CLEAR                                (~AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__DS1_RESET                                0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__HE_POS                                   2
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__HE_WIDTH                                 1
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__HE_MASK                                  (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__HE_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__HE_CLEAR                                 (~AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__HE_RESET                                 0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__IE_POS                                   3
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__IE_WIDTH                                 1
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__IE_MASK                                  (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__IE_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__IE_CLEAR                                 (~AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__IE_RESET                                 0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PE_POS                                   4
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PE_WIDTH                                 1
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PE_MASK                                  (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PE_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PE_CLEAR                                 (~AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PE_RESET                                 0x1

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PS_POS                                   5
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PS_WIDTH                                 1
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PS_MASK                                  (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PS_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PS_CLEAR                                 (~AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__PS_RESET                                 0x1

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__SL_POS                                   6
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__SL_WIDTH                                 1
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__SL_MASK                                  (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__SL_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__SL_CLEAR                                 (~AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__SL_RESET                                 0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST0_POS                                  7
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST0_WIDTH                                1
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST0_MASK                                 (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST0_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST0_CLEAR                                (~AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST0_RESET                                0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST1_POS                                  8
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST1_WIDTH                                1
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST1_MASK                                 (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST1_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST1_CLEAR                                (~AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SCLCNTL__ST1_RESET                                0x0


/* Register AON_MAIN_I2C_PMU_SDACNTL*/
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL_OFFSET                                    0xCC
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL_SIZE                                      32
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL_RESET                                     0x38

/* Fields for register AON_MAIN_I2C_PMU_SDACNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS0_POS                                  0
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS0_WIDTH                                1
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS0_MASK                                 (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS0_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS0_CLEAR                                (~AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS0_RESET                                0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS1_POS                                  1
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS1_WIDTH                                1
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS1_MASK                                 (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS1_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS1_CLEAR                                (~AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__DS1_RESET                                0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__HE_POS                                   2
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__HE_WIDTH                                 1
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__HE_MASK                                  (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__HE_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__HE_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__HE_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__HE_CLEAR                                 (~AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__HE_RESET                                 0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__IE_POS                                   3
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__IE_WIDTH                                 1
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__IE_MASK                                  (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__IE_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__IE_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__IE_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__IE_CLEAR                                 (~AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__IE_RESET                                 0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PE_POS                                   4
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PE_WIDTH                                 1
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PE_MASK                                  (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PE_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PE_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PE_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PE_CLEAR                                 (~AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PE_RESET                                 0x1

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PS_POS                                   5
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PS_WIDTH                                 1
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PS_MASK                                  (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PS_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PS_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PS_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PS_CLEAR                                 (~AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__PS_RESET                                 0x1

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__SL_POS                                   6
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__SL_WIDTH                                 1
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__SL_MASK                                  (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__SL_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__SL_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__SL_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__SL_CLEAR                                 (~AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__SL_RESET                                 0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST0_POS                                  7
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST0_WIDTH                                1
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST0_MASK                                 (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST0_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST0_CLEAR                                (~AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST0_RESET                                0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST1_POS                                  8
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST1_WIDTH                                1
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST1_MASK                                 (0x1 << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST1_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST1_CLEAR                                (~AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_I2C_PMU_SDACNTL__ST1_RESET                                0x0


/* Register AON_MAIN_SPI_SLV_MISOCNTL*/
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL_OFFSET                                   0xD0
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL_SIZE                                     32
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL_RESET                                    0x38

/* Fields for register AON_MAIN_SPI_SLV_MISOCNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS0_POS                                 0
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS0_WIDTH                               1
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS0_MASK                                (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS0_SET(x)                              (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS0_CLEAR                               (~AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS0_RESET                               0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS1_POS                                 1
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS1_WIDTH                               1
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS1_MASK                                (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS1_SET(x)                              (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS1_CLEAR                               (~AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__DS1_RESET                               0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__HE_POS                                  2
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__HE_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__HE_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__HE_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__HE_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__HE_RESET                                0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__IE_POS                                  3
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__IE_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__IE_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__IE_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__IE_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__IE_RESET                                0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PE_POS                                  4
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PE_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PE_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PE_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PE_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PE_RESET                                0x1

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PS_POS                                  5
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PS_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PS_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PS_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PS_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__PS_RESET                                0x1

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__SL_POS                                  6
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__SL_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__SL_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__SL_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__SL_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__SL_RESET                                0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST0_POS                                 7
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST0_WIDTH                               1
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST0_MASK                                (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST0_SET(x)                              (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST0_CLEAR                               (~AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST0_RESET                               0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST1_POS                                 8
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST1_WIDTH                               1
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST1_MASK                                (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST1_SET(x)                              (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST1_CLEAR                               (~AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MISOCNTL__ST1_RESET                               0x0


/* Register AON_MAIN_SPI_SLV_CSCNTL*/
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL_OFFSET                                     0xD4
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL_SIZE                                       32
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL_RESET                                      0x38

/* Fields for register AON_MAIN_SPI_SLV_CSCNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS0_POS                                   0
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS0_WIDTH                                 1
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS0_MASK                                  (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS0_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS0_CLEAR                                 (~AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS0_RESET                                 0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS1_POS                                   1
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS1_WIDTH                                 1
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS1_MASK                                  (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS1_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS1_CLEAR                                 (~AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__DS1_RESET                                 0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__HE_POS                                    2
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__HE_WIDTH                                  1
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__HE_MASK                                   (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__HE_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__HE_CLEAR                                  (~AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__HE_RESET                                  0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__IE_POS                                    3
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__IE_WIDTH                                  1
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__IE_MASK                                   (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__IE_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__IE_CLEAR                                  (~AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__IE_RESET                                  0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PE_POS                                    4
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PE_WIDTH                                  1
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PE_MASK                                   (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PE_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PE_CLEAR                                  (~AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PE_RESET                                  0x1

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PS_POS                                    5
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PS_WIDTH                                  1
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PS_MASK                                   (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PS_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PS_CLEAR                                  (~AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__PS_RESET                                  0x1

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__SL_POS                                    6
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__SL_WIDTH                                  1
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__SL_MASK                                   (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__SL_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__SL_CLEAR                                  (~AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__SL_RESET                                  0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST0_POS                                   7
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST0_WIDTH                                 1
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST0_MASK                                  (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST0_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST0_CLEAR                                 (~AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST0_RESET                                 0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST1_POS                                   8
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST1_WIDTH                                 1
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST1_MASK                                  (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST1_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST1_CLEAR                                 (~AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CSCNTL__ST1_RESET                                 0x0


/* Register AON_MAIN_SPI_SLV_MOSICNTL*/
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL_OFFSET                                   0xD8
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL_SIZE                                     32
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL_RESET                                    0x8

/* Fields for register AON_MAIN_SPI_SLV_MOSICNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS0_POS                                 0
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS0_WIDTH                               1
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS0_MASK                                (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS0_SET(x)                              (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS0_CLEAR                               (~AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS0_RESET                               0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS1_POS                                 1
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS1_WIDTH                               1
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS1_MASK                                (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS1_SET(x)                              (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS1_CLEAR                               (~AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__DS1_RESET                               0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__HE_POS                                  2
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__HE_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__HE_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__HE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__HE_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__HE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__HE_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__HE_RESET                                0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__IE_POS                                  3
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__IE_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__IE_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__IE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__IE_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__IE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__IE_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__IE_RESET                                0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PE_POS                                  4
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PE_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PE_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PE_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PE_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PE_RESET                                0x0

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PS_POS                                  5
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PS_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PS_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PS_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PS_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PS_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PS_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__PS_RESET                                0x0

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__SL_POS                                  6
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__SL_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__SL_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__SL_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__SL_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__SL_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__SL_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__SL_RESET                                0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST0_POS                                 7
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST0_WIDTH                               1
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST0_MASK                                (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST0_SET(x)                              (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST0_CLEAR                               (~AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST0_RESET                               0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST1_POS                                 8
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST1_WIDTH                               1
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST1_MASK                                (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST1_SET(x)                              (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST1_CLEAR                               (~AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_MOSICNTL__ST1_RESET                               0x0


/* Register AON_MAIN_SPI_SLV_CLKCNTL*/
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL_OFFSET                                    0xDC
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL_SIZE                                      32
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL_RESET                                     0x38

/* Fields for register AON_MAIN_SPI_SLV_CLKCNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS0_POS                                  0
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS0_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS0_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS0_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS0_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS0_RESET                                0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS1_POS                                  1
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS1_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS1_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS1_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS1_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__DS1_RESET                                0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__HE_POS                                   2
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__HE_WIDTH                                 1
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__HE_MASK                                  (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__HE_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__HE_CLEAR                                 (~AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__HE_RESET                                 0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__IE_POS                                   3
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__IE_WIDTH                                 1
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__IE_MASK                                  (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__IE_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__IE_CLEAR                                 (~AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__IE_RESET                                 0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PE_POS                                   4
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PE_WIDTH                                 1
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PE_MASK                                  (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PE_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PE_CLEAR                                 (~AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PE_RESET                                 0x1

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PS_POS                                   5
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PS_WIDTH                                 1
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PS_MASK                                  (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PS_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PS_CLEAR                                 (~AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__PS_RESET                                 0x1

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__SL_POS                                   6
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__SL_WIDTH                                 1
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__SL_MASK                                  (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__SL_SET(x)                                (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__SL_CLEAR                                 (~AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__SL_RESET                                 0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST0_POS                                  7
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST0_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST0_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST0_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST0_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST0_RESET                                0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST1_POS                                  8
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST1_WIDTH                                1
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST1_MASK                                 (0x1 << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST1_SET(x)                               (((x) & 0x1 ) << AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST1_CLEAR                                (~AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_SPI_SLV_CLKCNTL__ST1_RESET                                0x0


/* Register AON_MAIN_RESET_NCNTL*/
#define AON_MAIN_AON_MAIN_RESET_NCNTL_OFFSET                                        0xE0
#define AON_MAIN_AON_MAIN_RESET_NCNTL_SIZE                                          32
#define AON_MAIN_AON_MAIN_RESET_NCNTL_RESET                                         0x38

/* Fields for register AON_MAIN_RESET_NCNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_RESET_NCNTL__DS0_POS                                      0
#define AON_MAIN_AON_MAIN_RESET_NCNTL__DS0_WIDTH                                    1
#define AON_MAIN_AON_MAIN_RESET_NCNTL__DS0_MASK                                     (0x1 << AON_MAIN_AON_MAIN_RESET_NCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__DS0_SET(x)                                   (((x) & 0x1 ) << AON_MAIN_AON_MAIN_RESET_NCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__DS0_CLEAR                                    (~AON_MAIN_AON_MAIN_RESET_NCNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__DS0_RESET                                    0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_RESET_NCNTL__DS1_POS                                      1
#define AON_MAIN_AON_MAIN_RESET_NCNTL__DS1_WIDTH                                    1
#define AON_MAIN_AON_MAIN_RESET_NCNTL__DS1_MASK                                     (0x1 << AON_MAIN_AON_MAIN_RESET_NCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__DS1_SET(x)                                   (((x) & 0x1 ) << AON_MAIN_AON_MAIN_RESET_NCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__DS1_CLEAR                                    (~AON_MAIN_AON_MAIN_RESET_NCNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__DS1_RESET                                    0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_RESET_NCNTL__HE_POS                                       2
#define AON_MAIN_AON_MAIN_RESET_NCNTL__HE_WIDTH                                     1
#define AON_MAIN_AON_MAIN_RESET_NCNTL__HE_MASK                                      (0x1 << AON_MAIN_AON_MAIN_RESET_NCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__HE_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_RESET_NCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__HE_CLEAR                                     (~AON_MAIN_AON_MAIN_RESET_NCNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__HE_RESET                                     0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_RESET_NCNTL__IE_POS                                       3
#define AON_MAIN_AON_MAIN_RESET_NCNTL__IE_WIDTH                                     1
#define AON_MAIN_AON_MAIN_RESET_NCNTL__IE_MASK                                      (0x1 << AON_MAIN_AON_MAIN_RESET_NCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__IE_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_RESET_NCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__IE_CLEAR                                     (~AON_MAIN_AON_MAIN_RESET_NCNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__IE_RESET                                     0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_RESET_NCNTL__PE_POS                                       4
#define AON_MAIN_AON_MAIN_RESET_NCNTL__PE_WIDTH                                     1
#define AON_MAIN_AON_MAIN_RESET_NCNTL__PE_MASK                                      (0x1 << AON_MAIN_AON_MAIN_RESET_NCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__PE_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_RESET_NCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__PE_CLEAR                                     (~AON_MAIN_AON_MAIN_RESET_NCNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__PE_RESET                                     0x1

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_RESET_NCNTL__PS_POS                                       5
#define AON_MAIN_AON_MAIN_RESET_NCNTL__PS_WIDTH                                     1
#define AON_MAIN_AON_MAIN_RESET_NCNTL__PS_MASK                                      (0x1 << AON_MAIN_AON_MAIN_RESET_NCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__PS_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_RESET_NCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__PS_CLEAR                                     (~AON_MAIN_AON_MAIN_RESET_NCNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__PS_RESET                                     0x1

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_RESET_NCNTL__SL_POS                                       6
#define AON_MAIN_AON_MAIN_RESET_NCNTL__SL_WIDTH                                     1
#define AON_MAIN_AON_MAIN_RESET_NCNTL__SL_MASK                                      (0x1 << AON_MAIN_AON_MAIN_RESET_NCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__SL_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_RESET_NCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__SL_CLEAR                                     (~AON_MAIN_AON_MAIN_RESET_NCNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__SL_RESET                                     0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_RESET_NCNTL__ST0_POS                                      7
#define AON_MAIN_AON_MAIN_RESET_NCNTL__ST0_WIDTH                                    1
#define AON_MAIN_AON_MAIN_RESET_NCNTL__ST0_MASK                                     (0x1 << AON_MAIN_AON_MAIN_RESET_NCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__ST0_SET(x)                                   (((x) & 0x1 ) << AON_MAIN_AON_MAIN_RESET_NCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__ST0_CLEAR                                    (~AON_MAIN_AON_MAIN_RESET_NCNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__ST0_RESET                                    0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_RESET_NCNTL__ST1_POS                                      8
#define AON_MAIN_AON_MAIN_RESET_NCNTL__ST1_WIDTH                                    1
#define AON_MAIN_AON_MAIN_RESET_NCNTL__ST1_MASK                                     (0x1 << AON_MAIN_AON_MAIN_RESET_NCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__ST1_SET(x)                                   (((x) & 0x1 ) << AON_MAIN_AON_MAIN_RESET_NCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__ST1_CLEAR                                    (~AON_MAIN_AON_MAIN_RESET_NCNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_RESET_NCNTL__ST1_RESET                                    0x0


/* Register AON_MAIN_CIU_VSYNCCNTL*/
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL_OFFSET                                      0xE4
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL_SIZE                                        32
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL_RESET                                       0x8

/* Fields for register AON_MAIN_CIU_VSYNCCNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS0_POS                                    0
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS0_WIDTH                                  1
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS0_MASK                                   (0x1 << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS0_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS0_CLEAR                                  (~AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS0_RESET                                  0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS1_POS                                    1
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS1_WIDTH                                  1
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS1_MASK                                   (0x1 << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS1_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS1_CLEAR                                  (~AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__DS1_RESET                                  0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__HE_POS                                     2
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__HE_WIDTH                                   1
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__HE_MASK                                    (0x1 << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__HE_SET(x)                                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__HE_CLEAR                                   (~AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__HE_RESET                                   0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__IE_POS                                     3
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__IE_WIDTH                                   1
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__IE_MASK                                    (0x1 << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__IE_SET(x)                                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__IE_CLEAR                                   (~AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__IE_RESET                                   0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PE_POS                                     4
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PE_WIDTH                                   1
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PE_MASK                                    (0x1 << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PE_SET(x)                                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PE_CLEAR                                   (~AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PE_RESET                                   0x0

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PS_POS                                     5
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PS_WIDTH                                   1
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PS_MASK                                    (0x1 << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PS_SET(x)                                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PS_CLEAR                                   (~AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__PS_RESET                                   0x0

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__SL_POS                                     6
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__SL_WIDTH                                   1
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__SL_MASK                                    (0x1 << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__SL_SET(x)                                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__SL_CLEAR                                   (~AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__SL_RESET                                   0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST0_POS                                    7
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST0_WIDTH                                  1
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST0_MASK                                   (0x1 << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST0_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST0_CLEAR                                  (~AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST0_RESET                                  0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST1_POS                                    8
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST1_WIDTH                                  1
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST1_MASK                                   (0x1 << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST1_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST1_CLEAR                                  (~AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_CIU_VSYNCCNTL__ST1_RESET                                  0x0


/* Register AON_MAIN_GPIO9CNTL*/
#define AON_MAIN_AON_MAIN_GPIO9CNTL_OFFSET                                          0xE8
#define AON_MAIN_AON_MAIN_GPIO9CNTL_SIZE                                            32
#define AON_MAIN_AON_MAIN_GPIO9CNTL_RESET                                           0x8

/* Fields for register AON_MAIN_GPIO9CNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_GPIO9CNTL__DS0_POS                                        0
#define AON_MAIN_AON_MAIN_GPIO9CNTL__DS0_WIDTH                                      1
#define AON_MAIN_AON_MAIN_GPIO9CNTL__DS0_MASK                                       (0x1 << AON_MAIN_AON_MAIN_GPIO9CNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__DS0_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO9CNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__DS0_CLEAR                                      (~AON_MAIN_AON_MAIN_GPIO9CNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__DS0_RESET                                      0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_GPIO9CNTL__DS1_POS                                        1
#define AON_MAIN_AON_MAIN_GPIO9CNTL__DS1_WIDTH                                      1
#define AON_MAIN_AON_MAIN_GPIO9CNTL__DS1_MASK                                       (0x1 << AON_MAIN_AON_MAIN_GPIO9CNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__DS1_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO9CNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__DS1_CLEAR                                      (~AON_MAIN_AON_MAIN_GPIO9CNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__DS1_RESET                                      0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_GPIO9CNTL__HE_POS                                         2
#define AON_MAIN_AON_MAIN_GPIO9CNTL__HE_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO9CNTL__HE_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO9CNTL__HE_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__HE_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO9CNTL__HE_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__HE_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO9CNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__HE_RESET                                       0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_GPIO9CNTL__IE_POS                                         3
#define AON_MAIN_AON_MAIN_GPIO9CNTL__IE_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO9CNTL__IE_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO9CNTL__IE_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__IE_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO9CNTL__IE_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__IE_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO9CNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__IE_RESET                                       0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_GPIO9CNTL__PE_POS                                         4
#define AON_MAIN_AON_MAIN_GPIO9CNTL__PE_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO9CNTL__PE_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO9CNTL__PE_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__PE_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO9CNTL__PE_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__PE_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO9CNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__PE_RESET                                       0x0

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_GPIO9CNTL__PS_POS                                         5
#define AON_MAIN_AON_MAIN_GPIO9CNTL__PS_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO9CNTL__PS_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO9CNTL__PS_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__PS_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO9CNTL__PS_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__PS_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO9CNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__PS_RESET                                       0x0

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_GPIO9CNTL__SL_POS                                         6
#define AON_MAIN_AON_MAIN_GPIO9CNTL__SL_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO9CNTL__SL_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO9CNTL__SL_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__SL_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO9CNTL__SL_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__SL_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO9CNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__SL_RESET                                       0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_GPIO9CNTL__ST0_POS                                        7
#define AON_MAIN_AON_MAIN_GPIO9CNTL__ST0_WIDTH                                      1
#define AON_MAIN_AON_MAIN_GPIO9CNTL__ST0_MASK                                       (0x1 << AON_MAIN_AON_MAIN_GPIO9CNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__ST0_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO9CNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__ST0_CLEAR                                      (~AON_MAIN_AON_MAIN_GPIO9CNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__ST0_RESET                                      0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_GPIO9CNTL__ST1_POS                                        8
#define AON_MAIN_AON_MAIN_GPIO9CNTL__ST1_WIDTH                                      1
#define AON_MAIN_AON_MAIN_GPIO9CNTL__ST1_MASK                                       (0x1 << AON_MAIN_AON_MAIN_GPIO9CNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__ST1_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO9CNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__ST1_CLEAR                                      (~AON_MAIN_AON_MAIN_GPIO9CNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_GPIO9CNTL__ST1_RESET                                      0x0


/* Register AON_MAIN_GPIO8CNTL*/
#define AON_MAIN_AON_MAIN_GPIO8CNTL_OFFSET                                          0xEC
#define AON_MAIN_AON_MAIN_GPIO8CNTL_SIZE                                            32
#define AON_MAIN_AON_MAIN_GPIO8CNTL_RESET                                           0x8

/* Fields for register AON_MAIN_GPIO8CNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_GPIO8CNTL__DS0_POS                                        0
#define AON_MAIN_AON_MAIN_GPIO8CNTL__DS0_WIDTH                                      1
#define AON_MAIN_AON_MAIN_GPIO8CNTL__DS0_MASK                                       (0x1 << AON_MAIN_AON_MAIN_GPIO8CNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__DS0_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO8CNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__DS0_CLEAR                                      (~AON_MAIN_AON_MAIN_GPIO8CNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__DS0_RESET                                      0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_GPIO8CNTL__DS1_POS                                        1
#define AON_MAIN_AON_MAIN_GPIO8CNTL__DS1_WIDTH                                      1
#define AON_MAIN_AON_MAIN_GPIO8CNTL__DS1_MASK                                       (0x1 << AON_MAIN_AON_MAIN_GPIO8CNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__DS1_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO8CNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__DS1_CLEAR                                      (~AON_MAIN_AON_MAIN_GPIO8CNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__DS1_RESET                                      0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_GPIO8CNTL__HE_POS                                         2
#define AON_MAIN_AON_MAIN_GPIO8CNTL__HE_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO8CNTL__HE_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO8CNTL__HE_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__HE_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO8CNTL__HE_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__HE_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO8CNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__HE_RESET                                       0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_GPIO8CNTL__IE_POS                                         3
#define AON_MAIN_AON_MAIN_GPIO8CNTL__IE_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO8CNTL__IE_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO8CNTL__IE_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__IE_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO8CNTL__IE_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__IE_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO8CNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__IE_RESET                                       0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_GPIO8CNTL__PE_POS                                         4
#define AON_MAIN_AON_MAIN_GPIO8CNTL__PE_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO8CNTL__PE_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO8CNTL__PE_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__PE_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO8CNTL__PE_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__PE_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO8CNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__PE_RESET                                       0x0

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_GPIO8CNTL__PS_POS                                         5
#define AON_MAIN_AON_MAIN_GPIO8CNTL__PS_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO8CNTL__PS_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO8CNTL__PS_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__PS_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO8CNTL__PS_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__PS_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO8CNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__PS_RESET                                       0x0

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_GPIO8CNTL__SL_POS                                         6
#define AON_MAIN_AON_MAIN_GPIO8CNTL__SL_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO8CNTL__SL_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO8CNTL__SL_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__SL_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO8CNTL__SL_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__SL_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO8CNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__SL_RESET                                       0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_GPIO8CNTL__ST0_POS                                        7
#define AON_MAIN_AON_MAIN_GPIO8CNTL__ST0_WIDTH                                      1
#define AON_MAIN_AON_MAIN_GPIO8CNTL__ST0_MASK                                       (0x1 << AON_MAIN_AON_MAIN_GPIO8CNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__ST0_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO8CNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__ST0_CLEAR                                      (~AON_MAIN_AON_MAIN_GPIO8CNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__ST0_RESET                                      0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_GPIO8CNTL__ST1_POS                                        8
#define AON_MAIN_AON_MAIN_GPIO8CNTL__ST1_WIDTH                                      1
#define AON_MAIN_AON_MAIN_GPIO8CNTL__ST1_MASK                                       (0x1 << AON_MAIN_AON_MAIN_GPIO8CNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__ST1_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO8CNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__ST1_CLEAR                                      (~AON_MAIN_AON_MAIN_GPIO8CNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_GPIO8CNTL__ST1_RESET                                      0x0


/* Register AON_MAIN_GPIO5CNTL*/
#define AON_MAIN_AON_MAIN_GPIO5CNTL_OFFSET                                          0xF0
#define AON_MAIN_AON_MAIN_GPIO5CNTL_SIZE                                            32
#define AON_MAIN_AON_MAIN_GPIO5CNTL_RESET                                           0x8

/* Fields for register AON_MAIN_GPIO5CNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_GPIO5CNTL__DS0_POS                                        0
#define AON_MAIN_AON_MAIN_GPIO5CNTL__DS0_WIDTH                                      1
#define AON_MAIN_AON_MAIN_GPIO5CNTL__DS0_MASK                                       (0x1 << AON_MAIN_AON_MAIN_GPIO5CNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__DS0_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO5CNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__DS0_CLEAR                                      (~AON_MAIN_AON_MAIN_GPIO5CNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__DS0_RESET                                      0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_GPIO5CNTL__DS1_POS                                        1
#define AON_MAIN_AON_MAIN_GPIO5CNTL__DS1_WIDTH                                      1
#define AON_MAIN_AON_MAIN_GPIO5CNTL__DS1_MASK                                       (0x1 << AON_MAIN_AON_MAIN_GPIO5CNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__DS1_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO5CNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__DS1_CLEAR                                      (~AON_MAIN_AON_MAIN_GPIO5CNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__DS1_RESET                                      0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_GPIO5CNTL__HE_POS                                         2
#define AON_MAIN_AON_MAIN_GPIO5CNTL__HE_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO5CNTL__HE_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO5CNTL__HE_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__HE_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO5CNTL__HE_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__HE_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO5CNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__HE_RESET                                       0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_GPIO5CNTL__IE_POS                                         3
#define AON_MAIN_AON_MAIN_GPIO5CNTL__IE_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO5CNTL__IE_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO5CNTL__IE_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__IE_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO5CNTL__IE_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__IE_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO5CNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__IE_RESET                                       0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_GPIO5CNTL__PE_POS                                         4
#define AON_MAIN_AON_MAIN_GPIO5CNTL__PE_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO5CNTL__PE_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO5CNTL__PE_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__PE_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO5CNTL__PE_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__PE_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO5CNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__PE_RESET                                       0x0

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_GPIO5CNTL__PS_POS                                         5
#define AON_MAIN_AON_MAIN_GPIO5CNTL__PS_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO5CNTL__PS_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO5CNTL__PS_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__PS_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO5CNTL__PS_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__PS_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO5CNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__PS_RESET                                       0x0

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_GPIO5CNTL__SL_POS                                         6
#define AON_MAIN_AON_MAIN_GPIO5CNTL__SL_WIDTH                                       1
#define AON_MAIN_AON_MAIN_GPIO5CNTL__SL_MASK                                        (0x1 << AON_MAIN_AON_MAIN_GPIO5CNTL__SL_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__SL_SET(x)                                      (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO5CNTL__SL_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__SL_CLEAR                                       (~AON_MAIN_AON_MAIN_GPIO5CNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__SL_RESET                                       0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_GPIO5CNTL__ST0_POS                                        7
#define AON_MAIN_AON_MAIN_GPIO5CNTL__ST0_WIDTH                                      1
#define AON_MAIN_AON_MAIN_GPIO5CNTL__ST0_MASK                                       (0x1 << AON_MAIN_AON_MAIN_GPIO5CNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__ST0_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO5CNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__ST0_CLEAR                                      (~AON_MAIN_AON_MAIN_GPIO5CNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__ST0_RESET                                      0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_GPIO5CNTL__ST1_POS                                        8
#define AON_MAIN_AON_MAIN_GPIO5CNTL__ST1_WIDTH                                      1
#define AON_MAIN_AON_MAIN_GPIO5CNTL__ST1_MASK                                       (0x1 << AON_MAIN_AON_MAIN_GPIO5CNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__ST1_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_GPIO5CNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__ST1_CLEAR                                      (~AON_MAIN_AON_MAIN_GPIO5CNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_GPIO5CNTL__ST1_RESET                                      0x0


/* Register AON_MAIN_CIU_D3CNTL*/
#define AON_MAIN_AON_MAIN_CIU_D3CNTL_OFFSET                                         0xF4
#define AON_MAIN_AON_MAIN_CIU_D3CNTL_SIZE                                           32
#define AON_MAIN_AON_MAIN_CIU_D3CNTL_RESET                                          0x8

/* Fields for register AON_MAIN_CIU_D3CNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__DS0_POS                                       0
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__DS0_WIDTH                                     1
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__DS0_MASK                                      (0x1 << AON_MAIN_AON_MAIN_CIU_D3CNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__DS0_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_D3CNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__DS0_CLEAR                                     (~AON_MAIN_AON_MAIN_CIU_D3CNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__DS0_RESET                                     0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__DS1_POS                                       1
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__DS1_WIDTH                                     1
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__DS1_MASK                                      (0x1 << AON_MAIN_AON_MAIN_CIU_D3CNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__DS1_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_D3CNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__DS1_CLEAR                                     (~AON_MAIN_AON_MAIN_CIU_D3CNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__DS1_RESET                                     0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__HE_POS                                        2
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__HE_WIDTH                                      1
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__HE_MASK                                       (0x1 << AON_MAIN_AON_MAIN_CIU_D3CNTL__HE_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__HE_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_D3CNTL__HE_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__HE_CLEAR                                      (~AON_MAIN_AON_MAIN_CIU_D3CNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__HE_RESET                                      0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__IE_POS                                        3
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__IE_WIDTH                                      1
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__IE_MASK                                       (0x1 << AON_MAIN_AON_MAIN_CIU_D3CNTL__IE_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__IE_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_D3CNTL__IE_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__IE_CLEAR                                      (~AON_MAIN_AON_MAIN_CIU_D3CNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__IE_RESET                                      0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__PE_POS                                        4
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__PE_WIDTH                                      1
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__PE_MASK                                       (0x1 << AON_MAIN_AON_MAIN_CIU_D3CNTL__PE_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__PE_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_D3CNTL__PE_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__PE_CLEAR                                      (~AON_MAIN_AON_MAIN_CIU_D3CNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__PE_RESET                                      0x0

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__PS_POS                                        5
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__PS_WIDTH                                      1
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__PS_MASK                                       (0x1 << AON_MAIN_AON_MAIN_CIU_D3CNTL__PS_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__PS_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_D3CNTL__PS_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__PS_CLEAR                                      (~AON_MAIN_AON_MAIN_CIU_D3CNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__PS_RESET                                      0x0

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__SL_POS                                        6
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__SL_WIDTH                                      1
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__SL_MASK                                       (0x1 << AON_MAIN_AON_MAIN_CIU_D3CNTL__SL_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__SL_SET(x)                                     (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_D3CNTL__SL_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__SL_CLEAR                                      (~AON_MAIN_AON_MAIN_CIU_D3CNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__SL_RESET                                      0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__ST0_POS                                       7
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__ST0_WIDTH                                     1
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__ST0_MASK                                      (0x1 << AON_MAIN_AON_MAIN_CIU_D3CNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__ST0_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_D3CNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__ST0_CLEAR                                     (~AON_MAIN_AON_MAIN_CIU_D3CNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__ST0_RESET                                     0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__ST1_POS                                       8
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__ST1_WIDTH                                     1
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__ST1_MASK                                      (0x1 << AON_MAIN_AON_MAIN_CIU_D3CNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__ST1_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CIU_D3CNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__ST1_CLEAR                                     (~AON_MAIN_AON_MAIN_CIU_D3CNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_CIU_D3CNTL__ST1_RESET                                     0x0


/* Register AON_MAIN_CLK32K_INCNTL*/
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL_OFFSET                                      0xF8
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL_SIZE                                        32
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL_RESET                                       0x8

/* Fields for register AON_MAIN_CLK32K_INCNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS0_POS                                    0
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS0_WIDTH                                  1
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS0_MASK                                   (0x1 << AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS0_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS0_CLEAR                                  (~AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS0_RESET                                  0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS1_POS                                    1
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS1_WIDTH                                  1
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS1_MASK                                   (0x1 << AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS1_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS1_CLEAR                                  (~AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__DS1_RESET                                  0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__HE_POS                                     2
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__HE_WIDTH                                   1
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__HE_MASK                                    (0x1 << AON_MAIN_AON_MAIN_CLK32K_INCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__HE_SET(x)                                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLK32K_INCNTL__HE_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__HE_CLEAR                                   (~AON_MAIN_AON_MAIN_CLK32K_INCNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__HE_RESET                                   0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__IE_POS                                     3
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__IE_WIDTH                                   1
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__IE_MASK                                    (0x1 << AON_MAIN_AON_MAIN_CLK32K_INCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__IE_SET(x)                                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLK32K_INCNTL__IE_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__IE_CLEAR                                   (~AON_MAIN_AON_MAIN_CLK32K_INCNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__IE_RESET                                   0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__PE_POS                                     4
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__PE_WIDTH                                   1
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__PE_MASK                                    (0x1 << AON_MAIN_AON_MAIN_CLK32K_INCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__PE_SET(x)                                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLK32K_INCNTL__PE_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__PE_CLEAR                                   (~AON_MAIN_AON_MAIN_CLK32K_INCNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__PE_RESET                                   0x0

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__PS_POS                                     5
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__PS_WIDTH                                   1
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__PS_MASK                                    (0x1 << AON_MAIN_AON_MAIN_CLK32K_INCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__PS_SET(x)                                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLK32K_INCNTL__PS_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__PS_CLEAR                                   (~AON_MAIN_AON_MAIN_CLK32K_INCNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__PS_RESET                                   0x0

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__SL_POS                                     6
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__SL_WIDTH                                   1
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__SL_MASK                                    (0x1 << AON_MAIN_AON_MAIN_CLK32K_INCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__SL_SET(x)                                  (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLK32K_INCNTL__SL_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__SL_CLEAR                                   (~AON_MAIN_AON_MAIN_CLK32K_INCNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__SL_RESET                                   0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST0_POS                                    7
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST0_WIDTH                                  1
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST0_MASK                                   (0x1 << AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST0_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST0_CLEAR                                  (~AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST0_RESET                                  0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST1_POS                                    8
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST1_WIDTH                                  1
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST1_MASK                                   (0x1 << AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST1_SET(x)                                 (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST1_CLEAR                                  (~AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_CLK32K_INCNTL__ST1_RESET                                  0x0


/* Register AON_MAIN_CLKOUT0CNTL*/
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL_OFFSET                                        0xFC
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL_SIZE                                          32
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL_RESET                                         0x8

/* Fields for register AON_MAIN_CLKOUT0CNTL */

/* Field DS0 definitions */
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS0_POS                                      0
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS0_WIDTH                                    1
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS0_MASK                                     (0x1 << AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS0_SET(x)                                   (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS0_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS0_CLEAR                                    (~AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS0_MASK)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS0_RESET                                    0x0

/* Field DS1 definitions */
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS1_POS                                      1
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS1_WIDTH                                    1
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS1_MASK                                     (0x1 << AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS1_SET(x)                                   (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS1_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS1_CLEAR                                    (~AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS1_MASK)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__DS1_RESET                                    0x0

/* Field HE definitions */
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__HE_POS                                       2
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__HE_WIDTH                                     1
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__HE_MASK                                      (0x1 << AON_MAIN_AON_MAIN_CLKOUT0CNTL__HE_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__HE_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLKOUT0CNTL__HE_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__HE_CLEAR                                     (~AON_MAIN_AON_MAIN_CLKOUT0CNTL__HE_MASK)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__HE_RESET                                     0x0

/* Field IE definitions */
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__IE_POS                                       3
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__IE_WIDTH                                     1
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__IE_MASK                                      (0x1 << AON_MAIN_AON_MAIN_CLKOUT0CNTL__IE_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__IE_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLKOUT0CNTL__IE_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__IE_CLEAR                                     (~AON_MAIN_AON_MAIN_CLKOUT0CNTL__IE_MASK)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__IE_RESET                                     0x1

/* Field PE definitions */
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__PE_POS                                       4
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__PE_WIDTH                                     1
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__PE_MASK                                      (0x1 << AON_MAIN_AON_MAIN_CLKOUT0CNTL__PE_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__PE_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLKOUT0CNTL__PE_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__PE_CLEAR                                     (~AON_MAIN_AON_MAIN_CLKOUT0CNTL__PE_MASK)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__PE_RESET                                     0x0

/* Field PS definitions */
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__PS_POS                                       5
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__PS_WIDTH                                     1
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__PS_MASK                                      (0x1 << AON_MAIN_AON_MAIN_CLKOUT0CNTL__PS_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__PS_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLKOUT0CNTL__PS_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__PS_CLEAR                                     (~AON_MAIN_AON_MAIN_CLKOUT0CNTL__PS_MASK)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__PS_RESET                                     0x0

/* Field SL definitions */
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__SL_POS                                       6
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__SL_WIDTH                                     1
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__SL_MASK                                      (0x1 << AON_MAIN_AON_MAIN_CLKOUT0CNTL__SL_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__SL_SET(x)                                    (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLKOUT0CNTL__SL_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__SL_CLEAR                                     (~AON_MAIN_AON_MAIN_CLKOUT0CNTL__SL_MASK)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__SL_RESET                                     0x0

/* Field ST0 definitions */
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST0_POS                                      7
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST0_WIDTH                                    1
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST0_MASK                                     (0x1 << AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST0_SET(x)                                   (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST0_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST0_CLEAR                                    (~AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST0_MASK)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST0_RESET                                    0x0

/* Field ST1 definitions */
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST1_POS                                      8
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST1_WIDTH                                    1
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST1_MASK                                     (0x1 << AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST1_SET(x)                                   (((x) & 0x1 ) << AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST1_POS)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST1_CLEAR                                    (~AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST1_MASK)
#define AON_MAIN_AON_MAIN_CLKOUT0CNTL__ST1_RESET                                    0x0


#ifdef __cplusplus
}
#endif

#endif // _AON_MAIN_REGISTERS_H_
