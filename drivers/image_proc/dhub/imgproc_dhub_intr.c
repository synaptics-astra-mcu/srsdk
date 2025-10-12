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

#include "imgproc_dhub_intr.h"
#include "imgproc_api_dhub_config.h"
#include "imgproc_common.h"
#include "imgp_util.h"
#include "logger.h"

#ifndef bTST
#define bTST(x, b)                    (((x) >> (b)) & 1)
#endif

static int __attribute__((unused)) IMGP_DhubIntrGetNumFromBitMask(UINT32 bitMask) {
    int bitPos,n;
    int shiftMask = 0xFFFF;
    int shiftPos = 16;
    n = bitMask;
    bitPos = 0;

    while(shiftPos) {
        if(n&(shiftMask<<shiftPos)) {
            n>>=shiftPos;
            bitPos+=shiftPos;
        }
        shiftPos>>=1;
        shiftMask>>=shiftPos;
    }
    return bitPos;
}

void IMGP_DhubIntrAllDumpDhubStatus(HDL_dhub2d *pdhubHandle) {
	pdhubHandle = &IMGP_dhubHandle;
    IMGP_DHUB_CONTEXT_INFO *pCtxInfo = IMGP_GetDhubContextInfoByHandle(pdhubHandle);
    DHUB_channel_config *dhub_config;
    SIGN32 numOfChans;
    char *dhubName;
    char **chanName;
    char *notDefinedStr="-NA-";
    SIGN32 i;
    SIGN32 chanId;

    if(!pCtxInfo) {
        return;
    }

    dhub_config = pCtxInfo->pDhubConfig;
    numOfChans = pCtxInfo->numOfChans;
    dhubName = pCtxInfo->dhubName;
    chanName = pCtxInfo->chanName;

    IMGP_DBG_PRINT("DHUB: %s\n", dhubName?dhubName:notDefinedStr);
    IMGP_DBG_PRINT("%18s) \t:     chanId  Empty    Full     AlmostEmpty  AlmostFull\n", "Sl#(ChannelName       ");

    for (i = 0; i< numOfChans; i++) {
        chanId = dhub_config[i].chanId;
        IMGP_DBG_PRINT("%2d (%-18s) \t: %8X %8X %8X %8X     %8X\n", i, chanName?chanName[chanId]:notDefinedStr, chanId,
                        pCtxInfo->DhubChannelIntrCount[i][0], pCtxInfo->DhubChannelIntrCount[i][1], pCtxInfo->DhubChannelIntrCount[i][2], pCtxInfo->DhubChannelIntrCount[i][3]);
    }
}

void IMGP_DhubIntrEnable(HDL_dhub2d *pdhubHandle, int intr, int enable)
{
    HDL_semaphore *pSemHandle;

    //TODO: ethan remove
    LOG_DEBUG(LOG_MOD_CSI,"IMGP_DhubIntrEnable enable %d \n", enable);

	pdhubHandle = &IMGP_dhubHandle;
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
    semaphore_cfg(pSemHandle, intr, 1, 0);
    semaphore_clr_full(pSemHandle, intr);
    semaphore_intr_enable(pSemHandle, intr, 0, enable, 0, 0, 0);
}

void IMGP_DhubIntrAllEnable(HDL_dhub2d *pdhubHandle, int intr, int enableMask)
{
    HDL_semaphore *pSemHandle;
    int emptyFlag = IMGP_DHUB_CHAN_INTR_MASK_EMPTY_FLAG(enableMask);
    int fullFlag = IMGP_DHUB_CHAN_INTR_MASK_FULL_FLAG(enableMask);
    int almostEmptyFlag = IMGP_DHUB_CHAN_INTR_MASK_ALMOSTEMPTY_FLAG(enableMask);
    int almostFullFlag = IMGP_DHUB_CHAN_INTR_MASK_ALMOSTFULL_FLAG(enableMask);

	pdhubHandle = &IMGP_dhubHandle;
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
    semaphore_cfg(pSemHandle, intr, 1, 0);

    semaphore_clr_empty(pSemHandle, intr);
    semaphore_clr_full(pSemHandle, intr);
    semaphore_clr_almostEmpty(pSemHandle, intr);
    semaphore_clr_almostFull(pSemHandle, intr);

    semaphore_intr_enable(pSemHandle, intr, emptyFlag, fullFlag, almostEmptyFlag, almostFullFlag, 0);
}

