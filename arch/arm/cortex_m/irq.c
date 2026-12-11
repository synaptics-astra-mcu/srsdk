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
