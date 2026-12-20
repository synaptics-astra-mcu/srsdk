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

/******************************************************************************
*                 2025 Synaptics Incorporated. All Rights Reserved            *
* THIS CODE CONTAINS CONFIDENTIAL INFORMATION OF Synaptics.                   *
* NO RIGHTS ARE GRANTED HEREIN UNDER ANY PATENT, MASK WORK RIGHT OR COPYRIGHT *
* OF Synaptics OR ANY THIRD PARTY. Synaptics RESERVES THE RIGHT AT ITS SOLE   *
* DISCRETION TO REQUEST THAT THIS CODE BE IMMEDIATELY RETURNED TO Synaptics.  *
* THIS CODE IS PROVIDED "AS IS". Synaptics MAKES NO WARRANTIES, EXPRESSED,    *
* IMPLIED OR OTHERWISE, REGARDING ITS ACCURACY, COMPLETENESS OR PERFORMANCE.  *
*                                                                             *
*                   WARNING FOR USING THIS DIAG CODE                          *
*   1. Please take your own responsibility if you refer DIAG source code for  *
*      any type software development.                                         *
*   2. DIAG code is mainly for internal validation purpose, and not intend to *
*      be used in production SW.                                              *
*   3. DIAG code is subject to change without notice.                         *
*******************************************************************************/
#ifndef __PCSM_REGS_H__
#define __PCSM_REGS_H__

#include <stdint.h>

/* ------------ PCSM Register ----------- */
struct pcsm_regs {
    uint32_t CTRL;              /* 0x00 */
    uint32_t WAKE_MASK;
    uint32_t WAKE_POL;
    uint32_t SIG_OV_CTRL;
    uint32_t SIG_OV_VAL;        /* 0x10 */
    uint32_t dly_reg1;
    uint32_t dly_reg2;
    uint32_t dly_reg3;
    uint32_t dly_reg4;          /* 0x20 */
    uint32_t dly_reg5;
    uint32_t vctl_ctrl;
    uint32_t vctl_sts;
    uint32_t state_sts;         /* 0x30 */
};


/* ------------ PCSM Register Fields ----------- */

/**
 * @brief Bit positions and masks for PCSM Control Register (mcu_gbl_cfg_sec_pwr_ctrl_CTRL)
 */
#define PCSM_CTRL_PWR_CTRL_DIS_Pos   0
#define PCSM_CTRL_PWR_CTRL_DIS_Msk   (1U << PCSM_CTRL_PWR_CTRL_DIS_Pos)
#define PCSM_CTRL_SLEEP_DIS_Pos      1
#define PCSM_CTRL_SLEEP_DIS_Msk      (1U << PCSM_CTRL_SLEEP_DIS_Pos)
#define PCSM_CTRL_DSLEEP_DIS_Pos     2
#define PCSM_CTRL_DSLEEP_DIS_Msk     (1U << PCSM_CTRL_DSLEEP_DIS_Pos)
#define PCSM_CTRL_PPU_PCH_FORCE_Pos  3
#define PCSM_CTRL_PPU_PCH_FORCE_Msk  (1U << PCSM_CTRL_PPU_PCH_FORCE_Pos)

#endif /* __PCSM_REGS_H__ */