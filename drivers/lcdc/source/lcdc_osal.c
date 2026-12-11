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
* \file    lcdc_osal.c
*
* \brief   This file contains the OSAL mutex
*          implementation used by the LCDC driver for critical section
*          protection.
*
*/

#include <stdint.h>
#include "lcdc_osal.h"

#ifndef LCDC_OSAL_MUTEX_ENABLE
#define LCDC_OSAL_MUTEX_ENABLE 1
#endif

#if LCDC_OSAL_MUTEX_ENABLE

typedef struct {
    uint32_t saved_primask;
    uint32_t lock_count;
} mv_osal_mutex_ctx_t;

static inline uint32_t mv_osal_get_primask(void)
{
#if defined(__arm__) || defined(__thumb__) || defined(__ARM_ARCH)
    uint32_t primask;
    __asm volatile("mrs %0, primask" : "=r"(primask));
    return primask;
#else
    return 0U;
#endif
}

static inline void mv_osal_disable_irq(void)
{
#if defined(__arm__) || defined(__thumb__) || defined(__ARM_ARCH)
    __asm volatile("cpsid i" : : : "memory");
#endif
}

static inline void mv_osal_set_primask(uint32_t primask)
{
#if defined(__arm__) || defined(__thumb__) || defined(__ARM_ARCH)
    __asm volatile("msr primask, %0" : : "r"(primask) : "memory");
#else
    UNUSED(primask);
#endif
}

int MV_OSAL_Mutex_Create(MV_OSAL_HANDLE_MUTEX_t *mutex)
{
    mv_osal_mutex_ctx_t *ctx;

    if (mutex == NULL) {
        return -1;
    }

    if (*mutex != NULL) {
        return SUCCESS;
    }

    ctx = (mv_osal_mutex_ctx_t *)calloc(1, sizeof(*ctx));
    if (ctx == NULL) {
        return -1;
    }

    *mutex = (MV_OSAL_HANDLE_MUTEX_t)ctx;
    return SUCCESS;
}

int MV_OSAL_Mutex_Lock(MV_OSAL_HANDLE_MUTEX_t mutex)
{
    mv_osal_mutex_ctx_t *ctx = (mv_osal_mutex_ctx_t *)mutex;
    uint32_t primask;

    if (ctx == NULL) {
        return -1;
    }

    primask = mv_osal_get_primask();
    mv_osal_disable_irq();

    if (ctx->lock_count == 0U) {
        ctx->saved_primask = primask;
    }
    ctx->lock_count++;

    return SUCCESS;
}

int MV_OSAL_Mutex_Unlock(MV_OSAL_HANDLE_MUTEX_t mutex)
{
    mv_osal_mutex_ctx_t *ctx = (mv_osal_mutex_ctx_t *)mutex;

    if (ctx == NULL) {
        return -1;
    }

    if (ctx->lock_count == 0U) {
        return -1;
    }

    ctx->lock_count--;
    if (ctx->lock_count == 0U) {
        mv_osal_set_primask(ctx->saved_primask);
    }

    return SUCCESS;
}

#else

int MV_OSAL_Mutex_Create(MV_OSAL_HANDLE_MUTEX_t *mutex)
{
    if (mutex != NULL) {
        *mutex = NULL;
    }
    return SUCCESS;
}

int MV_OSAL_Mutex_Lock(MV_OSAL_HANDLE_MUTEX_t mutex)
{
    UNUSED(mutex);
    return SUCCESS;
}

int MV_OSAL_Mutex_Unlock(MV_OSAL_HANDLE_MUTEX_t mutex)
{
    UNUSED(mutex);
    return SUCCESS;
}

#endif /* LCDC_OSAL_MUTEX_ENABLE */
