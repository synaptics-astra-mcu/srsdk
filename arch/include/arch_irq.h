#ifndef ARCH_IRQ_H
#define ARCH_IRQ_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int arch_irq_enable(uint32_t irq);
int arch_irq_disable(uint32_t irq);
int arch_irq_clear_pending(uint32_t irq);
int arch_irq_set_priority(uint32_t irq, uint32_t prio);
int arch_irq_set_priority_grouping(uint32_t group);

uint32_t arch_irq_disable_save(void);
void arch_irq_restore(uint32_t val);

#ifdef __cplusplus
}
#endif

#endif /* ARCH_IRQ_H */
