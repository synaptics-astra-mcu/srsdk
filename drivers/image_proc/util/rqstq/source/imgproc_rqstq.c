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

#define _IMGP_REQUEST_QUEUE_C_

#include "com_type.h"
#include "imgproc_rqstq.h"

#define WRAPAROUND(a)    (((a)>=MAX_NUM_FRAMES)?0:(a))


/*************************************************
 * FUNCTION: reset frame queue to be empty state
 * PARAMS: *request_queue - pionter to a frame queue
 *
 ************************************************/
void isp_rqstq_reset(IMGP_REQUEST_QUEUE *request_queue)
{
    /* reset read/write pointer of frame queue */
    /* the frame queue is empty when read pointer equals write pointer */
    request_queue->shadow_head = 0;
    request_queue->shadow_tail = 0;
    request_queue->head = 0;
    request_queue->tail = 0;
    request_queue->count = 0;

    /* reset frame pointers to NULL in frame queue */
    GaloisMemSet(request_queue->request_descrs, 0, sizeof(void *)*MAX_NUM_FRAMES);

    return;
}


/*********************************************************
 * FUNCTION: push a frame descriptor into frame queue
 * PARAMS: *request_queue - pointer to frame queue
 *         *request_descr - pointer to a frame descriptor
 * RETURN: 1 - succeed
 *         0 - fail: frame queue is full
 ********************************************************/
int isp_rqstq_push(IMGP_REQUEST_QUEUE *request_queue, void *request_descr)
{
    /* first check whether frame queue is full */
    if (WRAPAROUND(request_queue->tail+1)==request_queue->head)
        return 0;

    /* push frame descriptor into frame queue if not full */
    request_queue->request_descrs[request_queue->tail] = request_descr;

#ifdef IMGP_RQSTQ_LOCK_ENABLE
    MV_OSAL_Mutex_Lock(request_queue->isp_rqstq_lock);
#endif

    /* update shadow write pointer */
    request_queue->tail = WRAPAROUND(request_queue->tail+1);
    request_queue->count++;

#ifdef IMGP_RQSTQ_LOCK_ENABLE
    MV_OSAL_Mutex_Unlock(request_queue->isp_rqstq_lock);
#endif

    return 1;
}

/******************************************************************
 * FUNCTION: pop a frame descriptor out of a frame queue
 *           but actually without update head pointer.
 * PARAMS: *request_queue - pointer to a frame queue
 *         **request_descr - pointer to the frame descriptor
 * RETURN: 1 - succeed
 *         0 - command queue is empty, no command is available
 * NOTE: use pop_commit to actually update head pointer.
 *****************************************************************/
int isp_rqstq_pop(IMGP_REQUEST_QUEUE *request_queue, void **request_descr)
{
    /* first check whether frame queue is empty */
    if (request_queue->head==request_queue->tail)
        return 0;

    /* pop a frame descriptor from frame queue if not empty */
    *request_descr = request_queue->request_descrs[request_queue->head];

    /* update shadow read pointer */
    request_queue->shadow_head = WRAPAROUND(request_queue->head+1);

    return 1;
}

/******************************************************************
 * FUNCTION: commit previous pop operation
 *           by actually update head pointer.
 * PARAMS: *request_queue - pointer to a frame queue
 * RETURN: 1 - succeed
 *         0 - command queue is empty, no command is available
 *****************************************************************/
int isp_rqstq_pop_commit(IMGP_REQUEST_QUEUE *request_queue)
{
#ifdef IMGP_RQSTQ_LOCK_ENABLE
    MV_OSAL_Mutex_Lock(request_queue->isp_rqstq_lock);
#endif

    /* update shadow read pointer */
    if(request_queue->head != request_queue->shadow_head) {
        request_queue->head = request_queue->shadow_head;
        request_queue->count--;
    }

#ifdef IMGP_RQSTQ_LOCK_ENABLE
    MV_OSAL_Mutex_Unlock(request_queue->isp_rqstq_lock);
#endif

    return 1;
}

/******************************************************************
 * FUNCTION: Get the number of request pending in the queue
 * PARAMS: *request_queue - pointer to a frame queue
 * RETURN: number of request pending in the queue
 *****************************************************************/
int isp_rqstq_get_count(IMGP_REQUEST_QUEUE *request_queue)
{
    return request_queue->count;
}

/*********************************************************
 * FUNCTION: push a frame descriptor into frame queue
 * PARAMS: *request_queue - pointer to frame queue
 *         *request_descr - pointer to a frame descriptor
 * RETURN: 1 - succeed
 *         0 - fail: frame queue is full
 ********************************************************/
