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
* \file    lcdc_bcm.c
*
* \brief   This file contains the implementation of the BCM (Blitter Command
*          Memory) buffer pool and DHUB configuration queue management for
*          the LCDC driver.
*
*/

#include <stdint.h>
#include <string.h>
#include "com_type.h"
#include "lcdc_dhub.h"
#include "lcdc_shm.h"
#include "lcdc.h"
#include "lcdc_device.h"
#include "lcdc_hal.h"
#include "lcdc_log.h"
#include "klamath_memmap.h"
#include "vppGbl.h"
#include "lcdc_bcm.h"
#include "syna_device.h"
#include "avio_Dhub.h"
#include "avio.h"
#include "lcdc_regs.h"

extern HDL_dhub2d VPP_dhubHandle;

#define LCDC_BCM_LOG_ENABLE  0
#if LCDC_BCM_LOG_ENABLE
    #define LCDC_BCM_LOG(fmt, ...)  LOG_INFO(LOG_MOD_LCDC, fmt, ##__VA_ARGS__)
#else
    #define LCDC_BCM_LOG(fmt, ...)  ((void)0)
#endif

#define MEMMAP_VPP_BCM_REG_BASE   SOCREG_REGION(MEMMAP_AVIO_VPP_BCMQ_BASE_ADDRESS)
#define LCDCBCM_DUMMYWRITE_ADDR   (LCDC2_REG_BASE + LCDC_REG_MSBAHBA0R)
#define LCDCBCM_DUMMYWRITE_VAL    0x0

int LCDC_BCM_SCHED_PushCmd(UNSG32 QID, UNSG32 *pCmd, UNSG32 *cfgQ)
{
    UNSG32 value, addr, j;

    if ((QID > BCM_SCHED_Q18) || !pCmd)
        return -1; /* parameter error */

    if (!cfgQ) {
        BFM_HOST_Bus_Read32(MEMMAP_VPP_BCM_REG_BASE + RA_AVIO_BCM_FULL_STS, &value);
        if (value & (1 << QID)) {
            LOG_ERROR(LOG_MOD_LCDC, " LCDC_BCM_SCHED_PushCmd[%d]BCM_FULL[%d]!\r\n", QID, value);
            return 0; /* Q FIFO is full */
        }
    }

    if (pCmd) {
        j = 0;
        addr = QID * 4 * 2;
        if (cfgQ) {
            cfgQ[0] = pCmd[0];
            cfgQ[1] = MEMMAP_VPP_BCM_REG_BASE + addr;
            cfgQ[2] = pCmd[1];
            cfgQ[3] = MEMMAP_VPP_BCM_REG_BASE + addr + 4;
        } else {
            BFM_HOST_Bus_Write32(MEMMAP_VPP_BCM_REG_BASE + addr, pCmd[0]);
            BFM_HOST_Bus_Write32(MEMMAP_VPP_BCM_REG_BASE + addr + 4, pCmd[1]);
        }
        j = 2;
    }

    return j;
}

int LCDC_BCM_SCHED_AutoPushCmd(UNSG32 QID, UNSG8 uchEnable)
{
    volatile UNSG32 uiBcmQ_AutoPushSts = 0;

    /* parameter error */
    if ((QID > BCM_SCHED_Q18) || (uchEnable >1))
        return -1;

    //Read the BCM Auto Push register
    BFM_HOST_Bus_Read32(MEMMAP_VPP_BCM_REG_BASE + RA_AVIO_BCM_AUTOPUSH, &uiBcmQ_AutoPushSts);

    //Enable AutoPush for requested Queue.
    if(uchEnable)
        uiBcmQ_AutoPushSts |= (1 << QID);
    else
        uiBcmQ_AutoPushSts &= ~(1 << QID);

    LCDC_BCM_LOG("BCM_AutoPushCmd: Qid[%d]En[%d]Addr[0x%x]Value[0x%x]\r\n" , QID, uchEnable, addr_t, uiBcmQ_AutoPushSts);
    //Write to Register
    BFM_HOST_Bus_Write32(MEMMAP_VPP_BCM_REG_BASE + RA_AVIO_BCM_AUTOPUSH, uiBcmQ_AutoPushSts);

    return 0;
}

