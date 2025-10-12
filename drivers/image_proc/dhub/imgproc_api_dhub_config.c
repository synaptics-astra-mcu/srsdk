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

// #include "RTE_Components.h"
#include "syna_device.h"


#include "imgproc_dhub_drv.h"
#include "imgproc_api_dhub_config.h"
#include "imgproc_dhub_intr.h"
#include "soc.h"
// TODO: ethan
//#include "diag_gic.h"
#include "missing_api.h"
// TODO: ethan
//#include "sr100_irq.h"
#include "imgp_util.h"
#include <string.h>


// ethan
UNSG32	dhub_channel_axqos_isp(
					void		*hdl,				/*!	Handle to HDL_dhub !*/
					SIGN32		id,					/*!	Channel ID in $dHubReg !*/
					UNSG32		awQosLO,			/*!	AWQOS value when low priority !*/
					UNSG32		awQosHI,			/*!	AWQOS value when high priority !*/
					UNSG32		arQosLO,			/*!	ARQOS value when low priority !*/
					UNSG32		arQosHI,			/*!	ARQOS value when high priority !*/
					T64b		cfgQ[]				/*!	Pass NULL to directly init dHub, or
												Pass non-zero to receive programming s                                                                                                equence in (adr,data) pairs
														!*/
					);


#undef IMGP_ENABLE_DYNAMIC_CLOCK_GATING

#define SECURE_REG_BASE 1

#ifdef SECURE_REG_BASE
#define MEMMAP_IMGP_BCM_REG_BASE   MEMMAP_IMG_BCM_REG_BASE
#else
#define MEMMAP_IMGP_BCM_REG_BASE   (MEMMAP_IMG_BCM_REG_BASE - 0x10000000)
#endif

HDL_dhub2d IMGP_dhubHandle;

#define IMGP_CMDSZ_64  64
#define IMGP_CMDSZ_128 128
#define IMGP_CMDSZ_256 256

#define IMGP_CONVERT_128BITS_TO_BYTES(n128b)  ((128/8)*n128b)

#define ipDhubChMap_imageProc_R_SIZE           (IMGP_CONVERT_128BITS_TO_BYTES(128))
#define ipDhubChMap_imageProc_W0_SIZE          (IMGP_CONVERT_128BITS_TO_BYTES(64))
#define ipDhubChMap_imageProc_W1_SIZE          (IMGP_CONVERT_128BITS_TO_BYTES(64))
#define ipDhubChMap_imageRes_W_SIZE            (IMGP_CONVERT_128BITS_TO_BYTES(64))
#define ipDhubChMap_imageProc_Reserved_SIZE    0
#define ipDhubChMap_imageProc_BCM_R_SIZE       (IMGP_CONVERT_128BITS_TO_BYTES(32))


#define ipDhubChMap_imageProc_R_BASE        (IMGP_DHUB_BANK0_START_ADDR)
#define ipDhubChMap_imageProc_W0_BASE       (ipDhubChMap_imageProc_R_BASE + \
                                                  ipDhubChMap_imageProc_R_SIZE)
#define ipDhubChMap_imageProc_W1_BASE       (ipDhubChMap_imageProc_W0_BASE +\
                                                  ipDhubChMap_imageProc_W0_SIZE)
#define ipDhubChMap_imageRes_W_BASE    (ipDhubChMap_imageProc_W1_BASE +\
                                                  ipDhubChMap_imageProc_W1_SIZE)
#define ipDhubChMap_imageProc_BCM_R_BASE (ipDhubChMap_imageRes_W_BASE +\
                                                  ipDhubChMap_imageRes_W_SIZE)
#define MEMMAP_IMGP_DUMMY_REG_BASE         0

