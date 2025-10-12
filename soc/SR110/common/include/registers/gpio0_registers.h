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

#ifndef _GPIO0_REGISTERS_H_
#define _GPIO0_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define GPIO0_S_BASE_ADDRESS                                                        MEMMAP_GPIO0_BASE_ADDRESS
#define GPIO0_S_END_ADDRESS                                                         MEMMAP_GPIO0_END_ADDRESS

#define GPIO0_NS_BASE_ADDRESS                                                       MEMMAP_GPIO0_NS_BASE_ADDRESS
#define GPIO0_NS_END_ADDRESS                                                        MEMMAP_GPIO0_NS_END_ADDRESS

#define GPIO0_BASE_ADDRESS                                                          GPIO0_S_BASE_ADDRESS
#define GPIO0_END_ADDRESS                                                           GPIO0_S_END_ADDRESS

/* Register SWPORTA_DR */
#define GPIO0_SWPORTA_DR_OFFSET                                                     0x0
#define GPIO0_SWPORTA_DR_SIZE                                                       32
#define GPIO0_SWPORTA_DR_RESET                                                      0x0

/* Fields for register SWPORTA_DR */

/* Field SWPORTA_DR definitions */
#define GPIO0_SWPORTA_DR__SWPORTA_DR_POS                                            0
#define GPIO0_SWPORTA_DR__SWPORTA_DR_WIDTH                                          32
#define GPIO0_SWPORTA_DR__SWPORTA_DR_MASK                                           (0xffffffff << GPIO0_SWPORTA_DR__SWPORTA_DR_POS)
#define GPIO0_SWPORTA_DR__SWPORTA_DR_SET(x)                                         (((x) & 0xffffffff ) << GPIO0_SWPORTA_DR__SWPORTA_DR_POS)
#define GPIO0_SWPORTA_DR__SWPORTA_DR_CLEAR                                          (~GPIO0_SWPORTA_DR__SWPORTA_DR_MASK)
#define GPIO0_SWPORTA_DR__SWPORTA_DR_RESET                                          0x0

/* Register SWPORTA_DDR */
#define GPIO0_SWPORTA_DDR_OFFSET                                                    0x4
#define GPIO0_SWPORTA_DDR_SIZE                                                      32
#define GPIO0_SWPORTA_DDR_RESET                                                     0x0

/* Fields for register SWPORTA_DDR */

/* Field SWPORTA_DDR definitions */
#define GPIO0_SWPORTA_DDR__SWPORTA_DDR_POS                                          0
#define GPIO0_SWPORTA_DDR__SWPORTA_DDR_WIDTH                                        32
#define GPIO0_SWPORTA_DDR__SWPORTA_DDR_MASK                                         (0xffffffff << GPIO0_SWPORTA_DDR__SWPORTA_DDR_POS)
#define GPIO0_SWPORTA_DDR__SWPORTA_DDR_SET(x)                                       (((x) & 0xffffffff ) << GPIO0_SWPORTA_DDR__SWPORTA_DDR_POS)
#define GPIO0_SWPORTA_DDR__SWPORTA_DDR_CLEAR                                        (~GPIO0_SWPORTA_DDR__SWPORTA_DDR_MASK)
#define GPIO0_SWPORTA_DDR__SWPORTA_DDR_RESET                                        0x0

/* Register INTEN */
#define GPIO0_INTEN_OFFSET                                                          0x30
#define GPIO0_INTEN_SIZE                                                            32
#define GPIO0_INTEN_RESET                                                           0x0

/* Fields for register INTEN */

/* Field INTEN definitions */
#define GPIO0_INTEN__INTEN_POS                                                      0
#define GPIO0_INTEN__INTEN_WIDTH                                                    32
#define GPIO0_INTEN__INTEN_MASK                                                     (0xffffffff << GPIO0_INTEN__INTEN_POS)
#define GPIO0_INTEN__INTEN_SET(x)                                                   (((x) & 0xffffffff ) << GPIO0_INTEN__INTEN_POS)
#define GPIO0_INTEN__INTEN_CLEAR                                                    (~GPIO0_INTEN__INTEN_MASK)
#define GPIO0_INTEN__INTEN_RESET                                                    0x0

/* Register INTMASK */
#define GPIO0_INTMASK_OFFSET                                                        0x34
#define GPIO0_INTMASK_SIZE                                                          32
#define GPIO0_INTMASK_RESET                                                         0x0

/* Fields for register INTMASK */

