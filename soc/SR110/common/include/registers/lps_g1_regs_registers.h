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

#ifndef _LPS_G1_REGS_REGISTERS_H_
#define _LPS_G1_REGS_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define LPS_G1_REGS_S_BASE_ADDRESS                                                  MEMMAP_LPS_G1_REGS_BASE_ADDRESS
#define LPS_G1_REGS_S_END_ADDRESS                                                   MEMMAP_LPS_G1_REGS_END_ADDRESS

#define LPS_G1_REGS_NS_BASE_ADDRESS                                                 MEMMAP_LPS_G1_REGS_NS_BASE_ADDRESS
#define LPS_G1_REGS_NS_END_ADDRESS                                                  MEMMAP_LPS_G1_REGS_NS_END_ADDRESS

#define LPS_G1_REGS_BASE_ADDRESS                                                    LPS_G1_REGS_S_BASE_ADDRESS
#define LPS_G1_REGS_END_ADDRESS                                                     LPS_G1_REGS_S_END_ADDRESS


/* Register GEAR1_CLK_ENABLE*/
#define LPS_GEAR1_CLK_ENABLE_OFFSET                                                 0x0
#define LPS_GEAR1_CLK_ENABLE_SIZE                                                   32
#define LPS_GEAR1_CLK_ENABLE_RESET                                                  0x300097

/* Fields for register GEAR1_CLK_ENABLE */

/* Field LP_BASE_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LP_BASE_CLK_EN_POS                                    0
#define LPS_GEAR1_CLK_ENABLE__LP_BASE_CLK_EN_WIDTH                                  1
#define LPS_GEAR1_CLK_ENABLE__LP_BASE_CLK_EN_MASK                                   (0x1 << LPS_GEAR1_CLK_ENABLE__LP_BASE_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LP_BASE_CLK_EN_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LP_BASE_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LP_BASE_CLK_EN_CLEAR                                  (~LPS_GEAR1_CLK_ENABLE__LP_BASE_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LP_BASE_CLK_EN_RESET                                  0x1

/* Field GEAR2_BASE_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__GEAR2_BASE_CLK_EN_POS                                 1
#define LPS_GEAR1_CLK_ENABLE__GEAR2_BASE_CLK_EN_WIDTH                               1
#define LPS_GEAR1_CLK_ENABLE__GEAR2_BASE_CLK_EN_MASK                                (0x1 << LPS_GEAR1_CLK_ENABLE__GEAR2_BASE_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__GEAR2_BASE_CLK_EN_SET(x)                              (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__GEAR2_BASE_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__GEAR2_BASE_CLK_EN_CLEAR                               (~LPS_GEAR1_CLK_ENABLE__GEAR2_BASE_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__GEAR2_BASE_CLK_EN_RESET                               0x1

/* Field LPS_MEM_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_MEM_CLK_EN_POS                                    2
#define LPS_GEAR1_CLK_ENABLE__LPS_MEM_CLK_EN_WIDTH                                  1
#define LPS_GEAR1_CLK_ENABLE__LPS_MEM_CLK_EN_MASK                                   (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_MEM_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_MEM_CLK_EN_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_MEM_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_MEM_CLK_EN_CLEAR                                  (~LPS_GEAR1_CLK_ENABLE__LPS_MEM_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_MEM_CLK_EN_RESET                                  0x1

/* Field LPS_IMG_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_IMG_CLK_EN_POS                                    3
#define LPS_GEAR1_CLK_ENABLE__LPS_IMG_CLK_EN_WIDTH                                  1
#define LPS_GEAR1_CLK_ENABLE__LPS_IMG_CLK_EN_MASK                                   (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_IMG_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_IMG_CLK_EN_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_IMG_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_IMG_CLK_EN_CLEAR                                  (~LPS_GEAR1_CLK_ENABLE__LPS_IMG_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_IMG_CLK_EN_RESET                                  0x0

/* Field LPS_CORE_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_CORE_CLK_EN_POS                                   4
#define LPS_GEAR1_CLK_ENABLE__LPS_CORE_CLK_EN_WIDTH                                 1
#define LPS_GEAR1_CLK_ENABLE__LPS_CORE_CLK_EN_MASK                                  (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_CORE_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_CORE_CLK_EN_SET(x)                                (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_CORE_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_CORE_CLK_EN_CLEAR                                 (~LPS_GEAR1_CLK_ENABLE__LPS_CORE_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_CORE_CLK_EN_RESET                                 0x1

/* Field LPS_JPEG_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_JPEG_CLK_EN_POS                                   5
#define LPS_GEAR1_CLK_ENABLE__LPS_JPEG_CLK_EN_WIDTH                                 1
#define LPS_GEAR1_CLK_ENABLE__LPS_JPEG_CLK_EN_MASK                                  (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_JPEG_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_JPEG_CLK_EN_SET(x)                                (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_JPEG_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_JPEG_CLK_EN_CLEAR                                 (~LPS_GEAR1_CLK_ENABLE__LPS_JPEG_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_JPEG_CLK_EN_RESET                                 0x0

/* Field LPS_CSI_AHB_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_CSI_AHB_CLK_EN_POS                                6
#define LPS_GEAR1_CLK_ENABLE__LPS_CSI_AHB_CLK_EN_WIDTH                              1
#define LPS_GEAR1_CLK_ENABLE__LPS_CSI_AHB_CLK_EN_MASK                               (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_CSI_AHB_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_CSI_AHB_CLK_EN_SET(x)                             (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_CSI_AHB_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_CSI_AHB_CLK_EN_CLEAR                              (~LPS_GEAR1_CLK_ENABLE__LPS_CSI_AHB_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_CSI_AHB_CLK_EN_RESET                              0x0

/* Field LPS_REG_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_REG_CLK_EN_POS                                    7
#define LPS_GEAR1_CLK_ENABLE__LPS_REG_CLK_EN_WIDTH                                  1
#define LPS_GEAR1_CLK_ENABLE__LPS_REG_CLK_EN_MASK                                   (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_REG_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_REG_CLK_EN_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_REG_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_REG_CLK_EN_CLEAR                                  (~LPS_GEAR1_CLK_ENABLE__LPS_REG_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_REG_CLK_EN_RESET                                  0x1

/* Field LPS_IMGSENSE_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_IMGSENSE_CLK_EN_POS                               8
#define LPS_GEAR1_CLK_ENABLE__LPS_IMGSENSE_CLK_EN_WIDTH                             1
#define LPS_GEAR1_CLK_ENABLE__LPS_IMGSENSE_CLK_EN_MASK                              (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_IMGSENSE_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_IMGSENSE_CLK_EN_SET(x)                            (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_IMGSENSE_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_IMGSENSE_CLK_EN_CLEAR                             (~LPS_GEAR1_CLK_ENABLE__LPS_IMGSENSE_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_IMGSENSE_CLK_EN_RESET                             0x0

/* Field LPS_AUDSENSE_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_AUDSENSE_CLK_EN_POS                               9
#define LPS_GEAR1_CLK_ENABLE__LPS_AUDSENSE_CLK_EN_WIDTH                             1
#define LPS_GEAR1_CLK_ENABLE__LPS_AUDSENSE_CLK_EN_MASK                              (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_AUDSENSE_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_AUDSENSE_CLK_EN_SET(x)                            (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_AUDSENSE_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_AUDSENSE_CLK_EN_CLEAR                             (~LPS_GEAR1_CLK_ENABLE__LPS_AUDSENSE_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_AUDSENSE_CLK_EN_RESET                             0x0

/* Field LPS_IMGIFC_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_IMGIFC_CLK_EN_POS                                 10
#define LPS_GEAR1_CLK_ENABLE__LPS_IMGIFC_CLK_EN_WIDTH                               1
#define LPS_GEAR1_CLK_ENABLE__LPS_IMGIFC_CLK_EN_MASK                                (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_IMGIFC_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_IMGIFC_CLK_EN_SET(x)                              (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_IMGIFC_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_IMGIFC_CLK_EN_CLEAR                               (~LPS_GEAR1_CLK_ENABLE__LPS_IMGIFC_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_IMGIFC_CLK_EN_RESET                               0x0

/* Field LPS_JPEG_WRAP_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_JPEG_WRAP_CLK_EN_POS                              11
#define LPS_GEAR1_CLK_ENABLE__LPS_JPEG_WRAP_CLK_EN_WIDTH                            1
#define LPS_GEAR1_CLK_ENABLE__LPS_JPEG_WRAP_CLK_EN_MASK                             (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_JPEG_WRAP_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_JPEG_WRAP_CLK_EN_SET(x)                           (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_JPEG_WRAP_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_JPEG_WRAP_CLK_EN_CLEAR                            (~LPS_GEAR1_CLK_ENABLE__LPS_JPEG_WRAP_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_JPEG_WRAP_CLK_EN_RESET                            0x0

/* Field LPS_STS_MEM_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_STS_MEM_CLK_EN_POS                                12
#define LPS_GEAR1_CLK_ENABLE__LPS_STS_MEM_CLK_EN_WIDTH                              1
#define LPS_GEAR1_CLK_ENABLE__LPS_STS_MEM_CLK_EN_MASK                               (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_STS_MEM_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_STS_MEM_CLK_EN_SET(x)                             (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_STS_MEM_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_STS_MEM_CLK_EN_CLEAR                              (~LPS_GEAR1_CLK_ENABLE__LPS_STS_MEM_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_STS_MEM_CLK_EN_RESET                              0x0

/* Field LPS_DDF0_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF0_CLK_EN_POS                                   13
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF0_CLK_EN_WIDTH                                 1
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF0_CLK_EN_MASK                                  (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_DDF0_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF0_CLK_EN_SET(x)                                (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_DDF0_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF0_CLK_EN_CLEAR                                 (~LPS_GEAR1_CLK_ENABLE__LPS_DDF0_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF0_CLK_EN_RESET                                 0x0

/* Field LPS_DDF1_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF1_CLK_EN_POS                                   14
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF1_CLK_EN_WIDTH                                 1
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF1_CLK_EN_MASK                                  (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_DDF1_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF1_CLK_EN_SET(x)                                (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_DDF1_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF1_CLK_EN_CLEAR                                 (~LPS_GEAR1_CLK_ENABLE__LPS_DDF1_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF1_CLK_EN_RESET                                 0x0

/* Field LPS_DDF2_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF2_CLK_EN_POS                                   15
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF2_CLK_EN_WIDTH                                 1
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF2_CLK_EN_MASK                                  (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_DDF2_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF2_CLK_EN_SET(x)                                (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_DDF2_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF2_CLK_EN_CLEAR                                 (~LPS_GEAR1_CLK_ENABLE__LPS_DDF2_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF2_CLK_EN_RESET                                 0x0

/* Field LPS_DDF3_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF3_CLK_EN_POS                                   16
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF3_CLK_EN_WIDTH                                 1
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF3_CLK_EN_MASK                                  (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_DDF3_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF3_CLK_EN_SET(x)                                (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_DDF3_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF3_CLK_EN_CLEAR                                 (~LPS_GEAR1_CLK_ENABLE__LPS_DDF3_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_DDF3_CLK_EN_RESET                                 0x0

/* Field LPS_HW_VAD_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_HW_VAD_CLK_EN_POS                                 17
#define LPS_GEAR1_CLK_ENABLE__LPS_HW_VAD_CLK_EN_WIDTH                               1
#define LPS_GEAR1_CLK_ENABLE__LPS_HW_VAD_CLK_EN_MASK                                (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_HW_VAD_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_HW_VAD_CLK_EN_SET(x)                              (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_HW_VAD_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_HW_VAD_CLK_EN_CLEAR                               (~LPS_GEAR1_CLK_ENABLE__LPS_HW_VAD_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_HW_VAD_CLK_EN_RESET                               0x0

/* Field LPS_IPI_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_IPI_CLK_EN_POS                                    18
#define LPS_GEAR1_CLK_ENABLE__LPS_IPI_CLK_EN_WIDTH                                  1
#define LPS_GEAR1_CLK_ENABLE__LPS_IPI_CLK_EN_MASK                                   (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_IPI_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_IPI_CLK_EN_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_IPI_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_IPI_CLK_EN_CLEAR                                  (~LPS_GEAR1_CLK_ENABLE__LPS_IPI_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_IPI_CLK_EN_RESET                                  0x0

/* Field CFG_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__CFG_CLK_EN_POS                                        19
#define LPS_GEAR1_CLK_ENABLE__CFG_CLK_EN_WIDTH                                      1
#define LPS_GEAR1_CLK_ENABLE__CFG_CLK_EN_MASK                                       (0x1 << LPS_GEAR1_CLK_ENABLE__CFG_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__CFG_CLK_EN_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__CFG_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__CFG_CLK_EN_CLEAR                                      (~LPS_GEAR1_CLK_ENABLE__CFG_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__CFG_CLK_EN_RESET                                      0x0

/* Field GEAR3_BASE_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__GEAR3_BASE_CLK_EN_POS                                 20
#define LPS_GEAR1_CLK_ENABLE__GEAR3_BASE_CLK_EN_WIDTH                               1
#define LPS_GEAR1_CLK_ENABLE__GEAR3_BASE_CLK_EN_MASK                                (0x1 << LPS_GEAR1_CLK_ENABLE__GEAR3_BASE_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__GEAR3_BASE_CLK_EN_SET(x)                              (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__GEAR3_BASE_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__GEAR3_BASE_CLK_EN_CLEAR                               (~LPS_GEAR1_CLK_ENABLE__GEAR3_BASE_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__GEAR3_BASE_CLK_EN_RESET                               0x1

/* Field GEAR3_AUX_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__GEAR3_AUX_CLK_EN_POS                                  21
#define LPS_GEAR1_CLK_ENABLE__GEAR3_AUX_CLK_EN_WIDTH                                1
#define LPS_GEAR1_CLK_ENABLE__GEAR3_AUX_CLK_EN_MASK                                 (0x1 << LPS_GEAR1_CLK_ENABLE__GEAR3_AUX_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__GEAR3_AUX_CLK_EN_SET(x)                               (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__GEAR3_AUX_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__GEAR3_AUX_CLK_EN_CLEAR                                (~LPS_GEAR1_CLK_ENABLE__GEAR3_AUX_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__GEAR3_AUX_CLK_EN_RESET                                0x1

/* Field LPS_RES_CLK_EN definitions */
#define LPS_GEAR1_CLK_ENABLE__LPS_RES_CLK_EN_POS                                    22
#define LPS_GEAR1_CLK_ENABLE__LPS_RES_CLK_EN_WIDTH                                  1
#define LPS_GEAR1_CLK_ENABLE__LPS_RES_CLK_EN_MASK                                   (0x1 << LPS_GEAR1_CLK_ENABLE__LPS_RES_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_RES_CLK_EN_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_CLK_ENABLE__LPS_RES_CLK_EN_POS)
#define LPS_GEAR1_CLK_ENABLE__LPS_RES_CLK_EN_CLEAR                                  (~LPS_GEAR1_CLK_ENABLE__LPS_RES_CLK_EN_MASK)
#define LPS_GEAR1_CLK_ENABLE__LPS_RES_CLK_EN_RESET                                  0x0


/* Register GEAR1_REF_PLL*/
#define LPS_GEAR1_REF_PLL_OFFSET                                                    0x4
#define LPS_GEAR1_REF_PLL_SIZE                                                      32
#define LPS_GEAR1_REF_PLL_RESET                                                     0x4e

/* Fields for register GEAR1_REF_PLL */

/* Field REF_PLL0_CLK_SEL0 definitions */
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL0_POS                                    0
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL0_WIDTH                                  1
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL0_MASK                                   (0x1 << LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL0_POS)
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL0_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL0_POS)
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL0_CLEAR                                  (~LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL0_MASK)
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL0_RESET                                  0x0

/* Field REF_PLL0_CLK_SEL1 definitions */
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL1_POS                                    1
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL1_WIDTH                                  1
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL1_MASK                                   (0x1 << LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL1_POS)
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL1_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL1_POS)
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL1_CLEAR                                  (~LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL1_MASK)
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_SEL1_RESET                                  0x1

/* Field REF_PLL0_CLK_EN definitions */
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_EN_POS                                      2
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_EN_WIDTH                                    1
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_EN_MASK                                     (0x1 << LPS_GEAR1_REF_PLL__REF_PLL0_CLK_EN_POS)
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_EN_SET(x)                                   (((x) & 0x1 ) << LPS_GEAR1_REF_PLL__REF_PLL0_CLK_EN_POS)
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_EN_CLEAR                                    (~LPS_GEAR1_REF_PLL__REF_PLL0_CLK_EN_MASK)
#define LPS_GEAR1_REF_PLL__REF_PLL0_CLK_EN_RESET                                    0x1

/* Field GEAR3_CLK_SEL definitions */
#define LPS_GEAR1_REF_PLL__GEAR3_CLK_SEL_POS                                        3
#define LPS_GEAR1_REF_PLL__GEAR3_CLK_SEL_WIDTH                                      1
#define LPS_GEAR1_REF_PLL__GEAR3_CLK_SEL_MASK                                       (0x1 << LPS_GEAR1_REF_PLL__GEAR3_CLK_SEL_POS)
#define LPS_GEAR1_REF_PLL__GEAR3_CLK_SEL_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_REF_PLL__GEAR3_CLK_SEL_POS)
#define LPS_GEAR1_REF_PLL__GEAR3_CLK_SEL_CLEAR                                      (~LPS_GEAR1_REF_PLL__GEAR3_CLK_SEL_MASK)
#define LPS_GEAR1_REF_PLL__GEAR3_CLK_SEL_RESET                                      0x1

/* Field LPS_IPI_CLK_SEL definitions */
#define LPS_GEAR1_REF_PLL__LPS_IPI_CLK_SEL_POS                                      4
#define LPS_GEAR1_REF_PLL__LPS_IPI_CLK_SEL_WIDTH                                    1
#define LPS_GEAR1_REF_PLL__LPS_IPI_CLK_SEL_MASK                                     (0x1 << LPS_GEAR1_REF_PLL__LPS_IPI_CLK_SEL_POS)
#define LPS_GEAR1_REF_PLL__LPS_IPI_CLK_SEL_SET(x)                                   (((x) & 0x1 ) << LPS_GEAR1_REF_PLL__LPS_IPI_CLK_SEL_POS)
#define LPS_GEAR1_REF_PLL__LPS_IPI_CLK_SEL_CLEAR                                    (~LPS_GEAR1_REF_PLL__LPS_IPI_CLK_SEL_MASK)
#define LPS_GEAR1_REF_PLL__LPS_IPI_CLK_SEL_RESET                                    0x0

/* Field REF_PLL1_CLK_SEL0 definitions */
#define LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL0_POS                                    5
#define LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL0_WIDTH                                  1
#define LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL0_MASK                                   (0x1 << LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL0_POS)
#define LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL0_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL0_POS)
#define LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL0_CLEAR                                  (~LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL0_MASK)
#define LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL0_RESET                                  0x0

/* Field REF_PLL1_CLK_SEL1 definitions */
#define LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL1_POS                                    6
#define LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL1_WIDTH                                  1
#define LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL1_MASK                                   (0x1 << LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL1_POS)
#define LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL1_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL1_POS)
#define LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL1_CLEAR                                  (~LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL1_MASK)
#define LPS_GEAR1_REF_PLL__REF_PLL1_CLK_SEL1_RESET                                  0x1


/* Register GEAR1_UPDATE*/
#define LPS_GEAR1_UPDATE_OFFSET                                                     0x8
#define LPS_GEAR1_UPDATE_SIZE                                                       32
#define LPS_GEAR1_UPDATE_RESET                                                      0x0

/* Fields for register GEAR1_UPDATE */

/* Field ALL_CLK_CFG definitions */
#define LPS_GEAR1_UPDATE__ALL_CLK_CFG_POS                                           0
#define LPS_GEAR1_UPDATE__ALL_CLK_CFG_WIDTH                                         1
#define LPS_GEAR1_UPDATE__ALL_CLK_CFG_MASK                                          (0x1 << LPS_GEAR1_UPDATE__ALL_CLK_CFG_POS)
#define LPS_GEAR1_UPDATE__ALL_CLK_CFG_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_UPDATE__ALL_CLK_CFG_POS)
#define LPS_GEAR1_UPDATE__ALL_CLK_CFG_CLEAR                                         (~LPS_GEAR1_UPDATE__ALL_CLK_CFG_MASK)
#define LPS_GEAR1_UPDATE__ALL_CLK_CFG_RESET                                         0x0


/* Register GEAR1_PLL_STATUS*/
#define LPS_GEAR1_PLL_STATUS_OFFSET                                                 0xC
#define LPS_GEAR1_PLL_STATUS_SIZE                                                   32
#define LPS_GEAR1_PLL_STATUS_RESET                                                  0x0

/* Fields for register GEAR1_PLL_STATUS */

