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

#ifndef _CSI2_DEV_MAIN_REGISTERS_H_
#define _CSI2_DEV_MAIN_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define CSI2_DEV_MAIN_S_BASE_ADDRESS                                                MEMMAP_CSI2_DEV_BASE_ADDRESS
#define CSI2_DEV_MAIN_S_END_ADDRESS                                                 MEMMAP_CSI2_DEV_END_ADDRESS

#define CSI2_DEV_MAIN_NS_BASE_ADDRESS                                               MEMMAP_CSI2_DEV_NS_BASE_ADDRESS
#define CSI2_DEV_MAIN_NS_END_ADDRESS                                                MEMMAP_CSI2_DEV_NS_END_ADDRESS

#define CSI2_DEV_MAIN_BASE_ADDRESS                                                  CSI2_DEV_MAIN_S_BASE_ADDRESS
#define CSI2_DEV_MAIN_END_ADDRESS                                                   CSI2_DEV_MAIN_S_END_ADDRESS

/* Register VERSION */
#define CSI2_DEV_VERSION_OFFSET                                                     0x0
#define CSI2_DEV_VERSION_SIZE                                                       32
#define CSI2_DEV_VERSION_RESET                                                      0x3133322a

/* Fields for register VERSION */

/* Field version definitions */
#define CSI2_DEV_VERSION__version_POS                                               0
#define CSI2_DEV_VERSION__version_WIDTH                                             32
#define CSI2_DEV_VERSION__version_MASK                                              (0xffffffff << CSI2_DEV_VERSION__version_POS)
#define CSI2_DEV_VERSION__version_SET(x)                                            (((x) & 0xffffffff ) << CSI2_DEV_VERSION__version_POS)
#define CSI2_DEV_VERSION__version_CLEAR                                             (~CSI2_DEV_VERSION__version_MASK)
#define CSI2_DEV_VERSION__version_RESET                                             0x3133322a

/* Register CSI2_RESETN */
#define CSI2_DEV_CSI2_RESETN_OFFSET                                                 0x4
#define CSI2_DEV_CSI2_RESETN_SIZE                                                   32
#define CSI2_DEV_CSI2_RESETN_RESET                                                  0x0

/* Fields for register CSI2_RESETN */

/* Field reserved_31_2 definitions */
#define CSI2_DEV_CSI2_RESETN__reserved_31_2_POS                                     2
#define CSI2_DEV_CSI2_RESETN__reserved_31_2_WIDTH                                   30
#define CSI2_DEV_CSI2_RESETN__reserved_31_2_MASK                                    (0x3fffffff << CSI2_DEV_CSI2_RESETN__reserved_31_2_POS)
#define CSI2_DEV_CSI2_RESETN__reserved_31_2_SET(x)                                  (((x) & 0x3fffffff ) << CSI2_DEV_CSI2_RESETN__reserved_31_2_POS)
#define CSI2_DEV_CSI2_RESETN__reserved_31_2_CLEAR                                   (~CSI2_DEV_CSI2_RESETN__reserved_31_2_MASK)
#define CSI2_DEV_CSI2_RESETN__reserved_31_2_RESET                                   0x0

/* Field reserved_1 definitions */
#define CSI2_DEV_CSI2_RESETN__reserved_1_POS                                        1
#define CSI2_DEV_CSI2_RESETN__reserved_1_WIDTH                                      1
#define CSI2_DEV_CSI2_RESETN__reserved_1_MASK                                       (0x1 << CSI2_DEV_CSI2_RESETN__reserved_1_POS)
#define CSI2_DEV_CSI2_RESETN__reserved_1_SET(x)                                     (((x) & 0x1 ) << CSI2_DEV_CSI2_RESETN__reserved_1_POS)
#define CSI2_DEV_CSI2_RESETN__reserved_1_CLEAR                                      (~CSI2_DEV_CSI2_RESETN__reserved_1_MASK)
#define CSI2_DEV_CSI2_RESETN__reserved_1_RESET                                      0x0

