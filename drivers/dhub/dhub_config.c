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

#include "dhub_config.h"

#include <stdlib.h>
#include <string.h>

/******************************************************************************************************************
 *    Function: DhubInitialization
 *    Description: Initialize DHUB.
 *    Parameter : cpuId ------------- cpu ID
 *             dHubBaseAddr -------------  dHub Base address.
 *             hboSramAddr ----- Sram Address for HBO.
 *             pdhubHandle ----- pointer to 2D dhubHandle
 *             dhub_config ----- configuration of AG
 *             numOfChans     ----- number of channels
 *             dhubName/chanName/intrName ----- debug strings (optional)
 *    Return:        void
******************************************************************************************************************/
void DhubInitialization(
    SIGN32 cpuId,
    UNSG32 dHubBaseAddr,
    UNSG32 hboSramAddr,
    HDL_dhub2d *pdhubHandle,
    DHUB_channel_config *dhub_config,
    SIGN32 numOfChans,
    DHUB_TYPE dHubType,
    char *dhubName,
    char **chanName,
    char **intrName)
{
    HDL_semaphore *pSemHandle;
    SIGN32 i;
    SIGN32 chanId;
    SIGN32 cmdDiv = (dHubType == DHUB_TYPE_128BIT) ? 16 : 8;
    DHUB_CONTEXT_INFO *contextInfo = NULL;

    contextInfo = malloc(sizeof(DHUB_CONTEXT_INFO));
    if (contextInfo == NULL) {
        return;
    }

    memset(contextInfo, 0, sizeof(DHUB_CONTEXT_INFO));
    contextInfo->dHubBaseAddr = dHubBaseAddr;
    contextInfo->hboSramAddr = hboSramAddr;
    contextInfo->numOfChans = numOfChans;
    contextInfo->dHubType = dHubType;
    contextInfo->pDhubHandle = pdhubHandle;
    contextInfo->pDhubConfig = dhub_config;
    contextInfo->dhubName = dhubName;
    contextInfo->chanName = chanName;
    contextInfo->intrName = intrName;

    DHUB_AddContextInfo(contextInfo);

    free(contextInfo);
    contextInfo = NULL;

    //Initialize HDL_dhub with a $dHub BIU instance.
    dhub2d_hdl(
        hboSramAddr,              /*! Base address of dHub.HBO SRAM */
        dHubBaseAddr,             /*! Base address of a BIU instance of $dHub */
        pdhubHandle               /*! Handle to HDL_dhub2d */
    );

    //set up semaphore to trigger cmd done interrupt
    //note that this set of semaphores are different from the HBO semaphores
    //the ID must match the dhub ID because they are hardwired.
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);

    for (i = 0; i < numOfChans; i++) {
        //Configure a dHub channel
        chanId = dhub_config[i].chanId;
        dhub_channel_cfg(
            &pdhubHandle->dhub,                         /*! Handle to HDL_dhub */
            chanId,                                     /*! Channel ID in dHubReg */
            dhub_config[i].chanCmdBase,                 /*! Channel FIFO base address (byte) for cmdQ */
            dhub_config[i].chanDataBase,                /*! Channel FIFO base address (byte) for dataQ */
            dhub_config[i].chanCmdSize / cmdDiv,        /*! Channel FIFO depth for cmdQ (64-bit words) */
            dhub_config[i].chanDataSize / cmdDiv,       /*! Channel FIFO depth for dataQ (64-bit words) */
            dhub_config[i].chanMtuSize,                 /*! dHubChannel.CFG.MTU: 0/1/2 = 8/32/128 bytes */
            dhub_config[i].chanQos,                     /*! dHubChannel.CFG.QoS */
            dhub_config[i].chanSelfLoop,                /*! dHubChannel.CFG.selfLoop */
            dhub_config[i].chanEnable,                  /*! 0 = disable, 1 = enable */
            0,                                          /*! Reserved / unused */
            1                                           /*! Non-zero -> receive (addr, data) sequence
                                                            0 -> directly initialize dHub */
        );

        //setup interrupt for channel chanId
        //configure the semaphore depth to be 1
        semaphore_cfg(pSemHandle, chanId, 1, 0);
        semaphore_intr_enable(
            pSemHandle,          // semaphore handler
            chanId,
            0,                   // empty
            1,                   // full
            0,                   // almost_empty
            0,                   // almost_full
            cpuId                // CPU ID (0/1/2)
        );
    }
}