/* Field INTMASK definitions */
#define GPIO0_INTMASK__INTMASK_POS                                                  0
#define GPIO0_INTMASK__INTMASK_WIDTH                                                32
#define GPIO0_INTMASK__INTMASK_MASK                                                 (0xffffffff << GPIO0_INTMASK__INTMASK_POS)
#define GPIO0_INTMASK__INTMASK_SET(x)                                               (((x) & 0xffffffff ) << GPIO0_INTMASK__INTMASK_POS)
#define GPIO0_INTMASK__INTMASK_CLEAR                                                (~GPIO0_INTMASK__INTMASK_MASK)
#define GPIO0_INTMASK__INTMASK_RESET                                                0x0

/* Register INTTYPE_LEVEL */
#define GPIO0_INTTYPE_LEVEL_OFFSET                                                  0x38
#define GPIO0_INTTYPE_LEVEL_SIZE                                                    32
#define GPIO0_INTTYPE_LEVEL_RESET                                                   0x0

/* Fields for register INTTYPE_LEVEL */

/* Field INTTYPE_LEVEL definitions */
#define GPIO0_INTTYPE_LEVEL__INTTYPE_LEVEL_POS                                      0
#define GPIO0_INTTYPE_LEVEL__INTTYPE_LEVEL_WIDTH                                    32
#define GPIO0_INTTYPE_LEVEL__INTTYPE_LEVEL_MASK                                     (0xffffffff << GPIO0_INTTYPE_LEVEL__INTTYPE_LEVEL_POS)
#define GPIO0_INTTYPE_LEVEL__INTTYPE_LEVEL_SET(x)                                   (((x) & 0xffffffff ) << GPIO0_INTTYPE_LEVEL__INTTYPE_LEVEL_POS)
#define GPIO0_INTTYPE_LEVEL__INTTYPE_LEVEL_CLEAR                                    (~GPIO0_INTTYPE_LEVEL__INTTYPE_LEVEL_MASK)
#define GPIO0_INTTYPE_LEVEL__INTTYPE_LEVEL_RESET                                    0x0

/* Register INT_POLARITY */
#define GPIO0_INT_POLARITY_OFFSET                                                   0x3c
#define GPIO0_INT_POLARITY_SIZE                                                     32
#define GPIO0_INT_POLARITY_RESET                                                    0x0

/* Fields for register INT_POLARITY */

/* Field INT_POLARITY definitions */
#define GPIO0_INT_POLARITY__INT_POLARITY_POS                                        0
#define GPIO0_INT_POLARITY__INT_POLARITY_WIDTH                                      32
#define GPIO0_INT_POLARITY__INT_POLARITY_MASK                                       (0xffffffff << GPIO0_INT_POLARITY__INT_POLARITY_POS)
#define GPIO0_INT_POLARITY__INT_POLARITY_SET(x)                                     (((x) & 0xffffffff ) << GPIO0_INT_POLARITY__INT_POLARITY_POS)
#define GPIO0_INT_POLARITY__INT_POLARITY_CLEAR                                      (~GPIO0_INT_POLARITY__INT_POLARITY_MASK)
#define GPIO0_INT_POLARITY__INT_POLARITY_RESET                                      0x0

/* Register INTSTATUS */
#define GPIO0_INTSTATUS_OFFSET                                                      0x40
#define GPIO0_INTSTATUS_SIZE                                                        32
#define GPIO0_INTSTATUS_RESET                                                       0x0

/* Fields for register INTSTATUS */

/* Field INTSTATUS definitions */
#define GPIO0_INTSTATUS__INTSTATUS_POS                                              0
#define GPIO0_INTSTATUS__INTSTATUS_WIDTH                                            32
#define GPIO0_INTSTATUS__INTSTATUS_MASK                                             (0xffffffff << GPIO0_INTSTATUS__INTSTATUS_POS)
#define GPIO0_INTSTATUS__INTSTATUS_SET(x)                                           (((x) & 0xffffffff ) << GPIO0_INTSTATUS__INTSTATUS_POS)
#define GPIO0_INTSTATUS__INTSTATUS_CLEAR                                            (~GPIO0_INTSTATUS__INTSTATUS_MASK)
#define GPIO0_INTSTATUS__INTSTATUS_RESET                                            0x0

/* Register RAW_INTSTATUS */
#define GPIO0_RAW_INTSTATUS_OFFSET                                                  0x44
#define GPIO0_RAW_INTSTATUS_SIZE                                                    32
#define GPIO0_RAW_INTSTATUS_RESET                                                   0x0

/* Fields for register RAW_INTSTATUS */

