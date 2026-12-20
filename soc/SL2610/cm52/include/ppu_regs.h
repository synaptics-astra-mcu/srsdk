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
#ifndef __PPU_REGS_H__
#define __PPU_REGS_H__

#include <stdint.h>

/* ------------ PPU Register ----------- */

struct ppu_regs {
    uint32_t    PPU_PWPR;                   /* 0x00 */
    uint32_t    PPU_PMER;
    uint32_t    PPU_PWSR;
    uint32_t    rsvd_0x0C;

    uint32_t    PPU_DISR;                   /* 0x10 */
    uint32_t    PPU_MISR;
    uint32_t    PPU_STSR;
    uint32_t    PPU_UNLK;

    uint32_t    PPU_PWCR;                   /* 0x20 */
    uint32_t    PPU_PTCR;
    uint32_t    rsvd_0x28;
    uint32_t    rsvd_0x2C;

    uint32_t    PPU_IMR;                    /* 0x30 */
    uint32_t    PPU_AIMR;
    uint32_t    PPU_ISR;
    uint32_t    PPU_AISR;

    uint32_t    PPU_IESR;                   /* 0x40 */
    uint32_t    PPU_OPSR;
    uint32_t    rsvd_0x48;
    uint32_t    rsvd_0x4C;

    uint32_t    PPU_FUNRR;                  /* 0x50 */
    uint32_t    PPU_FULRR;
    uint32_t    PPU_MEMRR;
    uint32_t    rsvd_0x5C;

    uint32_t    rsvd_0x60_0x15C[64];        /* 0x60 - 0x15C */

    uint32_t    PPU_EDTR0;                  /* 0x160 */
    uint32_t    PPU_EDTR1;
    uint32_t    rsvd_0x168;
    uint32_t    rsvd_0x16C;

    uint32_t    PPU_DCDR0;                  /* 0x170 */
    uint32_t    PPU_DCDR1;

    uint32_t    rsvd_0x178_0xFAC[910];      /* 0x178 - 0xFAC */

    uint32_t    PPU_IDR0;                   /* 0xFB0 */
    uint32_t    PPU_IDR1;
    
    uint32_t    rsvd_0xFB8_0xFC4[4];        /* 0xFB8 - 0xFC4 */

    uint32_t    PPU_IIDR;                   /* 0xFC8 */
    uint32_t    PPU_AIDR;
    
    uint32_t    PPU_IMPL_IDR[12];           /* 0xFD0 - 0xFFC */
};

/* ------------ PPU Register Fields ----------- */

#define PPU_PWPR_DEF_PWR_POLICY_LSB         0
#define PPU_PWPR_DEF_PWR_POLICY_NBITS       4

#define PPU_PWPR_DEF_PWR_DYN_EN_LSB         8
#define PPU_PWPR_DEF_PWR_DYN_EN_NBITS       1

#endif /* __PPU_REGS_H__ */