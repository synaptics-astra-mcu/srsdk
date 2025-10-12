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

/// @file imgproc_bcmbuf_queue.c 

#include "imgproc_bcmbuf_queue.h"

static INT IMGP_BCMBUF_QUEUE_ShmAlloc(IMGP_SHM_HANDLE *pShmHandle, int size) {
    HRESULT iResult = SYNA_IMGP_OK;

    if ((iResult = SHM_Allocate(SHM_DYNAMIC, size, 1024, &pShmHandle->hShm) != SYNA_IMGP_OK)) {
        goto e_ShmAlloc;
    }

    pShmHandle->size = size;
    pShmHandle->addr = IMGP_SHM_GetVirtualAddress(pShmHandle->hShm, 0);
    pShmHandle->phy_addr = IMGP_SHM_GetPhysicalAddress(pShmHandle->hShm, 0);

e_ShmAlloc:
    return iResult;
}

static INT IMGP_BCMBUF_QUEUE_Free(IMGP_BCMBUF_QUEUE *pBcmBufQueue) {
    int i;

    for(i=0;i<pBcmBufQueue->queueCfg.maxQueueLen;i++) {
        IMGP_BCMBUF_ITEM *pQueueItem = &(pBcmBufQueue->pQueueElements[i]);
        SHM_Release(pQueueItem->bcmBufShmHandle.hShm);
        SHM_Release(pQueueItem->cfgQShmHandle.hShm);
    }
    SHM_Release(pBcmBufQueue->shmHandle.hShm);

    return SYNA_IMGP_OK;
}

static INT IMGP_BCMBUF_QUEUE_Allocate(IMGP_BCMBUF_QUEUE *pBcmBufQueue) {
    HRESULT iResult = SYNA_IMGP_OK;
    int i,j;
    int size;

    size = sizeof(IMGP_BCMBUF_ITEM) * pBcmBufQueue->queueCfg.maxQueueLen;
    if((iResult = IMGP_BCMBUF_QUEUE_ShmAlloc(&pBcmBufQueue->shmHandle, size)) != SYNA_IMGP_OK) {
        goto e_AllocateBcmQueue;
    }
    pBcmBufQueue->pQueueElements = pBcmBufQueue->shmHandle.addr;
    memset(pBcmBufQueue->pQueueElements, 0, size);

    for(i=0;i<pBcmBufQueue->queueCfg.maxQueueLen;i++) {
        IMGP_BCMBUF_ITEM *pQueueItem = &(pBcmBufQueue->pQueueElements[i]);
        size = sizeof(BCMBUF) * pBcmBufQueue->queueCfg.maxBcmBuf;
        if((iResult = IMGP_BCMBUF_QUEUE_ShmAlloc(&pQueueItem->bcmBufShmHandle, size)) != SYNA_IMGP_OK) {
            goto e_AllocateBcmQueue1;
        }
        pQueueItem->pBcmBuf = pQueueItem->bcmBufShmHandle.addr;
        memset(pQueueItem->pBcmBuf, 0, size);
    }

    for(i=0;i<pBcmBufQueue->queueCfg.maxQueueLen;i++) {
        IMGP_BCMBUF_ITEM *pQueueItem = &(pBcmBufQueue->pQueueElements[i]);
        size = sizeof(DHUB_CFGQ) * pBcmBufQueue->queueCfg.maxDhubCfgQ;
        if((iResult = IMGP_BCMBUF_QUEUE_ShmAlloc(&pQueueItem->cfgQShmHandle, size)) != SYNA_IMGP_OK) {
            goto e_AllocateBcmQueue2;
        }
        pQueueItem->pCfgQ = pQueueItem->cfgQShmHandle.addr;
        memset(pQueueItem->pCfgQ, 0, size);
    }

    goto e_AllocateBcmQueue;

e_AllocateBcmQueue2:
    for(j=0;j<i;j++) {
        IMGP_BCMBUF_ITEM *pQueueItem = &(pBcmBufQueue->pQueueElements[i]);
        SHM_Release (pQueueItem->cfgQShmHandle.hShm);
    }
    i = pBcmBufQueue->queueCfg.maxQueueLen;

e_AllocateBcmQueue1:
    for(j=0;j<i;j++) {
        IMGP_BCMBUF_ITEM *pQueueItem = &(pBcmBufQueue->pQueueElements[i]);
        SHM_Release (pQueueItem->bcmBufShmHandle.hShm);
    }
    SHM_Release (pBcmBufQueue->shmHandle.hShm);

e_AllocateBcmQueue:
    return iResult;
}

/**
 * allocate register programming buffer queue
 * @param[in] *pBcmBufQueue - pointer to a queue to be created/initialized
 * @param[out]:  1 - succeed
 *          0 - failed to initialize a BCM buffer queue
 */
