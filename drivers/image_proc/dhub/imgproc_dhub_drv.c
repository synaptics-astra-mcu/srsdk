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

#include "imgproc_api_dhub_config.h"
#include "imgproc_common.h"

IMGP_DHUB_CONTEXT g_ispssDhubContext;
static int g_ispssDhubCtxInitialized = 0;

void IMGP_InitDhubContext(UNSG32 bcmDhubType, UNSG32 bcmBaseAddr, UNSG32 bcmDummyRegAddr)
{
    if(!g_ispssDhubCtxInitialized) {
        g_ispssDhubContext.bcmDhubType = bcmDhubType;
        g_ispssDhubContext.bcmBaseAddr = bcmBaseAddr;
        g_ispssDhubContext.bcmDummyRegAddr = bcmDummyRegAddr;
        g_ispssDhubContext.dhubContextCount = 0;
        g_ispssDhubCtxInitialized = 1;
    }
}

void IMGP_ConfigDhubContext(UNSG32 clearAfterIntHandlerFlag)
{
    g_ispssDhubContext.clearAfterIntHandlerFlag = clearAfterIntHandlerFlag;
}

DHUB_channel_config* IMGP_GetDhubConfig(HDL_dhub2d *pDhubHandle)
{
    int i;
    int nCtx = g_ispssDhubContext.dhubContextCount;
    DHUB_channel_config *pDhubConfigLocal = NULL;

    for(i=0;i<nCtx;i++) {
        if( g_ispssDhubContext.contextInfo[i].pDhubHandle == pDhubHandle ) {
            pDhubConfigLocal = g_ispssDhubContext.contextInfo[i].pDhubConfig;
            break;
        }
    }

    return pDhubConfigLocal;
}

UINT32 IMGP_AddDhubContextInfo(IMGP_DHUB_CONTEXT_INFO *contextInfo)
{
    int nCtx = g_ispssDhubContext.dhubContextCount;
    DHUB_channel_config *pDhubConfigLocal = IMGP_GetDhubConfig(contextInfo->pDhubHandle);
    if((pDhubConfigLocal == NULL) && (nCtx < IMGP_DHUB_CONTEXT_INFO_MAX)) {
    	memcpy(&g_ispssDhubContext.contextInfo[nCtx], contextInfo, sizeof(IMGP_DHUB_CONTEXT_INFO));
    	pDhubConfigLocal = contextInfo->pDhubConfig;
        g_ispssDhubContext.dhubContextCount++;
    }
    return (pDhubConfigLocal!=NULL);
}


IMGP_DHUB_CONTEXT_INFO* IMGP_GetDhubContextInfo(int nCtx)
{
    IMGP_DHUB_CONTEXT_INFO *pCtxInfo = NULL;

    if(nCtx<g_ispssDhubContext.dhubContextCount) {
        pCtxInfo = &g_ispssDhubContext.contextInfo[nCtx];
    }

    return pCtxInfo;
}

IMGP_DHUB_CONTEXT_INFO* IMGP_GetDhubContextInfoByHandle(HDL_dhub2d *pDhubHandle)
{
    IMGP_DHUB_CONTEXT_INFO *pCtxInfo = NULL;
    int i;
    int nCtx = g_ispssDhubContext.dhubContextCount;

    for(i=0;i<nCtx;i++) {
        if( g_ispssDhubContext.contextInfo[i].pDhubHandle == pDhubHandle ) {
            pCtxInfo = &g_ispssDhubContext.contextInfo[i];
            break;
        }
    }

    return pCtxInfo;
}

UNSG32 IMGP_GetBcmDhubType(void)
{
    return g_ispssDhubContext.bcmDhubType;
}

UNSG32 IMGP_GetBcmBaseAddr(void)
{
    return g_ispssDhubContext.bcmBaseAddr;
}

UNSG32 IMGP_GetBcmDummyRegAddr(void)
{
    return g_ispssDhubContext.bcmDummyRegAddr;
}

#if (CONFIG_MODULE_IMAGEPROC_USE_LOCAL_DHUB_DRIVER==1)

UNSG32 getBcmDhubType(void)
{
    return IMGP_GetBcmDhubType();
}

UNSG32 getBcmBaseAddr(void)
{
    return IMGP_GetBcmBaseAddr();
}

UNSG32 getBcmDummyRegAddr(void)
{
    return IMGP_GetBcmDummyRegAddr();
}

