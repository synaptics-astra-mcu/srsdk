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

#ifndef _I2S_REGISTERS_H_
#define _I2S_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define I2S_S_BASE_ADDRESS                                                          MEMMAP_I2S_BASE_ADDRESS
#define I2S_S_END_ADDRESS                                                           MEMMAP_I2S_END_ADDRESS

#define I2S_NS_BASE_ADDRESS                                                         MEMMAP_I2S_NS_BASE_ADDRESS
#define I2S_NS_END_ADDRESS                                                          MEMMAP_I2S_NS_END_ADDRESS

#define I2S_BASE_ADDRESS                                                            I2S_S_BASE_ADDRESS
#define I2S_END_ADDRESS                                                             I2S_S_END_ADDRESS

typedef struct
{
    __IO uint32_t I2S_REG_I2S_PCM_REG1;            /* 0x00 */
    __IO uint32_t I2S_REG_I2S_PCM_REG2;            /* 0x04 */
    __IO uint32_t I2S_REG_I2S_PCM_REG3;            /* 0x08 */
    __IO uint32_t I2S_REG_I2S_PCM_REG4;            /* 0x0C */
    __IO uint32_t I2S_REG_I2S_PCM_REG5;            /* 0x10 */
    __IO uint32_t I2S_REG_I2S_PCM_REG6;            /* 0x14 */
    __IO uint32_t RSVD_1;                          /* 0x18 reserved */
    __IO uint32_t I2S_REG_I2S_PCM_REG8;            /* 0x1C */
    __IO uint32_t I2S_REG_I2S_PCM_REG9;            /* 0x20 */
    __IO uint32_t I2S_REG_I2S_PCM_REG10;           /* 0x24 */
    __IO uint32_t RSVD_2;                          /* 0x28 reserved */
    __IO uint32_t I2S_REG_I2S_PCM_REG12;           /* 0x2C */
    __IO uint32_t I2S_REG_I2S_PCM_REG13;           /* 0x30 */
    __IO uint32_t I2S_REG_I2S_PCM_REG14;           /* 0x34 */
    __IO uint32_t I2S_REG_I2S_PCM_REG15;           /* 0x38 */
    __IO uint32_t I2S_REG_I2S_PCM_REG16;           /* 0x3C */
    __IO uint32_t I2S_REG_I2S_PCM_REG17;           /* 0x40 */
    __IO uint32_t I2S_REG_I2S_IRQ_EN;              /* 0x44 */
    __I  uint32_t I2S_REG_I2S_IRQ_STATE;           /* 0x48 */
    __I  uint32_t I2S_REG_I2S_IRQ_STATE_RAW;       /* 0x4C */
    __IO uint32_t I2S_REG_AUDIO_DATA_SOURCE;       /* 0x50 */
    
    __IO uint32_t RSVD_3[47];                      /* 0x54–0xFC reserved */

    __IO uint32_t I2S_REG_I2S_PCM_REG19;           /* 0x100 */
    __IO uint32_t RSVD_4[63];                      /* 0x104–0x1FC reserved */

    __IO uint32_t I2S_REG_I2S_PCM_REG20;           /* 0x200 */
    __IO uint32_t RSVD_5[63];                      /* 0x204–0x2FC reserved */

    __IO uint32_t I2S_REG_I2S_PCM_REG21;           /* 0x300 */
    __IO uint32_t RSVD_6[63];                      /* 0x304–0x3FC reserved */

    __IO uint32_t I2S_REG_I2S_PCM_REG22;           /* 0x400 */
    __IO uint32_t RSVD_7[63];                      /* 0x404–0x4FC reserved */

    __IO uint32_t I2S_REG_I2S_PCM_REG23;           /* 0x500 */
    __IO uint32_t RSVD_8[63];                      /* 0x504–0x5FC reserved */

    __IO uint32_t I2S_REG_I2S_PCM_REG24;           /* 0x600 */
    __IO uint32_t RSVD_9[63];                      /* 0x604–0x6FC reserved */

    __IO uint32_t I2S_REG_I2S_PCM_REG25;           /* 0x700 */
    __IO uint32_t RSVD_10[63];                     /* 0x704–0x7FC reserved */

    __IO uint32_t I2S_REG_I2S_PCM_REG26;           /* 0x800 */
    __IO uint32_t RSVD_11[63];                     /* 0x804–0x8FC reserved */

    __IO uint32_t I2S_REG_I2S_PCM_REG27;           /* 0x900 */
    __IO uint32_t RSVD_12[63];                     /* 0x904–0x9FC reserved */

    __IO uint32_t I2S_REG_I2S_PCM_REG28;           /* 0xA00 */
} I2S_REG_Type;

/* Register I2S_REG_I2S_PCM_REG1*/
#define I2S_I2S_REG_I2S_PCM_REG1_OFFSET                                             0x0
#define I2S_I2S_REG_I2S_PCM_REG1_SIZE                                               32
#define I2S_I2S_REG_I2S_PCM_REG1_RESET                                              0x0

/* Fields for register I2S_REG_I2S_PCM_REG1 */

/* Field RX_CLK_FRAMES definitions */
#define I2S_I2S_REG_I2S_PCM_REG1__RX_CLK_FRAMES_POS                                 0
#define I2S_I2S_REG_I2S_PCM_REG1__RX_CLK_FRAMES_WIDTH                               8
#define I2S_I2S_REG_I2S_PCM_REG1__RX_CLK_FRAMES_MASK                                (0xff << I2S_I2S_REG_I2S_PCM_REG1__RX_CLK_FRAMES_POS)
#define I2S_I2S_REG_I2S_PCM_REG1__RX_CLK_FRAMES_SET(x)                              (((x) & 0xff ) << I2S_I2S_REG_I2S_PCM_REG1__RX_CLK_FRAMES_POS)
#define I2S_I2S_REG_I2S_PCM_REG1__RX_CLK_FRAMES_CLEAR                               (~I2S_I2S_REG_I2S_PCM_REG1__RX_CLK_FRAMES_MASK)
#define I2S_I2S_REG_I2S_PCM_REG1__RX_CLK_FRAMES_RESET                               0x0

/* Field RX_SYNC_LNG definitions */
#define I2S_I2S_REG_I2S_PCM_REG1__RX_SYNC_LNG_POS                                   8
#define I2S_I2S_REG_I2S_PCM_REG1__RX_SYNC_LNG_WIDTH                                 8
#define I2S_I2S_REG_I2S_PCM_REG1__RX_SYNC_LNG_MASK                                  (0xff << I2S_I2S_REG_I2S_PCM_REG1__RX_SYNC_LNG_POS)
#define I2S_I2S_REG_I2S_PCM_REG1__RX_SYNC_LNG_SET(x)                                (((x) & 0xff ) << I2S_I2S_REG_I2S_PCM_REG1__RX_SYNC_LNG_POS)
#define I2S_I2S_REG_I2S_PCM_REG1__RX_SYNC_LNG_CLEAR                                 (~I2S_I2S_REG_I2S_PCM_REG1__RX_SYNC_LNG_MASK)
#define I2S_I2S_REG_I2S_PCM_REG1__RX_SYNC_LNG_RESET                                 0x0

/* Field RX_LRCK_LOW_FIRST definitions */
#define I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_LOW_FIRST_POS                             16
#define I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_LOW_FIRST_WIDTH                           1
#define I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_LOW_FIRST_MASK                            (0x1 << I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_LOW_FIRST_POS)
#define I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_LOW_FIRST_SET(x)                          (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_LOW_FIRST_POS)
#define I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_LOW_FIRST_CLEAR                           (~I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_LOW_FIRST_MASK)
#define I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_LOW_FIRST_RESET                           0x0

/* Field RX_LRCK_EN definitions */
#define I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_EN_POS                                    17
#define I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_EN_WIDTH                                  1
#define I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_EN_MASK                                   (0x1 << I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_EN_SET(x)                                 (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_EN_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_EN_MASK)
#define I2S_I2S_REG_I2S_PCM_REG1__RX_LRCK_EN_RESET                                  0x0


/* Register I2S_REG_I2S_PCM_REG2*/
#define I2S_I2S_REG_I2S_PCM_REG2_OFFSET                                             0x4
#define I2S_I2S_REG_I2S_PCM_REG2_SIZE                                               32
#define I2S_I2S_REG_I2S_PCM_REG2_RESET                                              0x0

/* Fields for register I2S_REG_I2S_PCM_REG2 */

/* Field TX_CLK_FRAMES definitions */
#define I2S_I2S_REG_I2S_PCM_REG2__TX_CLK_FRAMES_POS                                 0
#define I2S_I2S_REG_I2S_PCM_REG2__TX_CLK_FRAMES_WIDTH                               8
#define I2S_I2S_REG_I2S_PCM_REG2__TX_CLK_FRAMES_MASK                                (0xff << I2S_I2S_REG_I2S_PCM_REG2__TX_CLK_FRAMES_POS)
#define I2S_I2S_REG_I2S_PCM_REG2__TX_CLK_FRAMES_SET(x)                              (((x) & 0xff ) << I2S_I2S_REG_I2S_PCM_REG2__TX_CLK_FRAMES_POS)
#define I2S_I2S_REG_I2S_PCM_REG2__TX_CLK_FRAMES_CLEAR                               (~I2S_I2S_REG_I2S_PCM_REG2__TX_CLK_FRAMES_MASK)
#define I2S_I2S_REG_I2S_PCM_REG2__TX_CLK_FRAMES_RESET                               0x0

/* Field TX_SYNC_LNG definitions */
#define I2S_I2S_REG_I2S_PCM_REG2__TX_SYNC_LNG_POS                                   8
#define I2S_I2S_REG_I2S_PCM_REG2__TX_SYNC_LNG_WIDTH                                 8
#define I2S_I2S_REG_I2S_PCM_REG2__TX_SYNC_LNG_MASK                                  (0xff << I2S_I2S_REG_I2S_PCM_REG2__TX_SYNC_LNG_POS)
#define I2S_I2S_REG_I2S_PCM_REG2__TX_SYNC_LNG_SET(x)                                (((x) & 0xff ) << I2S_I2S_REG_I2S_PCM_REG2__TX_SYNC_LNG_POS)
#define I2S_I2S_REG_I2S_PCM_REG2__TX_SYNC_LNG_CLEAR                                 (~I2S_I2S_REG_I2S_PCM_REG2__TX_SYNC_LNG_MASK)
#define I2S_I2S_REG_I2S_PCM_REG2__TX_SYNC_LNG_RESET                                 0x0

