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

#include "arch_irq.h"
#include "syna_device.h"

#if defined(ARMCM33) || defined(ARMCM33_TZ) || defined(ARMCM33_DSP_FP) || defined(ARMCM33_DSP_FP_TZ)
#include "cmsis.h"
#endif

#ifndef __NVIC_PRIO_BITS
#define __NVIC_PRIO_BITS 3U
#endif

int arch_irq_enable(uint32_t irq)
{
    NVIC_ClearPendingIRQ((IRQn_Type)irq);
    NVIC_EnableIRQ((IRQn_Type)irq);
    return 0;
}

int arch_irq_disable(uint32_t irq)
{
    NVIC_DisableIRQ((IRQn_Type)irq);
    return 0;
}

int arch_irq_clear_pending(uint32_t irq)
{
    NVIC_ClearPendingIRQ((IRQn_Type)irq);
    return 0;
}

int arch_irq_set_priority(uint32_t irq, uint32_t prio)
{
    NVIC_SetPriority((IRQn_Type)irq, prio);
    return 0;
}

int arch_irq_set_priority_grouping(uint32_t group)
{
    NVIC_SetPriorityGrouping(group);
    return 0;
}

uint32_t arch_irq_disable_save(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask & 0x1U;
}

void arch_irq_restore(uint32_t val)
{
    if ((val & 0x1U) == 0U) {
        __enable_irq();
    }
}
