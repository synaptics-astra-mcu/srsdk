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

#ifndef __DHUB_DRV_H__
#define __DHUB_DRV_H__

#include "ctypes.h"
#include "dhub.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DHUB_CONTEXT_INFO_MAX  10
#define DHUB_INTR_HANDLER_MAX  32

typedef int (*DHUB_INTR_HANDLER)(UNSG32 intrNum, void *pArgs);

typedef enum DHUB_128bBCM_TYPE_s {
    DHUB_128bBCM_TYPE_64b,
    DHUB_128bBCM_TYPE_128b,
} DHUB_128bBCM_TYPE;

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
} DHUB_TYPE;

typedef struct DHUB_CONTEXT_INFO_s {
    UNSG32 dHubBaseAddr;
    UNSG32 hboSramAddr;
    SIGN32 numOfChans;
    DHUB_TYPE dHubType;
    HDL_dhub2d *pDhubHandle;
    DHUB_channel_config *pDhubConfig;
    int DhubChannelIntrCount[DHUB_INTR_HANDLER_MAX][4];
    DHUB_INTR_HANDLER pIntrHandler[DHUB_INTR_HANDLER_MAX];
    void *pIntrHandlerArgs[DHUB_INTR_HANDLER_MAX];
    char *dhubName;
    char **chanName;
    char **intrName;
} DHUB_CONTEXT_INFO;

typedef struct DHUB_CONTEXT_s {
    DHUB_CONTEXT_INFO contextInfo[DHUB_CONTEXT_INFO_MAX];
    UNSG32 dhubContextCount;
    UNSG32 bcmDhubType;         //0:64b, 1:128b(Add filler to MSB-64b as they are ignored)
    UNSG32 bcmBaseAddr;         //Base address of the BCM register space
    UNSG32 bcmDummyRegAddr;     //Dummy register write to add for odd size BCM buffer
    UNSG32 clearAfterIntHandlerFlag;     //1: clear dhub interrupt after interrupt handling otherwise clear it before handling interrupt
    UNSG32 debugLogReg;         //Register holding the debug information of multiple modules
    UNSG32 debugLogMod[32];       //debug information of each of the modules
} DHUB_CONTEXT;

extern DHUB_CONTEXT g_dhubContext;

void DHUB_InitContext(UNSG32 bcmDhubType, UNSG32 bcmBaseAddr, UNSG32 bcmDummyRegAddr);
void DHUB_Context_Deinit(void);
void DHUB_ConfigContext(UNSG32 clearAfterIntHandlerFlag);
UNSG32 DHUB_AddContextInfo(DHUB_CONTEXT_INFO *contextInfo);
DHUB_channel_config* DHUB_GetConfig(HDL_dhub2d *pDhubHandle);
UNSG32 DHUB_GetBcmDhubType(void);
UNSG32 DHUB_GetBcmBaseAddr(void);
UNSG32 DHUB_GetBcmDummyRegAddr(void);
DHUB_CONTEXT_INFO* DHUB_GetContextInfo(int nCtx);
DHUB_CONTEXT_INFO* DHUB_GetContextInfoByHandle(HDL_dhub2d *pDhubHandle);

void DhubChannelClear(void *hdl, SIGN32 id, T64b cfgQ[]);
int DHUB_GetChannelInfo(HDL_dhub2d *pdhubHandle, SIGN32 IChannel, T32dHubChannel_CFG *cfg);

UNSG32 getBcmDhubType(void);
UNSG32 getBcmBaseAddr(void);
UNSG32 getBcmDummyRegAddr(void);

#ifdef __cplusplus
}
#endif

#endif // __DHUB_DRV_H__
