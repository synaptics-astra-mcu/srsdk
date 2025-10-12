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

/// @file imgproc_bcmbuf_debug.c 
#include "../bcm/include/imgproc_bcmbuf.h"
#include "com_type.h"
#include "imageProcDhub.h"
#include "../dhub/include/imgproc_api_dhub.h"
#include "../util/shm/include/imgproc_shm.h"
#include "../util/include/imgproc_com.h"
#include "../util/include/imgproc_common.h"
#include "../dhub/include/imgproc_dhub_drv.h"
#include "../util/include/imgp_util.h"

/**
 * Do direct register write from raw pointer
 * @param[in] pdata - pointer to the (val,addr) register address/value pair
 * @param[in] lenght - size of the register address/value pair buffer in bytes
 * @param[out] return  1 - succeed / 0 - failure
 */

INT IMGP_BCMBUF_Raw_DirectWrite(UINT32 *pdata, UINT32 length) {
    int i;
    UINT32 *regValPair = pdata;

    if((!pdata) || (length<8)) {
        return SYNA_IMGP_EBADPARAM;
    }

    for(i=0;i<length;i+=8) {
        int addr, val;
        val  = *regValPair++;
        addr = *regValPair++;
        IMGP_REG_WRITE32(addr, val);
    }

    return SYNA_IMGP_OK;
}

/**
 * log the register address/value pair stored in  raw pointer
 * @param[in] pdata - pointer to the (val,addr) register address/value pair
 * @param[in] lenght - size of the register address/value pair buffer in bytes
 * @param[out] return  1 - succeed / 0 - failure
 */
INT IMGP_BCMBUF_Raw_LogPrint(UINT32 *pdata, UINT32 length) {
    int i;
    UINT32 *regValPair = pdata;

    if((!pdata) || (length<8)) {
        return SYNA_IMGP_EBADPARAM;
    }

    for(i=0;i<length;i+=8) {
        int addr, val;
        val  = *regValPair++;
        addr = *regValPair++;
        IMGP_DBG_PRINT("0x%08X = 0x%08X\n", addr, val);
    }

    return SYNA_IMGP_OK;
}

/**
 * Convert BCMBUF into raw pointers
 * @param[in] pbcmbuf - pointer to the BCMBUF
 * @param[in] start - pointer to the start of the BCM buffer
 * @param[in] size - pointer to the size of the BCM buffer in bytes
 * @param[out] return  1 - succeed / 0 - failure
 */
INT IMGP_BCMBUF_To_Raw(BCMBUF *pbcmbuf, UINT32 **start, INT32 *size)
{
    if(!pbcmbuf || !start || !size)
        return SYNA_IMGP_EBADPARAM;

    if (pbcmbuf->subID == CPCB_1) {
        *start = pbcmbuf->dv1_head;
    } else {
        *start = pbcmbuf->head;
    }

    *size = (int)pbcmbuf->writer-(int)*start;
    IMGP_DBG_PRINT("BCMBUF(%p) => start : %p, size:%d\n", pbcmbuf, *start, *size);
    return SYNA_IMGP_OK;
}

/**
 * Do direct register write from BCMBUF
 * @param[in] pbcmbuf - pointer to the BCMBUF containing (val,addr) register address/value pair
 * @param[out] return
 */
INT IMGP_BCMBUF_DirectWrite(BCMBUF *pbcmbuf) {
    UINT32 *start;
    INT32 size;
    INT retVal;

    if( SYNA_IMGP_OK == (retVal = IMGP_BCMBUF_To_Raw(pbcmbuf, &start, &size)) ) {
        retVal = IMGP_BCMBUF_Raw_DirectWrite(start, size);
    }
    return retVal;
}

/**
 * log the register address/value pair stored in BCMBUF
 * @param[in] pbcmbuf - pointer to the BCMBUF containing (val,addr) register address/value pair
 * @param[out] return
 */
INT IMGP_BCMBUF_LogPrint(BCMBUF *pbcmbuf) {
    UINT32 *start;
    INT32 size;
    INT retVal;

    if( SYNA_IMGP_OK == (retVal = IMGP_BCMBUF_To_Raw(pbcmbuf, &start, &size)) ) {
        retVal = IMGP_BCMBUF_Raw_LogPrint(start, size);
    }
    return retVal;
}