int IMGP_BCMBUF_QUEUE_Create(IMGP_BCMBUF_QUEUE *pBcmBufQueue) {
    HRESULT iResult = SYNA_IMGP_OK;
    int i,j,k,l,maxL;

    if (!pBcmBufQueue || (pBcmBufQueue->queueCfg.maxQueueLen <= 0) ||
            (pBcmBufQueue->queueCfg.bcmBufSize <= 0) || (pBcmBufQueue->queueCfg.dmaCmdSize <= 0))
        return (SYNA_IMGP_EBADPARAM);

    //Allocate/create BCM Queue
    if( (iResult = IMGP_BCMBUF_QUEUE_Allocate(pBcmBufQueue)) != SYNA_IMGP_OK) {
        goto eCreateBcmQueue;
    }

    //Allocate/create BCM & CFGQ
    for(i=0;i<pBcmBufQueue->queueCfg.maxQueueLen;i++) {
        IMGP_BCMBUF_ITEM *pQueueItem = &(pBcmBufQueue->pQueueElements[i]);
        for(j=0;j<pBcmBufQueue->queueCfg.maxBcmBuf;j++) {
            if((iResult = IMGP_BCMBUF_Create(&pQueueItem->pBcmBuf[j], pBcmBufQueue->queueCfg.bcmBufSize)) != SYNA_IMGP_OK)  {
                goto eCreateBcmQueue1;
            }
            IMGP_BCMBUF_Reset(&pQueueItem->pBcmBuf[j]);
            IMGP_BCMBUF_Select(&pQueueItem->pBcmBuf[j], 0);
        }
    }

    for(i=0;i<pBcmBufQueue->queueCfg.maxQueueLen;i++) {
        IMGP_BCMBUF_ITEM *pQueueItem = &(pBcmBufQueue->pQueueElements[i]);
        for(j=0;j<pBcmBufQueue->queueCfg.maxDhubCfgQ;j++) {
            if((iResult = IMGP_CFGQ_Create(&pQueueItem->pCfgQ[j], pBcmBufQueue->queueCfg.dmaCmdSize)) != SYNA_IMGP_OK)  {
                goto eCreateBcmQueue2;
            }
            pQueueItem->pCfgQ[j].len = 0;
        }
    }

    //Push all the items to the queue
    for(i=0;i<pBcmBufQueue->queueCfg.maxQueueLen;i++) {
        IMGP_BCMBUF_ITEM *pQueueItem = &(pBcmBufQueue->pQueueElements[i]);
        IMGP_BCMBUF_QUEUE_push(pBcmBufQueue, pQueueItem);
    }

    goto eCreateBcmQueue;


eCreateBcmQueue2:
    for(k=0;k<i;k++) {
        maxL = (k==(i-1))? j : pBcmBufQueue->queueCfg.maxDhubCfgQ;
        IMGP_BCMBUF_ITEM *pQueueItem = &(pBcmBufQueue->pQueueElements[k]);
        for(l=0;l<maxL;l++) {
            IMGP_CFGQ_Destroy(&pQueueItem->pCfgQ[l]);
        }
    }

    i = pBcmBufQueue->queueCfg.maxQueueLen;
    j = pBcmBufQueue->queueCfg.maxBcmBuf;
eCreateBcmQueue1:
    for(k=0;k<i;k++) {
        maxL = (k==(i-1))? j : pBcmBufQueue->queueCfg.maxBcmBuf;
        IMGP_BCMBUF_ITEM *pQueueItem = &(pBcmBufQueue->pQueueElements[k]);
        for(l=0;l<maxL;l++) {
            IMGP_BCMBUF_Destroy(&pQueueItem->pBcmBuf[l]);
        }
    }
    IMGP_BCMBUF_QUEUE_Free(pBcmBufQueue);
eCreateBcmQueue:

    return iResult;
}

/**
 * free register programming buffer queue
 * @param[in] *pBcmBufQueue - pointer to a queue to be freed
 * @param[out]:  1 - succeed
 *          0 - failed to free a BCM buffer queue
 */
int IMGP_BCMBUF_QUEUE_Destroy(IMGP_BCMBUF_QUEUE *pBcmBufQueue) {
    int i,j;

    for(i=0;i<pBcmBufQueue->queueCfg.maxQueueLen;i++) {
        IMGP_BCMBUF_ITEM *pQueueItem = &(pBcmBufQueue->pQueueElements[i]);
        for(j=0;j<pBcmBufQueue->queueCfg.maxDhubCfgQ;j++) {
            IMGP_CFGQ_Destroy(&pQueueItem->pCfgQ[j]);
        }
        for(j=0;j<pBcmBufQueue->queueCfg.maxBcmBuf;j++) {
            IMGP_BCMBUF_Destroy(&pQueueItem->pBcmBuf[j]);
        }
    }

    IMGP_BCMBUF_QUEUE_Free(pBcmBufQueue);

    return SYNA_IMGP_OK;
}