/* Field RAW_INTSTATUS definitions */
#define GPIO0_RAW_INTSTATUS__RAW_INTSTATUS_POS                                      0
#define GPIO0_RAW_INTSTATUS__RAW_INTSTATUS_WIDTH                                    32
#define GPIO0_RAW_INTSTATUS__RAW_INTSTATUS_MASK                                     (0xffffffff << GPIO0_RAW_INTSTATUS__RAW_INTSTATUS_POS)
#define GPIO0_RAW_INTSTATUS__RAW_INTSTATUS_SET(x)                                   (((x) & 0xffffffff ) << GPIO0_RAW_INTSTATUS__RAW_INTSTATUS_POS)
#define GPIO0_RAW_INTSTATUS__RAW_INTSTATUS_CLEAR                                    (~GPIO0_RAW_INTSTATUS__RAW_INTSTATUS_MASK)
#define GPIO0_RAW_INTSTATUS__RAW_INTSTATUS_RESET                                    0x0

/* Register DEBOUNCE */
#define GPIO0_DEBOUNCE_OFFSET                                                       0x48
#define GPIO0_DEBOUNCE_SIZE                                                         32
#define GPIO0_DEBOUNCE_RESET                                                        0x0

/* Fields for register DEBOUNCE */

/* Field DEBOUNCE definitions */
#define GPIO0_DEBOUNCE__DEBOUNCE_POS                                                0
#define GPIO0_DEBOUNCE__DEBOUNCE_WIDTH                                              32
#define GPIO0_DEBOUNCE__DEBOUNCE_MASK                                               (0xffffffff << GPIO0_DEBOUNCE__DEBOUNCE_POS)
#define GPIO0_DEBOUNCE__DEBOUNCE_SET(x)                                             (((x) & 0xffffffff ) << GPIO0_DEBOUNCE__DEBOUNCE_POS)
#define GPIO0_DEBOUNCE__DEBOUNCE_CLEAR                                              (~GPIO0_DEBOUNCE__DEBOUNCE_MASK)
#define GPIO0_DEBOUNCE__DEBOUNCE_RESET                                              0x0

/* Register PORTA_EOI */
#define GPIO0_PORTA_EOI_OFFSET                                                      0x4c
#define GPIO0_PORTA_EOI_SIZE                                                        32
#define GPIO0_PORTA_EOI_RESET                                                       0x0

/* Fields for register PORTA_EOI */

/* Field PORTA_EOI definitions */
#define GPIO0_PORTA_EOI__PORTA_EOI_POS                                              0
#define GPIO0_PORTA_EOI__PORTA_EOI_WIDTH                                            32
#define GPIO0_PORTA_EOI__PORTA_EOI_MASK                                             (0xffffffff << GPIO0_PORTA_EOI__PORTA_EOI_POS)
#define GPIO0_PORTA_EOI__PORTA_EOI_SET(x)                                           (((x) & 0xffffffff ) << GPIO0_PORTA_EOI__PORTA_EOI_POS)
#define GPIO0_PORTA_EOI__PORTA_EOI_CLEAR                                            (~GPIO0_PORTA_EOI__PORTA_EOI_MASK)
#define GPIO0_PORTA_EOI__PORTA_EOI_RESET                                            0x0

/* Register EXT_PORTA */
#define GPIO0_EXT_PORTA_OFFSET                                                      0x50
#define GPIO0_EXT_PORTA_SIZE                                                        32
#define GPIO0_EXT_PORTA_RESET                                                       0x0

/* Fields for register EXT_PORTA */

/* Field EXT_PORTA definitions */
#define GPIO0_EXT_PORTA__EXT_PORTA_POS                                              0
#define GPIO0_EXT_PORTA__EXT_PORTA_WIDTH                                            32
#define GPIO0_EXT_PORTA__EXT_PORTA_MASK                                             (0xffffffff << GPIO0_EXT_PORTA__EXT_PORTA_POS)
#define GPIO0_EXT_PORTA__EXT_PORTA_SET(x)                                           (((x) & 0xffffffff ) << GPIO0_EXT_PORTA__EXT_PORTA_POS)
#define GPIO0_EXT_PORTA__EXT_PORTA_CLEAR                                            (~GPIO0_EXT_PORTA__EXT_PORTA_MASK)
#define GPIO0_EXT_PORTA__EXT_PORTA_RESET                                            0x0

/* Register LS_SYNC */
#define GPIO0_LS_SYNC_OFFSET                                                        0x60
#define GPIO0_LS_SYNC_SIZE                                                          32
#define GPIO0_LS_SYNC_RESET                                                         0x0

/* Fields for register LS_SYNC */

