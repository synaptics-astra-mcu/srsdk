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
* \file    framequeue.c
*
* \brief   This file contains the implementation of the frame descriptor
*          queue (ring buffer) used by the LCDC driver.
*
*/

#define _FRAMEQUEUE_C_
#include "string.h"
#include "com_type.h"
#include "framequeue.h"
#include "lcdc_shm.h"

#define WRAPAROUND(a)    (((a)>=MAX_NUM_FRAMES)?0:(a))

/*************************************************
 * FUNCTION: reset frame queue to be empty state
 * PARAMS: *frmq - pionter to a frame queue
 *
 ************************************************/
void frmq_reset(FRAMEQUEUE *frmq)
{
    /* reset read/write pointer of frame queue */
    /* the frame queue is empty when read pointer equals write pointer */
    frmq->shadow_head = 0;
    frmq->head = 0;
    frmq->tail = 0;

    /* reset frame pointers to NULL in frame queue */
    GaloisMemSet(frmq->frame_descrs, 0, sizeof(void *)*MAX_NUM_FRAMES);

    MV_OSAL_Mutex_Create(&(frmq->frmq_lock));
    return;
}


/*********************************************************
 * FUNCTION: push a frame descriptor into frame queue
 * PARAMS: *frmq - pointer to frame queue
 *         *frm_descr - pointer to a frame descriptor
 * RETURN: 1 - succeed
 *         0 - fail: frame queue is full
 ********************************************************/
int frmq_push(FRAMEQUEUE *frmq, void *frm_descr)
{
    MV_OSAL_Mutex_Lock(frmq->frmq_lock);

    /* first check whether frame queue is full */
    if (WRAPAROUND(frmq->tail+1)==frmq->head) {
        MV_OSAL_Mutex_Unlock(frmq->frmq_lock);
        return 0;
    }

    /* push frame descriptor into frame queue if not full */
    frmq->frame_descrs[frmq->tail] = frm_descr;

    /*Ensure data/desc is visible to other core before updating pointer*/
    MV_OSAL_dataMemBarrier();

    /* update shadow write pointer */
    frmq->tail = WRAPAROUND(frmq->tail+1);

    MV_OSAL_Mutex_Unlock(frmq->frmq_lock);

    return 1;
}

/******************************************************************
 * FUNCTION: pop a frame descriptor out of a frame queue
 *           but actually without update head pointer.
 * PARAMS: *frmq - pointer to a frame queue
 *         **frm_descr - pointer to the frame descriptor
 * RETURN: 1 - succeed
 *         0 - command queue is empty, no command is available
 * NOTE: use pop_commit to actually update head pointer.
 *****************************************************************/
int frmq_pop(FRAMEQUEUE *frmq, void **frm_descr)
{
    MV_OSAL_Mutex_Lock(frmq->frmq_lock);

    /* first check whether frame queue is empty */
    if (frmq->head==frmq->tail) {
        MV_OSAL_Mutex_Unlock(frmq->frmq_lock);
        return 0;
    }

    /* pop a frame descriptor from frame queue if not empty */
    *frm_descr = frmq->frame_descrs[frmq->head];

    /* update shadow read pointer */
    frmq->shadow_head = WRAPAROUND(frmq->head+1);

    MV_OSAL_Mutex_Unlock(frmq->frmq_lock);

    return 1;
}

/******************************************************************
 * FUNCTION: commit previous pop operation
 *           by actually update head pointer.
 * PARAMS: *frmq - pointer to a frame queue
 * RETURN: 1 - succeed
 *         0 - command queue is empty, no command is available
 *****************************************************************/
int frmq_pop_commit(FRAMEQUEUE *frmq)
{
    /* update shadow read pointer */
    frmq->head = frmq->shadow_head;

    return 1;
}