/**
 * reset bcmbuf queue to be empty state
 * @param[in] *pBcmBufQueue - pionter to a bcmbuf queue
 * @param[out]:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 */
int IMGP_BCMBUF_QUEUE_Reset(IMGP_BCMBUF_QUEUE *pBcmBufQueue) {

    isp_rqstq_reset(&(pBcmBufQueue->bcmbufQueue));

    return SYNA_IMGP_OK;
}

/**
 * push a bcmbuf into bcmbuf queue
 * @param[in] *pBcmBufQueue - pointer to bcmbuf queue
 *         *pBcmBufQueueElement - pointer to a bcmbuf or IMGP_BCMBUF_ITEM
 * @param[out]: 1 - succeed
 *         0 - fail: frame queue is full
 */
int IMGP_BCMBUF_QUEUE_push(IMGP_BCMBUF_QUEUE *pBcmBufQueue, IMGP_BCMBUF_ITEM *pBcmBufQueueElement) {

    isp_rqstq_push(&(pBcmBufQueue->bcmbufQueue), pBcmBufQueueElement);

    return SYNA_IMGP_OK;
}

/**
 * pop a bcmbuf out of a bcmbuf queue
 *           but actually without update head pointer.
 * @param[in] *pBcmBufQueue - pointer to a bcmbuf queue
 *         **pBcmBufQueueElement - pointer to the bcmbuf
 * @param[out]: 1 - succeed
 *         0 - command queue is empty, no command is available
 * NOTE: use pop_commit to actually update head pointer.
 */
int IMGP_BCMBUF_QUEUE_pop(IMGP_BCMBUF_QUEUE *pBcmBufQueue, void **pBcmBufQueueElement) {

    isp_rqstq_pop(&(pBcmBufQueue->bcmbufQueue), (void**)pBcmBufQueueElement);

    return SYNA_IMGP_OK;
}

/**
 * commit previous pop operation
 *           by actually update head pointer.
 * @param[in] *pBcmBufQueue - pointer to a bcmbuf queue
 * @param[out]: 1 - succeed
 *         0 - command queue is empty, no command is available
 */
int IMGP_BCMBUF_QUEUE_pop_commit(IMGP_BCMBUF_QUEUE *pBcmBufQueue) {

    isp_rqstq_pop_commit(&(pBcmBufQueue->bcmbufQueue));

    return SYNA_IMGP_OK;
}

/**
 * Get the number of request pending in the queue
 * @param[in] *pBcmBufQueue - pointer to a bcmbuf queue
 * @param[out]: number of request pending in the queue
 */
int IMGP_BCMBUF_QUEUE_get_count(IMGP_BCMBUF_QUEUE *pBcmBufQueue) {
    return isp_rqstq_get_count(&(pBcmBufQueue->bcmbufQueue));
}

/**
 * reset a register programming buffer
 * @param[in] *pBcmBufQueue - pointer to bcmbuf queue
 *         *pBcmBufQueueElement - pointer to a bcmbuf or IMGP_BCMBUF_ITEM
 * @param[out]:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 */
int IMGP_BCMBUF_QUEUE_Element_Reset(IMGP_BCMBUF_QUEUE *pBcmBufQueue, IMGP_BCMBUF_ITEM *pBcmBufQueueElement) {
    int i;

    for(i=0;i<pBcmBufQueue->queueCfg.maxBcmBuf;i++) {
        IMGP_BCMBUF_Reset(&pBcmBufQueueElement->pBcmBuf[i]);
        IMGP_BCMBUF_Select(&pBcmBufQueueElement->pBcmBuf[i], 0);
    }

    for(i=0;i<pBcmBufQueue->queueCfg.maxDhubCfgQ;i++) {
        pBcmBufQueueElement->pCfgQ[i].len = 0;
    }

    return SYNA_IMGP_OK;
}

/**
 * selest BCM sub-buffer to use
 * @param[in] *pBcmBufQueue - pointer to bcmbuf queue
 *         *pBcmBufQueueElement - pointer to a bcmbuf or IMGP_BCMBUF_ITEM
 *         subID - DV_1, DV_2, DV_3
 */
void IMGP_BCMBUF_QUEUE_Element_Select(IMGP_BCMBUF_QUEUE *pBcmBufQueue, IMGP_BCMBUF_ITEM *pBcmBufQueueElement, int subID) {
    int i;

    for(i=0;i<pBcmBufQueue->queueCfg.maxBcmBuf;i++) {
        IMGP_BCMBUF_Reset(&pBcmBufQueueElement->pBcmBuf[i]);
        IMGP_BCMBUF_Select(&pBcmBufQueueElement->pBcmBuf[i], subID);
    }

    for(i=0;i<pBcmBufQueue->queueCfg.maxDhubCfgQ;i++) {
        pBcmBufQueueElement->pCfgQ[i].len = 0;
    }
}
