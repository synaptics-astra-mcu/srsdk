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

#ifndef _LP_GPIO_REGISTERS_H_
#define _LP_GPIO_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define LP_GPIO_S_BASE_ADDRESS                                                      MEMMAP_LP_GPIO_BASE_ADDRESS
#define LP_GPIO_S_END_ADDRESS                                                       MEMMAP_LP_GPIO_END_ADDRESS

#define LP_GPIO_NS_BASE_ADDRESS                                                     MEMMAP_LP_GPIO_NS_BASE_ADDRESS
#define LP_GPIO_NS_END_ADDRESS                                                      MEMMAP_LP_GPIO_NS_END_ADDRESS

#define LP_GPIO_BASE_ADDRESS                                                        LP_GPIO_S_BASE_ADDRESS
#define LP_GPIO_END_ADDRESS                                                         LP_GPIO_S_END_ADDRESS

/* Register GPIO_SWPORTA_DR */
#define LP_GPIO_SWPORTA_DR_OFFSET                                                   0x0
#define LP_GPIO_SWPORTA_DR_SIZE                                                     32
#define LP_GPIO_SWPORTA_DR_RESET                                                    0x0

/* Fields for register GPIO_SWPORTA_DR */

/* Field RSVD_GPIO_SWPORTA_DR definitions */
#define LP_GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_POS                                4
#define LP_GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_WIDTH                              28
#define LP_GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_MASK                               (0xfffffff << LP_GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_POS)
#define LP_GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_SET(x)                             (((x) & 0xfffffff ) << LP_GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_POS)
#define LP_GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_CLEAR                              (~LP_GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_MASK)
#define LP_GPIO_SWPORTA_DR__RSVD_GPIO_SWPORTA_DR_RESET                              0x0

/* Field GPIO_SWPORTA_DR definitions */
#define LP_GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_POS                                     0
#define LP_GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_WIDTH                                   4
#define LP_GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_MASK                                    (0xf << LP_GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_POS)
#define LP_GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_SET(x)                                  (((x) & 0xf ) << LP_GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_POS)
#define LP_GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_CLEAR                                   (~LP_GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_MASK)
#define LP_GPIO_SWPORTA_DR__GPIO_SWPORTA_DR_RESET                                   0x0

/* Register GPIO_SWPORTA_DDR */
#define LP_GPIO_SWPORTA_DDR_OFFSET                                                  0x4
#define LP_GPIO_SWPORTA_DDR_SIZE                                                    32
#define LP_GPIO_SWPORTA_DDR_RESET                                                   0x0

/* Fields for register GPIO_SWPORTA_DDR */

/* Field RSVD_GPIO_SWPORTA_DDR definitions */
#define LP_GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_POS                              4
#define LP_GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_WIDTH                            28
#define LP_GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_MASK                             (0xfffffff << LP_GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_POS)
#define LP_GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_SET(x)                           (((x) & 0xfffffff ) << LP_GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_POS)
#define LP_GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_CLEAR                            (~LP_GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_MASK)
#define LP_GPIO_SWPORTA_DDR__RSVD_GPIO_SWPORTA_DDR_RESET                            0x0

/* Field GPIO_SWPORTA_DDR definitions */
#define LP_GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_POS                                   0
#define LP_GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_WIDTH                                 4
#define LP_GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_MASK                                  (0xf << LP_GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_POS)
#define LP_GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_SET(x)                                (((x) & 0xf ) << LP_GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_POS)
#define LP_GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_CLEAR                                 (~LP_GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_MASK)
#define LP_GPIO_SWPORTA_DDR__GPIO_SWPORTA_DDR_RESET                                 0x0

/* Register GPIO_INTEN */
#define LP_GPIO_INTEN_OFFSET                                                        0x30
#define LP_GPIO_INTEN_SIZE                                                          32
#define LP_GPIO_INTEN_RESET                                                         0x0

/* Fields for register GPIO_INTEN */

/* Field RSVD_GPIO_INTEN definitions */
#define LP_GPIO_INTEN__RSVD_GPIO_INTEN_POS                                          4
#define LP_GPIO_INTEN__RSVD_GPIO_INTEN_WIDTH                                        28
#define LP_GPIO_INTEN__RSVD_GPIO_INTEN_MASK                                         (0xfffffff << LP_GPIO_INTEN__RSVD_GPIO_INTEN_POS)
#define LP_GPIO_INTEN__RSVD_GPIO_INTEN_SET(x)                                       (((x) & 0xfffffff ) << LP_GPIO_INTEN__RSVD_GPIO_INTEN_POS)
#define LP_GPIO_INTEN__RSVD_GPIO_INTEN_CLEAR                                        (~LP_GPIO_INTEN__RSVD_GPIO_INTEN_MASK)
#define LP_GPIO_INTEN__RSVD_GPIO_INTEN_RESET                                        0x0