/* Field TX_LRCK_LOW_FIRST definitions */
#define I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_LOW_FIRST_POS                             16
#define I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_LOW_FIRST_WIDTH                           1
#define I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_LOW_FIRST_MASK                            (0x1 << I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_LOW_FIRST_POS)
#define I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_LOW_FIRST_SET(x)                          (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_LOW_FIRST_POS)
#define I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_LOW_FIRST_CLEAR                           (~I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_LOW_FIRST_MASK)
#define I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_LOW_FIRST_RESET                           0x0

/* Field TX_LRCK_EN definitions */
#define I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_EN_POS                                    17
#define I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_EN_WIDTH                                  1
#define I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_EN_MASK                                   (0x1 << I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_EN_SET(x)                                 (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_EN_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_EN_MASK)
#define I2S_I2S_REG_I2S_PCM_REG2__TX_LRCK_EN_RESET                                  0x0


/* Register I2S_REG_I2S_PCM_REG3*/
#define I2S_I2S_REG_I2S_PCM_REG3_OFFSET                                             0x8
#define I2S_I2S_REG_I2S_PCM_REG3_SIZE                                               32
#define I2S_I2S_REG_I2S_PCM_REG3_RESET                                              0x0

/* Fields for register I2S_REG_I2S_PCM_REG3 */

/* Field CLK_SHARE_EN definitions */
#define I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_EN_POS                                  0
#define I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_EN_WIDTH                                1
#define I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_EN_MASK                                 (0x1 << I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_EN_SET(x)                               (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_EN_CLEAR                                (~I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_EN_MASK)
#define I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_EN_RESET                                0x0

/* Field CLK_SHARE_WITH_RX definitions */
#define I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_WITH_RX_POS                             1
#define I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_WITH_RX_WIDTH                           1
#define I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_WITH_RX_MASK                            (0x1 << I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_WITH_RX_POS)
#define I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_WITH_RX_SET(x)                          (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_WITH_RX_POS)
#define I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_WITH_RX_CLEAR                           (~I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_WITH_RX_MASK)
#define I2S_I2S_REG_I2S_PCM_REG3__CLK_SHARE_WITH_RX_RESET                           0x0

/* Field LRCK_SHARE_EN definitions */
#define I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_EN_POS                                 2
#define I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_EN_WIDTH                               1
#define I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_EN_MASK                                (0x1 << I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_EN_SET(x)                              (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_EN_CLEAR                               (~I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_EN_MASK)
#define I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_EN_RESET                               0x0

/* Field LRCK_SHARE_WITH_RX definitions */
#define I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_WITH_RX_POS                            3
#define I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_WITH_RX_WIDTH                          1
#define I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_WITH_RX_MASK                           (0x1 << I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_WITH_RX_POS)
#define I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_WITH_RX_SET(x)                         (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_WITH_RX_POS)
#define I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_WITH_RX_CLEAR                          (~I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_WITH_RX_MASK)
#define I2S_I2S_REG_I2S_PCM_REG3__LRCK_SHARE_WITH_RX_RESET                          0x0


/* Register I2S_REG_I2S_PCM_REG4*/
#define I2S_I2S_REG_I2S_PCM_REG4_OFFSET                                             0xC
#define I2S_I2S_REG_I2S_PCM_REG4_SIZE                                               32
#define I2S_I2S_REG_I2S_PCM_REG4_RESET                                              0x0

/* Fields for register I2S_REG_I2S_PCM_REG4 */

/* Field RX_MODE definitions */
#define I2S_I2S_REG_I2S_PCM_REG4__RX_MODE_POS                                       0
#define I2S_I2S_REG_I2S_PCM_REG4__RX_MODE_WIDTH                                     1
#define I2S_I2S_REG_I2S_PCM_REG4__RX_MODE_MASK                                      (0x1 << I2S_I2S_REG_I2S_PCM_REG4__RX_MODE_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_MODE_SET(x)                                    (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG4__RX_MODE_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_MODE_CLEAR                                     (~I2S_I2S_REG_I2S_PCM_REG4__RX_MODE_MASK)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_MODE_RESET                                     0x0

/* Field RX_MASTER definitions */
#define I2S_I2S_REG_I2S_PCM_REG4__RX_MASTER_POS                                     1
#define I2S_I2S_REG_I2S_PCM_REG4__RX_MASTER_WIDTH                                   1
#define I2S_I2S_REG_I2S_PCM_REG4__RX_MASTER_MASK                                    (0x1 << I2S_I2S_REG_I2S_PCM_REG4__RX_MASTER_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_MASTER_SET(x)                                  (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG4__RX_MASTER_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_MASTER_CLEAR                                   (~I2S_I2S_REG_I2S_PCM_REG4__RX_MASTER_MASK)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_MASTER_RESET                                   0x0

/* Field RX_DSTART_DLY definitions */
#define I2S_I2S_REG_I2S_PCM_REG4__RX_DSTART_DLY_POS                                 2
#define I2S_I2S_REG_I2S_PCM_REG4__RX_DSTART_DLY_WIDTH                               1
#define I2S_I2S_REG_I2S_PCM_REG4__RX_DSTART_DLY_MASK                                (0x1 << I2S_I2S_REG_I2S_PCM_REG4__RX_DSTART_DLY_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_DSTART_DLY_SET(x)                              (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG4__RX_DSTART_DLY_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_DSTART_DLY_CLEAR                               (~I2S_I2S_REG_I2S_PCM_REG4__RX_DSTART_DLY_MASK)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_DSTART_DLY_RESET                               0x0

/* Field RX_DSHIFT_SEL definitions */
#define I2S_I2S_REG_I2S_PCM_REG4__RX_DSHIFT_SEL_POS                                 3
#define I2S_I2S_REG_I2S_PCM_REG4__RX_DSHIFT_SEL_WIDTH                               1
#define I2S_I2S_REG_I2S_PCM_REG4__RX_DSHIFT_SEL_MASK                                (0x1 << I2S_I2S_REG_I2S_PCM_REG4__RX_DSHIFT_SEL_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_DSHIFT_SEL_SET(x)                              (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG4__RX_DSHIFT_SEL_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_DSHIFT_SEL_CLEAR                               (~I2S_I2S_REG_I2S_PCM_REG4__RX_DSHIFT_SEL_MASK)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_DSHIFT_SEL_RESET                               0x0

/* Field RX_ORDER definitions */
#define I2S_I2S_REG_I2S_PCM_REG4__RX_ORDER_POS                                      4
#define I2S_I2S_REG_I2S_PCM_REG4__RX_ORDER_WIDTH                                    1
#define I2S_I2S_REG_I2S_PCM_REG4__RX_ORDER_MASK                                     (0x1 << I2S_I2S_REG_I2S_PCM_REG4__RX_ORDER_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_ORDER_SET(x)                                   (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG4__RX_ORDER_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_ORDER_CLEAR                                    (~I2S_I2S_REG_I2S_PCM_REG4__RX_ORDER_MASK)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_ORDER_RESET                                    0x0

/* Field RESERVED0 definitions */
#define I2S_I2S_REG_I2S_PCM_REG4__RESERVED0_POS                                     5
#define I2S_I2S_REG_I2S_PCM_REG4__RESERVED0_WIDTH                                   1
#define I2S_I2S_REG_I2S_PCM_REG4__RESERVED0_MASK                                    (0x1 << I2S_I2S_REG_I2S_PCM_REG4__RESERVED0_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RESERVED0_SET(x)                                  (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG4__RESERVED0_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RESERVED0_CLEAR                                   (~I2S_I2S_REG_I2S_PCM_REG4__RESERVED0_MASK)
#define I2S_I2S_REG_I2S_PCM_REG4__RESERVED0_RESET                                   0x0

/* Field RX_LRCK_POL definitions */
#define I2S_I2S_REG_I2S_PCM_REG4__RX_LRCK_POL_POS                                   6
#define I2S_I2S_REG_I2S_PCM_REG4__RX_LRCK_POL_WIDTH                                 1
#define I2S_I2S_REG_I2S_PCM_REG4__RX_LRCK_POL_MASK                                  (0x1 << I2S_I2S_REG_I2S_PCM_REG4__RX_LRCK_POL_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_LRCK_POL_SET(x)                                (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG4__RX_LRCK_POL_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_LRCK_POL_CLEAR                                 (~I2S_I2S_REG_I2S_PCM_REG4__RX_LRCK_POL_MASK)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_LRCK_POL_RESET                                 0x0

/* Field RX_SA_WDT definitions */
#define I2S_I2S_REG_I2S_PCM_REG4__RX_SA_WDT_POS                                     7
#define I2S_I2S_REG_I2S_PCM_REG4__RX_SA_WDT_WIDTH                                   5
#define I2S_I2S_REG_I2S_PCM_REG4__RX_SA_WDT_MASK                                    (0x1f << I2S_I2S_REG_I2S_PCM_REG4__RX_SA_WDT_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_SA_WDT_SET(x)                                  (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG4__RX_SA_WDT_POS)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_SA_WDT_CLEAR                                   (~I2S_I2S_REG_I2S_PCM_REG4__RX_SA_WDT_MASK)
#define I2S_I2S_REG_I2S_PCM_REG4__RX_SA_WDT_RESET                                   0x0


/* Register I2S_REG_I2S_PCM_REG5*/
#define I2S_I2S_REG_I2S_PCM_REG5_OFFSET                                             0x10
#define I2S_I2S_REG_I2S_PCM_REG5_SIZE                                               32
#define I2S_I2S_REG_I2S_PCM_REG5_RESET                                              0x0

/* Fields for register I2S_REG_I2S_PCM_REG5 */

