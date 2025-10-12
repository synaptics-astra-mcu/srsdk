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

#ifndef _I3C0_REGISTERS_H_
#define _I3C0_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define I3C0_S_BASE_ADDRESS                                                         MEMMAP_I3C0_BASE_ADDRESS
#define I3C0_S_END_ADDRESS                                                          MEMMAP_I3C0_END_ADDRESS

#define I3C0_NS_BASE_ADDRESS                                                        MEMMAP_I3C0_NS_BASE_ADDRESS
#define I3C0_NS_END_ADDRESS                                                         MEMMAP_I3C0_NS_END_ADDRESS

#define I3C0_BASE_ADDRESS                                                           I3C0_S_BASE_ADDRESS
#define I3C0_END_ADDRESS                                                            I3C0_S_END_ADDRESS

/* Register DEVICE_CTRL */
#define I3C0_DEVICE_CTRL_OFFSET                                                     0x0
#define I3C0_DEVICE_CTRL_SIZE                                                       32
#define I3C0_DEVICE_CTRL_RESET                                                      0x0

/* Fields for register DEVICE_CTRL */

/* Field ENABLE definitions */
#define I3C0_DEVICE_CTRL__ENABLE_POS                                                31
#define I3C0_DEVICE_CTRL__ENABLE_WIDTH                                              1
#define I3C0_DEVICE_CTRL__ENABLE_MASK                                               (0x1 << I3C0_DEVICE_CTRL__ENABLE_POS)
#define I3C0_DEVICE_CTRL__ENABLE_SET(x)                                             (((x) & 0x1 ) << I3C0_DEVICE_CTRL__ENABLE_POS)
#define I3C0_DEVICE_CTRL__ENABLE_CLEAR                                              (~I3C0_DEVICE_CTRL__ENABLE_MASK)
#define I3C0_DEVICE_CTRL__ENABLE_RESET                                              0x0

/* Field RESUME definitions */
#define I3C0_DEVICE_CTRL__RESUME_POS                                                30
#define I3C0_DEVICE_CTRL__RESUME_WIDTH                                              1
#define I3C0_DEVICE_CTRL__RESUME_MASK                                               (0x1 << I3C0_DEVICE_CTRL__RESUME_POS)
#define I3C0_DEVICE_CTRL__RESUME_SET(x)                                             (((x) & 0x1 ) << I3C0_DEVICE_CTRL__RESUME_POS)
#define I3C0_DEVICE_CTRL__RESUME_CLEAR                                              (~I3C0_DEVICE_CTRL__RESUME_MASK)
#define I3C0_DEVICE_CTRL__RESUME_RESET                                              0x0

/* Field ABORT definitions */
#define I3C0_DEVICE_CTRL__ABORT_POS                                                 29
#define I3C0_DEVICE_CTRL__ABORT_WIDTH                                               1
#define I3C0_DEVICE_CTRL__ABORT_MASK                                                (0x1 << I3C0_DEVICE_CTRL__ABORT_POS)
#define I3C0_DEVICE_CTRL__ABORT_SET(x)                                              (((x) & 0x1 ) << I3C0_DEVICE_CTRL__ABORT_POS)
#define I3C0_DEVICE_CTRL__ABORT_CLEAR                                               (~I3C0_DEVICE_CTRL__ABORT_MASK)
#define I3C0_DEVICE_CTRL__ABORT_RESET                                               0x0

/* Field DMA_ENABLE definitions */
#define I3C0_DEVICE_CTRL__DMA_ENABLE_POS                                            28
#define I3C0_DEVICE_CTRL__DMA_ENABLE_WIDTH                                          1
#define I3C0_DEVICE_CTRL__DMA_ENABLE_MASK                                           (0x1 << I3C0_DEVICE_CTRL__DMA_ENABLE_POS)
#define I3C0_DEVICE_CTRL__DMA_ENABLE_SET(x)                                         (((x) & 0x1 ) << I3C0_DEVICE_CTRL__DMA_ENABLE_POS)
#define I3C0_DEVICE_CTRL__DMA_ENABLE_CLEAR                                          (~I3C0_DEVICE_CTRL__DMA_ENABLE_MASK)
#define I3C0_DEVICE_CTRL__DMA_ENABLE_RESET                                          0x0

/* Field ADAPTIVE_I2C_I3C definitions */
#define I3C0_DEVICE_CTRL__ADAPTIVE_I2C_I3C_POS                                      27
#define I3C0_DEVICE_CTRL__ADAPTIVE_I2C_I3C_WIDTH                                    1
#define I3C0_DEVICE_CTRL__ADAPTIVE_I2C_I3C_MASK                                     (0x1 << I3C0_DEVICE_CTRL__ADAPTIVE_I2C_I3C_POS)
#define I3C0_DEVICE_CTRL__ADAPTIVE_I2C_I3C_SET(x)                                   (((x) & 0x1 ) << I3C0_DEVICE_CTRL__ADAPTIVE_I2C_I3C_POS)
#define I3C0_DEVICE_CTRL__ADAPTIVE_I2C_I3C_CLEAR                                    (~I3C0_DEVICE_CTRL__ADAPTIVE_I2C_I3C_MASK)
#define I3C0_DEVICE_CTRL__ADAPTIVE_I2C_I3C_RESET                                    0x0

/* Field Rsvd definitions */
#define I3C0_DEVICE_CTRL__Rsvd1_POS                                                 26
#define I3C0_DEVICE_CTRL__Rsvd1_WIDTH                                               1
#define I3C0_DEVICE_CTRL__Rsvd1_MASK                                                (0x1 << I3C0_DEVICE_CTRL__Rsvd1_POS)
#define I3C0_DEVICE_CTRL__Rsvd1_SET(x)                                              (((x) & 0x1 ) << I3C0_DEVICE_CTRL__Rsvd1_POS)
#define I3C0_DEVICE_CTRL__Rsvd1_CLEAR                                               (~I3C0_DEVICE_CTRL__Rsvd1_MASK)
#define I3C0_DEVICE_CTRL__Rsvd1_RESET                                               0x0

/* Field IDLE_CNT_MULTPLIER definitions */
#define I3C0_DEVICE_CTRL__IDLE_CNT_MULTPLIER_POS                                    24
#define I3C0_DEVICE_CTRL__IDLE_CNT_MULTPLIER_WIDTH                                  2
#define I3C0_DEVICE_CTRL__IDLE_CNT_MULTPLIER_MASK                                   (0x3 << I3C0_DEVICE_CTRL__IDLE_CNT_MULTPLIER_POS)
#define I3C0_DEVICE_CTRL__IDLE_CNT_MULTPLIER_SET(x)                                 (((x) & 0x3 ) << I3C0_DEVICE_CTRL__IDLE_CNT_MULTPLIER_POS)
#define I3C0_DEVICE_CTRL__IDLE_CNT_MULTPLIER_CLEAR                                  (~I3C0_DEVICE_CTRL__IDLE_CNT_MULTPLIER_MASK)
#define I3C0_DEVICE_CTRL__IDLE_CNT_MULTPLIER_RESET                                  0x0

/* Field Rsvd definitions */
#define I3C0_DEVICE_CTRL__Rsvd2_POS                                                 9
#define I3C0_DEVICE_CTRL__Rsvd2_WIDTH                                               15
#define I3C0_DEVICE_CTRL__Rsvd2_MASK                                                (0x7fff << I3C0_DEVICE_CTRL__Rsvd2_POS)
#define I3C0_DEVICE_CTRL__Rsvd2_SET(x)                                              (((x) & 0x7fff ) << I3C0_DEVICE_CTRL__Rsvd2_POS)
#define I3C0_DEVICE_CTRL__Rsvd2_CLEAR                                               (~I3C0_DEVICE_CTRL__Rsvd2_MASK)
#define I3C0_DEVICE_CTRL__Rsvd2_RESET                                               0x0

/* Field HOT_JOIN_CTRL definitions */
#define I3C0_DEVICE_CTRL__HOT_JOIN_CTRL_POS                                         8
#define I3C0_DEVICE_CTRL__HOT_JOIN_CTRL_WIDTH                                       1
#define I3C0_DEVICE_CTRL__HOT_JOIN_CTRL_MASK                                        (0x1 << I3C0_DEVICE_CTRL__HOT_JOIN_CTRL_POS)
#define I3C0_DEVICE_CTRL__HOT_JOIN_CTRL_SET(x)                                      (((x) & 0x1 ) << I3C0_DEVICE_CTRL__HOT_JOIN_CTRL_POS)
#define I3C0_DEVICE_CTRL__HOT_JOIN_CTRL_CLEAR                                       (~I3C0_DEVICE_CTRL__HOT_JOIN_CTRL_MASK)
#define I3C0_DEVICE_CTRL__HOT_JOIN_CTRL_RESET                                       0x0

/* Field I2C_SLAVE_PRESENT definitions */
#define I3C0_DEVICE_CTRL__I2C_SLAVE_PRESENT_POS                                     7
#define I3C0_DEVICE_CTRL__I2C_SLAVE_PRESENT_WIDTH                                   1
#define I3C0_DEVICE_CTRL__I2C_SLAVE_PRESENT_MASK                                    (0x1 << I3C0_DEVICE_CTRL__I2C_SLAVE_PRESENT_POS)
#define I3C0_DEVICE_CTRL__I2C_SLAVE_PRESENT_SET(x)                                  (((x) & 0x1 ) << I3C0_DEVICE_CTRL__I2C_SLAVE_PRESENT_POS)
#define I3C0_DEVICE_CTRL__I2C_SLAVE_PRESENT_CLEAR                                   (~I3C0_DEVICE_CTRL__I2C_SLAVE_PRESENT_MASK)
#define I3C0_DEVICE_CTRL__I2C_SLAVE_PRESENT_RESET                                   0x0

/* Field Rsvd definitions */
#define I3C0_DEVICE_CTRL__Rsvd3_POS                                                 1
#define I3C0_DEVICE_CTRL__Rsvd3_WIDTH                                               6
#define I3C0_DEVICE_CTRL__Rsvd3_MASK                                                (0x3f << I3C0_DEVICE_CTRL__Rsvd3_POS)
#define I3C0_DEVICE_CTRL__Rsvd3_SET(x)                                              (((x) & 0x3f ) << I3C0_DEVICE_CTRL__Rsvd3_POS)
#define I3C0_DEVICE_CTRL__Rsvd3_CLEAR                                               (~I3C0_DEVICE_CTRL__Rsvd3_MASK)
#define I3C0_DEVICE_CTRL__Rsvd3_RESET                                               0x0

/* Field IBA_INCLUDE definitions */
#define I3C0_DEVICE_CTRL__IBA_INCLUDE_POS                                           0
#define I3C0_DEVICE_CTRL__IBA_INCLUDE_WIDTH                                         1
#define I3C0_DEVICE_CTRL__IBA_INCLUDE_MASK                                          (0x1 << I3C0_DEVICE_CTRL__IBA_INCLUDE_POS)
#define I3C0_DEVICE_CTRL__IBA_INCLUDE_SET(x)                                        (((x) & 0x1 ) << I3C0_DEVICE_CTRL__IBA_INCLUDE_POS)
#define I3C0_DEVICE_CTRL__IBA_INCLUDE_CLEAR                                         (~I3C0_DEVICE_CTRL__IBA_INCLUDE_MASK)
#define I3C0_DEVICE_CTRL__IBA_INCLUDE_RESET                                         0x0

/* Register DEVICE_ADDR */
#define I3C0_DEVICE_ADDR_OFFSET                                                     0x4
#define I3C0_DEVICE_ADDR_SIZE                                                       32
#define I3C0_DEVICE_ADDR_RESET                                                      0x80000000

/* Fields for register DEVICE_ADDR */

/* Field DYNAMIC_ADDR_VALID definitions */
#define I3C0_DEVICE_ADDR__DYNAMIC_ADDR_VALID_POS                                    31
#define I3C0_DEVICE_ADDR__DYNAMIC_ADDR_VALID_WIDTH                                  1
#define I3C0_DEVICE_ADDR__DYNAMIC_ADDR_VALID_MASK                                   (0x1 << I3C0_DEVICE_ADDR__DYNAMIC_ADDR_VALID_POS)
#define I3C0_DEVICE_ADDR__DYNAMIC_ADDR_VALID_SET(x)                                 (((x) & 0x1 ) << I3C0_DEVICE_ADDR__DYNAMIC_ADDR_VALID_POS)
#define I3C0_DEVICE_ADDR__DYNAMIC_ADDR_VALID_CLEAR                                  (~I3C0_DEVICE_ADDR__DYNAMIC_ADDR_VALID_MASK)
#define I3C0_DEVICE_ADDR__DYNAMIC_ADDR_VALID_RESET                                  0x1

/* Field Rsvd definitions */
#define I3C0_DEVICE_ADDR__Rsvd1_POS                                                 23
#define I3C0_DEVICE_ADDR__Rsvd1_WIDTH                                               8
#define I3C0_DEVICE_ADDR__Rsvd1_MASK                                                (0xff << I3C0_DEVICE_ADDR__Rsvd1_POS)
#define I3C0_DEVICE_ADDR__Rsvd1_SET(x)                                              (((x) & 0xff ) << I3C0_DEVICE_ADDR__Rsvd1_POS)
#define I3C0_DEVICE_ADDR__Rsvd1_CLEAR                                               (~I3C0_DEVICE_ADDR__Rsvd1_MASK)
#define I3C0_DEVICE_ADDR__Rsvd1_RESET                                               0x0

/* Field DYNAMIC_ADDR definitions */
#define I3C0_DEVICE_ADDR__DYNAMIC_ADDR_POS                                          16
#define I3C0_DEVICE_ADDR__DYNAMIC_ADDR_WIDTH                                        7
#define I3C0_DEVICE_ADDR__DYNAMIC_ADDR_MASK                                         (0x7f << I3C0_DEVICE_ADDR__DYNAMIC_ADDR_POS)
#define I3C0_DEVICE_ADDR__DYNAMIC_ADDR_SET(x)                                       (((x) & 0x7f ) << I3C0_DEVICE_ADDR__DYNAMIC_ADDR_POS)
#define I3C0_DEVICE_ADDR__DYNAMIC_ADDR_CLEAR                                        (~I3C0_DEVICE_ADDR__DYNAMIC_ADDR_MASK)
#define I3C0_DEVICE_ADDR__DYNAMIC_ADDR_RESET                                        0x0

/* Field STATIC_ADDR_VALID definitions */
#define I3C0_DEVICE_ADDR__STATIC_ADDR_VALID_POS                                     15
#define I3C0_DEVICE_ADDR__STATIC_ADDR_VALID_WIDTH                                   1
#define I3C0_DEVICE_ADDR__STATIC_ADDR_VALID_MASK                                    (0x1 << I3C0_DEVICE_ADDR__STATIC_ADDR_VALID_POS)
#define I3C0_DEVICE_ADDR__STATIC_ADDR_VALID_SET(x)                                  (((x) & 0x1 ) << I3C0_DEVICE_ADDR__STATIC_ADDR_VALID_POS)
#define I3C0_DEVICE_ADDR__STATIC_ADDR_VALID_CLEAR                                   (~I3C0_DEVICE_ADDR__STATIC_ADDR_VALID_MASK)
#define I3C0_DEVICE_ADDR__STATIC_ADDR_VALID_RESET                                   0x0

/* Field Rsvd definitions */
#define I3C0_DEVICE_ADDR__Rsvd2_POS                                                 7
#define I3C0_DEVICE_ADDR__Rsvd2_WIDTH                                               8
#define I3C0_DEVICE_ADDR__Rsvd2_MASK                                                (0xff << I3C0_DEVICE_ADDR__Rsvd2_POS)
#define I3C0_DEVICE_ADDR__Rsvd2_SET(x)                                              (((x) & 0xff ) << I3C0_DEVICE_ADDR__Rsvd2_POS)
#define I3C0_DEVICE_ADDR__Rsvd2_CLEAR                                               (~I3C0_DEVICE_ADDR__Rsvd2_MASK)
#define I3C0_DEVICE_ADDR__Rsvd2_RESET                                               0x0

/* Field STATIC_ADDR definitions */
#define I3C0_DEVICE_ADDR__STATIC_ADDR_POS                                           0
#define I3C0_DEVICE_ADDR__STATIC_ADDR_WIDTH                                         7
#define I3C0_DEVICE_ADDR__STATIC_ADDR_MASK                                          (0x7f << I3C0_DEVICE_ADDR__STATIC_ADDR_POS)
#define I3C0_DEVICE_ADDR__STATIC_ADDR_SET(x)                                        (((x) & 0x7f ) << I3C0_DEVICE_ADDR__STATIC_ADDR_POS)
#define I3C0_DEVICE_ADDR__STATIC_ADDR_CLEAR                                         (~I3C0_DEVICE_ADDR__STATIC_ADDR_MASK)
#define I3C0_DEVICE_ADDR__STATIC_ADDR_RESET                                         0x0

/* Register HW_CAPABILITY */
#define I3C0_HW_CAPABILITY_OFFSET                                                   0x8
#define I3C0_HW_CAPABILITY_SIZE                                                     32
#define I3C0_HW_CAPABILITY_RESET                                                    0xf410b

/* Fields for register HW_CAPABILITY */

/* Field Rsvd definitions */
#define I3C0_HW_CAPABILITY__Rsvd_POS                                                20
#define I3C0_HW_CAPABILITY__Rsvd_WIDTH                                              12
#define I3C0_HW_CAPABILITY__Rsvd_MASK                                               (0xfff << I3C0_HW_CAPABILITY__Rsvd_POS)
#define I3C0_HW_CAPABILITY__Rsvd_SET(x)                                             (((x) & 0xfff ) << I3C0_HW_CAPABILITY__Rsvd_POS)
#define I3C0_HW_CAPABILITY__Rsvd_CLEAR                                              (~I3C0_HW_CAPABILITY__Rsvd_MASK)
#define I3C0_HW_CAPABILITY__Rsvd_RESET                                              0x0

/* Field SLV_IBI_CAP definitions */
#define I3C0_HW_CAPABILITY__SLV_IBI_CAP_POS                                         19
#define I3C0_HW_CAPABILITY__SLV_IBI_CAP_WIDTH                                       1
#define I3C0_HW_CAPABILITY__SLV_IBI_CAP_MASK                                        (0x1 << I3C0_HW_CAPABILITY__SLV_IBI_CAP_POS)
#define I3C0_HW_CAPABILITY__SLV_IBI_CAP_SET(x)                                      (((x) & 0x1 ) << I3C0_HW_CAPABILITY__SLV_IBI_CAP_POS)
#define I3C0_HW_CAPABILITY__SLV_IBI_CAP_CLEAR                                       (~I3C0_HW_CAPABILITY__SLV_IBI_CAP_MASK)
#define I3C0_HW_CAPABILITY__SLV_IBI_CAP_RESET                                       0x1

/* Field SLV_HJ_CAP definitions */
#define I3C0_HW_CAPABILITY__SLV_HJ_CAP_POS                                          18
#define I3C0_HW_CAPABILITY__SLV_HJ_CAP_WIDTH                                        1
#define I3C0_HW_CAPABILITY__SLV_HJ_CAP_MASK                                         (0x1 << I3C0_HW_CAPABILITY__SLV_HJ_CAP_POS)
#define I3C0_HW_CAPABILITY__SLV_HJ_CAP_SET(x)                                       (((x) & 0x1 ) << I3C0_HW_CAPABILITY__SLV_HJ_CAP_POS)
#define I3C0_HW_CAPABILITY__SLV_HJ_CAP_CLEAR                                        (~I3C0_HW_CAPABILITY__SLV_HJ_CAP_MASK)
#define I3C0_HW_CAPABILITY__SLV_HJ_CAP_RESET                                        0x1

/* Field DMA_EN definitions */
#define I3C0_HW_CAPABILITY__DMA_EN_POS                                              17
#define I3C0_HW_CAPABILITY__DMA_EN_WIDTH                                            1
#define I3C0_HW_CAPABILITY__DMA_EN_MASK                                             (0x1 << I3C0_HW_CAPABILITY__DMA_EN_POS)
#define I3C0_HW_CAPABILITY__DMA_EN_SET(x)                                           (((x) & 0x1 ) << I3C0_HW_CAPABILITY__DMA_EN_POS)
#define I3C0_HW_CAPABILITY__DMA_EN_CLEAR                                            (~I3C0_HW_CAPABILITY__DMA_EN_MASK)
#define I3C0_HW_CAPABILITY__DMA_EN_RESET                                            0x1

/* Field HDR_TX_CLOCK_PERIOD definitions */
#define I3C0_HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_POS                                 11
#define I3C0_HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_WIDTH                               6
#define I3C0_HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_MASK                                (0x3f << I3C0_HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_POS)
#define I3C0_HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_SET(x)                              (((x) & 0x3f ) << I3C0_HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_POS)
#define I3C0_HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_CLEAR                               (~I3C0_HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_MASK)
#define I3C0_HW_CAPABILITY__HDR_TX_CLOCK_PERIOD_RESET                               0x28

/* Field CLOCK_PERIOD definitions */
#define I3C0_HW_CAPABILITY__CLOCK_PERIOD_POS                                        5
#define I3C0_HW_CAPABILITY__CLOCK_PERIOD_WIDTH                                      6
#define I3C0_HW_CAPABILITY__CLOCK_PERIOD_MASK                                       (0x3f << I3C0_HW_CAPABILITY__CLOCK_PERIOD_POS)
#define I3C0_HW_CAPABILITY__CLOCK_PERIOD_SET(x)                                     (((x) & 0x3f ) << I3C0_HW_CAPABILITY__CLOCK_PERIOD_POS)
#define I3C0_HW_CAPABILITY__CLOCK_PERIOD_CLEAR                                      (~I3C0_HW_CAPABILITY__CLOCK_PERIOD_MASK)
#define I3C0_HW_CAPABILITY__CLOCK_PERIOD_RESET                                      0x8

/* Field HDR_TS_EN definitions */
#define I3C0_HW_CAPABILITY__HDR_TS_EN_POS                                           4
#define I3C0_HW_CAPABILITY__HDR_TS_EN_WIDTH                                         1
#define I3C0_HW_CAPABILITY__HDR_TS_EN_MASK                                          (0x1 << I3C0_HW_CAPABILITY__HDR_TS_EN_POS)
#define I3C0_HW_CAPABILITY__HDR_TS_EN_SET(x)                                        (((x) & 0x1 ) << I3C0_HW_CAPABILITY__HDR_TS_EN_POS)
#define I3C0_HW_CAPABILITY__HDR_TS_EN_CLEAR                                         (~I3C0_HW_CAPABILITY__HDR_TS_EN_MASK)
#define I3C0_HW_CAPABILITY__HDR_TS_EN_RESET                                         0x0

/* Field HDR_DDR_EN definitions */
#define I3C0_HW_CAPABILITY__HDR_DDR_EN_POS                                          3
#define I3C0_HW_CAPABILITY__HDR_DDR_EN_WIDTH                                        1
#define I3C0_HW_CAPABILITY__HDR_DDR_EN_MASK                                         (0x1 << I3C0_HW_CAPABILITY__HDR_DDR_EN_POS)
#define I3C0_HW_CAPABILITY__HDR_DDR_EN_SET(x)                                       (((x) & 0x1 ) << I3C0_HW_CAPABILITY__HDR_DDR_EN_POS)
#define I3C0_HW_CAPABILITY__HDR_DDR_EN_CLEAR                                        (~I3C0_HW_CAPABILITY__HDR_DDR_EN_MASK)
#define I3C0_HW_CAPABILITY__HDR_DDR_EN_RESET                                        0x1

/* Field DEVICE_ROLE_CONFIG definitions */
#define I3C0_HW_CAPABILITY__DEVICE_ROLE_CONFIG_POS                                  0
#define I3C0_HW_CAPABILITY__DEVICE_ROLE_CONFIG_WIDTH                                3
#define I3C0_HW_CAPABILITY__DEVICE_ROLE_CONFIG_MASK                                 (0x7 << I3C0_HW_CAPABILITY__DEVICE_ROLE_CONFIG_POS)
#define I3C0_HW_CAPABILITY__DEVICE_ROLE_CONFIG_SET(x)                               (((x) & 0x7 ) << I3C0_HW_CAPABILITY__DEVICE_ROLE_CONFIG_POS)
#define I3C0_HW_CAPABILITY__DEVICE_ROLE_CONFIG_CLEAR                                (~I3C0_HW_CAPABILITY__DEVICE_ROLE_CONFIG_MASK)
#define I3C0_HW_CAPABILITY__DEVICE_ROLE_CONFIG_RESET                                0x3

/* Register COMMAND_QUEUE_PORT */
#define I3C0_COMMAND_QUEUE_PORT_OFFSET                                              0xc
#define I3C0_COMMAND_QUEUE_PORT_SIZE                                                32
#define I3C0_COMMAND_QUEUE_PORT_RESET                                               0x0

/* Fields for register COMMAND_QUEUE_PORT */

/* Field COMMAND definitions */
#define I3C0_COMMAND_QUEUE_PORT__COMMAND_POS                                        0
#define I3C0_COMMAND_QUEUE_PORT__COMMAND_WIDTH                                      32
#define I3C0_COMMAND_QUEUE_PORT__COMMAND_MASK                                       (0xffffffff << I3C0_COMMAND_QUEUE_PORT__COMMAND_POS)
#define I3C0_COMMAND_QUEUE_PORT__COMMAND_SET(x)                                     (((x) & 0xffffffff ) << I3C0_COMMAND_QUEUE_PORT__COMMAND_POS)
#define I3C0_COMMAND_QUEUE_PORT__COMMAND_CLEAR                                      (~I3C0_COMMAND_QUEUE_PORT__COMMAND_MASK)
#define I3C0_COMMAND_QUEUE_PORT__COMMAND_RESET                                      0x0

/* Register RESPONSE_QUEUE_PORT */
#define I3C0_RESPONSE_QUEUE_PORT_OFFSET                                             0x10
#define I3C0_RESPONSE_QUEUE_PORT_SIZE                                               32
#define I3C0_RESPONSE_QUEUE_PORT_RESET                                              0x0

/* Fields for register RESPONSE_QUEUE_PORT */