DHUB_channel_config  IMGP_config[IMGP_NUM_OF_CHANNELS] = {
    { imageProcDhubChMap_imageProc64b_imageProc_R, ipDhubChMap_imageProc_R_BASE,
      ipDhubChMap_imageProc_R_BASE+IMGP_CMDSZ_64, IMGP_CMDSZ_64,
      (ipDhubChMap_imageProc_R_SIZE-IMGP_CMDSZ_64), dHubChannel_CFG_MTU_64byte, 1, 0, 1,0xF,0xF},
    { imageProcDhubChMap_imageProc64b_imageProc_W0, ipDhubChMap_imageProc_W0_BASE,
      ipDhubChMap_imageProc_W0_BASE+IMGP_CMDSZ_64, IMGP_CMDSZ_64,
      (ipDhubChMap_imageProc_W0_SIZE-IMGP_CMDSZ_64), dHubChannel_CFG_MTU_64byte, 1, 0, 1,0xF,0xF},
    { imageProcDhubChMap_imageProc64b_imageProc_W1, ipDhubChMap_imageProc_W1_BASE,
      ipDhubChMap_imageProc_W1_BASE+IMGP_CMDSZ_64, IMGP_CMDSZ_64,
      (ipDhubChMap_imageProc_W1_SIZE-IMGP_CMDSZ_64), dHubChannel_CFG_MTU_64byte, 1, 0, 1,0xF,0xF},
    { imageProcDhubChMap_imageProc64b_imageRes_W, ipDhubChMap_imageRes_W_BASE,
      ipDhubChMap_imageRes_W_BASE+IMGP_CMDSZ_64, IMGP_CMDSZ_64,
      (ipDhubChMap_imageRes_W_SIZE-IMGP_CMDSZ_64), dHubChannel_CFG_MTU_64byte, 1, 0, 1,0xF,0xF},
    { imageProcDhubChMap_imageProc64b_BCM_R, ipDhubChMap_imageProc_BCM_R_BASE,
      ipDhubChMap_imageProc_BCM_R_BASE+IMGP_CMDSZ_64, IMGP_CMDSZ_64,
      (ipDhubChMap_imageProc_BCM_R_SIZE-IMGP_CMDSZ_64), dHubChannel_CFG_MTU_64byte,
      1, 0, 1,0xF,0xF},
};

char *IMGP_chanName[]= {
    "imageProc_R",
    "imageProc_W0",
    "imageProc_W1",
    "imageRes_W",
    "imageProc_BCM_R"
};

char *IMGP_dhubName="imageProc DHUB";

char *IMGP_intrName[] = {
    "CH0_intr",
    "CH1_intr",
    "CH2_intr",
    "CH3_intr",
    "CH4_intr",
    "CH5_intr",
    "CH6_intr",
    "CH7_intr",
    "CH8_intr",
    "CH9_intr",
    "CH10_intr",
    "CH11_intr",
    "CH12_intr",
    "CH13_intr",
    "CH14_intr",
    "CH15_intr",
    "imageProc_intr0",
    "imageProc_intr1",
    "imageProc_intr2",
    "imageProc_intr3",
    "imageProc_intr4",
    "imageProc_intr5",
    "imageProc_intr6",
    "imageProc_intr7",
    "imageProc_intr8",
    "imageProc_intr9",
    "imageProc_intr10",
    "imageProc_intr11",
    "imageProc_intr12",
    "imageProc_intr13",
    "imageProc_intr14",
    "imageProc_intr15"
};

static int alreadyInitialized = 0;

