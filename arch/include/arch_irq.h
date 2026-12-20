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