void LCDC_BCM_SCHED_SetMux(UNSG32 QID, UNSG32 TrigEvent)
{
    UNSG32 addr;

    if (TrigEvent > BCMQMap_VIP_event31)
        return;

    if (QID <= BCM_SCHED_Q11) {
        addr = RA_AVIO_BCM_Q0 + QID * 4;
        BFM_HOST_Bus_Write32(MEMMAP_VPP_BCM_REG_BASE + addr, TrigEvent);
    } else if ((QID >= BCM_SCHED_Q14) && (QID <= BCM_SCHED_Q18)) {
        addr = RA_AVIO_BCM_Q14 + (QID-BCM_SCHED_Q14) * 4;
        BFM_HOST_Bus_Write32(MEMMAP_VPP_BCM_REG_BASE + addr, TrigEvent);
    }

    return;
}

void LCDC_BCM_SCHED_QueueFlush(UNSG32 QID)
{
    UNSG32 addr = RA_AVIO_BCM_FLUSH;
    UNSG32 value = 0;
    if (QID <= BCM_SCHED_Q18) {
        value = 1 << QID;
    }
    //TODO Handle flush for Q31
    BFM_HOST_Bus_Write32(MEMMAP_VPP_BCM_REG_BASE + addr, value);
    return;
}

/* Used for : BCM engine 64b, Dhub channel 128b */
static void bcm_dummy_write(void *pBcmBuf)
{
    UINT32 dummyregAddr = LCDCBCM_DUMMYWRITE_ADDR;
    UINT32 dummyregVal = LCDCBCM_DUMMYWRITE_VAL;
    BCMBUF *pbcmbuf = pBcmBuf;

    *pbcmbuf->writer = dummyregVal;
     pbcmbuf->writer ++;
    *pbcmbuf->writer = dummyregAddr;
     pbcmbuf->writer ++;
}

int bcm_buffer_dummy_write(void *pBcmBuf, UINT32 len)
{
    int retVal = 0;
    BCMBUF *pbcmbuf = pBcmBuf;

    if(len && len%4) {
        bcm_dummy_write(pbcmbuf);
        retVal = 1;
    }
    return retVal;
}

int raw_bcm_buffer_dummy_write(UINT32 *rawBcmBufferBase, UINT32 len)
{
    int retVal = 0;

    if(len && len%2) {
        //Check if the buffer contains multiple of 2 reg,val pair (i.e 4*32b = 128b)
        UINT32 dummyregAddr = LCDCBCM_DUMMYWRITE_ADDR;
        UINT32 dummyregVal = LCDCBCM_DUMMYWRITE_VAL;

        rawBcmBufferBase += len*2;
        *rawBcmBufferBase = dummyregVal;
        rawBcmBufferBase++;
        *rawBcmBufferBase = dummyregAddr;
        rawBcmBufferBase++;

        retVal = 1;
    }
    return retVal;
}

/***************************************************************
 * FUNCTION: allocate register programming buffer
 * PARAMS: *buf - pointer to a register programming buffer
 *       : size - size of the buffer to allocate
 *       :      - (should be a multiple of 4)
 * RETURN:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 ****************************************************************/
INT LCDC_BCMBUF_Create(BCMBUF *pbcmbuf, int size)
{
    pbcmbuf->handle = (unsigned int)(uintptr_t)GALOIS_32_MALLOC(size);

    if(pbcmbuf->handle == 0)
        return MV_LCDC_ENOMEM;

    pbcmbuf->head = (unsigned int *)(uintptr_t)pbcmbuf->handle;
    pbcmbuf->phy_addr = (int *)(uintptr_t)pbcmbuf->handle;
    pbcmbuf->size = size;
    LCDC_BCM_LOG("BCMBUF_Create:size[0x%x]head[0x%x]phyAddr[0x%x]\r\n", pbcmbuf->size, pbcmbuf->head, pbcmbuf->phy_addr);
    return MV_LCDC_OK;
}

/***************************************************************
 * FUNCTION: free register programming buffer
 * PARAMS: *buf - pointer to a register programming buffer
 * RETURN:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 ****************************************************************/
INT LCDC_BCMBUF_Destroy(BCMBUF *pbcmbuf)
{
    /* allocate memory for the buffer */
    if (!pbcmbuf->head)
        return (MV_LCDC_EBADCALL);

    LCDC_SHM_Free(pbcmbuf->handle);

    pbcmbuf->head = NULL;

    return MV_LCDC_OK;
}