/* Field GPIO_INTEN definitions */
#define LP_GPIO_INTEN__GPIO_INTEN_POS                                               0
#define LP_GPIO_INTEN__GPIO_INTEN_WIDTH                                             4
#define LP_GPIO_INTEN__GPIO_INTEN_MASK                                              (0xf << LP_GPIO_INTEN__GPIO_INTEN_POS)
#define LP_GPIO_INTEN__GPIO_INTEN_SET(x)                                            (((x) & 0xf ) << LP_GPIO_INTEN__GPIO_INTEN_POS)
#define LP_GPIO_INTEN__GPIO_INTEN_CLEAR                                             (~LP_GPIO_INTEN__GPIO_INTEN_MASK)
#define LP_GPIO_INTEN__GPIO_INTEN_RESET                                             0x0

/* Register GPIO_INTMASK */
#define LP_GPIO_INTMASK_OFFSET                                                      0x34
#define LP_GPIO_INTMASK_SIZE                                                        32
#define LP_GPIO_INTMASK_RESET                                                       0x0

/* Fields for register GPIO_INTMASK */

/* Field RSVD_GPIO_INTMASK definitions */
#define LP_GPIO_INTMASK__RSVD_GPIO_INTMASK_POS                                      4
#define LP_GPIO_INTMASK__RSVD_GPIO_INTMASK_WIDTH                                    28
#define LP_GPIO_INTMASK__RSVD_GPIO_INTMASK_MASK                                     (0xfffffff << LP_GPIO_INTMASK__RSVD_GPIO_INTMASK_POS)
#define LP_GPIO_INTMASK__RSVD_GPIO_INTMASK_SET(x)                                   (((x) & 0xfffffff ) << LP_GPIO_INTMASK__RSVD_GPIO_INTMASK_POS)
#define LP_GPIO_INTMASK__RSVD_GPIO_INTMASK_CLEAR                                    (~LP_GPIO_INTMASK__RSVD_GPIO_INTMASK_MASK)
#define LP_GPIO_INTMASK__RSVD_GPIO_INTMASK_RESET                                    0x0

/* Field GPIO_INTMASK definitions */
#define LP_GPIO_INTMASK__GPIO_INTMASK_POS                                           0
#define LP_GPIO_INTMASK__GPIO_INTMASK_WIDTH                                         4
#define LP_GPIO_INTMASK__GPIO_INTMASK_MASK                                          (0xf << LP_GPIO_INTMASK__GPIO_INTMASK_POS)
#define LP_GPIO_INTMASK__GPIO_INTMASK_SET(x)                                        (((x) & 0xf ) << LP_GPIO_INTMASK__GPIO_INTMASK_POS)
#define LP_GPIO_INTMASK__GPIO_INTMASK_CLEAR                                         (~LP_GPIO_INTMASK__GPIO_INTMASK_MASK)
#define LP_GPIO_INTMASK__GPIO_INTMASK_RESET                                         0x0

/* Register GPIO_INTTYPE_LEVEL */
#define LP_GPIO_INTTYPE_LEVEL_OFFSET                                                0x38
#define LP_GPIO_INTTYPE_LEVEL_SIZE                                                  32
#define LP_GPIO_INTTYPE_LEVEL_RESET                                                 0x0

/* Fields for register GPIO_INTTYPE_LEVEL */

/* Field RSVD_GPIO_INTTYPE_LEVEL definitions */
#define LP_GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_POS                          4
#define LP_GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_WIDTH                        28
#define LP_GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_MASK                         (0xfffffff << LP_GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_POS)
#define LP_GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_SET(x)                       (((x) & 0xfffffff ) << LP_GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_POS)
#define LP_GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_CLEAR                        (~LP_GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_MASK)
#define LP_GPIO_INTTYPE_LEVEL__RSVD_GPIO_INTTYPE_LEVEL_RESET                        0x0

/* Field GPIO_INTTYPE_LEVEL definitions */
#define LP_GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_POS                               0
#define LP_GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_WIDTH                             4
#define LP_GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_MASK                              (0xf << LP_GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_POS)
#define LP_GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_SET(x)                            (((x) & 0xf ) << LP_GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_POS)
#define LP_GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_CLEAR                             (~LP_GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_MASK)
#define LP_GPIO_INTTYPE_LEVEL__GPIO_INTTYPE_LEVEL_RESET                             0x0

/* Register GPIO_INT_POLARITY */
#define LP_GPIO_INT_POLARITY_OFFSET                                                 0x3c
#define LP_GPIO_INT_POLARITY_SIZE                                                   32
#define LP_GPIO_INT_POLARITY_RESET                                                  0x0

/* Fields for register GPIO_INT_POLARITY */

