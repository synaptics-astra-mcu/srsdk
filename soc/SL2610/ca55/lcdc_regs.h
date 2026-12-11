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
#ifndef _LCDC_REGS_H_
#define _LCDC_REGS_H_

#include "ctypes.h"
#pragma pack(1)
#ifdef __cplusplus
  extern "C" {
#endif

/* Register LCDC_MEM */
#define LCDC_MEM_OFFSET                                    0x00000000UL
#define LCDC_MEM_SIZE                                      32
#define LCDC_MEM__MEMORY_POS                               0
#define LCDC_MEM__MEMORY_WIDTH                             32
#define LCDC_MEM__MEMORY_MASK                              (0xFFFFFFFF << LCDC_MEM__MEMORY_POS)
#define LCDC_MEM__MEMORY_SET(x)                            (((x) & 0xFFFFFFFF) << LCDC_MEM__MEMORY_POS)
#define LCDC_MEM__MEMORY_CLEAR                             (~LCDC_MEM__MEMORY_MASK)
#define LCDC_MEM__MEMORY_RESET                             0x0


/* Register LCDC_CTRL1 */
#define LCDC_CTRL1_OFFSET                                  0x00008000UL
#define LCDC_CTRL1_SIZE                                    32
#define LCDC_CTRL1__WORDTOT_R0_POS                         0
#define LCDC_CTRL1__WORDTOT_R0_WIDTH                       32
#define LCDC_CTRL1__WORDTOT_R0_MASK                        (0xFFFFFFFF << LCDC_CTRL1__WORDTOT_R0_POS)
#define LCDC_CTRL1__WORDTOT_R0_SET(x)                      (((x) & 0xFFFFFFFF) << LCDC_CTRL1__WORDTOT_R0_POS)
#define LCDC_CTRL1__WORDTOT_R0_CLEAR                       (~LCDC_CTRL1__WORDTOT_R0_MASK)
#define LCDC_CTRL1__WORDTOT_R0_RESET                       0x64


/* Register LCDC_CTRL2 */
#define LCDC_CTRL2_OFFSET                                  0x00008004UL
#define LCDC_CTRL2_SIZE                                    32
#define LCDC_CTRL2__PACKSEL_R0_POS                         0
#define LCDC_CTRL2__PACKSEL_R0_WIDTH                       3
#define LCDC_CTRL2__PACKSEL_R0_MASK                        (0x7 << LCDC_CTRL2__PACKSEL_R0_POS)
#define LCDC_CTRL2__PACKSEL_R0_SET(x)                      (((x) & 0x7) << LCDC_CTRL2__PACKSEL_R0_POS)
#define LCDC_CTRL2__PACKSEL_R0_CLEAR                       (~LCDC_CTRL2__PACKSEL_R0_MASK)
#define LCDC_CTRL2__PACKSEL_R0_RESET                       0x0

#define LCDC_CTRL2__BYTEOFFSETRGB_R0_POS                   3
#define LCDC_CTRL2__BYTEOFFSETRGB_R0_WIDTH                 2
#define LCDC_CTRL2__BYTEOFFSETRGB_R0_MASK                  (0x3 << LCDC_CTRL2__BYTEOFFSETRGB_R0_POS)
#define LCDC_CTRL2__BYTEOFFSETRGB_R0_SET(x)                (((x) & 0x3) << LCDC_CTRL2__BYTEOFFSETRGB_R0_POS)
#define LCDC_CTRL2__BYTEOFFSETRGB_R0_CLEAR                 (~LCDC_CTRL2__BYTEOFFSETRGB_R0_MASK)
#define LCDC_CTRL2__BYTEOFFSETRGB_R0_RESET                 0x0

#define LCDC_CTRL2__NONSTDRESEN_R0_POS                     5
#define LCDC_CTRL2__NONSTDRESEN_R0_WIDTH                   1
#define LCDC_CTRL2__NONSTDRESEN_R0_MASK                    (0x1 << LCDC_CTRL2__NONSTDRESEN_R0_POS)
#define LCDC_CTRL2__NONSTDRESEN_R0_SET(x)                  (((x) & 0x1) << LCDC_CTRL2__NONSTDRESEN_R0_POS)
#define LCDC_CTRL2__NONSTDRESEN_R0_CLEAR                   (~LCDC_CTRL2__NONSTDRESEN_R0_MASK)
#define LCDC_CTRL2__NONSTDRESEN_R0_RESET                   0x0

#define LCDC_CTRL2__FLUSHCNT_R0_POS                        6
#define LCDC_CTRL2__FLUSHCNT_R0_WIDTH                      4
#define LCDC_CTRL2__FLUSHCNT_R0_MASK                       (0xF << LCDC_CTRL2__FLUSHCNT_R0_POS)
#define LCDC_CTRL2__FLUSHCNT_R0_SET(x)                     (((x) & 0xF) << LCDC_CTRL2__FLUSHCNT_R0_POS)
#define LCDC_CTRL2__FLUSHCNT_R0_CLEAR                      (~LCDC_CTRL2__FLUSHCNT_R0_MASK)
#define LCDC_CTRL2__FLUSHCNT_R0_RESET                      0x5

#define LCDC_CTRL2__PIXLINETOT_R0_POS                      10
#define LCDC_CTRL2__PIXLINETOT_R0_WIDTH                    13
#define LCDC_CTRL2__PIXLINETOT_R0_MASK                     (0x1FFF << LCDC_CTRL2__PIXLINETOT_R0_POS)
#define LCDC_CTRL2__PIXLINETOT_R0_SET(x)                   (((x) & 0x1FFF) << LCDC_CTRL2__PIXLINETOT_R0_POS)
#define LCDC_CTRL2__PIXLINETOT_R0_CLEAR                    (~LCDC_CTRL2__PIXLINETOT_R0_MASK)
#define LCDC_CTRL2__PIXLINETOT_R0_RESET                    0x64


/* Register LCDC_CTRL3 */
#define LCDC_CTRL3_OFFSET                                  0x00008008UL
#define LCDC_CTRL3_SIZE                                    32
#define LCDC_CTRL3__CLIENTR0_START_POS                     0
#define LCDC_CTRL3__CLIENTR0_START_WIDTH                   1
#define LCDC_CTRL3__CLIENTR0_START_MASK                    (0x1 << LCDC_CTRL3__CLIENTR0_START_POS)
#define LCDC_CTRL3__CLIENTR0_START_SET(x)                  (((x) & 0x1) << LCDC_CTRL3__CLIENTR0_START_POS)
#define LCDC_CTRL3__CLIENTR0_START_CLEAR                   (~LCDC_CTRL3__CLIENTR0_START_MASK)
#define LCDC_CTRL3__CLIENTR0_START_RESET                   0x0

#define LCDC_CTRL3__CLIENTR0_CLEAR_POS                     1
#define LCDC_CTRL3__CLIENTR0_CLEAR_WIDTH                   1
#define LCDC_CTRL3__CLIENTR0_CLEAR_MASK                    (0x1 << LCDC_CTRL3__CLIENTR0_CLEAR_POS)
#define LCDC_CTRL3__CLIENTR0_CLEAR_SET(x)                  (((x) & 0x1) << LCDC_CTRL3__CLIENTR0_CLEAR_POS)
#define LCDC_CTRL3__CLIENTR0_CLEAR_CLEAR                   (~LCDC_CTRL3__CLIENTR0_CLEAR_MASK)
#define LCDC_CTRL3__CLIENTR0_CLEAR_RESET                   0x0

#define LCDC_CTRL3__CLIENTR1_START_POS                     2
#define LCDC_CTRL3__CLIENTR1_START_WIDTH                   1
#define LCDC_CTRL3__CLIENTR1_START_MASK                    (0x1 << LCDC_CTRL3__CLIENTR1_START_POS)
#define LCDC_CTRL3__CLIENTR1_START_SET(x)                  (((x) & 0x1) << LCDC_CTRL3__CLIENTR1_START_POS)
#define LCDC_CTRL3__CLIENTR1_START_CLEAR                   (~LCDC_CTRL3__CLIENTR1_START_MASK)
#define LCDC_CTRL3__CLIENTR1_START_RESET                   0x0

#define LCDC_CTRL3__CLIENTR1_CLEAR_POS                     3
#define LCDC_CTRL3__CLIENTR1_CLEAR_WIDTH                   1
#define LCDC_CTRL3__CLIENTR1_CLEAR_MASK                    (0x1 << LCDC_CTRL3__CLIENTR1_CLEAR_POS)
#define LCDC_CTRL3__CLIENTR1_CLEAR_SET(x)                  (((x) & 0x1) << LCDC_CTRL3__CLIENTR1_CLEAR_POS)
#define LCDC_CTRL3__CLIENTR1_CLEAR_CLEAR                   (~LCDC_CTRL3__CLIENTR1_CLEAR_MASK)
#define LCDC_CTRL3__CLIENTR1_CLEAR_RESET                   0x0


/* Register LCDC_CTRL4 */
#define LCDC_CTRL4_OFFSET                                  0x0000800CUL
#define LCDC_CTRL4_SIZE                                    32
#define LCDC_CTRL4__BITMAP32_EN_R0_POS                     0
#define LCDC_CTRL4__BITMAP32_EN_R0_WIDTH                   1
#define LCDC_CTRL4__BITMAP32_EN_R0_MASK                    (0x1 << LCDC_CTRL4__BITMAP32_EN_R0_POS)
#define LCDC_CTRL4__BITMAP32_EN_R0_SET(x)                  (((x) & 0x1) << LCDC_CTRL4__BITMAP32_EN_R0_POS)
#define LCDC_CTRL4__BITMAP32_EN_R0_CLEAR                   (~LCDC_CTRL4__BITMAP32_EN_R0_MASK)
#define LCDC_CTRL4__BITMAP32_EN_R0_RESET                   0x0

#define LCDC_CTRL4__BITMAP128_EN_R0_POS                    1
#define LCDC_CTRL4__BITMAP128_EN_R0_WIDTH                  1
#define LCDC_CTRL4__BITMAP128_EN_R0_MASK                   (0x1 << LCDC_CTRL4__BITMAP128_EN_R0_POS)
#define LCDC_CTRL4__BITMAP128_EN_R0_SET(x)                 (((x) & 0x1) << LCDC_CTRL4__BITMAP128_EN_R0_POS)
#define LCDC_CTRL4__BITMAP128_EN_R0_CLEAR                  (~LCDC_CTRL4__BITMAP128_EN_R0_MASK)
#define LCDC_CTRL4__BITMAP128_EN_R0_RESET                  0x0

#define LCDC_CTRL4__EN_SYNCINIT2_WAIT_POS                  2
#define LCDC_CTRL4__EN_SYNCINIT2_WAIT_WIDTH                1
#define LCDC_CTRL4__EN_SYNCINIT2_WAIT_MASK                 (0x1 << LCDC_CTRL4__EN_SYNCINIT2_WAIT_POS)
#define LCDC_CTRL4__EN_SYNCINIT2_WAIT_SET(x)               (((x) & 0x1) << LCDC_CTRL4__EN_SYNCINIT2_WAIT_POS)
#define LCDC_CTRL4__EN_SYNCINIT2_WAIT_CLEAR                (~LCDC_CTRL4__EN_SYNCINIT2_WAIT_MASK)
#define LCDC_CTRL4__EN_SYNCINIT2_WAIT_RESET                0x1

#define LCDC_CTRL4__BITMAP32_EN_R1_POS                     3
#define LCDC_CTRL4__BITMAP32_EN_R1_WIDTH                   1
#define LCDC_CTRL4__BITMAP32_EN_R1_MASK                    (0x1 << LCDC_CTRL4__BITMAP32_EN_R1_POS)
#define LCDC_CTRL4__BITMAP32_EN_R1_SET(x)                  (((x) & 0x1) << LCDC_CTRL4__BITMAP32_EN_R1_POS)
#define LCDC_CTRL4__BITMAP32_EN_R1_CLEAR                   (~LCDC_CTRL4__BITMAP32_EN_R1_MASK)
#define LCDC_CTRL4__BITMAP32_EN_R1_RESET                   0x0

#define LCDC_CTRL4__BITMAP128_EN_R1_POS                    4
#define LCDC_CTRL4__BITMAP128_EN_R1_WIDTH                  1
#define LCDC_CTRL4__BITMAP128_EN_R1_MASK                   (0x1 << LCDC_CTRL4__BITMAP128_EN_R1_POS)
#define LCDC_CTRL4__BITMAP128_EN_R1_SET(x)                 (((x) & 0x1) << LCDC_CTRL4__BITMAP128_EN_R1_POS)
#define LCDC_CTRL4__BITMAP128_EN_R1_CLEAR                  (~LCDC_CTRL4__BITMAP128_EN_R1_MASK)
#define LCDC_CTRL4__BITMAP128_EN_R1_RESET                  0x0


/* Register LCDC_CTRL5 */
#define LCDC_CTRL5_OFFSET                                  0x00008010UL
#define LCDC_CTRL5_SIZE                                    32
#define LCDC_CTRL5__CONTIGUOUS16_POS                       0
#define LCDC_CTRL5__CONTIGUOUS16_WIDTH                     1
#define LCDC_CTRL5__CONTIGUOUS16_MASK                      (0x1 << LCDC_CTRL5__CONTIGUOUS16_POS)
#define LCDC_CTRL5__CONTIGUOUS16_SET(x)                    (((x) & 0x1) << LCDC_CTRL5__CONTIGUOUS16_POS)
#define LCDC_CTRL5__CONTIGUOUS16_CLEAR                     (~LCDC_CTRL5__CONTIGUOUS16_MASK)
#define LCDC_CTRL5__CONTIGUOUS16_RESET                     0x0

#define LCDC_CTRL5__B16AS18_POS                            1
#define LCDC_CTRL5__B16AS18_WIDTH                          1
#define LCDC_CTRL5__B16AS18_MASK                           (0x1 << LCDC_CTRL5__B16AS18_POS)
#define LCDC_CTRL5__B16AS18_SET(x)                         (((x) & 0x1) << LCDC_CTRL5__B16AS18_POS)
#define LCDC_CTRL5__B16AS18_CLEAR                          (~LCDC_CTRL5__B16AS18_MASK)
#define LCDC_CTRL5__B16AS18_RESET                          0x0

#define LCDC_CTRL5__CPU_MODE18_POS                         2
#define LCDC_CTRL5__CPU_MODE18_WIDTH                       1
#define LCDC_CTRL5__CPU_MODE18_MASK                        (0x1 << LCDC_CTRL5__CPU_MODE18_POS)
#define LCDC_CTRL5__CPU_MODE18_SET(x)                      (((x) & 0x1) << LCDC_CTRL5__CPU_MODE18_POS)
#define LCDC_CTRL5__CPU_MODE18_CLEAR                       (~LCDC_CTRL5__CPU_MODE18_MASK)
#define LCDC_CTRL5__CPU_MODE18_RESET                       0x0

#define LCDC_CTRL5__CPU_CMD_SHIFT1_POS                     3
#define LCDC_CTRL5__CPU_CMD_SHIFT1_WIDTH                   1
#define LCDC_CTRL5__CPU_CMD_SHIFT1_MASK                    (0x1 << LCDC_CTRL5__CPU_CMD_SHIFT1_POS)
#define LCDC_CTRL5__CPU_CMD_SHIFT1_SET(x)                  (((x) & 0x1) << LCDC_CTRL5__CPU_CMD_SHIFT1_POS)
#define LCDC_CTRL5__CPU_CMD_SHIFT1_CLEAR                   (~LCDC_CTRL5__CPU_CMD_SHIFT1_MASK)
#define LCDC_CTRL5__CPU_CMD_SHIFT1_RESET                   0x0

#define LCDC_CTRL5__CPU_MODE24_POS                         4
#define LCDC_CTRL5__CPU_MODE24_WIDTH                       1
#define LCDC_CTRL5__CPU_MODE24_MASK                        (0x1 << LCDC_CTRL5__CPU_MODE24_POS)
#define LCDC_CTRL5__CPU_MODE24_SET(x)                      (((x) & 0x1) << LCDC_CTRL5__CPU_MODE24_POS)
#define LCDC_CTRL5__CPU_MODE24_CLEAR                       (~LCDC_CTRL5__CPU_MODE24_MASK)
#define LCDC_CTRL5__CPU_MODE24_RESET                       0x0

#define LCDC_CTRL5__CPU_MUX_EXP_EN_POS                     5
#define LCDC_CTRL5__CPU_MUX_EXP_EN_WIDTH                   1
#define LCDC_CTRL5__CPU_MUX_EXP_EN_MASK                    (0x1 << LCDC_CTRL5__CPU_MUX_EXP_EN_POS)
#define LCDC_CTRL5__CPU_MUX_EXP_EN_SET(x)                  (((x) & 0x1) << LCDC_CTRL5__CPU_MUX_EXP_EN_POS)
#define LCDC_CTRL5__CPU_MUX_EXP_EN_CLEAR                   (~LCDC_CTRL5__CPU_MUX_EXP_EN_MASK)
#define LCDC_CTRL5__CPU_MUX_EXP_EN_RESET                   0x0

#define LCDC_CTRL5__CPU_MODE16AS18_POS                     6
#define LCDC_CTRL5__CPU_MODE16AS18_WIDTH                   1
#define LCDC_CTRL5__CPU_MODE16AS18_MASK                    (0x1 << LCDC_CTRL5__CPU_MODE16AS18_POS)
#define LCDC_CTRL5__CPU_MODE16AS18_SET(x)                  (((x) & 0x1) << LCDC_CTRL5__CPU_MODE16AS18_POS)
#define LCDC_CTRL5__CPU_MODE16AS18_CLEAR                   (~LCDC_CTRL5__CPU_MODE16AS18_MASK)
#define LCDC_CTRL5__CPU_MODE16AS18_RESET                   0x0

#define LCDC_CTRL5__CPU_MODE16AS24_POS                     7
#define LCDC_CTRL5__CPU_MODE16AS24_WIDTH                   1
#define LCDC_CTRL5__CPU_MODE16AS24_MASK                    (0x1 << LCDC_CTRL5__CPU_MODE16AS24_POS)
#define LCDC_CTRL5__CPU_MODE16AS24_SET(x)                  (((x) & 0x1) << LCDC_CTRL5__CPU_MODE16AS24_POS)
#define LCDC_CTRL5__CPU_MODE16AS24_CLEAR                   (~LCDC_CTRL5__CPU_MODE16AS24_MASK)
#define LCDC_CTRL5__CPU_MODE16AS24_RESET                   0x0

#define LCDC_CTRL5__OEN_INV_POS                            8
#define LCDC_CTRL5__OEN_INV_WIDTH                          1
#define LCDC_CTRL5__OEN_INV_MASK                           (0x1 << LCDC_CTRL5__OEN_INV_POS)
#define LCDC_CTRL5__OEN_INV_SET(x)                         (((x) & 0x1) << LCDC_CTRL5__OEN_INV_POS)
#define LCDC_CTRL5__OEN_INV_CLEAR                          (~LCDC_CTRL5__OEN_INV_MASK)
#define LCDC_CTRL5__OEN_INV_RESET                          0x1

#define LCDC_CTRL5__EN_REQ_DE_POS                          9
#define LCDC_CTRL5__EN_REQ_DE_WIDTH                        1
#define LCDC_CTRL5__EN_REQ_DE_MASK                         (0x1 << LCDC_CTRL5__EN_REQ_DE_POS)
#define LCDC_CTRL5__EN_REQ_DE_SET(x)                       (((x) & 0x1) << LCDC_CTRL5__EN_REQ_DE_POS)
#define LCDC_CTRL5__EN_REQ_DE_CLEAR                        (~LCDC_CTRL5__EN_REQ_DE_MASK)
#define LCDC_CTRL5__EN_REQ_DE_RESET                        0x0

#define LCDC_CTRL5__HALT_EN_FRONT_POS                      10
#define LCDC_CTRL5__HALT_EN_FRONT_WIDTH                    1
#define LCDC_CTRL5__HALT_EN_FRONT_MASK                     (0x1 << LCDC_CTRL5__HALT_EN_FRONT_POS)
#define LCDC_CTRL5__HALT_EN_FRONT_SET(x)                   (((x) & 0x1) << LCDC_CTRL5__HALT_EN_FRONT_POS)
#define LCDC_CTRL5__HALT_EN_FRONT_CLEAR                    (~LCDC_CTRL5__HALT_EN_FRONT_MASK)
#define LCDC_CTRL5__HALT_EN_FRONT_RESET                    0x0

#define LCDC_CTRL5__HALT_EN_BACK_POS                       11
#define LCDC_CTRL5__HALT_EN_BACK_WIDTH                     1
#define LCDC_CTRL5__HALT_EN_BACK_MASK                      (0x1 << LCDC_CTRL5__HALT_EN_BACK_POS)
#define LCDC_CTRL5__HALT_EN_BACK_SET(x)                    (((x) & 0x1) << LCDC_CTRL5__HALT_EN_BACK_POS)
#define LCDC_CTRL5__HALT_EN_BACK_CLEAR                     (~LCDC_CTRL5__HALT_EN_BACK_MASK)
#define LCDC_CTRL5__HALT_EN_BACK_RESET                     0x0

#define LCDC_CTRL5__FULL_LEVEL_14_EN_POS                   12
#define LCDC_CTRL5__FULL_LEVEL_14_EN_WIDTH                 1
#define LCDC_CTRL5__FULL_LEVEL_14_EN_MASK                  (0x1 << LCDC_CTRL5__FULL_LEVEL_14_EN_POS)
#define LCDC_CTRL5__FULL_LEVEL_14_EN_SET(x)                (((x) & 0x1) << LCDC_CTRL5__FULL_LEVEL_14_EN_POS)
#define LCDC_CTRL5__FULL_LEVEL_14_EN_CLEAR                 (~LCDC_CTRL5__FULL_LEVEL_14_EN_MASK)
#define LCDC_CTRL5__FULL_LEVEL_14_EN_RESET                 0x1

#define LCDC_CTRL5__BG_DELAY_CTRL_EN_POS                   13
#define LCDC_CTRL5__BG_DELAY_CTRL_EN_WIDTH                 1
#define LCDC_CTRL5__BG_DELAY_CTRL_EN_MASK                  (0x1 << LCDC_CTRL5__BG_DELAY_CTRL_EN_POS)
#define LCDC_CTRL5__BG_DELAY_CTRL_EN_SET(x)                (((x) & 0x1) << LCDC_CTRL5__BG_DELAY_CTRL_EN_POS)
#define LCDC_CTRL5__BG_DELAY_CTRL_EN_CLEAR                 (~LCDC_CTRL5__BG_DELAY_CTRL_EN_MASK)
#define LCDC_CTRL5__BG_DELAY_CTRL_EN_RESET                 0x1

#define LCDC_CTRL5__AUTO_INT_CLEAR_SEL_POS                 14
#define LCDC_CTRL5__AUTO_INT_CLEAR_SEL_WIDTH               6
#define LCDC_CTRL5__AUTO_INT_CLEAR_SEL_MASK                (0x3F << LCDC_CTRL5__AUTO_INT_CLEAR_SEL_POS)
#define LCDC_CTRL5__AUTO_INT_CLEAR_SEL_SET(x)              (((x) & 0x3F) << LCDC_CTRL5__AUTO_INT_CLEAR_SEL_POS)
#define LCDC_CTRL5__AUTO_INT_CLEAR_SEL_CLEAR               (~LCDC_CTRL5__AUTO_INT_CLEAR_SEL_MASK)
#define LCDC_CTRL5__AUTO_INT_CLEAR_SEL_RESET               0x3F


/* Register LCDC_CTRL6 */
#define LCDC_CTRL6_OFFSET                                  0x00008014UL
#define LCDC_CTRL6_SIZE                                    32
#define LCDC_CTRL6__FRST_HALT_GEN_DELAY_POS                0
#define LCDC_CTRL6__FRST_HALT_GEN_DELAY_WIDTH              11
#define LCDC_CTRL6__FRST_HALT_GEN_DELAY_MASK               (0x7FF << LCDC_CTRL6__FRST_HALT_GEN_DELAY_POS)
#define LCDC_CTRL6__FRST_HALT_GEN_DELAY_SET(x)             (((x) & 0x7FF) << LCDC_CTRL6__FRST_HALT_GEN_DELAY_POS)
#define LCDC_CTRL6__FRST_HALT_GEN_DELAY_CLEAR              (~LCDC_CTRL6__FRST_HALT_GEN_DELAY_MASK)
#define LCDC_CTRL6__FRST_HALT_GEN_DELAY_RESET              0x0

#define LCDC_CTRL6__DEBUG_OUT_SEL_POS                      11
#define LCDC_CTRL6__DEBUG_OUT_SEL_WIDTH                    5
#define LCDC_CTRL6__DEBUG_OUT_SEL_MASK                     (0x1F << LCDC_CTRL6__DEBUG_OUT_SEL_POS)
#define LCDC_CTRL6__DEBUG_OUT_SEL_SET(x)                   (((x) & 0x1F) << LCDC_CTRL6__DEBUG_OUT_SEL_POS)
#define LCDC_CTRL6__DEBUG_OUT_SEL_CLEAR                    (~LCDC_CTRL6__DEBUG_OUT_SEL_MASK)
#define LCDC_CTRL6__DEBUG_OUT_SEL_RESET                    0x0


/* Register LCDC_CTRL7 */
#define LCDC_CTRL7_OFFSET                                  0x00008018UL
#define LCDC_CTRL7_SIZE                                    32
#define LCDC_CTRL7__OEN_REG_POS                            0
#define LCDC_CTRL7__OEN_REG_WIDTH                          24
#define LCDC_CTRL7__OEN_REG_MASK                           (0xFFFFFF << LCDC_CTRL7__OEN_REG_POS)
#define LCDC_CTRL7__OEN_REG_SET(x)                         (((x) & 0xFFFFFF) << LCDC_CTRL7__OEN_REG_POS)
#define LCDC_CTRL7__OEN_REG_CLEAR                          (~LCDC_CTRL7__OEN_REG_MASK)
#define LCDC_CTRL7__OEN_REG_RESET                          0x0

#define LCDC_CTRL7__OEN_REG_EN_POS                         24
#define LCDC_CTRL7__OEN_REG_EN_WIDTH                       1
#define LCDC_CTRL7__OEN_REG_EN_MASK                        (0x1 << LCDC_CTRL7__OEN_REG_EN_POS)
#define LCDC_CTRL7__OEN_REG_EN_SET(x)                      (((x) & 0x1) << LCDC_CTRL7__OEN_REG_EN_POS)
#define LCDC_CTRL7__OEN_REG_EN_CLEAR                       (~LCDC_CTRL7__OEN_REG_EN_MASK)
#define LCDC_CTRL7__OEN_REG_EN_RESET                       0x0

#define LCDC_CTRL7__DATA_INV_EN_POS                        25
#define LCDC_CTRL7__DATA_INV_EN_WIDTH                      1
#define LCDC_CTRL7__DATA_INV_EN_MASK                       (0x1 << LCDC_CTRL7__DATA_INV_EN_POS)
#define LCDC_CTRL7__DATA_INV_EN_SET(x)                     (((x) & 0x1) << LCDC_CTRL7__DATA_INV_EN_POS)
#define LCDC_CTRL7__DATA_INV_EN_CLEAR                      (~LCDC_CTRL7__DATA_INV_EN_MASK)
#define LCDC_CTRL7__DATA_INV_EN_RESET                      0x0

#define LCDC_CTRL7__FIFO_LVL_POS                           26
#define LCDC_CTRL7__FIFO_LVL_WIDTH                         5
#define LCDC_CTRL7__FIFO_LVL_MASK                          (0x1F << LCDC_CTRL7__FIFO_LVL_POS)
#define LCDC_CTRL7__FIFO_LVL_SET(x)                        (((x) & 0x1F) << LCDC_CTRL7__FIFO_LVL_POS)
#define LCDC_CTRL7__FIFO_LVL_CLEAR                         (~LCDC_CTRL7__FIFO_LVL_MASK)
#define LCDC_CTRL7__FIFO_LVL_RESET                         0xB


/* Register LCDC_CTRL1_NF0 */
#define LCDC_CTRL1_NF0_OFFSET                              0x0000801CUL
#define LCDC_CTRL1_NF0_SIZE                                32
#define LCDC_CTRL1_NF0__WORDTOT_R1_POS                     0
#define LCDC_CTRL1_NF0__WORDTOT_R1_WIDTH                   32
#define LCDC_CTRL1_NF0__WORDTOT_R1_MASK                    (0xFFFFFFFF << LCDC_CTRL1_NF0__WORDTOT_R1_POS)
#define LCDC_CTRL1_NF0__WORDTOT_R1_SET(x)                  (((x) & 0xFFFFFFFF) << LCDC_CTRL1_NF0__WORDTOT_R1_POS)
#define LCDC_CTRL1_NF0__WORDTOT_R1_CLEAR                   (~LCDC_CTRL1_NF0__WORDTOT_R1_MASK)
#define LCDC_CTRL1_NF0__WORDTOT_R1_RESET                   0x64


/* Register LCDC_CTRL2_NF0 */
#define LCDC_CTRL2_NF0_OFFSET                              0x00008020UL
#define LCDC_CTRL2_NF0_SIZE                                32
#define LCDC_CTRL2_NF0__PACKSEL_R1_POS                     0
#define LCDC_CTRL2_NF0__PACKSEL_R1_WIDTH                   3
#define LCDC_CTRL2_NF0__PACKSEL_R1_MASK                    (0x7 << LCDC_CTRL2_NF0__PACKSEL_R1_POS)
#define LCDC_CTRL2_NF0__PACKSEL_R1_SET(x)                  (((x) & 0x7) << LCDC_CTRL2_NF0__PACKSEL_R1_POS)
#define LCDC_CTRL2_NF0__PACKSEL_R1_CLEAR                   (~LCDC_CTRL2_NF0__PACKSEL_R1_MASK)
#define LCDC_CTRL2_NF0__PACKSEL_R1_RESET                   0x0

#define LCDC_CTRL2_NF0__BYTEOFFSETRGB_R1_POS               3
#define LCDC_CTRL2_NF0__BYTEOFFSETRGB_R1_WIDTH             2
#define LCDC_CTRL2_NF0__BYTEOFFSETRGB_R1_MASK              (0x3 << LCDC_CTRL2_NF0__BYTEOFFSETRGB_R1_POS)
#define LCDC_CTRL2_NF0__BYTEOFFSETRGB_R1_SET(x)            (((x) & 0x3) << LCDC_CTRL2_NF0__BYTEOFFSETRGB_R1_POS)
#define LCDC_CTRL2_NF0__BYTEOFFSETRGB_R1_CLEAR             (~LCDC_CTRL2_NF0__BYTEOFFSETRGB_R1_MASK)
#define LCDC_CTRL2_NF0__BYTEOFFSETRGB_R1_RESET             0x0

#define LCDC_CTRL2_NF0__NONSTDRESEN_R1_POS                 5
#define LCDC_CTRL2_NF0__NONSTDRESEN_R1_WIDTH               1
#define LCDC_CTRL2_NF0__NONSTDRESEN_R1_MASK                (0x1 << LCDC_CTRL2_NF0__NONSTDRESEN_R1_POS)
#define LCDC_CTRL2_NF0__NONSTDRESEN_R1_SET(x)              (((x) & 0x1) << LCDC_CTRL2_NF0__NONSTDRESEN_R1_POS)
#define LCDC_CTRL2_NF0__NONSTDRESEN_R1_CLEAR               (~LCDC_CTRL2_NF0__NONSTDRESEN_R1_MASK)
#define LCDC_CTRL2_NF0__NONSTDRESEN_R1_RESET               0x0

#define LCDC_CTRL2_NF0__FLUSHCNT_R1_POS                    6
#define LCDC_CTRL2_NF0__FLUSHCNT_R1_WIDTH                  4
#define LCDC_CTRL2_NF0__FLUSHCNT_R1_MASK                   (0xF << LCDC_CTRL2_NF0__FLUSHCNT_R1_POS)
#define LCDC_CTRL2_NF0__FLUSHCNT_R1_SET(x)                 (((x) & 0xF) << LCDC_CTRL2_NF0__FLUSHCNT_R1_POS)
#define LCDC_CTRL2_NF0__FLUSHCNT_R1_CLEAR                  (~LCDC_CTRL2_NF0__FLUSHCNT_R1_MASK)
#define LCDC_CTRL2_NF0__FLUSHCNT_R1_RESET                  0x5

#define LCDC_CTRL2_NF0__PIXLINETOT_R1_POS                  10
#define LCDC_CTRL2_NF0__PIXLINETOT_R1_WIDTH                13
#define LCDC_CTRL2_NF0__PIXLINETOT_R1_MASK                 (0x1FFF << LCDC_CTRL2_NF0__PIXLINETOT_R1_POS)
#define LCDC_CTRL2_NF0__PIXLINETOT_R1_SET(x)               (((x) & 0x1FFF) << LCDC_CTRL2_NF0__PIXLINETOT_R1_POS)
#define LCDC_CTRL2_NF0__PIXLINETOT_R1_CLEAR                (~LCDC_CTRL2_NF0__PIXLINETOT_R1_MASK)
#define LCDC_CTRL2_NF0__PIXLINETOT_R1_RESET                0x64


/* Register LCDC_DYNCTRL_NF0 */
#define LCDC_DYNCTRL_NF0_OFFSET                            0x00008024UL
#define LCDC_DYNCTRL_NF0_SIZE                              32
#define LCDC_DYNCTRL_NF0__TG_START_POS                     0
#define LCDC_DYNCTRL_NF0__TG_START_WIDTH                   1
#define LCDC_DYNCTRL_NF0__TG_START_MASK                    (0x1 << LCDC_DYNCTRL_NF0__TG_START_POS)
#define LCDC_DYNCTRL_NF0__TG_START_SET(x)                  (((x) & 0x1) << LCDC_DYNCTRL_NF0__TG_START_POS)
#define LCDC_DYNCTRL_NF0__TG_START_CLEAR                   (~LCDC_DYNCTRL_NF0__TG_START_MASK)
#define LCDC_DYNCTRL_NF0__TG_START_RESET                   0x0

#define LCDC_DYNCTRL_NF0__TG_CLEAR_POS                     1
#define LCDC_DYNCTRL_NF0__TG_CLEAR_WIDTH                   1
#define LCDC_DYNCTRL_NF0__TG_CLEAR_MASK                    (0x1 << LCDC_DYNCTRL_NF0__TG_CLEAR_POS)
#define LCDC_DYNCTRL_NF0__TG_CLEAR_SET(x)                  (((x) & 0x1) << LCDC_DYNCTRL_NF0__TG_CLEAR_POS)
#define LCDC_DYNCTRL_NF0__TG_CLEAR_CLEAR                   (~LCDC_DYNCTRL_NF0__TG_CLEAR_MASK)
#define LCDC_DYNCTRL_NF0__TG_CLEAR_RESET                   0x0

#define LCDC_DYNCTRL_NF0__FIFO_FLUSH_POS                   2
#define LCDC_DYNCTRL_NF0__FIFO_FLUSH_WIDTH                 1
#define LCDC_DYNCTRL_NF0__FIFO_FLUSH_MASK                  (0x1 << LCDC_DYNCTRL_NF0__FIFO_FLUSH_POS)
#define LCDC_DYNCTRL_NF0__FIFO_FLUSH_SET(x)                (((x) & 0x1) << LCDC_DYNCTRL_NF0__FIFO_FLUSH_POS)
#define LCDC_DYNCTRL_NF0__FIFO_FLUSH_CLEAR                 (~LCDC_DYNCTRL_NF0__FIFO_FLUSH_MASK)
#define LCDC_DYNCTRL_NF0__FIFO_FLUSH_RESET                 0x0

#define LCDC_DYNCTRL_NF0__LCDC_1BIT_LBUF_FLUSH_POS         3
#define LCDC_DYNCTRL_NF0__LCDC_1BIT_LBUF_FLUSH_WIDTH       1
#define LCDC_DYNCTRL_NF0__LCDC_1BIT_LBUF_FLUSH_MASK        (0x1 << LCDC_DYNCTRL_NF0__LCDC_1BIT_LBUF_FLUSH_POS)
#define LCDC_DYNCTRL_NF0__LCDC_1BIT_LBUF_FLUSH_SET(x)      (((x) & 0x1) << LCDC_DYNCTRL_NF0__LCDC_1BIT_LBUF_FLUSH_POS)
#define LCDC_DYNCTRL_NF0__LCDC_1BIT_LBUF_FLUSH_CLEAR       (~LCDC_DYNCTRL_NF0__LCDC_1BIT_LBUF_FLUSH_MASK)
#define LCDC_DYNCTRL_NF0__LCDC_1BIT_LBUF_FLUSH_RESET       0x0


/* Register LCDC_CTRL3_NF0 */
#define LCDC_CTRL3_NF0_OFFSET                              0x00008028UL
#define LCDC_CTRL3_NF0_SIZE                                32
#define LCDC_CTRL3_NF0__CLKEN_CTRL0_POS                    0
#define LCDC_CTRL3_NF0__CLKEN_CTRL0_WIDTH                  1
#define LCDC_CTRL3_NF0__CLKEN_CTRL0_MASK                   (0x1 << LCDC_CTRL3_NF0__CLKEN_CTRL0_POS)
#define LCDC_CTRL3_NF0__CLKEN_CTRL0_SET(x)                 (((x) & 0x1) << LCDC_CTRL3_NF0__CLKEN_CTRL0_POS)
#define LCDC_CTRL3_NF0__CLKEN_CTRL0_CLEAR                  (~LCDC_CTRL3_NF0__CLKEN_CTRL0_MASK)
#define LCDC_CTRL3_NF0__CLKEN_CTRL0_RESET                  0x0

#define LCDC_CTRL3_NF0__CLKEN_CTRL1_POS                    1
#define LCDC_CTRL3_NF0__CLKEN_CTRL1_WIDTH                  1
#define LCDC_CTRL3_NF0__CLKEN_CTRL1_MASK                   (0x1 << LCDC_CTRL3_NF0__CLKEN_CTRL1_POS)
#define LCDC_CTRL3_NF0__CLKEN_CTRL1_SET(x)                 (((x) & 0x1) << LCDC_CTRL3_NF0__CLKEN_CTRL1_POS)
#define LCDC_CTRL3_NF0__CLKEN_CTRL1_CLEAR                  (~LCDC_CTRL3_NF0__CLKEN_CTRL1_MASK)
#define LCDC_CTRL3_NF0__CLKEN_CTRL1_RESET                  0x0

#define LCDC_CTRL3_NF0__CLKEN_CTRL2_POS                    2
#define LCDC_CTRL3_NF0__CLKEN_CTRL2_WIDTH                  1
#define LCDC_CTRL3_NF0__CLKEN_CTRL2_MASK                   (0x1 << LCDC_CTRL3_NF0__CLKEN_CTRL2_POS)
#define LCDC_CTRL3_NF0__CLKEN_CTRL2_SET(x)                 (((x) & 0x1) << LCDC_CTRL3_NF0__CLKEN_CTRL2_POS)
#define LCDC_CTRL3_NF0__CLKEN_CTRL2_CLEAR                  (~LCDC_CTRL3_NF0__CLKEN_CTRL2_MASK)
#define LCDC_CTRL3_NF0__CLKEN_CTRL2_RESET                  0x0

#define LCDC_CTRL3_NF0__CLKEN_CTRL3_POS                    3
#define LCDC_CTRL3_NF0__CLKEN_CTRL3_WIDTH                  1
#define LCDC_CTRL3_NF0__CLKEN_CTRL3_MASK                   (0x1 << LCDC_CTRL3_NF0__CLKEN_CTRL3_POS)
#define LCDC_CTRL3_NF0__CLKEN_CTRL3_SET(x)                 (((x) & 0x1) << LCDC_CTRL3_NF0__CLKEN_CTRL3_POS)
#define LCDC_CTRL3_NF0__CLKEN_CTRL3_CLEAR                  (~LCDC_CTRL3_NF0__CLKEN_CTRL3_MASK)
#define LCDC_CTRL3_NF0__CLKEN_CTRL3_RESET                  0x0

#define LCDC_CTRL3_NF0__RD_MASK_SFTRST_POS                 4
#define LCDC_CTRL3_NF0__RD_MASK_SFTRST_WIDTH               1
#define LCDC_CTRL3_NF0__RD_MASK_SFTRST_MASK                (0x1 << LCDC_CTRL3_NF0__RD_MASK_SFTRST_POS)
#define LCDC_CTRL3_NF0__RD_MASK_SFTRST_SET(x)              (((x) & 0x1) << LCDC_CTRL3_NF0__RD_MASK_SFTRST_POS)
#define LCDC_CTRL3_NF0__RD_MASK_SFTRST_CLEAR               (~LCDC_CTRL3_NF0__RD_MASK_SFTRST_MASK)
#define LCDC_CTRL3_NF0__RD_MASK_SFTRST_RESET               0x0

#define LCDC_CTRL3_NF0__RD_MASK_INITVAL0_POS               5
#define LCDC_CTRL3_NF0__RD_MASK_INITVAL0_WIDTH             1
#define LCDC_CTRL3_NF0__RD_MASK_INITVAL0_MASK              (0x1 << LCDC_CTRL3_NF0__RD_MASK_INITVAL0_POS)
#define LCDC_CTRL3_NF0__RD_MASK_INITVAL0_SET(x)            (((x) & 0x1) << LCDC_CTRL3_NF0__RD_MASK_INITVAL0_POS)
#define LCDC_CTRL3_NF0__RD_MASK_INITVAL0_CLEAR             (~LCDC_CTRL3_NF0__RD_MASK_INITVAL0_MASK)
#define LCDC_CTRL3_NF0__RD_MASK_INITVAL0_RESET             0x0

#define LCDC_CTRL3_NF0__RD_MASK_INITVAL1_POS               6
#define LCDC_CTRL3_NF0__RD_MASK_INITVAL1_WIDTH             1
#define LCDC_CTRL3_NF0__RD_MASK_INITVAL1_MASK              (0x1 << LCDC_CTRL3_NF0__RD_MASK_INITVAL1_POS)
#define LCDC_CTRL3_NF0__RD_MASK_INITVAL1_SET(x)            (((x) & 0x1) << LCDC_CTRL3_NF0__RD_MASK_INITVAL1_POS)
#define LCDC_CTRL3_NF0__RD_MASK_INITVAL1_CLEAR             (~LCDC_CTRL3_NF0__RD_MASK_INITVAL1_MASK)
#define LCDC_CTRL3_NF0__RD_MASK_INITVAL1_RESET             0x0

#define LCDC_CTRL3_NF0__CROP_DE_EN_POS                     7
#define LCDC_CTRL3_NF0__CROP_DE_EN_WIDTH                   1
#define LCDC_CTRL3_NF0__CROP_DE_EN_MASK                    (0x1 << LCDC_CTRL3_NF0__CROP_DE_EN_POS)
#define LCDC_CTRL3_NF0__CROP_DE_EN_SET(x)                  (((x) & 0x1) << LCDC_CTRL3_NF0__CROP_DE_EN_POS)
#define LCDC_CTRL3_NF0__CROP_DE_EN_CLEAR                   (~LCDC_CTRL3_NF0__CROP_DE_EN_MASK)
#define LCDC_CTRL3_NF0__CROP_DE_EN_RESET                   0x0

#define LCDC_CTRL3_NF0__CHROMA_RE_POS                      8
#define LCDC_CTRL3_NF0__CHROMA_RE_WIDTH                    1
#define LCDC_CTRL3_NF0__CHROMA_RE_MASK                     (0x1 << LCDC_CTRL3_NF0__CHROMA_RE_POS)
#define LCDC_CTRL3_NF0__CHROMA_RE_SET(x)                   (((x) & 0x1) << LCDC_CTRL3_NF0__CHROMA_RE_POS)
#define LCDC_CTRL3_NF0__CHROMA_RE_CLEAR                    (~LCDC_CTRL3_NF0__CHROMA_RE_MASK)
#define LCDC_CTRL3_NF0__CHROMA_RE_RESET                    0x0

#define LCDC_CTRL3_NF0__CHROMA_MASK_EN_POS                 9
#define LCDC_CTRL3_NF0__CHROMA_MASK_EN_WIDTH               1
#define LCDC_CTRL3_NF0__CHROMA_MASK_EN_MASK                (0x1 << LCDC_CTRL3_NF0__CHROMA_MASK_EN_POS)
#define LCDC_CTRL3_NF0__CHROMA_MASK_EN_SET(x)              (((x) & 0x1) << LCDC_CTRL3_NF0__CHROMA_MASK_EN_POS)
#define LCDC_CTRL3_NF0__CHROMA_MASK_EN_CLEAR               (~LCDC_CTRL3_NF0__CHROMA_MASK_EN_MASK)
#define LCDC_CTRL3_NF0__CHROMA_MASK_EN_RESET               0x0

#define LCDC_CTRL3_NF0__DHUB_READ_BACK_COMP_POS            10
#define LCDC_CTRL3_NF0__DHUB_READ_BACK_COMP_WIDTH          1
#define LCDC_CTRL3_NF0__DHUB_READ_BACK_COMP_MASK           (0x1 << LCDC_CTRL3_NF0__DHUB_READ_BACK_COMP_POS)
#define LCDC_CTRL3_NF0__DHUB_READ_BACK_COMP_SET(x)         (((x) & 0x1) << LCDC_CTRL3_NF0__DHUB_READ_BACK_COMP_POS)
#define LCDC_CTRL3_NF0__DHUB_READ_BACK_COMP_CLEAR          (~LCDC_CTRL3_NF0__DHUB_READ_BACK_COMP_MASK)
#define LCDC_CTRL3_NF0__DHUB_READ_BACK_COMP_RESET          0x1


/* Register LCDC_CTRL4_NF0 */
#define LCDC_CTRL4_NF0_OFFSET                              0x0000802CUL
#define LCDC_CTRL4_NF0_SIZE                                32
#define LCDC_CTRL4_NF0__IDATA_FORMAT_SEL_POS               0
#define LCDC_CTRL4_NF0__IDATA_FORMAT_SEL_WIDTH             3
#define LCDC_CTRL4_NF0__IDATA_FORMAT_SEL_MASK              (0x7 << LCDC_CTRL4_NF0__IDATA_FORMAT_SEL_POS)
#define LCDC_CTRL4_NF0__IDATA_FORMAT_SEL_SET(x)            (((x) & 0x7) << LCDC_CTRL4_NF0__IDATA_FORMAT_SEL_POS)
#define LCDC_CTRL4_NF0__IDATA_FORMAT_SEL_CLEAR             (~LCDC_CTRL4_NF0__IDATA_FORMAT_SEL_MASK)
#define LCDC_CTRL4_NF0__IDATA_FORMAT_SEL_RESET             0x0

#define LCDC_CTRL4_NF0__UPS420_BYPASS_POS                  3
#define LCDC_CTRL4_NF0__UPS420_BYPASS_WIDTH                1
#define LCDC_CTRL4_NF0__UPS420_BYPASS_MASK                 (0x1 << LCDC_CTRL4_NF0__UPS420_BYPASS_POS)
#define LCDC_CTRL4_NF0__UPS420_BYPASS_SET(x)               (((x) & 0x1) << LCDC_CTRL4_NF0__UPS420_BYPASS_POS)
#define LCDC_CTRL4_NF0__UPS420_BYPASS_CLEAR                (~LCDC_CTRL4_NF0__UPS420_BYPASS_MASK)
#define LCDC_CTRL4_NF0__UPS420_BYPASS_RESET                0x0

#define LCDC_CTRL4_NF0__UPS422_BYPASS_POS                  4
#define LCDC_CTRL4_NF0__UPS422_BYPASS_WIDTH                1
#define LCDC_CTRL4_NF0__UPS422_BYPASS_MASK                 (0x1 << LCDC_CTRL4_NF0__UPS422_BYPASS_POS)
#define LCDC_CTRL4_NF0__UPS422_BYPASS_SET(x)               (((x) & 0x1) << LCDC_CTRL4_NF0__UPS422_BYPASS_POS)
#define LCDC_CTRL4_NF0__UPS422_BYPASS_CLEAR                (~LCDC_CTRL4_NF0__UPS422_BYPASS_MASK)
#define LCDC_CTRL4_NF0__UPS422_BYPASS_RESET                0x0

#define LCDC_CTRL4_NF0__CSC_BYPASS_POS                     5
#define LCDC_CTRL4_NF0__CSC_BYPASS_WIDTH                   1
#define LCDC_CTRL4_NF0__CSC_BYPASS_MASK                    (0x1 << LCDC_CTRL4_NF0__CSC_BYPASS_POS)
#define LCDC_CTRL4_NF0__CSC_BYPASS_SET(x)                  (((x) & 0x1) << LCDC_CTRL4_NF0__CSC_BYPASS_POS)
#define LCDC_CTRL4_NF0__CSC_BYPASS_CLEAR                   (~LCDC_CTRL4_NF0__CSC_BYPASS_MASK)
#define LCDC_CTRL4_NF0__CSC_BYPASS_RESET                   0x0

#define LCDC_CTRL4_NF0__OUT_FIFO_IN_SEL_POS                6
#define LCDC_CTRL4_NF0__OUT_FIFO_IN_SEL_WIDTH              2
#define LCDC_CTRL4_NF0__OUT_FIFO_IN_SEL_MASK               (0x3 << LCDC_CTRL4_NF0__OUT_FIFO_IN_SEL_POS)
#define LCDC_CTRL4_NF0__OUT_FIFO_IN_SEL_SET(x)             (((x) & 0x3) << LCDC_CTRL4_NF0__OUT_FIFO_IN_SEL_POS)
#define LCDC_CTRL4_NF0__OUT_FIFO_IN_SEL_CLEAR              (~LCDC_CTRL4_NF0__OUT_FIFO_IN_SEL_MASK)
#define LCDC_CTRL4_NF0__OUT_FIFO_IN_SEL_RESET              0x0

#define LCDC_CTRL4_NF0__LCDC_1BIT_SCALE_POS                8
#define LCDC_CTRL4_NF0__LCDC_1BIT_SCALE_WIDTH              2
#define LCDC_CTRL4_NF0__LCDC_1BIT_SCALE_MASK               (0x3 << LCDC_CTRL4_NF0__LCDC_1BIT_SCALE_POS)
#define LCDC_CTRL4_NF0__LCDC_1BIT_SCALE_SET(x)             (((x) & 0x3) << LCDC_CTRL4_NF0__LCDC_1BIT_SCALE_POS)
#define LCDC_CTRL4_NF0__LCDC_1BIT_SCALE_CLEAR              (~LCDC_CTRL4_NF0__LCDC_1BIT_SCALE_MASK)
#define LCDC_CTRL4_NF0__LCDC_1BIT_SCALE_RESET              0x0

#define LCDC_CTRL4_NF0__CSC_IN_SWIZZLE_POS                 10
#define LCDC_CTRL4_NF0__CSC_IN_SWIZZLE_WIDTH               3
#define LCDC_CTRL4_NF0__CSC_IN_SWIZZLE_MASK                (0x7 << LCDC_CTRL4_NF0__CSC_IN_SWIZZLE_POS)
#define LCDC_CTRL4_NF0__CSC_IN_SWIZZLE_SET(x)              (((x) & 0x7) << LCDC_CTRL4_NF0__CSC_IN_SWIZZLE_POS)
#define LCDC_CTRL4_NF0__CSC_IN_SWIZZLE_CLEAR               (~LCDC_CTRL4_NF0__CSC_IN_SWIZZLE_MASK)
#define LCDC_CTRL4_NF0__CSC_IN_SWIZZLE_RESET               0x4

#define LCDC_CTRL4_NF0__CSC_SWIZZLE_POS                    13
#define LCDC_CTRL4_NF0__CSC_SWIZZLE_WIDTH                  3
#define LCDC_CTRL4_NF0__CSC_SWIZZLE_MASK                   (0x7 << LCDC_CTRL4_NF0__CSC_SWIZZLE_POS)
#define LCDC_CTRL4_NF0__CSC_SWIZZLE_SET(x)                 (((x) & 0x7) << LCDC_CTRL4_NF0__CSC_SWIZZLE_POS)
#define LCDC_CTRL4_NF0__CSC_SWIZZLE_CLEAR                  (~LCDC_CTRL4_NF0__CSC_SWIZZLE_MASK)
#define LCDC_CTRL4_NF0__CSC_SWIZZLE_RESET                  0x4


/* Register LCDC_CTRL5_NF0 */
#define LCDC_CTRL5_NF0_OFFSET                              0x00008030UL
#define LCDC_CTRL5_NF0_SIZE                                32
#define LCDC_CTRL5_NF0__YBLANK_REGS_POS                    0
#define LCDC_CTRL5_NF0__YBLANK_REGS_WIDTH                  12
#define LCDC_CTRL5_NF0__YBLANK_REGS_MASK                   (0xFFF << LCDC_CTRL5_NF0__YBLANK_REGS_POS)
#define LCDC_CTRL5_NF0__YBLANK_REGS_SET(x)                 (((x) & 0xFFF) << LCDC_CTRL5_NF0__YBLANK_REGS_POS)
#define LCDC_CTRL5_NF0__YBLANK_REGS_CLEAR                  (~LCDC_CTRL5_NF0__YBLANK_REGS_MASK)
#define LCDC_CTRL5_NF0__YBLANK_REGS_RESET                  0x0

#define LCDC_CTRL5_NF0__CBLANK_REGS_POS                    12
#define LCDC_CTRL5_NF0__CBLANK_REGS_WIDTH                  12
#define LCDC_CTRL5_NF0__CBLANK_REGS_MASK                   (0xFFF << LCDC_CTRL5_NF0__CBLANK_REGS_POS)
#define LCDC_CTRL5_NF0__CBLANK_REGS_SET(x)                 (((x) & 0xFFF) << LCDC_CTRL5_NF0__CBLANK_REGS_POS)
#define LCDC_CTRL5_NF0__CBLANK_REGS_CLEAR                  (~LCDC_CTRL5_NF0__CBLANK_REGS_MASK)
#define LCDC_CTRL5_NF0__CBLANK_REGS_RESET                  0x80


/* Register LCDC_LCDC_1BIT_RESOLUTION */
#define LCDC_LCDC_1BIT_RESOLUTION_OFFSET                   0x00008034UL
#define LCDC_LCDC_1BIT_RESOLUTION_SIZE                     32
#define LCDC_LCDC_1BIT_RESOLUTION__HSIZE_POS               0
#define LCDC_LCDC_1BIT_RESOLUTION__HSIZE_WIDTH             16
#define LCDC_LCDC_1BIT_RESOLUTION__HSIZE_MASK              (0xFFFF << LCDC_LCDC_1BIT_RESOLUTION__HSIZE_POS)
#define LCDC_LCDC_1BIT_RESOLUTION__HSIZE_SET(x)            (((x) & 0xFFFF) << LCDC_LCDC_1BIT_RESOLUTION__HSIZE_POS)
#define LCDC_LCDC_1BIT_RESOLUTION__HSIZE_CLEAR             (~LCDC_LCDC_1BIT_RESOLUTION__HSIZE_MASK)
#define LCDC_LCDC_1BIT_RESOLUTION__HSIZE_RESET             0x0

#define LCDC_LCDC_1BIT_RESOLUTION__VSIZE_POS               16
#define LCDC_LCDC_1BIT_RESOLUTION__VSIZE_WIDTH             16
#define LCDC_LCDC_1BIT_RESOLUTION__VSIZE_MASK              (0xFFFF << LCDC_LCDC_1BIT_RESOLUTION__VSIZE_POS)
#define LCDC_LCDC_1BIT_RESOLUTION__VSIZE_SET(x)            (((x) & 0xFFFF) << LCDC_LCDC_1BIT_RESOLUTION__VSIZE_POS)
#define LCDC_LCDC_1BIT_RESOLUTION__VSIZE_CLEAR             (~LCDC_LCDC_1BIT_RESOLUTION__VSIZE_MASK)
#define LCDC_LCDC_1BIT_RESOLUTION__VSIZE_RESET             0x0


/* Register LCDC_LCDC_1BIT_COLOR_0 */
#define LCDC_LCDC_1BIT_COLOR_0_OFFSET                      0x00008038UL
#define LCDC_LCDC_1BIT_COLOR_0_SIZE                        32
#define LCDC_LCDC_1BIT_COLOR_0__RGB24_POS                  0
#define LCDC_LCDC_1BIT_COLOR_0__RGB24_WIDTH                24
#define LCDC_LCDC_1BIT_COLOR_0__RGB24_MASK                 (0xFFFFFF << LCDC_LCDC_1BIT_COLOR_0__RGB24_POS)
#define LCDC_LCDC_1BIT_COLOR_0__RGB24_SET(x)               (((x) & 0xFFFFFF) << LCDC_LCDC_1BIT_COLOR_0__RGB24_POS)
#define LCDC_LCDC_1BIT_COLOR_0__RGB24_CLEAR                (~LCDC_LCDC_1BIT_COLOR_0__RGB24_MASK)
#define LCDC_LCDC_1BIT_COLOR_0__RGB24_RESET                0x0


/* Register LCDC_LCDC_1BIT_COLOR_1 */
#define LCDC_LCDC_1BIT_COLOR_1_OFFSET                      0x0000803CUL
#define LCDC_LCDC_1BIT_COLOR_1_SIZE                        32
#define LCDC_LCDC_1BIT_COLOR_1__RGB24_POS                  0
#define LCDC_LCDC_1BIT_COLOR_1__RGB24_WIDTH                24
#define LCDC_LCDC_1BIT_COLOR_1__RGB24_MASK                 (0xFFFFFF << LCDC_LCDC_1BIT_COLOR_1__RGB24_POS)
#define LCDC_LCDC_1BIT_COLOR_1__RGB24_SET(x)               (((x) & 0xFFFFFF) << LCDC_LCDC_1BIT_COLOR_1__RGB24_POS)
#define LCDC_LCDC_1BIT_COLOR_1__RGB24_CLEAR                (~LCDC_LCDC_1BIT_COLOR_1__RGB24_MASK)
#define LCDC_LCDC_1BIT_COLOR_1__RGB24_RESET                0xFFFFFF


/* Register LCDC_DHUB_READ_IN */
#define LCDC_DHUB_READ_IN_OFFSET                           0x00008040UL
#define LCDC_DHUB_READ_IN_SIZE                             32
#define LCDC_DHUB_READ_IN__PIX_TOT_POS                     0
#define LCDC_DHUB_READ_IN__PIX_TOT_WIDTH                   32
#define LCDC_DHUB_READ_IN__PIX_TOT_MASK                    (0xFFFFFFFF << LCDC_DHUB_READ_IN__PIX_TOT_POS)
#define LCDC_DHUB_READ_IN__PIX_TOT_SET(x)                  (((x) & 0xFFFFFFFF) << LCDC_DHUB_READ_IN__PIX_TOT_POS)
#define LCDC_DHUB_READ_IN__PIX_TOT_CLEAR                   (~LCDC_DHUB_READ_IN__PIX_TOT_MASK)
#define LCDC_DHUB_READ_IN__PIX_TOT_RESET                   0x0


/* Register LCDC_DHUB_READ_OUT */
#define LCDC_DHUB_READ_OUT_OFFSET                          0x00008044UL
#define LCDC_DHUB_READ_OUT_SIZE                            32
#define LCDC_DHUB_READ_OUT__PIX_TOT_POS                    0
#define LCDC_DHUB_READ_OUT__PIX_TOT_WIDTH                  32
#define LCDC_DHUB_READ_OUT__PIX_TOT_MASK                   (0xFFFFFFFF << LCDC_DHUB_READ_OUT__PIX_TOT_POS)
#define LCDC_DHUB_READ_OUT__PIX_TOT_SET(x)                 (((x) & 0xFFFFFFFF) << LCDC_DHUB_READ_OUT__PIX_TOT_POS)
#define LCDC_DHUB_READ_OUT__PIX_TOT_CLEAR                  (~LCDC_DHUB_READ_OUT__PIX_TOT_MASK)
#define LCDC_DHUB_READ_OUT__PIX_TOT_RESET                  0x0


/* Register LCDC_STATUS0 */
#define LCDC_STATUS0_OFFSET                                0x00008048UL
#define LCDC_STATUS0_SIZE                                  32
#define LCDC_STATUS0__TGVCNT_POS                           0
#define LCDC_STATUS0__TGVCNT_WIDTH                         11
#define LCDC_STATUS0__TGVCNT_MASK                          (0x7FF << LCDC_STATUS0__TGVCNT_POS)
#define LCDC_STATUS0__TGVCNT_SET(x)                        (((x) & 0x7FF) << LCDC_STATUS0__TGVCNT_POS)
#define LCDC_STATUS0__TGVCNT_CLEAR                         (~LCDC_STATUS0__TGVCNT_MASK)
#define LCDC_STATUS0__TGVCNT_RESET                         0x0

#define LCDC_STATUS0__SHUFFVCNT_POS                        11
#define LCDC_STATUS0__SHUFFVCNT_WIDTH                      11
#define LCDC_STATUS0__SHUFFVCNT_MASK                       (0x7FF << LCDC_STATUS0__SHUFFVCNT_POS)
#define LCDC_STATUS0__SHUFFVCNT_SET(x)                     (((x) & 0x7FF) << LCDC_STATUS0__SHUFFVCNT_POS)
#define LCDC_STATUS0__SHUFFVCNT_CLEAR                      (~LCDC_STATUS0__SHUFFVCNT_MASK)
#define LCDC_STATUS0__SHUFFVCNT_RESET                      0x0


/* Register LCDC_STATUS1 */
#define LCDC_STATUS1_OFFSET                                0x0000804CUL
#define LCDC_STATUS1_SIZE                                  32
#define LCDC_STATUS1__GPVCNT_POS                           0
#define LCDC_STATUS1__GPVCNT_WIDTH                         11
#define LCDC_STATUS1__GPVCNT_MASK                          (0x7FF << LCDC_STATUS1__GPVCNT_POS)
#define LCDC_STATUS1__GPVCNT_SET(x)                        (((x) & 0x7FF) << LCDC_STATUS1__GPVCNT_POS)
#define LCDC_STATUS1__GPVCNT_CLEAR                         (~LCDC_STATUS1__GPVCNT_MASK)
#define LCDC_STATUS1__GPVCNT_RESET                         0x0


/* Register LCDC_BITMAP32_CTRL_R0_SEL */
#define LCDC_BITMAP32_CTRL_R0_SEL_OFFSET                   0x00008050UL
#define LCDC_BITMAP32_CTRL_R0_SEL_SIZE                     32
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS0_POS            0
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS0_WIDTH          5
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS0_MASK           (0x1F << LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS0_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS0_SET(x)         (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS0_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS0_CLEAR          (~LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS0_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS0_RESET          0x0

#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS1_POS            5
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS1_WIDTH          5
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS1_MASK           (0x1F << LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS1_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS1_SET(x)         (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS1_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS1_CLEAR          (~LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS1_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS1_RESET          0x1

#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS2_POS            10
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS2_WIDTH          5
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS2_MASK           (0x1F << LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS2_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS2_SET(x)         (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS2_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS2_CLEAR          (~LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS2_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS2_RESET          0x2

#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS3_POS            15
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS3_WIDTH          5
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS3_MASK           (0x1F << LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS3_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS3_SET(x)         (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS3_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS3_CLEAR          (~LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS3_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS3_RESET          0x3

#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS4_POS            20
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS4_WIDTH          5
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS4_MASK           (0x1F << LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS4_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS4_SET(x)         (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS4_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS4_CLEAR          (~LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS4_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS4_RESET          0x4

#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS5_POS            25
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS5_WIDTH          5
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS5_MASK           (0x1F << LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS5_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS5_SET(x)         (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS5_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS5_CLEAR          (~LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS5_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL__BIT_POS5_RESET          0x5


/* Register LCDC_BITMAP32_CTRL_R0_SEL1 */
#define LCDC_BITMAP32_CTRL_R0_SEL1_OFFSET                  0x00008054UL
#define LCDC_BITMAP32_CTRL_R0_SEL1_SIZE                    32
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS6_POS           0
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS6_WIDTH         5
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS6_MASK          (0x1F << LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS6_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS6_SET(x)        (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS6_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS6_CLEAR         (~LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS6_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS6_RESET         0x6

#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS7_POS           5
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS7_WIDTH         5
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS7_MASK          (0x1F << LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS7_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS7_SET(x)        (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS7_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS7_CLEAR         (~LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS7_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS7_RESET         0x7

#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS8_POS           10
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS8_WIDTH         5
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS8_MASK          (0x1F << LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS8_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS8_SET(x)        (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS8_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS8_CLEAR         (~LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS8_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS8_RESET         0x8

#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS9_POS           15
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS9_WIDTH         5
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS9_MASK          (0x1F << LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS9_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS9_SET(x)        (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS9_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS9_CLEAR         (~LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS9_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS9_RESET         0x9

#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS10_POS          20
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS10_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS10_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS10_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS10_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS10_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS10_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS10_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS10_RESET        0xA

#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS11_POS          25
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS11_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS11_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS11_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS11_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS11_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS11_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS11_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL1__BIT_POS11_RESET        0xB


/* Register LCDC_BITMAP32_CTRL_R0_SEL2 */
#define LCDC_BITMAP32_CTRL_R0_SEL2_OFFSET                  0x00008058UL
#define LCDC_BITMAP32_CTRL_R0_SEL2_SIZE                    32
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS12_POS          0
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS12_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS12_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS12_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS12_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS12_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS12_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS12_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS12_RESET        0xC

#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS13_POS          5
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS13_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS13_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS13_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS13_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS13_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS13_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS13_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS13_RESET        0xD

#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS14_POS          10
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS14_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS14_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS14_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS14_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS14_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS14_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS14_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS14_RESET        0xE

#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS15_POS          15
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS15_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS15_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS15_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS15_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS15_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS15_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS15_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS15_RESET        0xF

#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS16_POS          20
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS16_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS16_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS16_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS16_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS16_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS16_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS16_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS16_RESET        0x10

#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS17_POS          25
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS17_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS17_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS17_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS17_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS17_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS17_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS17_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL2__BIT_POS17_RESET        0x11


/* Register LCDC_BITMAP32_CTRL_R0_SEL3 */
#define LCDC_BITMAP32_CTRL_R0_SEL3_OFFSET                  0x0000805CUL
#define LCDC_BITMAP32_CTRL_R0_SEL3_SIZE                    32
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS18_POS          0
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS18_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS18_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS18_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS18_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS18_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS18_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS18_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS18_RESET        0x12

#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS19_POS          5
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS19_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS19_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS19_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS19_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS19_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS19_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS19_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS19_RESET        0x13

#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS20_POS          10
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS20_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS20_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS20_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS20_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS20_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS20_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS20_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS20_RESET        0x14

#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS21_POS          15
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS21_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS21_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS21_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS21_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS21_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS21_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS21_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS21_RESET        0x15

#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS22_POS          20
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS22_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS22_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS22_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS22_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS22_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS22_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS22_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS22_RESET        0x16

#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS23_POS          25
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS23_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS23_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS23_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS23_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS23_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS23_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS23_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL3__BIT_POS23_RESET        0x17


/* Register LCDC_BITMAP32_CTRL_R0_SEL4 */
#define LCDC_BITMAP32_CTRL_R0_SEL4_OFFSET                  0x00008060UL
#define LCDC_BITMAP32_CTRL_R0_SEL4_SIZE                    32
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS24_POS          0
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS24_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS24_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS24_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS24_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS24_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS24_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS24_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS24_RESET        0x18

#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS25_POS          5
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS25_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS25_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS25_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS25_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS25_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS25_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS25_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS25_RESET        0x19

#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS26_POS          10
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS26_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS26_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS26_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS26_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS26_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS26_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS26_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS26_RESET        0x1A

#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS27_POS          15
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS27_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS27_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS27_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS27_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS27_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS27_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS27_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS27_RESET        0x1B

#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS28_POS          20
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS28_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS28_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS28_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS28_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS28_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS28_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS28_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS28_RESET        0x1C

#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS29_POS          25
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS29_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS29_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS29_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS29_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS29_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS29_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS29_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL4__BIT_POS29_RESET        0x1D


/* Register LCDC_BITMAP32_CTRL_R0_SEL5 */
#define LCDC_BITMAP32_CTRL_R0_SEL5_OFFSET                  0x00008064UL
#define LCDC_BITMAP32_CTRL_R0_SEL5_SIZE                    32
#define LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS30_POS          0
#define LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS30_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS30_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS30_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS30_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS30_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS30_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS30_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS30_RESET        0x1E

#define LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS31_POS          5
#define LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS31_WIDTH        5
#define LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS31_MASK         (0x1F << LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS31_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS31_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS31_POS)
#define LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS31_CLEAR        (~LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS31_MASK)
#define LCDC_BITMAP32_CTRL_R0_SEL5__BIT_POS31_RESET        0x1F


/* Register LCDC_BITMAP32_CTRL_R1_SEL */
#define LCDC_BITMAP32_CTRL_R1_SEL_OFFSET                   0x00008068UL
#define LCDC_BITMAP32_CTRL_R1_SEL_SIZE                     32
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS0_POS            0
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS0_WIDTH          5
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS0_MASK           (0x1F << LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS0_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS0_SET(x)         (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS0_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS0_CLEAR          (~LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS0_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS0_RESET          0x0

#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS1_POS            5
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS1_WIDTH          5
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS1_MASK           (0x1F << LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS1_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS1_SET(x)         (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS1_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS1_CLEAR          (~LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS1_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS1_RESET          0x1

#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS2_POS            10
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS2_WIDTH          5
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS2_MASK           (0x1F << LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS2_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS2_SET(x)         (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS2_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS2_CLEAR          (~LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS2_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS2_RESET          0x2

#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS3_POS            15
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS3_WIDTH          5
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS3_MASK           (0x1F << LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS3_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS3_SET(x)         (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS3_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS3_CLEAR          (~LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS3_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS3_RESET          0x3

#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS4_POS            20
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS4_WIDTH          5
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS4_MASK           (0x1F << LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS4_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS4_SET(x)         (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS4_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS4_CLEAR          (~LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS4_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS4_RESET          0x4

#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS5_POS            25
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS5_WIDTH          5
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS5_MASK           (0x1F << LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS5_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS5_SET(x)         (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS5_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS5_CLEAR          (~LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS5_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL__BIT_POS5_RESET          0x5


/* Register LCDC_BITMAP32_CTRL_R1_SEL1 */
#define LCDC_BITMAP32_CTRL_R1_SEL1_OFFSET                  0x0000806CUL
#define LCDC_BITMAP32_CTRL_R1_SEL1_SIZE                    32
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS6_POS           0
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS6_WIDTH         5
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS6_MASK          (0x1F << LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS6_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS6_SET(x)        (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS6_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS6_CLEAR         (~LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS6_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS6_RESET         0x6

#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS7_POS           5
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS7_WIDTH         5
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS7_MASK          (0x1F << LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS7_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS7_SET(x)        (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS7_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS7_CLEAR         (~LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS7_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS7_RESET         0x7

#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS8_POS           10
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS8_WIDTH         5
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS8_MASK          (0x1F << LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS8_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS8_SET(x)        (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS8_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS8_CLEAR         (~LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS8_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS8_RESET         0x8

#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS9_POS           15
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS9_WIDTH         5
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS9_MASK          (0x1F << LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS9_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS9_SET(x)        (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS9_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS9_CLEAR         (~LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS9_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS9_RESET         0x9

#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS10_POS          20
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS10_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS10_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS10_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS10_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS10_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS10_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS10_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS10_RESET        0xA

#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS11_POS          25
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS11_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS11_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS11_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS11_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS11_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS11_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS11_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL1__BIT_POS11_RESET        0xB


/* Register LCDC_BITMAP32_CTRL_R1_SEL2 */
#define LCDC_BITMAP32_CTRL_R1_SEL2_OFFSET                  0x00008070UL
#define LCDC_BITMAP32_CTRL_R1_SEL2_SIZE                    32
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS12_POS          0
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS12_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS12_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS12_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS12_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS12_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS12_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS12_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS12_RESET        0xC

#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS13_POS          5
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS13_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS13_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS13_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS13_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS13_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS13_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS13_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS13_RESET        0xD

#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS14_POS          10
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS14_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS14_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS14_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS14_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS14_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS14_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS14_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS14_RESET        0xE

#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS15_POS          15
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS15_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS15_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS15_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS15_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS15_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS15_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS15_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS15_RESET        0xF

#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS16_POS          20
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS16_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS16_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS16_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS16_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS16_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS16_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS16_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS16_RESET        0x10

#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS17_POS          25
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS17_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS17_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS17_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS17_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS17_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS17_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS17_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL2__BIT_POS17_RESET        0x11


/* Register LCDC_BITMAP32_CTRL_R1_SEL3 */
#define LCDC_BITMAP32_CTRL_R1_SEL3_OFFSET                  0x00008074UL
#define LCDC_BITMAP32_CTRL_R1_SEL3_SIZE                    32
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS18_POS          0
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS18_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS18_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS18_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS18_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS18_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS18_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS18_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS18_RESET        0x12

#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS19_POS          5
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS19_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS19_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS19_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS19_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS19_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS19_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS19_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS19_RESET        0x13

#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS20_POS          10
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS20_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS20_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS20_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS20_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS20_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS20_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS20_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS20_RESET        0x14

#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS21_POS          15
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS21_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS21_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS21_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS21_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS21_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS21_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS21_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS21_RESET        0x15

#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS22_POS          20
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS22_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS22_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS22_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS22_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS22_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS22_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS22_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS22_RESET        0x16

#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS23_POS          25
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS23_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS23_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS23_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS23_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS23_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS23_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS23_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL3__BIT_POS23_RESET        0x17


/* Register LCDC_BITMAP32_CTRL_R1_SEL4 */
#define LCDC_BITMAP32_CTRL_R1_SEL4_OFFSET                  0x00008078UL
#define LCDC_BITMAP32_CTRL_R1_SEL4_SIZE                    32
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS24_POS          0
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS24_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS24_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS24_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS24_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS24_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS24_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS24_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS24_RESET        0x18

#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS25_POS          5
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS25_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS25_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS25_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS25_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS25_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS25_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS25_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS25_RESET        0x19

#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS26_POS          10
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS26_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS26_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS26_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS26_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS26_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS26_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS26_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS26_RESET        0x1A

#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS27_POS          15
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS27_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS27_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS27_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS27_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS27_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS27_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS27_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS27_RESET        0x1B

#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS28_POS          20
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS28_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS28_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS28_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS28_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS28_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS28_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS28_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS28_RESET        0x1C

#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS29_POS          25
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS29_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS29_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS29_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS29_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS29_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS29_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS29_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL4__BIT_POS29_RESET        0x1D


/* Register LCDC_BITMAP32_CTRL_R1_SEL5 */
#define LCDC_BITMAP32_CTRL_R1_SEL5_OFFSET                  0x0000807CUL
#define LCDC_BITMAP32_CTRL_R1_SEL5_SIZE                    32
#define LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS30_POS          0
#define LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS30_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS30_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS30_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS30_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS30_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS30_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS30_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS30_RESET        0x1E

#define LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS31_POS          5
#define LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS31_WIDTH        5
#define LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS31_MASK         (0x1F << LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS31_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS31_SET(x)       (((x) & 0x1F) << LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS31_POS)
#define LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS31_CLEAR        (~LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS31_MASK)
#define LCDC_BITMAP32_CTRL_R1_SEL5__BIT_POS31_RESET        0x1F


/* Register LCDC_TG_INIT */
#define LCDC_TG_INIT_OFFSET                                0x00008080UL
#define LCDC_TG_INIT_SIZE                                  32
#define LCDC_TG_INIT__Y_POS                                0
#define LCDC_TG_INIT__Y_WIDTH                              16
#define LCDC_TG_INIT__Y_MASK                               (0xFFFF << LCDC_TG_INIT__Y_POS)
#define LCDC_TG_INIT__Y_SET(x)                             (((x) & 0xFFFF) << LCDC_TG_INIT__Y_POS)
#define LCDC_TG_INIT__Y_CLEAR                              (~LCDC_TG_INIT__Y_MASK)
#define LCDC_TG_INIT__Y_RESET                              0x1

#define LCDC_TG_INIT__X_POS                                16
#define LCDC_TG_INIT__X_WIDTH                              16
#define LCDC_TG_INIT__X_MASK                               (0xFFFF << LCDC_TG_INIT__X_POS)
#define LCDC_TG_INIT__X_SET(x)                             (((x) & 0xFFFF) << LCDC_TG_INIT__X_POS)
#define LCDC_TG_INIT__X_CLEAR                              (~LCDC_TG_INIT__X_MASK)
#define LCDC_TG_INIT__X_RESET                              0x1


/* Register LCDC_TG_SIZE */
#define LCDC_TG_SIZE_OFFSET                                0x00008084UL
#define LCDC_TG_SIZE_SIZE                                  32
#define LCDC_TG_SIZE__Y_POS                                0
#define LCDC_TG_SIZE__Y_WIDTH                              16
#define LCDC_TG_SIZE__Y_MASK                               (0xFFFF << LCDC_TG_SIZE__Y_POS)
#define LCDC_TG_SIZE__Y_SET(x)                             (((x) & 0xFFFF) << LCDC_TG_SIZE__Y_POS)
#define LCDC_TG_SIZE__Y_CLEAR                              (~LCDC_TG_SIZE__Y_MASK)
#define LCDC_TG_SIZE__Y_RESET                              0x465

#define LCDC_TG_SIZE__X_POS                                16
#define LCDC_TG_SIZE__X_WIDTH                              16
#define LCDC_TG_SIZE__X_MASK                               (0xFFFF << LCDC_TG_SIZE__X_POS)
#define LCDC_TG_SIZE__X_SET(x)                             (((x) & 0xFFFF) << LCDC_TG_SIZE__X_POS)
#define LCDC_TG_SIZE__X_CLEAR                              (~LCDC_TG_SIZE__X_MASK)
#define LCDC_TG_SIZE__X_RESET                              0x898


/* Register LCDC_TG_HS */
#define LCDC_TG_HS_OFFSET                                  0x00008088UL
#define LCDC_TG_HS_SIZE                                    32
#define LCDC_TG_HS__FE_POS                                 0
#define LCDC_TG_HS__FE_WIDTH                               16
#define LCDC_TG_HS__FE_MASK                                (0xFFFF << LCDC_TG_HS__FE_POS)
#define LCDC_TG_HS__FE_SET(x)                              (((x) & 0xFFFF) << LCDC_TG_HS__FE_POS)
#define LCDC_TG_HS__FE_CLEAR                               (~LCDC_TG_HS__FE_MASK)
#define LCDC_TG_HS__FE_RESET                               0x1

#define LCDC_TG_HS__BE_POS                                 16
#define LCDC_TG_HS__BE_WIDTH                               16
#define LCDC_TG_HS__BE_MASK                                (0xFFFF << LCDC_TG_HS__BE_POS)
#define LCDC_TG_HS__BE_SET(x)                              (((x) & 0xFFFF) << LCDC_TG_HS__BE_POS)
#define LCDC_TG_HS__BE_CLEAR                               (~LCDC_TG_HS__BE_MASK)
#define LCDC_TG_HS__BE_RESET                               0x2C


/* Register LCDC_TG_HB */
#define LCDC_TG_HB_OFFSET                                  0x0000808CUL
#define LCDC_TG_HB_SIZE                                    32
#define LCDC_TG_HB__FE_POS                                 0
#define LCDC_TG_HB__FE_WIDTH                               16
#define LCDC_TG_HB__FE_MASK                                (0xFFFF << LCDC_TG_HB__FE_POS)
#define LCDC_TG_HB__FE_SET(x)                              (((x) & 0xFFFF) << LCDC_TG_HB__FE_POS)
#define LCDC_TG_HB__FE_CLEAR                               (~LCDC_TG_HB__FE_MASK)
#define LCDC_TG_HB__FE_RESET                               0x841

#define LCDC_TG_HB__BE_POS                                 16
#define LCDC_TG_HB__BE_WIDTH                               16
#define LCDC_TG_HB__BE_MASK                                (0xFFFF << LCDC_TG_HB__BE_POS)
#define LCDC_TG_HB__BE_SET(x)                              (((x) & 0xFFFF) << LCDC_TG_HB__BE_POS)
#define LCDC_TG_HB__BE_CLEAR                               (~LCDC_TG_HB__BE_MASK)
#define LCDC_TG_HB__BE_RESET                               0xC0


/* Register LCDC_TG_HB_CR */
#define LCDC_TG_HB_CR_OFFSET                               0x00008090UL
#define LCDC_TG_HB_CR_SIZE                                 32
#define LCDC_TG_HB_CR__FE_POS                              0
#define LCDC_TG_HB_CR__FE_WIDTH                            16
#define LCDC_TG_HB_CR__FE_MASK                             (0xFFFF << LCDC_TG_HB_CR__FE_POS)
#define LCDC_TG_HB_CR__FE_SET(x)                           (((x) & 0xFFFF) << LCDC_TG_HB_CR__FE_POS)
#define LCDC_TG_HB_CR__FE_CLEAR                            (~LCDC_TG_HB_CR__FE_MASK)
#define LCDC_TG_HB_CR__FE_RESET                            0x841

#define LCDC_TG_HB_CR__BE_POS                              16
#define LCDC_TG_HB_CR__BE_WIDTH                            16
#define LCDC_TG_HB_CR__BE_MASK                             (0xFFFF << LCDC_TG_HB_CR__BE_POS)
#define LCDC_TG_HB_CR__BE_SET(x)                           (((x) & 0xFFFF) << LCDC_TG_HB_CR__BE_POS)
#define LCDC_TG_HB_CR__BE_CLEAR                            (~LCDC_TG_HB_CR__BE_MASK)
#define LCDC_TG_HB_CR__BE_RESET                            0xC0


/* Register LCDC_TG_HB_CR2 */
#define LCDC_TG_HB_CR2_OFFSET                              0x00008094UL
#define LCDC_TG_HB_CR2_SIZE                                32
#define LCDC_TG_HB_CR2__FE_POS                             0
#define LCDC_TG_HB_CR2__FE_WIDTH                           16
#define LCDC_TG_HB_CR2__FE_MASK                            (0xFFFF << LCDC_TG_HB_CR2__FE_POS)
#define LCDC_TG_HB_CR2__FE_SET(x)                          (((x) & 0xFFFF) << LCDC_TG_HB_CR2__FE_POS)
#define LCDC_TG_HB_CR2__FE_CLEAR                           (~LCDC_TG_HB_CR2__FE_MASK)
#define LCDC_TG_HB_CR2__FE_RESET                           0x841

#define LCDC_TG_HB_CR2__BE_POS                             16
#define LCDC_TG_HB_CR2__BE_WIDTH                           16
#define LCDC_TG_HB_CR2__BE_MASK                            (0xFFFF << LCDC_TG_HB_CR2__BE_POS)
#define LCDC_TG_HB_CR2__BE_SET(x)                          (((x) & 0xFFFF) << LCDC_TG_HB_CR2__BE_POS)
#define LCDC_TG_HB_CR2__BE_CLEAR                           (~LCDC_TG_HB_CR2__BE_MASK)
#define LCDC_TG_HB_CR2__BE_RESET                           0xC0


/* Register LCDC_TG_VS0 */
#define LCDC_TG_VS0_OFFSET                                 0x00008098UL
#define LCDC_TG_VS0_SIZE                                   32
#define LCDC_TG_VS0__FE_POS                                0
#define LCDC_TG_VS0__FE_WIDTH                              16
#define LCDC_TG_VS0__FE_MASK                               (0xFFFF << LCDC_TG_VS0__FE_POS)
#define LCDC_TG_VS0__FE_SET(x)                             (((x) & 0xFFFF) << LCDC_TG_VS0__FE_POS)
#define LCDC_TG_VS0__FE_CLEAR                              (~LCDC_TG_VS0__FE_MASK)
#define LCDC_TG_VS0__FE_RESET                              0x1

#define LCDC_TG_VS0__BE_POS                                16
#define LCDC_TG_VS0__BE_WIDTH                              16
#define LCDC_TG_VS0__BE_MASK                               (0xFFFF << LCDC_TG_VS0__BE_POS)
#define LCDC_TG_VS0__BE_SET(x)                             (((x) & 0xFFFF) << LCDC_TG_VS0__BE_POS)
#define LCDC_TG_VS0__BE_CLEAR                              (~LCDC_TG_VS0__BE_MASK)
#define LCDC_TG_VS0__BE_RESET                              0x5


/* Register LCDC_TG_VS1 */
#define LCDC_TG_VS1_OFFSET                                 0x0000809CUL
#define LCDC_TG_VS1_SIZE                                   32
#define LCDC_TG_VS1__FE_POS                                0
#define LCDC_TG_VS1__FE_WIDTH                              16
#define LCDC_TG_VS1__FE_MASK                               (0xFFFF << LCDC_TG_VS1__FE_POS)
#define LCDC_TG_VS1__FE_SET(x)                             (((x) & 0xFFFF) << LCDC_TG_VS1__FE_POS)
#define LCDC_TG_VS1__FE_CLEAR                              (~LCDC_TG_VS1__FE_MASK)
#define LCDC_TG_VS1__FE_RESET                              0x233

#define LCDC_TG_VS1__BE_POS                                16
#define LCDC_TG_VS1__BE_WIDTH                              16
#define LCDC_TG_VS1__BE_MASK                               (0xFFFF << LCDC_TG_VS1__BE_POS)
#define LCDC_TG_VS1__BE_SET(x)                             (((x) & 0xFFFF) << LCDC_TG_VS1__BE_POS)
#define LCDC_TG_VS1__BE_CLEAR                              (~LCDC_TG_VS1__BE_MASK)
#define LCDC_TG_VS1__BE_RESET                              0x238


/* Register LCDC_TG_VB0 */
#define LCDC_TG_VB0_OFFSET                                 0x000080A0UL
#define LCDC_TG_VB0_SIZE                                   32
#define LCDC_TG_VB0__FE_POS                                0
#define LCDC_TG_VB0__FE_WIDTH                              16
#define LCDC_TG_VB0__FE_MASK                               (0xFFFF << LCDC_TG_VB0__FE_POS)
#define LCDC_TG_VB0__FE_SET(x)                             (((x) & 0xFFFF) << LCDC_TG_VB0__FE_POS)
#define LCDC_TG_VB0__FE_CLEAR                              (~LCDC_TG_VB0__FE_MASK)
#define LCDC_TG_VB0__FE_RESET                              0x462

#define LCDC_TG_VB0__BE_POS                                16
#define LCDC_TG_VB0__BE_WIDTH                              16
#define LCDC_TG_VB0__BE_MASK                               (0xFFFF << LCDC_TG_VB0__BE_POS)
#define LCDC_TG_VB0__BE_SET(x)                             (((x) & 0xFFFF) << LCDC_TG_VB0__BE_POS)
#define LCDC_TG_VB0__BE_CLEAR                              (~LCDC_TG_VB0__BE_MASK)
#define LCDC_TG_VB0__BE_RESET                              0x29


/* Register LCDC_TG_VB0_CR */
#define LCDC_TG_VB0_CR_OFFSET                              0x000080A4UL
#define LCDC_TG_VB0_CR_SIZE                                32
#define LCDC_TG_VB0_CR__FE_POS                             0
#define LCDC_TG_VB0_CR__FE_WIDTH                           16
#define LCDC_TG_VB0_CR__FE_MASK                            (0xFFFF << LCDC_TG_VB0_CR__FE_POS)
#define LCDC_TG_VB0_CR__FE_SET(x)                          (((x) & 0xFFFF) << LCDC_TG_VB0_CR__FE_POS)
#define LCDC_TG_VB0_CR__FE_CLEAR                           (~LCDC_TG_VB0_CR__FE_MASK)
#define LCDC_TG_VB0_CR__FE_RESET                           0x462

#define LCDC_TG_VB0_CR__BE_POS                             16
#define LCDC_TG_VB0_CR__BE_WIDTH                           16
#define LCDC_TG_VB0_CR__BE_MASK                            (0xFFFF << LCDC_TG_VB0_CR__BE_POS)
#define LCDC_TG_VB0_CR__BE_SET(x)                          (((x) & 0xFFFF) << LCDC_TG_VB0_CR__BE_POS)
#define LCDC_TG_VB0_CR__BE_CLEAR                           (~LCDC_TG_VB0_CR__BE_MASK)
#define LCDC_TG_VB0_CR__BE_RESET                           0x29


/* Register LCDC_TG_VB0_CR2 */
#define LCDC_TG_VB0_CR2_OFFSET                             0x000080A8UL
#define LCDC_TG_VB0_CR2_SIZE                               32
#define LCDC_TG_VB0_CR2__FE_POS                            0
#define LCDC_TG_VB0_CR2__FE_WIDTH                          16
#define LCDC_TG_VB0_CR2__FE_MASK                           (0xFFFF << LCDC_TG_VB0_CR2__FE_POS)
#define LCDC_TG_VB0_CR2__FE_SET(x)                         (((x) & 0xFFFF) << LCDC_TG_VB0_CR2__FE_POS)
#define LCDC_TG_VB0_CR2__FE_CLEAR                          (~LCDC_TG_VB0_CR2__FE_MASK)
#define LCDC_TG_VB0_CR2__FE_RESET                          0x462

#define LCDC_TG_VB0_CR2__BE_POS                            16
#define LCDC_TG_VB0_CR2__BE_WIDTH                          16
#define LCDC_TG_VB0_CR2__BE_MASK                           (0xFFFF << LCDC_TG_VB0_CR2__BE_POS)
#define LCDC_TG_VB0_CR2__BE_SET(x)                         (((x) & 0xFFFF) << LCDC_TG_VB0_CR2__BE_POS)
#define LCDC_TG_VB0_CR2__BE_CLEAR                          (~LCDC_TG_VB0_CR2__BE_MASK)
#define LCDC_TG_VB0_CR2__BE_RESET                          0x29


/* Register LCDC_TG_VB1 */
#define LCDC_TG_VB1_OFFSET                                 0x000080ACUL
#define LCDC_TG_VB1_SIZE                                   32
#define LCDC_TG_VB1__FE_POS                                0
#define LCDC_TG_VB1__FE_WIDTH                              16
#define LCDC_TG_VB1__FE_MASK                               (0xFFFF << LCDC_TG_VB1__FE_POS)
#define LCDC_TG_VB1__FE_SET(x)                             (((x) & 0xFFFF) << LCDC_TG_VB1__FE_POS)
#define LCDC_TG_VB1__FE_CLEAR                              (~LCDC_TG_VB1__FE_MASK)
#define LCDC_TG_VB1__FE_RESET                              0x231

#define LCDC_TG_VB1__BE_POS                                16
#define LCDC_TG_VB1__BE_WIDTH                              16
#define LCDC_TG_VB1__BE_MASK                               (0xFFFF << LCDC_TG_VB1__BE_POS)
#define LCDC_TG_VB1__BE_SET(x)                             (((x) & 0xFFFF) << LCDC_TG_VB1__BE_POS)
#define LCDC_TG_VB1__BE_CLEAR                              (~LCDC_TG_VB1__BE_MASK)
#define LCDC_TG_VB1__BE_RESET                              0x247


/* Register LCDC_TG_SCAN */
#define LCDC_TG_SCAN_OFFSET                                0x000080B0UL
#define LCDC_TG_SCAN_SIZE                                  32
#define LCDC_TG_SCAN__MODE_POS                             0
#define LCDC_TG_SCAN__MODE_WIDTH                           1
#define LCDC_TG_SCAN__MODE_MASK                            (0x1 << LCDC_TG_SCAN__MODE_POS)
#define LCDC_TG_SCAN__MODE_SET(x)                          (((x) & 0x1) << LCDC_TG_SCAN__MODE_POS)
#define LCDC_TG_SCAN__MODE_CLEAR                           (~LCDC_TG_SCAN__MODE_MASK)
#define LCDC_TG_SCAN__MODE_RESET                           0x0


/* Register LCDC_TG_INTPOS */
#define LCDC_TG_INTPOS_OFFSET                              0x000080B4UL
#define LCDC_TG_INTPOS_SIZE                                32
#define LCDC_TG_INTPOS__FRAME_POS                          0
#define LCDC_TG_INTPOS__FRAME_WIDTH                        16
#define LCDC_TG_INTPOS__FRAME_MASK                         (0xFFFF << LCDC_TG_INTPOS__FRAME_POS)
#define LCDC_TG_INTPOS__FRAME_SET(x)                       (((x) & 0xFFFF) << LCDC_TG_INTPOS__FRAME_POS)
#define LCDC_TG_INTPOS__FRAME_CLEAR                        (~LCDC_TG_INTPOS__FRAME_MASK)
#define LCDC_TG_INTPOS__FRAME_RESET                        0x465

#define LCDC_TG_INTPOS__FIELD_POS                          16
#define LCDC_TG_INTPOS__FIELD_WIDTH                        16
#define LCDC_TG_INTPOS__FIELD_MASK                         (0xFFFF << LCDC_TG_INTPOS__FIELD_POS)
#define LCDC_TG_INTPOS__FIELD_SET(x)                       (((x) & 0xFFFF) << LCDC_TG_INTPOS__FIELD_POS)
#define LCDC_TG_INTPOS__FIELD_CLEAR                        (~LCDC_TG_INTPOS__FIELD_MASK)
#define LCDC_TG_INTPOS__FIELD_RESET                        0x233


/* Register LCDC_TG_MODE */
#define LCDC_TG_MODE_OFFSET                                0x000080B8UL
#define LCDC_TG_MODE_SIZE                                  32
#define LCDC_TG_MODE__EN_POS                               0
#define LCDC_TG_MODE__EN_WIDTH                             1
#define LCDC_TG_MODE__EN_MASK                              (0x1 << LCDC_TG_MODE__EN_POS)
#define LCDC_TG_MODE__EN_SET(x)                            (((x) & 0x1) << LCDC_TG_MODE__EN_POS)
#define LCDC_TG_MODE__EN_CLEAR                             (~LCDC_TG_MODE__EN_MASK)
#define LCDC_TG_MODE__EN_RESET                             0x0


/* Register LCDC_TG_HVREF */
#define LCDC_TG_HVREF_OFFSET                               0x000080BCUL
#define LCDC_TG_HVREF_SIZE                                 32
#define LCDC_TG_HVREF__SEL_POS                             0
#define LCDC_TG_HVREF__SEL_WIDTH                           1
#define LCDC_TG_HVREF__SEL_MASK                            (0x1 << LCDC_TG_HVREF__SEL_POS)
#define LCDC_TG_HVREF__SEL_SET(x)                          (((x) & 0x1) << LCDC_TG_HVREF__SEL_POS)
#define LCDC_TG_HVREF__SEL_CLEAR                           (~LCDC_TG_HVREF__SEL_MASK)
#define LCDC_TG_HVREF__SEL_RESET                           0x0

#define LCDC_TG_HVREF__POL_POS                             1
#define LCDC_TG_HVREF__POL_WIDTH                           1
#define LCDC_TG_HVREF__POL_MASK                            (0x1 << LCDC_TG_HVREF__POL_POS)
#define LCDC_TG_HVREF__POL_SET(x)                          (((x) & 0x1) << LCDC_TG_HVREF__POL_POS)
#define LCDC_TG_HVREF__POL_CLEAR                           (~LCDC_TG_HVREF__POL_MASK)
#define LCDC_TG_HVREF__POL_RESET                           0x0


/* Register LCDC_UPS8_CFG0 */
#define LCDC_UPS8_CFG0_OFFSET                              0x000080C0UL
#define LCDC_UPS8_CFG0_SIZE                                32
#define LCDC_UPS8_CFG0__UPS_EN_POS                         0
#define LCDC_UPS8_CFG0__UPS_EN_WIDTH                       2
#define LCDC_UPS8_CFG0__UPS_EN_MASK                        (0x3 << LCDC_UPS8_CFG0__UPS_EN_POS)
#define LCDC_UPS8_CFG0__UPS_EN_SET(x)                      (((x) & 0x3) << LCDC_UPS8_CFG0__UPS_EN_POS)
#define LCDC_UPS8_CFG0__UPS_EN_CLEAR                       (~LCDC_UPS8_CFG0__UPS_EN_MASK)
#define LCDC_UPS8_CFG0__UPS_EN_RESET                       0x3

#define LCDC_UPS8_CFG0__RSV_POS                            2
#define LCDC_UPS8_CFG0__RSV_WIDTH                          2
#define LCDC_UPS8_CFG0__RSV_MASK                           (0x3 << LCDC_UPS8_CFG0__RSV_POS)
#define LCDC_UPS8_CFG0__RSV_SET(x)                         (((x) & 0x3) << LCDC_UPS8_CFG0__RSV_POS)
#define LCDC_UPS8_CFG0__RSV_CLEAR                          (~LCDC_UPS8_CFG0__RSV_MASK)
#define LCDC_UPS8_CFG0__RSV_RESET                          0x0

#define LCDC_UPS8_CFG0__DPWR_POS                           4
#define LCDC_UPS8_CFG0__DPWR_WIDTH                         1
#define LCDC_UPS8_CFG0__DPWR_MASK                          (0x1 << LCDC_UPS8_CFG0__DPWR_POS)
#define LCDC_UPS8_CFG0__DPWR_SET(x)                        (((x) & 0x1) << LCDC_UPS8_CFG0__DPWR_POS)
#define LCDC_UPS8_CFG0__DPWR_CLEAR                         (~LCDC_UPS8_CFG0__DPWR_MASK)
#define LCDC_UPS8_CFG0__DPWR_RESET                         0x0


/* Register LCDC_UPS8_CFG1 */
#define LCDC_UPS8_CFG1_OFFSET                              0x000080C4UL
#define LCDC_UPS8_CFG1_SIZE                                32
#define LCDC_UPS8_CFG1__UPS_C0_POS                         0
#define LCDC_UPS8_CFG1__UPS_C0_WIDTH                       13
#define LCDC_UPS8_CFG1__UPS_C0_MASK                        (0x1FFF << LCDC_UPS8_CFG1__UPS_C0_POS)
#define LCDC_UPS8_CFG1__UPS_C0_SET(x)                      (((x) & 0x1FFF) << LCDC_UPS8_CFG1__UPS_C0_POS)
#define LCDC_UPS8_CFG1__UPS_C0_CLEAR                       (~LCDC_UPS8_CFG1__UPS_C0_MASK)
#define LCDC_UPS8_CFG1__UPS_C0_RESET                       0x0

#define LCDC_UPS8_CFG1__UPS_C1_POS                         13
#define LCDC_UPS8_CFG1__UPS_C1_WIDTH                       13
#define LCDC_UPS8_CFG1__UPS_C1_MASK                        (0x1FFF << LCDC_UPS8_CFG1__UPS_C1_POS)
#define LCDC_UPS8_CFG1__UPS_C1_SET(x)                      (((x) & 0x1FFF) << LCDC_UPS8_CFG1__UPS_C1_POS)
#define LCDC_UPS8_CFG1__UPS_C1_CLEAR                       (~LCDC_UPS8_CFG1__UPS_C1_MASK)
#define LCDC_UPS8_CFG1__UPS_C1_RESET                       0x0


/* Register LCDC_UPS8_CFG2 */
#define LCDC_UPS8_CFG2_OFFSET                              0x000080C8UL
#define LCDC_UPS8_CFG2_SIZE                                32
#define LCDC_UPS8_CFG2__UPS_C2_POS                         0
#define LCDC_UPS8_CFG2__UPS_C2_WIDTH                       13
#define LCDC_UPS8_CFG2__UPS_C2_MASK                        (0x1FFF << LCDC_UPS8_CFG2__UPS_C2_POS)
#define LCDC_UPS8_CFG2__UPS_C2_SET(x)                      (((x) & 0x1FFF) << LCDC_UPS8_CFG2__UPS_C2_POS)
#define LCDC_UPS8_CFG2__UPS_C2_CLEAR                       (~LCDC_UPS8_CFG2__UPS_C2_MASK)
#define LCDC_UPS8_CFG2__UPS_C2_RESET                       0x0

#define LCDC_UPS8_CFG2__UPS_C3_POS                         13
#define LCDC_UPS8_CFG2__UPS_C3_WIDTH                       13
#define LCDC_UPS8_CFG2__UPS_C3_MASK                        (0x1FFF << LCDC_UPS8_CFG2__UPS_C3_POS)
#define LCDC_UPS8_CFG2__UPS_C3_SET(x)                      (((x) & 0x1FFF) << LCDC_UPS8_CFG2__UPS_C3_POS)
#define LCDC_UPS8_CFG2__UPS_C3_CLEAR                       (~LCDC_UPS8_CFG2__UPS_C3_MASK)
#define LCDC_UPS8_CFG2__UPS_C3_RESET                       0x0


/* Register LCDC_UPS8_CFG3 */
#define LCDC_UPS8_CFG3_OFFSET                              0x000080CCUL
#define LCDC_UPS8_CFG3_SIZE                                32
#define LCDC_UPS8_CFG3__UPS_C4_POS                         0
#define LCDC_UPS8_CFG3__UPS_C4_WIDTH                       13
#define LCDC_UPS8_CFG3__UPS_C4_MASK                        (0x1FFF << LCDC_UPS8_CFG3__UPS_C4_POS)
#define LCDC_UPS8_CFG3__UPS_C4_SET(x)                      (((x) & 0x1FFF) << LCDC_UPS8_CFG3__UPS_C4_POS)
#define LCDC_UPS8_CFG3__UPS_C4_CLEAR                       (~LCDC_UPS8_CFG3__UPS_C4_MASK)
#define LCDC_UPS8_CFG3__UPS_C4_RESET                       0x0

#define LCDC_UPS8_CFG3__UPS_C5_POS                         13
#define LCDC_UPS8_CFG3__UPS_C5_WIDTH                       13
#define LCDC_UPS8_CFG3__UPS_C5_MASK                        (0x1FFF << LCDC_UPS8_CFG3__UPS_C5_POS)
#define LCDC_UPS8_CFG3__UPS_C5_SET(x)                      (((x) & 0x1FFF) << LCDC_UPS8_CFG3__UPS_C5_POS)
#define LCDC_UPS8_CFG3__UPS_C5_CLEAR                       (~LCDC_UPS8_CFG3__UPS_C5_MASK)
#define LCDC_UPS8_CFG3__UPS_C5_RESET                       0x0


/* Register LCDC_UPS8_CFG4 */
#define LCDC_UPS8_CFG4_OFFSET                              0x000080D0UL
#define LCDC_UPS8_CFG4_SIZE                                32
#define LCDC_UPS8_CFG4__UPS_C6_POS                         0
#define LCDC_UPS8_CFG4__UPS_C6_WIDTH                       13
#define LCDC_UPS8_CFG4__UPS_C6_MASK                        (0x1FFF << LCDC_UPS8_CFG4__UPS_C6_POS)
#define LCDC_UPS8_CFG4__UPS_C6_SET(x)                      (((x) & 0x1FFF) << LCDC_UPS8_CFG4__UPS_C6_POS)
#define LCDC_UPS8_CFG4__UPS_C6_CLEAR                       (~LCDC_UPS8_CFG4__UPS_C6_MASK)
#define LCDC_UPS8_CFG4__UPS_C6_RESET                       0x0


/* Register LCDC_UPS8_CFG5 */
#define LCDC_UPS8_CFG5_OFFSET                              0x000080D4UL
#define LCDC_UPS8_CFG5_SIZE                                32
#define LCDC_UPS8_CFG5__UPS_YSHIFT_POS                     0
#define LCDC_UPS8_CFG5__UPS_YSHIFT_WIDTH                   1
#define LCDC_UPS8_CFG5__UPS_YSHIFT_MASK                    (0x1 << LCDC_UPS8_CFG5__UPS_YSHIFT_POS)
#define LCDC_UPS8_CFG5__UPS_YSHIFT_SET(x)                  (((x) & 0x1) << LCDC_UPS8_CFG5__UPS_YSHIFT_POS)
#define LCDC_UPS8_CFG5__UPS_YSHIFT_CLEAR                   (~LCDC_UPS8_CFG5__UPS_YSHIFT_MASK)
#define LCDC_UPS8_CFG5__UPS_YSHIFT_RESET                   0x0

#define LCDC_UPS8_CFG5__UPS_CSHIFT_POS                     1
#define LCDC_UPS8_CFG5__UPS_CSHIFT_WIDTH                   1
#define LCDC_UPS8_CFG5__UPS_CSHIFT_MASK                    (0x1 << LCDC_UPS8_CFG5__UPS_CSHIFT_POS)
#define LCDC_UPS8_CFG5__UPS_CSHIFT_SET(x)                  (((x) & 0x1) << LCDC_UPS8_CFG5__UPS_CSHIFT_POS)
#define LCDC_UPS8_CFG5__UPS_CSHIFT_CLEAR                   (~LCDC_UPS8_CFG5__UPS_CSHIFT_MASK)
#define LCDC_UPS8_CFG5__UPS_CSHIFT_RESET                   0x0

#define LCDC_UPS8_CFG5__UPS_CSWAP_POS                      2
#define LCDC_UPS8_CFG5__UPS_CSWAP_WIDTH                    1
#define LCDC_UPS8_CFG5__UPS_CSWAP_MASK                     (0x1 << LCDC_UPS8_CFG5__UPS_CSWAP_POS)
#define LCDC_UPS8_CFG5__UPS_CSWAP_SET(x)                   (((x) & 0x1) << LCDC_UPS8_CFG5__UPS_CSWAP_POS)
#define LCDC_UPS8_CFG5__UPS_CSWAP_CLEAR                    (~LCDC_UPS8_CFG5__UPS_CSWAP_MASK)
#define LCDC_UPS8_CFG5__UPS_CSWAP_RESET                    0x0

#define LCDC_UPS8_CFG5__UPS_YBLANK_POS                     3
#define LCDC_UPS8_CFG5__UPS_YBLANK_WIDTH                   8
#define LCDC_UPS8_CFG5__UPS_YBLANK_MASK                    (0xFF << LCDC_UPS8_CFG5__UPS_YBLANK_POS)
#define LCDC_UPS8_CFG5__UPS_YBLANK_SET(x)                  (((x) & 0xFF) << LCDC_UPS8_CFG5__UPS_YBLANK_POS)
#define LCDC_UPS8_CFG5__UPS_YBLANK_CLEAR                   (~LCDC_UPS8_CFG5__UPS_YBLANK_MASK)
#define LCDC_UPS8_CFG5__UPS_YBLANK_RESET                   0x0

#define LCDC_UPS8_CFG5__UPS_CBLANK_POS                     11
#define LCDC_UPS8_CFG5__UPS_CBLANK_WIDTH                   8
#define LCDC_UPS8_CFG5__UPS_CBLANK_MASK                    (0xFF << LCDC_UPS8_CFG5__UPS_CBLANK_POS)
#define LCDC_UPS8_CFG5__UPS_CBLANK_SET(x)                  (((x) & 0xFF) << LCDC_UPS8_CFG5__UPS_CBLANK_POS)
#define LCDC_UPS8_CFG5__UPS_CBLANK_CLEAR                   (~LCDC_UPS8_CFG5__UPS_CBLANK_MASK)
#define LCDC_UPS8_CFG5__UPS_CBLANK_RESET                   0x80

#define LCDC_UPS8_CFG5__UPS_USE_BLANK_POS                  19
#define LCDC_UPS8_CFG5__UPS_USE_BLANK_WIDTH                1
#define LCDC_UPS8_CFG5__UPS_USE_BLANK_MASK                 (0x1 << LCDC_UPS8_CFG5__UPS_USE_BLANK_POS)
#define LCDC_UPS8_CFG5__UPS_USE_BLANK_SET(x)               (((x) & 0x1) << LCDC_UPS8_CFG5__UPS_USE_BLANK_POS)
#define LCDC_UPS8_CFG5__UPS_USE_BLANK_CLEAR                (~LCDC_UPS8_CFG5__UPS_USE_BLANK_MASK)
#define LCDC_UPS8_CFG5__UPS_USE_BLANK_RESET                0x1


/* Register LCDC_UPS8_CFG6 */
#define LCDC_UPS8_CFG6_OFFSET                              0x000080D8UL
#define LCDC_UPS8_CFG6_SIZE                                32
#define LCDC_UPS8_CFG6__UPS_Y_TH_POS                       0
#define LCDC_UPS8_CFG6__UPS_Y_TH_WIDTH                     8
#define LCDC_UPS8_CFG6__UPS_Y_TH_MASK                      (0xFF << LCDC_UPS8_CFG6__UPS_Y_TH_POS)
#define LCDC_UPS8_CFG6__UPS_Y_TH_SET(x)                    (((x) & 0xFF) << LCDC_UPS8_CFG6__UPS_Y_TH_POS)
#define LCDC_UPS8_CFG6__UPS_Y_TH_CLEAR                     (~LCDC_UPS8_CFG6__UPS_Y_TH_MASK)
#define LCDC_UPS8_CFG6__UPS_Y_TH_RESET                     0x28

#define LCDC_UPS8_CFG6__UPS_C_TH_POS                       8
#define LCDC_UPS8_CFG6__UPS_C_TH_WIDTH                     8
#define LCDC_UPS8_CFG6__UPS_C_TH_MASK                      (0xFF << LCDC_UPS8_CFG6__UPS_C_TH_POS)
#define LCDC_UPS8_CFG6__UPS_C_TH_SET(x)                    (((x) & 0xFF) << LCDC_UPS8_CFG6__UPS_C_TH_POS)
#define LCDC_UPS8_CFG6__UPS_C_TH_CLEAR                     (~LCDC_UPS8_CFG6__UPS_C_TH_MASK)
#define LCDC_UPS8_CFG6__UPS_C_TH_RESET                     0x28


/* Register LCDC_UPS8_CFG7 */
#define LCDC_UPS8_CFG7_OFFSET                              0x000080DCUL
#define LCDC_UPS8_CFG7_SIZE                                32
#define LCDC_UPS8_CFG7__UPS_7C0_POS                        0
#define LCDC_UPS8_CFG7__UPS_7C0_WIDTH                      13
#define LCDC_UPS8_CFG7__UPS_7C0_MASK                       (0x1FFF << LCDC_UPS8_CFG7__UPS_7C0_POS)
#define LCDC_UPS8_CFG7__UPS_7C0_SET(x)                     (((x) & 0x1FFF) << LCDC_UPS8_CFG7__UPS_7C0_POS)
#define LCDC_UPS8_CFG7__UPS_7C0_CLEAR                      (~LCDC_UPS8_CFG7__UPS_7C0_MASK)
#define LCDC_UPS8_CFG7__UPS_7C0_RESET                      0x0

#define LCDC_UPS8_CFG7__UPS_7C1_POS                        13
#define LCDC_UPS8_CFG7__UPS_7C1_WIDTH                      13
#define LCDC_UPS8_CFG7__UPS_7C1_MASK                       (0x1FFF << LCDC_UPS8_CFG7__UPS_7C1_POS)
#define LCDC_UPS8_CFG7__UPS_7C1_SET(x)                     (((x) & 0x1FFF) << LCDC_UPS8_CFG7__UPS_7C1_POS)
#define LCDC_UPS8_CFG7__UPS_7C1_CLEAR                      (~LCDC_UPS8_CFG7__UPS_7C1_MASK)
#define LCDC_UPS8_CFG7__UPS_7C1_RESET                      0x0


/* Register LCDC_UPS8_CFG8 */
#define LCDC_UPS8_CFG8_OFFSET                              0x000080E0UL
#define LCDC_UPS8_CFG8_SIZE                                32
#define LCDC_UPS8_CFG8__UPS_7C2_POS                        0
#define LCDC_UPS8_CFG8__UPS_7C2_WIDTH                      13
#define LCDC_UPS8_CFG8__UPS_7C2_MASK                       (0x1FFF << LCDC_UPS8_CFG8__UPS_7C2_POS)
#define LCDC_UPS8_CFG8__UPS_7C2_SET(x)                     (((x) & 0x1FFF) << LCDC_UPS8_CFG8__UPS_7C2_POS)
#define LCDC_UPS8_CFG8__UPS_7C2_CLEAR                      (~LCDC_UPS8_CFG8__UPS_7C2_MASK)
#define LCDC_UPS8_CFG8__UPS_7C2_RESET                      0x0

#define LCDC_UPS8_CFG8__UPS_7C3_POS                        13
#define LCDC_UPS8_CFG8__UPS_7C3_WIDTH                      13
#define LCDC_UPS8_CFG8__UPS_7C3_MASK                       (0x1FFF << LCDC_UPS8_CFG8__UPS_7C3_POS)
#define LCDC_UPS8_CFG8__UPS_7C3_SET(x)                     (((x) & 0x1FFF) << LCDC_UPS8_CFG8__UPS_7C3_POS)
#define LCDC_UPS8_CFG8__UPS_7C3_CLEAR                      (~LCDC_UPS8_CFG8__UPS_7C3_MASK)
#define LCDC_UPS8_CFG8__UPS_7C3_RESET                      0x0


/* Register LCDC_UPS8_CFG9 */
#define LCDC_UPS8_CFG9_OFFSET                              0x000080E4UL
#define LCDC_UPS8_CFG9_SIZE                                32
#define LCDC_UPS8_CFG9__UPS_7C4_POS                        0
#define LCDC_UPS8_CFG9__UPS_7C4_WIDTH                      13
#define LCDC_UPS8_CFG9__UPS_7C4_MASK                       (0x1FFF << LCDC_UPS8_CFG9__UPS_7C4_POS)
#define LCDC_UPS8_CFG9__UPS_7C4_SET(x)                     (((x) & 0x1FFF) << LCDC_UPS8_CFG9__UPS_7C4_POS)
#define LCDC_UPS8_CFG9__UPS_7C4_CLEAR                      (~LCDC_UPS8_CFG9__UPS_7C4_MASK)
#define LCDC_UPS8_CFG9__UPS_7C4_RESET                      0x0


/* Register LCDC_UPS420_SP_CFG0 */
#define LCDC_UPS420_SP_CFG0_OFFSET                         0x000080E8UL
#define LCDC_UPS420_SP_CFG0_SIZE                           32
#define LCDC_UPS420_SP_CFG0__ENABLE_POS                    0
#define LCDC_UPS420_SP_CFG0__ENABLE_WIDTH                  1
#define LCDC_UPS420_SP_CFG0__ENABLE_MASK                   (0x1 << LCDC_UPS420_SP_CFG0__ENABLE_POS)
#define LCDC_UPS420_SP_CFG0__ENABLE_SET(x)                 (((x) & 0x1) << LCDC_UPS420_SP_CFG0__ENABLE_POS)
#define LCDC_UPS420_SP_CFG0__ENABLE_CLEAR                  (~LCDC_UPS420_SP_CFG0__ENABLE_MASK)
#define LCDC_UPS420_SP_CFG0__ENABLE_RESET                  0x0

#define LCDC_UPS420_SP_CFG0__CSWAP_REGS_POS                1
#define LCDC_UPS420_SP_CFG0__CSWAP_REGS_WIDTH              1
#define LCDC_UPS420_SP_CFG0__CSWAP_REGS_MASK               (0x1 << LCDC_UPS420_SP_CFG0__CSWAP_REGS_POS)
#define LCDC_UPS420_SP_CFG0__CSWAP_REGS_SET(x)             (((x) & 0x1) << LCDC_UPS420_SP_CFG0__CSWAP_REGS_POS)
#define LCDC_UPS420_SP_CFG0__CSWAP_REGS_CLEAR              (~LCDC_UPS420_SP_CFG0__CSWAP_REGS_MASK)
#define LCDC_UPS420_SP_CFG0__CSWAP_REGS_RESET              0x0

#define LCDC_UPS420_SP_CFG0__YSHIFT_REGS_POS               2
#define LCDC_UPS420_SP_CFG0__YSHIFT_REGS_WIDTH             1
#define LCDC_UPS420_SP_CFG0__YSHIFT_REGS_MASK              (0x1 << LCDC_UPS420_SP_CFG0__YSHIFT_REGS_POS)
#define LCDC_UPS420_SP_CFG0__YSHIFT_REGS_SET(x)            (((x) & 0x1) << LCDC_UPS420_SP_CFG0__YSHIFT_REGS_POS)
#define LCDC_UPS420_SP_CFG0__YSHIFT_REGS_CLEAR             (~LCDC_UPS420_SP_CFG0__YSHIFT_REGS_MASK)
#define LCDC_UPS420_SP_CFG0__YSHIFT_REGS_RESET             0x0

#define LCDC_UPS420_SP_CFG0__CSHIFT_REGS_POS               3
#define LCDC_UPS420_SP_CFG0__CSHIFT_REGS_WIDTH             1
#define LCDC_UPS420_SP_CFG0__CSHIFT_REGS_MASK              (0x1 << LCDC_UPS420_SP_CFG0__CSHIFT_REGS_POS)
#define LCDC_UPS420_SP_CFG0__CSHIFT_REGS_SET(x)            (((x) & 0x1) << LCDC_UPS420_SP_CFG0__CSHIFT_REGS_POS)
#define LCDC_UPS420_SP_CFG0__CSHIFT_REGS_CLEAR             (~LCDC_UPS420_SP_CFG0__CSHIFT_REGS_MASK)
#define LCDC_UPS420_SP_CFG0__CSHIFT_REGS_RESET             0x0

#define LCDC_UPS420_SP_CFG0__SFT_RST_POS                   4
#define LCDC_UPS420_SP_CFG0__SFT_RST_WIDTH                 1
#define LCDC_UPS420_SP_CFG0__SFT_RST_MASK                  (0x1 << LCDC_UPS420_SP_CFG0__SFT_RST_POS)
#define LCDC_UPS420_SP_CFG0__SFT_RST_SET(x)                (((x) & 0x1) << LCDC_UPS420_SP_CFG0__SFT_RST_POS)
#define LCDC_UPS420_SP_CFG0__SFT_RST_CLEAR                 (~LCDC_UPS420_SP_CFG0__SFT_RST_MASK)
#define LCDC_UPS420_SP_CFG0__SFT_RST_RESET                 0x0

#define LCDC_UPS420_SP_CFG0__USE_BLANK_POS                 5
#define LCDC_UPS420_SP_CFG0__USE_BLANK_WIDTH               1
#define LCDC_UPS420_SP_CFG0__USE_BLANK_MASK                (0x1 << LCDC_UPS420_SP_CFG0__USE_BLANK_POS)
#define LCDC_UPS420_SP_CFG0__USE_BLANK_SET(x)              (((x) & 0x1) << LCDC_UPS420_SP_CFG0__USE_BLANK_POS)
#define LCDC_UPS420_SP_CFG0__USE_BLANK_CLEAR               (~LCDC_UPS420_SP_CFG0__USE_BLANK_MASK)
#define LCDC_UPS420_SP_CFG0__USE_BLANK_RESET               0x0

#define LCDC_UPS420_SP_CFG0__YBLANK_REGS_POS               6
#define LCDC_UPS420_SP_CFG0__YBLANK_REGS_WIDTH             8
#define LCDC_UPS420_SP_CFG0__YBLANK_REGS_MASK              (0xFF << LCDC_UPS420_SP_CFG0__YBLANK_REGS_POS)
#define LCDC_UPS420_SP_CFG0__YBLANK_REGS_SET(x)            (((x) & 0xFF) << LCDC_UPS420_SP_CFG0__YBLANK_REGS_POS)
#define LCDC_UPS420_SP_CFG0__YBLANK_REGS_CLEAR             (~LCDC_UPS420_SP_CFG0__YBLANK_REGS_MASK)
#define LCDC_UPS420_SP_CFG0__YBLANK_REGS_RESET             0x0

#define LCDC_UPS420_SP_CFG0__CBLANK_REGS_POS               14
#define LCDC_UPS420_SP_CFG0__CBLANK_REGS_WIDTH             8
#define LCDC_UPS420_SP_CFG0__CBLANK_REGS_MASK              (0xFF << LCDC_UPS420_SP_CFG0__CBLANK_REGS_POS)
#define LCDC_UPS420_SP_CFG0__CBLANK_REGS_SET(x)            (((x) & 0xFF) << LCDC_UPS420_SP_CFG0__CBLANK_REGS_POS)
#define LCDC_UPS420_SP_CFG0__CBLANK_REGS_CLEAR             (~LCDC_UPS420_SP_CFG0__CBLANK_REGS_MASK)
#define LCDC_UPS420_SP_CFG0__CBLANK_REGS_RESET             0x80


/* Register LCDC_UPS420_SP_CFG1 */
#define LCDC_UPS420_SP_CFG1_OFFSET                         0x000080ECUL
#define LCDC_UPS420_SP_CFG1_SIZE                           32
#define LCDC_UPS420_SP_CFG1__UPS_C0_POS                    0
#define LCDC_UPS420_SP_CFG1__UPS_C0_WIDTH                  13
#define LCDC_UPS420_SP_CFG1__UPS_C0_MASK                   (0x1FFF << LCDC_UPS420_SP_CFG1__UPS_C0_POS)
#define LCDC_UPS420_SP_CFG1__UPS_C0_SET(x)                 (((x) & 0x1FFF) << LCDC_UPS420_SP_CFG1__UPS_C0_POS)
#define LCDC_UPS420_SP_CFG1__UPS_C0_CLEAR                  (~LCDC_UPS420_SP_CFG1__UPS_C0_MASK)
#define LCDC_UPS420_SP_CFG1__UPS_C0_RESET                  0x0

#define LCDC_UPS420_SP_CFG1__UPS_C1_POS                    13
#define LCDC_UPS420_SP_CFG1__UPS_C1_WIDTH                  13
#define LCDC_UPS420_SP_CFG1__UPS_C1_MASK                   (0x1FFF << LCDC_UPS420_SP_CFG1__UPS_C1_POS)
#define LCDC_UPS420_SP_CFG1__UPS_C1_SET(x)                 (((x) & 0x1FFF) << LCDC_UPS420_SP_CFG1__UPS_C1_POS)
#define LCDC_UPS420_SP_CFG1__UPS_C1_CLEAR                  (~LCDC_UPS420_SP_CFG1__UPS_C1_MASK)
#define LCDC_UPS420_SP_CFG1__UPS_C1_RESET                  0x0


/* Register LCDC_UPS420_SP_CFG2 */
#define LCDC_UPS420_SP_CFG2_OFFSET                         0x000080F0UL
#define LCDC_UPS420_SP_CFG2_SIZE                           32
#define LCDC_UPS420_SP_CFG2__UPS_C2_POS                    0
#define LCDC_UPS420_SP_CFG2__UPS_C2_WIDTH                  13
#define LCDC_UPS420_SP_CFG2__UPS_C2_MASK                   (0x1FFF << LCDC_UPS420_SP_CFG2__UPS_C2_POS)
#define LCDC_UPS420_SP_CFG2__UPS_C2_SET(x)                 (((x) & 0x1FFF) << LCDC_UPS420_SP_CFG2__UPS_C2_POS)
#define LCDC_UPS420_SP_CFG2__UPS_C2_CLEAR                  (~LCDC_UPS420_SP_CFG2__UPS_C2_MASK)
#define LCDC_UPS420_SP_CFG2__UPS_C2_RESET                  0x0

#define LCDC_UPS420_SP_CFG2__UPS_C3_POS                    13
#define LCDC_UPS420_SP_CFG2__UPS_C3_WIDTH                  13
#define LCDC_UPS420_SP_CFG2__UPS_C3_MASK                   (0x1FFF << LCDC_UPS420_SP_CFG2__UPS_C3_POS)
#define LCDC_UPS420_SP_CFG2__UPS_C3_SET(x)                 (((x) & 0x1FFF) << LCDC_UPS420_SP_CFG2__UPS_C3_POS)
#define LCDC_UPS420_SP_CFG2__UPS_C3_CLEAR                  (~LCDC_UPS420_SP_CFG2__UPS_C3_MASK)
#define LCDC_UPS420_SP_CFG2__UPS_C3_RESET                  0x0


/* Register LCDC_UPS420_SP_CFG3 */
#define LCDC_UPS420_SP_CFG3_OFFSET                         0x000080F4UL
#define LCDC_UPS420_SP_CFG3_SIZE                           32
#define LCDC_UPS420_SP_CFG3__UPS_C4_POS                    0
#define LCDC_UPS420_SP_CFG3__UPS_C4_WIDTH                  13
#define LCDC_UPS420_SP_CFG3__UPS_C4_MASK                   (0x1FFF << LCDC_UPS420_SP_CFG3__UPS_C4_POS)
#define LCDC_UPS420_SP_CFG3__UPS_C4_SET(x)                 (((x) & 0x1FFF) << LCDC_UPS420_SP_CFG3__UPS_C4_POS)
#define LCDC_UPS420_SP_CFG3__UPS_C4_CLEAR                  (~LCDC_UPS420_SP_CFG3__UPS_C4_MASK)
#define LCDC_UPS420_SP_CFG3__UPS_C4_RESET                  0x400

#define LCDC_UPS420_SP_CFG3__UPS_C5_POS                    13
#define LCDC_UPS420_SP_CFG3__UPS_C5_WIDTH                  13
#define LCDC_UPS420_SP_CFG3__UPS_C5_MASK                   (0x1FFF << LCDC_UPS420_SP_CFG3__UPS_C5_POS)
#define LCDC_UPS420_SP_CFG3__UPS_C5_SET(x)                 (((x) & 0x1FFF) << LCDC_UPS420_SP_CFG3__UPS_C5_POS)
#define LCDC_UPS420_SP_CFG3__UPS_C5_CLEAR                  (~LCDC_UPS420_SP_CFG3__UPS_C5_MASK)
#define LCDC_UPS420_SP_CFG3__UPS_C5_RESET                  0x800


/* Register LCDC_UPS420_SP_CFG4 */
#define LCDC_UPS420_SP_CFG4_OFFSET                         0x000080F8UL
#define LCDC_UPS420_SP_CFG4_SIZE                           32
#define LCDC_UPS420_SP_CFG4__UPS_C6_POS                    0
#define LCDC_UPS420_SP_CFG4__UPS_C6_WIDTH                  13
#define LCDC_UPS420_SP_CFG4__UPS_C6_MASK                   (0x1FFF << LCDC_UPS420_SP_CFG4__UPS_C6_POS)
#define LCDC_UPS420_SP_CFG4__UPS_C6_SET(x)                 (((x) & 0x1FFF) << LCDC_UPS420_SP_CFG4__UPS_C6_POS)
#define LCDC_UPS420_SP_CFG4__UPS_C6_CLEAR                  (~LCDC_UPS420_SP_CFG4__UPS_C6_MASK)
#define LCDC_UPS420_SP_CFG4__UPS_C6_RESET                  0x400


/* Register LCDC_UPS420_SP_CFG5 */
#define LCDC_UPS420_SP_CFG5_OFFSET                         0x000080FCUL
#define LCDC_UPS420_SP_CFG5_SIZE                           32
#define LCDC_UPS420_SP_CFG5__HRES_REGS_POS                 0
#define LCDC_UPS420_SP_CFG5__HRES_REGS_WIDTH               13
#define LCDC_UPS420_SP_CFG5__HRES_REGS_MASK                (0x1FFF << LCDC_UPS420_SP_CFG5__HRES_REGS_POS)
#define LCDC_UPS420_SP_CFG5__HRES_REGS_SET(x)              (((x) & 0x1FFF) << LCDC_UPS420_SP_CFG5__HRES_REGS_POS)
#define LCDC_UPS420_SP_CFG5__HRES_REGS_CLEAR               (~LCDC_UPS420_SP_CFG5__HRES_REGS_MASK)
#define LCDC_UPS420_SP_CFG5__HRES_REGS_RESET               0xF00

#define LCDC_UPS420_SP_CFG5__HTOT_REGS_POS                 13
#define LCDC_UPS420_SP_CFG5__HTOT_REGS_WIDTH               13
#define LCDC_UPS420_SP_CFG5__HTOT_REGS_MASK                (0x1FFF << LCDC_UPS420_SP_CFG5__HTOT_REGS_POS)
#define LCDC_UPS420_SP_CFG5__HTOT_REGS_SET(x)              (((x) & 0x1FFF) << LCDC_UPS420_SP_CFG5__HTOT_REGS_POS)
#define LCDC_UPS420_SP_CFG5__HTOT_REGS_CLEAR               (~LCDC_UPS420_SP_CFG5__HTOT_REGS_MASK)
#define LCDC_UPS420_SP_CFG5__HTOT_REGS_RESET               0x1130

#define LCDC_UPS420_SP_CFG5__AUTO_PIXCNT_POS               26
#define LCDC_UPS420_SP_CFG5__AUTO_PIXCNT_WIDTH             1
#define LCDC_UPS420_SP_CFG5__AUTO_PIXCNT_MASK              (0x1 << LCDC_UPS420_SP_CFG5__AUTO_PIXCNT_POS)
#define LCDC_UPS420_SP_CFG5__AUTO_PIXCNT_SET(x)            (((x) & 0x1) << LCDC_UPS420_SP_CFG5__AUTO_PIXCNT_POS)
#define LCDC_UPS420_SP_CFG5__AUTO_PIXCNT_CLEAR             (~LCDC_UPS420_SP_CFG5__AUTO_PIXCNT_MASK)
#define LCDC_UPS420_SP_CFG5__AUTO_PIXCNT_RESET             0x0


/* Register LCDC_UPS420_SP_CFG6 */
#define LCDC_UPS420_SP_CFG6_OFFSET                         0x00008100UL
#define LCDC_UPS420_SP_CFG6_SIZE                           32
#define LCDC_UPS420_SP_CFG6__TOP_CROP_POS                  0
#define LCDC_UPS420_SP_CFG6__TOP_CROP_WIDTH                6
#define LCDC_UPS420_SP_CFG6__TOP_CROP_MASK                 (0x3F << LCDC_UPS420_SP_CFG6__TOP_CROP_POS)
#define LCDC_UPS420_SP_CFG6__TOP_CROP_SET(x)               (((x) & 0x3F) << LCDC_UPS420_SP_CFG6__TOP_CROP_POS)
#define LCDC_UPS420_SP_CFG6__TOP_CROP_CLEAR                (~LCDC_UPS420_SP_CFG6__TOP_CROP_MASK)
#define LCDC_UPS420_SP_CFG6__TOP_CROP_RESET                0x0

#define LCDC_UPS420_SP_CFG6__BOT_CROP_POS                  6
#define LCDC_UPS420_SP_CFG6__BOT_CROP_WIDTH                6
#define LCDC_UPS420_SP_CFG6__BOT_CROP_MASK                 (0x3F << LCDC_UPS420_SP_CFG6__BOT_CROP_POS)
#define LCDC_UPS420_SP_CFG6__BOT_CROP_SET(x)               (((x) & 0x3F) << LCDC_UPS420_SP_CFG6__BOT_CROP_POS)
#define LCDC_UPS420_SP_CFG6__BOT_CROP_CLEAR                (~LCDC_UPS420_SP_CFG6__BOT_CROP_MASK)
#define LCDC_UPS420_SP_CFG6__BOT_CROP_RESET                0x0

#define LCDC_UPS420_SP_CFG6__LEFT_CROP_POS                 12
#define LCDC_UPS420_SP_CFG6__LEFT_CROP_WIDTH               6
#define LCDC_UPS420_SP_CFG6__LEFT_CROP_MASK                (0x3F << LCDC_UPS420_SP_CFG6__LEFT_CROP_POS)
#define LCDC_UPS420_SP_CFG6__LEFT_CROP_SET(x)              (((x) & 0x3F) << LCDC_UPS420_SP_CFG6__LEFT_CROP_POS)
#define LCDC_UPS420_SP_CFG6__LEFT_CROP_CLEAR               (~LCDC_UPS420_SP_CFG6__LEFT_CROP_MASK)
#define LCDC_UPS420_SP_CFG6__LEFT_CROP_RESET               0x0

#define LCDC_UPS420_SP_CFG6__RIGHT_CROP_POS                18
#define LCDC_UPS420_SP_CFG6__RIGHT_CROP_WIDTH              6
#define LCDC_UPS420_SP_CFG6__RIGHT_CROP_MASK               (0x3F << LCDC_UPS420_SP_CFG6__RIGHT_CROP_POS)
#define LCDC_UPS420_SP_CFG6__RIGHT_CROP_SET(x)             (((x) & 0x3F) << LCDC_UPS420_SP_CFG6__RIGHT_CROP_POS)
#define LCDC_UPS420_SP_CFG6__RIGHT_CROP_CLEAR              (~LCDC_UPS420_SP_CFG6__RIGHT_CROP_MASK)
#define LCDC_UPS420_SP_CFG6__RIGHT_CROP_RESET              0x0


/* Register LCDC_UPS420_SP_CFG7 */
#define LCDC_UPS420_SP_CFG7_OFFSET                         0x00008104UL
#define LCDC_UPS420_SP_CFG7_SIZE                           32
#define LCDC_UPS420_SP_CFG7__VRES_REGS_POS                 0
#define LCDC_UPS420_SP_CFG7__VRES_REGS_WIDTH               13
#define LCDC_UPS420_SP_CFG7__VRES_REGS_MASK                (0x1FFF << LCDC_UPS420_SP_CFG7__VRES_REGS_POS)
#define LCDC_UPS420_SP_CFG7__VRES_REGS_SET(x)              (((x) & 0x1FFF) << LCDC_UPS420_SP_CFG7__VRES_REGS_POS)
#define LCDC_UPS420_SP_CFG7__VRES_REGS_CLEAR               (~LCDC_UPS420_SP_CFG7__VRES_REGS_MASK)
#define LCDC_UPS420_SP_CFG7__VRES_REGS_RESET               0x870


/* Register LCDC_UPS420_SP_CFG8 */
#define LCDC_UPS420_SP_CFG8_OFFSET                         0x00008108UL
#define LCDC_UPS420_SP_CFG8_SIZE                           32
#define LCDC_UPS420_SP_CFG8__PDWN_REGS_POS                 0
#define LCDC_UPS420_SP_CFG8__PDWN_REGS_WIDTH               1
#define LCDC_UPS420_SP_CFG8__PDWN_REGS_MASK                (0x1 << LCDC_UPS420_SP_CFG8__PDWN_REGS_POS)
#define LCDC_UPS420_SP_CFG8__PDWN_REGS_SET(x)              (((x) & 0x1) << LCDC_UPS420_SP_CFG8__PDWN_REGS_POS)
#define LCDC_UPS420_SP_CFG8__PDWN_REGS_CLEAR               (~LCDC_UPS420_SP_CFG8__PDWN_REGS_MASK)
#define LCDC_UPS420_SP_CFG8__PDWN_REGS_RESET               0x0

#define LCDC_UPS420_SP_CFG8__PDLVMC_REGS_POS               1
#define LCDC_UPS420_SP_CFG8__PDLVMC_REGS_WIDTH             1
#define LCDC_UPS420_SP_CFG8__PDLVMC_REGS_MASK              (0x1 << LCDC_UPS420_SP_CFG8__PDLVMC_REGS_POS)
#define LCDC_UPS420_SP_CFG8__PDLVMC_REGS_SET(x)            (((x) & 0x1) << LCDC_UPS420_SP_CFG8__PDLVMC_REGS_POS)
#define LCDC_UPS420_SP_CFG8__PDLVMC_REGS_CLEAR             (~LCDC_UPS420_SP_CFG8__PDLVMC_REGS_MASK)
#define LCDC_UPS420_SP_CFG8__PDLVMC_REGS_RESET             0x0

#define LCDC_UPS420_SP_CFG8__PDFVSSM_REGS_POS              2
#define LCDC_UPS420_SP_CFG8__PDFVSSM_REGS_WIDTH            1
#define LCDC_UPS420_SP_CFG8__PDFVSSM_REGS_MASK             (0x1 << LCDC_UPS420_SP_CFG8__PDFVSSM_REGS_POS)
#define LCDC_UPS420_SP_CFG8__PDFVSSM_REGS_SET(x)           (((x) & 0x1) << LCDC_UPS420_SP_CFG8__PDFVSSM_REGS_POS)
#define LCDC_UPS420_SP_CFG8__PDFVSSM_REGS_CLEAR            (~LCDC_UPS420_SP_CFG8__PDFVSSM_REGS_MASK)
#define LCDC_UPS420_SP_CFG8__PDFVSSM_REGS_RESET            0x0

#define LCDC_UPS420_SP_CFG8__DPWR_REGS_POS                 3
#define LCDC_UPS420_SP_CFG8__DPWR_REGS_WIDTH               2
#define LCDC_UPS420_SP_CFG8__DPWR_REGS_MASK                (0x3 << LCDC_UPS420_SP_CFG8__DPWR_REGS_POS)
#define LCDC_UPS420_SP_CFG8__DPWR_REGS_SET(x)              (((x) & 0x3) << LCDC_UPS420_SP_CFG8__DPWR_REGS_POS)
#define LCDC_UPS420_SP_CFG8__DPWR_REGS_CLEAR               (~LCDC_UPS420_SP_CFG8__DPWR_REGS_MASK)
#define LCDC_UPS420_SP_CFG8__DPWR_REGS_RESET               0x3


/* Register LCDC_CSC_CFG0 */
#define LCDC_CSC_CFG0_OFFSET                               0x0000810CUL
#define LCDC_CSC_CFG0_SIZE                                 32
#define LCDC_CSC_CFG0__C0_POS                              0
#define LCDC_CSC_CFG0__C0_WIDTH                            17
#define LCDC_CSC_CFG0__C0_MASK                             (0x1FFFF << LCDC_CSC_CFG0__C0_POS)
#define LCDC_CSC_CFG0__C0_SET(x)                           (((x) & 0x1FFFF) << LCDC_CSC_CFG0__C0_POS)
#define LCDC_CSC_CFG0__C0_CLEAR                            (~LCDC_CSC_CFG0__C0_MASK)
#define LCDC_CSC_CFG0__C0_RESET                            0x0


/* Register LCDC_CSC_CFG1 */
#define LCDC_CSC_CFG1_OFFSET                               0x00008110UL
#define LCDC_CSC_CFG1_SIZE                                 32
#define LCDC_CSC_CFG1__C1_POS                              0
#define LCDC_CSC_CFG1__C1_WIDTH                            17
#define LCDC_CSC_CFG1__C1_MASK                             (0x1FFFF << LCDC_CSC_CFG1__C1_POS)
#define LCDC_CSC_CFG1__C1_SET(x)                           (((x) & 0x1FFFF) << LCDC_CSC_CFG1__C1_POS)
#define LCDC_CSC_CFG1__C1_CLEAR                            (~LCDC_CSC_CFG1__C1_MASK)
#define LCDC_CSC_CFG1__C1_RESET                            0x0


/* Register LCDC_CSC_CFG2 */
#define LCDC_CSC_CFG2_OFFSET                               0x00008114UL
#define LCDC_CSC_CFG2_SIZE                                 32
#define LCDC_CSC_CFG2__C2_POS                              0
#define LCDC_CSC_CFG2__C2_WIDTH                            17
#define LCDC_CSC_CFG2__C2_MASK                             (0x1FFFF << LCDC_CSC_CFG2__C2_POS)
#define LCDC_CSC_CFG2__C2_SET(x)                           (((x) & 0x1FFFF) << LCDC_CSC_CFG2__C2_POS)
#define LCDC_CSC_CFG2__C2_CLEAR                            (~LCDC_CSC_CFG2__C2_MASK)
#define LCDC_CSC_CFG2__C2_RESET                            0x0


/* Register LCDC_CSC_CFG3 */
#define LCDC_CSC_CFG3_OFFSET                               0x00008118UL
#define LCDC_CSC_CFG3_SIZE                                 32
#define LCDC_CSC_CFG3__C3_POS                              0
#define LCDC_CSC_CFG3__C3_WIDTH                            17
#define LCDC_CSC_CFG3__C3_MASK                             (0x1FFFF << LCDC_CSC_CFG3__C3_POS)
#define LCDC_CSC_CFG3__C3_SET(x)                           (((x) & 0x1FFFF) << LCDC_CSC_CFG3__C3_POS)
#define LCDC_CSC_CFG3__C3_CLEAR                            (~LCDC_CSC_CFG3__C3_MASK)
#define LCDC_CSC_CFG3__C3_RESET                            0x0


/* Register LCDC_CSC_CFG4 */
#define LCDC_CSC_CFG4_OFFSET                               0x0000811CUL
#define LCDC_CSC_CFG4_SIZE                                 32
#define LCDC_CSC_CFG4__C4_POS                              0
#define LCDC_CSC_CFG4__C4_WIDTH                            17
#define LCDC_CSC_CFG4__C4_MASK                             (0x1FFFF << LCDC_CSC_CFG4__C4_POS)
#define LCDC_CSC_CFG4__C4_SET(x)                           (((x) & 0x1FFFF) << LCDC_CSC_CFG4__C4_POS)
#define LCDC_CSC_CFG4__C4_CLEAR                            (~LCDC_CSC_CFG4__C4_MASK)
#define LCDC_CSC_CFG4__C4_RESET                            0x0


/* Register LCDC_CSC_CFG5 */
#define LCDC_CSC_CFG5_OFFSET                               0x00008120UL
#define LCDC_CSC_CFG5_SIZE                                 32
#define LCDC_CSC_CFG5__C5_POS                              0
#define LCDC_CSC_CFG5__C5_WIDTH                            17
#define LCDC_CSC_CFG5__C5_MASK                             (0x1FFFF << LCDC_CSC_CFG5__C5_POS)
#define LCDC_CSC_CFG5__C5_SET(x)                           (((x) & 0x1FFFF) << LCDC_CSC_CFG5__C5_POS)
#define LCDC_CSC_CFG5__C5_CLEAR                            (~LCDC_CSC_CFG5__C5_MASK)
#define LCDC_CSC_CFG5__C5_RESET                            0x0


/* Register LCDC_CSC_CFG6 */
#define LCDC_CSC_CFG6_OFFSET                               0x00008124UL
#define LCDC_CSC_CFG6_SIZE                                 32
#define LCDC_CSC_CFG6__C6_POS                              0
#define LCDC_CSC_CFG6__C6_WIDTH                            17
#define LCDC_CSC_CFG6__C6_MASK                             (0x1FFFF << LCDC_CSC_CFG6__C6_POS)
#define LCDC_CSC_CFG6__C6_SET(x)                           (((x) & 0x1FFFF) << LCDC_CSC_CFG6__C6_POS)
#define LCDC_CSC_CFG6__C6_CLEAR                            (~LCDC_CSC_CFG6__C6_MASK)
#define LCDC_CSC_CFG6__C6_RESET                            0x0


/* Register LCDC_CSC_CFG7 */
#define LCDC_CSC_CFG7_OFFSET                               0x00008128UL
#define LCDC_CSC_CFG7_SIZE                                 32
#define LCDC_CSC_CFG7__C7_POS                              0
#define LCDC_CSC_CFG7__C7_WIDTH                            17
#define LCDC_CSC_CFG7__C7_MASK                             (0x1FFFF << LCDC_CSC_CFG7__C7_POS)
#define LCDC_CSC_CFG7__C7_SET(x)                           (((x) & 0x1FFFF) << LCDC_CSC_CFG7__C7_POS)
#define LCDC_CSC_CFG7__C7_CLEAR                            (~LCDC_CSC_CFG7__C7_MASK)
#define LCDC_CSC_CFG7__C7_RESET                            0x0


/* Register LCDC_CSC_CFG8 */
#define LCDC_CSC_CFG8_OFFSET                               0x0000812CUL
#define LCDC_CSC_CFG8_SIZE                                 32
#define LCDC_CSC_CFG8__C8_POS                              0
#define LCDC_CSC_CFG8__C8_WIDTH                            17
#define LCDC_CSC_CFG8__C8_MASK                             (0x1FFFF << LCDC_CSC_CFG8__C8_POS)
#define LCDC_CSC_CFG8__C8_SET(x)                           (((x) & 0x1FFFF) << LCDC_CSC_CFG8__C8_POS)
#define LCDC_CSC_CFG8__C8_CLEAR                            (~LCDC_CSC_CFG8__C8_MASK)
#define LCDC_CSC_CFG8__C8_RESET                            0x0


/* Register LCDC_CSC_CFG9 */
#define LCDC_CSC_CFG9_OFFSET                               0x00008130UL
#define LCDC_CSC_CFG9_SIZE                                 32
#define LCDC_CSC_CFG9__OFF1_POS                            0
#define LCDC_CSC_CFG9__OFF1_WIDTH                          24
#define LCDC_CSC_CFG9__OFF1_MASK                           (0xFFFFFF << LCDC_CSC_CFG9__OFF1_POS)
#define LCDC_CSC_CFG9__OFF1_SET(x)                         (((x) & 0xFFFFFF) << LCDC_CSC_CFG9__OFF1_POS)
#define LCDC_CSC_CFG9__OFF1_CLEAR                          (~LCDC_CSC_CFG9__OFF1_MASK)
#define LCDC_CSC_CFG9__OFF1_RESET                          0x0


/* Register LCDC_CSC_CFG10 */
#define LCDC_CSC_CFG10_OFFSET                              0x00008134UL
#define LCDC_CSC_CFG10_SIZE                                32
#define LCDC_CSC_CFG10__OFF2_POS                           0
#define LCDC_CSC_CFG10__OFF2_WIDTH                         24
#define LCDC_CSC_CFG10__OFF2_MASK                          (0xFFFFFF << LCDC_CSC_CFG10__OFF2_POS)
#define LCDC_CSC_CFG10__OFF2_SET(x)                        (((x) & 0xFFFFFF) << LCDC_CSC_CFG10__OFF2_POS)
#define LCDC_CSC_CFG10__OFF2_CLEAR                         (~LCDC_CSC_CFG10__OFF2_MASK)
#define LCDC_CSC_CFG10__OFF2_RESET                         0x0


/* Register LCDC_CSC_CFG11 */
#define LCDC_CSC_CFG11_OFFSET                              0x00008138UL
#define LCDC_CSC_CFG11_SIZE                                32
#define LCDC_CSC_CFG11__OFF3_POS                           0
#define LCDC_CSC_CFG11__OFF3_WIDTH                         24
#define LCDC_CSC_CFG11__OFF3_MASK                          (0xFFFFFF << LCDC_CSC_CFG11__OFF3_POS)
#define LCDC_CSC_CFG11__OFF3_SET(x)                        (((x) & 0xFFFFFF) << LCDC_CSC_CFG11__OFF3_POS)
#define LCDC_CSC_CFG11__OFF3_CLEAR                         (~LCDC_CSC_CFG11__OFF3_MASK)
#define LCDC_CSC_CFG11__OFF3_RESET                         0x0


/* Register LCDC_CSC_CFG12 */
#define LCDC_CSC_CFG12_OFFSET                              0x0000813CUL
#define LCDC_CSC_CFG12_SIZE                                32
#define LCDC_CSC_CFG12__CL1MIN_POS                         0
#define LCDC_CSC_CFG12__CL1MIN_WIDTH                       12
#define LCDC_CSC_CFG12__CL1MIN_MASK                        (0xFFF << LCDC_CSC_CFG12__CL1MIN_POS)
#define LCDC_CSC_CFG12__CL1MIN_SET(x)                      (((x) & 0xFFF) << LCDC_CSC_CFG12__CL1MIN_POS)
#define LCDC_CSC_CFG12__CL1MIN_CLEAR                       (~LCDC_CSC_CFG12__CL1MIN_MASK)
#define LCDC_CSC_CFG12__CL1MIN_RESET                       0x0

#define LCDC_CSC_CFG12__CL1MAX_POS                         12
#define LCDC_CSC_CFG12__CL1MAX_WIDTH                       12
#define LCDC_CSC_CFG12__CL1MAX_MASK                        (0xFFF << LCDC_CSC_CFG12__CL1MAX_POS)
#define LCDC_CSC_CFG12__CL1MAX_SET(x)                      (((x) & 0xFFF) << LCDC_CSC_CFG12__CL1MAX_POS)
#define LCDC_CSC_CFG12__CL1MAX_CLEAR                       (~LCDC_CSC_CFG12__CL1MAX_MASK)
#define LCDC_CSC_CFG12__CL1MAX_RESET                       0x3FF


/* Register LCDC_CSC_CFG13 */
#define LCDC_CSC_CFG13_OFFSET                              0x00008140UL
#define LCDC_CSC_CFG13_SIZE                                32
#define LCDC_CSC_CFG13__CL2MIN_POS                         0
#define LCDC_CSC_CFG13__CL2MIN_WIDTH                       12
#define LCDC_CSC_CFG13__CL2MIN_MASK                        (0xFFF << LCDC_CSC_CFG13__CL2MIN_POS)
#define LCDC_CSC_CFG13__CL2MIN_SET(x)                      (((x) & 0xFFF) << LCDC_CSC_CFG13__CL2MIN_POS)
#define LCDC_CSC_CFG13__CL2MIN_CLEAR                       (~LCDC_CSC_CFG13__CL2MIN_MASK)
#define LCDC_CSC_CFG13__CL2MIN_RESET                       0x0

#define LCDC_CSC_CFG13__CL2MAX_POS                         12
#define LCDC_CSC_CFG13__CL2MAX_WIDTH                       12
#define LCDC_CSC_CFG13__CL2MAX_MASK                        (0xFFF << LCDC_CSC_CFG13__CL2MAX_POS)
#define LCDC_CSC_CFG13__CL2MAX_SET(x)                      (((x) & 0xFFF) << LCDC_CSC_CFG13__CL2MAX_POS)
#define LCDC_CSC_CFG13__CL2MAX_CLEAR                       (~LCDC_CSC_CFG13__CL2MAX_MASK)
#define LCDC_CSC_CFG13__CL2MAX_RESET                       0x3FF


/* Register LCDC_CSC_CFG14 */
#define LCDC_CSC_CFG14_OFFSET                              0x00008144UL
#define LCDC_CSC_CFG14_SIZE                                32
#define LCDC_CSC_CFG14__CL3MIN_POS                         0
#define LCDC_CSC_CFG14__CL3MIN_WIDTH                       12
#define LCDC_CSC_CFG14__CL3MIN_MASK                        (0xFFF << LCDC_CSC_CFG14__CL3MIN_POS)
#define LCDC_CSC_CFG14__CL3MIN_SET(x)                      (((x) & 0xFFF) << LCDC_CSC_CFG14__CL3MIN_POS)
#define LCDC_CSC_CFG14__CL3MIN_CLEAR                       (~LCDC_CSC_CFG14__CL3MIN_MASK)
#define LCDC_CSC_CFG14__CL3MIN_RESET                       0x0

#define LCDC_CSC_CFG14__CL3MAX_POS                         12
#define LCDC_CSC_CFG14__CL3MAX_WIDTH                       12
#define LCDC_CSC_CFG14__CL3MAX_MASK                        (0xFFF << LCDC_CSC_CFG14__CL3MAX_POS)
#define LCDC_CSC_CFG14__CL3MAX_SET(x)                      (((x) & 0xFFF) << LCDC_CSC_CFG14__CL3MAX_POS)
#define LCDC_CSC_CFG14__CL3MAX_CLEAR                       (~LCDC_CSC_CFG14__CL3MAX_MASK)
#define LCDC_CSC_CFG14__CL3MAX_RESET                       0x3FF


/* Register LCDC_DUMMY1 */
#define LCDC_DUMMY1_OFFSET                                 0x00008148UL
#define LCDC_DUMMY1_SIZE                                   32
#define LCDC_DUMMY1__STS_POS                               0
#define LCDC_DUMMY1__STS_WIDTH                             32
#define LCDC_DUMMY1__STS_MASK                              (0xFFFFFFFF << LCDC_DUMMY1__STS_POS)
#define LCDC_DUMMY1__STS_SET(x)                            (((x) & 0xFFFFFFFF) << LCDC_DUMMY1__STS_POS)
#define LCDC_DUMMY1__STS_CLEAR                             (~LCDC_DUMMY1__STS_MASK)
#define LCDC_DUMMY1__STS_RESET                             0x0

/* ============================================================================
 * cfgReg block (legacy LCDC control/interrupt/timing-generator registers).
 * Copied from soc/SL2610/ca55/lcdc.h (LCDC_REG_INTR .. LCDC_REG_LCMDR).
 * ============================================================================
 */
#ifndef RA_LCDC_cfgReg
#define RA_LCDC_cfgReg       0x0000
#endif

#define LCDC_REG_INTR        (RA_LCDC_cfgReg + 0x0000)
#define LCDC_REG_INTSR       (RA_LCDC_cfgReg + 0x0004)
#define LCDC_REG_INTER       (RA_LCDC_cfgReg + 0x0008)
#define LCDC_REG_LCDCCR      (RA_LCDC_cfgReg + 0x0010)
#define LCDC_REG_INTMR       (RA_LCDC_cfgReg + 0x0020)
#define LCDC_REG_DISPCR      (RA_LCDC_cfgReg + 0x0024)
#define LCDC_REG_OSDMCR      (RA_LCDC_cfgReg + 0x0028)
#define LCDC_REG_INDXSR      (RA_LCDC_cfgReg + 0x0044)
#define LCDC_REG_INDYSR      (RA_LCDC_cfgReg + 0x0048)
#define LCDC_REG_DISPXSPOSR  (RA_LCDC_cfgReg + 0x0050)
#define LCDC_REG_DISPXEPOSR  (RA_LCDC_cfgReg + 0x0054)
#define LCDC_REG_DISPYSPOS1R (RA_LCDC_cfgReg + 0x0060)
#define LCDC_REG_DISPYEPOS1R (RA_LCDC_cfgReg + 0x0064)
#define LCDC_REG_DISPYSPOS2R (RA_LCDC_cfgReg + 0x0068)
#define LCDC_REG_DISPYEPOS2R (RA_LCDC_cfgReg + 0x006c)
#define LCDC_REG_DISPIDXR    (RA_LCDC_cfgReg + 0x0090)
#define LCDC_REG_MSBAHBA0R   (RA_LCDC_cfgReg + 0x00A0)
#define LCDC_REG_BACKCPR     (RA_LCDC_cfgReg + 0x0140)
#define LCDC_REG_RBCR        (RA_LCDC_cfgReg + 0x0150)
#define LCDC_REG_GBCR        (RA_LCDC_cfgReg + 0x0154)
#define LCDC_REG_BBCR        (RA_LCDC_cfgReg + 0x0158)
#define LCDC_REG_GC0R        (RA_LCDC_cfgReg + 0x0160)
#define LCDC_REG_GC1R        (RA_LCDC_cfgReg + 0x0164)
#define LCDC_REG_GC2R        (RA_LCDC_cfgReg + 0x0168)
#define LCDC_REG_GC3R        (RA_LCDC_cfgReg + 0x016c)
#define LCDC_REG_GC4R        (RA_LCDC_cfgReg + 0x0170)
#define LCDC_REG_GC5R        (RA_LCDC_cfgReg + 0x0174)
#define LCDC_REG_GC6R        (RA_LCDC_cfgReg + 0x0178)
#define LCDC_REG_GC7R        (RA_LCDC_cfgReg + 0x017c)
#define LCDC_REG_GC8R        (RA_LCDC_cfgReg + 0x0180)
#define LCDC_REG_GC9R        (RA_LCDC_cfgReg + 0x0184)
#define LCDC_REG_GC10R       (RA_LCDC_cfgReg + 0x0188)
#define LCDC_REG_GC11R       (RA_LCDC_cfgReg + 0x018c)
#define LCDC_REG_GC12R       (RA_LCDC_cfgReg + 0x0190)
#define LCDC_REG_GC13R       (RA_LCDC_cfgReg + 0x0194)
#define LCDC_REG_GC14R       (RA_LCDC_cfgReg + 0x0198)
#define LCDC_REG_GC15R       (RA_LCDC_cfgReg + 0x019c)
#define LCDC_REG_GC16R       (RA_LCDC_cfgReg + 0x01a0)
#define LCDC_REG_GCER        (RA_LCDC_cfgReg + 0x01a4)
#define LCDC_REG_YCLPCR      (RA_LCDC_cfgReg + 0x0200)
#define LCDC_REG_CCLPCR      (RA_LCDC_cfgReg + 0x0204)
#define LCDC_REG_CLPER       (RA_LCDC_cfgReg + 0x0208)
#define LCDC_REG_DISPIR      (RA_LCDC_cfgReg + 0x0240)
#define LCDC_REG_PANCSR      (RA_LCDC_cfgReg + 0x0250)
#define LCDC_REG_VSTR        (RA_LCDC_cfgReg + 0x0270)
#define LCDC_REG_VFTR        (RA_LCDC_cfgReg + 0x0274)
#define LCDC_REG_VATR        (RA_LCDC_cfgReg + 0x0278)
#define LCDC_REG_VETR        (RA_LCDC_cfgReg + 0x027C)
#define LCDC_REG_HSTR        (RA_LCDC_cfgReg + 0x0280)
#define LCDC_REG_HFTR        (RA_LCDC_cfgReg + 0x0284)
#define LCDC_REG_HADSTR      (RA_LCDC_cfgReg + 0x0288)
#define LCDC_REG_HAPWR       (RA_LCDC_cfgReg + 0x028c)
#define LCDC_REG_HETR        (RA_LCDC_cfgReg + 0x0290)
#define LCDC_REG_CTLTR0      (RA_LCDC_cfgReg + 0x02a8)
#define LCDC_REG_CMDFSR      (RA_LCDC_cfgReg + 0x02c0)
#define LCDC_REG_CMDAR       (RA_LCDC_cfgReg + 0x02c4)
#define LCDC_REG_TXDR        (RA_LCDC_cfgReg + 0x02c8)
#define LCDC_REG_RXDR        (RA_LCDC_cfgReg + 0x02cc)
#define LCDC_REG_GP0A_H_HI   (RA_LCDC_cfgReg + 0x0310)
#define LCDC_REG_GP0A_V_ST   (RA_LCDC_cfgReg + 0x0314)
#define LCDC_REG_GP0A_H_LO   (RA_LCDC_cfgReg + 0x0318)
#define LCDC_REG_GP0A_V_END  (RA_LCDC_cfgReg + 0x031c)
#define LCDC_REG_GP0ACNTR    (RA_LCDC_cfgReg + 0x0320)
#define LCDC_REG_GP0B_H_HI   (RA_LCDC_cfgReg + 0x0330)
#define LCDC_REG_GP0B_V_ST   (RA_LCDC_cfgReg + 0x0334)
#define LCDC_REG_GP0B_H_LO   (RA_LCDC_cfgReg + 0x0338)
#define LCDC_REG_GP0B_V_END  (RA_LCDC_cfgReg + 0x033c)
#define LCDC_REG_GP0BCNTR    (RA_LCDC_cfgReg + 0x0340)
#define LCDC_REG_GP1A_H_HI   (RA_LCDC_cfgReg + 0x0350)
#define LCDC_REG_GP1A_V_ST   (RA_LCDC_cfgReg + 0x0354)
#define LCDC_REG_GP1A_H_LO   (RA_LCDC_cfgReg + 0x0358)
#define LCDC_REG_GP1A_V_END  (RA_LCDC_cfgReg + 0x035c)
#define LCDC_REG_GP1ACNTR    (RA_LCDC_cfgReg + 0x0360)
#define LCDC_REG_GP1B_H_HI   (RA_LCDC_cfgReg + 0x0370)
#define LCDC_REG_GP1B_V_ST   (RA_LCDC_cfgReg + 0x0374)
#define LCDC_REG_GP1B_H_LO   (RA_LCDC_cfgReg + 0x0378)
#define LCDC_REG_GP1B_V_END  (RA_LCDC_cfgReg + 0x037c)
#define LCDC_REG_GP1BCNTR    (RA_LCDC_cfgReg + 0x0380)
#define LCDC_REG_GP2_H_HI    (RA_LCDC_cfgReg + 0x0390)
#define LCDC_REG_GP2_V_ST    (RA_LCDC_cfgReg + 0x0394)
#define LCDC_REG_GP2_H_LO    (RA_LCDC_cfgReg + 0x0398)
#define LCDC_REG_GP2_V_END   (RA_LCDC_cfgReg + 0x039c)
#define LCDC_REG_GP2_H_EX    (RA_LCDC_cfgReg + 0x03a0)
#define LCDC_REG_GP2_V_EX    (RA_LCDC_cfgReg + 0x03a4)
#define LCDC_REG_GP2CNTR     (RA_LCDC_cfgReg + 0x03a8)
#define LCDC_REG_GP3_H_HI    (RA_LCDC_cfgReg + 0x03b0)
#define LCDC_REG_GP3_V_ST    (RA_LCDC_cfgReg + 0x03b4)
#define LCDC_REG_GP3_H_LO    (RA_LCDC_cfgReg + 0x03b8)
#define LCDC_REG_GP3_V_END   (RA_LCDC_cfgReg + 0x03bc)
#define LCDC_REG_GP3_H_EX    (RA_LCDC_cfgReg + 0x03c0)
#define LCDC_REG_GP3_V_EX    (RA_LCDC_cfgReg + 0x03c4)
#define LCDC_REG_GP3CNTR     (RA_LCDC_cfgReg + 0x03c8)
#define LCDC_REG_GP4_H_HI    (RA_LCDC_cfgReg + 0x03d0)
#define LCDC_REG_GP4_V_ST    (RA_LCDC_cfgReg + 0x03d4)
#define LCDC_REG_GP4_H_LO    (RA_LCDC_cfgReg + 0x03d8)
#define LCDC_REG_GP4_V_END   (RA_LCDC_cfgReg + 0x03dc)
#define LCDC_REG_GP4CNTR     (RA_LCDC_cfgReg + 0x03e0)
#define LCDC_REG_GP5_H_HI    (RA_LCDC_cfgReg + 0x03f0)
#define LCDC_REG_GP5_V_ST    (RA_LCDC_cfgReg + 0x03f4)
#define LCDC_REG_GP5_H_LO    (RA_LCDC_cfgReg + 0x03f8)
#define LCDC_REG_GP5_V_END   (RA_LCDC_cfgReg + 0x03fc)
#define LCDC_REG_GP5CNTR     (RA_LCDC_cfgReg + 0x0400)
#define LCDC_REG_GP6_H_HI    (RA_LCDC_cfgReg + 0x0410)
#define LCDC_REG_GP6_V_ST    (RA_LCDC_cfgReg + 0x0414)
#define LCDC_REG_GP6_H_LO    (RA_LCDC_cfgReg + 0x0418)
#define LCDC_REG_GP6_V_END   (RA_LCDC_cfgReg + 0x041c)
#define LCDC_REG_GP6CNTR     (RA_LCDC_cfgReg + 0x0420)
#define LCDC_REG_GP7_H_HI    (RA_LCDC_cfgReg + 0x0430)
#define LCDC_REG_GP7_V_ST    (RA_LCDC_cfgReg + 0x0434)
#define LCDC_REG_GP7_H_LO    (RA_LCDC_cfgReg + 0x0438)
#define LCDC_REG_GP7_V_END   (RA_LCDC_cfgReg + 0x043c)
#define LCDC_REG_GP7CNTR     (RA_LCDC_cfgReg + 0x0440)
#define LCDC_REG_GP8A_H_HI   (RA_LCDC_cfgReg + 0x0450)
#define LCDC_REG_GP8A_V_ST   (RA_LCDC_cfgReg + 0x0454)
#define LCDC_REG_GP8A_H_LO   (RA_LCDC_cfgReg + 0x0458)
#define LCDC_REG_GP8A_V_END  (RA_LCDC_cfgReg + 0x045c)
#define LCDC_REG_GP8ACNTR    (RA_LCDC_cfgReg + 0x0460)
#define LCDC_REG_GP8B_H_HI   (RA_LCDC_cfgReg + 0x0470)
#define LCDC_REG_GP8B_V_ST   (RA_LCDC_cfgReg + 0x0474)
#define LCDC_REG_GP8B_H_LO   (RA_LCDC_cfgReg + 0x0478)
#define LCDC_REG_GP8B_V_END  (RA_LCDC_cfgReg + 0x047c)
#define LCDC_REG_GP8BCNTR    (RA_LCDC_cfgReg + 0x0480)
#define LCDC_REG_GP_HMAXR    (RA_LCDC_cfgReg + 0x0490)
#define LCDC_REG_GP_VMAXR    (RA_LCDC_cfgReg + 0x0494)
#define LCDC_REG_GPSELR      (RA_LCDC_cfgReg + 0x04a0)
#define LCDC_REG_PARUP       (RA_LCDC_cfgReg + 0x04d0)
#define LCDC_REG_CDISPUPR    (RA_LCDC_cfgReg + 0x04d4)
#define LCDC_REG_ISTAR0      (RA_LCDC_cfgReg + 0x04f0)
#define LCDC_REG_ISTAR1      (RA_LCDC_cfgReg + 0x04f4)
#define LCDC_REG_ISTAR2      (RA_LCDC_cfgReg + 0x04f8)
#define LCDC_REG_ISTAR3      (RA_LCDC_cfgReg + 0x04fc)
#define LCDC_REG_ISTAR4      (RA_LCDC_cfgReg + 0x0500)
#define LCDC_REG_CMDFIFOR0   (RA_LCDC_cfgReg + 0x0528)
#define LCDC_REG_CMDFIFOR1   (RA_LCDC_cfgReg + 0x052c)
#define LCDC_REG_CMDFIFOR2   (RA_LCDC_cfgReg + 0x0530)
#define LCDC_REG_CMDFIFOR3   (RA_LCDC_cfgReg + 0x0534)
#define LCDC_REG_CMDFIFOR4   (RA_LCDC_cfgReg + 0x0538)
#define LCDC_REG_CMDFIFOR5   (RA_LCDC_cfgReg + 0x053c)
#define LCDC_REG_CMDFIFOR6   (RA_LCDC_cfgReg + 0x0540)
#define LCDC_REG_CMDFIFOR7   (RA_LCDC_cfgReg + 0x0544)
#define LCDC_REG_CMDFIFOR8   (RA_LCDC_cfgReg + 0x0548)
#define LCDC_REG_CMDFIFOR9   (RA_LCDC_cfgReg + 0x054c)
#define LCDC_REG_CMDFIFOR10  (RA_LCDC_cfgReg + 0x0550)
#define LCDC_REG_CMDFIFOR11  (RA_LCDC_cfgReg + 0x0554)
#define LCDC_REG_RSCMDR      (RA_LCDC_cfgReg + 0x0558)
#define LCDC_REG_RWCMDR      (RA_LCDC_cfgReg + 0x055c)
#define LCDC_REG_LCMDR       (RA_LCDC_cfgReg + 0x0560)

#ifdef __cplusplus
  }
#endif
#pragma  pack()
#endif