#ifndef DISABLE_BCM_ENGINE
/***************************************************************
 * FUNCTION: reset a register programming buffer
 * PARAMS: *buf - pointer to a register programming buffer
 * RETURN:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 ****************************************************************/
INT LCDC_BCMBUF_Reset(BCMBUF *pbcmbuf)
{
    pbcmbuf->tail = pbcmbuf->head + pbcmbuf->size;

    /*set pointers to the head*/
    pbcmbuf->writer = pbcmbuf->head;
    pbcmbuf->subID = -1; /* total */

    return MV_LCDC_OK;
}

/*********************************************************
 * FUNCTION: Select sub register programming buffer
 * PARAMS: *buf - pointer to the buffer descriptor
 *         subID - CPCB_1, CPCB_2, CPCB_3 or total
 ********************************************************/
void LCDC_BCMBUF_Select(BCMBUF *pbcmbuf, INT subID)
{
    /* reset read/write pointer of the buffer */
    pbcmbuf->writer = pbcmbuf->head;
    pbcmbuf->subID = subID;
    LCDC_BCM_LOG("BCMBUF_Select: buf: 0x%x head: 0x%x size: 0x%x\r\n", pbcmbuf, pbcmbuf->head, pbcmbuf->size);
    return;
}

/*********************************************************
 * FUNCTION: write register address (4 bytes) and value (4 bytes) to the buffer
 * PARAMS: *buf - pointer to the buffer descriptor
 *               address - address of the register to be set
 *               value - the value to be written into the register
 * RETURN: 1 - succeed
 *               0 - register programming buffer is full
 ********************************************************/
INT LCDC_BCMBUF_Write(BCMBUF *pbcmbuf, UINT32 address, UINT32 value)
{
    UINT32 *end;

    /*if not enough space for storing another 8 bytes, wrap around happens*/
    end = pbcmbuf->tail;

    if(pbcmbuf->writer == end){
        /*the buffer is full, no space for wrap around*/
        LCDC_BCM_LOG("BCMBUF_Write:BUFFULL! (0x%x 0x%x)\r\n", address, value);
        return MV_LCDC_EBCMBUFFULL;
    }

    /*save the data to the buffer*/
   *pbcmbuf->writer = value;
    pbcmbuf->writer ++;
   *pbcmbuf->writer = address;
    pbcmbuf->writer ++;
    return MV_LCDC_OK;
}

/*********************************************************
 * FUNCTION: write a block of data to BCM buffer
 * PARAMS: *buf - pointer to the buffer descriptor
 *               *pdata - pointer to the data
 *               length - the length of the data to be written to BCM buffer
 * RETURN: 1 - succeed
 *               0 - register programming buffer is full
 ********************************************************/
INT LCDC_BCMBUF_WriteBlock(BCMBUF *pbcmbuf, UINT32 *pdata, UINT32 length)
{
    UINT32 *end;

    end = pbcmbuf->tail;

    if(pbcmbuf->writer > end-(length >> 2)){
        /*the buffer is full*/
        return MV_LCDC_EBCMBUFFULL;
    }

    /*save the data to BCM buffer*/
    GaloisMemcpy(pbcmbuf->writer, pdata, length);

    pbcmbuf->writer += (length >> 2);

    return MV_LCDC_OK;
}

/*********************************************************************
 * FUNCTION: do the hardware transaction
 * PARAMS: *buf - pointer to the buffer descriptor
 ********************************************************************/