/* Field csi2_resetn_rw definitions */
#define CSI2_DEV_CSI2_RESETN__csi2_resetn_rw_POS                                    0
#define CSI2_DEV_CSI2_RESETN__csi2_resetn_rw_WIDTH                                  1
#define CSI2_DEV_CSI2_RESETN__csi2_resetn_rw_MASK                                   (0x1 << CSI2_DEV_CSI2_RESETN__csi2_resetn_rw_POS)
#define CSI2_DEV_CSI2_RESETN__csi2_resetn_rw_SET(x)                                 (((x) & 0x1 ) << CSI2_DEV_CSI2_RESETN__csi2_resetn_rw_POS)
#define CSI2_DEV_CSI2_RESETN__csi2_resetn_rw_CLEAR                                  (~CSI2_DEV_CSI2_RESETN__csi2_resetn_rw_MASK)
#define CSI2_DEV_CSI2_RESETN__csi2_resetn_rw_RESET                                  0x0

/* Register DATA_SCRAMBLING */
#define CSI2_DEV_DATA_SCRAMBLING_OFFSET                                             0x8
#define CSI2_DEV_DATA_SCRAMBLING_SIZE                                               32
#define CSI2_DEV_DATA_SCRAMBLING_RESET                                              0x0

/* Fields for register DATA_SCRAMBLING */

/* Field reserved_31_5 definitions */
#define CSI2_DEV_DATA_SCRAMBLING__reserved_31_5_POS                                 5
#define CSI2_DEV_DATA_SCRAMBLING__reserved_31_5_WIDTH                               27
#define CSI2_DEV_DATA_SCRAMBLING__reserved_31_5_MASK                                (0x7ffffff << CSI2_DEV_DATA_SCRAMBLING__reserved_31_5_POS)
#define CSI2_DEV_DATA_SCRAMBLING__reserved_31_5_SET(x)                              (((x) & 0x7ffffff ) << CSI2_DEV_DATA_SCRAMBLING__reserved_31_5_POS)
#define CSI2_DEV_DATA_SCRAMBLING__reserved_31_5_CLEAR                               (~CSI2_DEV_DATA_SCRAMBLING__reserved_31_5_MASK)
#define CSI2_DEV_DATA_SCRAMBLING__reserved_31_5_RESET                               0x0

/* Field reserved_4 definitions */
#define CSI2_DEV_DATA_SCRAMBLING__reserved_4_POS                                    4
#define CSI2_DEV_DATA_SCRAMBLING__reserved_4_WIDTH                                  1
#define CSI2_DEV_DATA_SCRAMBLING__reserved_4_MASK                                   (0x1 << CSI2_DEV_DATA_SCRAMBLING__reserved_4_POS)
#define CSI2_DEV_DATA_SCRAMBLING__reserved_4_SET(x)                                 (((x) & 0x1 ) << CSI2_DEV_DATA_SCRAMBLING__reserved_4_POS)
#define CSI2_DEV_DATA_SCRAMBLING__reserved_4_CLEAR                                  (~CSI2_DEV_DATA_SCRAMBLING__reserved_4_MASK)
#define CSI2_DEV_DATA_SCRAMBLING__reserved_4_RESET                                  0x0

/* Field reserved_3_1 definitions */
#define CSI2_DEV_DATA_SCRAMBLING__reserved_3_1_POS                                  1
#define CSI2_DEV_DATA_SCRAMBLING__reserved_3_1_WIDTH                                3
#define CSI2_DEV_DATA_SCRAMBLING__reserved_3_1_MASK                                 (0x7 << CSI2_DEV_DATA_SCRAMBLING__reserved_3_1_POS)
#define CSI2_DEV_DATA_SCRAMBLING__reserved_3_1_SET(x)                               (((x) & 0x7 ) << CSI2_DEV_DATA_SCRAMBLING__reserved_3_1_POS)
#define CSI2_DEV_DATA_SCRAMBLING__reserved_3_1_CLEAR                                (~CSI2_DEV_DATA_SCRAMBLING__reserved_3_1_MASK)
#define CSI2_DEV_DATA_SCRAMBLING__reserved_3_1_RESET                                0x0