/* Field RSVD_GPIO_INT_POLARITY definitions */
#define LP_GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_POS                            4
#define LP_GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_WIDTH                          28
#define LP_GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_MASK                           (0xfffffff << LP_GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_POS)
#define LP_GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_SET(x)                         (((x) & 0xfffffff ) << LP_GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_POS)
#define LP_GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_CLEAR                          (~LP_GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_MASK)
#define LP_GPIO_INT_POLARITY__RSVD_GPIO_INT_POLARITY_RESET                          0x0

/* Field GPIO_INT_POLARITY definitions */
#define LP_GPIO_INT_POLARITY__GPIO_INT_POLARITY_POS                                 0
#define LP_GPIO_INT_POLARITY__GPIO_INT_POLARITY_WIDTH                               4
#define LP_GPIO_INT_POLARITY__GPIO_INT_POLARITY_MASK                                (0xf << LP_GPIO_INT_POLARITY__GPIO_INT_POLARITY_POS)
#define LP_GPIO_INT_POLARITY__GPIO_INT_POLARITY_SET(x)                              (((x) & 0xf ) << LP_GPIO_INT_POLARITY__GPIO_INT_POLARITY_POS)
#define LP_GPIO_INT_POLARITY__GPIO_INT_POLARITY_CLEAR                               (~LP_GPIO_INT_POLARITY__GPIO_INT_POLARITY_MASK)
#define LP_GPIO_INT_POLARITY__GPIO_INT_POLARITY_RESET                               0x0

/* Register GPIO_INTSTATUS */
#define LP_GPIO_INTSTATUS_OFFSET                                                    0x40
#define LP_GPIO_INTSTATUS_SIZE                                                      32
#define LP_GPIO_INTSTATUS_RESET                                                     0x0

/* Fields for register GPIO_INTSTATUS */

/* Field RSVD_GPIO_INTSTATUS definitions */
#define LP_GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_POS                                  4
#define LP_GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_WIDTH                                28
#define LP_GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_MASK                                 (0xfffffff << LP_GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_POS)
#define LP_GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_SET(x)                               (((x) & 0xfffffff ) << LP_GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_POS)
#define LP_GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_CLEAR                                (~LP_GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_MASK)
#define LP_GPIO_INTSTATUS__RSVD_GPIO_INTSTATUS_RESET                                0x0

/* Field GPIO_INTSTATUS definitions */
#define LP_GPIO_INTSTATUS__GPIO_INTSTATUS_POS                                       0
#define LP_GPIO_INTSTATUS__GPIO_INTSTATUS_WIDTH                                     4
#define LP_GPIO_INTSTATUS__GPIO_INTSTATUS_MASK                                      (0xf << LP_GPIO_INTSTATUS__GPIO_INTSTATUS_POS)
#define LP_GPIO_INTSTATUS__GPIO_INTSTATUS_SET(x)                                    (((x) & 0xf ) << LP_GPIO_INTSTATUS__GPIO_INTSTATUS_POS)
#define LP_GPIO_INTSTATUS__GPIO_INTSTATUS_CLEAR                                     (~LP_GPIO_INTSTATUS__GPIO_INTSTATUS_MASK)
#define LP_GPIO_INTSTATUS__GPIO_INTSTATUS_RESET                                     0x0

/* Register GPIO_RAW_INTSTATUS */
#define LP_GPIO_RAW_INTSTATUS_OFFSET                                                0x44
#define LP_GPIO_RAW_INTSTATUS_SIZE                                                  32
#define LP_GPIO_RAW_INTSTATUS_RESET                                                 0x0

/* Fields for register GPIO_RAW_INTSTATUS */

/* Field RSVD_GPIO_RAW_INTMASK definitions */
#define LP_GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_POS                            4
#define LP_GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_WIDTH                          28
#define LP_GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_MASK                           (0xfffffff << LP_GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_POS)
#define LP_GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_SET(x)                         (((x) & 0xfffffff ) << LP_GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_POS)
#define LP_GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_CLEAR                          (~LP_GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_MASK)
#define LP_GPIO_RAW_INTSTATUS__RSVD_GPIO_RAW_INTMASK_RESET                          0x0

/* Field GPIO_RAW_INTSTATUS definitions */
#define LP_GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_POS                               0
#define LP_GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_WIDTH                             4
#define LP_GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_MASK                              (0xf << LP_GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_POS)
#define LP_GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_SET(x)                            (((x) & 0xf ) << LP_GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_POS)
#define LP_GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_CLEAR                             (~LP_GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_MASK)
#define LP_GPIO_RAW_INTSTATUS__GPIO_RAW_INTSTATUS_RESET                             0x0

/* Register GPIO_DEBOUNCE */
#define LP_GPIO_DEBOUNCE_OFFSET                                                     0x48
#define LP_GPIO_DEBOUNCE_SIZE                                                       32
#define LP_GPIO_DEBOUNCE_RESET                                                      0x0

/* Fields for register GPIO_DEBOUNCE */