/**
 * Do direct register write from CFGQ
 * @param[in] pCfgQ - pointer to the pCfgQ containing (val,addr) register address/value pair
 * @param[out] return
 */
INT IMGP_CFGQ_DirectWrite(DHUB_CFGQ *pCfgQ) {
    return IMGP_BCMBUF_Raw_DirectWrite((UINT32 *)pCfgQ->addr, pCfgQ->len*8); // TODO: ethan
}

/**
 * log the register address/value pair stored in CFGQ
 * @param[in] pCfgQ -pointer to the pCfgQ containing (val,addr) register address/value pair
 * @param[out] return
 */
INT IMGP_CFGQ_LogPrint(DHUB_CFGQ *pCfgQ) {
    IMGP_DBG_PRINT("CFGQ (%p) => start : %p, size:%d\n", pCfgQ, pCfgQ->addr, pCfgQ->len*8);

    return IMGP_BCMBUF_Raw_LogPrint((UINT32 *)pCfgQ->addr, pCfgQ->len*8); // TODO: ethan
}


/**
 * Allocate BCMBUF and perform BCM test for the given triplet (addr, setVal, GetVal)
 * @param[in] ProgramRegVal -pointer to the triplet (addr, setVal, GetVal)
 * @param[in] nRegs -
 * @param[in] blockFlag -
 * @param[out] return  1 - succeed / 0 - failure
 */
INT IMGP_BCMBUF_BCMTest(UINT32 ProgramRegVal[][3], UINT32 nRegs, int blockFlag)
{
    INT i;
    BCMBUF bcm_buf;

    if(IMGP_BCMBUF_Create(&bcm_buf, BCM_BUFFER_SIZE) != SYNA_IMGP_OK)  {
       return SYNA_IMGP_ENOMEM;
    }
    IMGP_BCMBUF_Reset(&bcm_buf);
    IMGP_BCMBUF_Select(&bcm_buf, 0);

    for (i=0; i<nRegs; i++)
        IMGP_BCMBUF_Write(&bcm_buf, ProgramRegVal[i][0], ProgramRegVal[i][1]);

    if(blockFlag & 0x04) {
        IMGP_BCMBUF_LogPrint(&bcm_buf);
    }

    IMGP_BCMBUF_HardwareTrans(&bcm_buf, blockFlag & 0x01);

    for (i=0; i<nRegs; i++)
        IMGP_REG_READ32(ProgramRegVal[i][0], &ProgramRegVal[i][2]);

    IMGP_BCMBUF_Destroy(&bcm_buf);

    return SYNA_IMGP_OK;
}


/**
 * Wrapper to the BCM unit test function
 * @param[in] startAddr - start address of the register to be used for BCM unit test
 * @param[in] nRegs - number of register to be unit tested in BCM unit test
 * @param[in] blockFlag -
 * @param[in] loopCount -
 * @param[out] return  1 - succeed / 0 - failure
 */
//blockFlag : 0x01-block, 0x02-ReadBack and show registers, 0x04-LogBCM, 0x08-LogCfgQ
INT IMGP_BCMBUF_BCMTest_UnitTest(UINT32 startAddr, UINT32 nRegs, int blockFlag, int loopCount)
{
    UINT32 *programRegVal;
    UINT32 handle, val, size;
    int i;

    IMGP_DBG_PRINT("%s:%d: startAddr:%x, nRegs:%d\n", __func__, __LINE__, startAddr, nRegs);

    size = 4*(nRegs*3);
    if(IMGP_SHM32_MALLOC(SHM_DYNAMIC, size, &handle) != SYNA_IMGP_OK)
        return (SYNA_IMGP_ENOMEM);

    programRegVal = IMGP_SHM_GetVirtualAddress(handle, 0);

    if(programRegVal) {
        val = 0x11111111;
        //Initialize the programRegVal[i][0], programRegVal[i][1] with address,value pair
        for(i=0;i<nRegs;i++) {
            programRegVal[i*3+0] = startAddr + i*4;
            programRegVal[i*3+1] = val;
            programRegVal[i*3+2] = 0x0;
            val += 0x11111111;
        }

        while(loopCount) {
            IMGP_BCMBUF_BCMTest((UINT32 (*)[3])programRegVal, nRegs, blockFlag); // TODO: ethan

            if(blockFlag & 0x02) {
                for(i=0;i<nRegs;i++) {
                    IMGP_DBG_PRINT("%04d: 0x%08X = 0x%08X -> 0x%08X\n", i, programRegVal[i*3+0], programRegVal[i*3+1], programRegVal[i*3+2]);
                }
            }
            loopCount--;
            if(loopCount) {
                 MV_OSAL_Task_Sleep(1000);//Delay between two BCM tests
            }
        }

        IMGP_SHM_Free(handle);
    }

    return SYNA_IMGP_OK;
}