/* Field RSVD_LS_SYNC definitions */
#define GPIO0_LS_SYNC__RSVD_LS_SYNC_POS                                             1
#define GPIO0_LS_SYNC__RSVD_LS_SYNC_WIDTH                                           31
#define GPIO0_LS_SYNC__RSVD_LS_SYNC_MASK                                            (0x7fffffff << GPIO0_LS_SYNC__RSVD_LS_SYNC_POS)
#define GPIO0_LS_SYNC__RSVD_LS_SYNC_SET(x)                                          (((x) & 0x7fffffff ) << GPIO0_LS_SYNC__RSVD_LS_SYNC_POS)
#define GPIO0_LS_SYNC__RSVD_LS_SYNC_CLEAR                                           (~GPIO0_LS_SYNC__RSVD_LS_SYNC_MASK)
#define GPIO0_LS_SYNC__RSVD_LS_SYNC_RESET                                           0x0

/* Field LS_SYNC definitions */
#define GPIO0_LS_SYNC__LS_SYNC_POS                                                  0
#define GPIO0_LS_SYNC__LS_SYNC_WIDTH                                                1
#define GPIO0_LS_SYNC__LS_SYNC_MASK                                                 (0x1 << GPIO0_LS_SYNC__LS_SYNC_POS)
#define GPIO0_LS_SYNC__LS_SYNC_SET(x)                                               (((x) & 0x1 ) << GPIO0_LS_SYNC__LS_SYNC_POS)
#define GPIO0_LS_SYNC__LS_SYNC_CLEAR                                                (~GPIO0_LS_SYNC__LS_SYNC_MASK)
#define GPIO0_LS_SYNC__LS_SYNC_RESET                                                0x0

/* Register ID_CODE */
#define GPIO0_ID_CODE_OFFSET                                                        0x64
#define GPIO0_ID_CODE_SIZE                                                          32
#define GPIO0_ID_CODE_RESET                                                         0x0

/* Fields for register ID_CODE */

/* Field ID_CODE definitions */
#define GPIO0_ID_CODE__ID_CODE_POS                                                  0
#define GPIO0_ID_CODE__ID_CODE_WIDTH                                                32
#define GPIO0_ID_CODE__ID_CODE_MASK                                                 (0xffffffff << GPIO0_ID_CODE__ID_CODE_POS)
#define GPIO0_ID_CODE__ID_CODE_SET(x)                                               (((x) & 0xffffffff ) << GPIO0_ID_CODE__ID_CODE_POS)
#define GPIO0_ID_CODE__ID_CODE_CLEAR                                                (~GPIO0_ID_CODE__ID_CODE_MASK)
#define GPIO0_ID_CODE__ID_CODE_RESET                                                0x0

/* Register INT_BOTHEDGE */
#define GPIO0_INT_BOTHEDGE_OFFSET                                                   0x68
#define GPIO0_INT_BOTHEDGE_SIZE                                                     32
#define GPIO0_INT_BOTHEDGE_RESET                                                    0x0

/* Fields for register INT_BOTHEDGE */

/* Field INT_BOTHEDGE definitions */
#define GPIO0_INT_BOTHEDGE__INT_BOTHEDGE_POS                                        0
#define GPIO0_INT_BOTHEDGE__INT_BOTHEDGE_WIDTH                                      32
#define GPIO0_INT_BOTHEDGE__INT_BOTHEDGE_MASK                                       (0xffffffff << GPIO0_INT_BOTHEDGE__INT_BOTHEDGE_POS)
#define GPIO0_INT_BOTHEDGE__INT_BOTHEDGE_SET(x)                                     (((x) & 0xffffffff ) << GPIO0_INT_BOTHEDGE__INT_BOTHEDGE_POS)
#define GPIO0_INT_BOTHEDGE__INT_BOTHEDGE_CLEAR                                      (~GPIO0_INT_BOTHEDGE__INT_BOTHEDGE_MASK)
#define GPIO0_INT_BOTHEDGE__INT_BOTHEDGE_RESET                                      0x0

/* Register VER_ID_CODE */
#define GPIO0_VER_ID_CODE_OFFSET                                                    0x6c
#define GPIO0_VER_ID_CODE_SIZE                                                      32
#define GPIO0_VER_ID_CODE_RESET                                                     0x3231342a

/* Fields for register VER_ID_CODE */

/* Field VER_ID_CODE definitions */
#define GPIO0_VER_ID_CODE__VER_ID_CODE_POS                                          0
#define GPIO0_VER_ID_CODE__VER_ID_CODE_WIDTH                                        32
#define GPIO0_VER_ID_CODE__VER_ID_CODE_MASK                                         (0xffffffff << GPIO0_VER_ID_CODE__VER_ID_CODE_POS)
#define GPIO0_VER_ID_CODE__VER_ID_CODE_SET(x)                                       (((x) & 0xffffffff ) << GPIO0_VER_ID_CODE__VER_ID_CODE_POS)
#define GPIO0_VER_ID_CODE__VER_ID_CODE_CLEAR                                        (~GPIO0_VER_ID_CODE__VER_ID_CODE_MASK)
#define GPIO0_VER_ID_CODE__VER_ID_CODE_RESET                                        0x3231342a