/* Field RESPONSE definitions */
#define I3C0_RESPONSE_QUEUE_PORT__RESPONSE_POS                                      0
#define I3C0_RESPONSE_QUEUE_PORT__RESPONSE_WIDTH                                    32
#define I3C0_RESPONSE_QUEUE_PORT__RESPONSE_MASK                                     (0xffffffff << I3C0_RESPONSE_QUEUE_PORT__RESPONSE_POS)
#define I3C0_RESPONSE_QUEUE_PORT__RESPONSE_SET(x)                                   (((x) & 0xffffffff ) << I3C0_RESPONSE_QUEUE_PORT__RESPONSE_POS)
#define I3C0_RESPONSE_QUEUE_PORT__RESPONSE_CLEAR                                    (~I3C0_RESPONSE_QUEUE_PORT__RESPONSE_MASK)
#define I3C0_RESPONSE_QUEUE_PORT__RESPONSE_RESET                                    0x0

/* Register TX_DATA_PORT */
#define I3C0_TX_DATA_PORT_OFFSET                                                    0x14
#define I3C0_TX_DATA_PORT_SIZE                                                      32
#define I3C0_TX_DATA_PORT_RESET                                                     0x0

/* Fields for register TX_DATA_PORT */

/* Field TX_DATA_PORT definitions */
#define I3C0_TX_DATA_PORT__TX_DATA_PORT_POS                                         0
#define I3C0_TX_DATA_PORT__TX_DATA_PORT_WIDTH                                       32
#define I3C0_TX_DATA_PORT__TX_DATA_PORT_MASK                                        (0xffffffff << I3C0_TX_DATA_PORT__TX_DATA_PORT_POS)
#define I3C0_TX_DATA_PORT__TX_DATA_PORT_SET(x)                                      (((x) & 0xffffffff ) << I3C0_TX_DATA_PORT__TX_DATA_PORT_POS)
#define I3C0_TX_DATA_PORT__TX_DATA_PORT_CLEAR                                       (~I3C0_TX_DATA_PORT__TX_DATA_PORT_MASK)
#define I3C0_TX_DATA_PORT__TX_DATA_PORT_RESET                                       0x0

/* Register RX_DATA_PORT */
#define I3C0_RX_DATA_PORT_OFFSET                                                    0x14
#define I3C0_RX_DATA_PORT_SIZE                                                      32
#define I3C0_RX_DATA_PORT_RESET                                                     0x0

/* Fields for register RX_DATA_PORT */

/* Field RX_DATA_PORT definitions */
#define I3C0_RX_DATA_PORT__RX_DATA_PORT_POS                                         0
#define I3C0_RX_DATA_PORT__RX_DATA_PORT_WIDTH                                       32
#define I3C0_RX_DATA_PORT__RX_DATA_PORT_MASK                                        (0xffffffff << I3C0_RX_DATA_PORT__RX_DATA_PORT_POS)
#define I3C0_RX_DATA_PORT__RX_DATA_PORT_SET(x)                                      (((x) & 0xffffffff ) << I3C0_RX_DATA_PORT__RX_DATA_PORT_POS)
#define I3C0_RX_DATA_PORT__RX_DATA_PORT_CLEAR                                       (~I3C0_RX_DATA_PORT__RX_DATA_PORT_MASK)
#define I3C0_RX_DATA_PORT__RX_DATA_PORT_RESET                                       0x0

/* Register IBI_QUEUE_STATUS */
#define I3C0_IBI_QUEUE_STATUS_OFFSET                                                0x18
#define I3C0_IBI_QUEUE_STATUS_SIZE                                                  32
#define I3C0_IBI_QUEUE_STATUS_RESET                                                 0x0

/* Fields for register IBI_QUEUE_STATUS */

/* Field IBI_STS definitions */
#define I3C0_IBI_QUEUE_STATUS__IBI_STS_POS                                          28
#define I3C0_IBI_QUEUE_STATUS__IBI_STS_WIDTH                                        4
#define I3C0_IBI_QUEUE_STATUS__IBI_STS_MASK                                         (0xf << I3C0_IBI_QUEUE_STATUS__IBI_STS_POS)
#define I3C0_IBI_QUEUE_STATUS__IBI_STS_SET(x)                                       (((x) & 0xf ) << I3C0_IBI_QUEUE_STATUS__IBI_STS_POS)
#define I3C0_IBI_QUEUE_STATUS__IBI_STS_CLEAR                                        (~I3C0_IBI_QUEUE_STATUS__IBI_STS_MASK)
#define I3C0_IBI_QUEUE_STATUS__IBI_STS_RESET                                        0x0

/* Field Rsvd definitions */
#define I3C0_IBI_QUEUE_STATUS__Rsvd_POS                                             16
#define I3C0_IBI_QUEUE_STATUS__Rsvd_WIDTH                                           12
#define I3C0_IBI_QUEUE_STATUS__Rsvd_MASK                                            (0xfff << I3C0_IBI_QUEUE_STATUS__Rsvd_POS)
#define I3C0_IBI_QUEUE_STATUS__Rsvd_SET(x)                                          (((x) & 0xfff ) << I3C0_IBI_QUEUE_STATUS__Rsvd_POS)
#define I3C0_IBI_QUEUE_STATUS__Rsvd_CLEAR                                           (~I3C0_IBI_QUEUE_STATUS__Rsvd_MASK)
#define I3C0_IBI_QUEUE_STATUS__Rsvd_RESET                                           0x0

/* Field IBI_ID definitions */
#define I3C0_IBI_QUEUE_STATUS__IBI_ID_POS                                           8
#define I3C0_IBI_QUEUE_STATUS__IBI_ID_WIDTH                                         8
#define I3C0_IBI_QUEUE_STATUS__IBI_ID_MASK                                          (0xff << I3C0_IBI_QUEUE_STATUS__IBI_ID_POS)
#define I3C0_IBI_QUEUE_STATUS__IBI_ID_SET(x)                                        (((x) & 0xff ) << I3C0_IBI_QUEUE_STATUS__IBI_ID_POS)
#define I3C0_IBI_QUEUE_STATUS__IBI_ID_CLEAR                                         (~I3C0_IBI_QUEUE_STATUS__IBI_ID_MASK)
#define I3C0_IBI_QUEUE_STATUS__IBI_ID_RESET                                         0x0

/* Field DATA_LENGTH definitions */
#define I3C0_IBI_QUEUE_STATUS__DATA_LENGTH_POS                                      0
#define I3C0_IBI_QUEUE_STATUS__DATA_LENGTH_WIDTH                                    8
#define I3C0_IBI_QUEUE_STATUS__DATA_LENGTH_MASK                                     (0xff << I3C0_IBI_QUEUE_STATUS__DATA_LENGTH_POS)
#define I3C0_IBI_QUEUE_STATUS__DATA_LENGTH_SET(x)                                   (((x) & 0xff ) << I3C0_IBI_QUEUE_STATUS__DATA_LENGTH_POS)
#define I3C0_IBI_QUEUE_STATUS__DATA_LENGTH_CLEAR                                    (~I3C0_IBI_QUEUE_STATUS__DATA_LENGTH_MASK)
#define I3C0_IBI_QUEUE_STATUS__DATA_LENGTH_RESET                                    0x0

/* Register IBI_QUEUE_DATA */
#define I3C0_IBI_QUEUE_DATA_OFFSET                                                  0x18
#define I3C0_IBI_QUEUE_DATA_SIZE                                                    32
#define I3C0_IBI_QUEUE_DATA_RESET                                                   0x0

/* Fields for register IBI_QUEUE_DATA */

/* Field IBI_DATA definitions */
#define I3C0_IBI_QUEUE_DATA__IBI_DATA_POS                                           0
#define I3C0_IBI_QUEUE_DATA__IBI_DATA_WIDTH                                         32
#define I3C0_IBI_QUEUE_DATA__IBI_DATA_MASK                                          (0xffffffff << I3C0_IBI_QUEUE_DATA__IBI_DATA_POS)
#define I3C0_IBI_QUEUE_DATA__IBI_DATA_SET(x)                                        (((x) & 0xffffffff ) << I3C0_IBI_QUEUE_DATA__IBI_DATA_POS)
#define I3C0_IBI_QUEUE_DATA__IBI_DATA_CLEAR                                         (~I3C0_IBI_QUEUE_DATA__IBI_DATA_MASK)
#define I3C0_IBI_QUEUE_DATA__IBI_DATA_RESET                                         0x0

/* Register QUEUE_THLD_CTRL */
#define I3C0_QUEUE_THLD_CTRL_OFFSET                                                 0x1c
#define I3C0_QUEUE_THLD_CTRL_SIZE                                                   32
#define I3C0_QUEUE_THLD_CTRL_RESET                                                  0x1010101

/* Fields for register QUEUE_THLD_CTRL */

/* Field IBI_STATUS_THLD definitions */
#define I3C0_QUEUE_THLD_CTRL__IBI_STATUS_THLD_POS                                   24
#define I3C0_QUEUE_THLD_CTRL__IBI_STATUS_THLD_WIDTH                                 8
#define I3C0_QUEUE_THLD_CTRL__IBI_STATUS_THLD_MASK                                  (0xff << I3C0_QUEUE_THLD_CTRL__IBI_STATUS_THLD_POS)
#define I3C0_QUEUE_THLD_CTRL__IBI_STATUS_THLD_SET(x)                                (((x) & 0xff ) << I3C0_QUEUE_THLD_CTRL__IBI_STATUS_THLD_POS)
#define I3C0_QUEUE_THLD_CTRL__IBI_STATUS_THLD_CLEAR                                 (~I3C0_QUEUE_THLD_CTRL__IBI_STATUS_THLD_MASK)
#define I3C0_QUEUE_THLD_CTRL__IBI_STATUS_THLD_RESET                                 0x1

/* Field IBI_DATA_THLD definitions */
#define I3C0_QUEUE_THLD_CTRL__IBI_DATA_THLD_POS                                     16
#define I3C0_QUEUE_THLD_CTRL__IBI_DATA_THLD_WIDTH                                   8
#define I3C0_QUEUE_THLD_CTRL__IBI_DATA_THLD_MASK                                    (0xff << I3C0_QUEUE_THLD_CTRL__IBI_DATA_THLD_POS)
#define I3C0_QUEUE_THLD_CTRL__IBI_DATA_THLD_SET(x)                                  (((x) & 0xff ) << I3C0_QUEUE_THLD_CTRL__IBI_DATA_THLD_POS)
#define I3C0_QUEUE_THLD_CTRL__IBI_DATA_THLD_CLEAR                                   (~I3C0_QUEUE_THLD_CTRL__IBI_DATA_THLD_MASK)
#define I3C0_QUEUE_THLD_CTRL__IBI_DATA_THLD_RESET                                   0x1

/* Field RESP_BUF_THLD definitions */
#define I3C0_QUEUE_THLD_CTRL__RESP_BUF_THLD_POS                                     8
#define I3C0_QUEUE_THLD_CTRL__RESP_BUF_THLD_WIDTH                                   8
#define I3C0_QUEUE_THLD_CTRL__RESP_BUF_THLD_MASK                                    (0xff << I3C0_QUEUE_THLD_CTRL__RESP_BUF_THLD_POS)
#define I3C0_QUEUE_THLD_CTRL__RESP_BUF_THLD_SET(x)                                  (((x) & 0xff ) << I3C0_QUEUE_THLD_CTRL__RESP_BUF_THLD_POS)
#define I3C0_QUEUE_THLD_CTRL__RESP_BUF_THLD_CLEAR                                   (~I3C0_QUEUE_THLD_CTRL__RESP_BUF_THLD_MASK)
#define I3C0_QUEUE_THLD_CTRL__RESP_BUF_THLD_RESET                                   0x1

/* Field CMD_EMPTY_BUF_THLD definitions */
#define I3C0_QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_POS                                0
#define I3C0_QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_WIDTH                              8
#define I3C0_QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_MASK                               (0xff << I3C0_QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_POS)
#define I3C0_QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_SET(x)                             (((x) & 0xff ) << I3C0_QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_POS)
#define I3C0_QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_CLEAR                              (~I3C0_QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_MASK)
#define I3C0_QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_RESET                              0x1

/* Register DATA_BUFFER_THLD_CTRL */
#define I3C0_DATA_BUFFER_THLD_CTRL_OFFSET                                           0x20
#define I3C0_DATA_BUFFER_THLD_CTRL_SIZE                                             32
#define I3C0_DATA_BUFFER_THLD_CTRL_RESET                                            0x1010101

/* Fields for register DATA_BUFFER_THLD_CTRL */

