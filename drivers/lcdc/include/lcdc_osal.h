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
* \file    lcdc_osal.h
*
* \brief   This file contains the OSAL mutex API
*          used by the LCDC driver for critical section protection.
*
*/

#ifndef _LCDC_OSAL_H_
#define _LCDC_OSAL_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "com_type.h"

/**
* \defgroup group_lcdc_osal_driver LCDC OSAL
* \ingroup  group_lcdc_driver
* \{
*
* The LCDC OSAL module provides a minimal mutex abstraction, based on
* interrupt masking, used by the LCDC driver to protect shared resources.
*
*/

#ifdef AARCH64
#define MV_OSAL_dataMemBarrier() __asm__ __volatile__ (    \
                    "DMB  sy"           "\n\t"                     \
                    )
#else
#define MV_OSAL_dataMemBarrier() __asm__ __volatile__ (    \
                    "DMB"           "\n\t"                         \
                    )
#endif

typedef void *MV_OSAL_HANDLE;
typedef MV_OSAL_HANDLE MV_OSAL_HANDLE_MUTEX_t;

/** \} */  /* end of group_lcdc_osal_driver types */

/**
* \defgroup group_lcdc_osal_functions OSAL Functions
* \ingroup group_lcdc_osal_driver
* \{
* \brief OSAL mutex functions
*/

/**
 * \brief Create a new LCDC OSAL mutex.
 *
 * Allocates and initializes a mutex context that uses interrupt masking
 * (PRIMASK on ARM) to provide critical section protection. If the handle
 * at \p mutex is already non-NULL the function returns immediately.
 *
 * \param[out] mutex Output: pointer to receive the newly created mutex handle.
 * \return 0 (SUCCESS) on success, -1 on invalid argument or allocation failure.
 */
int MV_OSAL_Mutex_Create(MV_OSAL_HANDLE_MUTEX_t *mutex);

/**
 * \brief Acquire a mutex (enter critical section).
 *
 * Disables ARM interrupts via CPSID and increments the nesting count.
 * The original PRIMASK is saved on the first (outermost) lock to allow
 * correct restoration by MV_OSAL_Mutex_Unlock().
 *
 * \param[in] mutex Mutex handle returned by MV_OSAL_Mutex_Create().
 * \return 0 (SUCCESS) on success, -1 if \p mutex is NULL.
 */
int MV_OSAL_Mutex_Lock(MV_OSAL_HANDLE_MUTEX_t mutex);

/**
 * \brief Release a mutex (exit critical section).
 *
 * Decrements the nesting count and, when it reaches zero, restores the
 * saved PRIMASK value to re-enable interrupts if they were enabled before
 * the outermost lock.
 *
 * \param[in] mutex Mutex handle returned by MV_OSAL_Mutex_Create().
 * \return 0 (SUCCESS) on success, -1 if \p mutex is NULL or already unlocked.
 */
int MV_OSAL_Mutex_Unlock(MV_OSAL_HANDLE_MUTEX_t mutex);

/** \} */  /* end of group_lcdc_osal_functions */
/** \} */  /* end of group_lcdc_osal_driver */

#ifdef __cplusplus
}
#endif

#endif /* _LCDC_OSAL_H_ */
