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


#ifndef _IMGP_REQUEST_QUEUE_H_
#define _IMGP_REQUEST_QUEUE_H_

#include "imgproc_com.h"
#ifndef VPP_IN_TRUSTZONE
#include "OSAL_api.h"
#else
#include "OSAL_api.h"
#include "tee_ta_osal.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define IMGP_RQSTQ_LOCK_ENABLE

/* structure for frame descriptor queue */
typedef struct IMGP_REQUEST_QUEUE_T{
    void *request_descrs[MAX_NUM_FRAMES];
    int shadow_head;    // shadow read pointer of queue, update with pop
    int shadow_tail;    // shadow read pointer of queue, update with push_shadow
    int head;           // read pointer of queue, update with pop_commit
    int tail;           // write pointer of queue, update with push & push_commit
    int count;
    MV_OSAL_HANDLE_MUTEX_t isp_rqstq_lock;
} IMGP_REQUEST_QUEUE;


/* frame queue APIs */
/*************************************************
 * FUNCTION: reset frame queue to be empty state
 * PARAMS: *request_queue - pionter to a frame queue
 *
 ************************************************/
void isp_rqstq_reset(IMGP_REQUEST_QUEUE *request_queue);

/*********************************************************
 * FUNCTION: push a frame descriptor into frame queue
 * PARAMS: *request_queue - pointer to frame queue
 *         *request_descr - pointer to a frame descriptor
 * RETURN: 1 - succeed
 *         0 - fail: frame queue is full
 ********************************************************/
int isp_rqstq_push(IMGP_REQUEST_QUEUE *request_queue, void *request_descr);

/******************************************************************
 * FUNCTION: pop a frame descriptor out of a frame queue
 *           but actually without update head pointer.
 * PARAMS: *request_queue - pointer to a frame queue
 *         **request_descr - pointer to the frame descriptor
 * RETURN: 1 - succeed
 *         0 - command queue is empty, no command is available
 * NOTE: use pop_commit to actually update head pointer.
 *****************************************************************/
int isp_rqstq_pop(IMGP_REQUEST_QUEUE *request_queue, void **request_descr);

/******************************************************************
 * FUNCTION: commit previous pop operation
 *           by actually update head pointer.
 * PARAMS: *request_queue - pointer to a frame queue
 * RETURN: 1 - succeed
 *         0 - command queue is empty, no command is available
 *****************************************************************/
int isp_rqstq_pop_commit(IMGP_REQUEST_QUEUE *request_queue);

/******************************************************************
 * FUNCTION: Get the number of request pending in the queue
 * PARAMS: *request_queue - pointer to a frame queue
 * RETURN: number of request pending in the queue
 *****************************************************************/
int isp_rqstq_get_count(IMGP_REQUEST_QUEUE *request_queue);

/*********************************************************
 * FUNCTION: push a frame descriptor into frame queue
 * PARAMS: *request_queue - pointer to frame queue
 *         *request_descr - pointer to a frame descriptor
 * RETURN: 1 - succeed
 *         0 - fail: frame queue is full
 ********************************************************/
int isp_rqstq_push_shadow(IMGP_REQUEST_QUEUE *request_queue, void *request_descr);

/******************************************************************
 * FUNCTION: commit previous push_shadow operation
 *           by actually update tail pointer.
 * PARAMS: *request_queue - pointer to a frame queue
 * RETURN: 1 - succeed
 *         0 - command queue is empty, no command is available
 *****************************************************************/
int isp_rqstq_push_shadow_commit(IMGP_REQUEST_QUEUE *request_queue);

/******************************************************************
 * FUNCTION: retrieve uncommited frame descriptor pushed into frame queue
 *           i.e. read from the tail instead of head
 * PARAMS: *request_queue - pointer to a frame queue
 *         **request_descr - pointer to the frame descriptor
 * RETURN: 1 - succeed
 *         0 - command queue is empty, no command is available
 * NOTE: use pop_commit to actually update head pointer.
 *****************************************************************/
int isp_rqstq_pop_shadow(IMGP_REQUEST_QUEUE *request_queue, void **request_descr);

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
int isp_rqstq_push_shadow_recycle(IMGP_REQUEST_QUEUE *request_queue, void *request_descr);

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
int isp_rqstq_push_recycle(IMGP_REQUEST_QUEUE *request_queue, void *request_descr);

#ifdef __cplusplus
}
#endif

#endif