int IMGP_DhubIntrAllCheckStatus(HDL_dhub2d *pdhubHandle, int intr) {
    UINT32 intrClearMask = 0;
    HDL_semaphore *pSemHandle;

	pdhubHandle = &IMGP_dhubHandle;
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
    if(semaphore_chk_full(pSemHandle, intr)) {
        semaphore_clr_full(pSemHandle, intr);
        intrClearMask |= IMGP_DHUB_CHAN_INTR_MASK_GETMASK( IMGP_DHUB_CHAN_INTR_MASK_FULL_NDX );
    }
    if(semaphore_chk_empty(pSemHandle, intr)) {
        semaphore_clr_empty(pSemHandle, intr);
        intrClearMask |= IMGP_DHUB_CHAN_INTR_MASK_GETMASK( IMGP_DHUB_CHAN_INTR_MASK_EMPTY_NDX );
    }
    if(semaphore_chk_almostEmpty(pSemHandle, intr)) {
        semaphore_clr_almostEmpty(pSemHandle, intr);
        intrClearMask |= IMGP_DHUB_CHAN_INTR_MASK_GETMASK( IMGP_DHUB_CHAN_INTR_MASK_ALMOSTEMPTY_NDX );
    }
    if(semaphore_chk_almostFull(pSemHandle, intr)) {
        semaphore_chk_almostFull(pSemHandle, intr);
        intrClearMask |= IMGP_DHUB_CHAN_INTR_MASK_GETMASK( IMGP_DHUB_CHAN_INTR_MASK_ALMOSTFULL_NDX );
    }

    return intrClearMask;
}

void IMGP_DhubIntrAllClearDhubStatus(HDL_dhub2d *pdhubHandle) {
	pdhubHandle = &IMGP_dhubHandle;
    IMGP_DHUB_CONTEXT_INFO *pCtxInfo = IMGP_GetDhubContextInfoByHandle(pdhubHandle);
    int i, j, chanId, intr;

    HDL_semaphore *pSemHandle;
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);

    if(pCtxInfo) {
        for (i = 0; i< pCtxInfo->numOfChans; i++) {
            chanId = pCtxInfo->pDhubConfig[i].chanId;
            intr = chanId;
            semaphore_clr_empty(pSemHandle, intr);
            semaphore_clr_full(pSemHandle, intr);
            semaphore_clr_almostEmpty(pSemHandle, intr);
            semaphore_clr_almostFull(pSemHandle, intr);

            for(j=0;j<4;j++) {
                pCtxInfo->DhubChannelIntrCount[i][j] = 0;
            }
        }
    }
}

void IMGP_DhubIntrAllUpdateDhubStatus(HDL_dhub2d *pdhubHandle) {
	pdhubHandle = &IMGP_dhubHandle;
    IMGP_DHUB_CONTEXT_INFO *pCtxInfo = IMGP_GetDhubContextInfoByHandle(pdhubHandle);
    int i, j, chanId, clearStatus;

    if(pCtxInfo) {
        for (i = 0; i< pCtxInfo->numOfChans; i++) {
            chanId = pCtxInfo->pDhubConfig[i].chanId;
            clearStatus = IMGP_DhubIntrAllCheckStatus(pdhubHandle, chanId);
            for(j=0;j<4;j++) {
                if(clearStatus&(IMGP_DHUB_CHAN_INTR_MASK_GETMASK(j))) {
                    pCtxInfo->DhubChannelIntrCount[i][j]++;
                }
            }
        }
    }
}

void IMGP_DhubIntrAllIterator(IMGP_DhubIntrAllFunc dhubIntrAllFunc) {
    int ndx = 0;

    while(1) {
        IMGP_DHUB_CONTEXT_INFO *pCtxInfo = IMGP_GetDhubContextInfo(ndx);
        if(pCtxInfo) {
           dhubIntrAllFunc(pCtxInfo->pDhubHandle);
           ndx++;
        } else {
            break;
        }
    }

}

void IMGP_DhubIntrAllUpdateStatus(void) {
    IMGP_DhubIntrAllIterator(IMGP_DhubIntrAllUpdateDhubStatus);
}

void IMGP_DhubIntrAllClearStatus(void) {
    IMGP_DhubIntrAllIterator(IMGP_DhubIntrAllClearDhubStatus);
}

void IMGP_DhubIntrAllDumpStatus(void) {
    IMGP_DhubIntrAllIterator(IMGP_DhubIntrAllDumpDhubStatus);
}

int IMGP_DhubIntrCheckStatus(HDL_dhub2d *pdhubHandle, int intr) {
    UINT32 instat, intr_status = 0;
    HDL_semaphore *pSemHandle;

	pdhubHandle = &IMGP_dhubHandle;
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
    instat = semaphore_chk_full(pSemHandle, -1);

    if (bTST(instat, intr)){
        semaphore_pop(pSemHandle, intr, 1);
        semaphore_clr_full(pSemHandle, intr);
        intr_status = 1;
    }
    return intr_status;
}

void IMGP_DhubIntrRegisterHandler(HDL_dhub2d *pdhubHandle, int intr, void *pArgs, IMGP_DHUB_INTR_HANDLER intrHandler) {
	pdhubHandle = &IMGP_dhubHandle;

    IMGP_DHUB_CONTEXT_INFO *pCtxInfo = IMGP_GetDhubContextInfoByHandle(pdhubHandle);
    int intrNum = intr;

    if(pCtxInfo && (intrNum < IMGP_DHUB_INTR_HANDLER_MAX)) {
        pCtxInfo->pIntrHandler[intrNum] = intrHandler;
        pCtxInfo->pIntrHandlerArgs[intrNum] = pArgs;
    }
    IMGP_DhubIntrEnable(pdhubHandle, intr,  (intrHandler==NULL)?0:1);
}

