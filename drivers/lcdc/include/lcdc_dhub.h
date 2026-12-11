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
* \file    lcdc_dhub.h
*
* \brief   This file contains the DHUB DMA initialization and
*          interrupt control API used by the LCDC driver.
*
*/

#ifndef _LCDC_DHUB_H_
#define _LCDC_DHUB_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "com_type.h"
#include "dhub_hal.h"
#include "klamath_memmap.h"
#include "syna_device.h"
#include "avio_Dhub.h"

#define VPP_DHUB_BASE                   (SOCREG_REGION(MEMMAP_AVIO_VPP128B_BASE_ADDRESS) + RA_vpp128bDhub_dHub0)
#define VPP_HBO_SRAM_BASE               (SOCREG_REGION(MEMMAP_AVIO_VPP128B_BASE_ADDRESS) + RA_vpp128bDhub_tcm0)
#define VPP_NUM_OF_CHANNELS             (3)
#define LCDC2_REG_BASE                  SOCREG_REGION(MEMMAP_AVIO_LCDC2_BASE_ADDRESS)
#define VPP_GBL_BASE                    SOCREG_REGION(MEMMAP_AVIO_VPP_GBL_BASE_ADDRESS)
#define CHIP_CTRL_BASE                  SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS)
#define VPP_DHUB_BANK0_START_ADDR       avioDhubTcmMap_vpp128bDhub_BANK0_START_ADDR

#define DMA_CMD_BUFFER_SIZE (100 * 8)
#define CPU_ID 0

#define AVIO_DHUB_INITCHANNELAXQOS(pdhubHandle, dhub_config, chanId, i, cfgQ) \
    dhub_channel_axqos(                 \
            &pdhubHandle->dhub,         \
            chanId,                     \
            dhub_config[i].chanAxQosLO, \
            dhub_config[i].chanAxQosHI, \
            dhub_config[i].chanAxQosLO, \
            dhub_config[i].chanAxQosHI, \
            cfgQ                        \
            );

extern HDL_dhub2d VPP_dhubHandle;
extern DHUB_channel_config  VPP_DhubConfig[];

#define CLEAR_2NDDMA(hdl, dmaID) \
    do{ \
        dhub2nd_channel_clear_seq(hdl, dmaID); \
    }while(0)

/**
 * \brief Initialize the VPP DHUB backend used by the LCDC path.
 *
 * Configures the DHUB channels and semaphores required by the LCDC DMA engine.
 * This function is typically called once during the first start of the LCDC display path.
 *
 * \param[in] soft_init true to perform only software initialization during
 *                    resume; false to perform full hardware initialization.
 */
void lcdc_dhub_hw_init(BOOL soft_init);

/**
 * \brief Enable or disable a dHub VPP semaphore interrupt.
 *
 * Controls whether the specified semaphore index raises a CPU interrupt
 * when its 'full' condition is triggered.
 *
 * \param[in] intr   Semaphore index (e.g., avioDhubSemMap_vpp128b_vpp_intr0).
 * \param[in] enable 1 to enable the interrupt, 0 to disable.
 */
void lcdc_semaintr_enable(int intr, int enable);

#ifdef __cplusplus
}
#endif

#endif //_LCDC_DHUB_H_