/**
 *
 * @param[in] startAddr -
 * @param[in] nRegs -
 * @param[in] blockFlag -
 * @param[in] loopCount -
 * @param[out] return  1 - succeed / 0 - failure
 */
//blockFlag : 0x01-block, 0x02-ReadBack and show registers, 0x04-LogBCM, 0x08-LogCfgQ
INT IMGP_CFGQ_CfgQTest_UnitTest(UINT32 startAddr, UINT32 nRegs, int blockFlag, int loopCount)
{
    UINT32 *programRegVal;
    UINT32 handle, val, size;
    int i;
    BCMBUF bcm_buf;
    BCMBUF cfgq_bcm_buf;
    DHUB_CFGQ dhubCfgQ;
    DHUB_CFGQ *pDhubCfgQ;
    pDhubCfgQ = &dhubCfgQ;

    if(IMGP_BCMBUF_Create(&bcm_buf, BCM_BUFFER_SIZE) != SYNA_IMGP_OK)  {
       return SYNA_IMGP_ENOMEM;
    }

    if(IMGP_BCMBUF_Create(&cfgq_bcm_buf, BCM_BUFFER_SIZE) != SYNA_IMGP_OK)  {
       return SYNA_IMGP_ENOMEM;
    }

    if(IMGP_CFGQ_Create(pDhubCfgQ, DMA_CMD_BUFFER_SIZE) != SYNA_IMGP_OK) {
       return SYNA_IMGP_ENOMEM;
    }

    IMGP_DBG_PRINT("%s:%d: startAddr:%x, nRegs:%d\n", __func__, __LINE__, startAddr, nRegs);

    size = 4*(nRegs*3);
    if(IMGP_SHM32_MALLOC(SHM_DYNAMIC, size, &handle) != SYNA_IMGP_OK)
        return (SYNA_IMGP_ENOMEM);

    programRegVal = IMGP_SHM_GetVirtualAddress(handle, 0);

    if(programRegVal) {
        val = 0x11111111;
        //Initialize the programRegVal[i][0], programRegVal[i][1] with address,value pair
        for(i=0;i<nRegs;i++) {
            programRegVal[i*3+0] = startAddr + i*4;
            programRegVal[i*3+1] = val;
            programRegVal[i*3+2] = 0x0;
            val += 0x11111111;
        }

        while(loopCount) {
            IMGP_BCMBUF_Reset(&bcm_buf);
            IMGP_BCMBUF_Select(&bcm_buf, 0);
            IMGP_BCMBUF_Reset(&cfgq_bcm_buf);
            IMGP_BCMBUF_Select(&cfgq_bcm_buf, 0);
            for (i=0; i<nRegs; i++) {
                IMGP_BCMBUF_Write(&bcm_buf, programRegVal[i*3+0], programRegVal[i*3+1]);
            }
            if(blockFlag & 0x04) {
                IMGP_BCMBUF_LogPrint(&bcm_buf);
            }

            pDhubCfgQ->len = 0;
            IMGP_BCMBUF_To_CFGQ(&bcm_buf, pDhubCfgQ);
            if(blockFlag & 0x08) {
                IMGP_CFGQ_LogPrint(pDhubCfgQ);
            }

            IMGP_CFGQ_To_BCMBUF(pDhubCfgQ, &cfgq_bcm_buf);
            if(blockFlag & 0x04) {
                IMGP_BCMBUF_LogPrint(&cfgq_bcm_buf);
            }

            IMGP_BCMBUF_HardwareTrans(&cfgq_bcm_buf, blockFlag & 0x01);

            if(blockFlag & 0x02) {
                for (i=0; i<nRegs; i++) {
                    IMGP_REG_READ32(programRegVal[i*3+0], &programRegVal[i*3+2]);
                }
                for(i=0;i<nRegs;i++) {
                    IMGP_DBG_PRINT("%04d: 0x%08X = 0x%08X -> 0x%08X\n", i, programRegVal[i*3+0], programRegVal[i*3+1], programRegVal[i*3+2]);
                }
            }
            loopCount--;
            if(loopCount) {
                 MV_OSAL_Task_Sleep(1000);//Delay between two BCM tests
            }
        }

        IMGP_SHM_Free(handle);
    }

    IMGP_BCMBUF_Destroy(&cfgq_bcm_buf);
    IMGP_BCMBUF_Destroy(&bcm_buf);
    IMGP_CFGQ_Destroy(pDhubCfgQ);

    return SYNA_IMGP_OK;
}

