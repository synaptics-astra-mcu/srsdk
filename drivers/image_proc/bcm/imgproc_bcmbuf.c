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

/// @file imgproc_bcmbuf.c
//#define IMGP_DEBUG

#if defined(IMGP_DEBUG)
volatile int dbg_vpp_max_bcmreg_num = 0;
volatile int dbg_cpcb1_max_bcmreg_num = 0;
volatile int dbg_cpcb2_max_bcmreg_num = 0;
volatile int dbg_cpcb3_max_bcmreg_num = 0;
#endif

#include "imgproc_errorno.h"
#include "imgproc_bcmbuf.h"
#include "com_type.h"
#include "imageProcDhub.h"
#include "imgproc_api_dhub.h"
#include "imgproc_shm.h"
#include "imgproc_com.h"
#include "imgp_util.h"
#include "imgproc_common.h"

extern int berlin_pe_dev;
extern HDL_dhub2d IMGP_dhubHandle;

//Enable or disable local BCM debug print
//#define IMGP_BCM_BD_DBG_PRINT_BCM_ENABLE
#ifdef IMGP_BCM_BD_DBG_PRINT_BCM_ENABLE
#define IMGP_BCM_BD_DBG_PRINT_LOCAL  IMGP_DBG_PRINT
#else
#define IMGP_BCM_BD_DBG_PRINT_LOCAL(...)
#endif

void BCM_SCHED_GetFullSts(UNSG32 QID, UNSG32 *FullSts);


/**
 * allocate register programming buffer
 * @param[in] *buf - pointer to a register programming buffer
 *       : size - size of the buffer to allocate
 *       :      - (should be a multiple of 4)
 * @param[out]:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 */
INT IMGP_BCMBUF_Create(BCMBUF *pbcmbuf, int size)
{
    if (size <= 0)
        return (SYNA_IMGP_EBADPARAM);

    /* allocate memory for the buffer */
    if(IMGP_SHM32_MALLOC(SHM_STATIC, size, &pbcmbuf->handle) != SUCCESS)
        return SYNA_IMGP_ENOMEM;

    pbcmbuf->size = size;
    pbcmbuf->head = (UINT32*)IMGP_SHM_GetVirtualAddress(pbcmbuf->handle, 0);
    pbcmbuf->phy_addr = (INT32 *)IMGP_SHM_GetPhysicalAddress(pbcmbuf->handle, 0);

    IMGP_BCM_BD_DBG_PRINT_LOCAL("IMGP_BCMBUF_Create(handle=buff,size): %X = %X,%X\n",
                                                    pbcmbuf, pbcmbuf->head, pbcmbuf->size);
    return SYNA_IMGP_OK;
}

/**
 * free register programming buffer
 * @param[in] *buf - pointer to a register programming buffer
 * @param[out]:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 */
INT IMGP_BCMBUF_Destroy(BCMBUF *pbcmbuf)
{
    if(!pbcmbuf)
        return SYNA_IMGP_EBADPARAM;
    /* allocate memory for the buffer */
    if (!pbcmbuf->head)
        return (SYNA_IMGP_EBADCALL);

    IMGP_SHM_Free(pbcmbuf->handle);

    pbcmbuf->head = NULL;

    return SYNA_IMGP_OK;
}


/**
 * reset a register programming buffer
 * @param[in] *buf - pointer to a register programming buffer
 * @param[out]:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 */
INT IMGP_BCMBUF_Reset(BCMBUF *pbcmbuf)
{
    if(!pbcmbuf)
        return SYNA_IMGP_OK;

    pbcmbuf->tail = pbcmbuf->head + (pbcmbuf->size/2);

    /*set pointers to the head*/
    pbcmbuf->writer = pbcmbuf->head;
    pbcmbuf->dv1_head = pbcmbuf->head;
    pbcmbuf->dv2_head = pbcmbuf->dv1_head + (pbcmbuf->size/4);
    pbcmbuf->dv3_head = pbcmbuf->dv2_head + (pbcmbuf->size/4);
    pbcmbuf->subID = -1; /* total */

    return SYNA_IMGP_OK;
}