void LCDC_BCMBUF_HardwareTrans(BCMBUF *pbcmbuf, INT block)
{
    HDL_semaphore *pSemHandle;
    HDL_dhub2d *pDhubHandle;
    UINT32 *start;
    int status;
    int dhubID, size;
    uint32_t dhub_start_addr = 0;
    INT32 shm_offset;
    unsigned int bcm_sched_cmd[2];

    start = pbcmbuf->head;
    shm_offset = 0;

    size = (int)(uintptr_t)pbcmbuf->writer-(int)(uintptr_t)start;

    LCDC_BCM_LOG("BCMBUF_HardwareTrans (buf: 0x%x start: 0x%x size: 0x%x)\r\n", pbcmbuf, start, size);

    if (size <= 0)
        return;

    if(bcm_buffer_dummy_write(pbcmbuf, size/4)) {
        //If dummy entry added then size inc by 8 (8 bytes per dummy entry)
        size += 8;
    }
    shm_offset = shm_offset*4;
    /* flush data in D$ */
    LCDC_SHM_CleanCache(pbcmbuf->handle, shm_offset, size);
    /* get non-cache physical address for DMA */
    start = LCDC_SHM_GetPhysicalAddress(pbcmbuf->handle, shm_offset);

    /* start BCM engine */
    dhubID = avioDhubChMap_vpp128b_BCM_R;
    pDhubHandle = &VPP_dhubHandle;
    pSemHandle = dhub_semaphore(&(pDhubHandle->dhub));
    if (block) {
        /* clear possible BCM previous interrupt */
        status = semaphore_chk_full(pSemHandle, dhubID);
        if (status) {
            semaphore_pop(pSemHandle, dhubID, 1);
            semaphore_clr_full(pSemHandle, dhubID);
        }
    }

    /* clear BCM interrupt */
    status = semaphore_chk_full(pSemHandle, dhubID);
    while (status) {
        semaphore_pop(pSemHandle, dhubID, 1);
        semaphore_clr_full(pSemHandle, dhubID);
        status = semaphore_chk_full(pSemHandle, dhubID);
    }

    if (disp_addr_xlat((uint32_t)(uintptr_t)start, &dhub_start_addr) != 0) {
        LOG_ERROR(LOG_MOD_LCDC, "LCDC_BCMBUF_HardwareTrans: invalid addr 0x%x\r\n", start);
        return;
    }

    dhub_channel_generate_cmd(&(pDhubHandle->dhub), dhubID, (INT)dhub_start_addr, \
       (INT)size, 0, 0, 0, 1, (SIGN32 *)bcm_sched_cmd);
    while( !LCDC_BCM_SCHED_PushCmd(BCM_SCHED_Q12, bcm_sched_cmd, NULL));

    if (block){
        /* check BCM interrupt */
        pSemHandle = dhub_semaphore(&(pDhubHandle->dhub));
        status = semaphore_chk_full(pSemHandle, dhubID);
        while (!status) {
            status = semaphore_chk_full(pSemHandle, dhubID);
        }

        /* clear BCM interrupt */
        semaphore_pop(pSemHandle, dhubID, 1);
        semaphore_clr_full(pSemHandle, dhubID);
    }
    return;
}

/*********************************************************************
 * FUNCTION: send a BCM BUF info to a BCM cfgQ
 * PARAMS: *pbcmbuf - pointer to the BCMBUF
 *         *cfgQ - target BCM cfgQ
 * NOTE: this API is only called from VBI/VDE ISR.
 ********************************************************************/
int LCDC_BCMBUF_To_CFGQ(BCMBUF *pbcmbuf, DHUB_CFGQ *cfgQ)
{
    UINT32 *start, *phy_start;
    uint32_t dhub_start_addr = 0;
    INT32 size, shm_offset;
    unsigned int bcm_sched_cmd[2];

    start = pbcmbuf->head;
    shm_offset = 0;
    phy_start = (UINT32*)pbcmbuf->phy_addr;

    size = (int)(uintptr_t)pbcmbuf->writer-(int)(uintptr_t)start;

    if (size <= 0)
        return MV_LCDC_EBADPARAM;

    LCDC_BCM_LOG("BCMBUF_To_CFGQ (buf: 0x%x CfgQ 0x%x)\r\n", pbcmbuf, cfgQ);

    if(bcm_buffer_dummy_write(pbcmbuf, size/4)) {
        //If dummy entry added then size inc by 8 (8 bytes per dummy entry)
        size += 8;
    }

    shm_offset = shm_offset*4;
    LCDC_SHM_CleanCache(pbcmbuf->handle, shm_offset,  size);

    if (disp_addr_xlat((uint32_t)(uintptr_t)phy_start, &dhub_start_addr) != 0) {
        LOG_ERROR(LOG_MOD_LCDC, "LCDC_BCMBUF_To_CFGQ: invalid addr 0x%x\r\n", phy_start);
        return MV_LCDC_EBADPARAM;
    }

    dhub_channel_generate_cmd(&(VPP_dhubHandle.dhub), avioDhubChMap_vpp128b_BCM_R, (INT)dhub_start_addr, \
       (INT)size, 0, 0, 0, 1, (SIGN32 *)bcm_sched_cmd);
    while( !LCDC_BCM_SCHED_PushCmd(BCM_SCHED_Q13, bcm_sched_cmd, (UNSG32 *)(cfgQ->addr + cfgQ->len*2)));
    cfgQ->len += 2;

    return MV_LCDC_OK;
}