/* Register CONFIG_REG2 */
#define GPIO0_CONFIG_REG2_OFFSET                                                    0x70
#define GPIO0_CONFIG_REG2_SIZE                                                      32
#define GPIO0_CONFIG_REG2_RESET                                                     0x39cff

/* Fields for register CONFIG_REG2 */

/* Field RSVD_CONFIG_REG2 definitions */
#define GPIO0_CONFIG_REG2__RSVD_CONFIG_REG2_POS                                     20
#define GPIO0_CONFIG_REG2__RSVD_CONFIG_REG2_WIDTH                                   12
#define GPIO0_CONFIG_REG2__RSVD_CONFIG_REG2_MASK                                    (0xfff << GPIO0_CONFIG_REG2__RSVD_CONFIG_REG2_POS)
#define GPIO0_CONFIG_REG2__RSVD_CONFIG_REG2_SET(x)                                  (((x) & 0xfff ) << GPIO0_CONFIG_REG2__RSVD_CONFIG_REG2_POS)
#define GPIO0_CONFIG_REG2__RSVD_CONFIG_REG2_CLEAR                                   (~GPIO0_CONFIG_REG2__RSVD_CONFIG_REG2_MASK)
#define GPIO0_CONFIG_REG2__RSVD_CONFIG_REG2_RESET                                   0x0

/* Field ENCODED_ID_PWIDTH_D definitions */
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_D_POS                                  15
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_D_WIDTH                                5
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_D_MASK                                 (0x1f << GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_D_POS)
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_D_SET(x)                               (((x) & 0x1f ) << GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_D_POS)
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_D_CLEAR                                (~GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_D_MASK)
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_D_RESET                                0x7

/* Field ENCODED_ID_PWIDTH_C definitions */
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_C_POS                                  10
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_C_WIDTH                                5
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_C_MASK                                 (0x1f << GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_C_POS)
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_C_SET(x)                               (((x) & 0x1f ) << GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_C_POS)
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_C_CLEAR                                (~GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_C_MASK)
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_C_RESET                                0x7

/* Field ENCODED_ID_PWIDTH_B definitions */
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_B_POS                                  5
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_B_WIDTH                                5
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_B_MASK                                 (0x1f << GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_B_POS)
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_B_SET(x)                               (((x) & 0x1f ) << GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_B_POS)
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_B_CLEAR                                (~GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_B_MASK)
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_B_RESET                                0x7

/* Field ENCODED_ID_PWIDTH_A definitions */
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_A_POS                                  0
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_A_WIDTH                                5
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_A_MASK                                 (0x1f << GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_A_POS)
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_A_SET(x)                               (((x) & 0x1f ) << GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_A_POS)
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_A_CLEAR                                (~GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_A_MASK)
#define GPIO0_CONFIG_REG2__ENCODED_ID_PWIDTH_A_RESET                                0x1f

/* Register CONFIG_REG1 */
#define GPIO0_CONFIG_REG1_OFFSET                                                    0x74
#define GPIO0_CONFIG_REG1_SIZE                                                      32
#define GPIO0_CONFIG_REG1_RESET                                                     0x3ff0f2

/* Fields for register CONFIG_REG1 */

/* Field RSVD_CONFIG_REG1 definitions */
#define GPIO0_CONFIG_REG1__RSVD_CONFIG_REG1_POS                                     22
#define GPIO0_CONFIG_REG1__RSVD_CONFIG_REG1_WIDTH                                   10
#define GPIO0_CONFIG_REG1__RSVD_CONFIG_REG1_MASK                                    (0x3ff << GPIO0_CONFIG_REG1__RSVD_CONFIG_REG1_POS)
#define GPIO0_CONFIG_REG1__RSVD_CONFIG_REG1_SET(x)                                  (((x) & 0x3ff ) << GPIO0_CONFIG_REG1__RSVD_CONFIG_REG1_POS)
#define GPIO0_CONFIG_REG1__RSVD_CONFIG_REG1_CLEAR                                   (~GPIO0_CONFIG_REG1__RSVD_CONFIG_REG1_MASK)
#define GPIO0_CONFIG_REG1__RSVD_CONFIG_REG1_RESET                                   0x0

