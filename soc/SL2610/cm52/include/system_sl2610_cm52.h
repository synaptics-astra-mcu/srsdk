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

 #ifndef __SYSTEM_SL2610_CM52_H__
 #define __SYSTEM_SL2610_CM52_H__

 #include <stdint.h>

 #ifdef __cplusplus
 extern "C" {
 #endif

 extern uint32_t SystemCoreClock;  /*!< System Clock Frequency (Core Clock)  */
 extern uint32_t SystemTickClock;  /*!< SOC base clock (slow clock) */
 extern uint32_t PeripheralClock;  /*!< Peripheral Clock Frequency */

 /**
  * \brief  Initializes the system
  */
 extern void SystemInit(void);

 /**
  * \brief  Restores system core clock
  */
 extern void SystemCoreClockUpdate(void);

#if (CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK == 1)
    extern int32_t timer_start_slow_clk_timer_as_systick(void);
    #define configPORT_SETUP_EXT_TIMER_INTERRUPT()  timer_start_slow_clk_timer_as_systick()
    #define configSYSTICK_CLOCK_HZ                  (32000)
    #if ( configUSE_TICKLESS_IDLE == 2 )
        #define configPRE_SUPPRESS_TICKS_AND_SLEEP_PROCESSING( x )   mcu_active_sleep(x);
        #define portSUPPRESS_TICKS_AND_SLEEP( xExpectedIdleTime )   vPortSuppressTicksAndSleep( xExpectedIdleTime )
        #define	configPOST_SLEEP_PROCESSING( x )			         mcu_restore_cpu_clk( x );
    #endif    // configUSE_TICKLESS_IDLE
#else
    #define portSUPPRESS_TICKS_AND_SLEEP( xExpectedIdleTime )   xExpectedIdleTime = 0;
#endif


 #ifdef __cplusplus
 }
 #endif

 #endif /* __SYSTEM_SL2610_CM52_H__ */