/*********************************************************************
 * FUNCTION: send a raw BCM BUF info to a BCM cfgQ
 * PARAMS: pdata - pointer to the data block
 *         length - data length for transaction
 *         *cfgQ - target BCM cfgQ
 * NOTE: this API is only called from VBI/VDE ISR.
 ********************************************************************/
void LCDC_BCMBUF_Raw_To_CFGQ(const UINT32 *pdata, UINT32 length, DHUB_CFGQ *cfgQ)
{
    uint32_t dhub_start_addr = 0;
    unsigned int bcm_sched_cmd[2];

    if (disp_addr_xlat((uint32_t)(uintptr_t)pdata, &dhub_start_addr) != 0) {
        LOG_ERROR(LOG_MOD_LCDC, "LCDC_BCMBUF_Raw_To_CFGQ: invalid addr 0x%x\r\n", pdata);
        return;
    }

    dhub_channel_generate_cmd(&(VPP_dhubHandle.dhub), avioDhubChMap_vpp128b_BCM_R, (INT)dhub_start_addr, \
       (INT)length, 0, 0, 0, 1, (SIGN32 *)bcm_sched_cmd);

    while( !LCDC_BCM_SCHED_PushCmd(BCM_SCHED_Q13, bcm_sched_cmd, (UNSG32 *)(cfgQ->addr + cfgQ->len*2)));
    cfgQ->len += 2;
}

/*********************************************************************
 * FUNCTION: send a BCM cfgQ info to a BCM cfgQ
 * PARAMS: src_cfgQ - pointer to the source BCM cfgQ
 *         *cfgQ - target BCM cfgQ
 * NOTE: this API is only called from VBI/VDE ISR.
 ********************************************************************/
int LCDC_CFGQ_To_CFGQ(DHUB_CFGQ *src_cfgQ, DHUB_CFGQ *cfgQ)
{
    uint32_t dhub_start_addr = 0;
    unsigned int bcm_sched_cmd[2];

    if (src_cfgQ->len <= 0)
        return MV_LCDC_EBADPARAM;

    LCDC_BCM_LOG("BCM:CFGQ_To_CFGQ (SrcCfgQ: 0x%x CfgQ 0x%x)\r\n", src_cfgQ, cfgQ);

    LCDC_SHM_CleanCache(src_cfgQ->handle, 0, src_cfgQ->len*8);

    if (disp_addr_xlat((uint32_t)(uintptr_t)src_cfgQ->phy_addr, &dhub_start_addr) != 0) {
        LOG_ERROR(LOG_MOD_LCDC, "LCDC_CFGQ_To_CFGQ: invalid addr 0x%x\r\n", src_cfgQ->phy_addr);
        return MV_LCDC_EBADPARAM;
    }

    dhub_channel_generate_cmd(&(VPP_dhubHandle.dhub), avioDhubChMap_vpp128b_BCM_R, (INT)dhub_start_addr, \
       (INT)src_cfgQ->len*8, 0, 0, 0, 1, (SIGN32 *)bcm_sched_cmd);

    while( !LCDC_BCM_SCHED_PushCmd(BCM_SCHED_Q13, bcm_sched_cmd, (UNSG32 *)(cfgQ->addr + cfgQ->len*2)));
    cfgQ->len += 2;

    return 0;
}

/*******************************************************************************
 * FUNCTION: commit cfgQ which contains BCM DHUB programming info to interrupt service routine
 * PARAMS: *cfgQ - cfgQ
 *         cpcbID - cpcb ID which this cmdQ belongs to
 *         intrType - interrupt type which this cmdQ belongs to: 0 - VBI, 1 - VDE
 * NOTE: this API is only called from VBI/VDE ISR.
 *******************************************************************************/