/* Field INTERRUPT_BOTH_EDGE_TYPE definitions */
#define GPIO0_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_POS                             21
#define GPIO0_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_WIDTH                           1
#define GPIO0_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_MASK                            (0x1 << GPIO0_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_POS)
#define GPIO0_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_SET(x)                          (((x) & 0x1 ) << GPIO0_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_POS)
#define GPIO0_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_CLEAR                           (~GPIO0_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_MASK)
#define GPIO0_CONFIG_REG1__INTERRUPT_BOTH_EDGE_TYPE_RESET                           0x1

/* Field ENCODED_ID_WIDTH definitions */
#define GPIO0_CONFIG_REG1__ENCODED_ID_WIDTH_POS                                     16
#define GPIO0_CONFIG_REG1__ENCODED_ID_WIDTH_WIDTH                                   5
#define GPIO0_CONFIG_REG1__ENCODED_ID_WIDTH_MASK                                    (0x1f << GPIO0_CONFIG_REG1__ENCODED_ID_WIDTH_POS)
#define GPIO0_CONFIG_REG1__ENCODED_ID_WIDTH_SET(x)                                  (((x) & 0x1f ) << GPIO0_CONFIG_REG1__ENCODED_ID_WIDTH_POS)
#define GPIO0_CONFIG_REG1__ENCODED_ID_WIDTH_CLEAR                                   (~GPIO0_CONFIG_REG1__ENCODED_ID_WIDTH_MASK)
#define GPIO0_CONFIG_REG1__ENCODED_ID_WIDTH_RESET                                   0x1f

/* Field ID definitions */
#define GPIO0_CONFIG_REG1__ID_POS                                                   15
#define GPIO0_CONFIG_REG1__ID_WIDTH                                                 1
#define GPIO0_CONFIG_REG1__ID_MASK                                                  (0x1 << GPIO0_CONFIG_REG1__ID_POS)
#define GPIO0_CONFIG_REG1__ID_SET(x)                                                (((x) & 0x1 ) << GPIO0_CONFIG_REG1__ID_POS)
#define GPIO0_CONFIG_REG1__ID_CLEAR                                                 (~GPIO0_CONFIG_REG1__ID_MASK)
#define GPIO0_CONFIG_REG1__ID_RESET                                                 0x1

/* Field ADD_ENCODED_PARAMS definitions */
#define GPIO0_CONFIG_REG1__ADD_ENCODED_PARAMS_POS                                   14
#define GPIO0_CONFIG_REG1__ADD_ENCODED_PARAMS_WIDTH                                 1
#define GPIO0_CONFIG_REG1__ADD_ENCODED_PARAMS_MASK                                  (0x1 << GPIO0_CONFIG_REG1__ADD_ENCODED_PARAMS_POS)
#define GPIO0_CONFIG_REG1__ADD_ENCODED_PARAMS_SET(x)                                (((x) & 0x1 ) << GPIO0_CONFIG_REG1__ADD_ENCODED_PARAMS_POS)
#define GPIO0_CONFIG_REG1__ADD_ENCODED_PARAMS_CLEAR                                 (~GPIO0_CONFIG_REG1__ADD_ENCODED_PARAMS_MASK)
#define GPIO0_CONFIG_REG1__ADD_ENCODED_PARAMS_RESET                                 0x1

/* Field DEBOUNCE definitions */
#define GPIO0_CONFIG_REG1__DEBOUNCE_POS                                             13
#define GPIO0_CONFIG_REG1__DEBOUNCE_WIDTH                                           1
#define GPIO0_CONFIG_REG1__DEBOUNCE_MASK                                            (0x1 << GPIO0_CONFIG_REG1__DEBOUNCE_POS)
#define GPIO0_CONFIG_REG1__DEBOUNCE_SET(x)                                          (((x) & 0x1 ) << GPIO0_CONFIG_REG1__DEBOUNCE_POS)
#define GPIO0_CONFIG_REG1__DEBOUNCE_CLEAR                                           (~GPIO0_CONFIG_REG1__DEBOUNCE_MASK)
#define GPIO0_CONFIG_REG1__DEBOUNCE_RESET                                           0x1

/* Field PORTA_INTR definitions */
#define GPIO0_CONFIG_REG1__PORTA_INTR_POS                                           12
#define GPIO0_CONFIG_REG1__PORTA_INTR_WIDTH                                         1
#define GPIO0_CONFIG_REG1__PORTA_INTR_MASK                                          (0x1 << GPIO0_CONFIG_REG1__PORTA_INTR_POS)
#define GPIO0_CONFIG_REG1__PORTA_INTR_SET(x)                                        (((x) & 0x1 ) << GPIO0_CONFIG_REG1__PORTA_INTR_POS)
#define GPIO0_CONFIG_REG1__PORTA_INTR_CLEAR                                         (~GPIO0_CONFIG_REG1__PORTA_INTR_MASK)
#define GPIO0_CONFIG_REG1__PORTA_INTR_RESET                                         0x1

