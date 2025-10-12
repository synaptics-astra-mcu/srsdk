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

#ifndef _AON_I2C_REGISTERS_H_
#define _AON_I2C_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define AON_I2C_S_BASE_ADDRESS                                                      MEMMAP_AON_I2C_BASE_ADDRESS
#define AON_I2C_S_END_ADDRESS                                                       MEMMAP_AON_I2C_END_ADDRESS

#define AON_I2C_NS_BASE_ADDRESS                                                     MEMMAP_AON_I2C_NS_BASE_ADDRESS
#define AON_I2C_NS_END_ADDRESS                                                      MEMMAP_AON_I2C_NS_END_ADDRESS

#define AON_I2C_BASE_ADDRESS                                                        AON_I2C_S_BASE_ADDRESS
#define AON_I2C_END_ADDRESS                                                         AON_I2C_S_END_ADDRESS


/* Register I2C_SLAVE_AON_BASE_ADDRESS*/
#define AON_I2C_I2C_SLAVE_AON_BASE_ADDRESS_OFFSET                                   0x0
#define AON_I2C_I2C_SLAVE_AON_BASE_ADDRESS_SIZE                                     32
#define AON_I2C_I2C_SLAVE_AON_BASE_ADDRESS_RESET                                    0x0

/* Fields for register I2C_SLAVE_AON_BASE_ADDRESS */

/* Field I2C_BASE_ADDRESS definitions */
#define AON_I2C_I2C_SLAVE_AON_BASE_ADDRESS__I2C_BASE_ADDRESS_POS                    0
#define AON_I2C_I2C_SLAVE_AON_BASE_ADDRESS__I2C_BASE_ADDRESS_WIDTH                  32
#define AON_I2C_I2C_SLAVE_AON_BASE_ADDRESS__I2C_BASE_ADDRESS_MASK                   (0xffffffff << AON_I2C_I2C_SLAVE_AON_BASE_ADDRESS__I2C_BASE_ADDRESS_POS)
#define AON_I2C_I2C_SLAVE_AON_BASE_ADDRESS__I2C_BASE_ADDRESS_SET(x)                 (((x) & 0xffffffff ) << AON_I2C_I2C_SLAVE_AON_BASE_ADDRESS__I2C_BASE_ADDRESS_POS)
#define AON_I2C_I2C_SLAVE_AON_BASE_ADDRESS__I2C_BASE_ADDRESS_CLEAR                  (~AON_I2C_I2C_SLAVE_AON_BASE_ADDRESS__I2C_BASE_ADDRESS_MASK)
#define AON_I2C_I2C_SLAVE_AON_BASE_ADDRESS__I2C_BASE_ADDRESS_RESET                  0x0


/* Register I2C_SLAVE_AON_LIMIT_ADDRESS*/
#define AON_I2C_I2C_SLAVE_AON_LIMIT_ADDRESS_OFFSET                                  0x4
#define AON_I2C_I2C_SLAVE_AON_LIMIT_ADDRESS_SIZE                                    32
#define AON_I2C_I2C_SLAVE_AON_LIMIT_ADDRESS_RESET                                   0x20

/* Fields for register I2C_SLAVE_AON_LIMIT_ADDRESS */

/* Field I2C_LIMIT_ADDRESS definitions */
#define AON_I2C_I2C_SLAVE_AON_LIMIT_ADDRESS__I2C_LIMIT_ADDRESS_POS                  0
#define AON_I2C_I2C_SLAVE_AON_LIMIT_ADDRESS__I2C_LIMIT_ADDRESS_WIDTH                32
#define AON_I2C_I2C_SLAVE_AON_LIMIT_ADDRESS__I2C_LIMIT_ADDRESS_MASK                 (0xffffffff << AON_I2C_I2C_SLAVE_AON_LIMIT_ADDRESS__I2C_LIMIT_ADDRESS_POS)
#define AON_I2C_I2C_SLAVE_AON_LIMIT_ADDRESS__I2C_LIMIT_ADDRESS_SET(x)               (((x) & 0xffffffff ) << AON_I2C_I2C_SLAVE_AON_LIMIT_ADDRESS__I2C_LIMIT_ADDRESS_POS)
#define AON_I2C_I2C_SLAVE_AON_LIMIT_ADDRESS__I2C_LIMIT_ADDRESS_CLEAR                (~AON_I2C_I2C_SLAVE_AON_LIMIT_ADDRESS__I2C_LIMIT_ADDRESS_MASK)
#define AON_I2C_I2C_SLAVE_AON_LIMIT_ADDRESS__I2C_LIMIT_ADDRESS_RESET                0x20