/* Field Rsvd definitions */
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd1_POS                                       27
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd1_WIDTH                                     5
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd1_MASK                                      (0x1f << I3C0_DATA_BUFFER_THLD_CTRL__Rsvd1_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd1_SET(x)                                    (((x) & 0x1f ) << I3C0_DATA_BUFFER_THLD_CTRL__Rsvd1_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd1_CLEAR                                     (~I3C0_DATA_BUFFER_THLD_CTRL__Rsvd1_MASK)
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd1_RESET                                     0x0

/* Field RX_START_THLD definitions */
#define I3C0_DATA_BUFFER_THLD_CTRL__RX_START_THLD_POS                               24
#define I3C0_DATA_BUFFER_THLD_CTRL__RX_START_THLD_WIDTH                             3
#define I3C0_DATA_BUFFER_THLD_CTRL__RX_START_THLD_MASK                              (0x7 << I3C0_DATA_BUFFER_THLD_CTRL__RX_START_THLD_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__RX_START_THLD_SET(x)                            (((x) & 0x7 ) << I3C0_DATA_BUFFER_THLD_CTRL__RX_START_THLD_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__RX_START_THLD_CLEAR                             (~I3C0_DATA_BUFFER_THLD_CTRL__RX_START_THLD_MASK)
#define I3C0_DATA_BUFFER_THLD_CTRL__RX_START_THLD_RESET                             0x1

/* Field Rsvd definitions */
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd2_POS                                       19
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd2_WIDTH                                     5
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd2_MASK                                      (0x1f << I3C0_DATA_BUFFER_THLD_CTRL__Rsvd2_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd2_SET(x)                                    (((x) & 0x1f ) << I3C0_DATA_BUFFER_THLD_CTRL__Rsvd2_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd2_CLEAR                                     (~I3C0_DATA_BUFFER_THLD_CTRL__Rsvd2_MASK)
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd2_RESET                                     0x0

/* Field TX_START_THLD definitions */
#define I3C0_DATA_BUFFER_THLD_CTRL__TX_START_THLD_POS                               16
#define I3C0_DATA_BUFFER_THLD_CTRL__TX_START_THLD_WIDTH                             3
#define I3C0_DATA_BUFFER_THLD_CTRL__TX_START_THLD_MASK                              (0x7 << I3C0_DATA_BUFFER_THLD_CTRL__TX_START_THLD_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__TX_START_THLD_SET(x)                            (((x) & 0x7 ) << I3C0_DATA_BUFFER_THLD_CTRL__TX_START_THLD_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__TX_START_THLD_CLEAR                             (~I3C0_DATA_BUFFER_THLD_CTRL__TX_START_THLD_MASK)
#define I3C0_DATA_BUFFER_THLD_CTRL__TX_START_THLD_RESET                             0x1

/* Field Rsvd definitions */
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd3_POS                                       11
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd3_WIDTH                                     5
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd3_MASK                                      (0x1f << I3C0_DATA_BUFFER_THLD_CTRL__Rsvd3_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd3_SET(x)                                    (((x) & 0x1f ) << I3C0_DATA_BUFFER_THLD_CTRL__Rsvd3_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd3_CLEAR                                     (~I3C0_DATA_BUFFER_THLD_CTRL__Rsvd3_MASK)
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd3_RESET                                     0x0

/* Field RX_BUF_THLD definitions */
#define I3C0_DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_POS                                 8
#define I3C0_DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_WIDTH                               3
#define I3C0_DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_MASK                                (0x7 << I3C0_DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_SET(x)                              (((x) & 0x7 ) << I3C0_DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_CLEAR                               (~I3C0_DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_MASK)
#define I3C0_DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_RESET                               0x1

/* Field Rsvd definitions */
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd4_POS                                       3
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd4_WIDTH                                     5
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd4_MASK                                      (0x1f << I3C0_DATA_BUFFER_THLD_CTRL__Rsvd4_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd4_SET(x)                                    (((x) & 0x1f ) << I3C0_DATA_BUFFER_THLD_CTRL__Rsvd4_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd4_CLEAR                                     (~I3C0_DATA_BUFFER_THLD_CTRL__Rsvd4_MASK)
#define I3C0_DATA_BUFFER_THLD_CTRL__Rsvd4_RESET                                     0x0

/* Field TX_EMPTY_BUF_THLD definitions */
#define I3C0_DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_POS                           0
#define I3C0_DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_WIDTH                         3
#define I3C0_DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_MASK                          (0x7 << I3C0_DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_SET(x)                        (((x) & 0x7 ) << I3C0_DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_POS)
#define I3C0_DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_CLEAR                         (~I3C0_DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_MASK)
#define I3C0_DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_RESET                         0x1

/* Register IBI_QUEUE_CTRL */
#define I3C0_IBI_QUEUE_CTRL_OFFSET                                                  0x24
#define I3C0_IBI_QUEUE_CTRL_SIZE                                                    32
#define I3C0_IBI_QUEUE_CTRL_RESET                                                   0x0

/* Fields for register IBI_QUEUE_CTRL */

/* Field Rsvd definitions */
#define I3C0_IBI_QUEUE_CTRL__Rsvd1_POS                                              4
#define I3C0_IBI_QUEUE_CTRL__Rsvd1_WIDTH                                            28
#define I3C0_IBI_QUEUE_CTRL__Rsvd1_MASK                                             (0xfffffff << I3C0_IBI_QUEUE_CTRL__Rsvd1_POS)
#define I3C0_IBI_QUEUE_CTRL__Rsvd1_SET(x)                                           (((x) & 0xfffffff ) << I3C0_IBI_QUEUE_CTRL__Rsvd1_POS)
#define I3C0_IBI_QUEUE_CTRL__Rsvd1_CLEAR                                            (~I3C0_IBI_QUEUE_CTRL__Rsvd1_MASK)
#define I3C0_IBI_QUEUE_CTRL__Rsvd1_RESET                                            0x0

/* Field NOTIFY_SIR_REJECTED definitions */
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_POS                                3
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_WIDTH                              1
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_MASK                               (0x1 << I3C0_IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_POS)
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_SET(x)                             (((x) & 0x1 ) << I3C0_IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_POS)
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_CLEAR                              (~I3C0_IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_MASK)
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_RESET                              0x0

/* Field Rsvd definitions */
#define I3C0_IBI_QUEUE_CTRL__Rsvd2_POS                                              2
#define I3C0_IBI_QUEUE_CTRL__Rsvd2_WIDTH                                            1
#define I3C0_IBI_QUEUE_CTRL__Rsvd2_MASK                                             (0x1 << I3C0_IBI_QUEUE_CTRL__Rsvd2_POS)
#define I3C0_IBI_QUEUE_CTRL__Rsvd2_SET(x)                                           (((x) & 0x1 ) << I3C0_IBI_QUEUE_CTRL__Rsvd2_POS)
#define I3C0_IBI_QUEUE_CTRL__Rsvd2_CLEAR                                            (~I3C0_IBI_QUEUE_CTRL__Rsvd2_MASK)
#define I3C0_IBI_QUEUE_CTRL__Rsvd2_RESET                                            0x0

/* Field NOTIFY_MR_REJECTED definitions */
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_POS                                 1
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_WIDTH                               1
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_MASK                                (0x1 << I3C0_IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_POS)
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_SET(x)                              (((x) & 0x1 ) << I3C0_IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_POS)
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_CLEAR                               (~I3C0_IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_MASK)
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_RESET                               0x0

/* Field NOTIFY_HJ_REJECTED definitions */
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_POS                                 0
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_WIDTH                               1
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_MASK                                (0x1 << I3C0_IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_POS)
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_SET(x)                              (((x) & 0x1 ) << I3C0_IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_POS)
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_CLEAR                               (~I3C0_IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_MASK)
#define I3C0_IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_RESET                               0x0

/* Register RESET_CTRL */
#define I3C0_RESET_CTRL_OFFSET                                                      0x34
#define I3C0_RESET_CTRL_SIZE                                                        32
#define I3C0_RESET_CTRL_RESET                                                       0x0

/* Fields for register RESET_CTRL */

/* Field Rsvd definitions */
#define I3C0_RESET_CTRL__Rsvd_POS                                                   6
#define I3C0_RESET_CTRL__Rsvd_WIDTH                                                 26
#define I3C0_RESET_CTRL__Rsvd_MASK                                                  (0x3ffffff << I3C0_RESET_CTRL__Rsvd_POS)
#define I3C0_RESET_CTRL__Rsvd_SET(x)                                                (((x) & 0x3ffffff ) << I3C0_RESET_CTRL__Rsvd_POS)
#define I3C0_RESET_CTRL__Rsvd_CLEAR                                                 (~I3C0_RESET_CTRL__Rsvd_MASK)
#define I3C0_RESET_CTRL__Rsvd_RESET                                                 0x0

/* Field IBI_QUEUE_RST definitions */
#define I3C0_RESET_CTRL__IBI_QUEUE_RST_POS                                          5
#define I3C0_RESET_CTRL__IBI_QUEUE_RST_WIDTH                                        1
#define I3C0_RESET_CTRL__IBI_QUEUE_RST_MASK                                         (0x1 << I3C0_RESET_CTRL__IBI_QUEUE_RST_POS)
#define I3C0_RESET_CTRL__IBI_QUEUE_RST_SET(x)                                       (((x) & 0x1 ) << I3C0_RESET_CTRL__IBI_QUEUE_RST_POS)
#define I3C0_RESET_CTRL__IBI_QUEUE_RST_CLEAR                                        (~I3C0_RESET_CTRL__IBI_QUEUE_RST_MASK)
#define I3C0_RESET_CTRL__IBI_QUEUE_RST_RESET                                        0x0

/* Field RX_FIFO_RST definitions */
#define I3C0_RESET_CTRL__RX_FIFO_RST_POS                                            4
#define I3C0_RESET_CTRL__RX_FIFO_RST_WIDTH                                          1
#define I3C0_RESET_CTRL__RX_FIFO_RST_MASK                                           (0x1 << I3C0_RESET_CTRL__RX_FIFO_RST_POS)
#define I3C0_RESET_CTRL__RX_FIFO_RST_SET(x)                                         (((x) & 0x1 ) << I3C0_RESET_CTRL__RX_FIFO_RST_POS)
#define I3C0_RESET_CTRL__RX_FIFO_RST_CLEAR                                          (~I3C0_RESET_CTRL__RX_FIFO_RST_MASK)
#define I3C0_RESET_CTRL__RX_FIFO_RST_RESET                                          0x0

/* Field TX_FIFO_RST definitions */
#define I3C0_RESET_CTRL__TX_FIFO_RST_POS                                            3
#define I3C0_RESET_CTRL__TX_FIFO_RST_WIDTH                                          1
#define I3C0_RESET_CTRL__TX_FIFO_RST_MASK                                           (0x1 << I3C0_RESET_CTRL__TX_FIFO_RST_POS)
#define I3C0_RESET_CTRL__TX_FIFO_RST_SET(x)                                         (((x) & 0x1 ) << I3C0_RESET_CTRL__TX_FIFO_RST_POS)
#define I3C0_RESET_CTRL__TX_FIFO_RST_CLEAR                                          (~I3C0_RESET_CTRL__TX_FIFO_RST_MASK)
#define I3C0_RESET_CTRL__TX_FIFO_RST_RESET                                          0x0

/* Field RESP_QUEUE_RST definitions */
#define I3C0_RESET_CTRL__RESP_QUEUE_RST_POS                                         2
#define I3C0_RESET_CTRL__RESP_QUEUE_RST_WIDTH                                       1
#define I3C0_RESET_CTRL__RESP_QUEUE_RST_MASK                                        (0x1 << I3C0_RESET_CTRL__RESP_QUEUE_RST_POS)
#define I3C0_RESET_CTRL__RESP_QUEUE_RST_SET(x)                                      (((x) & 0x1 ) << I3C0_RESET_CTRL__RESP_QUEUE_RST_POS)
#define I3C0_RESET_CTRL__RESP_QUEUE_RST_CLEAR                                       (~I3C0_RESET_CTRL__RESP_QUEUE_RST_MASK)
#define I3C0_RESET_CTRL__RESP_QUEUE_RST_RESET                                       0x0

/* Field CMD_QUEUE_RST definitions */
#define I3C0_RESET_CTRL__CMD_QUEUE_RST_POS                                          1
#define I3C0_RESET_CTRL__CMD_QUEUE_RST_WIDTH                                        1
#define I3C0_RESET_CTRL__CMD_QUEUE_RST_MASK                                         (0x1 << I3C0_RESET_CTRL__CMD_QUEUE_RST_POS)
#define I3C0_RESET_CTRL__CMD_QUEUE_RST_SET(x)                                       (((x) & 0x1 ) << I3C0_RESET_CTRL__CMD_QUEUE_RST_POS)
#define I3C0_RESET_CTRL__CMD_QUEUE_RST_CLEAR                                        (~I3C0_RESET_CTRL__CMD_QUEUE_RST_MASK)
#define I3C0_RESET_CTRL__CMD_QUEUE_RST_RESET                                        0x0

/* Field SOFT_RST definitions */
#define I3C0_RESET_CTRL__SOFT_RST_POS                                               0
#define I3C0_RESET_CTRL__SOFT_RST_WIDTH                                             1
#define I3C0_RESET_CTRL__SOFT_RST_MASK                                              (0x1 << I3C0_RESET_CTRL__SOFT_RST_POS)
#define I3C0_RESET_CTRL__SOFT_RST_SET(x)                                            (((x) & 0x1 ) << I3C0_RESET_CTRL__SOFT_RST_POS)
#define I3C0_RESET_CTRL__SOFT_RST_CLEAR                                             (~I3C0_RESET_CTRL__SOFT_RST_MASK)
#define I3C0_RESET_CTRL__SOFT_RST_RESET                                             0x0

/* Register SLV_EVENT_STATUS */
#define I3C0_SLV_EVENT_STATUS_OFFSET                                                0x38
#define I3C0_SLV_EVENT_STATUS_SIZE                                                  32
#define I3C0_SLV_EVENT_STATUS_RESET                                                 0xb

/* Fields for register SLV_EVENT_STATUS */

/* Field Rsvd definitions */
#define I3C0_SLV_EVENT_STATUS__Rsvd1_POS                                            8
#define I3C0_SLV_EVENT_STATUS__Rsvd1_WIDTH                                          24
#define I3C0_SLV_EVENT_STATUS__Rsvd1_MASK                                           (0xffffff << I3C0_SLV_EVENT_STATUS__Rsvd1_POS)
#define I3C0_SLV_EVENT_STATUS__Rsvd1_SET(x)                                         (((x) & 0xffffff ) << I3C0_SLV_EVENT_STATUS__Rsvd1_POS)
#define I3C0_SLV_EVENT_STATUS__Rsvd1_CLEAR                                          (~I3C0_SLV_EVENT_STATUS__Rsvd1_MASK)
#define I3C0_SLV_EVENT_STATUS__Rsvd1_RESET                                          0x0

/* Field MWL_UPDATED definitions */
#define I3C0_SLV_EVENT_STATUS__MWL_UPDATED_POS                                      7
#define I3C0_SLV_EVENT_STATUS__MWL_UPDATED_WIDTH                                    1
#define I3C0_SLV_EVENT_STATUS__MWL_UPDATED_MASK                                     (0x1 << I3C0_SLV_EVENT_STATUS__MWL_UPDATED_POS)
#define I3C0_SLV_EVENT_STATUS__MWL_UPDATED_SET(x)                                   (((x) & 0x1 ) << I3C0_SLV_EVENT_STATUS__MWL_UPDATED_POS)
#define I3C0_SLV_EVENT_STATUS__MWL_UPDATED_CLEAR                                    (~I3C0_SLV_EVENT_STATUS__MWL_UPDATED_MASK)
#define I3C0_SLV_EVENT_STATUS__MWL_UPDATED_RESET                                    0x0

/* Field MRL_UPDATED definitions */
#define I3C0_SLV_EVENT_STATUS__MRL_UPDATED_POS                                      6
#define I3C0_SLV_EVENT_STATUS__MRL_UPDATED_WIDTH                                    1
#define I3C0_SLV_EVENT_STATUS__MRL_UPDATED_MASK                                     (0x1 << I3C0_SLV_EVENT_STATUS__MRL_UPDATED_POS)
#define I3C0_SLV_EVENT_STATUS__MRL_UPDATED_SET(x)                                   (((x) & 0x1 ) << I3C0_SLV_EVENT_STATUS__MRL_UPDATED_POS)
#define I3C0_SLV_EVENT_STATUS__MRL_UPDATED_CLEAR                                    (~I3C0_SLV_EVENT_STATUS__MRL_UPDATED_MASK)
#define I3C0_SLV_EVENT_STATUS__MRL_UPDATED_RESET                                    0x0

/* Field ACTIVITY_STATE definitions */
#define I3C0_SLV_EVENT_STATUS__ACTIVITY_STATE_POS                                   4
#define I3C0_SLV_EVENT_STATUS__ACTIVITY_STATE_WIDTH                                 2
#define I3C0_SLV_EVENT_STATUS__ACTIVITY_STATE_MASK                                  (0x3 << I3C0_SLV_EVENT_STATUS__ACTIVITY_STATE_POS)
#define I3C0_SLV_EVENT_STATUS__ACTIVITY_STATE_SET(x)                                (((x) & 0x3 ) << I3C0_SLV_EVENT_STATUS__ACTIVITY_STATE_POS)
#define I3C0_SLV_EVENT_STATUS__ACTIVITY_STATE_CLEAR                                 (~I3C0_SLV_EVENT_STATUS__ACTIVITY_STATE_MASK)
#define I3C0_SLV_EVENT_STATUS__ACTIVITY_STATE_RESET                                 0x0

/* Field HJ_EN definitions */
#define I3C0_SLV_EVENT_STATUS__HJ_EN_POS                                            3
#define I3C0_SLV_EVENT_STATUS__HJ_EN_WIDTH                                          1
#define I3C0_SLV_EVENT_STATUS__HJ_EN_MASK                                           (0x1 << I3C0_SLV_EVENT_STATUS__HJ_EN_POS)
#define I3C0_SLV_EVENT_STATUS__HJ_EN_SET(x)                                         (((x) & 0x1 ) << I3C0_SLV_EVENT_STATUS__HJ_EN_POS)
#define I3C0_SLV_EVENT_STATUS__HJ_EN_CLEAR                                          (~I3C0_SLV_EVENT_STATUS__HJ_EN_MASK)
#define I3C0_SLV_EVENT_STATUS__HJ_EN_RESET                                          0x1

/* Field Rsvd definitions */
#define I3C0_SLV_EVENT_STATUS__Rsvd2_POS                                            2
#define I3C0_SLV_EVENT_STATUS__Rsvd2_WIDTH                                          1
#define I3C0_SLV_EVENT_STATUS__Rsvd2_MASK                                           (0x1 << I3C0_SLV_EVENT_STATUS__Rsvd2_POS)
#define I3C0_SLV_EVENT_STATUS__Rsvd2_SET(x)                                         (((x) & 0x1 ) << I3C0_SLV_EVENT_STATUS__Rsvd2_POS)
#define I3C0_SLV_EVENT_STATUS__Rsvd2_CLEAR                                          (~I3C0_SLV_EVENT_STATUS__Rsvd2_MASK)
#define I3C0_SLV_EVENT_STATUS__Rsvd2_RESET                                          0x0

/* Field MR_EN definitions */
#define I3C0_SLV_EVENT_STATUS__MR_EN_POS                                            1
#define I3C0_SLV_EVENT_STATUS__MR_EN_WIDTH                                          1
#define I3C0_SLV_EVENT_STATUS__MR_EN_MASK                                           (0x1 << I3C0_SLV_EVENT_STATUS__MR_EN_POS)
#define I3C0_SLV_EVENT_STATUS__MR_EN_SET(x)                                         (((x) & 0x1 ) << I3C0_SLV_EVENT_STATUS__MR_EN_POS)
#define I3C0_SLV_EVENT_STATUS__MR_EN_CLEAR                                          (~I3C0_SLV_EVENT_STATUS__MR_EN_MASK)
#define I3C0_SLV_EVENT_STATUS__MR_EN_RESET                                          0x1

/* Field SIR_EN definitions */
#define I3C0_SLV_EVENT_STATUS__SIR_EN_POS                                           0
#define I3C0_SLV_EVENT_STATUS__SIR_EN_WIDTH                                         1
#define I3C0_SLV_EVENT_STATUS__SIR_EN_MASK                                          (0x1 << I3C0_SLV_EVENT_STATUS__SIR_EN_POS)
#define I3C0_SLV_EVENT_STATUS__SIR_EN_SET(x)                                        (((x) & 0x1 ) << I3C0_SLV_EVENT_STATUS__SIR_EN_POS)
#define I3C0_SLV_EVENT_STATUS__SIR_EN_CLEAR                                         (~I3C0_SLV_EVENT_STATUS__SIR_EN_MASK)
#define I3C0_SLV_EVENT_STATUS__SIR_EN_RESET                                         0x1

/* Register INTR_STATUS */
#define I3C0_INTR_STATUS_OFFSET                                                     0x3c
#define I3C0_INTR_STATUS_SIZE                                                       32
#define I3C0_INTR_STATUS_RESET                                                      0x0

/* Fields for register INTR_STATUS */

/* Field Rsvd definitions */
#define I3C0_INTR_STATUS__Rsvd1_POS                                                 14
#define I3C0_INTR_STATUS__Rsvd1_WIDTH                                               18
#define I3C0_INTR_STATUS__Rsvd1_MASK                                                (0x3ffff << I3C0_INTR_STATUS__Rsvd1_POS)
#define I3C0_INTR_STATUS__Rsvd1_SET(x)                                              (((x) & 0x3ffff ) << I3C0_INTR_STATUS__Rsvd1_POS)
#define I3C0_INTR_STATUS__Rsvd1_CLEAR                                               (~I3C0_INTR_STATUS__Rsvd1_MASK)
#define I3C0_INTR_STATUS__Rsvd1_RESET                                               0x0

/* Field BUSOWNER_UPDATED_STS definitions */
#define I3C0_INTR_STATUS__BUSOWNER_UPDATED_STS_POS                                  13
#define I3C0_INTR_STATUS__BUSOWNER_UPDATED_STS_WIDTH                                1
#define I3C0_INTR_STATUS__BUSOWNER_UPDATED_STS_MASK                                 (0x1 << I3C0_INTR_STATUS__BUSOWNER_UPDATED_STS_POS)
#define I3C0_INTR_STATUS__BUSOWNER_UPDATED_STS_SET(x)                               (((x) & 0x1 ) << I3C0_INTR_STATUS__BUSOWNER_UPDATED_STS_POS)
#define I3C0_INTR_STATUS__BUSOWNER_UPDATED_STS_CLEAR                                (~I3C0_INTR_STATUS__BUSOWNER_UPDATED_STS_MASK)
#define I3C0_INTR_STATUS__BUSOWNER_UPDATED_STS_RESET                                0x0

/* Field IBI_UPDATED_STS definitions */
#define I3C0_INTR_STATUS__IBI_UPDATED_STS_POS                                       12
#define I3C0_INTR_STATUS__IBI_UPDATED_STS_WIDTH                                     1
#define I3C0_INTR_STATUS__IBI_UPDATED_STS_MASK                                      (0x1 << I3C0_INTR_STATUS__IBI_UPDATED_STS_POS)
#define I3C0_INTR_STATUS__IBI_UPDATED_STS_SET(x)                                    (((x) & 0x1 ) << I3C0_INTR_STATUS__IBI_UPDATED_STS_POS)
#define I3C0_INTR_STATUS__IBI_UPDATED_STS_CLEAR                                     (~I3C0_INTR_STATUS__IBI_UPDATED_STS_MASK)
#define I3C0_INTR_STATUS__IBI_UPDATED_STS_RESET                                     0x0

/* Field READ_REQ_RECV_STS definitions */
#define I3C0_INTR_STATUS__READ_REQ_RECV_STS_POS                                     11
#define I3C0_INTR_STATUS__READ_REQ_RECV_STS_WIDTH                                   1
#define I3C0_INTR_STATUS__READ_REQ_RECV_STS_MASK                                    (0x1 << I3C0_INTR_STATUS__READ_REQ_RECV_STS_POS)
#define I3C0_INTR_STATUS__READ_REQ_RECV_STS_SET(x)                                  (((x) & 0x1 ) << I3C0_INTR_STATUS__READ_REQ_RECV_STS_POS)
#define I3C0_INTR_STATUS__READ_REQ_RECV_STS_CLEAR                                   (~I3C0_INTR_STATUS__READ_REQ_RECV_STS_MASK)
#define I3C0_INTR_STATUS__READ_REQ_RECV_STS_RESET                                   0x0

/* Field DEFSLV_STS definitions */
#define I3C0_INTR_STATUS__DEFSLV_STS_POS                                            10
#define I3C0_INTR_STATUS__DEFSLV_STS_WIDTH                                          1
#define I3C0_INTR_STATUS__DEFSLV_STS_MASK                                           (0x1 << I3C0_INTR_STATUS__DEFSLV_STS_POS)
#define I3C0_INTR_STATUS__DEFSLV_STS_SET(x)                                         (((x) & 0x1 ) << I3C0_INTR_STATUS__DEFSLV_STS_POS)
#define I3C0_INTR_STATUS__DEFSLV_STS_CLEAR                                          (~I3C0_INTR_STATUS__DEFSLV_STS_MASK)
#define I3C0_INTR_STATUS__DEFSLV_STS_RESET                                          0x0

/* Field TRANSFER_ERR_STS definitions */
#define I3C0_INTR_STATUS__TRANSFER_ERR_STS_POS                                      9
#define I3C0_INTR_STATUS__TRANSFER_ERR_STS_WIDTH                                    1
#define I3C0_INTR_STATUS__TRANSFER_ERR_STS_MASK                                     (0x1 << I3C0_INTR_STATUS__TRANSFER_ERR_STS_POS)
#define I3C0_INTR_STATUS__TRANSFER_ERR_STS_SET(x)                                   (((x) & 0x1 ) << I3C0_INTR_STATUS__TRANSFER_ERR_STS_POS)
#define I3C0_INTR_STATUS__TRANSFER_ERR_STS_CLEAR                                    (~I3C0_INTR_STATUS__TRANSFER_ERR_STS_MASK)
#define I3C0_INTR_STATUS__TRANSFER_ERR_STS_RESET                                    0x0

/* Field DYN_ADDR_ASSGN_STS definitions */
#define I3C0_INTR_STATUS__DYN_ADDR_ASSGN_STS_POS                                    8
#define I3C0_INTR_STATUS__DYN_ADDR_ASSGN_STS_WIDTH                                  1
#define I3C0_INTR_STATUS__DYN_ADDR_ASSGN_STS_MASK                                   (0x1 << I3C0_INTR_STATUS__DYN_ADDR_ASSGN_STS_POS)
#define I3C0_INTR_STATUS__DYN_ADDR_ASSGN_STS_SET(x)                                 (((x) & 0x1 ) << I3C0_INTR_STATUS__DYN_ADDR_ASSGN_STS_POS)
#define I3C0_INTR_STATUS__DYN_ADDR_ASSGN_STS_CLEAR                                  (~I3C0_INTR_STATUS__DYN_ADDR_ASSGN_STS_MASK)
#define I3C0_INTR_STATUS__DYN_ADDR_ASSGN_STS_RESET                                  0x0

/* Field Rsvd definitions */
#define I3C0_INTR_STATUS__Rsvd2_POS                                                 7
#define I3C0_INTR_STATUS__Rsvd2_WIDTH                                               1
#define I3C0_INTR_STATUS__Rsvd2_MASK                                                (0x1 << I3C0_INTR_STATUS__Rsvd2_POS)
#define I3C0_INTR_STATUS__Rsvd2_SET(x)                                              (((x) & 0x1 ) << I3C0_INTR_STATUS__Rsvd2_POS)
#define I3C0_INTR_STATUS__Rsvd2_CLEAR                                               (~I3C0_INTR_STATUS__Rsvd2_MASK)
#define I3C0_INTR_STATUS__Rsvd2_RESET                                               0x0

/* Field CCC_UPDATED_STS definitions */
#define I3C0_INTR_STATUS__CCC_UPDATED_STS_POS                                       6
#define I3C0_INTR_STATUS__CCC_UPDATED_STS_WIDTH                                     1
#define I3C0_INTR_STATUS__CCC_UPDATED_STS_MASK                                      (0x1 << I3C0_INTR_STATUS__CCC_UPDATED_STS_POS)
#define I3C0_INTR_STATUS__CCC_UPDATED_STS_SET(x)                                    (((x) & 0x1 ) << I3C0_INTR_STATUS__CCC_UPDATED_STS_POS)
#define I3C0_INTR_STATUS__CCC_UPDATED_STS_CLEAR                                     (~I3C0_INTR_STATUS__CCC_UPDATED_STS_MASK)
#define I3C0_INTR_STATUS__CCC_UPDATED_STS_RESET                                     0x0

/* Field TRANSFER_ABORT_STS definitions */
#define I3C0_INTR_STATUS__TRANSFER_ABORT_STS_POS                                    5
#define I3C0_INTR_STATUS__TRANSFER_ABORT_STS_WIDTH                                  1
#define I3C0_INTR_STATUS__TRANSFER_ABORT_STS_MASK                                   (0x1 << I3C0_INTR_STATUS__TRANSFER_ABORT_STS_POS)
#define I3C0_INTR_STATUS__TRANSFER_ABORT_STS_SET(x)                                 (((x) & 0x1 ) << I3C0_INTR_STATUS__TRANSFER_ABORT_STS_POS)
#define I3C0_INTR_STATUS__TRANSFER_ABORT_STS_CLEAR                                  (~I3C0_INTR_STATUS__TRANSFER_ABORT_STS_MASK)
#define I3C0_INTR_STATUS__TRANSFER_ABORT_STS_RESET                                  0x0

/* Field RESP_READY_STS definitions */
#define I3C0_INTR_STATUS__RESP_READY_STS_POS                                        4
#define I3C0_INTR_STATUS__RESP_READY_STS_WIDTH                                      1
#define I3C0_INTR_STATUS__RESP_READY_STS_MASK                                       (0x1 << I3C0_INTR_STATUS__RESP_READY_STS_POS)
#define I3C0_INTR_STATUS__RESP_READY_STS_SET(x)                                     (((x) & 0x1 ) << I3C0_INTR_STATUS__RESP_READY_STS_POS)
#define I3C0_INTR_STATUS__RESP_READY_STS_CLEAR                                      (~I3C0_INTR_STATUS__RESP_READY_STS_MASK)
#define I3C0_INTR_STATUS__RESP_READY_STS_RESET                                      0x0

/* Field CMD_QUEUE_READY_STS definitions */
#define I3C0_INTR_STATUS__CMD_QUEUE_READY_STS_POS                                   3
#define I3C0_INTR_STATUS__CMD_QUEUE_READY_STS_WIDTH                                 1
#define I3C0_INTR_STATUS__CMD_QUEUE_READY_STS_MASK                                  (0x1 << I3C0_INTR_STATUS__CMD_QUEUE_READY_STS_POS)
#define I3C0_INTR_STATUS__CMD_QUEUE_READY_STS_SET(x)                                (((x) & 0x1 ) << I3C0_INTR_STATUS__CMD_QUEUE_READY_STS_POS)
#define I3C0_INTR_STATUS__CMD_QUEUE_READY_STS_CLEAR                                 (~I3C0_INTR_STATUS__CMD_QUEUE_READY_STS_MASK)
#define I3C0_INTR_STATUS__CMD_QUEUE_READY_STS_RESET                                 0x0

/* Field IBI_THLD_STS definitions */
#define I3C0_INTR_STATUS__IBI_THLD_STS_POS                                          2
#define I3C0_INTR_STATUS__IBI_THLD_STS_WIDTH                                        1
#define I3C0_INTR_STATUS__IBI_THLD_STS_MASK                                         (0x1 << I3C0_INTR_STATUS__IBI_THLD_STS_POS)
#define I3C0_INTR_STATUS__IBI_THLD_STS_SET(x)                                       (((x) & 0x1 ) << I3C0_INTR_STATUS__IBI_THLD_STS_POS)
#define I3C0_INTR_STATUS__IBI_THLD_STS_CLEAR                                        (~I3C0_INTR_STATUS__IBI_THLD_STS_MASK)
#define I3C0_INTR_STATUS__IBI_THLD_STS_RESET                                        0x0

/* Field RX_THLD_STS definitions */
#define I3C0_INTR_STATUS__RX_THLD_STS_POS                                           1
#define I3C0_INTR_STATUS__RX_THLD_STS_WIDTH                                         1
#define I3C0_INTR_STATUS__RX_THLD_STS_MASK                                          (0x1 << I3C0_INTR_STATUS__RX_THLD_STS_POS)
#define I3C0_INTR_STATUS__RX_THLD_STS_SET(x)                                        (((x) & 0x1 ) << I3C0_INTR_STATUS__RX_THLD_STS_POS)
#define I3C0_INTR_STATUS__RX_THLD_STS_CLEAR                                         (~I3C0_INTR_STATUS__RX_THLD_STS_MASK)
#define I3C0_INTR_STATUS__RX_THLD_STS_RESET                                         0x0

/* Field TX_THLD_STS definitions */
#define I3C0_INTR_STATUS__TX_THLD_STS_POS                                           0
#define I3C0_INTR_STATUS__TX_THLD_STS_WIDTH                                         1
#define I3C0_INTR_STATUS__TX_THLD_STS_MASK                                          (0x1 << I3C0_INTR_STATUS__TX_THLD_STS_POS)
#define I3C0_INTR_STATUS__TX_THLD_STS_SET(x)                                        (((x) & 0x1 ) << I3C0_INTR_STATUS__TX_THLD_STS_POS)
#define I3C0_INTR_STATUS__TX_THLD_STS_CLEAR                                         (~I3C0_INTR_STATUS__TX_THLD_STS_MASK)
#define I3C0_INTR_STATUS__TX_THLD_STS_RESET                                         0x0

/* Register INTR_STATUS_EN */
#define I3C0_INTR_STATUS_EN_OFFSET                                                  0x40
#define I3C0_INTR_STATUS_EN_SIZE                                                    32
#define I3C0_INTR_STATUS_EN_RESET                                                   0x0

/* Fields for register INTR_STATUS_EN */

/* Field Rsvd definitions */
#define I3C0_INTR_STATUS_EN__Rsvd1_POS                                              14
#define I3C0_INTR_STATUS_EN__Rsvd1_WIDTH                                            18
#define I3C0_INTR_STATUS_EN__Rsvd1_MASK                                             (0x3ffff << I3C0_INTR_STATUS_EN__Rsvd1_POS)
#define I3C0_INTR_STATUS_EN__Rsvd1_SET(x)                                           (((x) & 0x3ffff ) << I3C0_INTR_STATUS_EN__Rsvd1_POS)
#define I3C0_INTR_STATUS_EN__Rsvd1_CLEAR                                            (~I3C0_INTR_STATUS_EN__Rsvd1_MASK)
#define I3C0_INTR_STATUS_EN__Rsvd1_RESET                                            0x0

/* Field BUSOWNER_UPDATED_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_POS                            13
#define I3C0_INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_WIDTH                          1
#define I3C0_INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_MASK                           (0x1 << I3C0_INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_SET(x)                         (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_CLEAR                          (~I3C0_INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_RESET                          0x0

/* Field IBI_UPDATED_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__IBI_UPDATED_STS_EN_POS                                 12
#define I3C0_INTR_STATUS_EN__IBI_UPDATED_STS_EN_WIDTH                               1
#define I3C0_INTR_STATUS_EN__IBI_UPDATED_STS_EN_MASK                                (0x1 << I3C0_INTR_STATUS_EN__IBI_UPDATED_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__IBI_UPDATED_STS_EN_SET(x)                              (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__IBI_UPDATED_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__IBI_UPDATED_STS_EN_CLEAR                               (~I3C0_INTR_STATUS_EN__IBI_UPDATED_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__IBI_UPDATED_STS_EN_RESET                               0x0

/* Field READ_REQ_RECV_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__READ_REQ_RECV_STS_EN_POS                               11
#define I3C0_INTR_STATUS_EN__READ_REQ_RECV_STS_EN_WIDTH                             1
#define I3C0_INTR_STATUS_EN__READ_REQ_RECV_STS_EN_MASK                              (0x1 << I3C0_INTR_STATUS_EN__READ_REQ_RECV_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__READ_REQ_RECV_STS_EN_SET(x)                            (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__READ_REQ_RECV_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__READ_REQ_RECV_STS_EN_CLEAR                             (~I3C0_INTR_STATUS_EN__READ_REQ_RECV_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__READ_REQ_RECV_STS_EN_RESET                             0x0

/* Field DEFSLV_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__DEFSLV_STS_EN_POS                                      10
#define I3C0_INTR_STATUS_EN__DEFSLV_STS_EN_WIDTH                                    1
#define I3C0_INTR_STATUS_EN__DEFSLV_STS_EN_MASK                                     (0x1 << I3C0_INTR_STATUS_EN__DEFSLV_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__DEFSLV_STS_EN_SET(x)                                   (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__DEFSLV_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__DEFSLV_STS_EN_CLEAR                                    (~I3C0_INTR_STATUS_EN__DEFSLV_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__DEFSLV_STS_EN_RESET                                    0x0

/* Field TRANSFER_ERR_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__TRANSFER_ERR_STS_EN_POS                                9
#define I3C0_INTR_STATUS_EN__TRANSFER_ERR_STS_EN_WIDTH                              1
#define I3C0_INTR_STATUS_EN__TRANSFER_ERR_STS_EN_MASK                               (0x1 << I3C0_INTR_STATUS_EN__TRANSFER_ERR_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__TRANSFER_ERR_STS_EN_SET(x)                             (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__TRANSFER_ERR_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__TRANSFER_ERR_STS_EN_CLEAR                              (~I3C0_INTR_STATUS_EN__TRANSFER_ERR_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__TRANSFER_ERR_STS_EN_RESET                              0x0

/* Field DYN_ADDR_ASSGN_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_POS                              8
#define I3C0_INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_WIDTH                            1
#define I3C0_INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_MASK                             (0x1 << I3C0_INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_SET(x)                           (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_CLEAR                            (~I3C0_INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_RESET                            0x0

/* Field Rsvd definitions */
#define I3C0_INTR_STATUS_EN__Rsvd2_POS                                              7
#define I3C0_INTR_STATUS_EN__Rsvd2_WIDTH                                            1
#define I3C0_INTR_STATUS_EN__Rsvd2_MASK                                             (0x1 << I3C0_INTR_STATUS_EN__Rsvd2_POS)
#define I3C0_INTR_STATUS_EN__Rsvd2_SET(x)                                           (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__Rsvd2_POS)
#define I3C0_INTR_STATUS_EN__Rsvd2_CLEAR                                            (~I3C0_INTR_STATUS_EN__Rsvd2_MASK)
#define I3C0_INTR_STATUS_EN__Rsvd2_RESET                                            0x0

/* Field CCC_UPDATED_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__CCC_UPDATED_STS_EN_POS                                 6
#define I3C0_INTR_STATUS_EN__CCC_UPDATED_STS_EN_WIDTH                               1
#define I3C0_INTR_STATUS_EN__CCC_UPDATED_STS_EN_MASK                                (0x1 << I3C0_INTR_STATUS_EN__CCC_UPDATED_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__CCC_UPDATED_STS_EN_SET(x)                              (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__CCC_UPDATED_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__CCC_UPDATED_STS_EN_CLEAR                               (~I3C0_INTR_STATUS_EN__CCC_UPDATED_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__CCC_UPDATED_STS_EN_RESET                               0x0

/* Field TRANSFER_ABORT_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_POS                              5
#define I3C0_INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_WIDTH                            1
#define I3C0_INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_MASK                             (0x1 << I3C0_INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_SET(x)                           (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_CLEAR                            (~I3C0_INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_RESET                            0x0

/* Field RESP_READY_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__RESP_READY_STS_EN_POS                                  4
#define I3C0_INTR_STATUS_EN__RESP_READY_STS_EN_WIDTH                                1
#define I3C0_INTR_STATUS_EN__RESP_READY_STS_EN_MASK                                 (0x1 << I3C0_INTR_STATUS_EN__RESP_READY_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__RESP_READY_STS_EN_SET(x)                               (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__RESP_READY_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__RESP_READY_STS_EN_CLEAR                                (~I3C0_INTR_STATUS_EN__RESP_READY_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__RESP_READY_STS_EN_RESET                                0x0

/* Field CMD_QUEUE_READY_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_POS                             3
#define I3C0_INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_WIDTH                           1
#define I3C0_INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_MASK                            (0x1 << I3C0_INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_SET(x)                          (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_CLEAR                           (~I3C0_INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_RESET                           0x0

/* Field IBI_THLD_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__IBI_THLD_STS_EN_POS                                    2
#define I3C0_INTR_STATUS_EN__IBI_THLD_STS_EN_WIDTH                                  1
#define I3C0_INTR_STATUS_EN__IBI_THLD_STS_EN_MASK                                   (0x1 << I3C0_INTR_STATUS_EN__IBI_THLD_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__IBI_THLD_STS_EN_SET(x)                                 (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__IBI_THLD_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__IBI_THLD_STS_EN_CLEAR                                  (~I3C0_INTR_STATUS_EN__IBI_THLD_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__IBI_THLD_STS_EN_RESET                                  0x0

/* Field RX_THLD_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__RX_THLD_STS_EN_POS                                     1
#define I3C0_INTR_STATUS_EN__RX_THLD_STS_EN_WIDTH                                   1
#define I3C0_INTR_STATUS_EN__RX_THLD_STS_EN_MASK                                    (0x1 << I3C0_INTR_STATUS_EN__RX_THLD_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__RX_THLD_STS_EN_SET(x)                                  (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__RX_THLD_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__RX_THLD_STS_EN_CLEAR                                   (~I3C0_INTR_STATUS_EN__RX_THLD_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__RX_THLD_STS_EN_RESET                                   0x0

/* Field TX_THLD_STS_EN definitions */
#define I3C0_INTR_STATUS_EN__TX_THLD_STS_EN_POS                                     0
#define I3C0_INTR_STATUS_EN__TX_THLD_STS_EN_WIDTH                                   1
#define I3C0_INTR_STATUS_EN__TX_THLD_STS_EN_MASK                                    (0x1 << I3C0_INTR_STATUS_EN__TX_THLD_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__TX_THLD_STS_EN_SET(x)                                  (((x) & 0x1 ) << I3C0_INTR_STATUS_EN__TX_THLD_STS_EN_POS)
#define I3C0_INTR_STATUS_EN__TX_THLD_STS_EN_CLEAR                                   (~I3C0_INTR_STATUS_EN__TX_THLD_STS_EN_MASK)
#define I3C0_INTR_STATUS_EN__TX_THLD_STS_EN_RESET                                   0x0

/* Register INTR_SIGNAL_EN */
#define I3C0_INTR_SIGNAL_EN_OFFSET                                                  0x44
#define I3C0_INTR_SIGNAL_EN_SIZE                                                    32
#define I3C0_INTR_SIGNAL_EN_RESET                                                   0x0

/* Fields for register INTR_SIGNAL_EN */

/* Field Rsvd definitions */
#define I3C0_INTR_SIGNAL_EN__Rsvd1_POS                                              14
#define I3C0_INTR_SIGNAL_EN__Rsvd1_WIDTH                                            18
#define I3C0_INTR_SIGNAL_EN__Rsvd1_MASK                                             (0x3ffff << I3C0_INTR_SIGNAL_EN__Rsvd1_POS)
#define I3C0_INTR_SIGNAL_EN__Rsvd1_SET(x)                                           (((x) & 0x3ffff ) << I3C0_INTR_SIGNAL_EN__Rsvd1_POS)
#define I3C0_INTR_SIGNAL_EN__Rsvd1_CLEAR                                            (~I3C0_INTR_SIGNAL_EN__Rsvd1_MASK)
#define I3C0_INTR_SIGNAL_EN__Rsvd1_RESET                                            0x0

/* Field BUSOWNER_UPDATED_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_POS                         13
#define I3C0_INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_WIDTH                       1
#define I3C0_INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_MASK                        (0x1 << I3C0_INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_SET(x)                      (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_CLEAR                       (~I3C0_INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_RESET                       0x0

/* Field IBI_UPDATED_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_POS                              12
#define I3C0_INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_WIDTH                            1
#define I3C0_INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_MASK                             (0x1 << I3C0_INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_SET(x)                           (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_CLEAR                            (~I3C0_INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_RESET                            0x0

/* Field READ_REQ_RECV_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_POS                            11
#define I3C0_INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_WIDTH                          1
#define I3C0_INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_MASK                           (0x1 << I3C0_INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_SET(x)                         (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_CLEAR                          (~I3C0_INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_RESET                          0x0

/* Field DEFSLV_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_POS                                   10
#define I3C0_INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_WIDTH                                 1
#define I3C0_INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_MASK                                  (0x1 << I3C0_INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_SET(x)                                (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_CLEAR                                 (~I3C0_INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_RESET                                 0x0

/* Field TRANSFER_ERR_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_POS                             9
#define I3C0_INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_WIDTH                           1
#define I3C0_INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_MASK                            (0x1 << I3C0_INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_SET(x)                          (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_CLEAR                           (~I3C0_INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_RESET                           0x0

/* Field DYN_ADDR_ASSGN_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_POS                           8
#define I3C0_INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_WIDTH                         1
#define I3C0_INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_MASK                          (0x1 << I3C0_INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_SET(x)                        (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_CLEAR                         (~I3C0_INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_RESET                         0x0

/* Field Rsvd definitions */
#define I3C0_INTR_SIGNAL_EN__Rsvd2_POS                                              7
#define I3C0_INTR_SIGNAL_EN__Rsvd2_WIDTH                                            1
#define I3C0_INTR_SIGNAL_EN__Rsvd2_MASK                                             (0x1 << I3C0_INTR_SIGNAL_EN__Rsvd2_POS)
#define I3C0_INTR_SIGNAL_EN__Rsvd2_SET(x)                                           (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__Rsvd2_POS)
#define I3C0_INTR_SIGNAL_EN__Rsvd2_CLEAR                                            (~I3C0_INTR_SIGNAL_EN__Rsvd2_MASK)
#define I3C0_INTR_SIGNAL_EN__Rsvd2_RESET                                            0x0

/* Field CCC_UPDATED_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_POS                              6
#define I3C0_INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_WIDTH                            1
#define I3C0_INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_MASK                             (0x1 << I3C0_INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_SET(x)                           (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_CLEAR                            (~I3C0_INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_RESET                            0x0

/* Field TRANSFER_ABORT_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_POS                           5
#define I3C0_INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_WIDTH                         1
#define I3C0_INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_MASK                          (0x1 << I3C0_INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_SET(x)                        (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_CLEAR                         (~I3C0_INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_RESET                         0x0

/* Field RESP_READY_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_POS                               4
#define I3C0_INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_WIDTH                             1
#define I3C0_INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_MASK                              (0x1 << I3C0_INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_SET(x)                            (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_CLEAR                             (~I3C0_INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_RESET                             0x0

/* Field CMD_QUEUE_READY_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_POS                          3
#define I3C0_INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_WIDTH                        1
#define I3C0_INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_MASK                         (0x1 << I3C0_INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_SET(x)                       (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_CLEAR                        (~I3C0_INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_RESET                        0x0

/* Field IBI_THLD_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_POS                                 2
#define I3C0_INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_WIDTH                               1
#define I3C0_INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_MASK                                (0x1 << I3C0_INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_SET(x)                              (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_CLEAR                               (~I3C0_INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_RESET                               0x0

/* Field RX_THLD_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_POS                                  1
#define I3C0_INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_WIDTH                                1
#define I3C0_INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK                                 (0x1 << I3C0_INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_SET(x)                               (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_CLEAR                                (~I3C0_INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_RESET                                0x0

/* Field TX_THLD_SIGNAL_EN definitions */
#define I3C0_INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_POS                                  0
#define I3C0_INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_WIDTH                                1
#define I3C0_INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK                                 (0x1 << I3C0_INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_SET(x)                               (((x) & 0x1 ) << I3C0_INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_POS)
#define I3C0_INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_CLEAR                                (~I3C0_INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK)
#define I3C0_INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_RESET                                0x0

/* Register INTR_FORCE */
#define I3C0_INTR_FORCE_OFFSET                                                      0x48
#define I3C0_INTR_FORCE_SIZE                                                        32
#define I3C0_INTR_FORCE_RESET                                                       0x0

/* Fields for register INTR_FORCE */

/* Field Rsvd definitions */
#define I3C0_INTR_FORCE__Rsvd1_POS                                                  14
#define I3C0_INTR_FORCE__Rsvd1_WIDTH                                                18
#define I3C0_INTR_FORCE__Rsvd1_MASK                                                 (0x3ffff << I3C0_INTR_FORCE__Rsvd1_POS)
#define I3C0_INTR_FORCE__Rsvd1_SET(x)                                               (((x) & 0x3ffff ) << I3C0_INTR_FORCE__Rsvd1_POS)
#define I3C0_INTR_FORCE__Rsvd1_CLEAR                                                (~I3C0_INTR_FORCE__Rsvd1_MASK)
#define I3C0_INTR_FORCE__Rsvd1_RESET                                                0x0

/* Field BUSOWNER_UPDATED_FORCE_EN definitions */
#define I3C0_INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_POS                              13
#define I3C0_INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_WIDTH                            1
#define I3C0_INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_MASK                             (0x1 << I3C0_INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_POS)
#define I3C0_INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_SET(x)                           (((x) & 0x1 ) << I3C0_INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_POS)
#define I3C0_INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_CLEAR                            (~I3C0_INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__BUSOWNER_UPDATED_FORCE_EN_RESET                            0x0

/* Field IBI_UPDATED_FORCE_EN definitions */
#define I3C0_INTR_FORCE__IBI_UPDATED_FORCE_EN_POS                                   12
#define I3C0_INTR_FORCE__IBI_UPDATED_FORCE_EN_WIDTH                                 1
#define I3C0_INTR_FORCE__IBI_UPDATED_FORCE_EN_MASK                                  (0x1 << I3C0_INTR_FORCE__IBI_UPDATED_FORCE_EN_POS)
#define I3C0_INTR_FORCE__IBI_UPDATED_FORCE_EN_SET(x)                                (((x) & 0x1 ) << I3C0_INTR_FORCE__IBI_UPDATED_FORCE_EN_POS)
#define I3C0_INTR_FORCE__IBI_UPDATED_FORCE_EN_CLEAR                                 (~I3C0_INTR_FORCE__IBI_UPDATED_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__IBI_UPDATED_FORCE_EN_RESET                                 0x0

/* Field READ_REQ_FORCE_EN definitions */
#define I3C0_INTR_FORCE__READ_REQ_FORCE_EN_POS                                      11
#define I3C0_INTR_FORCE__READ_REQ_FORCE_EN_WIDTH                                    1
#define I3C0_INTR_FORCE__READ_REQ_FORCE_EN_MASK                                     (0x1 << I3C0_INTR_FORCE__READ_REQ_FORCE_EN_POS)
#define I3C0_INTR_FORCE__READ_REQ_FORCE_EN_SET(x)                                   (((x) & 0x1 ) << I3C0_INTR_FORCE__READ_REQ_FORCE_EN_POS)
#define I3C0_INTR_FORCE__READ_REQ_FORCE_EN_CLEAR                                    (~I3C0_INTR_FORCE__READ_REQ_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__READ_REQ_FORCE_EN_RESET                                    0x0

/* Field DEFSLV_FORCE_EN definitions */
#define I3C0_INTR_FORCE__DEFSLV_FORCE_EN_POS                                        10
#define I3C0_INTR_FORCE__DEFSLV_FORCE_EN_WIDTH                                      1
#define I3C0_INTR_FORCE__DEFSLV_FORCE_EN_MASK                                       (0x1 << I3C0_INTR_FORCE__DEFSLV_FORCE_EN_POS)
#define I3C0_INTR_FORCE__DEFSLV_FORCE_EN_SET(x)                                     (((x) & 0x1 ) << I3C0_INTR_FORCE__DEFSLV_FORCE_EN_POS)
#define I3C0_INTR_FORCE__DEFSLV_FORCE_EN_CLEAR                                      (~I3C0_INTR_FORCE__DEFSLV_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__DEFSLV_FORCE_EN_RESET                                      0x0

/* Field TRANSFER_ERR_FORCE_EN definitions */
#define I3C0_INTR_FORCE__TRANSFER_ERR_FORCE_EN_POS                                  9
#define I3C0_INTR_FORCE__TRANSFER_ERR_FORCE_EN_WIDTH                                1
#define I3C0_INTR_FORCE__TRANSFER_ERR_FORCE_EN_MASK                                 (0x1 << I3C0_INTR_FORCE__TRANSFER_ERR_FORCE_EN_POS)
#define I3C0_INTR_FORCE__TRANSFER_ERR_FORCE_EN_SET(x)                               (((x) & 0x1 ) << I3C0_INTR_FORCE__TRANSFER_ERR_FORCE_EN_POS)
#define I3C0_INTR_FORCE__TRANSFER_ERR_FORCE_EN_CLEAR                                (~I3C0_INTR_FORCE__TRANSFER_ERR_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__TRANSFER_ERR_FORCE_EN_RESET                                0x0

/* Field DYN_ADDR_ASSGN_FORCE_EN definitions */
#define I3C0_INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_POS                                8
#define I3C0_INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_WIDTH                              1
#define I3C0_INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_MASK                               (0x1 << I3C0_INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_POS)
#define I3C0_INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_SET(x)                             (((x) & 0x1 ) << I3C0_INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_POS)
#define I3C0_INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_CLEAR                              (~I3C0_INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__DYN_ADDR_ASSGN_FORCE_EN_RESET                              0x0

/* Field Rsvd definitions */
#define I3C0_INTR_FORCE__Rsvd2_POS                                                  7
#define I3C0_INTR_FORCE__Rsvd2_WIDTH                                                1
#define I3C0_INTR_FORCE__Rsvd2_MASK                                                 (0x1 << I3C0_INTR_FORCE__Rsvd2_POS)
#define I3C0_INTR_FORCE__Rsvd2_SET(x)                                               (((x) & 0x1 ) << I3C0_INTR_FORCE__Rsvd2_POS)
#define I3C0_INTR_FORCE__Rsvd2_CLEAR                                                (~I3C0_INTR_FORCE__Rsvd2_MASK)
#define I3C0_INTR_FORCE__Rsvd2_RESET                                                0x0

/* Field CCC_UPDATED_FORCE_EN definitions */
#define I3C0_INTR_FORCE__CCC_UPDATED_FORCE_EN_POS                                   6
#define I3C0_INTR_FORCE__CCC_UPDATED_FORCE_EN_WIDTH                                 1
#define I3C0_INTR_FORCE__CCC_UPDATED_FORCE_EN_MASK                                  (0x1 << I3C0_INTR_FORCE__CCC_UPDATED_FORCE_EN_POS)
#define I3C0_INTR_FORCE__CCC_UPDATED_FORCE_EN_SET(x)                                (((x) & 0x1 ) << I3C0_INTR_FORCE__CCC_UPDATED_FORCE_EN_POS)
#define I3C0_INTR_FORCE__CCC_UPDATED_FORCE_EN_CLEAR                                 (~I3C0_INTR_FORCE__CCC_UPDATED_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__CCC_UPDATED_FORCE_EN_RESET                                 0x0

/* Field TRANSFER_ABORT_FORCE_EN definitions */
#define I3C0_INTR_FORCE__TRANSFER_ABORT_FORCE_EN_POS                                5
#define I3C0_INTR_FORCE__TRANSFER_ABORT_FORCE_EN_WIDTH                              1
#define I3C0_INTR_FORCE__TRANSFER_ABORT_FORCE_EN_MASK                               (0x1 << I3C0_INTR_FORCE__TRANSFER_ABORT_FORCE_EN_POS)
#define I3C0_INTR_FORCE__TRANSFER_ABORT_FORCE_EN_SET(x)                             (((x) & 0x1 ) << I3C0_INTR_FORCE__TRANSFER_ABORT_FORCE_EN_POS)
#define I3C0_INTR_FORCE__TRANSFER_ABORT_FORCE_EN_CLEAR                              (~I3C0_INTR_FORCE__TRANSFER_ABORT_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__TRANSFER_ABORT_FORCE_EN_RESET                              0x0

/* Field RESP_READY_FORCE_EN definitions */
#define I3C0_INTR_FORCE__RESP_READY_FORCE_EN_POS                                    4
#define I3C0_INTR_FORCE__RESP_READY_FORCE_EN_WIDTH                                  1
#define I3C0_INTR_FORCE__RESP_READY_FORCE_EN_MASK                                   (0x1 << I3C0_INTR_FORCE__RESP_READY_FORCE_EN_POS)
#define I3C0_INTR_FORCE__RESP_READY_FORCE_EN_SET(x)                                 (((x) & 0x1 ) << I3C0_INTR_FORCE__RESP_READY_FORCE_EN_POS)
#define I3C0_INTR_FORCE__RESP_READY_FORCE_EN_CLEAR                                  (~I3C0_INTR_FORCE__RESP_READY_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__RESP_READY_FORCE_EN_RESET                                  0x0

/* Field CMD_QUEUE_READY_FORCE_EN definitions */
#define I3C0_INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_POS                               3
#define I3C0_INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_WIDTH                             1
#define I3C0_INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_MASK                              (0x1 << I3C0_INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_POS)
#define I3C0_INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_SET(x)                            (((x) & 0x1 ) << I3C0_INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_POS)
#define I3C0_INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_CLEAR                             (~I3C0_INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__CMD_QUEUE_READY_FORCE_EN_RESET                             0x0

/* Field IBI_THLD_FORCE_EN definitions */
#define I3C0_INTR_FORCE__IBI_THLD_FORCE_EN_POS                                      2
#define I3C0_INTR_FORCE__IBI_THLD_FORCE_EN_WIDTH                                    1
#define I3C0_INTR_FORCE__IBI_THLD_FORCE_EN_MASK                                     (0x1 << I3C0_INTR_FORCE__IBI_THLD_FORCE_EN_POS)
#define I3C0_INTR_FORCE__IBI_THLD_FORCE_EN_SET(x)                                   (((x) & 0x1 ) << I3C0_INTR_FORCE__IBI_THLD_FORCE_EN_POS)
#define I3C0_INTR_FORCE__IBI_THLD_FORCE_EN_CLEAR                                    (~I3C0_INTR_FORCE__IBI_THLD_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__IBI_THLD_FORCE_EN_RESET                                    0x0

/* Field RX_THLD_FORCE_EN definitions */
#define I3C0_INTR_FORCE__RX_THLD_FORCE_EN_POS                                       1
#define I3C0_INTR_FORCE__RX_THLD_FORCE_EN_WIDTH                                     1
#define I3C0_INTR_FORCE__RX_THLD_FORCE_EN_MASK                                      (0x1 << I3C0_INTR_FORCE__RX_THLD_FORCE_EN_POS)
#define I3C0_INTR_FORCE__RX_THLD_FORCE_EN_SET(x)                                    (((x) & 0x1 ) << I3C0_INTR_FORCE__RX_THLD_FORCE_EN_POS)
#define I3C0_INTR_FORCE__RX_THLD_FORCE_EN_CLEAR                                     (~I3C0_INTR_FORCE__RX_THLD_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__RX_THLD_FORCE_EN_RESET                                     0x0

/* Field TX_THLD_FORCE_EN definitions */
#define I3C0_INTR_FORCE__TX_THLD_FORCE_EN_POS                                       0
#define I3C0_INTR_FORCE__TX_THLD_FORCE_EN_WIDTH                                     1
#define I3C0_INTR_FORCE__TX_THLD_FORCE_EN_MASK                                      (0x1 << I3C0_INTR_FORCE__TX_THLD_FORCE_EN_POS)
#define I3C0_INTR_FORCE__TX_THLD_FORCE_EN_SET(x)                                    (((x) & 0x1 ) << I3C0_INTR_FORCE__TX_THLD_FORCE_EN_POS)
#define I3C0_INTR_FORCE__TX_THLD_FORCE_EN_CLEAR                                     (~I3C0_INTR_FORCE__TX_THLD_FORCE_EN_MASK)
#define I3C0_INTR_FORCE__TX_THLD_FORCE_EN_RESET                                     0x0

/* Register QUEUE_STATUS_LEVEL */
#define I3C0_QUEUE_STATUS_LEVEL_OFFSET                                              0x4c
#define I3C0_QUEUE_STATUS_LEVEL_SIZE                                                32
#define I3C0_QUEUE_STATUS_LEVEL_RESET                                               0x8

/* Fields for register QUEUE_STATUS_LEVEL */

/* Field Rsvd definitions */
#define I3C0_QUEUE_STATUS_LEVEL__Rsvd_POS                                           29
#define I3C0_QUEUE_STATUS_LEVEL__Rsvd_WIDTH                                         3
#define I3C0_QUEUE_STATUS_LEVEL__Rsvd_MASK                                          (0x7 << I3C0_QUEUE_STATUS_LEVEL__Rsvd_POS)
#define I3C0_QUEUE_STATUS_LEVEL__Rsvd_SET(x)                                        (((x) & 0x7 ) << I3C0_QUEUE_STATUS_LEVEL__Rsvd_POS)
#define I3C0_QUEUE_STATUS_LEVEL__Rsvd_CLEAR                                         (~I3C0_QUEUE_STATUS_LEVEL__Rsvd_MASK)
#define I3C0_QUEUE_STATUS_LEVEL__Rsvd_RESET                                         0x0

/* Field IBI_STS_CNT definitions */
#define I3C0_QUEUE_STATUS_LEVEL__IBI_STS_CNT_POS                                    24
#define I3C0_QUEUE_STATUS_LEVEL__IBI_STS_CNT_WIDTH                                  5
#define I3C0_QUEUE_STATUS_LEVEL__IBI_STS_CNT_MASK                                   (0x1f << I3C0_QUEUE_STATUS_LEVEL__IBI_STS_CNT_POS)
#define I3C0_QUEUE_STATUS_LEVEL__IBI_STS_CNT_SET(x)                                 (((x) & 0x1f ) << I3C0_QUEUE_STATUS_LEVEL__IBI_STS_CNT_POS)
#define I3C0_QUEUE_STATUS_LEVEL__IBI_STS_CNT_CLEAR                                  (~I3C0_QUEUE_STATUS_LEVEL__IBI_STS_CNT_MASK)
#define I3C0_QUEUE_STATUS_LEVEL__IBI_STS_CNT_RESET                                  0x0

/* Field IBI_BUF_BLR definitions */
#define I3C0_QUEUE_STATUS_LEVEL__IBI_BUF_BLR_POS                                    16
#define I3C0_QUEUE_STATUS_LEVEL__IBI_BUF_BLR_WIDTH                                  8
#define I3C0_QUEUE_STATUS_LEVEL__IBI_BUF_BLR_MASK                                   (0xff << I3C0_QUEUE_STATUS_LEVEL__IBI_BUF_BLR_POS)
#define I3C0_QUEUE_STATUS_LEVEL__IBI_BUF_BLR_SET(x)                                 (((x) & 0xff ) << I3C0_QUEUE_STATUS_LEVEL__IBI_BUF_BLR_POS)
#define I3C0_QUEUE_STATUS_LEVEL__IBI_BUF_BLR_CLEAR                                  (~I3C0_QUEUE_STATUS_LEVEL__IBI_BUF_BLR_MASK)
#define I3C0_QUEUE_STATUS_LEVEL__IBI_BUF_BLR_RESET                                  0x0

/* Field RESP_BUF_BLR definitions */
#define I3C0_QUEUE_STATUS_LEVEL__RESP_BUF_BLR_POS                                   8
#define I3C0_QUEUE_STATUS_LEVEL__RESP_BUF_BLR_WIDTH                                 8
#define I3C0_QUEUE_STATUS_LEVEL__RESP_BUF_BLR_MASK                                  (0xff << I3C0_QUEUE_STATUS_LEVEL__RESP_BUF_BLR_POS)
#define I3C0_QUEUE_STATUS_LEVEL__RESP_BUF_BLR_SET(x)                                (((x) & 0xff ) << I3C0_QUEUE_STATUS_LEVEL__RESP_BUF_BLR_POS)
#define I3C0_QUEUE_STATUS_LEVEL__RESP_BUF_BLR_CLEAR                                 (~I3C0_QUEUE_STATUS_LEVEL__RESP_BUF_BLR_MASK)
#define I3C0_QUEUE_STATUS_LEVEL__RESP_BUF_BLR_RESET                                 0x0

/* Field CMD_QUEUE_EMPTY_LOC definitions */
#define I3C0_QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_POS                            0
#define I3C0_QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_WIDTH                          8
#define I3C0_QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_MASK                           (0xff << I3C0_QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_POS)
#define I3C0_QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_SET(x)                         (((x) & 0xff ) << I3C0_QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_POS)
#define I3C0_QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_CLEAR                          (~I3C0_QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_MASK)
#define I3C0_QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_RESET                          0x8

/* Register DATA_BUFFER_STATUS_LEVEL */
#define I3C0_DATA_BUFFER_STATUS_LEVEL_OFFSET                                        0x50
#define I3C0_DATA_BUFFER_STATUS_LEVEL_SIZE                                          32
#define I3C0_DATA_BUFFER_STATUS_LEVEL_RESET                                         0x20

/* Fields for register DATA_BUFFER_STATUS_LEVEL */

/* Field Rsvd definitions */
#define I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd1_POS                                    24
#define I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd1_WIDTH                                  8
#define I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd1_MASK                                   (0xff << I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd1_POS)
#define I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd1_SET(x)                                 (((x) & 0xff ) << I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd1_POS)
#define I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd1_CLEAR                                  (~I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd1_MASK)
#define I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd1_RESET                                  0x0

/* Field RX_BUF_BLR definitions */
#define I3C0_DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_POS                               16
#define I3C0_DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_WIDTH                             8
#define I3C0_DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_MASK                              (0xff << I3C0_DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_POS)
#define I3C0_DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_SET(x)                            (((x) & 0xff ) << I3C0_DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_POS)
#define I3C0_DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_CLEAR                             (~I3C0_DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_MASK)
#define I3C0_DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_RESET                             0x0

/* Field Rsvd definitions */
#define I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd2_POS                                    8
#define I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd2_WIDTH                                  8
#define I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd2_MASK                                   (0xff << I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd2_POS)
#define I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd2_SET(x)                                 (((x) & 0xff ) << I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd2_POS)
#define I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd2_CLEAR                                  (~I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd2_MASK)
#define I3C0_DATA_BUFFER_STATUS_LEVEL__Rsvd2_RESET                                  0x0

/* Field TX_BUF_EMPTY_LOC definitions */
#define I3C0_DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_POS                         0
#define I3C0_DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_WIDTH                       8
#define I3C0_DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_MASK                        (0xff << I3C0_DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_POS)
#define I3C0_DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_SET(x)                      (((x) & 0xff ) << I3C0_DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_POS)
#define I3C0_DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_CLEAR                       (~I3C0_DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_MASK)
#define I3C0_DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_RESET                       0x20

/* Register PRESENT_STATE */
#define I3C0_PRESENT_STATE_OFFSET                                                   0x54
#define I3C0_PRESENT_STATE_SIZE                                                     32
#define I3C0_PRESENT_STATE_RESET                                                    0x10000007

/* Fields for register PRESENT_STATE */

/* Field Rsvd definitions */
#define I3C0_PRESENT_STATE__Rsvd1_POS                                               29
#define I3C0_PRESENT_STATE__Rsvd1_WIDTH                                             3
#define I3C0_PRESENT_STATE__Rsvd1_MASK                                              (0x7 << I3C0_PRESENT_STATE__Rsvd1_POS)
#define I3C0_PRESENT_STATE__Rsvd1_SET(x)                                            (((x) & 0x7 ) << I3C0_PRESENT_STATE__Rsvd1_POS)
#define I3C0_PRESENT_STATE__Rsvd1_CLEAR                                             (~I3C0_PRESENT_STATE__Rsvd1_MASK)
#define I3C0_PRESENT_STATE__Rsvd1_RESET                                             0x0

/* Field CONTROLLER_IDLE definitions */
#define I3C0_PRESENT_STATE__CONTROLLER_IDLE_POS                                     28
#define I3C0_PRESENT_STATE__CONTROLLER_IDLE_WIDTH                                   1
#define I3C0_PRESENT_STATE__CONTROLLER_IDLE_MASK                                    (0x1 << I3C0_PRESENT_STATE__CONTROLLER_IDLE_POS)
#define I3C0_PRESENT_STATE__CONTROLLER_IDLE_SET(x)                                  (((x) & 0x1 ) << I3C0_PRESENT_STATE__CONTROLLER_IDLE_POS)
#define I3C0_PRESENT_STATE__CONTROLLER_IDLE_CLEAR                                   (~I3C0_PRESENT_STATE__CONTROLLER_IDLE_MASK)
#define I3C0_PRESENT_STATE__CONTROLLER_IDLE_RESET                                   0x1

/* Field CMD_TID definitions */
#define I3C0_PRESENT_STATE__CMD_TID_POS                                             24
#define I3C0_PRESENT_STATE__CMD_TID_WIDTH                                           4
#define I3C0_PRESENT_STATE__CMD_TID_MASK                                            (0xf << I3C0_PRESENT_STATE__CMD_TID_POS)
#define I3C0_PRESENT_STATE__CMD_TID_SET(x)                                          (((x) & 0xf ) << I3C0_PRESENT_STATE__CMD_TID_POS)
#define I3C0_PRESENT_STATE__CMD_TID_CLEAR                                           (~I3C0_PRESENT_STATE__CMD_TID_MASK)
#define I3C0_PRESENT_STATE__CMD_TID_RESET                                           0x0

/* Field Rsvd definitions */
#define I3C0_PRESENT_STATE__Rsvd2_POS                                               22
#define I3C0_PRESENT_STATE__Rsvd2_WIDTH                                             2
#define I3C0_PRESENT_STATE__Rsvd2_MASK                                              (0x3 << I3C0_PRESENT_STATE__Rsvd2_POS)
#define I3C0_PRESENT_STATE__Rsvd2_SET(x)                                            (((x) & 0x3 ) << I3C0_PRESENT_STATE__Rsvd2_POS)
#define I3C0_PRESENT_STATE__Rsvd2_CLEAR                                             (~I3C0_PRESENT_STATE__Rsvd2_MASK)
#define I3C0_PRESENT_STATE__Rsvd2_RESET                                             0x0

/* Field CM_TFR_ST_STS definitions */
#define I3C0_PRESENT_STATE__CM_TFR_ST_STS_POS                                       16
#define I3C0_PRESENT_STATE__CM_TFR_ST_STS_WIDTH                                     6
#define I3C0_PRESENT_STATE__CM_TFR_ST_STS_MASK                                      (0x3f << I3C0_PRESENT_STATE__CM_TFR_ST_STS_POS)
#define I3C0_PRESENT_STATE__CM_TFR_ST_STS_SET(x)                                    (((x) & 0x3f ) << I3C0_PRESENT_STATE__CM_TFR_ST_STS_POS)
#define I3C0_PRESENT_STATE__CM_TFR_ST_STS_CLEAR                                     (~I3C0_PRESENT_STATE__CM_TFR_ST_STS_MASK)
#define I3C0_PRESENT_STATE__CM_TFR_ST_STS_RESET                                     0x0

/* Field Rsvd definitions */
#define I3C0_PRESENT_STATE__Rsvd3_POS                                               14
#define I3C0_PRESENT_STATE__Rsvd3_WIDTH                                             2
#define I3C0_PRESENT_STATE__Rsvd3_MASK                                              (0x3 << I3C0_PRESENT_STATE__Rsvd3_POS)
#define I3C0_PRESENT_STATE__Rsvd3_SET(x)                                            (((x) & 0x3 ) << I3C0_PRESENT_STATE__Rsvd3_POS)
#define I3C0_PRESENT_STATE__Rsvd3_CLEAR                                             (~I3C0_PRESENT_STATE__Rsvd3_MASK)
#define I3C0_PRESENT_STATE__Rsvd3_RESET                                             0x0

/* Field CM_TFR_STS definitions */
#define I3C0_PRESENT_STATE__CM_TFR_STS_POS                                          8
#define I3C0_PRESENT_STATE__CM_TFR_STS_WIDTH                                        6
#define I3C0_PRESENT_STATE__CM_TFR_STS_MASK                                         (0x3f << I3C0_PRESENT_STATE__CM_TFR_STS_POS)
#define I3C0_PRESENT_STATE__CM_TFR_STS_SET(x)                                       (((x) & 0x3f ) << I3C0_PRESENT_STATE__CM_TFR_STS_POS)
#define I3C0_PRESENT_STATE__CM_TFR_STS_CLEAR                                        (~I3C0_PRESENT_STATE__CM_TFR_STS_MASK)
#define I3C0_PRESENT_STATE__CM_TFR_STS_RESET                                        0x0

/* Field Rsvd definitions */
#define I3C0_PRESENT_STATE__Rsvd4_POS                                               3
#define I3C0_PRESENT_STATE__Rsvd4_WIDTH                                             5
#define I3C0_PRESENT_STATE__Rsvd4_MASK                                              (0x1f << I3C0_PRESENT_STATE__Rsvd4_POS)
#define I3C0_PRESENT_STATE__Rsvd4_SET(x)                                            (((x) & 0x1f ) << I3C0_PRESENT_STATE__Rsvd4_POS)
#define I3C0_PRESENT_STATE__Rsvd4_CLEAR                                             (~I3C0_PRESENT_STATE__Rsvd4_MASK)
#define I3C0_PRESENT_STATE__Rsvd4_RESET                                             0x0

/* Field CURRENT_MASTER definitions */
#define I3C0_PRESENT_STATE__CURRENT_MASTER_POS                                      2
#define I3C0_PRESENT_STATE__CURRENT_MASTER_WIDTH                                    1
#define I3C0_PRESENT_STATE__CURRENT_MASTER_MASK                                     (0x1 << I3C0_PRESENT_STATE__CURRENT_MASTER_POS)
#define I3C0_PRESENT_STATE__CURRENT_MASTER_SET(x)                                   (((x) & 0x1 ) << I3C0_PRESENT_STATE__CURRENT_MASTER_POS)
#define I3C0_PRESENT_STATE__CURRENT_MASTER_CLEAR                                    (~I3C0_PRESENT_STATE__CURRENT_MASTER_MASK)
#define I3C0_PRESENT_STATE__CURRENT_MASTER_RESET                                    0x1

/* Field SDA_LINE_SIGNAL_LEVEL definitions */
#define I3C0_PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_POS                               1
#define I3C0_PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_WIDTH                             1
#define I3C0_PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_MASK                              (0x1 << I3C0_PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_POS)
#define I3C0_PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_SET(x)                            (((x) & 0x1 ) << I3C0_PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_POS)
#define I3C0_PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_CLEAR                             (~I3C0_PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_MASK)
#define I3C0_PRESENT_STATE__SDA_LINE_SIGNAL_LEVEL_RESET                             0x1

/* Field SCL_LINE_SIGNAL_LEVEL definitions */
#define I3C0_PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_POS                               0
#define I3C0_PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_WIDTH                             1
#define I3C0_PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_MASK                              (0x1 << I3C0_PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_POS)
#define I3C0_PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_SET(x)                            (((x) & 0x1 ) << I3C0_PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_POS)
#define I3C0_PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_CLEAR                             (~I3C0_PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_MASK)
#define I3C0_PRESENT_STATE__SCL_LINE_SIGNAL_LEVEL_RESET                             0x1

/* Register CCC_DEVICE_STATUS */
#define I3C0_CCC_DEVICE_STATUS_OFFSET                                               0x58
#define I3C0_CCC_DEVICE_STATUS_SIZE                                                 32
#define I3C0_CCC_DEVICE_STATUS_RESET                                                0x0

/* Fields for register CCC_DEVICE_STATUS */

/* Field Rsvd definitions */
#define I3C0_CCC_DEVICE_STATUS__Rsvd1_POS                                           14
#define I3C0_CCC_DEVICE_STATUS__Rsvd1_WIDTH                                         18
#define I3C0_CCC_DEVICE_STATUS__Rsvd1_MASK                                          (0x3ffff << I3C0_CCC_DEVICE_STATUS__Rsvd1_POS)
#define I3C0_CCC_DEVICE_STATUS__Rsvd1_SET(x)                                        (((x) & 0x3ffff ) << I3C0_CCC_DEVICE_STATUS__Rsvd1_POS)
#define I3C0_CCC_DEVICE_STATUS__Rsvd1_CLEAR                                         (~I3C0_CCC_DEVICE_STATUS__Rsvd1_MASK)
#define I3C0_CCC_DEVICE_STATUS__Rsvd1_RESET                                         0x0

/* Field FRAME_ERROR definitions */
#define I3C0_CCC_DEVICE_STATUS__FRAME_ERROR_POS                                     13
#define I3C0_CCC_DEVICE_STATUS__FRAME_ERROR_WIDTH                                   1
#define I3C0_CCC_DEVICE_STATUS__FRAME_ERROR_MASK                                    (0x1 << I3C0_CCC_DEVICE_STATUS__FRAME_ERROR_POS)
#define I3C0_CCC_DEVICE_STATUS__FRAME_ERROR_SET(x)                                  (((x) & 0x1 ) << I3C0_CCC_DEVICE_STATUS__FRAME_ERROR_POS)
#define I3C0_CCC_DEVICE_STATUS__FRAME_ERROR_CLEAR                                   (~I3C0_CCC_DEVICE_STATUS__FRAME_ERROR_MASK)
#define I3C0_CCC_DEVICE_STATUS__FRAME_ERROR_RESET                                   0x0

/* Field BUFFER_NOT_AVAIL definitions */
#define I3C0_CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_POS                                12
#define I3C0_CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_WIDTH                              1
#define I3C0_CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_MASK                               (0x1 << I3C0_CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_POS)
#define I3C0_CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_SET(x)                             (((x) & 0x1 ) << I3C0_CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_POS)
#define I3C0_CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_CLEAR                              (~I3C0_CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_MASK)
#define I3C0_CCC_DEVICE_STATUS__BUFFER_NOT_AVAIL_RESET                              0x0

/* Field DATA_NOT_READY definitions */
#define I3C0_CCC_DEVICE_STATUS__DATA_NOT_READY_POS                                  11
#define I3C0_CCC_DEVICE_STATUS__DATA_NOT_READY_WIDTH                                1
#define I3C0_CCC_DEVICE_STATUS__DATA_NOT_READY_MASK                                 (0x1 << I3C0_CCC_DEVICE_STATUS__DATA_NOT_READY_POS)
#define I3C0_CCC_DEVICE_STATUS__DATA_NOT_READY_SET(x)                               (((x) & 0x1 ) << I3C0_CCC_DEVICE_STATUS__DATA_NOT_READY_POS)
#define I3C0_CCC_DEVICE_STATUS__DATA_NOT_READY_CLEAR                                (~I3C0_CCC_DEVICE_STATUS__DATA_NOT_READY_MASK)
#define I3C0_CCC_DEVICE_STATUS__DATA_NOT_READY_RESET                                0x0

/* Field OVERFLOW_ERR definitions */
#define I3C0_CCC_DEVICE_STATUS__OVERFLOW_ERR_POS                                    10
#define I3C0_CCC_DEVICE_STATUS__OVERFLOW_ERR_WIDTH                                  1
#define I3C0_CCC_DEVICE_STATUS__OVERFLOW_ERR_MASK                                   (0x1 << I3C0_CCC_DEVICE_STATUS__OVERFLOW_ERR_POS)
#define I3C0_CCC_DEVICE_STATUS__OVERFLOW_ERR_SET(x)                                 (((x) & 0x1 ) << I3C0_CCC_DEVICE_STATUS__OVERFLOW_ERR_POS)
#define I3C0_CCC_DEVICE_STATUS__OVERFLOW_ERR_CLEAR                                  (~I3C0_CCC_DEVICE_STATUS__OVERFLOW_ERR_MASK)
#define I3C0_CCC_DEVICE_STATUS__OVERFLOW_ERR_RESET                                  0x0

/* Field SLAVE_BUSY definitions */
#define I3C0_CCC_DEVICE_STATUS__SLAVE_BUSY_POS                                      9
#define I3C0_CCC_DEVICE_STATUS__SLAVE_BUSY_WIDTH                                    1
#define I3C0_CCC_DEVICE_STATUS__SLAVE_BUSY_MASK                                     (0x1 << I3C0_CCC_DEVICE_STATUS__SLAVE_BUSY_POS)
#define I3C0_CCC_DEVICE_STATUS__SLAVE_BUSY_SET(x)                                   (((x) & 0x1 ) << I3C0_CCC_DEVICE_STATUS__SLAVE_BUSY_POS)
#define I3C0_CCC_DEVICE_STATUS__SLAVE_BUSY_CLEAR                                    (~I3C0_CCC_DEVICE_STATUS__SLAVE_BUSY_MASK)
#define I3C0_CCC_DEVICE_STATUS__SLAVE_BUSY_RESET                                    0x0

/* Field UNDERFLOW_ERR definitions */
#define I3C0_CCC_DEVICE_STATUS__UNDERFLOW_ERR_POS                                   8
#define I3C0_CCC_DEVICE_STATUS__UNDERFLOW_ERR_WIDTH                                 1
#define I3C0_CCC_DEVICE_STATUS__UNDERFLOW_ERR_MASK                                  (0x1 << I3C0_CCC_DEVICE_STATUS__UNDERFLOW_ERR_POS)
#define I3C0_CCC_DEVICE_STATUS__UNDERFLOW_ERR_SET(x)                                (((x) & 0x1 ) << I3C0_CCC_DEVICE_STATUS__UNDERFLOW_ERR_POS)
#define I3C0_CCC_DEVICE_STATUS__UNDERFLOW_ERR_CLEAR                                 (~I3C0_CCC_DEVICE_STATUS__UNDERFLOW_ERR_MASK)
#define I3C0_CCC_DEVICE_STATUS__UNDERFLOW_ERR_RESET                                 0x0

/* Field ACTIVITY_MODE definitions */
#define I3C0_CCC_DEVICE_STATUS__ACTIVITY_MODE_POS                                   6
#define I3C0_CCC_DEVICE_STATUS__ACTIVITY_MODE_WIDTH                                 2
#define I3C0_CCC_DEVICE_STATUS__ACTIVITY_MODE_MASK                                  (0x3 << I3C0_CCC_DEVICE_STATUS__ACTIVITY_MODE_POS)
#define I3C0_CCC_DEVICE_STATUS__ACTIVITY_MODE_SET(x)                                (((x) & 0x3 ) << I3C0_CCC_DEVICE_STATUS__ACTIVITY_MODE_POS)
#define I3C0_CCC_DEVICE_STATUS__ACTIVITY_MODE_CLEAR                                 (~I3C0_CCC_DEVICE_STATUS__ACTIVITY_MODE_MASK)
#define I3C0_CCC_DEVICE_STATUS__ACTIVITY_MODE_RESET                                 0x0

/* Field PROTOCOL_ERR definitions */
#define I3C0_CCC_DEVICE_STATUS__PROTOCOL_ERR_POS                                    5
#define I3C0_CCC_DEVICE_STATUS__PROTOCOL_ERR_WIDTH                                  1
#define I3C0_CCC_DEVICE_STATUS__PROTOCOL_ERR_MASK                                   (0x1 << I3C0_CCC_DEVICE_STATUS__PROTOCOL_ERR_POS)
#define I3C0_CCC_DEVICE_STATUS__PROTOCOL_ERR_SET(x)                                 (((x) & 0x1 ) << I3C0_CCC_DEVICE_STATUS__PROTOCOL_ERR_POS)
#define I3C0_CCC_DEVICE_STATUS__PROTOCOL_ERR_CLEAR                                  (~I3C0_CCC_DEVICE_STATUS__PROTOCOL_ERR_MASK)
#define I3C0_CCC_DEVICE_STATUS__PROTOCOL_ERR_RESET                                  0x0

/* Field Rsvd definitions */
#define I3C0_CCC_DEVICE_STATUS__Rsvd2_POS                                           4
#define I3C0_CCC_DEVICE_STATUS__Rsvd2_WIDTH                                         1
#define I3C0_CCC_DEVICE_STATUS__Rsvd2_MASK                                          (0x1 << I3C0_CCC_DEVICE_STATUS__Rsvd2_POS)
#define I3C0_CCC_DEVICE_STATUS__Rsvd2_SET(x)                                        (((x) & 0x1 ) << I3C0_CCC_DEVICE_STATUS__Rsvd2_POS)
#define I3C0_CCC_DEVICE_STATUS__Rsvd2_CLEAR                                         (~I3C0_CCC_DEVICE_STATUS__Rsvd2_MASK)
#define I3C0_CCC_DEVICE_STATUS__Rsvd2_RESET                                         0x0

/* Field PENDING_INTR definitions */
#define I3C0_CCC_DEVICE_STATUS__PENDING_INTR_POS                                    0
#define I3C0_CCC_DEVICE_STATUS__PENDING_INTR_WIDTH                                  4
#define I3C0_CCC_DEVICE_STATUS__PENDING_INTR_MASK                                   (0xf << I3C0_CCC_DEVICE_STATUS__PENDING_INTR_POS)
#define I3C0_CCC_DEVICE_STATUS__PENDING_INTR_SET(x)                                 (((x) & 0xf ) << I3C0_CCC_DEVICE_STATUS__PENDING_INTR_POS)
#define I3C0_CCC_DEVICE_STATUS__PENDING_INTR_CLEAR                                  (~I3C0_CCC_DEVICE_STATUS__PENDING_INTR_MASK)
#define I3C0_CCC_DEVICE_STATUS__PENDING_INTR_RESET                                  0x0

/* Register DEVICE_ADDR_TABLE_POINTER */
#define I3C0_DEVICE_ADDR_TABLE_POINTER_OFFSET                                       0x5c
#define I3C0_DEVICE_ADDR_TABLE_POINTER_SIZE                                         32
#define I3C0_DEVICE_ADDR_TABLE_POINTER_RESET                                        0x60260

/* Fields for register DEVICE_ADDR_TABLE_POINTER */

/* Field DEV_ADDR_TABLE_DEPTH definitions */
#define I3C0_DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_POS                    16
#define I3C0_DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_WIDTH                  16
#define I3C0_DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_MASK                   (0xffff << I3C0_DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_POS)
#define I3C0_DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_SET(x)                 (((x) & 0xffff ) << I3C0_DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_POS)
#define I3C0_DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_CLEAR                  (~I3C0_DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_MASK)
#define I3C0_DEVICE_ADDR_TABLE_POINTER__DEV_ADDR_TABLE_DEPTH_RESET                  0x6

/* Field P_DEV_ADDR_TABLE_START_ADDR definitions */
#define I3C0_DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_POS             0
#define I3C0_DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_WIDTH           16
#define I3C0_DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_MASK            (0xffff << I3C0_DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_POS)
#define I3C0_DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_SET(x)          (((x) & 0xffff ) << I3C0_DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_POS)
#define I3C0_DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_CLEAR           (~I3C0_DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_MASK)
#define I3C0_DEVICE_ADDR_TABLE_POINTER__P_DEV_ADDR_TABLE_START_ADDR_RESET           0x260

/* Register DEV_CHAR_TABLE_POINTER */
#define I3C0_DEV_CHAR_TABLE_POINTER_OFFSET                                          0x60
#define I3C0_DEV_CHAR_TABLE_POINTER_SIZE                                            32
#define I3C0_DEV_CHAR_TABLE_POINTER_RESET                                           0x18200

/* Fields for register DEV_CHAR_TABLE_POINTER */

/* Field Rsvd definitions */
#define I3C0_DEV_CHAR_TABLE_POINTER__Rsvd_POS                                       22
#define I3C0_DEV_CHAR_TABLE_POINTER__Rsvd_WIDTH                                     10
#define I3C0_DEV_CHAR_TABLE_POINTER__Rsvd_MASK                                      (0x3ff << I3C0_DEV_CHAR_TABLE_POINTER__Rsvd_POS)
#define I3C0_DEV_CHAR_TABLE_POINTER__Rsvd_SET(x)                                    (((x) & 0x3ff ) << I3C0_DEV_CHAR_TABLE_POINTER__Rsvd_POS)
#define I3C0_DEV_CHAR_TABLE_POINTER__Rsvd_CLEAR                                     (~I3C0_DEV_CHAR_TABLE_POINTER__Rsvd_MASK)
#define I3C0_DEV_CHAR_TABLE_POINTER__Rsvd_RESET                                     0x0

/* Field PRESENT_DEV_CHAR_TABLE_INDX definitions */
#define I3C0_DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_POS                19
#define I3C0_DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_WIDTH              3
#define I3C0_DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_MASK               (0x7 << I3C0_DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_POS)
#define I3C0_DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_SET(x)             (((x) & 0x7 ) << I3C0_DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_POS)
#define I3C0_DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_CLEAR              (~I3C0_DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_MASK)
#define I3C0_DEV_CHAR_TABLE_POINTER__PRESENT_DEV_CHAR_TABLE_INDX_RESET              0x0

/* Field DEV_CHAR_TABLE_DEPTH definitions */
#define I3C0_DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_POS                       12
#define I3C0_DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_WIDTH                     7
#define I3C0_DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_MASK                      (0x7f << I3C0_DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_POS)
#define I3C0_DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_SET(x)                    (((x) & 0x7f ) << I3C0_DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_POS)
#define I3C0_DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_CLEAR                     (~I3C0_DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_MASK)
#define I3C0_DEV_CHAR_TABLE_POINTER__DEV_CHAR_TABLE_DEPTH_RESET                     0x18

/* Field P_DEV_CHAR_TABLE_START_ADDR definitions */
#define I3C0_DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_POS                0
#define I3C0_DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_WIDTH              12
#define I3C0_DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_MASK               (0xfff << I3C0_DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_POS)
#define I3C0_DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_SET(x)             (((x) & 0xfff ) << I3C0_DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_POS)
#define I3C0_DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_CLEAR              (~I3C0_DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_MASK)
#define I3C0_DEV_CHAR_TABLE_POINTER__P_DEV_CHAR_TABLE_START_ADDR_RESET              0x200

/* Register VENDOR_SPECIFIC_REG_POINTER */
#define I3C0_VENDOR_SPECIFIC_REG_POINTER_OFFSET                                     0x6c
#define I3C0_VENDOR_SPECIFIC_REG_POINTER_SIZE                                       32
#define I3C0_VENDOR_SPECIFIC_REG_POINTER_RESET                                      0xb0

/* Fields for register VENDOR_SPECIFIC_REG_POINTER */

/* Field Rsvd definitions */
#define I3C0_VENDOR_SPECIFIC_REG_POINTER__Rsvd_POS                                  16
#define I3C0_VENDOR_SPECIFIC_REG_POINTER__Rsvd_WIDTH                                16
#define I3C0_VENDOR_SPECIFIC_REG_POINTER__Rsvd_MASK                                 (0xffff << I3C0_VENDOR_SPECIFIC_REG_POINTER__Rsvd_POS)
#define I3C0_VENDOR_SPECIFIC_REG_POINTER__Rsvd_SET(x)                               (((x) & 0xffff ) << I3C0_VENDOR_SPECIFIC_REG_POINTER__Rsvd_POS)
#define I3C0_VENDOR_SPECIFIC_REG_POINTER__Rsvd_CLEAR                                (~I3C0_VENDOR_SPECIFIC_REG_POINTER__Rsvd_MASK)
#define I3C0_VENDOR_SPECIFIC_REG_POINTER__Rsvd_RESET                                0x0

/* Field P_VENDOR_REG_START_ADDR definitions */
#define I3C0_VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_POS               0
#define I3C0_VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_WIDTH             16
#define I3C0_VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_MASK              (0xffff << I3C0_VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_POS)
#define I3C0_VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_SET(x)            (((x) & 0xffff ) << I3C0_VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_POS)
#define I3C0_VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_CLEAR             (~I3C0_VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_MASK)
#define I3C0_VENDOR_SPECIFIC_REG_POINTER__P_VENDOR_REG_START_ADDR_RESET             0xb0

/* Register SLV_MIPI_ID_VALUE */
#define I3C0_SLV_MIPI_ID_VALUE_OFFSET                                               0x70
#define I3C0_SLV_MIPI_ID_VALUE_SIZE                                                 32
#define I3C0_SLV_MIPI_ID_VALUE_RESET                                                0x0

/* Fields for register SLV_MIPI_ID_VALUE */

/* Field Rsvd definitions */
#define I3C0_SLV_MIPI_ID_VALUE__Rsvd_POS                                            16
#define I3C0_SLV_MIPI_ID_VALUE__Rsvd_WIDTH                                          16
#define I3C0_SLV_MIPI_ID_VALUE__Rsvd_MASK                                           (0xffff << I3C0_SLV_MIPI_ID_VALUE__Rsvd_POS)
#define I3C0_SLV_MIPI_ID_VALUE__Rsvd_SET(x)                                         (((x) & 0xffff ) << I3C0_SLV_MIPI_ID_VALUE__Rsvd_POS)
#define I3C0_SLV_MIPI_ID_VALUE__Rsvd_CLEAR                                          (~I3C0_SLV_MIPI_ID_VALUE__Rsvd_MASK)
#define I3C0_SLV_MIPI_ID_VALUE__Rsvd_RESET                                          0x0

/* Field SLV_MIPI_MFG_ID definitions */
#define I3C0_SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_POS                                 1
#define I3C0_SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_WIDTH                               15
#define I3C0_SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_MASK                                (0x7fff << I3C0_SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_POS)
#define I3C0_SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_SET(x)                              (((x) & 0x7fff ) << I3C0_SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_POS)
#define I3C0_SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_CLEAR                               (~I3C0_SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_MASK)
#define I3C0_SLV_MIPI_ID_VALUE__SLV_MIPI_MFG_ID_RESET                               0x0

/* Field SLV_PROV_ID_SEL definitions */
#define I3C0_SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_POS                                 0
#define I3C0_SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_WIDTH                               1
#define I3C0_SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_MASK                                (0x1 << I3C0_SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_POS)
#define I3C0_SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_SET(x)                              (((x) & 0x1 ) << I3C0_SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_POS)
#define I3C0_SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_CLEAR                               (~I3C0_SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_MASK)
#define I3C0_SLV_MIPI_ID_VALUE__SLV_PROV_ID_SEL_RESET                               0x0

/* Register SLV_PID_VALUE */
#define I3C0_SLV_PID_VALUE_OFFSET                                                   0x74
#define I3C0_SLV_PID_VALUE_SIZE                                                     32
#define I3C0_SLV_PID_VALUE_RESET                                                    0x0

/* Fields for register SLV_PID_VALUE */

/* Field SLV_PART_ID definitions */
#define I3C0_SLV_PID_VALUE__SLV_PART_ID_POS                                         16
#define I3C0_SLV_PID_VALUE__SLV_PART_ID_WIDTH                                       16
#define I3C0_SLV_PID_VALUE__SLV_PART_ID_MASK                                        (0xffff << I3C0_SLV_PID_VALUE__SLV_PART_ID_POS)
#define I3C0_SLV_PID_VALUE__SLV_PART_ID_SET(x)                                      (((x) & 0xffff ) << I3C0_SLV_PID_VALUE__SLV_PART_ID_POS)
#define I3C0_SLV_PID_VALUE__SLV_PART_ID_CLEAR                                       (~I3C0_SLV_PID_VALUE__SLV_PART_ID_MASK)
#define I3C0_SLV_PID_VALUE__SLV_PART_ID_RESET                                       0x0

/* Field SLV_INST_ID definitions */
#define I3C0_SLV_PID_VALUE__SLV_INST_ID_POS                                         12
#define I3C0_SLV_PID_VALUE__SLV_INST_ID_WIDTH                                       4
#define I3C0_SLV_PID_VALUE__SLV_INST_ID_MASK                                        (0xf << I3C0_SLV_PID_VALUE__SLV_INST_ID_POS)
#define I3C0_SLV_PID_VALUE__SLV_INST_ID_SET(x)                                      (((x) & 0xf ) << I3C0_SLV_PID_VALUE__SLV_INST_ID_POS)
#define I3C0_SLV_PID_VALUE__SLV_INST_ID_CLEAR                                       (~I3C0_SLV_PID_VALUE__SLV_INST_ID_MASK)
#define I3C0_SLV_PID_VALUE__SLV_INST_ID_RESET                                       0x0

/* Field SLV_PID_DCR definitions */
#define I3C0_SLV_PID_VALUE__SLV_PID_DCR_POS                                         0
#define I3C0_SLV_PID_VALUE__SLV_PID_DCR_WIDTH                                       12
#define I3C0_SLV_PID_VALUE__SLV_PID_DCR_MASK                                        (0xfff << I3C0_SLV_PID_VALUE__SLV_PID_DCR_POS)
#define I3C0_SLV_PID_VALUE__SLV_PID_DCR_SET(x)                                      (((x) & 0xfff ) << I3C0_SLV_PID_VALUE__SLV_PID_DCR_POS)
#define I3C0_SLV_PID_VALUE__SLV_PID_DCR_CLEAR                                       (~I3C0_SLV_PID_VALUE__SLV_PID_DCR_MASK)
#define I3C0_SLV_PID_VALUE__SLV_PID_DCR_RESET                                       0x0

/* Register SLV_CHAR_CTRL */
#define I3C0_SLV_CHAR_CTRL_OFFSET                                                   0x78
#define I3C0_SLV_CHAR_CTRL_SIZE                                                     32
#define I3C0_SLV_CHAR_CTRL_RESET                                                    0x10066

/* Fields for register SLV_CHAR_CTRL */

/* Field Rsvd definitions */
#define I3C0_SLV_CHAR_CTRL__Rsvd_POS                                                24
#define I3C0_SLV_CHAR_CTRL__Rsvd_WIDTH                                              8
#define I3C0_SLV_CHAR_CTRL__Rsvd_MASK                                               (0xff << I3C0_SLV_CHAR_CTRL__Rsvd_POS)
#define I3C0_SLV_CHAR_CTRL__Rsvd_SET(x)                                             (((x) & 0xff ) << I3C0_SLV_CHAR_CTRL__Rsvd_POS)
#define I3C0_SLV_CHAR_CTRL__Rsvd_CLEAR                                              (~I3C0_SLV_CHAR_CTRL__Rsvd_MASK)
#define I3C0_SLV_CHAR_CTRL__Rsvd_RESET                                              0x0

/* Field HDR_CAP definitions */
#define I3C0_SLV_CHAR_CTRL__HDR_CAP_POS                                             16
#define I3C0_SLV_CHAR_CTRL__HDR_CAP_WIDTH                                           8
#define I3C0_SLV_CHAR_CTRL__HDR_CAP_MASK                                            (0xff << I3C0_SLV_CHAR_CTRL__HDR_CAP_POS)
#define I3C0_SLV_CHAR_CTRL__HDR_CAP_SET(x)                                          (((x) & 0xff ) << I3C0_SLV_CHAR_CTRL__HDR_CAP_POS)
#define I3C0_SLV_CHAR_CTRL__HDR_CAP_CLEAR                                           (~I3C0_SLV_CHAR_CTRL__HDR_CAP_MASK)
#define I3C0_SLV_CHAR_CTRL__HDR_CAP_RESET                                           0x1

/* Field DCR definitions */
#define I3C0_SLV_CHAR_CTRL__DCR_POS                                                 8
#define I3C0_SLV_CHAR_CTRL__DCR_WIDTH                                               8
#define I3C0_SLV_CHAR_CTRL__DCR_MASK                                                (0xff << I3C0_SLV_CHAR_CTRL__DCR_POS)
#define I3C0_SLV_CHAR_CTRL__DCR_SET(x)                                              (((x) & 0xff ) << I3C0_SLV_CHAR_CTRL__DCR_POS)
#define I3C0_SLV_CHAR_CTRL__DCR_CLEAR                                               (~I3C0_SLV_CHAR_CTRL__DCR_MASK)
#define I3C0_SLV_CHAR_CTRL__DCR_RESET                                               0x0

/* Field DEVICE_ROLE definitions */
#define I3C0_SLV_CHAR_CTRL__DEVICE_ROLE_POS                                         6
#define I3C0_SLV_CHAR_CTRL__DEVICE_ROLE_WIDTH                                       2
#define I3C0_SLV_CHAR_CTRL__DEVICE_ROLE_MASK                                        (0x3 << I3C0_SLV_CHAR_CTRL__DEVICE_ROLE_POS)
#define I3C0_SLV_CHAR_CTRL__DEVICE_ROLE_SET(x)                                      (((x) & 0x3 ) << I3C0_SLV_CHAR_CTRL__DEVICE_ROLE_POS)
#define I3C0_SLV_CHAR_CTRL__DEVICE_ROLE_CLEAR                                       (~I3C0_SLV_CHAR_CTRL__DEVICE_ROLE_MASK)
#define I3C0_SLV_CHAR_CTRL__DEVICE_ROLE_RESET                                       0x1

/* Field HDR_CAPABLE definitions */
#define I3C0_SLV_CHAR_CTRL__HDR_CAPABLE_POS                                         5
#define I3C0_SLV_CHAR_CTRL__HDR_CAPABLE_WIDTH                                       1
#define I3C0_SLV_CHAR_CTRL__HDR_CAPABLE_MASK                                        (0x1 << I3C0_SLV_CHAR_CTRL__HDR_CAPABLE_POS)
#define I3C0_SLV_CHAR_CTRL__HDR_CAPABLE_SET(x)                                      (((x) & 0x1 ) << I3C0_SLV_CHAR_CTRL__HDR_CAPABLE_POS)
#define I3C0_SLV_CHAR_CTRL__HDR_CAPABLE_CLEAR                                       (~I3C0_SLV_CHAR_CTRL__HDR_CAPABLE_MASK)
#define I3C0_SLV_CHAR_CTRL__HDR_CAPABLE_RESET                                       0x1

/* Field BRIDGE_IDENTIFIER definitions */
#define I3C0_SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_POS                                   4
#define I3C0_SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_WIDTH                                 1
#define I3C0_SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_MASK                                  (0x1 << I3C0_SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_POS)
#define I3C0_SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_SET(x)                                (((x) & 0x1 ) << I3C0_SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_POS)
#define I3C0_SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_CLEAR                                 (~I3C0_SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_MASK)
#define I3C0_SLV_CHAR_CTRL__BRIDGE_IDENTIFIER_RESET                                 0x0

/* Field OFFLINE_CAPABLE definitions */
#define I3C0_SLV_CHAR_CTRL__OFFLINE_CAPABLE_POS                                     3
#define I3C0_SLV_CHAR_CTRL__OFFLINE_CAPABLE_WIDTH                                   1
#define I3C0_SLV_CHAR_CTRL__OFFLINE_CAPABLE_MASK                                    (0x1 << I3C0_SLV_CHAR_CTRL__OFFLINE_CAPABLE_POS)
#define I3C0_SLV_CHAR_CTRL__OFFLINE_CAPABLE_SET(x)                                  (((x) & 0x1 ) << I3C0_SLV_CHAR_CTRL__OFFLINE_CAPABLE_POS)
#define I3C0_SLV_CHAR_CTRL__OFFLINE_CAPABLE_CLEAR                                   (~I3C0_SLV_CHAR_CTRL__OFFLINE_CAPABLE_MASK)
#define I3C0_SLV_CHAR_CTRL__OFFLINE_CAPABLE_RESET                                   0x0

/* Field IBI_PAYLOAD definitions */
#define I3C0_SLV_CHAR_CTRL__IBI_PAYLOAD_POS                                         2
#define I3C0_SLV_CHAR_CTRL__IBI_PAYLOAD_WIDTH                                       1
#define I3C0_SLV_CHAR_CTRL__IBI_PAYLOAD_MASK                                        (0x1 << I3C0_SLV_CHAR_CTRL__IBI_PAYLOAD_POS)
#define I3C0_SLV_CHAR_CTRL__IBI_PAYLOAD_SET(x)                                      (((x) & 0x1 ) << I3C0_SLV_CHAR_CTRL__IBI_PAYLOAD_POS)
#define I3C0_SLV_CHAR_CTRL__IBI_PAYLOAD_CLEAR                                       (~I3C0_SLV_CHAR_CTRL__IBI_PAYLOAD_MASK)
#define I3C0_SLV_CHAR_CTRL__IBI_PAYLOAD_RESET                                       0x1

/* Field IBI_REQUEST_CAPABLE definitions */
#define I3C0_SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_POS                                 1
#define I3C0_SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_WIDTH                               1
#define I3C0_SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_MASK                                (0x1 << I3C0_SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_POS)
#define I3C0_SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_SET(x)                              (((x) & 0x1 ) << I3C0_SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_POS)
#define I3C0_SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_CLEAR                               (~I3C0_SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_MASK)
#define I3C0_SLV_CHAR_CTRL__IBI_REQUEST_CAPABLE_RESET                               0x1

/* Field MAX_DATA_SPEED_LIMIT definitions */
#define I3C0_SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_POS                                0
#define I3C0_SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_WIDTH                              1
#define I3C0_SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_MASK                               (0x1 << I3C0_SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_POS)
#define I3C0_SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_SET(x)                             (((x) & 0x1 ) << I3C0_SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_POS)
#define I3C0_SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_CLEAR                              (~I3C0_SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_MASK)
#define I3C0_SLV_CHAR_CTRL__MAX_DATA_SPEED_LIMIT_RESET                              0x0

/* Register SLV_MAX_LEN */
#define I3C0_SLV_MAX_LEN_OFFSET                                                     0x7c
#define I3C0_SLV_MAX_LEN_SIZE                                                       32
#define I3C0_SLV_MAX_LEN_RESET                                                      0xff00ff

/* Fields for register SLV_MAX_LEN */

/* Field MRL definitions */
#define I3C0_SLV_MAX_LEN__MRL_POS                                                   16
#define I3C0_SLV_MAX_LEN__MRL_WIDTH                                                 16
#define I3C0_SLV_MAX_LEN__MRL_MASK                                                  (0xffff << I3C0_SLV_MAX_LEN__MRL_POS)
#define I3C0_SLV_MAX_LEN__MRL_SET(x)                                                (((x) & 0xffff ) << I3C0_SLV_MAX_LEN__MRL_POS)
#define I3C0_SLV_MAX_LEN__MRL_CLEAR                                                 (~I3C0_SLV_MAX_LEN__MRL_MASK)
#define I3C0_SLV_MAX_LEN__MRL_RESET                                                 0xff

/* Field MWL definitions */
#define I3C0_SLV_MAX_LEN__MWL_POS                                                   0
#define I3C0_SLV_MAX_LEN__MWL_WIDTH                                                 16
#define I3C0_SLV_MAX_LEN__MWL_MASK                                                  (0xffff << I3C0_SLV_MAX_LEN__MWL_POS)
#define I3C0_SLV_MAX_LEN__MWL_SET(x)                                                (((x) & 0xffff ) << I3C0_SLV_MAX_LEN__MWL_POS)
#define I3C0_SLV_MAX_LEN__MWL_CLEAR                                                 (~I3C0_SLV_MAX_LEN__MWL_MASK)
#define I3C0_SLV_MAX_LEN__MWL_RESET                                                 0xff

/* Register MAX_READ_TURNAROUND */
#define I3C0_MAX_READ_TURNAROUND_OFFSET                                             0x80
#define I3C0_MAX_READ_TURNAROUND_SIZE                                               32
#define I3C0_MAX_READ_TURNAROUND_RESET                                              0x0

/* Fields for register MAX_READ_TURNAROUND */

/* Field Rsvd definitions */
#define I3C0_MAX_READ_TURNAROUND__Rsvd_POS                                          24
#define I3C0_MAX_READ_TURNAROUND__Rsvd_WIDTH                                        8
#define I3C0_MAX_READ_TURNAROUND__Rsvd_MASK                                         (0xff << I3C0_MAX_READ_TURNAROUND__Rsvd_POS)
#define I3C0_MAX_READ_TURNAROUND__Rsvd_SET(x)                                       (((x) & 0xff ) << I3C0_MAX_READ_TURNAROUND__Rsvd_POS)
#define I3C0_MAX_READ_TURNAROUND__Rsvd_CLEAR                                        (~I3C0_MAX_READ_TURNAROUND__Rsvd_MASK)
#define I3C0_MAX_READ_TURNAROUND__Rsvd_RESET                                        0x0

/* Field MXDS_MAX_RD_TURN definitions */
#define I3C0_MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_POS                              0
#define I3C0_MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_WIDTH                            24
#define I3C0_MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_MASK                             (0xffffff << I3C0_MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_POS)
#define I3C0_MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_SET(x)                           (((x) & 0xffffff ) << I3C0_MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_POS)
#define I3C0_MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_CLEAR                            (~I3C0_MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_MASK)
#define I3C0_MAX_READ_TURNAROUND__MXDS_MAX_RD_TURN_RESET                            0x0

/* Register MAX_DATA_SPEED */
#define I3C0_MAX_DATA_SPEED_OFFSET                                                  0x84
#define I3C0_MAX_DATA_SPEED_SIZE                                                    32
#define I3C0_MAX_DATA_SPEED_RESET                                                   0x0

/* Fields for register MAX_DATA_SPEED */

/* Field Rsvd definitions */
#define I3C0_MAX_DATA_SPEED__Rsvd1_POS                                              19
#define I3C0_MAX_DATA_SPEED__Rsvd1_WIDTH                                            13
#define I3C0_MAX_DATA_SPEED__Rsvd1_MASK                                             (0x1fff << I3C0_MAX_DATA_SPEED__Rsvd1_POS)
#define I3C0_MAX_DATA_SPEED__Rsvd1_SET(x)                                           (((x) & 0x1fff ) << I3C0_MAX_DATA_SPEED__Rsvd1_POS)
#define I3C0_MAX_DATA_SPEED__Rsvd1_CLEAR                                            (~I3C0_MAX_DATA_SPEED__Rsvd1_MASK)
#define I3C0_MAX_DATA_SPEED__Rsvd1_RESET                                            0x0

/* Field MXDS_CLK_DATA_TURN definitions */
#define I3C0_MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_POS                                 16
#define I3C0_MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_WIDTH                               3
#define I3C0_MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_MASK                                (0x7 << I3C0_MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_POS)
#define I3C0_MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_SET(x)                              (((x) & 0x7 ) << I3C0_MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_POS)
#define I3C0_MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_CLEAR                               (~I3C0_MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_MASK)
#define I3C0_MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_RESET                               0x0

/* Field Rsvd definitions */
#define I3C0_MAX_DATA_SPEED__Rsvd2_POS                                              11
#define I3C0_MAX_DATA_SPEED__Rsvd2_WIDTH                                            5
#define I3C0_MAX_DATA_SPEED__Rsvd2_MASK                                             (0x1f << I3C0_MAX_DATA_SPEED__Rsvd2_POS)
#define I3C0_MAX_DATA_SPEED__Rsvd2_SET(x)                                           (((x) & 0x1f ) << I3C0_MAX_DATA_SPEED__Rsvd2_POS)
#define I3C0_MAX_DATA_SPEED__Rsvd2_CLEAR                                            (~I3C0_MAX_DATA_SPEED__Rsvd2_MASK)
#define I3C0_MAX_DATA_SPEED__Rsvd2_RESET                                            0x0

/* Field MXDS_MAX_RD_SPEED definitions */
#define I3C0_MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_POS                                  8
#define I3C0_MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_WIDTH                                3
#define I3C0_MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_MASK                                 (0x7 << I3C0_MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_POS)
#define I3C0_MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_SET(x)                               (((x) & 0x7 ) << I3C0_MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_POS)
#define I3C0_MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_CLEAR                                (~I3C0_MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_MASK)
#define I3C0_MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_RESET                                0x0

/* Field Rsvd definitions */
#define I3C0_MAX_DATA_SPEED__Rsvd3_POS                                              3
#define I3C0_MAX_DATA_SPEED__Rsvd3_WIDTH                                            5
#define I3C0_MAX_DATA_SPEED__Rsvd3_MASK                                             (0x1f << I3C0_MAX_DATA_SPEED__Rsvd3_POS)
#define I3C0_MAX_DATA_SPEED__Rsvd3_SET(x)                                           (((x) & 0x1f ) << I3C0_MAX_DATA_SPEED__Rsvd3_POS)
#define I3C0_MAX_DATA_SPEED__Rsvd3_CLEAR                                            (~I3C0_MAX_DATA_SPEED__Rsvd3_MASK)
#define I3C0_MAX_DATA_SPEED__Rsvd3_RESET                                            0x0

/* Field MXDS_MAX_WR_SPEED definitions */
#define I3C0_MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_POS                                  0
#define I3C0_MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_WIDTH                                3
#define I3C0_MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_MASK                                 (0x7 << I3C0_MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_POS)
#define I3C0_MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_SET(x)                               (((x) & 0x7 ) << I3C0_MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_POS)
#define I3C0_MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_CLEAR                                (~I3C0_MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_MASK)
#define I3C0_MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_RESET                                0x0

/* Register SLV_INTR_REQ */
#define I3C0_SLV_INTR_REQ_OFFSET                                                    0x8c
#define I3C0_SLV_INTR_REQ_SIZE                                                      32
#define I3C0_SLV_INTR_REQ_RESET                                                     0x0

/* Fields for register SLV_INTR_REQ */

/* Field Rsvd definitions */
#define I3C0_SLV_INTR_REQ__Rsvd1_POS                                                24
#define I3C0_SLV_INTR_REQ__Rsvd1_WIDTH                                              8
#define I3C0_SLV_INTR_REQ__Rsvd1_MASK                                               (0xff << I3C0_SLV_INTR_REQ__Rsvd1_POS)
#define I3C0_SLV_INTR_REQ__Rsvd1_SET(x)                                             (((x) & 0xff ) << I3C0_SLV_INTR_REQ__Rsvd1_POS)
#define I3C0_SLV_INTR_REQ__Rsvd1_CLEAR                                              (~I3C0_SLV_INTR_REQ__Rsvd1_MASK)
#define I3C0_SLV_INTR_REQ__Rsvd1_RESET                                              0x0

/* Field SIR_DATA_LENGTH definitions */
#define I3C0_SLV_INTR_REQ__SIR_DATA_LENGTH_POS                                      16
#define I3C0_SLV_INTR_REQ__SIR_DATA_LENGTH_WIDTH                                    8
#define I3C0_SLV_INTR_REQ__SIR_DATA_LENGTH_MASK                                     (0xff << I3C0_SLV_INTR_REQ__SIR_DATA_LENGTH_POS)
#define I3C0_SLV_INTR_REQ__SIR_DATA_LENGTH_SET(x)                                   (((x) & 0xff ) << I3C0_SLV_INTR_REQ__SIR_DATA_LENGTH_POS)
#define I3C0_SLV_INTR_REQ__SIR_DATA_LENGTH_CLEAR                                    (~I3C0_SLV_INTR_REQ__SIR_DATA_LENGTH_MASK)
#define I3C0_SLV_INTR_REQ__SIR_DATA_LENGTH_RESET                                    0x0

/* Field MDB definitions */
#define I3C0_SLV_INTR_REQ__MDB_POS                                                  8
#define I3C0_SLV_INTR_REQ__MDB_WIDTH                                                8
#define I3C0_SLV_INTR_REQ__MDB_MASK                                                 (0xff << I3C0_SLV_INTR_REQ__MDB_POS)
#define I3C0_SLV_INTR_REQ__MDB_SET(x)                                               (((x) & 0xff ) << I3C0_SLV_INTR_REQ__MDB_POS)
#define I3C0_SLV_INTR_REQ__MDB_CLEAR                                                (~I3C0_SLV_INTR_REQ__MDB_MASK)
#define I3C0_SLV_INTR_REQ__MDB_RESET                                                0x0

/* Field Rsvd definitions */
#define I3C0_SLV_INTR_REQ__Rsvd2_POS                                                5
#define I3C0_SLV_INTR_REQ__Rsvd2_WIDTH                                              3
#define I3C0_SLV_INTR_REQ__Rsvd2_MASK                                               (0x7 << I3C0_SLV_INTR_REQ__Rsvd2_POS)
#define I3C0_SLV_INTR_REQ__Rsvd2_SET(x)                                             (((x) & 0x7 ) << I3C0_SLV_INTR_REQ__Rsvd2_POS)
#define I3C0_SLV_INTR_REQ__Rsvd2_CLEAR                                              (~I3C0_SLV_INTR_REQ__Rsvd2_MASK)
#define I3C0_SLV_INTR_REQ__Rsvd2_RESET                                              0x0

/* Field TS definitions */
#define I3C0_SLV_INTR_REQ__TS_POS                                                   4
#define I3C0_SLV_INTR_REQ__TS_WIDTH                                                 1
#define I3C0_SLV_INTR_REQ__TS_MASK                                                  (0x1 << I3C0_SLV_INTR_REQ__TS_POS)
#define I3C0_SLV_INTR_REQ__TS_SET(x)                                                (((x) & 0x1 ) << I3C0_SLV_INTR_REQ__TS_POS)
#define I3C0_SLV_INTR_REQ__TS_CLEAR                                                 (~I3C0_SLV_INTR_REQ__TS_MASK)
#define I3C0_SLV_INTR_REQ__TS_RESET                                                 0x0

/* Field MR definitions */
#define I3C0_SLV_INTR_REQ__MR_POS                                                   3
#define I3C0_SLV_INTR_REQ__MR_WIDTH                                                 1
#define I3C0_SLV_INTR_REQ__MR_MASK                                                  (0x1 << I3C0_SLV_INTR_REQ__MR_POS)
#define I3C0_SLV_INTR_REQ__MR_SET(x)                                                (((x) & 0x1 ) << I3C0_SLV_INTR_REQ__MR_POS)
#define I3C0_SLV_INTR_REQ__MR_CLEAR                                                 (~I3C0_SLV_INTR_REQ__MR_MASK)
#define I3C0_SLV_INTR_REQ__MR_RESET                                                 0x0

/* Field SIR_CTRL definitions */
#define I3C0_SLV_INTR_REQ__SIR_CTRL_POS                                             1
#define I3C0_SLV_INTR_REQ__SIR_CTRL_WIDTH                                           2
#define I3C0_SLV_INTR_REQ__SIR_CTRL_MASK                                            (0x3 << I3C0_SLV_INTR_REQ__SIR_CTRL_POS)
#define I3C0_SLV_INTR_REQ__SIR_CTRL_SET(x)                                          (((x) & 0x3 ) << I3C0_SLV_INTR_REQ__SIR_CTRL_POS)
#define I3C0_SLV_INTR_REQ__SIR_CTRL_CLEAR                                           (~I3C0_SLV_INTR_REQ__SIR_CTRL_MASK)
#define I3C0_SLV_INTR_REQ__SIR_CTRL_RESET                                           0x0

/* Field SIR definitions */
#define I3C0_SLV_INTR_REQ__SIR_POS                                                  0
#define I3C0_SLV_INTR_REQ__SIR_WIDTH                                                1
#define I3C0_SLV_INTR_REQ__SIR_MASK                                                 (0x1 << I3C0_SLV_INTR_REQ__SIR_POS)
#define I3C0_SLV_INTR_REQ__SIR_SET(x)                                               (((x) & 0x1 ) << I3C0_SLV_INTR_REQ__SIR_POS)
#define I3C0_SLV_INTR_REQ__SIR_CLEAR                                                (~I3C0_SLV_INTR_REQ__SIR_MASK)
#define I3C0_SLV_INTR_REQ__SIR_RESET                                                0x0

/* Register SLV_SIR_DATA */
#define I3C0_SLV_SIR_DATA_OFFSET                                                    0x94
#define I3C0_SLV_SIR_DATA_SIZE                                                      32
#define I3C0_SLV_SIR_DATA_RESET                                                     0x0

/* Fields for register SLV_SIR_DATA */

/* Field SIR_DATA_BYTE3 definitions */
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE3_POS                                       24
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE3_WIDTH                                     8
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE3_MASK                                      (0xff << I3C0_SLV_SIR_DATA__SIR_DATA_BYTE3_POS)
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE3_SET(x)                                    (((x) & 0xff ) << I3C0_SLV_SIR_DATA__SIR_DATA_BYTE3_POS)
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE3_CLEAR                                     (~I3C0_SLV_SIR_DATA__SIR_DATA_BYTE3_MASK)
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE3_RESET                                     0x0

/* Field SIR_DATA_BYTE2 definitions */
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE2_POS                                       16
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE2_WIDTH                                     8
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE2_MASK                                      (0xff << I3C0_SLV_SIR_DATA__SIR_DATA_BYTE2_POS)
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE2_SET(x)                                    (((x) & 0xff ) << I3C0_SLV_SIR_DATA__SIR_DATA_BYTE2_POS)
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE2_CLEAR                                     (~I3C0_SLV_SIR_DATA__SIR_DATA_BYTE2_MASK)
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE2_RESET                                     0x0

/* Field SIR_DATA_BYTE1 definitions */
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE1_POS                                       8
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE1_WIDTH                                     8
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE1_MASK                                      (0xff << I3C0_SLV_SIR_DATA__SIR_DATA_BYTE1_POS)
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE1_SET(x)                                    (((x) & 0xff ) << I3C0_SLV_SIR_DATA__SIR_DATA_BYTE1_POS)
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE1_CLEAR                                     (~I3C0_SLV_SIR_DATA__SIR_DATA_BYTE1_MASK)
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE1_RESET                                     0x0

/* Field SIR_DATA_BYTE0 definitions */
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE0_POS                                       0
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE0_WIDTH                                     8
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE0_MASK                                      (0xff << I3C0_SLV_SIR_DATA__SIR_DATA_BYTE0_POS)
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE0_SET(x)                                    (((x) & 0xff ) << I3C0_SLV_SIR_DATA__SIR_DATA_BYTE0_POS)
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE0_CLEAR                                     (~I3C0_SLV_SIR_DATA__SIR_DATA_BYTE0_MASK)
#define I3C0_SLV_SIR_DATA__SIR_DATA_BYTE0_RESET                                     0x0

/* Register SLV_IBI_RESP */
#define I3C0_SLV_IBI_RESP_OFFSET                                                    0x98
#define I3C0_SLV_IBI_RESP_SIZE                                                      32
#define I3C0_SLV_IBI_RESP_RESET                                                     0x0

/* Fields for register SLV_IBI_RESP */

/* Field Rsvd definitions */
#define I3C0_SLV_IBI_RESP__Rsvd1_POS                                                24
#define I3C0_SLV_IBI_RESP__Rsvd1_WIDTH                                              8
#define I3C0_SLV_IBI_RESP__Rsvd1_MASK                                               (0xff << I3C0_SLV_IBI_RESP__Rsvd1_POS)
#define I3C0_SLV_IBI_RESP__Rsvd1_SET(x)                                             (((x) & 0xff ) << I3C0_SLV_IBI_RESP__Rsvd1_POS)
#define I3C0_SLV_IBI_RESP__Rsvd1_CLEAR                                              (~I3C0_SLV_IBI_RESP__Rsvd1_MASK)
#define I3C0_SLV_IBI_RESP__Rsvd1_RESET                                              0x0

/* Field SIR_RESP_DATA_LENGTH definitions */
#define I3C0_SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_POS                                 8
#define I3C0_SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_WIDTH                               16
#define I3C0_SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_MASK                                (0xffff << I3C0_SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_POS)
#define I3C0_SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_SET(x)                              (((x) & 0xffff ) << I3C0_SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_POS)
#define I3C0_SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_CLEAR                               (~I3C0_SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_MASK)
#define I3C0_SLV_IBI_RESP__SIR_RESP_DATA_LENGTH_RESET                               0x0

/* Field Rsvd definitions */
#define I3C0_SLV_IBI_RESP__Rsvd2_POS                                                2
#define I3C0_SLV_IBI_RESP__Rsvd2_WIDTH                                              6
#define I3C0_SLV_IBI_RESP__Rsvd2_MASK                                               (0x3f << I3C0_SLV_IBI_RESP__Rsvd2_POS)
#define I3C0_SLV_IBI_RESP__Rsvd2_SET(x)                                             (((x) & 0x3f ) << I3C0_SLV_IBI_RESP__Rsvd2_POS)
#define I3C0_SLV_IBI_RESP__Rsvd2_CLEAR                                              (~I3C0_SLV_IBI_RESP__Rsvd2_MASK)
#define I3C0_SLV_IBI_RESP__Rsvd2_RESET                                              0x0

/* Field IBI_STS definitions */
#define I3C0_SLV_IBI_RESP__IBI_STS_POS                                              0
#define I3C0_SLV_IBI_RESP__IBI_STS_WIDTH                                            2
#define I3C0_SLV_IBI_RESP__IBI_STS_MASK                                             (0x3 << I3C0_SLV_IBI_RESP__IBI_STS_POS)
#define I3C0_SLV_IBI_RESP__IBI_STS_SET(x)                                           (((x) & 0x3 ) << I3C0_SLV_IBI_RESP__IBI_STS_POS)
#define I3C0_SLV_IBI_RESP__IBI_STS_CLEAR                                            (~I3C0_SLV_IBI_RESP__IBI_STS_MASK)
#define I3C0_SLV_IBI_RESP__IBI_STS_RESET                                            0x0

/* Register DEVICE_CTRL_EXTENDED */
#define I3C0_DEVICE_CTRL_EXTENDED_OFFSET                                            0xb0
#define I3C0_DEVICE_CTRL_EXTENDED_SIZE                                              32
#define I3C0_DEVICE_CTRL_EXTENDED_RESET                                             0x0

/* Fields for register DEVICE_CTRL_EXTENDED */

/* Field Rsvd definitions */
#define I3C0_DEVICE_CTRL_EXTENDED__Rsvd1_POS                                        4
#define I3C0_DEVICE_CTRL_EXTENDED__Rsvd1_WIDTH                                      28
#define I3C0_DEVICE_CTRL_EXTENDED__Rsvd1_MASK                                       (0xfffffff << I3C0_DEVICE_CTRL_EXTENDED__Rsvd1_POS)
#define I3C0_DEVICE_CTRL_EXTENDED__Rsvd1_SET(x)                                     (((x) & 0xfffffff ) << I3C0_DEVICE_CTRL_EXTENDED__Rsvd1_POS)
#define I3C0_DEVICE_CTRL_EXTENDED__Rsvd1_CLEAR                                      (~I3C0_DEVICE_CTRL_EXTENDED__Rsvd1_MASK)
#define I3C0_DEVICE_CTRL_EXTENDED__Rsvd1_RESET                                      0x0

/* Field REQMST_ACK_CTRL definitions */
#define I3C0_DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_POS                              3
#define I3C0_DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_WIDTH                            1
#define I3C0_DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_MASK                             (0x1 << I3C0_DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_POS)
#define I3C0_DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_SET(x)                           (((x) & 0x1 ) << I3C0_DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_POS)
#define I3C0_DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_CLEAR                            (~I3C0_DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_MASK)
#define I3C0_DEVICE_CTRL_EXTENDED__REQMST_ACK_CTRL_RESET                            0x0

/* Field Rsvd definitions */
#define I3C0_DEVICE_CTRL_EXTENDED__Rsvd2_POS                                        2
#define I3C0_DEVICE_CTRL_EXTENDED__Rsvd2_WIDTH                                      1
#define I3C0_DEVICE_CTRL_EXTENDED__Rsvd2_MASK                                       (0x1 << I3C0_DEVICE_CTRL_EXTENDED__Rsvd2_POS)
#define I3C0_DEVICE_CTRL_EXTENDED__Rsvd2_SET(x)                                     (((x) & 0x1 ) << I3C0_DEVICE_CTRL_EXTENDED__Rsvd2_POS)
#define I3C0_DEVICE_CTRL_EXTENDED__Rsvd2_CLEAR                                      (~I3C0_DEVICE_CTRL_EXTENDED__Rsvd2_MASK)
#define I3C0_DEVICE_CTRL_EXTENDED__Rsvd2_RESET                                      0x0

/* Field DEV_OPERATION_MODE definitions */
#define I3C0_DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_POS                           0
#define I3C0_DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_WIDTH                         2
#define I3C0_DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_MASK                          (0x3 << I3C0_DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_POS)
#define I3C0_DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_SET(x)                        (((x) & 0x3 ) << I3C0_DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_POS)
#define I3C0_DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_CLEAR                         (~I3C0_DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_MASK)
#define I3C0_DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_RESET                         0x0

/* Register SCL_I3C_OD_TIMING */
#define I3C0_SCL_I3C_OD_TIMING_OFFSET                                               0xb4
#define I3C0_SCL_I3C_OD_TIMING_SIZE                                                 32
#define I3C0_SCL_I3C_OD_TIMING_RESET                                                0xa0010

/* Fields for register SCL_I3C_OD_TIMING */

/* Field Rsvd definitions */
#define I3C0_SCL_I3C_OD_TIMING__Rsvd1_POS                                           24
#define I3C0_SCL_I3C_OD_TIMING__Rsvd1_WIDTH                                         8
#define I3C0_SCL_I3C_OD_TIMING__Rsvd1_MASK                                          (0xff << I3C0_SCL_I3C_OD_TIMING__Rsvd1_POS)
#define I3C0_SCL_I3C_OD_TIMING__Rsvd1_SET(x)                                        (((x) & 0xff ) << I3C0_SCL_I3C_OD_TIMING__Rsvd1_POS)
#define I3C0_SCL_I3C_OD_TIMING__Rsvd1_CLEAR                                         (~I3C0_SCL_I3C_OD_TIMING__Rsvd1_MASK)
#define I3C0_SCL_I3C_OD_TIMING__Rsvd1_RESET                                         0x0

/* Field I3C_OD_HCNT definitions */
#define I3C0_SCL_I3C_OD_TIMING__I3C_OD_HCNT_POS                                     16
#define I3C0_SCL_I3C_OD_TIMING__I3C_OD_HCNT_WIDTH                                   8
#define I3C0_SCL_I3C_OD_TIMING__I3C_OD_HCNT_MASK                                    (0xff << I3C0_SCL_I3C_OD_TIMING__I3C_OD_HCNT_POS)
#define I3C0_SCL_I3C_OD_TIMING__I3C_OD_HCNT_SET(x)                                  (((x) & 0xff ) << I3C0_SCL_I3C_OD_TIMING__I3C_OD_HCNT_POS)
#define I3C0_SCL_I3C_OD_TIMING__I3C_OD_HCNT_CLEAR                                   (~I3C0_SCL_I3C_OD_TIMING__I3C_OD_HCNT_MASK)
#define I3C0_SCL_I3C_OD_TIMING__I3C_OD_HCNT_RESET                                   0xa

/* Field Rsvd definitions */
#define I3C0_SCL_I3C_OD_TIMING__Rsvd2_POS                                           8
#define I3C0_SCL_I3C_OD_TIMING__Rsvd2_WIDTH                                         8
#define I3C0_SCL_I3C_OD_TIMING__Rsvd2_MASK                                          (0xff << I3C0_SCL_I3C_OD_TIMING__Rsvd2_POS)
#define I3C0_SCL_I3C_OD_TIMING__Rsvd2_SET(x)                                        (((x) & 0xff ) << I3C0_SCL_I3C_OD_TIMING__Rsvd2_POS)
#define I3C0_SCL_I3C_OD_TIMING__Rsvd2_CLEAR                                         (~I3C0_SCL_I3C_OD_TIMING__Rsvd2_MASK)
#define I3C0_SCL_I3C_OD_TIMING__Rsvd2_RESET                                         0x0

/* Field I3C_OD_LCNT definitions */
#define I3C0_SCL_I3C_OD_TIMING__I3C_OD_LCNT_POS                                     0
#define I3C0_SCL_I3C_OD_TIMING__I3C_OD_LCNT_WIDTH                                   8
#define I3C0_SCL_I3C_OD_TIMING__I3C_OD_LCNT_MASK                                    (0xff << I3C0_SCL_I3C_OD_TIMING__I3C_OD_LCNT_POS)
#define I3C0_SCL_I3C_OD_TIMING__I3C_OD_LCNT_SET(x)                                  (((x) & 0xff ) << I3C0_SCL_I3C_OD_TIMING__I3C_OD_LCNT_POS)
#define I3C0_SCL_I3C_OD_TIMING__I3C_OD_LCNT_CLEAR                                   (~I3C0_SCL_I3C_OD_TIMING__I3C_OD_LCNT_MASK)
#define I3C0_SCL_I3C_OD_TIMING__I3C_OD_LCNT_RESET                                   0x10

/* Register SCL_I3C_PP_TIMING */
#define I3C0_SCL_I3C_PP_TIMING_OFFSET                                               0xb8
#define I3C0_SCL_I3C_PP_TIMING_SIZE                                                 32
#define I3C0_SCL_I3C_PP_TIMING_RESET                                                0xa000a

/* Fields for register SCL_I3C_PP_TIMING */

/* Field Rsvd definitions */
#define I3C0_SCL_I3C_PP_TIMING__Rsvd1_POS                                           24
#define I3C0_SCL_I3C_PP_TIMING__Rsvd1_WIDTH                                         8
#define I3C0_SCL_I3C_PP_TIMING__Rsvd1_MASK                                          (0xff << I3C0_SCL_I3C_PP_TIMING__Rsvd1_POS)
#define I3C0_SCL_I3C_PP_TIMING__Rsvd1_SET(x)                                        (((x) & 0xff ) << I3C0_SCL_I3C_PP_TIMING__Rsvd1_POS)
#define I3C0_SCL_I3C_PP_TIMING__Rsvd1_CLEAR                                         (~I3C0_SCL_I3C_PP_TIMING__Rsvd1_MASK)
#define I3C0_SCL_I3C_PP_TIMING__Rsvd1_RESET                                         0x0

/* Field I3C_PP_HCNT definitions */
#define I3C0_SCL_I3C_PP_TIMING__I3C_PP_HCNT_POS                                     16
#define I3C0_SCL_I3C_PP_TIMING__I3C_PP_HCNT_WIDTH                                   8
#define I3C0_SCL_I3C_PP_TIMING__I3C_PP_HCNT_MASK                                    (0xff << I3C0_SCL_I3C_PP_TIMING__I3C_PP_HCNT_POS)
#define I3C0_SCL_I3C_PP_TIMING__I3C_PP_HCNT_SET(x)                                  (((x) & 0xff ) << I3C0_SCL_I3C_PP_TIMING__I3C_PP_HCNT_POS)
#define I3C0_SCL_I3C_PP_TIMING__I3C_PP_HCNT_CLEAR                                   (~I3C0_SCL_I3C_PP_TIMING__I3C_PP_HCNT_MASK)
#define I3C0_SCL_I3C_PP_TIMING__I3C_PP_HCNT_RESET                                   0xa

/* Field Rsvd definitions */
#define I3C0_SCL_I3C_PP_TIMING__Rsvd2_POS                                           8
#define I3C0_SCL_I3C_PP_TIMING__Rsvd2_WIDTH                                         8
#define I3C0_SCL_I3C_PP_TIMING__Rsvd2_MASK                                          (0xff << I3C0_SCL_I3C_PP_TIMING__Rsvd2_POS)
#define I3C0_SCL_I3C_PP_TIMING__Rsvd2_SET(x)                                        (((x) & 0xff ) << I3C0_SCL_I3C_PP_TIMING__Rsvd2_POS)
#define I3C0_SCL_I3C_PP_TIMING__Rsvd2_CLEAR                                         (~I3C0_SCL_I3C_PP_TIMING__Rsvd2_MASK)
#define I3C0_SCL_I3C_PP_TIMING__Rsvd2_RESET                                         0x0

/* Field I3C_PP_LCNT definitions */
#define I3C0_SCL_I3C_PP_TIMING__I3C_PP_LCNT_POS                                     0
#define I3C0_SCL_I3C_PP_TIMING__I3C_PP_LCNT_WIDTH                                   8
#define I3C0_SCL_I3C_PP_TIMING__I3C_PP_LCNT_MASK                                    (0xff << I3C0_SCL_I3C_PP_TIMING__I3C_PP_LCNT_POS)
#define I3C0_SCL_I3C_PP_TIMING__I3C_PP_LCNT_SET(x)                                  (((x) & 0xff ) << I3C0_SCL_I3C_PP_TIMING__I3C_PP_LCNT_POS)
#define I3C0_SCL_I3C_PP_TIMING__I3C_PP_LCNT_CLEAR                                   (~I3C0_SCL_I3C_PP_TIMING__I3C_PP_LCNT_MASK)
#define I3C0_SCL_I3C_PP_TIMING__I3C_PP_LCNT_RESET                                   0xa

/* Register SCL_I2C_FM_TIMING */
#define I3C0_SCL_I2C_FM_TIMING_OFFSET                                               0xbc
#define I3C0_SCL_I2C_FM_TIMING_SIZE                                                 32
#define I3C0_SCL_I2C_FM_TIMING_RESET                                                0x100010

/* Fields for register SCL_I2C_FM_TIMING */

/* Field I2C_FM_HCNT definitions */
#define I3C0_SCL_I2C_FM_TIMING__I2C_FM_HCNT_POS                                     16
#define I3C0_SCL_I2C_FM_TIMING__I2C_FM_HCNT_WIDTH                                   16
#define I3C0_SCL_I2C_FM_TIMING__I2C_FM_HCNT_MASK                                    (0xffff << I3C0_SCL_I2C_FM_TIMING__I2C_FM_HCNT_POS)
#define I3C0_SCL_I2C_FM_TIMING__I2C_FM_HCNT_SET(x)                                  (((x) & 0xffff ) << I3C0_SCL_I2C_FM_TIMING__I2C_FM_HCNT_POS)
#define I3C0_SCL_I2C_FM_TIMING__I2C_FM_HCNT_CLEAR                                   (~I3C0_SCL_I2C_FM_TIMING__I2C_FM_HCNT_MASK)
#define I3C0_SCL_I2C_FM_TIMING__I2C_FM_HCNT_RESET                                   0x10

/* Field I2C_FM_LCNT definitions */
#define I3C0_SCL_I2C_FM_TIMING__I2C_FM_LCNT_POS                                     0
#define I3C0_SCL_I2C_FM_TIMING__I2C_FM_LCNT_WIDTH                                   16
#define I3C0_SCL_I2C_FM_TIMING__I2C_FM_LCNT_MASK                                    (0xffff << I3C0_SCL_I2C_FM_TIMING__I2C_FM_LCNT_POS)
#define I3C0_SCL_I2C_FM_TIMING__I2C_FM_LCNT_SET(x)                                  (((x) & 0xffff ) << I3C0_SCL_I2C_FM_TIMING__I2C_FM_LCNT_POS)
#define I3C0_SCL_I2C_FM_TIMING__I2C_FM_LCNT_CLEAR                                   (~I3C0_SCL_I2C_FM_TIMING__I2C_FM_LCNT_MASK)
#define I3C0_SCL_I2C_FM_TIMING__I2C_FM_LCNT_RESET                                   0x10

/* Register SCL_I2C_FMP_TIMING */
#define I3C0_SCL_I2C_FMP_TIMING_OFFSET                                              0xc0
#define I3C0_SCL_I2C_FMP_TIMING_SIZE                                                32
#define I3C0_SCL_I2C_FMP_TIMING_RESET                                               0x100010

/* Fields for register SCL_I2C_FMP_TIMING */

/* Field Rsvd definitions */
#define I3C0_SCL_I2C_FMP_TIMING__Rsvd_POS                                           24
#define I3C0_SCL_I2C_FMP_TIMING__Rsvd_WIDTH                                         8
#define I3C0_SCL_I2C_FMP_TIMING__Rsvd_MASK                                          (0xff << I3C0_SCL_I2C_FMP_TIMING__Rsvd_POS)
#define I3C0_SCL_I2C_FMP_TIMING__Rsvd_SET(x)                                        (((x) & 0xff ) << I3C0_SCL_I2C_FMP_TIMING__Rsvd_POS)
#define I3C0_SCL_I2C_FMP_TIMING__Rsvd_CLEAR                                         (~I3C0_SCL_I2C_FMP_TIMING__Rsvd_MASK)
#define I3C0_SCL_I2C_FMP_TIMING__Rsvd_RESET                                         0x0

/* Field I2C_FMP_HCNT definitions */
#define I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_POS                                   16
#define I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_WIDTH                                 8
#define I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_MASK                                  (0xff << I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_POS)
#define I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_SET(x)                                (((x) & 0xff ) << I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_POS)
#define I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_CLEAR                                 (~I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_MASK)
#define I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_RESET                                 0x10

/* Field I2C_FMP_LCNT definitions */
#define I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_POS                                   0
#define I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_WIDTH                                 16
#define I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_MASK                                  (0xffff << I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_POS)
#define I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_SET(x)                                (((x) & 0xffff ) << I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_POS)
#define I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_CLEAR                                 (~I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_MASK)
#define I3C0_SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_RESET                                 0x10

/* Register SCL_EXT_LCNT_TIMING */
#define I3C0_SCL_EXT_LCNT_TIMING_OFFSET                                             0xc8
#define I3C0_SCL_EXT_LCNT_TIMING_SIZE                                               32
#define I3C0_SCL_EXT_LCNT_TIMING_RESET                                              0x20202020

/* Fields for register SCL_EXT_LCNT_TIMING */

/* Field I3C_EXT_LCNT_4 definitions */
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_POS                                24
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_WIDTH                              8
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_MASK                               (0xff << I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_POS)
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_SET(x)                             (((x) & 0xff ) << I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_POS)
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_CLEAR                              (~I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_MASK)
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_RESET                              0x20

/* Field I3C_EXT_LCNT_3 definitions */
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_POS                                16
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_WIDTH                              8
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_MASK                               (0xff << I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_POS)
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_SET(x)                             (((x) & 0xff ) << I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_POS)
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_CLEAR                              (~I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_MASK)
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_RESET                              0x20

/* Field I3C_EXT_LCNT_2 definitions */
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_POS                                8
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_WIDTH                              8
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_MASK                               (0xff << I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_POS)
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_SET(x)                             (((x) & 0xff ) << I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_POS)
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_CLEAR                              (~I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_MASK)
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_RESET                              0x20

/* Field I3C_EXT_LCNT_1 definitions */
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_POS                                0
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_WIDTH                              8
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_MASK                               (0xff << I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_POS)
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_SET(x)                             (((x) & 0xff ) << I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_POS)
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_CLEAR                              (~I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_MASK)
#define I3C0_SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_RESET                              0x20

/* Register SCL_EXT_TERMN_LCNT_TIMING */
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING_OFFSET                                       0xcc
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING_SIZE                                         32
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING_RESET                                        0x10000000

/* Fields for register SCL_EXT_TERMN_LCNT_TIMING */

/* Field STOP_HLD_CNT definitions */
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_POS                            28
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_WIDTH                          4
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_MASK                           (0xf << I3C0_SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_POS)
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_SET(x)                         (((x) & 0xf ) << I3C0_SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_POS)
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_CLEAR                          (~I3C0_SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_MASK)
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_RESET                          0x1

/* Field Rsvd definitions */
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__Rsvd_POS                                    4
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__Rsvd_WIDTH                                  24
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__Rsvd_MASK                                   (0xffffff << I3C0_SCL_EXT_TERMN_LCNT_TIMING__Rsvd_POS)
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__Rsvd_SET(x)                                 (((x) & 0xffffff ) << I3C0_SCL_EXT_TERMN_LCNT_TIMING__Rsvd_POS)
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__Rsvd_CLEAR                                  (~I3C0_SCL_EXT_TERMN_LCNT_TIMING__Rsvd_MASK)
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__Rsvd_RESET                                  0x0

/* Field I3C_EXT_TERMN_LCNT definitions */
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_POS                      0
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_WIDTH                    4
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_MASK                     (0xf << I3C0_SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_POS)
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_SET(x)                   (((x) & 0xf ) << I3C0_SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_POS)
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_CLEAR                    (~I3C0_SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_MASK)
#define I3C0_SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_RESET                    0x0

/* Register SDA_HOLD_SWITCH_DLY_TIMING */
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING_OFFSET                                      0xd0
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING_SIZE                                        32
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING_RESET                                       0x10000

/* Fields for register SDA_HOLD_SWITCH_DLY_TIMING */

/* Field Rsvd definitions */
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd1_POS                                  19
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd1_WIDTH                                13
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd1_MASK                                 (0x1fff << I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd1_POS)
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd1_SET(x)                               (((x) & 0x1fff ) << I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd1_POS)
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd1_CLEAR                                (~I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd1_MASK)
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd1_RESET                                0x0

/* Field SDA_TX_HOLD definitions */
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_POS                            16
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_WIDTH                          3
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_MASK                           (0x7 << I3C0_SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_POS)
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_SET(x)                         (((x) & 0x7 ) << I3C0_SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_POS)
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_CLEAR                          (~I3C0_SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_MASK)
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_RESET                          0x1

/* Field Rsvd definitions */
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd2_POS                                  0
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd2_WIDTH                                16
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd2_MASK                                 (0xffff << I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd2_POS)
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd2_SET(x)                               (((x) & 0xffff ) << I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd2_POS)
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd2_CLEAR                                (~I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd2_MASK)
#define I3C0_SDA_HOLD_SWITCH_DLY_TIMING__Rsvd2_RESET                                0x0

/* Register BUS_FREE_AVAIL_TIMING */
#define I3C0_BUS_FREE_AVAIL_TIMING_OFFSET                                           0xd4
#define I3C0_BUS_FREE_AVAIL_TIMING_SIZE                                             32
#define I3C0_BUS_FREE_AVAIL_TIMING_RESET                                            0x200020

/* Fields for register BUS_FREE_AVAIL_TIMING */

/* Field BUS_AVAILABLE_TIME definitions */
#define I3C0_BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_POS                          16
#define I3C0_BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_WIDTH                        16
#define I3C0_BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_MASK                         (0xffff << I3C0_BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_POS)
#define I3C0_BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_SET(x)                       (((x) & 0xffff ) << I3C0_BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_POS)
#define I3C0_BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_CLEAR                        (~I3C0_BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_MASK)
#define I3C0_BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_RESET                        0x20

/* Field BUS_FREE_TIME definitions */
#define I3C0_BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_POS                               0
#define I3C0_BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_WIDTH                             16
#define I3C0_BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_MASK                              (0xffff << I3C0_BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_POS)
#define I3C0_BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_SET(x)                            (((x) & 0xffff ) << I3C0_BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_POS)
#define I3C0_BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_CLEAR                             (~I3C0_BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_MASK)
#define I3C0_BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_RESET                             0x20

/* Register BUS_IDLE_TIMING */
#define I3C0_BUS_IDLE_TIMING_OFFSET                                                 0xd8
#define I3C0_BUS_IDLE_TIMING_SIZE                                                   32
#define I3C0_BUS_IDLE_TIMING_RESET                                                  0x20

/* Fields for register BUS_IDLE_TIMING */

/* Field Rsvd definitions */
#define I3C0_BUS_IDLE_TIMING__Rsvd_POS                                              20
#define I3C0_BUS_IDLE_TIMING__Rsvd_WIDTH                                            12
#define I3C0_BUS_IDLE_TIMING__Rsvd_MASK                                             (0xfff << I3C0_BUS_IDLE_TIMING__Rsvd_POS)
#define I3C0_BUS_IDLE_TIMING__Rsvd_SET(x)                                           (((x) & 0xfff ) << I3C0_BUS_IDLE_TIMING__Rsvd_POS)
#define I3C0_BUS_IDLE_TIMING__Rsvd_CLEAR                                            (~I3C0_BUS_IDLE_TIMING__Rsvd_MASK)
#define I3C0_BUS_IDLE_TIMING__Rsvd_RESET                                            0x0

/* Field BUS_IDLE_TIME definitions */
#define I3C0_BUS_IDLE_TIMING__BUS_IDLE_TIME_POS                                     0
#define I3C0_BUS_IDLE_TIMING__BUS_IDLE_TIME_WIDTH                                   20
#define I3C0_BUS_IDLE_TIMING__BUS_IDLE_TIME_MASK                                    (0xfffff << I3C0_BUS_IDLE_TIMING__BUS_IDLE_TIME_POS)
#define I3C0_BUS_IDLE_TIMING__BUS_IDLE_TIME_SET(x)                                  (((x) & 0xfffff ) << I3C0_BUS_IDLE_TIMING__BUS_IDLE_TIME_POS)
#define I3C0_BUS_IDLE_TIMING__BUS_IDLE_TIME_CLEAR                                   (~I3C0_BUS_IDLE_TIMING__BUS_IDLE_TIME_MASK)
#define I3C0_BUS_IDLE_TIMING__BUS_IDLE_TIME_RESET                                   0x20

/* Register I3C_VER_ID */
#define I3C0_I3C_VER_ID_OFFSET                                                      0xe0
#define I3C0_I3C_VER_ID_SIZE                                                        32
#define I3C0_I3C_VER_ID_RESET                                                       0x3130312a

/* Fields for register I3C_VER_ID */

/* Field I3C_VER_ID definitions */
#define I3C0_I3C_VER_ID__I3C_VER_ID_POS                                             0
#define I3C0_I3C_VER_ID__I3C_VER_ID_WIDTH                                           32
#define I3C0_I3C_VER_ID__I3C_VER_ID_MASK                                            (0xffffffff << I3C0_I3C_VER_ID__I3C_VER_ID_POS)
#define I3C0_I3C_VER_ID__I3C_VER_ID_SET(x)                                          (((x) & 0xffffffff ) << I3C0_I3C_VER_ID__I3C_VER_ID_POS)
#define I3C0_I3C_VER_ID__I3C_VER_ID_CLEAR                                           (~I3C0_I3C_VER_ID__I3C_VER_ID_MASK)
#define I3C0_I3C_VER_ID__I3C_VER_ID_RESET                                           0x3130312a

/* Register I3C_VER_TYPE */
#define I3C0_I3C_VER_TYPE_OFFSET                                                    0xe4
#define I3C0_I3C_VER_TYPE_SIZE                                                      32
#define I3C0_I3C_VER_TYPE_RESET                                                     0x6c633030

/* Fields for register I3C_VER_TYPE */

/* Field I3C_VER_TYPE definitions */
#define I3C0_I3C_VER_TYPE__I3C_VER_TYPE_POS                                         0
#define I3C0_I3C_VER_TYPE__I3C_VER_TYPE_WIDTH                                       32
#define I3C0_I3C_VER_TYPE__I3C_VER_TYPE_MASK                                        (0xffffffff << I3C0_I3C_VER_TYPE__I3C_VER_TYPE_POS)
#define I3C0_I3C_VER_TYPE__I3C_VER_TYPE_SET(x)                                      (((x) & 0xffffffff ) << I3C0_I3C_VER_TYPE__I3C_VER_TYPE_POS)
#define I3C0_I3C_VER_TYPE__I3C_VER_TYPE_CLEAR                                       (~I3C0_I3C_VER_TYPE__I3C_VER_TYPE_MASK)
#define I3C0_I3C_VER_TYPE__I3C_VER_TYPE_RESET                                       0x6c633030

/* Register QUEUE_SIZE_CAPABILITY */
#define I3C0_QUEUE_SIZE_CAPABILITY_OFFSET                                           0xe8
#define I3C0_QUEUE_SIZE_CAPABILITY_SIZE                                             32
#define I3C0_QUEUE_SIZE_CAPABILITY_RESET                                            0x11244

/* Fields for register QUEUE_SIZE_CAPABILITY */

/* Field Rsvd definitions */
#define I3C0_QUEUE_SIZE_CAPABILITY__Rsvd_POS                                        20
#define I3C0_QUEUE_SIZE_CAPABILITY__Rsvd_WIDTH                                      12
#define I3C0_QUEUE_SIZE_CAPABILITY__Rsvd_MASK                                       (0xfff << I3C0_QUEUE_SIZE_CAPABILITY__Rsvd_POS)
#define I3C0_QUEUE_SIZE_CAPABILITY__Rsvd_SET(x)                                     (((x) & 0xfff ) << I3C0_QUEUE_SIZE_CAPABILITY__Rsvd_POS)
#define I3C0_QUEUE_SIZE_CAPABILITY__Rsvd_CLEAR                                      (~I3C0_QUEUE_SIZE_CAPABILITY__Rsvd_MASK)
#define I3C0_QUEUE_SIZE_CAPABILITY__Rsvd_RESET                                      0x0

/* Field IBI_BUF_SIZE definitions */
#define I3C0_QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_POS                                16
#define I3C0_QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_WIDTH                              4
#define I3C0_QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_MASK                               (0xf << I3C0_QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_POS)
#define I3C0_QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_SET(x)                             (((x) & 0xf ) << I3C0_QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_POS)
#define I3C0_QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_CLEAR                              (~I3C0_QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_MASK)
#define I3C0_QUEUE_SIZE_CAPABILITY__IBI_BUF_SIZE_RESET                              0x1

/* Field RESP_BUF_SIZE definitions */
#define I3C0_QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_POS                               12
#define I3C0_QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_WIDTH                             4
#define I3C0_QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_MASK                              (0xf << I3C0_QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_POS)
#define I3C0_QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_SET(x)                            (((x) & 0xf ) << I3C0_QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_POS)
#define I3C0_QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_CLEAR                             (~I3C0_QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_MASK)
#define I3C0_QUEUE_SIZE_CAPABILITY__RESP_BUF_SIZE_RESET                             0x1

/* Field CMD_BUF_SIZE definitions */
#define I3C0_QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_POS                                8
#define I3C0_QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_WIDTH                              4
#define I3C0_QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_MASK                               (0xf << I3C0_QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_POS)
#define I3C0_QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_SET(x)                             (((x) & 0xf ) << I3C0_QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_POS)
#define I3C0_QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_CLEAR                              (~I3C0_QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_MASK)
#define I3C0_QUEUE_SIZE_CAPABILITY__CMD_BUF_SIZE_RESET                              0x2

/* Field RX_BUF_SIZE definitions */
#define I3C0_QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_POS                                 4
#define I3C0_QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_WIDTH                               4
#define I3C0_QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_MASK                                (0xf << I3C0_QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_POS)
#define I3C0_QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_SET(x)                              (((x) & 0xf ) << I3C0_QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_POS)
#define I3C0_QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_CLEAR                               (~I3C0_QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_MASK)
#define I3C0_QUEUE_SIZE_CAPABILITY__RX_BUF_SIZE_RESET                               0x4

/* Field TX_BUF_SIZE definitions */
#define I3C0_QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_POS                                 0
#define I3C0_QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_WIDTH                               4
#define I3C0_QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_MASK                                (0xf << I3C0_QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_POS)
#define I3C0_QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_SET(x)                              (((x) & 0xf ) << I3C0_QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_POS)
#define I3C0_QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_CLEAR                               (~I3C0_QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_MASK)
#define I3C0_QUEUE_SIZE_CAPABILITY__TX_BUF_SIZE_RESET                               0x4

/* Register DEV_CHAR_TABLE1_LOC1 */
#define I3C0_DEV_CHAR_TABLE1_LOC1_OFFSET                                            0x200
#define I3C0_DEV_CHAR_TABLE1_LOC1_SIZE                                              32
#define I3C0_DEV_CHAR_TABLE1_LOC1_RESET                                             0x0

/* Fields for register DEV_CHAR_TABLE1_LOC1 */

/* Field MSB_PROVISIONAL_ID definitions */
#define I3C0_DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_POS                           0
#define I3C0_DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_WIDTH                         32
#define I3C0_DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_MASK                          (0xffffffff << I3C0_DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_SET(x)                        (((x) & 0xffffffff ) << I3C0_DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_CLEAR                         (~I3C0_DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_MASK)
#define I3C0_DEV_CHAR_TABLE1_LOC1__MSB_PROVISIONAL_ID_RESET                         0x0

/* Register SEC_DEV_CHAR_TABLE1 */
#define I3C0_SEC_DEV_CHAR_TABLE1_OFFSET                                             0x200
#define I3C0_SEC_DEV_CHAR_TABLE1_SIZE                                               32
#define I3C0_SEC_DEV_CHAR_TABLE1_RESET                                              0x0

/* Fields for register SEC_DEV_CHAR_TABLE1 */

/* Field STATIC_ADDR definitions */
#define I3C0_SEC_DEV_CHAR_TABLE1__STATIC_ADDR_POS                                   24
#define I3C0_SEC_DEV_CHAR_TABLE1__STATIC_ADDR_WIDTH                                 8
#define I3C0_SEC_DEV_CHAR_TABLE1__STATIC_ADDR_MASK                                  (0xff << I3C0_SEC_DEV_CHAR_TABLE1__STATIC_ADDR_POS)
#define I3C0_SEC_DEV_CHAR_TABLE1__STATIC_ADDR_SET(x)                                (((x) & 0xff ) << I3C0_SEC_DEV_CHAR_TABLE1__STATIC_ADDR_POS)
#define I3C0_SEC_DEV_CHAR_TABLE1__STATIC_ADDR_CLEAR                                 (~I3C0_SEC_DEV_CHAR_TABLE1__STATIC_ADDR_MASK)
#define I3C0_SEC_DEV_CHAR_TABLE1__STATIC_ADDR_RESET                                 0x0

/* Field BCR_TYPE definitions */
#define I3C0_SEC_DEV_CHAR_TABLE1__BCR_TYPE_POS                                      16
#define I3C0_SEC_DEV_CHAR_TABLE1__BCR_TYPE_WIDTH                                    8
#define I3C0_SEC_DEV_CHAR_TABLE1__BCR_TYPE_MASK                                     (0xff << I3C0_SEC_DEV_CHAR_TABLE1__BCR_TYPE_POS)
#define I3C0_SEC_DEV_CHAR_TABLE1__BCR_TYPE_SET(x)                                   (((x) & 0xff ) << I3C0_SEC_DEV_CHAR_TABLE1__BCR_TYPE_POS)
#define I3C0_SEC_DEV_CHAR_TABLE1__BCR_TYPE_CLEAR                                    (~I3C0_SEC_DEV_CHAR_TABLE1__BCR_TYPE_MASK)
#define I3C0_SEC_DEV_CHAR_TABLE1__BCR_TYPE_RESET                                    0x0

/* Field DCR_TYPE definitions */
#define I3C0_SEC_DEV_CHAR_TABLE1__DCR_TYPE_POS                                      8
#define I3C0_SEC_DEV_CHAR_TABLE1__DCR_TYPE_WIDTH                                    8
#define I3C0_SEC_DEV_CHAR_TABLE1__DCR_TYPE_MASK                                     (0xff << I3C0_SEC_DEV_CHAR_TABLE1__DCR_TYPE_POS)
#define I3C0_SEC_DEV_CHAR_TABLE1__DCR_TYPE_SET(x)                                   (((x) & 0xff ) << I3C0_SEC_DEV_CHAR_TABLE1__DCR_TYPE_POS)
#define I3C0_SEC_DEV_CHAR_TABLE1__DCR_TYPE_CLEAR                                    (~I3C0_SEC_DEV_CHAR_TABLE1__DCR_TYPE_MASK)
#define I3C0_SEC_DEV_CHAR_TABLE1__DCR_TYPE_RESET                                    0x0

/* Field DYNAMIC_ADDR definitions */
#define I3C0_SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_POS                                  0
#define I3C0_SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_WIDTH                                8
#define I3C0_SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_MASK                                 (0xff << I3C0_SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_POS)
#define I3C0_SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_SET(x)                               (((x) & 0xff ) << I3C0_SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_POS)
#define I3C0_SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_CLEAR                                (~I3C0_SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_MASK)
#define I3C0_SEC_DEV_CHAR_TABLE1__DYNAMIC_ADDR_RESET                                0x0

/* Register DEV_CHAR_TABLE1_LOC2 */
#define I3C0_DEV_CHAR_TABLE1_LOC2_OFFSET                                            0x204
#define I3C0_DEV_CHAR_TABLE1_LOC2_SIZE                                              32
#define I3C0_DEV_CHAR_TABLE1_LOC2_RESET                                             0x0

/* Fields for register DEV_CHAR_TABLE1_LOC2 */

/* Field Rsvd definitions */
#define I3C0_DEV_CHAR_TABLE1_LOC2__Rsvd_POS                                         16
#define I3C0_DEV_CHAR_TABLE1_LOC2__Rsvd_WIDTH                                       16
#define I3C0_DEV_CHAR_TABLE1_LOC2__Rsvd_MASK                                        (0xffff << I3C0_DEV_CHAR_TABLE1_LOC2__Rsvd_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC2__Rsvd_SET(x)                                      (((x) & 0xffff ) << I3C0_DEV_CHAR_TABLE1_LOC2__Rsvd_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC2__Rsvd_CLEAR                                       (~I3C0_DEV_CHAR_TABLE1_LOC2__Rsvd_MASK)
#define I3C0_DEV_CHAR_TABLE1_LOC2__Rsvd_RESET                                       0x0

/* Field LSB_PROVISIONAL_ID definitions */
#define I3C0_DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_POS                           0
#define I3C0_DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_WIDTH                         16
#define I3C0_DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_MASK                          (0xffff << I3C0_DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_SET(x)                        (((x) & 0xffff ) << I3C0_DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_CLEAR                         (~I3C0_DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_MASK)
#define I3C0_DEV_CHAR_TABLE1_LOC2__LSB_PROVISIONAL_ID_RESET                         0x0

/* Register DEV_CHAR_TABLE1_LOC3 */
#define I3C0_DEV_CHAR_TABLE1_LOC3_OFFSET                                            0x208
#define I3C0_DEV_CHAR_TABLE1_LOC3_SIZE                                              32
#define I3C0_DEV_CHAR_TABLE1_LOC3_RESET                                             0x0

/* Fields for register DEV_CHAR_TABLE1_LOC3 */

/* Field Rsvd definitions */
#define I3C0_DEV_CHAR_TABLE1_LOC3__Rsvd_POS                                         16
#define I3C0_DEV_CHAR_TABLE1_LOC3__Rsvd_WIDTH                                       16
#define I3C0_DEV_CHAR_TABLE1_LOC3__Rsvd_MASK                                        (0xffff << I3C0_DEV_CHAR_TABLE1_LOC3__Rsvd_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC3__Rsvd_SET(x)                                      (((x) & 0xffff ) << I3C0_DEV_CHAR_TABLE1_LOC3__Rsvd_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC3__Rsvd_CLEAR                                       (~I3C0_DEV_CHAR_TABLE1_LOC3__Rsvd_MASK)
#define I3C0_DEV_CHAR_TABLE1_LOC3__Rsvd_RESET                                       0x0

/* Field BCR definitions */
#define I3C0_DEV_CHAR_TABLE1_LOC3__BCR_POS                                          8
#define I3C0_DEV_CHAR_TABLE1_LOC3__BCR_WIDTH                                        8
#define I3C0_DEV_CHAR_TABLE1_LOC3__BCR_MASK                                         (0xff << I3C0_DEV_CHAR_TABLE1_LOC3__BCR_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC3__BCR_SET(x)                                       (((x) & 0xff ) << I3C0_DEV_CHAR_TABLE1_LOC3__BCR_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC3__BCR_CLEAR                                        (~I3C0_DEV_CHAR_TABLE1_LOC3__BCR_MASK)
#define I3C0_DEV_CHAR_TABLE1_LOC3__BCR_RESET                                        0x0

/* Field DCR definitions */
#define I3C0_DEV_CHAR_TABLE1_LOC3__DCR_POS                                          0
#define I3C0_DEV_CHAR_TABLE1_LOC3__DCR_WIDTH                                        8
#define I3C0_DEV_CHAR_TABLE1_LOC3__DCR_MASK                                         (0xff << I3C0_DEV_CHAR_TABLE1_LOC3__DCR_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC3__DCR_SET(x)                                       (((x) & 0xff ) << I3C0_DEV_CHAR_TABLE1_LOC3__DCR_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC3__DCR_CLEAR                                        (~I3C0_DEV_CHAR_TABLE1_LOC3__DCR_MASK)
#define I3C0_DEV_CHAR_TABLE1_LOC3__DCR_RESET                                        0x0

/* Register DEV_CHAR_TABLE1_LOC4 */
#define I3C0_DEV_CHAR_TABLE1_LOC4_OFFSET                                            0x20c
#define I3C0_DEV_CHAR_TABLE1_LOC4_SIZE                                              32
#define I3C0_DEV_CHAR_TABLE1_LOC4_RESET                                             0x0

/* Fields for register DEV_CHAR_TABLE1_LOC4 */

/* Field Rsvd definitions */
#define I3C0_DEV_CHAR_TABLE1_LOC4__Rsvd_POS                                         8
#define I3C0_DEV_CHAR_TABLE1_LOC4__Rsvd_WIDTH                                       24
#define I3C0_DEV_CHAR_TABLE1_LOC4__Rsvd_MASK                                        (0xffffff << I3C0_DEV_CHAR_TABLE1_LOC4__Rsvd_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC4__Rsvd_SET(x)                                      (((x) & 0xffffff ) << I3C0_DEV_CHAR_TABLE1_LOC4__Rsvd_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC4__Rsvd_CLEAR                                       (~I3C0_DEV_CHAR_TABLE1_LOC4__Rsvd_MASK)
#define I3C0_DEV_CHAR_TABLE1_LOC4__Rsvd_RESET                                       0x0

/* Field DEV_DYNAMIC_ADDR definitions */
#define I3C0_DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_POS                             0
#define I3C0_DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_WIDTH                           8
#define I3C0_DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_MASK                            (0xff << I3C0_DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_SET(x)                          (((x) & 0xff ) << I3C0_DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_POS)
#define I3C0_DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_CLEAR                           (~I3C0_DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_MASK)
#define I3C0_DEV_CHAR_TABLE1_LOC4__DEV_DYNAMIC_ADDR_RESET                           0x0

/* Register DEV_ADDR_TABLE1_LOC1 */
#define I3C0_DEV_ADDR_TABLE1_LOC1_OFFSET                                            0x260
#define I3C0_DEV_ADDR_TABLE1_LOC1_SIZE                                              32
#define I3C0_DEV_ADDR_TABLE1_LOC1_RESET                                             0x0

/* Fields for register DEV_ADDR_TABLE1_LOC1 */

/* Field DEVICE definitions */
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEVICE_POS                                       31
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEVICE_WIDTH                                     1
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEVICE_MASK                                      (0x1 << I3C0_DEV_ADDR_TABLE1_LOC1__DEVICE_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEVICE_SET(x)                                    (((x) & 0x1 ) << I3C0_DEV_ADDR_TABLE1_LOC1__DEVICE_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEVICE_CLEAR                                     (~I3C0_DEV_ADDR_TABLE1_LOC1__DEVICE_MASK)
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEVICE_RESET                                     0x0

/* Field DEV_NACK_RETRY_CNT definitions */
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_POS                           29
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_WIDTH                         2
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_MASK                          (0x3 << I3C0_DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_SET(x)                        (((x) & 0x3 ) << I3C0_DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_CLEAR                         (~I3C0_DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_MASK)
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_RESET                         0x0

/* Field Rsvd definitions */
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd1_POS                                        24
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd1_WIDTH                                      5
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd1_MASK                                       (0x1f << I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd1_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd1_SET(x)                                     (((x) & 0x1f ) << I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd1_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd1_CLEAR                                      (~I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd1_MASK)
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd1_RESET                                      0x0

/* Field DEV_DYNAMIC_ADDR definitions */
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_POS                             16
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_WIDTH                           8
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_MASK                            (0xff << I3C0_DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_SET(x)                          (((x) & 0xff ) << I3C0_DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_CLEAR                           (~I3C0_DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_MASK)
#define I3C0_DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_RESET                           0x0

/* Field Rsvd definitions */
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd2_POS                                        15
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd2_WIDTH                                      1
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd2_MASK                                       (0x1 << I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd2_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd2_SET(x)                                     (((x) & 0x1 ) << I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd2_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd2_CLEAR                                      (~I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd2_MASK)
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd2_RESET                                      0x0

/* Field MR_REJECT definitions */
#define I3C0_DEV_ADDR_TABLE1_LOC1__MR_REJECT_POS                                    14
#define I3C0_DEV_ADDR_TABLE1_LOC1__MR_REJECT_WIDTH                                  1
#define I3C0_DEV_ADDR_TABLE1_LOC1__MR_REJECT_MASK                                   (0x1 << I3C0_DEV_ADDR_TABLE1_LOC1__MR_REJECT_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__MR_REJECT_SET(x)                                 (((x) & 0x1 ) << I3C0_DEV_ADDR_TABLE1_LOC1__MR_REJECT_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__MR_REJECT_CLEAR                                  (~I3C0_DEV_ADDR_TABLE1_LOC1__MR_REJECT_MASK)
#define I3C0_DEV_ADDR_TABLE1_LOC1__MR_REJECT_RESET                                  0x0

/* Field SIR_REJECT definitions */
#define I3C0_DEV_ADDR_TABLE1_LOC1__SIR_REJECT_POS                                   13
#define I3C0_DEV_ADDR_TABLE1_LOC1__SIR_REJECT_WIDTH                                 1
#define I3C0_DEV_ADDR_TABLE1_LOC1__SIR_REJECT_MASK                                  (0x1 << I3C0_DEV_ADDR_TABLE1_LOC1__SIR_REJECT_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__SIR_REJECT_SET(x)                                (((x) & 0x1 ) << I3C0_DEV_ADDR_TABLE1_LOC1__SIR_REJECT_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__SIR_REJECT_CLEAR                                 (~I3C0_DEV_ADDR_TABLE1_LOC1__SIR_REJECT_MASK)
#define I3C0_DEV_ADDR_TABLE1_LOC1__SIR_REJECT_RESET                                 0x0

/* Field IBI_WITH_DATA definitions */
#define I3C0_DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_POS                                12
#define I3C0_DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_WIDTH                              1
#define I3C0_DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_MASK                               (0x1 << I3C0_DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_SET(x)                             (((x) & 0x1 ) << I3C0_DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_CLEAR                              (~I3C0_DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_MASK)
#define I3C0_DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_RESET                              0x0

/* Field IBI_PEC_EN definitions */
#define I3C0_DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_POS                                   11
#define I3C0_DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_WIDTH                                 1
#define I3C0_DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_MASK                                  (0x1 << I3C0_DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_SET(x)                                (((x) & 0x1 ) << I3C0_DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_CLEAR                                 (~I3C0_DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_MASK)
#define I3C0_DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_RESET                                 0x0

/* Field Rsvd definitions */
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd3_POS                                        7
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd3_WIDTH                                      4
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd3_MASK                                       (0xf << I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd3_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd3_SET(x)                                     (((x) & 0xf ) << I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd3_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd3_CLEAR                                      (~I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd3_MASK)
#define I3C0_DEV_ADDR_TABLE1_LOC1__Rsvd3_RESET                                      0x0

/* Field STATIC_ADDRESS definitions */
#define I3C0_DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_POS                               0
#define I3C0_DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_WIDTH                             7
#define I3C0_DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_MASK                              (0x7f << I3C0_DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_SET(x)                            (((x) & 0x7f ) << I3C0_DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_POS)
#define I3C0_DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_CLEAR                             (~I3C0_DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_MASK)
#define I3C0_DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_RESET                             0x0


#ifdef __cplusplus
}
#endif

#endif // _I3C0_REGISTERS_H_