/* Field HW_PORTD definitions */
#define GPIO0_CONFIG_REG1__HW_PORTD_POS                                             11
#define GPIO0_CONFIG_REG1__HW_PORTD_WIDTH                                           1
#define GPIO0_CONFIG_REG1__HW_PORTD_MASK                                            (0x1 << GPIO0_CONFIG_REG1__HW_PORTD_POS)
#define GPIO0_CONFIG_REG1__HW_PORTD_SET(x)                                          (((x) & 0x1 ) << GPIO0_CONFIG_REG1__HW_PORTD_POS)
#define GPIO0_CONFIG_REG1__HW_PORTD_CLEAR                                           (~GPIO0_CONFIG_REG1__HW_PORTD_MASK)
#define GPIO0_CONFIG_REG1__HW_PORTD_RESET                                           0x0

/* Field HW_PORTC definitions */
#define GPIO0_CONFIG_REG1__HW_PORTC_POS                                             10
#define GPIO0_CONFIG_REG1__HW_PORTC_WIDTH                                           1
#define GPIO0_CONFIG_REG1__HW_PORTC_MASK                                            (0x1 << GPIO0_CONFIG_REG1__HW_PORTC_POS)
#define GPIO0_CONFIG_REG1__HW_PORTC_SET(x)                                          (((x) & 0x1 ) << GPIO0_CONFIG_REG1__HW_PORTC_POS)
#define GPIO0_CONFIG_REG1__HW_PORTC_CLEAR                                           (~GPIO0_CONFIG_REG1__HW_PORTC_MASK)
#define GPIO0_CONFIG_REG1__HW_PORTC_RESET                                           0x0

/* Field HW_PORTB definitions */
#define GPIO0_CONFIG_REG1__HW_PORTB_POS                                             9
#define GPIO0_CONFIG_REG1__HW_PORTB_WIDTH                                           1
#define GPIO0_CONFIG_REG1__HW_PORTB_MASK                                            (0x1 << GPIO0_CONFIG_REG1__HW_PORTB_POS)
#define GPIO0_CONFIG_REG1__HW_PORTB_SET(x)                                          (((x) & 0x1 ) << GPIO0_CONFIG_REG1__HW_PORTB_POS)
#define GPIO0_CONFIG_REG1__HW_PORTB_CLEAR                                           (~GPIO0_CONFIG_REG1__HW_PORTB_MASK)
#define GPIO0_CONFIG_REG1__HW_PORTB_RESET                                           0x0

/* Field HW_PORTA definitions */
#define GPIO0_CONFIG_REG1__HW_PORTA_POS                                             8
#define GPIO0_CONFIG_REG1__HW_PORTA_WIDTH                                           1
#define GPIO0_CONFIG_REG1__HW_PORTA_MASK                                            (0x1 << GPIO0_CONFIG_REG1__HW_PORTA_POS)
#define GPIO0_CONFIG_REG1__HW_PORTA_SET(x)                                          (((x) & 0x1 ) << GPIO0_CONFIG_REG1__HW_PORTA_POS)
#define GPIO0_CONFIG_REG1__HW_PORTA_CLEAR                                           (~GPIO0_CONFIG_REG1__HW_PORTA_MASK)
#define GPIO0_CONFIG_REG1__HW_PORTA_RESET                                           0x0

/* Field PORTD_SINGLE_CTL definitions */
#define GPIO0_CONFIG_REG1__PORTD_SINGLE_CTL_POS                                     7
#define GPIO0_CONFIG_REG1__PORTD_SINGLE_CTL_WIDTH                                   1
#define GPIO0_CONFIG_REG1__PORTD_SINGLE_CTL_MASK                                    (0x1 << GPIO0_CONFIG_REG1__PORTD_SINGLE_CTL_POS)
#define GPIO0_CONFIG_REG1__PORTD_SINGLE_CTL_SET(x)                                  (((x) & 0x1 ) << GPIO0_CONFIG_REG1__PORTD_SINGLE_CTL_POS)
#define GPIO0_CONFIG_REG1__PORTD_SINGLE_CTL_CLEAR                                   (~GPIO0_CONFIG_REG1__PORTD_SINGLE_CTL_MASK)
#define GPIO0_CONFIG_REG1__PORTD_SINGLE_CTL_RESET                                   0x1