/* Field RSVD_GPIO_DEBOUNCE definitions */
#define LP_GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_POS                                    4
#define LP_GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_WIDTH                                  28
#define LP_GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_MASK                                   (0xfffffff << LP_GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_POS)
#define LP_GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_SET(x)                                 (((x) & 0xfffffff ) << LP_GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_POS)
#define LP_GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_CLEAR                                  (~LP_GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_MASK)
#define LP_GPIO_DEBOUNCE__RSVD_GPIO_DEBOUNCE_RESET                                  0x0

/* Field GPIO_DEBOUNCE definitions */
#define LP_GPIO_DEBOUNCE__GPIO_DEBOUNCE_POS                                         0
#define LP_GPIO_DEBOUNCE__GPIO_DEBOUNCE_WIDTH                                       4
#define LP_GPIO_DEBOUNCE__GPIO_DEBOUNCE_MASK                                        (0xf << LP_GPIO_DEBOUNCE__GPIO_DEBOUNCE_POS)
#define LP_GPIO_DEBOUNCE__GPIO_DEBOUNCE_SET(x)                                      (((x) & 0xf ) << LP_GPIO_DEBOUNCE__GPIO_DEBOUNCE_POS)
#define LP_GPIO_DEBOUNCE__GPIO_DEBOUNCE_CLEAR                                       (~LP_GPIO_DEBOUNCE__GPIO_DEBOUNCE_MASK)
#define LP_GPIO_DEBOUNCE__GPIO_DEBOUNCE_RESET                                       0x0

/* Register GPIO_PORTA_EOI */
#define LP_GPIO_PORTA_EOI_OFFSET                                                    0x4c
#define LP_GPIO_PORTA_EOI_SIZE                                                      32
#define LP_GPIO_PORTA_EOI_RESET                                                     0x0

/* Fields for register GPIO_PORTA_EOI */

/* Field RSVD_GPIO_PORTA_EOI definitions */
#define LP_GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_POS                                  4
#define LP_GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_WIDTH                                28
#define LP_GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_MASK                                 (0xfffffff << LP_GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_POS)
#define LP_GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_SET(x)                               (((x) & 0xfffffff ) << LP_GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_POS)
#define LP_GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_CLEAR                                (~LP_GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_MASK)
#define LP_GPIO_PORTA_EOI__RSVD_GPIO_PORTA_EOI_RESET                                0x0

/* Field GPIO_PORTA_EOI definitions */
#define LP_GPIO_PORTA_EOI__GPIO_PORTA_EOI_POS                                       0
#define LP_GPIO_PORTA_EOI__GPIO_PORTA_EOI_WIDTH                                     4
#define LP_GPIO_PORTA_EOI__GPIO_PORTA_EOI_MASK                                      (0xf << LP_GPIO_PORTA_EOI__GPIO_PORTA_EOI_POS)
#define LP_GPIO_PORTA_EOI__GPIO_PORTA_EOI_SET(x)                                    (((x) & 0xf ) << LP_GPIO_PORTA_EOI__GPIO_PORTA_EOI_POS)
#define LP_GPIO_PORTA_EOI__GPIO_PORTA_EOI_CLEAR                                     (~LP_GPIO_PORTA_EOI__GPIO_PORTA_EOI_MASK)
#define LP_GPIO_PORTA_EOI__GPIO_PORTA_EOI_RESET                                     0x0

/* Register GPIO_EXT_PORTA */
#define LP_GPIO_EXT_PORTA_OFFSET                                                    0x50
#define LP_GPIO_EXT_PORTA_SIZE                                                      32
#define LP_GPIO_EXT_PORTA_RESET                                                     0x0

/* Fields for register GPIO_EXT_PORTA */

/* Field RSVD_GPIO_EXT_PORTA definitions */
#define LP_GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_POS                                  4
#define LP_GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_WIDTH                                28
#define LP_GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_MASK                                 (0xfffffff << LP_GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_POS)
#define LP_GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_SET(x)                               (((x) & 0xfffffff ) << LP_GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_POS)
#define LP_GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_CLEAR                                (~LP_GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_MASK)
#define LP_GPIO_EXT_PORTA__RSVD_GPIO_EXT_PORTA_RESET                                0x0

/* Field GPIO_EXT_PORTA definitions */
#define LP_GPIO_EXT_PORTA__GPIO_EXT_PORTA_POS                                       0
#define LP_GPIO_EXT_PORTA__GPIO_EXT_PORTA_WIDTH                                     4
#define LP_GPIO_EXT_PORTA__GPIO_EXT_PORTA_MASK                                      (0xf << LP_GPIO_EXT_PORTA__GPIO_EXT_PORTA_POS)
#define LP_GPIO_EXT_PORTA__GPIO_EXT_PORTA_SET(x)                                    (((x) & 0xf ) << LP_GPIO_EXT_PORTA__GPIO_EXT_PORTA_POS)
#define LP_GPIO_EXT_PORTA__GPIO_EXT_PORTA_CLEAR                                     (~LP_GPIO_EXT_PORTA__GPIO_EXT_PORTA_MASK)
#define LP_GPIO_EXT_PORTA__GPIO_EXT_PORTA_RESET                                     0x0