int LCDC_BCMDHUB_CFGQ_Commit(DHUB_CFGQ *cfgQ, UNSG32 QID)
{
    uint32_t dhub_start_addr = 0;
    unsigned int bcm_sched_cmd[2];

    LCDC_BCM_LOG("BCMDHUB_CFGQ_Commit:1: CfgQ 0x%x\r\n", cfgQ);

    if (cfgQ->len <= 0)
        return MV_LCDC_EBADPARAM;

    LCDC_SHM_CleanCache(cfgQ->handle, 0, cfgQ->len*8);

    if (disp_addr_xlat((uint32_t)(uintptr_t)cfgQ->phy_addr, &dhub_start_addr) != 0) {
        LOG_ERROR(LOG_MOD_LCDC, "LCDC_BCMDHUB_CFGQ_Commit: invalid addr 0x%x\r\n", cfgQ->phy_addr);
        return MV_LCDC_EBADPARAM;
    }

    dhub_channel_generate_cmd(&(VPP_dhubHandle.dhub), avioDhubChMap_vpp128b_BCM_R, (INT)dhub_start_addr, \
       (INT)cfgQ->len*8, 0, 0, 0, 1, (SIGN32 *)bcm_sched_cmd);

    while( !LCDC_BCM_SCHED_PushCmd(QID, bcm_sched_cmd, NULL));
    return MV_LCDC_OK;
}

#else
//Dummy functions
INT LCDC_BCMBUF_Reset(BCMBUF *pbcmbuf)
{
    (void)pbcmbuf;
    return MV_LCDC_OK;
}

void LCDC_BCMBUF_Select(BCMBUF *pbcmbuf, INT subID)
{
    (void)pbcmbuf;
    (void)subID;
}

INT LCDC_BCMBUF_Write(BCMBUF *pbcmbuf, UINT32 address, UINT32 value)
{
    (void)pbcmbuf;
    GA_REG_WORD32_WRITE(address, value);
    return MV_LCDC_OK;
}

INT LCDC_BCMBUF_WriteBlock(BCMBUF *pbcmbuf, UINT32 *pdata, UINT32 length)
{
    (void)pbcmbuf;
    (void)pdata;
    (void)length;
    return MV_LCDC_OK;
}

void LCDC_BCMBUF_HardwareTrans(BCMBUF *pbcmbuf, INT block)
{
    (void)pbcmbuf;
    (void)block;
}

int LCDC_BCMBUF_To_CFGQ(BCMBUF *pbcmbuf, DHUB_CFGQ *cfgQ)
{
    (void)pbcmbuf;
    (void)cfgQ;
    return MV_LCDC_OK;
}

void LCDC_BCMBUF_Raw_To_CFGQ(const UINT32 *pdata, UINT32 length, DHUB_CFGQ *cfgQ)
{
    (void)pdata;
    (void)length;
    (void)cfgQ;
}

int LCDC_CFGQ_To_CFGQ(DHUB_CFGQ *src_cfgQ, DHUB_CFGQ *cfgQ)
{
    (void)src_cfgQ;
    (void)cfgQ;
    return MV_LCDC_OK;
}

int LCDC_BCMDHUB_CFGQ_Commit(DHUB_CFGQ *cfgQ, UNSG32 QID)
{
    (void)cfgQ;
    (void)QID;
    return MV_LCDC_OK;
}

#endif /* DISABLE_BCM_ENGINE */