/* Field PLL_GEN_LOCK definitions */
#define LPS_GEAR1_PLL_STATUS__PLL_GEN_LOCK_POS                                      0
#define LPS_GEAR1_PLL_STATUS__PLL_GEN_LOCK_WIDTH                                    1
#define LPS_GEAR1_PLL_STATUS__PLL_GEN_LOCK_MASK                                     (0x1 << LPS_GEAR1_PLL_STATUS__PLL_GEN_LOCK_POS)
#define LPS_GEAR1_PLL_STATUS__PLL_GEN_LOCK_SET(x)                                   (((x) & 0x1 ) << LPS_GEAR1_PLL_STATUS__PLL_GEN_LOCK_POS)
#define LPS_GEAR1_PLL_STATUS__PLL_GEN_LOCK_CLEAR                                    (~LPS_GEAR1_PLL_STATUS__PLL_GEN_LOCK_MASK)
#define LPS_GEAR1_PLL_STATUS__PLL_GEN_LOCK_RESET                                    0x0

/* Field PLL0_LOCK definitions */
#define LPS_GEAR1_PLL_STATUS__PLL0_LOCK_POS                                         1
#define LPS_GEAR1_PLL_STATUS__PLL0_LOCK_WIDTH                                       1
#define LPS_GEAR1_PLL_STATUS__PLL0_LOCK_MASK                                        (0x1 << LPS_GEAR1_PLL_STATUS__PLL0_LOCK_POS)
#define LPS_GEAR1_PLL_STATUS__PLL0_LOCK_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_PLL_STATUS__PLL0_LOCK_POS)
#define LPS_GEAR1_PLL_STATUS__PLL0_LOCK_CLEAR                                       (~LPS_GEAR1_PLL_STATUS__PLL0_LOCK_MASK)
#define LPS_GEAR1_PLL_STATUS__PLL0_LOCK_RESET                                       0x0

/* Field PLL1_LOCK definitions */
#define LPS_GEAR1_PLL_STATUS__PLL1_LOCK_POS                                         2
#define LPS_GEAR1_PLL_STATUS__PLL1_LOCK_WIDTH                                       1
#define LPS_GEAR1_PLL_STATUS__PLL1_LOCK_MASK                                        (0x1 << LPS_GEAR1_PLL_STATUS__PLL1_LOCK_POS)
#define LPS_GEAR1_PLL_STATUS__PLL1_LOCK_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_PLL_STATUS__PLL1_LOCK_POS)
#define LPS_GEAR1_PLL_STATUS__PLL1_LOCK_CLEAR                                       (~LPS_GEAR1_PLL_STATUS__PLL1_LOCK_MASK)
#define LPS_GEAR1_PLL_STATUS__PLL1_LOCK_RESET                                       0x0


/* Register GEAR1_G2_DIV_CTRL*/
#define LPS_GEAR1_G2_DIV_CTRL_OFFSET                                                0x10
#define LPS_GEAR1_G2_DIV_CTRL_SIZE                                                  32
#define LPS_GEAR1_G2_DIV_CTRL_RESET                                                 0x11

/* Fields for register GEAR1_G2_DIV_CTRL */

/* Field EN definitions */
#define LPS_GEAR1_G2_DIV_CTRL__EN_POS                                               0
#define LPS_GEAR1_G2_DIV_CTRL__EN_WIDTH                                             1
#define LPS_GEAR1_G2_DIV_CTRL__EN_MASK                                              (0x1 << LPS_GEAR1_G2_DIV_CTRL__EN_POS)
#define LPS_GEAR1_G2_DIV_CTRL__EN_SET(x)                                            (((x) & 0x1 ) << LPS_GEAR1_G2_DIV_CTRL__EN_POS)
#define LPS_GEAR1_G2_DIV_CTRL__EN_CLEAR                                             (~LPS_GEAR1_G2_DIV_CTRL__EN_MASK)
#define LPS_GEAR1_G2_DIV_CTRL__EN_RESET                                             0x1

/* Field PLL_SWITCH definitions */
#define LPS_GEAR1_G2_DIV_CTRL__PLL_SWITCH_POS                                       1
#define LPS_GEAR1_G2_DIV_CTRL__PLL_SWITCH_WIDTH                                     1
#define LPS_GEAR1_G2_DIV_CTRL__PLL_SWITCH_MASK                                      (0x1 << LPS_GEAR1_G2_DIV_CTRL__PLL_SWITCH_POS)
#define LPS_GEAR1_G2_DIV_CTRL__PLL_SWITCH_SET(x)                                    (((x) & 0x1 ) << LPS_GEAR1_G2_DIV_CTRL__PLL_SWITCH_POS)
#define LPS_GEAR1_G2_DIV_CTRL__PLL_SWITCH_CLEAR                                     (~LPS_GEAR1_G2_DIV_CTRL__PLL_SWITCH_MASK)
#define LPS_GEAR1_G2_DIV_CTRL__PLL_SWITCH_RESET                                     0x0

/* Field SWITCH definitions */
#define LPS_GEAR1_G2_DIV_CTRL__SWITCH_POS                                           2
#define LPS_GEAR1_G2_DIV_CTRL__SWITCH_WIDTH                                         1
#define LPS_GEAR1_G2_DIV_CTRL__SWITCH_MASK                                          (0x1 << LPS_GEAR1_G2_DIV_CTRL__SWITCH_POS)
#define LPS_GEAR1_G2_DIV_CTRL__SWITCH_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_G2_DIV_CTRL__SWITCH_POS)
#define LPS_GEAR1_G2_DIV_CTRL__SWITCH_CLEAR                                         (~LPS_GEAR1_G2_DIV_CTRL__SWITCH_MASK)
#define LPS_GEAR1_G2_DIV_CTRL__SWITCH_RESET                                         0x0

/* Field D3SWITCH definitions */
#define LPS_GEAR1_G2_DIV_CTRL__D3SWITCH_POS                                         3
#define LPS_GEAR1_G2_DIV_CTRL__D3SWITCH_WIDTH                                       1
#define LPS_GEAR1_G2_DIV_CTRL__D3SWITCH_MASK                                        (0x1 << LPS_GEAR1_G2_DIV_CTRL__D3SWITCH_POS)
#define LPS_GEAR1_G2_DIV_CTRL__D3SWITCH_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_G2_DIV_CTRL__D3SWITCH_POS)
#define LPS_GEAR1_G2_DIV_CTRL__D3SWITCH_CLEAR                                       (~LPS_GEAR1_G2_DIV_CTRL__D3SWITCH_MASK)
#define LPS_GEAR1_G2_DIV_CTRL__D3SWITCH_RESET                                       0x0

/* Field SEL definitions */
#define LPS_GEAR1_G2_DIV_CTRL__SEL_POS                                              4
#define LPS_GEAR1_G2_DIV_CTRL__SEL_WIDTH                                            3
#define LPS_GEAR1_G2_DIV_CTRL__SEL_MASK                                             (0x7 << LPS_GEAR1_G2_DIV_CTRL__SEL_POS)
#define LPS_GEAR1_G2_DIV_CTRL__SEL_SET(x)                                           (((x) & 0x7 ) << LPS_GEAR1_G2_DIV_CTRL__SEL_POS)
#define LPS_GEAR1_G2_DIV_CTRL__SEL_CLEAR                                            (~LPS_GEAR1_G2_DIV_CTRL__SEL_MASK)
#define LPS_GEAR1_G2_DIV_CTRL__SEL_RESET                                            0x1


/* Register GEAR1_G1_DIV*/
#define LPS_GEAR1_G1_DIV_OFFSET                                                     0x14
#define LPS_GEAR1_G1_DIV_SIZE                                                       32
#define LPS_GEAR1_G1_DIV_RESET                                                      0x0

/* Fields for register GEAR1_G1_DIV */

/* Field VAL definitions */
#define LPS_GEAR1_G1_DIV__VAL_POS                                                   0
#define LPS_GEAR1_G1_DIV__VAL_WIDTH                                                 2
#define LPS_GEAR1_G1_DIV__VAL_MASK                                                  (0x3 << LPS_GEAR1_G1_DIV__VAL_POS)
#define LPS_GEAR1_G1_DIV__VAL_SET(x)                                                (((x) & 0x3 ) << LPS_GEAR1_G1_DIV__VAL_POS)
#define LPS_GEAR1_G1_DIV__VAL_CLEAR                                                 (~LPS_GEAR1_G1_DIV__VAL_MASK)
#define LPS_GEAR1_G1_DIV__VAL_RESET                                                 0x0


/* Register GEAR1_G1L_DIV*/
#define LPS_GEAR1_G1L_DIV_OFFSET                                                    0x18
#define LPS_GEAR1_G1L_DIV_SIZE                                                      32
#define LPS_GEAR1_G1L_DIV_RESET                                                     0x0

/* Fields for register GEAR1_G1L_DIV */

/* Field VAL definitions */
#define LPS_GEAR1_G1L_DIV__VAL_POS                                                  0
#define LPS_GEAR1_G1L_DIV__VAL_WIDTH                                                1
#define LPS_GEAR1_G1L_DIV__VAL_MASK                                                 (0x1 << LPS_GEAR1_G1L_DIV__VAL_POS)
#define LPS_GEAR1_G1L_DIV__VAL_SET(x)                                               (((x) & 0x1 ) << LPS_GEAR1_G1L_DIV__VAL_POS)
#define LPS_GEAR1_G1L_DIV__VAL_CLEAR                                                (~LPS_GEAR1_G1L_DIV__VAL_MASK)
#define LPS_GEAR1_G1L_DIV__VAL_RESET                                                0x0


/* Register GEAR1_G2_DIV1_CTRL*/
#define LPS_GEAR1_G2_DIV1_CTRL_OFFSET                                               0x1C
#define LPS_GEAR1_G2_DIV1_CTRL_SIZE                                                 32
#define LPS_GEAR1_G2_DIV1_CTRL_RESET                                                0x25

/* Fields for register GEAR1_G2_DIV1_CTRL */

/* Field EN definitions */
#define LPS_GEAR1_G2_DIV1_CTRL__EN_POS                                              0
#define LPS_GEAR1_G2_DIV1_CTRL__EN_WIDTH                                            1
#define LPS_GEAR1_G2_DIV1_CTRL__EN_MASK                                             (0x1 << LPS_GEAR1_G2_DIV1_CTRL__EN_POS)
#define LPS_GEAR1_G2_DIV1_CTRL__EN_SET(x)                                           (((x) & 0x1 ) << LPS_GEAR1_G2_DIV1_CTRL__EN_POS)
#define LPS_GEAR1_G2_DIV1_CTRL__EN_CLEAR                                            (~LPS_GEAR1_G2_DIV1_CTRL__EN_MASK)
#define LPS_GEAR1_G2_DIV1_CTRL__EN_RESET                                            0x1

/* Field PLL_SWITCH definitions */
#define LPS_GEAR1_G2_DIV1_CTRL__PLL_SWITCH_POS                                      1
#define LPS_GEAR1_G2_DIV1_CTRL__PLL_SWITCH_WIDTH                                    1
#define LPS_GEAR1_G2_DIV1_CTRL__PLL_SWITCH_MASK                                     (0x1 << LPS_GEAR1_G2_DIV1_CTRL__PLL_SWITCH_POS)
#define LPS_GEAR1_G2_DIV1_CTRL__PLL_SWITCH_SET(x)                                   (((x) & 0x1 ) << LPS_GEAR1_G2_DIV1_CTRL__PLL_SWITCH_POS)
#define LPS_GEAR1_G2_DIV1_CTRL__PLL_SWITCH_CLEAR                                    (~LPS_GEAR1_G2_DIV1_CTRL__PLL_SWITCH_MASK)
#define LPS_GEAR1_G2_DIV1_CTRL__PLL_SWITCH_RESET                                    0x0

/* Field SWITCH definitions */
#define LPS_GEAR1_G2_DIV1_CTRL__SWITCH_POS                                          2
#define LPS_GEAR1_G2_DIV1_CTRL__SWITCH_WIDTH                                        1
#define LPS_GEAR1_G2_DIV1_CTRL__SWITCH_MASK                                         (0x1 << LPS_GEAR1_G2_DIV1_CTRL__SWITCH_POS)
#define LPS_GEAR1_G2_DIV1_CTRL__SWITCH_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_G2_DIV1_CTRL__SWITCH_POS)
#define LPS_GEAR1_G2_DIV1_CTRL__SWITCH_CLEAR                                        (~LPS_GEAR1_G2_DIV1_CTRL__SWITCH_MASK)
#define LPS_GEAR1_G2_DIV1_CTRL__SWITCH_RESET                                        0x1

/* Field D3SWITCH definitions */
#define LPS_GEAR1_G2_DIV1_CTRL__D3SWITCH_POS                                        3
#define LPS_GEAR1_G2_DIV1_CTRL__D3SWITCH_WIDTH                                      1
#define LPS_GEAR1_G2_DIV1_CTRL__D3SWITCH_MASK                                       (0x1 << LPS_GEAR1_G2_DIV1_CTRL__D3SWITCH_POS)
#define LPS_GEAR1_G2_DIV1_CTRL__D3SWITCH_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_G2_DIV1_CTRL__D3SWITCH_POS)
#define LPS_GEAR1_G2_DIV1_CTRL__D3SWITCH_CLEAR                                      (~LPS_GEAR1_G2_DIV1_CTRL__D3SWITCH_MASK)
#define LPS_GEAR1_G2_DIV1_CTRL__D3SWITCH_RESET                                      0x0

/* Field SEL definitions */
#define LPS_GEAR1_G2_DIV1_CTRL__SEL_POS                                             4
#define LPS_GEAR1_G2_DIV1_CTRL__SEL_WIDTH                                           3
#define LPS_GEAR1_G2_DIV1_CTRL__SEL_MASK                                            (0x7 << LPS_GEAR1_G2_DIV1_CTRL__SEL_POS)
#define LPS_GEAR1_G2_DIV1_CTRL__SEL_SET(x)                                          (((x) & 0x7 ) << LPS_GEAR1_G2_DIV1_CTRL__SEL_POS)
#define LPS_GEAR1_G2_DIV1_CTRL__SEL_CLEAR                                           (~LPS_GEAR1_G2_DIV1_CTRL__SEL_MASK)
#define LPS_GEAR1_G2_DIV1_CTRL__SEL_RESET                                           0x2


/* Register GEAR1_G1_DIV1*/
#define LPS_GEAR1_G1_DIV1_OFFSET                                                    0x20
#define LPS_GEAR1_G1_DIV1_SIZE                                                      32
#define LPS_GEAR1_G1_DIV1_RESET                                                     0x3

/* Fields for register GEAR1_G1_DIV1 */

/* Field VAL definitions */
#define LPS_GEAR1_G1_DIV1__VAL_POS                                                  0
#define LPS_GEAR1_G1_DIV1__VAL_WIDTH                                                2
#define LPS_GEAR1_G1_DIV1__VAL_MASK                                                 (0x3 << LPS_GEAR1_G1_DIV1__VAL_POS)
#define LPS_GEAR1_G1_DIV1__VAL_SET(x)                                               (((x) & 0x3 ) << LPS_GEAR1_G1_DIV1__VAL_POS)
#define LPS_GEAR1_G1_DIV1__VAL_CLEAR                                                (~LPS_GEAR1_G1_DIV1__VAL_MASK)
#define LPS_GEAR1_G1_DIV1__VAL_RESET                                                0x3


/* Register GEAR1_G1L_DIV1*/
#define LPS_GEAR1_G1L_DIV1_OFFSET                                                   0x24
#define LPS_GEAR1_G1L_DIV1_SIZE                                                     32
#define LPS_GEAR1_G1L_DIV1_RESET                                                    0x0

/* Fields for register GEAR1_G1L_DIV1 */

/* Field VAL definitions */
#define LPS_GEAR1_G1L_DIV1__VAL_POS                                                 0
#define LPS_GEAR1_G1L_DIV1__VAL_WIDTH                                               1
#define LPS_GEAR1_G1L_DIV1__VAL_MASK                                                (0x1 << LPS_GEAR1_G1L_DIV1__VAL_POS)
#define LPS_GEAR1_G1L_DIV1__VAL_SET(x)                                              (((x) & 0x1 ) << LPS_GEAR1_G1L_DIV1__VAL_POS)
#define LPS_GEAR1_G1L_DIV1__VAL_CLEAR                                               (~LPS_GEAR1_G1L_DIV1__VAL_MASK)
#define LPS_GEAR1_G1L_DIV1__VAL_RESET                                               0x0


/* Register GEAR1_AUDIO_CLK*/
#define LPS_GEAR1_AUDIO_CLK_OFFSET                                                  0x28
#define LPS_GEAR1_AUDIO_CLK_SIZE                                                    32
#define LPS_GEAR1_AUDIO_CLK_RESET                                                   0x0

/* Fields for register GEAR1_AUDIO_CLK */

/* Field AUDIO_CLK_SRC definitions */
#define LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_SRC_POS                                      0
#define LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_SRC_WIDTH                                    3
#define LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_SRC_MASK                                     (0x7 << LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_SRC_POS)
#define LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_SRC_SET(x)                                   (((x) & 0x7 ) << LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_SRC_POS)
#define LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_SRC_CLEAR                                    (~LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_SRC_MASK)
#define LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_SRC_RESET                                    0x0

/* Field AUDIO_CLK_ENABLE definitions */
#define LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_ENABLE_POS                                   3
#define LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_ENABLE_WIDTH                                 1
#define LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_ENABLE_MASK                                  (0x1 << LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_ENABLE_POS)
#define LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_ENABLE_SET(x)                                (((x) & 0x1 ) << LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_ENABLE_POS)
#define LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_ENABLE_CLEAR                                 (~LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_ENABLE_MASK)
#define LPS_GEAR1_AUDIO_CLK__AUDIO_CLK_ENABLE_RESET                                 0x0

/* Field DM0_CLK_ENABLE definitions */
#define LPS_GEAR1_AUDIO_CLK__DM0_CLK_ENABLE_POS                                     4
#define LPS_GEAR1_AUDIO_CLK__DM0_CLK_ENABLE_WIDTH                                   1
#define LPS_GEAR1_AUDIO_CLK__DM0_CLK_ENABLE_MASK                                    (0x1 << LPS_GEAR1_AUDIO_CLK__DM0_CLK_ENABLE_POS)
#define LPS_GEAR1_AUDIO_CLK__DM0_CLK_ENABLE_SET(x)                                  (((x) & 0x1 ) << LPS_GEAR1_AUDIO_CLK__DM0_CLK_ENABLE_POS)
#define LPS_GEAR1_AUDIO_CLK__DM0_CLK_ENABLE_CLEAR                                   (~LPS_GEAR1_AUDIO_CLK__DM0_CLK_ENABLE_MASK)
#define LPS_GEAR1_AUDIO_CLK__DM0_CLK_ENABLE_RESET                                   0x0

/* Field DM1_CLK_ENABLE definitions */
#define LPS_GEAR1_AUDIO_CLK__DM1_CLK_ENABLE_POS                                     5
#define LPS_GEAR1_AUDIO_CLK__DM1_CLK_ENABLE_WIDTH                                   1
#define LPS_GEAR1_AUDIO_CLK__DM1_CLK_ENABLE_MASK                                    (0x1 << LPS_GEAR1_AUDIO_CLK__DM1_CLK_ENABLE_POS)
#define LPS_GEAR1_AUDIO_CLK__DM1_CLK_ENABLE_SET(x)                                  (((x) & 0x1 ) << LPS_GEAR1_AUDIO_CLK__DM1_CLK_ENABLE_POS)
#define LPS_GEAR1_AUDIO_CLK__DM1_CLK_ENABLE_CLEAR                                   (~LPS_GEAR1_AUDIO_CLK__DM1_CLK_ENABLE_MASK)
#define LPS_GEAR1_AUDIO_CLK__DM1_CLK_ENABLE_RESET                                   0x0

/* Field DM_CLK_EN definitions */
#define LPS_GEAR1_AUDIO_CLK__DM_CLK_EN_POS                                          6
#define LPS_GEAR1_AUDIO_CLK__DM_CLK_EN_WIDTH                                        1
#define LPS_GEAR1_AUDIO_CLK__DM_CLK_EN_MASK                                         (0x1 << LPS_GEAR1_AUDIO_CLK__DM_CLK_EN_POS)
#define LPS_GEAR1_AUDIO_CLK__DM_CLK_EN_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_AUDIO_CLK__DM_CLK_EN_POS)
#define LPS_GEAR1_AUDIO_CLK__DM_CLK_EN_CLEAR                                        (~LPS_GEAR1_AUDIO_CLK__DM_CLK_EN_MASK)
#define LPS_GEAR1_AUDIO_CLK__DM_CLK_EN_RESET                                        0x0

/* Field I2S_CLK_EN definitions */
#define LPS_GEAR1_AUDIO_CLK__I2S_CLK_EN_POS                                         7
#define LPS_GEAR1_AUDIO_CLK__I2S_CLK_EN_WIDTH                                       1
#define LPS_GEAR1_AUDIO_CLK__I2S_CLK_EN_MASK                                        (0x1 << LPS_GEAR1_AUDIO_CLK__I2S_CLK_EN_POS)
#define LPS_GEAR1_AUDIO_CLK__I2S_CLK_EN_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_AUDIO_CLK__I2S_CLK_EN_POS)
#define LPS_GEAR1_AUDIO_CLK__I2S_CLK_EN_CLEAR                                       (~LPS_GEAR1_AUDIO_CLK__I2S_CLK_EN_MASK)
#define LPS_GEAR1_AUDIO_CLK__I2S_CLK_EN_RESET                                       0x0