/**
 *
 * @param[in] startAddr -
 * @param[in] nRegs -
 * @param[in] blockFlag -
 * @param[in] loopCount -
 * @param[out] return  1 - succeed / 0 - failure
 */
//blockFlag : 0x01-block, 0x02-ReadBack and show registers, 0x04-LogBCM, 0x08-LogCfgQ
INT IMGP_CFGQ_CfgQTest_DirectWrite_UnitTest(UINT32 startAddr, UINT32 nRegs, int blockFlag, int loopCount)
{
    UINT32 *programRegVal;
    UINT32 handle, val, size;
    int i;
    BCMBUF bcm_buf;
    DHUB_CFGQ dhubCfgQ;
    DHUB_CFGQ *pDhubCfgQ;
    pDhubCfgQ = &dhubCfgQ;

    if(IMGP_BCMBUF_Create(&bcm_buf, BCM_BUFFER_SIZE) != SYNA_IMGP_OK)  {
       return SYNA_IMGP_ENOMEM;
    }

    if(IMGP_CFGQ_Create(pDhubCfgQ, DMA_CMD_BUFFER_SIZE) != SYNA_IMGP_OK) {
       return SYNA_IMGP_ENOMEM;
    }

    IMGP_DBG_PRINT("%s:%d: startAddr:%x, nRegs:%d\n", __func__, __LINE__, startAddr, nRegs);

    size = 4*(nRegs*3);
    if(IMGP_SHM32_MALLOC(SHM_DYNAMIC, size, &handle) != SYNA_IMGP_OK)
        return (SYNA_IMGP_ENOMEM);

    programRegVal = IMGP_SHM_GetVirtualAddress(handle, 0);

    if(programRegVal) {
        val = 0x11111111;
        //Initialize the programRegVal[i][0], programRegVal[i][1] with address,value pair
        for(i=0;i<nRegs;i++) {
            programRegVal[i*3+0] = startAddr + i*4;
            programRegVal[i*3+1] = val;
            programRegVal[i*3+2] = 0x0;
            val += 0x11111111;
        }

        while(loopCount) {
            IMGP_BCMBUF_Reset(&bcm_buf);
            IMGP_BCMBUF_Select(&bcm_buf, 0);
            for (i=0; i<nRegs; i++) {
                IMGP_BCMBUF_Write(&bcm_buf, programRegVal[i*3+0], programRegVal[i*3+1]);
            }
            if(blockFlag & 0x04) {
                IMGP_BCMBUF_LogPrint(&bcm_buf);
            }

            pDhubCfgQ->len = 0;
            IMGP_BCMBUF_To_CFGQ(&bcm_buf, pDhubCfgQ);
            if(blockFlag & 0x08) {
                IMGP_CFGQ_LogPrint(pDhubCfgQ);
            }

            IMGP_CFGQ_DirectWrite(pDhubCfgQ);

            if(blockFlag & 0x02) {
                for (i=0; i<nRegs; i++) {
                    IMGP_REG_READ32(programRegVal[i*3+0], &programRegVal[i*3+2]);
                }
                for(i=0;i<nRegs;i++) {
                    IMGP_DBG_PRINT("%04d: 0x%08X = 0x%08X -> 0x%08X\n", i, programRegVal[i*3+0], programRegVal[i*3+1], programRegVal[i*3+2]);
                }
            }
            loopCount--;
            if(loopCount) {
                 MV_OSAL_Task_Sleep(1000);//Delay between two BCM tests
            }
        }

        IMGP_SHM_Free(handle);
    }

    IMGP_BCMBUF_Destroy(&bcm_buf);
    IMGP_CFGQ_Destroy(pDhubCfgQ);

    return SYNA_IMGP_OK;
}