/* Field RX_SD_SEL definitions */
#define I2S_I2S_REG_I2S_PCM_REG5__RX_SD_SEL_POS                                     0
#define I2S_I2S_REG_I2S_PCM_REG5__RX_SD_SEL_WIDTH                                   4
#define I2S_I2S_REG_I2S_PCM_REG5__RX_SD_SEL_MASK                                    (0xf << I2S_I2S_REG_I2S_PCM_REG5__RX_SD_SEL_POS)
#define I2S_I2S_REG_I2S_PCM_REG5__RX_SD_SEL_SET(x)                                  (((x) & 0xf ) << I2S_I2S_REG_I2S_PCM_REG5__RX_SD_SEL_POS)
#define I2S_I2S_REG_I2S_PCM_REG5__RX_SD_SEL_CLEAR                                   (~I2S_I2S_REG_I2S_PCM_REG5__RX_SD_SEL_MASK)
#define I2S_I2S_REG_I2S_PCM_REG5__RX_SD_SEL_RESET                                   0x0


/* Register I2S_REG_I2S_PCM_REG6*/
#define I2S_I2S_REG_I2S_PCM_REG6_OFFSET                                             0x14
#define I2S_I2S_REG_I2S_PCM_REG6_SIZE                                               32
#define I2S_I2S_REG_I2S_PCM_REG6_RESET                                              0x0

/* Fields for register I2S_REG_I2S_PCM_REG6 */

/* Field RX_SLOT definitions */
#define I2S_I2S_REG_I2S_PCM_REG6__RX_SLOT_POS                                       0
#define I2S_I2S_REG_I2S_PCM_REG6__RX_SLOT_WIDTH                                     32
#define I2S_I2S_REG_I2S_PCM_REG6__RX_SLOT_MASK                                      (0xffffffff << I2S_I2S_REG_I2S_PCM_REG6__RX_SLOT_POS)
#define I2S_I2S_REG_I2S_PCM_REG6__RX_SLOT_SET(x)                                    (((x) & 0xffffffff ) << I2S_I2S_REG_I2S_PCM_REG6__RX_SLOT_POS)
#define I2S_I2S_REG_I2S_PCM_REG6__RX_SLOT_CLEAR                                     (~I2S_I2S_REG_I2S_PCM_REG6__RX_SLOT_MASK)
#define I2S_I2S_REG_I2S_PCM_REG6__RX_SLOT_RESET                                     0x0


/* Register I2S_REG_I2S_PCM_REG8*/
#define I2S_I2S_REG_I2S_PCM_REG8_OFFSET                                             0x1C
#define I2S_I2S_REG_I2S_PCM_REG8_SIZE                                               32
#define I2S_I2S_REG_I2S_PCM_REG8_RESET                                              0x0

/* Fields for register I2S_REG_I2S_PCM_REG8 */

/* Field RX_EN definitions */
#define I2S_I2S_REG_I2S_PCM_REG8__RX_EN_POS                                         0
#define I2S_I2S_REG_I2S_PCM_REG8__RX_EN_WIDTH                                       4
#define I2S_I2S_REG_I2S_PCM_REG8__RX_EN_MASK                                        (0xf << I2S_I2S_REG_I2S_PCM_REG8__RX_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG8__RX_EN_SET(x)                                      (((x) & 0xf ) << I2S_I2S_REG_I2S_PCM_REG8__RX_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG8__RX_EN_CLEAR                                       (~I2S_I2S_REG_I2S_PCM_REG8__RX_EN_MASK)
#define I2S_I2S_REG_I2S_PCM_REG8__RX_EN_RESET                                       0x0

/* Field RX_MUTE definitions */
#define I2S_I2S_REG_I2S_PCM_REG8__RX_MUTE_POS                                       4
#define I2S_I2S_REG_I2S_PCM_REG8__RX_MUTE_WIDTH                                     1
#define I2S_I2S_REG_I2S_PCM_REG8__RX_MUTE_MASK                                      (0x1 << I2S_I2S_REG_I2S_PCM_REG8__RX_MUTE_POS)
#define I2S_I2S_REG_I2S_PCM_REG8__RX_MUTE_SET(x)                                    (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG8__RX_MUTE_POS)
#define I2S_I2S_REG_I2S_PCM_REG8__RX_MUTE_CLEAR                                     (~I2S_I2S_REG_I2S_PCM_REG8__RX_MUTE_MASK)
#define I2S_I2S_REG_I2S_PCM_REG8__RX_MUTE_RESET                                     0x0


/* Register I2S_REG_I2S_PCM_REG9*/
#define I2S_I2S_REG_I2S_PCM_REG9_OFFSET                                             0x20
#define I2S_I2S_REG_I2S_PCM_REG9_SIZE                                               32
#define I2S_I2S_REG_I2S_PCM_REG9_RESET                                              0x0

/* Fields for register I2S_REG_I2S_PCM_REG9 */

/* Field TX_MODE definitions */
#define I2S_I2S_REG_I2S_PCM_REG9__TX_MODE_POS                                       0
#define I2S_I2S_REG_I2S_PCM_REG9__TX_MODE_WIDTH                                     1
#define I2S_I2S_REG_I2S_PCM_REG9__TX_MODE_MASK                                      (0x1 << I2S_I2S_REG_I2S_PCM_REG9__TX_MODE_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_MODE_SET(x)                                    (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG9__TX_MODE_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_MODE_CLEAR                                     (~I2S_I2S_REG_I2S_PCM_REG9__TX_MODE_MASK)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_MODE_RESET                                     0x0

/* Field TX_MASTER definitions */
#define I2S_I2S_REG_I2S_PCM_REG9__TX_MASTER_POS                                     1
#define I2S_I2S_REG_I2S_PCM_REG9__TX_MASTER_WIDTH                                   1
#define I2S_I2S_REG_I2S_PCM_REG9__TX_MASTER_MASK                                    (0x1 << I2S_I2S_REG_I2S_PCM_REG9__TX_MASTER_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_MASTER_SET(x)                                  (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG9__TX_MASTER_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_MASTER_CLEAR                                   (~I2S_I2S_REG_I2S_PCM_REG9__TX_MASTER_MASK)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_MASTER_RESET                                   0x0

/* Field TX_DSTART_DLY definitions */
#define I2S_I2S_REG_I2S_PCM_REG9__TX_DSTART_DLY_POS                                 2
#define I2S_I2S_REG_I2S_PCM_REG9__TX_DSTART_DLY_WIDTH                               1
#define I2S_I2S_REG_I2S_PCM_REG9__TX_DSTART_DLY_MASK                                (0x1 << I2S_I2S_REG_I2S_PCM_REG9__TX_DSTART_DLY_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_DSTART_DLY_SET(x)                              (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG9__TX_DSTART_DLY_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_DSTART_DLY_CLEAR                               (~I2S_I2S_REG_I2S_PCM_REG9__TX_DSTART_DLY_MASK)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_DSTART_DLY_RESET                               0x0

/* Field TX_DSHIFT_SEL definitions */
#define I2S_I2S_REG_I2S_PCM_REG9__TX_DSHIFT_SEL_POS                                 3
#define I2S_I2S_REG_I2S_PCM_REG9__TX_DSHIFT_SEL_WIDTH                               1
#define I2S_I2S_REG_I2S_PCM_REG9__TX_DSHIFT_SEL_MASK                                (0x1 << I2S_I2S_REG_I2S_PCM_REG9__TX_DSHIFT_SEL_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_DSHIFT_SEL_SET(x)                              (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG9__TX_DSHIFT_SEL_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_DSHIFT_SEL_CLEAR                               (~I2S_I2S_REG_I2S_PCM_REG9__TX_DSHIFT_SEL_MASK)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_DSHIFT_SEL_RESET                               0x0

/* Field TX_ORDER definitions */
#define I2S_I2S_REG_I2S_PCM_REG9__TX_ORDER_POS                                      4
#define I2S_I2S_REG_I2S_PCM_REG9__TX_ORDER_WIDTH                                    1
#define I2S_I2S_REG_I2S_PCM_REG9__TX_ORDER_MASK                                     (0x1 << I2S_I2S_REG_I2S_PCM_REG9__TX_ORDER_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_ORDER_SET(x)                                   (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG9__TX_ORDER_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_ORDER_CLEAR                                    (~I2S_I2S_REG_I2S_PCM_REG9__TX_ORDER_MASK)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_ORDER_RESET                                    0x0

/* Field RESERVED0 definitions */
#define I2S_I2S_REG_I2S_PCM_REG9__RESERVED0_POS                                     5
#define I2S_I2S_REG_I2S_PCM_REG9__RESERVED0_WIDTH                                   1
#define I2S_I2S_REG_I2S_PCM_REG9__RESERVED0_MASK                                    (0x1 << I2S_I2S_REG_I2S_PCM_REG9__RESERVED0_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__RESERVED0_SET(x)                                  (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG9__RESERVED0_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__RESERVED0_CLEAR                                   (~I2S_I2S_REG_I2S_PCM_REG9__RESERVED0_MASK)
#define I2S_I2S_REG_I2S_PCM_REG9__RESERVED0_RESET                                   0x0

/* Field TX_LRCK_POL definitions */
#define I2S_I2S_REG_I2S_PCM_REG9__TX_LRCK_POL_POS                                   6
#define I2S_I2S_REG_I2S_PCM_REG9__TX_LRCK_POL_WIDTH                                 1
#define I2S_I2S_REG_I2S_PCM_REG9__TX_LRCK_POL_MASK                                  (0x1 << I2S_I2S_REG_I2S_PCM_REG9__TX_LRCK_POL_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_LRCK_POL_SET(x)                                (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG9__TX_LRCK_POL_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_LRCK_POL_CLEAR                                 (~I2S_I2S_REG_I2S_PCM_REG9__TX_LRCK_POL_MASK)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_LRCK_POL_RESET                                 0x0

/* Field TX_OUT_EN definitions */
#define I2S_I2S_REG_I2S_PCM_REG9__TX_OUT_EN_POS                                     7
#define I2S_I2S_REG_I2S_PCM_REG9__TX_OUT_EN_WIDTH                                   1
#define I2S_I2S_REG_I2S_PCM_REG9__TX_OUT_EN_MASK                                    (0x1 << I2S_I2S_REG_I2S_PCM_REG9__TX_OUT_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_OUT_EN_SET(x)                                  (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG9__TX_OUT_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_OUT_EN_CLEAR                                   (~I2S_I2S_REG_I2S_PCM_REG9__TX_OUT_EN_MASK)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_OUT_EN_RESET                                   0x0

