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
 * @file	sau_cfg.c
 *
 * @brief	This file implements the peripheral configurations
 *
 * @details
 */

//****************************** Include files *********************************
#include "sau_cfg.h"
#if !(CONFIG_MODULE_CRYPTO_STUBS)
#include "bcm_registers.h"
#endif
#include <stdint.h>
#include "cmsis_compiler.h"
//#include "ppc_sse300_drv.h"
//#include "memmap_registers.h"

//***************************** Type definitions *******************************
#define M55_SAU_CTRL        0xE000EDD0      // SAU Control Register
#define SAU_ENABLED			1


//**************************** Function implementation ****************************

/**
 * @brief	    configure the SAU to secure and non secure regions
 * @return	    N/A
 */
void crypto_sau_cfg(void)
{

    /* Ensure all memory accesses are completed */
    __DMB();

    /* Configures SAU regions to be non-secure */
    // by default all the regions are secure

    /* Enables SAU */
    *(volatile unsigned int*)M55_SAU_CTRL = SAU_ENABLED;


    /* Ensure the write is completed and flush pipeline */
    __DSB();
    __ISB();
}