/* Register GPIO_LS_SYNC */
#define LP_GPIO_LS_SYNC_OFFSET                                                      0x60
#define LP_GPIO_LS_SYNC_SIZE                                                        32
#define LP_GPIO_LS_SYNC_RESET                                                       0x0

/* Fields for register GPIO_LS_SYNC */

/* Field RSVD_GPIO_LS_SYNC definitions */
#define LP_GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_POS                                      1
#define LP_GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_WIDTH                                    31
#define LP_GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_MASK                                     (0x7fffffff << LP_GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_POS)
#define LP_GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_SET(x)                                   (((x) & 0x7fffffff ) << LP_GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_POS)
#define LP_GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_CLEAR                                    (~LP_GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_MASK)
#define LP_GPIO_LS_SYNC__RSVD_GPIO_LS_SYNC_RESET                                    0x0

/* Field GPIO_LS_SYNC definitions */
#define LP_GPIO_LS_SYNC__GPIO_LS_SYNC_POS                                           0
#define LP_GPIO_LS_SYNC__GPIO_LS_SYNC_WIDTH                                         1
#define LP_GPIO_LS_SYNC__GPIO_LS_SYNC_MASK                                          (0x1 << LP_GPIO_LS_SYNC__GPIO_LS_SYNC_POS)
#define LP_GPIO_LS_SYNC__GPIO_LS_SYNC_SET(x)                                        (((x) & 0x1 ) << LP_GPIO_LS_SYNC__GPIO_LS_SYNC_POS)
#define LP_GPIO_LS_SYNC__GPIO_LS_SYNC_CLEAR                                         (~LP_GPIO_LS_SYNC__GPIO_LS_SYNC_MASK)
#define LP_GPIO_LS_SYNC__GPIO_LS_SYNC_RESET                                         0x0

/* Register GPIO_ID_CODE */
#define LP_GPIO_ID_CODE_OFFSET                                                      0x64
#define LP_GPIO_ID_CODE_SIZE                                                        32
#define LP_GPIO_ID_CODE_RESET                                                       0x0

/* Fields for register GPIO_ID_CODE */

/* Field GPIO_ID_CODE definitions */
#define LP_GPIO_ID_CODE__GPIO_ID_CODE_POS                                           0
#define LP_GPIO_ID_CODE__GPIO_ID_CODE_WIDTH                                         32
#define LP_GPIO_ID_CODE__GPIO_ID_CODE_MASK                                          (0xffffffff << LP_GPIO_ID_CODE__GPIO_ID_CODE_POS)
#define LP_GPIO_ID_CODE__GPIO_ID_CODE_SET(x)                                        (((x) & 0xffffffff ) << LP_GPIO_ID_CODE__GPIO_ID_CODE_POS)
#define LP_GPIO_ID_CODE__GPIO_ID_CODE_CLEAR                                         (~LP_GPIO_ID_CODE__GPIO_ID_CODE_MASK)
#define LP_GPIO_ID_CODE__GPIO_ID_CODE_RESET                                         0x0

/* Register GPIO_INT_BOTHEDGE */
#define LP_GPIO_INT_BOTHEDGE_OFFSET                                                 0x68
#define LP_GPIO_INT_BOTHEDGE_SIZE                                                   32
#define LP_GPIO_INT_BOTHEDGE_RESET                                                  0x0

/* Fields for register GPIO_INT_BOTHEDGE */

/* Field RSVD_GPIO_INT_BOTHEDGE definitions */
#define LP_GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_POS                            4
#define LP_GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_WIDTH                          28
#define LP_GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_MASK                           (0xfffffff << LP_GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_POS)
#define LP_GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_SET(x)                         (((x) & 0xfffffff ) << LP_GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_POS)
#define LP_GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_CLEAR                          (~LP_GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_MASK)
#define LP_GPIO_INT_BOTHEDGE__RSVD_GPIO_INT_BOTHEDGE_RESET                          0x0

/* Field GPIO_INT_BOTHEDGE definitions */
#define LP_GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_POS                                 0
#define LP_GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_WIDTH                               4
#define LP_GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_MASK                                (0xf << LP_GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_POS)
#define LP_GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_SET(x)                              (((x) & 0xf ) << LP_GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_POS)
#define LP_GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_CLEAR                               (~LP_GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_MASK)
#define LP_GPIO_INT_BOTHEDGE__GPIO_INT_BOTHEDGE_RESET                               0x0

/* Register GPIO_VER_ID_CODE */
#define LP_GPIO_VER_ID_CODE_OFFSET                                                  0x6c
#define LP_GPIO_VER_ID_CODE_SIZE                                                    32
#define LP_GPIO_VER_ID_CODE_RESET                                                   0x3231342a

