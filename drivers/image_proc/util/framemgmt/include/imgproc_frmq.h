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

#ifndef _IMGP_FRMQ_H_
#define _IMGP_FRMQ_H_

#include <stdio.h>
#include "logger.h"

#define MAX_NUM_IMGP_FRAMES 10

#define IMGP_FRMQ_TRACE(...) LOG_DEBUG(LOG_MOD_CSI, ##__VA_ARGS__)

/* structure for frame descriptor queue */
typedef struct IMGP_FRMQ_T{
    void *frame_descrs[MAX_NUM_IMGP_FRAMES];
    int head;           // read pointer of queue
    int tail;           // write pointer of queue, update with push commit
    int total_size;
    int cur_size;
} IMGP_FRMQ;

typedef enum
{
    IMGP_QUEUE_ERR_MIN = -1,
    IMGP_QUEUE_FAIL    = -1,
    IMGP_QUEUE_SUCCESS = 0,
    IMGP_QUEUE_ERR_EMPTY = 1,
    IMGP_QUEUE_ERR_FULL = 2,
    IMGP_QUEUE_ERR_MAX,
}IMGP_QUEUE_ERROR;


/* frame queue APIs */
/**
 * reset frame queue to be empty state
 * @param[in] *frmq - pionter to a frame queue
 *
 */
void IMGP_FRMQ_Reset(IMGP_FRMQ *frmq);

/**
 * check if frame queue is full
 * @param[in] *frmq - pointer to frame queue
 * @param[out] 1 - full, 0 - not full
 */
IMGP_QUEUE_ERROR IMGP_FRMQ_IsFull(IMGP_FRMQ *frmq);

/**
 * check if frame queue is empty 
 * @param[in] *frmq - pointer to frame queue
 * @param[out] 1 - empty 0 - not empty
 */
IMGP_QUEUE_ERROR IMGP_FRMQ_IsEmpty(IMGP_FRMQ *frmq);

/**
 * push a frame descriptor into frame queue
 * @param[in] *frmq - pointer to frame queue
 * @param[in] *frm_descr - pointer to a frame descriptor
 * @param[out] 0 - succeed 1 - fail: frame queue is full
 * NOTE: real write pointer will not update until frmq_push_commit() is called
 */
IMGP_QUEUE_ERROR IMGP_FRMQ_Push(IMGP_FRMQ *frmq, void *frmDescr);

/**
 * pop a frame descriptor out of a frame queue
 * @param[in] *frmq - pointer to a frame queue
 * @param[in] **frm_descr - pointer to the frame descriptor
 * @param[out]0 - succeed, 1- command queue is empty, no command is available
 */
IMGP_QUEUE_ERROR IMGP_FRMQ_Pop(IMGP_FRMQ *frmq, void **frmDescr);

/**
 * Return queue size
 * @param[in]*frmq - pointer to frame queue
 * @param[out]1 - Size -1 - Fail
 */
int IMGP_FRMQ_CurSize(IMGP_FRMQ *frmq);

#endif

