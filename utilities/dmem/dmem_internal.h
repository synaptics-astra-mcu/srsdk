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
 * @file		dmem_internal.h
 *
 * @brief		This file defines the internal DMEM functions and data structures
 */

#ifndef _DMEM_INTERNAL_H_
#define _DMEM_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>

//#include "sys_event.h"
//#include "sys_queue.h"

#include "dmem.h"

//**************************** Heap caps macro definitions *******************************


//**************************** Macro definitions *******************************

#define NUM_OF_REGIONS						1

#define internal_portENTER_CRITICAL(mux)	{(void)mux;  vPortEnterCritical();}
#define internal_portEXIT_CRITICAL(mux)		{(void)mux;  vPortExitCritical();}


//***************************** Type definitions *******************************

//*************************** Variable Declarations ****************************

#if defined (__ARMCC_VERSION)
	extern uint32_t Image$$ARM_LIB_HEAP$$Base;
#else
	extern volatile uint32_t __HeapBase;
#endif

#ifdef CONFIG_RTOS_FreeRTOS_HEAP_5

#if defined(__ARMCC_VERSION)
	extern uint32_t Image$$ER_DATA_SRAM_HEAP$$Base;
#else
	extern uint32_t _SramHeapBase_;
#endif
#endif


//*************************** Function Declarations ****************************

#ifdef __cplusplus
}
#endif

#endif // _DMEM_INTERNAL_H_