/* Fields for register GPIO_VER_ID_CODE */

/* Field GPIO_VER_ID_CODE definitions */
#define LP_GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_POS                                   0
#define LP_GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_WIDTH                                 32
#define LP_GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_MASK                                  (0xffffffff << LP_GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_POS)
#define LP_GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_SET(x)                                (((x) & 0xffffffff ) << LP_GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_POS)
#define LP_GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_CLEAR                                 (~LP_GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_MASK)
#define LP_GPIO_VER_ID_CODE__GPIO_VER_ID_CODE_RESET                                 0x3231342a

/* Register GPIO_CONFIG_REG2 */
#define LP_GPIO_CONFIG_REG2_OFFSET                                                  0x70
#define LP_GPIO_CONFIG_REG2_SIZE                                                    32
#define LP_GPIO_CONFIG_REG2_RESET                                                   0x39ce3

/* Fields for register GPIO_CONFIG_REG2 */

/* Field RSVD_GPIO_CONFIG_REG2 definitions */
#define LP_GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_POS                              20
#define LP_GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_WIDTH                            12
#define LP_GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_MASK                             (0xfff << LP_GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_POS)
#define LP_GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_SET(x)                           (((x) & 0xfff ) << LP_GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_POS)
#define LP_GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_CLEAR                            (~LP_GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_MASK)
#define LP_GPIO_CONFIG_REG2__RSVD_GPIO_CONFIG_REG2_RESET                            0x0

/* Field ENCODED_ID_PWIDTH_D definitions */
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_POS                                15
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_WIDTH                              5
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_MASK                               (0x1f << LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_POS)
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_SET(x)                             (((x) & 0x1f ) << LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_POS)
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_CLEAR                              (~LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_MASK)
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_D_RESET                              0x7

/* Field ENCODED_ID_PWIDTH_C definitions */
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_POS                                10
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_WIDTH                              5
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_MASK                               (0x1f << LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_POS)
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_SET(x)                             (((x) & 0x1f ) << LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_POS)
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_CLEAR                              (~LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_MASK)
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_C_RESET                              0x7

/* Field ENCODED_ID_PWIDTH_B definitions */
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_POS                                5
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_WIDTH                              5
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_MASK                               (0x1f << LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_POS)
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_SET(x)                             (((x) & 0x1f ) << LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_POS)
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_CLEAR                              (~LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_MASK)
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_B_RESET                              0x7

/* Field ENCODED_ID_PWIDTH_A definitions */
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_POS                                0
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_WIDTH                              5
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_MASK                               (0x1f << LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_POS)
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_SET(x)                             (((x) & 0x1f ) << LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_POS)
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_CLEAR                              (~LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_MASK)
#define LP_GPIO_CONFIG_REG2__ENCODED_ID_PWIDTH_A_RESET                              0x3

/* Register GPIO_CONFIG_REG1 */
#define LP_GPIO_CONFIG_REG1_OFFSET                                                  0x74
#define LP_GPIO_CONFIG_REG1_SIZE                                                    32
#define LP_GPIO_CONFIG_REG1_RESET                                                   0x3ff0f2

/* Fields for register GPIO_CONFIG_REG1 */

/* Field RSVD_GPIO_CONFIG_REG1 definitions */
#define LP_GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_POS                              22
#define LP_GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_WIDTH                            10
#define LP_GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_MASK                             (0x3ff << LP_GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_POS)
#define LP_GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_SET(x)                           (((x) & 0x3ff ) << LP_GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_POS)
#define LP_GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_CLEAR                            (~LP_GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_MASK)
#define LP_GPIO_CONFIG_REG1__RSVD_GPIO_CONFIG_REG1_RESET                            0x0

/* Field INTERRUPT_BOTH_EDGE_TYPE definitions */
#define LP_GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_POS                           21
#define LP_GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_WIDTH                         1
#define LP_GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_MASK                          (0x1 << LP_GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_POS)
#define LP_GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_SET(x)                        (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_POS)
#define LP_GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_CLEAR                         (~LP_GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_MASK)
#define LP_GPIO_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_RESET                         0x1

/* Field ENCODED_ID_WIDTH definitions */
#define LP_GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_POS                                   16
#define LP_GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_WIDTH                                 5
#define LP_GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_MASK                                  (0x1f << LP_GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_POS)
#define LP_GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_SET(x)                                (((x) & 0x1f ) << LP_GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_POS)
#define LP_GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_CLEAR                                 (~LP_GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_MASK)
#define LP_GPIO_CONFIG_REG1__ENCODED_ID_WIDTH_RESET                                 0x1f

