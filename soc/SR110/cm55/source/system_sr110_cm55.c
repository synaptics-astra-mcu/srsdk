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

#include "syna_device.h"
#include "clk.h"

/*----------------------------------------------------------------------------
  Define clocks
 *----------------------------------------------------------------------------*/
#define  XTAL									(24000000UL)
#define  SYSTEM_CLOCK							(400000000UL)
#define  PERIPHERAL_CLOCK						(100000000UL)

/*----------------------------------------------------------------------------
  Externals
 *----------------------------------------------------------------------------*/
#if defined (__VTOR_PRESENT) && (__VTOR_PRESENT == 1U)
    extern uint32_t __VECTOR_TABLE;
#endif

/*----------------------------------------------------------------------------
  System Core Clock Variable
 *----------------------------------------------------------------------------*/
uint32_t SystemCoreClock = SYSTEM_CLOCK;
uint32_t SystemTickClock = XTAL;
uint32_t PeripheralClock = PERIPHERAL_CLOCK;

/*----------------------------------------------------------------------------
  System Core Clock update function
 *----------------------------------------------------------------------------*/
void SystemCoreClockUpdate (void)
{
    uint32_t system_core_clk;

    clk_get_rate(CPU_CLK, &system_core_clk);
    SystemCoreClock = system_core_clk;
//    PeripheralClock = PERIPHERAL_CLOCK;		// TODO: update according to clock tree if used
}

/*----------------------------------------------------------------------------
  System initialization function
 *----------------------------------------------------------------------------*/
void SystemInit (void)
{

#if defined (__VTOR_PRESENT) && (__VTOR_PRESENT == 1U)
    SCB->VTOR = (uint32_t)(&__VECTOR_TABLE); // storing vector table add in Vector Table Offset Register
#endif

#if (defined (__FPU_USED) && (__FPU_USED == 1U)) || \
    (defined (__ARM_FEATURE_MVE) && (__ARM_FEATURE_MVE >= 1U))
    SCB->CPACR |= ((3U << 10U*2U) |           /* enable CP10 Full Access */ //Coprocessor Access Control Register
                   (3U << 11U*2U)  );         /* enable CP11 Full Access */

    /* Set CPDLPSTATE.CLPSTATE to 0, so PDCORE will not enter low-power state. Set
     * CPDLPSTATE.ELPSTATE to 0, to stop the processor from trying to switch the EPU
     * into retention state
     */
    PWRMODCTL->CPDLPSTATE &= 0xFFFFFF00UL;
#endif

#ifdef UNALIGNED_SUPPORT_DISABLE
    SCB->CCR |= SCB_CCR_UNALIGN_TRP_Msk;
#endif

    /* Enable Loop and branch info cache */
    SCB->CCR |= SCB_CCR_LOB_Msk;
    __DSB();
    __ISB();

    /* Reset systick pending to 0 via bit 25 */
    SCB->ICSR |= SCB_ICSR_PENDSTCLR_Msk;
}