/* Register I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT*/
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT_OFFSET                         0x8
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT_SIZE                           32
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT_RESET                          0x0

/* Fields for register I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT */

/* Field ZERO_INT_ENABLE definitions */
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_ENABLE_POS           0
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_ENABLE_WIDTH         1
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_ENABLE_MASK          (0x1 << AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_ENABLE_POS)
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_ENABLE_SET(x)        (((x) & 0x1 ) << AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_ENABLE_POS)
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_ENABLE_CLEAR         (~AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_ENABLE_MASK)
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_ENABLE_RESET         0x0

/* Field ZERO_INT_CLEAR definitions */
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_CLEAR_POS            1
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_CLEAR_WIDTH          1
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_CLEAR_MASK           (0x1 << AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_CLEAR_POS)
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_CLEAR_SET(x)         (((x) & 0x1 ) << AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_CLEAR_POS)
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_CLEAR_CLEAR          (~AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_CLEAR_MASK)
#define AON_I2C_I2C_SLAVE_AON_ZERO_ADDRESS_INTERRUPT__ZERO_INT_CLEAR_RESET          0x0


/* Register I2C_SLAVE_AON_LIMIT_INTERRUPT*/
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT_OFFSET                                0xC
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT_SIZE                                  32
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT_RESET                                 0x0

/* Fields for register I2C_SLAVE_AON_LIMIT_INTERRUPT */

/* Field LIMIT_INT_ENABLE definitions */
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_ENABLE_POS                 0
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_ENABLE_WIDTH               1
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_ENABLE_MASK                (0x1 << AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_ENABLE_POS)
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_ENABLE_SET(x)              (((x) & 0x1 ) << AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_ENABLE_POS)
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_ENABLE_CLEAR               (~AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_ENABLE_MASK)
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_ENABLE_RESET               0x0

/* Field LIMIT_INT_CLEAR definitions */
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_CLEAR_POS                  1
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_CLEAR_WIDTH                1
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_CLEAR_MASK                 (0x1 << AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_CLEAR_POS)
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_CLEAR_SET(x)               (((x) & 0x1 ) << AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_CLEAR_POS)
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_CLEAR_CLEAR                (~AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_CLEAR_MASK)
#define AON_I2C_I2C_SLAVE_AON_LIMIT_INTERRUPT__LIMIT_INT_CLEAR_RESET                0x0


/* Register I2C_SLAVE_AON_SLAVE_ADDRESS*/
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS_OFFSET                                  0x10
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS_SIZE                                    32
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS_RESET                                   0x7

/* Fields for register I2C_SLAVE_AON_SLAVE_ADDRESS */

/* Field SLAVE_ADDRESS definitions */
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__SLAVE_ADDRESS_POS                      0
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__SLAVE_ADDRESS_WIDTH                    7
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__SLAVE_ADDRESS_MASK                     (0x7f << AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__SLAVE_ADDRESS_POS)
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__SLAVE_ADDRESS_SET(x)                   (((x) & 0x7f ) << AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__SLAVE_ADDRESS_POS)
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__SLAVE_ADDRESS_CLEAR                    (~AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__SLAVE_ADDRESS_MASK)
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__SLAVE_ADDRESS_RESET                    0x7

/* Field DEV_ADDR_UPDATE definitions */
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__DEV_ADDR_UPDATE_POS                    7
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__DEV_ADDR_UPDATE_WIDTH                  1
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__DEV_ADDR_UPDATE_MASK                   (0x1 << AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__DEV_ADDR_UPDATE_POS)
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__DEV_ADDR_UPDATE_SET(x)                 (((x) & 0x1 ) << AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__DEV_ADDR_UPDATE_POS)
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__DEV_ADDR_UPDATE_CLEAR                  (~AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__DEV_ADDR_UPDATE_MASK)
#define AON_I2C_I2C_SLAVE_AON_SLAVE_ADDRESS__DEV_ADDR_UPDATE_RESET                  0x0


