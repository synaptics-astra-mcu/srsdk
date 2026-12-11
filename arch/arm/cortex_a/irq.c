/**
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright 2025 Synaptics Incorporated
 *
 * Stub implementation for Cortex-A (GIC) IRQ backend.
 * Replace with GIC driver integration when Cortex-A support is enabled.
 */

#include "arch_irq.h"

int arch_irq_enable(uint32_t irq)
{
	(void)irq;
	return -1;
}

int arch_irq_disable(uint32_t irq)
{
	(void)irq;
	return -1;
}

int arch_irq_clear_pending(uint32_t irq)
{
	(void)irq;
	return -1;
}

int arch_irq_set_priority(uint32_t irq, uint32_t prio)
{
	(void)irq;
	(void)prio;
	return -1;
}

int arch_irq_set_priority_grouping(uint32_t group)
{
	(void)group;
	return -1;
}

uint32_t arch_irq_disable_save(void)
{
	return 0U;
}

void arch_irq_restore(uint32_t val)
{
	(void)val;
}