/**
 *
 * @param[in] pDhubCtx
 * @param[out] void
 */
static void IMGP_BCMBUF_DumpDhubConfig_Func(IMGP_DHUB_CONTEXT_INFO *pDhubCtx) {
    UNSG32 dHubBaseAddr;
    UNSG32 hboSramAddr;
    HDL_dhub2d *pdhubHandle  __attribute__((unused)); // TODO: ethan
    DHUB_channel_config *dhub_config;
    SIGN32 numOfChans;
    DHUB_TYPE dHubType  __attribute__((unused));  // TODO: ethan
    char *dhubName;
    char **chanName;
    char *notDefinedStr="-NA-";
    SIGN32 i;
    SIGN32 chanId;

    if(!pDhubCtx) {
        return;
    }

    dHubBaseAddr = pDhubCtx->dHubBaseAddr;
    hboSramAddr = pDhubCtx->hboSramAddr;
    pdhubHandle = pDhubCtx->pDhubHandle;
    dhub_config = pDhubCtx->pDhubConfig;
    numOfChans = pDhubCtx->numOfChans;
    dHubType = pDhubCtx->dHubType;
    dhubName = pDhubCtx->dhubName;
    chanName = pDhubCtx->chanName;

    IMGP_DBG_PRINT("DHUB: %s,   hboSramAddr : %08X, dHubBaseAddr : %08X\n", dhubName?dhubName:notDefinedStr, hboSramAddr, dHubBaseAddr);
    IMGP_DBG_PRINT("%18s) \t:     chanId  CmdBase  DataBase CmdSize  DataSize MtuSize  Qos  SelfLoop Enable chAxQosLO chAxQosHI\n", "Sl#(ChannelName       ");

    for (i = 0; i< numOfChans; i++) {
        chanId = dhub_config[i].chanId;
        IMGP_DBG_PRINT("%2d (%-18s) \t: %8X %8X %8X %8X %8X %8X %4X %8d %6d %7X %8X\n", i, chanName?chanName[chanId]:notDefinedStr,
                dhub_config[i].chanId, dhub_config[i].chanCmdBase,  dhub_config[i].chanDataBase,
                dhub_config[i].chanCmdSize, dhub_config[i].chanDataSize, dhub_config[i].chanMtuSize,
                dhub_config[i].chanQos, dhub_config[i].chanSelfLoop, dhub_config[i].chanEnable,dhub_config[i].chanAxQosLO,dhub_config[i].chanAxQosHI );
    }
}

/**
 *
 * @param[in] void
 * @param[out] void
 */

void IMGP_BCMBUF_DhubConfig_LogPrint(void) {
    int ndx = 0;

    while(1) {
        IMGP_DHUB_CONTEXT_INFO *pDhubCtx = IMGP_GetDhubContextInfo(ndx);
        IMGP_DBG_PRINT("%s:%d: ndx:%d, pDhubCtx:%x\n",__func__, __LINE__, ndx, (unsigned int)pDhubCtx);
        if(pDhubCtx) {
            IMGP_BCMBUF_DumpDhubConfig_Func(pDhubCtx);
            ndx++;
        } else {
            break;
        }
    }
}

/**
 *
 * @param[in] void
 * @param[out]  return  1 - succeed / 0 - failed
 */