/* Field DM_CLK_DIV_EN definitions */
#define LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_POS                                      8
#define LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_WIDTH                                    1
#define LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_MASK                                     (0x1 << LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_POS)
#define LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_SET(x)                                   (((x) & 0x1 ) << LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_POS)
#define LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_CLEAR                                    (~LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_MASK)
#define LPS_GEAR1_AUDIO_CLK__DM_CLK_DIV_EN_RESET                                    0x0

/* Field I2S_CLK_DIV_EN definitions */
#define LPS_GEAR1_AUDIO_CLK__I2S_CLK_DIV_EN_POS                                     9
#define LPS_GEAR1_AUDIO_CLK__I2S_CLK_DIV_EN_WIDTH                                   1
#define LPS_GEAR1_AUDIO_CLK__I2S_CLK_DIV_EN_MASK                                    (0x1 << LPS_GEAR1_AUDIO_CLK__I2S_CLK_DIV_EN_POS)
#define LPS_GEAR1_AUDIO_CLK__I2S_CLK_DIV_EN_SET(x)                                  (((x) & 0x1 ) << LPS_GEAR1_AUDIO_CLK__I2S_CLK_DIV_EN_POS)
#define LPS_GEAR1_AUDIO_CLK__I2S_CLK_DIV_EN_CLEAR                                   (~LPS_GEAR1_AUDIO_CLK__I2S_CLK_DIV_EN_MASK)
#define LPS_GEAR1_AUDIO_CLK__I2S_CLK_DIV_EN_RESET                                   0x0


/* Register GEAR1_DM_DIV*/
#define LPS_GEAR1_DM_DIV_OFFSET                                                     0x2C
#define LPS_GEAR1_DM_DIV_SIZE                                                       32
#define LPS_GEAR1_DM_DIV_RESET                                                      0x0

/* Fields for register GEAR1_DM_DIV */

/* Field DM_CLK_DIV_INT definitions */
#define LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_POS                                        0
#define LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_WIDTH                                      8
#define LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_MASK                                       (0xff << LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_POS)
#define LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_SET(x)                                     (((x) & 0xff ) << LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_POS)
#define LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_CLEAR                                      (~LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_MASK)
#define LPS_GEAR1_DM_DIV__DM_CLK_DIV_INT_RESET                                      0x0

/* Field DM_CLK_DIV_FRAC definitions */
#define LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_POS                                       8
#define LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_WIDTH                                     24
#define LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_MASK                                      (0xffffff << LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_POS)
#define LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_SET(x)                                    (((x) & 0xffffff ) << LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_POS)
#define LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_CLEAR                                     (~LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_MASK)
#define LPS_GEAR1_DM_DIV__DM_CLK_DIV_FRAC_RESET                                     0x0


/* Register GEAR1_I2S_DIV*/
#define LPS_GEAR1_I2S_DIV_OFFSET                                                    0x30
#define LPS_GEAR1_I2S_DIV_SIZE                                                      32
#define LPS_GEAR1_I2S_DIV_RESET                                                     0x0

/* Fields for register GEAR1_I2S_DIV */

/* Field I2S_CLK_DIV_INT definitions */
#define LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_POS                                      0
#define LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_WIDTH                                    8
#define LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_MASK                                     (0xff << LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_POS)
#define LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_SET(x)                                   (((x) & 0xff ) << LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_POS)
#define LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_CLEAR                                    (~LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_MASK)
#define LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_INT_RESET                                    0x0

/* Field I2S_CLK_DIV_FRAC definitions */
#define LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_POS                                     8
#define LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_WIDTH                                   24
#define LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_MASK                                    (0xffffff << LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_POS)
#define LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_SET(x)                                  (((x) & 0xffffff ) << LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_POS)
#define LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_CLEAR                                   (~LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_MASK)
#define LPS_GEAR1_I2S_DIV__I2S_CLK_DIV_FRAC_RESET                                   0x0


/* Register GEAR1_SOF_TRACK*/
#define LPS_GEAR1_SOF_TRACK_OFFSET                                                  0x34
#define LPS_GEAR1_SOF_TRACK_SIZE                                                    32
#define LPS_GEAR1_SOF_TRACK_RESET                                                   0x0

/* Fields for register GEAR1_SOF_TRACK */

/* Field USB_SOF_SRC definitions */
#define LPS_GEAR1_SOF_TRACK__USB_SOF_SRC_POS                                        0
#define LPS_GEAR1_SOF_TRACK__USB_SOF_SRC_WIDTH                                      1
#define LPS_GEAR1_SOF_TRACK__USB_SOF_SRC_MASK                                       (0x1 << LPS_GEAR1_SOF_TRACK__USB_SOF_SRC_POS)
#define LPS_GEAR1_SOF_TRACK__USB_SOF_SRC_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_SOF_TRACK__USB_SOF_SRC_POS)
#define LPS_GEAR1_SOF_TRACK__USB_SOF_SRC_CLEAR                                      (~LPS_GEAR1_SOF_TRACK__USB_SOF_SRC_MASK)
#define LPS_GEAR1_SOF_TRACK__USB_SOF_SRC_RESET                                      0x0

/* Field USB_SOF_TRACK_EN definitions */
#define LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_EN_POS                                   1
#define LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_EN_WIDTH                                 1
#define LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_EN_MASK                                  (0x1 << LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_EN_POS)
#define LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_EN_SET(x)                                (((x) & 0x1 ) << LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_EN_POS)
#define LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_EN_CLEAR                                 (~LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_EN_MASK)
#define LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_EN_RESET                                 0x0

/* Field USB_SOF_TRACK_REF_CLK definitions */
#define LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_REF_CLK_POS                              2
#define LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_REF_CLK_WIDTH                            1
#define LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_REF_CLK_MASK                             (0x1 << LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_REF_CLK_POS)
#define LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_REF_CLK_SET(x)                           (((x) & 0x1 ) << LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_REF_CLK_POS)
#define LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_REF_CLK_CLEAR                            (~LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_REF_CLK_MASK)
#define LPS_GEAR1_SOF_TRACK__USB_SOF_TRACK_REF_CLK_RESET                            0x0


/* Register GEAR1_SOF_PHASE_SNAP*/
#define LPS_GEAR1_SOF_PHASE_SNAP_OFFSET                                             0x38
#define LPS_GEAR1_SOF_PHASE_SNAP_SIZE                                               32
#define LPS_GEAR1_SOF_PHASE_SNAP_RESET                                              0x0

/* Fields for register GEAR1_SOF_PHASE_SNAP */

/* Field USB_SOF_SMAP_VAL definitions */
#define LPS_GEAR1_SOF_PHASE_SNAP__USB_SOF_SMAP_VAL_POS                              0
#define LPS_GEAR1_SOF_PHASE_SNAP__USB_SOF_SMAP_VAL_WIDTH                            24
#define LPS_GEAR1_SOF_PHASE_SNAP__USB_SOF_SMAP_VAL_MASK                             (0xffffff << LPS_GEAR1_SOF_PHASE_SNAP__USB_SOF_SMAP_VAL_POS)
#define LPS_GEAR1_SOF_PHASE_SNAP__USB_SOF_SMAP_VAL_SET(x)                           (((x) & 0xffffff ) << LPS_GEAR1_SOF_PHASE_SNAP__USB_SOF_SMAP_VAL_POS)
#define LPS_GEAR1_SOF_PHASE_SNAP__USB_SOF_SMAP_VAL_CLEAR                            (~LPS_GEAR1_SOF_PHASE_SNAP__USB_SOF_SMAP_VAL_MASK)
#define LPS_GEAR1_SOF_PHASE_SNAP__USB_SOF_SMAP_VAL_RESET                            0x0


/* Register GEAR1_SOF_CTL*/
#define LPS_GEAR1_SOF_CTL_OFFSET                                                    0x3C
#define LPS_GEAR1_SOF_CTL_SIZE                                                      32
#define LPS_GEAR1_SOF_CTL_RESET                                                     0x0

/* Fields for register GEAR1_SOF_CTL */

/* Field CLEAR_SOF_PHASE_COUNT definitions */
#define LPS_GEAR1_SOF_CTL__CLEAR_SOF_PHASE_COUNT_POS                                0
#define LPS_GEAR1_SOF_CTL__CLEAR_SOF_PHASE_COUNT_WIDTH                              1
#define LPS_GEAR1_SOF_CTL__CLEAR_SOF_PHASE_COUNT_MASK                               (0x1 << LPS_GEAR1_SOF_CTL__CLEAR_SOF_PHASE_COUNT_POS)
#define LPS_GEAR1_SOF_CTL__CLEAR_SOF_PHASE_COUNT_SET(x)                             (((x) & 0x1 ) << LPS_GEAR1_SOF_CTL__CLEAR_SOF_PHASE_COUNT_POS)
#define LPS_GEAR1_SOF_CTL__CLEAR_SOF_PHASE_COUNT_CLEAR                              (~LPS_GEAR1_SOF_CTL__CLEAR_SOF_PHASE_COUNT_MASK)
#define LPS_GEAR1_SOF_CTL__CLEAR_SOF_PHASE_COUNT_RESET                              0x0

/* Field DM_DIV_CFG_UPD definitions */
#define LPS_GEAR1_SOF_CTL__DM_DIV_CFG_UPD_POS                                       1
#define LPS_GEAR1_SOF_CTL__DM_DIV_CFG_UPD_WIDTH                                     1
#define LPS_GEAR1_SOF_CTL__DM_DIV_CFG_UPD_MASK                                      (0x1 << LPS_GEAR1_SOF_CTL__DM_DIV_CFG_UPD_POS)
#define LPS_GEAR1_SOF_CTL__DM_DIV_CFG_UPD_SET(x)                                    (((x) & 0x1 ) << LPS_GEAR1_SOF_CTL__DM_DIV_CFG_UPD_POS)
#define LPS_GEAR1_SOF_CTL__DM_DIV_CFG_UPD_CLEAR                                     (~LPS_GEAR1_SOF_CTL__DM_DIV_CFG_UPD_MASK)
#define LPS_GEAR1_SOF_CTL__DM_DIV_CFG_UPD_RESET                                     0x0

/* Field I2S_DIV_CFG_UPD definitions */
#define LPS_GEAR1_SOF_CTL__I2S_DIV_CFG_UPD_POS                                      2
#define LPS_GEAR1_SOF_CTL__I2S_DIV_CFG_UPD_WIDTH                                    1
#define LPS_GEAR1_SOF_CTL__I2S_DIV_CFG_UPD_MASK                                     (0x1 << LPS_GEAR1_SOF_CTL__I2S_DIV_CFG_UPD_POS)
#define LPS_GEAR1_SOF_CTL__I2S_DIV_CFG_UPD_SET(x)                                   (((x) & 0x1 ) << LPS_GEAR1_SOF_CTL__I2S_DIV_CFG_UPD_POS)
#define LPS_GEAR1_SOF_CTL__I2S_DIV_CFG_UPD_CLEAR                                    (~LPS_GEAR1_SOF_CTL__I2S_DIV_CFG_UPD_MASK)
#define LPS_GEAR1_SOF_CTL__I2S_DIV_CFG_UPD_RESET                                    0x0


/* Register GEAR1_SYNC_RST*/
#define LPS_GEAR1_SYNC_RST_OFFSET                                                   0x40
#define LPS_GEAR1_SYNC_RST_SIZE                                                     32
#define LPS_GEAR1_SYNC_RST_RESET                                                    0x0

/* Fields for register GEAR1_SYNC_RST */

/* Field LP_SENSE_SYNC_RST definitions */
#define LPS_GEAR1_SYNC_RST__LP_SENSE_SYNC_RST_POS                                   0
#define LPS_GEAR1_SYNC_RST__LP_SENSE_SYNC_RST_WIDTH                                 1
#define LPS_GEAR1_SYNC_RST__LP_SENSE_SYNC_RST_MASK                                  (0x1 << LPS_GEAR1_SYNC_RST__LP_SENSE_SYNC_RST_POS)
#define LPS_GEAR1_SYNC_RST__LP_SENSE_SYNC_RST_SET(x)                                (((x) & 0x1 ) << LPS_GEAR1_SYNC_RST__LP_SENSE_SYNC_RST_POS)
#define LPS_GEAR1_SYNC_RST__LP_SENSE_SYNC_RST_CLEAR                                 (~LPS_GEAR1_SYNC_RST__LP_SENSE_SYNC_RST_MASK)
#define LPS_GEAR1_SYNC_RST__LP_SENSE_SYNC_RST_RESET                                 0x0


/* Register GEAR1_SYNC_RST_STS*/
#define LPS_GEAR1_SYNC_RST_STS_OFFSET                                               0x44
#define LPS_GEAR1_SYNC_RST_STS_SIZE                                                 32
#define LPS_GEAR1_SYNC_RST_STS_RESET                                                0x0

/* Fields for register GEAR1_SYNC_RST_STS */

/* Field LP_SENSE_SYNC_RST definitions */
#define LPS_GEAR1_SYNC_RST_STS__LP_SENSE_SYNC_RST_POS                               0
#define LPS_GEAR1_SYNC_RST_STS__LP_SENSE_SYNC_RST_WIDTH                             1
#define LPS_GEAR1_SYNC_RST_STS__LP_SENSE_SYNC_RST_MASK                              (0x1 << LPS_GEAR1_SYNC_RST_STS__LP_SENSE_SYNC_RST_POS)
#define LPS_GEAR1_SYNC_RST_STS__LP_SENSE_SYNC_RST_SET(x)                            (((x) & 0x1 ) << LPS_GEAR1_SYNC_RST_STS__LP_SENSE_SYNC_RST_POS)
#define LPS_GEAR1_SYNC_RST_STS__LP_SENSE_SYNC_RST_CLEAR                             (~LPS_GEAR1_SYNC_RST_STS__LP_SENSE_SYNC_RST_MASK)
#define LPS_GEAR1_SYNC_RST_STS__LP_SENSE_SYNC_RST_RESET                             0x0


/* Register GEAR1_STICKY_RSTN*/
#define LPS_GEAR1_STICKY_RSTN_OFFSET                                                0x48
#define LPS_GEAR1_STICKY_RSTN_SIZE                                                  32
#define LPS_GEAR1_STICKY_RSTN_RESET                                                 0xc011

/* Fields for register GEAR1_STICKY_RSTN */

/* Field LP_SENSE_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__LP_SENSE_RSTN_POS                                    0
#define LPS_GEAR1_STICKY_RSTN__LP_SENSE_RSTN_WIDTH                                  1
#define LPS_GEAR1_STICKY_RSTN__LP_SENSE_RSTN_MASK                                   (0x1 << LPS_GEAR1_STICKY_RSTN__LP_SENSE_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__LP_SENSE_RSTN_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__LP_SENSE_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__LP_SENSE_RSTN_CLEAR                                  (~LPS_GEAR1_STICKY_RSTN__LP_SENSE_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__LP_SENSE_RSTN_RESET                                  0x1

/* Field IM_IF_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__IM_IF_RSTN_POS                                       1
#define LPS_GEAR1_STICKY_RSTN__IM_IF_RSTN_WIDTH                                     1
#define LPS_GEAR1_STICKY_RSTN__IM_IF_RSTN_MASK                                      (0x1 << LPS_GEAR1_STICKY_RSTN__IM_IF_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__IM_IF_RSTN_SET(x)                                    (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__IM_IF_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__IM_IF_RSTN_CLEAR                                     (~LPS_GEAR1_STICKY_RSTN__IM_IF_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__IM_IF_RSTN_RESET                                     0x0

/* Field IM_SENSE_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__IM_SENSE_RSTN_POS                                    2
#define LPS_GEAR1_STICKY_RSTN__IM_SENSE_RSTN_WIDTH                                  1
#define LPS_GEAR1_STICKY_RSTN__IM_SENSE_RSTN_MASK                                   (0x1 << LPS_GEAR1_STICKY_RSTN__IM_SENSE_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__IM_SENSE_RSTN_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__IM_SENSE_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__IM_SENSE_RSTN_CLEAR                                  (~LPS_GEAR1_STICKY_RSTN__IM_SENSE_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__IM_SENSE_RSTN_RESET                                  0x0

/* Field AD_SENSE_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__AD_SENSE_RSTN_POS                                    3
#define LPS_GEAR1_STICKY_RSTN__AD_SENSE_RSTN_WIDTH                                  1
#define LPS_GEAR1_STICKY_RSTN__AD_SENSE_RSTN_MASK                                   (0x1 << LPS_GEAR1_STICKY_RSTN__AD_SENSE_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__AD_SENSE_RSTN_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__AD_SENSE_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__AD_SENSE_RSTN_CLEAR                                  (~LPS_GEAR1_STICKY_RSTN__AD_SENSE_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__AD_SENSE_RSTN_RESET                                  0x0

/* Field MEM_IF_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__MEM_IF_RSTN_POS                                      4
#define LPS_GEAR1_STICKY_RSTN__MEM_IF_RSTN_WIDTH                                    1
#define LPS_GEAR1_STICKY_RSTN__MEM_IF_RSTN_MASK                                     (0x1 << LPS_GEAR1_STICKY_RSTN__MEM_IF_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__MEM_IF_RSTN_SET(x)                                   (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__MEM_IF_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__MEM_IF_RSTN_CLEAR                                    (~LPS_GEAR1_STICKY_RSTN__MEM_IF_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__MEM_IF_RSTN_RESET                                    0x1

/* Field CSI_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__CSI_RSTN_POS                                         5
#define LPS_GEAR1_STICKY_RSTN__CSI_RSTN_WIDTH                                       1
#define LPS_GEAR1_STICKY_RSTN__CSI_RSTN_MASK                                        (0x1 << LPS_GEAR1_STICKY_RSTN__CSI_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__CSI_RSTN_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__CSI_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__CSI_RSTN_CLEAR                                       (~LPS_GEAR1_STICKY_RSTN__CSI_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__CSI_RSTN_RESET                                       0x0

/* Field JPEG_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__JPEG_RSTN_POS                                        6
#define LPS_GEAR1_STICKY_RSTN__JPEG_RSTN_WIDTH                                      1
#define LPS_GEAR1_STICKY_RSTN__JPEG_RSTN_MASK                                       (0x1 << LPS_GEAR1_STICKY_RSTN__JPEG_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__JPEG_RSTN_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__JPEG_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__JPEG_RSTN_CLEAR                                      (~LPS_GEAR1_STICKY_RSTN__JPEG_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__JPEG_RSTN_RESET                                      0x0

/* Field DDF0_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__DDF0_RSTN_POS                                        7
#define LPS_GEAR1_STICKY_RSTN__DDF0_RSTN_WIDTH                                      1
#define LPS_GEAR1_STICKY_RSTN__DDF0_RSTN_MASK                                       (0x1 << LPS_GEAR1_STICKY_RSTN__DDF0_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__DDF0_RSTN_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__DDF0_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__DDF0_RSTN_CLEAR                                      (~LPS_GEAR1_STICKY_RSTN__DDF0_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__DDF0_RSTN_RESET                                      0x0

/* Field DDF1_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__DDF1_RSTN_POS                                        8
#define LPS_GEAR1_STICKY_RSTN__DDF1_RSTN_WIDTH                                      1
#define LPS_GEAR1_STICKY_RSTN__DDF1_RSTN_MASK                                       (0x1 << LPS_GEAR1_STICKY_RSTN__DDF1_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__DDF1_RSTN_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__DDF1_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__DDF1_RSTN_CLEAR                                      (~LPS_GEAR1_STICKY_RSTN__DDF1_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__DDF1_RSTN_RESET                                      0x0

/* Field DDF2_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__DDF2_RSTN_POS                                        9
#define LPS_GEAR1_STICKY_RSTN__DDF2_RSTN_WIDTH                                      1
#define LPS_GEAR1_STICKY_RSTN__DDF2_RSTN_MASK                                       (0x1 << LPS_GEAR1_STICKY_RSTN__DDF2_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__DDF2_RSTN_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__DDF2_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__DDF2_RSTN_CLEAR                                      (~LPS_GEAR1_STICKY_RSTN__DDF2_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__DDF2_RSTN_RESET                                      0x0

/* Field DDF3_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__DDF3_RSTN_POS                                        10
#define LPS_GEAR1_STICKY_RSTN__DDF3_RSTN_WIDTH                                      1
#define LPS_GEAR1_STICKY_RSTN__DDF3_RSTN_MASK                                       (0x1 << LPS_GEAR1_STICKY_RSTN__DDF3_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__DDF3_RSTN_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__DDF3_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__DDF3_RSTN_CLEAR                                      (~LPS_GEAR1_STICKY_RSTN__DDF3_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__DDF3_RSTN_RESET                                      0x0

/* Field HW_VAD_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__HW_VAD_RSTN_POS                                      11
#define LPS_GEAR1_STICKY_RSTN__HW_VAD_RSTN_WIDTH                                    1
#define LPS_GEAR1_STICKY_RSTN__HW_VAD_RSTN_MASK                                     (0x1 << LPS_GEAR1_STICKY_RSTN__HW_VAD_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__HW_VAD_RSTN_SET(x)                                   (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__HW_VAD_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__HW_VAD_RSTN_CLEAR                                    (~LPS_GEAR1_STICKY_RSTN__HW_VAD_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__HW_VAD_RSTN_RESET                                    0x0

/* Field HW_VAD_LPSD_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__HW_VAD_LPSD_RSTN_POS                                 12
#define LPS_GEAR1_STICKY_RSTN__HW_VAD_LPSD_RSTN_WIDTH                               1
#define LPS_GEAR1_STICKY_RSTN__HW_VAD_LPSD_RSTN_MASK                                (0x1 << LPS_GEAR1_STICKY_RSTN__HW_VAD_LPSD_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__HW_VAD_LPSD_RSTN_SET(x)                              (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__HW_VAD_LPSD_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__HW_VAD_LPSD_RSTN_CLEAR                               (~LPS_GEAR1_STICKY_RSTN__HW_VAD_LPSD_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__HW_VAD_LPSD_RSTN_RESET                               0x0

/* Field LP_VAD_SAD_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__LP_VAD_SAD_RSTN_POS                                  13
#define LPS_GEAR1_STICKY_RSTN__LP_VAD_SAD_RSTN_WIDTH                                1
#define LPS_GEAR1_STICKY_RSTN__LP_VAD_SAD_RSTN_MASK                                 (0x1 << LPS_GEAR1_STICKY_RSTN__LP_VAD_SAD_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__LP_VAD_SAD_RSTN_SET(x)                               (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__LP_VAD_SAD_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__LP_VAD_SAD_RSTN_CLEAR                                (~LPS_GEAR1_STICKY_RSTN__LP_VAD_SAD_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__LP_VAD_SAD_RSTN_RESET                                0x0

/* Field LP_SENSE_TOP_GLUE_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__LP_SENSE_TOP_GLUE_RSTN_POS                           14
#define LPS_GEAR1_STICKY_RSTN__LP_SENSE_TOP_GLUE_RSTN_WIDTH                         1
#define LPS_GEAR1_STICKY_RSTN__LP_SENSE_TOP_GLUE_RSTN_MASK                          (0x1 << LPS_GEAR1_STICKY_RSTN__LP_SENSE_TOP_GLUE_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__LP_SENSE_TOP_GLUE_RSTN_SET(x)                        (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__LP_SENSE_TOP_GLUE_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__LP_SENSE_TOP_GLUE_RSTN_CLEAR                         (~LPS_GEAR1_STICKY_RSTN__LP_SENSE_TOP_GLUE_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__LP_SENSE_TOP_GLUE_RSTN_RESET                         0x1

/* Field PROGRAMMER_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__PROGRAMMER_RSTN_POS                                  15
#define LPS_GEAR1_STICKY_RSTN__PROGRAMMER_RSTN_WIDTH                                1
#define LPS_GEAR1_STICKY_RSTN__PROGRAMMER_RSTN_MASK                                 (0x1 << LPS_GEAR1_STICKY_RSTN__PROGRAMMER_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__PROGRAMMER_RSTN_SET(x)                               (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__PROGRAMMER_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__PROGRAMMER_RSTN_CLEAR                                (~LPS_GEAR1_STICKY_RSTN__PROGRAMMER_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__PROGRAMMER_RSTN_RESET                                0x1

/* Field STATISTICS_RSTN definitions */
#define LPS_GEAR1_STICKY_RSTN__STATISTICS_RSTN_POS                                  16
#define LPS_GEAR1_STICKY_RSTN__STATISTICS_RSTN_WIDTH                                1
#define LPS_GEAR1_STICKY_RSTN__STATISTICS_RSTN_MASK                                 (0x1 << LPS_GEAR1_STICKY_RSTN__STATISTICS_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__STATISTICS_RSTN_SET(x)                               (((x) & 0x1 ) << LPS_GEAR1_STICKY_RSTN__STATISTICS_RSTN_POS)
#define LPS_GEAR1_STICKY_RSTN__STATISTICS_RSTN_CLEAR                                (~LPS_GEAR1_STICKY_RSTN__STATISTICS_RSTN_MASK)
#define LPS_GEAR1_STICKY_RSTN__STATISTICS_RSTN_RESET                                0x0


