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

/**
* \file    lcdc_dhub.c
*
* \brief   This file contains the DHUB DMA initialization and
*          interrupt control implementation used by the LCDC driver.
*
*/

#include "lcdc.h"
#include "lcdc_dhub.h"
#include "avio_Dhub.h"
#include "dhub_hal.h"

#define AVIO_VPPDHUB_LCDC2Y_SIZE  (6912)
#define AVIO_VPPDHUB_LCDC2C_SIZE  (3456)
#define AVIO_VPPDHUB_BCM_SIZE     (512)
#define AVIO_VPPDHUB_LCDC2Y_BASE  (VPP_DHUB_BANK0_START_ADDR)
#define AVIO_VPPDHUB_LCDC2C_BASE  (AVIO_VPPDHUB_LCDC2Y_BASE + AVIO_VPPDHUB_LCDC2Y_SIZE)
#define AVIO_VPPDHUB_BCM_BASE     (AVIO_VPPDHUB_LCDC2C_BASE + AVIO_VPPDHUB_LCDC2C_SIZE)
#define AVIO_DHUB_CPUID  0

HDL_dhub2d VPP_dhubHandle;

DHUB_channel_config  VPP_DhubConfig[] = {
  {avioDhubChMap_vpp128b_LCDC2_Y_R, AVIO_VPPDHUB_LCDC2Y_BASE, AVIO_VPPDHUB_LCDC2Y_BASE+64, 64, (AVIO_VPPDHUB_LCDC2Y_SIZE-64), dHubChannel_CFG_MTU_256byte, 1, 0, 1, 0xF, 0xF},
  {avioDhubChMap_vpp128b_LCDC2_C_R, AVIO_VPPDHUB_LCDC2C_BASE, AVIO_VPPDHUB_LCDC2C_BASE+64, 64, (AVIO_VPPDHUB_LCDC2C_SIZE-64), dHubChannel_CFG_MTU_256byte, 1, 0, 1, 0xF, 0xF},
  {avioDhubChMap_vpp128b_BCM_R,     AVIO_VPPDHUB_BCM_BASE,    AVIO_VPPDHUB_BCM_BASE+128,  128, (AVIO_VPPDHUB_BCM_SIZE-128),   dHubChannel_CFG_MTU_256byte, 1, 0, 1, 0xF, 0xF},
};

void lcdc_dhub_hw_init(BOOL soft_init) {
    DhubInitialization(AVIO_DHUB_CPUID, VPP_DHUB_BASE, VPP_HBO_SRAM_BASE, &VPP_dhubHandle, \
            VPP_DhubConfig, VPP_NUM_OF_CHANNELS, DHUB_TYPE_128BIT, soft_init ? 0 : 1);
}

void lcdc_semaintr_enable(int intr, int enable)
{
    HDL_semaphore *pSemHandle = dhub_semaphore(&VPP_dhubHandle.dhub);
    semaphore_cfg(pSemHandle, intr, 1, 0);
    semaphore_clr_full(pSemHandle, intr);
    semaphore_intr_enable(pSemHandle, intr, 0/*empty*/, enable/*full*/, 0/*almost empty*/, 0/*almost full*/, CPU_ID/*cpu id*/);
}