/* Field GPIO_ID definitions */
#define LP_GPIO_CONFIG_REG1__GPIO_ID_POS                                            15
#define LP_GPIO_CONFIG_REG1__GPIO_ID_WIDTH                                          1
#define LP_GPIO_CONFIG_REG1__GPIO_ID_MASK                                           (0x1 << LP_GPIO_CONFIG_REG1__GPIO_ID_POS)
#define LP_GPIO_CONFIG_REG1__GPIO_ID_SET(x)                                         (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__GPIO_ID_POS)
#define LP_GPIO_CONFIG_REG1__GPIO_ID_CLEAR                                          (~LP_GPIO_CONFIG_REG1__GPIO_ID_MASK)
#define LP_GPIO_CONFIG_REG1__GPIO_ID_RESET                                          0x1

/* Field ADD_ENCODED_PARAMS definitions */
#define LP_GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_POS                                 14
#define LP_GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_WIDTH                               1
#define LP_GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_MASK                                (0x1 << LP_GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_POS)
#define LP_GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_SET(x)                              (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_POS)
#define LP_GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_CLEAR                               (~LP_GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_MASK)
#define LP_GPIO_CONFIG_REG1__ADD_ENCODED_PARAMS_RESET                               0x1

/* Field DEBOUNCE definitions */
#define LP_GPIO_CONFIG_REG1__DEBOUNCE_POS                                           13
#define LP_GPIO_CONFIG_REG1__DEBOUNCE_WIDTH                                         1
#define LP_GPIO_CONFIG_REG1__DEBOUNCE_MASK                                          (0x1 << LP_GPIO_CONFIG_REG1__DEBOUNCE_POS)
#define LP_GPIO_CONFIG_REG1__DEBOUNCE_SET(x)                                        (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__DEBOUNCE_POS)
#define LP_GPIO_CONFIG_REG1__DEBOUNCE_CLEAR                                         (~LP_GPIO_CONFIG_REG1__DEBOUNCE_MASK)
#define LP_GPIO_CONFIG_REG1__DEBOUNCE_RESET                                         0x1

/* Field PORTA_INTR definitions */
#define LP_GPIO_CONFIG_REG1__PORTA_INTR_POS                                         12
#define LP_GPIO_CONFIG_REG1__PORTA_INTR_WIDTH                                       1
#define LP_GPIO_CONFIG_REG1__PORTA_INTR_MASK                                        (0x1 << LP_GPIO_CONFIG_REG1__PORTA_INTR_POS)
#define LP_GPIO_CONFIG_REG1__PORTA_INTR_SET(x)                                      (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__PORTA_INTR_POS)
#define LP_GPIO_CONFIG_REG1__PORTA_INTR_CLEAR                                       (~LP_GPIO_CONFIG_REG1__PORTA_INTR_MASK)
#define LP_GPIO_CONFIG_REG1__PORTA_INTR_RESET                                       0x1

/* Field HW_PORTD definitions */
#define LP_GPIO_CONFIG_REG1__HW_PORTD_POS                                           11
#define LP_GPIO_CONFIG_REG1__HW_PORTD_WIDTH                                         1
#define LP_GPIO_CONFIG_REG1__HW_PORTD_MASK                                          (0x1 << LP_GPIO_CONFIG_REG1__HW_PORTD_POS)
#define LP_GPIO_CONFIG_REG1__HW_PORTD_SET(x)                                        (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__HW_PORTD_POS)
#define LP_GPIO_CONFIG_REG1__HW_PORTD_CLEAR                                         (~LP_GPIO_CONFIG_REG1__HW_PORTD_MASK)
#define LP_GPIO_CONFIG_REG1__HW_PORTD_RESET                                         0x0

/* Field HW_PORTC definitions */
#define LP_GPIO_CONFIG_REG1__HW_PORTC_POS                                           10
#define LP_GPIO_CONFIG_REG1__HW_PORTC_WIDTH                                         1
#define LP_GPIO_CONFIG_REG1__HW_PORTC_MASK                                          (0x1 << LP_GPIO_CONFIG_REG1__HW_PORTC_POS)
#define LP_GPIO_CONFIG_REG1__HW_PORTC_SET(x)                                        (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__HW_PORTC_POS)
#define LP_GPIO_CONFIG_REG1__HW_PORTC_CLEAR                                         (~LP_GPIO_CONFIG_REG1__HW_PORTC_MASK)
#define LP_GPIO_CONFIG_REG1__HW_PORTC_RESET                                         0x0

/* Field HW_PORTB definitions */
#define LP_GPIO_CONFIG_REG1__HW_PORTB_POS                                           9
#define LP_GPIO_CONFIG_REG1__HW_PORTB_WIDTH                                         1
#define LP_GPIO_CONFIG_REG1__HW_PORTB_MASK                                          (0x1 << LP_GPIO_CONFIG_REG1__HW_PORTB_POS)
#define LP_GPIO_CONFIG_REG1__HW_PORTB_SET(x)                                        (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__HW_PORTB_POS)
#define LP_GPIO_CONFIG_REG1__HW_PORTB_CLEAR                                         (~LP_GPIO_CONFIG_REG1__HW_PORTB_MASK)
#define LP_GPIO_CONFIG_REG1__HW_PORTB_RESET                                         0x0