/* Register GEAR1_GEAR1_PORT_MUX*/
#define LPS_GEAR1_GEAR1_PORT_MUX_OFFSET                                             0x4C
#define LPS_GEAR1_GEAR1_PORT_MUX_SIZE                                               32
#define LPS_GEAR1_GEAR1_PORT_MUX_RESET                                              0xc0

/* Fields for register GEAR1_GEAR1_PORT_MUX */

/* Field DM0_DATA_PORT_SEL definitions */
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_DATA_PORT_SEL_POS                             0
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_DATA_PORT_SEL_WIDTH                           2
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_DATA_PORT_SEL_MASK                            (0x3 << LPS_GEAR1_GEAR1_PORT_MUX__DM0_DATA_PORT_SEL_POS)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_DATA_PORT_SEL_SET(x)                          (((x) & 0x3 ) << LPS_GEAR1_GEAR1_PORT_MUX__DM0_DATA_PORT_SEL_POS)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_DATA_PORT_SEL_CLEAR                           (~LPS_GEAR1_GEAR1_PORT_MUX__DM0_DATA_PORT_SEL_MASK)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_DATA_PORT_SEL_RESET                           0x0

/* Field DM0_CLK_PORT_SEL definitions */
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_PORT_SEL_POS                              2
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_PORT_SEL_WIDTH                            2
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_PORT_SEL_MASK                             (0x3 << LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_PORT_SEL_POS)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_PORT_SEL_SET(x)                           (((x) & 0x3 ) << LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_PORT_SEL_POS)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_PORT_SEL_CLEAR                            (~LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_PORT_SEL_MASK)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_PORT_SEL_RESET                            0x0

/* Field DM1_DATA_PORT_SEL definitions */
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_DATA_PORT_SEL_POS                             4
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_DATA_PORT_SEL_WIDTH                           1
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_DATA_PORT_SEL_MASK                            (0x1 << LPS_GEAR1_GEAR1_PORT_MUX__DM1_DATA_PORT_SEL_POS)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_DATA_PORT_SEL_SET(x)                          (((x) & 0x1 ) << LPS_GEAR1_GEAR1_PORT_MUX__DM1_DATA_PORT_SEL_POS)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_DATA_PORT_SEL_CLEAR                           (~LPS_GEAR1_GEAR1_PORT_MUX__DM1_DATA_PORT_SEL_MASK)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_DATA_PORT_SEL_RESET                           0x0

/* Field DM1_CLK_PORT_SEL definitions */
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_PORT_SEL_POS                              5
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_PORT_SEL_WIDTH                            1
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_PORT_SEL_MASK                             (0x1 << LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_PORT_SEL_POS)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_PORT_SEL_SET(x)                           (((x) & 0x1 ) << LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_PORT_SEL_POS)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_PORT_SEL_CLEAR                            (~LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_PORT_SEL_MASK)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_PORT_SEL_RESET                            0x0

/* Field DM0_CLK_MSTR_MODE definitions */
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_MSTR_MODE_POS                             6
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_MSTR_MODE_WIDTH                           1
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_MSTR_MODE_MASK                            (0x1 << LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_MSTR_MODE_POS)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_MSTR_MODE_SET(x)                          (((x) & 0x1 ) << LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_MSTR_MODE_POS)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_MSTR_MODE_CLEAR                           (~LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_MSTR_MODE_MASK)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM0_CLK_MSTR_MODE_RESET                           0x1

/* Field DM1_CLK_MSTR_MODE definitions */
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_MSTR_MODE_POS                             7
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_MSTR_MODE_WIDTH                           1
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_MSTR_MODE_MASK                            (0x1 << LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_MSTR_MODE_POS)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_MSTR_MODE_SET(x)                          (((x) & 0x1 ) << LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_MSTR_MODE_POS)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_MSTR_MODE_CLEAR                           (~LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_MSTR_MODE_MASK)
#define LPS_GEAR1_GEAR1_PORT_MUX__DM1_CLK_MSTR_MODE_RESET                           0x1


/* Register GEAR1_AMUTE_INT*/
#define LPS_GEAR1_AMUTE_INT_OFFSET                                                  0x50
#define LPS_GEAR1_AMUTE_INT_SIZE                                                    32
#define LPS_GEAR1_AMUTE_INT_RESET                                                   0x0

/* Fields for register GEAR1_AMUTE_INT */

/* Field MUTE_INT_TRIGGER_TYPE definitions */
#define LPS_GEAR1_AMUTE_INT__MUTE_INT_TRIGGER_TYPE_POS                              0
#define LPS_GEAR1_AMUTE_INT__MUTE_INT_TRIGGER_TYPE_WIDTH                            2
#define LPS_GEAR1_AMUTE_INT__MUTE_INT_TRIGGER_TYPE_MASK                             (0x3 << LPS_GEAR1_AMUTE_INT__MUTE_INT_TRIGGER_TYPE_POS)
#define LPS_GEAR1_AMUTE_INT__MUTE_INT_TRIGGER_TYPE_SET(x)                           (((x) & 0x3 ) << LPS_GEAR1_AMUTE_INT__MUTE_INT_TRIGGER_TYPE_POS)
#define LPS_GEAR1_AMUTE_INT__MUTE_INT_TRIGGER_TYPE_CLEAR                            (~LPS_GEAR1_AMUTE_INT__MUTE_INT_TRIGGER_TYPE_MASK)
#define LPS_GEAR1_AMUTE_INT__MUTE_INT_TRIGGER_TYPE_RESET                            0x0


/* Register GEAR1_AMUTE_STATUS*/
#define LPS_GEAR1_AMUTE_STATUS_OFFSET                                               0x54
#define LPS_GEAR1_AMUTE_STATUS_SIZE                                                 32
#define LPS_GEAR1_AMUTE_STATUS_RESET                                                0x0

/* Fields for register GEAR1_AMUTE_STATUS */

/* Field AMUTE_STATE definitions */
#define LPS_GEAR1_AMUTE_STATUS__AMUTE_STATE_POS                                     0
#define LPS_GEAR1_AMUTE_STATUS__AMUTE_STATE_WIDTH                                   1
#define LPS_GEAR1_AMUTE_STATUS__AMUTE_STATE_MASK                                    (0x1 << LPS_GEAR1_AMUTE_STATUS__AMUTE_STATE_POS)
#define LPS_GEAR1_AMUTE_STATUS__AMUTE_STATE_SET(x)                                  (((x) & 0x1 ) << LPS_GEAR1_AMUTE_STATUS__AMUTE_STATE_POS)
#define LPS_GEAR1_AMUTE_STATUS__AMUTE_STATE_CLEAR                                   (~LPS_GEAR1_AMUTE_STATUS__AMUTE_STATE_MASK)
#define LPS_GEAR1_AMUTE_STATUS__AMUTE_STATE_RESET                                   0x0


/* Register GEAR1_AMUTE_INT_STATUS*/
#define LPS_GEAR1_AMUTE_INT_STATUS_OFFSET                                           0x58
#define LPS_GEAR1_AMUTE_INT_STATUS_SIZE                                             32
#define LPS_GEAR1_AMUTE_INT_STATUS_RESET                                            0x0

/* Fields for register GEAR1_AMUTE_INT_STATUS */

/* Field AMUTE_INT_STATUS definitions */
#define LPS_GEAR1_AMUTE_INT_STATUS__AMUTE_INT_STATUS_POS                            0
#define LPS_GEAR1_AMUTE_INT_STATUS__AMUTE_INT_STATUS_WIDTH                          2
#define LPS_GEAR1_AMUTE_INT_STATUS__AMUTE_INT_STATUS_MASK                           (0x3 << LPS_GEAR1_AMUTE_INT_STATUS__AMUTE_INT_STATUS_POS)
#define LPS_GEAR1_AMUTE_INT_STATUS__AMUTE_INT_STATUS_SET(x)                         (((x) & 0x3 ) << LPS_GEAR1_AMUTE_INT_STATUS__AMUTE_INT_STATUS_POS)
#define LPS_GEAR1_AMUTE_INT_STATUS__AMUTE_INT_STATUS_CLEAR                          (~LPS_GEAR1_AMUTE_INT_STATUS__AMUTE_INT_STATUS_MASK)
#define LPS_GEAR1_AMUTE_INT_STATUS__AMUTE_INT_STATUS_RESET                          0x0


/* Register GEAR1_AMUTE_DEB_CNTL*/
#define LPS_GEAR1_AMUTE_DEB_CNTL_OFFSET                                             0x5C
#define LPS_GEAR1_AMUTE_DEB_CNTL_SIZE                                               32
#define LPS_GEAR1_AMUTE_DEB_CNTL_RESET                                              0x10

/* Fields for register GEAR1_AMUTE_DEB_CNTL */

/* Field DEB_DELAY definitions */
#define LPS_GEAR1_AMUTE_DEB_CNTL__DEB_DELAY_POS                                     0
#define LPS_GEAR1_AMUTE_DEB_CNTL__DEB_DELAY_WIDTH                                   8
#define LPS_GEAR1_AMUTE_DEB_CNTL__DEB_DELAY_MASK                                    (0xff << LPS_GEAR1_AMUTE_DEB_CNTL__DEB_DELAY_POS)
#define LPS_GEAR1_AMUTE_DEB_CNTL__DEB_DELAY_SET(x)                                  (((x) & 0xff ) << LPS_GEAR1_AMUTE_DEB_CNTL__DEB_DELAY_POS)
#define LPS_GEAR1_AMUTE_DEB_CNTL__DEB_DELAY_CLEAR                                   (~LPS_GEAR1_AMUTE_DEB_CNTL__DEB_DELAY_MASK)
#define LPS_GEAR1_AMUTE_DEB_CNTL__DEB_DELAY_RESET                                   0x10

/* Field EFF_DELAY definitions */
#define LPS_GEAR1_AMUTE_DEB_CNTL__EFF_DELAY_POS                                     8
#define LPS_GEAR1_AMUTE_DEB_CNTL__EFF_DELAY_WIDTH                                   8
#define LPS_GEAR1_AMUTE_DEB_CNTL__EFF_DELAY_MASK                                    (0xff << LPS_GEAR1_AMUTE_DEB_CNTL__EFF_DELAY_POS)
#define LPS_GEAR1_AMUTE_DEB_CNTL__EFF_DELAY_SET(x)                                  (((x) & 0xff ) << LPS_GEAR1_AMUTE_DEB_CNTL__EFF_DELAY_POS)
#define LPS_GEAR1_AMUTE_DEB_CNTL__EFF_DELAY_CLEAR                                   (~LPS_GEAR1_AMUTE_DEB_CNTL__EFF_DELAY_MASK)
#define LPS_GEAR1_AMUTE_DEB_CNTL__EFF_DELAY_RESET                                   0x0


/* Register GEAR1_AMUTE_SW_MUTE*/
#define LPS_GEAR1_AMUTE_SW_MUTE_OFFSET                                              0x60
#define LPS_GEAR1_AMUTE_SW_MUTE_SIZE                                                32
#define LPS_GEAR1_AMUTE_SW_MUTE_RESET                                               0x0

/* Fields for register GEAR1_AMUTE_SW_MUTE */

/* Field DM_SW_MUTE definitions */
#define LPS_GEAR1_AMUTE_SW_MUTE__DM_SW_MUTE_POS                                     0
#define LPS_GEAR1_AMUTE_SW_MUTE__DM_SW_MUTE_WIDTH                                   1
#define LPS_GEAR1_AMUTE_SW_MUTE__DM_SW_MUTE_MASK                                    (0x1 << LPS_GEAR1_AMUTE_SW_MUTE__DM_SW_MUTE_POS)
#define LPS_GEAR1_AMUTE_SW_MUTE__DM_SW_MUTE_SET(x)                                  (((x) & 0x1 ) << LPS_GEAR1_AMUTE_SW_MUTE__DM_SW_MUTE_POS)
#define LPS_GEAR1_AMUTE_SW_MUTE__DM_SW_MUTE_CLEAR                                   (~LPS_GEAR1_AMUTE_SW_MUTE__DM_SW_MUTE_MASK)
#define LPS_GEAR1_AMUTE_SW_MUTE__DM_SW_MUTE_RESET                                   0x0

/* Field I2C_SW_MUTE definitions */
#define LPS_GEAR1_AMUTE_SW_MUTE__I2C_SW_MUTE_POS                                    1
#define LPS_GEAR1_AMUTE_SW_MUTE__I2C_SW_MUTE_WIDTH                                  1
#define LPS_GEAR1_AMUTE_SW_MUTE__I2C_SW_MUTE_MASK                                   (0x1 << LPS_GEAR1_AMUTE_SW_MUTE__I2C_SW_MUTE_POS)
#define LPS_GEAR1_AMUTE_SW_MUTE__I2C_SW_MUTE_SET(x)                                 (((x) & 0x1 ) << LPS_GEAR1_AMUTE_SW_MUTE__I2C_SW_MUTE_POS)
#define LPS_GEAR1_AMUTE_SW_MUTE__I2C_SW_MUTE_CLEAR                                  (~LPS_GEAR1_AMUTE_SW_MUTE__I2C_SW_MUTE_MASK)
#define LPS_GEAR1_AMUTE_SW_MUTE__I2C_SW_MUTE_RESET                                  0x0

/* Field SWIRE_SW_MUTE definitions */
#define LPS_GEAR1_AMUTE_SW_MUTE__SWIRE_SW_MUTE_POS                                  2
#define LPS_GEAR1_AMUTE_SW_MUTE__SWIRE_SW_MUTE_WIDTH                                1
#define LPS_GEAR1_AMUTE_SW_MUTE__SWIRE_SW_MUTE_MASK                                 (0x1 << LPS_GEAR1_AMUTE_SW_MUTE__SWIRE_SW_MUTE_POS)
#define LPS_GEAR1_AMUTE_SW_MUTE__SWIRE_SW_MUTE_SET(x)                               (((x) & 0x1 ) << LPS_GEAR1_AMUTE_SW_MUTE__SWIRE_SW_MUTE_POS)
#define LPS_GEAR1_AMUTE_SW_MUTE__SWIRE_SW_MUTE_CLEAR                                (~LPS_GEAR1_AMUTE_SW_MUTE__SWIRE_SW_MUTE_MASK)
#define LPS_GEAR1_AMUTE_SW_MUTE__SWIRE_SW_MUTE_RESET                                0x0


/* Register GEAR1_G1_RWTC_CTRL0*/
#define LPS_GEAR1_G1_RWTC_CTRL0_OFFSET                                              0x80
#define LPS_GEAR1_G1_RWTC_CTRL0_SIZE                                                32
#define LPS_GEAR1_G1_RWTC_CTRL0_RESET                                               0xae90b604

/* Fields for register GEAR1_G1_RWTC_CTRL0 */

/* Field RF1P_HDE definitions */
#define LPS_GEAR1_G1_RWTC_CTRL0__RF1P_HDE_POS                                       0
#define LPS_GEAR1_G1_RWTC_CTRL0__RF1P_HDE_WIDTH                                     12
#define LPS_GEAR1_G1_RWTC_CTRL0__RF1P_HDE_MASK                                      (0xfff << LPS_GEAR1_G1_RWTC_CTRL0__RF1P_HDE_POS)
#define LPS_GEAR1_G1_RWTC_CTRL0__RF1P_HDE_SET(x)                                    (((x) & 0xfff ) << LPS_GEAR1_G1_RWTC_CTRL0__RF1P_HDE_POS)
#define LPS_GEAR1_G1_RWTC_CTRL0__RF1P_HDE_CLEAR                                     (~LPS_GEAR1_G1_RWTC_CTRL0__RF1P_HDE_MASK)
#define LPS_GEAR1_G1_RWTC_CTRL0__RF1P_HDE_RESET                                     0x604

/* Field ROM definitions */
#define LPS_GEAR1_G1_RWTC_CTRL0__ROM_POS                                            12
#define LPS_GEAR1_G1_RWTC_CTRL0__ROM_WIDTH                                          6
#define LPS_GEAR1_G1_RWTC_CTRL0__ROM_MASK                                           (0x3f << LPS_GEAR1_G1_RWTC_CTRL0__ROM_POS)
#define LPS_GEAR1_G1_RWTC_CTRL0__ROM_SET(x)                                         (((x) & 0x3f ) << LPS_GEAR1_G1_RWTC_CTRL0__ROM_POS)
#define LPS_GEAR1_G1_RWTC_CTRL0__ROM_CLEAR                                          (~LPS_GEAR1_G1_RWTC_CTRL0__ROM_MASK)
#define LPS_GEAR1_G1_RWTC_CTRL0__ROM_RESET                                          0xB

