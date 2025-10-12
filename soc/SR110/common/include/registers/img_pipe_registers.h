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

#ifndef _IMG_PIPE_REGISTERS_H_
#define _IMG_PIPE_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define IMG_PIPE_S_BASE_ADDRESS                                                     MEMMAP_IMG_PIPE_BASE_ADDRESS
#define IMG_PIPE_S_END_ADDRESS                                                      MEMMAP_IMG_PIPE_END_ADDRESS

#define IMG_PIPE_NS_BASE_ADDRESS                                                    MEMMAP_IMG_PIPE_NS_BASE_ADDRESS
#define IMG_PIPE_NS_END_ADDRESS                                                     MEMMAP_IMG_PIPE_NS_END_ADDRESS

#define IMG_PIPE_BASE_ADDRESS                                                       IMG_PIPE_S_BASE_ADDRESS
#define IMG_PIPE_END_ADDRESS                                                        IMG_PIPE_S_END_ADDRESS


/* Register IMGPIPE_H2DV0_TG_INIT*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT_OFFSET                                       0x0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT_SIZE                                         32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT_RESET                                        0x10001

/* Fields for register IMGPIPE_H2DV0_TG_INIT */

/* Field Y definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__Y_POS                                       0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__Y_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__Y_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__Y_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__Y_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__Y_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__Y_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__Y_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__Y_RESET                                     0x1

/* Field X definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__X_POS                                       16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__X_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__X_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__X_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__X_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__X_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__X_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__X_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INIT__X_RESET                                     0x1


/* Register IMGPIPE_H2DV0_TG_SIZE*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE_OFFSET                                       0x4
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE_SIZE                                         32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE_RESET                                        0x8980465

/* Fields for register IMGPIPE_H2DV0_TG_SIZE */