/* Field HW_PORTA definitions */
#define LP_GPIO_CONFIG_REG1__HW_PORTA_POS                                           8
#define LP_GPIO_CONFIG_REG1__HW_PORTA_WIDTH                                         1
#define LP_GPIO_CONFIG_REG1__HW_PORTA_MASK                                          (0x1 << LP_GPIO_CONFIG_REG1__HW_PORTA_POS)
#define LP_GPIO_CONFIG_REG1__HW_PORTA_SET(x)                                        (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__HW_PORTA_POS)
#define LP_GPIO_CONFIG_REG1__HW_PORTA_CLEAR                                         (~LP_GPIO_CONFIG_REG1__HW_PORTA_MASK)
#define LP_GPIO_CONFIG_REG1__HW_PORTA_RESET                                         0x0

/* Field PORTD_SINGLE_CTL definitions */
#define LP_GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_POS                                   7
#define LP_GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_WIDTH                                 1
#define LP_GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_MASK                                  (0x1 << LP_GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_POS)
#define LP_GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_SET(x)                                (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_POS)
#define LP_GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_CLEAR                                 (~LP_GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_MASK)
#define LP_GPIO_CONFIG_REG1__PORTD_SINGLE_CTL_RESET                                 0x1

/* Field PORTC_SINGLE_CTL definitions */
#define LP_GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_POS                                   6
#define LP_GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_WIDTH                                 1
#define LP_GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_MASK                                  (0x1 << LP_GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_POS)
#define LP_GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_SET(x)                                (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_POS)
#define LP_GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_CLEAR                                 (~LP_GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_MASK)
#define LP_GPIO_CONFIG_REG1__PORTC_SINGLE_CTL_RESET                                 0x1

/* Field PORTB_SINGLE_CTL definitions */
#define LP_GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_POS                                   5
#define LP_GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_WIDTH                                 1
#define LP_GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_MASK                                  (0x1 << LP_GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_POS)
#define LP_GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_SET(x)                                (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_POS)
#define LP_GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_CLEAR                                 (~LP_GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_MASK)
#define LP_GPIO_CONFIG_REG1__PORTB_SINGLE_CTL_RESET                                 0x1

/* Field PORTA_SINGLE_CTL definitions */
#define LP_GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_POS                                   4
#define LP_GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_WIDTH                                 1
#define LP_GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_MASK                                  (0x1 << LP_GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_POS)
#define LP_GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_SET(x)                                (((x) & 0x1 ) << LP_GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_POS)
#define LP_GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_CLEAR                                 (~LP_GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_MASK)
#define LP_GPIO_CONFIG_REG1__PORTA_SINGLE_CTL_RESET                                 0x1

/* Field NUM_PORTS definitions */
#define LP_GPIO_CONFIG_REG1__NUM_PORTS_POS                                          2
#define LP_GPIO_CONFIG_REG1__NUM_PORTS_WIDTH                                        2
#define LP_GPIO_CONFIG_REG1__NUM_PORTS_MASK                                         (0x3 << LP_GPIO_CONFIG_REG1__NUM_PORTS_POS)
#define LP_GPIO_CONFIG_REG1__NUM_PORTS_SET(x)                                       (((x) & 0x3 ) << LP_GPIO_CONFIG_REG1__NUM_PORTS_POS)
#define LP_GPIO_CONFIG_REG1__NUM_PORTS_CLEAR                                        (~LP_GPIO_CONFIG_REG1__NUM_PORTS_MASK)
#define LP_GPIO_CONFIG_REG1__NUM_PORTS_RESET                                        0x0

/* Field APB_DATA_WIDTH definitions */
#define LP_GPIO_CONFIG_REG1__APB_DATA_WIDTH_POS                                     0
#define LP_GPIO_CONFIG_REG1__APB_DATA_WIDTH_WIDTH                                   2
#define LP_GPIO_CONFIG_REG1__APB_DATA_WIDTH_MASK                                    (0x3 << LP_GPIO_CONFIG_REG1__APB_DATA_WIDTH_POS)
#define LP_GPIO_CONFIG_REG1__APB_DATA_WIDTH_SET(x)                                  (((x) & 0x3 ) << LP_GPIO_CONFIG_REG1__APB_DATA_WIDTH_POS)
#define LP_GPIO_CONFIG_REG1__APB_DATA_WIDTH_CLEAR                                   (~LP_GPIO_CONFIG_REG1__APB_DATA_WIDTH_MASK)
#define LP_GPIO_CONFIG_REG1__APB_DATA_WIDTH_RESET                                   0x2


#ifdef __cplusplus
}
#endif

#endif // _LP_GPIO_REGISTERS_H_