/* Field SRDP_HDE definitions */
#define LPS_GEAR1_G1_RWTC_CTRL0__SRDP_HDE_POS                                       18
#define LPS_GEAR1_G1_RWTC_CTRL0__SRDP_HDE_WIDTH                                     14
#define LPS_GEAR1_G1_RWTC_CTRL0__SRDP_HDE_MASK                                      (0x3fff << LPS_GEAR1_G1_RWTC_CTRL0__SRDP_HDE_POS)
#define LPS_GEAR1_G1_RWTC_CTRL0__SRDP_HDE_SET(x)                                    (((x) & 0x3fff ) << LPS_GEAR1_G1_RWTC_CTRL0__SRDP_HDE_POS)
#define LPS_GEAR1_G1_RWTC_CTRL0__SRDP_HDE_CLEAR                                     (~LPS_GEAR1_G1_RWTC_CTRL0__SRDP_HDE_MASK)
#define LPS_GEAR1_G1_RWTC_CTRL0__SRDP_HDE_RESET                                     0x2BA4


/* Register GEAR1_G1_RWTC_CTRL1*/
#define LPS_GEAR1_G1_RWTC_CTRL1_OFFSET                                              0x84
#define LPS_GEAR1_G1_RWTC_CTRL1_SIZE                                                32
#define LPS_GEAR1_G1_RWTC_CTRL1_RESET                                               0x2bc743

/* Fields for register GEAR1_G1_RWTC_CTRL1 */

/* Field SR1P_UHDE definitions */
#define LPS_GEAR1_G1_RWTC_CTRL1__SR1P_UHDE_POS                                      0
#define LPS_GEAR1_G1_RWTC_CTRL1__SR1P_UHDE_WIDTH                                    14
#define LPS_GEAR1_G1_RWTC_CTRL1__SR1P_UHDE_MASK                                     (0x3fff << LPS_GEAR1_G1_RWTC_CTRL1__SR1P_UHDE_POS)
#define LPS_GEAR1_G1_RWTC_CTRL1__SR1P_UHDE_SET(x)                                   (((x) & 0x3fff ) << LPS_GEAR1_G1_RWTC_CTRL1__SR1P_UHDE_POS)
#define LPS_GEAR1_G1_RWTC_CTRL1__SR1P_UHDE_CLEAR                                    (~LPS_GEAR1_G1_RWTC_CTRL1__SR1P_UHDE_MASK)
#define LPS_GEAR1_G1_RWTC_CTRL1__SR1P_UHDE_RESET                                    0x743

/* Field RF2P_HD2C definitions */
#define LPS_GEAR1_G1_RWTC_CTRL1__RF2P_HD2C_POS                                      14
#define LPS_GEAR1_G1_RWTC_CTRL1__RF2P_HD2C_WIDTH                                    11
#define LPS_GEAR1_G1_RWTC_CTRL1__RF2P_HD2C_MASK                                     (0x7ff << LPS_GEAR1_G1_RWTC_CTRL1__RF2P_HD2C_POS)
#define LPS_GEAR1_G1_RWTC_CTRL1__RF2P_HD2C_SET(x)                                   (((x) & 0x7ff ) << LPS_GEAR1_G1_RWTC_CTRL1__RF2P_HD2C_POS)
#define LPS_GEAR1_G1_RWTC_CTRL1__RF2P_HD2C_CLEAR                                    (~LPS_GEAR1_G1_RWTC_CTRL1__RF2P_HD2C_MASK)
#define LPS_GEAR1_G1_RWTC_CTRL1__RF2P_HD2C_RESET                                    0xAF


/* Register GEAR1_RWTC_UPDATE_CTRL*/
#define LPS_GEAR1_RWTC_UPDATE_CTRL_OFFSET                                           0x90
#define LPS_GEAR1_RWTC_UPDATE_CTRL_SIZE                                             32
#define LPS_GEAR1_RWTC_UPDATE_CTRL_RESET                                            0x1d

/* Fields for register GEAR1_RWTC_UPDATE_CTRL */

/* Field RWTC_FDTH_STATIC_EN definitions */
#define LPS_GEAR1_RWTC_UPDATE_CTRL__RWTC_FDTH_STATIC_EN_POS                         0
#define LPS_GEAR1_RWTC_UPDATE_CTRL__RWTC_FDTH_STATIC_EN_WIDTH                       1
#define LPS_GEAR1_RWTC_UPDATE_CTRL__RWTC_FDTH_STATIC_EN_MASK                        (0x1 << LPS_GEAR1_RWTC_UPDATE_CTRL__RWTC_FDTH_STATIC_EN_POS)
#define LPS_GEAR1_RWTC_UPDATE_CTRL__RWTC_FDTH_STATIC_EN_SET(x)                      (((x) & 0x1 ) << LPS_GEAR1_RWTC_UPDATE_CTRL__RWTC_FDTH_STATIC_EN_POS)
#define LPS_GEAR1_RWTC_UPDATE_CTRL__RWTC_FDTH_STATIC_EN_CLEAR                       (~LPS_GEAR1_RWTC_UPDATE_CTRL__RWTC_FDTH_STATIC_EN_MASK)
#define LPS_GEAR1_RWTC_UPDATE_CTRL__RWTC_FDTH_STATIC_EN_RESET                       0x1

/* Field UPDATE_RWTC definitions */
#define LPS_GEAR1_RWTC_UPDATE_CTRL__UPDATE_RWTC_POS                                 1
#define LPS_GEAR1_RWTC_UPDATE_CTRL__UPDATE_RWTC_WIDTH                               1
#define LPS_GEAR1_RWTC_UPDATE_CTRL__UPDATE_RWTC_MASK                                (0x1 << LPS_GEAR1_RWTC_UPDATE_CTRL__UPDATE_RWTC_POS)
#define LPS_GEAR1_RWTC_UPDATE_CTRL__UPDATE_RWTC_SET(x)                              (((x) & 0x1 ) << LPS_GEAR1_RWTC_UPDATE_CTRL__UPDATE_RWTC_POS)
#define LPS_GEAR1_RWTC_UPDATE_CTRL__UPDATE_RWTC_CLEAR                               (~LPS_GEAR1_RWTC_UPDATE_CTRL__UPDATE_RWTC_MASK)
#define LPS_GEAR1_RWTC_UPDATE_CTRL__UPDATE_RWTC_RESET                               0x0

/* Field BLK_RWTC_FDTH_EN definitions */
#define LPS_GEAR1_RWTC_UPDATE_CTRL__BLK_RWTC_FDTH_EN_POS                            2
#define LPS_GEAR1_RWTC_UPDATE_CTRL__BLK_RWTC_FDTH_EN_WIDTH                          3
#define LPS_GEAR1_RWTC_UPDATE_CTRL__BLK_RWTC_FDTH_EN_MASK                           (0x7 << LPS_GEAR1_RWTC_UPDATE_CTRL__BLK_RWTC_FDTH_EN_POS)
#define LPS_GEAR1_RWTC_UPDATE_CTRL__BLK_RWTC_FDTH_EN_SET(x)                         (((x) & 0x7 ) << LPS_GEAR1_RWTC_UPDATE_CTRL__BLK_RWTC_FDTH_EN_POS)
#define LPS_GEAR1_RWTC_UPDATE_CTRL__BLK_RWTC_FDTH_EN_CLEAR                          (~LPS_GEAR1_RWTC_UPDATE_CTRL__BLK_RWTC_FDTH_EN_MASK)
#define LPS_GEAR1_RWTC_UPDATE_CTRL__BLK_RWTC_FDTH_EN_RESET                          0x7


/* Register GEAR1_RWTC_UPDATE_STS*/
#define LPS_GEAR1_RWTC_UPDATE_STS_OFFSET                                            0x94
#define LPS_GEAR1_RWTC_UPDATE_STS_SIZE                                              32
#define LPS_GEAR1_RWTC_UPDATE_STS_RESET                                             0x0

/* Fields for register GEAR1_RWTC_UPDATE_STS */

/* Field RWTC_UPDATE_DONE definitions */
#define LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_POS                             0
#define LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_WIDTH                           1
#define LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_MASK                            (0x1 << LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_POS)
#define LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_SET(x)                          (((x) & 0x1 ) << LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_POS)
#define LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_CLEAR                           (~LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_MASK)
#define LPS_GEAR1_RWTC_UPDATE_STS__RWTC_UPDATE_DONE_RESET                           0x0


/* Register GEAR1_GEAR1_PINMUX_CNTL_BUS*/
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_OFFSET                                      0xC0
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_SIZE                                        32
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS_RESET                                       0x0

/* Fields for register GEAR1_GEAR1_PINMUX_CNTL_BUS */