#if (CONFIG_MODULE_IMAGEPROC_USE_LOCAL_DHUB_DRIVER==1)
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
void DhubInitialization(SIGN32 cpuId, UNSG32 dHubBaseAddr, UNSG32 hboSramAddr, HDL_dhub2d *pdhubHandle, DHUB_channel_config *dhub_config,SIGN32 numOfChans, DHUB_TYPE dHubType)
{
    HDL_semaphore *pSemHandle;
    SIGN32 i;
    SIGN32 chanId;
    SIGN32 cmdDiv = 8;
    IMGP_DHUB_CONTEXT_INFO *contextInfo = NULL;

    contextInfo = malloc (sizeof (IMGP_DHUB_CONTEXT_INFO));
    if (contextInfo == NULL) {
    	 LOG_ERROR(LOG_MOD_CSI, "Failed to allocated %s %d \n", __func__, __LINE__ );
    	return;
    }

    memset(contextInfo, 0, sizeof(IMGP_DHUB_CONTEXT_INFO));
    contextInfo->dHubBaseAddr = dHubBaseAddr;
    contextInfo->hboSramAddr = hboSramAddr;
    contextInfo->numOfChans = numOfChans;
    contextInfo->dHubType = dHubType;
    contextInfo->pDhubHandle = pdhubHandle;
    contextInfo->pDhubConfig = dhub_config;
    contextInfo->dhubName = IMGP_dhubName;
    contextInfo->chanName = IMGP_chanName;
    contextInfo->intrName = IMGP_intrName;

    IMGP_AddDhubContextInfo(contextInfo);

    free(contextInfo);
    contextInfo = NULL;

    if(dHubType==DHUB_TYPE_128BIT)
        cmdDiv = 16;
    else
        cmdDiv = 8;

    //Initialize HDL_dhub with a $dHub BIU instance.
    dhub2d_hdl(  hboSramAddr,              /*!    Base address of dHub.HBO SRAM !*/
                 dHubBaseAddr,             /*!    Base address of a BIU instance of $dHub !*/
                 pdhubHandle               /*!    Handle to HDL_dhub2d !*/
            );
    //set up semaphore to trigger cmd done interrupt
    //note that this set of semaphores are different from the HBO semaphores
    //the ID must match the dhub ID because they are hardwired.
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);

    for (i = 0; i < numOfChans; i++) {
        //Configurate a dHub channel
        //note that in this function, it also configured right HBO channels(cmdQ and dataQ) and semaphores
        chanId = dhub_config[i].chanId;
        {
         #if 1
            dhub_channel_axqos_isp(
                        &pdhubHandle->dhub,                    /*!    Handle to HDL_dhub !*/
                        chanId,                        /*!    Channel ID in $dHubReg !*/
                        dhub_config[i].chanAxQosLO,
                        dhub_config[i].chanAxQosHI,
                        dhub_config[i].chanAxQosLO,
                        dhub_config[i].chanAxQosHI,
                        0                                /*!    Pass NULL to directly init dHub, or
                                                            Pass non-zero to receive programming sequence
                                                            in (adr,data) pairs
                                                            !*/
                        );
         #endif
            dhub_channel_cfg(
                        &pdhubHandle->dhub,                    /*!    Handle to HDL_dhub !*/
                        chanId,                        /*!    Channel ID in $dHubReg !*/
                        dhub_config[i].chanCmdBase,        //UNSG32 baseCmd,    /*!    Channel FIFO base address (byte address) for cmdQ !*/
                        dhub_config[i].chanDataBase,        //UNSG32 baseData,    /*!    Channel FIFO base address (byte address) for dataQ !*/
                        dhub_config[i].chanCmdSize/cmdDiv,    //SIGN32        depthCmd,            /*!    Channel FIFO depth for cmdQ, in 64b word !*/
                        dhub_config[i].chanDataSize/cmdDiv,    //SIGN32        depthData,            /*!    Channel FIFO depth for dataQ, in 64b word !*/
                        dhub_config[i].chanMtuSize,                        /*!    See 'dHubChannel.CFG.MTU', 0/1/2 for 8/32/128 bytes !*/
                        dhub_config[i].chanQos,                                /*!    See 'dHubChannel.CFG.QoS' !*/
                        dhub_config[i].chanSelfLoop,                                /*!    See 'dHubChannel.CFG.selfLoop' !*/
                        dhub_config[i].chanEnable,                                /*!    0 to disable, 1 to enable !*/
                        0                                /*!    Pass NULL to directly init dHub, or
                                                            Pass non-zero to receive programming sequence
                                                            in (adr,data) pairs
                                                            !*/
                        );
            // setup interrupt for channel chanId
            //configure the semaphore depth to be 1
            semaphore_cfg(pSemHandle, chanId, 1, 0);
        }
    }
}