//blockFlag : 0x01-block, 0x02-ReadBack and show registers, 0x04-LogBCM, 0x08-LogCfgQ
INT IMGP_CFGQ_CfgQ_2ddma_Test_UnitTest(void)
{
    UINT32 *programRegVal;
    UINT32 handle, /*val,*/ size; // TODO: ethan
    int i;
    BCMBUF bcm_buf;
    BCMBUF cfgq_bcm_buf;
    DHUB_CFGQ dhubCfgQ;
    DHUB_CFGQ *pDhubCfgQ;
    pDhubCfgQ = &dhubCfgQ;

    int regArr[9][2] = {
        { 0xF9105258, 0x00000000},
        { 0xF9104D4C, 0x00000000},
        { 0xF9105240, 0x2200C8E0},
        { 0xF9105244, 0x00000438},
        { 0xF9105248, 0x30000438},
        { 0xF910524C, 0x30000001},
        { 0xF9105250, 0x0E000440},
        { 0xF9105254, 0x00000780},
        { 0xF9105258, 0x00000001},
    };

    int nRegs = 9,loopCount = 1,blockFlag = 0xE;
    UINT32 sramBase = 0xF9101000;

    IMGP_DBG_PRINT("SRAM BASEADDRESS for : R0 = %X\n",sramBase);
    if(IMGP_BCMBUF_Create(&bcm_buf, BCM_BUFFER_SIZE) != SYNA_IMGP_OK)  {
       return SYNA_IMGP_ENOMEM;
    }

    if(IMGP_BCMBUF_Create(&cfgq_bcm_buf, BCM_BUFFER_SIZE) != SYNA_IMGP_OK)  {
       return SYNA_IMGP_ENOMEM;
    }

    if(IMGP_CFGQ_Create(pDhubCfgQ, DMA_CMD_BUFFER_SIZE) != SYNA_IMGP_OK) {
       return SYNA_IMGP_ENOMEM;
    }


    size = 4*(nRegs*3);
    if(IMGP_SHM32_MALLOC(SHM_DYNAMIC, size, &handle) != SYNA_IMGP_OK)
        return (SYNA_IMGP_ENOMEM);

    programRegVal = IMGP_SHM_GetVirtualAddress(handle, 0);

    if(programRegVal) {
        //Initialize the programRegVal[i][0], programRegVal[i][1] with address,value pair
        for(i=0;i<nRegs;i++) {
            programRegVal[i*3+0] = regArr[i][0];
            programRegVal[i*3+1] = regArr[i][1];
            programRegVal[i*3+2] = 0x0;
        }

        while(loopCount) {
            IMGP_BCMBUF_Reset(&bcm_buf);
            IMGP_BCMBUF_Select(&bcm_buf, 0);
            IMGP_BCMBUF_Reset(&cfgq_bcm_buf);
            IMGP_BCMBUF_Select(&cfgq_bcm_buf, 0);
            for (i=0; i<nRegs; i++) {
                IMGP_BCMBUF_Write(&bcm_buf, programRegVal[i*3+0], programRegVal[i*3+1]);
            }
            if(blockFlag & 0x04) {
                IMGP_BCMBUF_LogPrint(&bcm_buf);
            }

            pDhubCfgQ->len = 0;
            IMGP_BCMBUF_To_CFGQ(&bcm_buf, pDhubCfgQ);
            if(blockFlag & 0x08) {
                IMGP_CFGQ_LogPrint(pDhubCfgQ);
            }

            IMGP_CFGQ_To_BCMBUF(pDhubCfgQ, &cfgq_bcm_buf);
            if(blockFlag & 0x04) {
                IMGP_BCMBUF_LogPrint(&cfgq_bcm_buf);
            }

            IMGP_BCMBUF_HardwareTrans(&cfgq_bcm_buf, blockFlag & 0x01);

            if(blockFlag & 0x02) {
                for (i=0; i<nRegs; i++) {
                    IMGP_REG_READ32(programRegVal[i*3+0], &programRegVal[i*3+2]);
                }
                for(i=0;i<nRegs;i++) {
                    IMGP_DBG_PRINT("%04d: 0x%08X = 0x%08X -> 0x%08X\n", i, programRegVal[i*3+0], programRegVal[i*3+1], programRegVal[i*3+2]);
                }
                //Show SRAM value
                for (i=0; i<nRegs; i++) {
                    IMGP_REG_READ32(sramBase, &programRegVal[i*3+2]);
                    IMGP_DBG_PRINT("%04d: 0x%08X = 0x%08X\n", i, sramBase, programRegVal[i*3+2]);
                    sramBase+=4;
                }

            }
            loopCount--;
            if(loopCount) {
                 MV_OSAL_Task_Sleep(1000);//Delay between two BCM tests
            }
        }

        IMGP_SHM_Free(handle);
    }

    IMGP_BCMBUF_Destroy(&cfgq_bcm_buf);
    IMGP_BCMBUF_Destroy(&bcm_buf);
    IMGP_CFGQ_Destroy(pDhubCfgQ);

    return SYNA_IMGP_OK;
}
