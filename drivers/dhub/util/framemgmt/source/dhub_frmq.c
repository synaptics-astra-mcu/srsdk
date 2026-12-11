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

#include "com_type.h"
#include "dhub_frmq.h"

/**
 * FUNCTION: reset frame queue to be empty state
 *          After reset, size of queue will be reverted to default max
 * PARAMS: *frmq - pionter to a frame queue
 *
 */
void DHUB_FRMQ_Reset(DHUB_FRMQ *frmq)
{
    /* reset read/write pointer of frame queue */
    /* the frame queue is empty when read pointer equals write pointer */
    if(frmq)
    {
        DHUB_FRMQ_TRACE("Frame reset in queue \n");
    }
    frmq->head = 0;
    frmq->tail = MAX_NUM_DHUB_FRAMES - 1;
    frmq->total_size = MAX_NUM_DHUB_FRAMES;
    frmq->cur_size = 0;

    /* reset frame pointers to NULL in frame queue */
    GaloisMemSet(frmq->frame_descrs, 0, sizeof(void *)*MAX_NUM_DHUB_FRAMES);

}

/**
 * FUNCTION: reset frame queue to be empty state
 * PARAMS: *frmq - pionter to a frame queue
 *          size - New size of the queue
 * RETURN: 0 - succeed
 *         1- fail
 */
DHUB_QUEUE_ERROR DHUB_FRMQ_Resize(DHUB_FRMQ *frmq, unsigned int size)
{
    int ret = DHUB_QUEUE_FAIL;
    /* reset read/write pointer of frame queue */
    do 
    {
        if (frmq == NULL)
        {
            break;
        }
        if (size < 1)
        {
            DHUB_FRMQ_TRACE("Minimum Queue size is 1\n");
            break;
        }
        if (size > MAX_NUM_DHUB_FRAMES)
        {
            DHUB_FRMQ_TRACE("Maximum queue size allowed is %d\n", MAX_NUM_DHUB_FRAMES);
        }
        if (frmq->cur_size > size)
        {
            DHUB_FRMQ_TRACE("Operation aborted to avoid data loss\n");
            break;
        }
        frmq->tail = size - 1;
        frmq->total_size = size;
        ret = DHUB_QUEUE_SUCCESS;
    } while (0);
    return ret;

}
/**
 * FUNCTION: Return queue size
 * PARAMS: *frmq - pointer to frame queue
 * RETURN: 1 - Size
 *         -1 - Fail
 */
int DHUB_FRMQ_CurSize(DHUB_FRMQ *frmq)
{
    if (frmq)
    {
        return frmq->cur_size;  
    }
    return DHUB_QUEUE_FAIL;
}
/**
 * FUNCTION: check if frame queue is full
 * PARAMS: *frmq - pointer to frame queue
 * RETURN: 1 - full
 *         0 - not full
 */
DHUB_QUEUE_ERROR DHUB_FRMQ_IsFull(DHUB_FRMQ *frmq)
{
    int ret = DHUB_QUEUE_SUCCESS;
    /* first check whether frame queue is full */
    if (frmq->cur_size == frmq->total_size)
    {
        ret = DHUB_QUEUE_ERR_FULL;
    }
    return ret;
}

/**
 * FUNCTION: check if frame queue is empty 
 * PARAMS: *frmq - pointer to frame queue
 * RETURN: 1 - empty
 *         0 - not empty
 */
DHUB_QUEUE_ERROR DHUB_FRMQ_IsEmpty(DHUB_FRMQ *frmq)
{
    int ret = DHUB_QUEUE_SUCCESS;
    if (frmq->cur_size == 0)
    {
        ret = DHUB_QUEUE_ERR_EMPTY;
    }
    return ret;
}


/**
 * FUNCTION: push a frame descriptor into frame queue
 * PARAMS: *frmq - pointer to frame queue
 *         *frm_descr - pointer to a frame descriptor
 * RETURN: 0 - succeed
 *         1 - fail: frame queue is full
 */
DHUB_QUEUE_ERROR DHUB_FRMQ_Push(DHUB_FRMQ *frmq, void *frmDescr)
{
    int ret = DHUB_QUEUE_SUCCESS;
    /* first check whether frame queue is full */
    if (DHUB_FRMQ_IsFull(frmq))
    {
        ret = DHUB_QUEUE_ERR_FULL;
        DHUB_FRMQ_TRACE("Frame queue full \n");
    }
    else
    {  
        frmq->tail = (frmq->tail + 1) % frmq->total_size;
        /* push frame descriptor into frame queue if not full */
        frmq->frame_descrs[frmq->tail] = frmDescr;
        frmq->cur_size = frmq->cur_size + 1;
        /* update temporary write pointer */
    }
    return ret;
}

/**
 * FUNCTION: pop a frame descriptor out of a frame queue
 * PARAMS: *frmq - pointer to a frame queue
 *         **frm_descr - pointer to the frame descriptor
 * RETURN: 0 - succeed
 *         1 - frame queue is empty, no frame is available
 */
DHUB_QUEUE_ERROR DHUB_FRMQ_Pop(DHUB_FRMQ *frmq, void **frmDescr)
{
    int ret = DHUB_QUEUE_SUCCESS;
    /* first check whether frame queue is empty */
    if (DHUB_FRMQ_IsEmpty(frmq))
    {
        ret = DHUB_QUEUE_ERR_EMPTY;
    }
    else
    {
        /* pop a frame descriptor from frame queue if not empty */
        *frmDescr = frmq->frame_descrs[frmq->head];
        /* update read pointer */
        frmq->head = (frmq->head + 1) % frmq->total_size;
        frmq->cur_size = frmq->cur_size - 1;
    }
    return ret;
}