int isp_rqstq_push_shadow(IMGP_REQUEST_QUEUE *request_queue, void *request_descr)
{
    /* first check whether frame queue is full */
    if (WRAPAROUND(request_queue->tail+1)==request_queue->head)
        return 0;

    /* push frame descriptor into frame queue if not full */
    request_queue->request_descrs[request_queue->tail] = request_descr;

#ifdef IMGP_RQSTQ_LOCK_ENABLE
    MV_OSAL_Mutex_Lock(request_queue->isp_rqstq_lock);
#endif

    /* update shadow write pointer */
    request_queue->shadow_tail = WRAPAROUND(request_queue->tail+1);

#ifdef IMGP_RQSTQ_LOCK_ENABLE
    MV_OSAL_Mutex_Unlock(request_queue->isp_rqstq_lock);
#endif

    return 1;
}

/******************************************************************
 * FUNCTION: commit previous push shadow operation
 *           by actually update tail pointer.
 * PARAMS: *request_queue - pointer to a frame queue
 * RETURN: 1 - succeed
 *         0 - command queue is empty, no command is available
 *****************************************************************/
int isp_rqstq_push_shadow_commit(IMGP_REQUEST_QUEUE *request_queue)
{
#ifdef IMGP_RQSTQ_LOCK_ENABLE
    MV_OSAL_Mutex_Lock(request_queue->isp_rqstq_lock);
#endif

    /* update shadow read pointer */
    if(request_queue->tail != request_queue->shadow_tail) {
        request_queue->tail = request_queue->shadow_tail;
        request_queue->count++;
    }

#ifdef IMGP_RQSTQ_LOCK_ENABLE
    MV_OSAL_Mutex_Unlock(request_queue->isp_rqstq_lock);
#endif

    return 1;
}

/******************************************************************
 * FUNCTION: retrieve uncommited frame descriptor pushed into frame queue
 *           i.e. read from the tail instead of head
 * PARAMS: *request_queue - pointer to a frame queue
 *         **request_descr - pointer to the frame descriptor
 * RETURN: 1 - succeed
 *         0 - command queue is empty, no command is available
 * NOTE: use pop_commit to actually update head pointer.
 *****************************************************************/
int isp_rqstq_pop_shadow(IMGP_REQUEST_QUEUE *request_queue, void **request_descr)
{
    /* first check whether frame is temporariy pushed*/
    if (request_queue->tail==request_queue->shadow_tail)
        return 0;

    /* pop a frame descriptor from frame queue if some uncommited frame is pushed*/
    *request_descr = request_queue->request_descrs[request_queue->tail];

    return 1;
}

/******************************************************************
 * FUNCTION: Push the frame descriptor into frame queue at
 *           shadow_tail.
 * PARAMS: *request_queue - pointer to a frame queue
 *         **request_descr - pointer to the frame descriptor
 * RETURN: 1 - succeed
 *         0 - command queue is full
 * NOTE: This is usefull especially for recycleq. Frames that
 *       frames that need to be reused can be pushed using this.
 *****************************************************************/
int isp_rqstq_push_shadow_recycle(IMGP_REQUEST_QUEUE *request_queue, void *request_descr)
{
    /* first check whether frame queue is full */
    if (WRAPAROUND(request_queue->shadow_tail+1)==request_queue->head)
        return 0;

    /* push frame descriptor into frame queue if not full */
    request_queue->request_descrs[request_queue->shadow_tail] = request_descr;

#ifdef IMGP_RQSTQ_LOCK_ENABLE
    MV_OSAL_Mutex_Lock(request_queue->isp_rqstq_lock);
#endif

    /* update shadow write pointer */
    request_queue->shadow_tail = WRAPAROUND(request_queue->shadow_tail+1);

#ifdef IMGP_RQSTQ_LOCK_ENABLE
    MV_OSAL_Mutex_Unlock(request_queue->isp_rqstq_lock);
#endif
    return 0; // TODO: ethan
}

/******************************************************************
 * FUNCTION: Push the frame descriptor into frame queue at
 *           tail.
 * PARAMS: *request_queue - pointer to a frame queue
 *         **request_descr - pointer to the frame descriptor
 * RETURN: 1 - succeed
 *         0 - command queue is full
 * NOTE: This is usefull especially for recycleq. Frames
 *       are pushed to the queue using this.
 *****************************************************************/
int isp_rqstq_push_recycle(IMGP_REQUEST_QUEUE *request_queue, void *request_descr)
{
    /* first check whether frame queue is full */
    if (WRAPAROUND(request_queue->tail+1)==request_queue->head)
        return 0;

    /* push frame descriptor into frame queue if not full */
    request_queue->request_descrs[request_queue->tail] = request_descr;

#ifdef IMGP_RQSTQ_LOCK_ENABLE
    MV_OSAL_Mutex_Lock(request_queue->isp_rqstq_lock);
#endif

    /* if shadow tail and tail are equal then they have to move together */
    if(request_queue->tail == request_queue->shadow_tail)
        request_queue->shadow_tail = WRAPAROUND(request_queue->shadow_tail+1);
    request_queue->tail = WRAPAROUND(request_queue->tail+1);
    request_queue->count++;

#ifdef IMGP_RQSTQ_LOCK_ENABLE
    MV_OSAL_Mutex_Unlock(request_queue->isp_rqstq_lock);
#endif

    return 1;
}