/* Field TDM_BI definitions */
#define I2S_I2S_REG_I2S_PCM_REG9__TDM_BI_POS                                        8
#define I2S_I2S_REG_I2S_PCM_REG9__TDM_BI_WIDTH                                      1
#define I2S_I2S_REG_I2S_PCM_REG9__TDM_BI_MASK                                       (0x1 << I2S_I2S_REG_I2S_PCM_REG9__TDM_BI_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TDM_BI_SET(x)                                     (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG9__TDM_BI_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TDM_BI_CLEAR                                      (~I2S_I2S_REG_I2S_PCM_REG9__TDM_BI_MASK)
#define I2S_I2S_REG_I2S_PCM_REG9__TDM_BI_RESET                                      0x0

/* Field TX_SA_WDT definitions */
#define I2S_I2S_REG_I2S_PCM_REG9__TX_SA_WDT_POS                                     9
#define I2S_I2S_REG_I2S_PCM_REG9__TX_SA_WDT_WIDTH                                   5
#define I2S_I2S_REG_I2S_PCM_REG9__TX_SA_WDT_MASK                                    (0x1f << I2S_I2S_REG_I2S_PCM_REG9__TX_SA_WDT_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_SA_WDT_SET(x)                                  (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG9__TX_SA_WDT_POS)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_SA_WDT_CLEAR                                   (~I2S_I2S_REG_I2S_PCM_REG9__TX_SA_WDT_MASK)
#define I2S_I2S_REG_I2S_PCM_REG9__TX_SA_WDT_RESET                                   0x0


/* Register I2S_REG_I2S_PCM_REG10*/
#define I2S_I2S_REG_I2S_PCM_REG10_OFFSET                                            0x24
#define I2S_I2S_REG_I2S_PCM_REG10_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG10_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG10 */

/* Field TX_SLOT definitions */
#define I2S_I2S_REG_I2S_PCM_REG10__TX_SLOT_POS                                      0
#define I2S_I2S_REG_I2S_PCM_REG10__TX_SLOT_WIDTH                                    32
#define I2S_I2S_REG_I2S_PCM_REG10__TX_SLOT_MASK                                     (0xffffffff << I2S_I2S_REG_I2S_PCM_REG10__TX_SLOT_POS)
#define I2S_I2S_REG_I2S_PCM_REG10__TX_SLOT_SET(x)                                   (((x) & 0xffffffff ) << I2S_I2S_REG_I2S_PCM_REG10__TX_SLOT_POS)
#define I2S_I2S_REG_I2S_PCM_REG10__TX_SLOT_CLEAR                                    (~I2S_I2S_REG_I2S_PCM_REG10__TX_SLOT_MASK)
#define I2S_I2S_REG_I2S_PCM_REG10__TX_SLOT_RESET                                    0x0


/* Register I2S_REG_I2S_PCM_REG12*/
#define I2S_I2S_REG_I2S_PCM_REG12_OFFSET                                            0x2C
#define I2S_I2S_REG_I2S_PCM_REG12_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG12_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG12 */

/* Field TX_SD_SEL definitions */
#define I2S_I2S_REG_I2S_PCM_REG12__TX_SD_SEL_POS                                    0
#define I2S_I2S_REG_I2S_PCM_REG12__TX_SD_SEL_WIDTH                                  4
#define I2S_I2S_REG_I2S_PCM_REG12__TX_SD_SEL_MASK                                   (0xf << I2S_I2S_REG_I2S_PCM_REG12__TX_SD_SEL_POS)
#define I2S_I2S_REG_I2S_PCM_REG12__TX_SD_SEL_SET(x)                                 (((x) & 0xf ) << I2S_I2S_REG_I2S_PCM_REG12__TX_SD_SEL_POS)
#define I2S_I2S_REG_I2S_PCM_REG12__TX_SD_SEL_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG12__TX_SD_SEL_MASK)
#define I2S_I2S_REG_I2S_PCM_REG12__TX_SD_SEL_RESET                                  0x0


/* Register I2S_REG_I2S_PCM_REG13*/
#define I2S_I2S_REG_I2S_PCM_REG13_OFFSET                                            0x30
#define I2S_I2S_REG_I2S_PCM_REG13_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG13_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG13 */

/* Field TX_EN definitions */
#define I2S_I2S_REG_I2S_PCM_REG13__TX_EN_POS                                        0
#define I2S_I2S_REG_I2S_PCM_REG13__TX_EN_WIDTH                                      4
#define I2S_I2S_REG_I2S_PCM_REG13__TX_EN_MASK                                       (0xf << I2S_I2S_REG_I2S_PCM_REG13__TX_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG13__TX_EN_SET(x)                                     (((x) & 0xf ) << I2S_I2S_REG_I2S_PCM_REG13__TX_EN_POS)
#define I2S_I2S_REG_I2S_PCM_REG13__TX_EN_CLEAR                                      (~I2S_I2S_REG_I2S_PCM_REG13__TX_EN_MASK)
#define I2S_I2S_REG_I2S_PCM_REG13__TX_EN_RESET                                      0x0

/* Field TX_MUTE definitions */
#define I2S_I2S_REG_I2S_PCM_REG13__TX_MUTE_POS                                      4
#define I2S_I2S_REG_I2S_PCM_REG13__TX_MUTE_WIDTH                                    1
#define I2S_I2S_REG_I2S_PCM_REG13__TX_MUTE_MASK                                     (0x1 << I2S_I2S_REG_I2S_PCM_REG13__TX_MUTE_POS)
#define I2S_I2S_REG_I2S_PCM_REG13__TX_MUTE_SET(x)                                   (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG13__TX_MUTE_POS)
#define I2S_I2S_REG_I2S_PCM_REG13__TX_MUTE_CLEAR                                    (~I2S_I2S_REG_I2S_PCM_REG13__TX_MUTE_MASK)
#define I2S_I2S_REG_I2S_PCM_REG13__TX_MUTE_RESET                                    0x0

/* Field TX_DISORDER definitions */
#define I2S_I2S_REG_I2S_PCM_REG13__TX_DISORDER_POS                                  5
#define I2S_I2S_REG_I2S_PCM_REG13__TX_DISORDER_WIDTH                                1
#define I2S_I2S_REG_I2S_PCM_REG13__TX_DISORDER_MASK                                 (0x1 << I2S_I2S_REG_I2S_PCM_REG13__TX_DISORDER_POS)
#define I2S_I2S_REG_I2S_PCM_REG13__TX_DISORDER_SET(x)                               (((x) & 0x1 ) << I2S_I2S_REG_I2S_PCM_REG13__TX_DISORDER_POS)
#define I2S_I2S_REG_I2S_PCM_REG13__TX_DISORDER_CLEAR                                (~I2S_I2S_REG_I2S_PCM_REG13__TX_DISORDER_MASK)
#define I2S_I2S_REG_I2S_PCM_REG13__TX_DISORDER_RESET                                0x0


/* Register I2S_REG_I2S_PCM_REG14*/
#define I2S_I2S_REG_I2S_PCM_REG14_OFFSET                                            0x34
#define I2S_I2S_REG_I2S_PCM_REG14_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG14_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG14 */