/* Register I2C_SLAVE_AON_SLAVE_OFFSET_SIZE*/
#define AON_I2C_I2C_SLAVE_AON_SLAVE_OFFSET_SIZE_OFFSET                              0x14
#define AON_I2C_I2C_SLAVE_AON_SLAVE_OFFSET_SIZE_SIZE                                32
#define AON_I2C_I2C_SLAVE_AON_SLAVE_OFFSET_SIZE_RESET                               0x3

/* Fields for register I2C_SLAVE_AON_SLAVE_OFFSET_SIZE */

/* Field ADDRESS_OFF_SIZE definitions */
#define AON_I2C_I2C_SLAVE_AON_SLAVE_OFFSET_SIZE__ADDRESS_OFF_SIZE_POS               0
#define AON_I2C_I2C_SLAVE_AON_SLAVE_OFFSET_SIZE__ADDRESS_OFF_SIZE_WIDTH             2
#define AON_I2C_I2C_SLAVE_AON_SLAVE_OFFSET_SIZE__ADDRESS_OFF_SIZE_MASK              (0x3 << AON_I2C_I2C_SLAVE_AON_SLAVE_OFFSET_SIZE__ADDRESS_OFF_SIZE_POS)
#define AON_I2C_I2C_SLAVE_AON_SLAVE_OFFSET_SIZE__ADDRESS_OFF_SIZE_SET(x)            (((x) & 0x3 ) << AON_I2C_I2C_SLAVE_AON_SLAVE_OFFSET_SIZE__ADDRESS_OFF_SIZE_POS)
#define AON_I2C_I2C_SLAVE_AON_SLAVE_OFFSET_SIZE__ADDRESS_OFF_SIZE_CLEAR             (~AON_I2C_I2C_SLAVE_AON_SLAVE_OFFSET_SIZE__ADDRESS_OFF_SIZE_MASK)
#define AON_I2C_I2C_SLAVE_AON_SLAVE_OFFSET_SIZE__ADDRESS_OFF_SIZE_RESET             0x3


/* Register I2C_SLAVE_AON_START_ADDRESS_0*/
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_0_OFFSET                                0x20
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_0_SIZE                                  32
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_0_RESET                                 0x0

/* Fields for register I2C_SLAVE_AON_START_ADDRESS_0 */

/* Field 0 definitions */
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_0__0_POS                                0
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_0__0_WIDTH                              32
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_0__0_MASK                               (0xffffffff << AON_I2C_I2C_SLAVE_AON_START_ADDRESS_0__0_POS)
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_0__0_SET(x)                             (((x) & 0xffffffff ) << AON_I2C_I2C_SLAVE_AON_START_ADDRESS_0__0_POS)
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_0__0_CLEAR                              (~AON_I2C_I2C_SLAVE_AON_START_ADDRESS_0__0_MASK)
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_0__0_RESET                              0x0


/* Register I2C_SLAVE_AON_START_ADDRESS_1*/
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_1_OFFSET                                0x24
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_1_SIZE                                  32
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_1_RESET                                 0x0

/* Fields for register I2C_SLAVE_AON_START_ADDRESS_1 */

/* Field 0 definitions */
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_1__0_POS                                0
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_1__0_WIDTH                              32
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_1__0_MASK                               (0xffffffff << AON_I2C_I2C_SLAVE_AON_START_ADDRESS_1__0_POS)
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_1__0_SET(x)                             (((x) & 0xffffffff ) << AON_I2C_I2C_SLAVE_AON_START_ADDRESS_1__0_POS)
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_1__0_CLEAR                              (~AON_I2C_I2C_SLAVE_AON_START_ADDRESS_1__0_MASK)
#define AON_I2C_I2C_SLAVE_AON_START_ADDRESS_1__0_RESET                              0x0


/* Register I2C_SLAVE_AON_END_ADDRESS_0*/
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_0_OFFSET                                  0x28
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_0_SIZE                                    32
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_0_RESET                                   0x0

/* Fields for register I2C_SLAVE_AON_END_ADDRESS_0 */