/* Field Y definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__Y_POS                                       0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__Y_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__Y_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__Y_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__Y_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__Y_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__Y_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__Y_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__Y_RESET                                     0x465

/* Field X definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__X_POS                                       16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__X_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__X_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__X_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__X_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__X_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__X_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__X_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SIZE__X_RESET                                     0x898


/* Register IMGPIPE_H2DV0_TG_HS*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS_OFFSET                                         0x8
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS_SIZE                                           32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS_RESET                                          0x2c0001

/* Fields for register IMGPIPE_H2DV0_TG_HS */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS__FE_POS                                        0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS__FE_WIDTH                                      16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS__FE_MASK                                       (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_HS__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS__FE_SET(x)                                     (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_HS__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS__FE_CLEAR                                      (~IMG_PIPE_IMGPIPE_H2DV0_TG_HS__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS__FE_RESET                                      0x1

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS__BE_POS                                        16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS__BE_WIDTH                                      16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS__BE_MASK                                       (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_HS__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS__BE_SET(x)                                     (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_HS__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS__BE_CLEAR                                      (~IMG_PIPE_IMGPIPE_H2DV0_TG_HS__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HS__BE_RESET                                      0x2C


/* Register IMGPIPE_H2DV0_TG_HB*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_OFFSET                                         0xC
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_SIZE                                           32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_RESET                                          0xc00841

/* Fields for register IMGPIPE_H2DV0_TG_HB */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB__FE_POS                                        0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB__FE_WIDTH                                      16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB__FE_MASK                                       (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_HB__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB__FE_SET(x)                                     (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_HB__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB__FE_CLEAR                                      (~IMG_PIPE_IMGPIPE_H2DV0_TG_HB__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB__FE_RESET                                      0x841

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB__BE_POS                                        16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB__BE_WIDTH                                      16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB__BE_MASK                                       (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_HB__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB__BE_SET(x)                                     (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_HB__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB__BE_CLEAR                                      (~IMG_PIPE_IMGPIPE_H2DV0_TG_HB__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB__BE_RESET                                      0xC0


/* Register IMGPIPE_H2DV0_TG_HB_CR*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR_OFFSET                                      0x10
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR_SIZE                                        32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR_RESET                                       0xc00841

/* Fields for register IMGPIPE_H2DV0_TG_HB_CR */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__FE_POS                                     0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__FE_WIDTH                                   16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__FE_MASK                                    (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__FE_SET(x)                                  (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__FE_CLEAR                                   (~IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__FE_RESET                                   0x841

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__BE_POS                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__BE_WIDTH                                   16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__BE_MASK                                    (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__BE_SET(x)                                  (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__BE_CLEAR                                   (~IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR__BE_RESET                                   0xC0


/* Register IMGPIPE_H2DV0_TG_HB_CR2*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2_OFFSET                                     0x14
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2_SIZE                                       32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2_RESET                                      0xc00841

/* Fields for register IMGPIPE_H2DV0_TG_HB_CR2 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__FE_POS                                    0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__FE_WIDTH                                  16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__FE_MASK                                   (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__FE_SET(x)                                 (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__FE_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__FE_RESET                                  0x841

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__BE_POS                                    16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__BE_WIDTH                                  16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__BE_MASK                                   (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__BE_SET(x)                                 (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__BE_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HB_CR2__BE_RESET                                  0xC0


/* Register IMGPIPE_H2DV0_TG_VS0*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0_OFFSET                                        0x18
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0_SIZE                                          32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0_RESET                                         0x50001

/* Fields for register IMGPIPE_H2DV0_TG_VS0 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__FE_POS                                       0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__FE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__FE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__FE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__FE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__FE_RESET                                     0x1

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__BE_POS                                       16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__BE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__BE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__BE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__BE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS0__BE_RESET                                     0x5


/* Register IMGPIPE_H2DV0_TG_VS1*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1_OFFSET                                        0x1C
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1_SIZE                                          32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1_RESET                                         0x2380233

/* Fields for register IMGPIPE_H2DV0_TG_VS1 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__FE_POS                                       0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__FE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__FE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__FE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__FE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__FE_RESET                                     0x233

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__BE_POS                                       16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__BE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__BE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__BE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__BE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VS1__BE_RESET                                     0x238


/* Register IMGPIPE_H2DV0_TG_VB0*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_OFFSET                                        0x20
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_SIZE                                          32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_RESET                                         0x290462

/* Fields for register IMGPIPE_H2DV0_TG_VB0 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__FE_POS                                       0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__FE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__FE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__FE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__FE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__FE_RESET                                     0x462

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__BE_POS                                       16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__BE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__BE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__BE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__BE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0__BE_RESET                                     0x29


/* Register IMGPIPE_H2DV0_TG_VB0_CR*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR_OFFSET                                     0x24
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR_SIZE                                       32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR_RESET                                      0x290462

/* Fields for register IMGPIPE_H2DV0_TG_VB0_CR */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__FE_POS                                    0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__FE_WIDTH                                  16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__FE_MASK                                   (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__FE_SET(x)                                 (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__FE_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__FE_RESET                                  0x462

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__BE_POS                                    16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__BE_WIDTH                                  16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__BE_MASK                                   (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__BE_SET(x)                                 (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__BE_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR__BE_RESET                                  0x29


/* Register IMGPIPE_H2DV0_TG_VB0_CR2*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2_OFFSET                                    0x28
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2_SIZE                                      32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2_RESET                                     0x290462

/* Fields for register IMGPIPE_H2DV0_TG_VB0_CR2 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__FE_POS                                   0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__FE_WIDTH                                 16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__FE_MASK                                  (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__FE_SET(x)                                (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__FE_CLEAR                                 (~IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__FE_RESET                                 0x462

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__BE_POS                                   16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__BE_WIDTH                                 16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__BE_MASK                                  (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__BE_SET(x)                                (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__BE_CLEAR                                 (~IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB0_CR2__BE_RESET                                 0x29


/* Register IMGPIPE_H2DV0_TG_VB1*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1_OFFSET                                        0x2C
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1_SIZE                                          32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1_RESET                                         0x2470231

/* Fields for register IMGPIPE_H2DV0_TG_VB1 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__FE_POS                                       0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__FE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__FE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__FE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__FE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__FE_RESET                                     0x231

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__BE_POS                                       16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__BE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__BE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__BE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__BE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_VB1__BE_RESET                                     0x247


/* Register IMGPIPE_H2DV0_TG_SCAN*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SCAN_OFFSET                                       0x30
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SCAN_SIZE                                         32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SCAN_RESET                                        0x0

/* Fields for register IMGPIPE_H2DV0_TG_SCAN */

/* Field MODE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SCAN__MODE_POS                                    0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SCAN__MODE_WIDTH                                  1
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SCAN__MODE_MASK                                   (0x1 << IMG_PIPE_IMGPIPE_H2DV0_TG_SCAN__MODE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SCAN__MODE_SET(x)                                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV0_TG_SCAN__MODE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SCAN__MODE_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV0_TG_SCAN__MODE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_SCAN__MODE_RESET                                  0x0


/* Register IMGPIPE_H2DV0_TG_INTPOS*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS_OFFSET                                     0x34
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS_SIZE                                       32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS_RESET                                      0x2330465

/* Fields for register IMGPIPE_H2DV0_TG_INTPOS */

/* Field FRAME definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FRAME_POS                                 0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FRAME_WIDTH                               16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FRAME_MASK                                (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FRAME_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FRAME_SET(x)                              (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FRAME_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FRAME_CLEAR                               (~IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FRAME_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FRAME_RESET                               0x465

/* Field FIELD definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FIELD_POS                                 16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FIELD_WIDTH                               16
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FIELD_MASK                                (0xffff << IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FIELD_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FIELD_SET(x)                              (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FIELD_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FIELD_CLEAR                               (~IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FIELD_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_INTPOS__FIELD_RESET                               0x233


/* Register IMGPIPE_H2DV0_TG_MODE*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_MODE_OFFSET                                       0x38
#define IMG_PIPE_IMGPIPE_H2DV0_TG_MODE_SIZE                                         32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_MODE_RESET                                        0x0

/* Fields for register IMGPIPE_H2DV0_TG_MODE */

/* Field EN definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_MODE__EN_POS                                      0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_MODE__EN_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_H2DV0_TG_MODE__EN_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_H2DV0_TG_MODE__EN_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_MODE__EN_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV0_TG_MODE__EN_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_MODE__EN_CLEAR                                    (~IMG_PIPE_IMGPIPE_H2DV0_TG_MODE__EN_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_MODE__EN_RESET                                    0x0


/* Register IMGPIPE_H2DV0_TG_HVREF*/
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF_OFFSET                                      0x3C
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF_SIZE                                        32
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF_RESET                                       0x0

/* Fields for register IMGPIPE_H2DV0_TG_HVREF */

/* Field SEL definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__SEL_POS                                    0
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__SEL_WIDTH                                  1
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__SEL_MASK                                   (0x1 << IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__SEL_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__SEL_SET(x)                                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__SEL_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__SEL_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__SEL_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__SEL_RESET                                  0x0

/* Field POL definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__POL_POS                                    1
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__POL_WIDTH                                  1
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__POL_MASK                                   (0x1 << IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__POL_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__POL_SET(x)                                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__POL_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__POL_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__POL_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_TG_HVREF__POL_RESET                                  0x0


/* Register IMGPIPE_H2DV0_CTRL*/
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL_OFFSET                                          0x40
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL_SIZE                                            32
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL_RESET                                           0x20fd2006

/* Fields for register IMGPIPE_H2DV0_CTRL */

/* Field FLUSH definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__FLUSH_POS                                      0
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__FLUSH_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__FLUSH_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_H2DV0_CTRL__FLUSH_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__FLUSH_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV0_CTRL__FLUSH_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__FLUSH_CLEAR                                    (~IMG_PIPE_IMGPIPE_H2DV0_CTRL__FLUSH_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__FLUSH_RESET                                    0x0

/* Field FIFO_AEMP definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__FIFO_AEMP_POS                                  1
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__FIFO_AEMP_WIDTH                                1
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__FIFO_AEMP_MASK                                 (0x1 << IMG_PIPE_IMGPIPE_H2DV0_CTRL__FIFO_AEMP_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__FIFO_AEMP_SET(x)                               (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV0_CTRL__FIFO_AEMP_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__FIFO_AEMP_CLEAR                                (~IMG_PIPE_IMGPIPE_H2DV0_CTRL__FIFO_AEMP_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__FIFO_AEMP_RESET                                0x1

/* Field IPI_HALT definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__IPI_HALT_POS                                   2
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__IPI_HALT_WIDTH                                 1
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__IPI_HALT_MASK                                  (0x1 << IMG_PIPE_IMGPIPE_H2DV0_CTRL__IPI_HALT_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__IPI_HALT_SET(x)                                (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV0_CTRL__IPI_HALT_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__IPI_HALT_CLEAR                                 (~IMG_PIPE_IMGPIPE_H2DV0_CTRL__IPI_HALT_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__IPI_HALT_RESET                                 0x1

/* Field PIX_TOT definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__PIX_TOT_POS                                    3
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__PIX_TOT_WIDTH                                  24
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__PIX_TOT_MASK                                   (0xffffff << IMG_PIPE_IMGPIPE_H2DV0_CTRL__PIX_TOT_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__PIX_TOT_SET(x)                                 (((x) & 0xffffff ) << IMG_PIPE_IMGPIPE_H2DV0_CTRL__PIX_TOT_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__PIX_TOT_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV0_CTRL__PIX_TOT_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__PIX_TOT_RESET                                  0x1FA400

/* Field TG_START definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_START_POS                                   27
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_START_WIDTH                                 1
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_START_MASK                                  (0x1 << IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_START_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_START_SET(x)                                (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_START_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_START_CLEAR                                 (~IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_START_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_START_RESET                                 0x0

/* Field TG_CLEAR definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_CLEAR_POS                                   28
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_CLEAR_WIDTH                                 1
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_CLEAR_MASK                                  (0x1 << IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_CLEAR_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_CLEAR_SET(x)                                (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_CLEAR_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_CLEAR_CLEAR                                 (~IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_CLEAR_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__TG_CLEAR_RESET                                 0x0

/* Field ENABLE definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__ENABLE_POS                                     29
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__ENABLE_WIDTH                                   1
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__ENABLE_MASK                                    (0x1 << IMG_PIPE_IMGPIPE_H2DV0_CTRL__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__ENABLE_SET(x)                                  (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV0_CTRL__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__ENABLE_CLEAR                                   (~IMG_PIPE_IMGPIPE_H2DV0_CTRL__ENABLE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__ENABLE_RESET                                   0x1

/* Field BYPASS_TG_FIFO definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__BYPASS_TG_FIFO_POS                             30
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__BYPASS_TG_FIFO_WIDTH                           1
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__BYPASS_TG_FIFO_MASK                            (0x1 << IMG_PIPE_IMGPIPE_H2DV0_CTRL__BYPASS_TG_FIFO_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__BYPASS_TG_FIFO_SET(x)                          (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV0_CTRL__BYPASS_TG_FIFO_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__BYPASS_TG_FIFO_CLEAR                           (~IMG_PIPE_IMGPIPE_H2DV0_CTRL__BYPASS_TG_FIFO_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL__BYPASS_TG_FIFO_RESET                           0x0


/* Register IMGPIPE_H2DV0_CTRL1*/
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL1_OFFSET                                         0x44
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL1_SIZE                                           32
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL1_RESET                                          0x20fd2007

/* Fields for register IMGPIPE_H2DV0_CTRL1 */

/* Field NFRAMES_SKIP definitions */
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL1__NFRAMES_SKIP_POS                              0
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL1__NFRAMES_SKIP_WIDTH                            8
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL1__NFRAMES_SKIP_MASK                             (0xff << IMG_PIPE_IMGPIPE_H2DV0_CTRL1__NFRAMES_SKIP_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL1__NFRAMES_SKIP_SET(x)                           (((x) & 0xff ) << IMG_PIPE_IMGPIPE_H2DV0_CTRL1__NFRAMES_SKIP_POS)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL1__NFRAMES_SKIP_CLEAR                            (~IMG_PIPE_IMGPIPE_H2DV0_CTRL1__NFRAMES_SKIP_MASK)
#define IMG_PIPE_IMGPIPE_H2DV0_CTRL1__NFRAMES_SKIP_RESET                            0x3


/* Register IMGPIPE_H2DV1_TG_INIT*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT_OFFSET                                       0x48
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT_SIZE                                         32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT_RESET                                        0x10001

/* Fields for register IMGPIPE_H2DV1_TG_INIT */

/* Field Y definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__Y_POS                                       0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__Y_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__Y_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__Y_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__Y_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__Y_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__Y_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__Y_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__Y_RESET                                     0x1

/* Field X definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__X_POS                                       16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__X_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__X_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__X_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__X_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__X_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__X_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__X_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INIT__X_RESET                                     0x1


/* Register IMGPIPE_H2DV1_TG_SIZE*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE_OFFSET                                       0x4C
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE_SIZE                                         32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE_RESET                                        0x8980465

/* Fields for register IMGPIPE_H2DV1_TG_SIZE */

/* Field Y definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__Y_POS                                       0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__Y_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__Y_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__Y_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__Y_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__Y_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__Y_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__Y_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__Y_RESET                                     0x465

/* Field X definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__X_POS                                       16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__X_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__X_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__X_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__X_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__X_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__X_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__X_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SIZE__X_RESET                                     0x898


/* Register IMGPIPE_H2DV1_TG_HS*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS_OFFSET                                         0x50
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS_SIZE                                           32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS_RESET                                          0x2c0001

/* Fields for register IMGPIPE_H2DV1_TG_HS */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS__FE_POS                                        0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS__FE_WIDTH                                      16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS__FE_MASK                                       (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_HS__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS__FE_SET(x)                                     (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_HS__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS__FE_CLEAR                                      (~IMG_PIPE_IMGPIPE_H2DV1_TG_HS__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS__FE_RESET                                      0x1

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS__BE_POS                                        16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS__BE_WIDTH                                      16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS__BE_MASK                                       (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_HS__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS__BE_SET(x)                                     (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_HS__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS__BE_CLEAR                                      (~IMG_PIPE_IMGPIPE_H2DV1_TG_HS__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HS__BE_RESET                                      0x2C


/* Register IMGPIPE_H2DV1_TG_HB*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_OFFSET                                         0x54
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_SIZE                                           32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_RESET                                          0xc00841

/* Fields for register IMGPIPE_H2DV1_TG_HB */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB__FE_POS                                        0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB__FE_WIDTH                                      16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB__FE_MASK                                       (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_HB__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB__FE_SET(x)                                     (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_HB__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB__FE_CLEAR                                      (~IMG_PIPE_IMGPIPE_H2DV1_TG_HB__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB__FE_RESET                                      0x841

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB__BE_POS                                        16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB__BE_WIDTH                                      16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB__BE_MASK                                       (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_HB__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB__BE_SET(x)                                     (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_HB__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB__BE_CLEAR                                      (~IMG_PIPE_IMGPIPE_H2DV1_TG_HB__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB__BE_RESET                                      0xC0


/* Register IMGPIPE_H2DV1_TG_HB_CR*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR_OFFSET                                      0x58
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR_SIZE                                        32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR_RESET                                       0xc00841

/* Fields for register IMGPIPE_H2DV1_TG_HB_CR */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__FE_POS                                     0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__FE_WIDTH                                   16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__FE_MASK                                    (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__FE_SET(x)                                  (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__FE_CLEAR                                   (~IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__FE_RESET                                   0x841

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__BE_POS                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__BE_WIDTH                                   16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__BE_MASK                                    (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__BE_SET(x)                                  (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__BE_CLEAR                                   (~IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR__BE_RESET                                   0xC0


/* Register IMGPIPE_H2DV1_TG_HB_CR2*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2_OFFSET                                     0x5C
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2_SIZE                                       32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2_RESET                                      0xc00841

/* Fields for register IMGPIPE_H2DV1_TG_HB_CR2 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__FE_POS                                    0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__FE_WIDTH                                  16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__FE_MASK                                   (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__FE_SET(x)                                 (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__FE_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__FE_RESET                                  0x841

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__BE_POS                                    16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__BE_WIDTH                                  16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__BE_MASK                                   (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__BE_SET(x)                                 (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__BE_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HB_CR2__BE_RESET                                  0xC0


/* Register IMGPIPE_H2DV1_TG_VS0*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0_OFFSET                                        0x60
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0_SIZE                                          32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0_RESET                                         0x50001

/* Fields for register IMGPIPE_H2DV1_TG_VS0 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__FE_POS                                       0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__FE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__FE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__FE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__FE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__FE_RESET                                     0x1

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__BE_POS                                       16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__BE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__BE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__BE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__BE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS0__BE_RESET                                     0x5


/* Register IMGPIPE_H2DV1_TG_VS1*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1_OFFSET                                        0x64
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1_SIZE                                          32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1_RESET                                         0x2380233

/* Fields for register IMGPIPE_H2DV1_TG_VS1 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__FE_POS                                       0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__FE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__FE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__FE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__FE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__FE_RESET                                     0x233

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__BE_POS                                       16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__BE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__BE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__BE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__BE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VS1__BE_RESET                                     0x238


/* Register IMGPIPE_H2DV1_TG_VB0*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_OFFSET                                        0x68
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_SIZE                                          32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_RESET                                         0x290462

/* Fields for register IMGPIPE_H2DV1_TG_VB0 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__FE_POS                                       0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__FE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__FE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__FE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__FE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__FE_RESET                                     0x462

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__BE_POS                                       16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__BE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__BE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__BE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__BE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0__BE_RESET                                     0x29


/* Register IMGPIPE_H2DV1_TG_VB0_CR*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR_OFFSET                                     0x6C
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR_SIZE                                       32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR_RESET                                      0x290462

/* Fields for register IMGPIPE_H2DV1_TG_VB0_CR */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__FE_POS                                    0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__FE_WIDTH                                  16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__FE_MASK                                   (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__FE_SET(x)                                 (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__FE_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__FE_RESET                                  0x462

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__BE_POS                                    16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__BE_WIDTH                                  16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__BE_MASK                                   (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__BE_SET(x)                                 (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__BE_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR__BE_RESET                                  0x29


/* Register IMGPIPE_H2DV1_TG_VB0_CR2*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2_OFFSET                                    0x70
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2_SIZE                                      32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2_RESET                                     0x290462

/* Fields for register IMGPIPE_H2DV1_TG_VB0_CR2 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__FE_POS                                   0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__FE_WIDTH                                 16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__FE_MASK                                  (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__FE_SET(x)                                (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__FE_CLEAR                                 (~IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__FE_RESET                                 0x462

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__BE_POS                                   16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__BE_WIDTH                                 16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__BE_MASK                                  (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__BE_SET(x)                                (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__BE_CLEAR                                 (~IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB0_CR2__BE_RESET                                 0x29


/* Register IMGPIPE_H2DV1_TG_VB1*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1_OFFSET                                        0x74
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1_SIZE                                          32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1_RESET                                         0x2470231

/* Fields for register IMGPIPE_H2DV1_TG_VB1 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__FE_POS                                       0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__FE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__FE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__FE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__FE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__FE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__FE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__FE_RESET                                     0x231

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__BE_POS                                       16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__BE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__BE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__BE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__BE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__BE_CLEAR                                     (~IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__BE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_VB1__BE_RESET                                     0x247


/* Register IMGPIPE_H2DV1_TG_SCAN*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SCAN_OFFSET                                       0x78
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SCAN_SIZE                                         32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SCAN_RESET                                        0x0

/* Fields for register IMGPIPE_H2DV1_TG_SCAN */

/* Field MODE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SCAN__MODE_POS                                    0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SCAN__MODE_WIDTH                                  1
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SCAN__MODE_MASK                                   (0x1 << IMG_PIPE_IMGPIPE_H2DV1_TG_SCAN__MODE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SCAN__MODE_SET(x)                                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV1_TG_SCAN__MODE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SCAN__MODE_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV1_TG_SCAN__MODE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_SCAN__MODE_RESET                                  0x0


/* Register IMGPIPE_H2DV1_TG_INTPOS*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS_OFFSET                                     0x7C
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS_SIZE                                       32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS_RESET                                      0x2330465

/* Fields for register IMGPIPE_H2DV1_TG_INTPOS */

/* Field FRAME definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FRAME_POS                                 0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FRAME_WIDTH                               16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FRAME_MASK                                (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FRAME_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FRAME_SET(x)                              (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FRAME_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FRAME_CLEAR                               (~IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FRAME_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FRAME_RESET                               0x465

/* Field FIELD definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FIELD_POS                                 16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FIELD_WIDTH                               16
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FIELD_MASK                                (0xffff << IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FIELD_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FIELD_SET(x)                              (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FIELD_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FIELD_CLEAR                               (~IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FIELD_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_INTPOS__FIELD_RESET                               0x233


/* Register IMGPIPE_H2DV1_TG_MODE*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_MODE_OFFSET                                       0x80
#define IMG_PIPE_IMGPIPE_H2DV1_TG_MODE_SIZE                                         32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_MODE_RESET                                        0x0

/* Fields for register IMGPIPE_H2DV1_TG_MODE */

/* Field EN definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_MODE__EN_POS                                      0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_MODE__EN_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_H2DV1_TG_MODE__EN_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_H2DV1_TG_MODE__EN_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_MODE__EN_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV1_TG_MODE__EN_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_MODE__EN_CLEAR                                    (~IMG_PIPE_IMGPIPE_H2DV1_TG_MODE__EN_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_MODE__EN_RESET                                    0x0


/* Register IMGPIPE_H2DV1_TG_HVREF*/
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF_OFFSET                                      0x84
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF_SIZE                                        32
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF_RESET                                       0x0

/* Fields for register IMGPIPE_H2DV1_TG_HVREF */

/* Field SEL definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__SEL_POS                                    0
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__SEL_WIDTH                                  1
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__SEL_MASK                                   (0x1 << IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__SEL_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__SEL_SET(x)                                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__SEL_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__SEL_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__SEL_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__SEL_RESET                                  0x0

/* Field POL definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__POL_POS                                    1
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__POL_WIDTH                                  1
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__POL_MASK                                   (0x1 << IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__POL_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__POL_SET(x)                                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__POL_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__POL_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__POL_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_TG_HVREF__POL_RESET                                  0x0


/* Register IMGPIPE_H2DV1_CTRL*/
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL_OFFSET                                          0x88
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL_SIZE                                            32
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL_RESET                                           0x20fd2006

/* Fields for register IMGPIPE_H2DV1_CTRL */

/* Field FLUSH definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__FLUSH_POS                                      0
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__FLUSH_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__FLUSH_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_H2DV1_CTRL__FLUSH_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__FLUSH_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV1_CTRL__FLUSH_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__FLUSH_CLEAR                                    (~IMG_PIPE_IMGPIPE_H2DV1_CTRL__FLUSH_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__FLUSH_RESET                                    0x0

/* Field FIFO_AEMP definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__FIFO_AEMP_POS                                  1
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__FIFO_AEMP_WIDTH                                1
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__FIFO_AEMP_MASK                                 (0x1 << IMG_PIPE_IMGPIPE_H2DV1_CTRL__FIFO_AEMP_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__FIFO_AEMP_SET(x)                               (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV1_CTRL__FIFO_AEMP_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__FIFO_AEMP_CLEAR                                (~IMG_PIPE_IMGPIPE_H2DV1_CTRL__FIFO_AEMP_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__FIFO_AEMP_RESET                                0x1

/* Field IPI_HALT definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__IPI_HALT_POS                                   2
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__IPI_HALT_WIDTH                                 1
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__IPI_HALT_MASK                                  (0x1 << IMG_PIPE_IMGPIPE_H2DV1_CTRL__IPI_HALT_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__IPI_HALT_SET(x)                                (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV1_CTRL__IPI_HALT_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__IPI_HALT_CLEAR                                 (~IMG_PIPE_IMGPIPE_H2DV1_CTRL__IPI_HALT_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__IPI_HALT_RESET                                 0x1

/* Field PIX_TOT definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__PIX_TOT_POS                                    3
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__PIX_TOT_WIDTH                                  24
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__PIX_TOT_MASK                                   (0xffffff << IMG_PIPE_IMGPIPE_H2DV1_CTRL__PIX_TOT_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__PIX_TOT_SET(x)                                 (((x) & 0xffffff ) << IMG_PIPE_IMGPIPE_H2DV1_CTRL__PIX_TOT_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__PIX_TOT_CLEAR                                  (~IMG_PIPE_IMGPIPE_H2DV1_CTRL__PIX_TOT_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__PIX_TOT_RESET                                  0x1FA400

/* Field TG_START definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_START_POS                                   27
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_START_WIDTH                                 1
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_START_MASK                                  (0x1 << IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_START_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_START_SET(x)                                (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_START_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_START_CLEAR                                 (~IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_START_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_START_RESET                                 0x0

/* Field TG_CLEAR definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_CLEAR_POS                                   28
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_CLEAR_WIDTH                                 1
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_CLEAR_MASK                                  (0x1 << IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_CLEAR_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_CLEAR_SET(x)                                (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_CLEAR_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_CLEAR_CLEAR                                 (~IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_CLEAR_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__TG_CLEAR_RESET                                 0x0

/* Field ENABLE definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__ENABLE_POS                                     29
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__ENABLE_WIDTH                                   1
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__ENABLE_MASK                                    (0x1 << IMG_PIPE_IMGPIPE_H2DV1_CTRL__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__ENABLE_SET(x)                                  (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV1_CTRL__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__ENABLE_CLEAR                                   (~IMG_PIPE_IMGPIPE_H2DV1_CTRL__ENABLE_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__ENABLE_RESET                                   0x1

/* Field BYPASS_TG_FIFO definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__BYPASS_TG_FIFO_POS                             30
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__BYPASS_TG_FIFO_WIDTH                           1
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__BYPASS_TG_FIFO_MASK                            (0x1 << IMG_PIPE_IMGPIPE_H2DV1_CTRL__BYPASS_TG_FIFO_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__BYPASS_TG_FIFO_SET(x)                          (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DV1_CTRL__BYPASS_TG_FIFO_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__BYPASS_TG_FIFO_CLEAR                           (~IMG_PIPE_IMGPIPE_H2DV1_CTRL__BYPASS_TG_FIFO_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL__BYPASS_TG_FIFO_RESET                           0x0


/* Register IMGPIPE_H2DV1_CTRL1*/
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL1_OFFSET                                         0x8C
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL1_SIZE                                           32
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL1_RESET                                          0x20fd2007

/* Fields for register IMGPIPE_H2DV1_CTRL1 */

/* Field NFRAMES_SKIP definitions */
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL1__NFRAMES_SKIP_POS                              0
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL1__NFRAMES_SKIP_WIDTH                            8
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL1__NFRAMES_SKIP_MASK                             (0xff << IMG_PIPE_IMGPIPE_H2DV1_CTRL1__NFRAMES_SKIP_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL1__NFRAMES_SKIP_SET(x)                           (((x) & 0xff ) << IMG_PIPE_IMGPIPE_H2DV1_CTRL1__NFRAMES_SKIP_POS)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL1__NFRAMES_SKIP_CLEAR                            (~IMG_PIPE_IMGPIPE_H2DV1_CTRL1__NFRAMES_SKIP_MASK)
#define IMG_PIPE_IMGPIPE_H2DV1_CTRL1__NFRAMES_SKIP_RESET                            0x3


/* Register IMGPIPE_H2DH0_WRCLIENT_WR*/
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR_OFFSET                                   0x90
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR_SIZE                                     32
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR_RESET                                    0x0

/* Fields for register IMGPIPE_H2DH0_WRCLIENT_WR */

/* Field START definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__START_POS                               0
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__START_WIDTH                             1
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__START_MASK                              (0x1 << IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__START_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__START_SET(x)                            (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__START_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__START_CLEAR                             (~IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__START_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__START_RESET                             0x0

/* Field CLEAR definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__CLEAR_POS                               1
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__CLEAR_WIDTH                             1
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__CLEAR_MASK                              (0x1 << IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__CLEAR_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__CLEAR_SET(x)                            (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__CLEAR_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__CLEAR_CLEAR                             (~IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__CLEAR_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_WR__CLEAR_RESET                             0x0


/* Register IMGPIPE_H2DH0_WRCLIENT_PIX*/
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PIX_OFFSET                                  0x94
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PIX_SIZE                                    32
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PIX_RESET                                   0x64

/* Fields for register IMGPIPE_H2DH0_WRCLIENT_PIX */

/* Field TOT definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PIX__TOT_POS                                0
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PIX__TOT_WIDTH                              32
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PIX__TOT_MASK                               (0xffffffff << IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PIX__TOT_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PIX__TOT_SET(x)                             (((x) & 0xffffffff ) << IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PIX__TOT_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PIX__TOT_CLEAR                              (~IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PIX__TOT_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PIX__TOT_RESET                              0x64


/* Register IMGPIPE_H2DH0_WRCLIENT_NONSTDRES*/
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES_OFFSET                            0x98
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES_SIZE                              32
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES_RESET                             0xc8

/* Fields for register IMGPIPE_H2DH0_WRCLIENT_NONSTDRES */

/* Field ENABLE definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__ENABLE_POS                       0
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__ENABLE_WIDTH                     1
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__ENABLE_MASK                      (0x1 << IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__ENABLE_SET(x)                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__ENABLE_CLEAR                     (~IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__ENABLE_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__ENABLE_RESET                     0x0

/* Field PIXLINETOT definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__PIXLINETOT_POS                   1
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__PIXLINETOT_WIDTH                 13
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__PIXLINETOT_MASK                  (0x1fff << IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__PIXLINETOT_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__PIXLINETOT_SET(x)                (((x) & 0x1fff ) << IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__PIXLINETOT_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__PIXLINETOT_CLEAR                 (~IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__PIXLINETOT_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_NONSTDRES__PIXLINETOT_RESET                 0x64


/* Register IMGPIPE_H2DH0_WRCLIENT_PACK*/
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PACK_OFFSET                                 0x9C
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PACK_SIZE                                   32
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PACK_RESET                                  0x0

/* Fields for register IMGPIPE_H2DH0_WRCLIENT_PACK */

/* Field SEL definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PACK__SEL_POS                               0
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PACK__SEL_WIDTH                             4
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PACK__SEL_MASK                              (0xf << IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PACK__SEL_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PACK__SEL_SET(x)                            (((x) & 0xf ) << IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PACK__SEL_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PACK__SEL_CLEAR                             (~IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PACK__SEL_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_WRCLIENT_PACK__SEL_RESET                             0x0


/* Register IMGPIPE_H2DH0_CTRL*/
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL_OFFSET                                          0xA0
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL_SIZE                                            32
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL_RESET                                           0xe

/* Fields for register IMGPIPE_H2DH0_CTRL */

/* Field FLUSH definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__FLUSH_POS                                      0
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__FLUSH_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__FLUSH_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_H2DH0_CTRL__FLUSH_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__FLUSH_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH0_CTRL__FLUSH_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__FLUSH_CLEAR                                    (~IMG_PIPE_IMGPIPE_H2DH0_CTRL__FLUSH_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__FLUSH_RESET                                    0x0

/* Field ENABLE definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ENABLE_POS                                     1
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ENABLE_WIDTH                                   1
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ENABLE_MASK                                    (0x1 << IMG_PIPE_IMGPIPE_H2DH0_CTRL__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ENABLE_SET(x)                                  (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH0_CTRL__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ENABLE_CLEAR                                   (~IMG_PIPE_IMGPIPE_H2DH0_CTRL__ENABLE_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ENABLE_RESET                                   0x1

/* Field NFRAMES_SKIP definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__NFRAMES_SKIP_POS                               2
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__NFRAMES_SKIP_WIDTH                             8
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__NFRAMES_SKIP_MASK                              (0xff << IMG_PIPE_IMGPIPE_H2DH0_CTRL__NFRAMES_SKIP_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__NFRAMES_SKIP_SET(x)                            (((x) & 0xff ) << IMG_PIPE_IMGPIPE_H2DH0_CTRL__NFRAMES_SKIP_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__NFRAMES_SKIP_CLEAR                             (~IMG_PIPE_IMGPIPE_H2DH0_CTRL__NFRAMES_SKIP_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__NFRAMES_SKIP_RESET                             0x3

/* Field CAPTURE_SW definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__CAPTURE_SW_POS                                 10
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__CAPTURE_SW_WIDTH                               1
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__CAPTURE_SW_MASK                                (0x1 << IMG_PIPE_IMGPIPE_H2DH0_CTRL__CAPTURE_SW_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__CAPTURE_SW_SET(x)                              (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH0_CTRL__CAPTURE_SW_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__CAPTURE_SW_CLEAR                               (~IMG_PIPE_IMGPIPE_H2DH0_CTRL__CAPTURE_SW_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__CAPTURE_SW_RESET                               0x0

/* Field ONE_SHOT_CAPTURE_ON definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_ON_POS                        11
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_ON_WIDTH                      1
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_ON_MASK                       (0x1 << IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_ON_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_ON_SET(x)                     (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_ON_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_ON_CLEAR                      (~IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_ON_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_ON_RESET                      0x0

/* Field ONE_SHOT_CAPTURE definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_POS                           12
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_WIDTH                         1
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_MASK                          (0x1 << IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_SET(x)                        (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_CLEAR                         (~IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__ONE_SHOT_CAPTURE_RESET                         0x0

/* Field N_EOF definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__N_EOF_POS                                      13
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__N_EOF_WIDTH                                    8
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__N_EOF_MASK                                     (0xff << IMG_PIPE_IMGPIPE_H2DH0_CTRL__N_EOF_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__N_EOF_SET(x)                                   (((x) & 0xff ) << IMG_PIPE_IMGPIPE_H2DH0_CTRL__N_EOF_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__N_EOF_CLEAR                                    (~IMG_PIPE_IMGPIPE_H2DH0_CTRL__N_EOF_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__N_EOF_RESET                                    0x0

/* Field IMAGE_RES_HALT_EN definitions */
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__IMAGE_RES_HALT_EN_POS                          21
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__IMAGE_RES_HALT_EN_WIDTH                        1
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__IMAGE_RES_HALT_EN_MASK                         (0x1 << IMG_PIPE_IMGPIPE_H2DH0_CTRL__IMAGE_RES_HALT_EN_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__IMAGE_RES_HALT_EN_SET(x)                       (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH0_CTRL__IMAGE_RES_HALT_EN_POS)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__IMAGE_RES_HALT_EN_CLEAR                        (~IMG_PIPE_IMGPIPE_H2DH0_CTRL__IMAGE_RES_HALT_EN_MASK)
#define IMG_PIPE_IMGPIPE_H2DH0_CTRL__IMAGE_RES_HALT_EN_RESET                        0x0


/* Register IMGPIPE_H2DH1_WRCLIENT_WR*/
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR_OFFSET                                   0xA4
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR_SIZE                                     32
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR_RESET                                    0x0

/* Fields for register IMGPIPE_H2DH1_WRCLIENT_WR */

/* Field START definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__START_POS                               0
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__START_WIDTH                             1
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__START_MASK                              (0x1 << IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__START_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__START_SET(x)                            (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__START_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__START_CLEAR                             (~IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__START_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__START_RESET                             0x0

/* Field CLEAR definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__CLEAR_POS                               1
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__CLEAR_WIDTH                             1
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__CLEAR_MASK                              (0x1 << IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__CLEAR_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__CLEAR_SET(x)                            (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__CLEAR_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__CLEAR_CLEAR                             (~IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__CLEAR_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_WR__CLEAR_RESET                             0x0


/* Register IMGPIPE_H2DH1_WRCLIENT_PIX*/
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PIX_OFFSET                                  0xA8
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PIX_SIZE                                    32
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PIX_RESET                                   0x64

/* Fields for register IMGPIPE_H2DH1_WRCLIENT_PIX */

/* Field TOT definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PIX__TOT_POS                                0
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PIX__TOT_WIDTH                              32
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PIX__TOT_MASK                               (0xffffffff << IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PIX__TOT_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PIX__TOT_SET(x)                             (((x) & 0xffffffff ) << IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PIX__TOT_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PIX__TOT_CLEAR                              (~IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PIX__TOT_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PIX__TOT_RESET                              0x64


/* Register IMGPIPE_H2DH1_WRCLIENT_NONSTDRES*/
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES_OFFSET                            0xAC
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES_SIZE                              32
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES_RESET                             0xc8

/* Fields for register IMGPIPE_H2DH1_WRCLIENT_NONSTDRES */

/* Field ENABLE definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__ENABLE_POS                       0
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__ENABLE_WIDTH                     1
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__ENABLE_MASK                      (0x1 << IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__ENABLE_SET(x)                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__ENABLE_CLEAR                     (~IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__ENABLE_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__ENABLE_RESET                     0x0

/* Field PIXLINETOT definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__PIXLINETOT_POS                   1
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__PIXLINETOT_WIDTH                 13
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__PIXLINETOT_MASK                  (0x1fff << IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__PIXLINETOT_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__PIXLINETOT_SET(x)                (((x) & 0x1fff ) << IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__PIXLINETOT_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__PIXLINETOT_CLEAR                 (~IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__PIXLINETOT_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_NONSTDRES__PIXLINETOT_RESET                 0x64


/* Register IMGPIPE_H2DH1_WRCLIENT_PACK*/
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PACK_OFFSET                                 0xB0
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PACK_SIZE                                   32
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PACK_RESET                                  0x0

/* Fields for register IMGPIPE_H2DH1_WRCLIENT_PACK */

/* Field SEL definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PACK__SEL_POS                               0
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PACK__SEL_WIDTH                             4
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PACK__SEL_MASK                              (0xf << IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PACK__SEL_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PACK__SEL_SET(x)                            (((x) & 0xf ) << IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PACK__SEL_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PACK__SEL_CLEAR                             (~IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PACK__SEL_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_WRCLIENT_PACK__SEL_RESET                             0x0


/* Register IMGPIPE_H2DH1_CTRL*/
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL_OFFSET                                          0xB4
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL_SIZE                                            32
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL_RESET                                           0xe

/* Fields for register IMGPIPE_H2DH1_CTRL */

/* Field FLUSH definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__FLUSH_POS                                      0
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__FLUSH_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__FLUSH_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_H2DH1_CTRL__FLUSH_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__FLUSH_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH1_CTRL__FLUSH_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__FLUSH_CLEAR                                    (~IMG_PIPE_IMGPIPE_H2DH1_CTRL__FLUSH_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__FLUSH_RESET                                    0x0

/* Field ENABLE definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ENABLE_POS                                     1
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ENABLE_WIDTH                                   1
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ENABLE_MASK                                    (0x1 << IMG_PIPE_IMGPIPE_H2DH1_CTRL__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ENABLE_SET(x)                                  (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH1_CTRL__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ENABLE_CLEAR                                   (~IMG_PIPE_IMGPIPE_H2DH1_CTRL__ENABLE_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ENABLE_RESET                                   0x1

/* Field NFRAMES_SKIP definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__NFRAMES_SKIP_POS                               2
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__NFRAMES_SKIP_WIDTH                             8
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__NFRAMES_SKIP_MASK                              (0xff << IMG_PIPE_IMGPIPE_H2DH1_CTRL__NFRAMES_SKIP_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__NFRAMES_SKIP_SET(x)                            (((x) & 0xff ) << IMG_PIPE_IMGPIPE_H2DH1_CTRL__NFRAMES_SKIP_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__NFRAMES_SKIP_CLEAR                             (~IMG_PIPE_IMGPIPE_H2DH1_CTRL__NFRAMES_SKIP_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__NFRAMES_SKIP_RESET                             0x3

/* Field CAPTURE_SW definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__CAPTURE_SW_POS                                 10
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__CAPTURE_SW_WIDTH                               1
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__CAPTURE_SW_MASK                                (0x1 << IMG_PIPE_IMGPIPE_H2DH1_CTRL__CAPTURE_SW_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__CAPTURE_SW_SET(x)                              (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH1_CTRL__CAPTURE_SW_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__CAPTURE_SW_CLEAR                               (~IMG_PIPE_IMGPIPE_H2DH1_CTRL__CAPTURE_SW_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__CAPTURE_SW_RESET                               0x0

/* Field ONE_SHOT_CAPTURE_ON definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_ON_POS                        11
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_ON_WIDTH                      1
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_ON_MASK                       (0x1 << IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_ON_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_ON_SET(x)                     (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_ON_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_ON_CLEAR                      (~IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_ON_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_ON_RESET                      0x0

/* Field ONE_SHOT_CAPTURE definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_POS                           12
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_WIDTH                         1
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_MASK                          (0x1 << IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_SET(x)                        (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_CLEAR                         (~IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__ONE_SHOT_CAPTURE_RESET                         0x0

/* Field N_EOF definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__N_EOF_POS                                      13
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__N_EOF_WIDTH                                    8
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__N_EOF_MASK                                     (0xff << IMG_PIPE_IMGPIPE_H2DH1_CTRL__N_EOF_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__N_EOF_SET(x)                                   (((x) & 0xff ) << IMG_PIPE_IMGPIPE_H2DH1_CTRL__N_EOF_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__N_EOF_CLEAR                                    (~IMG_PIPE_IMGPIPE_H2DH1_CTRL__N_EOF_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__N_EOF_RESET                                    0x0

/* Field IMAGE_RES_HALT_EN definitions */
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__IMAGE_RES_HALT_EN_POS                          21
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__IMAGE_RES_HALT_EN_WIDTH                        1
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__IMAGE_RES_HALT_EN_MASK                         (0x1 << IMG_PIPE_IMGPIPE_H2DH1_CTRL__IMAGE_RES_HALT_EN_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__IMAGE_RES_HALT_EN_SET(x)                       (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_H2DH1_CTRL__IMAGE_RES_HALT_EN_POS)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__IMAGE_RES_HALT_EN_CLEAR                        (~IMG_PIPE_IMGPIPE_H2DH1_CTRL__IMAGE_RES_HALT_EN_MASK)
#define IMG_PIPE_IMGPIPE_H2DH1_CTRL__IMAGE_RES_HALT_EN_RESET                        0x0


/* Register IMGPIPE_DH2DV_TG_INIT*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT_OFFSET                                       0xB8
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT_SIZE                                         32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT_RESET                                        0x10001

/* Fields for register IMGPIPE_DH2DV_TG_INIT */

/* Field Y definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__Y_POS                                       0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__Y_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__Y_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__Y_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__Y_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__Y_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__Y_CLEAR                                     (~IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__Y_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__Y_RESET                                     0x1

/* Field X definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__X_POS                                       16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__X_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__X_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__X_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__X_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__X_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__X_CLEAR                                     (~IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__X_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INIT__X_RESET                                     0x1


/* Register IMGPIPE_DH2DV_TG_SIZE*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE_OFFSET                                       0xBC
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE_SIZE                                         32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE_RESET                                        0x8980465

/* Fields for register IMGPIPE_DH2DV_TG_SIZE */

/* Field Y definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__Y_POS                                       0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__Y_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__Y_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__Y_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__Y_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__Y_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__Y_CLEAR                                     (~IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__Y_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__Y_RESET                                     0x465

/* Field X definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__X_POS                                       16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__X_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__X_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__X_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__X_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__X_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__X_CLEAR                                     (~IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__X_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SIZE__X_RESET                                     0x898


/* Register IMGPIPE_DH2DV_TG_HS*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS_OFFSET                                         0xC0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS_SIZE                                           32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS_RESET                                          0x2c0001

/* Fields for register IMGPIPE_DH2DV_TG_HS */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS__FE_POS                                        0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS__FE_WIDTH                                      16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS__FE_MASK                                       (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_HS__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS__FE_SET(x)                                     (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_HS__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS__FE_CLEAR                                      (~IMG_PIPE_IMGPIPE_DH2DV_TG_HS__FE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS__FE_RESET                                      0x1

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS__BE_POS                                        16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS__BE_WIDTH                                      16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS__BE_MASK                                       (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_HS__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS__BE_SET(x)                                     (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_HS__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS__BE_CLEAR                                      (~IMG_PIPE_IMGPIPE_DH2DV_TG_HS__BE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HS__BE_RESET                                      0x2C


/* Register IMGPIPE_DH2DV_TG_HB*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_OFFSET                                         0xC4
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_SIZE                                           32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_RESET                                          0xc00841

/* Fields for register IMGPIPE_DH2DV_TG_HB */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB__FE_POS                                        0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB__FE_WIDTH                                      16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB__FE_MASK                                       (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_HB__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB__FE_SET(x)                                     (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_HB__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB__FE_CLEAR                                      (~IMG_PIPE_IMGPIPE_DH2DV_TG_HB__FE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB__FE_RESET                                      0x841

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB__BE_POS                                        16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB__BE_WIDTH                                      16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB__BE_MASK                                       (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_HB__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB__BE_SET(x)                                     (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_HB__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB__BE_CLEAR                                      (~IMG_PIPE_IMGPIPE_DH2DV_TG_HB__BE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB__BE_RESET                                      0xC0


/* Register IMGPIPE_DH2DV_TG_HB_CR*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR_OFFSET                                      0xC8
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR_SIZE                                        32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR_RESET                                       0xc00841

/* Fields for register IMGPIPE_DH2DV_TG_HB_CR */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__FE_POS                                     0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__FE_WIDTH                                   16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__FE_MASK                                    (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__FE_SET(x)                                  (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__FE_CLEAR                                   (~IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__FE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__FE_RESET                                   0x841

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__BE_POS                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__BE_WIDTH                                   16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__BE_MASK                                    (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__BE_SET(x)                                  (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__BE_CLEAR                                   (~IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__BE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR__BE_RESET                                   0xC0


/* Register IMGPIPE_DH2DV_TG_HB_CR2*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2_OFFSET                                     0xCC
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2_SIZE                                       32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2_RESET                                      0xc00841

/* Fields for register IMGPIPE_DH2DV_TG_HB_CR2 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__FE_POS                                    0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__FE_WIDTH                                  16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__FE_MASK                                   (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__FE_SET(x)                                 (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__FE_CLEAR                                  (~IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__FE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__FE_RESET                                  0x841

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__BE_POS                                    16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__BE_WIDTH                                  16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__BE_MASK                                   (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__BE_SET(x)                                 (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__BE_CLEAR                                  (~IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__BE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HB_CR2__BE_RESET                                  0xC0


/* Register IMGPIPE_DH2DV_TG_VS0*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0_OFFSET                                        0xD0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0_SIZE                                          32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0_RESET                                         0x50001

/* Fields for register IMGPIPE_DH2DV_TG_VS0 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__FE_POS                                       0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__FE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__FE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__FE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__FE_CLEAR                                     (~IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__FE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__FE_RESET                                     0x1

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__BE_POS                                       16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__BE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__BE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__BE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__BE_CLEAR                                     (~IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__BE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS0__BE_RESET                                     0x5


/* Register IMGPIPE_DH2DV_TG_VS1*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1_OFFSET                                        0xD4
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1_SIZE                                          32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1_RESET                                         0x2380233

/* Fields for register IMGPIPE_DH2DV_TG_VS1 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__FE_POS                                       0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__FE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__FE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__FE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__FE_CLEAR                                     (~IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__FE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__FE_RESET                                     0x233

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__BE_POS                                       16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__BE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__BE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__BE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__BE_CLEAR                                     (~IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__BE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VS1__BE_RESET                                     0x238


/* Register IMGPIPE_DH2DV_TG_VB0*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_OFFSET                                        0xD8
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_SIZE                                          32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_RESET                                         0x290462

/* Fields for register IMGPIPE_DH2DV_TG_VB0 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__FE_POS                                       0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__FE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__FE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__FE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__FE_CLEAR                                     (~IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__FE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__FE_RESET                                     0x462

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__BE_POS                                       16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__BE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__BE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__BE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__BE_CLEAR                                     (~IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__BE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0__BE_RESET                                     0x29


/* Register IMGPIPE_DH2DV_TG_VB0_CR*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR_OFFSET                                     0xDC
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR_SIZE                                       32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR_RESET                                      0x290462

/* Fields for register IMGPIPE_DH2DV_TG_VB0_CR */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__FE_POS                                    0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__FE_WIDTH                                  16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__FE_MASK                                   (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__FE_SET(x)                                 (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__FE_CLEAR                                  (~IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__FE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__FE_RESET                                  0x462

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__BE_POS                                    16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__BE_WIDTH                                  16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__BE_MASK                                   (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__BE_SET(x)                                 (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__BE_CLEAR                                  (~IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__BE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR__BE_RESET                                  0x29


/* Register IMGPIPE_DH2DV_TG_VB0_CR2*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2_OFFSET                                    0xE0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2_SIZE                                      32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2_RESET                                     0x290462

/* Fields for register IMGPIPE_DH2DV_TG_VB0_CR2 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__FE_POS                                   0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__FE_WIDTH                                 16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__FE_MASK                                  (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__FE_SET(x)                                (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__FE_CLEAR                                 (~IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__FE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__FE_RESET                                 0x462

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__BE_POS                                   16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__BE_WIDTH                                 16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__BE_MASK                                  (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__BE_SET(x)                                (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__BE_CLEAR                                 (~IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__BE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB0_CR2__BE_RESET                                 0x29


/* Register IMGPIPE_DH2DV_TG_VB1*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1_OFFSET                                        0xE4
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1_SIZE                                          32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1_RESET                                         0x2470231

/* Fields for register IMGPIPE_DH2DV_TG_VB1 */

/* Field FE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__FE_POS                                       0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__FE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__FE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__FE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__FE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__FE_CLEAR                                     (~IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__FE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__FE_RESET                                     0x231

/* Field BE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__BE_POS                                       16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__BE_WIDTH                                     16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__BE_MASK                                      (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__BE_SET(x)                                    (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__BE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__BE_CLEAR                                     (~IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__BE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_VB1__BE_RESET                                     0x247


/* Register IMGPIPE_DH2DV_TG_SCAN*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SCAN_OFFSET                                       0xE8
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SCAN_SIZE                                         32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SCAN_RESET                                        0x0

/* Fields for register IMGPIPE_DH2DV_TG_SCAN */

/* Field MODE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SCAN__MODE_POS                                    0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SCAN__MODE_WIDTH                                  1
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SCAN__MODE_MASK                                   (0x1 << IMG_PIPE_IMGPIPE_DH2DV_TG_SCAN__MODE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SCAN__MODE_SET(x)                                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_TG_SCAN__MODE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SCAN__MODE_CLEAR                                  (~IMG_PIPE_IMGPIPE_DH2DV_TG_SCAN__MODE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_SCAN__MODE_RESET                                  0x0


/* Register IMGPIPE_DH2DV_TG_INTPOS*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS_OFFSET                                     0xEC
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS_SIZE                                       32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS_RESET                                      0x2330465

/* Fields for register IMGPIPE_DH2DV_TG_INTPOS */

/* Field FRAME definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FRAME_POS                                 0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FRAME_WIDTH                               16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FRAME_MASK                                (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FRAME_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FRAME_SET(x)                              (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FRAME_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FRAME_CLEAR                               (~IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FRAME_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FRAME_RESET                               0x465

/* Field FIELD definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FIELD_POS                                 16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FIELD_WIDTH                               16
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FIELD_MASK                                (0xffff << IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FIELD_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FIELD_SET(x)                              (((x) & 0xffff ) << IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FIELD_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FIELD_CLEAR                               (~IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FIELD_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_INTPOS__FIELD_RESET                               0x233


/* Register IMGPIPE_DH2DV_TG_MODE*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_MODE_OFFSET                                       0xF0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_MODE_SIZE                                         32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_MODE_RESET                                        0x0

/* Fields for register IMGPIPE_DH2DV_TG_MODE */

/* Field EN definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_MODE__EN_POS                                      0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_MODE__EN_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_DH2DV_TG_MODE__EN_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_DH2DV_TG_MODE__EN_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_MODE__EN_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_TG_MODE__EN_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_MODE__EN_CLEAR                                    (~IMG_PIPE_IMGPIPE_DH2DV_TG_MODE__EN_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_MODE__EN_RESET                                    0x0


/* Register IMGPIPE_DH2DV_TG_HVREF*/
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF_OFFSET                                      0xF4
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF_SIZE                                        32
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF_RESET                                       0x0

/* Fields for register IMGPIPE_DH2DV_TG_HVREF */

/* Field SEL definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__SEL_POS                                    0
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__SEL_WIDTH                                  1
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__SEL_MASK                                   (0x1 << IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__SEL_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__SEL_SET(x)                                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__SEL_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__SEL_CLEAR                                  (~IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__SEL_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__SEL_RESET                                  0x0

/* Field POL definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__POL_POS                                    1
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__POL_WIDTH                                  1
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__POL_MASK                                   (0x1 << IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__POL_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__POL_SET(x)                                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__POL_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__POL_CLEAR                                  (~IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__POL_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_TG_HVREF__POL_RESET                                  0x0


/* Register IMGPIPE_DH2DV_RDCLIENT_RD*/
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD_OFFSET                                   0xF8
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD_SIZE                                     32
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD_RESET                                    0x0

/* Fields for register IMGPIPE_DH2DV_RDCLIENT_RD */

/* Field START definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__START_POS                               0
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__START_WIDTH                             1
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__START_MASK                              (0x1 << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__START_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__START_SET(x)                            (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__START_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__START_CLEAR                             (~IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__START_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__START_RESET                             0x0

/* Field CLEAR definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__CLEAR_POS                               1
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__CLEAR_WIDTH                             1
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__CLEAR_MASK                              (0x1 << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__CLEAR_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__CLEAR_SET(x)                            (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__CLEAR_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__CLEAR_CLEAR                             (~IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__CLEAR_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_RD__CLEAR_RESET                             0x0


/* Register IMGPIPE_DH2DV_RDCLIENT_WORD*/
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_WORD_OFFSET                                 0xFC
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_WORD_SIZE                                   32
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_WORD_RESET                                  0x64

/* Fields for register IMGPIPE_DH2DV_RDCLIENT_WORD */

/* Field TOT definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_WORD__TOT_POS                               0
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_WORD__TOT_WIDTH                             32
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_WORD__TOT_MASK                              (0xffffffff << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_WORD__TOT_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_WORD__TOT_SET(x)                            (((x) & 0xffffffff ) << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_WORD__TOT_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_WORD__TOT_CLEAR                             (~IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_WORD__TOT_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_WORD__TOT_RESET                             0x64


/* Register IMGPIPE_DH2DV_RDCLIENT_NONSTDRES*/
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES_OFFSET                            0x100
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES_SIZE                              32
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES_RESET                             0x140c8

/* Fields for register IMGPIPE_DH2DV_RDCLIENT_NONSTDRES */

/* Field ENABLE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__ENABLE_POS                       0
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__ENABLE_WIDTH                     1
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__ENABLE_MASK                      (0x1 << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__ENABLE_SET(x)                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__ENABLE_CLEAR                     (~IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__ENABLE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__ENABLE_RESET                     0x0

/* Field PIXLINETOT definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__PIXLINETOT_POS                   1
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__PIXLINETOT_WIDTH                 13
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__PIXLINETOT_MASK                  (0x1fff << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__PIXLINETOT_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__PIXLINETOT_SET(x)                (((x) & 0x1fff ) << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__PIXLINETOT_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__PIXLINETOT_CLEAR                 (~IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__PIXLINETOT_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__PIXLINETOT_RESET                 0x64

/* Field FLUSHCNT definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__FLUSHCNT_POS                     14
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__FLUSHCNT_WIDTH                   4
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__FLUSHCNT_MASK                    (0xf << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__FLUSHCNT_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__FLUSHCNT_SET(x)                  (((x) & 0xf ) << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__FLUSHCNT_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__FLUSHCNT_CLEAR                   (~IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__FLUSHCNT_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_NONSTDRES__FLUSHCNT_RESET                   0x5


/* Register IMGPIPE_DH2DV_RDCLIENT_PACK*/
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_PACK_OFFSET                                 0x104
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_PACK_SIZE                                   32
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_PACK_RESET                                  0x0

/* Fields for register IMGPIPE_DH2DV_RDCLIENT_PACK */

/* Field SEL definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_PACK__SEL_POS                               0
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_PACK__SEL_WIDTH                             4
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_PACK__SEL_MASK                              (0xf << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_PACK__SEL_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_PACK__SEL_SET(x)                            (((x) & 0xf ) << IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_PACK__SEL_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_PACK__SEL_CLEAR                             (~IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_PACK__SEL_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_RDCLIENT_PACK__SEL_RESET                             0x0


/* Register IMGPIPE_DH2DV_CTRL*/
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL_OFFSET                                          0x108
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL_SIZE                                            32
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL_RESET                                           0x20fd2006

/* Fields for register IMGPIPE_DH2DV_CTRL */

/* Field FLUSH definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__FLUSH_POS                                      0
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__FLUSH_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__FLUSH_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_DH2DV_CTRL__FLUSH_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__FLUSH_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_CTRL__FLUSH_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__FLUSH_CLEAR                                    (~IMG_PIPE_IMGPIPE_DH2DV_CTRL__FLUSH_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__FLUSH_RESET                                    0x0

/* Field FIFO_AEMP definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__FIFO_AEMP_POS                                  1
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__FIFO_AEMP_WIDTH                                1
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__FIFO_AEMP_MASK                                 (0x1 << IMG_PIPE_IMGPIPE_DH2DV_CTRL__FIFO_AEMP_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__FIFO_AEMP_SET(x)                               (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_CTRL__FIFO_AEMP_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__FIFO_AEMP_CLEAR                                (~IMG_PIPE_IMGPIPE_DH2DV_CTRL__FIFO_AEMP_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__FIFO_AEMP_RESET                                0x1

/* Field IPI_HALT definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__IPI_HALT_POS                                   2
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__IPI_HALT_WIDTH                                 1
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__IPI_HALT_MASK                                  (0x1 << IMG_PIPE_IMGPIPE_DH2DV_CTRL__IPI_HALT_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__IPI_HALT_SET(x)                                (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_CTRL__IPI_HALT_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__IPI_HALT_CLEAR                                 (~IMG_PIPE_IMGPIPE_DH2DV_CTRL__IPI_HALT_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__IPI_HALT_RESET                                 0x1

/* Field PIX_TOT definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__PIX_TOT_POS                                    3
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__PIX_TOT_WIDTH                                  24
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__PIX_TOT_MASK                                   (0xffffff << IMG_PIPE_IMGPIPE_DH2DV_CTRL__PIX_TOT_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__PIX_TOT_SET(x)                                 (((x) & 0xffffff ) << IMG_PIPE_IMGPIPE_DH2DV_CTRL__PIX_TOT_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__PIX_TOT_CLEAR                                  (~IMG_PIPE_IMGPIPE_DH2DV_CTRL__PIX_TOT_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__PIX_TOT_RESET                                  0x1FA400

/* Field TG_START definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_START_POS                                   27
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_START_WIDTH                                 1
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_START_MASK                                  (0x1 << IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_START_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_START_SET(x)                                (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_START_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_START_CLEAR                                 (~IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_START_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_START_RESET                                 0x0

/* Field TG_CLEAR definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_CLEAR_POS                                   28
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_CLEAR_WIDTH                                 1
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_CLEAR_MASK                                  (0x1 << IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_CLEAR_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_CLEAR_SET(x)                                (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_CLEAR_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_CLEAR_CLEAR                                 (~IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_CLEAR_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__TG_CLEAR_RESET                                 0x0

/* Field ENABLE definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__ENABLE_POS                                     29
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__ENABLE_WIDTH                                   1
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__ENABLE_MASK                                    (0x1 << IMG_PIPE_IMGPIPE_DH2DV_CTRL__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__ENABLE_SET(x)                                  (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_CTRL__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__ENABLE_CLEAR                                   (~IMG_PIPE_IMGPIPE_DH2DV_CTRL__ENABLE_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__ENABLE_RESET                                   0x1

/* Field IMAGE_RES_HALT_EN definitions */
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__IMAGE_RES_HALT_EN_POS                          30
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__IMAGE_RES_HALT_EN_WIDTH                        1
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__IMAGE_RES_HALT_EN_MASK                         (0x1 << IMG_PIPE_IMGPIPE_DH2DV_CTRL__IMAGE_RES_HALT_EN_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__IMAGE_RES_HALT_EN_SET(x)                       (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_DH2DV_CTRL__IMAGE_RES_HALT_EN_POS)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__IMAGE_RES_HALT_EN_CLEAR                        (~IMG_PIPE_IMGPIPE_DH2DV_CTRL__IMAGE_RES_HALT_EN_MASK)
#define IMG_PIPE_IMGPIPE_DH2DV_CTRL__IMAGE_RES_HALT_EN_RESET                        0x0


/* Register IMGPIPE_IMAGERESWRAP_WRCLIENT_WR*/
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR_OFFSET                            0x10C
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR_SIZE                              32
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR_RESET                             0x0

/* Fields for register IMGPIPE_IMAGERESWRAP_WRCLIENT_WR */

/* Field START definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__START_POS                        0
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__START_WIDTH                      1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__START_MASK                       (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__START_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__START_SET(x)                     (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__START_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__START_CLEAR                      (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__START_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__START_RESET                      0x0

/* Field CLEAR definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__CLEAR_POS                        1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__CLEAR_WIDTH                      1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__CLEAR_MASK                       (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__CLEAR_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__CLEAR_SET(x)                     (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__CLEAR_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__CLEAR_CLEAR                      (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__CLEAR_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_WR__CLEAR_RESET                      0x0


/* Register IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX*/
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX_OFFSET                           0x110
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX_SIZE                             32
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX_RESET                            0x64

/* Fields for register IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX */

/* Field TOT definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX__TOT_POS                         0
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX__TOT_WIDTH                       32
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX__TOT_MASK                        (0xffffffff << IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX__TOT_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX__TOT_SET(x)                      (((x) & 0xffffffff ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX__TOT_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX__TOT_CLEAR                       (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX__TOT_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PIX__TOT_RESET                       0x64


/* Register IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES*/
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES_OFFSET                     0x114
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES_SIZE                       32
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES_RESET                      0xc8

/* Fields for register IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES */

/* Field ENABLE definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__ENABLE_POS                0
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__ENABLE_WIDTH              1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__ENABLE_MASK               (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__ENABLE_SET(x)             (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__ENABLE_CLEAR              (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__ENABLE_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__ENABLE_RESET              0x0

/* Field PIXLINETOT definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__PIXLINETOT_POS            1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__PIXLINETOT_WIDTH          13
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__PIXLINETOT_MASK           (0x1fff << IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__PIXLINETOT_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__PIXLINETOT_SET(x)         (((x) & 0x1fff ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__PIXLINETOT_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__PIXLINETOT_CLEAR          (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__PIXLINETOT_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_NONSTDRES__PIXLINETOT_RESET          0x64


/* Register IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK*/
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK_OFFSET                          0x118
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK_SIZE                            32
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK_RESET                           0x0

/* Fields for register IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK */

/* Field SEL definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK__SEL_POS                        0
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK__SEL_WIDTH                      4
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK__SEL_MASK                       (0xf << IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK__SEL_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK__SEL_SET(x)                     (((x) & 0xf ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK__SEL_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK__SEL_CLEAR                      (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK__SEL_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_WRCLIENT_PACK__SEL_RESET                      0x0


/* Register IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE*/
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE_OFFSET                     0x11C
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE_SIZE                       32
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE_RESET                      0x0

/* Fields for register IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE */

/* Field IMGINHSIZE definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINHSIZE_POS            0
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINHSIZE_WIDTH          12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINHSIZE_MASK           (0xfff << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINHSIZE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINHSIZE_SET(x)         (((x) & 0xfff ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINHSIZE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINHSIZE_CLEAR          (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINHSIZE_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINHSIZE_RESET          0x0

/* Field IMGINVSIZE definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINVSIZE_POS            12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINVSIZE_WIDTH          12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINVSIZE_MASK           (0xfff << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINVSIZE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINVSIZE_SET(x)         (((x) & 0xfff ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINVSIZE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINVSIZE_CLEAR          (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINVSIZE_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGINSIZE__IMGINVSIZE_RESET          0x0


/* Register IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE*/
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE_OFFSET                    0x120
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE_SIZE                      32
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE_RESET                     0x0

/* Fields for register IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE */

/* Field IMGOUTHSIZE definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTHSIZE_POS          0
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTHSIZE_WIDTH        12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTHSIZE_MASK         (0xfff << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTHSIZE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTHSIZE_SET(x)       (((x) & 0xfff ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTHSIZE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTHSIZE_CLEAR        (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTHSIZE_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTHSIZE_RESET        0x0

/* Field IMGOUTVSIZE definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTVSIZE_POS          12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTVSIZE_WIDTH        12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTVSIZE_MASK         (0xfff << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTVSIZE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTVSIZE_SET(x)       (((x) & 0xfff ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTVSIZE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTVSIZE_CLEAR        (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTVSIZE_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_IMGOUTSIZE__IMGOUTVSIZE_RESET        0x0


/* Register IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART*/
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART_OFFSET                     0x124
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART_SIZE                       32
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART_RESET                      0x0

/* Fields for register IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART */

/* Field CROPHSTART definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPHSTART_POS            0
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPHSTART_WIDTH          12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPHSTART_MASK           (0xfff << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPHSTART_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPHSTART_SET(x)         (((x) & 0xfff ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPHSTART_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPHSTART_CLEAR          (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPHSTART_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPHSTART_RESET          0x0

/* Field CROPVSTART definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPVSTART_POS            12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPVSTART_WIDTH          12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPVSTART_MASK           (0xfff << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPVSTART_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPVSTART_SET(x)         (((x) & 0xfff ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPVSTART_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPVSTART_CLEAR          (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPVSTART_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPSTART__CROPVSTART_RESET          0x0


/* Register IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND*/
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND_OFFSET                       0x128
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND_SIZE                         32
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND_RESET                        0x0

/* Fields for register IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND */

/* Field CROPHEND definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPHEND_POS                0
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPHEND_WIDTH              12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPHEND_MASK               (0xfff << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPHEND_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPHEND_SET(x)             (((x) & 0xfff ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPHEND_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPHEND_CLEAR              (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPHEND_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPHEND_RESET              0x0

/* Field CROPVEND definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPVEND_POS                12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPVEND_WIDTH              12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPVEND_MASK               (0xfff << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPVEND_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPVEND_SET(x)             (((x) & 0xfff ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPVEND_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPVEND_CLEAR              (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPVEND_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CROPEND__CROPVEND_RESET              0x0


/* Register IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL*/
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL_OFFSET                          0x12C
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL_SIZE                            32
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL_RESET                           0x0

/* Fields for register IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL */

/* Field IMGTYPE definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGTYPE_POS                    0
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGTYPE_WIDTH                  1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGTYPE_MASK                   (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGTYPE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGTYPE_SET(x)                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGTYPE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGTYPE_CLEAR                  (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGTYPE_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGTYPE_RESET                  0x0

/* Field IMGRESOPR definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGRESOPR_POS                  1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGRESOPR_WIDTH                1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGRESOPR_MASK                 (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGRESOPR_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGRESOPR_SET(x)               (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGRESOPR_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGRESOPR_CLEAR                (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGRESOPR_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__IMGRESOPR_RESET                0x0

/* Field RATIO definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__RATIO_POS                      2
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__RATIO_WIDTH                    3
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__RATIO_MASK                     (0x7 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__RATIO_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__RATIO_SET(x)                   (((x) & 0x7 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__RATIO_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__RATIO_CLEAR                    (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__RATIO_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__RATIO_RESET                    0x0

/* Field FIFOFLUSH definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__FIFOFLUSH_POS                  5
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__FIFOFLUSH_WIDTH                2
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__FIFOFLUSH_MASK                 (0x3 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__FIFOFLUSH_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__FIFOFLUSH_SET(x)               (((x) & 0x3 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__FIFOFLUSH_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__FIFOFLUSH_CLEAR                (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__FIFOFLUSH_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_IMAGERES_CTRL__FIFOFLUSH_RESET                0x0


/* Register IMGPIPE_IMAGERESWRAP_CTRL*/
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL_OFFSET                                   0x130
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL_SIZE                                     32
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL_RESET                                    0x1c

/* Fields for register IMGPIPE_IMAGERESWRAP_CTRL */

/* Field HOST0_HALT_EN definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST0_HALT_EN_POS                       0
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST0_HALT_EN_WIDTH                     1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST0_HALT_EN_MASK                      (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST0_HALT_EN_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST0_HALT_EN_SET(x)                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST0_HALT_EN_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST0_HALT_EN_CLEAR                     (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST0_HALT_EN_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST0_HALT_EN_RESET                     0x0

/* Field HOST1_HALT_EN definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST1_HALT_EN_POS                       1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST1_HALT_EN_WIDTH                     1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST1_HALT_EN_MASK                      (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST1_HALT_EN_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST1_HALT_EN_SET(x)                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST1_HALT_EN_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST1_HALT_EN_CLEAR                     (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST1_HALT_EN_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__HOST1_HALT_EN_RESET                     0x0

/* Field ENABLE definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ENABLE_POS                              2
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ENABLE_WIDTH                            1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ENABLE_MASK                             (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ENABLE_SET(x)                           (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ENABLE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ENABLE_CLEAR                            (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ENABLE_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ENABLE_RESET                            0x1

/* Field NFRAMES_SKIP definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__NFRAMES_SKIP_POS                        3
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__NFRAMES_SKIP_WIDTH                      8
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__NFRAMES_SKIP_MASK                       (0xff << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__NFRAMES_SKIP_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__NFRAMES_SKIP_SET(x)                     (((x) & 0xff ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__NFRAMES_SKIP_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__NFRAMES_SKIP_CLEAR                      (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__NFRAMES_SKIP_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__NFRAMES_SKIP_RESET                      0x3

/* Field CAPTURE_SW definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__CAPTURE_SW_POS                          11
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__CAPTURE_SW_WIDTH                        1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__CAPTURE_SW_MASK                         (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__CAPTURE_SW_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__CAPTURE_SW_SET(x)                       (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__CAPTURE_SW_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__CAPTURE_SW_CLEAR                        (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__CAPTURE_SW_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__CAPTURE_SW_RESET                        0x0

/* Field ONE_SHOT_CAPTURE_ON definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_ON_POS                 12
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_ON_WIDTH               1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_ON_MASK                (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_ON_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_ON_SET(x)              (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_ON_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_ON_CLEAR               (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_ON_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_ON_RESET               0x0

/* Field ONE_SHOT_CAPTURE definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_POS                    13
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_WIDTH                  1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_MASK                   (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_SET(x)                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_CLEAR                  (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__ONE_SHOT_CAPTURE_RESET                  0x0

/* Field N_EOF definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__N_EOF_POS                               14
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__N_EOF_WIDTH                             8
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__N_EOF_MASK                              (0xff << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__N_EOF_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__N_EOF_SET(x)                            (((x) & 0xff ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__N_EOF_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__N_EOF_CLEAR                             (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__N_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__N_EOF_RESET                             0x0

/* Field INPUT_SEL definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__INPUT_SEL_POS                           22
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__INPUT_SEL_WIDTH                         2
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__INPUT_SEL_MASK                          (0x3 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__INPUT_SEL_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__INPUT_SEL_SET(x)                        (((x) & 0x3 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__INPUT_SEL_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__INPUT_SEL_CLEAR                         (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__INPUT_SEL_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__INPUT_SEL_RESET                         0x0

/* Field WRCLIENT_RDY_EN definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__WRCLIENT_RDY_EN_POS                     24
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__WRCLIENT_RDY_EN_WIDTH                   1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__WRCLIENT_RDY_EN_MASK                    (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__WRCLIENT_RDY_EN_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__WRCLIENT_RDY_EN_SET(x)                  (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__WRCLIENT_RDY_EN_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__WRCLIENT_RDY_EN_CLEAR                   (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__WRCLIENT_RDY_EN_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__WRCLIENT_RDY_EN_RESET                   0x0

/* Field LPS_PIXREQ_EN definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__LPS_PIXREQ_EN_POS                       25
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__LPS_PIXREQ_EN_WIDTH                     1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__LPS_PIXREQ_EN_MASK                      (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__LPS_PIXREQ_EN_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__LPS_PIXREQ_EN_SET(x)                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__LPS_PIXREQ_EN_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__LPS_PIXREQ_EN_CLEAR                     (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__LPS_PIXREQ_EN_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__LPS_PIXREQ_EN_RESET                     0x0

/* Field OVFLOWCLR0 definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR0_POS                          26
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR0_WIDTH                        1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR0_MASK                         (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR0_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR0_SET(x)                       (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR0_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR0_CLEAR                        (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR0_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR0_RESET                        0x0

/* Field OVFLOWCLR1 definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR1_POS                          27
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR1_WIDTH                        1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR1_MASK                         (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR1_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR1_SET(x)                       (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR1_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR1_CLEAR                        (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR1_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__OVFLOWCLR1_RESET                        0x0

/* Field IPI_SWAP_EN definitions */
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__IPI_SWAP_EN_POS                         28
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__IPI_SWAP_EN_WIDTH                       1
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__IPI_SWAP_EN_MASK                        (0x1 << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__IPI_SWAP_EN_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__IPI_SWAP_EN_SET(x)                      (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__IPI_SWAP_EN_POS)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__IPI_SWAP_EN_CLEAR                       (~IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__IPI_SWAP_EN_MASK)
#define IMG_PIPE_IMGPIPE_IMAGERESWRAP_CTRL__IPI_SWAP_EN_RESET                       0x0


/* Register IMGPIPE_VIDEO_MUTE*/
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE_OFFSET                                          0x134
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE_SIZE                                            32
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE_RESET                                           0x0

/* Fields for register IMGPIPE_VIDEO_MUTE */

/* Field DEB_DELAY definitions */
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__DEB_DELAY_POS                                  0
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__DEB_DELAY_WIDTH                                8
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__DEB_DELAY_MASK                                 (0xff << IMG_PIPE_IMGPIPE_VIDEO_MUTE__DEB_DELAY_POS)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__DEB_DELAY_SET(x)                               (((x) & 0xff ) << IMG_PIPE_IMGPIPE_VIDEO_MUTE__DEB_DELAY_POS)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__DEB_DELAY_CLEAR                                (~IMG_PIPE_IMGPIPE_VIDEO_MUTE__DEB_DELAY_MASK)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__DEB_DELAY_RESET                                0x0

/* Field EFF_DELAY definitions */
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__EFF_DELAY_POS                                  8
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__EFF_DELAY_WIDTH                                8
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__EFF_DELAY_MASK                                 (0xff << IMG_PIPE_IMGPIPE_VIDEO_MUTE__EFF_DELAY_POS)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__EFF_DELAY_SET(x)                               (((x) & 0xff ) << IMG_PIPE_IMGPIPE_VIDEO_MUTE__EFF_DELAY_POS)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__EFF_DELAY_CLEAR                                (~IMG_PIPE_IMGPIPE_VIDEO_MUTE__EFF_DELAY_MASK)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__EFF_DELAY_RESET                                0x0

/* Field SW_MUTE_H0 definitions */
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H0_POS                                 16
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H0_WIDTH                               1
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H0_MASK                                (0x1 << IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H0_POS)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H0_SET(x)                              (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H0_POS)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H0_CLEAR                               (~IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H0_MASK)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H0_RESET                               0x0

/* Field SW_MUTE_H1 definitions */
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H1_POS                                 17
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H1_WIDTH                               1
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H1_MASK                                (0x1 << IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H1_POS)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H1_SET(x)                              (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H1_POS)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H1_CLEAR                               (~IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H1_MASK)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H1_RESET                               0x0

/* Field SW_MUTE_H2 definitions */
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H2_POS                                 18
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H2_WIDTH                               1
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H2_MASK                                (0x1 << IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H2_POS)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H2_SET(x)                              (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H2_POS)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H2_CLEAR                               (~IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H2_MASK)
#define IMG_PIPE_IMGPIPE_VIDEO_MUTE__SW_MUTE_H2_RESET                               0x0


/* Register IMGPIPE_IRQEN*/
#define IMG_PIPE_IMGPIPE_IRQEN_OFFSET                                               0x138
#define IMG_PIPE_IMGPIPE_IRQEN_SIZE                                                 32
#define IMG_PIPE_IMGPIPE_IRQEN_RESET                                                0x0

/* Fields for register IMGPIPE_IRQEN */

/* Field H2DV0_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__H2DV0_EOF_POS                                       0
#define IMG_PIPE_IMGPIPE_IRQEN__H2DV0_EOF_WIDTH                                     1
#define IMG_PIPE_IMGPIPE_IRQEN__H2DV0_EOF_MASK                                      (0x1 << IMG_PIPE_IMGPIPE_IRQEN__H2DV0_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DV0_EOF_SET(x)                                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__H2DV0_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DV0_EOF_CLEAR                                     (~IMG_PIPE_IMGPIPE_IRQEN__H2DV0_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DV0_EOF_RESET                                     0x0

/* Field H2DV1_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__H2DV1_EOF_POS                                       1
#define IMG_PIPE_IMGPIPE_IRQEN__H2DV1_EOF_WIDTH                                     1
#define IMG_PIPE_IMGPIPE_IRQEN__H2DV1_EOF_MASK                                      (0x1 << IMG_PIPE_IMGPIPE_IRQEN__H2DV1_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DV1_EOF_SET(x)                                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__H2DV1_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DV1_EOF_CLEAR                                     (~IMG_PIPE_IMGPIPE_IRQEN__H2DV1_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DV1_EOF_RESET                                     0x0

/* Field H2DH0_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_POS                                       2
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_WIDTH                                     1
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_MASK                                      (0x1 << IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_SET(x)                                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_CLEAR                                     (~IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_RESET                                     0x0

/* Field H2DH1_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_POS                                       3
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_WIDTH                                     1
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_MASK                                      (0x1 << IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_SET(x)                                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_CLEAR                                     (~IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_RESET                                     0x0

/* Field IMGRES_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_POS                                      4
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_CLEAR                                    (~IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_RESET                                    0x0

/* Field IMGRES_LPS_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_LPS_EOF_POS                                  5
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_LPS_EOF_WIDTH                                1
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_LPS_EOF_MASK                                 (0x1 << IMG_PIPE_IMGPIPE_IRQEN__IMGRES_LPS_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_LPS_EOF_SET(x)                               (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__IMGRES_LPS_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_LPS_EOF_CLEAR                                (~IMG_PIPE_IMGPIPE_IRQEN__IMGRES_LPS_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_LPS_EOF_RESET                                0x0

/* Field H2DH0_EOF_BCMQ definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_BCMQ_POS                                  6
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_BCMQ_WIDTH                                1
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_BCMQ_MASK                                 (0x1 << IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_BCMQ_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_BCMQ_SET(x)                               (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_BCMQ_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_BCMQ_CLEAR                                (~IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_BCMQ_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_BCMQ_RESET                                0x0

/* Field H2DH1_EOF_BCMQ definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_BCMQ_POS                                  7
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_BCMQ_WIDTH                                1
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_BCMQ_MASK                                 (0x1 << IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_BCMQ_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_BCMQ_SET(x)                               (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_BCMQ_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_BCMQ_CLEAR                                (~IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_BCMQ_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_BCMQ_RESET                                0x0

/* Field IMGRES_EOF_BCMQ definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_BCMQ_POS                                 8
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_BCMQ_WIDTH                               1
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_BCMQ_MASK                                (0x1 << IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_BCMQ_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_BCMQ_SET(x)                              (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_BCMQ_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_BCMQ_CLEAR                               (~IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_BCMQ_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__IMGRES_EOF_BCMQ_RESET                               0x0

/* Field DH2DV_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__DH2DV_EOF_POS                                       9
#define IMG_PIPE_IMGPIPE_IRQEN__DH2DV_EOF_WIDTH                                     1
#define IMG_PIPE_IMGPIPE_IRQEN__DH2DV_EOF_MASK                                      (0x1 << IMG_PIPE_IMGPIPE_IRQEN__DH2DV_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__DH2DV_EOF_SET(x)                                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__DH2DV_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__DH2DV_EOF_CLEAR                                     (~IMG_PIPE_IMGPIPE_IRQEN__DH2DV_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__DH2DV_EOF_RESET                                     0x0

/* Field MUTE_RISE definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__MUTE_RISE_POS                                       10
#define IMG_PIPE_IMGPIPE_IRQEN__MUTE_RISE_WIDTH                                     1
#define IMG_PIPE_IMGPIPE_IRQEN__MUTE_RISE_MASK                                      (0x1 << IMG_PIPE_IMGPIPE_IRQEN__MUTE_RISE_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__MUTE_RISE_SET(x)                                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__MUTE_RISE_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__MUTE_RISE_CLEAR                                     (~IMG_PIPE_IMGPIPE_IRQEN__MUTE_RISE_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__MUTE_RISE_RESET                                     0x0

/* Field MUTE_FALL definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__MUTE_FALL_POS                                       11
#define IMG_PIPE_IMGPIPE_IRQEN__MUTE_FALL_WIDTH                                     1
#define IMG_PIPE_IMGPIPE_IRQEN__MUTE_FALL_MASK                                      (0x1 << IMG_PIPE_IMGPIPE_IRQEN__MUTE_FALL_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__MUTE_FALL_SET(x)                                    (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__MUTE_FALL_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__MUTE_FALL_CLEAR                                     (~IMG_PIPE_IMGPIPE_IRQEN__MUTE_FALL_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__MUTE_FALL_RESET                                     0x0

/* Field HC0IPI_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__HC0IPI_EOF_POS                                      12
#define IMG_PIPE_IMGPIPE_IRQEN__HC0IPI_EOF_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_IRQEN__HC0IPI_EOF_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_IRQEN__HC0IPI_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__HC0IPI_EOF_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__HC0IPI_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__HC0IPI_EOF_CLEAR                                    (~IMG_PIPE_IMGPIPE_IRQEN__HC0IPI_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__HC0IPI_EOF_RESET                                    0x0

/* Field HC1IPI_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__HC1IPI_EOF_POS                                      13
#define IMG_PIPE_IMGPIPE_IRQEN__HC1IPI_EOF_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_IRQEN__HC1IPI_EOF_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_IRQEN__HC1IPI_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__HC1IPI_EOF_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__HC1IPI_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__HC1IPI_EOF_CLEAR                                    (~IMG_PIPE_IMGPIPE_IRQEN__HC1IPI_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__HC1IPI_EOF_RESET                                    0x0

/* Field H2DH0_EOF_N1 definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_N1_POS                                    14
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_N1_WIDTH                                  1
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_N1_MASK                                   (0x1 << IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_N1_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_N1_SET(x)                                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_N1_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_N1_CLEAR                                  (~IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_N1_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH0_EOF_N1_RESET                                  0x0

/* Field H2DH1_EOF_N1 definitions */
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_N1_POS                                    15
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_N1_WIDTH                                  1
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_N1_MASK                                   (0x1 << IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_N1_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_N1_SET(x)                                 (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_N1_POS)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_N1_CLEAR                                  (~IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_N1_MASK)
#define IMG_PIPE_IMGPIPE_IRQEN__H2DH1_EOF_N1_RESET                                  0x0


/* Register IMGPIPE_IRQSTS*/
#define IMG_PIPE_IMGPIPE_IRQSTS_OFFSET                                              0x13C
#define IMG_PIPE_IMGPIPE_IRQSTS_SIZE                                                32
#define IMG_PIPE_IMGPIPE_IRQSTS_RESET                                               0x0

/* Fields for register IMGPIPE_IRQSTS */

/* Field H2DV0_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DV0_EOF_POS                                      0
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DV0_EOF_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DV0_EOF_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__H2DV0_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DV0_EOF_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__H2DV0_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DV0_EOF_CLEAR                                    (~IMG_PIPE_IMGPIPE_IRQSTS__H2DV0_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DV0_EOF_RESET                                    0x0

/* Field H2DV1_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DV1_EOF_POS                                      1
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DV1_EOF_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DV1_EOF_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__H2DV1_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DV1_EOF_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__H2DV1_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DV1_EOF_CLEAR                                    (~IMG_PIPE_IMGPIPE_IRQSTS__H2DV1_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DV1_EOF_RESET                                    0x0

/* Field H2DH0_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_POS                                      2
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_CLEAR                                    (~IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_RESET                                    0x0

/* Field H2DH1_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_POS                                      3
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_CLEAR                                    (~IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_RESET                                    0x0

/* Field IMGRES_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_EOF_POS                                     4
#define IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_EOF_WIDTH                                   1
#define IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_EOF_MASK                                    (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_EOF_SET(x)                                  (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_EOF_CLEAR                                   (~IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_EOF_RESET                                   0x0

/* Field IMGRES_LPS_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_LPS_EOF_POS                                 5
#define IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_LPS_EOF_WIDTH                               1
#define IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_LPS_EOF_MASK                                (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_LPS_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_LPS_EOF_SET(x)                              (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_LPS_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_LPS_EOF_CLEAR                               (~IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_LPS_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__IMGRES_LPS_EOF_RESET                               0x0

/* Field DH2DV_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__DH2DV_EOF_POS                                      6
#define IMG_PIPE_IMGPIPE_IRQSTS__DH2DV_EOF_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_IRQSTS__DH2DV_EOF_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__DH2DV_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__DH2DV_EOF_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__DH2DV_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__DH2DV_EOF_CLEAR                                    (~IMG_PIPE_IMGPIPE_IRQSTS__DH2DV_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__DH2DV_EOF_RESET                                    0x0

/* Field MUTE_RISE definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__MUTE_RISE_POS                                      7
#define IMG_PIPE_IMGPIPE_IRQSTS__MUTE_RISE_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_IRQSTS__MUTE_RISE_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__MUTE_RISE_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__MUTE_RISE_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__MUTE_RISE_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__MUTE_RISE_CLEAR                                    (~IMG_PIPE_IMGPIPE_IRQSTS__MUTE_RISE_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__MUTE_RISE_RESET                                    0x0

/* Field MUTE_FALL definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__MUTE_FALL_POS                                      8
#define IMG_PIPE_IMGPIPE_IRQSTS__MUTE_FALL_WIDTH                                    1
#define IMG_PIPE_IMGPIPE_IRQSTS__MUTE_FALL_MASK                                     (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__MUTE_FALL_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__MUTE_FALL_SET(x)                                   (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__MUTE_FALL_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__MUTE_FALL_CLEAR                                    (~IMG_PIPE_IMGPIPE_IRQSTS__MUTE_FALL_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__MUTE_FALL_RESET                                    0x0

/* Field HC0IPI_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__HC0IPI_EOF_POS                                     9
#define IMG_PIPE_IMGPIPE_IRQSTS__HC0IPI_EOF_WIDTH                                   1
#define IMG_PIPE_IMGPIPE_IRQSTS__HC0IPI_EOF_MASK                                    (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__HC0IPI_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__HC0IPI_EOF_SET(x)                                  (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__HC0IPI_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__HC0IPI_EOF_CLEAR                                   (~IMG_PIPE_IMGPIPE_IRQSTS__HC0IPI_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__HC0IPI_EOF_RESET                                   0x0

/* Field HC1IPI_EOF definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__HC1IPI_EOF_POS                                     10
#define IMG_PIPE_IMGPIPE_IRQSTS__HC1IPI_EOF_WIDTH                                   1
#define IMG_PIPE_IMGPIPE_IRQSTS__HC1IPI_EOF_MASK                                    (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__HC1IPI_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__HC1IPI_EOF_SET(x)                                  (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__HC1IPI_EOF_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__HC1IPI_EOF_CLEAR                                   (~IMG_PIPE_IMGPIPE_IRQSTS__HC1IPI_EOF_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__HC1IPI_EOF_RESET                                   0x0

/* Field H2DH0_EOF_N1 definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_N1_POS                                   11
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_N1_WIDTH                                 1
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_N1_MASK                                  (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_N1_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_N1_SET(x)                                (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_N1_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_N1_CLEAR                                 (~IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_N1_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH0_EOF_N1_RESET                                 0x0

/* Field H2DH1_EOF_N1 definitions */
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_N1_POS                                   12
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_N1_WIDTH                                 1
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_N1_MASK                                  (0x1 << IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_N1_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_N1_SET(x)                                (((x) & 0x1 ) << IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_N1_POS)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_N1_CLEAR                                 (~IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_N1_MASK)
#define IMG_PIPE_IMGPIPE_IRQSTS__H2DH1_EOF_N1_RESET                                 0x0


#ifdef __cplusplus
}
#endif

#endif // _IMG_PIPE_REGISTERS_H_
