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

#include "dhub_drv.h"

#include <string.h>

DHUB_CONTEXT g_dhubContext;
static int g_dhubCtxInitialized = 0;

void DHUB_InitContext(UNSG32 bcmDhubType, UNSG32 bcmBaseAddr, UNSG32 bcmDummyRegAddr)
{
    if (!g_dhubCtxInitialized) {
        g_dhubContext.bcmDhubType = bcmDhubType;
        g_dhubContext.bcmBaseAddr = bcmBaseAddr;
        g_dhubContext.bcmDummyRegAddr = bcmDummyRegAddr;
        g_dhubContext.dhubContextCount = 0;
        g_dhubCtxInitialized = 1;
    }
}

void DHUB_ConfigContext(UNSG32 clearAfterIntHandlerFlag)
{
    g_dhubContext.clearAfterIntHandlerFlag = clearAfterIntHandlerFlag;
}

DHUB_channel_config* DHUB_GetConfig(HDL_dhub2d *pDhubHandle)
{
    int i;
    int nCtx = g_dhubContext.dhubContextCount;
    DHUB_channel_config *pDhubConfigLocal = NULL;

    for (i = 0; i < nCtx; i++) {
        if (g_dhubContext.contextInfo[i].pDhubHandle == pDhubHandle) {
            pDhubConfigLocal = g_dhubContext.contextInfo[i].pDhubConfig;
            break;
        }
    }

    return pDhubConfigLocal;
}

UNSG32 DHUB_AddContextInfo(DHUB_CONTEXT_INFO *contextInfo)
{
    int nCtx = g_dhubContext.dhubContextCount;
    DHUB_channel_config *pDhubConfigLocal = DHUB_GetConfig(contextInfo->pDhubHandle);

    if ((pDhubConfigLocal == NULL) && (nCtx < DHUB_CONTEXT_INFO_MAX)) {
        memcpy(&g_dhubContext.contextInfo[nCtx], contextInfo, sizeof(DHUB_CONTEXT_INFO));
        pDhubConfigLocal = contextInfo->pDhubConfig;
        g_dhubContext.dhubContextCount++;
    }

    return (pDhubConfigLocal != NULL);
}

DHUB_CONTEXT_INFO* DHUB_GetContextInfo(int nCtx)
{
    DHUB_CONTEXT_INFO *pCtxInfo = NULL;

    if (nCtx < g_dhubContext.dhubContextCount) {
        pCtxInfo = &g_dhubContext.contextInfo[nCtx];
    }

    return pCtxInfo;
}

DHUB_CONTEXT_INFO* DHUB_GetContextInfoByHandle(HDL_dhub2d *pDhubHandle)
{
    DHUB_CONTEXT_INFO *pCtxInfo = NULL;
    int i;
    int nCtx = g_dhubContext.dhubContextCount;

    for (i = 0; i < nCtx; i++) {
        if (g_dhubContext.contextInfo[i].pDhubHandle == pDhubHandle) {
            pCtxInfo = &g_dhubContext.contextInfo[i];
            break;
        }
    }

    return pCtxInfo;
}

UNSG32 DHUB_GetBcmDhubType(void)
{
    return g_dhubContext.bcmDhubType;
}

UNSG32 DHUB_GetBcmBaseAddr(void)
{
    return g_dhubContext.bcmBaseAddr;
}

UNSG32 DHUB_GetBcmDummyRegAddr(void)
{
    return g_dhubContext.bcmDummyRegAddr;
}

UNSG32 getBcmDhubType(void)
{
    return DHUB_GetBcmDhubType();
}

UNSG32 getBcmBaseAddr(void)
{
    return DHUB_GetBcmBaseAddr();
}

UNSG32 getBcmDummyRegAddr(void)
{
    return DHUB_GetBcmDummyRegAddr();
}

/******************************************************************************************************************
 *    Function: DhubChannelClear
 *    Description: Clear corresponding DHUB channel.
 *    Parameter:    hdl  ---------- handle to HDL_dhub
 *            id   ---------- channel ID in dHubReg
 *            cfgQ ---------- pass null to directly init dhub, or pass non-zero to receive programming
 *                    sequence in (adr, data) pairs
 *    Return:        void
******************************************************************************************************************/
void DhubChannelClear(void *hdl, SIGN32 id, T64b cfgQ[])
{
    UNSG32 cmdID = dhub_id2hbo_cmdQ(id);
    UNSG32 dataID = dhub_id2hbo_data(id);
    HDL_dhub *dhub = (HDL_dhub *)hdl;
    HDL_hbo *hbo = &(dhub->hbo);

    /* 1.Software stops the command queue in HBO (please refer to HBO.sxw for details) */
    hbo_queue_enable(hbo, cmdID, 0, cfgQ);
    /* 2.Software stops the channel in dHub by writing zero to  dHubChannel.START.EN */
    dhub_channel_enable(dhub, id, 0, cfgQ);
    /* 3.Software clears the channel in dHub by writing one to  dHubChannel.CLEAR.EN */
    dhub_channel_clear(dhub, id);
    /* 4.Software waits for the register bits dHubChannel.PENDING.ST and dHubChannel.BUSY.ST to be 0 */
    dhub_channel_clear_done(dhub, id);
    /* 5.Software stops and clears the command queue */
    hbo_queue_enable(hbo, cmdID, 0, cfgQ);
    hbo_queue_clear(hbo, cmdID);
    /* 6.Software wait for the corresponding busy bit to be 0 */
    hbo_queue_clear_done(hbo, cmdID);
    /* 7.Software stops and clears the data queue */
    hbo_queue_enable(hbo, dataID, 0, cfgQ);
    hbo_queue_clear(hbo, dataID);
    /* 8.Software wait for the corresponding data Q busy bit to be 0 */
    hbo_queue_clear_done(hbo, dataID);
    /* 9.Software enable dHub and HBO */
    dhub_channel_enable(dhub, id, 1, cfgQ);
    hbo_queue_enable(hbo, cmdID, 1, cfgQ);
    hbo_queue_enable(hbo, dataID, 1, cfgQ);
}

/******************************************************************************************************************
 *      Function: DHUB_GetChannelInfo
 *      Description: Get the Dhub configuration of requested channel.
 *      Parameter : pdhubHandle ----- pointer to 2D dhubHandle
 *             IChannel        ----- Channel of the dhub
 *             cfg        ----- Configuration need to be updated here.
 *      Return:  0     ----    Success
******************************************************************************************************************/
int DHUB_GetChannelInfo(HDL_dhub2d *pdhubHandle, SIGN32 IChannel, T32dHubChannel_CFG *cfg)
{
    int retVal = 0;
    DHUB_channel_config *dhub_config = DHUB_GetConfig(pdhubHandle);

    //Get the Dhub Config array from the received handle
    if (dhub_config) {
        //Update the MTU, QOS and self loop paramteres.
        cfg->uCFG_MTU = dhub_config[IChannel].chanMtuSize;
        cfg->uCFG_QoS = dhub_config[IChannel].chanQos;
        cfg->uCFG_selfLoop = dhub_config[IChannel].chanSelfLoop;
    } else {
        retVal = 1;
    }

    return retVal;
}

void DHUB_Context_Deinit(void)
{
    g_dhubCtxInitialized = 0;
}