/**
 * Select sub register programming buffer
 * @param[in] *buf - pointer to the buffer descriptor
 *         subID - CPCB_1, CPCB_2, CPCB_3 or total
 */
void IMGP_BCMBUF_Select(BCMBUF *pbcmbuf, INT subID)
{
    if(!pbcmbuf)
        return;
    /* reset read/write pointer of the buffer */
    if (subID == CPCB_1){
        pbcmbuf->writer = pbcmbuf->dv1_head;
    } else {
        pbcmbuf->writer = pbcmbuf->head;
    }

    pbcmbuf->subID = subID;
    return;
}

/**
 * write register address (4 bytes) and value (4 bytes) to the buffer
 * @param[in] *buf - pointer to the buffer descriptor
 *               address - address of the register to be set
 *               value - the value to be written into the register
 * @param[out]: 1 - succeed
 *               0 - register programming buffer is full
 */
INT IMGP_BCMBUF_Write(BCMBUF *pbcmbuf, UINT32 address, UINT32 value)
{
    UINT32 *end;
     UINT32 *start __attribute__((unused)); // TODO: ethan

    if(!pbcmbuf){
    	__asm("isb");
        IMGP_REG_WRITE32(address, value);
        __asm("dsb");
        // TODO: ethan remove
        //printf("IMGP_REG_WRITE32 reg:0x%x val:0x%x\n", address, value);
        return SYNA_IMGP_OK;
    }
    start = pbcmbuf->dv1_head;
    /*if not enough space for storing another 8 bytes, wrap around happens*/
    if (pbcmbuf->subID == CPCB_1)
        end = pbcmbuf->dv2_head;
    else
        end = pbcmbuf->tail;

    if(pbcmbuf->writer == end){
        /*the buffer is full, no space for wrap around*/
        return SYNA_IMGP_EBCMBUFFULL;
    }

    /*save the data to the buffer*/
    bcm_buffer_write(pbcmbuf, address, value);

    return SYNA_IMGP_OK;
}

/**
 * write a block of data to BCM buffer
 * @param[in] *buf - pointer to the buffer descriptor
 *               *pdata - pointer to the data
 *               length - the length of the data to be written to BCM buffer
 * @param[out]: 1 - succeed
 *               0 - register programming buffer is full
 */
INT IMGP_BCMBUF_WriteBlock(BCMBUF *pbcmbuf, UINT32 *pdata, UINT32 length)
{
    UINT32 *end;

    if(!pbcmbuf)
        return SYNA_IMGP_EBADPARAM;

    if (pbcmbuf->subID == CPCB_1)
        end = pbcmbuf->dv2_head;
    else
        end = pbcmbuf->tail;

    if(pbcmbuf->writer > end-(length >> 2)){
        /*the buffer is full*/
        return SYNA_IMGP_EBCMBUFFULL;
    }

    /*save the data to BCM buffer*/
    GaloisMemcpy(pbcmbuf->writer, pdata, length);

    pbcmbuf->writer += (length >> 2);

    return SYNA_IMGP_OK;
}

/**
 * do the hardware transaction
 * @param[in] *buf - pointer to the buffer descriptor
 */
