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

#ifndef  __IMGP_DHUB_DRV_H__
#define  __IMGP_DHUB_DRV_H__

#include "imgproc_errorno.h"
//#include "imgproc_common.h"
#include "sr100_memmap.h"
#include "imageProcDhub.h"
#include "imgproc_api_dhub.h"
#include "imgproc_bcmbuf.h"

#define IMGP_DBUB_BURST_OPT (256)

#define IMGP_DHUB_CONTEXT_INFO_MAX  10
#define IMGP_DHUB_INTR_HANDLER_MAX  32

typedef int (*IMGP_DHUB_INTR_HANDLER)(UNSG32 intrNum, void *pArgs);

typedef enum IMGP_DHUB_128bBCM_TYPE_s {
    IMGP_DHUB_128bBCM_TYPE_64b,
    IMGP_DHUB_128bBCM_TYPE_128b,
}IMGP_DHUB_128bBCM_TYPE;

typedef struct IMGP_DHUB_CFG_2NDDMA_CHANNEL_PARAM_s
{
    //path/channel related information
    SIGN32 uchInverseScanMode;
    //Y & UV channel ID - R0, R1
    int channelDmaId[2];
    int m_mtrR__en;

    /* Output params */
    //BCM buffer address at which Y & UV start address is stored. Used for early push
    UNSG32 last_frame_addrY;
    UNSG32 last_frame_addrUV;

    //MTR/Virtual stride computed for given i/p DMA stride
    int m_mtrR_updSemId_Y;
    int m_mtrR_updSemId_UV;
}IMGP_DHUB_CFG_2NDDMA_CHANNEL_PARAM;

typedef struct IMGP_DHUB_CFG_2NDDMA_FRAME_PARAM_s
{
    //frame buffer related information
    int m_is_compressed;

    //input DMA stride
    int m_buf_stride;
    int m_buf_stride_UV;
}IMGP_DHUB_CFG_2NDDMA_FRAME_PARAM;

typedef struct IMGP_DHUB_CFG_2NDDMA_PARAM_s
{
    /* Input params */
    int dhubId;
    HDL_dhub2d *pdhubHandle;
    BCMBUF *pBcmBuf;
    int dmaId;
    UNSG32 addr;
    SIGN32 width; /* Number of bytes in a line or tile line */
    SIGN32 stride; /* Number of bytes in a line or tile line */
    SIGN32 height; /* Number of lines or tile lines */
    int *cfgQ;
    int mtrREn;
    int updSemId;
    int chkSemId;

    IMGP_DHUB_CFG_2NDDMA_CHANNEL_PARAM chan_param;
    IMGP_DHUB_CFG_2NDDMA_FRAME_PARAM frame_param;
}IMGP_DHUB_CFG_2NDDMA_PARAM;

typedef struct DHUB_channel_config {
    SIGN32 chanId;
    UNSG32 chanCmdBase;
    UNSG32 chanDataBase;
    SIGN32 chanCmdSize;
    SIGN32 chanDataSize;
    SIGN32 chanMtuSize;
    SIGN32 chanQos;
    SIGN32 chanSelfLoop;
    SIGN32 chanEnable;
    SIGN32 chanAxQosLO;
    SIGN32 chanAxQosHI;
} DHUB_channel_config;

typedef enum {
    DHUB_TYPE_64BIT = 0,
    DHUB_TYPE_128BIT
}DHUB_TYPE;

typedef struct IMGP_DHUB_CONTEXT_INFO_s {
    UNSG32 dHubBaseAddr;
    UNSG32 hboSramAddr;
    SIGN32 numOfChans;
    DHUB_TYPE dHubType;
    HDL_dhub2d *pDhubHandle;
    DHUB_channel_config *pDhubConfig;
    int DhubChannelIntrCount[IMGP_DHUB_INTR_HANDLER_MAX][4];
    IMGP_DHUB_INTR_HANDLER pIntrHandler[IMGP_DHUB_INTR_HANDLER_MAX];
    void *pIntrHandlerArgs[IMGP_DHUB_INTR_HANDLER_MAX];
    char *dhubName;
    char **chanName;
    char **intrName;
} IMGP_DHUB_CONTEXT_INFO;

typedef struct IMGP_DHUB_CONTEXT_s {
    IMGP_DHUB_CONTEXT_INFO contextInfo[IMGP_DHUB_CONTEXT_INFO_MAX];
    UNSG32 dhubContextCount;
    UNSG32 bcmDhubType;         //0:64b, 1:128b(Add filler to MSB-64b as they are ignored)
    UNSG32 bcmBaseAddr;         //Base address of the BCM register space
    UNSG32 bcmDummyRegAddr;     //Dummy register write to add for odd size BCM buffer
    UNSG32 clearAfterIntHandlerFlag;     //1: clear dhub interrupt after interrupt handling otherwise clear it before handling interrupt
    UNSG32 debugLogReg;         //Register holding the debug information of multiple modules
    UNSG32 debugLogMod[32];       //debug information of each of the modules
} IMGP_DHUB_CONTEXT;

extern IMGP_DHUB_CONTEXT g_ispssDhubContext;

void IMGP_InitDhubContext(UNSG32 bcmDhubType, UNSG32 bcmBaseAddr, UNSG32 bcmDummyRegAddr);
void IMGP_DhubContext_Deinit(void);
void IMGP_ConfigDhubContext(UNSG32 clearAfterIntHandlerFlag);
UINT32 IMGP_AddDhubContextInfo(IMGP_DHUB_CONTEXT_INFO *contextInfo);
DHUB_channel_config* IMGP_GetDhubConfig(HDL_dhub2d *pDhubHandle);
UNSG32 IMGP_GetBcmDhubType(void);
UNSG32 IMGP_GetBcmBaseAddr(void);
UNSG32 IMGP_GetBcmDummyRegAddr(void);
IMGP_DHUB_CONTEXT_INFO* IMGP_GetDhubContextInfo(int nCtx);
IMGP_DHUB_CONTEXT_INFO* IMGP_GetDhubContextInfoByHandle(HDL_dhub2d *pDhubHandle);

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

void DhubChannelClear(void *hdl, SIGN32 id, T64b cfgQ[]);

UNSG32 getBcmDhubType(void);
UNSG32 getBcmBaseAddr(void);
UNSG32 getBcmDummyRegAddr(void);
int getDhubChannelInfo(HDL_dhub2d *pdhubHandle, SIGN32 IChannel, T32dHubChannel_CFG *cfg);

UINT32 IMGP_MtrR_ConfigStride(UINT8 *semId, UINT32 stride);
int IMGP_SetDhubChannelCfg(IMGP_DHUB_CFG_2NDDMA_PARAM *pstCfg2NDDMAParam, INT dmaId, SIGN32 mtuByte);
UNSG32 IMGP_DhubCfg2NDDMA(IMGP_DHUB_CFG_2NDDMA_PARAM *pstCfg2NDDMAParam);
int IMGP_ConfigDecompression(IMGP_DHUB_CFG_2NDDMA_PARAM *pstCfg2NDDMAParam);
int IMGP_UpdateDhubChannelCfg(HDL_dhub2d *pdhubHandle, int qosMask);
void IMGP_UpdateDhubChannelSize(int format);
#endif // __IMGP_DHUB_DRV_H__