void IMGP_DhubIntrHandler(HDL_dhub2d *pdhubHandle, UINT32 instat,HDL_dhub2d *pdhubHandle1,UINT32 instat1) {
    IMGP_DHUB_CONTEXT_INFO *pCtxInfo = IMGP_GetDhubContextInfoByHandle(pdhubHandle);
    HDL_semaphore *pSemHandle;
    static int optimizedLog=0;
    int intrNum = 0;

    if(!instat) {
        pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
        if(pSemHandle) {
            instat = semaphore_chk_full(pSemHandle, -1);
        }
    }

    if(optimizedLog) {
        IMGP_DEBUG_LOG_DHUB(":START:[%x:%x]\n", instat, instat1);
    } else {
        IMGP_DEBUG_LOG_DHUB(":START: %s[%p:%x] debugFlag:%x \n", pCtxInfo->dhubName, pSemHandle, instat, g_ispssDhubContext.clearAfterIntHandlerFlag);
    }

    if(_IS_IMGP_DEBUG_LATE_INTR_CLEAR()) {
        while(instat) {
            UINT32 intrMaskId = 0x1<<intrNum;

            if(instat&(intrMaskId)) {
                if(pCtxInfo->pIntrHandler[intrNum]) {
                    IMGP_DEBUG_LOG_DHUB("Invoke_Handler:%s:%x|%s:\n", pCtxInfo->dhubName, intrNum, pCtxInfo->intrName[intrNum]);
                    (*pCtxInfo->pIntrHandler[intrNum])(intrNum, pCtxInfo->pIntrHandlerArgs[intrNum]);
                }
                IMGP_DEBUG_LOG_DHUB("Clear_Intr:%s:%x|%s:\n", pCtxInfo->dhubName, intrNum, pCtxInfo->intrName[intrNum]);
                //Clear interrupt after handling
                instat&=~(intrMaskId);
                semaphore_pop(pSemHandle, intrNum, 1);
                semaphore_clr_full(pSemHandle, intrNum);
            }
            intrNum++;
        }
    } else {
        while(instat) {
            UINT32 intrMaskId = 0x1<<intrNum;

            if(instat&(intrMaskId)) {
                //if(intrNum == 26)
                  //  LOG_DEBUG(LOG_MOD_CSI,"Intr:%p|%s:|semstat:%p\n", intrNum, pCtxInfo->intrName[intrNum],instat);
              
                //Clear interrupt before handling
                instat&=~(intrMaskId);
                semaphore_pop(pSemHandle, intrNum, 1);
                semaphore_clr_full(pSemHandle, intrNum);
                if(pCtxInfo->pIntrHandler[intrNum]) {
                    IMGP_DEBUG_LOG_DHUB("Invoke_Handler:%s:%x|%s:\n", pCtxInfo->dhubName, intrNum, pCtxInfo->intrName[intrNum]);
                    (*pCtxInfo->pIntrHandler[intrNum])(intrNum, pCtxInfo->pIntrHandlerArgs[intrNum]);
                }
            }
            intrNum++;
        }
    }

    if(optimizedLog) {
        IMGP_DEBUG_LOG_DHUB(":END:[%x:%x]\n", instat, instat1);
    } else {
        optimizedLog = 1;
        IMGP_DEBUG_LOG_DHUB(":END: %s[%p:%x] \n", pCtxInfo->dhubName, pSemHandle, instat);
    }
}

void IMGP_DhubIntrLogToReg(int module) {
    static int show_reg_addr = 0;
    UINT32 RegAddr = 0;

    if(!show_reg_addr) {
        show_reg_addr = 1;
        LOG_DEBUG(LOG_MOD_CSI,"IMGP Debug Reg Address = %x, Variable Addr = %x/%x\n",RegAddr, (unsigned int)&g_ispssDhubContext.debugLogReg,(unsigned int)g_ispssDhubContext.debugLogMod);
    }
    if(g_ispssDhubContext.clearAfterIntHandlerFlag != show_reg_addr) {
       show_reg_addr = g_ispssDhubContext.clearAfterIntHandlerFlag;
       LOG_DEBUG(LOG_MOD_CSI,"DebugFlag changed : %x\n", g_ispssDhubContext.clearAfterIntHandlerFlag);
    }

    if(_IS_IMGP_DEBUG_LOG_REG_ENABLE(module)) {
        int msbBitPos, lsbBitPos;
        //Bitspositions: <15-12><11-8><7-4><3-0>
        msbBitPos = ((module+1)*4);
        lsbBitPos = msbBitPos-4;
        msbBitPos -= 1;
        _BFSET_(g_ispssDhubContext.debugLogReg, msbBitPos, lsbBitPos, g_ispssDhubContext.debugLogMod[module]);
        if(RegAddr) {
            IMGP_REG_WRITE32(RegAddr, g_ispssDhubContext.debugLogReg);
        }
        g_ispssDhubContext.debugLogMod[module] = (g_ispssDhubContext.debugLogMod[module]+1)&0xF;
    }
}