/* Field PORTC_SINGLE_CTL definitions */
#define GPIO0_CONFIG_REG1__PORTC_SINGLE_CTL_POS                                     6
#define GPIO0_CONFIG_REG1__PORTC_SINGLE_CTL_WIDTH                                   1
#define GPIO0_CONFIG_REG1__PORTC_SINGLE_CTL_MASK                                    (0x1 << GPIO0_CONFIG_REG1__PORTC_SINGLE_CTL_POS)
#define GPIO0_CONFIG_REG1__PORTC_SINGLE_CTL_SET(x)                                  (((x) & 0x1 ) << GPIO0_CONFIG_REG1__PORTC_SINGLE_CTL_POS)
#define GPIO0_CONFIG_REG1__PORTC_SINGLE_CTL_CLEAR                                   (~GPIO0_CONFIG_REG1__PORTC_SINGLE_CTL_MASK)
#define GPIO0_CONFIG_REG1__PORTC_SINGLE_CTL_RESET                                   0x1

/* Field PORTB_SINGLE_CTL definitions */
#define GPIO0_CONFIG_REG1__PORTB_SINGLE_CTL_POS                                     5
#define GPIO0_CONFIG_REG1__PORTB_SINGLE_CTL_WIDTH                                   1
#define GPIO0_CONFIG_REG1__PORTB_SINGLE_CTL_MASK                                    (0x1 << GPIO0_CONFIG_REG1__PORTB_SINGLE_CTL_POS)
#define GPIO0_CONFIG_REG1__PORTB_SINGLE_CTL_SET(x)                                  (((x) & 0x1 ) << GPIO0_CONFIG_REG1__PORTB_SINGLE_CTL_POS)
#define GPIO0_CONFIG_REG1__PORTB_SINGLE_CTL_CLEAR                                   (~GPIO0_CONFIG_REG1__PORTB_SINGLE_CTL_MASK)
#define GPIO0_CONFIG_REG1__PORTB_SINGLE_CTL_RESET                                   0x1

/* Field PORTA_SINGLE_CTL definitions */
#define GPIO0_CONFIG_REG1__PORTA_SINGLE_CTL_POS                                     4
#define GPIO0_CONFIG_REG1__PORTA_SINGLE_CTL_WIDTH                                   1
#define GPIO0_CONFIG_REG1__PORTA_SINGLE_CTL_MASK                                    (0x1 << GPIO0_CONFIG_REG1__PORTA_SINGLE_CTL_POS)
#define GPIO0_CONFIG_REG1__PORTA_SINGLE_CTL_SET(x)                                  (((x) & 0x1 ) << GPIO0_CONFIG_REG1__PORTA_SINGLE_CTL_POS)
#define GPIO0_CONFIG_REG1__PORTA_SINGLE_CTL_CLEAR                                   (~GPIO0_CONFIG_REG1__PORTA_SINGLE_CTL_MASK)
#define GPIO0_CONFIG_REG1__PORTA_SINGLE_CTL_RESET                                   0x1

/* Field NUM_PORTS definitions */
#define GPIO0_CONFIG_REG1__NUM_PORTS_POS                                            2
#define GPIO0_CONFIG_REG1__NUM_PORTS_WIDTH                                          2
#define GPIO0_CONFIG_REG1__NUM_PORTS_MASK                                           (0x3 << GPIO0_CONFIG_REG1__NUM_PORTS_POS)
#define GPIO0_CONFIG_REG1__NUM_PORTS_SET(x)                                         (((x) & 0x3 ) << GPIO0_CONFIG_REG1__NUM_PORTS_POS)
#define GPIO0_CONFIG_REG1__NUM_PORTS_CLEAR                                          (~GPIO0_CONFIG_REG1__NUM_PORTS_MASK)
#define GPIO0_CONFIG_REG1__NUM_PORTS_RESET                                          0x0

/* Field APB_DATA_WIDTH definitions */
#define GPIO0_CONFIG_REG1__APB_DATA_WIDTH_POS                                       0
#define GPIO0_CONFIG_REG1__APB_DATA_WIDTH_WIDTH                                     2
#define GPIO0_CONFIG_REG1__APB_DATA_WIDTH_MASK                                      (0x3 << GPIO0_CONFIG_REG1__APB_DATA_WIDTH_POS)
#define GPIO0_CONFIG_REG1__APB_DATA_WIDTH_SET(x)                                    (((x) & 0x3 ) << GPIO0_CONFIG_REG1__APB_DATA_WIDTH_POS)
#define GPIO0_CONFIG_REG1__APB_DATA_WIDTH_CLEAR                                     (~GPIO0_CONFIG_REG1__APB_DATA_WIDTH_MASK)
#define GPIO0_CONFIG_REG1__APB_DATA_WIDTH_RESET                                     0x2


#ifdef __cplusplus
}
#endif

#endif // _GPIO0_REGISTERS_H_