#endif //CONFIG_MODULE_IMAGEPROC_USE_LOCAL_DHUB_DRIVER

static void __attribute__((unused)) IMGP_GLB_RestCtrl(IMGP_RESET_CTRL eCtrl) { //TODO: ethan

    UINT32 regAddr = MEMMAP_GLOBAL_REG_BASE + RA_global_top_sticky_rst;
    UINT32 regVal;
    IMGP_REG_READ32( regAddr, &regVal);

    if(eCtrl == IMGP_RESET_CTRL_ENABLE)
        regVal |= MSK32global_top_sticky_rst_imgproc_rstn;
    else
        regVal &= ~(MSK32global_top_sticky_rst_imgproc_rstn);

    IMGP_REG_WRITE32(regAddr, regVal);
}

//static int IMGP_DhubLocalIntrHandler(void *param) {
int IMAGE_PROC_DHUB0_Handler(void *param) {
    HDL_dhub2d *pdhubHandle = NULL;

    pdhubHandle = &IMGP_dhubHandle;

    //Trigger the dhub handle to process and pass on the control to respective registered interrupt handler
    IMGP_DhubIntrHandler(pdhubHandle, 0x0, NULL,0x0);

    return 0;
}

static void IMGP_DhubRegisterHandler(SIGN32 cpuId, SIGN32 enable) {
    IRQn_Type dhubIRQ;
    switch(cpuId) {
        case 2:
            dhubIRQ = IMAGE_PROC_DHUB2_IRQn;
        break;
        case 1:
            dhubIRQ = IMAGE_PROC_DHUB1_IRQn;
        break;
        default:
        case 0:
            dhubIRQ = IMAGE_PROC_DHUB0_IRQn;
        break;
    }

    diag_GICSetHandle(dhubIRQ, enable ? IMAGE_PROC_DHUB0_Handler : NULL, NULL);
    diag_GICSetInt(cpuId, dhubIRQ, enable);
}

void IMGP_DhubInit(SIGN32 cpuId) {

    if (!alreadyInitialized) {
        //De-Assert IMGP Global reset - otherwise cannot access IMGP register space
//        IMGP_GLB_RestCtrl(IMGP_RESET_CTRL_ENABLE);

#ifdef IMGP_ENABLE_DYNAMIC_CLOCK_GATING
        //Enable Dynamic CLock gating
        IMGP_CLKRST_SetClkEnable(IMGP_CLKRST_CLK_TSBDHUB, IMGP_CLKRST_CLK_STATE_DISABLE);
#endif
#if !CONFIG_MODULE_IMAGEPROC_COMPILE_FIX
        //Disable the Security for DIAG bringup; TBD: Check how to enable cpu as secure master
        IMGP_SECURITY_ConfigRegisterLock(IMGP_SECURITY_REGISTER_LOCK_DISABLE);
#endif

        //Initiliaze the DHUB content with required details
        // Since we are using IMGP_DHUB_128bBCM_TYPE_64b, MEMMAP_IMGP_DUMMY_REG_BASE is not valid - check BCM_SCHED_PushCmd
        IMGP_InitDhubContext(IMGP_DHUB_128bBCM_TYPE_64b, MEMMAP_IMGP_BCM_REG_BASE, MEMMAP_IMGP_DUMMY_REG_BASE);

        //Allow dhub to be initialized only once
        DhubInitialization(cpuId, IMGP_DHUB_BASE, IMGP_HBO_SRAM_BASE, &IMGP_dhubHandle, IMGP_config, IMGP_NUM_OF_CHANNELS, DHUB_TYPE_64BIT);
        //Register dhub interrupt handler
        IMGP_DhubRegisterHandler(cpuId, 1);
        alreadyInitialized = 1;
    }
}

void IMGP_DhubExit(SIGN32 cpuId) {
    //Register dhub interrupt handler
    IMGP_DhubRegisterHandler(cpuId, 0);
    IMGP_DhubContext_Deinit();
    alreadyInitialized = 0;
}
