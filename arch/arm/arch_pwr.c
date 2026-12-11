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

#include <stdint.h>
#include <string.h>
#include "syna_device.h"
#include "cache.h"
#include "logger.h"
#include "arch_pwr.h"

#define SYSTICK_ENABLE_BIT           		( 1UL << 0UL )
#define SYSTICK_INT_BIT              		( 1UL << 1UL )
#define SYSTICK_CLK_BIT              		( 1UL << 2UL )
#define SYSTICK_COUNT_FLAG_BIT       		( 1UL << 16UL )

/* Some SoC headers (for example SR110) do not provide legacy register macros. */
#ifndef GET_BIT_MASK
#define GET_BIT_MASK(N_BIT)     ( (1U << (N_BIT)) - 1U )
#endif

#ifndef SET_BIT
#define SET_BIT(VARIABLE, VALUE, BIT_POS, N_BIT) \
    ( (VARIABLE) = ((VARIABLE) & (~(GET_BIT_MASK(N_BIT) << (BIT_POS)))) | \
                   ((((VALUE) & GET_BIT_MASK(N_BIT)) << (BIT_POS))) )
#endif

#ifndef GET_VALUE
#define GET_VALUE(a)                (*(volatile uint32_t*)((a)))
#endif

#ifndef SET_VALUE
#define SET_VALUE(a, v)             ((*(volatile uint32_t*)((a))) = (v))
#endif


static int32_t armv8m_deep_sleep_enable(bool enable)
{
    if (enable) {
        SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
    } else {
        SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;
    }
    return 0;
}

static int32_t systick_int_enable(bool enable)
{
    if (enable) {
        SysTick->CTRL = (SYSTICK_CLK_BIT | SYSTICK_INT_BIT | SYSTICK_ENABLE_BIT);
        LOG_DEBUG(LOG_MOD_SYSTEM, "SysTick ON.\n");
    } else {
        SysTick->CTRL = (SYSTICK_CLK_BIT | SYSTICK_INT_BIT);
        LOG_DEBUG(LOG_MOD_SYSTEM, "SysTick OFF.\n");
    }
    return 0;
}

int32_t arch_pre_dsleep(void)
{
    uint32_t reg_val;

    cache_disable(CACHE_TYPE_DATA);
    cache_disable(CACHE_TYPE_INSTRUCTION);

    armv8m_deep_sleep_enable(1);
    systick_int_enable(0);

    reg_val = GET_VALUE(&PWRMODCTL->CPDLPSTATE);
    SET_BIT(reg_val, 0x3, PWRMODCTL_CPDLPSTATE_CLPSTATE_Pos, 2); /* CORE */
    SET_BIT(reg_val, 0x2, PWRMODCTL_CPDLPSTATE_RLPSTATE_Pos, 2); /* RAM */
    SET_VALUE(&PWRMODCTL->CPDLPSTATE, reg_val);

    reg_val = GET_VALUE(&PWRMODCTL->DPDLPSTATE);
    SET_BIT(reg_val, 0x3, PWRMODCTL_DPDLPSTATE_DLPSTATE_Pos, 2); /* GDB */
    SET_VALUE(&PWRMODCTL->DPDLPSTATE, reg_val);

    //reg_val = GET_VALUE(&ICB->CPPWR);
    //SET_BIT(reg_val, 0x1, 20, 1);       // CPPWR.SU10 -> 1
    //SET_VALUE(&ICB->CPPWR, reg_val);
    //LOG_DEBUG(LOG_MOD_SYSTEM, "%s:%d CPPWR %X\n", __func__, __LINE__, reg_val);
    return 0;
}

int32_t arch_post_dsleep(void)
{
    cache_enable(CACHE_TYPE_INSTRUCTION);
    cache_enable(CACHE_TYPE_DATA);
    systick_int_enable(1);
    return 0;
}