/******************************************************************************************************************
 *      Function: GetChannelInfo
 *      Description: Get the Dhub configuration of requested channel.
 *      Parameter : pdhubHandle ----- pointer to 2D dhubHandle
 *             IChannel        ----- Channel of the dhub
 *             cfg        ----- Configuration need to be updated here.
 *      Return:  0     ----    Success
******************************************************************************************************************/
int getDhubChannelInfo(HDL_dhub2d *pdhubHandle, SIGN32 IChannel, T32dHubChannel_CFG *cfg)
{
   int retVal = 0;
   DHUB_channel_config *dhub_config = IMGP_GetDhubConfig(pdhubHandle);
    //Get the Dhub Config array from the received handle
   if(dhub_config)
   {
        //Update the MTU, QOS and self loop paramteres.
       cfg->uCFG_MTU = dhub_config[IChannel].chanMtuSize;
       cfg->uCFG_QoS =  dhub_config[IChannel].chanQos;
       cfg->uCFG_selfLoop = dhub_config[IChannel].chanSelfLoop;
    } else {
        retVal = 1;
    }

   return retVal;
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
    UNSG32    cmdID = dhub_id2hbo_cmdQ(id);
    UNSG32    dataID = dhub_id2hbo_data(id);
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

#endif //CONFIG_MODULE_IMAGEPROC_USE_LOCAL_DHUB_DRIVER

/* To set mtu size and inverse mode  for each a given channel */
int IMGP_SetDhubChannelCfg(IMGP_DHUB_CFG_2NDDMA_PARAM *pstCfg2NDDMAParam, INT dmaId, SIGN32 mtuByte)
{
    HDL_dhub *dhub = (HDL_dhub *)&pstCfg2NDDMAParam->pdhubHandle->dhub;
    UINT32 RegAddr;
    T32dHubChannel_CFG  cfg;
    DHUB_channel_config *dhub_config = NULL;

    //Get the Dhub Config array from the received handle
    if(pstCfg2NDDMAParam->pdhubHandle == &IMGP_dhubHandle) { // TODO: ethan uninitialize
        dhub_config = IMGP_config;

		switch(mtuByte)
		{
			case dHubChannel_CFG_MTU_8byte  : dhub->MTUb[dmaId] = 3; break;
			case dHubChannel_CFG_MTU_32byte : dhub->MTUb[dmaId] = 5; break;
			case dHubChannel_CFG_MTU_128byte: dhub->MTUb[dmaId] = 7; break;
			case dHubChannel_CFG_MTU_4096byte : dhub->MTUb[dmaId] = 12; break;
		}
		cfg.u32 = 0;
		cfg.uCFG_MTU = mtuByte;
		cfg.uCFG_QoS = dhub_config[dmaId].chanQos;
		cfg.uCFG_selfLoop = dhub_config[dmaId].chanSelfLoop;
		switch(pstCfg2NDDMAParam->chan_param.uchInverseScanMode)
		{
			case 0:
				//Normal Scanning
				cfg.uCFG_hScan = 0; cfg.uCFG_vScan = 0;
				break;
			case 1:
				//Only H inverse scan
				cfg.uCFG_hScan = 1;
				cfg.uCFG_vScan = 0;
				break;
			case 2:
				//Only V inverse Scan
				cfg.uCFG_hScan = 0;
				cfg.uCFG_vScan = 1;
				break;
			case 3:
				//Both HV inverse
				cfg.uCFG_hScan = 1; cfg.uCFG_vScan = 1;
				break;
			default :
				return SYNA_IMGP_EBADPARAM;
		}
		RegAddr = dhub->ra + RA_dHubReg_ARR + dmaId*sizeof(SIE_dHubChannel);
		IMGP_BCMBUF_Write(pstCfg2NDDMAParam->pBcmBuf, RegAddr, cfg.u32);
		dhub_config[dmaId].chanMtuSize = mtuByte;
    }

    return SYNA_IMGP_OK;
}

/* calculate 2NDDMA params to support IMGP_DBUB_BURST_OPT */
UNSG32 IMGP_DhubCfg2NDDMA(IMGP_DHUB_CFG_2NDDMA_PARAM *pstCfg2NDDMAParam)
{
    SIGN32 burst = 0, step1 = 0, size1 = 0, step2 = 0, size2 = 0;
    //SIGN32 mtu = 0; // TODO: ethan
    UNSG32 RetVal;
    INT    *CfgQ;

    burst = pstCfg2NDDMAParam->width;
    step1 = pstCfg2NDDMAParam->width;
    size1 = 1;
    //mtu   = dHubChannel_CFG_MTU_256byte;

    step2 = pstCfg2NDDMAParam->stride;

    size2 = pstCfg2NDDMAParam->height;
    //printf("Addr = 0x%x, burst %d, step1 %d, size1 %d, step2 %d, size2 %d, mtrREn:%d, dhubId:%d, dmaId:%d, chkSemId:%d, updSemId:%d \n", pstCfg2NDDMAParam->addr, burst, step1, size1, step2, size2,pstCfg2NDDMAParam->mtrREn,pstCfg2NDDMAParam->dhubId, pstCfg2NDDMAParam->dmaId,pstCfg2NDDMAParam->chkSemId, pstCfg2NDDMAParam->updSemId);
    CfgQ = pstCfg2NDDMAParam->cfgQ;
    if ( pstCfg2NDDMAParam->dmaId == pstCfg2NDDMAParam->chan_param.channelDmaId[0] )
       pstCfg2NDDMAParam->chan_param.last_frame_addrY =  (UNSG32)(CfgQ +2);
    if ( pstCfg2NDDMAParam->dmaId == pstCfg2NDDMAParam->chan_param.channelDmaId[1])
       pstCfg2NDDMAParam->chan_param.last_frame_addrUV =  (UNSG32)(CfgQ +2);
    else
       pstCfg2NDDMAParam->chan_param.last_frame_addrUV = NULL;
    RetVal =  START_2NDDMA(pstCfg2NDDMAParam->dhubId, pstCfg2NDDMAParam->dmaId, pstCfg2NDDMAParam->addr, burst, step1, size1, step2, size2, (T64b*)pstCfg2NDDMAParam->cfgQ);

    return RetVal;
}

/* To set QoS for each channel in given dhub */
int IMGP_UpdateDhubChannelCfg(HDL_dhub2d *pdhubHandle, int qosMask)
{
    DHUB_channel_config *dhub_config;
    int i, nChan = 0;

    //Get the Dhub Config array from the received handle
    if(pdhubHandle == &IMGP_dhubHandle) {
        dhub_config = IMGP_config;
        nChan = IMGP_NUM_OF_CHANNELS;

        for(i=0;i<nChan;i++) {	//TODO: ethan changed
               dhub_config[i].chanQos = (qosMask & (1<<i))?1:0;
           }
    }



    return SYNA_IMGP_OK;
}

void IMGP_DhubContext_Deinit(void)
{
	g_ispssDhubCtxInitialized = 0;
}