/* Field 0 definitions */
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_0__0_POS                                  0
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_0__0_WIDTH                                32
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_0__0_MASK                                 (0xffffffff << AON_I2C_I2C_SLAVE_AON_END_ADDRESS_0__0_POS)
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_0__0_SET(x)                               (((x) & 0xffffffff ) << AON_I2C_I2C_SLAVE_AON_END_ADDRESS_0__0_POS)
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_0__0_CLEAR                                (~AON_I2C_I2C_SLAVE_AON_END_ADDRESS_0__0_MASK)
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_0__0_RESET                                0x0


/* Register I2C_SLAVE_AON_END_ADDRESS_1*/
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_1_OFFSET                                  0x2C
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_1_SIZE                                    32
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_1_RESET                                   0x0

/* Fields for register I2C_SLAVE_AON_END_ADDRESS_1 */

/* Field 0 definitions */
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_1__0_POS                                  0
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_1__0_WIDTH                                32
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_1__0_MASK                                 (0xffffffff << AON_I2C_I2C_SLAVE_AON_END_ADDRESS_1__0_POS)
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_1__0_SET(x)                               (((x) & 0xffffffff ) << AON_I2C_I2C_SLAVE_AON_END_ADDRESS_1__0_POS)
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_1__0_CLEAR                                (~AON_I2C_I2C_SLAVE_AON_END_ADDRESS_1__0_MASK)
#define AON_I2C_I2C_SLAVE_AON_END_ADDRESS_1__0_RESET                                0x0


/* Register I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM*/
#define AON_I2C_I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM_OFFSET                        0x30
#define AON_I2C_I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM_SIZE                          32
#define AON_I2C_I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM_RESET                         0x0

/* Fields for register I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM */

/* Field 0 definitions */
#define AON_I2C_I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM__0_POS                        0
#define AON_I2C_I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM__0_WIDTH                      5
#define AON_I2C_I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM__0_MASK                       (0x1f << AON_I2C_I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM__0_POS)
#define AON_I2C_I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM__0_SET(x)                     (((x) & 0x1f ) << AON_I2C_I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM__0_POS)
#define AON_I2C_I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM__0_CLEAR                      (~AON_I2C_I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM__0_MASK)
#define AON_I2C_I2C_SLAVE_AON_SCL_SCLK_FILTER_DEL_NUM__0_RESET                      0x0


/* Register I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM*/
#define AON_I2C_I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM_OFFSET                         0x34
#define AON_I2C_I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM_SIZE                           32
#define AON_I2C_I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM_RESET                          0x0

/* Fields for register I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM */

/* Field 0 definitions */
#define AON_I2C_I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM__0_POS                         0
#define AON_I2C_I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM__0_WIDTH                       5
#define AON_I2C_I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM__0_MASK                        (0x1f << AON_I2C_I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM__0_POS)
#define AON_I2C_I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM__0_SET(x)                      (((x) & 0x1f ) << AON_I2C_I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM__0_POS)
#define AON_I2C_I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM__0_CLEAR                       (~AON_I2C_I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM__0_MASK)
#define AON_I2C_I2C_SLAVE_AON_SDA_SDI_FILTER_DEL_NUM__0_RESET                       0x0


/* Register I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION*/
#define AON_I2C_I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION_OFFSET                         0x38
#define AON_I2C_I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION_SIZE                           32
#define AON_I2C_I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION_RESET                          0x0

/* Fields for register I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION */

/* Field 0 definitions */
#define AON_I2C_I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION__0_POS                         0
#define AON_I2C_I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION__0_WIDTH                       2
#define AON_I2C_I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION__0_MASK                        (0x3 << AON_I2C_I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION__0_POS)
#define AON_I2C_I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION__0_SET(x)                      (((x) & 0x3 ) << AON_I2C_I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION__0_POS)
#define AON_I2C_I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION__0_CLEAR                       (~AON_I2C_I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION__0_MASK)
#define AON_I2C_I2C_SLAVE_AON_SOURCE_FOR_CALIBRATION__0_RESET                       0x0


#ifdef __cplusplus
}
#endif

#endif // _AON_I2C_REGISTERS_H_