void LCDC_BCMDHUB_HardwareTrans(DHUB_CFGQ *cfgQ, int block) {
    HDL_dhub2d *pDhubHandle;
    HDL_semaphore *pSemHandle;
    uint32_t dhub_start_addr = 0;
    unsigned int bcm_sched_cmd[2];
    int dhubID;
    int status;

    if (cfgQ->len <= 0)
        return;

    LCDC_BCM_LOG("BCMDHUB_HW_Trans: CfgQ 0x%x, block 0x%x\r\n", cfgQ, block);

    if (disp_addr_xlat((uint32_t)(uintptr_t)cfgQ->phy_addr, &dhub_start_addr) != 0) {
        LOG_ERROR(LOG_MOD_LCDC, "LCDC_BCMDHUB_HardwareTrans: invalid addr 0x%x\r\n", cfgQ->phy_addr);
        return;
    }

    /* start BCM engine */
    dhubID = avioDhubChMap_vpp128b_BCM_R;
    pDhubHandle = &VPP_dhubHandle;
    pSemHandle = dhub_semaphore(&(pDhubHandle->dhub));
    if (block) {
        /* clear possible BCM previous interrupt */
        status = semaphore_chk_full(pSemHandle, dhubID);
        if (status) {
            semaphore_pop(pSemHandle, dhubID, 1);
            semaphore_clr_full(pSemHandle, dhubID);
        }
    }

    /* clear BCM interrupt */
    status = semaphore_chk_full(pSemHandle, dhubID);
    while (status) {
        semaphore_pop(pSemHandle, dhubID, 1);
        semaphore_clr_full(pSemHandle, dhubID);
        status = semaphore_chk_full(pSemHandle, dhubID);
    }

    LCDC_SHM_CleanCache(cfgQ->handle, 0, cfgQ->len*8);

    dhub_channel_generate_cmd(&(pDhubHandle->dhub), dhubID, (INT)dhub_start_addr, \
       (INT)cfgQ->len*8, 0, 0, 0, 1, (SIGN32 *)bcm_sched_cmd);
    while( !LCDC_BCM_SCHED_PushCmd(BCM_SCHED_Q12, bcm_sched_cmd, NULL));

    if (block){
        /* check BCM interrupt */
        pSemHandle = dhub_semaphore(&(pDhubHandle->dhub));
        status = semaphore_chk_full(pSemHandle, dhubID);

        LCDC_BCM_LOG("BCMDHUB_HW_Trans: Wait for BCM intr status !\r\n");

        while (!status) {
            status = semaphore_chk_full(pSemHandle, dhubID);
        }

        /* clear BCM interrupt */
        semaphore_pop(pSemHandle, dhubID, 1);
        semaphore_clr_full(pSemHandle, dhubID);

        LCDC_BCM_LOG("BCMDHUB_HW_Trans: Done\r\n");
    }
}

int LCDC_BCMDHUB_AutoPush(UNSG32 QID, int enable)
{
    LCDC_BCM_SCHED_AutoPushCmd(QID, enable);
    return MV_LCDC_OK;
}

static INT lcdc_cfgq_create(DHUB_CFGQ *pcfgQ, int size)
{
    if ((pcfgQ == NULL) || (size <= 0)) {
        return MV_LCDC_EBADPARAM;
    }

    pcfgQ->handle = (unsigned int)(uintptr_t)GALOIS_32_MALLOC(size);
    if (pcfgQ->handle == 0) {
        return MV_LCDC_ENOMEM;
    }

    pcfgQ->len = 0;
    pcfgQ->addr = (int *)(uintptr_t)pcfgQ->handle;
    pcfgQ->phy_addr = (unsigned int *)(uintptr_t)pcfgQ->handle;
    pcfgQ->shm_offset = 0;
    return MV_LCDC_OK;
}

static void lcdc_cfgq_destroy(DHUB_CFGQ *pcfgQ)
{
    if (pcfgQ == NULL) {
        return;
    }

    if (pcfgQ->handle != 0) {
        GALOIS_32_FREE((void *)(uintptr_t)pcfgQ->handle);
        pcfgQ->handle = 0;
    }
    pcfgQ->addr = NULL;
    pcfgQ->phy_addr = NULL;
    pcfgQ->len = 0;
    pcfgQ->shm_offset = 0;
}

INT LCDC_BCM_Init_Resources(VbiBcmResources_t *res)
{
    int i;
    int j;

    if (res == NULL) {
        return MV_LCDC_EBADPARAM;
    }

    for (i = 0; i < BCM_BUF_COUNT; i++) {
        if (LCDC_BCMBUF_Create(&(res->bcm_buffers.buffers[i]), BCM_BUFFER_SIZE) != MV_LCDC_OK) {
            for (j = 0; j < i; j++) {
                LCDC_BCMBUF_Destroy(&(res->bcm_buffers.buffers[j]));
            }
            return MV_LCDC_ENOMEM;
        }

        if (lcdc_cfgq_create(&(res->dma_config_queues.queues[i]), DMA_CMD_BUFFER_SIZE) != MV_LCDC_OK) {
            LCDC_BCMBUF_Destroy(&(res->bcm_buffers.buffers[i]));
            for (j = 0; j < i; j++) {
                LCDC_BCMBUF_Destroy(&(res->bcm_buffers.buffers[j]));
                lcdc_cfgq_destroy(&(res->dma_config_queues.queues[j]));
                lcdc_cfgq_destroy(&(res->bcm_config_queues.queues[j]));
            }
            return MV_LCDC_ENOMEM;
        }

        if (lcdc_cfgq_create(&(res->bcm_config_queues.queues[i]), DMA_CMD_BUFFER_SIZE) != MV_LCDC_OK) {
            lcdc_cfgq_destroy(&(res->dma_config_queues.queues[i]));
            LCDC_BCMBUF_Destroy(&(res->bcm_buffers.buffers[i]));
            for (j = 0; j < i; j++) {
                LCDC_BCMBUF_Destroy(&(res->bcm_buffers.buffers[j]));
                lcdc_cfgq_destroy(&(res->dma_config_queues.queues[j]));
                lcdc_cfgq_destroy(&(res->bcm_config_queues.queues[j]));
            }
            return MV_LCDC_ENOMEM;
        }
    }

    return MV_LCDC_OK;
}

