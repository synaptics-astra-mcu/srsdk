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

 #ifndef __SYSTEM_SR110_CM55_H__
 #define __SYSTEM_SR110_CM55_H__
 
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
 
 #if (1) && (CONFIG_MODULE_PWR_MNG_WFI_ENABLED == 1)
 /**
  * \brief  WFI enable flag for Free RTOS and clock divider during WFI
  */
 extern void pwr_mng_allow_rtos_enter_wfi(uint32_t *p_expected_idle_time);
 #define configPRE_SUPPRESS_TICKS_AND_SLEEP_PROCESSING( x )			pwr_mng_allow_rtos_enter_wfi( &( x ) );
 
 extern void pwr_mng_wfi_divide_cpu_clk(uint32_t *p_idle_time);
 #define	configPRE_SLEEP_PROCESSING( xModifiableIdleTime )			pwr_mng_wfi_divide_cpu_clk( &( xModifiableIdleTime ) );
 
 extern void pwr_mng_wfi_restore_cpu_clk(uint32_t *p_idle_time);
 #define	configPOST_SLEEP_PROCESSING( xExpectedIdleTime )			pwr_mng_wfi_restore_cpu_clk( &( xExpectedIdleTime ) );
 
 #else
	 #define configPRE_SUPPRESS_TICKS_AND_SLEEP_PROCESSING( x )		x = 0;		// RTOS will skip the call to "portSUPPRESS_TICKS_AND_SLEEP()"
 #endif	// PWR_MNG_WFI_EN
 
 #if (1) && (CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK == 1)
	 extern int32_t timer_start_slow_clk_timer_as_systick(void);
	 #define	configPORT_SETUP_EXT_TIMER_INTERRUPT()				timer_start_slow_clk_timer_as_systick()
	 #define configSYSTICK_CLOCK_HZ								(SystemTickClock)
   #if CONFIG_MODULE_PWR_MNG_WFI_ENABLED
		 extern void vPortSuppressTicksAndSleep(uint32_t xExpectedIdleTime );
		 #define portSUPPRESS_TICKS_AND_SLEEP( xExpectedIdleTime );    vPortSuppressTicksAndSleep( xExpectedIdleTime );
   #endif
 #endif
 
 
 #ifdef __cplusplus
 }
 #endif
 
 #endif /* __SYSTEM_SR110_CM55_H__ */
 