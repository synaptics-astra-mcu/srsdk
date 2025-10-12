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

#ifndef _LP_NN_MSS_REGISTERS_H_
#define _LP_NN_MSS_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define LP_NN_MSS_S_BASE_ADDRESS                                                    MEMMAP_LP_NN_MSS_BASE_ADDRESS
#define LP_NN_MSS_S_END_ADDRESS                                                     MEMMAP_LP_NN_MSS_END_ADDRESS

#define LP_NN_MSS_NS_BASE_ADDRESS                                                   MEMMAP_LP_NN_MSS_NS_BASE_ADDRESS
#define LP_NN_MSS_NS_END_ADDRESS                                                    MEMMAP_LP_NN_MSS_NS_END_ADDRESS

#define LP_NN_MSS_BASE_ADDRESS                                                      LP_NN_MSS_S_BASE_ADDRESS
#define LP_NN_MSS_END_ADDRESS                                                       LP_NN_MSS_S_END_ADDRESS


/* Register NN_MSS_SW_RST*/
#define LP_NN_MSS_SW_RST_OFFSET                                                     0x10000
#define LP_NN_MSS_SW_RST_SIZE                                                       32
#define LP_NN_MSS_SW_RST_RESET                                                      0x0

/* Fields for register NN_MSS_SW_RST */

/* Field SW_RST_ACCESS_INDX definitions */
#define LP_NN_MSS_SW_RST__SW_RST_ACCESS_INDX_POS                                    0
#define LP_NN_MSS_SW_RST__SW_RST_ACCESS_INDX_WIDTH                                  1
#define LP_NN_MSS_SW_RST__SW_RST_ACCESS_INDX_MASK                                   (0x1 << LP_NN_MSS_SW_RST__SW_RST_ACCESS_INDX_POS)
#define LP_NN_MSS_SW_RST__SW_RST_ACCESS_INDX_SET(x)                                 (((x) & 0x1 ) << LP_NN_MSS_SW_RST__SW_RST_ACCESS_INDX_POS)
#define LP_NN_MSS_SW_RST__SW_RST_ACCESS_INDX_CLEAR                                  (~LP_NN_MSS_SW_RST__SW_RST_ACCESS_INDX_MASK)
#define LP_NN_MSS_SW_RST__SW_RST_ACCESS_INDX_RESET                                  0x0


/* Register NN_MSS_IDLE*/
#define LP_NN_MSS_IDLE_OFFSET                                                       0x10004
#define LP_NN_MSS_IDLE_SIZE                                                         32
#define LP_NN_MSS_IDLE_RESET                                                        0x3ff

/* Fields for register NN_MSS_IDLE */

/* Field NPU_IDLE definitions */
#define LP_NN_MSS_IDLE__NPU_IDLE_POS                                                0
#define LP_NN_MSS_IDLE__NPU_IDLE_WIDTH                                              1
#define LP_NN_MSS_IDLE__NPU_IDLE_MASK                                               (0x1 << LP_NN_MSS_IDLE__NPU_IDLE_POS)
#define LP_NN_MSS_IDLE__NPU_IDLE_SET(x)                                             (((x) & 0x1 ) << LP_NN_MSS_IDLE__NPU_IDLE_POS)
#define LP_NN_MSS_IDLE__NPU_IDLE_CLEAR                                              (~LP_NN_MSS_IDLE__NPU_IDLE_MASK)
#define LP_NN_MSS_IDLE__NPU_IDLE_RESET                                              0x1

/* Field TQ_IDLE definitions */
#define LP_NN_MSS_IDLE__TQ_IDLE_POS                                                 1
#define LP_NN_MSS_IDLE__TQ_IDLE_WIDTH                                               1
#define LP_NN_MSS_IDLE__TQ_IDLE_MASK                                                (0x1 << LP_NN_MSS_IDLE__TQ_IDLE_POS)
#define LP_NN_MSS_IDLE__TQ_IDLE_SET(x)                                              (((x) & 0x1 ) << LP_NN_MSS_IDLE__TQ_IDLE_POS)
#define LP_NN_MSS_IDLE__TQ_IDLE_CLEAR                                               (~LP_NN_MSS_IDLE__TQ_IDLE_MASK)
#define LP_NN_MSS_IDLE__TQ_IDLE_RESET                                               0x1

/* Field EAGEN_IDLE definitions */
#define LP_NN_MSS_IDLE__EAGEN_IDLE_POS                                              2
#define LP_NN_MSS_IDLE__EAGEN_IDLE_WIDTH                                            1
#define LP_NN_MSS_IDLE__EAGEN_IDLE_MASK                                             (0x1 << LP_NN_MSS_IDLE__EAGEN_IDLE_POS)
#define LP_NN_MSS_IDLE__EAGEN_IDLE_SET(x)                                           (((x) & 0x1 ) << LP_NN_MSS_IDLE__EAGEN_IDLE_POS)
#define LP_NN_MSS_IDLE__EAGEN_IDLE_CLEAR                                            (~LP_NN_MSS_IDLE__EAGEN_IDLE_MASK)
#define LP_NN_MSS_IDLE__EAGEN_IDLE_RESET                                            0x1

/* Field STRF_IDLE definitions */
#define LP_NN_MSS_IDLE__STRF_IDLE_POS                                               3
#define LP_NN_MSS_IDLE__STRF_IDLE_WIDTH                                             1
#define LP_NN_MSS_IDLE__STRF_IDLE_MASK                                              (0x1 << LP_NN_MSS_IDLE__STRF_IDLE_POS)
#define LP_NN_MSS_IDLE__STRF_IDLE_SET(x)                                            (((x) & 0x1 ) << LP_NN_MSS_IDLE__STRF_IDLE_POS)
#define LP_NN_MSS_IDLE__STRF_IDLE_CLEAR                                             (~LP_NN_MSS_IDLE__STRF_IDLE_MASK)
#define LP_NN_MSS_IDLE__STRF_IDLE_RESET                                             0x1

/* Field EXT_BUSM_W_IDLE definitions */
#define LP_NN_MSS_IDLE__EXT_BUSM_W_IDLE_POS                                         4
#define LP_NN_MSS_IDLE__EXT_BUSM_W_IDLE_WIDTH                                       1
#define LP_NN_MSS_IDLE__EXT_BUSM_W_IDLE_MASK                                        (0x1 << LP_NN_MSS_IDLE__EXT_BUSM_W_IDLE_POS)
#define LP_NN_MSS_IDLE__EXT_BUSM_W_IDLE_SET(x)                                      (((x) & 0x1 ) << LP_NN_MSS_IDLE__EXT_BUSM_W_IDLE_POS)
#define LP_NN_MSS_IDLE__EXT_BUSM_W_IDLE_CLEAR                                       (~LP_NN_MSS_IDLE__EXT_BUSM_W_IDLE_MASK)
#define LP_NN_MSS_IDLE__EXT_BUSM_W_IDLE_RESET                                       0x1

/* Field EXT_BUSM_R_IDLE definitions */
#define LP_NN_MSS_IDLE__EXT_BUSM_R_IDLE_POS                                         5
#define LP_NN_MSS_IDLE__EXT_BUSM_R_IDLE_WIDTH                                       1
#define LP_NN_MSS_IDLE__EXT_BUSM_R_IDLE_MASK                                        (0x1 << LP_NN_MSS_IDLE__EXT_BUSM_R_IDLE_POS)
#define LP_NN_MSS_IDLE__EXT_BUSM_R_IDLE_SET(x)                                      (((x) & 0x1 ) << LP_NN_MSS_IDLE__EXT_BUSM_R_IDLE_POS)
#define LP_NN_MSS_IDLE__EXT_BUSM_R_IDLE_CLEAR                                       (~LP_NN_MSS_IDLE__EXT_BUSM_R_IDLE_MASK)
#define LP_NN_MSS_IDLE__EXT_BUSM_R_IDLE_RESET                                       0x1

/* Field PREFETCH_ADDRESS_IDLE definitions */
#define LP_NN_MSS_IDLE__PREFETCH_ADDRESS_IDLE_POS                                   6
#define LP_NN_MSS_IDLE__PREFETCH_ADDRESS_IDLE_WIDTH                                 1
#define LP_NN_MSS_IDLE__PREFETCH_ADDRESS_IDLE_MASK                                  (0x1 << LP_NN_MSS_IDLE__PREFETCH_ADDRESS_IDLE_POS)
#define LP_NN_MSS_IDLE__PREFETCH_ADDRESS_IDLE_SET(x)                                (((x) & 0x1 ) << LP_NN_MSS_IDLE__PREFETCH_ADDRESS_IDLE_POS)
#define LP_NN_MSS_IDLE__PREFETCH_ADDRESS_IDLE_CLEAR                                 (~LP_NN_MSS_IDLE__PREFETCH_ADDRESS_IDLE_MASK)
#define LP_NN_MSS_IDLE__PREFETCH_ADDRESS_IDLE_RESET                                 0x1

/* Field TAG_IDLE definitions */
#define LP_NN_MSS_IDLE__TAG_IDLE_POS                                                7
#define LP_NN_MSS_IDLE__TAG_IDLE_WIDTH                                              1
#define LP_NN_MSS_IDLE__TAG_IDLE_MASK                                               (0x1 << LP_NN_MSS_IDLE__TAG_IDLE_POS)
#define LP_NN_MSS_IDLE__TAG_IDLE_SET(x)                                             (((x) & 0x1 ) << LP_NN_MSS_IDLE__TAG_IDLE_POS)
#define LP_NN_MSS_IDLE__TAG_IDLE_CLEAR                                              (~LP_NN_MSS_IDLE__TAG_IDLE_MASK)
#define LP_NN_MSS_IDLE__TAG_IDLE_RESET                                              0x1

/* Field ERA_IDLE definitions */
#define LP_NN_MSS_IDLE__ERA_IDLE_POS                                                8
#define LP_NN_MSS_IDLE__ERA_IDLE_WIDTH                                              1
#define LP_NN_MSS_IDLE__ERA_IDLE_MASK                                               (0x1 << LP_NN_MSS_IDLE__ERA_IDLE_POS)
#define LP_NN_MSS_IDLE__ERA_IDLE_SET(x)                                             (((x) & 0x1 ) << LP_NN_MSS_IDLE__ERA_IDLE_POS)
#define LP_NN_MSS_IDLE__ERA_IDLE_CLEAR                                              (~LP_NN_MSS_IDLE__ERA_IDLE_MASK)
#define LP_NN_MSS_IDLE__ERA_IDLE_RESET                                              0x1

/* Field WB_IDLE definitions */
#define LP_NN_MSS_IDLE__WB_IDLE_POS                                                 9
#define LP_NN_MSS_IDLE__WB_IDLE_WIDTH                                               1
#define LP_NN_MSS_IDLE__WB_IDLE_MASK                                                (0x1 << LP_NN_MSS_IDLE__WB_IDLE_POS)
#define LP_NN_MSS_IDLE__WB_IDLE_SET(x)                                              (((x) & 0x1 ) << LP_NN_MSS_IDLE__WB_IDLE_POS)
#define LP_NN_MSS_IDLE__WB_IDLE_CLEAR                                               (~LP_NN_MSS_IDLE__WB_IDLE_MASK)
#define LP_NN_MSS_IDLE__WB_IDLE_RESET                                               0x1


/* Register NN_MSS_STATISTICS_ENABLE*/
#define LP_NN_MSS_STATISTICS_ENABLE_OFFSET                                          0x10008
#define LP_NN_MSS_STATISTICS_ENABLE_SIZE                                            32
#define LP_NN_MSS_STATISTICS_ENABLE_RESET                                           0x0

/* Fields for register NN_MSS_STATISTICS_ENABLE */

/* Field STATISTICS_ENABLE definitions */
#define LP_NN_MSS_STATISTICS_ENABLE__STATISTICS_ENABLE_POS                          0
#define LP_NN_MSS_STATISTICS_ENABLE__STATISTICS_ENABLE_WIDTH                        1
#define LP_NN_MSS_STATISTICS_ENABLE__STATISTICS_ENABLE_MASK                         (0x1 << LP_NN_MSS_STATISTICS_ENABLE__STATISTICS_ENABLE_POS)
#define LP_NN_MSS_STATISTICS_ENABLE__STATISTICS_ENABLE_SET(x)                       (((x) & 0x1 ) << LP_NN_MSS_STATISTICS_ENABLE__STATISTICS_ENABLE_POS)
#define LP_NN_MSS_STATISTICS_ENABLE__STATISTICS_ENABLE_CLEAR                        (~LP_NN_MSS_STATISTICS_ENABLE__STATISTICS_ENABLE_MASK)
#define LP_NN_MSS_STATISTICS_ENABLE__STATISTICS_ENABLE_RESET                        0x0


/* Register NN_MSS_STATISTICS_CLEAR*/
#define LP_NN_MSS_STATISTICS_CLEAR_OFFSET                                           0x1000C
#define LP_NN_MSS_STATISTICS_CLEAR_SIZE                                             32
#define LP_NN_MSS_STATISTICS_CLEAR_RESET                                            0x0

/* Fields for register NN_MSS_STATISTICS_CLEAR */

/* Field STATISTICS_CLEAR definitions */
#define LP_NN_MSS_STATISTICS_CLEAR__STATISTICS_CLEAR_POS                            0
#define LP_NN_MSS_STATISTICS_CLEAR__STATISTICS_CLEAR_WIDTH                          1
#define LP_NN_MSS_STATISTICS_CLEAR__STATISTICS_CLEAR_MASK                           (0x1 << LP_NN_MSS_STATISTICS_CLEAR__STATISTICS_CLEAR_POS)
#define LP_NN_MSS_STATISTICS_CLEAR__STATISTICS_CLEAR_SET(x)                         (((x) & 0x1 ) << LP_NN_MSS_STATISTICS_CLEAR__STATISTICS_CLEAR_POS)
#define LP_NN_MSS_STATISTICS_CLEAR__STATISTICS_CLEAR_CLEAR                          (~LP_NN_MSS_STATISTICS_CLEAR__STATISTICS_CLEAR_MASK)
#define LP_NN_MSS_STATISTICS_CLEAR__STATISTICS_CLEAR_RESET                          0x0


/* Register NN_MSS_NPU_ERROR_IRQ_EN*/
#define LP_NN_MSS_NPU_ERROR_IRQ_EN_OFFSET                                           0x10010
#define LP_NN_MSS_NPU_ERROR_IRQ_EN_SIZE                                             32
#define LP_NN_MSS_NPU_ERROR_IRQ_EN_RESET                                            0x7ff

/* Fields for register NN_MSS_NPU_ERROR_IRQ_EN */

/* Field PF_X_JUMP_2_BIG_EN definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_JUMP_2_BIG_EN_POS                          0
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_JUMP_2_BIG_EN_WIDTH                        1
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_JUMP_2_BIG_EN_MASK                         (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_JUMP_2_BIG_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_JUMP_2_BIG_EN_SET(x)                       (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_JUMP_2_BIG_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_JUMP_2_BIG_EN_CLEAR                        (~LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_JUMP_2_BIG_EN_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_JUMP_2_BIG_EN_RESET                        0x1

/* Field PF_Z_JUMP_2_BIG_EN definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_Z_JUMP_2_BIG_EN_POS                          1
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_Z_JUMP_2_BIG_EN_WIDTH                        1
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_Z_JUMP_2_BIG_EN_MASK                         (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_Z_JUMP_2_BIG_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_Z_JUMP_2_BIG_EN_SET(x)                       (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_Z_JUMP_2_BIG_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_Z_JUMP_2_BIG_EN_CLEAR                        (~LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_Z_JUMP_2_BIG_EN_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_Z_JUMP_2_BIG_EN_RESET                        0x1

/* Field PF_PLN_JUMP_2_BIG_EN definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_JUMP_2_BIG_EN_POS                        2
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_JUMP_2_BIG_EN_WIDTH                      1
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_JUMP_2_BIG_EN_MASK                       (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_JUMP_2_BIG_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_JUMP_2_BIG_EN_SET(x)                     (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_JUMP_2_BIG_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_JUMP_2_BIG_EN_CLEAR                      (~LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_JUMP_2_BIG_EN_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_JUMP_2_BIG_EN_RESET                      0x1

/* Field PF_X_OUT_OF_TENS_EN definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_OUT_OF_TENS_EN_POS                         3
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_OUT_OF_TENS_EN_WIDTH                       1
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_OUT_OF_TENS_EN_MASK                        (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_OUT_OF_TENS_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_OUT_OF_TENS_EN_SET(x)                      (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_OUT_OF_TENS_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_OUT_OF_TENS_EN_CLEAR                       (~LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_OUT_OF_TENS_EN_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_X_OUT_OF_TENS_EN_RESET                       0x1

/* Field PF_PLN_OUT_OF_TENS_EN definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_OUT_OF_TENS_EN_POS                       4
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_OUT_OF_TENS_EN_WIDTH                     1
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_OUT_OF_TENS_EN_MASK                      (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_OUT_OF_TENS_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_OUT_OF_TENS_EN_SET(x)                    (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_OUT_OF_TENS_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_OUT_OF_TENS_EN_CLEAR                     (~LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_OUT_OF_TENS_EN_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_PLN_OUT_OF_TENS_EN_RESET                     0x1

/* Field PF_ACC_INVALDATED_TENS_EN definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_ACC_INVALDATED_TENS_EN_POS                   5
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_ACC_INVALDATED_TENS_EN_WIDTH                 1
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_ACC_INVALDATED_TENS_EN_MASK                  (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_ACC_INVALDATED_TENS_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_ACC_INVALDATED_TENS_EN_SET(x)                (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_ACC_INVALDATED_TENS_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_ACC_INVALDATED_TENS_EN_CLEAR                 (~LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_ACC_INVALDATED_TENS_EN_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__PF_ACC_INVALDATED_TENS_EN_RESET                 0x1

/* Field ALLOC_PLN_NOT_32_MUL_EN definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__ALLOC_PLN_NOT_32_MUL_EN_POS                     6
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__ALLOC_PLN_NOT_32_MUL_EN_WIDTH                   1
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__ALLOC_PLN_NOT_32_MUL_EN_MASK                    (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_EN__ALLOC_PLN_NOT_32_MUL_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__ALLOC_PLN_NOT_32_MUL_EN_SET(x)                  (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_EN__ALLOC_PLN_NOT_32_MUL_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__ALLOC_PLN_NOT_32_MUL_EN_CLEAR                   (~LP_NN_MSS_NPU_ERROR_IRQ_EN__ALLOC_PLN_NOT_32_MUL_EN_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__ALLOC_PLN_NOT_32_MUL_EN_RESET                   0x1

/* Field SUBT_PLN_NOT_32_MUL_EN definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__SUBT_PLN_NOT_32_MUL_EN_POS                      7
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__SUBT_PLN_NOT_32_MUL_EN_WIDTH                    1
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__SUBT_PLN_NOT_32_MUL_EN_MASK                     (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_EN__SUBT_PLN_NOT_32_MUL_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__SUBT_PLN_NOT_32_MUL_EN_SET(x)                   (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_EN__SUBT_PLN_NOT_32_MUL_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__SUBT_PLN_NOT_32_MUL_EN_CLEAR                    (~LP_NN_MSS_NPU_ERROR_IRQ_EN__SUBT_PLN_NOT_32_MUL_EN_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__SUBT_PLN_NOT_32_MUL_EN_RESET                    0x1

/* Field EXT_BUSM_W_ERROR_EN definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_W_ERROR_EN_POS                         8
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_W_ERROR_EN_WIDTH                       1
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_W_ERROR_EN_MASK                        (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_W_ERROR_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_W_ERROR_EN_SET(x)                      (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_W_ERROR_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_W_ERROR_EN_CLEAR                       (~LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_W_ERROR_EN_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_W_ERROR_EN_RESET                       0x1

/* Field EXT_BUSM_R_ERROR_EN definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_R_ERROR_EN_POS                         9
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_R_ERROR_EN_WIDTH                       1
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_R_ERROR_EN_MASK                        (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_R_ERROR_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_R_ERROR_EN_SET(x)                      (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_R_ERROR_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_R_ERROR_EN_CLEAR                       (~LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_R_ERROR_EN_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSM_R_ERROR_EN_RESET                       0x1

/* Field EXT_BUSS_ERROR_EN definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSS_ERROR_EN_POS                           10
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSS_ERROR_EN_WIDTH                         1
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSS_ERROR_EN_MASK                          (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSS_ERROR_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSS_ERROR_EN_SET(x)                        (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSS_ERROR_EN_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSS_ERROR_EN_CLEAR                         (~LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSS_ERROR_EN_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_EN__EXT_BUSS_ERROR_EN_RESET                         0x1


/* Register NN_MSS_NPU_ERROR_IRQ_STATUS*/
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS_OFFSET                                       0x10014
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS_SIZE                                         32
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS_RESET                                        0x0

/* Fields for register NN_MSS_NPU_ERROR_IRQ_STATUS */

/* Field PF_X_JUMP_2_BIG definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_JUMP_2_BIG_POS                         0
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_JUMP_2_BIG_WIDTH                       1
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_JUMP_2_BIG_MASK                        (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_JUMP_2_BIG_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_JUMP_2_BIG_SET(x)                      (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_JUMP_2_BIG_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_JUMP_2_BIG_CLEAR                       (~LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_JUMP_2_BIG_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_JUMP_2_BIG_RESET                       0x0

/* Field PF_Z_JUMP_2_BIG definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_Z_JUMP_2_BIG_POS                         1
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_Z_JUMP_2_BIG_WIDTH                       1
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_Z_JUMP_2_BIG_MASK                        (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_Z_JUMP_2_BIG_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_Z_JUMP_2_BIG_SET(x)                      (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_Z_JUMP_2_BIG_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_Z_JUMP_2_BIG_CLEAR                       (~LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_Z_JUMP_2_BIG_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_Z_JUMP_2_BIG_RESET                       0x0

/* Field PF_PLN_JUMP_2_BIG definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_JUMP_2_BIG_POS                       2
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_JUMP_2_BIG_WIDTH                     1
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_JUMP_2_BIG_MASK                      (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_JUMP_2_BIG_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_JUMP_2_BIG_SET(x)                    (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_JUMP_2_BIG_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_JUMP_2_BIG_CLEAR                     (~LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_JUMP_2_BIG_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_JUMP_2_BIG_RESET                     0x0

/* Field PF_X_OUT_OF_TENS definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_OUT_OF_TENS_POS                        3
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_OUT_OF_TENS_WIDTH                      1
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_OUT_OF_TENS_MASK                       (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_OUT_OF_TENS_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_OUT_OF_TENS_SET(x)                     (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_OUT_OF_TENS_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_OUT_OF_TENS_CLEAR                      (~LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_OUT_OF_TENS_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_X_OUT_OF_TENS_RESET                      0x0

/* Field PF_PLN_OUT_OF_TENS definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_OUT_OF_TENS_POS                      4
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_OUT_OF_TENS_WIDTH                    1
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_OUT_OF_TENS_MASK                     (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_OUT_OF_TENS_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_OUT_OF_TENS_SET(x)                   (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_OUT_OF_TENS_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_OUT_OF_TENS_CLEAR                    (~LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_OUT_OF_TENS_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_PLN_OUT_OF_TENS_RESET                    0x0

/* Field PF_ACC_INVALDATED_TENS definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_ACC_INVALDATED_TENS_POS                  5
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_ACC_INVALDATED_TENS_WIDTH                1
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_ACC_INVALDATED_TENS_MASK                 (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_ACC_INVALDATED_TENS_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_ACC_INVALDATED_TENS_SET(x)               (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_ACC_INVALDATED_TENS_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_ACC_INVALDATED_TENS_CLEAR                (~LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_ACC_INVALDATED_TENS_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__PF_ACC_INVALDATED_TENS_RESET                0x0

/* Field ALLOC_PLN_NOT_32_MUL definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__ALLOC_PLN_NOT_32_MUL_POS                    6
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__ALLOC_PLN_NOT_32_MUL_WIDTH                  1
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__ALLOC_PLN_NOT_32_MUL_MASK                   (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__ALLOC_PLN_NOT_32_MUL_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__ALLOC_PLN_NOT_32_MUL_SET(x)                 (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__ALLOC_PLN_NOT_32_MUL_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__ALLOC_PLN_NOT_32_MUL_CLEAR                  (~LP_NN_MSS_NPU_ERROR_IRQ_STATUS__ALLOC_PLN_NOT_32_MUL_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__ALLOC_PLN_NOT_32_MUL_RESET                  0x0

/* Field SUBT_PLN_NOT_32_MUL definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__SUBT_PLN_NOT_32_MUL_POS                     7
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__SUBT_PLN_NOT_32_MUL_WIDTH                   1
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__SUBT_PLN_NOT_32_MUL_MASK                    (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__SUBT_PLN_NOT_32_MUL_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__SUBT_PLN_NOT_32_MUL_SET(x)                  (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__SUBT_PLN_NOT_32_MUL_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__SUBT_PLN_NOT_32_MUL_CLEAR                   (~LP_NN_MSS_NPU_ERROR_IRQ_STATUS__SUBT_PLN_NOT_32_MUL_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__SUBT_PLN_NOT_32_MUL_RESET                   0x0

/* Field EXT_BUSM_W_ERROR definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_W_ERROR_POS                        8
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_W_ERROR_WIDTH                      1
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_W_ERROR_MASK                       (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_W_ERROR_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_W_ERROR_SET(x)                     (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_W_ERROR_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_W_ERROR_CLEAR                      (~LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_W_ERROR_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_W_ERROR_RESET                      0x0

/* Field EXT_BUSM_R_ERROR definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_R_ERROR_POS                        9
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_R_ERROR_WIDTH                      1
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_R_ERROR_MASK                       (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_R_ERROR_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_R_ERROR_SET(x)                     (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_R_ERROR_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_R_ERROR_CLEAR                      (~LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_R_ERROR_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSM_R_ERROR_RESET                      0x0

/* Field EXT_BUSS_ERROR definitions */
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSS_ERROR_POS                          10
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSS_ERROR_WIDTH                        1
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSS_ERROR_MASK                         (0x1 << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSS_ERROR_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSS_ERROR_SET(x)                       (((x) & 0x1 ) << LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSS_ERROR_POS)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSS_ERROR_CLEAR                        (~LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSS_ERROR_MASK)
#define LP_NN_MSS_NPU_ERROR_IRQ_STATUS__EXT_BUSS_ERROR_RESET                        0x0


/* Register NN_MSS_NPU_EVENT_IRQ_EN*/
#define LP_NN_MSS_NPU_EVENT_IRQ_EN_OFFSET                                           0x10018
#define LP_NN_MSS_NPU_EVENT_IRQ_EN_SIZE                                             32
#define LP_NN_MSS_NPU_EVENT_IRQ_EN_RESET                                            0x0

/* Fields for register NN_MSS_NPU_EVENT_IRQ_EN */

/* Field TQ_AFULL_EN definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TQ_AFULL_EN_POS                                 0
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TQ_AFULL_EN_WIDTH                               1
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TQ_AFULL_EN_MASK                                (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_EN__TQ_AFULL_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TQ_AFULL_EN_SET(x)                              (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_EN__TQ_AFULL_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TQ_AFULL_EN_CLEAR                               (~LP_NN_MSS_NPU_EVENT_IRQ_EN__TQ_AFULL_EN_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TQ_AFULL_EN_RESET                               0x0

/* Field PF_STOP_EN definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__PF_STOP_EN_POS                                  1
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__PF_STOP_EN_WIDTH                                1
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__PF_STOP_EN_MASK                                 (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_EN__PF_STOP_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__PF_STOP_EN_SET(x)                               (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_EN__PF_STOP_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__PF_STOP_EN_CLEAR                                (~LP_NN_MSS_NPU_EVENT_IRQ_EN__PF_STOP_EN_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__PF_STOP_EN_RESET                                0x0

/* Field ENG_STOP_EN definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__ENG_STOP_EN_POS                                 2
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__ENG_STOP_EN_WIDTH                               1
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__ENG_STOP_EN_MASK                                (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_EN__ENG_STOP_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__ENG_STOP_EN_SET(x)                              (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_EN__ENG_STOP_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__ENG_STOP_EN_CLEAR                               (~LP_NN_MSS_NPU_EVENT_IRQ_EN__ENG_STOP_EN_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__ENG_STOP_EN_RESET                               0x0

/* Field TAG_NEXT_SAME_BANK_EN definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_NEXT_SAME_BANK_EN_POS                       3
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_NEXT_SAME_BANK_EN_WIDTH                     1
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_NEXT_SAME_BANK_EN_MASK                      (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_NEXT_SAME_BANK_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_NEXT_SAME_BANK_EN_SET(x)                    (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_NEXT_SAME_BANK_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_NEXT_SAME_BANK_EN_CLEAR                     (~LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_NEXT_SAME_BANK_EN_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_NEXT_SAME_BANK_EN_RESET                     0x0

/* Field TAG_VLD_LINE_DIFF_TENSR_EN definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_VLD_LINE_DIFF_TENSR_EN_POS                  4
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_VLD_LINE_DIFF_TENSR_EN_WIDTH                1
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_VLD_LINE_DIFF_TENSR_EN_MASK                 (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_VLD_LINE_DIFF_TENSR_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_VLD_LINE_DIFF_TENSR_EN_SET(x)               (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_VLD_LINE_DIFF_TENSR_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_VLD_LINE_DIFF_TENSR_EN_CLEAR                (~LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_VLD_LINE_DIFF_TENSR_EN_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__TAG_VLD_LINE_DIFF_TENSR_EN_RESET                0x0

/* Field WB_FULL_EN definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__WB_FULL_EN_POS                                  5
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__WB_FULL_EN_WIDTH                                1
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__WB_FULL_EN_MASK                                 (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_EN__WB_FULL_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__WB_FULL_EN_SET(x)                               (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_EN__WB_FULL_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__WB_FULL_EN_CLEAR                                (~LP_NN_MSS_NPU_EVENT_IRQ_EN__WB_FULL_EN_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__WB_FULL_EN_RESET                                0x0

/* Field STRF_FULL_EN definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__STRF_FULL_EN_POS                                6
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__STRF_FULL_EN_WIDTH                              1
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__STRF_FULL_EN_MASK                               (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_EN__STRF_FULL_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__STRF_FULL_EN_SET(x)                             (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_EN__STRF_FULL_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__STRF_FULL_EN_CLEAR                              (~LP_NN_MSS_NPU_EVENT_IRQ_EN__STRF_FULL_EN_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__STRF_FULL_EN_RESET                              0x0

/* Field MSS_IDLE_EN definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__MSS_IDLE_EN_POS                                 7
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__MSS_IDLE_EN_WIDTH                               1
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__MSS_IDLE_EN_MASK                                (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_EN__MSS_IDLE_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__MSS_IDLE_EN_SET(x)                              (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_EN__MSS_IDLE_EN_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__MSS_IDLE_EN_CLEAR                               (~LP_NN_MSS_NPU_EVENT_IRQ_EN__MSS_IDLE_EN_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_EN__MSS_IDLE_EN_RESET                               0x0


/* Register NN_MSS_NPU_EVENT_IRQ_STATUS*/
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS_OFFSET                                       0x1001C
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS_SIZE                                         32
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS_RESET                                        0x0

/* Fields for register NN_MSS_NPU_EVENT_IRQ_STATUS */

/* Field TQ_AFULL definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TQ_AFULL_POS                                0
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TQ_AFULL_WIDTH                              1
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TQ_AFULL_MASK                               (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TQ_AFULL_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TQ_AFULL_SET(x)                             (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TQ_AFULL_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TQ_AFULL_CLEAR                              (~LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TQ_AFULL_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TQ_AFULL_RESET                              0x0

/* Field PF_STOP definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__PF_STOP_POS                                 1
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__PF_STOP_WIDTH                               1
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__PF_STOP_MASK                                (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__PF_STOP_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__PF_STOP_SET(x)                              (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__PF_STOP_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__PF_STOP_CLEAR                               (~LP_NN_MSS_NPU_EVENT_IRQ_STATUS__PF_STOP_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__PF_STOP_RESET                               0x0

/* Field ENG_STOP definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__ENG_STOP_POS                                2
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__ENG_STOP_WIDTH                              1
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__ENG_STOP_MASK                               (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__ENG_STOP_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__ENG_STOP_SET(x)                             (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__ENG_STOP_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__ENG_STOP_CLEAR                              (~LP_NN_MSS_NPU_EVENT_IRQ_STATUS__ENG_STOP_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__ENG_STOP_RESET                              0x0

/* Field TAG_NEXT_SAME_BANK definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_NEXT_SAME_BANK_POS                      3
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_NEXT_SAME_BANK_WIDTH                    1
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_NEXT_SAME_BANK_MASK                     (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_NEXT_SAME_BANK_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_NEXT_SAME_BANK_SET(x)                   (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_NEXT_SAME_BANK_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_NEXT_SAME_BANK_CLEAR                    (~LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_NEXT_SAME_BANK_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_NEXT_SAME_BANK_RESET                    0x0

/* Field TAG_VLD_LINE_DIFF_TENSR definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_VLD_LINE_DIFF_TENSR_POS                 4
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_VLD_LINE_DIFF_TENSR_WIDTH               1
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_VLD_LINE_DIFF_TENSR_MASK                (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_VLD_LINE_DIFF_TENSR_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_VLD_LINE_DIFF_TENSR_SET(x)              (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_VLD_LINE_DIFF_TENSR_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_VLD_LINE_DIFF_TENSR_CLEAR               (~LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_VLD_LINE_DIFF_TENSR_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__TAG_VLD_LINE_DIFF_TENSR_RESET               0x0

/* Field WB_FULL definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__WB_FULL_POS                                 5
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__WB_FULL_WIDTH                               1
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__WB_FULL_MASK                                (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__WB_FULL_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__WB_FULL_SET(x)                              (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__WB_FULL_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__WB_FULL_CLEAR                               (~LP_NN_MSS_NPU_EVENT_IRQ_STATUS__WB_FULL_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__WB_FULL_RESET                               0x0

/* Field STRF_FULL definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__STRF_FULL_POS                               6
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__STRF_FULL_WIDTH                             1
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__STRF_FULL_MASK                              (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__STRF_FULL_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__STRF_FULL_SET(x)                            (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__STRF_FULL_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__STRF_FULL_CLEAR                             (~LP_NN_MSS_NPU_EVENT_IRQ_STATUS__STRF_FULL_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__STRF_FULL_RESET                             0x0

/* Field MSS_IDLE definitions */
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__MSS_IDLE_POS                                7
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__MSS_IDLE_WIDTH                              1
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__MSS_IDLE_MASK                               (0x1 << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__MSS_IDLE_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__MSS_IDLE_SET(x)                             (((x) & 0x1 ) << LP_NN_MSS_NPU_EVENT_IRQ_STATUS__MSS_IDLE_POS)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__MSS_IDLE_CLEAR                              (~LP_NN_MSS_NPU_EVENT_IRQ_STATUS__MSS_IDLE_MASK)
#define LP_NN_MSS_NPU_EVENT_IRQ_STATUS__MSS_IDLE_RESET                              0x0


/* Register NN_MSS_TENS_INVALIDATE_ACTIVATE*/
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE_OFFSET                                   0x10020
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE_SIZE                                     32
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE_RESET                                    0x0

/* Fields for register NN_MSS_TENS_INVALIDATE_ACTIVATE */

/* Field TENS_INVALIDATE_ACTIVATE_0I definitions */
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_0I_POS         0
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_0I_WIDTH       1
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_0I_MASK        (0x1 << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_0I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_0I_SET(x)      (((x) & 0x1 ) << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_0I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_0I_CLEAR       (~LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_0I_MASK)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_0I_RESET       0x0

/* Field TENS_INVALIDATE_ACTIVATE_1I definitions */
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_1I_POS         1
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_1I_WIDTH       1
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_1I_MASK        (0x1 << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_1I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_1I_SET(x)      (((x) & 0x1 ) << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_1I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_1I_CLEAR       (~LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_1I_MASK)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_1I_RESET       0x0

/* Field TENS_INVALIDATE_ACTIVATE_2I definitions */
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_2I_POS         2
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_2I_WIDTH       1
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_2I_MASK        (0x1 << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_2I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_2I_SET(x)      (((x) & 0x1 ) << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_2I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_2I_CLEAR       (~LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_2I_MASK)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_2I_RESET       0x0

/* Field TENS_INVALIDATE_ACTIVATE_3I definitions */
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_3I_POS         3
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_3I_WIDTH       1
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_3I_MASK        (0x1 << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_3I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_3I_SET(x)      (((x) & 0x1 ) << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_3I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_3I_CLEAR       (~LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_3I_MASK)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_3I_RESET       0x0

/* Field TENS_INVALIDATE_ACTIVATE_4I definitions */
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_4I_POS         4
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_4I_WIDTH       1
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_4I_MASK        (0x1 << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_4I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_4I_SET(x)      (((x) & 0x1 ) << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_4I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_4I_CLEAR       (~LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_4I_MASK)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_4I_RESET       0x0

/* Field TENS_INVALIDATE_ACTIVATE_5I definitions */
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_5I_POS         5
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_5I_WIDTH       1
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_5I_MASK        (0x1 << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_5I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_5I_SET(x)      (((x) & 0x1 ) << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_5I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_5I_CLEAR       (~LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_5I_MASK)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_5I_RESET       0x0

/* Field TENS_INVALIDATE_ACTIVATE_6I definitions */
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_6I_POS         6
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_6I_WIDTH       1
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_6I_MASK        (0x1 << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_6I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_6I_SET(x)      (((x) & 0x1 ) << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_6I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_6I_CLEAR       (~LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_6I_MASK)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_6I_RESET       0x0

/* Field TENS_INVALIDATE_ACTIVATE_7I definitions */
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_7I_POS         7
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_7I_WIDTH       1
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_7I_MASK        (0x1 << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_7I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_7I_SET(x)      (((x) & 0x1 ) << LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_7I_POS)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_7I_CLEAR       (~LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_7I_MASK)
#define LP_NN_MSS_TENS_INVALIDATE_ACTIVATE__TENS_INVALIDATE_ACTIVATE_7I_RESET       0x0


/* Register NN_MSS_TENS_ENABLE*/
#define LP_NN_MSS_TENS_ENABLE_OFFSET                                                0x10024
#define LP_NN_MSS_TENS_ENABLE_SIZE                                                  32
#define LP_NN_MSS_TENS_ENABLE_RESET                                                 0x0

/* Fields for register NN_MSS_TENS_ENABLE */

/* Field TENS_ENABLE_0I definitions */
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_0I_POS                                   0
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_0I_WIDTH                                 1
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_0I_MASK                                  (0x1 << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_0I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_0I_SET(x)                                (((x) & 0x1 ) << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_0I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_0I_CLEAR                                 (~LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_0I_MASK)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_0I_RESET                                 0x0

/* Field TENS_ENABLE_1I definitions */
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_1I_POS                                   1
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_1I_WIDTH                                 1
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_1I_MASK                                  (0x1 << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_1I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_1I_SET(x)                                (((x) & 0x1 ) << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_1I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_1I_CLEAR                                 (~LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_1I_MASK)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_1I_RESET                                 0x0

/* Field TENS_ENABLE_2I definitions */
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_2I_POS                                   2
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_2I_WIDTH                                 1
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_2I_MASK                                  (0x1 << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_2I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_2I_SET(x)                                (((x) & 0x1 ) << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_2I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_2I_CLEAR                                 (~LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_2I_MASK)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_2I_RESET                                 0x0

/* Field TENS_ENABLE_3I definitions */
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_3I_POS                                   3
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_3I_WIDTH                                 1
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_3I_MASK                                  (0x1 << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_3I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_3I_SET(x)                                (((x) & 0x1 ) << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_3I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_3I_CLEAR                                 (~LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_3I_MASK)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_3I_RESET                                 0x0

/* Field TENS_ENABLE_4I definitions */
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_4I_POS                                   4
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_4I_WIDTH                                 1
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_4I_MASK                                  (0x1 << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_4I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_4I_SET(x)                                (((x) & 0x1 ) << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_4I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_4I_CLEAR                                 (~LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_4I_MASK)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_4I_RESET                                 0x0

/* Field TENS_ENABLE_5I definitions */
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_5I_POS                                   5
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_5I_WIDTH                                 1
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_5I_MASK                                  (0x1 << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_5I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_5I_SET(x)                                (((x) & 0x1 ) << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_5I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_5I_CLEAR                                 (~LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_5I_MASK)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_5I_RESET                                 0x0

/* Field TENS_ENABLE_6I definitions */
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_6I_POS                                   6
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_6I_WIDTH                                 1
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_6I_MASK                                  (0x1 << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_6I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_6I_SET(x)                                (((x) & 0x1 ) << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_6I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_6I_CLEAR                                 (~LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_6I_MASK)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_6I_RESET                                 0x0

/* Field TENS_ENABLE_7I definitions */
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_7I_POS                                   7
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_7I_WIDTH                                 1
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_7I_MASK                                  (0x1 << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_7I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_7I_SET(x)                                (((x) & 0x1 ) << LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_7I_POS)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_7I_CLEAR                                 (~LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_7I_MASK)
#define LP_NN_MSS_TENS_ENABLE__TENS_ENABLE_7I_RESET                                 0x0


/* Register NN_MSS_TQ_ALMOST_FULL_THLD*/
#define LP_NN_MSS_TQ_ALMOST_FULL_THLD_OFFSET                                        0x10028
#define LP_NN_MSS_TQ_ALMOST_FULL_THLD_SIZE                                          32
#define LP_NN_MSS_TQ_ALMOST_FULL_THLD_RESET                                         0x0

/* Fields for register NN_MSS_TQ_ALMOST_FULL_THLD */

/* Field TQ_ALMOST_FULL_THLD definitions */
#define LP_NN_MSS_TQ_ALMOST_FULL_THLD__TQ_ALMOST_FULL_THLD_POS                      0
#define LP_NN_MSS_TQ_ALMOST_FULL_THLD__TQ_ALMOST_FULL_THLD_WIDTH                    6
#define LP_NN_MSS_TQ_ALMOST_FULL_THLD__TQ_ALMOST_FULL_THLD_MASK                     (0x3f << LP_NN_MSS_TQ_ALMOST_FULL_THLD__TQ_ALMOST_FULL_THLD_POS)
#define LP_NN_MSS_TQ_ALMOST_FULL_THLD__TQ_ALMOST_FULL_THLD_SET(x)                   (((x) & 0x3f ) << LP_NN_MSS_TQ_ALMOST_FULL_THLD__TQ_ALMOST_FULL_THLD_POS)
#define LP_NN_MSS_TQ_ALMOST_FULL_THLD__TQ_ALMOST_FULL_THLD_CLEAR                    (~LP_NN_MSS_TQ_ALMOST_FULL_THLD__TQ_ALMOST_FULL_THLD_MASK)
#define LP_NN_MSS_TQ_ALMOST_FULL_THLD__TQ_ALMOST_FULL_THLD_RESET                    0x0


/* Register NN_MSS_ENG_2SET_CONF*/
#define LP_NN_MSS_ENG_2SET_CONF_OFFSET                                              0x1002C
#define LP_NN_MSS_ENG_2SET_CONF_SIZE                                                32
#define LP_NN_MSS_ENG_2SET_CONF_RESET                                               0x0

/* Fields for register NN_MSS_ENG_2SET_CONF */

/* Field ENG_2SET_CONF definitions */
#define LP_NN_MSS_ENG_2SET_CONF__ENG_2SET_CONF_POS                                  0
#define LP_NN_MSS_ENG_2SET_CONF__ENG_2SET_CONF_WIDTH                                1
#define LP_NN_MSS_ENG_2SET_CONF__ENG_2SET_CONF_MASK                                 (0x1 << LP_NN_MSS_ENG_2SET_CONF__ENG_2SET_CONF_POS)
#define LP_NN_MSS_ENG_2SET_CONF__ENG_2SET_CONF_SET(x)                               (((x) & 0x1 ) << LP_NN_MSS_ENG_2SET_CONF__ENG_2SET_CONF_POS)
#define LP_NN_MSS_ENG_2SET_CONF__ENG_2SET_CONF_CLEAR                                (~LP_NN_MSS_ENG_2SET_CONF__ENG_2SET_CONF_MASK)
#define LP_NN_MSS_ENG_2SET_CONF__ENG_2SET_CONF_RESET                                0x0


/* Register NN_MSS_DEBUG_PF_ACCESS_CNT_STOP*/
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP_OFFSET                                   0x10030
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP_SIZE                                     32
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP_RESET                                    0x0

/* Fields for register NN_MSS_DEBUG_PF_ACCESS_CNT_STOP */

/* Field PF_ACCESS_CNT_STOP definitions */
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_POS                  0
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_WIDTH                22
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_MASK                 (0x3fffff << LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_POS)
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_SET(x)               (((x) & 0x3fffff ) << LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_POS)
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_CLEAR                (~LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_MASK)
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_RESET                0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__RESERVED_POS                            22
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__RESERVED_WIDTH                          6
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__RESERVED_MASK                           (0x3f << LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__RESERVED_POS)
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__RESERVED_SET(x)                         (((x) & 0x3f ) << LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__RESERVED_POS)
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__RESERVED_CLEAR                          (~LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__RESERVED_MASK)
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__RESERVED_RESET                          0x0

/* Field PF_ACCESS_CNT_STOP_TENSOR definitions */
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_TENSOR_POS           28
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_TENSOR_WIDTH         3
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_TENSOR_MASK          (0x7 << LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_TENSOR_POS)
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_TENSOR_SET(x)        (((x) & 0x7 ) << LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_TENSOR_POS)
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_TENSOR_CLEAR         (~LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_TENSOR_MASK)
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_TENSOR_RESET         0x0

/* Field PF_ACCESS_CNT_STOP_EN definitions */
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_EN_POS               31
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_EN_WIDTH             1
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_EN_MASK              (0x1 << LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_EN_POS)
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_EN_SET(x)            (((x) & 0x1 ) << LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_EN_POS)
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_EN_CLEAR             (~LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_EN_MASK)
#define LP_NN_MSS_DEBUG_PF_ACCESS_CNT_STOP__PF_ACCESS_CNT_STOP_EN_RESET             0x0


/* Register NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP*/
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP_OFFSET                                  0x10034
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP_SIZE                                    32
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP_RESET                                   0x0

/* Fields for register NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP */

/* Field ENG_ACCESS_CNT_STOP definitions */
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_POS                0
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_WIDTH              22
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_MASK               (0x3fffff << LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_POS)
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_SET(x)             (((x) & 0x3fffff ) << LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_POS)
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_CLEAR              (~LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_MASK)
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_RESET              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__RESERVED_POS                           22
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__RESERVED_WIDTH                         6
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__RESERVED_MASK                          (0x3f << LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__RESERVED_POS)
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__RESERVED_SET(x)                        (((x) & 0x3f ) << LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__RESERVED_POS)
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__RESERVED_CLEAR                         (~LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__RESERVED_MASK)
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__RESERVED_RESET                         0x0

/* Field ENG_ACCESS_CNT_STOP_TENSOR definitions */
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_TENSOR_POS         28
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_TENSOR_WIDTH       3
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_TENSOR_MASK        (0x7 << LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_TENSOR_POS)
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_TENSOR_SET(x)      (((x) & 0x7 ) << LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_TENSOR_POS)
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_TENSOR_CLEAR       (~LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_TENSOR_MASK)
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_TENSOR_RESET       0x0

/* Field ENG_ACCESS_CNT_STOP_EN definitions */
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_EN_POS             31
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_EN_WIDTH           1
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_EN_MASK            (0x1 << LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_EN_POS)
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_EN_SET(x)          (((x) & 0x1 ) << LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_EN_POS)
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_EN_CLEAR           (~LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_EN_MASK)
#define LP_NN_MSS_DEBUG_ENG_ACCESS_CNT_STOP__ENG_ACCESS_CNT_STOP_EN_RESET           0x0


/* Register NN_MSS_DEBUG_CONTINUE*/
#define LP_NN_MSS_DEBUG_CONTINUE_OFFSET                                             0x10038
#define LP_NN_MSS_DEBUG_CONTINUE_SIZE                                               32
#define LP_NN_MSS_DEBUG_CONTINUE_RESET                                              0x0

/* Fields for register NN_MSS_DEBUG_CONTINUE */

/* Field DEBUG_CONTINUE_PF definitions */
#define LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_PF_POS                             0
#define LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_PF_WIDTH                           1
#define LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_PF_MASK                            (0x1 << LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_PF_POS)
#define LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_PF_SET(x)                          (((x) & 0x1 ) << LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_PF_POS)
#define LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_PF_CLEAR                           (~LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_PF_MASK)
#define LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_PF_RESET                           0x0

/* Field DEBUG_CONTINUE_ENG definitions */
#define LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_ENG_POS                            1
#define LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_ENG_WIDTH                          1
#define LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_ENG_MASK                           (0x1 << LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_ENG_POS)
#define LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_ENG_SET(x)                         (((x) & 0x1 ) << LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_ENG_POS)
#define LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_ENG_CLEAR                          (~LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_ENG_MASK)
#define LP_NN_MSS_DEBUG_CONTINUE__DEBUG_CONTINUE_ENG_RESET                          0x0


/* Register NN_MSS_AHB_MASTER*/
#define LP_NN_MSS_AHB_MASTER_OFFSET                                                 0x1003C
#define LP_NN_MSS_AHB_MASTER_SIZE                                                   32
#define LP_NN_MSS_AHB_MASTER_RESET                                                  0x0

/* Fields for register NN_MSS_AHB_MASTER */

/* Field AHB_RD_WR_PRIORITY definitions */
#define LP_NN_MSS_AHB_MASTER__AHB_RD_WR_PRIORITY_POS                                0
#define LP_NN_MSS_AHB_MASTER__AHB_RD_WR_PRIORITY_WIDTH                              1
#define LP_NN_MSS_AHB_MASTER__AHB_RD_WR_PRIORITY_MASK                               (0x1 << LP_NN_MSS_AHB_MASTER__AHB_RD_WR_PRIORITY_POS)
#define LP_NN_MSS_AHB_MASTER__AHB_RD_WR_PRIORITY_SET(x)                             (((x) & 0x1 ) << LP_NN_MSS_AHB_MASTER__AHB_RD_WR_PRIORITY_POS)
#define LP_NN_MSS_AHB_MASTER__AHB_RD_WR_PRIORITY_CLEAR                              (~LP_NN_MSS_AHB_MASTER__AHB_RD_WR_PRIORITY_MASK)
#define LP_NN_MSS_AHB_MASTER__AHB_RD_WR_PRIORITY_RESET                              0x0


/* Register NN_MSS_TENS_0_SUBT_X_SIZE*/
#define LP_NN_MSS_TENS_0_SUBT_X_SIZE_OFFSET                                         0x10040
#define LP_NN_MSS_TENS_0_SUBT_X_SIZE_SIZE                                           32
#define LP_NN_MSS_TENS_0_SUBT_X_SIZE_RESET                                          0x0

/* Fields for register NN_MSS_TENS_0_SUBT_X_SIZE */

/* Field SUBT_X_SIZE definitions */
#define LP_NN_MSS_TENS_0_SUBT_X_SIZE__SUBT_X_SIZE_POS                               0
#define LP_NN_MSS_TENS_0_SUBT_X_SIZE__SUBT_X_SIZE_WIDTH                             12
#define LP_NN_MSS_TENS_0_SUBT_X_SIZE__SUBT_X_SIZE_MASK                              (0xfff << LP_NN_MSS_TENS_0_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_0_SUBT_X_SIZE__SUBT_X_SIZE_SET(x)                            (((x) & 0xfff ) << LP_NN_MSS_TENS_0_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_0_SUBT_X_SIZE__SUBT_X_SIZE_CLEAR                             (~LP_NN_MSS_TENS_0_SUBT_X_SIZE__SUBT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_0_SUBT_X_SIZE__SUBT_X_SIZE_RESET                             0x0


/* Register NN_MSS_TENS_0_SUBT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_0_SUBT_PLANE_SIZE_OFFSET                                     0x10044
#define LP_NN_MSS_TENS_0_SUBT_PLANE_SIZE_SIZE                                       32
#define LP_NN_MSS_TENS_0_SUBT_PLANE_SIZE_RESET                                      0x0

/* Fields for register NN_MSS_TENS_0_SUBT_PLANE_SIZE */

/* Field SUBT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_0_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS                       0
#define LP_NN_MSS_TENS_0_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_WIDTH                     24
#define LP_NN_MSS_TENS_0_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK                      (0xffffff << LP_NN_MSS_TENS_0_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_0_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_SET(x)                    (((x) & 0xffffff ) << LP_NN_MSS_TENS_0_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_0_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_CLEAR                     (~LP_NN_MSS_TENS_0_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_0_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_RESET                     0x0


/* Register NN_MSS_TENS_0_ALLOC_ADDR*/
#define LP_NN_MSS_TENS_0_ALLOC_ADDR_OFFSET                                          0x10048
#define LP_NN_MSS_TENS_0_ALLOC_ADDR_SIZE                                            32
#define LP_NN_MSS_TENS_0_ALLOC_ADDR_RESET                                           0x0

/* Fields for register NN_MSS_TENS_0_ALLOC_ADDR */

/* Field ALLOC_BASE definitions */
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_BASE_POS                                 0
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_BASE_WIDTH                               10
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_BASE_MASK                                (0x3ff << LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_BASE_SET(x)                              (((x) & 0x3ff ) << LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_BASE_CLEAR                               (~LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_BASE_MASK)
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_BASE_RESET                               0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__RESERVED_POS                                   10
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__RESERVED_WIDTH                                 6
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__RESERVED_MASK                                  (0x3f << LP_NN_MSS_TENS_0_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__RESERVED_SET(x)                                (((x) & 0x3f ) << LP_NN_MSS_TENS_0_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__RESERVED_CLEAR                                 (~LP_NN_MSS_TENS_0_ALLOC_ADDR__RESERVED_MASK)
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__RESERVED_RESET                                 0x0

/* Field ALLOC_TOP definitions */
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_TOP_POS                                  16
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_TOP_WIDTH                                11
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_TOP_MASK                                 (0x7ff << LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_TOP_SET(x)                               (((x) & 0x7ff ) << LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_TOP_CLEAR                                (~LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_TOP_MASK)
#define LP_NN_MSS_TENS_0_ALLOC_ADDR__ALLOC_TOP_RESET                                0x0


/* Register NN_MSS_TENS_0_ALLOC_X_Z_SIZE*/
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE_OFFSET                                      0x1004C
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_0_ALLOC_X_Z_SIZE */

/* Field ALLOC_X_SIZE definitions */
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS                           0
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_CLEAR                         (~LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK)
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_RESET                         0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__RESERVED_POS                               12
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__RESERVED_WIDTH                             4
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__RESERVED_MASK                              (0xf << LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__RESERVED_SET(x)                            (((x) & 0xf ) << LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__RESERVED_CLEAR                             (~LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__RESERVED_MASK)
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__RESERVED_RESET                             0x0

/* Field ALLOC_Z_SIZE definitions */
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS                           16
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_CLEAR                         (~LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK)
#define LP_NN_MSS_TENS_0_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_RESET                         0x0


/* Register NN_MSS_TENS_0_ALLOC_PLANE_SIZE*/
#define LP_NN_MSS_TENS_0_ALLOC_PLANE_SIZE_OFFSET                                    0x10050
#define LP_NN_MSS_TENS_0_ALLOC_PLANE_SIZE_SIZE                                      32
#define LP_NN_MSS_TENS_0_ALLOC_PLANE_SIZE_RESET                                     0x0

/* Fields for register NN_MSS_TENS_0_ALLOC_PLANE_SIZE */

/* Field ALLOC_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_0_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS                     0
#define LP_NN_MSS_TENS_0_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_WIDTH                   15
#define LP_NN_MSS_TENS_0_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK                    (0x7fff << LP_NN_MSS_TENS_0_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_0_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_SET(x)                  (((x) & 0x7fff ) << LP_NN_MSS_TENS_0_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_0_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_CLEAR                   (~LP_NN_MSS_TENS_0_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_0_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_RESET                   0x0


/* Register NN_MSS_TENS_0_EXT*/
#define LP_NN_MSS_TENS_0_EXT_OFFSET                                                 0x10054
#define LP_NN_MSS_TENS_0_EXT_SIZE                                                   32
#define LP_NN_MSS_TENS_0_EXT_RESET                                                  0x0

/* Fields for register NN_MSS_TENS_0_EXT */

/* Field EXT_X_SIZE definitions */
#define LP_NN_MSS_TENS_0_EXT__EXT_X_SIZE_POS                                        0
#define LP_NN_MSS_TENS_0_EXT__EXT_X_SIZE_WIDTH                                      14
#define LP_NN_MSS_TENS_0_EXT__EXT_X_SIZE_MASK                                       (0x3fff << LP_NN_MSS_TENS_0_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_0_EXT__EXT_X_SIZE_SET(x)                                     (((x) & 0x3fff ) << LP_NN_MSS_TENS_0_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_0_EXT__EXT_X_SIZE_CLEAR                                      (~LP_NN_MSS_TENS_0_EXT__EXT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_0_EXT__EXT_X_SIZE_RESET                                      0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_0_EXT__RESERVED_POS                                          14
#define LP_NN_MSS_TENS_0_EXT__RESERVED_WIDTH                                        2
#define LP_NN_MSS_TENS_0_EXT__RESERVED_MASK                                         (0x3 << LP_NN_MSS_TENS_0_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_0_EXT__RESERVED_SET(x)                                       (((x) & 0x3 ) << LP_NN_MSS_TENS_0_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_0_EXT__RESERVED_CLEAR                                        (~LP_NN_MSS_TENS_0_EXT__RESERVED_MASK)
#define LP_NN_MSS_TENS_0_EXT__RESERVED_RESET                                        0x0

/* Field EXT_EQ_SUBT definitions */
#define LP_NN_MSS_TENS_0_EXT__EXT_EQ_SUBT_POS                                       16
#define LP_NN_MSS_TENS_0_EXT__EXT_EQ_SUBT_WIDTH                                     1
#define LP_NN_MSS_TENS_0_EXT__EXT_EQ_SUBT_MASK                                      (0x1 << LP_NN_MSS_TENS_0_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_0_EXT__EXT_EQ_SUBT_SET(x)                                    (((x) & 0x1 ) << LP_NN_MSS_TENS_0_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_0_EXT__EXT_EQ_SUBT_CLEAR                                     (~LP_NN_MSS_TENS_0_EXT__EXT_EQ_SUBT_MASK)
#define LP_NN_MSS_TENS_0_EXT__EXT_EQ_SUBT_RESET                                     0x0


/* Register NN_MSS_TENS_0_EXT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_0_EXT_PLANE_SIZE_OFFSET                                      0x10058
#define LP_NN_MSS_TENS_0_EXT_PLANE_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_0_EXT_PLANE_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_0_EXT_PLANE_SIZE */

/* Field EXT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_0_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS                         0
#define LP_NN_MSS_TENS_0_EXT_PLANE_SIZE__EXT_PLANE_SIZE_WIDTH                       24
#define LP_NN_MSS_TENS_0_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK                        (0xffffff << LP_NN_MSS_TENS_0_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_0_EXT_PLANE_SIZE__EXT_PLANE_SIZE_SET(x)                      (((x) & 0xffffff ) << LP_NN_MSS_TENS_0_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_0_EXT_PLANE_SIZE__EXT_PLANE_SIZE_CLEAR                       (~LP_NN_MSS_TENS_0_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_0_EXT_PLANE_SIZE__EXT_PLANE_SIZE_RESET                       0x0


/* Register NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS*/
#define LP_NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS_OFFSET                               0x1005C
#define LP_NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS_SIZE                                 32
#define LP_NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS_RESET                                0x0

/* Fields for register NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS */

/* Field SUBT_EXT_BASE_ADDRESS definitions */
#define LP_NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS           0
#define LP_NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_WIDTH         32
#define LP_NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK          (0xffffffff << LP_NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_SET(x)        (((x) & 0xffffffff ) << LP_NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_CLEAR         (~LP_NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK)
#define LP_NN_MSS_TENS_0_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_RESET         0x0


/* Register NN_MSS_TENS_1_SUBT_X_SIZE*/
#define LP_NN_MSS_TENS_1_SUBT_X_SIZE_OFFSET                                         0x10060
#define LP_NN_MSS_TENS_1_SUBT_X_SIZE_SIZE                                           32
#define LP_NN_MSS_TENS_1_SUBT_X_SIZE_RESET                                          0x0

/* Fields for register NN_MSS_TENS_1_SUBT_X_SIZE */

/* Field SUBT_X_SIZE definitions */
#define LP_NN_MSS_TENS_1_SUBT_X_SIZE__SUBT_X_SIZE_POS                               0
#define LP_NN_MSS_TENS_1_SUBT_X_SIZE__SUBT_X_SIZE_WIDTH                             12
#define LP_NN_MSS_TENS_1_SUBT_X_SIZE__SUBT_X_SIZE_MASK                              (0xfff << LP_NN_MSS_TENS_1_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_1_SUBT_X_SIZE__SUBT_X_SIZE_SET(x)                            (((x) & 0xfff ) << LP_NN_MSS_TENS_1_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_1_SUBT_X_SIZE__SUBT_X_SIZE_CLEAR                             (~LP_NN_MSS_TENS_1_SUBT_X_SIZE__SUBT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_1_SUBT_X_SIZE__SUBT_X_SIZE_RESET                             0x0


/* Register NN_MSS_TENS_1_SUBT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_1_SUBT_PLANE_SIZE_OFFSET                                     0x10064
#define LP_NN_MSS_TENS_1_SUBT_PLANE_SIZE_SIZE                                       32
#define LP_NN_MSS_TENS_1_SUBT_PLANE_SIZE_RESET                                      0x0

/* Fields for register NN_MSS_TENS_1_SUBT_PLANE_SIZE */

/* Field SUBT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_1_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS                       0
#define LP_NN_MSS_TENS_1_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_WIDTH                     24
#define LP_NN_MSS_TENS_1_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK                      (0xffffff << LP_NN_MSS_TENS_1_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_1_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_SET(x)                    (((x) & 0xffffff ) << LP_NN_MSS_TENS_1_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_1_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_CLEAR                     (~LP_NN_MSS_TENS_1_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_1_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_RESET                     0x0


/* Register NN_MSS_TENS_1_ALLOC_ADDR*/
#define LP_NN_MSS_TENS_1_ALLOC_ADDR_OFFSET                                          0x10068
#define LP_NN_MSS_TENS_1_ALLOC_ADDR_SIZE                                            32
#define LP_NN_MSS_TENS_1_ALLOC_ADDR_RESET                                           0x0

/* Fields for register NN_MSS_TENS_1_ALLOC_ADDR */

/* Field ALLOC_BASE definitions */
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_BASE_POS                                 0
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_BASE_WIDTH                               10
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_BASE_MASK                                (0x3ff << LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_BASE_SET(x)                              (((x) & 0x3ff ) << LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_BASE_CLEAR                               (~LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_BASE_MASK)
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_BASE_RESET                               0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__RESERVED_POS                                   10
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__RESERVED_WIDTH                                 6
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__RESERVED_MASK                                  (0x3f << LP_NN_MSS_TENS_1_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__RESERVED_SET(x)                                (((x) & 0x3f ) << LP_NN_MSS_TENS_1_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__RESERVED_CLEAR                                 (~LP_NN_MSS_TENS_1_ALLOC_ADDR__RESERVED_MASK)
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__RESERVED_RESET                                 0x0

/* Field ALLOC_TOP definitions */
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_TOP_POS                                  16
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_TOP_WIDTH                                11
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_TOP_MASK                                 (0x7ff << LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_TOP_SET(x)                               (((x) & 0x7ff ) << LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_TOP_CLEAR                                (~LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_TOP_MASK)
#define LP_NN_MSS_TENS_1_ALLOC_ADDR__ALLOC_TOP_RESET                                0x0


/* Register NN_MSS_TENS_1_ALLOC_X_Z_SIZE*/
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE_OFFSET                                      0x1006C
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_1_ALLOC_X_Z_SIZE */

/* Field ALLOC_X_SIZE definitions */
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS                           0
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_CLEAR                         (~LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK)
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_RESET                         0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__RESERVED_POS                               12
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__RESERVED_WIDTH                             4
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__RESERVED_MASK                              (0xf << LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__RESERVED_SET(x)                            (((x) & 0xf ) << LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__RESERVED_CLEAR                             (~LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__RESERVED_MASK)
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__RESERVED_RESET                             0x0

/* Field ALLOC_Z_SIZE definitions */
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS                           16
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_CLEAR                         (~LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK)
#define LP_NN_MSS_TENS_1_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_RESET                         0x0


/* Register NN_MSS_TENS_1_ALLOC_PLANE_SIZE*/
#define LP_NN_MSS_TENS_1_ALLOC_PLANE_SIZE_OFFSET                                    0x10070
#define LP_NN_MSS_TENS_1_ALLOC_PLANE_SIZE_SIZE                                      32
#define LP_NN_MSS_TENS_1_ALLOC_PLANE_SIZE_RESET                                     0x0

/* Fields for register NN_MSS_TENS_1_ALLOC_PLANE_SIZE */

/* Field ALLOC_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_1_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS                     0
#define LP_NN_MSS_TENS_1_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_WIDTH                   15
#define LP_NN_MSS_TENS_1_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK                    (0x7fff << LP_NN_MSS_TENS_1_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_1_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_SET(x)                  (((x) & 0x7fff ) << LP_NN_MSS_TENS_1_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_1_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_CLEAR                   (~LP_NN_MSS_TENS_1_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_1_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_RESET                   0x0


/* Register NN_MSS_TENS_1_EXT*/
#define LP_NN_MSS_TENS_1_EXT_OFFSET                                                 0x10074
#define LP_NN_MSS_TENS_1_EXT_SIZE                                                   32
#define LP_NN_MSS_TENS_1_EXT_RESET                                                  0x0

/* Fields for register NN_MSS_TENS_1_EXT */

/* Field EXT_X_SIZE definitions */
#define LP_NN_MSS_TENS_1_EXT__EXT_X_SIZE_POS                                        0
#define LP_NN_MSS_TENS_1_EXT__EXT_X_SIZE_WIDTH                                      14
#define LP_NN_MSS_TENS_1_EXT__EXT_X_SIZE_MASK                                       (0x3fff << LP_NN_MSS_TENS_1_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_1_EXT__EXT_X_SIZE_SET(x)                                     (((x) & 0x3fff ) << LP_NN_MSS_TENS_1_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_1_EXT__EXT_X_SIZE_CLEAR                                      (~LP_NN_MSS_TENS_1_EXT__EXT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_1_EXT__EXT_X_SIZE_RESET                                      0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_1_EXT__RESERVED_POS                                          14
#define LP_NN_MSS_TENS_1_EXT__RESERVED_WIDTH                                        2
#define LP_NN_MSS_TENS_1_EXT__RESERVED_MASK                                         (0x3 << LP_NN_MSS_TENS_1_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_1_EXT__RESERVED_SET(x)                                       (((x) & 0x3 ) << LP_NN_MSS_TENS_1_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_1_EXT__RESERVED_CLEAR                                        (~LP_NN_MSS_TENS_1_EXT__RESERVED_MASK)
#define LP_NN_MSS_TENS_1_EXT__RESERVED_RESET                                        0x0

/* Field EXT_EQ_SUBT definitions */
#define LP_NN_MSS_TENS_1_EXT__EXT_EQ_SUBT_POS                                       16
#define LP_NN_MSS_TENS_1_EXT__EXT_EQ_SUBT_WIDTH                                     1
#define LP_NN_MSS_TENS_1_EXT__EXT_EQ_SUBT_MASK                                      (0x1 << LP_NN_MSS_TENS_1_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_1_EXT__EXT_EQ_SUBT_SET(x)                                    (((x) & 0x1 ) << LP_NN_MSS_TENS_1_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_1_EXT__EXT_EQ_SUBT_CLEAR                                     (~LP_NN_MSS_TENS_1_EXT__EXT_EQ_SUBT_MASK)
#define LP_NN_MSS_TENS_1_EXT__EXT_EQ_SUBT_RESET                                     0x0


/* Register NN_MSS_TENS_1_EXT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_1_EXT_PLANE_SIZE_OFFSET                                      0x10078
#define LP_NN_MSS_TENS_1_EXT_PLANE_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_1_EXT_PLANE_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_1_EXT_PLANE_SIZE */

/* Field EXT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_1_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS                         0
#define LP_NN_MSS_TENS_1_EXT_PLANE_SIZE__EXT_PLANE_SIZE_WIDTH                       24
#define LP_NN_MSS_TENS_1_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK                        (0xffffff << LP_NN_MSS_TENS_1_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_1_EXT_PLANE_SIZE__EXT_PLANE_SIZE_SET(x)                      (((x) & 0xffffff ) << LP_NN_MSS_TENS_1_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_1_EXT_PLANE_SIZE__EXT_PLANE_SIZE_CLEAR                       (~LP_NN_MSS_TENS_1_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_1_EXT_PLANE_SIZE__EXT_PLANE_SIZE_RESET                       0x0


/* Register NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS*/
#define LP_NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS_OFFSET                               0x1007C
#define LP_NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS_SIZE                                 32
#define LP_NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS_RESET                                0x0

/* Fields for register NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS */

/* Field SUBT_EXT_BASE_ADDRESS definitions */
#define LP_NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS           0
#define LP_NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_WIDTH         32
#define LP_NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK          (0xffffffff << LP_NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_SET(x)        (((x) & 0xffffffff ) << LP_NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_CLEAR         (~LP_NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK)
#define LP_NN_MSS_TENS_1_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_RESET         0x0


/* Register NN_MSS_TENS_2_SUBT_X_SIZE*/
#define LP_NN_MSS_TENS_2_SUBT_X_SIZE_OFFSET                                         0x10080
#define LP_NN_MSS_TENS_2_SUBT_X_SIZE_SIZE                                           32
#define LP_NN_MSS_TENS_2_SUBT_X_SIZE_RESET                                          0x0

/* Fields for register NN_MSS_TENS_2_SUBT_X_SIZE */

/* Field SUBT_X_SIZE definitions */
#define LP_NN_MSS_TENS_2_SUBT_X_SIZE__SUBT_X_SIZE_POS                               0
#define LP_NN_MSS_TENS_2_SUBT_X_SIZE__SUBT_X_SIZE_WIDTH                             12
#define LP_NN_MSS_TENS_2_SUBT_X_SIZE__SUBT_X_SIZE_MASK                              (0xfff << LP_NN_MSS_TENS_2_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_2_SUBT_X_SIZE__SUBT_X_SIZE_SET(x)                            (((x) & 0xfff ) << LP_NN_MSS_TENS_2_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_2_SUBT_X_SIZE__SUBT_X_SIZE_CLEAR                             (~LP_NN_MSS_TENS_2_SUBT_X_SIZE__SUBT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_2_SUBT_X_SIZE__SUBT_X_SIZE_RESET                             0x0


/* Register NN_MSS_TENS_2_SUBT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_2_SUBT_PLANE_SIZE_OFFSET                                     0x10084
#define LP_NN_MSS_TENS_2_SUBT_PLANE_SIZE_SIZE                                       32
#define LP_NN_MSS_TENS_2_SUBT_PLANE_SIZE_RESET                                      0x0

/* Fields for register NN_MSS_TENS_2_SUBT_PLANE_SIZE */

/* Field SUBT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_2_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS                       0
#define LP_NN_MSS_TENS_2_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_WIDTH                     24
#define LP_NN_MSS_TENS_2_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK                      (0xffffff << LP_NN_MSS_TENS_2_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_2_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_SET(x)                    (((x) & 0xffffff ) << LP_NN_MSS_TENS_2_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_2_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_CLEAR                     (~LP_NN_MSS_TENS_2_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_2_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_RESET                     0x0


/* Register NN_MSS_TENS_2_ALLOC_ADDR*/
#define LP_NN_MSS_TENS_2_ALLOC_ADDR_OFFSET                                          0x10088
#define LP_NN_MSS_TENS_2_ALLOC_ADDR_SIZE                                            32
#define LP_NN_MSS_TENS_2_ALLOC_ADDR_RESET                                           0x0

/* Fields for register NN_MSS_TENS_2_ALLOC_ADDR */

/* Field ALLOC_BASE definitions */
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_BASE_POS                                 0
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_BASE_WIDTH                               10
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_BASE_MASK                                (0x3ff << LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_BASE_SET(x)                              (((x) & 0x3ff ) << LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_BASE_CLEAR                               (~LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_BASE_MASK)
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_BASE_RESET                               0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__RESERVED_POS                                   10
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__RESERVED_WIDTH                                 6
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__RESERVED_MASK                                  (0x3f << LP_NN_MSS_TENS_2_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__RESERVED_SET(x)                                (((x) & 0x3f ) << LP_NN_MSS_TENS_2_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__RESERVED_CLEAR                                 (~LP_NN_MSS_TENS_2_ALLOC_ADDR__RESERVED_MASK)
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__RESERVED_RESET                                 0x0

/* Field ALLOC_TOP definitions */
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_TOP_POS                                  16
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_TOP_WIDTH                                11
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_TOP_MASK                                 (0x7ff << LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_TOP_SET(x)                               (((x) & 0x7ff ) << LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_TOP_CLEAR                                (~LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_TOP_MASK)
#define LP_NN_MSS_TENS_2_ALLOC_ADDR__ALLOC_TOP_RESET                                0x0


/* Register NN_MSS_TENS_2_ALLOC_X_Z_SIZE*/
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE_OFFSET                                      0x1008C
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_2_ALLOC_X_Z_SIZE */

/* Field ALLOC_X_SIZE definitions */
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS                           0
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_CLEAR                         (~LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK)
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_RESET                         0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__RESERVED_POS                               12
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__RESERVED_WIDTH                             4
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__RESERVED_MASK                              (0xf << LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__RESERVED_SET(x)                            (((x) & 0xf ) << LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__RESERVED_CLEAR                             (~LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__RESERVED_MASK)
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__RESERVED_RESET                             0x0

/* Field ALLOC_Z_SIZE definitions */
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS                           16
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_CLEAR                         (~LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK)
#define LP_NN_MSS_TENS_2_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_RESET                         0x0


/* Register NN_MSS_TENS_2_ALLOC_PLANE_SIZE*/
#define LP_NN_MSS_TENS_2_ALLOC_PLANE_SIZE_OFFSET                                    0x10090
#define LP_NN_MSS_TENS_2_ALLOC_PLANE_SIZE_SIZE                                      32
#define LP_NN_MSS_TENS_2_ALLOC_PLANE_SIZE_RESET                                     0x0

/* Fields for register NN_MSS_TENS_2_ALLOC_PLANE_SIZE */

/* Field ALLOC_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_2_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS                     0
#define LP_NN_MSS_TENS_2_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_WIDTH                   15
#define LP_NN_MSS_TENS_2_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK                    (0x7fff << LP_NN_MSS_TENS_2_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_2_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_SET(x)                  (((x) & 0x7fff ) << LP_NN_MSS_TENS_2_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_2_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_CLEAR                   (~LP_NN_MSS_TENS_2_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_2_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_RESET                   0x0


/* Register NN_MSS_TENS_2_EXT*/
#define LP_NN_MSS_TENS_2_EXT_OFFSET                                                 0x10094
#define LP_NN_MSS_TENS_2_EXT_SIZE                                                   32
#define LP_NN_MSS_TENS_2_EXT_RESET                                                  0x0

/* Fields for register NN_MSS_TENS_2_EXT */

/* Field EXT_X_SIZE definitions */
#define LP_NN_MSS_TENS_2_EXT__EXT_X_SIZE_POS                                        0
#define LP_NN_MSS_TENS_2_EXT__EXT_X_SIZE_WIDTH                                      14
#define LP_NN_MSS_TENS_2_EXT__EXT_X_SIZE_MASK                                       (0x3fff << LP_NN_MSS_TENS_2_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_2_EXT__EXT_X_SIZE_SET(x)                                     (((x) & 0x3fff ) << LP_NN_MSS_TENS_2_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_2_EXT__EXT_X_SIZE_CLEAR                                      (~LP_NN_MSS_TENS_2_EXT__EXT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_2_EXT__EXT_X_SIZE_RESET                                      0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_2_EXT__RESERVED_POS                                          14
#define LP_NN_MSS_TENS_2_EXT__RESERVED_WIDTH                                        2
#define LP_NN_MSS_TENS_2_EXT__RESERVED_MASK                                         (0x3 << LP_NN_MSS_TENS_2_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_2_EXT__RESERVED_SET(x)                                       (((x) & 0x3 ) << LP_NN_MSS_TENS_2_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_2_EXT__RESERVED_CLEAR                                        (~LP_NN_MSS_TENS_2_EXT__RESERVED_MASK)
#define LP_NN_MSS_TENS_2_EXT__RESERVED_RESET                                        0x0

/* Field EXT_EQ_SUBT definitions */
#define LP_NN_MSS_TENS_2_EXT__EXT_EQ_SUBT_POS                                       16
#define LP_NN_MSS_TENS_2_EXT__EXT_EQ_SUBT_WIDTH                                     1
#define LP_NN_MSS_TENS_2_EXT__EXT_EQ_SUBT_MASK                                      (0x1 << LP_NN_MSS_TENS_2_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_2_EXT__EXT_EQ_SUBT_SET(x)                                    (((x) & 0x1 ) << LP_NN_MSS_TENS_2_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_2_EXT__EXT_EQ_SUBT_CLEAR                                     (~LP_NN_MSS_TENS_2_EXT__EXT_EQ_SUBT_MASK)
#define LP_NN_MSS_TENS_2_EXT__EXT_EQ_SUBT_RESET                                     0x0


/* Register NN_MSS_TENS_2_EXT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_2_EXT_PLANE_SIZE_OFFSET                                      0x10098
#define LP_NN_MSS_TENS_2_EXT_PLANE_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_2_EXT_PLANE_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_2_EXT_PLANE_SIZE */

/* Field EXT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_2_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS                         0
#define LP_NN_MSS_TENS_2_EXT_PLANE_SIZE__EXT_PLANE_SIZE_WIDTH                       24
#define LP_NN_MSS_TENS_2_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK                        (0xffffff << LP_NN_MSS_TENS_2_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_2_EXT_PLANE_SIZE__EXT_PLANE_SIZE_SET(x)                      (((x) & 0xffffff ) << LP_NN_MSS_TENS_2_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_2_EXT_PLANE_SIZE__EXT_PLANE_SIZE_CLEAR                       (~LP_NN_MSS_TENS_2_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_2_EXT_PLANE_SIZE__EXT_PLANE_SIZE_RESET                       0x0


/* Register NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS*/
#define LP_NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS_OFFSET                               0x1009C
#define LP_NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS_SIZE                                 32
#define LP_NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS_RESET                                0x0

/* Fields for register NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS */

/* Field SUBT_EXT_BASE_ADDRESS definitions */
#define LP_NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS           0
#define LP_NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_WIDTH         32
#define LP_NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK          (0xffffffff << LP_NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_SET(x)        (((x) & 0xffffffff ) << LP_NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_CLEAR         (~LP_NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK)
#define LP_NN_MSS_TENS_2_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_RESET         0x0


/* Register NN_MSS_TENS_3_SUBT_X_SIZE*/
#define LP_NN_MSS_TENS_3_SUBT_X_SIZE_OFFSET                                         0x100A0
#define LP_NN_MSS_TENS_3_SUBT_X_SIZE_SIZE                                           32
#define LP_NN_MSS_TENS_3_SUBT_X_SIZE_RESET                                          0x0

/* Fields for register NN_MSS_TENS_3_SUBT_X_SIZE */

/* Field SUBT_X_SIZE definitions */
#define LP_NN_MSS_TENS_3_SUBT_X_SIZE__SUBT_X_SIZE_POS                               0
#define LP_NN_MSS_TENS_3_SUBT_X_SIZE__SUBT_X_SIZE_WIDTH                             12
#define LP_NN_MSS_TENS_3_SUBT_X_SIZE__SUBT_X_SIZE_MASK                              (0xfff << LP_NN_MSS_TENS_3_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_3_SUBT_X_SIZE__SUBT_X_SIZE_SET(x)                            (((x) & 0xfff ) << LP_NN_MSS_TENS_3_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_3_SUBT_X_SIZE__SUBT_X_SIZE_CLEAR                             (~LP_NN_MSS_TENS_3_SUBT_X_SIZE__SUBT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_3_SUBT_X_SIZE__SUBT_X_SIZE_RESET                             0x0


/* Register NN_MSS_TENS_3_SUBT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_3_SUBT_PLANE_SIZE_OFFSET                                     0x100A4
#define LP_NN_MSS_TENS_3_SUBT_PLANE_SIZE_SIZE                                       32
#define LP_NN_MSS_TENS_3_SUBT_PLANE_SIZE_RESET                                      0x0

/* Fields for register NN_MSS_TENS_3_SUBT_PLANE_SIZE */

/* Field SUBT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_3_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS                       0
#define LP_NN_MSS_TENS_3_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_WIDTH                     24
#define LP_NN_MSS_TENS_3_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK                      (0xffffff << LP_NN_MSS_TENS_3_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_3_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_SET(x)                    (((x) & 0xffffff ) << LP_NN_MSS_TENS_3_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_3_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_CLEAR                     (~LP_NN_MSS_TENS_3_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_3_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_RESET                     0x0


/* Register NN_MSS_TENS_3_ALLOC_ADDR*/
#define LP_NN_MSS_TENS_3_ALLOC_ADDR_OFFSET                                          0x100A8
#define LP_NN_MSS_TENS_3_ALLOC_ADDR_SIZE                                            32
#define LP_NN_MSS_TENS_3_ALLOC_ADDR_RESET                                           0x0

/* Fields for register NN_MSS_TENS_3_ALLOC_ADDR */

/* Field ALLOC_BASE definitions */
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_BASE_POS                                 0
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_BASE_WIDTH                               10
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_BASE_MASK                                (0x3ff << LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_BASE_SET(x)                              (((x) & 0x3ff ) << LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_BASE_CLEAR                               (~LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_BASE_MASK)
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_BASE_RESET                               0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__RESERVED_POS                                   10
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__RESERVED_WIDTH                                 6
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__RESERVED_MASK                                  (0x3f << LP_NN_MSS_TENS_3_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__RESERVED_SET(x)                                (((x) & 0x3f ) << LP_NN_MSS_TENS_3_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__RESERVED_CLEAR                                 (~LP_NN_MSS_TENS_3_ALLOC_ADDR__RESERVED_MASK)
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__RESERVED_RESET                                 0x0

/* Field ALLOC_TOP definitions */
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_TOP_POS                                  16
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_TOP_WIDTH                                11
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_TOP_MASK                                 (0x7ff << LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_TOP_SET(x)                               (((x) & 0x7ff ) << LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_TOP_CLEAR                                (~LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_TOP_MASK)
#define LP_NN_MSS_TENS_3_ALLOC_ADDR__ALLOC_TOP_RESET                                0x0


/* Register NN_MSS_TENS_3_ALLOC_X_Z_SIZE*/
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE_OFFSET                                      0x100AC
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_3_ALLOC_X_Z_SIZE */

/* Field ALLOC_X_SIZE definitions */
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS                           0
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_CLEAR                         (~LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK)
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_RESET                         0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__RESERVED_POS                               12
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__RESERVED_WIDTH                             4
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__RESERVED_MASK                              (0xf << LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__RESERVED_SET(x)                            (((x) & 0xf ) << LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__RESERVED_CLEAR                             (~LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__RESERVED_MASK)
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__RESERVED_RESET                             0x0

/* Field ALLOC_Z_SIZE definitions */
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS                           16
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_CLEAR                         (~LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK)
#define LP_NN_MSS_TENS_3_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_RESET                         0x0


/* Register NN_MSS_TENS_3_ALLOC_PLANE_SIZE*/
#define LP_NN_MSS_TENS_3_ALLOC_PLANE_SIZE_OFFSET                                    0x100B0
#define LP_NN_MSS_TENS_3_ALLOC_PLANE_SIZE_SIZE                                      32
#define LP_NN_MSS_TENS_3_ALLOC_PLANE_SIZE_RESET                                     0x0

/* Fields for register NN_MSS_TENS_3_ALLOC_PLANE_SIZE */

/* Field ALLOC_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_3_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS                     0
#define LP_NN_MSS_TENS_3_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_WIDTH                   15
#define LP_NN_MSS_TENS_3_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK                    (0x7fff << LP_NN_MSS_TENS_3_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_3_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_SET(x)                  (((x) & 0x7fff ) << LP_NN_MSS_TENS_3_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_3_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_CLEAR                   (~LP_NN_MSS_TENS_3_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_3_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_RESET                   0x0


/* Register NN_MSS_TENS_3_EXT*/
#define LP_NN_MSS_TENS_3_EXT_OFFSET                                                 0x100B4
#define LP_NN_MSS_TENS_3_EXT_SIZE                                                   32
#define LP_NN_MSS_TENS_3_EXT_RESET                                                  0x0

/* Fields for register NN_MSS_TENS_3_EXT */

/* Field EXT_X_SIZE definitions */
#define LP_NN_MSS_TENS_3_EXT__EXT_X_SIZE_POS                                        0
#define LP_NN_MSS_TENS_3_EXT__EXT_X_SIZE_WIDTH                                      14
#define LP_NN_MSS_TENS_3_EXT__EXT_X_SIZE_MASK                                       (0x3fff << LP_NN_MSS_TENS_3_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_3_EXT__EXT_X_SIZE_SET(x)                                     (((x) & 0x3fff ) << LP_NN_MSS_TENS_3_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_3_EXT__EXT_X_SIZE_CLEAR                                      (~LP_NN_MSS_TENS_3_EXT__EXT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_3_EXT__EXT_X_SIZE_RESET                                      0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_3_EXT__RESERVED_POS                                          14
#define LP_NN_MSS_TENS_3_EXT__RESERVED_WIDTH                                        2
#define LP_NN_MSS_TENS_3_EXT__RESERVED_MASK                                         (0x3 << LP_NN_MSS_TENS_3_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_3_EXT__RESERVED_SET(x)                                       (((x) & 0x3 ) << LP_NN_MSS_TENS_3_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_3_EXT__RESERVED_CLEAR                                        (~LP_NN_MSS_TENS_3_EXT__RESERVED_MASK)
#define LP_NN_MSS_TENS_3_EXT__RESERVED_RESET                                        0x0

/* Field EXT_EQ_SUBT definitions */
#define LP_NN_MSS_TENS_3_EXT__EXT_EQ_SUBT_POS                                       16
#define LP_NN_MSS_TENS_3_EXT__EXT_EQ_SUBT_WIDTH                                     1
#define LP_NN_MSS_TENS_3_EXT__EXT_EQ_SUBT_MASK                                      (0x1 << LP_NN_MSS_TENS_3_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_3_EXT__EXT_EQ_SUBT_SET(x)                                    (((x) & 0x1 ) << LP_NN_MSS_TENS_3_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_3_EXT__EXT_EQ_SUBT_CLEAR                                     (~LP_NN_MSS_TENS_3_EXT__EXT_EQ_SUBT_MASK)
#define LP_NN_MSS_TENS_3_EXT__EXT_EQ_SUBT_RESET                                     0x0


/* Register NN_MSS_TENS_3_EXT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_3_EXT_PLANE_SIZE_OFFSET                                      0x100B8
#define LP_NN_MSS_TENS_3_EXT_PLANE_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_3_EXT_PLANE_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_3_EXT_PLANE_SIZE */

/* Field EXT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_3_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS                         0
#define LP_NN_MSS_TENS_3_EXT_PLANE_SIZE__EXT_PLANE_SIZE_WIDTH                       24
#define LP_NN_MSS_TENS_3_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK                        (0xffffff << LP_NN_MSS_TENS_3_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_3_EXT_PLANE_SIZE__EXT_PLANE_SIZE_SET(x)                      (((x) & 0xffffff ) << LP_NN_MSS_TENS_3_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_3_EXT_PLANE_SIZE__EXT_PLANE_SIZE_CLEAR                       (~LP_NN_MSS_TENS_3_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_3_EXT_PLANE_SIZE__EXT_PLANE_SIZE_RESET                       0x0


/* Register NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS*/
#define LP_NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS_OFFSET                               0x100BC
#define LP_NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS_SIZE                                 32
#define LP_NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS_RESET                                0x0

/* Fields for register NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS */

/* Field SUBT_EXT_BASE_ADDRESS definitions */
#define LP_NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS           0
#define LP_NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_WIDTH         32
#define LP_NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK          (0xffffffff << LP_NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_SET(x)        (((x) & 0xffffffff ) << LP_NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_CLEAR         (~LP_NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK)
#define LP_NN_MSS_TENS_3_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_RESET         0x0


/* Register NN_MSS_TENS_4_SUBT_X_SIZE*/
#define LP_NN_MSS_TENS_4_SUBT_X_SIZE_OFFSET                                         0x100C0
#define LP_NN_MSS_TENS_4_SUBT_X_SIZE_SIZE                                           32
#define LP_NN_MSS_TENS_4_SUBT_X_SIZE_RESET                                          0x0

/* Fields for register NN_MSS_TENS_4_SUBT_X_SIZE */

/* Field SUBT_X_SIZE definitions */
#define LP_NN_MSS_TENS_4_SUBT_X_SIZE__SUBT_X_SIZE_POS                               0
#define LP_NN_MSS_TENS_4_SUBT_X_SIZE__SUBT_X_SIZE_WIDTH                             12
#define LP_NN_MSS_TENS_4_SUBT_X_SIZE__SUBT_X_SIZE_MASK                              (0xfff << LP_NN_MSS_TENS_4_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_4_SUBT_X_SIZE__SUBT_X_SIZE_SET(x)                            (((x) & 0xfff ) << LP_NN_MSS_TENS_4_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_4_SUBT_X_SIZE__SUBT_X_SIZE_CLEAR                             (~LP_NN_MSS_TENS_4_SUBT_X_SIZE__SUBT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_4_SUBT_X_SIZE__SUBT_X_SIZE_RESET                             0x0


/* Register NN_MSS_TENS_4_SUBT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_4_SUBT_PLANE_SIZE_OFFSET                                     0x100C4
#define LP_NN_MSS_TENS_4_SUBT_PLANE_SIZE_SIZE                                       32
#define LP_NN_MSS_TENS_4_SUBT_PLANE_SIZE_RESET                                      0x0

/* Fields for register NN_MSS_TENS_4_SUBT_PLANE_SIZE */

/* Field SUBT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_4_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS                       0
#define LP_NN_MSS_TENS_4_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_WIDTH                     24
#define LP_NN_MSS_TENS_4_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK                      (0xffffff << LP_NN_MSS_TENS_4_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_4_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_SET(x)                    (((x) & 0xffffff ) << LP_NN_MSS_TENS_4_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_4_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_CLEAR                     (~LP_NN_MSS_TENS_4_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_4_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_RESET                     0x0


/* Register NN_MSS_TENS_4_ALLOC_ADDR*/
#define LP_NN_MSS_TENS_4_ALLOC_ADDR_OFFSET                                          0x100C8
#define LP_NN_MSS_TENS_4_ALLOC_ADDR_SIZE                                            32
#define LP_NN_MSS_TENS_4_ALLOC_ADDR_RESET                                           0x0

/* Fields for register NN_MSS_TENS_4_ALLOC_ADDR */

/* Field ALLOC_BASE definitions */
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_BASE_POS                                 0
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_BASE_WIDTH                               10
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_BASE_MASK                                (0x3ff << LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_BASE_SET(x)                              (((x) & 0x3ff ) << LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_BASE_CLEAR                               (~LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_BASE_MASK)
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_BASE_RESET                               0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__RESERVED_POS                                   10
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__RESERVED_WIDTH                                 6
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__RESERVED_MASK                                  (0x3f << LP_NN_MSS_TENS_4_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__RESERVED_SET(x)                                (((x) & 0x3f ) << LP_NN_MSS_TENS_4_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__RESERVED_CLEAR                                 (~LP_NN_MSS_TENS_4_ALLOC_ADDR__RESERVED_MASK)
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__RESERVED_RESET                                 0x0

/* Field ALLOC_TOP definitions */
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_TOP_POS                                  16
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_TOP_WIDTH                                11
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_TOP_MASK                                 (0x7ff << LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_TOP_SET(x)                               (((x) & 0x7ff ) << LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_TOP_CLEAR                                (~LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_TOP_MASK)
#define LP_NN_MSS_TENS_4_ALLOC_ADDR__ALLOC_TOP_RESET                                0x0


/* Register NN_MSS_TENS_4_ALLOC_X_Z_SIZE*/
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE_OFFSET                                      0x100CC
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_4_ALLOC_X_Z_SIZE */

/* Field ALLOC_X_SIZE definitions */
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS                           0
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_CLEAR                         (~LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK)
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_RESET                         0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__RESERVED_POS                               12
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__RESERVED_WIDTH                             4
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__RESERVED_MASK                              (0xf << LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__RESERVED_SET(x)                            (((x) & 0xf ) << LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__RESERVED_CLEAR                             (~LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__RESERVED_MASK)
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__RESERVED_RESET                             0x0

/* Field ALLOC_Z_SIZE definitions */
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS                           16
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_CLEAR                         (~LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK)
#define LP_NN_MSS_TENS_4_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_RESET                         0x0


/* Register NN_MSS_TENS_4_ALLOC_PLANE_SIZE*/
#define LP_NN_MSS_TENS_4_ALLOC_PLANE_SIZE_OFFSET                                    0x100D0
#define LP_NN_MSS_TENS_4_ALLOC_PLANE_SIZE_SIZE                                      32
#define LP_NN_MSS_TENS_4_ALLOC_PLANE_SIZE_RESET                                     0x0

/* Fields for register NN_MSS_TENS_4_ALLOC_PLANE_SIZE */

/* Field ALLOC_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_4_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS                     0
#define LP_NN_MSS_TENS_4_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_WIDTH                   15
#define LP_NN_MSS_TENS_4_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK                    (0x7fff << LP_NN_MSS_TENS_4_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_4_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_SET(x)                  (((x) & 0x7fff ) << LP_NN_MSS_TENS_4_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_4_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_CLEAR                   (~LP_NN_MSS_TENS_4_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_4_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_RESET                   0x0


/* Register NN_MSS_TENS_4_EXT*/
#define LP_NN_MSS_TENS_4_EXT_OFFSET                                                 0x100D4
#define LP_NN_MSS_TENS_4_EXT_SIZE                                                   32
#define LP_NN_MSS_TENS_4_EXT_RESET                                                  0x0

/* Fields for register NN_MSS_TENS_4_EXT */

/* Field EXT_X_SIZE definitions */
#define LP_NN_MSS_TENS_4_EXT__EXT_X_SIZE_POS                                        0
#define LP_NN_MSS_TENS_4_EXT__EXT_X_SIZE_WIDTH                                      14
#define LP_NN_MSS_TENS_4_EXT__EXT_X_SIZE_MASK                                       (0x3fff << LP_NN_MSS_TENS_4_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_4_EXT__EXT_X_SIZE_SET(x)                                     (((x) & 0x3fff ) << LP_NN_MSS_TENS_4_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_4_EXT__EXT_X_SIZE_CLEAR                                      (~LP_NN_MSS_TENS_4_EXT__EXT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_4_EXT__EXT_X_SIZE_RESET                                      0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_4_EXT__RESERVED_POS                                          14
#define LP_NN_MSS_TENS_4_EXT__RESERVED_WIDTH                                        2
#define LP_NN_MSS_TENS_4_EXT__RESERVED_MASK                                         (0x3 << LP_NN_MSS_TENS_4_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_4_EXT__RESERVED_SET(x)                                       (((x) & 0x3 ) << LP_NN_MSS_TENS_4_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_4_EXT__RESERVED_CLEAR                                        (~LP_NN_MSS_TENS_4_EXT__RESERVED_MASK)
#define LP_NN_MSS_TENS_4_EXT__RESERVED_RESET                                        0x0

/* Field EXT_EQ_SUBT definitions */
#define LP_NN_MSS_TENS_4_EXT__EXT_EQ_SUBT_POS                                       16
#define LP_NN_MSS_TENS_4_EXT__EXT_EQ_SUBT_WIDTH                                     1
#define LP_NN_MSS_TENS_4_EXT__EXT_EQ_SUBT_MASK                                      (0x1 << LP_NN_MSS_TENS_4_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_4_EXT__EXT_EQ_SUBT_SET(x)                                    (((x) & 0x1 ) << LP_NN_MSS_TENS_4_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_4_EXT__EXT_EQ_SUBT_CLEAR                                     (~LP_NN_MSS_TENS_4_EXT__EXT_EQ_SUBT_MASK)
#define LP_NN_MSS_TENS_4_EXT__EXT_EQ_SUBT_RESET                                     0x0


/* Register NN_MSS_TENS_4_EXT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_4_EXT_PLANE_SIZE_OFFSET                                      0x100D8
#define LP_NN_MSS_TENS_4_EXT_PLANE_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_4_EXT_PLANE_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_4_EXT_PLANE_SIZE */

/* Field EXT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_4_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS                         0
#define LP_NN_MSS_TENS_4_EXT_PLANE_SIZE__EXT_PLANE_SIZE_WIDTH                       24
#define LP_NN_MSS_TENS_4_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK                        (0xffffff << LP_NN_MSS_TENS_4_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_4_EXT_PLANE_SIZE__EXT_PLANE_SIZE_SET(x)                      (((x) & 0xffffff ) << LP_NN_MSS_TENS_4_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_4_EXT_PLANE_SIZE__EXT_PLANE_SIZE_CLEAR                       (~LP_NN_MSS_TENS_4_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_4_EXT_PLANE_SIZE__EXT_PLANE_SIZE_RESET                       0x0


/* Register NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS*/
#define LP_NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS_OFFSET                               0x100DC
#define LP_NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS_SIZE                                 32
#define LP_NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS_RESET                                0x0

/* Fields for register NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS */

/* Field SUBT_EXT_BASE_ADDRESS definitions */
#define LP_NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS           0
#define LP_NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_WIDTH         32
#define LP_NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK          (0xffffffff << LP_NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_SET(x)        (((x) & 0xffffffff ) << LP_NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_CLEAR         (~LP_NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK)
#define LP_NN_MSS_TENS_4_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_RESET         0x0


/* Register NN_MSS_TENS_5_SUBT_X_SIZE*/
#define LP_NN_MSS_TENS_5_SUBT_X_SIZE_OFFSET                                         0x100E0
#define LP_NN_MSS_TENS_5_SUBT_X_SIZE_SIZE                                           32
#define LP_NN_MSS_TENS_5_SUBT_X_SIZE_RESET                                          0x0

/* Fields for register NN_MSS_TENS_5_SUBT_X_SIZE */

/* Field SUBT_X_SIZE definitions */
#define LP_NN_MSS_TENS_5_SUBT_X_SIZE__SUBT_X_SIZE_POS                               0
#define LP_NN_MSS_TENS_5_SUBT_X_SIZE__SUBT_X_SIZE_WIDTH                             12
#define LP_NN_MSS_TENS_5_SUBT_X_SIZE__SUBT_X_SIZE_MASK                              (0xfff << LP_NN_MSS_TENS_5_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_5_SUBT_X_SIZE__SUBT_X_SIZE_SET(x)                            (((x) & 0xfff ) << LP_NN_MSS_TENS_5_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_5_SUBT_X_SIZE__SUBT_X_SIZE_CLEAR                             (~LP_NN_MSS_TENS_5_SUBT_X_SIZE__SUBT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_5_SUBT_X_SIZE__SUBT_X_SIZE_RESET                             0x0


/* Register NN_MSS_TENS_5_SUBT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_5_SUBT_PLANE_SIZE_OFFSET                                     0x100E4
#define LP_NN_MSS_TENS_5_SUBT_PLANE_SIZE_SIZE                                       32
#define LP_NN_MSS_TENS_5_SUBT_PLANE_SIZE_RESET                                      0x0

/* Fields for register NN_MSS_TENS_5_SUBT_PLANE_SIZE */

/* Field SUBT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_5_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS                       0
#define LP_NN_MSS_TENS_5_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_WIDTH                     24
#define LP_NN_MSS_TENS_5_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK                      (0xffffff << LP_NN_MSS_TENS_5_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_5_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_SET(x)                    (((x) & 0xffffff ) << LP_NN_MSS_TENS_5_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_5_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_CLEAR                     (~LP_NN_MSS_TENS_5_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_5_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_RESET                     0x0


/* Register NN_MSS_TENS_5_ALLOC_ADDR*/
#define LP_NN_MSS_TENS_5_ALLOC_ADDR_OFFSET                                          0x100E8
#define LP_NN_MSS_TENS_5_ALLOC_ADDR_SIZE                                            32
#define LP_NN_MSS_TENS_5_ALLOC_ADDR_RESET                                           0x0

/* Fields for register NN_MSS_TENS_5_ALLOC_ADDR */

/* Field ALLOC_BASE definitions */
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_BASE_POS                                 0
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_BASE_WIDTH                               10
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_BASE_MASK                                (0x3ff << LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_BASE_SET(x)                              (((x) & 0x3ff ) << LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_BASE_CLEAR                               (~LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_BASE_MASK)
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_BASE_RESET                               0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__RESERVED_POS                                   10
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__RESERVED_WIDTH                                 6
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__RESERVED_MASK                                  (0x3f << LP_NN_MSS_TENS_5_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__RESERVED_SET(x)                                (((x) & 0x3f ) << LP_NN_MSS_TENS_5_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__RESERVED_CLEAR                                 (~LP_NN_MSS_TENS_5_ALLOC_ADDR__RESERVED_MASK)
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__RESERVED_RESET                                 0x0

/* Field ALLOC_TOP definitions */
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_TOP_POS                                  16
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_TOP_WIDTH                                11
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_TOP_MASK                                 (0x7ff << LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_TOP_SET(x)                               (((x) & 0x7ff ) << LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_TOP_CLEAR                                (~LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_TOP_MASK)
#define LP_NN_MSS_TENS_5_ALLOC_ADDR__ALLOC_TOP_RESET                                0x0


/* Register NN_MSS_TENS_5_ALLOC_X_Z_SIZE*/
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE_OFFSET                                      0x100EC
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_5_ALLOC_X_Z_SIZE */

/* Field ALLOC_X_SIZE definitions */
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS                           0
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_CLEAR                         (~LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK)
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_RESET                         0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__RESERVED_POS                               12
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__RESERVED_WIDTH                             4
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__RESERVED_MASK                              (0xf << LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__RESERVED_SET(x)                            (((x) & 0xf ) << LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__RESERVED_CLEAR                             (~LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__RESERVED_MASK)
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__RESERVED_RESET                             0x0

/* Field ALLOC_Z_SIZE definitions */
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS                           16
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_CLEAR                         (~LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK)
#define LP_NN_MSS_TENS_5_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_RESET                         0x0


/* Register NN_MSS_TENS_5_ALLOC_PLANE_SIZE*/
#define LP_NN_MSS_TENS_5_ALLOC_PLANE_SIZE_OFFSET                                    0x100F0
#define LP_NN_MSS_TENS_5_ALLOC_PLANE_SIZE_SIZE                                      32
#define LP_NN_MSS_TENS_5_ALLOC_PLANE_SIZE_RESET                                     0x0

/* Fields for register NN_MSS_TENS_5_ALLOC_PLANE_SIZE */

/* Field ALLOC_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_5_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS                     0
#define LP_NN_MSS_TENS_5_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_WIDTH                   15
#define LP_NN_MSS_TENS_5_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK                    (0x7fff << LP_NN_MSS_TENS_5_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_5_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_SET(x)                  (((x) & 0x7fff ) << LP_NN_MSS_TENS_5_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_5_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_CLEAR                   (~LP_NN_MSS_TENS_5_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_5_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_RESET                   0x0


/* Register NN_MSS_TENS_5_EXT*/
#define LP_NN_MSS_TENS_5_EXT_OFFSET                                                 0x100F4
#define LP_NN_MSS_TENS_5_EXT_SIZE                                                   32
#define LP_NN_MSS_TENS_5_EXT_RESET                                                  0x0

/* Fields for register NN_MSS_TENS_5_EXT */

/* Field EXT_X_SIZE definitions */
#define LP_NN_MSS_TENS_5_EXT__EXT_X_SIZE_POS                                        0
#define LP_NN_MSS_TENS_5_EXT__EXT_X_SIZE_WIDTH                                      14
#define LP_NN_MSS_TENS_5_EXT__EXT_X_SIZE_MASK                                       (0x3fff << LP_NN_MSS_TENS_5_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_5_EXT__EXT_X_SIZE_SET(x)                                     (((x) & 0x3fff ) << LP_NN_MSS_TENS_5_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_5_EXT__EXT_X_SIZE_CLEAR                                      (~LP_NN_MSS_TENS_5_EXT__EXT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_5_EXT__EXT_X_SIZE_RESET                                      0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_5_EXT__RESERVED_POS                                          14
#define LP_NN_MSS_TENS_5_EXT__RESERVED_WIDTH                                        2
#define LP_NN_MSS_TENS_5_EXT__RESERVED_MASK                                         (0x3 << LP_NN_MSS_TENS_5_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_5_EXT__RESERVED_SET(x)                                       (((x) & 0x3 ) << LP_NN_MSS_TENS_5_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_5_EXT__RESERVED_CLEAR                                        (~LP_NN_MSS_TENS_5_EXT__RESERVED_MASK)
#define LP_NN_MSS_TENS_5_EXT__RESERVED_RESET                                        0x0

/* Field EXT_EQ_SUBT definitions */
#define LP_NN_MSS_TENS_5_EXT__EXT_EQ_SUBT_POS                                       16
#define LP_NN_MSS_TENS_5_EXT__EXT_EQ_SUBT_WIDTH                                     1
#define LP_NN_MSS_TENS_5_EXT__EXT_EQ_SUBT_MASK                                      (0x1 << LP_NN_MSS_TENS_5_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_5_EXT__EXT_EQ_SUBT_SET(x)                                    (((x) & 0x1 ) << LP_NN_MSS_TENS_5_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_5_EXT__EXT_EQ_SUBT_CLEAR                                     (~LP_NN_MSS_TENS_5_EXT__EXT_EQ_SUBT_MASK)
#define LP_NN_MSS_TENS_5_EXT__EXT_EQ_SUBT_RESET                                     0x0


/* Register NN_MSS_TENS_5_EXT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_5_EXT_PLANE_SIZE_OFFSET                                      0x100F8
#define LP_NN_MSS_TENS_5_EXT_PLANE_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_5_EXT_PLANE_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_5_EXT_PLANE_SIZE */

/* Field EXT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_5_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS                         0
#define LP_NN_MSS_TENS_5_EXT_PLANE_SIZE__EXT_PLANE_SIZE_WIDTH                       24
#define LP_NN_MSS_TENS_5_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK                        (0xffffff << LP_NN_MSS_TENS_5_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_5_EXT_PLANE_SIZE__EXT_PLANE_SIZE_SET(x)                      (((x) & 0xffffff ) << LP_NN_MSS_TENS_5_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_5_EXT_PLANE_SIZE__EXT_PLANE_SIZE_CLEAR                       (~LP_NN_MSS_TENS_5_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_5_EXT_PLANE_SIZE__EXT_PLANE_SIZE_RESET                       0x0


/* Register NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS*/
#define LP_NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS_OFFSET                               0x100FC
#define LP_NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS_SIZE                                 32
#define LP_NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS_RESET                                0x0

/* Fields for register NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS */

/* Field SUBT_EXT_BASE_ADDRESS definitions */
#define LP_NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS           0
#define LP_NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_WIDTH         32
#define LP_NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK          (0xffffffff << LP_NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_SET(x)        (((x) & 0xffffffff ) << LP_NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_CLEAR         (~LP_NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK)
#define LP_NN_MSS_TENS_5_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_RESET         0x0


/* Register NN_MSS_TENS_6_SUBT_X_SIZE*/
#define LP_NN_MSS_TENS_6_SUBT_X_SIZE_OFFSET                                         0x10100
#define LP_NN_MSS_TENS_6_SUBT_X_SIZE_SIZE                                           32
#define LP_NN_MSS_TENS_6_SUBT_X_SIZE_RESET                                          0x0

/* Fields for register NN_MSS_TENS_6_SUBT_X_SIZE */

/* Field SUBT_X_SIZE definitions */
#define LP_NN_MSS_TENS_6_SUBT_X_SIZE__SUBT_X_SIZE_POS                               0
#define LP_NN_MSS_TENS_6_SUBT_X_SIZE__SUBT_X_SIZE_WIDTH                             12
#define LP_NN_MSS_TENS_6_SUBT_X_SIZE__SUBT_X_SIZE_MASK                              (0xfff << LP_NN_MSS_TENS_6_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_6_SUBT_X_SIZE__SUBT_X_SIZE_SET(x)                            (((x) & 0xfff ) << LP_NN_MSS_TENS_6_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_6_SUBT_X_SIZE__SUBT_X_SIZE_CLEAR                             (~LP_NN_MSS_TENS_6_SUBT_X_SIZE__SUBT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_6_SUBT_X_SIZE__SUBT_X_SIZE_RESET                             0x0


/* Register NN_MSS_TENS_6_SUBT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_6_SUBT_PLANE_SIZE_OFFSET                                     0x10104
#define LP_NN_MSS_TENS_6_SUBT_PLANE_SIZE_SIZE                                       32
#define LP_NN_MSS_TENS_6_SUBT_PLANE_SIZE_RESET                                      0x0

/* Fields for register NN_MSS_TENS_6_SUBT_PLANE_SIZE */

/* Field SUBT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_6_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS                       0
#define LP_NN_MSS_TENS_6_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_WIDTH                     24
#define LP_NN_MSS_TENS_6_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK                      (0xffffff << LP_NN_MSS_TENS_6_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_6_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_SET(x)                    (((x) & 0xffffff ) << LP_NN_MSS_TENS_6_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_6_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_CLEAR                     (~LP_NN_MSS_TENS_6_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_6_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_RESET                     0x0


/* Register NN_MSS_TENS_6_ALLOC_ADDR*/
#define LP_NN_MSS_TENS_6_ALLOC_ADDR_OFFSET                                          0x10108
#define LP_NN_MSS_TENS_6_ALLOC_ADDR_SIZE                                            32
#define LP_NN_MSS_TENS_6_ALLOC_ADDR_RESET                                           0x0

/* Fields for register NN_MSS_TENS_6_ALLOC_ADDR */

/* Field ALLOC_BASE definitions */
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_BASE_POS                                 0
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_BASE_WIDTH                               10
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_BASE_MASK                                (0x3ff << LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_BASE_SET(x)                              (((x) & 0x3ff ) << LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_BASE_CLEAR                               (~LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_BASE_MASK)
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_BASE_RESET                               0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__RESERVED_POS                                   10
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__RESERVED_WIDTH                                 6
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__RESERVED_MASK                                  (0x3f << LP_NN_MSS_TENS_6_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__RESERVED_SET(x)                                (((x) & 0x3f ) << LP_NN_MSS_TENS_6_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__RESERVED_CLEAR                                 (~LP_NN_MSS_TENS_6_ALLOC_ADDR__RESERVED_MASK)
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__RESERVED_RESET                                 0x0

/* Field ALLOC_TOP definitions */
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_TOP_POS                                  16
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_TOP_WIDTH                                11
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_TOP_MASK                                 (0x7ff << LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_TOP_SET(x)                               (((x) & 0x7ff ) << LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_TOP_CLEAR                                (~LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_TOP_MASK)
#define LP_NN_MSS_TENS_6_ALLOC_ADDR__ALLOC_TOP_RESET                                0x0


/* Register NN_MSS_TENS_6_ALLOC_X_Z_SIZE*/
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE_OFFSET                                      0x1010C
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_6_ALLOC_X_Z_SIZE */

/* Field ALLOC_X_SIZE definitions */
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS                           0
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_CLEAR                         (~LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK)
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_RESET                         0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__RESERVED_POS                               12
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__RESERVED_WIDTH                             4
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__RESERVED_MASK                              (0xf << LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__RESERVED_SET(x)                            (((x) & 0xf ) << LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__RESERVED_CLEAR                             (~LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__RESERVED_MASK)
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__RESERVED_RESET                             0x0

/* Field ALLOC_Z_SIZE definitions */
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS                           16
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_CLEAR                         (~LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK)
#define LP_NN_MSS_TENS_6_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_RESET                         0x0


/* Register NN_MSS_TENS_6_ALLOC_PLANE_SIZE*/
#define LP_NN_MSS_TENS_6_ALLOC_PLANE_SIZE_OFFSET                                    0x10110
#define LP_NN_MSS_TENS_6_ALLOC_PLANE_SIZE_SIZE                                      32
#define LP_NN_MSS_TENS_6_ALLOC_PLANE_SIZE_RESET                                     0x0

/* Fields for register NN_MSS_TENS_6_ALLOC_PLANE_SIZE */

/* Field ALLOC_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_6_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS                     0
#define LP_NN_MSS_TENS_6_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_WIDTH                   15
#define LP_NN_MSS_TENS_6_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK                    (0x7fff << LP_NN_MSS_TENS_6_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_6_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_SET(x)                  (((x) & 0x7fff ) << LP_NN_MSS_TENS_6_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_6_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_CLEAR                   (~LP_NN_MSS_TENS_6_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_6_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_RESET                   0x0


/* Register NN_MSS_TENS_6_EXT*/
#define LP_NN_MSS_TENS_6_EXT_OFFSET                                                 0x10114
#define LP_NN_MSS_TENS_6_EXT_SIZE                                                   32
#define LP_NN_MSS_TENS_6_EXT_RESET                                                  0x0

/* Fields for register NN_MSS_TENS_6_EXT */

/* Field EXT_X_SIZE definitions */
#define LP_NN_MSS_TENS_6_EXT__EXT_X_SIZE_POS                                        0
#define LP_NN_MSS_TENS_6_EXT__EXT_X_SIZE_WIDTH                                      14
#define LP_NN_MSS_TENS_6_EXT__EXT_X_SIZE_MASK                                       (0x3fff << LP_NN_MSS_TENS_6_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_6_EXT__EXT_X_SIZE_SET(x)                                     (((x) & 0x3fff ) << LP_NN_MSS_TENS_6_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_6_EXT__EXT_X_SIZE_CLEAR                                      (~LP_NN_MSS_TENS_6_EXT__EXT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_6_EXT__EXT_X_SIZE_RESET                                      0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_6_EXT__RESERVED_POS                                          14
#define LP_NN_MSS_TENS_6_EXT__RESERVED_WIDTH                                        2
#define LP_NN_MSS_TENS_6_EXT__RESERVED_MASK                                         (0x3 << LP_NN_MSS_TENS_6_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_6_EXT__RESERVED_SET(x)                                       (((x) & 0x3 ) << LP_NN_MSS_TENS_6_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_6_EXT__RESERVED_CLEAR                                        (~LP_NN_MSS_TENS_6_EXT__RESERVED_MASK)
#define LP_NN_MSS_TENS_6_EXT__RESERVED_RESET                                        0x0

/* Field EXT_EQ_SUBT definitions */
#define LP_NN_MSS_TENS_6_EXT__EXT_EQ_SUBT_POS                                       16
#define LP_NN_MSS_TENS_6_EXT__EXT_EQ_SUBT_WIDTH                                     1
#define LP_NN_MSS_TENS_6_EXT__EXT_EQ_SUBT_MASK                                      (0x1 << LP_NN_MSS_TENS_6_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_6_EXT__EXT_EQ_SUBT_SET(x)                                    (((x) & 0x1 ) << LP_NN_MSS_TENS_6_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_6_EXT__EXT_EQ_SUBT_CLEAR                                     (~LP_NN_MSS_TENS_6_EXT__EXT_EQ_SUBT_MASK)
#define LP_NN_MSS_TENS_6_EXT__EXT_EQ_SUBT_RESET                                     0x0


/* Register NN_MSS_TENS_6_EXT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_6_EXT_PLANE_SIZE_OFFSET                                      0x10118
#define LP_NN_MSS_TENS_6_EXT_PLANE_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_6_EXT_PLANE_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_6_EXT_PLANE_SIZE */

/* Field EXT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_6_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS                         0
#define LP_NN_MSS_TENS_6_EXT_PLANE_SIZE__EXT_PLANE_SIZE_WIDTH                       24
#define LP_NN_MSS_TENS_6_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK                        (0xffffff << LP_NN_MSS_TENS_6_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_6_EXT_PLANE_SIZE__EXT_PLANE_SIZE_SET(x)                      (((x) & 0xffffff ) << LP_NN_MSS_TENS_6_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_6_EXT_PLANE_SIZE__EXT_PLANE_SIZE_CLEAR                       (~LP_NN_MSS_TENS_6_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_6_EXT_PLANE_SIZE__EXT_PLANE_SIZE_RESET                       0x0


/* Register NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS*/
#define LP_NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS_OFFSET                               0x1011C
#define LP_NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS_SIZE                                 32
#define LP_NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS_RESET                                0x0

/* Fields for register NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS */

/* Field SUBT_EXT_BASE_ADDRESS definitions */
#define LP_NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS           0
#define LP_NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_WIDTH         32
#define LP_NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK          (0xffffffff << LP_NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_SET(x)        (((x) & 0xffffffff ) << LP_NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_CLEAR         (~LP_NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK)
#define LP_NN_MSS_TENS_6_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_RESET         0x0


/* Register NN_MSS_TENS_7_SUBT_X_SIZE*/
#define LP_NN_MSS_TENS_7_SUBT_X_SIZE_OFFSET                                         0x10120
#define LP_NN_MSS_TENS_7_SUBT_X_SIZE_SIZE                                           32
#define LP_NN_MSS_TENS_7_SUBT_X_SIZE_RESET                                          0x0

/* Fields for register NN_MSS_TENS_7_SUBT_X_SIZE */

/* Field SUBT_X_SIZE definitions */
#define LP_NN_MSS_TENS_7_SUBT_X_SIZE__SUBT_X_SIZE_POS                               0
#define LP_NN_MSS_TENS_7_SUBT_X_SIZE__SUBT_X_SIZE_WIDTH                             12
#define LP_NN_MSS_TENS_7_SUBT_X_SIZE__SUBT_X_SIZE_MASK                              (0xfff << LP_NN_MSS_TENS_7_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_7_SUBT_X_SIZE__SUBT_X_SIZE_SET(x)                            (((x) & 0xfff ) << LP_NN_MSS_TENS_7_SUBT_X_SIZE__SUBT_X_SIZE_POS)
#define LP_NN_MSS_TENS_7_SUBT_X_SIZE__SUBT_X_SIZE_CLEAR                             (~LP_NN_MSS_TENS_7_SUBT_X_SIZE__SUBT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_7_SUBT_X_SIZE__SUBT_X_SIZE_RESET                             0x0


/* Register NN_MSS_TENS_7_SUBT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_7_SUBT_PLANE_SIZE_OFFSET                                     0x10124
#define LP_NN_MSS_TENS_7_SUBT_PLANE_SIZE_SIZE                                       32
#define LP_NN_MSS_TENS_7_SUBT_PLANE_SIZE_RESET                                      0x0

/* Fields for register NN_MSS_TENS_7_SUBT_PLANE_SIZE */

/* Field SUBT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_7_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS                       0
#define LP_NN_MSS_TENS_7_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_WIDTH                     24
#define LP_NN_MSS_TENS_7_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK                      (0xffffff << LP_NN_MSS_TENS_7_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_7_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_SET(x)                    (((x) & 0xffffff ) << LP_NN_MSS_TENS_7_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_7_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_CLEAR                     (~LP_NN_MSS_TENS_7_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_7_SUBT_PLANE_SIZE__SUBT_PLANE_SIZE_RESET                     0x0


/* Register NN_MSS_TENS_7_ALLOC_ADDR*/
#define LP_NN_MSS_TENS_7_ALLOC_ADDR_OFFSET                                          0x10128
#define LP_NN_MSS_TENS_7_ALLOC_ADDR_SIZE                                            32
#define LP_NN_MSS_TENS_7_ALLOC_ADDR_RESET                                           0x0

/* Fields for register NN_MSS_TENS_7_ALLOC_ADDR */

/* Field ALLOC_BASE definitions */
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_BASE_POS                                 0
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_BASE_WIDTH                               10
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_BASE_MASK                                (0x3ff << LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_BASE_SET(x)                              (((x) & 0x3ff ) << LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_BASE_POS)
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_BASE_CLEAR                               (~LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_BASE_MASK)
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_BASE_RESET                               0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__RESERVED_POS                                   10
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__RESERVED_WIDTH                                 6
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__RESERVED_MASK                                  (0x3f << LP_NN_MSS_TENS_7_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__RESERVED_SET(x)                                (((x) & 0x3f ) << LP_NN_MSS_TENS_7_ALLOC_ADDR__RESERVED_POS)
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__RESERVED_CLEAR                                 (~LP_NN_MSS_TENS_7_ALLOC_ADDR__RESERVED_MASK)
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__RESERVED_RESET                                 0x0

/* Field ALLOC_TOP definitions */
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_TOP_POS                                  16
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_TOP_WIDTH                                11
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_TOP_MASK                                 (0x7ff << LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_TOP_SET(x)                               (((x) & 0x7ff ) << LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_TOP_POS)
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_TOP_CLEAR                                (~LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_TOP_MASK)
#define LP_NN_MSS_TENS_7_ALLOC_ADDR__ALLOC_TOP_RESET                                0x0


/* Register NN_MSS_TENS_7_ALLOC_X_Z_SIZE*/
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE_OFFSET                                      0x1012C
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_7_ALLOC_X_Z_SIZE */

/* Field ALLOC_X_SIZE definitions */
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS                           0
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_POS)
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_CLEAR                         (~LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_MASK)
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_X_SIZE_RESET                         0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__RESERVED_POS                               12
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__RESERVED_WIDTH                             4
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__RESERVED_MASK                              (0xf << LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__RESERVED_SET(x)                            (((x) & 0xf ) << LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__RESERVED_POS)
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__RESERVED_CLEAR                             (~LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__RESERVED_MASK)
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__RESERVED_RESET                             0x0

/* Field ALLOC_Z_SIZE definitions */
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS                           16
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_WIDTH                         12
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK                          (0xfff << LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_SET(x)                        (((x) & 0xfff ) << LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_POS)
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_CLEAR                         (~LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_MASK)
#define LP_NN_MSS_TENS_7_ALLOC_X_Z_SIZE__ALLOC_Z_SIZE_RESET                         0x0


/* Register NN_MSS_TENS_7_ALLOC_PLANE_SIZE*/
#define LP_NN_MSS_TENS_7_ALLOC_PLANE_SIZE_OFFSET                                    0x10130
#define LP_NN_MSS_TENS_7_ALLOC_PLANE_SIZE_SIZE                                      32
#define LP_NN_MSS_TENS_7_ALLOC_PLANE_SIZE_RESET                                     0x0

/* Fields for register NN_MSS_TENS_7_ALLOC_PLANE_SIZE */

/* Field ALLOC_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_7_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS                     0
#define LP_NN_MSS_TENS_7_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_WIDTH                   15
#define LP_NN_MSS_TENS_7_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK                    (0x7fff << LP_NN_MSS_TENS_7_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_7_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_SET(x)                  (((x) & 0x7fff ) << LP_NN_MSS_TENS_7_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_7_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_CLEAR                   (~LP_NN_MSS_TENS_7_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_7_ALLOC_PLANE_SIZE__ALLOC_PLANE_SIZE_RESET                   0x0


/* Register NN_MSS_TENS_7_EXT*/
#define LP_NN_MSS_TENS_7_EXT_OFFSET                                                 0x10134
#define LP_NN_MSS_TENS_7_EXT_SIZE                                                   32
#define LP_NN_MSS_TENS_7_EXT_RESET                                                  0x0

/* Fields for register NN_MSS_TENS_7_EXT */

/* Field EXT_X_SIZE definitions */
#define LP_NN_MSS_TENS_7_EXT__EXT_X_SIZE_POS                                        0
#define LP_NN_MSS_TENS_7_EXT__EXT_X_SIZE_WIDTH                                      14
#define LP_NN_MSS_TENS_7_EXT__EXT_X_SIZE_MASK                                       (0x3fff << LP_NN_MSS_TENS_7_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_7_EXT__EXT_X_SIZE_SET(x)                                     (((x) & 0x3fff ) << LP_NN_MSS_TENS_7_EXT__EXT_X_SIZE_POS)
#define LP_NN_MSS_TENS_7_EXT__EXT_X_SIZE_CLEAR                                      (~LP_NN_MSS_TENS_7_EXT__EXT_X_SIZE_MASK)
#define LP_NN_MSS_TENS_7_EXT__EXT_X_SIZE_RESET                                      0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENS_7_EXT__RESERVED_POS                                          14
#define LP_NN_MSS_TENS_7_EXT__RESERVED_WIDTH                                        2
#define LP_NN_MSS_TENS_7_EXT__RESERVED_MASK                                         (0x3 << LP_NN_MSS_TENS_7_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_7_EXT__RESERVED_SET(x)                                       (((x) & 0x3 ) << LP_NN_MSS_TENS_7_EXT__RESERVED_POS)
#define LP_NN_MSS_TENS_7_EXT__RESERVED_CLEAR                                        (~LP_NN_MSS_TENS_7_EXT__RESERVED_MASK)
#define LP_NN_MSS_TENS_7_EXT__RESERVED_RESET                                        0x0

/* Field EXT_EQ_SUBT definitions */
#define LP_NN_MSS_TENS_7_EXT__EXT_EQ_SUBT_POS                                       16
#define LP_NN_MSS_TENS_7_EXT__EXT_EQ_SUBT_WIDTH                                     1
#define LP_NN_MSS_TENS_7_EXT__EXT_EQ_SUBT_MASK                                      (0x1 << LP_NN_MSS_TENS_7_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_7_EXT__EXT_EQ_SUBT_SET(x)                                    (((x) & 0x1 ) << LP_NN_MSS_TENS_7_EXT__EXT_EQ_SUBT_POS)
#define LP_NN_MSS_TENS_7_EXT__EXT_EQ_SUBT_CLEAR                                     (~LP_NN_MSS_TENS_7_EXT__EXT_EQ_SUBT_MASK)
#define LP_NN_MSS_TENS_7_EXT__EXT_EQ_SUBT_RESET                                     0x0


/* Register NN_MSS_TENS_7_EXT_PLANE_SIZE*/
#define LP_NN_MSS_TENS_7_EXT_PLANE_SIZE_OFFSET                                      0x10138
#define LP_NN_MSS_TENS_7_EXT_PLANE_SIZE_SIZE                                        32
#define LP_NN_MSS_TENS_7_EXT_PLANE_SIZE_RESET                                       0x0

/* Fields for register NN_MSS_TENS_7_EXT_PLANE_SIZE */

/* Field EXT_PLANE_SIZE definitions */
#define LP_NN_MSS_TENS_7_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS                         0
#define LP_NN_MSS_TENS_7_EXT_PLANE_SIZE__EXT_PLANE_SIZE_WIDTH                       24
#define LP_NN_MSS_TENS_7_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK                        (0xffffff << LP_NN_MSS_TENS_7_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_7_EXT_PLANE_SIZE__EXT_PLANE_SIZE_SET(x)                      (((x) & 0xffffff ) << LP_NN_MSS_TENS_7_EXT_PLANE_SIZE__EXT_PLANE_SIZE_POS)
#define LP_NN_MSS_TENS_7_EXT_PLANE_SIZE__EXT_PLANE_SIZE_CLEAR                       (~LP_NN_MSS_TENS_7_EXT_PLANE_SIZE__EXT_PLANE_SIZE_MASK)
#define LP_NN_MSS_TENS_7_EXT_PLANE_SIZE__EXT_PLANE_SIZE_RESET                       0x0


/* Register NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS*/
#define LP_NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS_OFFSET                               0x1013C
#define LP_NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS_SIZE                                 32
#define LP_NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS_RESET                                0x0

/* Fields for register NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS */

/* Field SUBT_EXT_BASE_ADDRESS definitions */
#define LP_NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS           0
#define LP_NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_WIDTH         32
#define LP_NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK          (0xffffffff << LP_NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_SET(x)        (((x) & 0xffffffff ) << LP_NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_POS)
#define LP_NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_CLEAR         (~LP_NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_MASK)
#define LP_NN_MSS_TENS_7_SUBT_EXT_BASE_ADDRESS__SUBT_EXT_BASE_ADDRESS_RESET         0x0


/* Register NN_MSS_PRID_LX7*/
#define LP_NN_MSS_PRID_LX7_OFFSET                                                   0x1F000
#define LP_NN_MSS_PRID_LX7_SIZE                                                     32
#define LP_NN_MSS_PRID_LX7_RESET                                                    0xcafe

/* Fields for register NN_MSS_PRID_LX7 */

/* Field PRID_LX7 definitions */
#define LP_NN_MSS_PRID_LX7__PRID_LX7_POS                                            0
#define LP_NN_MSS_PRID_LX7__PRID_LX7_WIDTH                                          16
#define LP_NN_MSS_PRID_LX7__PRID_LX7_MASK                                           (0xffff << LP_NN_MSS_PRID_LX7__PRID_LX7_POS)
#define LP_NN_MSS_PRID_LX7__PRID_LX7_SET(x)                                         (((x) & 0xffff ) << LP_NN_MSS_PRID_LX7__PRID_LX7_POS)
#define LP_NN_MSS_PRID_LX7__PRID_LX7_CLEAR                                          (~LP_NN_MSS_PRID_LX7__PRID_LX7_MASK)
#define LP_NN_MSS_PRID_LX7__PRID_LX7_RESET                                          0xCAFE


/* Register NN_MSS_ALTRESETVEC_LX7*/
#define LP_NN_MSS_ALTRESETVEC_LX7_OFFSET                                            0x1F004
#define LP_NN_MSS_ALTRESETVEC_LX7_SIZE                                              32
#define LP_NN_MSS_ALTRESETVEC_LX7_RESET                                             0x0

/* Fields for register NN_MSS_ALTRESETVEC_LX7 */

/* Field ALTRESETVEC_LX7 definitions */
#define LP_NN_MSS_ALTRESETVEC_LX7__ALTRESETVEC_LX7_POS                              0
#define LP_NN_MSS_ALTRESETVEC_LX7__ALTRESETVEC_LX7_WIDTH                            32
#define LP_NN_MSS_ALTRESETVEC_LX7__ALTRESETVEC_LX7_MASK                             (0xffffffff << LP_NN_MSS_ALTRESETVEC_LX7__ALTRESETVEC_LX7_POS)
#define LP_NN_MSS_ALTRESETVEC_LX7__ALTRESETVEC_LX7_SET(x)                           (((x) & 0xffffffff ) << LP_NN_MSS_ALTRESETVEC_LX7__ALTRESETVEC_LX7_POS)
#define LP_NN_MSS_ALTRESETVEC_LX7__ALTRESETVEC_LX7_CLEAR                            (~LP_NN_MSS_ALTRESETVEC_LX7__ALTRESETVEC_LX7_MASK)
#define LP_NN_MSS_ALTRESETVEC_LX7__ALTRESETVEC_LX7_RESET                            0x0


/* Register NN_MSS_STATVECTORSEL_LX7*/
#define LP_NN_MSS_STATVECTORSEL_LX7_OFFSET                                          0x1F008
#define LP_NN_MSS_STATVECTORSEL_LX7_SIZE                                            32
#define LP_NN_MSS_STATVECTORSEL_LX7_RESET                                           0x0

/* Fields for register NN_MSS_STATVECTORSEL_LX7 */

/* Field STATVECTORSEL_LX7 definitions */
#define LP_NN_MSS_STATVECTORSEL_LX7__STATVECTORSEL_LX7_POS                          0
#define LP_NN_MSS_STATVECTORSEL_LX7__STATVECTORSEL_LX7_WIDTH                        1
#define LP_NN_MSS_STATVECTORSEL_LX7__STATVECTORSEL_LX7_MASK                         (0x1 << LP_NN_MSS_STATVECTORSEL_LX7__STATVECTORSEL_LX7_POS)
#define LP_NN_MSS_STATVECTORSEL_LX7__STATVECTORSEL_LX7_SET(x)                       (((x) & 0x1 ) << LP_NN_MSS_STATVECTORSEL_LX7__STATVECTORSEL_LX7_POS)
#define LP_NN_MSS_STATVECTORSEL_LX7__STATVECTORSEL_LX7_CLEAR                        (~LP_NN_MSS_STATVECTORSEL_LX7__STATVECTORSEL_LX7_MASK)
#define LP_NN_MSS_STATVECTORSEL_LX7__STATVECTORSEL_LX7_RESET                        0x0


/* Register NN_MSS_LX7_DEBUG*/
#define LP_NN_MSS_LX7_DEBUG_OFFSET                                                  0x1F00C
#define LP_NN_MSS_LX7_DEBUG_SIZE                                                    32
#define LP_NN_MSS_LX7_DEBUG_RESET                                                   0x0

/* Fields for register NN_MSS_LX7_DEBUG */

/* Field BREAKIN_LX7 definitions */
#define LP_NN_MSS_LX7_DEBUG__BREAKIN_LX7_POS                                        0
#define LP_NN_MSS_LX7_DEBUG__BREAKIN_LX7_WIDTH                                      1
#define LP_NN_MSS_LX7_DEBUG__BREAKIN_LX7_MASK                                       (0x1 << LP_NN_MSS_LX7_DEBUG__BREAKIN_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG__BREAKIN_LX7_SET(x)                                     (((x) & 0x1 ) << LP_NN_MSS_LX7_DEBUG__BREAKIN_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG__BREAKIN_LX7_CLEAR                                      (~LP_NN_MSS_LX7_DEBUG__BREAKIN_LX7_MASK)
#define LP_NN_MSS_LX7_DEBUG__BREAKIN_LX7_RESET                                      0x0

/* Field BREAKOUTACK_LX7 definitions */
#define LP_NN_MSS_LX7_DEBUG__BREAKOUTACK_LX7_POS                                    1
#define LP_NN_MSS_LX7_DEBUG__BREAKOUTACK_LX7_WIDTH                                  1
#define LP_NN_MSS_LX7_DEBUG__BREAKOUTACK_LX7_MASK                                   (0x1 << LP_NN_MSS_LX7_DEBUG__BREAKOUTACK_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG__BREAKOUTACK_LX7_SET(x)                                 (((x) & 0x1 ) << LP_NN_MSS_LX7_DEBUG__BREAKOUTACK_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG__BREAKOUTACK_LX7_CLEAR                                  (~LP_NN_MSS_LX7_DEBUG__BREAKOUTACK_LX7_MASK)
#define LP_NN_MSS_LX7_DEBUG__BREAKOUTACK_LX7_RESET                                  0x0

/* Field RUNSTALL_LX7 definitions */
#define LP_NN_MSS_LX7_DEBUG__RUNSTALL_LX7_POS                                       2
#define LP_NN_MSS_LX7_DEBUG__RUNSTALL_LX7_WIDTH                                     1
#define LP_NN_MSS_LX7_DEBUG__RUNSTALL_LX7_MASK                                      (0x1 << LP_NN_MSS_LX7_DEBUG__RUNSTALL_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG__RUNSTALL_LX7_SET(x)                                    (((x) & 0x1 ) << LP_NN_MSS_LX7_DEBUG__RUNSTALL_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG__RUNSTALL_LX7_CLEAR                                     (~LP_NN_MSS_LX7_DEBUG__RUNSTALL_LX7_MASK)
#define LP_NN_MSS_LX7_DEBUG__RUNSTALL_LX7_RESET                                     0x0

/* Field DRAM0BUSYB0_LX7 definitions */
#define LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB0_LX7_POS                                    3
#define LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB0_LX7_WIDTH                                  1
#define LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB0_LX7_MASK                                   (0x1 << LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB0_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB0_LX7_SET(x)                                 (((x) & 0x1 ) << LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB0_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB0_LX7_CLEAR                                  (~LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB0_LX7_MASK)
#define LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB0_LX7_RESET                                  0x0

/* Field DRAM0BUSYB1_LX7 definitions */
#define LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB1_LX7_POS                                    4
#define LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB1_LX7_WIDTH                                  1
#define LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB1_LX7_MASK                                   (0x1 << LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB1_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB1_LX7_SET(x)                                 (((x) & 0x1 ) << LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB1_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB1_LX7_CLEAR                                  (~LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB1_LX7_MASK)
#define LP_NN_MSS_LX7_DEBUG__DRAM0BUSYB1_LX7_RESET                                  0x0

/* Field OCDHALTONRESET_LX7 definitions */
#define LP_NN_MSS_LX7_DEBUG__OCDHALTONRESET_LX7_POS                                 5
#define LP_NN_MSS_LX7_DEBUG__OCDHALTONRESET_LX7_WIDTH                               1
#define LP_NN_MSS_LX7_DEBUG__OCDHALTONRESET_LX7_MASK                                (0x1 << LP_NN_MSS_LX7_DEBUG__OCDHALTONRESET_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG__OCDHALTONRESET_LX7_SET(x)                              (((x) & 0x1 ) << LP_NN_MSS_LX7_DEBUG__OCDHALTONRESET_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG__OCDHALTONRESET_LX7_CLEAR                               (~LP_NN_MSS_LX7_DEBUG__OCDHALTONRESET_LX7_MASK)
#define LP_NN_MSS_LX7_DEBUG__OCDHALTONRESET_LX7_RESET                               0x0


/* Register NN_MSS_FPGA_REV*/
#define LP_NN_MSS_FPGA_REV_OFFSET                                                   0x1F010
#define LP_NN_MSS_FPGA_REV_SIZE                                                     32
#define LP_NN_MSS_FPGA_REV_RESET                                                    0x0

/* Fields for register NN_MSS_FPGA_REV */

/* Field FPGA_REV definitions */
#define LP_NN_MSS_FPGA_REV__FPGA_REV_POS                                            0
#define LP_NN_MSS_FPGA_REV__FPGA_REV_WIDTH                                          32
#define LP_NN_MSS_FPGA_REV__FPGA_REV_MASK                                           (0xffffffff << LP_NN_MSS_FPGA_REV__FPGA_REV_POS)
#define LP_NN_MSS_FPGA_REV__FPGA_REV_SET(x)                                         (((x) & 0xffffffff ) << LP_NN_MSS_FPGA_REV__FPGA_REV_POS)
#define LP_NN_MSS_FPGA_REV__FPGA_REV_CLEAR                                          (~LP_NN_MSS_FPGA_REV__FPGA_REV_MASK)
#define LP_NN_MSS_FPGA_REV__FPGA_REV_RESET                                          0x0


/* Register NN_MSS_FPGA_FORCE_EN*/
#define LP_NN_MSS_FPGA_FORCE_EN_OFFSET                                              0x1F014
#define LP_NN_MSS_FPGA_FORCE_EN_SIZE                                                32
#define LP_NN_MSS_FPGA_FORCE_EN_RESET                                               0x0

/* Fields for register NN_MSS_FPGA_FORCE_EN */

/* Field FPGA_FORCE_EN definitions */
#define LP_NN_MSS_FPGA_FORCE_EN__FPGA_FORCE_EN_POS                                  0
#define LP_NN_MSS_FPGA_FORCE_EN__FPGA_FORCE_EN_WIDTH                                32
#define LP_NN_MSS_FPGA_FORCE_EN__FPGA_FORCE_EN_MASK                                 (0xffffffff << LP_NN_MSS_FPGA_FORCE_EN__FPGA_FORCE_EN_POS)
#define LP_NN_MSS_FPGA_FORCE_EN__FPGA_FORCE_EN_SET(x)                               (((x) & 0xffffffff ) << LP_NN_MSS_FPGA_FORCE_EN__FPGA_FORCE_EN_POS)
#define LP_NN_MSS_FPGA_FORCE_EN__FPGA_FORCE_EN_CLEAR                                (~LP_NN_MSS_FPGA_FORCE_EN__FPGA_FORCE_EN_MASK)
#define LP_NN_MSS_FPGA_FORCE_EN__FPGA_FORCE_EN_RESET                                0x0


/* Register NN_MSS_FPGA_FORCE_VAL*/
#define LP_NN_MSS_FPGA_FORCE_VAL_OFFSET                                             0x1F018
#define LP_NN_MSS_FPGA_FORCE_VAL_SIZE                                               32
#define LP_NN_MSS_FPGA_FORCE_VAL_RESET                                              0x0

/* Fields for register NN_MSS_FPGA_FORCE_VAL */

/* Field FPGA_FORCE_VAL definitions */
#define LP_NN_MSS_FPGA_FORCE_VAL__FPGA_FORCE_VAL_POS                                0
#define LP_NN_MSS_FPGA_FORCE_VAL__FPGA_FORCE_VAL_WIDTH                              32
#define LP_NN_MSS_FPGA_FORCE_VAL__FPGA_FORCE_VAL_MASK                               (0xffffffff << LP_NN_MSS_FPGA_FORCE_VAL__FPGA_FORCE_VAL_POS)
#define LP_NN_MSS_FPGA_FORCE_VAL__FPGA_FORCE_VAL_SET(x)                             (((x) & 0xffffffff ) << LP_NN_MSS_FPGA_FORCE_VAL__FPGA_FORCE_VAL_POS)
#define LP_NN_MSS_FPGA_FORCE_VAL__FPGA_FORCE_VAL_CLEAR                              (~LP_NN_MSS_FPGA_FORCE_VAL__FPGA_FORCE_VAL_MASK)
#define LP_NN_MSS_FPGA_FORCE_VAL__FPGA_FORCE_VAL_RESET                              0x0


/* Register NN_MSS_LX7_DEBUG_STATUS*/
#define LP_NN_MSS_LX7_DEBUG_STATUS_OFFSET                                           0x1F01C
#define LP_NN_MSS_LX7_DEBUG_STATUS_SIZE                                             32
#define LP_NN_MSS_LX7_DEBUG_STATUS_RESET                                            0x0

/* Fields for register NN_MSS_LX7_DEBUG_STATUS */

/* Field XOCDMODE_LX7 definitions */
#define LP_NN_MSS_LX7_DEBUG_STATUS__XOCDMODE_LX7_POS                                0
#define LP_NN_MSS_LX7_DEBUG_STATUS__XOCDMODE_LX7_WIDTH                              1
#define LP_NN_MSS_LX7_DEBUG_STATUS__XOCDMODE_LX7_MASK                               (0x1 << LP_NN_MSS_LX7_DEBUG_STATUS__XOCDMODE_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG_STATUS__XOCDMODE_LX7_SET(x)                             (((x) & 0x1 ) << LP_NN_MSS_LX7_DEBUG_STATUS__XOCDMODE_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG_STATUS__XOCDMODE_LX7_CLEAR                              (~LP_NN_MSS_LX7_DEBUG_STATUS__XOCDMODE_LX7_MASK)
#define LP_NN_MSS_LX7_DEBUG_STATUS__XOCDMODE_LX7_RESET                              0x0

/* Field BREAKINACK_LX7 definitions */
#define LP_NN_MSS_LX7_DEBUG_STATUS__BREAKINACK_LX7_POS                              1
#define LP_NN_MSS_LX7_DEBUG_STATUS__BREAKINACK_LX7_WIDTH                            1
#define LP_NN_MSS_LX7_DEBUG_STATUS__BREAKINACK_LX7_MASK                             (0x1 << LP_NN_MSS_LX7_DEBUG_STATUS__BREAKINACK_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG_STATUS__BREAKINACK_LX7_SET(x)                           (((x) & 0x1 ) << LP_NN_MSS_LX7_DEBUG_STATUS__BREAKINACK_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG_STATUS__BREAKINACK_LX7_CLEAR                            (~LP_NN_MSS_LX7_DEBUG_STATUS__BREAKINACK_LX7_MASK)
#define LP_NN_MSS_LX7_DEBUG_STATUS__BREAKINACK_LX7_RESET                            0x0

/* Field BREAKOUT_LX7 definitions */
#define LP_NN_MSS_LX7_DEBUG_STATUS__BREAKOUT_LX7_POS                                2
#define LP_NN_MSS_LX7_DEBUG_STATUS__BREAKOUT_LX7_WIDTH                              1
#define LP_NN_MSS_LX7_DEBUG_STATUS__BREAKOUT_LX7_MASK                               (0x1 << LP_NN_MSS_LX7_DEBUG_STATUS__BREAKOUT_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG_STATUS__BREAKOUT_LX7_SET(x)                             (((x) & 0x1 ) << LP_NN_MSS_LX7_DEBUG_STATUS__BREAKOUT_LX7_POS)
#define LP_NN_MSS_LX7_DEBUG_STATUS__BREAKOUT_LX7_CLEAR                              (~LP_NN_MSS_LX7_DEBUG_STATUS__BREAKOUT_LX7_MASK)
#define LP_NN_MSS_LX7_DEBUG_STATUS__BREAKOUT_LX7_RESET                              0x0


/* Register NN_MSS_PREFETCH_NEXT_CMD*/
#define LP_NN_MSS_PREFETCH_NEXT_CMD_OFFSET                                          0x20000
#define LP_NN_MSS_PREFETCH_NEXT_CMD_SIZE                                            32
#define LP_NN_MSS_PREFETCH_NEXT_CMD_RESET                                           0x0

/* Fields for register NN_MSS_PREFETCH_NEXT_CMD */

/* Field PREFETCH_NEXT_CMD definitions */
#define LP_NN_MSS_PREFETCH_NEXT_CMD__PREFETCH_NEXT_CMD_POS                          0
#define LP_NN_MSS_PREFETCH_NEXT_CMD__PREFETCH_NEXT_CMD_WIDTH                        26
#define LP_NN_MSS_PREFETCH_NEXT_CMD__PREFETCH_NEXT_CMD_MASK                         (0x3ffffff << LP_NN_MSS_PREFETCH_NEXT_CMD__PREFETCH_NEXT_CMD_POS)
#define LP_NN_MSS_PREFETCH_NEXT_CMD__PREFETCH_NEXT_CMD_SET(x)                       (((x) & 0x3ffffff ) << LP_NN_MSS_PREFETCH_NEXT_CMD__PREFETCH_NEXT_CMD_POS)
#define LP_NN_MSS_PREFETCH_NEXT_CMD__PREFETCH_NEXT_CMD_CLEAR                        (~LP_NN_MSS_PREFETCH_NEXT_CMD__PREFETCH_NEXT_CMD_MASK)
#define LP_NN_MSS_PREFETCH_NEXT_CMD__PREFETCH_NEXT_CMD_RESET                        0x0


/* Register NN_MSS_ENG_NEXT_CMD*/
#define LP_NN_MSS_ENG_NEXT_CMD_OFFSET                                               0x20004
#define LP_NN_MSS_ENG_NEXT_CMD_SIZE                                                 32
#define LP_NN_MSS_ENG_NEXT_CMD_RESET                                                0x0

/* Fields for register NN_MSS_ENG_NEXT_CMD */

/* Field ENG_NEXT_CMD definitions */
#define LP_NN_MSS_ENG_NEXT_CMD__ENG_NEXT_CMD_POS                                    0
#define LP_NN_MSS_ENG_NEXT_CMD__ENG_NEXT_CMD_WIDTH                                  26
#define LP_NN_MSS_ENG_NEXT_CMD__ENG_NEXT_CMD_MASK                                   (0x3ffffff << LP_NN_MSS_ENG_NEXT_CMD__ENG_NEXT_CMD_POS)
#define LP_NN_MSS_ENG_NEXT_CMD__ENG_NEXT_CMD_SET(x)                                 (((x) & 0x3ffffff ) << LP_NN_MSS_ENG_NEXT_CMD__ENG_NEXT_CMD_POS)
#define LP_NN_MSS_ENG_NEXT_CMD__ENG_NEXT_CMD_CLEAR                                  (~LP_NN_MSS_ENG_NEXT_CMD__ENG_NEXT_CMD_MASK)
#define LP_NN_MSS_ENG_NEXT_CMD__ENG_NEXT_CMD_RESET                                  0x0


/* Register NN_MSS_TENS_INVALIDATE_STAT*/
#define LP_NN_MSS_TENS_INVALIDATE_STAT_OFFSET                                       0x20008
#define LP_NN_MSS_TENS_INVALIDATE_STAT_SIZE                                         32
#define LP_NN_MSS_TENS_INVALIDATE_STAT_RESET                                        0x0

/* Fields for register NN_MSS_TENS_INVALIDATE_STAT */

/* Field TENS_INVALIDATE_STATUS definitions */
#define LP_NN_MSS_TENS_INVALIDATE_STAT__TENS_INVALIDATE_STATUS_POS                  0
#define LP_NN_MSS_TENS_INVALIDATE_STAT__TENS_INVALIDATE_STATUS_WIDTH                8
#define LP_NN_MSS_TENS_INVALIDATE_STAT__TENS_INVALIDATE_STATUS_MASK                 (0xff << LP_NN_MSS_TENS_INVALIDATE_STAT__TENS_INVALIDATE_STATUS_POS)
#define LP_NN_MSS_TENS_INVALIDATE_STAT__TENS_INVALIDATE_STATUS_SET(x)               (((x) & 0xff ) << LP_NN_MSS_TENS_INVALIDATE_STAT__TENS_INVALIDATE_STATUS_POS)
#define LP_NN_MSS_TENS_INVALIDATE_STAT__TENS_INVALIDATE_STATUS_CLEAR                (~LP_NN_MSS_TENS_INVALIDATE_STAT__TENS_INVALIDATE_STATUS_MASK)
#define LP_NN_MSS_TENS_INVALIDATE_STAT__TENS_INVALIDATE_STATUS_RESET                0x0


/* Register NN_MSS_TQ_POINTERS*/
#define LP_NN_MSS_TQ_POINTERS_OFFSET                                                0x2000C
#define LP_NN_MSS_TQ_POINTERS_SIZE                                                  32
#define LP_NN_MSS_TQ_POINTERS_RESET                                                 0x0

/* Fields for register NN_MSS_TQ_POINTERS */

/* Field TSKQ_WPTR definitions */
#define LP_NN_MSS_TQ_POINTERS__TSKQ_WPTR_POS                                        0
#define LP_NN_MSS_TQ_POINTERS__TSKQ_WPTR_WIDTH                                      7
#define LP_NN_MSS_TQ_POINTERS__TSKQ_WPTR_MASK                                       (0x7f << LP_NN_MSS_TQ_POINTERS__TSKQ_WPTR_POS)
#define LP_NN_MSS_TQ_POINTERS__TSKQ_WPTR_SET(x)                                     (((x) & 0x7f ) << LP_NN_MSS_TQ_POINTERS__TSKQ_WPTR_POS)
#define LP_NN_MSS_TQ_POINTERS__TSKQ_WPTR_CLEAR                                      (~LP_NN_MSS_TQ_POINTERS__TSKQ_WPTR_MASK)
#define LP_NN_MSS_TQ_POINTERS__TSKQ_WPTR_RESET                                      0x0

/* Field RESERVED1 definitions */
#define LP_NN_MSS_TQ_POINTERS__RESERVED1_POS                                        7
#define LP_NN_MSS_TQ_POINTERS__RESERVED1_WIDTH                                      3
#define LP_NN_MSS_TQ_POINTERS__RESERVED1_MASK                                       (0x7 << LP_NN_MSS_TQ_POINTERS__RESERVED1_POS)
#define LP_NN_MSS_TQ_POINTERS__RESERVED1_SET(x)                                     (((x) & 0x7 ) << LP_NN_MSS_TQ_POINTERS__RESERVED1_POS)
#define LP_NN_MSS_TQ_POINTERS__RESERVED1_CLEAR                                      (~LP_NN_MSS_TQ_POINTERS__RESERVED1_MASK)
#define LP_NN_MSS_TQ_POINTERS__RESERVED1_RESET                                      0x0

/* Field TSKQ_ENG_RPTR definitions */
#define LP_NN_MSS_TQ_POINTERS__TSKQ_ENG_RPTR_POS                                    10
#define LP_NN_MSS_TQ_POINTERS__TSKQ_ENG_RPTR_WIDTH                                  7
#define LP_NN_MSS_TQ_POINTERS__TSKQ_ENG_RPTR_MASK                                   (0x7f << LP_NN_MSS_TQ_POINTERS__TSKQ_ENG_RPTR_POS)
#define LP_NN_MSS_TQ_POINTERS__TSKQ_ENG_RPTR_SET(x)                                 (((x) & 0x7f ) << LP_NN_MSS_TQ_POINTERS__TSKQ_ENG_RPTR_POS)
#define LP_NN_MSS_TQ_POINTERS__TSKQ_ENG_RPTR_CLEAR                                  (~LP_NN_MSS_TQ_POINTERS__TSKQ_ENG_RPTR_MASK)
#define LP_NN_MSS_TQ_POINTERS__TSKQ_ENG_RPTR_RESET                                  0x0

/* Field RESERVED2 definitions */
#define LP_NN_MSS_TQ_POINTERS__RESERVED2_POS                                        17
#define LP_NN_MSS_TQ_POINTERS__RESERVED2_WIDTH                                      3
#define LP_NN_MSS_TQ_POINTERS__RESERVED2_MASK                                       (0x7 << LP_NN_MSS_TQ_POINTERS__RESERVED2_POS)
#define LP_NN_MSS_TQ_POINTERS__RESERVED2_SET(x)                                     (((x) & 0x7 ) << LP_NN_MSS_TQ_POINTERS__RESERVED2_POS)
#define LP_NN_MSS_TQ_POINTERS__RESERVED2_CLEAR                                      (~LP_NN_MSS_TQ_POINTERS__RESERVED2_MASK)
#define LP_NN_MSS_TQ_POINTERS__RESERVED2_RESET                                      0x0

/* Field TSKQ_PREF_RPTR definitions */
#define LP_NN_MSS_TQ_POINTERS__TSKQ_PREF_RPTR_POS                                   20
#define LP_NN_MSS_TQ_POINTERS__TSKQ_PREF_RPTR_WIDTH                                 7
#define LP_NN_MSS_TQ_POINTERS__TSKQ_PREF_RPTR_MASK                                  (0x7f << LP_NN_MSS_TQ_POINTERS__TSKQ_PREF_RPTR_POS)
#define LP_NN_MSS_TQ_POINTERS__TSKQ_PREF_RPTR_SET(x)                                (((x) & 0x7f ) << LP_NN_MSS_TQ_POINTERS__TSKQ_PREF_RPTR_POS)
#define LP_NN_MSS_TQ_POINTERS__TSKQ_PREF_RPTR_CLEAR                                 (~LP_NN_MSS_TQ_POINTERS__TSKQ_PREF_RPTR_MASK)
#define LP_NN_MSS_TQ_POINTERS__TSKQ_PREF_RPTR_RESET                                 0x0


/* Register NN_MSS_TAGA_ACCESS_INDEX*/
#define LP_NN_MSS_TAGA_ACCESS_INDEX_OFFSET                                          0x20010
#define LP_NN_MSS_TAGA_ACCESS_INDEX_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_INDEX_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_INDEX */

/* Field TAGA_ACCESS_INDEX definitions */
#define LP_NN_MSS_TAGA_ACCESS_INDEX__TAGA_ACCESS_INDEX_POS                          0
#define LP_NN_MSS_TAGA_ACCESS_INDEX__TAGA_ACCESS_INDEX_WIDTH                        22
#define LP_NN_MSS_TAGA_ACCESS_INDEX__TAGA_ACCESS_INDEX_MASK                         (0x3fffff << LP_NN_MSS_TAGA_ACCESS_INDEX__TAGA_ACCESS_INDEX_POS)
#define LP_NN_MSS_TAGA_ACCESS_INDEX__TAGA_ACCESS_INDEX_SET(x)                       (((x) & 0x3fffff ) << LP_NN_MSS_TAGA_ACCESS_INDEX__TAGA_ACCESS_INDEX_POS)
#define LP_NN_MSS_TAGA_ACCESS_INDEX__TAGA_ACCESS_INDEX_CLEAR                        (~LP_NN_MSS_TAGA_ACCESS_INDEX__TAGA_ACCESS_INDEX_MASK)
#define LP_NN_MSS_TAGA_ACCESS_INDEX__TAGA_ACCESS_INDEX_RESET                        0x0


/* Register NN_MSS_TAGA_ACCESS_PREV*/
#define LP_NN_MSS_TAGA_ACCESS_PREV_OFFSET                                           0x20014
#define LP_NN_MSS_TAGA_ACCESS_PREV_SIZE                                             32
#define LP_NN_MSS_TAGA_ACCESS_PREV_RESET                                            0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV */

/* Field ACCESS_PREV_0I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV__ACCESS_PREV_0I_POS                              0
#define LP_NN_MSS_TAGA_ACCESS_PREV__ACCESS_PREV_0I_WIDTH                            32
#define LP_NN_MSS_TAGA_ACCESS_PREV__ACCESS_PREV_0I_MASK                             (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV__ACCESS_PREV_0I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV__ACCESS_PREV_0I_SET(x)                           (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV__ACCESS_PREV_0I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV__ACCESS_PREV_0I_CLEAR                            (~LP_NN_MSS_TAGA_ACCESS_PREV__ACCESS_PREV_0I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV__ACCESS_PREV_0I_RESET                            0x0


/* Register NN_MSS_TAGA_ACCESS_PREV1*/
#define LP_NN_MSS_TAGA_ACCESS_PREV1_OFFSET                                          0x20018
#define LP_NN_MSS_TAGA_ACCESS_PREV1_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_PREV1_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV1 */

/* Field ACCESS_PREV_1I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV1__ACCESS_PREV_1I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_PREV1__ACCESS_PREV_1I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV1__ACCESS_PREV_1I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV1__ACCESS_PREV_1I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV1__ACCESS_PREV_1I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV1__ACCESS_PREV_1I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV1__ACCESS_PREV_1I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_PREV1__ACCESS_PREV_1I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV1__ACCESS_PREV_1I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_PREV2*/
#define LP_NN_MSS_TAGA_ACCESS_PREV2_OFFSET                                          0x2001C
#define LP_NN_MSS_TAGA_ACCESS_PREV2_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_PREV2_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV2 */

/* Field ACCESS_PREV_2I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV2__ACCESS_PREV_2I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_PREV2__ACCESS_PREV_2I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV2__ACCESS_PREV_2I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV2__ACCESS_PREV_2I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV2__ACCESS_PREV_2I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV2__ACCESS_PREV_2I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV2__ACCESS_PREV_2I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_PREV2__ACCESS_PREV_2I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV2__ACCESS_PREV_2I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_PREV3*/
#define LP_NN_MSS_TAGA_ACCESS_PREV3_OFFSET                                          0x20020
#define LP_NN_MSS_TAGA_ACCESS_PREV3_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_PREV3_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV3 */

/* Field ACCESS_PREV_3I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV3__ACCESS_PREV_3I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_PREV3__ACCESS_PREV_3I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV3__ACCESS_PREV_3I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV3__ACCESS_PREV_3I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV3__ACCESS_PREV_3I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV3__ACCESS_PREV_3I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV3__ACCESS_PREV_3I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_PREV3__ACCESS_PREV_3I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV3__ACCESS_PREV_3I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_PREV4*/
#define LP_NN_MSS_TAGA_ACCESS_PREV4_OFFSET                                          0x20024
#define LP_NN_MSS_TAGA_ACCESS_PREV4_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_PREV4_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV4 */

/* Field ACCESS_PREV_4I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV4__ACCESS_PREV_4I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_PREV4__ACCESS_PREV_4I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV4__ACCESS_PREV_4I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV4__ACCESS_PREV_4I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV4__ACCESS_PREV_4I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV4__ACCESS_PREV_4I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV4__ACCESS_PREV_4I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_PREV4__ACCESS_PREV_4I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV4__ACCESS_PREV_4I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_PREV5*/
#define LP_NN_MSS_TAGA_ACCESS_PREV5_OFFSET                                          0x20028
#define LP_NN_MSS_TAGA_ACCESS_PREV5_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_PREV5_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV5 */

/* Field ACCESS_PREV_5I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV5__ACCESS_PREV_5I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_PREV5__ACCESS_PREV_5I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV5__ACCESS_PREV_5I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV5__ACCESS_PREV_5I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV5__ACCESS_PREV_5I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV5__ACCESS_PREV_5I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV5__ACCESS_PREV_5I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_PREV5__ACCESS_PREV_5I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV5__ACCESS_PREV_5I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_PREV6*/
#define LP_NN_MSS_TAGA_ACCESS_PREV6_OFFSET                                          0x2002C
#define LP_NN_MSS_TAGA_ACCESS_PREV6_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_PREV6_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV6 */

/* Field ACCESS_PREV_6I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV6__ACCESS_PREV_6I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_PREV6__ACCESS_PREV_6I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV6__ACCESS_PREV_6I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV6__ACCESS_PREV_6I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV6__ACCESS_PREV_6I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV6__ACCESS_PREV_6I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV6__ACCESS_PREV_6I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_PREV6__ACCESS_PREV_6I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV6__ACCESS_PREV_6I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_PREV7*/
#define LP_NN_MSS_TAGA_ACCESS_PREV7_OFFSET                                          0x20030
#define LP_NN_MSS_TAGA_ACCESS_PREV7_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_PREV7_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV7 */

/* Field ACCESS_PREV_7I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV7__ACCESS_PREV_7I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_PREV7__ACCESS_PREV_7I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV7__ACCESS_PREV_7I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV7__ACCESS_PREV_7I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV7__ACCESS_PREV_7I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV7__ACCESS_PREV_7I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV7__ACCESS_PREV_7I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_PREV7__ACCESS_PREV_7I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV7__ACCESS_PREV_7I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_PREV8*/
#define LP_NN_MSS_TAGA_ACCESS_PREV8_OFFSET                                          0x20034
#define LP_NN_MSS_TAGA_ACCESS_PREV8_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_PREV8_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV8 */

/* Field ACCESS_PREV_8I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV8__ACCESS_PREV_8I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_PREV8__ACCESS_PREV_8I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV8__ACCESS_PREV_8I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV8__ACCESS_PREV_8I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV8__ACCESS_PREV_8I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV8__ACCESS_PREV_8I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV8__ACCESS_PREV_8I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_PREV8__ACCESS_PREV_8I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV8__ACCESS_PREV_8I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_PREV9*/
#define LP_NN_MSS_TAGA_ACCESS_PREV9_OFFSET                                          0x20038
#define LP_NN_MSS_TAGA_ACCESS_PREV9_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_PREV9_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV9 */

/* Field ACCESS_PREV_9I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV9__ACCESS_PREV_9I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_PREV9__ACCESS_PREV_9I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV9__ACCESS_PREV_9I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV9__ACCESS_PREV_9I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV9__ACCESS_PREV_9I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV9__ACCESS_PREV_9I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV9__ACCESS_PREV_9I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_PREV9__ACCESS_PREV_9I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV9__ACCESS_PREV_9I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_PREV10*/
#define LP_NN_MSS_TAGA_ACCESS_PREV10_OFFSET                                         0x2003C
#define LP_NN_MSS_TAGA_ACCESS_PREV10_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV10_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV10 */

/* Field ACCESS_PREV_10I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV10__ACCESS_PREV_10I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV10__ACCESS_PREV_10I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV10__ACCESS_PREV_10I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV10__ACCESS_PREV_10I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV10__ACCESS_PREV_10I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV10__ACCESS_PREV_10I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV10__ACCESS_PREV_10I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV10__ACCESS_PREV_10I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV10__ACCESS_PREV_10I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV11*/
#define LP_NN_MSS_TAGA_ACCESS_PREV11_OFFSET                                         0x20040
#define LP_NN_MSS_TAGA_ACCESS_PREV11_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV11_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV11 */

/* Field ACCESS_PREV_11I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV11__ACCESS_PREV_11I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV11__ACCESS_PREV_11I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV11__ACCESS_PREV_11I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV11__ACCESS_PREV_11I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV11__ACCESS_PREV_11I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV11__ACCESS_PREV_11I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV11__ACCESS_PREV_11I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV11__ACCESS_PREV_11I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV11__ACCESS_PREV_11I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV12*/
#define LP_NN_MSS_TAGA_ACCESS_PREV12_OFFSET                                         0x20044
#define LP_NN_MSS_TAGA_ACCESS_PREV12_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV12_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV12 */

/* Field ACCESS_PREV_12I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV12__ACCESS_PREV_12I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV12__ACCESS_PREV_12I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV12__ACCESS_PREV_12I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV12__ACCESS_PREV_12I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV12__ACCESS_PREV_12I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV12__ACCESS_PREV_12I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV12__ACCESS_PREV_12I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV12__ACCESS_PREV_12I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV12__ACCESS_PREV_12I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV13*/
#define LP_NN_MSS_TAGA_ACCESS_PREV13_OFFSET                                         0x20048
#define LP_NN_MSS_TAGA_ACCESS_PREV13_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV13_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV13 */

/* Field ACCESS_PREV_13I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV13__ACCESS_PREV_13I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV13__ACCESS_PREV_13I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV13__ACCESS_PREV_13I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV13__ACCESS_PREV_13I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV13__ACCESS_PREV_13I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV13__ACCESS_PREV_13I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV13__ACCESS_PREV_13I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV13__ACCESS_PREV_13I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV13__ACCESS_PREV_13I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV14*/
#define LP_NN_MSS_TAGA_ACCESS_PREV14_OFFSET                                         0x2004C
#define LP_NN_MSS_TAGA_ACCESS_PREV14_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV14_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV14 */

/* Field ACCESS_PREV_14I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV14__ACCESS_PREV_14I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV14__ACCESS_PREV_14I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV14__ACCESS_PREV_14I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV14__ACCESS_PREV_14I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV14__ACCESS_PREV_14I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV14__ACCESS_PREV_14I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV14__ACCESS_PREV_14I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV14__ACCESS_PREV_14I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV14__ACCESS_PREV_14I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV15*/
#define LP_NN_MSS_TAGA_ACCESS_PREV15_OFFSET                                         0x20050
#define LP_NN_MSS_TAGA_ACCESS_PREV15_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV15_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV15 */

/* Field ACCESS_PREV_15I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV15__ACCESS_PREV_15I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV15__ACCESS_PREV_15I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV15__ACCESS_PREV_15I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV15__ACCESS_PREV_15I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV15__ACCESS_PREV_15I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV15__ACCESS_PREV_15I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV15__ACCESS_PREV_15I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV15__ACCESS_PREV_15I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV15__ACCESS_PREV_15I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV16*/
#define LP_NN_MSS_TAGA_ACCESS_PREV16_OFFSET                                         0x20054
#define LP_NN_MSS_TAGA_ACCESS_PREV16_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV16_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV16 */

/* Field ACCESS_PREV_16I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV16__ACCESS_PREV_16I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV16__ACCESS_PREV_16I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV16__ACCESS_PREV_16I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV16__ACCESS_PREV_16I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV16__ACCESS_PREV_16I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV16__ACCESS_PREV_16I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV16__ACCESS_PREV_16I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV16__ACCESS_PREV_16I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV16__ACCESS_PREV_16I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV17*/
#define LP_NN_MSS_TAGA_ACCESS_PREV17_OFFSET                                         0x20058
#define LP_NN_MSS_TAGA_ACCESS_PREV17_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV17_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV17 */

/* Field ACCESS_PREV_17I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV17__ACCESS_PREV_17I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV17__ACCESS_PREV_17I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV17__ACCESS_PREV_17I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV17__ACCESS_PREV_17I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV17__ACCESS_PREV_17I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV17__ACCESS_PREV_17I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV17__ACCESS_PREV_17I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV17__ACCESS_PREV_17I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV17__ACCESS_PREV_17I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV18*/
#define LP_NN_MSS_TAGA_ACCESS_PREV18_OFFSET                                         0x2005C
#define LP_NN_MSS_TAGA_ACCESS_PREV18_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV18_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV18 */

/* Field ACCESS_PREV_18I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV18__ACCESS_PREV_18I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV18__ACCESS_PREV_18I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV18__ACCESS_PREV_18I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV18__ACCESS_PREV_18I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV18__ACCESS_PREV_18I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV18__ACCESS_PREV_18I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV18__ACCESS_PREV_18I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV18__ACCESS_PREV_18I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV18__ACCESS_PREV_18I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV19*/
#define LP_NN_MSS_TAGA_ACCESS_PREV19_OFFSET                                         0x20060
#define LP_NN_MSS_TAGA_ACCESS_PREV19_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV19_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV19 */

/* Field ACCESS_PREV_19I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV19__ACCESS_PREV_19I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV19__ACCESS_PREV_19I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV19__ACCESS_PREV_19I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV19__ACCESS_PREV_19I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV19__ACCESS_PREV_19I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV19__ACCESS_PREV_19I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV19__ACCESS_PREV_19I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV19__ACCESS_PREV_19I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV19__ACCESS_PREV_19I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV20*/
#define LP_NN_MSS_TAGA_ACCESS_PREV20_OFFSET                                         0x20064
#define LP_NN_MSS_TAGA_ACCESS_PREV20_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV20_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV20 */

/* Field ACCESS_PREV_20I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV20__ACCESS_PREV_20I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV20__ACCESS_PREV_20I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV20__ACCESS_PREV_20I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV20__ACCESS_PREV_20I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV20__ACCESS_PREV_20I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV20__ACCESS_PREV_20I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV20__ACCESS_PREV_20I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV20__ACCESS_PREV_20I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV20__ACCESS_PREV_20I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV21*/
#define LP_NN_MSS_TAGA_ACCESS_PREV21_OFFSET                                         0x20068
#define LP_NN_MSS_TAGA_ACCESS_PREV21_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV21_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV21 */

/* Field ACCESS_PREV_21I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV21__ACCESS_PREV_21I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV21__ACCESS_PREV_21I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV21__ACCESS_PREV_21I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV21__ACCESS_PREV_21I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV21__ACCESS_PREV_21I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV21__ACCESS_PREV_21I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV21__ACCESS_PREV_21I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV21__ACCESS_PREV_21I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV21__ACCESS_PREV_21I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV22*/
#define LP_NN_MSS_TAGA_ACCESS_PREV22_OFFSET                                         0x2006C
#define LP_NN_MSS_TAGA_ACCESS_PREV22_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV22_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV22 */

/* Field ACCESS_PREV_22I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV22__ACCESS_PREV_22I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV22__ACCESS_PREV_22I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV22__ACCESS_PREV_22I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV22__ACCESS_PREV_22I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV22__ACCESS_PREV_22I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV22__ACCESS_PREV_22I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV22__ACCESS_PREV_22I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV22__ACCESS_PREV_22I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV22__ACCESS_PREV_22I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV23*/
#define LP_NN_MSS_TAGA_ACCESS_PREV23_OFFSET                                         0x20070
#define LP_NN_MSS_TAGA_ACCESS_PREV23_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV23_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV23 */

/* Field ACCESS_PREV_23I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV23__ACCESS_PREV_23I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV23__ACCESS_PREV_23I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV23__ACCESS_PREV_23I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV23__ACCESS_PREV_23I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV23__ACCESS_PREV_23I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV23__ACCESS_PREV_23I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV23__ACCESS_PREV_23I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV23__ACCESS_PREV_23I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV23__ACCESS_PREV_23I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV24*/
#define LP_NN_MSS_TAGA_ACCESS_PREV24_OFFSET                                         0x20074
#define LP_NN_MSS_TAGA_ACCESS_PREV24_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV24_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV24 */

/* Field ACCESS_PREV_24I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV24__ACCESS_PREV_24I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV24__ACCESS_PREV_24I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV24__ACCESS_PREV_24I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV24__ACCESS_PREV_24I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV24__ACCESS_PREV_24I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV24__ACCESS_PREV_24I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV24__ACCESS_PREV_24I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV24__ACCESS_PREV_24I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV24__ACCESS_PREV_24I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV25*/
#define LP_NN_MSS_TAGA_ACCESS_PREV25_OFFSET                                         0x20078
#define LP_NN_MSS_TAGA_ACCESS_PREV25_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV25_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV25 */

/* Field ACCESS_PREV_25I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV25__ACCESS_PREV_25I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV25__ACCESS_PREV_25I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV25__ACCESS_PREV_25I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV25__ACCESS_PREV_25I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV25__ACCESS_PREV_25I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV25__ACCESS_PREV_25I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV25__ACCESS_PREV_25I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV25__ACCESS_PREV_25I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV25__ACCESS_PREV_25I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV26*/
#define LP_NN_MSS_TAGA_ACCESS_PREV26_OFFSET                                         0x2007C
#define LP_NN_MSS_TAGA_ACCESS_PREV26_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV26_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV26 */

/* Field ACCESS_PREV_26I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV26__ACCESS_PREV_26I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV26__ACCESS_PREV_26I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV26__ACCESS_PREV_26I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV26__ACCESS_PREV_26I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV26__ACCESS_PREV_26I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV26__ACCESS_PREV_26I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV26__ACCESS_PREV_26I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV26__ACCESS_PREV_26I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV26__ACCESS_PREV_26I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV27*/
#define LP_NN_MSS_TAGA_ACCESS_PREV27_OFFSET                                         0x20080
#define LP_NN_MSS_TAGA_ACCESS_PREV27_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV27_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV27 */

/* Field ACCESS_PREV_27I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV27__ACCESS_PREV_27I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV27__ACCESS_PREV_27I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV27__ACCESS_PREV_27I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV27__ACCESS_PREV_27I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV27__ACCESS_PREV_27I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV27__ACCESS_PREV_27I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV27__ACCESS_PREV_27I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV27__ACCESS_PREV_27I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV27__ACCESS_PREV_27I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV28*/
#define LP_NN_MSS_TAGA_ACCESS_PREV28_OFFSET                                         0x20084
#define LP_NN_MSS_TAGA_ACCESS_PREV28_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV28_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV28 */

/* Field ACCESS_PREV_28I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV28__ACCESS_PREV_28I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV28__ACCESS_PREV_28I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV28__ACCESS_PREV_28I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV28__ACCESS_PREV_28I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV28__ACCESS_PREV_28I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV28__ACCESS_PREV_28I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV28__ACCESS_PREV_28I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV28__ACCESS_PREV_28I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV28__ACCESS_PREV_28I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV29*/
#define LP_NN_MSS_TAGA_ACCESS_PREV29_OFFSET                                         0x20088
#define LP_NN_MSS_TAGA_ACCESS_PREV29_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV29_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV29 */

/* Field ACCESS_PREV_29I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV29__ACCESS_PREV_29I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV29__ACCESS_PREV_29I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV29__ACCESS_PREV_29I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV29__ACCESS_PREV_29I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV29__ACCESS_PREV_29I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV29__ACCESS_PREV_29I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV29__ACCESS_PREV_29I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV29__ACCESS_PREV_29I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV29__ACCESS_PREV_29I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV30*/
#define LP_NN_MSS_TAGA_ACCESS_PREV30_OFFSET                                         0x2008C
#define LP_NN_MSS_TAGA_ACCESS_PREV30_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV30_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV30 */

/* Field ACCESS_PREV_30I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV30__ACCESS_PREV_30I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV30__ACCESS_PREV_30I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV30__ACCESS_PREV_30I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV30__ACCESS_PREV_30I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV30__ACCESS_PREV_30I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV30__ACCESS_PREV_30I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV30__ACCESS_PREV_30I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV30__ACCESS_PREV_30I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV30__ACCESS_PREV_30I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_PREV31*/
#define LP_NN_MSS_TAGA_ACCESS_PREV31_OFFSET                                         0x20090
#define LP_NN_MSS_TAGA_ACCESS_PREV31_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_PREV31_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_PREV31 */

/* Field ACCESS_PREV_31I definitions */
#define LP_NN_MSS_TAGA_ACCESS_PREV31__ACCESS_PREV_31I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_PREV31__ACCESS_PREV_31I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_PREV31__ACCESS_PREV_31I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_PREV31__ACCESS_PREV_31I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV31__ACCESS_PREV_31I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_PREV31__ACCESS_PREV_31I_POS)
#define LP_NN_MSS_TAGA_ACCESS_PREV31__ACCESS_PREV_31I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_PREV31__ACCESS_PREV_31I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_PREV31__ACCESS_PREV_31I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR*/
#define LP_NN_MSS_TAGA_ACCESS_CURR_OFFSET                                           0x20094
#define LP_NN_MSS_TAGA_ACCESS_CURR_SIZE                                             32
#define LP_NN_MSS_TAGA_ACCESS_CURR_RESET                                            0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR */

/* Field ACCESS_CURR_0I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR__ACCESS_CURR_0I_POS                              0
#define LP_NN_MSS_TAGA_ACCESS_CURR__ACCESS_CURR_0I_WIDTH                            32
#define LP_NN_MSS_TAGA_ACCESS_CURR__ACCESS_CURR_0I_MASK                             (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR__ACCESS_CURR_0I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR__ACCESS_CURR_0I_SET(x)                           (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR__ACCESS_CURR_0I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR__ACCESS_CURR_0I_CLEAR                            (~LP_NN_MSS_TAGA_ACCESS_CURR__ACCESS_CURR_0I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR__ACCESS_CURR_0I_RESET                            0x0


/* Register NN_MSS_TAGA_ACCESS_CURR1*/
#define LP_NN_MSS_TAGA_ACCESS_CURR1_OFFSET                                          0x20098
#define LP_NN_MSS_TAGA_ACCESS_CURR1_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_CURR1_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR1 */

/* Field ACCESS_CURR_1I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR1__ACCESS_CURR_1I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_CURR1__ACCESS_CURR_1I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR1__ACCESS_CURR_1I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR1__ACCESS_CURR_1I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR1__ACCESS_CURR_1I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR1__ACCESS_CURR_1I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR1__ACCESS_CURR_1I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_CURR1__ACCESS_CURR_1I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR1__ACCESS_CURR_1I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_CURR2*/
#define LP_NN_MSS_TAGA_ACCESS_CURR2_OFFSET                                          0x2009C
#define LP_NN_MSS_TAGA_ACCESS_CURR2_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_CURR2_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR2 */

/* Field ACCESS_CURR_2I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR2__ACCESS_CURR_2I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_CURR2__ACCESS_CURR_2I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR2__ACCESS_CURR_2I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR2__ACCESS_CURR_2I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR2__ACCESS_CURR_2I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR2__ACCESS_CURR_2I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR2__ACCESS_CURR_2I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_CURR2__ACCESS_CURR_2I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR2__ACCESS_CURR_2I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_CURR3*/
#define LP_NN_MSS_TAGA_ACCESS_CURR3_OFFSET                                          0x200A0
#define LP_NN_MSS_TAGA_ACCESS_CURR3_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_CURR3_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR3 */

/* Field ACCESS_CURR_3I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR3__ACCESS_CURR_3I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_CURR3__ACCESS_CURR_3I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR3__ACCESS_CURR_3I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR3__ACCESS_CURR_3I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR3__ACCESS_CURR_3I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR3__ACCESS_CURR_3I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR3__ACCESS_CURR_3I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_CURR3__ACCESS_CURR_3I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR3__ACCESS_CURR_3I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_CURR4*/
#define LP_NN_MSS_TAGA_ACCESS_CURR4_OFFSET                                          0x200A4
#define LP_NN_MSS_TAGA_ACCESS_CURR4_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_CURR4_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR4 */

/* Field ACCESS_CURR_4I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR4__ACCESS_CURR_4I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_CURR4__ACCESS_CURR_4I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR4__ACCESS_CURR_4I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR4__ACCESS_CURR_4I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR4__ACCESS_CURR_4I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR4__ACCESS_CURR_4I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR4__ACCESS_CURR_4I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_CURR4__ACCESS_CURR_4I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR4__ACCESS_CURR_4I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_CURR5*/
#define LP_NN_MSS_TAGA_ACCESS_CURR5_OFFSET                                          0x200A8
#define LP_NN_MSS_TAGA_ACCESS_CURR5_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_CURR5_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR5 */

/* Field ACCESS_CURR_5I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR5__ACCESS_CURR_5I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_CURR5__ACCESS_CURR_5I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR5__ACCESS_CURR_5I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR5__ACCESS_CURR_5I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR5__ACCESS_CURR_5I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR5__ACCESS_CURR_5I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR5__ACCESS_CURR_5I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_CURR5__ACCESS_CURR_5I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR5__ACCESS_CURR_5I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_CURR6*/
#define LP_NN_MSS_TAGA_ACCESS_CURR6_OFFSET                                          0x200AC
#define LP_NN_MSS_TAGA_ACCESS_CURR6_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_CURR6_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR6 */

/* Field ACCESS_CURR_6I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR6__ACCESS_CURR_6I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_CURR6__ACCESS_CURR_6I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR6__ACCESS_CURR_6I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR6__ACCESS_CURR_6I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR6__ACCESS_CURR_6I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR6__ACCESS_CURR_6I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR6__ACCESS_CURR_6I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_CURR6__ACCESS_CURR_6I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR6__ACCESS_CURR_6I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_CURR7*/
#define LP_NN_MSS_TAGA_ACCESS_CURR7_OFFSET                                          0x200B0
#define LP_NN_MSS_TAGA_ACCESS_CURR7_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_CURR7_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR7 */

/* Field ACCESS_CURR_7I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR7__ACCESS_CURR_7I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_CURR7__ACCESS_CURR_7I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR7__ACCESS_CURR_7I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR7__ACCESS_CURR_7I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR7__ACCESS_CURR_7I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR7__ACCESS_CURR_7I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR7__ACCESS_CURR_7I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_CURR7__ACCESS_CURR_7I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR7__ACCESS_CURR_7I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_CURR8*/
#define LP_NN_MSS_TAGA_ACCESS_CURR8_OFFSET                                          0x200B4
#define LP_NN_MSS_TAGA_ACCESS_CURR8_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_CURR8_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR8 */

/* Field ACCESS_CURR_8I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR8__ACCESS_CURR_8I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_CURR8__ACCESS_CURR_8I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR8__ACCESS_CURR_8I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR8__ACCESS_CURR_8I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR8__ACCESS_CURR_8I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR8__ACCESS_CURR_8I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR8__ACCESS_CURR_8I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_CURR8__ACCESS_CURR_8I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR8__ACCESS_CURR_8I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_CURR9*/
#define LP_NN_MSS_TAGA_ACCESS_CURR9_OFFSET                                          0x200B8
#define LP_NN_MSS_TAGA_ACCESS_CURR9_SIZE                                            32
#define LP_NN_MSS_TAGA_ACCESS_CURR9_RESET                                           0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR9 */

/* Field ACCESS_CURR_9I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR9__ACCESS_CURR_9I_POS                             0
#define LP_NN_MSS_TAGA_ACCESS_CURR9__ACCESS_CURR_9I_WIDTH                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR9__ACCESS_CURR_9I_MASK                            (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR9__ACCESS_CURR_9I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR9__ACCESS_CURR_9I_SET(x)                          (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR9__ACCESS_CURR_9I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR9__ACCESS_CURR_9I_CLEAR                           (~LP_NN_MSS_TAGA_ACCESS_CURR9__ACCESS_CURR_9I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR9__ACCESS_CURR_9I_RESET                           0x0


/* Register NN_MSS_TAGA_ACCESS_CURR10*/
#define LP_NN_MSS_TAGA_ACCESS_CURR10_OFFSET                                         0x200BC
#define LP_NN_MSS_TAGA_ACCESS_CURR10_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR10_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR10 */

/* Field ACCESS_CURR_10I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR10__ACCESS_CURR_10I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR10__ACCESS_CURR_10I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR10__ACCESS_CURR_10I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR10__ACCESS_CURR_10I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR10__ACCESS_CURR_10I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR10__ACCESS_CURR_10I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR10__ACCESS_CURR_10I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR10__ACCESS_CURR_10I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR10__ACCESS_CURR_10I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR11*/
#define LP_NN_MSS_TAGA_ACCESS_CURR11_OFFSET                                         0x200C0
#define LP_NN_MSS_TAGA_ACCESS_CURR11_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR11_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR11 */

/* Field ACCESS_CURR_11I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR11__ACCESS_CURR_11I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR11__ACCESS_CURR_11I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR11__ACCESS_CURR_11I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR11__ACCESS_CURR_11I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR11__ACCESS_CURR_11I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR11__ACCESS_CURR_11I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR11__ACCESS_CURR_11I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR11__ACCESS_CURR_11I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR11__ACCESS_CURR_11I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR12*/
#define LP_NN_MSS_TAGA_ACCESS_CURR12_OFFSET                                         0x200C4
#define LP_NN_MSS_TAGA_ACCESS_CURR12_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR12_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR12 */

/* Field ACCESS_CURR_12I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR12__ACCESS_CURR_12I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR12__ACCESS_CURR_12I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR12__ACCESS_CURR_12I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR12__ACCESS_CURR_12I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR12__ACCESS_CURR_12I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR12__ACCESS_CURR_12I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR12__ACCESS_CURR_12I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR12__ACCESS_CURR_12I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR12__ACCESS_CURR_12I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR13*/
#define LP_NN_MSS_TAGA_ACCESS_CURR13_OFFSET                                         0x200C8
#define LP_NN_MSS_TAGA_ACCESS_CURR13_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR13_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR13 */

/* Field ACCESS_CURR_13I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR13__ACCESS_CURR_13I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR13__ACCESS_CURR_13I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR13__ACCESS_CURR_13I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR13__ACCESS_CURR_13I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR13__ACCESS_CURR_13I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR13__ACCESS_CURR_13I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR13__ACCESS_CURR_13I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR13__ACCESS_CURR_13I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR13__ACCESS_CURR_13I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR14*/
#define LP_NN_MSS_TAGA_ACCESS_CURR14_OFFSET                                         0x200CC
#define LP_NN_MSS_TAGA_ACCESS_CURR14_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR14_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR14 */

/* Field ACCESS_CURR_14I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR14__ACCESS_CURR_14I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR14__ACCESS_CURR_14I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR14__ACCESS_CURR_14I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR14__ACCESS_CURR_14I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR14__ACCESS_CURR_14I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR14__ACCESS_CURR_14I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR14__ACCESS_CURR_14I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR14__ACCESS_CURR_14I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR14__ACCESS_CURR_14I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR15*/
#define LP_NN_MSS_TAGA_ACCESS_CURR15_OFFSET                                         0x200D0
#define LP_NN_MSS_TAGA_ACCESS_CURR15_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR15_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR15 */

/* Field ACCESS_CURR_15I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR15__ACCESS_CURR_15I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR15__ACCESS_CURR_15I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR15__ACCESS_CURR_15I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR15__ACCESS_CURR_15I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR15__ACCESS_CURR_15I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR15__ACCESS_CURR_15I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR15__ACCESS_CURR_15I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR15__ACCESS_CURR_15I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR15__ACCESS_CURR_15I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR16*/
#define LP_NN_MSS_TAGA_ACCESS_CURR16_OFFSET                                         0x200D4
#define LP_NN_MSS_TAGA_ACCESS_CURR16_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR16_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR16 */

/* Field ACCESS_CURR_16I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR16__ACCESS_CURR_16I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR16__ACCESS_CURR_16I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR16__ACCESS_CURR_16I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR16__ACCESS_CURR_16I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR16__ACCESS_CURR_16I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR16__ACCESS_CURR_16I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR16__ACCESS_CURR_16I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR16__ACCESS_CURR_16I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR16__ACCESS_CURR_16I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR17*/
#define LP_NN_MSS_TAGA_ACCESS_CURR17_OFFSET                                         0x200D8
#define LP_NN_MSS_TAGA_ACCESS_CURR17_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR17_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR17 */

/* Field ACCESS_CURR_17I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR17__ACCESS_CURR_17I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR17__ACCESS_CURR_17I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR17__ACCESS_CURR_17I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR17__ACCESS_CURR_17I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR17__ACCESS_CURR_17I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR17__ACCESS_CURR_17I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR17__ACCESS_CURR_17I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR17__ACCESS_CURR_17I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR17__ACCESS_CURR_17I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR18*/
#define LP_NN_MSS_TAGA_ACCESS_CURR18_OFFSET                                         0x200DC
#define LP_NN_MSS_TAGA_ACCESS_CURR18_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR18_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR18 */

/* Field ACCESS_CURR_18I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR18__ACCESS_CURR_18I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR18__ACCESS_CURR_18I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR18__ACCESS_CURR_18I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR18__ACCESS_CURR_18I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR18__ACCESS_CURR_18I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR18__ACCESS_CURR_18I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR18__ACCESS_CURR_18I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR18__ACCESS_CURR_18I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR18__ACCESS_CURR_18I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR19*/
#define LP_NN_MSS_TAGA_ACCESS_CURR19_OFFSET                                         0x200E0
#define LP_NN_MSS_TAGA_ACCESS_CURR19_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR19_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR19 */

/* Field ACCESS_CURR_19I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR19__ACCESS_CURR_19I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR19__ACCESS_CURR_19I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR19__ACCESS_CURR_19I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR19__ACCESS_CURR_19I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR19__ACCESS_CURR_19I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR19__ACCESS_CURR_19I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR19__ACCESS_CURR_19I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR19__ACCESS_CURR_19I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR19__ACCESS_CURR_19I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR20*/
#define LP_NN_MSS_TAGA_ACCESS_CURR20_OFFSET                                         0x200E4
#define LP_NN_MSS_TAGA_ACCESS_CURR20_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR20_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR20 */

/* Field ACCESS_CURR_20I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR20__ACCESS_CURR_20I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR20__ACCESS_CURR_20I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR20__ACCESS_CURR_20I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR20__ACCESS_CURR_20I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR20__ACCESS_CURR_20I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR20__ACCESS_CURR_20I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR20__ACCESS_CURR_20I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR20__ACCESS_CURR_20I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR20__ACCESS_CURR_20I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR21*/
#define LP_NN_MSS_TAGA_ACCESS_CURR21_OFFSET                                         0x200E8
#define LP_NN_MSS_TAGA_ACCESS_CURR21_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR21_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR21 */

/* Field ACCESS_CURR_21I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR21__ACCESS_CURR_21I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR21__ACCESS_CURR_21I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR21__ACCESS_CURR_21I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR21__ACCESS_CURR_21I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR21__ACCESS_CURR_21I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR21__ACCESS_CURR_21I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR21__ACCESS_CURR_21I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR21__ACCESS_CURR_21I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR21__ACCESS_CURR_21I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR22*/
#define LP_NN_MSS_TAGA_ACCESS_CURR22_OFFSET                                         0x200EC
#define LP_NN_MSS_TAGA_ACCESS_CURR22_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR22_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR22 */

/* Field ACCESS_CURR_22I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR22__ACCESS_CURR_22I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR22__ACCESS_CURR_22I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR22__ACCESS_CURR_22I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR22__ACCESS_CURR_22I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR22__ACCESS_CURR_22I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR22__ACCESS_CURR_22I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR22__ACCESS_CURR_22I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR22__ACCESS_CURR_22I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR22__ACCESS_CURR_22I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR23*/
#define LP_NN_MSS_TAGA_ACCESS_CURR23_OFFSET                                         0x200F0
#define LP_NN_MSS_TAGA_ACCESS_CURR23_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR23_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR23 */

/* Field ACCESS_CURR_23I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR23__ACCESS_CURR_23I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR23__ACCESS_CURR_23I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR23__ACCESS_CURR_23I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR23__ACCESS_CURR_23I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR23__ACCESS_CURR_23I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR23__ACCESS_CURR_23I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR23__ACCESS_CURR_23I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR23__ACCESS_CURR_23I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR23__ACCESS_CURR_23I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR24*/
#define LP_NN_MSS_TAGA_ACCESS_CURR24_OFFSET                                         0x200F4
#define LP_NN_MSS_TAGA_ACCESS_CURR24_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR24_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR24 */

/* Field ACCESS_CURR_24I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR24__ACCESS_CURR_24I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR24__ACCESS_CURR_24I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR24__ACCESS_CURR_24I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR24__ACCESS_CURR_24I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR24__ACCESS_CURR_24I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR24__ACCESS_CURR_24I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR24__ACCESS_CURR_24I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR24__ACCESS_CURR_24I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR24__ACCESS_CURR_24I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR25*/
#define LP_NN_MSS_TAGA_ACCESS_CURR25_OFFSET                                         0x200F8
#define LP_NN_MSS_TAGA_ACCESS_CURR25_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR25_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR25 */

/* Field ACCESS_CURR_25I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR25__ACCESS_CURR_25I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR25__ACCESS_CURR_25I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR25__ACCESS_CURR_25I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR25__ACCESS_CURR_25I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR25__ACCESS_CURR_25I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR25__ACCESS_CURR_25I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR25__ACCESS_CURR_25I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR25__ACCESS_CURR_25I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR25__ACCESS_CURR_25I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR26*/
#define LP_NN_MSS_TAGA_ACCESS_CURR26_OFFSET                                         0x200FC
#define LP_NN_MSS_TAGA_ACCESS_CURR26_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR26_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR26 */

/* Field ACCESS_CURR_26I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR26__ACCESS_CURR_26I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR26__ACCESS_CURR_26I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR26__ACCESS_CURR_26I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR26__ACCESS_CURR_26I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR26__ACCESS_CURR_26I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR26__ACCESS_CURR_26I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR26__ACCESS_CURR_26I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR26__ACCESS_CURR_26I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR26__ACCESS_CURR_26I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR27*/
#define LP_NN_MSS_TAGA_ACCESS_CURR27_OFFSET                                         0x20100
#define LP_NN_MSS_TAGA_ACCESS_CURR27_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR27_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR27 */

/* Field ACCESS_CURR_27I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR27__ACCESS_CURR_27I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR27__ACCESS_CURR_27I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR27__ACCESS_CURR_27I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR27__ACCESS_CURR_27I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR27__ACCESS_CURR_27I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR27__ACCESS_CURR_27I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR27__ACCESS_CURR_27I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR27__ACCESS_CURR_27I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR27__ACCESS_CURR_27I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR28*/
#define LP_NN_MSS_TAGA_ACCESS_CURR28_OFFSET                                         0x20104
#define LP_NN_MSS_TAGA_ACCESS_CURR28_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR28_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR28 */

/* Field ACCESS_CURR_28I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR28__ACCESS_CURR_28I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR28__ACCESS_CURR_28I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR28__ACCESS_CURR_28I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR28__ACCESS_CURR_28I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR28__ACCESS_CURR_28I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR28__ACCESS_CURR_28I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR28__ACCESS_CURR_28I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR28__ACCESS_CURR_28I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR28__ACCESS_CURR_28I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR29*/
#define LP_NN_MSS_TAGA_ACCESS_CURR29_OFFSET                                         0x20108
#define LP_NN_MSS_TAGA_ACCESS_CURR29_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR29_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR29 */

/* Field ACCESS_CURR_29I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR29__ACCESS_CURR_29I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR29__ACCESS_CURR_29I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR29__ACCESS_CURR_29I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR29__ACCESS_CURR_29I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR29__ACCESS_CURR_29I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR29__ACCESS_CURR_29I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR29__ACCESS_CURR_29I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR29__ACCESS_CURR_29I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR29__ACCESS_CURR_29I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR30*/
#define LP_NN_MSS_TAGA_ACCESS_CURR30_OFFSET                                         0x2010C
#define LP_NN_MSS_TAGA_ACCESS_CURR30_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR30_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR30 */

/* Field ACCESS_CURR_30I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR30__ACCESS_CURR_30I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR30__ACCESS_CURR_30I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR30__ACCESS_CURR_30I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR30__ACCESS_CURR_30I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR30__ACCESS_CURR_30I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR30__ACCESS_CURR_30I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR30__ACCESS_CURR_30I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR30__ACCESS_CURR_30I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR30__ACCESS_CURR_30I_RESET                         0x0


/* Register NN_MSS_TAGA_ACCESS_CURR31*/
#define LP_NN_MSS_TAGA_ACCESS_CURR31_OFFSET                                         0x20110
#define LP_NN_MSS_TAGA_ACCESS_CURR31_SIZE                                           32
#define LP_NN_MSS_TAGA_ACCESS_CURR31_RESET                                          0x0

/* Fields for register NN_MSS_TAGA_ACCESS_CURR31 */

/* Field ACCESS_CURR_31I definitions */
#define LP_NN_MSS_TAGA_ACCESS_CURR31__ACCESS_CURR_31I_POS                           0
#define LP_NN_MSS_TAGA_ACCESS_CURR31__ACCESS_CURR_31I_WIDTH                         32
#define LP_NN_MSS_TAGA_ACCESS_CURR31__ACCESS_CURR_31I_MASK                          (0xffffffff << LP_NN_MSS_TAGA_ACCESS_CURR31__ACCESS_CURR_31I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR31__ACCESS_CURR_31I_SET(x)                        (((x) & 0xffffffff ) << LP_NN_MSS_TAGA_ACCESS_CURR31__ACCESS_CURR_31I_POS)
#define LP_NN_MSS_TAGA_ACCESS_CURR31__ACCESS_CURR_31I_CLEAR                         (~LP_NN_MSS_TAGA_ACCESS_CURR31__ACCESS_CURR_31I_MASK)
#define LP_NN_MSS_TAGA_ACCESS_CURR31__ACCESS_CURR_31I_RESET                         0x0


/* Register NN_MSS_AFIFO_STATE*/
#define LP_NN_MSS_AFIFO_STATE_OFFSET                                                0x20114
#define LP_NN_MSS_AFIFO_STATE_SIZE                                                  32
#define LP_NN_MSS_AFIFO_STATE_RESET                                                 0x0

/* Fields for register NN_MSS_AFIFO_STATE */

/* Field ACCESS_FIFO_WPTR definitions */
#define LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_WPTR_POS                                 0
#define LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_WPTR_WIDTH                               7
#define LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_WPTR_MASK                                (0x7f << LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_WPTR_POS)
#define LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_WPTR_SET(x)                              (((x) & 0x7f ) << LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_WPTR_POS)
#define LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_WPTR_CLEAR                               (~LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_WPTR_MASK)
#define LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_WPTR_RESET                               0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_AFIFO_STATE__RESERVED_POS                                         7
#define LP_NN_MSS_AFIFO_STATE__RESERVED_WIDTH                                       9
#define LP_NN_MSS_AFIFO_STATE__RESERVED_MASK                                        (0x1ff << LP_NN_MSS_AFIFO_STATE__RESERVED_POS)
#define LP_NN_MSS_AFIFO_STATE__RESERVED_SET(x)                                      (((x) & 0x1ff ) << LP_NN_MSS_AFIFO_STATE__RESERVED_POS)
#define LP_NN_MSS_AFIFO_STATE__RESERVED_CLEAR                                       (~LP_NN_MSS_AFIFO_STATE__RESERVED_MASK)
#define LP_NN_MSS_AFIFO_STATE__RESERVED_RESET                                       0x0

/* Field ACCESS_FIFO_RPTR definitions */
#define LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_RPTR_POS                                 16
#define LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_RPTR_WIDTH                               7
#define LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_RPTR_MASK                                (0x7f << LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_RPTR_POS)
#define LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_RPTR_SET(x)                              (((x) & 0x7f ) << LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_RPTR_POS)
#define LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_RPTR_CLEAR                               (~LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_RPTR_MASK)
#define LP_NN_MSS_AFIFO_STATE__ACCESS_FIFO_RPTR_RESET                               0x0


/* Register NN_MSS_MISS_FIFO_STATE*/
#define LP_NN_MSS_MISS_FIFO_STATE_OFFSET                                            0x20118
#define LP_NN_MSS_MISS_FIFO_STATE_SIZE                                              32
#define LP_NN_MSS_MISS_FIFO_STATE_RESET                                             0x0

/* Fields for register NN_MSS_MISS_FIFO_STATE */

/* Field MISS_FIFO_WPTR definitions */
#define LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_WPTR_POS                               0
#define LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_WPTR_WIDTH                             4
#define LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_WPTR_MASK                              (0xf << LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_WPTR_POS)
#define LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_WPTR_SET(x)                            (((x) & 0xf ) << LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_WPTR_POS)
#define LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_WPTR_CLEAR                             (~LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_WPTR_MASK)
#define LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_WPTR_RESET                             0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_MISS_FIFO_STATE__RESERVED_POS                                     4
#define LP_NN_MSS_MISS_FIFO_STATE__RESERVED_WIDTH                                   12
#define LP_NN_MSS_MISS_FIFO_STATE__RESERVED_MASK                                    (0xfff << LP_NN_MSS_MISS_FIFO_STATE__RESERVED_POS)
#define LP_NN_MSS_MISS_FIFO_STATE__RESERVED_SET(x)                                  (((x) & 0xfff ) << LP_NN_MSS_MISS_FIFO_STATE__RESERVED_POS)
#define LP_NN_MSS_MISS_FIFO_STATE__RESERVED_CLEAR                                   (~LP_NN_MSS_MISS_FIFO_STATE__RESERVED_MASK)
#define LP_NN_MSS_MISS_FIFO_STATE__RESERVED_RESET                                   0x0

/* Field MISS_FIFO_RPTR definitions */
#define LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_RPTR_POS                               16
#define LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_RPTR_WIDTH                             4
#define LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_RPTR_MASK                              (0xf << LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_RPTR_POS)
#define LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_RPTR_SET(x)                            (((x) & 0xf ) << LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_RPTR_POS)
#define LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_RPTR_CLEAR                             (~LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_RPTR_MASK)
#define LP_NN_MSS_MISS_FIFO_STATE__MISS_FIFO_RPTR_RESET                             0x0


/* Register NN_MSS_OSTDF_STATE*/
#define LP_NN_MSS_OSTDF_STATE_OFFSET                                                0x2011C
#define LP_NN_MSS_OSTDF_STATE_SIZE                                                  32
#define LP_NN_MSS_OSTDF_STATE_RESET                                                 0x0

/* Fields for register NN_MSS_OSTDF_STATE */

/* Field OSTDF_WPTR definitions */
#define LP_NN_MSS_OSTDF_STATE__OSTDF_WPTR_POS                                       0
#define LP_NN_MSS_OSTDF_STATE__OSTDF_WPTR_WIDTH                                     3
#define LP_NN_MSS_OSTDF_STATE__OSTDF_WPTR_MASK                                      (0x7 << LP_NN_MSS_OSTDF_STATE__OSTDF_WPTR_POS)
#define LP_NN_MSS_OSTDF_STATE__OSTDF_WPTR_SET(x)                                    (((x) & 0x7 ) << LP_NN_MSS_OSTDF_STATE__OSTDF_WPTR_POS)
#define LP_NN_MSS_OSTDF_STATE__OSTDF_WPTR_CLEAR                                     (~LP_NN_MSS_OSTDF_STATE__OSTDF_WPTR_MASK)
#define LP_NN_MSS_OSTDF_STATE__OSTDF_WPTR_RESET                                     0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_OSTDF_STATE__RESERVED_POS                                         3
#define LP_NN_MSS_OSTDF_STATE__RESERVED_WIDTH                                       5
#define LP_NN_MSS_OSTDF_STATE__RESERVED_MASK                                        (0x1f << LP_NN_MSS_OSTDF_STATE__RESERVED_POS)
#define LP_NN_MSS_OSTDF_STATE__RESERVED_SET(x)                                      (((x) & 0x1f ) << LP_NN_MSS_OSTDF_STATE__RESERVED_POS)
#define LP_NN_MSS_OSTDF_STATE__RESERVED_CLEAR                                       (~LP_NN_MSS_OSTDF_STATE__RESERVED_MASK)
#define LP_NN_MSS_OSTDF_STATE__RESERVED_RESET                                       0x0

/* Field OSTDF_RPTR definitions */
#define LP_NN_MSS_OSTDF_STATE__OSTDF_RPTR_POS                                       8
#define LP_NN_MSS_OSTDF_STATE__OSTDF_RPTR_WIDTH                                     3
#define LP_NN_MSS_OSTDF_STATE__OSTDF_RPTR_MASK                                      (0x7 << LP_NN_MSS_OSTDF_STATE__OSTDF_RPTR_POS)
#define LP_NN_MSS_OSTDF_STATE__OSTDF_RPTR_SET(x)                                    (((x) & 0x7 ) << LP_NN_MSS_OSTDF_STATE__OSTDF_RPTR_POS)
#define LP_NN_MSS_OSTDF_STATE__OSTDF_RPTR_CLEAR                                     (~LP_NN_MSS_OSTDF_STATE__OSTDF_RPTR_MASK)
#define LP_NN_MSS_OSTDF_STATE__OSTDF_RPTR_RESET                                     0x0


/* Register NN_MSS_WB_LEVEL*/
#define LP_NN_MSS_WB_LEVEL_OFFSET                                                   0x20120
#define LP_NN_MSS_WB_LEVEL_SIZE                                                     32
#define LP_NN_MSS_WB_LEVEL_RESET                                                    0x0

/* Fields for register NN_MSS_WB_LEVEL */

/* Field WB_LEVEL definitions */
#define LP_NN_MSS_WB_LEVEL__WB_LEVEL_POS                                            0
#define LP_NN_MSS_WB_LEVEL__WB_LEVEL_WIDTH                                          3
#define LP_NN_MSS_WB_LEVEL__WB_LEVEL_MASK                                           (0x7 << LP_NN_MSS_WB_LEVEL__WB_LEVEL_POS)
#define LP_NN_MSS_WB_LEVEL__WB_LEVEL_SET(x)                                         (((x) & 0x7 ) << LP_NN_MSS_WB_LEVEL__WB_LEVEL_POS)
#define LP_NN_MSS_WB_LEVEL__WB_LEVEL_CLEAR                                          (~LP_NN_MSS_WB_LEVEL__WB_LEVEL_MASK)
#define LP_NN_MSS_WB_LEVEL__WB_LEVEL_RESET                                          0x0


/* Register NN_MSS_WB_POINTERS*/
#define LP_NN_MSS_WB_POINTERS_OFFSET                                                0x20124
#define LP_NN_MSS_WB_POINTERS_SIZE                                                  32
#define LP_NN_MSS_WB_POINTERS_RESET                                                 0x0

/* Fields for register NN_MSS_WB_POINTERS */

/* Field WB_FIFO_WPTR definitions */
#define LP_NN_MSS_WB_POINTERS__WB_FIFO_WPTR_POS                                     0
#define LP_NN_MSS_WB_POINTERS__WB_FIFO_WPTR_WIDTH                                   4
#define LP_NN_MSS_WB_POINTERS__WB_FIFO_WPTR_MASK                                    (0xf << LP_NN_MSS_WB_POINTERS__WB_FIFO_WPTR_POS)
#define LP_NN_MSS_WB_POINTERS__WB_FIFO_WPTR_SET(x)                                  (((x) & 0xf ) << LP_NN_MSS_WB_POINTERS__WB_FIFO_WPTR_POS)
#define LP_NN_MSS_WB_POINTERS__WB_FIFO_WPTR_CLEAR                                   (~LP_NN_MSS_WB_POINTERS__WB_FIFO_WPTR_MASK)
#define LP_NN_MSS_WB_POINTERS__WB_FIFO_WPTR_RESET                                   0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_WB_POINTERS__RESERVED_POS                                         4
#define LP_NN_MSS_WB_POINTERS__RESERVED_WIDTH                                       4
#define LP_NN_MSS_WB_POINTERS__RESERVED_MASK                                        (0xf << LP_NN_MSS_WB_POINTERS__RESERVED_POS)
#define LP_NN_MSS_WB_POINTERS__RESERVED_SET(x)                                      (((x) & 0xf ) << LP_NN_MSS_WB_POINTERS__RESERVED_POS)
#define LP_NN_MSS_WB_POINTERS__RESERVED_CLEAR                                       (~LP_NN_MSS_WB_POINTERS__RESERVED_MASK)
#define LP_NN_MSS_WB_POINTERS__RESERVED_RESET                                       0x0

/* Field WB_FIFO_RPTR definitions */
#define LP_NN_MSS_WB_POINTERS__WB_FIFO_RPTR_POS                                     8
#define LP_NN_MSS_WB_POINTERS__WB_FIFO_RPTR_WIDTH                                   4
#define LP_NN_MSS_WB_POINTERS__WB_FIFO_RPTR_MASK                                    (0xf << LP_NN_MSS_WB_POINTERS__WB_FIFO_RPTR_POS)
#define LP_NN_MSS_WB_POINTERS__WB_FIFO_RPTR_SET(x)                                  (((x) & 0xf ) << LP_NN_MSS_WB_POINTERS__WB_FIFO_RPTR_POS)
#define LP_NN_MSS_WB_POINTERS__WB_FIFO_RPTR_CLEAR                                   (~LP_NN_MSS_WB_POINTERS__WB_FIFO_RPTR_MASK)
#define LP_NN_MSS_WB_POINTERS__WB_FIFO_RPTR_RESET                                   0x0


/* Register NN_MSS_ENG_ACCESS_INDEX*/
#define LP_NN_MSS_ENG_ACCESS_INDEX_OFFSET                                           0x20128
#define LP_NN_MSS_ENG_ACCESS_INDEX_SIZE                                             32
#define LP_NN_MSS_ENG_ACCESS_INDEX_RESET                                            0x0

/* Fields for register NN_MSS_ENG_ACCESS_INDEX */

/* Field ENG_ACCESS_INDEX definitions */
#define LP_NN_MSS_ENG_ACCESS_INDEX__ENG_ACCESS_INDEX_POS                            0
#define LP_NN_MSS_ENG_ACCESS_INDEX__ENG_ACCESS_INDEX_WIDTH                          22
#define LP_NN_MSS_ENG_ACCESS_INDEX__ENG_ACCESS_INDEX_MASK                           (0x3fffff << LP_NN_MSS_ENG_ACCESS_INDEX__ENG_ACCESS_INDEX_POS)
#define LP_NN_MSS_ENG_ACCESS_INDEX__ENG_ACCESS_INDEX_SET(x)                         (((x) & 0x3fffff ) << LP_NN_MSS_ENG_ACCESS_INDEX__ENG_ACCESS_INDEX_POS)
#define LP_NN_MSS_ENG_ACCESS_INDEX__ENG_ACCESS_INDEX_CLEAR                          (~LP_NN_MSS_ENG_ACCESS_INDEX__ENG_ACCESS_INDEX_MASK)
#define LP_NN_MSS_ENG_ACCESS_INDEX__ENG_ACCESS_INDEX_RESET                          0x0


/* Register NN_MSS_EAGEN_MISS_TOKEN_CNT*/
#define LP_NN_MSS_EAGEN_MISS_TOKEN_CNT_OFFSET                                       0x2012C
#define LP_NN_MSS_EAGEN_MISS_TOKEN_CNT_SIZE                                         32
#define LP_NN_MSS_EAGEN_MISS_TOKEN_CNT_RESET                                        0x0

/* Fields for register NN_MSS_EAGEN_MISS_TOKEN_CNT */

/* Field EAGEN_MISS_TOKEN_CNT definitions */
#define LP_NN_MSS_EAGEN_MISS_TOKEN_CNT__EAGEN_MISS_TOKEN_CNT_POS                    0
#define LP_NN_MSS_EAGEN_MISS_TOKEN_CNT__EAGEN_MISS_TOKEN_CNT_WIDTH                  8
#define LP_NN_MSS_EAGEN_MISS_TOKEN_CNT__EAGEN_MISS_TOKEN_CNT_MASK                   (0xff << LP_NN_MSS_EAGEN_MISS_TOKEN_CNT__EAGEN_MISS_TOKEN_CNT_POS)
#define LP_NN_MSS_EAGEN_MISS_TOKEN_CNT__EAGEN_MISS_TOKEN_CNT_SET(x)                 (((x) & 0xff ) << LP_NN_MSS_EAGEN_MISS_TOKEN_CNT__EAGEN_MISS_TOKEN_CNT_POS)
#define LP_NN_MSS_EAGEN_MISS_TOKEN_CNT__EAGEN_MISS_TOKEN_CNT_CLEAR                  (~LP_NN_MSS_EAGEN_MISS_TOKEN_CNT__EAGEN_MISS_TOKEN_CNT_MASK)
#define LP_NN_MSS_EAGEN_MISS_TOKEN_CNT__EAGEN_MISS_TOKEN_CNT_RESET                  0x0


/* Register NN_MSS_STORE_BUFFER*/
#define LP_NN_MSS_STORE_BUFFER_OFFSET                                               0x20130
#define LP_NN_MSS_STORE_BUFFER_SIZE                                                 32
#define LP_NN_MSS_STORE_BUFFER_RESET                                                0x0

/* Fields for register NN_MSS_STORE_BUFFER */

/* Field STORE_BUFFER_0I definitions */
#define LP_NN_MSS_STORE_BUFFER__STORE_BUFFER_0I_POS                                 0
#define LP_NN_MSS_STORE_BUFFER__STORE_BUFFER_0I_WIDTH                               32
#define LP_NN_MSS_STORE_BUFFER__STORE_BUFFER_0I_MASK                                (0xffffffff << LP_NN_MSS_STORE_BUFFER__STORE_BUFFER_0I_POS)
#define LP_NN_MSS_STORE_BUFFER__STORE_BUFFER_0I_SET(x)                              (((x) & 0xffffffff ) << LP_NN_MSS_STORE_BUFFER__STORE_BUFFER_0I_POS)
#define LP_NN_MSS_STORE_BUFFER__STORE_BUFFER_0I_CLEAR                               (~LP_NN_MSS_STORE_BUFFER__STORE_BUFFER_0I_MASK)
#define LP_NN_MSS_STORE_BUFFER__STORE_BUFFER_0I_RESET                               0x0


/* Register NN_MSS_STORE_BUFFER1*/
#define LP_NN_MSS_STORE_BUFFER1_OFFSET                                              0x20134
#define LP_NN_MSS_STORE_BUFFER1_SIZE                                                32
#define LP_NN_MSS_STORE_BUFFER1_RESET                                               0x0

/* Fields for register NN_MSS_STORE_BUFFER1 */

/* Field STORE_BUFFER_1I definitions */
#define LP_NN_MSS_STORE_BUFFER1__STORE_BUFFER_1I_POS                                0
#define LP_NN_MSS_STORE_BUFFER1__STORE_BUFFER_1I_WIDTH                              32
#define LP_NN_MSS_STORE_BUFFER1__STORE_BUFFER_1I_MASK                               (0xffffffff << LP_NN_MSS_STORE_BUFFER1__STORE_BUFFER_1I_POS)
#define LP_NN_MSS_STORE_BUFFER1__STORE_BUFFER_1I_SET(x)                             (((x) & 0xffffffff ) << LP_NN_MSS_STORE_BUFFER1__STORE_BUFFER_1I_POS)
#define LP_NN_MSS_STORE_BUFFER1__STORE_BUFFER_1I_CLEAR                              (~LP_NN_MSS_STORE_BUFFER1__STORE_BUFFER_1I_MASK)
#define LP_NN_MSS_STORE_BUFFER1__STORE_BUFFER_1I_RESET                              0x0


/* Register NN_MSS_STORE_BUFFER2*/
#define LP_NN_MSS_STORE_BUFFER2_OFFSET                                              0x20138
#define LP_NN_MSS_STORE_BUFFER2_SIZE                                                32
#define LP_NN_MSS_STORE_BUFFER2_RESET                                               0x0

/* Fields for register NN_MSS_STORE_BUFFER2 */

/* Field STORE_BUFFER_2I definitions */
#define LP_NN_MSS_STORE_BUFFER2__STORE_BUFFER_2I_POS                                0
#define LP_NN_MSS_STORE_BUFFER2__STORE_BUFFER_2I_WIDTH                              32
#define LP_NN_MSS_STORE_BUFFER2__STORE_BUFFER_2I_MASK                               (0xffffffff << LP_NN_MSS_STORE_BUFFER2__STORE_BUFFER_2I_POS)
#define LP_NN_MSS_STORE_BUFFER2__STORE_BUFFER_2I_SET(x)                             (((x) & 0xffffffff ) << LP_NN_MSS_STORE_BUFFER2__STORE_BUFFER_2I_POS)
#define LP_NN_MSS_STORE_BUFFER2__STORE_BUFFER_2I_CLEAR                              (~LP_NN_MSS_STORE_BUFFER2__STORE_BUFFER_2I_MASK)
#define LP_NN_MSS_STORE_BUFFER2__STORE_BUFFER_2I_RESET                              0x0


/* Register NN_MSS_STORE_BUFFER3*/
#define LP_NN_MSS_STORE_BUFFER3_OFFSET                                              0x2013C
#define LP_NN_MSS_STORE_BUFFER3_SIZE                                                32
#define LP_NN_MSS_STORE_BUFFER3_RESET                                               0x0

/* Fields for register NN_MSS_STORE_BUFFER3 */

/* Field STORE_BUFFER_3I definitions */
#define LP_NN_MSS_STORE_BUFFER3__STORE_BUFFER_3I_POS                                0
#define LP_NN_MSS_STORE_BUFFER3__STORE_BUFFER_3I_WIDTH                              32
#define LP_NN_MSS_STORE_BUFFER3__STORE_BUFFER_3I_MASK                               (0xffffffff << LP_NN_MSS_STORE_BUFFER3__STORE_BUFFER_3I_POS)
#define LP_NN_MSS_STORE_BUFFER3__STORE_BUFFER_3I_SET(x)                             (((x) & 0xffffffff ) << LP_NN_MSS_STORE_BUFFER3__STORE_BUFFER_3I_POS)
#define LP_NN_MSS_STORE_BUFFER3__STORE_BUFFER_3I_CLEAR                              (~LP_NN_MSS_STORE_BUFFER3__STORE_BUFFER_3I_MASK)
#define LP_NN_MSS_STORE_BUFFER3__STORE_BUFFER_3I_RESET                              0x0


/* Register NN_MSS_WB_FULL_CYCLES*/
#define LP_NN_MSS_WB_FULL_CYCLES_OFFSET                                             0x20140
#define LP_NN_MSS_WB_FULL_CYCLES_SIZE                                               32
#define LP_NN_MSS_WB_FULL_CYCLES_RESET                                              0x0

/* Fields for register NN_MSS_WB_FULL_CYCLES */

/* Field WB_FULL_CYCLES definitions */
#define LP_NN_MSS_WB_FULL_CYCLES__WB_FULL_CYCLES_POS                                0
#define LP_NN_MSS_WB_FULL_CYCLES__WB_FULL_CYCLES_WIDTH                              20
#define LP_NN_MSS_WB_FULL_CYCLES__WB_FULL_CYCLES_MASK                               (0xfffff << LP_NN_MSS_WB_FULL_CYCLES__WB_FULL_CYCLES_POS)
#define LP_NN_MSS_WB_FULL_CYCLES__WB_FULL_CYCLES_SET(x)                             (((x) & 0xfffff ) << LP_NN_MSS_WB_FULL_CYCLES__WB_FULL_CYCLES_POS)
#define LP_NN_MSS_WB_FULL_CYCLES__WB_FULL_CYCLES_CLEAR                              (~LP_NN_MSS_WB_FULL_CYCLES__WB_FULL_CYCLES_MASK)
#define LP_NN_MSS_WB_FULL_CYCLES__WB_FULL_CYCLES_RESET                              0x0


/* Register NN_MSS_WB_RJCT_CYCLES*/
#define LP_NN_MSS_WB_RJCT_CYCLES_OFFSET                                             0x20144
#define LP_NN_MSS_WB_RJCT_CYCLES_SIZE                                               32
#define LP_NN_MSS_WB_RJCT_CYCLES_RESET                                              0x0

/* Fields for register NN_MSS_WB_RJCT_CYCLES */

/* Field WB_RJCT_CYCLES definitions */
#define LP_NN_MSS_WB_RJCT_CYCLES__WB_RJCT_CYCLES_POS                                0
#define LP_NN_MSS_WB_RJCT_CYCLES__WB_RJCT_CYCLES_WIDTH                              20
#define LP_NN_MSS_WB_RJCT_CYCLES__WB_RJCT_CYCLES_MASK                               (0xfffff << LP_NN_MSS_WB_RJCT_CYCLES__WB_RJCT_CYCLES_POS)
#define LP_NN_MSS_WB_RJCT_CYCLES__WB_RJCT_CYCLES_SET(x)                             (((x) & 0xfffff ) << LP_NN_MSS_WB_RJCT_CYCLES__WB_RJCT_CYCLES_POS)
#define LP_NN_MSS_WB_RJCT_CYCLES__WB_RJCT_CYCLES_CLEAR                              (~LP_NN_MSS_WB_RJCT_CYCLES__WB_RJCT_CYCLES_MASK)
#define LP_NN_MSS_WB_RJCT_CYCLES__WB_RJCT_CYCLES_RESET                              0x0


/* Register NN_MSS_STRF_FULL_CYCLES*/
#define LP_NN_MSS_STRF_FULL_CYCLES_OFFSET                                           0x20148
#define LP_NN_MSS_STRF_FULL_CYCLES_SIZE                                             32
#define LP_NN_MSS_STRF_FULL_CYCLES_RESET                                            0x0

/* Fields for register NN_MSS_STRF_FULL_CYCLES */

/* Field STRF_FULL_CYCLES definitions */
#define LP_NN_MSS_STRF_FULL_CYCLES__STRF_FULL_CYCLES_POS                            0
#define LP_NN_MSS_STRF_FULL_CYCLES__STRF_FULL_CYCLES_WIDTH                          20
#define LP_NN_MSS_STRF_FULL_CYCLES__STRF_FULL_CYCLES_MASK                           (0xfffff << LP_NN_MSS_STRF_FULL_CYCLES__STRF_FULL_CYCLES_POS)
#define LP_NN_MSS_STRF_FULL_CYCLES__STRF_FULL_CYCLES_SET(x)                         (((x) & 0xfffff ) << LP_NN_MSS_STRF_FULL_CYCLES__STRF_FULL_CYCLES_POS)
#define LP_NN_MSS_STRF_FULL_CYCLES__STRF_FULL_CYCLES_CLEAR                          (~LP_NN_MSS_STRF_FULL_CYCLES__STRF_FULL_CYCLES_MASK)
#define LP_NN_MSS_STRF_FULL_CYCLES__STRF_FULL_CYCLES_RESET                          0x0


/* Register NN_MSS_TSKQ_FULL_CYCLES*/
#define LP_NN_MSS_TSKQ_FULL_CYCLES_OFFSET                                           0x2014C
#define LP_NN_MSS_TSKQ_FULL_CYCLES_SIZE                                             32
#define LP_NN_MSS_TSKQ_FULL_CYCLES_RESET                                            0x0

/* Fields for register NN_MSS_TSKQ_FULL_CYCLES */

/* Field TSKQ_FULL_CYCLES definitions */
#define LP_NN_MSS_TSKQ_FULL_CYCLES__TSKQ_FULL_CYCLES_POS                            0
#define LP_NN_MSS_TSKQ_FULL_CYCLES__TSKQ_FULL_CYCLES_WIDTH                          20
#define LP_NN_MSS_TSKQ_FULL_CYCLES__TSKQ_FULL_CYCLES_MASK                           (0xfffff << LP_NN_MSS_TSKQ_FULL_CYCLES__TSKQ_FULL_CYCLES_POS)
#define LP_NN_MSS_TSKQ_FULL_CYCLES__TSKQ_FULL_CYCLES_SET(x)                         (((x) & 0xfffff ) << LP_NN_MSS_TSKQ_FULL_CYCLES__TSKQ_FULL_CYCLES_POS)
#define LP_NN_MSS_TSKQ_FULL_CYCLES__TSKQ_FULL_CYCLES_CLEAR                          (~LP_NN_MSS_TSKQ_FULL_CYCLES__TSKQ_FULL_CYCLES_MASK)
#define LP_NN_MSS_TSKQ_FULL_CYCLES__TSKQ_FULL_CYCLES_RESET                          0x0


/* Register NN_MSS_AHB_RD_RJCT_CYCLES*/
#define LP_NN_MSS_AHB_RD_RJCT_CYCLES_OFFSET                                         0x20150
#define LP_NN_MSS_AHB_RD_RJCT_CYCLES_SIZE                                           32
#define LP_NN_MSS_AHB_RD_RJCT_CYCLES_RESET                                          0x0

/* Fields for register NN_MSS_AHB_RD_RJCT_CYCLES */

/* Field AHB_RD_RJCT_CYCLES definitions */
#define LP_NN_MSS_AHB_RD_RJCT_CYCLES__AHB_RD_RJCT_CYCLES_POS                        0
#define LP_NN_MSS_AHB_RD_RJCT_CYCLES__AHB_RD_RJCT_CYCLES_WIDTH                      20
#define LP_NN_MSS_AHB_RD_RJCT_CYCLES__AHB_RD_RJCT_CYCLES_MASK                       (0xfffff << LP_NN_MSS_AHB_RD_RJCT_CYCLES__AHB_RD_RJCT_CYCLES_POS)
#define LP_NN_MSS_AHB_RD_RJCT_CYCLES__AHB_RD_RJCT_CYCLES_SET(x)                     (((x) & 0xfffff ) << LP_NN_MSS_AHB_RD_RJCT_CYCLES__AHB_RD_RJCT_CYCLES_POS)
#define LP_NN_MSS_AHB_RD_RJCT_CYCLES__AHB_RD_RJCT_CYCLES_CLEAR                      (~LP_NN_MSS_AHB_RD_RJCT_CYCLES__AHB_RD_RJCT_CYCLES_MASK)
#define LP_NN_MSS_AHB_RD_RJCT_CYCLES__AHB_RD_RJCT_CYCLES_RESET                      0x0


/* Register NN_MSS_AHB_WR_RJCT_CYCLES*/
#define LP_NN_MSS_AHB_WR_RJCT_CYCLES_OFFSET                                         0x20154
#define LP_NN_MSS_AHB_WR_RJCT_CYCLES_SIZE                                           32
#define LP_NN_MSS_AHB_WR_RJCT_CYCLES_RESET                                          0x0

/* Fields for register NN_MSS_AHB_WR_RJCT_CYCLES */

/* Field AHB_WR_RJCT_CYCLES definitions */
#define LP_NN_MSS_AHB_WR_RJCT_CYCLES__AHB_WR_RJCT_CYCLES_POS                        0
#define LP_NN_MSS_AHB_WR_RJCT_CYCLES__AHB_WR_RJCT_CYCLES_WIDTH                      20
#define LP_NN_MSS_AHB_WR_RJCT_CYCLES__AHB_WR_RJCT_CYCLES_MASK                       (0xfffff << LP_NN_MSS_AHB_WR_RJCT_CYCLES__AHB_WR_RJCT_CYCLES_POS)
#define LP_NN_MSS_AHB_WR_RJCT_CYCLES__AHB_WR_RJCT_CYCLES_SET(x)                     (((x) & 0xfffff ) << LP_NN_MSS_AHB_WR_RJCT_CYCLES__AHB_WR_RJCT_CYCLES_POS)
#define LP_NN_MSS_AHB_WR_RJCT_CYCLES__AHB_WR_RJCT_CYCLES_CLEAR                      (~LP_NN_MSS_AHB_WR_RJCT_CYCLES__AHB_WR_RJCT_CYCLES_MASK)
#define LP_NN_MSS_AHB_WR_RJCT_CYCLES__AHB_WR_RJCT_CYCLES_RESET                      0x0


/* Register NN_MSS_AHB_WR_BYTES*/
#define LP_NN_MSS_AHB_WR_BYTES_OFFSET                                               0x20158
#define LP_NN_MSS_AHB_WR_BYTES_SIZE                                                 32
#define LP_NN_MSS_AHB_WR_BYTES_RESET                                                0x0

/* Fields for register NN_MSS_AHB_WR_BYTES */

/* Field AHB_WR_BYTES definitions */
#define LP_NN_MSS_AHB_WR_BYTES__AHB_WR_BYTES_POS                                    0
#define LP_NN_MSS_AHB_WR_BYTES__AHB_WR_BYTES_WIDTH                                  24
#define LP_NN_MSS_AHB_WR_BYTES__AHB_WR_BYTES_MASK                                   (0xffffff << LP_NN_MSS_AHB_WR_BYTES__AHB_WR_BYTES_POS)
#define LP_NN_MSS_AHB_WR_BYTES__AHB_WR_BYTES_SET(x)                                 (((x) & 0xffffff ) << LP_NN_MSS_AHB_WR_BYTES__AHB_WR_BYTES_POS)
#define LP_NN_MSS_AHB_WR_BYTES__AHB_WR_BYTES_CLEAR                                  (~LP_NN_MSS_AHB_WR_BYTES__AHB_WR_BYTES_MASK)
#define LP_NN_MSS_AHB_WR_BYTES__AHB_WR_BYTES_RESET                                  0x0


/* Register NN_MSS_TENSST_0_PF_Z_STATE*/
#define LP_NN_MSS_TENSST_0_PF_Z_STATE_OFFSET                                        0x20200
#define LP_NN_MSS_TENSST_0_PF_Z_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_0_PF_Z_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_0_PF_Z_STATE */

/* Field PF_LAST_Z definitions */
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_LAST_Z_POS                                0
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_LAST_Z_WIDTH                              11
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_LAST_Z_MASK                               (0x7ff << LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_LAST_Z_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_LAST_Z_CLEAR                              (~LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_LAST_Z_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_0_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_0_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_0_PF_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_ALLOC_Z_POS                               16
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_ALLOC_Z_WIDTH                             11
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_ALLOC_Z_MASK                              (0x7ff << LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_ALLOC_Z_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_ALLOC_Z_CLEAR                             (~LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_0_PF_Z_STATE__PF_ALLOC_Z_RESET                             0x0


/* Register NN_MSS_TENSST_0_PF_X_STATE*/
#define LP_NN_MSS_TENSST_0_PF_X_STATE_OFFSET                                        0x20204
#define LP_NN_MSS_TENSST_0_PF_X_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_0_PF_X_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_0_PF_X_STATE */

/* Field PF_LAST_X definitions */
#define LP_NN_MSS_TENSST_0_PF_X_STATE__PF_LAST_X_POS                                0
#define LP_NN_MSS_TENSST_0_PF_X_STATE__PF_LAST_X_WIDTH                              11
#define LP_NN_MSS_TENSST_0_PF_X_STATE__PF_LAST_X_MASK                               (0x7ff << LP_NN_MSS_TENSST_0_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_0_PF_X_STATE__PF_LAST_X_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_0_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_0_PF_X_STATE__PF_LAST_X_CLEAR                              (~LP_NN_MSS_TENSST_0_PF_X_STATE__PF_LAST_X_MASK)
#define LP_NN_MSS_TENSST_0_PF_X_STATE__PF_LAST_X_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_0_PF_X_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_0_PF_X_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_0_PF_X_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_0_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_0_PF_X_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_0_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_0_PF_X_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_0_PF_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_0_PF_X_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_0_PF_X_STATE__PF_ALLOC_X_POS                               16
#define LP_NN_MSS_TENSST_0_PF_X_STATE__PF_ALLOC_X_WIDTH                             11
#define LP_NN_MSS_TENSST_0_PF_X_STATE__PF_ALLOC_X_MASK                              (0x7ff << LP_NN_MSS_TENSST_0_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_0_PF_X_STATE__PF_ALLOC_X_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_0_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_0_PF_X_STATE__PF_ALLOC_X_CLEAR                             (~LP_NN_MSS_TENSST_0_PF_X_STATE__PF_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_0_PF_X_STATE__PF_ALLOC_X_RESET                             0x0


/* Register NN_MSS_TENSST_0_PF_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_0_PF_LAST_PLANE_STATE_OFFSET                               0x20208
#define LP_NN_MSS_TENSST_0_PF_LAST_PLANE_STATE_SIZE                                 32
#define LP_NN_MSS_TENSST_0_PF_LAST_PLANE_STATE_RESET                                0x0

/* Fields for register NN_MSS_TENSST_0_PF_LAST_PLANE_STATE */

/* Field PF_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_0_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS              0
#define LP_NN_MSS_TENSST_0_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_WIDTH            24
#define LP_NN_MSS_TENSST_0_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK             (0xffffff << LP_NN_MSS_TENSST_0_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_0_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_SET(x)           (((x) & 0xffffff ) << LP_NN_MSS_TENSST_0_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_0_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_CLEAR            (~LP_NN_MSS_TENSST_0_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_0_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_RESET            0x0


/* Register NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE_OFFSET                              0x2020C
#define LP_NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE */

/* Field PF_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_WIDTH          15
#define LP_NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK           (0x7fff << LP_NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_SET(x)         (((x) & 0x7fff ) << LP_NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_0_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_0_ENG_Z_STATE*/
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE_OFFSET                                       0x20210
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_0_ENG_Z_STATE */

/* Field ENG_LAST_Z definitions */
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_LAST_Z_POS                              0
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_LAST_Z_WIDTH                            11
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_LAST_Z_MASK                             (0x7ff << LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_LAST_Z_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_LAST_Z_CLEAR                            (~LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_LAST_Z_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_0_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_0_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_0_ENG_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_ALLOC_Z_POS                             16
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_ALLOC_Z_WIDTH                           11
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_ALLOC_Z_MASK                            (0x7ff << LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_ALLOC_Z_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_ALLOC_Z_CLEAR                           (~LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_0_ENG_Z_STATE__ENG_ALLOC_Z_RESET                           0x0


/* Register NN_MSS_TENSST_0_ENG_X_STATE*/
#define LP_NN_MSS_TENSST_0_ENG_X_STATE_OFFSET                                       0x20214
#define LP_NN_MSS_TENSST_0_ENG_X_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_0_ENG_X_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_0_ENG_X_STATE */

/* Field ENG_LAST_X definitions */
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_LAST_X_POS                              0
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_LAST_X_WIDTH                            11
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_LAST_X_MASK                             (0x7ff << LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_LAST_X_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_LAST_X_CLEAR                            (~LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_LAST_X_MASK)
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_LAST_X_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_0_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_0_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_0_ENG_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_ALLOC_X_POS                             16
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_ALLOC_X_WIDTH                           11
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_ALLOC_X_MASK                            (0x7ff << LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_ALLOC_X_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_ALLOC_X_CLEAR                           (~LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_0_ENG_X_STATE__ENG_ALLOC_X_RESET                           0x0


/* Register NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE_OFFSET                              0x20218
#define LP_NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE */

/* Field ENG_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_WIDTH          24
#define LP_NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK           (0xffffff << LP_NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_SET(x)         (((x) & 0xffffff ) << LP_NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_0_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE_OFFSET                             0x2021C
#define LP_NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE_SIZE                               32
#define LP_NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE_RESET                              0x0

/* Fields for register NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE */

/* Field ENG_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS          0
#define LP_NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_WIDTH        15
#define LP_NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK         (0x7fff << LP_NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_SET(x)       (((x) & 0x7fff ) << LP_NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_CLEAR        (~LP_NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_0_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_RESET        0x0


/* Register NN_MSS_TENSST_0_PF_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_0_PF_ACCESS_CNT_OFFSET                                     0x20220
#define LP_NN_MSS_TENSST_0_PF_ACCESS_CNT_SIZE                                       32
#define LP_NN_MSS_TENSST_0_PF_ACCESS_CNT_RESET                                      0x0

/* Fields for register NN_MSS_TENSST_0_PF_ACCESS_CNT */

/* Field PF_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_0_PF_ACCESS_CNT__PF_ACCESS_CNT_POS                         0
#define LP_NN_MSS_TENSST_0_PF_ACCESS_CNT__PF_ACCESS_CNT_WIDTH                       20
#define LP_NN_MSS_TENSST_0_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK                        (0xfffff << LP_NN_MSS_TENSST_0_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_0_PF_ACCESS_CNT__PF_ACCESS_CNT_SET(x)                      (((x) & 0xfffff ) << LP_NN_MSS_TENSST_0_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_0_PF_ACCESS_CNT__PF_ACCESS_CNT_CLEAR                       (~LP_NN_MSS_TENSST_0_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_0_PF_ACCESS_CNT__PF_ACCESS_CNT_RESET                       0x0


/* Register NN_MSS_TENSST_0_PF_MISS_CNT*/
#define LP_NN_MSS_TENSST_0_PF_MISS_CNT_OFFSET                                       0x20224
#define LP_NN_MSS_TENSST_0_PF_MISS_CNT_SIZE                                         32
#define LP_NN_MSS_TENSST_0_PF_MISS_CNT_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_0_PF_MISS_CNT */

/* Field PF_MISS_CNT definitions */
#define LP_NN_MSS_TENSST_0_PF_MISS_CNT__PF_MISS_CNT_POS                             0
#define LP_NN_MSS_TENSST_0_PF_MISS_CNT__PF_MISS_CNT_WIDTH                           20
#define LP_NN_MSS_TENSST_0_PF_MISS_CNT__PF_MISS_CNT_MASK                            (0xfffff << LP_NN_MSS_TENSST_0_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_0_PF_MISS_CNT__PF_MISS_CNT_SET(x)                          (((x) & 0xfffff ) << LP_NN_MSS_TENSST_0_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_0_PF_MISS_CNT__PF_MISS_CNT_CLEAR                           (~LP_NN_MSS_TENSST_0_PF_MISS_CNT__PF_MISS_CNT_MASK)
#define LP_NN_MSS_TENSST_0_PF_MISS_CNT__PF_MISS_CNT_RESET                           0x0


/* Register NN_MSS_TENSST_0_ENG_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_0_ENG_ACCESS_CNT_OFFSET                                    0x20228
#define LP_NN_MSS_TENSST_0_ENG_ACCESS_CNT_SIZE                                      32
#define LP_NN_MSS_TENSST_0_ENG_ACCESS_CNT_RESET                                     0x0

/* Fields for register NN_MSS_TENSST_0_ENG_ACCESS_CNT */

/* Field ENG_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_0_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS                       0
#define LP_NN_MSS_TENSST_0_ENG_ACCESS_CNT__ENG_ACCESS_CNT_WIDTH                     20
#define LP_NN_MSS_TENSST_0_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK                      (0xfffff << LP_NN_MSS_TENSST_0_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_0_ENG_ACCESS_CNT__ENG_ACCESS_CNT_SET(x)                    (((x) & 0xfffff ) << LP_NN_MSS_TENSST_0_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_0_ENG_ACCESS_CNT__ENG_ACCESS_CNT_CLEAR                     (~LP_NN_MSS_TENSST_0_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_0_ENG_ACCESS_CNT__ENG_ACCESS_CNT_RESET                     0x0


/* Register NN_MSS_TENSST_0_ENG_WAIT_CYCLES*/
#define LP_NN_MSS_TENSST_0_ENG_WAIT_CYCLES_OFFSET                                   0x2022C
#define LP_NN_MSS_TENSST_0_ENG_WAIT_CYCLES_SIZE                                     32
#define LP_NN_MSS_TENSST_0_ENG_WAIT_CYCLES_RESET                                    0x0

/* Fields for register NN_MSS_TENSST_0_ENG_WAIT_CYCLES */

/* Field ENG_WAIT_CYCLES definitions */
#define LP_NN_MSS_TENSST_0_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS                     0
#define LP_NN_MSS_TENSST_0_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_WIDTH                   20
#define LP_NN_MSS_TENSST_0_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK                    (0xfffff << LP_NN_MSS_TENSST_0_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_0_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_SET(x)                  (((x) & 0xfffff ) << LP_NN_MSS_TENSST_0_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_0_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_CLEAR                   (~LP_NN_MSS_TENSST_0_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK)
#define LP_NN_MSS_TENSST_0_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_RESET                   0x0


/* Register NN_MSS_TENSST_0_AHB_RD_BYTES*/
#define LP_NN_MSS_TENSST_0_AHB_RD_BYTES_OFFSET                                      0x2023C
#define LP_NN_MSS_TENSST_0_AHB_RD_BYTES_SIZE                                        32
#define LP_NN_MSS_TENSST_0_AHB_RD_BYTES_RESET                                       0x0

/* Fields for register NN_MSS_TENSST_0_AHB_RD_BYTES */

/* Field AHB_RD_BYTES definitions */
#define LP_NN_MSS_TENSST_0_AHB_RD_BYTES__AHB_RD_BYTES_POS                           0
#define LP_NN_MSS_TENSST_0_AHB_RD_BYTES__AHB_RD_BYTES_WIDTH                         24
#define LP_NN_MSS_TENSST_0_AHB_RD_BYTES__AHB_RD_BYTES_MASK                          (0xffffff << LP_NN_MSS_TENSST_0_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_0_AHB_RD_BYTES__AHB_RD_BYTES_SET(x)                        (((x) & 0xffffff ) << LP_NN_MSS_TENSST_0_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_0_AHB_RD_BYTES__AHB_RD_BYTES_CLEAR                         (~LP_NN_MSS_TENSST_0_AHB_RD_BYTES__AHB_RD_BYTES_MASK)
#define LP_NN_MSS_TENSST_0_AHB_RD_BYTES__AHB_RD_BYTES_RESET                         0x0


/* Register NN_MSS_TENSST_1_PF_Z_STATE*/
#define LP_NN_MSS_TENSST_1_PF_Z_STATE_OFFSET                                        0x20240
#define LP_NN_MSS_TENSST_1_PF_Z_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_1_PF_Z_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_1_PF_Z_STATE */

/* Field PF_LAST_Z definitions */
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_LAST_Z_POS                                0
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_LAST_Z_WIDTH                              11
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_LAST_Z_MASK                               (0x7ff << LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_LAST_Z_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_LAST_Z_CLEAR                              (~LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_LAST_Z_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_1_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_1_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_1_PF_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_ALLOC_Z_POS                               16
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_ALLOC_Z_WIDTH                             11
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_ALLOC_Z_MASK                              (0x7ff << LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_ALLOC_Z_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_ALLOC_Z_CLEAR                             (~LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_1_PF_Z_STATE__PF_ALLOC_Z_RESET                             0x0


/* Register NN_MSS_TENSST_1_PF_X_STATE*/
#define LP_NN_MSS_TENSST_1_PF_X_STATE_OFFSET                                        0x20244
#define LP_NN_MSS_TENSST_1_PF_X_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_1_PF_X_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_1_PF_X_STATE */

/* Field PF_LAST_X definitions */
#define LP_NN_MSS_TENSST_1_PF_X_STATE__PF_LAST_X_POS                                0
#define LP_NN_MSS_TENSST_1_PF_X_STATE__PF_LAST_X_WIDTH                              11
#define LP_NN_MSS_TENSST_1_PF_X_STATE__PF_LAST_X_MASK                               (0x7ff << LP_NN_MSS_TENSST_1_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_1_PF_X_STATE__PF_LAST_X_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_1_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_1_PF_X_STATE__PF_LAST_X_CLEAR                              (~LP_NN_MSS_TENSST_1_PF_X_STATE__PF_LAST_X_MASK)
#define LP_NN_MSS_TENSST_1_PF_X_STATE__PF_LAST_X_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_1_PF_X_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_1_PF_X_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_1_PF_X_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_1_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_1_PF_X_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_1_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_1_PF_X_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_1_PF_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_1_PF_X_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_1_PF_X_STATE__PF_ALLOC_X_POS                               16
#define LP_NN_MSS_TENSST_1_PF_X_STATE__PF_ALLOC_X_WIDTH                             11
#define LP_NN_MSS_TENSST_1_PF_X_STATE__PF_ALLOC_X_MASK                              (0x7ff << LP_NN_MSS_TENSST_1_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_1_PF_X_STATE__PF_ALLOC_X_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_1_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_1_PF_X_STATE__PF_ALLOC_X_CLEAR                             (~LP_NN_MSS_TENSST_1_PF_X_STATE__PF_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_1_PF_X_STATE__PF_ALLOC_X_RESET                             0x0


/* Register NN_MSS_TENSST_1_PF_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_1_PF_LAST_PLANE_STATE_OFFSET                               0x20248
#define LP_NN_MSS_TENSST_1_PF_LAST_PLANE_STATE_SIZE                                 32
#define LP_NN_MSS_TENSST_1_PF_LAST_PLANE_STATE_RESET                                0x0

/* Fields for register NN_MSS_TENSST_1_PF_LAST_PLANE_STATE */

/* Field PF_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_1_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS              0
#define LP_NN_MSS_TENSST_1_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_WIDTH            24
#define LP_NN_MSS_TENSST_1_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK             (0xffffff << LP_NN_MSS_TENSST_1_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_1_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_SET(x)           (((x) & 0xffffff ) << LP_NN_MSS_TENSST_1_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_1_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_CLEAR            (~LP_NN_MSS_TENSST_1_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_1_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_RESET            0x0


/* Register NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE_OFFSET                              0x2024C
#define LP_NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE */

/* Field PF_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_WIDTH          15
#define LP_NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK           (0x7fff << LP_NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_SET(x)         (((x) & 0x7fff ) << LP_NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_1_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_1_ENG_Z_STATE*/
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE_OFFSET                                       0x20250
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_1_ENG_Z_STATE */

/* Field ENG_LAST_Z definitions */
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_LAST_Z_POS                              0
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_LAST_Z_WIDTH                            11
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_LAST_Z_MASK                             (0x7ff << LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_LAST_Z_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_LAST_Z_CLEAR                            (~LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_LAST_Z_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_1_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_1_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_1_ENG_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_ALLOC_Z_POS                             16
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_ALLOC_Z_WIDTH                           11
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_ALLOC_Z_MASK                            (0x7ff << LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_ALLOC_Z_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_ALLOC_Z_CLEAR                           (~LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_1_ENG_Z_STATE__ENG_ALLOC_Z_RESET                           0x0


/* Register NN_MSS_TENSST_1_ENG_X_STATE*/
#define LP_NN_MSS_TENSST_1_ENG_X_STATE_OFFSET                                       0x20254
#define LP_NN_MSS_TENSST_1_ENG_X_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_1_ENG_X_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_1_ENG_X_STATE */

/* Field ENG_LAST_X definitions */
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_LAST_X_POS                              0
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_LAST_X_WIDTH                            11
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_LAST_X_MASK                             (0x7ff << LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_LAST_X_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_LAST_X_CLEAR                            (~LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_LAST_X_MASK)
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_LAST_X_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_1_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_1_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_1_ENG_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_ALLOC_X_POS                             16
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_ALLOC_X_WIDTH                           11
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_ALLOC_X_MASK                            (0x7ff << LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_ALLOC_X_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_ALLOC_X_CLEAR                           (~LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_1_ENG_X_STATE__ENG_ALLOC_X_RESET                           0x0


/* Register NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE_OFFSET                              0x20258
#define LP_NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE */

/* Field ENG_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_WIDTH          24
#define LP_NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK           (0xffffff << LP_NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_SET(x)         (((x) & 0xffffff ) << LP_NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_1_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE_OFFSET                             0x2025C
#define LP_NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE_SIZE                               32
#define LP_NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE_RESET                              0x0

/* Fields for register NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE */

/* Field ENG_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS          0
#define LP_NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_WIDTH        15
#define LP_NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK         (0x7fff << LP_NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_SET(x)       (((x) & 0x7fff ) << LP_NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_CLEAR        (~LP_NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_1_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_RESET        0x0


/* Register NN_MSS_TENSST_1_PF_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_1_PF_ACCESS_CNT_OFFSET                                     0x20260
#define LP_NN_MSS_TENSST_1_PF_ACCESS_CNT_SIZE                                       32
#define LP_NN_MSS_TENSST_1_PF_ACCESS_CNT_RESET                                      0x0

/* Fields for register NN_MSS_TENSST_1_PF_ACCESS_CNT */

/* Field PF_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_1_PF_ACCESS_CNT__PF_ACCESS_CNT_POS                         0
#define LP_NN_MSS_TENSST_1_PF_ACCESS_CNT__PF_ACCESS_CNT_WIDTH                       20
#define LP_NN_MSS_TENSST_1_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK                        (0xfffff << LP_NN_MSS_TENSST_1_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_1_PF_ACCESS_CNT__PF_ACCESS_CNT_SET(x)                      (((x) & 0xfffff ) << LP_NN_MSS_TENSST_1_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_1_PF_ACCESS_CNT__PF_ACCESS_CNT_CLEAR                       (~LP_NN_MSS_TENSST_1_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_1_PF_ACCESS_CNT__PF_ACCESS_CNT_RESET                       0x0


/* Register NN_MSS_TENSST_1_PF_MISS_CNT*/
#define LP_NN_MSS_TENSST_1_PF_MISS_CNT_OFFSET                                       0x20264
#define LP_NN_MSS_TENSST_1_PF_MISS_CNT_SIZE                                         32
#define LP_NN_MSS_TENSST_1_PF_MISS_CNT_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_1_PF_MISS_CNT */

/* Field PF_MISS_CNT definitions */
#define LP_NN_MSS_TENSST_1_PF_MISS_CNT__PF_MISS_CNT_POS                             0
#define LP_NN_MSS_TENSST_1_PF_MISS_CNT__PF_MISS_CNT_WIDTH                           20
#define LP_NN_MSS_TENSST_1_PF_MISS_CNT__PF_MISS_CNT_MASK                            (0xfffff << LP_NN_MSS_TENSST_1_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_1_PF_MISS_CNT__PF_MISS_CNT_SET(x)                          (((x) & 0xfffff ) << LP_NN_MSS_TENSST_1_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_1_PF_MISS_CNT__PF_MISS_CNT_CLEAR                           (~LP_NN_MSS_TENSST_1_PF_MISS_CNT__PF_MISS_CNT_MASK)
#define LP_NN_MSS_TENSST_1_PF_MISS_CNT__PF_MISS_CNT_RESET                           0x0


/* Register NN_MSS_TENSST_1_ENG_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_1_ENG_ACCESS_CNT_OFFSET                                    0x20268
#define LP_NN_MSS_TENSST_1_ENG_ACCESS_CNT_SIZE                                      32
#define LP_NN_MSS_TENSST_1_ENG_ACCESS_CNT_RESET                                     0x0

/* Fields for register NN_MSS_TENSST_1_ENG_ACCESS_CNT */

/* Field ENG_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_1_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS                       0
#define LP_NN_MSS_TENSST_1_ENG_ACCESS_CNT__ENG_ACCESS_CNT_WIDTH                     20
#define LP_NN_MSS_TENSST_1_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK                      (0xfffff << LP_NN_MSS_TENSST_1_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_1_ENG_ACCESS_CNT__ENG_ACCESS_CNT_SET(x)                    (((x) & 0xfffff ) << LP_NN_MSS_TENSST_1_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_1_ENG_ACCESS_CNT__ENG_ACCESS_CNT_CLEAR                     (~LP_NN_MSS_TENSST_1_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_1_ENG_ACCESS_CNT__ENG_ACCESS_CNT_RESET                     0x0


/* Register NN_MSS_TENSST_1_ENG_WAIT_CYCLES*/
#define LP_NN_MSS_TENSST_1_ENG_WAIT_CYCLES_OFFSET                                   0x2026C
#define LP_NN_MSS_TENSST_1_ENG_WAIT_CYCLES_SIZE                                     32
#define LP_NN_MSS_TENSST_1_ENG_WAIT_CYCLES_RESET                                    0x0

/* Fields for register NN_MSS_TENSST_1_ENG_WAIT_CYCLES */

/* Field ENG_WAIT_CYCLES definitions */
#define LP_NN_MSS_TENSST_1_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS                     0
#define LP_NN_MSS_TENSST_1_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_WIDTH                   20
#define LP_NN_MSS_TENSST_1_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK                    (0xfffff << LP_NN_MSS_TENSST_1_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_1_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_SET(x)                  (((x) & 0xfffff ) << LP_NN_MSS_TENSST_1_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_1_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_CLEAR                   (~LP_NN_MSS_TENSST_1_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK)
#define LP_NN_MSS_TENSST_1_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_RESET                   0x0


/* Register NN_MSS_TENSST_1_AHB_RD_BYTES*/
#define LP_NN_MSS_TENSST_1_AHB_RD_BYTES_OFFSET                                      0x2027C
#define LP_NN_MSS_TENSST_1_AHB_RD_BYTES_SIZE                                        32
#define LP_NN_MSS_TENSST_1_AHB_RD_BYTES_RESET                                       0x0

/* Fields for register NN_MSS_TENSST_1_AHB_RD_BYTES */

/* Field AHB_RD_BYTES definitions */
#define LP_NN_MSS_TENSST_1_AHB_RD_BYTES__AHB_RD_BYTES_POS                           0
#define LP_NN_MSS_TENSST_1_AHB_RD_BYTES__AHB_RD_BYTES_WIDTH                         24
#define LP_NN_MSS_TENSST_1_AHB_RD_BYTES__AHB_RD_BYTES_MASK                          (0xffffff << LP_NN_MSS_TENSST_1_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_1_AHB_RD_BYTES__AHB_RD_BYTES_SET(x)                        (((x) & 0xffffff ) << LP_NN_MSS_TENSST_1_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_1_AHB_RD_BYTES__AHB_RD_BYTES_CLEAR                         (~LP_NN_MSS_TENSST_1_AHB_RD_BYTES__AHB_RD_BYTES_MASK)
#define LP_NN_MSS_TENSST_1_AHB_RD_BYTES__AHB_RD_BYTES_RESET                         0x0


/* Register NN_MSS_TENSST_2_PF_Z_STATE*/
#define LP_NN_MSS_TENSST_2_PF_Z_STATE_OFFSET                                        0x20280
#define LP_NN_MSS_TENSST_2_PF_Z_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_2_PF_Z_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_2_PF_Z_STATE */

/* Field PF_LAST_Z definitions */
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_LAST_Z_POS                                0
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_LAST_Z_WIDTH                              11
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_LAST_Z_MASK                               (0x7ff << LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_LAST_Z_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_LAST_Z_CLEAR                              (~LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_LAST_Z_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_2_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_2_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_2_PF_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_ALLOC_Z_POS                               16
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_ALLOC_Z_WIDTH                             11
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_ALLOC_Z_MASK                              (0x7ff << LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_ALLOC_Z_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_ALLOC_Z_CLEAR                             (~LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_2_PF_Z_STATE__PF_ALLOC_Z_RESET                             0x0


/* Register NN_MSS_TENSST_2_PF_X_STATE*/
#define LP_NN_MSS_TENSST_2_PF_X_STATE_OFFSET                                        0x20284
#define LP_NN_MSS_TENSST_2_PF_X_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_2_PF_X_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_2_PF_X_STATE */

/* Field PF_LAST_X definitions */
#define LP_NN_MSS_TENSST_2_PF_X_STATE__PF_LAST_X_POS                                0
#define LP_NN_MSS_TENSST_2_PF_X_STATE__PF_LAST_X_WIDTH                              11
#define LP_NN_MSS_TENSST_2_PF_X_STATE__PF_LAST_X_MASK                               (0x7ff << LP_NN_MSS_TENSST_2_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_2_PF_X_STATE__PF_LAST_X_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_2_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_2_PF_X_STATE__PF_LAST_X_CLEAR                              (~LP_NN_MSS_TENSST_2_PF_X_STATE__PF_LAST_X_MASK)
#define LP_NN_MSS_TENSST_2_PF_X_STATE__PF_LAST_X_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_2_PF_X_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_2_PF_X_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_2_PF_X_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_2_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_2_PF_X_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_2_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_2_PF_X_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_2_PF_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_2_PF_X_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_2_PF_X_STATE__PF_ALLOC_X_POS                               16
#define LP_NN_MSS_TENSST_2_PF_X_STATE__PF_ALLOC_X_WIDTH                             11
#define LP_NN_MSS_TENSST_2_PF_X_STATE__PF_ALLOC_X_MASK                              (0x7ff << LP_NN_MSS_TENSST_2_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_2_PF_X_STATE__PF_ALLOC_X_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_2_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_2_PF_X_STATE__PF_ALLOC_X_CLEAR                             (~LP_NN_MSS_TENSST_2_PF_X_STATE__PF_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_2_PF_X_STATE__PF_ALLOC_X_RESET                             0x0


/* Register NN_MSS_TENSST_2_PF_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_2_PF_LAST_PLANE_STATE_OFFSET                               0x20288
#define LP_NN_MSS_TENSST_2_PF_LAST_PLANE_STATE_SIZE                                 32
#define LP_NN_MSS_TENSST_2_PF_LAST_PLANE_STATE_RESET                                0x0

/* Fields for register NN_MSS_TENSST_2_PF_LAST_PLANE_STATE */

/* Field PF_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_2_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS              0
#define LP_NN_MSS_TENSST_2_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_WIDTH            24
#define LP_NN_MSS_TENSST_2_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK             (0xffffff << LP_NN_MSS_TENSST_2_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_2_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_SET(x)           (((x) & 0xffffff ) << LP_NN_MSS_TENSST_2_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_2_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_CLEAR            (~LP_NN_MSS_TENSST_2_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_2_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_RESET            0x0


/* Register NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE_OFFSET                              0x2028C
#define LP_NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE */

/* Field PF_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_WIDTH          15
#define LP_NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK           (0x7fff << LP_NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_SET(x)         (((x) & 0x7fff ) << LP_NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_2_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_2_ENG_Z_STATE*/
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE_OFFSET                                       0x20290
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_2_ENG_Z_STATE */

/* Field ENG_LAST_Z definitions */
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_LAST_Z_POS                              0
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_LAST_Z_WIDTH                            11
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_LAST_Z_MASK                             (0x7ff << LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_LAST_Z_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_LAST_Z_CLEAR                            (~LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_LAST_Z_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_2_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_2_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_2_ENG_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_ALLOC_Z_POS                             16
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_ALLOC_Z_WIDTH                           11
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_ALLOC_Z_MASK                            (0x7ff << LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_ALLOC_Z_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_ALLOC_Z_CLEAR                           (~LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_2_ENG_Z_STATE__ENG_ALLOC_Z_RESET                           0x0


/* Register NN_MSS_TENSST_2_ENG_X_STATE*/
#define LP_NN_MSS_TENSST_2_ENG_X_STATE_OFFSET                                       0x20294
#define LP_NN_MSS_TENSST_2_ENG_X_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_2_ENG_X_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_2_ENG_X_STATE */

/* Field ENG_LAST_X definitions */
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_LAST_X_POS                              0
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_LAST_X_WIDTH                            11
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_LAST_X_MASK                             (0x7ff << LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_LAST_X_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_LAST_X_CLEAR                            (~LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_LAST_X_MASK)
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_LAST_X_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_2_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_2_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_2_ENG_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_ALLOC_X_POS                             16
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_ALLOC_X_WIDTH                           11
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_ALLOC_X_MASK                            (0x7ff << LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_ALLOC_X_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_ALLOC_X_CLEAR                           (~LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_2_ENG_X_STATE__ENG_ALLOC_X_RESET                           0x0


/* Register NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE_OFFSET                              0x20298
#define LP_NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE */

/* Field ENG_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_WIDTH          24
#define LP_NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK           (0xffffff << LP_NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_SET(x)         (((x) & 0xffffff ) << LP_NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_2_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE_OFFSET                             0x2029C
#define LP_NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE_SIZE                               32
#define LP_NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE_RESET                              0x0

/* Fields for register NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE */

/* Field ENG_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS          0
#define LP_NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_WIDTH        15
#define LP_NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK         (0x7fff << LP_NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_SET(x)       (((x) & 0x7fff ) << LP_NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_CLEAR        (~LP_NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_2_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_RESET        0x0


/* Register NN_MSS_TENSST_2_PF_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_2_PF_ACCESS_CNT_OFFSET                                     0x202A0
#define LP_NN_MSS_TENSST_2_PF_ACCESS_CNT_SIZE                                       32
#define LP_NN_MSS_TENSST_2_PF_ACCESS_CNT_RESET                                      0x0

/* Fields for register NN_MSS_TENSST_2_PF_ACCESS_CNT */

/* Field PF_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_2_PF_ACCESS_CNT__PF_ACCESS_CNT_POS                         0
#define LP_NN_MSS_TENSST_2_PF_ACCESS_CNT__PF_ACCESS_CNT_WIDTH                       20
#define LP_NN_MSS_TENSST_2_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK                        (0xfffff << LP_NN_MSS_TENSST_2_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_2_PF_ACCESS_CNT__PF_ACCESS_CNT_SET(x)                      (((x) & 0xfffff ) << LP_NN_MSS_TENSST_2_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_2_PF_ACCESS_CNT__PF_ACCESS_CNT_CLEAR                       (~LP_NN_MSS_TENSST_2_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_2_PF_ACCESS_CNT__PF_ACCESS_CNT_RESET                       0x0


/* Register NN_MSS_TENSST_2_PF_MISS_CNT*/
#define LP_NN_MSS_TENSST_2_PF_MISS_CNT_OFFSET                                       0x202A4
#define LP_NN_MSS_TENSST_2_PF_MISS_CNT_SIZE                                         32
#define LP_NN_MSS_TENSST_2_PF_MISS_CNT_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_2_PF_MISS_CNT */

/* Field PF_MISS_CNT definitions */
#define LP_NN_MSS_TENSST_2_PF_MISS_CNT__PF_MISS_CNT_POS                             0
#define LP_NN_MSS_TENSST_2_PF_MISS_CNT__PF_MISS_CNT_WIDTH                           20
#define LP_NN_MSS_TENSST_2_PF_MISS_CNT__PF_MISS_CNT_MASK                            (0xfffff << LP_NN_MSS_TENSST_2_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_2_PF_MISS_CNT__PF_MISS_CNT_SET(x)                          (((x) & 0xfffff ) << LP_NN_MSS_TENSST_2_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_2_PF_MISS_CNT__PF_MISS_CNT_CLEAR                           (~LP_NN_MSS_TENSST_2_PF_MISS_CNT__PF_MISS_CNT_MASK)
#define LP_NN_MSS_TENSST_2_PF_MISS_CNT__PF_MISS_CNT_RESET                           0x0


/* Register NN_MSS_TENSST_2_ENG_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_2_ENG_ACCESS_CNT_OFFSET                                    0x202A8
#define LP_NN_MSS_TENSST_2_ENG_ACCESS_CNT_SIZE                                      32
#define LP_NN_MSS_TENSST_2_ENG_ACCESS_CNT_RESET                                     0x0

/* Fields for register NN_MSS_TENSST_2_ENG_ACCESS_CNT */

/* Field ENG_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_2_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS                       0
#define LP_NN_MSS_TENSST_2_ENG_ACCESS_CNT__ENG_ACCESS_CNT_WIDTH                     20
#define LP_NN_MSS_TENSST_2_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK                      (0xfffff << LP_NN_MSS_TENSST_2_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_2_ENG_ACCESS_CNT__ENG_ACCESS_CNT_SET(x)                    (((x) & 0xfffff ) << LP_NN_MSS_TENSST_2_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_2_ENG_ACCESS_CNT__ENG_ACCESS_CNT_CLEAR                     (~LP_NN_MSS_TENSST_2_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_2_ENG_ACCESS_CNT__ENG_ACCESS_CNT_RESET                     0x0


/* Register NN_MSS_TENSST_2_ENG_WAIT_CYCLES*/
#define LP_NN_MSS_TENSST_2_ENG_WAIT_CYCLES_OFFSET                                   0x202AC
#define LP_NN_MSS_TENSST_2_ENG_WAIT_CYCLES_SIZE                                     32
#define LP_NN_MSS_TENSST_2_ENG_WAIT_CYCLES_RESET                                    0x0

/* Fields for register NN_MSS_TENSST_2_ENG_WAIT_CYCLES */

/* Field ENG_WAIT_CYCLES definitions */
#define LP_NN_MSS_TENSST_2_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS                     0
#define LP_NN_MSS_TENSST_2_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_WIDTH                   20
#define LP_NN_MSS_TENSST_2_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK                    (0xfffff << LP_NN_MSS_TENSST_2_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_2_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_SET(x)                  (((x) & 0xfffff ) << LP_NN_MSS_TENSST_2_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_2_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_CLEAR                   (~LP_NN_MSS_TENSST_2_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK)
#define LP_NN_MSS_TENSST_2_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_RESET                   0x0


/* Register NN_MSS_TENSST_2_AHB_RD_BYTES*/
#define LP_NN_MSS_TENSST_2_AHB_RD_BYTES_OFFSET                                      0x202BC
#define LP_NN_MSS_TENSST_2_AHB_RD_BYTES_SIZE                                        32
#define LP_NN_MSS_TENSST_2_AHB_RD_BYTES_RESET                                       0x0

/* Fields for register NN_MSS_TENSST_2_AHB_RD_BYTES */

/* Field AHB_RD_BYTES definitions */
#define LP_NN_MSS_TENSST_2_AHB_RD_BYTES__AHB_RD_BYTES_POS                           0
#define LP_NN_MSS_TENSST_2_AHB_RD_BYTES__AHB_RD_BYTES_WIDTH                         24
#define LP_NN_MSS_TENSST_2_AHB_RD_BYTES__AHB_RD_BYTES_MASK                          (0xffffff << LP_NN_MSS_TENSST_2_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_2_AHB_RD_BYTES__AHB_RD_BYTES_SET(x)                        (((x) & 0xffffff ) << LP_NN_MSS_TENSST_2_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_2_AHB_RD_BYTES__AHB_RD_BYTES_CLEAR                         (~LP_NN_MSS_TENSST_2_AHB_RD_BYTES__AHB_RD_BYTES_MASK)
#define LP_NN_MSS_TENSST_2_AHB_RD_BYTES__AHB_RD_BYTES_RESET                         0x0


/* Register NN_MSS_TENSST_3_PF_Z_STATE*/
#define LP_NN_MSS_TENSST_3_PF_Z_STATE_OFFSET                                        0x202C0
#define LP_NN_MSS_TENSST_3_PF_Z_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_3_PF_Z_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_3_PF_Z_STATE */

/* Field PF_LAST_Z definitions */
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_LAST_Z_POS                                0
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_LAST_Z_WIDTH                              11
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_LAST_Z_MASK                               (0x7ff << LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_LAST_Z_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_LAST_Z_CLEAR                              (~LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_LAST_Z_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_3_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_3_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_3_PF_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_ALLOC_Z_POS                               16
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_ALLOC_Z_WIDTH                             11
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_ALLOC_Z_MASK                              (0x7ff << LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_ALLOC_Z_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_ALLOC_Z_CLEAR                             (~LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_3_PF_Z_STATE__PF_ALLOC_Z_RESET                             0x0


/* Register NN_MSS_TENSST_3_PF_X_STATE*/
#define LP_NN_MSS_TENSST_3_PF_X_STATE_OFFSET                                        0x202C4
#define LP_NN_MSS_TENSST_3_PF_X_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_3_PF_X_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_3_PF_X_STATE */

/* Field PF_LAST_X definitions */
#define LP_NN_MSS_TENSST_3_PF_X_STATE__PF_LAST_X_POS                                0
#define LP_NN_MSS_TENSST_3_PF_X_STATE__PF_LAST_X_WIDTH                              11
#define LP_NN_MSS_TENSST_3_PF_X_STATE__PF_LAST_X_MASK                               (0x7ff << LP_NN_MSS_TENSST_3_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_3_PF_X_STATE__PF_LAST_X_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_3_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_3_PF_X_STATE__PF_LAST_X_CLEAR                              (~LP_NN_MSS_TENSST_3_PF_X_STATE__PF_LAST_X_MASK)
#define LP_NN_MSS_TENSST_3_PF_X_STATE__PF_LAST_X_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_3_PF_X_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_3_PF_X_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_3_PF_X_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_3_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_3_PF_X_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_3_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_3_PF_X_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_3_PF_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_3_PF_X_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_3_PF_X_STATE__PF_ALLOC_X_POS                               16
#define LP_NN_MSS_TENSST_3_PF_X_STATE__PF_ALLOC_X_WIDTH                             11
#define LP_NN_MSS_TENSST_3_PF_X_STATE__PF_ALLOC_X_MASK                              (0x7ff << LP_NN_MSS_TENSST_3_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_3_PF_X_STATE__PF_ALLOC_X_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_3_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_3_PF_X_STATE__PF_ALLOC_X_CLEAR                             (~LP_NN_MSS_TENSST_3_PF_X_STATE__PF_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_3_PF_X_STATE__PF_ALLOC_X_RESET                             0x0


/* Register NN_MSS_TENSST_3_PF_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_3_PF_LAST_PLANE_STATE_OFFSET                               0x202C8
#define LP_NN_MSS_TENSST_3_PF_LAST_PLANE_STATE_SIZE                                 32
#define LP_NN_MSS_TENSST_3_PF_LAST_PLANE_STATE_RESET                                0x0

/* Fields for register NN_MSS_TENSST_3_PF_LAST_PLANE_STATE */

/* Field PF_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_3_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS              0
#define LP_NN_MSS_TENSST_3_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_WIDTH            24
#define LP_NN_MSS_TENSST_3_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK             (0xffffff << LP_NN_MSS_TENSST_3_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_3_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_SET(x)           (((x) & 0xffffff ) << LP_NN_MSS_TENSST_3_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_3_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_CLEAR            (~LP_NN_MSS_TENSST_3_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_3_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_RESET            0x0


/* Register NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE_OFFSET                              0x202CC
#define LP_NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE */

/* Field PF_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_WIDTH          15
#define LP_NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK           (0x7fff << LP_NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_SET(x)         (((x) & 0x7fff ) << LP_NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_3_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_3_ENG_Z_STATE*/
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE_OFFSET                                       0x202D0
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_3_ENG_Z_STATE */

/* Field ENG_LAST_Z definitions */
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_LAST_Z_POS                              0
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_LAST_Z_WIDTH                            11
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_LAST_Z_MASK                             (0x7ff << LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_LAST_Z_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_LAST_Z_CLEAR                            (~LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_LAST_Z_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_3_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_3_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_3_ENG_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_ALLOC_Z_POS                             16
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_ALLOC_Z_WIDTH                           11
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_ALLOC_Z_MASK                            (0x7ff << LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_ALLOC_Z_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_ALLOC_Z_CLEAR                           (~LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_3_ENG_Z_STATE__ENG_ALLOC_Z_RESET                           0x0


/* Register NN_MSS_TENSST_3_ENG_X_STATE*/
#define LP_NN_MSS_TENSST_3_ENG_X_STATE_OFFSET                                       0x202D4
#define LP_NN_MSS_TENSST_3_ENG_X_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_3_ENG_X_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_3_ENG_X_STATE */

/* Field ENG_LAST_X definitions */
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_LAST_X_POS                              0
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_LAST_X_WIDTH                            11
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_LAST_X_MASK                             (0x7ff << LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_LAST_X_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_LAST_X_CLEAR                            (~LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_LAST_X_MASK)
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_LAST_X_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_3_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_3_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_3_ENG_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_ALLOC_X_POS                             16
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_ALLOC_X_WIDTH                           11
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_ALLOC_X_MASK                            (0x7ff << LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_ALLOC_X_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_ALLOC_X_CLEAR                           (~LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_3_ENG_X_STATE__ENG_ALLOC_X_RESET                           0x0


/* Register NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE_OFFSET                              0x202D8
#define LP_NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE */

/* Field ENG_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_WIDTH          24
#define LP_NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK           (0xffffff << LP_NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_SET(x)         (((x) & 0xffffff ) << LP_NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_3_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE_OFFSET                             0x202DC
#define LP_NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE_SIZE                               32
#define LP_NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE_RESET                              0x0

/* Fields for register NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE */

/* Field ENG_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS          0
#define LP_NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_WIDTH        15
#define LP_NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK         (0x7fff << LP_NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_SET(x)       (((x) & 0x7fff ) << LP_NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_CLEAR        (~LP_NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_3_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_RESET        0x0


/* Register NN_MSS_TENSST_3_PF_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_3_PF_ACCESS_CNT_OFFSET                                     0x202E0
#define LP_NN_MSS_TENSST_3_PF_ACCESS_CNT_SIZE                                       32
#define LP_NN_MSS_TENSST_3_PF_ACCESS_CNT_RESET                                      0x0

/* Fields for register NN_MSS_TENSST_3_PF_ACCESS_CNT */

/* Field PF_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_3_PF_ACCESS_CNT__PF_ACCESS_CNT_POS                         0
#define LP_NN_MSS_TENSST_3_PF_ACCESS_CNT__PF_ACCESS_CNT_WIDTH                       20
#define LP_NN_MSS_TENSST_3_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK                        (0xfffff << LP_NN_MSS_TENSST_3_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_3_PF_ACCESS_CNT__PF_ACCESS_CNT_SET(x)                      (((x) & 0xfffff ) << LP_NN_MSS_TENSST_3_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_3_PF_ACCESS_CNT__PF_ACCESS_CNT_CLEAR                       (~LP_NN_MSS_TENSST_3_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_3_PF_ACCESS_CNT__PF_ACCESS_CNT_RESET                       0x0


/* Register NN_MSS_TENSST_3_PF_MISS_CNT*/
#define LP_NN_MSS_TENSST_3_PF_MISS_CNT_OFFSET                                       0x202E4
#define LP_NN_MSS_TENSST_3_PF_MISS_CNT_SIZE                                         32
#define LP_NN_MSS_TENSST_3_PF_MISS_CNT_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_3_PF_MISS_CNT */

/* Field PF_MISS_CNT definitions */
#define LP_NN_MSS_TENSST_3_PF_MISS_CNT__PF_MISS_CNT_POS                             0
#define LP_NN_MSS_TENSST_3_PF_MISS_CNT__PF_MISS_CNT_WIDTH                           20
#define LP_NN_MSS_TENSST_3_PF_MISS_CNT__PF_MISS_CNT_MASK                            (0xfffff << LP_NN_MSS_TENSST_3_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_3_PF_MISS_CNT__PF_MISS_CNT_SET(x)                          (((x) & 0xfffff ) << LP_NN_MSS_TENSST_3_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_3_PF_MISS_CNT__PF_MISS_CNT_CLEAR                           (~LP_NN_MSS_TENSST_3_PF_MISS_CNT__PF_MISS_CNT_MASK)
#define LP_NN_MSS_TENSST_3_PF_MISS_CNT__PF_MISS_CNT_RESET                           0x0


/* Register NN_MSS_TENSST_3_ENG_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_3_ENG_ACCESS_CNT_OFFSET                                    0x202E8
#define LP_NN_MSS_TENSST_3_ENG_ACCESS_CNT_SIZE                                      32
#define LP_NN_MSS_TENSST_3_ENG_ACCESS_CNT_RESET                                     0x0

/* Fields for register NN_MSS_TENSST_3_ENG_ACCESS_CNT */

/* Field ENG_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_3_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS                       0
#define LP_NN_MSS_TENSST_3_ENG_ACCESS_CNT__ENG_ACCESS_CNT_WIDTH                     20
#define LP_NN_MSS_TENSST_3_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK                      (0xfffff << LP_NN_MSS_TENSST_3_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_3_ENG_ACCESS_CNT__ENG_ACCESS_CNT_SET(x)                    (((x) & 0xfffff ) << LP_NN_MSS_TENSST_3_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_3_ENG_ACCESS_CNT__ENG_ACCESS_CNT_CLEAR                     (~LP_NN_MSS_TENSST_3_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_3_ENG_ACCESS_CNT__ENG_ACCESS_CNT_RESET                     0x0


/* Register NN_MSS_TENSST_3_ENG_WAIT_CYCLES*/
#define LP_NN_MSS_TENSST_3_ENG_WAIT_CYCLES_OFFSET                                   0x202EC
#define LP_NN_MSS_TENSST_3_ENG_WAIT_CYCLES_SIZE                                     32
#define LP_NN_MSS_TENSST_3_ENG_WAIT_CYCLES_RESET                                    0x0

/* Fields for register NN_MSS_TENSST_3_ENG_WAIT_CYCLES */

/* Field ENG_WAIT_CYCLES definitions */
#define LP_NN_MSS_TENSST_3_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS                     0
#define LP_NN_MSS_TENSST_3_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_WIDTH                   20
#define LP_NN_MSS_TENSST_3_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK                    (0xfffff << LP_NN_MSS_TENSST_3_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_3_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_SET(x)                  (((x) & 0xfffff ) << LP_NN_MSS_TENSST_3_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_3_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_CLEAR                   (~LP_NN_MSS_TENSST_3_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK)
#define LP_NN_MSS_TENSST_3_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_RESET                   0x0


/* Register NN_MSS_TENSST_3_AHB_RD_BYTES*/
#define LP_NN_MSS_TENSST_3_AHB_RD_BYTES_OFFSET                                      0x202FC
#define LP_NN_MSS_TENSST_3_AHB_RD_BYTES_SIZE                                        32
#define LP_NN_MSS_TENSST_3_AHB_RD_BYTES_RESET                                       0x0

/* Fields for register NN_MSS_TENSST_3_AHB_RD_BYTES */

/* Field AHB_RD_BYTES definitions */
#define LP_NN_MSS_TENSST_3_AHB_RD_BYTES__AHB_RD_BYTES_POS                           0
#define LP_NN_MSS_TENSST_3_AHB_RD_BYTES__AHB_RD_BYTES_WIDTH                         24
#define LP_NN_MSS_TENSST_3_AHB_RD_BYTES__AHB_RD_BYTES_MASK                          (0xffffff << LP_NN_MSS_TENSST_3_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_3_AHB_RD_BYTES__AHB_RD_BYTES_SET(x)                        (((x) & 0xffffff ) << LP_NN_MSS_TENSST_3_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_3_AHB_RD_BYTES__AHB_RD_BYTES_CLEAR                         (~LP_NN_MSS_TENSST_3_AHB_RD_BYTES__AHB_RD_BYTES_MASK)
#define LP_NN_MSS_TENSST_3_AHB_RD_BYTES__AHB_RD_BYTES_RESET                         0x0


/* Register NN_MSS_TENSST_4_PF_Z_STATE*/
#define LP_NN_MSS_TENSST_4_PF_Z_STATE_OFFSET                                        0x20300
#define LP_NN_MSS_TENSST_4_PF_Z_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_4_PF_Z_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_4_PF_Z_STATE */

/* Field PF_LAST_Z definitions */
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_LAST_Z_POS                                0
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_LAST_Z_WIDTH                              11
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_LAST_Z_MASK                               (0x7ff << LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_LAST_Z_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_LAST_Z_CLEAR                              (~LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_LAST_Z_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_4_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_4_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_4_PF_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_ALLOC_Z_POS                               16
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_ALLOC_Z_WIDTH                             11
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_ALLOC_Z_MASK                              (0x7ff << LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_ALLOC_Z_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_ALLOC_Z_CLEAR                             (~LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_4_PF_Z_STATE__PF_ALLOC_Z_RESET                             0x0


/* Register NN_MSS_TENSST_4_PF_X_STATE*/
#define LP_NN_MSS_TENSST_4_PF_X_STATE_OFFSET                                        0x20304
#define LP_NN_MSS_TENSST_4_PF_X_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_4_PF_X_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_4_PF_X_STATE */

/* Field PF_LAST_X definitions */
#define LP_NN_MSS_TENSST_4_PF_X_STATE__PF_LAST_X_POS                                0
#define LP_NN_MSS_TENSST_4_PF_X_STATE__PF_LAST_X_WIDTH                              11
#define LP_NN_MSS_TENSST_4_PF_X_STATE__PF_LAST_X_MASK                               (0x7ff << LP_NN_MSS_TENSST_4_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_4_PF_X_STATE__PF_LAST_X_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_4_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_4_PF_X_STATE__PF_LAST_X_CLEAR                              (~LP_NN_MSS_TENSST_4_PF_X_STATE__PF_LAST_X_MASK)
#define LP_NN_MSS_TENSST_4_PF_X_STATE__PF_LAST_X_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_4_PF_X_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_4_PF_X_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_4_PF_X_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_4_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_4_PF_X_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_4_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_4_PF_X_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_4_PF_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_4_PF_X_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_4_PF_X_STATE__PF_ALLOC_X_POS                               16
#define LP_NN_MSS_TENSST_4_PF_X_STATE__PF_ALLOC_X_WIDTH                             11
#define LP_NN_MSS_TENSST_4_PF_X_STATE__PF_ALLOC_X_MASK                              (0x7ff << LP_NN_MSS_TENSST_4_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_4_PF_X_STATE__PF_ALLOC_X_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_4_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_4_PF_X_STATE__PF_ALLOC_X_CLEAR                             (~LP_NN_MSS_TENSST_4_PF_X_STATE__PF_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_4_PF_X_STATE__PF_ALLOC_X_RESET                             0x0


/* Register NN_MSS_TENSST_4_PF_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_4_PF_LAST_PLANE_STATE_OFFSET                               0x20308
#define LP_NN_MSS_TENSST_4_PF_LAST_PLANE_STATE_SIZE                                 32
#define LP_NN_MSS_TENSST_4_PF_LAST_PLANE_STATE_RESET                                0x0

/* Fields for register NN_MSS_TENSST_4_PF_LAST_PLANE_STATE */

/* Field PF_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_4_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS              0
#define LP_NN_MSS_TENSST_4_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_WIDTH            24
#define LP_NN_MSS_TENSST_4_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK             (0xffffff << LP_NN_MSS_TENSST_4_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_4_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_SET(x)           (((x) & 0xffffff ) << LP_NN_MSS_TENSST_4_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_4_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_CLEAR            (~LP_NN_MSS_TENSST_4_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_4_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_RESET            0x0


/* Register NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE_OFFSET                              0x2030C
#define LP_NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE */

/* Field PF_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_WIDTH          15
#define LP_NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK           (0x7fff << LP_NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_SET(x)         (((x) & 0x7fff ) << LP_NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_4_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_4_ENG_Z_STATE*/
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE_OFFSET                                       0x20310
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_4_ENG_Z_STATE */

/* Field ENG_LAST_Z definitions */
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_LAST_Z_POS                              0
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_LAST_Z_WIDTH                            11
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_LAST_Z_MASK                             (0x7ff << LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_LAST_Z_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_LAST_Z_CLEAR                            (~LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_LAST_Z_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_4_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_4_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_4_ENG_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_ALLOC_Z_POS                             16
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_ALLOC_Z_WIDTH                           11
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_ALLOC_Z_MASK                            (0x7ff << LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_ALLOC_Z_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_ALLOC_Z_CLEAR                           (~LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_4_ENG_Z_STATE__ENG_ALLOC_Z_RESET                           0x0


/* Register NN_MSS_TENSST_4_ENG_X_STATE*/
#define LP_NN_MSS_TENSST_4_ENG_X_STATE_OFFSET                                       0x20314
#define LP_NN_MSS_TENSST_4_ENG_X_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_4_ENG_X_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_4_ENG_X_STATE */

/* Field ENG_LAST_X definitions */
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_LAST_X_POS                              0
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_LAST_X_WIDTH                            11
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_LAST_X_MASK                             (0x7ff << LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_LAST_X_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_LAST_X_CLEAR                            (~LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_LAST_X_MASK)
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_LAST_X_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_4_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_4_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_4_ENG_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_ALLOC_X_POS                             16
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_ALLOC_X_WIDTH                           11
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_ALLOC_X_MASK                            (0x7ff << LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_ALLOC_X_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_ALLOC_X_CLEAR                           (~LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_4_ENG_X_STATE__ENG_ALLOC_X_RESET                           0x0


/* Register NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE_OFFSET                              0x20318
#define LP_NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE */

/* Field ENG_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_WIDTH          24
#define LP_NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK           (0xffffff << LP_NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_SET(x)         (((x) & 0xffffff ) << LP_NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_4_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE_OFFSET                             0x2031C
#define LP_NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE_SIZE                               32
#define LP_NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE_RESET                              0x0

/* Fields for register NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE */

/* Field ENG_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS          0
#define LP_NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_WIDTH        15
#define LP_NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK         (0x7fff << LP_NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_SET(x)       (((x) & 0x7fff ) << LP_NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_CLEAR        (~LP_NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_4_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_RESET        0x0


/* Register NN_MSS_TENSST_4_PF_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_4_PF_ACCESS_CNT_OFFSET                                     0x20320
#define LP_NN_MSS_TENSST_4_PF_ACCESS_CNT_SIZE                                       32
#define LP_NN_MSS_TENSST_4_PF_ACCESS_CNT_RESET                                      0x0

/* Fields for register NN_MSS_TENSST_4_PF_ACCESS_CNT */

/* Field PF_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_4_PF_ACCESS_CNT__PF_ACCESS_CNT_POS                         0
#define LP_NN_MSS_TENSST_4_PF_ACCESS_CNT__PF_ACCESS_CNT_WIDTH                       20
#define LP_NN_MSS_TENSST_4_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK                        (0xfffff << LP_NN_MSS_TENSST_4_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_4_PF_ACCESS_CNT__PF_ACCESS_CNT_SET(x)                      (((x) & 0xfffff ) << LP_NN_MSS_TENSST_4_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_4_PF_ACCESS_CNT__PF_ACCESS_CNT_CLEAR                       (~LP_NN_MSS_TENSST_4_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_4_PF_ACCESS_CNT__PF_ACCESS_CNT_RESET                       0x0


/* Register NN_MSS_TENSST_4_PF_MISS_CNT*/
#define LP_NN_MSS_TENSST_4_PF_MISS_CNT_OFFSET                                       0x20324
#define LP_NN_MSS_TENSST_4_PF_MISS_CNT_SIZE                                         32
#define LP_NN_MSS_TENSST_4_PF_MISS_CNT_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_4_PF_MISS_CNT */

/* Field PF_MISS_CNT definitions */
#define LP_NN_MSS_TENSST_4_PF_MISS_CNT__PF_MISS_CNT_POS                             0
#define LP_NN_MSS_TENSST_4_PF_MISS_CNT__PF_MISS_CNT_WIDTH                           20
#define LP_NN_MSS_TENSST_4_PF_MISS_CNT__PF_MISS_CNT_MASK                            (0xfffff << LP_NN_MSS_TENSST_4_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_4_PF_MISS_CNT__PF_MISS_CNT_SET(x)                          (((x) & 0xfffff ) << LP_NN_MSS_TENSST_4_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_4_PF_MISS_CNT__PF_MISS_CNT_CLEAR                           (~LP_NN_MSS_TENSST_4_PF_MISS_CNT__PF_MISS_CNT_MASK)
#define LP_NN_MSS_TENSST_4_PF_MISS_CNT__PF_MISS_CNT_RESET                           0x0


/* Register NN_MSS_TENSST_4_ENG_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_4_ENG_ACCESS_CNT_OFFSET                                    0x20328
#define LP_NN_MSS_TENSST_4_ENG_ACCESS_CNT_SIZE                                      32
#define LP_NN_MSS_TENSST_4_ENG_ACCESS_CNT_RESET                                     0x0

/* Fields for register NN_MSS_TENSST_4_ENG_ACCESS_CNT */

/* Field ENG_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_4_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS                       0
#define LP_NN_MSS_TENSST_4_ENG_ACCESS_CNT__ENG_ACCESS_CNT_WIDTH                     20
#define LP_NN_MSS_TENSST_4_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK                      (0xfffff << LP_NN_MSS_TENSST_4_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_4_ENG_ACCESS_CNT__ENG_ACCESS_CNT_SET(x)                    (((x) & 0xfffff ) << LP_NN_MSS_TENSST_4_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_4_ENG_ACCESS_CNT__ENG_ACCESS_CNT_CLEAR                     (~LP_NN_MSS_TENSST_4_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_4_ENG_ACCESS_CNT__ENG_ACCESS_CNT_RESET                     0x0


/* Register NN_MSS_TENSST_4_ENG_WAIT_CYCLES*/
#define LP_NN_MSS_TENSST_4_ENG_WAIT_CYCLES_OFFSET                                   0x2032C
#define LP_NN_MSS_TENSST_4_ENG_WAIT_CYCLES_SIZE                                     32
#define LP_NN_MSS_TENSST_4_ENG_WAIT_CYCLES_RESET                                    0x0

/* Fields for register NN_MSS_TENSST_4_ENG_WAIT_CYCLES */

/* Field ENG_WAIT_CYCLES definitions */
#define LP_NN_MSS_TENSST_4_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS                     0
#define LP_NN_MSS_TENSST_4_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_WIDTH                   20
#define LP_NN_MSS_TENSST_4_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK                    (0xfffff << LP_NN_MSS_TENSST_4_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_4_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_SET(x)                  (((x) & 0xfffff ) << LP_NN_MSS_TENSST_4_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_4_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_CLEAR                   (~LP_NN_MSS_TENSST_4_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK)
#define LP_NN_MSS_TENSST_4_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_RESET                   0x0


/* Register NN_MSS_TENSST_4_AHB_RD_BYTES*/
#define LP_NN_MSS_TENSST_4_AHB_RD_BYTES_OFFSET                                      0x2033C
#define LP_NN_MSS_TENSST_4_AHB_RD_BYTES_SIZE                                        32
#define LP_NN_MSS_TENSST_4_AHB_RD_BYTES_RESET                                       0x0

/* Fields for register NN_MSS_TENSST_4_AHB_RD_BYTES */

/* Field AHB_RD_BYTES definitions */
#define LP_NN_MSS_TENSST_4_AHB_RD_BYTES__AHB_RD_BYTES_POS                           0
#define LP_NN_MSS_TENSST_4_AHB_RD_BYTES__AHB_RD_BYTES_WIDTH                         24
#define LP_NN_MSS_TENSST_4_AHB_RD_BYTES__AHB_RD_BYTES_MASK                          (0xffffff << LP_NN_MSS_TENSST_4_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_4_AHB_RD_BYTES__AHB_RD_BYTES_SET(x)                        (((x) & 0xffffff ) << LP_NN_MSS_TENSST_4_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_4_AHB_RD_BYTES__AHB_RD_BYTES_CLEAR                         (~LP_NN_MSS_TENSST_4_AHB_RD_BYTES__AHB_RD_BYTES_MASK)
#define LP_NN_MSS_TENSST_4_AHB_RD_BYTES__AHB_RD_BYTES_RESET                         0x0


/* Register NN_MSS_TENSST_5_PF_Z_STATE*/
#define LP_NN_MSS_TENSST_5_PF_Z_STATE_OFFSET                                        0x20340
#define LP_NN_MSS_TENSST_5_PF_Z_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_5_PF_Z_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_5_PF_Z_STATE */

/* Field PF_LAST_Z definitions */
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_LAST_Z_POS                                0
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_LAST_Z_WIDTH                              11
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_LAST_Z_MASK                               (0x7ff << LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_LAST_Z_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_LAST_Z_CLEAR                              (~LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_LAST_Z_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_5_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_5_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_5_PF_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_ALLOC_Z_POS                               16
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_ALLOC_Z_WIDTH                             11
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_ALLOC_Z_MASK                              (0x7ff << LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_ALLOC_Z_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_ALLOC_Z_CLEAR                             (~LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_5_PF_Z_STATE__PF_ALLOC_Z_RESET                             0x0


/* Register NN_MSS_TENSST_5_PF_X_STATE*/
#define LP_NN_MSS_TENSST_5_PF_X_STATE_OFFSET                                        0x20344
#define LP_NN_MSS_TENSST_5_PF_X_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_5_PF_X_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_5_PF_X_STATE */

/* Field PF_LAST_X definitions */
#define LP_NN_MSS_TENSST_5_PF_X_STATE__PF_LAST_X_POS                                0
#define LP_NN_MSS_TENSST_5_PF_X_STATE__PF_LAST_X_WIDTH                              11
#define LP_NN_MSS_TENSST_5_PF_X_STATE__PF_LAST_X_MASK                               (0x7ff << LP_NN_MSS_TENSST_5_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_5_PF_X_STATE__PF_LAST_X_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_5_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_5_PF_X_STATE__PF_LAST_X_CLEAR                              (~LP_NN_MSS_TENSST_5_PF_X_STATE__PF_LAST_X_MASK)
#define LP_NN_MSS_TENSST_5_PF_X_STATE__PF_LAST_X_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_5_PF_X_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_5_PF_X_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_5_PF_X_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_5_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_5_PF_X_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_5_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_5_PF_X_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_5_PF_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_5_PF_X_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_5_PF_X_STATE__PF_ALLOC_X_POS                               16
#define LP_NN_MSS_TENSST_5_PF_X_STATE__PF_ALLOC_X_WIDTH                             11
#define LP_NN_MSS_TENSST_5_PF_X_STATE__PF_ALLOC_X_MASK                              (0x7ff << LP_NN_MSS_TENSST_5_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_5_PF_X_STATE__PF_ALLOC_X_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_5_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_5_PF_X_STATE__PF_ALLOC_X_CLEAR                             (~LP_NN_MSS_TENSST_5_PF_X_STATE__PF_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_5_PF_X_STATE__PF_ALLOC_X_RESET                             0x0


/* Register NN_MSS_TENSST_5_PF_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_5_PF_LAST_PLANE_STATE_OFFSET                               0x20348
#define LP_NN_MSS_TENSST_5_PF_LAST_PLANE_STATE_SIZE                                 32
#define LP_NN_MSS_TENSST_5_PF_LAST_PLANE_STATE_RESET                                0x0

/* Fields for register NN_MSS_TENSST_5_PF_LAST_PLANE_STATE */

/* Field PF_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_5_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS              0
#define LP_NN_MSS_TENSST_5_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_WIDTH            24
#define LP_NN_MSS_TENSST_5_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK             (0xffffff << LP_NN_MSS_TENSST_5_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_5_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_SET(x)           (((x) & 0xffffff ) << LP_NN_MSS_TENSST_5_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_5_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_CLEAR            (~LP_NN_MSS_TENSST_5_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_5_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_RESET            0x0


/* Register NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE_OFFSET                              0x2034C
#define LP_NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE */

/* Field PF_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_WIDTH          15
#define LP_NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK           (0x7fff << LP_NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_SET(x)         (((x) & 0x7fff ) << LP_NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_5_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_5_ENG_Z_STATE*/
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE_OFFSET                                       0x20350
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_5_ENG_Z_STATE */

/* Field ENG_LAST_Z definitions */
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_LAST_Z_POS                              0
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_LAST_Z_WIDTH                            11
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_LAST_Z_MASK                             (0x7ff << LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_LAST_Z_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_LAST_Z_CLEAR                            (~LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_LAST_Z_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_5_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_5_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_5_ENG_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_ALLOC_Z_POS                             16
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_ALLOC_Z_WIDTH                           11
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_ALLOC_Z_MASK                            (0x7ff << LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_ALLOC_Z_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_ALLOC_Z_CLEAR                           (~LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_5_ENG_Z_STATE__ENG_ALLOC_Z_RESET                           0x0


/* Register NN_MSS_TENSST_5_ENG_X_STATE*/
#define LP_NN_MSS_TENSST_5_ENG_X_STATE_OFFSET                                       0x20354
#define LP_NN_MSS_TENSST_5_ENG_X_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_5_ENG_X_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_5_ENG_X_STATE */

/* Field ENG_LAST_X definitions */
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_LAST_X_POS                              0
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_LAST_X_WIDTH                            11
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_LAST_X_MASK                             (0x7ff << LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_LAST_X_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_LAST_X_CLEAR                            (~LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_LAST_X_MASK)
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_LAST_X_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_5_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_5_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_5_ENG_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_ALLOC_X_POS                             16
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_ALLOC_X_WIDTH                           11
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_ALLOC_X_MASK                            (0x7ff << LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_ALLOC_X_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_ALLOC_X_CLEAR                           (~LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_5_ENG_X_STATE__ENG_ALLOC_X_RESET                           0x0


/* Register NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE_OFFSET                              0x20358
#define LP_NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE */

/* Field ENG_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_WIDTH          24
#define LP_NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK           (0xffffff << LP_NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_SET(x)         (((x) & 0xffffff ) << LP_NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_5_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE_OFFSET                             0x2035C
#define LP_NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE_SIZE                               32
#define LP_NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE_RESET                              0x0

/* Fields for register NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE */

/* Field ENG_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS          0
#define LP_NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_WIDTH        15
#define LP_NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK         (0x7fff << LP_NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_SET(x)       (((x) & 0x7fff ) << LP_NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_CLEAR        (~LP_NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_5_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_RESET        0x0


/* Register NN_MSS_TENSST_5_PF_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_5_PF_ACCESS_CNT_OFFSET                                     0x20360
#define LP_NN_MSS_TENSST_5_PF_ACCESS_CNT_SIZE                                       32
#define LP_NN_MSS_TENSST_5_PF_ACCESS_CNT_RESET                                      0x0

/* Fields for register NN_MSS_TENSST_5_PF_ACCESS_CNT */

/* Field PF_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_5_PF_ACCESS_CNT__PF_ACCESS_CNT_POS                         0
#define LP_NN_MSS_TENSST_5_PF_ACCESS_CNT__PF_ACCESS_CNT_WIDTH                       20
#define LP_NN_MSS_TENSST_5_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK                        (0xfffff << LP_NN_MSS_TENSST_5_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_5_PF_ACCESS_CNT__PF_ACCESS_CNT_SET(x)                      (((x) & 0xfffff ) << LP_NN_MSS_TENSST_5_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_5_PF_ACCESS_CNT__PF_ACCESS_CNT_CLEAR                       (~LP_NN_MSS_TENSST_5_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_5_PF_ACCESS_CNT__PF_ACCESS_CNT_RESET                       0x0


/* Register NN_MSS_TENSST_5_PF_MISS_CNT*/
#define LP_NN_MSS_TENSST_5_PF_MISS_CNT_OFFSET                                       0x20364
#define LP_NN_MSS_TENSST_5_PF_MISS_CNT_SIZE                                         32
#define LP_NN_MSS_TENSST_5_PF_MISS_CNT_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_5_PF_MISS_CNT */

/* Field PF_MISS_CNT definitions */
#define LP_NN_MSS_TENSST_5_PF_MISS_CNT__PF_MISS_CNT_POS                             0
#define LP_NN_MSS_TENSST_5_PF_MISS_CNT__PF_MISS_CNT_WIDTH                           20
#define LP_NN_MSS_TENSST_5_PF_MISS_CNT__PF_MISS_CNT_MASK                            (0xfffff << LP_NN_MSS_TENSST_5_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_5_PF_MISS_CNT__PF_MISS_CNT_SET(x)                          (((x) & 0xfffff ) << LP_NN_MSS_TENSST_5_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_5_PF_MISS_CNT__PF_MISS_CNT_CLEAR                           (~LP_NN_MSS_TENSST_5_PF_MISS_CNT__PF_MISS_CNT_MASK)
#define LP_NN_MSS_TENSST_5_PF_MISS_CNT__PF_MISS_CNT_RESET                           0x0


/* Register NN_MSS_TENSST_5_ENG_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_5_ENG_ACCESS_CNT_OFFSET                                    0x20368
#define LP_NN_MSS_TENSST_5_ENG_ACCESS_CNT_SIZE                                      32
#define LP_NN_MSS_TENSST_5_ENG_ACCESS_CNT_RESET                                     0x0

/* Fields for register NN_MSS_TENSST_5_ENG_ACCESS_CNT */

/* Field ENG_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_5_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS                       0
#define LP_NN_MSS_TENSST_5_ENG_ACCESS_CNT__ENG_ACCESS_CNT_WIDTH                     20
#define LP_NN_MSS_TENSST_5_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK                      (0xfffff << LP_NN_MSS_TENSST_5_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_5_ENG_ACCESS_CNT__ENG_ACCESS_CNT_SET(x)                    (((x) & 0xfffff ) << LP_NN_MSS_TENSST_5_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_5_ENG_ACCESS_CNT__ENG_ACCESS_CNT_CLEAR                     (~LP_NN_MSS_TENSST_5_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_5_ENG_ACCESS_CNT__ENG_ACCESS_CNT_RESET                     0x0


/* Register NN_MSS_TENSST_5_ENG_WAIT_CYCLES*/
#define LP_NN_MSS_TENSST_5_ENG_WAIT_CYCLES_OFFSET                                   0x2036C
#define LP_NN_MSS_TENSST_5_ENG_WAIT_CYCLES_SIZE                                     32
#define LP_NN_MSS_TENSST_5_ENG_WAIT_CYCLES_RESET                                    0x0

/* Fields for register NN_MSS_TENSST_5_ENG_WAIT_CYCLES */

/* Field ENG_WAIT_CYCLES definitions */
#define LP_NN_MSS_TENSST_5_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS                     0
#define LP_NN_MSS_TENSST_5_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_WIDTH                   20
#define LP_NN_MSS_TENSST_5_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK                    (0xfffff << LP_NN_MSS_TENSST_5_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_5_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_SET(x)                  (((x) & 0xfffff ) << LP_NN_MSS_TENSST_5_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_5_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_CLEAR                   (~LP_NN_MSS_TENSST_5_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK)
#define LP_NN_MSS_TENSST_5_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_RESET                   0x0


/* Register NN_MSS_TENSST_5_AHB_RD_BYTES*/
#define LP_NN_MSS_TENSST_5_AHB_RD_BYTES_OFFSET                                      0x2037C
#define LP_NN_MSS_TENSST_5_AHB_RD_BYTES_SIZE                                        32
#define LP_NN_MSS_TENSST_5_AHB_RD_BYTES_RESET                                       0x0

/* Fields for register NN_MSS_TENSST_5_AHB_RD_BYTES */

/* Field AHB_RD_BYTES definitions */
#define LP_NN_MSS_TENSST_5_AHB_RD_BYTES__AHB_RD_BYTES_POS                           0
#define LP_NN_MSS_TENSST_5_AHB_RD_BYTES__AHB_RD_BYTES_WIDTH                         24
#define LP_NN_MSS_TENSST_5_AHB_RD_BYTES__AHB_RD_BYTES_MASK                          (0xffffff << LP_NN_MSS_TENSST_5_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_5_AHB_RD_BYTES__AHB_RD_BYTES_SET(x)                        (((x) & 0xffffff ) << LP_NN_MSS_TENSST_5_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_5_AHB_RD_BYTES__AHB_RD_BYTES_CLEAR                         (~LP_NN_MSS_TENSST_5_AHB_RD_BYTES__AHB_RD_BYTES_MASK)
#define LP_NN_MSS_TENSST_5_AHB_RD_BYTES__AHB_RD_BYTES_RESET                         0x0


/* Register NN_MSS_TENSST_6_PF_Z_STATE*/
#define LP_NN_MSS_TENSST_6_PF_Z_STATE_OFFSET                                        0x20380
#define LP_NN_MSS_TENSST_6_PF_Z_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_6_PF_Z_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_6_PF_Z_STATE */

/* Field PF_LAST_Z definitions */
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_LAST_Z_POS                                0
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_LAST_Z_WIDTH                              11
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_LAST_Z_MASK                               (0x7ff << LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_LAST_Z_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_LAST_Z_CLEAR                              (~LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_LAST_Z_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_6_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_6_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_6_PF_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_ALLOC_Z_POS                               16
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_ALLOC_Z_WIDTH                             11
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_ALLOC_Z_MASK                              (0x7ff << LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_ALLOC_Z_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_ALLOC_Z_CLEAR                             (~LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_6_PF_Z_STATE__PF_ALLOC_Z_RESET                             0x0


/* Register NN_MSS_TENSST_6_PF_X_STATE*/
#define LP_NN_MSS_TENSST_6_PF_X_STATE_OFFSET                                        0x20384
#define LP_NN_MSS_TENSST_6_PF_X_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_6_PF_X_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_6_PF_X_STATE */

/* Field PF_LAST_X definitions */
#define LP_NN_MSS_TENSST_6_PF_X_STATE__PF_LAST_X_POS                                0
#define LP_NN_MSS_TENSST_6_PF_X_STATE__PF_LAST_X_WIDTH                              11
#define LP_NN_MSS_TENSST_6_PF_X_STATE__PF_LAST_X_MASK                               (0x7ff << LP_NN_MSS_TENSST_6_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_6_PF_X_STATE__PF_LAST_X_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_6_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_6_PF_X_STATE__PF_LAST_X_CLEAR                              (~LP_NN_MSS_TENSST_6_PF_X_STATE__PF_LAST_X_MASK)
#define LP_NN_MSS_TENSST_6_PF_X_STATE__PF_LAST_X_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_6_PF_X_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_6_PF_X_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_6_PF_X_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_6_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_6_PF_X_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_6_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_6_PF_X_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_6_PF_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_6_PF_X_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_6_PF_X_STATE__PF_ALLOC_X_POS                               16
#define LP_NN_MSS_TENSST_6_PF_X_STATE__PF_ALLOC_X_WIDTH                             11
#define LP_NN_MSS_TENSST_6_PF_X_STATE__PF_ALLOC_X_MASK                              (0x7ff << LP_NN_MSS_TENSST_6_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_6_PF_X_STATE__PF_ALLOC_X_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_6_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_6_PF_X_STATE__PF_ALLOC_X_CLEAR                             (~LP_NN_MSS_TENSST_6_PF_X_STATE__PF_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_6_PF_X_STATE__PF_ALLOC_X_RESET                             0x0


/* Register NN_MSS_TENSST_6_PF_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_6_PF_LAST_PLANE_STATE_OFFSET                               0x20388
#define LP_NN_MSS_TENSST_6_PF_LAST_PLANE_STATE_SIZE                                 32
#define LP_NN_MSS_TENSST_6_PF_LAST_PLANE_STATE_RESET                                0x0

/* Fields for register NN_MSS_TENSST_6_PF_LAST_PLANE_STATE */

/* Field PF_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_6_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS              0
#define LP_NN_MSS_TENSST_6_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_WIDTH            24
#define LP_NN_MSS_TENSST_6_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK             (0xffffff << LP_NN_MSS_TENSST_6_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_6_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_SET(x)           (((x) & 0xffffff ) << LP_NN_MSS_TENSST_6_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_6_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_CLEAR            (~LP_NN_MSS_TENSST_6_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_6_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_RESET            0x0


/* Register NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE_OFFSET                              0x2038C
#define LP_NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE */

/* Field PF_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_WIDTH          15
#define LP_NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK           (0x7fff << LP_NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_SET(x)         (((x) & 0x7fff ) << LP_NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_6_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_6_ENG_Z_STATE*/
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE_OFFSET                                       0x20390
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_6_ENG_Z_STATE */

/* Field ENG_LAST_Z definitions */
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_LAST_Z_POS                              0
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_LAST_Z_WIDTH                            11
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_LAST_Z_MASK                             (0x7ff << LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_LAST_Z_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_LAST_Z_CLEAR                            (~LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_LAST_Z_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_6_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_6_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_6_ENG_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_ALLOC_Z_POS                             16
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_ALLOC_Z_WIDTH                           11
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_ALLOC_Z_MASK                            (0x7ff << LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_ALLOC_Z_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_ALLOC_Z_CLEAR                           (~LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_6_ENG_Z_STATE__ENG_ALLOC_Z_RESET                           0x0


/* Register NN_MSS_TENSST_6_ENG_X_STATE*/
#define LP_NN_MSS_TENSST_6_ENG_X_STATE_OFFSET                                       0x20394
#define LP_NN_MSS_TENSST_6_ENG_X_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_6_ENG_X_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_6_ENG_X_STATE */

/* Field ENG_LAST_X definitions */
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_LAST_X_POS                              0
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_LAST_X_WIDTH                            11
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_LAST_X_MASK                             (0x7ff << LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_LAST_X_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_LAST_X_CLEAR                            (~LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_LAST_X_MASK)
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_LAST_X_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_6_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_6_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_6_ENG_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_ALLOC_X_POS                             16
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_ALLOC_X_WIDTH                           11
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_ALLOC_X_MASK                            (0x7ff << LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_ALLOC_X_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_ALLOC_X_CLEAR                           (~LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_6_ENG_X_STATE__ENG_ALLOC_X_RESET                           0x0


/* Register NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE_OFFSET                              0x20398
#define LP_NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE */

/* Field ENG_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_WIDTH          24
#define LP_NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK           (0xffffff << LP_NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_SET(x)         (((x) & 0xffffff ) << LP_NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_6_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE_OFFSET                             0x2039C
#define LP_NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE_SIZE                               32
#define LP_NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE_RESET                              0x0

/* Fields for register NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE */

/* Field ENG_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS          0
#define LP_NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_WIDTH        15
#define LP_NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK         (0x7fff << LP_NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_SET(x)       (((x) & 0x7fff ) << LP_NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_CLEAR        (~LP_NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_6_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_RESET        0x0


/* Register NN_MSS_TENSST_6_PF_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_6_PF_ACCESS_CNT_OFFSET                                     0x203A0
#define LP_NN_MSS_TENSST_6_PF_ACCESS_CNT_SIZE                                       32
#define LP_NN_MSS_TENSST_6_PF_ACCESS_CNT_RESET                                      0x0

/* Fields for register NN_MSS_TENSST_6_PF_ACCESS_CNT */

/* Field PF_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_6_PF_ACCESS_CNT__PF_ACCESS_CNT_POS                         0
#define LP_NN_MSS_TENSST_6_PF_ACCESS_CNT__PF_ACCESS_CNT_WIDTH                       20
#define LP_NN_MSS_TENSST_6_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK                        (0xfffff << LP_NN_MSS_TENSST_6_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_6_PF_ACCESS_CNT__PF_ACCESS_CNT_SET(x)                      (((x) & 0xfffff ) << LP_NN_MSS_TENSST_6_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_6_PF_ACCESS_CNT__PF_ACCESS_CNT_CLEAR                       (~LP_NN_MSS_TENSST_6_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_6_PF_ACCESS_CNT__PF_ACCESS_CNT_RESET                       0x0


/* Register NN_MSS_TENSST_6_PF_MISS_CNT*/
#define LP_NN_MSS_TENSST_6_PF_MISS_CNT_OFFSET                                       0x203A4
#define LP_NN_MSS_TENSST_6_PF_MISS_CNT_SIZE                                         32
#define LP_NN_MSS_TENSST_6_PF_MISS_CNT_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_6_PF_MISS_CNT */

/* Field PF_MISS_CNT definitions */
#define LP_NN_MSS_TENSST_6_PF_MISS_CNT__PF_MISS_CNT_POS                             0
#define LP_NN_MSS_TENSST_6_PF_MISS_CNT__PF_MISS_CNT_WIDTH                           20
#define LP_NN_MSS_TENSST_6_PF_MISS_CNT__PF_MISS_CNT_MASK                            (0xfffff << LP_NN_MSS_TENSST_6_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_6_PF_MISS_CNT__PF_MISS_CNT_SET(x)                          (((x) & 0xfffff ) << LP_NN_MSS_TENSST_6_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_6_PF_MISS_CNT__PF_MISS_CNT_CLEAR                           (~LP_NN_MSS_TENSST_6_PF_MISS_CNT__PF_MISS_CNT_MASK)
#define LP_NN_MSS_TENSST_6_PF_MISS_CNT__PF_MISS_CNT_RESET                           0x0


/* Register NN_MSS_TENSST_6_ENG_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_6_ENG_ACCESS_CNT_OFFSET                                    0x203A8
#define LP_NN_MSS_TENSST_6_ENG_ACCESS_CNT_SIZE                                      32
#define LP_NN_MSS_TENSST_6_ENG_ACCESS_CNT_RESET                                     0x0

/* Fields for register NN_MSS_TENSST_6_ENG_ACCESS_CNT */

/* Field ENG_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_6_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS                       0
#define LP_NN_MSS_TENSST_6_ENG_ACCESS_CNT__ENG_ACCESS_CNT_WIDTH                     20
#define LP_NN_MSS_TENSST_6_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK                      (0xfffff << LP_NN_MSS_TENSST_6_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_6_ENG_ACCESS_CNT__ENG_ACCESS_CNT_SET(x)                    (((x) & 0xfffff ) << LP_NN_MSS_TENSST_6_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_6_ENG_ACCESS_CNT__ENG_ACCESS_CNT_CLEAR                     (~LP_NN_MSS_TENSST_6_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_6_ENG_ACCESS_CNT__ENG_ACCESS_CNT_RESET                     0x0


/* Register NN_MSS_TENSST_6_ENG_WAIT_CYCLES*/
#define LP_NN_MSS_TENSST_6_ENG_WAIT_CYCLES_OFFSET                                   0x203AC
#define LP_NN_MSS_TENSST_6_ENG_WAIT_CYCLES_SIZE                                     32
#define LP_NN_MSS_TENSST_6_ENG_WAIT_CYCLES_RESET                                    0x0

/* Fields for register NN_MSS_TENSST_6_ENG_WAIT_CYCLES */

/* Field ENG_WAIT_CYCLES definitions */
#define LP_NN_MSS_TENSST_6_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS                     0
#define LP_NN_MSS_TENSST_6_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_WIDTH                   20
#define LP_NN_MSS_TENSST_6_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK                    (0xfffff << LP_NN_MSS_TENSST_6_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_6_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_SET(x)                  (((x) & 0xfffff ) << LP_NN_MSS_TENSST_6_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_6_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_CLEAR                   (~LP_NN_MSS_TENSST_6_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK)
#define LP_NN_MSS_TENSST_6_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_RESET                   0x0


/* Register NN_MSS_TENSST_6_AHB_RD_BYTES*/
#define LP_NN_MSS_TENSST_6_AHB_RD_BYTES_OFFSET                                      0x203BC
#define LP_NN_MSS_TENSST_6_AHB_RD_BYTES_SIZE                                        32
#define LP_NN_MSS_TENSST_6_AHB_RD_BYTES_RESET                                       0x0

/* Fields for register NN_MSS_TENSST_6_AHB_RD_BYTES */

/* Field AHB_RD_BYTES definitions */
#define LP_NN_MSS_TENSST_6_AHB_RD_BYTES__AHB_RD_BYTES_POS                           0
#define LP_NN_MSS_TENSST_6_AHB_RD_BYTES__AHB_RD_BYTES_WIDTH                         24
#define LP_NN_MSS_TENSST_6_AHB_RD_BYTES__AHB_RD_BYTES_MASK                          (0xffffff << LP_NN_MSS_TENSST_6_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_6_AHB_RD_BYTES__AHB_RD_BYTES_SET(x)                        (((x) & 0xffffff ) << LP_NN_MSS_TENSST_6_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_6_AHB_RD_BYTES__AHB_RD_BYTES_CLEAR                         (~LP_NN_MSS_TENSST_6_AHB_RD_BYTES__AHB_RD_BYTES_MASK)
#define LP_NN_MSS_TENSST_6_AHB_RD_BYTES__AHB_RD_BYTES_RESET                         0x0


/* Register NN_MSS_TENSST_7_PF_Z_STATE*/
#define LP_NN_MSS_TENSST_7_PF_Z_STATE_OFFSET                                        0x203C0
#define LP_NN_MSS_TENSST_7_PF_Z_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_7_PF_Z_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_7_PF_Z_STATE */

/* Field PF_LAST_Z definitions */
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_LAST_Z_POS                                0
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_LAST_Z_WIDTH                              11
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_LAST_Z_MASK                               (0x7ff << LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_LAST_Z_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_LAST_Z_POS)
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_LAST_Z_CLEAR                              (~LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_LAST_Z_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_7_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_7_PF_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_7_PF_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_ALLOC_Z_POS                               16
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_ALLOC_Z_WIDTH                             11
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_ALLOC_Z_MASK                              (0x7ff << LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_ALLOC_Z_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_ALLOC_Z_CLEAR                             (~LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_7_PF_Z_STATE__PF_ALLOC_Z_RESET                             0x0


/* Register NN_MSS_TENSST_7_PF_X_STATE*/
#define LP_NN_MSS_TENSST_7_PF_X_STATE_OFFSET                                        0x203C4
#define LP_NN_MSS_TENSST_7_PF_X_STATE_SIZE                                          32
#define LP_NN_MSS_TENSST_7_PF_X_STATE_RESET                                         0x0

/* Fields for register NN_MSS_TENSST_7_PF_X_STATE */

/* Field PF_LAST_X definitions */
#define LP_NN_MSS_TENSST_7_PF_X_STATE__PF_LAST_X_POS                                0
#define LP_NN_MSS_TENSST_7_PF_X_STATE__PF_LAST_X_WIDTH                              11
#define LP_NN_MSS_TENSST_7_PF_X_STATE__PF_LAST_X_MASK                               (0x7ff << LP_NN_MSS_TENSST_7_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_7_PF_X_STATE__PF_LAST_X_SET(x)                             (((x) & 0x7ff ) << LP_NN_MSS_TENSST_7_PF_X_STATE__PF_LAST_X_POS)
#define LP_NN_MSS_TENSST_7_PF_X_STATE__PF_LAST_X_CLEAR                              (~LP_NN_MSS_TENSST_7_PF_X_STATE__PF_LAST_X_MASK)
#define LP_NN_MSS_TENSST_7_PF_X_STATE__PF_LAST_X_RESET                              0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_7_PF_X_STATE__RESERVED_POS                                 11
#define LP_NN_MSS_TENSST_7_PF_X_STATE__RESERVED_WIDTH                               5
#define LP_NN_MSS_TENSST_7_PF_X_STATE__RESERVED_MASK                                (0x1f << LP_NN_MSS_TENSST_7_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_7_PF_X_STATE__RESERVED_SET(x)                              (((x) & 0x1f ) << LP_NN_MSS_TENSST_7_PF_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_7_PF_X_STATE__RESERVED_CLEAR                               (~LP_NN_MSS_TENSST_7_PF_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_7_PF_X_STATE__RESERVED_RESET                               0x0

/* Field PF_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_7_PF_X_STATE__PF_ALLOC_X_POS                               16
#define LP_NN_MSS_TENSST_7_PF_X_STATE__PF_ALLOC_X_WIDTH                             11
#define LP_NN_MSS_TENSST_7_PF_X_STATE__PF_ALLOC_X_MASK                              (0x7ff << LP_NN_MSS_TENSST_7_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_7_PF_X_STATE__PF_ALLOC_X_SET(x)                            (((x) & 0x7ff ) << LP_NN_MSS_TENSST_7_PF_X_STATE__PF_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_7_PF_X_STATE__PF_ALLOC_X_CLEAR                             (~LP_NN_MSS_TENSST_7_PF_X_STATE__PF_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_7_PF_X_STATE__PF_ALLOC_X_RESET                             0x0


/* Register NN_MSS_TENSST_7_PF_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_7_PF_LAST_PLANE_STATE_OFFSET                               0x203C8
#define LP_NN_MSS_TENSST_7_PF_LAST_PLANE_STATE_SIZE                                 32
#define LP_NN_MSS_TENSST_7_PF_LAST_PLANE_STATE_RESET                                0x0

/* Fields for register NN_MSS_TENSST_7_PF_LAST_PLANE_STATE */

/* Field PF_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_7_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS              0
#define LP_NN_MSS_TENSST_7_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_WIDTH            24
#define LP_NN_MSS_TENSST_7_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK             (0xffffff << LP_NN_MSS_TENSST_7_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_7_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_SET(x)           (((x) & 0xffffff ) << LP_NN_MSS_TENSST_7_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_7_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_CLEAR            (~LP_NN_MSS_TENSST_7_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_7_PF_LAST_PLANE_STATE__PF_LAST_PLANE_ADDR_RESET            0x0


/* Register NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE_OFFSET                              0x203CC
#define LP_NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE */

/* Field PF_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_WIDTH          15
#define LP_NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK           (0x7fff << LP_NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_SET(x)         (((x) & 0x7fff ) << LP_NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_7_PF_ALLOC_PLANE_STATE__PF_ALLOC_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_7_ENG_Z_STATE*/
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE_OFFSET                                       0x203D0
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_7_ENG_Z_STATE */

/* Field ENG_LAST_Z definitions */
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_LAST_Z_POS                              0
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_LAST_Z_WIDTH                            11
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_LAST_Z_MASK                             (0x7ff << LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_LAST_Z_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_LAST_Z_POS)
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_LAST_Z_CLEAR                            (~LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_LAST_Z_MASK)
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_LAST_Z_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_7_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_7_ENG_Z_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_7_ENG_Z_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_Z definitions */
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_ALLOC_Z_POS                             16
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_ALLOC_Z_WIDTH                           11
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_ALLOC_Z_MASK                            (0x7ff << LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_ALLOC_Z_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_ALLOC_Z_POS)
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_ALLOC_Z_CLEAR                           (~LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_ALLOC_Z_MASK)
#define LP_NN_MSS_TENSST_7_ENG_Z_STATE__ENG_ALLOC_Z_RESET                           0x0


/* Register NN_MSS_TENSST_7_ENG_X_STATE*/
#define LP_NN_MSS_TENSST_7_ENG_X_STATE_OFFSET                                       0x203D4
#define LP_NN_MSS_TENSST_7_ENG_X_STATE_SIZE                                         32
#define LP_NN_MSS_TENSST_7_ENG_X_STATE_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_7_ENG_X_STATE */

/* Field ENG_LAST_X definitions */
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_LAST_X_POS                              0
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_LAST_X_WIDTH                            11
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_LAST_X_MASK                             (0x7ff << LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_LAST_X_SET(x)                           (((x) & 0x7ff ) << LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_LAST_X_POS)
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_LAST_X_CLEAR                            (~LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_LAST_X_MASK)
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_LAST_X_RESET                            0x0

/* Field RESERVED definitions */
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__RESERVED_POS                                11
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__RESERVED_WIDTH                              5
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__RESERVED_MASK                               (0x1f << LP_NN_MSS_TENSST_7_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__RESERVED_SET(x)                             (((x) & 0x1f ) << LP_NN_MSS_TENSST_7_ENG_X_STATE__RESERVED_POS)
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__RESERVED_CLEAR                              (~LP_NN_MSS_TENSST_7_ENG_X_STATE__RESERVED_MASK)
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__RESERVED_RESET                              0x0

/* Field ENG_ALLOC_X definitions */
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_ALLOC_X_POS                             16
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_ALLOC_X_WIDTH                           11
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_ALLOC_X_MASK                            (0x7ff << LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_ALLOC_X_SET(x)                          (((x) & 0x7ff ) << LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_ALLOC_X_POS)
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_ALLOC_X_CLEAR                           (~LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_ALLOC_X_MASK)
#define LP_NN_MSS_TENSST_7_ENG_X_STATE__ENG_ALLOC_X_RESET                           0x0


/* Register NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE*/
#define LP_NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE_OFFSET                              0x203D8
#define LP_NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE_SIZE                                32
#define LP_NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE_RESET                               0x0

/* Fields for register NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE */

/* Field ENG_LAST_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS            0
#define LP_NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_WIDTH          24
#define LP_NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK           (0xffffff << LP_NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_SET(x)         (((x) & 0xffffff ) << LP_NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_CLEAR          (~LP_NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_7_ENG_LAST_PLANE_STATE__ENG_LAST_PLANE_ADDR_RESET          0x0


/* Register NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE*/
#define LP_NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE_OFFSET                             0x203DC
#define LP_NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE_SIZE                               32
#define LP_NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE_RESET                              0x0

/* Fields for register NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE */

/* Field ENG_ALLOC_PLANE_ADDR definitions */
#define LP_NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS          0
#define LP_NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_WIDTH        15
#define LP_NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK         (0x7fff << LP_NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_SET(x)       (((x) & 0x7fff ) << LP_NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_POS)
#define LP_NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_CLEAR        (~LP_NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_MASK)
#define LP_NN_MSS_TENSST_7_ENG_ALLOC_PLANE_STATE__ENG_ALLOC_PLANE_ADDR_RESET        0x0


/* Register NN_MSS_TENSST_7_PF_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_7_PF_ACCESS_CNT_OFFSET                                     0x203E0
#define LP_NN_MSS_TENSST_7_PF_ACCESS_CNT_SIZE                                       32
#define LP_NN_MSS_TENSST_7_PF_ACCESS_CNT_RESET                                      0x0

/* Fields for register NN_MSS_TENSST_7_PF_ACCESS_CNT */

/* Field PF_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_7_PF_ACCESS_CNT__PF_ACCESS_CNT_POS                         0
#define LP_NN_MSS_TENSST_7_PF_ACCESS_CNT__PF_ACCESS_CNT_WIDTH                       20
#define LP_NN_MSS_TENSST_7_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK                        (0xfffff << LP_NN_MSS_TENSST_7_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_7_PF_ACCESS_CNT__PF_ACCESS_CNT_SET(x)                      (((x) & 0xfffff ) << LP_NN_MSS_TENSST_7_PF_ACCESS_CNT__PF_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_7_PF_ACCESS_CNT__PF_ACCESS_CNT_CLEAR                       (~LP_NN_MSS_TENSST_7_PF_ACCESS_CNT__PF_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_7_PF_ACCESS_CNT__PF_ACCESS_CNT_RESET                       0x0


/* Register NN_MSS_TENSST_7_PF_MISS_CNT*/
#define LP_NN_MSS_TENSST_7_PF_MISS_CNT_OFFSET                                       0x203E4
#define LP_NN_MSS_TENSST_7_PF_MISS_CNT_SIZE                                         32
#define LP_NN_MSS_TENSST_7_PF_MISS_CNT_RESET                                        0x0

/* Fields for register NN_MSS_TENSST_7_PF_MISS_CNT */

/* Field PF_MISS_CNT definitions */
#define LP_NN_MSS_TENSST_7_PF_MISS_CNT__PF_MISS_CNT_POS                             0
#define LP_NN_MSS_TENSST_7_PF_MISS_CNT__PF_MISS_CNT_WIDTH                           20
#define LP_NN_MSS_TENSST_7_PF_MISS_CNT__PF_MISS_CNT_MASK                            (0xfffff << LP_NN_MSS_TENSST_7_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_7_PF_MISS_CNT__PF_MISS_CNT_SET(x)                          (((x) & 0xfffff ) << LP_NN_MSS_TENSST_7_PF_MISS_CNT__PF_MISS_CNT_POS)
#define LP_NN_MSS_TENSST_7_PF_MISS_CNT__PF_MISS_CNT_CLEAR                           (~LP_NN_MSS_TENSST_7_PF_MISS_CNT__PF_MISS_CNT_MASK)
#define LP_NN_MSS_TENSST_7_PF_MISS_CNT__PF_MISS_CNT_RESET                           0x0


/* Register NN_MSS_TENSST_7_ENG_ACCESS_CNT*/
#define LP_NN_MSS_TENSST_7_ENG_ACCESS_CNT_OFFSET                                    0x203E8
#define LP_NN_MSS_TENSST_7_ENG_ACCESS_CNT_SIZE                                      32
#define LP_NN_MSS_TENSST_7_ENG_ACCESS_CNT_RESET                                     0x0

/* Fields for register NN_MSS_TENSST_7_ENG_ACCESS_CNT */

/* Field ENG_ACCESS_CNT definitions */
#define LP_NN_MSS_TENSST_7_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS                       0
#define LP_NN_MSS_TENSST_7_ENG_ACCESS_CNT__ENG_ACCESS_CNT_WIDTH                     20
#define LP_NN_MSS_TENSST_7_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK                      (0xfffff << LP_NN_MSS_TENSST_7_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_7_ENG_ACCESS_CNT__ENG_ACCESS_CNT_SET(x)                    (((x) & 0xfffff ) << LP_NN_MSS_TENSST_7_ENG_ACCESS_CNT__ENG_ACCESS_CNT_POS)
#define LP_NN_MSS_TENSST_7_ENG_ACCESS_CNT__ENG_ACCESS_CNT_CLEAR                     (~LP_NN_MSS_TENSST_7_ENG_ACCESS_CNT__ENG_ACCESS_CNT_MASK)
#define LP_NN_MSS_TENSST_7_ENG_ACCESS_CNT__ENG_ACCESS_CNT_RESET                     0x0


/* Register NN_MSS_TENSST_7_ENG_WAIT_CYCLES*/
#define LP_NN_MSS_TENSST_7_ENG_WAIT_CYCLES_OFFSET                                   0x203EC
#define LP_NN_MSS_TENSST_7_ENG_WAIT_CYCLES_SIZE                                     32
#define LP_NN_MSS_TENSST_7_ENG_WAIT_CYCLES_RESET                                    0x0

/* Fields for register NN_MSS_TENSST_7_ENG_WAIT_CYCLES */

/* Field ENG_WAIT_CYCLES definitions */
#define LP_NN_MSS_TENSST_7_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS                     0
#define LP_NN_MSS_TENSST_7_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_WIDTH                   20
#define LP_NN_MSS_TENSST_7_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK                    (0xfffff << LP_NN_MSS_TENSST_7_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_7_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_SET(x)                  (((x) & 0xfffff ) << LP_NN_MSS_TENSST_7_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_POS)
#define LP_NN_MSS_TENSST_7_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_CLEAR                   (~LP_NN_MSS_TENSST_7_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_MASK)
#define LP_NN_MSS_TENSST_7_ENG_WAIT_CYCLES__ENG_WAIT_CYCLES_RESET                   0x0


/* Register NN_MSS_TENSST_7_AHB_RD_BYTES*/
#define LP_NN_MSS_TENSST_7_AHB_RD_BYTES_OFFSET                                      0x203FC
#define LP_NN_MSS_TENSST_7_AHB_RD_BYTES_SIZE                                        32
#define LP_NN_MSS_TENSST_7_AHB_RD_BYTES_RESET                                       0x0

/* Fields for register NN_MSS_TENSST_7_AHB_RD_BYTES */

/* Field AHB_RD_BYTES definitions */
#define LP_NN_MSS_TENSST_7_AHB_RD_BYTES__AHB_RD_BYTES_POS                           0
#define LP_NN_MSS_TENSST_7_AHB_RD_BYTES__AHB_RD_BYTES_WIDTH                         24
#define LP_NN_MSS_TENSST_7_AHB_RD_BYTES__AHB_RD_BYTES_MASK                          (0xffffff << LP_NN_MSS_TENSST_7_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_7_AHB_RD_BYTES__AHB_RD_BYTES_SET(x)                        (((x) & 0xffffff ) << LP_NN_MSS_TENSST_7_AHB_RD_BYTES__AHB_RD_BYTES_POS)
#define LP_NN_MSS_TENSST_7_AHB_RD_BYTES__AHB_RD_BYTES_CLEAR                         (~LP_NN_MSS_TENSST_7_AHB_RD_BYTES__AHB_RD_BYTES_MASK)
#define LP_NN_MSS_TENSST_7_AHB_RD_BYTES__AHB_RD_BYTES_RESET                         0x0


/* Register NN_MSS_MEM*/
#define LP_NN_MSS_MEM_OFFSET                                                        0x30000
#define LP_NN_MSS_MEM_SIZE                                                          32
#define LP_NN_MSS_MEM_RESET                                                         0x0

/* Fields for register NN_MSS_MEM */

/* Field MEMORY definitions */
#define LP_NN_MSS_MEM__MEMORY_POS                                                   0
#define LP_NN_MSS_MEM__MEMORY_WIDTH                                                 32
#define LP_NN_MSS_MEM__MEMORY_MASK                                                  (0xffffffff << LP_NN_MSS_MEM__MEMORY_POS)
#define LP_NN_MSS_MEM__MEMORY_SET(x)                                                (((x) & 0xffffffff ) << LP_NN_MSS_MEM__MEMORY_POS)
#define LP_NN_MSS_MEM__MEMORY_CLEAR                                                 (~LP_NN_MSS_MEM__MEMORY_MASK)
#define LP_NN_MSS_MEM__MEMORY_RESET                                                 0x0


/* Register NN_MSS_MEM1*/
#define LP_NN_MSS_MEM1_OFFSET                                                       0x80000
#define LP_NN_MSS_MEM1_SIZE                                                         32
#define LP_NN_MSS_MEM1_RESET                                                        0x0

/* Fields for register NN_MSS_MEM1 */

/* Field MEMORY definitions */
#define LP_NN_MSS_MEM1__MEMORY_POS                                                  0
#define LP_NN_MSS_MEM1__MEMORY_WIDTH                                                32
#define LP_NN_MSS_MEM1__MEMORY_MASK                                                 (0xffffffff << LP_NN_MSS_MEM1__MEMORY_POS)
#define LP_NN_MSS_MEM1__MEMORY_SET(x)                                               (((x) & 0xffffffff ) << LP_NN_MSS_MEM1__MEMORY_POS)
#define LP_NN_MSS_MEM1__MEMORY_CLEAR                                                (~LP_NN_MSS_MEM1__MEMORY_MASK)
#define LP_NN_MSS_MEM1__MEMORY_RESET                                                0x0


#ifdef __cplusplus
}
#endif

#endif // _LP_NN_MSS_REGISTERS_H_