void LCDC_BCM_DeInit_Resources(VbiBcmResources_t *res)
{
    int i;

    if (res == NULL) {
        return;
    }

    for (i = 0; i < BCM_BUF_COUNT; i++) {
        if (res->bcm_buffers.buffers[i].head != NULL) {
            LCDC_BCMBUF_Destroy(&(res->bcm_buffers.buffers[i]));
        }
        lcdc_cfgq_destroy(&(res->dma_config_queues.queues[i]));
        lcdc_cfgq_destroy(&(res->bcm_config_queues.queues[i]));
    }
}

static void lcdc_bcm_flip_buffers(VbiBcmResources_t *res)
{
    if (res->bcm_buffers.current == &res->bcm_buffers.buffers[0])
        res->bcm_buffers.current = &res->bcm_buffers.buffers[1];
    else
        res->bcm_buffers.current = &res->bcm_buffers.buffers[0];

    if (res->dma_config_queues.current == &res->dma_config_queues.queues[0])
        res->dma_config_queues.current = &res->dma_config_queues.queues[1];
    else
        res->dma_config_queues.current = &res->dma_config_queues.queues[0];

    if (res->bcm_config_queues.current == &res->bcm_config_queues.queues[0])
        res->bcm_config_queues.current = &res->bcm_config_queues.queues[1];
    else
        res->bcm_config_queues.current = &res->bcm_config_queues.queues[0];
}

static void lcdc_bcm_reset_buffers(VbiBcmResources_t *res)
{
    /* reset vbi bcm & dma cfgQ length */
    res->bcm_config_queues.current->len = 0;
    res->dma_config_queues.current->len = 0;
    if (res->bcm_enable) {
        LCDC_BCMBUF_Reset(res->bcm_buffers.current);
        LCDC_BCMBUF_Select(res->bcm_buffers.current, 0); /* select BCM sub-buffer to dump register settings */
    }
}

static void lcdc_bcm_merge_buffers(VbiBcmResources_t *res)
{
    if (res->bcm_enable) {
        LCDC_BCMBUF_To_CFGQ(res->bcm_buffers.current, res->bcm_config_queues.current);
        LCDC_CFGQ_To_CFGQ(res->dma_config_queues.current, res->bcm_config_queues.current);
    }
}

static void lcdc_bcm_commit_buffers(VbiBcmResources_t *res, int use_vbi)
{
    if (!res->bcm_enable) {
        return;
    }

    if (use_vbi) {
        LCDC_BCMDHUB_CFGQ_Commit(res->bcm_config_queues.current, LCDC_BCM_QID);
        if (res->bcm_autopush_en) {
            if (res->bcm_config_queues.current->len != 0 && res->dma_config_queues.current->len != 0) {
                LCDC_BCMDHUB_AutoPush(LCDC_BCM_QID, res->bcm_autopush_en);
            }
        } else {
            LCDC_BCMDHUB_AutoPush(LCDC_BCM_QID, 0);
        }
    } else {
        LCDC_BCMDHUB_HardwareTrans(res->bcm_config_queues.current, 1);
        if (res->bcm_enable) {
            LCDC_BCMDHUB_CFGQ_Commit(res->bcm_config_queues.current, LCDC_BCM_QID); /* To avoid issue for 2nd frame */
        }
    }
}

void LCDC_BCM_Lock(VbiBcmResources_t *res)
{
    MV_OSAL_Mutex_Lock(res->lock);
    lcdc_bcm_flip_buffers(res);
    lcdc_bcm_reset_buffers(res);
}

void LCDC_BCM_Unlock(VbiBcmResources_t *res, int use_vbi)
{
    lcdc_bcm_merge_buffers(res);
    lcdc_bcm_commit_buffers(res, use_vbi);
    MV_OSAL_Mutex_Unlock(res->lock);
}