void IMGP_BCMBUF_HardwareTrans(BCMBUF *pbcmbuf, INT block)
{
    HDL_semaphore *pSemHandle;
    HDL_dhub2d *pDhubHandle;
    UINT32 *start;
    int status;
    int dhubID, size;
    UNSG32 FullSts;
#if defined(IMGP_DEBUG)
    INT32 bcmreg_num;
#endif
    INT32 shm_offset;
    unsigned int bcm_sched_cmd[2];

    if(!pbcmbuf)
        return;

    if (pbcmbuf->subID == CPCB_1){
        start = pbcmbuf->dv1_head;
        shm_offset = pbcmbuf->dv1_head - pbcmbuf->head;
    }else{
        start = pbcmbuf->head;
        shm_offset = 0;
    }

    size = (int)pbcmbuf->writer-(int)start;

    if (size <= 0)
        return;

    if(bcm_buffer_dummy_write(pbcmbuf, size/4)) {
        //If dummy entry added then size inc by 8 (8 bytes per dummy entry)
        size += 8;
    }

    shm_offset = shm_offset*4;
    /* flush data in D$ */
    SHM_CleanCache(pbcmbuf->handle, shm_offset, size);
    /* get non-cache physical address for DMA */
    start = (UINT32 *)pbcmbuf->phy_addr;
    start += shm_offset;

#if defined(IMGP_DEBUG)
    bcmreg_num = size / 8;
    if (pbcmbuf->subID == CPCB_1) {
        if (dbg_cpcb1_max_bcmreg_num < bcmreg_num)
            dbg_cpcb1_max_bcmreg_num = bcmreg_num;
    } else {
        if (dbg_vpp_max_bcmreg_num < bcmreg_num)
            dbg_vpp_max_bcmreg_num = bcmreg_num;
    }

    if (dbg_cpcb1_max_bcmreg_num > DV1_BCM_BUFFER_SIZE/4)
    {
        IMGP_DBG_ERROR("ERROR: IMGP DV1 BCM buffer overflow\n");
    }
    if (dbg_cpcb2_max_bcmreg_num > DV2_BCM_BUFFER_SIZE/4)
    {
        IMGP_DBG_ERROR("ERROR: IMGP DV2 BCM buffer overflow\n");
    }
    if (dbg_cpcb3_max_bcmreg_num > DV3_BCM_BUFFER_SIZE/4)
    {
        IMGP_DBG_ERROR("ERROR: IMGP DV3 BCM buffer overflow\n");
    }
    if (dbg_vpp_max_bcmreg_num > BCM_BUFFER_SIZE/4)
    {
        IMGP_DBG_ERROR("ERROR: IMGP BCM buffer overflow\n");
    }
#endif

    do {
        BCM_SCHED_GetFullSts(BCM_SCHED_Q12, &FullSts);
    } while(FullSts);

    /* start BCM engine */
    dhubID = imageProcDhubChMap_imageProc64b_BCM_R;
    pDhubHandle = &IMGP_dhubHandle;

    if (block) {
        pSemHandle = dhub_semaphore(&(pDhubHandle->dhub));
        /* clear possible BCM previous interrupt */
        status = semaphore_chk_full(pSemHandle, dhubID);
        if (status) {
            semaphore_pop(pSemHandle, dhubID, 1);
            semaphore_clr_full(pSemHandle, dhubID);
        }
    }

    /* clear BCM interrupt */
    pSemHandle = dhub_semaphore(&(pDhubHandle->dhub));
    status = semaphore_chk_full(pSemHandle, dhubID);
    while (status) {
        semaphore_pop(pSemHandle, dhubID, 1);
        semaphore_clr_full(pSemHandle, dhubID);
//        IMGP_DBG_INFO("\n **********clear dhub semopore \n");
        status = semaphore_chk_full(pSemHandle, dhubID);
    }

    dhub_channel_generate_cmd(&(pDhubHandle->dhub), dhubID, (INT)start, (INT)size,
                                                                0, 0, 0, 1, (SIGN32 *)bcm_sched_cmd);
    while( !BCM_SCHED_PushCmd(BCM_SCHED_Q12, bcm_sched_cmd, NULL));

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

void IMGP_BCMBUF_Commit_To_CFGQ(int intrType, UINT32 phy_start, UINT32 size, DHUB_CFGQ *cfgQ)
{
    int index;
    unsigned int bcm_sched_cmd[2];

    dhub_channel_generate_cmd(&(IMGP_dhubHandle.dhub), imageProcDhubChMap_imageProc64b_BCM_R,
                                          (INT)phy_start, (INT)size, 0, 0, 0, 1, (SIGN32 *)bcm_sched_cmd);
    while( !(index = BCM_SCHED_PushCmd(BCM_SCHED_Q13, bcm_sched_cmd, (UNSG32 *)(cfgQ->addr + cfgQ->len*2))));

    cfgQ->len += index;
}

/**
 * send a BCM BUF info to a BCM cfgQ
 * @param[in] *pbcmbuf - pointer to the BCMBUF
 *         *cfgQ - target BCM cfgQ
 * NOTE: this API is only called from VBI/VDE ISR.
 */
int IMGP_BCMBUF_To_CFGQ(BCMBUF *pbcmbuf, DHUB_CFGQ *cfgQ)
{
    UINT32 *start, *phy_start;
    INT32 size, shm_offset;
#if defined(IMGP_DEBUG)
    INT32 bcmreg_num;
#endif

    if(!pbcmbuf)
        return SYNA_IMGP_EBADPARAM;

    if (pbcmbuf->subID == CPCB_1)
    {
        start = pbcmbuf->dv1_head;
        shm_offset = pbcmbuf->dv1_head -pbcmbuf->head;

        phy_start = (UINT32 *)pbcmbuf->phy_addr;// TODO: ethan
    }
    else
    {
        start = pbcmbuf->head;
        shm_offset = 0;
        phy_start = (UINT32 *)pbcmbuf->phy_addr; // TODO: ethan
    }

    size = (int)pbcmbuf->writer-(int)start;

    if (size <= 0)
        return SYNA_IMGP_EBADPARAM;

    if(bcm_buffer_dummy_write(pbcmbuf, size/4)) {
        //If dummy entry added then size inc by 8 (8 bytes per dummy entry)
        size += 8;
    }

    shm_offset = shm_offset*4;
    SHM_CleanCache(pbcmbuf->handle, shm_offset,  size);

#if defined(IMGP_DEBUG)
    bcmreg_num = size / 8;
    if (pbcmbuf->subID == CPCB_1) {
        if (dbg_cpcb1_max_bcmreg_num < bcmreg_num)
            dbg_cpcb1_max_bcmreg_num = bcmreg_num;
    } else {
        if (dbg_vpp_max_bcmreg_num < bcmreg_num)
            dbg_vpp_max_bcmreg_num = bcmreg_num;
    }
#endif

    IMGP_BCMBUF_Commit_To_CFGQ(BCM_SCHED_Q13, (unsigned int)phy_start, size, cfgQ);

    return SYNA_IMGP_OK;
}

/**
 * send a raw BCM BUF info to a BCM cfgQ
 * @param[in] pdata - pointer to the data block
 *         length - data length for transaction
 *         *cfgQ - target BCM cfgQ
 * NOTE: this API is only called from VBI/VDE ISR.
 */
int IMGP_BCMBUF_Raw_To_CFGQ(const UINT32 *pdata, UINT32 length, DHUB_CFGQ *cfgQ)
{

    if(!cfgQ)
        return SYNA_IMGP_EBADPARAM;

    if(raw_bcm_buffer_dummy_write((UNSG32 *)pdata, length/8)) {
        //If dummy entry added then size inc by 8 (8 bytess per dummy entry)
        length+=8;
    }
    IMGP_BCMBUF_Commit_To_CFGQ(BCM_SCHED_Q13, (unsigned int)pdata, length, cfgQ);

    return SYNA_IMGP_OK;
}

/**
 * send a BCM cfgQ info to a BCM cfgQ
 * @param[in] src_cfgQ - pointer to the source BCM cfgQ
 *         *cfgQ - target BCM cfgQ
 * NOTE: this API is only called from VBI/VDE ISR.
 */
int IMGP_CFGQ_To_CFGQ(DHUB_CFGQ *src_cfgQ, DHUB_CFGQ *cfgQ)
{

    if((!cfgQ) || (!src_cfgQ))
        return SYNA_IMGP_EBADPARAM;

    if (src_cfgQ->len <= 0)
        return SYNA_IMGP_EBADPARAM;

    if(raw_bcm_buffer_dummy_write((UNSG32 *)src_cfgQ->addr, src_cfgQ->len)) {
        //If dummy entry added then size inc by 1 pair(2 words per dummy entry)
        src_cfgQ->len += 1;
    }

    SHM_CleanCache(src_cfgQ->handle, 0, src_cfgQ->len*8);

    IMGP_BCMBUF_Commit_To_CFGQ(BCM_SCHED_Q13, (INT)src_cfgQ->phy_addr, (INT)src_cfgQ->len*8, cfgQ);

    return SYNA_IMGP_OK;
}

/**
 * commit cfgQ which contains BCM DHUB programming info to interrupt service routine
 * @param[in] *cfgQ - cfgQ
 *         cpcbID - cpcb ID which this cmdQ belongs to
 *         intrType - interrupt type which this cmdQ belongs to
 */
int IMGP_BCMDHUB_CFGQ_Commit(DHUB_CFGQ *cfgQ, int cpcbID, int intrType)
{
    /*trig_event*/
    unsigned int sched_qid = intrType;
    UNSG32 FullSts;
#ifdef BERLIN_BG2_BCM_SCHE_IN_KERNEL
    unsigned int bcm_sched_cmd[3];
#else
    unsigned int bcm_sched_cmd[2];
#endif

    if(!cfgQ)
        return SYNA_IMGP_EBADPARAM;

    if (cfgQ->len <= 0)
        return SYNA_IMGP_EBADPARAM;

    do {
        BCM_SCHED_GetFullSts(sched_qid, &FullSts);
    } while(FullSts);

    SHM_CleanCache(cfgQ->handle, 0, cfgQ->len*8);

    dhub_channel_generate_cmd(&(IMGP_dhubHandle.dhub), imageProcDhubChMap_imageProc64b_BCM_R,
                              (INT)cfgQ->phy_addr, (INT)cfgQ->len*8, 0, 0, 0, 1, (SIGN32 *)bcm_sched_cmd);
#ifdef BERLIN_BG2_BCM_SCHE_IN_KERNEL
    bcm_sched_cmd[2] = sched_qid;
    ioctl(berlin_pe_dev, IMGP_IOCTL_BCM_SCHE_CMD, bcm_sched_cmd);
#else
    while( !BCM_SCHED_PushCmd(sched_qid, bcm_sched_cmd, NULL));
#endif

    return SYNA_IMGP_OK;
}


int IMGP_BCMDHUB_AutoPush(int cpcbID, int intrType, int enable)
{
    /*trig_event*/
    unsigned int sched_qid = intrType;

    BCM_SCHED_AutoPushCmd(sched_qid, enable);

    return SYNA_IMGP_OK;
}

INT IMGP_CFGQ_Create(DHUB_CFGQ *pCfgQ, int size) {

    //Allocate CfgQ
    if(IMGP_SHM32_MALLOC(SHM_DYNAMIC, size, &pCfgQ->handle) != SYNA_IMGP_OK)
        return (SYNA_IMGP_ENOMEM);

    pCfgQ->len = 0;
    pCfgQ->addr = IMGP_SHM_GetVirtualAddress(pCfgQ->handle, 0);
    pCfgQ->phy_addr = IMGP_SHM_GetPhysicalAddress(pCfgQ->handle, 0);

    return SYNA_IMGP_OK;
}

INT IMGP_CFGQ_Destroy(DHUB_CFGQ *pCfgQ) {
    if(pCfgQ->addr) {
        IMGP_SHM_Free(pCfgQ->handle);
        return SYNA_IMGP_OK;
    }

    return (SYNA_IMGP_EBADCALL);
}

INT IMGP_CFGQ_To_BCMBUF(DHUB_CFGQ *pCfgQ, BCMBUF *pbcmbuf) {
    if(pCfgQ->len <= 0) {
        // TODO: ethan remove
        //printf("IMGP_CFGQ_To_BCMBUF: Invalid length\r\n");
        return 0;
    }
    return IMGP_BCMBUF_WriteBlock(pbcmbuf, pCfgQ->addr, pCfgQ->len*8);
}
