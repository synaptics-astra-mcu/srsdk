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
* \file    framequeue.h
*
* \brief   This file contains the frame descriptor queue (ring buffer) API
*          used by the LCDC driver to manage pending and completed frames.
*
*/

#ifndef _FRAMEQUEUE_H_
#define _FRAMEQUEUE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "lcdc_osal.h"

/**
* \defgroup group_framequeue_driver LCDC Frame Queue
* \ingroup  group_lcdc_driver
* \{
*
* The Frame Queue module implements a small ring buffer of frame
* descriptors used to hand off frames between the application and the
* LCDC display interrupt handler.
*
*/

/*******************************************************************************
 *                              Macros
 *******************************************************************************/

#ifndef MAX_NUM_FRAMES
#define MAX_NUM_FRAMES    3
#endif

/*******************************************************************************
 *                              Data Structures
 *******************************************************************************/

/**
 * \brief Frame descriptor queue structure.
 *
 * A fixed-size ring buffer of frame descriptor pointers, protected by a
 * mutex for safe access from both the application and interrupt context.
 */
typedef struct FRAMEQUEUE_T{
    void *frame_descrs[MAX_NUM_FRAMES]; /**< Array of frame descriptor pointers. */
    int shadow_head;    /**< Shadow read pointer of queue, updated on pop. */
    int head;           /**< Read pointer of queue, updated on pop_commit. */
    int tail;           /**< Write pointer of queue, updated on push. */
    MV_OSAL_HANDLE_MUTEX_t frmq_lock; /**< Mutex protecting queue access. */
} FRAMEQUEUE;

/** \} */  /* end of group_framequeue_driver data structures */

/*******************************************************************************
 *                              Functions
 *******************************************************************************/

/**
* \defgroup group_framequeue_functions Frame Queue Functions
* \ingroup group_framequeue_driver
* \{
* \brief Frame descriptor queue push/pop functions
*/

/**
 * \brief Reset a frame queue to the empty state.
 *
 * \param[in] frmq Pointer to a frame queue.
 */
void frmq_reset(FRAMEQUEUE *frmq);

/**
 * \brief Push a frame descriptor into a frame queue.
 *
 * \param[in] frmq      Pointer to a frame queue.
 * \param[in] frm_descr Pointer to a frame descriptor.
 *
 * \return 1 on success, 0 if the frame queue is full.
 */
int frmq_push(FRAMEQUEUE *frmq, void *frm_descr);

/**
 * \brief Pop a frame descriptor out of a frame queue without updating the head pointer.
 *
 * \param[in]  frmq      Pointer to a frame queue.
 * \param[out] frm_descr Pointer to receive the frame descriptor.
 *
 * \return 1 on success, 0 if the queue is empty (no frame available).
 *
 * \note Use frmq_pop_commit() to actually update the head pointer.
 */
int frmq_pop(FRAMEQUEUE *frmq, void **frm_descr);

/**
 * \brief Commit a previous pop operation by updating the head pointer.
 *
 * \param[in] frmq Pointer to a frame queue.
 *
 * \return 1 on success, 0 if the queue is empty (no frame available).
 */
int frmq_pop_commit(FRAMEQUEUE *frmq);

/** \} */  /* end of group_framequeue_functions */
/** \} */  /* end of group_framequeue_driver */

#ifdef __cplusplus
}
#endif

#endif //_FRAMEQUEUE_H_