/* Field I2C0_MS_SDA definitions */
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SDA_POS                            0
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SDA_WIDTH                          3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SDA_MASK                           (0x7 << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SDA_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SDA_SET(x)                         (((x) & 0x7 ) << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SDA_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SDA_CLEAR                          (~LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SDA_MASK)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SDA_RESET                          0x0

/* Field I2C0_MS_SCL definitions */
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SCL_POS                            3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SCL_WIDTH                          3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SCL_MASK                           (0x7 << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SCL_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SCL_SET(x)                         (((x) & 0x7 ) << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SCL_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SCL_CLEAR                          (~LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SCL_MASK)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__I2C0_MS_SCL_RESET                          0x0

/* Field CIU_D6 definitions */
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D6_POS                                 6
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D6_WIDTH                               3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D6_MASK                                (0x7 << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D6_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D6_SET(x)                              (((x) & 0x7 ) << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D6_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D6_CLEAR                               (~LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D6_MASK)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D6_RESET                               0x0

/* Field CIU_D7 definitions */
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D7_POS                                 9
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D7_WIDTH                               3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D7_MASK                                (0x7 << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D7_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D7_SET(x)                              (((x) & 0x7 ) << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D7_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D7_CLEAR                               (~LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D7_MASK)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__CIU_D7_RESET                               0x0

/* Field SPI_MSTR_MOSI definitions */
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MOSI_POS                          12
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MOSI_WIDTH                        3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MOSI_MASK                         (0x7 << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MOSI_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MOSI_SET(x)                       (((x) & 0x7 ) << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MOSI_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MOSI_CLEAR                        (~LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MOSI_MASK)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MOSI_RESET                        0x0

/* Field SPI_MSTR_CLK definitions */
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CLK_POS                           15
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CLK_WIDTH                         3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CLK_MASK                          (0x7 << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CLK_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CLK_SET(x)                        (((x) & 0x7 ) << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CLK_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CLK_CLEAR                         (~LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CLK_MASK)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CLK_RESET                         0x0

/* Field SPI_MSTR_CS definitions */
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CS_POS                            18
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CS_WIDTH                          3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CS_MASK                           (0x7 << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CS_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CS_SET(x)                         (((x) & 0x7 ) << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CS_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CS_CLEAR                          (~LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CS_MASK)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_CS_RESET                          0x0

/* Field SPI_MSTR_MISO definitions */
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MISO_POS                          21
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MISO_WIDTH                        3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MISO_MASK                         (0x7 << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MISO_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MISO_SET(x)                       (((x) & 0x7 ) << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MISO_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MISO_CLEAR                        (~LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MISO_MASK)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__SPI_MSTR_MISO_RESET                        0x0

/* Field JTAG_TMS definitions */
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TMS_POS                               24
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TMS_WIDTH                             3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TMS_MASK                              (0x7 << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TMS_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TMS_SET(x)                            (((x) & 0x7 ) << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TMS_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TMS_CLEAR                             (~LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TMS_MASK)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TMS_RESET                             0x0

/* Field JTAG_TCK definitions */
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TCK_POS                               27
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TCK_WIDTH                             3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TCK_MASK                              (0x7 << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TCK_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TCK_SET(x)                            (((x) & 0x7 ) << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TCK_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TCK_CLEAR                             (~LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TCK_MASK)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS__JTAG_TCK_RESET                             0x0


/* Register GEAR1_GEAR1_PINMUX_CNTL_BUS1*/
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1_OFFSET                                     0xC4
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1_SIZE                                       32
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1_RESET                                      0x0

/* Fields for register GEAR1_GEAR1_PINMUX_CNTL_BUS1 */

/* Field GPIO6 definitions */
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO6_POS                                 0
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO6_WIDTH                               3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO6_MASK                                (0x7 << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO6_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO6_SET(x)                              (((x) & 0x7 ) << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO6_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO6_CLEAR                               (~LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO6_MASK)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO6_RESET                               0x0

/* Field GPIO7 definitions */
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO7_POS                                 3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO7_WIDTH                               3
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO7_MASK                                (0x7 << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO7_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO7_SET(x)                              (((x) & 0x7 ) << LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO7_POS)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO7_CLEAR                               (~LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO7_MASK)
#define LPS_GEAR1_GEAR1_PINMUX_CNTL_BUS1__GPIO7_RESET                               0x0


/* Register GEAR1_I2C0_MS_SDACNTL*/
#define LPS_GEAR1_I2C0_MS_SDACNTL_OFFSET                                            0x100
#define LPS_GEAR1_I2C0_MS_SDACNTL_SIZE                                              32
#define LPS_GEAR1_I2C0_MS_SDACNTL_RESET                                             0x38

/* Fields for register GEAR1_I2C0_MS_SDACNTL */

/* Field DS0 definitions */
#define LPS_GEAR1_I2C0_MS_SDACNTL__DS0_POS                                          0
#define LPS_GEAR1_I2C0_MS_SDACNTL__DS0_WIDTH                                        1
#define LPS_GEAR1_I2C0_MS_SDACNTL__DS0_MASK                                         (0x1 << LPS_GEAR1_I2C0_MS_SDACNTL__DS0_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__DS0_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SDACNTL__DS0_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__DS0_CLEAR                                        (~LPS_GEAR1_I2C0_MS_SDACNTL__DS0_MASK)
#define LPS_GEAR1_I2C0_MS_SDACNTL__DS0_RESET                                        0x0

/* Field DS1 definitions */
#define LPS_GEAR1_I2C0_MS_SDACNTL__DS1_POS                                          1
#define LPS_GEAR1_I2C0_MS_SDACNTL__DS1_WIDTH                                        1
#define LPS_GEAR1_I2C0_MS_SDACNTL__DS1_MASK                                         (0x1 << LPS_GEAR1_I2C0_MS_SDACNTL__DS1_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__DS1_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SDACNTL__DS1_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__DS1_CLEAR                                        (~LPS_GEAR1_I2C0_MS_SDACNTL__DS1_MASK)
#define LPS_GEAR1_I2C0_MS_SDACNTL__DS1_RESET                                        0x0

/* Field HE definitions */
#define LPS_GEAR1_I2C0_MS_SDACNTL__HE_POS                                           2
#define LPS_GEAR1_I2C0_MS_SDACNTL__HE_WIDTH                                         1
#define LPS_GEAR1_I2C0_MS_SDACNTL__HE_MASK                                          (0x1 << LPS_GEAR1_I2C0_MS_SDACNTL__HE_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__HE_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SDACNTL__HE_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__HE_CLEAR                                         (~LPS_GEAR1_I2C0_MS_SDACNTL__HE_MASK)
#define LPS_GEAR1_I2C0_MS_SDACNTL__HE_RESET                                         0x0

/* Field IE definitions */
#define LPS_GEAR1_I2C0_MS_SDACNTL__IE_POS                                           3
#define LPS_GEAR1_I2C0_MS_SDACNTL__IE_WIDTH                                         1
#define LPS_GEAR1_I2C0_MS_SDACNTL__IE_MASK                                          (0x1 << LPS_GEAR1_I2C0_MS_SDACNTL__IE_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__IE_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SDACNTL__IE_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__IE_CLEAR                                         (~LPS_GEAR1_I2C0_MS_SDACNTL__IE_MASK)
#define LPS_GEAR1_I2C0_MS_SDACNTL__IE_RESET                                         0x1

/* Field PE definitions */
#define LPS_GEAR1_I2C0_MS_SDACNTL__PE_POS                                           4
#define LPS_GEAR1_I2C0_MS_SDACNTL__PE_WIDTH                                         1
#define LPS_GEAR1_I2C0_MS_SDACNTL__PE_MASK                                          (0x1 << LPS_GEAR1_I2C0_MS_SDACNTL__PE_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__PE_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SDACNTL__PE_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__PE_CLEAR                                         (~LPS_GEAR1_I2C0_MS_SDACNTL__PE_MASK)
#define LPS_GEAR1_I2C0_MS_SDACNTL__PE_RESET                                         0x1

/* Field PS definitions */
#define LPS_GEAR1_I2C0_MS_SDACNTL__PS_POS                                           5
#define LPS_GEAR1_I2C0_MS_SDACNTL__PS_WIDTH                                         1
#define LPS_GEAR1_I2C0_MS_SDACNTL__PS_MASK                                          (0x1 << LPS_GEAR1_I2C0_MS_SDACNTL__PS_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__PS_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SDACNTL__PS_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__PS_CLEAR                                         (~LPS_GEAR1_I2C0_MS_SDACNTL__PS_MASK)
#define LPS_GEAR1_I2C0_MS_SDACNTL__PS_RESET                                         0x1

/* Field SL definitions */
#define LPS_GEAR1_I2C0_MS_SDACNTL__SL_POS                                           6
#define LPS_GEAR1_I2C0_MS_SDACNTL__SL_WIDTH                                         1
#define LPS_GEAR1_I2C0_MS_SDACNTL__SL_MASK                                          (0x1 << LPS_GEAR1_I2C0_MS_SDACNTL__SL_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__SL_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SDACNTL__SL_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__SL_CLEAR                                         (~LPS_GEAR1_I2C0_MS_SDACNTL__SL_MASK)
#define LPS_GEAR1_I2C0_MS_SDACNTL__SL_RESET                                         0x0

/* Field ST0 definitions */
#define LPS_GEAR1_I2C0_MS_SDACNTL__ST0_POS                                          7
#define LPS_GEAR1_I2C0_MS_SDACNTL__ST0_WIDTH                                        1
#define LPS_GEAR1_I2C0_MS_SDACNTL__ST0_MASK                                         (0x1 << LPS_GEAR1_I2C0_MS_SDACNTL__ST0_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__ST0_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SDACNTL__ST0_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__ST0_CLEAR                                        (~LPS_GEAR1_I2C0_MS_SDACNTL__ST0_MASK)
#define LPS_GEAR1_I2C0_MS_SDACNTL__ST0_RESET                                        0x0

/* Field ST1 definitions */
#define LPS_GEAR1_I2C0_MS_SDACNTL__ST1_POS                                          8
#define LPS_GEAR1_I2C0_MS_SDACNTL__ST1_WIDTH                                        1
#define LPS_GEAR1_I2C0_MS_SDACNTL__ST1_MASK                                         (0x1 << LPS_GEAR1_I2C0_MS_SDACNTL__ST1_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__ST1_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SDACNTL__ST1_POS)
#define LPS_GEAR1_I2C0_MS_SDACNTL__ST1_CLEAR                                        (~LPS_GEAR1_I2C0_MS_SDACNTL__ST1_MASK)
#define LPS_GEAR1_I2C0_MS_SDACNTL__ST1_RESET                                        0x0


/* Register GEAR1_I2C0_MS_SCLCNTL*/
#define LPS_GEAR1_I2C0_MS_SCLCNTL_OFFSET                                            0x104
#define LPS_GEAR1_I2C0_MS_SCLCNTL_SIZE                                              32
#define LPS_GEAR1_I2C0_MS_SCLCNTL_RESET                                             0x38

/* Fields for register GEAR1_I2C0_MS_SCLCNTL */

/* Field DS0 definitions */
#define LPS_GEAR1_I2C0_MS_SCLCNTL__DS0_POS                                          0
#define LPS_GEAR1_I2C0_MS_SCLCNTL__DS0_WIDTH                                        1
#define LPS_GEAR1_I2C0_MS_SCLCNTL__DS0_MASK                                         (0x1 << LPS_GEAR1_I2C0_MS_SCLCNTL__DS0_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__DS0_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SCLCNTL__DS0_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__DS0_CLEAR                                        (~LPS_GEAR1_I2C0_MS_SCLCNTL__DS0_MASK)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__DS0_RESET                                        0x0

/* Field DS1 definitions */
#define LPS_GEAR1_I2C0_MS_SCLCNTL__DS1_POS                                          1
#define LPS_GEAR1_I2C0_MS_SCLCNTL__DS1_WIDTH                                        1
#define LPS_GEAR1_I2C0_MS_SCLCNTL__DS1_MASK                                         (0x1 << LPS_GEAR1_I2C0_MS_SCLCNTL__DS1_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__DS1_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SCLCNTL__DS1_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__DS1_CLEAR                                        (~LPS_GEAR1_I2C0_MS_SCLCNTL__DS1_MASK)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__DS1_RESET                                        0x0

/* Field HE definitions */
#define LPS_GEAR1_I2C0_MS_SCLCNTL__HE_POS                                           2
#define LPS_GEAR1_I2C0_MS_SCLCNTL__HE_WIDTH                                         1
#define LPS_GEAR1_I2C0_MS_SCLCNTL__HE_MASK                                          (0x1 << LPS_GEAR1_I2C0_MS_SCLCNTL__HE_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__HE_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SCLCNTL__HE_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__HE_CLEAR                                         (~LPS_GEAR1_I2C0_MS_SCLCNTL__HE_MASK)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__HE_RESET                                         0x0

/* Field IE definitions */
#define LPS_GEAR1_I2C0_MS_SCLCNTL__IE_POS                                           3
#define LPS_GEAR1_I2C0_MS_SCLCNTL__IE_WIDTH                                         1
#define LPS_GEAR1_I2C0_MS_SCLCNTL__IE_MASK                                          (0x1 << LPS_GEAR1_I2C0_MS_SCLCNTL__IE_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__IE_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SCLCNTL__IE_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__IE_CLEAR                                         (~LPS_GEAR1_I2C0_MS_SCLCNTL__IE_MASK)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__IE_RESET                                         0x1

/* Field PE definitions */
#define LPS_GEAR1_I2C0_MS_SCLCNTL__PE_POS                                           4
#define LPS_GEAR1_I2C0_MS_SCLCNTL__PE_WIDTH                                         1
#define LPS_GEAR1_I2C0_MS_SCLCNTL__PE_MASK                                          (0x1 << LPS_GEAR1_I2C0_MS_SCLCNTL__PE_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__PE_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SCLCNTL__PE_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__PE_CLEAR                                         (~LPS_GEAR1_I2C0_MS_SCLCNTL__PE_MASK)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__PE_RESET                                         0x1

/* Field PS definitions */
#define LPS_GEAR1_I2C0_MS_SCLCNTL__PS_POS                                           5
#define LPS_GEAR1_I2C0_MS_SCLCNTL__PS_WIDTH                                         1
#define LPS_GEAR1_I2C0_MS_SCLCNTL__PS_MASK                                          (0x1 << LPS_GEAR1_I2C0_MS_SCLCNTL__PS_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__PS_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SCLCNTL__PS_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__PS_CLEAR                                         (~LPS_GEAR1_I2C0_MS_SCLCNTL__PS_MASK)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__PS_RESET                                         0x1

/* Field SL definitions */
#define LPS_GEAR1_I2C0_MS_SCLCNTL__SL_POS                                           6
#define LPS_GEAR1_I2C0_MS_SCLCNTL__SL_WIDTH                                         1
#define LPS_GEAR1_I2C0_MS_SCLCNTL__SL_MASK                                          (0x1 << LPS_GEAR1_I2C0_MS_SCLCNTL__SL_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__SL_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SCLCNTL__SL_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__SL_CLEAR                                         (~LPS_GEAR1_I2C0_MS_SCLCNTL__SL_MASK)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__SL_RESET                                         0x0

/* Field ST0 definitions */
#define LPS_GEAR1_I2C0_MS_SCLCNTL__ST0_POS                                          7
#define LPS_GEAR1_I2C0_MS_SCLCNTL__ST0_WIDTH                                        1
#define LPS_GEAR1_I2C0_MS_SCLCNTL__ST0_MASK                                         (0x1 << LPS_GEAR1_I2C0_MS_SCLCNTL__ST0_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__ST0_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SCLCNTL__ST0_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__ST0_CLEAR                                        (~LPS_GEAR1_I2C0_MS_SCLCNTL__ST0_MASK)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__ST0_RESET                                        0x0

/* Field ST1 definitions */
#define LPS_GEAR1_I2C0_MS_SCLCNTL__ST1_POS                                          8
#define LPS_GEAR1_I2C0_MS_SCLCNTL__ST1_WIDTH                                        1
#define LPS_GEAR1_I2C0_MS_SCLCNTL__ST1_MASK                                         (0x1 << LPS_GEAR1_I2C0_MS_SCLCNTL__ST1_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__ST1_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_I2C0_MS_SCLCNTL__ST1_POS)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__ST1_CLEAR                                        (~LPS_GEAR1_I2C0_MS_SCLCNTL__ST1_MASK)
#define LPS_GEAR1_I2C0_MS_SCLCNTL__ST1_RESET                                        0x0


/* Register GEAR1_CIU_D6CNTL*/
#define LPS_GEAR1_CIU_D6CNTL_OFFSET                                                 0x108
#define LPS_GEAR1_CIU_D6CNTL_SIZE                                                   32
#define LPS_GEAR1_CIU_D6CNTL_RESET                                                  0x8

/* Fields for register GEAR1_CIU_D6CNTL */

/* Field DS0 definitions */
#define LPS_GEAR1_CIU_D6CNTL__DS0_POS                                               0
#define LPS_GEAR1_CIU_D6CNTL__DS0_WIDTH                                             1
#define LPS_GEAR1_CIU_D6CNTL__DS0_MASK                                              (0x1 << LPS_GEAR1_CIU_D6CNTL__DS0_POS)
#define LPS_GEAR1_CIU_D6CNTL__DS0_SET(x)                                            (((x) & 0x1 ) << LPS_GEAR1_CIU_D6CNTL__DS0_POS)
#define LPS_GEAR1_CIU_D6CNTL__DS0_CLEAR                                             (~LPS_GEAR1_CIU_D6CNTL__DS0_MASK)
#define LPS_GEAR1_CIU_D6CNTL__DS0_RESET                                             0x0

/* Field DS1 definitions */
#define LPS_GEAR1_CIU_D6CNTL__DS1_POS                                               1
#define LPS_GEAR1_CIU_D6CNTL__DS1_WIDTH                                             1
#define LPS_GEAR1_CIU_D6CNTL__DS1_MASK                                              (0x1 << LPS_GEAR1_CIU_D6CNTL__DS1_POS)
#define LPS_GEAR1_CIU_D6CNTL__DS1_SET(x)                                            (((x) & 0x1 ) << LPS_GEAR1_CIU_D6CNTL__DS1_POS)
#define LPS_GEAR1_CIU_D6CNTL__DS1_CLEAR                                             (~LPS_GEAR1_CIU_D6CNTL__DS1_MASK)
#define LPS_GEAR1_CIU_D6CNTL__DS1_RESET                                             0x0

/* Field HE definitions */
#define LPS_GEAR1_CIU_D6CNTL__HE_POS                                                2
#define LPS_GEAR1_CIU_D6CNTL__HE_WIDTH                                              1
#define LPS_GEAR1_CIU_D6CNTL__HE_MASK                                               (0x1 << LPS_GEAR1_CIU_D6CNTL__HE_POS)
#define LPS_GEAR1_CIU_D6CNTL__HE_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_CIU_D6CNTL__HE_POS)
#define LPS_GEAR1_CIU_D6CNTL__HE_CLEAR                                              (~LPS_GEAR1_CIU_D6CNTL__HE_MASK)
#define LPS_GEAR1_CIU_D6CNTL__HE_RESET                                              0x0

/* Field IE definitions */
#define LPS_GEAR1_CIU_D6CNTL__IE_POS                                                3
#define LPS_GEAR1_CIU_D6CNTL__IE_WIDTH                                              1
#define LPS_GEAR1_CIU_D6CNTL__IE_MASK                                               (0x1 << LPS_GEAR1_CIU_D6CNTL__IE_POS)
#define LPS_GEAR1_CIU_D6CNTL__IE_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_CIU_D6CNTL__IE_POS)
#define LPS_GEAR1_CIU_D6CNTL__IE_CLEAR                                              (~LPS_GEAR1_CIU_D6CNTL__IE_MASK)
#define LPS_GEAR1_CIU_D6CNTL__IE_RESET                                              0x1

/* Field PE definitions */
#define LPS_GEAR1_CIU_D6CNTL__PE_POS                                                4
#define LPS_GEAR1_CIU_D6CNTL__PE_WIDTH                                              1
#define LPS_GEAR1_CIU_D6CNTL__PE_MASK                                               (0x1 << LPS_GEAR1_CIU_D6CNTL__PE_POS)
#define LPS_GEAR1_CIU_D6CNTL__PE_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_CIU_D6CNTL__PE_POS)
#define LPS_GEAR1_CIU_D6CNTL__PE_CLEAR                                              (~LPS_GEAR1_CIU_D6CNTL__PE_MASK)
#define LPS_GEAR1_CIU_D6CNTL__PE_RESET                                              0x0

/* Field PS definitions */
#define LPS_GEAR1_CIU_D6CNTL__PS_POS                                                5
#define LPS_GEAR1_CIU_D6CNTL__PS_WIDTH                                              1
#define LPS_GEAR1_CIU_D6CNTL__PS_MASK                                               (0x1 << LPS_GEAR1_CIU_D6CNTL__PS_POS)
#define LPS_GEAR1_CIU_D6CNTL__PS_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_CIU_D6CNTL__PS_POS)
#define LPS_GEAR1_CIU_D6CNTL__PS_CLEAR                                              (~LPS_GEAR1_CIU_D6CNTL__PS_MASK)
#define LPS_GEAR1_CIU_D6CNTL__PS_RESET                                              0x0

/* Field SL definitions */
#define LPS_GEAR1_CIU_D6CNTL__SL_POS                                                6
#define LPS_GEAR1_CIU_D6CNTL__SL_WIDTH                                              1
#define LPS_GEAR1_CIU_D6CNTL__SL_MASK                                               (0x1 << LPS_GEAR1_CIU_D6CNTL__SL_POS)
#define LPS_GEAR1_CIU_D6CNTL__SL_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_CIU_D6CNTL__SL_POS)
#define LPS_GEAR1_CIU_D6CNTL__SL_CLEAR                                              (~LPS_GEAR1_CIU_D6CNTL__SL_MASK)
#define LPS_GEAR1_CIU_D6CNTL__SL_RESET                                              0x0

/* Field ST0 definitions */
#define LPS_GEAR1_CIU_D6CNTL__ST0_POS                                               7
#define LPS_GEAR1_CIU_D6CNTL__ST0_WIDTH                                             1
#define LPS_GEAR1_CIU_D6CNTL__ST0_MASK                                              (0x1 << LPS_GEAR1_CIU_D6CNTL__ST0_POS)
#define LPS_GEAR1_CIU_D6CNTL__ST0_SET(x)                                            (((x) & 0x1 ) << LPS_GEAR1_CIU_D6CNTL__ST0_POS)
#define LPS_GEAR1_CIU_D6CNTL__ST0_CLEAR                                             (~LPS_GEAR1_CIU_D6CNTL__ST0_MASK)
#define LPS_GEAR1_CIU_D6CNTL__ST0_RESET                                             0x0

/* Field ST1 definitions */
#define LPS_GEAR1_CIU_D6CNTL__ST1_POS                                               8
#define LPS_GEAR1_CIU_D6CNTL__ST1_WIDTH                                             1
#define LPS_GEAR1_CIU_D6CNTL__ST1_MASK                                              (0x1 << LPS_GEAR1_CIU_D6CNTL__ST1_POS)
#define LPS_GEAR1_CIU_D6CNTL__ST1_SET(x)                                            (((x) & 0x1 ) << LPS_GEAR1_CIU_D6CNTL__ST1_POS)
#define LPS_GEAR1_CIU_D6CNTL__ST1_CLEAR                                             (~LPS_GEAR1_CIU_D6CNTL__ST1_MASK)
#define LPS_GEAR1_CIU_D6CNTL__ST1_RESET                                             0x0


/* Register GEAR1_CIU_D7CNTL*/
#define LPS_GEAR1_CIU_D7CNTL_OFFSET                                                 0x10C
#define LPS_GEAR1_CIU_D7CNTL_SIZE                                                   32
#define LPS_GEAR1_CIU_D7CNTL_RESET                                                  0x8

/* Fields for register GEAR1_CIU_D7CNTL */

/* Field DS0 definitions */
#define LPS_GEAR1_CIU_D7CNTL__DS0_POS                                               0
#define LPS_GEAR1_CIU_D7CNTL__DS0_WIDTH                                             1
#define LPS_GEAR1_CIU_D7CNTL__DS0_MASK                                              (0x1 << LPS_GEAR1_CIU_D7CNTL__DS0_POS)
#define LPS_GEAR1_CIU_D7CNTL__DS0_SET(x)                                            (((x) & 0x1 ) << LPS_GEAR1_CIU_D7CNTL__DS0_POS)
#define LPS_GEAR1_CIU_D7CNTL__DS0_CLEAR                                             (~LPS_GEAR1_CIU_D7CNTL__DS0_MASK)
#define LPS_GEAR1_CIU_D7CNTL__DS0_RESET                                             0x0

/* Field DS1 definitions */
#define LPS_GEAR1_CIU_D7CNTL__DS1_POS                                               1
#define LPS_GEAR1_CIU_D7CNTL__DS1_WIDTH                                             1
#define LPS_GEAR1_CIU_D7CNTL__DS1_MASK                                              (0x1 << LPS_GEAR1_CIU_D7CNTL__DS1_POS)
#define LPS_GEAR1_CIU_D7CNTL__DS1_SET(x)                                            (((x) & 0x1 ) << LPS_GEAR1_CIU_D7CNTL__DS1_POS)
#define LPS_GEAR1_CIU_D7CNTL__DS1_CLEAR                                             (~LPS_GEAR1_CIU_D7CNTL__DS1_MASK)
#define LPS_GEAR1_CIU_D7CNTL__DS1_RESET                                             0x0

/* Field HE definitions */
#define LPS_GEAR1_CIU_D7CNTL__HE_POS                                                2
#define LPS_GEAR1_CIU_D7CNTL__HE_WIDTH                                              1
#define LPS_GEAR1_CIU_D7CNTL__HE_MASK                                               (0x1 << LPS_GEAR1_CIU_D7CNTL__HE_POS)
#define LPS_GEAR1_CIU_D7CNTL__HE_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_CIU_D7CNTL__HE_POS)
#define LPS_GEAR1_CIU_D7CNTL__HE_CLEAR                                              (~LPS_GEAR1_CIU_D7CNTL__HE_MASK)
#define LPS_GEAR1_CIU_D7CNTL__HE_RESET                                              0x0

/* Field IE definitions */
#define LPS_GEAR1_CIU_D7CNTL__IE_POS                                                3
#define LPS_GEAR1_CIU_D7CNTL__IE_WIDTH                                              1
#define LPS_GEAR1_CIU_D7CNTL__IE_MASK                                               (0x1 << LPS_GEAR1_CIU_D7CNTL__IE_POS)
#define LPS_GEAR1_CIU_D7CNTL__IE_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_CIU_D7CNTL__IE_POS)
#define LPS_GEAR1_CIU_D7CNTL__IE_CLEAR                                              (~LPS_GEAR1_CIU_D7CNTL__IE_MASK)
#define LPS_GEAR1_CIU_D7CNTL__IE_RESET                                              0x1

/* Field PE definitions */
#define LPS_GEAR1_CIU_D7CNTL__PE_POS                                                4
#define LPS_GEAR1_CIU_D7CNTL__PE_WIDTH                                              1
#define LPS_GEAR1_CIU_D7CNTL__PE_MASK                                               (0x1 << LPS_GEAR1_CIU_D7CNTL__PE_POS)
#define LPS_GEAR1_CIU_D7CNTL__PE_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_CIU_D7CNTL__PE_POS)
#define LPS_GEAR1_CIU_D7CNTL__PE_CLEAR                                              (~LPS_GEAR1_CIU_D7CNTL__PE_MASK)
#define LPS_GEAR1_CIU_D7CNTL__PE_RESET                                              0x0

/* Field PS definitions */
#define LPS_GEAR1_CIU_D7CNTL__PS_POS                                                5
#define LPS_GEAR1_CIU_D7CNTL__PS_WIDTH                                              1
#define LPS_GEAR1_CIU_D7CNTL__PS_MASK                                               (0x1 << LPS_GEAR1_CIU_D7CNTL__PS_POS)
#define LPS_GEAR1_CIU_D7CNTL__PS_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_CIU_D7CNTL__PS_POS)
#define LPS_GEAR1_CIU_D7CNTL__PS_CLEAR                                              (~LPS_GEAR1_CIU_D7CNTL__PS_MASK)
#define LPS_GEAR1_CIU_D7CNTL__PS_RESET                                              0x0

/* Field SL definitions */
#define LPS_GEAR1_CIU_D7CNTL__SL_POS                                                6
#define LPS_GEAR1_CIU_D7CNTL__SL_WIDTH                                              1
#define LPS_GEAR1_CIU_D7CNTL__SL_MASK                                               (0x1 << LPS_GEAR1_CIU_D7CNTL__SL_POS)
#define LPS_GEAR1_CIU_D7CNTL__SL_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_CIU_D7CNTL__SL_POS)
#define LPS_GEAR1_CIU_D7CNTL__SL_CLEAR                                              (~LPS_GEAR1_CIU_D7CNTL__SL_MASK)
#define LPS_GEAR1_CIU_D7CNTL__SL_RESET                                              0x0

/* Field ST0 definitions */
#define LPS_GEAR1_CIU_D7CNTL__ST0_POS                                               7
#define LPS_GEAR1_CIU_D7CNTL__ST0_WIDTH                                             1
#define LPS_GEAR1_CIU_D7CNTL__ST0_MASK                                              (0x1 << LPS_GEAR1_CIU_D7CNTL__ST0_POS)
#define LPS_GEAR1_CIU_D7CNTL__ST0_SET(x)                                            (((x) & 0x1 ) << LPS_GEAR1_CIU_D7CNTL__ST0_POS)
#define LPS_GEAR1_CIU_D7CNTL__ST0_CLEAR                                             (~LPS_GEAR1_CIU_D7CNTL__ST0_MASK)
#define LPS_GEAR1_CIU_D7CNTL__ST0_RESET                                             0x0

/* Field ST1 definitions */
#define LPS_GEAR1_CIU_D7CNTL__ST1_POS                                               8
#define LPS_GEAR1_CIU_D7CNTL__ST1_WIDTH                                             1
#define LPS_GEAR1_CIU_D7CNTL__ST1_MASK                                              (0x1 << LPS_GEAR1_CIU_D7CNTL__ST1_POS)
#define LPS_GEAR1_CIU_D7CNTL__ST1_SET(x)                                            (((x) & 0x1 ) << LPS_GEAR1_CIU_D7CNTL__ST1_POS)
#define LPS_GEAR1_CIU_D7CNTL__ST1_CLEAR                                             (~LPS_GEAR1_CIU_D7CNTL__ST1_MASK)
#define LPS_GEAR1_CIU_D7CNTL__ST1_RESET                                             0x0


/* Register GEAR1_SPI_MSTR_MOSICNTL*/
#define LPS_GEAR1_SPI_MSTR_MOSICNTL_OFFSET                                          0x110
#define LPS_GEAR1_SPI_MSTR_MOSICNTL_SIZE                                            32
#define LPS_GEAR1_SPI_MSTR_MOSICNTL_RESET                                           0x38

/* Fields for register GEAR1_SPI_MSTR_MOSICNTL */

/* Field DS0 definitions */
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__DS0_POS                                        0
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__DS0_WIDTH                                      1
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__DS0_MASK                                       (0x1 << LPS_GEAR1_SPI_MSTR_MOSICNTL__DS0_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__DS0_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MOSICNTL__DS0_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__DS0_CLEAR                                      (~LPS_GEAR1_SPI_MSTR_MOSICNTL__DS0_MASK)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__DS0_RESET                                      0x0

/* Field DS1 definitions */
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__DS1_POS                                        1
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__DS1_WIDTH                                      1
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__DS1_MASK                                       (0x1 << LPS_GEAR1_SPI_MSTR_MOSICNTL__DS1_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__DS1_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MOSICNTL__DS1_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__DS1_CLEAR                                      (~LPS_GEAR1_SPI_MSTR_MOSICNTL__DS1_MASK)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__DS1_RESET                                      0x0

/* Field HE definitions */
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__HE_POS                                         2
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__HE_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__HE_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_MOSICNTL__HE_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__HE_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MOSICNTL__HE_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__HE_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_MOSICNTL__HE_MASK)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__HE_RESET                                       0x0

/* Field IE definitions */
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__IE_POS                                         3
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__IE_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__IE_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_MOSICNTL__IE_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__IE_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MOSICNTL__IE_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__IE_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_MOSICNTL__IE_MASK)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__IE_RESET                                       0x1

/* Field PE definitions */
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__PE_POS                                         4
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__PE_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__PE_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_MOSICNTL__PE_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__PE_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MOSICNTL__PE_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__PE_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_MOSICNTL__PE_MASK)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__PE_RESET                                       0x1

/* Field PS definitions */
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__PS_POS                                         5
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__PS_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__PS_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_MOSICNTL__PS_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__PS_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MOSICNTL__PS_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__PS_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_MOSICNTL__PS_MASK)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__PS_RESET                                       0x1

/* Field SL definitions */
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__SL_POS                                         6
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__SL_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__SL_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_MOSICNTL__SL_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__SL_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MOSICNTL__SL_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__SL_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_MOSICNTL__SL_MASK)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__SL_RESET                                       0x0

/* Field ST0 definitions */
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__ST0_POS                                        7
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__ST0_WIDTH                                      1
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__ST0_MASK                                       (0x1 << LPS_GEAR1_SPI_MSTR_MOSICNTL__ST0_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__ST0_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MOSICNTL__ST0_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__ST0_CLEAR                                      (~LPS_GEAR1_SPI_MSTR_MOSICNTL__ST0_MASK)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__ST0_RESET                                      0x0

/* Field ST1 definitions */
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__ST1_POS                                        8
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__ST1_WIDTH                                      1
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__ST1_MASK                                       (0x1 << LPS_GEAR1_SPI_MSTR_MOSICNTL__ST1_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__ST1_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MOSICNTL__ST1_POS)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__ST1_CLEAR                                      (~LPS_GEAR1_SPI_MSTR_MOSICNTL__ST1_MASK)
#define LPS_GEAR1_SPI_MSTR_MOSICNTL__ST1_RESET                                      0x0


/* Register GEAR1_SPI_MSTR_CLKCNTL*/
#define LPS_GEAR1_SPI_MSTR_CLKCNTL_OFFSET                                           0x114
#define LPS_GEAR1_SPI_MSTR_CLKCNTL_SIZE                                             32
#define LPS_GEAR1_SPI_MSTR_CLKCNTL_RESET                                            0x8

/* Fields for register GEAR1_SPI_MSTR_CLKCNTL */

/* Field DS0 definitions */
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__DS0_POS                                         0
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__DS0_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__DS0_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_CLKCNTL__DS0_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__DS0_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CLKCNTL__DS0_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__DS0_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_CLKCNTL__DS0_MASK)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__DS0_RESET                                       0x0

/* Field DS1 definitions */
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__DS1_POS                                         1
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__DS1_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__DS1_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_CLKCNTL__DS1_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__DS1_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CLKCNTL__DS1_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__DS1_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_CLKCNTL__DS1_MASK)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__DS1_RESET                                       0x0

/* Field HE definitions */
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__HE_POS                                          2
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__HE_WIDTH                                        1
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__HE_MASK                                         (0x1 << LPS_GEAR1_SPI_MSTR_CLKCNTL__HE_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__HE_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CLKCNTL__HE_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__HE_CLEAR                                        (~LPS_GEAR1_SPI_MSTR_CLKCNTL__HE_MASK)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__HE_RESET                                        0x0

/* Field IE definitions */
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__IE_POS                                          3
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__IE_WIDTH                                        1
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__IE_MASK                                         (0x1 << LPS_GEAR1_SPI_MSTR_CLKCNTL__IE_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__IE_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CLKCNTL__IE_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__IE_CLEAR                                        (~LPS_GEAR1_SPI_MSTR_CLKCNTL__IE_MASK)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__IE_RESET                                        0x1

/* Field PE definitions */
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__PE_POS                                          4
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__PE_WIDTH                                        1
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__PE_MASK                                         (0x1 << LPS_GEAR1_SPI_MSTR_CLKCNTL__PE_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__PE_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CLKCNTL__PE_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__PE_CLEAR                                        (~LPS_GEAR1_SPI_MSTR_CLKCNTL__PE_MASK)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__PE_RESET                                        0x0

/* Field PS definitions */
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__PS_POS                                          5
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__PS_WIDTH                                        1
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__PS_MASK                                         (0x1 << LPS_GEAR1_SPI_MSTR_CLKCNTL__PS_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__PS_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CLKCNTL__PS_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__PS_CLEAR                                        (~LPS_GEAR1_SPI_MSTR_CLKCNTL__PS_MASK)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__PS_RESET                                        0x0

/* Field SL definitions */
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__SL_POS                                          6
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__SL_WIDTH                                        1
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__SL_MASK                                         (0x1 << LPS_GEAR1_SPI_MSTR_CLKCNTL__SL_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__SL_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CLKCNTL__SL_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__SL_CLEAR                                        (~LPS_GEAR1_SPI_MSTR_CLKCNTL__SL_MASK)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__SL_RESET                                        0x0

/* Field ST0 definitions */
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__ST0_POS                                         7
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__ST0_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__ST0_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_CLKCNTL__ST0_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__ST0_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CLKCNTL__ST0_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__ST0_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_CLKCNTL__ST0_MASK)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__ST0_RESET                                       0x0

/* Field ST1 definitions */
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__ST1_POS                                         8
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__ST1_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__ST1_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_CLKCNTL__ST1_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__ST1_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CLKCNTL__ST1_POS)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__ST1_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_CLKCNTL__ST1_MASK)
#define LPS_GEAR1_SPI_MSTR_CLKCNTL__ST1_RESET                                       0x0


/* Register GEAR1_SPI_MSTR_CSCNTL*/
#define LPS_GEAR1_SPI_MSTR_CSCNTL_OFFSET                                            0x118
#define LPS_GEAR1_SPI_MSTR_CSCNTL_SIZE                                              32
#define LPS_GEAR1_SPI_MSTR_CSCNTL_RESET                                             0x8

/* Fields for register GEAR1_SPI_MSTR_CSCNTL */

/* Field DS0 definitions */
#define LPS_GEAR1_SPI_MSTR_CSCNTL__DS0_POS                                          0
#define LPS_GEAR1_SPI_MSTR_CSCNTL__DS0_WIDTH                                        1
#define LPS_GEAR1_SPI_MSTR_CSCNTL__DS0_MASK                                         (0x1 << LPS_GEAR1_SPI_MSTR_CSCNTL__DS0_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__DS0_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CSCNTL__DS0_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__DS0_CLEAR                                        (~LPS_GEAR1_SPI_MSTR_CSCNTL__DS0_MASK)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__DS0_RESET                                        0x0

/* Field DS1 definitions */
#define LPS_GEAR1_SPI_MSTR_CSCNTL__DS1_POS                                          1
#define LPS_GEAR1_SPI_MSTR_CSCNTL__DS1_WIDTH                                        1
#define LPS_GEAR1_SPI_MSTR_CSCNTL__DS1_MASK                                         (0x1 << LPS_GEAR1_SPI_MSTR_CSCNTL__DS1_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__DS1_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CSCNTL__DS1_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__DS1_CLEAR                                        (~LPS_GEAR1_SPI_MSTR_CSCNTL__DS1_MASK)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__DS1_RESET                                        0x0

/* Field HE definitions */
#define LPS_GEAR1_SPI_MSTR_CSCNTL__HE_POS                                           2
#define LPS_GEAR1_SPI_MSTR_CSCNTL__HE_WIDTH                                         1
#define LPS_GEAR1_SPI_MSTR_CSCNTL__HE_MASK                                          (0x1 << LPS_GEAR1_SPI_MSTR_CSCNTL__HE_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__HE_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CSCNTL__HE_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__HE_CLEAR                                         (~LPS_GEAR1_SPI_MSTR_CSCNTL__HE_MASK)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__HE_RESET                                         0x0

/* Field IE definitions */
#define LPS_GEAR1_SPI_MSTR_CSCNTL__IE_POS                                           3
#define LPS_GEAR1_SPI_MSTR_CSCNTL__IE_WIDTH                                         1
#define LPS_GEAR1_SPI_MSTR_CSCNTL__IE_MASK                                          (0x1 << LPS_GEAR1_SPI_MSTR_CSCNTL__IE_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__IE_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CSCNTL__IE_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__IE_CLEAR                                         (~LPS_GEAR1_SPI_MSTR_CSCNTL__IE_MASK)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__IE_RESET                                         0x1

/* Field PE definitions */
#define LPS_GEAR1_SPI_MSTR_CSCNTL__PE_POS                                           4
#define LPS_GEAR1_SPI_MSTR_CSCNTL__PE_WIDTH                                         1
#define LPS_GEAR1_SPI_MSTR_CSCNTL__PE_MASK                                          (0x1 << LPS_GEAR1_SPI_MSTR_CSCNTL__PE_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__PE_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CSCNTL__PE_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__PE_CLEAR                                         (~LPS_GEAR1_SPI_MSTR_CSCNTL__PE_MASK)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__PE_RESET                                         0x0

/* Field PS definitions */
#define LPS_GEAR1_SPI_MSTR_CSCNTL__PS_POS                                           5
#define LPS_GEAR1_SPI_MSTR_CSCNTL__PS_WIDTH                                         1
#define LPS_GEAR1_SPI_MSTR_CSCNTL__PS_MASK                                          (0x1 << LPS_GEAR1_SPI_MSTR_CSCNTL__PS_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__PS_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CSCNTL__PS_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__PS_CLEAR                                         (~LPS_GEAR1_SPI_MSTR_CSCNTL__PS_MASK)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__PS_RESET                                         0x0

/* Field SL definitions */
#define LPS_GEAR1_SPI_MSTR_CSCNTL__SL_POS                                           6
#define LPS_GEAR1_SPI_MSTR_CSCNTL__SL_WIDTH                                         1
#define LPS_GEAR1_SPI_MSTR_CSCNTL__SL_MASK                                          (0x1 << LPS_GEAR1_SPI_MSTR_CSCNTL__SL_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__SL_SET(x)                                        (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CSCNTL__SL_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__SL_CLEAR                                         (~LPS_GEAR1_SPI_MSTR_CSCNTL__SL_MASK)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__SL_RESET                                         0x0

/* Field ST0 definitions */
#define LPS_GEAR1_SPI_MSTR_CSCNTL__ST0_POS                                          7
#define LPS_GEAR1_SPI_MSTR_CSCNTL__ST0_WIDTH                                        1
#define LPS_GEAR1_SPI_MSTR_CSCNTL__ST0_MASK                                         (0x1 << LPS_GEAR1_SPI_MSTR_CSCNTL__ST0_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__ST0_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CSCNTL__ST0_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__ST0_CLEAR                                        (~LPS_GEAR1_SPI_MSTR_CSCNTL__ST0_MASK)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__ST0_RESET                                        0x0

/* Field ST1 definitions */
#define LPS_GEAR1_SPI_MSTR_CSCNTL__ST1_POS                                          8
#define LPS_GEAR1_SPI_MSTR_CSCNTL__ST1_WIDTH                                        1
#define LPS_GEAR1_SPI_MSTR_CSCNTL__ST1_MASK                                         (0x1 << LPS_GEAR1_SPI_MSTR_CSCNTL__ST1_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__ST1_SET(x)                                       (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_CSCNTL__ST1_POS)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__ST1_CLEAR                                        (~LPS_GEAR1_SPI_MSTR_CSCNTL__ST1_MASK)
#define LPS_GEAR1_SPI_MSTR_CSCNTL__ST1_RESET                                        0x0


/* Register GEAR1_SPI_MSTR_MISOCNTL*/
#define LPS_GEAR1_SPI_MSTR_MISOCNTL_OFFSET                                          0x11C
#define LPS_GEAR1_SPI_MSTR_MISOCNTL_SIZE                                            32
#define LPS_GEAR1_SPI_MSTR_MISOCNTL_RESET                                           0x38

/* Fields for register GEAR1_SPI_MSTR_MISOCNTL */

/* Field DS0 definitions */
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__DS0_POS                                        0
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__DS0_WIDTH                                      1
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__DS0_MASK                                       (0x1 << LPS_GEAR1_SPI_MSTR_MISOCNTL__DS0_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__DS0_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MISOCNTL__DS0_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__DS0_CLEAR                                      (~LPS_GEAR1_SPI_MSTR_MISOCNTL__DS0_MASK)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__DS0_RESET                                      0x0

/* Field DS1 definitions */
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__DS1_POS                                        1
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__DS1_WIDTH                                      1
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__DS1_MASK                                       (0x1 << LPS_GEAR1_SPI_MSTR_MISOCNTL__DS1_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__DS1_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MISOCNTL__DS1_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__DS1_CLEAR                                      (~LPS_GEAR1_SPI_MSTR_MISOCNTL__DS1_MASK)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__DS1_RESET                                      0x0

/* Field HE definitions */
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__HE_POS                                         2
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__HE_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__HE_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_MISOCNTL__HE_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__HE_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MISOCNTL__HE_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__HE_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_MISOCNTL__HE_MASK)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__HE_RESET                                       0x0

/* Field IE definitions */
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__IE_POS                                         3
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__IE_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__IE_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_MISOCNTL__IE_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__IE_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MISOCNTL__IE_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__IE_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_MISOCNTL__IE_MASK)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__IE_RESET                                       0x1

/* Field PE definitions */
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__PE_POS                                         4
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__PE_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__PE_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_MISOCNTL__PE_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__PE_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MISOCNTL__PE_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__PE_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_MISOCNTL__PE_MASK)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__PE_RESET                                       0x1

/* Field PS definitions */
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__PS_POS                                         5
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__PS_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__PS_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_MISOCNTL__PS_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__PS_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MISOCNTL__PS_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__PS_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_MISOCNTL__PS_MASK)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__PS_RESET                                       0x1

/* Field SL definitions */
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__SL_POS                                         6
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__SL_WIDTH                                       1
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__SL_MASK                                        (0x1 << LPS_GEAR1_SPI_MSTR_MISOCNTL__SL_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__SL_SET(x)                                      (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MISOCNTL__SL_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__SL_CLEAR                                       (~LPS_GEAR1_SPI_MSTR_MISOCNTL__SL_MASK)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__SL_RESET                                       0x0

/* Field ST0 definitions */
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__ST0_POS                                        7
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__ST0_WIDTH                                      1
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__ST0_MASK                                       (0x1 << LPS_GEAR1_SPI_MSTR_MISOCNTL__ST0_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__ST0_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MISOCNTL__ST0_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__ST0_CLEAR                                      (~LPS_GEAR1_SPI_MSTR_MISOCNTL__ST0_MASK)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__ST0_RESET                                      0x0

/* Field ST1 definitions */
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__ST1_POS                                        8
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__ST1_WIDTH                                      1
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__ST1_MASK                                       (0x1 << LPS_GEAR1_SPI_MSTR_MISOCNTL__ST1_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__ST1_SET(x)                                     (((x) & 0x1 ) << LPS_GEAR1_SPI_MSTR_MISOCNTL__ST1_POS)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__ST1_CLEAR                                      (~LPS_GEAR1_SPI_MSTR_MISOCNTL__ST1_MASK)
#define LPS_GEAR1_SPI_MSTR_MISOCNTL__ST1_RESET                                      0x0


/* Register GEAR1_JTAG_TMSCNTL*/
#define LPS_GEAR1_JTAG_TMSCNTL_OFFSET                                               0x120
#define LPS_GEAR1_JTAG_TMSCNTL_SIZE                                                 32
#define LPS_GEAR1_JTAG_TMSCNTL_RESET                                                0x38

/* Fields for register GEAR1_JTAG_TMSCNTL */

/* Field DS0 definitions */
#define LPS_GEAR1_JTAG_TMSCNTL__DS0_POS                                             0
#define LPS_GEAR1_JTAG_TMSCNTL__DS0_WIDTH                                           1
#define LPS_GEAR1_JTAG_TMSCNTL__DS0_MASK                                            (0x1 << LPS_GEAR1_JTAG_TMSCNTL__DS0_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__DS0_SET(x)                                          (((x) & 0x1 ) << LPS_GEAR1_JTAG_TMSCNTL__DS0_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__DS0_CLEAR                                           (~LPS_GEAR1_JTAG_TMSCNTL__DS0_MASK)
#define LPS_GEAR1_JTAG_TMSCNTL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define LPS_GEAR1_JTAG_TMSCNTL__DS1_POS                                             1
#define LPS_GEAR1_JTAG_TMSCNTL__DS1_WIDTH                                           1
#define LPS_GEAR1_JTAG_TMSCNTL__DS1_MASK                                            (0x1 << LPS_GEAR1_JTAG_TMSCNTL__DS1_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__DS1_SET(x)                                          (((x) & 0x1 ) << LPS_GEAR1_JTAG_TMSCNTL__DS1_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__DS1_CLEAR                                           (~LPS_GEAR1_JTAG_TMSCNTL__DS1_MASK)
#define LPS_GEAR1_JTAG_TMSCNTL__DS1_RESET                                           0x0

/* Field HE definitions */
#define LPS_GEAR1_JTAG_TMSCNTL__HE_POS                                              2
#define LPS_GEAR1_JTAG_TMSCNTL__HE_WIDTH                                            1
#define LPS_GEAR1_JTAG_TMSCNTL__HE_MASK                                             (0x1 << LPS_GEAR1_JTAG_TMSCNTL__HE_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__HE_SET(x)                                           (((x) & 0x1 ) << LPS_GEAR1_JTAG_TMSCNTL__HE_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__HE_CLEAR                                            (~LPS_GEAR1_JTAG_TMSCNTL__HE_MASK)
#define LPS_GEAR1_JTAG_TMSCNTL__HE_RESET                                            0x0

/* Field IE definitions */
#define LPS_GEAR1_JTAG_TMSCNTL__IE_POS                                              3
#define LPS_GEAR1_JTAG_TMSCNTL__IE_WIDTH                                            1
#define LPS_GEAR1_JTAG_TMSCNTL__IE_MASK                                             (0x1 << LPS_GEAR1_JTAG_TMSCNTL__IE_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__IE_SET(x)                                           (((x) & 0x1 ) << LPS_GEAR1_JTAG_TMSCNTL__IE_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__IE_CLEAR                                            (~LPS_GEAR1_JTAG_TMSCNTL__IE_MASK)
#define LPS_GEAR1_JTAG_TMSCNTL__IE_RESET                                            0x1

/* Field PE definitions */
#define LPS_GEAR1_JTAG_TMSCNTL__PE_POS                                              4
#define LPS_GEAR1_JTAG_TMSCNTL__PE_WIDTH                                            1
#define LPS_GEAR1_JTAG_TMSCNTL__PE_MASK                                             (0x1 << LPS_GEAR1_JTAG_TMSCNTL__PE_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__PE_SET(x)                                           (((x) & 0x1 ) << LPS_GEAR1_JTAG_TMSCNTL__PE_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__PE_CLEAR                                            (~LPS_GEAR1_JTAG_TMSCNTL__PE_MASK)
#define LPS_GEAR1_JTAG_TMSCNTL__PE_RESET                                            0x1

/* Field PS definitions */
#define LPS_GEAR1_JTAG_TMSCNTL__PS_POS                                              5
#define LPS_GEAR1_JTAG_TMSCNTL__PS_WIDTH                                            1
#define LPS_GEAR1_JTAG_TMSCNTL__PS_MASK                                             (0x1 << LPS_GEAR1_JTAG_TMSCNTL__PS_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__PS_SET(x)                                           (((x) & 0x1 ) << LPS_GEAR1_JTAG_TMSCNTL__PS_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__PS_CLEAR                                            (~LPS_GEAR1_JTAG_TMSCNTL__PS_MASK)
#define LPS_GEAR1_JTAG_TMSCNTL__PS_RESET                                            0x1

/* Field SL definitions */
#define LPS_GEAR1_JTAG_TMSCNTL__SL_POS                                              6
#define LPS_GEAR1_JTAG_TMSCNTL__SL_WIDTH                                            1
#define LPS_GEAR1_JTAG_TMSCNTL__SL_MASK                                             (0x1 << LPS_GEAR1_JTAG_TMSCNTL__SL_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__SL_SET(x)                                           (((x) & 0x1 ) << LPS_GEAR1_JTAG_TMSCNTL__SL_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__SL_CLEAR                                            (~LPS_GEAR1_JTAG_TMSCNTL__SL_MASK)
#define LPS_GEAR1_JTAG_TMSCNTL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define LPS_GEAR1_JTAG_TMSCNTL__ST0_POS                                             7
#define LPS_GEAR1_JTAG_TMSCNTL__ST0_WIDTH                                           1
#define LPS_GEAR1_JTAG_TMSCNTL__ST0_MASK                                            (0x1 << LPS_GEAR1_JTAG_TMSCNTL__ST0_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__ST0_SET(x)                                          (((x) & 0x1 ) << LPS_GEAR1_JTAG_TMSCNTL__ST0_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__ST0_CLEAR                                           (~LPS_GEAR1_JTAG_TMSCNTL__ST0_MASK)
#define LPS_GEAR1_JTAG_TMSCNTL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define LPS_GEAR1_JTAG_TMSCNTL__ST1_POS                                             8
#define LPS_GEAR1_JTAG_TMSCNTL__ST1_WIDTH                                           1
#define LPS_GEAR1_JTAG_TMSCNTL__ST1_MASK                                            (0x1 << LPS_GEAR1_JTAG_TMSCNTL__ST1_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__ST1_SET(x)                                          (((x) & 0x1 ) << LPS_GEAR1_JTAG_TMSCNTL__ST1_POS)
#define LPS_GEAR1_JTAG_TMSCNTL__ST1_CLEAR                                           (~LPS_GEAR1_JTAG_TMSCNTL__ST1_MASK)
#define LPS_GEAR1_JTAG_TMSCNTL__ST1_RESET                                           0x0


/* Register GEAR1_JTAG_TCKCNTL*/
#define LPS_GEAR1_JTAG_TCKCNTL_OFFSET                                               0x124
#define LPS_GEAR1_JTAG_TCKCNTL_SIZE                                                 32
#define LPS_GEAR1_JTAG_TCKCNTL_RESET                                                0x38

/* Fields for register GEAR1_JTAG_TCKCNTL */

/* Field DS0 definitions */
#define LPS_GEAR1_JTAG_TCKCNTL__DS0_POS                                             0
#define LPS_GEAR1_JTAG_TCKCNTL__DS0_WIDTH                                           1
#define LPS_GEAR1_JTAG_TCKCNTL__DS0_MASK                                            (0x1 << LPS_GEAR1_JTAG_TCKCNTL__DS0_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__DS0_SET(x)                                          (((x) & 0x1 ) << LPS_GEAR1_JTAG_TCKCNTL__DS0_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__DS0_CLEAR                                           (~LPS_GEAR1_JTAG_TCKCNTL__DS0_MASK)
#define LPS_GEAR1_JTAG_TCKCNTL__DS0_RESET                                           0x0

/* Field DS1 definitions */
#define LPS_GEAR1_JTAG_TCKCNTL__DS1_POS                                             1
#define LPS_GEAR1_JTAG_TCKCNTL__DS1_WIDTH                                           1
#define LPS_GEAR1_JTAG_TCKCNTL__DS1_MASK                                            (0x1 << LPS_GEAR1_JTAG_TCKCNTL__DS1_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__DS1_SET(x)                                          (((x) & 0x1 ) << LPS_GEAR1_JTAG_TCKCNTL__DS1_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__DS1_CLEAR                                           (~LPS_GEAR1_JTAG_TCKCNTL__DS1_MASK)
#define LPS_GEAR1_JTAG_TCKCNTL__DS1_RESET                                           0x0

/* Field HE definitions */
#define LPS_GEAR1_JTAG_TCKCNTL__HE_POS                                              2
#define LPS_GEAR1_JTAG_TCKCNTL__HE_WIDTH                                            1
#define LPS_GEAR1_JTAG_TCKCNTL__HE_MASK                                             (0x1 << LPS_GEAR1_JTAG_TCKCNTL__HE_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__HE_SET(x)                                           (((x) & 0x1 ) << LPS_GEAR1_JTAG_TCKCNTL__HE_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__HE_CLEAR                                            (~LPS_GEAR1_JTAG_TCKCNTL__HE_MASK)
#define LPS_GEAR1_JTAG_TCKCNTL__HE_RESET                                            0x0

/* Field IE definitions */
#define LPS_GEAR1_JTAG_TCKCNTL__IE_POS                                              3
#define LPS_GEAR1_JTAG_TCKCNTL__IE_WIDTH                                            1
#define LPS_GEAR1_JTAG_TCKCNTL__IE_MASK                                             (0x1 << LPS_GEAR1_JTAG_TCKCNTL__IE_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__IE_SET(x)                                           (((x) & 0x1 ) << LPS_GEAR1_JTAG_TCKCNTL__IE_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__IE_CLEAR                                            (~LPS_GEAR1_JTAG_TCKCNTL__IE_MASK)
#define LPS_GEAR1_JTAG_TCKCNTL__IE_RESET                                            0x1

/* Field PE definitions */
#define LPS_GEAR1_JTAG_TCKCNTL__PE_POS                                              4
#define LPS_GEAR1_JTAG_TCKCNTL__PE_WIDTH                                            1
#define LPS_GEAR1_JTAG_TCKCNTL__PE_MASK                                             (0x1 << LPS_GEAR1_JTAG_TCKCNTL__PE_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__PE_SET(x)                                           (((x) & 0x1 ) << LPS_GEAR1_JTAG_TCKCNTL__PE_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__PE_CLEAR                                            (~LPS_GEAR1_JTAG_TCKCNTL__PE_MASK)
#define LPS_GEAR1_JTAG_TCKCNTL__PE_RESET                                            0x1

/* Field PS definitions */
#define LPS_GEAR1_JTAG_TCKCNTL__PS_POS                                              5
#define LPS_GEAR1_JTAG_TCKCNTL__PS_WIDTH                                            1
#define LPS_GEAR1_JTAG_TCKCNTL__PS_MASK                                             (0x1 << LPS_GEAR1_JTAG_TCKCNTL__PS_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__PS_SET(x)                                           (((x) & 0x1 ) << LPS_GEAR1_JTAG_TCKCNTL__PS_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__PS_CLEAR                                            (~LPS_GEAR1_JTAG_TCKCNTL__PS_MASK)
#define LPS_GEAR1_JTAG_TCKCNTL__PS_RESET                                            0x1

/* Field SL definitions */
#define LPS_GEAR1_JTAG_TCKCNTL__SL_POS                                              6
#define LPS_GEAR1_JTAG_TCKCNTL__SL_WIDTH                                            1
#define LPS_GEAR1_JTAG_TCKCNTL__SL_MASK                                             (0x1 << LPS_GEAR1_JTAG_TCKCNTL__SL_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__SL_SET(x)                                           (((x) & 0x1 ) << LPS_GEAR1_JTAG_TCKCNTL__SL_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__SL_CLEAR                                            (~LPS_GEAR1_JTAG_TCKCNTL__SL_MASK)
#define LPS_GEAR1_JTAG_TCKCNTL__SL_RESET                                            0x0

/* Field ST0 definitions */
#define LPS_GEAR1_JTAG_TCKCNTL__ST0_POS                                             7
#define LPS_GEAR1_JTAG_TCKCNTL__ST0_WIDTH                                           1
#define LPS_GEAR1_JTAG_TCKCNTL__ST0_MASK                                            (0x1 << LPS_GEAR1_JTAG_TCKCNTL__ST0_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__ST0_SET(x)                                          (((x) & 0x1 ) << LPS_GEAR1_JTAG_TCKCNTL__ST0_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__ST0_CLEAR                                           (~LPS_GEAR1_JTAG_TCKCNTL__ST0_MASK)
#define LPS_GEAR1_JTAG_TCKCNTL__ST0_RESET                                           0x0

/* Field ST1 definitions */
#define LPS_GEAR1_JTAG_TCKCNTL__ST1_POS                                             8
#define LPS_GEAR1_JTAG_TCKCNTL__ST1_WIDTH                                           1
#define LPS_GEAR1_JTAG_TCKCNTL__ST1_MASK                                            (0x1 << LPS_GEAR1_JTAG_TCKCNTL__ST1_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__ST1_SET(x)                                          (((x) & 0x1 ) << LPS_GEAR1_JTAG_TCKCNTL__ST1_POS)
#define LPS_GEAR1_JTAG_TCKCNTL__ST1_CLEAR                                           (~LPS_GEAR1_JTAG_TCKCNTL__ST1_MASK)
#define LPS_GEAR1_JTAG_TCKCNTL__ST1_RESET                                           0x0


/* Register GEAR1_GPIO6CNTL*/
#define LPS_GEAR1_GPIO6CNTL_OFFSET                                                  0x128
#define LPS_GEAR1_GPIO6CNTL_SIZE                                                    32
#define LPS_GEAR1_GPIO6CNTL_RESET                                                   0x8

/* Fields for register GEAR1_GPIO6CNTL */

/* Field DS0 definitions */
#define LPS_GEAR1_GPIO6CNTL__DS0_POS                                                0
#define LPS_GEAR1_GPIO6CNTL__DS0_WIDTH                                              1
#define LPS_GEAR1_GPIO6CNTL__DS0_MASK                                               (0x1 << LPS_GEAR1_GPIO6CNTL__DS0_POS)
#define LPS_GEAR1_GPIO6CNTL__DS0_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_GPIO6CNTL__DS0_POS)
#define LPS_GEAR1_GPIO6CNTL__DS0_CLEAR                                              (~LPS_GEAR1_GPIO6CNTL__DS0_MASK)
#define LPS_GEAR1_GPIO6CNTL__DS0_RESET                                              0x0

/* Field DS1 definitions */
#define LPS_GEAR1_GPIO6CNTL__DS1_POS                                                1
#define LPS_GEAR1_GPIO6CNTL__DS1_WIDTH                                              1
#define LPS_GEAR1_GPIO6CNTL__DS1_MASK                                               (0x1 << LPS_GEAR1_GPIO6CNTL__DS1_POS)
#define LPS_GEAR1_GPIO6CNTL__DS1_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_GPIO6CNTL__DS1_POS)
#define LPS_GEAR1_GPIO6CNTL__DS1_CLEAR                                              (~LPS_GEAR1_GPIO6CNTL__DS1_MASK)
#define LPS_GEAR1_GPIO6CNTL__DS1_RESET                                              0x0

/* Field HE definitions */
#define LPS_GEAR1_GPIO6CNTL__HE_POS                                                 2
#define LPS_GEAR1_GPIO6CNTL__HE_WIDTH                                               1
#define LPS_GEAR1_GPIO6CNTL__HE_MASK                                                (0x1 << LPS_GEAR1_GPIO6CNTL__HE_POS)
#define LPS_GEAR1_GPIO6CNTL__HE_SET(x)                                              (((x) & 0x1 ) << LPS_GEAR1_GPIO6CNTL__HE_POS)
#define LPS_GEAR1_GPIO6CNTL__HE_CLEAR                                               (~LPS_GEAR1_GPIO6CNTL__HE_MASK)
#define LPS_GEAR1_GPIO6CNTL__HE_RESET                                               0x0

/* Field IE definitions */
#define LPS_GEAR1_GPIO6CNTL__IE_POS                                                 3
#define LPS_GEAR1_GPIO6CNTL__IE_WIDTH                                               1
#define LPS_GEAR1_GPIO6CNTL__IE_MASK                                                (0x1 << LPS_GEAR1_GPIO6CNTL__IE_POS)
#define LPS_GEAR1_GPIO6CNTL__IE_SET(x)                                              (((x) & 0x1 ) << LPS_GEAR1_GPIO6CNTL__IE_POS)
#define LPS_GEAR1_GPIO6CNTL__IE_CLEAR                                               (~LPS_GEAR1_GPIO6CNTL__IE_MASK)
#define LPS_GEAR1_GPIO6CNTL__IE_RESET                                               0x1

/* Field PE definitions */
#define LPS_GEAR1_GPIO6CNTL__PE_POS                                                 4
#define LPS_GEAR1_GPIO6CNTL__PE_WIDTH                                               1
#define LPS_GEAR1_GPIO6CNTL__PE_MASK                                                (0x1 << LPS_GEAR1_GPIO6CNTL__PE_POS)
#define LPS_GEAR1_GPIO6CNTL__PE_SET(x)                                              (((x) & 0x1 ) << LPS_GEAR1_GPIO6CNTL__PE_POS)
#define LPS_GEAR1_GPIO6CNTL__PE_CLEAR                                               (~LPS_GEAR1_GPIO6CNTL__PE_MASK)
#define LPS_GEAR1_GPIO6CNTL__PE_RESET                                               0x0

/* Field PS definitions */
#define LPS_GEAR1_GPIO6CNTL__PS_POS                                                 5
#define LPS_GEAR1_GPIO6CNTL__PS_WIDTH                                               1
#define LPS_GEAR1_GPIO6CNTL__PS_MASK                                                (0x1 << LPS_GEAR1_GPIO6CNTL__PS_POS)
#define LPS_GEAR1_GPIO6CNTL__PS_SET(x)                                              (((x) & 0x1 ) << LPS_GEAR1_GPIO6CNTL__PS_POS)
#define LPS_GEAR1_GPIO6CNTL__PS_CLEAR                                               (~LPS_GEAR1_GPIO6CNTL__PS_MASK)
#define LPS_GEAR1_GPIO6CNTL__PS_RESET                                               0x0

/* Field SL definitions */
#define LPS_GEAR1_GPIO6CNTL__SL_POS                                                 6
#define LPS_GEAR1_GPIO6CNTL__SL_WIDTH                                               1
#define LPS_GEAR1_GPIO6CNTL__SL_MASK                                                (0x1 << LPS_GEAR1_GPIO6CNTL__SL_POS)
#define LPS_GEAR1_GPIO6CNTL__SL_SET(x)                                              (((x) & 0x1 ) << LPS_GEAR1_GPIO6CNTL__SL_POS)
#define LPS_GEAR1_GPIO6CNTL__SL_CLEAR                                               (~LPS_GEAR1_GPIO6CNTL__SL_MASK)
#define LPS_GEAR1_GPIO6CNTL__SL_RESET                                               0x0

/* Field ST0 definitions */
#define LPS_GEAR1_GPIO6CNTL__ST0_POS                                                7
#define LPS_GEAR1_GPIO6CNTL__ST0_WIDTH                                              1
#define LPS_GEAR1_GPIO6CNTL__ST0_MASK                                               (0x1 << LPS_GEAR1_GPIO6CNTL__ST0_POS)
#define LPS_GEAR1_GPIO6CNTL__ST0_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_GPIO6CNTL__ST0_POS)
#define LPS_GEAR1_GPIO6CNTL__ST0_CLEAR                                              (~LPS_GEAR1_GPIO6CNTL__ST0_MASK)
#define LPS_GEAR1_GPIO6CNTL__ST0_RESET                                              0x0

/* Field ST1 definitions */
#define LPS_GEAR1_GPIO6CNTL__ST1_POS                                                8
#define LPS_GEAR1_GPIO6CNTL__ST1_WIDTH                                              1
#define LPS_GEAR1_GPIO6CNTL__ST1_MASK                                               (0x1 << LPS_GEAR1_GPIO6CNTL__ST1_POS)
#define LPS_GEAR1_GPIO6CNTL__ST1_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_GPIO6CNTL__ST1_POS)
#define LPS_GEAR1_GPIO6CNTL__ST1_CLEAR                                              (~LPS_GEAR1_GPIO6CNTL__ST1_MASK)
#define LPS_GEAR1_GPIO6CNTL__ST1_RESET                                              0x0


/* Register GEAR1_GPIO7CNTL*/
#define LPS_GEAR1_GPIO7CNTL_OFFSET                                                  0x12C
#define LPS_GEAR1_GPIO7CNTL_SIZE                                                    32
#define LPS_GEAR1_GPIO7CNTL_RESET                                                   0x8

/* Fields for register GEAR1_GPIO7CNTL */

/* Field DS0 definitions */
#define LPS_GEAR1_GPIO7CNTL__DS0_POS                                                0
#define LPS_GEAR1_GPIO7CNTL__DS0_WIDTH                                              1
#define LPS_GEAR1_GPIO7CNTL__DS0_MASK                                               (0x1 << LPS_GEAR1_GPIO7CNTL__DS0_POS)
#define LPS_GEAR1_GPIO7CNTL__DS0_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_GPIO7CNTL__DS0_POS)
#define LPS_GEAR1_GPIO7CNTL__DS0_CLEAR                                              (~LPS_GEAR1_GPIO7CNTL__DS0_MASK)
#define LPS_GEAR1_GPIO7CNTL__DS0_RESET                                              0x0

/* Field DS1 definitions */
#define LPS_GEAR1_GPIO7CNTL__DS1_POS                                                1
#define LPS_GEAR1_GPIO7CNTL__DS1_WIDTH                                              1
#define LPS_GEAR1_GPIO7CNTL__DS1_MASK                                               (0x1 << LPS_GEAR1_GPIO7CNTL__DS1_POS)
#define LPS_GEAR1_GPIO7CNTL__DS1_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_GPIO7CNTL__DS1_POS)
#define LPS_GEAR1_GPIO7CNTL__DS1_CLEAR                                              (~LPS_GEAR1_GPIO7CNTL__DS1_MASK)
#define LPS_GEAR1_GPIO7CNTL__DS1_RESET                                              0x0

/* Field HE definitions */
#define LPS_GEAR1_GPIO7CNTL__HE_POS                                                 2
#define LPS_GEAR1_GPIO7CNTL__HE_WIDTH                                               1
#define LPS_GEAR1_GPIO7CNTL__HE_MASK                                                (0x1 << LPS_GEAR1_GPIO7CNTL__HE_POS)
#define LPS_GEAR1_GPIO7CNTL__HE_SET(x)                                              (((x) & 0x1 ) << LPS_GEAR1_GPIO7CNTL__HE_POS)
#define LPS_GEAR1_GPIO7CNTL__HE_CLEAR                                               (~LPS_GEAR1_GPIO7CNTL__HE_MASK)
#define LPS_GEAR1_GPIO7CNTL__HE_RESET                                               0x0

/* Field IE definitions */
#define LPS_GEAR1_GPIO7CNTL__IE_POS                                                 3
#define LPS_GEAR1_GPIO7CNTL__IE_WIDTH                                               1
#define LPS_GEAR1_GPIO7CNTL__IE_MASK                                                (0x1 << LPS_GEAR1_GPIO7CNTL__IE_POS)
#define LPS_GEAR1_GPIO7CNTL__IE_SET(x)                                              (((x) & 0x1 ) << LPS_GEAR1_GPIO7CNTL__IE_POS)
#define LPS_GEAR1_GPIO7CNTL__IE_CLEAR                                               (~LPS_GEAR1_GPIO7CNTL__IE_MASK)
#define LPS_GEAR1_GPIO7CNTL__IE_RESET                                               0x1

/* Field PE definitions */
#define LPS_GEAR1_GPIO7CNTL__PE_POS                                                 4
#define LPS_GEAR1_GPIO7CNTL__PE_WIDTH                                               1
#define LPS_GEAR1_GPIO7CNTL__PE_MASK                                                (0x1 << LPS_GEAR1_GPIO7CNTL__PE_POS)
#define LPS_GEAR1_GPIO7CNTL__PE_SET(x)                                              (((x) & 0x1 ) << LPS_GEAR1_GPIO7CNTL__PE_POS)
#define LPS_GEAR1_GPIO7CNTL__PE_CLEAR                                               (~LPS_GEAR1_GPIO7CNTL__PE_MASK)
#define LPS_GEAR1_GPIO7CNTL__PE_RESET                                               0x0

/* Field PS definitions */
#define LPS_GEAR1_GPIO7CNTL__PS_POS                                                 5
#define LPS_GEAR1_GPIO7CNTL__PS_WIDTH                                               1
#define LPS_GEAR1_GPIO7CNTL__PS_MASK                                                (0x1 << LPS_GEAR1_GPIO7CNTL__PS_POS)
#define LPS_GEAR1_GPIO7CNTL__PS_SET(x)                                              (((x) & 0x1 ) << LPS_GEAR1_GPIO7CNTL__PS_POS)
#define LPS_GEAR1_GPIO7CNTL__PS_CLEAR                                               (~LPS_GEAR1_GPIO7CNTL__PS_MASK)
#define LPS_GEAR1_GPIO7CNTL__PS_RESET                                               0x0

/* Field SL definitions */
#define LPS_GEAR1_GPIO7CNTL__SL_POS                                                 6
#define LPS_GEAR1_GPIO7CNTL__SL_WIDTH                                               1
#define LPS_GEAR1_GPIO7CNTL__SL_MASK                                                (0x1 << LPS_GEAR1_GPIO7CNTL__SL_POS)
#define LPS_GEAR1_GPIO7CNTL__SL_SET(x)                                              (((x) & 0x1 ) << LPS_GEAR1_GPIO7CNTL__SL_POS)
#define LPS_GEAR1_GPIO7CNTL__SL_CLEAR                                               (~LPS_GEAR1_GPIO7CNTL__SL_MASK)
#define LPS_GEAR1_GPIO7CNTL__SL_RESET                                               0x0

/* Field ST0 definitions */
#define LPS_GEAR1_GPIO7CNTL__ST0_POS                                                7
#define LPS_GEAR1_GPIO7CNTL__ST0_WIDTH                                              1
#define LPS_GEAR1_GPIO7CNTL__ST0_MASK                                               (0x1 << LPS_GEAR1_GPIO7CNTL__ST0_POS)
#define LPS_GEAR1_GPIO7CNTL__ST0_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_GPIO7CNTL__ST0_POS)
#define LPS_GEAR1_GPIO7CNTL__ST0_CLEAR                                              (~LPS_GEAR1_GPIO7CNTL__ST0_MASK)
#define LPS_GEAR1_GPIO7CNTL__ST0_RESET                                              0x0

/* Field ST1 definitions */
#define LPS_GEAR1_GPIO7CNTL__ST1_POS                                                8
#define LPS_GEAR1_GPIO7CNTL__ST1_WIDTH                                              1
#define LPS_GEAR1_GPIO7CNTL__ST1_MASK                                               (0x1 << LPS_GEAR1_GPIO7CNTL__ST1_POS)
#define LPS_GEAR1_GPIO7CNTL__ST1_SET(x)                                             (((x) & 0x1 ) << LPS_GEAR1_GPIO7CNTL__ST1_POS)
#define LPS_GEAR1_GPIO7CNTL__ST1_CLEAR                                              (~LPS_GEAR1_GPIO7CNTL__ST1_MASK)
#define LPS_GEAR1_GPIO7CNTL__ST1_RESET                                              0x0


#ifdef __cplusplus
}
#endif

#endif // _LPS_G1_REGS_REGISTERS_H_