/* Field CHAN0_TXFIFO_ALMOST_EMPTY_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN0_TXFIFO_ALMOST_EMPTY_THLD_POS               0
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN0_TXFIFO_ALMOST_EMPTY_THLD_WIDTH             5
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN0_TXFIFO_ALMOST_EMPTY_THLD_MASK              (0x1f << I2S_I2S_REG_I2S_PCM_REG14__CHAN0_TXFIFO_ALMOST_EMPTY_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN0_TXFIFO_ALMOST_EMPTY_THLD_SET(x)            (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG14__CHAN0_TXFIFO_ALMOST_EMPTY_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN0_TXFIFO_ALMOST_EMPTY_THLD_CLEAR             (~I2S_I2S_REG_I2S_PCM_REG14__CHAN0_TXFIFO_ALMOST_EMPTY_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN0_TXFIFO_ALMOST_EMPTY_THLD_RESET             0x0

/* Field RESERVED0 definitions */
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED0_POS                                    5
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED0_WIDTH                                  3
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED0_MASK                                   (0x7 << I2S_I2S_REG_I2S_PCM_REG14__RESERVED0_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED0_SET(x)                                 (((x) & 0x7 ) << I2S_I2S_REG_I2S_PCM_REG14__RESERVED0_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED0_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG14__RESERVED0_MASK)
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED0_RESET                                  0x0

/* Field CHAN1_TXFIFO_ALMOST_EMPTY_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN1_TXFIFO_ALMOST_EMPTY_THLD_POS               8
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN1_TXFIFO_ALMOST_EMPTY_THLD_WIDTH             5
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN1_TXFIFO_ALMOST_EMPTY_THLD_MASK              (0x1f << I2S_I2S_REG_I2S_PCM_REG14__CHAN1_TXFIFO_ALMOST_EMPTY_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN1_TXFIFO_ALMOST_EMPTY_THLD_SET(x)            (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG14__CHAN1_TXFIFO_ALMOST_EMPTY_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN1_TXFIFO_ALMOST_EMPTY_THLD_CLEAR             (~I2S_I2S_REG_I2S_PCM_REG14__CHAN1_TXFIFO_ALMOST_EMPTY_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN1_TXFIFO_ALMOST_EMPTY_THLD_RESET             0x0

/* Field RESERVED1 definitions */
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED1_POS                                    13
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED1_WIDTH                                  3
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED1_MASK                                   (0x7 << I2S_I2S_REG_I2S_PCM_REG14__RESERVED1_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED1_SET(x)                                 (((x) & 0x7 ) << I2S_I2S_REG_I2S_PCM_REG14__RESERVED1_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED1_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG14__RESERVED1_MASK)
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED1_RESET                                  0x0

/* Field CHAN2_TXFIFO_ALMOST_EMPTY_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN2_TXFIFO_ALMOST_EMPTY_THLD_POS               16
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN2_TXFIFO_ALMOST_EMPTY_THLD_WIDTH             5
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN2_TXFIFO_ALMOST_EMPTY_THLD_MASK              (0x1f << I2S_I2S_REG_I2S_PCM_REG14__CHAN2_TXFIFO_ALMOST_EMPTY_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN2_TXFIFO_ALMOST_EMPTY_THLD_SET(x)            (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG14__CHAN2_TXFIFO_ALMOST_EMPTY_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN2_TXFIFO_ALMOST_EMPTY_THLD_CLEAR             (~I2S_I2S_REG_I2S_PCM_REG14__CHAN2_TXFIFO_ALMOST_EMPTY_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN2_TXFIFO_ALMOST_EMPTY_THLD_RESET             0x0

/* Field RESERVED2 definitions */
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED2_POS                                    21
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED2_WIDTH                                  3
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED2_MASK                                   (0x7 << I2S_I2S_REG_I2S_PCM_REG14__RESERVED2_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED2_SET(x)                                 (((x) & 0x7 ) << I2S_I2S_REG_I2S_PCM_REG14__RESERVED2_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED2_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG14__RESERVED2_MASK)
#define I2S_I2S_REG_I2S_PCM_REG14__RESERVED2_RESET                                  0x0

/* Field CHAN3_TXFIFO_ALMOST_EMPTY_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN3_TXFIFO_ALMOST_EMPTY_THLD_POS               24
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN3_TXFIFO_ALMOST_EMPTY_THLD_WIDTH             5
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN3_TXFIFO_ALMOST_EMPTY_THLD_MASK              (0x1f << I2S_I2S_REG_I2S_PCM_REG14__CHAN3_TXFIFO_ALMOST_EMPTY_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN3_TXFIFO_ALMOST_EMPTY_THLD_SET(x)            (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG14__CHAN3_TXFIFO_ALMOST_EMPTY_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN3_TXFIFO_ALMOST_EMPTY_THLD_CLEAR             (~I2S_I2S_REG_I2S_PCM_REG14__CHAN3_TXFIFO_ALMOST_EMPTY_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG14__CHAN3_TXFIFO_ALMOST_EMPTY_THLD_RESET             0x0


/* Register I2S_REG_I2S_PCM_REG15*/
#define I2S_I2S_REG_I2S_PCM_REG15_OFFSET                                            0x38
#define I2S_I2S_REG_I2S_PCM_REG15_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG15_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG15 */

/* Field CHAN0_TXFIFO_POP_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN0_TXFIFO_POP_THLD_POS                        0
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN0_TXFIFO_POP_THLD_WIDTH                      5
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN0_TXFIFO_POP_THLD_MASK                       (0x1f << I2S_I2S_REG_I2S_PCM_REG15__CHAN0_TXFIFO_POP_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN0_TXFIFO_POP_THLD_SET(x)                     (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG15__CHAN0_TXFIFO_POP_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN0_TXFIFO_POP_THLD_CLEAR                      (~I2S_I2S_REG_I2S_PCM_REG15__CHAN0_TXFIFO_POP_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN0_TXFIFO_POP_THLD_RESET                      0x0

/* Field RESERVED0 definitions */
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED0_POS                                    5
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED0_WIDTH                                  3
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED0_MASK                                   (0x7 << I2S_I2S_REG_I2S_PCM_REG15__RESERVED0_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED0_SET(x)                                 (((x) & 0x7 ) << I2S_I2S_REG_I2S_PCM_REG15__RESERVED0_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED0_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG15__RESERVED0_MASK)
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED0_RESET                                  0x0

/* Field CHAN1_TXFIFO_POP_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN1_TXFIFO_POP_THLD_POS                        8
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN1_TXFIFO_POP_THLD_WIDTH                      5
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN1_TXFIFO_POP_THLD_MASK                       (0x1f << I2S_I2S_REG_I2S_PCM_REG15__CHAN1_TXFIFO_POP_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN1_TXFIFO_POP_THLD_SET(x)                     (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG15__CHAN1_TXFIFO_POP_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN1_TXFIFO_POP_THLD_CLEAR                      (~I2S_I2S_REG_I2S_PCM_REG15__CHAN1_TXFIFO_POP_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN1_TXFIFO_POP_THLD_RESET                      0x0

/* Field RESERVED1 definitions */
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED1_POS                                    13
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED1_WIDTH                                  3
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED1_MASK                                   (0x7 << I2S_I2S_REG_I2S_PCM_REG15__RESERVED1_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED1_SET(x)                                 (((x) & 0x7 ) << I2S_I2S_REG_I2S_PCM_REG15__RESERVED1_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED1_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG15__RESERVED1_MASK)
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED1_RESET                                  0x0

/* Field CHAN2_TXFIFO_POP_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN2_TXFIFO_POP_THLD_POS                        16
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN2_TXFIFO_POP_THLD_WIDTH                      5
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN2_TXFIFO_POP_THLD_MASK                       (0x1f << I2S_I2S_REG_I2S_PCM_REG15__CHAN2_TXFIFO_POP_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN2_TXFIFO_POP_THLD_SET(x)                     (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG15__CHAN2_TXFIFO_POP_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN2_TXFIFO_POP_THLD_CLEAR                      (~I2S_I2S_REG_I2S_PCM_REG15__CHAN2_TXFIFO_POP_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN2_TXFIFO_POP_THLD_RESET                      0x0

/* Field RESERVED2 definitions */
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED2_POS                                    21
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED2_WIDTH                                  3
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED2_MASK                                   (0x7 << I2S_I2S_REG_I2S_PCM_REG15__RESERVED2_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED2_SET(x)                                 (((x) & 0x7 ) << I2S_I2S_REG_I2S_PCM_REG15__RESERVED2_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED2_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG15__RESERVED2_MASK)
#define I2S_I2S_REG_I2S_PCM_REG15__RESERVED2_RESET                                  0x0

/* Field CHAN3_TXFIFO_POP_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN3_TXFIFO_POP_THLD_POS                        24
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN3_TXFIFO_POP_THLD_WIDTH                      5
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN3_TXFIFO_POP_THLD_MASK                       (0x1f << I2S_I2S_REG_I2S_PCM_REG15__CHAN3_TXFIFO_POP_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN3_TXFIFO_POP_THLD_SET(x)                     (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG15__CHAN3_TXFIFO_POP_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN3_TXFIFO_POP_THLD_CLEAR                      (~I2S_I2S_REG_I2S_PCM_REG15__CHAN3_TXFIFO_POP_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG15__CHAN3_TXFIFO_POP_THLD_RESET                      0x0


/* Register I2S_REG_I2S_PCM_REG16*/
#define I2S_I2S_REG_I2S_PCM_REG16_OFFSET                                            0x3C
#define I2S_I2S_REG_I2S_PCM_REG16_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG16_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG16 */

/* Field CHAN0_RXFIFO_ALMOSTFULL_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN0_RXFIFO_ALMOSTFULL_THLD_POS                 0
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN0_RXFIFO_ALMOSTFULL_THLD_WIDTH               5
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN0_RXFIFO_ALMOSTFULL_THLD_MASK                (0x1f << I2S_I2S_REG_I2S_PCM_REG16__CHAN0_RXFIFO_ALMOSTFULL_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN0_RXFIFO_ALMOSTFULL_THLD_SET(x)              (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG16__CHAN0_RXFIFO_ALMOSTFULL_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN0_RXFIFO_ALMOSTFULL_THLD_CLEAR               (~I2S_I2S_REG_I2S_PCM_REG16__CHAN0_RXFIFO_ALMOSTFULL_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN0_RXFIFO_ALMOSTFULL_THLD_RESET               0x0

/* Field RESERVED0 definitions */
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED0_POS                                    5
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED0_WIDTH                                  3
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED0_MASK                                   (0x7 << I2S_I2S_REG_I2S_PCM_REG16__RESERVED0_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED0_SET(x)                                 (((x) & 0x7 ) << I2S_I2S_REG_I2S_PCM_REG16__RESERVED0_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED0_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG16__RESERVED0_MASK)
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED0_RESET                                  0x0

/* Field CHAN1_RXFIFO_ALMOSTFULL_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN1_RXFIFO_ALMOSTFULL_THLD_POS                 8
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN1_RXFIFO_ALMOSTFULL_THLD_WIDTH               5
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN1_RXFIFO_ALMOSTFULL_THLD_MASK                (0x1f << I2S_I2S_REG_I2S_PCM_REG16__CHAN1_RXFIFO_ALMOSTFULL_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN1_RXFIFO_ALMOSTFULL_THLD_SET(x)              (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG16__CHAN1_RXFIFO_ALMOSTFULL_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN1_RXFIFO_ALMOSTFULL_THLD_CLEAR               (~I2S_I2S_REG_I2S_PCM_REG16__CHAN1_RXFIFO_ALMOSTFULL_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN1_RXFIFO_ALMOSTFULL_THLD_RESET               0x0

/* Field RESERVED1 definitions */
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED1_POS                                    13
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED1_WIDTH                                  3
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED1_MASK                                   (0x7 << I2S_I2S_REG_I2S_PCM_REG16__RESERVED1_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED1_SET(x)                                 (((x) & 0x7 ) << I2S_I2S_REG_I2S_PCM_REG16__RESERVED1_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED1_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG16__RESERVED1_MASK)
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED1_RESET                                  0x0

/* Field CHAN2_RXFIFO_ALMOSTFULL_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN2_RXFIFO_ALMOSTFULL_THLD_POS                 16
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN2_RXFIFO_ALMOSTFULL_THLD_WIDTH               5
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN2_RXFIFO_ALMOSTFULL_THLD_MASK                (0x1f << I2S_I2S_REG_I2S_PCM_REG16__CHAN2_RXFIFO_ALMOSTFULL_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN2_RXFIFO_ALMOSTFULL_THLD_SET(x)              (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG16__CHAN2_RXFIFO_ALMOSTFULL_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN2_RXFIFO_ALMOSTFULL_THLD_CLEAR               (~I2S_I2S_REG_I2S_PCM_REG16__CHAN2_RXFIFO_ALMOSTFULL_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN2_RXFIFO_ALMOSTFULL_THLD_RESET               0x0

/* Field RESERVED2 definitions */
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED2_POS                                    21
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED2_WIDTH                                  3
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED2_MASK                                   (0x7 << I2S_I2S_REG_I2S_PCM_REG16__RESERVED2_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED2_SET(x)                                 (((x) & 0x7 ) << I2S_I2S_REG_I2S_PCM_REG16__RESERVED2_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED2_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG16__RESERVED2_MASK)
#define I2S_I2S_REG_I2S_PCM_REG16__RESERVED2_RESET                                  0x0

/* Field CHAN3_RXFIFO_ALMOSTFULL_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN3_RXFIFO_ALMOSTFULL_THLD_POS                 24
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN3_RXFIFO_ALMOSTFULL_THLD_WIDTH               5
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN3_RXFIFO_ALMOSTFULL_THLD_MASK                (0x1f << I2S_I2S_REG_I2S_PCM_REG16__CHAN3_RXFIFO_ALMOSTFULL_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN3_RXFIFO_ALMOSTFULL_THLD_SET(x)              (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG16__CHAN3_RXFIFO_ALMOSTFULL_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN3_RXFIFO_ALMOSTFULL_THLD_CLEAR               (~I2S_I2S_REG_I2S_PCM_REG16__CHAN3_RXFIFO_ALMOSTFULL_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG16__CHAN3_RXFIFO_ALMOSTFULL_THLD_RESET               0x0


/* Register I2S_REG_I2S_PCM_REG17*/
#define I2S_I2S_REG_I2S_PCM_REG17_OFFSET                                            0x40
#define I2S_I2S_REG_I2S_PCM_REG17_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG17_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG17 */

/* Field CHAN0_RXFIFO_RDVALID_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN0_RXFIFO_RDVALID_THLD_POS                    0
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN0_RXFIFO_RDVALID_THLD_WIDTH                  5
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN0_RXFIFO_RDVALID_THLD_MASK                   (0x1f << I2S_I2S_REG_I2S_PCM_REG17__CHAN0_RXFIFO_RDVALID_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN0_RXFIFO_RDVALID_THLD_SET(x)                 (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG17__CHAN0_RXFIFO_RDVALID_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN0_RXFIFO_RDVALID_THLD_CLEAR                  (~I2S_I2S_REG_I2S_PCM_REG17__CHAN0_RXFIFO_RDVALID_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN0_RXFIFO_RDVALID_THLD_RESET                  0x0

/* Field RESERVED0 definitions */
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED0_POS                                    5
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED0_WIDTH                                  3
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED0_MASK                                   (0x7 << I2S_I2S_REG_I2S_PCM_REG17__RESERVED0_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED0_SET(x)                                 (((x) & 0x7 ) << I2S_I2S_REG_I2S_PCM_REG17__RESERVED0_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED0_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG17__RESERVED0_MASK)
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED0_RESET                                  0x0

/* Field CHAN1_RXFIFO_RDVALID_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN1_RXFIFO_RDVALID_THLD_POS                    8
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN1_RXFIFO_RDVALID_THLD_WIDTH                  5
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN1_RXFIFO_RDVALID_THLD_MASK                   (0x1f << I2S_I2S_REG_I2S_PCM_REG17__CHAN1_RXFIFO_RDVALID_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN1_RXFIFO_RDVALID_THLD_SET(x)                 (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG17__CHAN1_RXFIFO_RDVALID_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN1_RXFIFO_RDVALID_THLD_CLEAR                  (~I2S_I2S_REG_I2S_PCM_REG17__CHAN1_RXFIFO_RDVALID_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN1_RXFIFO_RDVALID_THLD_RESET                  0x0

/* Field RESERVED1 definitions */
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED1_POS                                    13
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED1_WIDTH                                  3
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED1_MASK                                   (0x7 << I2S_I2S_REG_I2S_PCM_REG17__RESERVED1_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED1_SET(x)                                 (((x) & 0x7 ) << I2S_I2S_REG_I2S_PCM_REG17__RESERVED1_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED1_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG17__RESERVED1_MASK)
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED1_RESET                                  0x0

/* Field CHAN2_RXFIFO_RDVALID_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN2_RXFIFO_RDVALID_THLD_POS                    16
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN2_RXFIFO_RDVALID_THLD_WIDTH                  5
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN2_RXFIFO_RDVALID_THLD_MASK                   (0x1f << I2S_I2S_REG_I2S_PCM_REG17__CHAN2_RXFIFO_RDVALID_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN2_RXFIFO_RDVALID_THLD_SET(x)                 (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG17__CHAN2_RXFIFO_RDVALID_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN2_RXFIFO_RDVALID_THLD_CLEAR                  (~I2S_I2S_REG_I2S_PCM_REG17__CHAN2_RXFIFO_RDVALID_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN2_RXFIFO_RDVALID_THLD_RESET                  0x0

/* Field RESERVED2 definitions */
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED2_POS                                    21
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED2_WIDTH                                  3
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED2_MASK                                   (0x7 << I2S_I2S_REG_I2S_PCM_REG17__RESERVED2_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED2_SET(x)                                 (((x) & 0x7 ) << I2S_I2S_REG_I2S_PCM_REG17__RESERVED2_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED2_CLEAR                                  (~I2S_I2S_REG_I2S_PCM_REG17__RESERVED2_MASK)
#define I2S_I2S_REG_I2S_PCM_REG17__RESERVED2_RESET                                  0x0

/* Field CHAN3_RXFIFO_RDVALID_THLD definitions */
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN3_RXFIFO_RDVALID_THLD_POS                    24
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN3_RXFIFO_RDVALID_THLD_WIDTH                  5
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN3_RXFIFO_RDVALID_THLD_MASK                   (0x1f << I2S_I2S_REG_I2S_PCM_REG17__CHAN3_RXFIFO_RDVALID_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN3_RXFIFO_RDVALID_THLD_SET(x)                 (((x) & 0x1f ) << I2S_I2S_REG_I2S_PCM_REG17__CHAN3_RXFIFO_RDVALID_THLD_POS)
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN3_RXFIFO_RDVALID_THLD_CLEAR                  (~I2S_I2S_REG_I2S_PCM_REG17__CHAN3_RXFIFO_RDVALID_THLD_MASK)
#define I2S_I2S_REG_I2S_PCM_REG17__CHAN3_RXFIFO_RDVALID_THLD_RESET                  0x0


/* Register I2S_REG_I2S_IRQ_EN*/
#define I2S_I2S_REG_I2S_IRQ_EN_OFFSET                                               0x44
#define I2S_I2S_REG_I2S_IRQ_EN_SIZE                                                 32
#define I2S_I2S_REG_I2S_IRQ_EN_RESET                                                0x0

/* Fields for register I2S_REG_I2S_IRQ_EN */

/* Field IRQ_RX_CHAN_FULL_EN definitions */
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_FULL_EN_POS                             0
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_FULL_EN_WIDTH                           4
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_FULL_EN_MASK                            (0xf << I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_FULL_EN_POS)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_FULL_EN_SET(x)                          (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_FULL_EN_POS)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_FULL_EN_CLEAR                           (~I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_FULL_EN_MASK)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_FULL_EN_RESET                           0x0

/* Field IRQ_RX_CHAN_ALMOST_FULL_EN definitions */
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_ALMOST_FULL_EN_POS                      4
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_ALMOST_FULL_EN_WIDTH                    4
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_ALMOST_FULL_EN_MASK                     (0xf << I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_ALMOST_FULL_EN_POS)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_ALMOST_FULL_EN_SET(x)                   (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_ALMOST_FULL_EN_POS)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_ALMOST_FULL_EN_CLEAR                    (~I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_ALMOST_FULL_EN_MASK)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_ALMOST_FULL_EN_RESET                    0x0

/* Field IRQ_RX_CHAN_EMPTY_EN definitions */
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_EMPTY_EN_POS                            8
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_EMPTY_EN_WIDTH                          4
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_EMPTY_EN_MASK                           (0xf << I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_EMPTY_EN_POS)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_EMPTY_EN_SET(x)                         (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_EMPTY_EN_POS)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_EMPTY_EN_CLEAR                          (~I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_EMPTY_EN_MASK)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_RX_CHAN_EMPTY_EN_RESET                          0x0

/* Field IRQ_TX_CHAN_EMPTY_EN definitions */
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_EMPTY_EN_POS                            12
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_EMPTY_EN_WIDTH                          4
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_EMPTY_EN_MASK                           (0xf << I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_EMPTY_EN_POS)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_EMPTY_EN_SET(x)                         (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_EMPTY_EN_POS)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_EMPTY_EN_CLEAR                          (~I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_EMPTY_EN_MASK)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_EMPTY_EN_RESET                          0x0

/* Field IRQ_TX_CHAN_ALMOST_EMPTY_EN definitions */
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_ALMOST_EMPTY_EN_POS                     16
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_ALMOST_EMPTY_EN_WIDTH                   4
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_ALMOST_EMPTY_EN_MASK                    (0xf << I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_ALMOST_EMPTY_EN_POS)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_ALMOST_EMPTY_EN_SET(x)                  (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_ALMOST_EMPTY_EN_POS)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_ALMOST_EMPTY_EN_CLEAR                   (~I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_ALMOST_EMPTY_EN_MASK)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_ALMOST_EMPTY_EN_RESET                   0x0

/* Field IRQ_TX_CHAN_FULL_EN definitions */
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_FULL_EN_POS                             20
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_FULL_EN_WIDTH                           4
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_FULL_EN_MASK                            (0xf << I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_FULL_EN_POS)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_FULL_EN_SET(x)                          (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_FULL_EN_POS)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_FULL_EN_CLEAR                           (~I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_FULL_EN_MASK)
#define I2S_I2S_REG_I2S_IRQ_EN__IRQ_TX_CHAN_FULL_EN_RESET                           0x0


/* Register I2S_REG_I2S_IRQ_STATE*/
#define I2S_I2S_REG_I2S_IRQ_STATE_OFFSET                                            0x48
#define I2S_I2S_REG_I2S_IRQ_STATE_SIZE                                              32
#define I2S_I2S_REG_I2S_IRQ_STATE_RESET                                             0x0

/* Fields for register I2S_REG_I2S_IRQ_STATE */

/* Field IRQ_RX_CHAN_FULL definitions */
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_FULL_POS                             0
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_FULL_WIDTH                           4
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_FULL_MASK                            (0xf << I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_FULL_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_FULL_SET(x)                          (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_FULL_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_FULL_CLEAR                           (~I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_FULL_MASK)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_FULL_RESET                           0x0

/* Field IRQ_RX_CHAN_ALMOST_FULL definitions */
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_ALMOST_FULL_POS                      4
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_ALMOST_FULL_WIDTH                    4
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_ALMOST_FULL_MASK                     (0xf << I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_ALMOST_FULL_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_ALMOST_FULL_SET(x)                   (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_ALMOST_FULL_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_ALMOST_FULL_CLEAR                    (~I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_ALMOST_FULL_MASK)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_ALMOST_FULL_RESET                    0x0

/* Field IRQ_RX_CHAN_EMPTY definitions */
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_EMPTY_POS                            8
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_EMPTY_WIDTH                          4
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_EMPTY_MASK                           (0xf << I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_EMPTY_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_EMPTY_SET(x)                         (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_EMPTY_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_EMPTY_CLEAR                          (~I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_EMPTY_MASK)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_RX_CHAN_EMPTY_RESET                          0x0

/* Field IRQ_TX_CHAN_EMPTY definitions */
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_EMPTY_POS                            12
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_EMPTY_WIDTH                          4
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_EMPTY_MASK                           (0xf << I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_EMPTY_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_EMPTY_SET(x)                         (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_EMPTY_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_EMPTY_CLEAR                          (~I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_EMPTY_MASK)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_EMPTY_RESET                          0x0

/* Field IRQ_TX_CHAN_ALMOST_EMPTY definitions */
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_ALMOST_EMPTY_POS                     16
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_ALMOST_EMPTY_WIDTH                   4
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_ALMOST_EMPTY_MASK                    (0xf << I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_ALMOST_EMPTY_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_ALMOST_EMPTY_SET(x)                  (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_ALMOST_EMPTY_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_ALMOST_EMPTY_CLEAR                   (~I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_ALMOST_EMPTY_MASK)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_ALMOST_EMPTY_RESET                   0x0

/* Field IRQ_TX_CHAN_FULL definitions */
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_FULL_POS                             20
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_FULL_WIDTH                           4
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_FULL_MASK                            (0xf << I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_FULL_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_FULL_SET(x)                          (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_FULL_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_FULL_CLEAR                           (~I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_FULL_MASK)
#define I2S_I2S_REG_I2S_IRQ_STATE__IRQ_TX_CHAN_FULL_RESET                           0x0


/* Register I2S_REG_I2S_IRQ_STATE_RAW*/
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW_OFFSET                                        0x4C
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW_SIZE                                          32
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW_RESET                                         0x0

/* Fields for register I2S_REG_I2S_IRQ_STATE_RAW */

/* Field IRQ_RX_CHAN_FULL definitions */
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_FULL_POS                         0
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_FULL_WIDTH                       4
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_FULL_MASK                        (0xf << I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_FULL_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_FULL_SET(x)                      (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_FULL_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_FULL_CLEAR                       (~I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_FULL_MASK)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_FULL_RESET                       0x0

/* Field IRQ_RX_CHAN_ALMOST_FULL definitions */
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_ALMOST_FULL_POS                  4
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_ALMOST_FULL_WIDTH                4
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_ALMOST_FULL_MASK                 (0xf << I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_ALMOST_FULL_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_ALMOST_FULL_SET(x)               (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_ALMOST_FULL_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_ALMOST_FULL_CLEAR                (~I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_ALMOST_FULL_MASK)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_ALMOST_FULL_RESET                0x0

/* Field IRQ_RX_CHAN_EMPTY definitions */
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_EMPTY_POS                        8
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_EMPTY_WIDTH                      4
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_EMPTY_MASK                       (0xf << I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_EMPTY_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_EMPTY_SET(x)                     (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_EMPTY_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_EMPTY_CLEAR                      (~I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_EMPTY_MASK)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_RX_CHAN_EMPTY_RESET                      0x0

/* Field IRQ_TX_CHAN_EMPTY definitions */
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_EMPTY_POS                        12
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_EMPTY_WIDTH                      4
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_EMPTY_MASK                       (0xf << I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_EMPTY_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_EMPTY_SET(x)                     (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_EMPTY_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_EMPTY_CLEAR                      (~I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_EMPTY_MASK)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_EMPTY_RESET                      0x0

/* Field IRQ_TX_CHAN_ALMOST_EMPTY definitions */
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_ALMOST_EMPTY_POS                 16
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_ALMOST_EMPTY_WIDTH               4
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_ALMOST_EMPTY_MASK                (0xf << I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_ALMOST_EMPTY_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_ALMOST_EMPTY_SET(x)              (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_ALMOST_EMPTY_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_ALMOST_EMPTY_CLEAR               (~I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_ALMOST_EMPTY_MASK)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_ALMOST_EMPTY_RESET               0x0

/* Field IRQ_TX_CHAN_FULL definitions */
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_FULL_POS                         20
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_FULL_WIDTH                       4
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_FULL_MASK                        (0xf << I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_FULL_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_FULL_SET(x)                      (((x) & 0xf ) << I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_FULL_POS)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_FULL_CLEAR                       (~I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_FULL_MASK)
#define I2S_I2S_REG_I2S_IRQ_STATE_RAW__IRQ_TX_CHAN_FULL_RESET                       0x0


/* Register I2S_REG_AUDIO_DATA_SOURCE*/
#define I2S_I2S_REG_AUDIO_DATA_SOURCE_OFFSET                                        0x50
#define I2S_I2S_REG_AUDIO_DATA_SOURCE_SIZE                                          32
#define I2S_I2S_REG_AUDIO_DATA_SOURCE_RESET                                         0x0

/* Fields for register I2S_REG_AUDIO_DATA_SOURCE */

/* Field AUDIO_SOURCE_SEL definitions */
#define I2S_I2S_REG_AUDIO_DATA_SOURCE__AUDIO_SOURCE_SEL_POS                         0
#define I2S_I2S_REG_AUDIO_DATA_SOURCE__AUDIO_SOURCE_SEL_WIDTH                       1
#define I2S_I2S_REG_AUDIO_DATA_SOURCE__AUDIO_SOURCE_SEL_MASK                        (0x1 << I2S_I2S_REG_AUDIO_DATA_SOURCE__AUDIO_SOURCE_SEL_POS)
#define I2S_I2S_REG_AUDIO_DATA_SOURCE__AUDIO_SOURCE_SEL_SET(x)                      (((x) & 0x1 ) << I2S_I2S_REG_AUDIO_DATA_SOURCE__AUDIO_SOURCE_SEL_POS)
#define I2S_I2S_REG_AUDIO_DATA_SOURCE__AUDIO_SOURCE_SEL_CLEAR                       (~I2S_I2S_REG_AUDIO_DATA_SOURCE__AUDIO_SOURCE_SEL_MASK)
#define I2S_I2S_REG_AUDIO_DATA_SOURCE__AUDIO_SOURCE_SEL_RESET                       0x0


/* Register I2S_REG_I2S_PCM_REG19*/
#define I2S_I2S_REG_I2S_PCM_REG19_OFFSET                                            0x100
#define I2S_I2S_REG_I2S_PCM_REG19_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG19_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG19 */

/* Field TX_CHAN0_DATA_REG definitions */
#define I2S_I2S_REG_I2S_PCM_REG19__TX_CHAN0_DATA_REG_POS                            0
#define I2S_I2S_REG_I2S_PCM_REG19__TX_CHAN0_DATA_REG_WIDTH                          32
#define I2S_I2S_REG_I2S_PCM_REG19__TX_CHAN0_DATA_REG_MASK                           (0xffffffff << I2S_I2S_REG_I2S_PCM_REG19__TX_CHAN0_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG19__TX_CHAN0_DATA_REG_SET(x)                         (((x) & 0xffffffff ) << I2S_I2S_REG_I2S_PCM_REG19__TX_CHAN0_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG19__TX_CHAN0_DATA_REG_CLEAR                          (~I2S_I2S_REG_I2S_PCM_REG19__TX_CHAN0_DATA_REG_MASK)
#define I2S_I2S_REG_I2S_PCM_REG19__TX_CHAN0_DATA_REG_RESET                          0x0


/* Register I2S_REG_I2S_PCM_REG20*/
#define I2S_I2S_REG_I2S_PCM_REG20_OFFSET                                            0x200
#define I2S_I2S_REG_I2S_PCM_REG20_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG20_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG20 */

/* Field TX_CHAN1_DATA_REG definitions */
#define I2S_I2S_REG_I2S_PCM_REG20__TX_CHAN1_DATA_REG_POS                            0
#define I2S_I2S_REG_I2S_PCM_REG20__TX_CHAN1_DATA_REG_WIDTH                          32
#define I2S_I2S_REG_I2S_PCM_REG20__TX_CHAN1_DATA_REG_MASK                           (0xffffffff << I2S_I2S_REG_I2S_PCM_REG20__TX_CHAN1_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG20__TX_CHAN1_DATA_REG_SET(x)                         (((x) & 0xffffffff ) << I2S_I2S_REG_I2S_PCM_REG20__TX_CHAN1_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG20__TX_CHAN1_DATA_REG_CLEAR                          (~I2S_I2S_REG_I2S_PCM_REG20__TX_CHAN1_DATA_REG_MASK)
#define I2S_I2S_REG_I2S_PCM_REG20__TX_CHAN1_DATA_REG_RESET                          0x0


/* Register I2S_REG_I2S_PCM_REG21*/
#define I2S_I2S_REG_I2S_PCM_REG21_OFFSET                                            0x300
#define I2S_I2S_REG_I2S_PCM_REG21_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG21_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG21 */

/* Field TX_CHAN2_DATA_REG definitions */
#define I2S_I2S_REG_I2S_PCM_REG21__TX_CHAN2_DATA_REG_POS                            0
#define I2S_I2S_REG_I2S_PCM_REG21__TX_CHAN2_DATA_REG_WIDTH                          32
#define I2S_I2S_REG_I2S_PCM_REG21__TX_CHAN2_DATA_REG_MASK                           (0xffffffff << I2S_I2S_REG_I2S_PCM_REG21__TX_CHAN2_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG21__TX_CHAN2_DATA_REG_SET(x)                         (((x) & 0xffffffff ) << I2S_I2S_REG_I2S_PCM_REG21__TX_CHAN2_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG21__TX_CHAN2_DATA_REG_CLEAR                          (~I2S_I2S_REG_I2S_PCM_REG21__TX_CHAN2_DATA_REG_MASK)
#define I2S_I2S_REG_I2S_PCM_REG21__TX_CHAN2_DATA_REG_RESET                          0x0


/* Register I2S_REG_I2S_PCM_REG22*/
#define I2S_I2S_REG_I2S_PCM_REG22_OFFSET                                            0x400
#define I2S_I2S_REG_I2S_PCM_REG22_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG22_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG22 */

/* Field TX_CHAN3_DATA_REG definitions */
#define I2S_I2S_REG_I2S_PCM_REG22__TX_CHAN3_DATA_REG_POS                            0
#define I2S_I2S_REG_I2S_PCM_REG22__TX_CHAN3_DATA_REG_WIDTH                          32
#define I2S_I2S_REG_I2S_PCM_REG22__TX_CHAN3_DATA_REG_MASK                           (0xffffffff << I2S_I2S_REG_I2S_PCM_REG22__TX_CHAN3_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG22__TX_CHAN3_DATA_REG_SET(x)                         (((x) & 0xffffffff ) << I2S_I2S_REG_I2S_PCM_REG22__TX_CHAN3_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG22__TX_CHAN3_DATA_REG_CLEAR                          (~I2S_I2S_REG_I2S_PCM_REG22__TX_CHAN3_DATA_REG_MASK)
#define I2S_I2S_REG_I2S_PCM_REG22__TX_CHAN3_DATA_REG_RESET                          0x0


/* Register I2S_REG_I2S_PCM_REG23*/
#define I2S_I2S_REG_I2S_PCM_REG23_OFFSET                                            0x500
#define I2S_I2S_REG_I2S_PCM_REG23_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG23_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG23 */

/* Field TX_CHAN_INTERLEAVE_DATA_REG definitions */
#define I2S_I2S_REG_I2S_PCM_REG23__TX_CHAN_INTERLEAVE_DATA_REG_POS                  0
#define I2S_I2S_REG_I2S_PCM_REG23__TX_CHAN_INTERLEAVE_DATA_REG_WIDTH                32
#define I2S_I2S_REG_I2S_PCM_REG23__TX_CHAN_INTERLEAVE_DATA_REG_MASK                 (0xffffffff << I2S_I2S_REG_I2S_PCM_REG23__TX_CHAN_INTERLEAVE_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG23__TX_CHAN_INTERLEAVE_DATA_REG_SET(x)               (((x) & 0xffffffff ) << I2S_I2S_REG_I2S_PCM_REG23__TX_CHAN_INTERLEAVE_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG23__TX_CHAN_INTERLEAVE_DATA_REG_CLEAR                (~I2S_I2S_REG_I2S_PCM_REG23__TX_CHAN_INTERLEAVE_DATA_REG_MASK)
#define I2S_I2S_REG_I2S_PCM_REG23__TX_CHAN_INTERLEAVE_DATA_REG_RESET                0x0


/* Register I2S_REG_I2S_PCM_REG24*/
#define I2S_I2S_REG_I2S_PCM_REG24_OFFSET                                            0x600
#define I2S_I2S_REG_I2S_PCM_REG24_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG24_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG24 */

/* Field RX_CHAN0_DATA_REG definitions */
#define I2S_I2S_REG_I2S_PCM_REG24__RX_CHAN0_DATA_REG_POS                            0
#define I2S_I2S_REG_I2S_PCM_REG24__RX_CHAN0_DATA_REG_WIDTH                          32
#define I2S_I2S_REG_I2S_PCM_REG24__RX_CHAN0_DATA_REG_MASK                           (0xffffffff << I2S_I2S_REG_I2S_PCM_REG24__RX_CHAN0_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG24__RX_CHAN0_DATA_REG_SET(x)                         (((x) & 0xffffffff ) << I2S_I2S_REG_I2S_PCM_REG24__RX_CHAN0_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG24__RX_CHAN0_DATA_REG_CLEAR                          (~I2S_I2S_REG_I2S_PCM_REG24__RX_CHAN0_DATA_REG_MASK)
#define I2S_I2S_REG_I2S_PCM_REG24__RX_CHAN0_DATA_REG_RESET                          0x0


/* Register I2S_REG_I2S_PCM_REG25*/
#define I2S_I2S_REG_I2S_PCM_REG25_OFFSET                                            0x700
#define I2S_I2S_REG_I2S_PCM_REG25_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG25_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG25 */

/* Field RX_CHAN1_DATA_REG definitions */
#define I2S_I2S_REG_I2S_PCM_REG25__RX_CHAN1_DATA_REG_POS                            0
#define I2S_I2S_REG_I2S_PCM_REG25__RX_CHAN1_DATA_REG_WIDTH                          32
#define I2S_I2S_REG_I2S_PCM_REG25__RX_CHAN1_DATA_REG_MASK                           (0xffffffff << I2S_I2S_REG_I2S_PCM_REG25__RX_CHAN1_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG25__RX_CHAN1_DATA_REG_SET(x)                         (((x) & 0xffffffff ) << I2S_I2S_REG_I2S_PCM_REG25__RX_CHAN1_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG25__RX_CHAN1_DATA_REG_CLEAR                          (~I2S_I2S_REG_I2S_PCM_REG25__RX_CHAN1_DATA_REG_MASK)
#define I2S_I2S_REG_I2S_PCM_REG25__RX_CHAN1_DATA_REG_RESET                          0x0


/* Register I2S_REG_I2S_PCM_REG26*/
#define I2S_I2S_REG_I2S_PCM_REG26_OFFSET                                            0x800
#define I2S_I2S_REG_I2S_PCM_REG26_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG26_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG26 */

/* Field RX_CHAN2_DATA_REG definitions */
#define I2S_I2S_REG_I2S_PCM_REG26__RX_CHAN2_DATA_REG_POS                            0
#define I2S_I2S_REG_I2S_PCM_REG26__RX_CHAN2_DATA_REG_WIDTH                          32
#define I2S_I2S_REG_I2S_PCM_REG26__RX_CHAN2_DATA_REG_MASK                           (0xffffffff << I2S_I2S_REG_I2S_PCM_REG26__RX_CHAN2_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG26__RX_CHAN2_DATA_REG_SET(x)                         (((x) & 0xffffffff ) << I2S_I2S_REG_I2S_PCM_REG26__RX_CHAN2_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG26__RX_CHAN2_DATA_REG_CLEAR                          (~I2S_I2S_REG_I2S_PCM_REG26__RX_CHAN2_DATA_REG_MASK)
#define I2S_I2S_REG_I2S_PCM_REG26__RX_CHAN2_DATA_REG_RESET                          0x0


/* Register I2S_REG_I2S_PCM_REG27*/
#define I2S_I2S_REG_I2S_PCM_REG27_OFFSET                                            0x900
#define I2S_I2S_REG_I2S_PCM_REG27_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG27_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG27 */

/* Field RX_CHAN3_DATA_REG definitions */
#define I2S_I2S_REG_I2S_PCM_REG27__RX_CHAN3_DATA_REG_POS                            0
#define I2S_I2S_REG_I2S_PCM_REG27__RX_CHAN3_DATA_REG_WIDTH                          32
#define I2S_I2S_REG_I2S_PCM_REG27__RX_CHAN3_DATA_REG_MASK                           (0xffffffff << I2S_I2S_REG_I2S_PCM_REG27__RX_CHAN3_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG27__RX_CHAN3_DATA_REG_SET(x)                         (((x) & 0xffffffff ) << I2S_I2S_REG_I2S_PCM_REG27__RX_CHAN3_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG27__RX_CHAN3_DATA_REG_CLEAR                          (~I2S_I2S_REG_I2S_PCM_REG27__RX_CHAN3_DATA_REG_MASK)
#define I2S_I2S_REG_I2S_PCM_REG27__RX_CHAN3_DATA_REG_RESET                          0x0


/* Register I2S_REG_I2S_PCM_REG28*/
#define I2S_I2S_REG_I2S_PCM_REG28_OFFSET                                            0xA00
#define I2S_I2S_REG_I2S_PCM_REG28_SIZE                                              32
#define I2S_I2S_REG_I2S_PCM_REG28_RESET                                             0x0

/* Fields for register I2S_REG_I2S_PCM_REG28 */

/* Field RX_CHAN_INTERLEAVE_DATA_REG definitions */
#define I2S_I2S_REG_I2S_PCM_REG28__RX_CHAN_INTERLEAVE_DATA_REG_POS                  0
#define I2S_I2S_REG_I2S_PCM_REG28__RX_CHAN_INTERLEAVE_DATA_REG_WIDTH                32
#define I2S_I2S_REG_I2S_PCM_REG28__RX_CHAN_INTERLEAVE_DATA_REG_MASK                 (0xffffffff << I2S_I2S_REG_I2S_PCM_REG28__RX_CHAN_INTERLEAVE_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG28__RX_CHAN_INTERLEAVE_DATA_REG_SET(x)               (((x) & 0xffffffff ) << I2S_I2S_REG_I2S_PCM_REG28__RX_CHAN_INTERLEAVE_DATA_REG_POS)
#define I2S_I2S_REG_I2S_PCM_REG28__RX_CHAN_INTERLEAVE_DATA_REG_CLEAR                (~I2S_I2S_REG_I2S_PCM_REG28__RX_CHAN_INTERLEAVE_DATA_REG_MASK)
#define I2S_I2S_REG_I2S_PCM_REG28__RX_CHAN_INTERLEAVE_DATA_REG_RESET                0x0


#ifdef __cplusplus
}
#endif

#endif // _I2S_REGISTERS_H_