/* Field data_scrambling_en definitions */
#define CSI2_DEV_DATA_SCRAMBLING__data_scrambling_en_POS                            0
#define CSI2_DEV_DATA_SCRAMBLING__data_scrambling_en_WIDTH                          1
#define CSI2_DEV_DATA_SCRAMBLING__data_scrambling_en_MASK                           (0x1 << CSI2_DEV_DATA_SCRAMBLING__data_scrambling_en_POS)
#define CSI2_DEV_DATA_SCRAMBLING__data_scrambling_en_SET(x)                         (((x) & 0x1 ) << CSI2_DEV_DATA_SCRAMBLING__data_scrambling_en_POS)
#define CSI2_DEV_DATA_SCRAMBLING__data_scrambling_en_CLEAR                          (~CSI2_DEV_DATA_SCRAMBLING__data_scrambling_en_MASK)
#define CSI2_DEV_DATA_SCRAMBLING__data_scrambling_en_RESET                          0x0

/* Register VER_TYPE */
#define CSI2_DEV_VER_TYPE_OFFSET                                                    0xc
#define CSI2_DEV_VER_TYPE_SIZE                                                      32
#define CSI2_DEV_VER_TYPE_RESET                                                     0xa000132

/* Fields for register VER_TYPE */

/* Field type_enum definitions */
#define CSI2_DEV_VER_TYPE__type_enum_POS                                            28
#define CSI2_DEV_VER_TYPE__type_enum_WIDTH                                          4
#define CSI2_DEV_VER_TYPE__type_enum_MASK                                           (0xf << CSI2_DEV_VER_TYPE__type_enum_POS)
#define CSI2_DEV_VER_TYPE__type_enum_SET(x)                                         (((x) & 0xf ) << CSI2_DEV_VER_TYPE__type_enum_POS)
#define CSI2_DEV_VER_TYPE__type_enum_CLEAR                                          (~CSI2_DEV_VER_TYPE__type_enum_MASK)
#define CSI2_DEV_VER_TYPE__type_enum_RESET                                          0x0

/* Field pkg_num definitions */
#define CSI2_DEV_VER_TYPE__pkg_num_POS                                              24
#define CSI2_DEV_VER_TYPE__pkg_num_WIDTH                                            4
#define CSI2_DEV_VER_TYPE__pkg_num_MASK                                             (0xf << CSI2_DEV_VER_TYPE__pkg_num_POS)
#define CSI2_DEV_VER_TYPE__pkg_num_SET(x)                                           (((x) & 0xf ) << CSI2_DEV_VER_TYPE__pkg_num_POS)
#define CSI2_DEV_VER_TYPE__pkg_num_CLEAR                                            (~CSI2_DEV_VER_TYPE__pkg_num_MASK)
#define CSI2_DEV_VER_TYPE__pkg_num_RESET                                            0xa

/* Field type_num definitions */
#define CSI2_DEV_VER_TYPE__type_num_POS                                             16
#define CSI2_DEV_VER_TYPE__type_num_WIDTH                                           8
#define CSI2_DEV_VER_TYPE__type_num_MASK                                            (0xff << CSI2_DEV_VER_TYPE__type_num_POS)
#define CSI2_DEV_VER_TYPE__type_num_SET(x)                                          (((x) & 0xff ) << CSI2_DEV_VER_TYPE__type_num_POS)
#define CSI2_DEV_VER_TYPE__type_num_CLEAR                                           (~CSI2_DEV_VER_TYPE__type_num_MASK)
#define CSI2_DEV_VER_TYPE__type_num_RESET                                           0x0

/* Field ver_number definitions */
#define CSI2_DEV_VER_TYPE__ver_number_POS                                           0
#define CSI2_DEV_VER_TYPE__ver_number_WIDTH                                         16
#define CSI2_DEV_VER_TYPE__ver_number_MASK                                          (0xffff << CSI2_DEV_VER_TYPE__ver_number_POS)
#define CSI2_DEV_VER_TYPE__ver_number_SET(x)                                        (((x) & 0xffff ) << CSI2_DEV_VER_TYPE__ver_number_POS)
#define CSI2_DEV_VER_TYPE__ver_number_CLEAR                                         (~CSI2_DEV_VER_TYPE__ver_number_MASK)
#define CSI2_DEV_VER_TYPE__ver_number_RESET                                         0x132


#ifdef __cplusplus
}
#endif

#endif // _CSI2_DEV_MAIN_REGISTERS_H_
