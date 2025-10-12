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
 * @file    pmu.c
 * @brief   This file contains the implementation of the performance manager
 * @details 
 */

//****************************** Include files *********************************

#include "pmu.h"
#include "pmu_internal.h"
#include "Driver_Common.h"									// from CMSIS-Drivers pack
#include "syna_device.h"
#include "logger.h"

//*************************** Variable Definitions *****************************

/**
 * Local variables
 */

static uint32_t pmu_event_mask = PMU_CNTENSET_CCNTR_ENABLE_Msk;

/**
 * Global variables
 */

//**************************** Function definitions ****************************

//******************************************************************************
//****************************** Internal functions ****************************
//******************************************************************************

//******************************************************************************
//****************************** API functions *********************************
//******************************************************************************

/**
 * @brief	See full documentation in pmu.h
 */
int32_t pmu_enable(void)
{
    ARM_PMU_Enable(); // Enable the PMU
    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in pmu.h
 */
int32_t pmu_disable(void)
{
    ARM_PMU_Disable(); // Disable the PMU
    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in pmu.h
 */
int32_t pmu_add_event_tracker(uint32_t event_num, uint32_t event_type)
{
    if (event_num > PMU_MAX_EVENTS)
    {
        return PMU_ERROR_INVALID_EVENT_NUM;
    }
    ARM_PMU_Set_EVTYPER(event_num, event_type);
    pmu_event_mask = (pmu_event_mask | (1UL << event_num)); // Add event to pmu mask
    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in pmu.h
 */
int32_t pmu_remove_event_tracker(uint32_t event_num)
{
    uint32_t remove_mask = ~(1UL << event_num);
    pmu_event_mask = (pmu_event_mask & remove_mask); // Remove event from pmu mask
    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in pmu.h
 */
int32_t pmu_start(void)
{
    ARM_PMU_EVCNTR_ALL_Reset(); // Reset Event Counter
    ARM_PMU_CYCCNT_Reset(); // Reset Cycle Counter
    ARM_PMU_CNTR_Enable(pmu_event_mask); // Start tracking
    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in pmu.h
 */
int32_t pmu_stop(void)
{
    ARM_PMU_CNTR_Disable(pmu_event_mask);
    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in pmu.h
 */
int32_t pmu_get_cycles(uint32_t* p_cycle_count)
{
    *p_cycle_count = ARM_PMU_Get_CCNTR();
    return ARM_DRIVER_OK;
}

/**
 * @brief	See full documentation in pmu.h
 */
int32_t pmu_get_event_count(uint32_t event_num, uint32_t* p_event_count)
{
    if (((pmu_event_mask >> event_num) & 1UL) == 0) // Check if the requested event has been tracked at all
    {
        return PMU_ERROR_INVALID_EVENT_NUM;
    }
    *p_event_count = ARM_PMU_Get_EVCNTR(event_num);
    return ARM_DRIVER_OK;
}
