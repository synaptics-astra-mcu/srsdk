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

/// @file imgproc_bcmbuf_queue.h
#ifndef __BCMBUF_QUEUE_H__
#define __BCMBUF_QUEUE_H__

#include "OSAL_api.h"
#include "com_type.h"
#include "imgproc_shm.h"
#include "imgproc_com.h"
#include "imgproc_bcmbuf.h"
#include "imgproc_rqstq.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum _IMGP_BCMBUF_ITEM_TYPE_ {
    IMGP_BCMBUF_ITEM_PRE_BCM_NDX,  // Need program before CfgQ[Dhub]
    IMGP_BCMBUF_ITEM_POST_BCM_NDX, // Need program after CfgQ[Dhub]
    IMGP_BCMBUF_ITEM_MAX
}IMGP_BCMBUF_ITEM_TYPE;

typedef enum _IMGP_CFGQ_ITEM_TYPE_ {
    IMGP_CFGQ_ITEM_DHUB_CFGQ_NDX,
    IMGP_CFGQ_ITEM_FINAL_CGQ_NDX,
    IMGP_CFGQ_ITEM_MAX
}IMGP_CFGQ_ITEM_TYPE;

typedef struct IMGP_SHM_HANDLE_T
{
    SHM_HANDLE  hShm;
    void *addr, *phy_addr;
    int size;
}IMGP_SHM_HANDLE;

typedef struct _IMGP_BCMBUF_QUEUE_CFG_ {
    //Max numbe of BCMBUF item - 2 for ping-pong implementation
    int maxQueueLen;

    //Configure bcmbuf - number of bcmbuf and its size
    int maxBcmBuf;
    int bcmBufSize;

    //Configure cfgq - number of cfgq and its size
    int maxDhubCfgQ;
    int dmaCmdSize;
}IMGP_BCMBUF_QUEUE_CFG;


typedef struct _IMGP_BCMBUF_ITEM_ {
    IMGP_SHM_HANDLE bcmBufShmHandle;
    BCMBUF *pBcmBuf;

    IMGP_SHM_HANDLE cfgQShmHandle;
    DHUB_CFGQ *pCfgQ;
}IMGP_BCMBUF_ITEM;

typedef struct _IMGP_BCMBUF_QUEUE_ {
    IMGP_BCMBUF_QUEUE_CFG queueCfg;

    IMGP_SHM_HANDLE shmHandle;
    IMGP_BCMBUF_ITEM *pQueueElements;

    IMGP_REQUEST_QUEUE bcmbufQueue;
}IMGP_BCMBUF_QUEUE;

/***************************************************************
 * FUNCTION: allocate register programming buffer queue
 * PARAMS: *pQueue - pointer to a queue to be created/initialized
 * RETURN:  1 - succeed
 *          0 - failed to initialize a BCM buffer queue
 ****************************************************************/
int IMGP_BCMBUF_QUEUE_Create(IMGP_BCMBUF_QUEUE *pQueue);

/***************************************************************
 * FUNCTION: free register programming buffer queue
 * PARAMS: *pQueue - pointer to a queue to be freed
 * RETURN:  1 - succeed
 *          0 - failed to free a BCM buffer queue
 ****************************************************************/
int IMGP_BCMBUF_QUEUE_Destroy(IMGP_BCMBUF_QUEUE *pQueue);


/*************************************************
 * FUNCTION: reset bcmbuf queue to be empty state
 * PARAMS: *pBcmBufQueue - pionter to a bcmbuf queue
 * RETURN:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 ****************************************************************/
int IMGP_BCMBUF_QUEUE_Reset(IMGP_BCMBUF_QUEUE *pBcmBufQueue);

/*********************************************************
 * FUNCTION: push a bcmbuf into bcmbuf queue
 * PARAMS: *pBcmBufQueue - pointer to bcmbuf queue
 *         *pBcmBufQueueElement - pointer to a bcmbuf or IMGP_BCMBUF_ITEM
 * RETURN: 1 - succeed
 *         0 - fail: frame queue is full
 ********************************************************/
int IMGP_BCMBUF_QUEUE_push(IMGP_BCMBUF_QUEUE *pBcmBufQueue, IMGP_BCMBUF_ITEM *pBcmBufQueueElement);

/******************************************************************
 * FUNCTION: pop a bcmbuf out of a bcmbuf queue
 *           but actually without update head pointer.
 * PARAMS: *pBcmBufQueue - pointer to a bcmbuf queue
 *         **pBcmBufQueueElement - pointer to the bcmbuf
 * RETURN: 1 - succeed
 *         0 - command queue is empty, no command is available
 * NOTE: use pop_commit to actually update head pointer.
 *****************************************************************/
int IMGP_BCMBUF_QUEUE_pop(IMGP_BCMBUF_QUEUE *pBcmBufQueue, void **pBcmBufQueueElement);

/******************************************************************
 * FUNCTION: commit previous pop operation
 *           by actually update head pointer.
 * PARAMS: *pBcmBufQueue - pointer to a bcmbuf queue
 * RETURN: 1 - succeed
 *         0 - command queue is empty, no command is available
 *****************************************************************/
int IMGP_BCMBUF_QUEUE_pop_commit(IMGP_BCMBUF_QUEUE *pBcmBufQueue);

/******************************************************************
 * FUNCTION: Get the number of request pending in the queue
 * PARAMS: *pBcmBufQueue - pointer to a bcmbuf queue
 * RETURN: number of request pending in the queue
 *****************************************************************/
int IMGP_BCMBUF_QUEUE_get_count(IMGP_BCMBUF_QUEUE *pBcmBufQueue);

/***************************************************************
 * FUNCTION: reset a register programming buffer
 * PARAMS: *pBcmBufQueue - pointer to bcmbuf queue
 *         *pBcmBufQueueElement - pointer to a bcmbuf or IMGP_BCMBUF_ITEM
 * RETURN:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 ****************************************************************/
int IMGP_BCMBUF_QUEUE_Element_Reset(IMGP_BCMBUF_QUEUE *pBcmBufQueue, IMGP_BCMBUF_ITEM *pBcmBufQueueElement);

/*********************************************************
 * FUNCTION: selest BCM sub-buffer to use
 * PARAMS: *pBcmBufQueue - pointer to bcmbuf queue
 *         *pBcmBufQueueElement - pointer to a bcmbuf or IMGP_BCMBUF_ITEM
 *         subID - DV_1, DV_2, DV_3
 ********************************************************/
void IMGP_BCMBUF_QUEUE_Element_Select(IMGP_BCMBUF_QUEUE *pBcmBufQueue, IMGP_BCMBUF_ITEM *pBcmBufQueueElement, int subID);

#ifdef __cplusplus
}
#endif

#endif

