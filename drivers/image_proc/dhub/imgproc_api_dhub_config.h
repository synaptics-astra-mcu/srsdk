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

#ifndef __IMGP_API_DHUB_CONFIG_H__
#define __IMGP_API_DHUB_CONFIG_H__

#include "imgproc_errorno.h"
//#include "imgproc_common.h"
#include "sr100_memmap.h"
#include "imageProcDhub.h"
#include "imgproc_api_dhub.h"
#include "imgproc_dhub_drv.h"
#include "global.h"

#define SECURE_REG_BASE 1 

#ifdef SECURE_REG_BASE
#define IMGP_DHUB_BASE              (MEMMAP_IMG_DHUB_REG_BASE + RA_imageProc64bDhub_dHub0)
#define IMGP_HBO_SRAM_BASE          (MEMMAP_IMG_DHUB_REG_BASE + RA_imageProc64bDhub_tcm0)
#else
#define IMGP_DHUB_BASE              (MEMMAP_IMG_DHUB_REG_BASE - 0x10000000 + \
                                                       RA_imageProc64bDhub_dHub0)
#define IMGP_HBO_SRAM_BASE          (MEMMAP_IMG_DHUB_REG_BASE - 0x10000000 + \
                                                       RA_imageProc64bDhub_tcm0)
#endif
#define IMGP_NUM_OF_CHANNELS        (imageProcDhubChMap_imageProc64b_BCM_R + 1)

#define IMGP_DHUB_BANK0_START_ADDR  imageProcDhubTcmMap_imageProc64bDhub_BANK0_START_ADDR
#define IMGP_DHUB_BANK1_START_ADDR  imageProcDhubTcmMap_imageProc64bDhub_BANK1_START_ADDR

typedef enum __IMGP_RESET_CTRL__{
    IMGP_RESET_CTRL_DISABLE=0,
    IMGP_RESET_CTRL_ENABLE,
}IMGP_RESET_CTRL;

extern HDL_dhub2d IMGP_dhubHandle;
extern DHUB_channel_config  IMGP_config[];

/******************************************************************************************************************
 *    Function: DhubInitialization
 *    Description: Initialize DHUB .
 *    Parameter : cpuId ------------- cpu ID
 *             dHubBaseAddr -------------  dHub Base address.
 *             hboSramAddr ----- Sram Address for HBO.
 *             pdhubHandle ----- pointer to 2D dhubHandle
 *             dhub_config ----- configuration of AG
 *             numOfChans     ----- number of channels
 *    Return:        void
******************************************************************************************************************/
void DhubInitialization(SIGN32 cpuId, UNSG32 dHubBaseAddr, UNSG32 hboSramAddr, HDL_dhub2d *pdhubHandle, DHUB_channel_config *dhub_config,SIGN32 numOfChans, DHUB_TYPE dHubType);

void IMGP_DhubInit(SIGN32 cpuId);

#endif //__IMGP_API_DHUB_CONFIG_H__
