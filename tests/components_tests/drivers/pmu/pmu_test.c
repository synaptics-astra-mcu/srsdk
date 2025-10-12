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
 * @file	pmu_test.c
 *
 * @brief	This file contains functions to unit test the PMU
 *
 * @details The tests are divided into 2 types:
 *			positive tests - check functionality, expected to pass
 *			negative tests - check error conditions, expected to fail
 */


//****************************** Include files *********************************

#include <stdint.h>
#include "Driver_Common.h"
#include "pmu.h"
#include "pmu_test.h"


//**************************** Macro definitions *******************************

//************************ Local Variable Definitions **************************

//**************************** Function definitions ****************************

/**
 * @brief	Test PMU enable
 * @param	none
 * @return	Success/error code
 */
uint32_t pmu_test_enable(void)
{
    int32_t rc;

    // #1 - Enable PMU
    rc = pmu_enable();
    if (rc != ARM_DRIVER_OK) {return PMU_TEST_RC_FAIL;}

    return PMU_TEST_RC_OK;
}

/**
 * @brief	Test PMU disable
 * @param	none
 * @return	Success/error code
 */
uint32_t pmu_test_disable(void)
{
    int32_t rc;

    // #1 - Disable PMU
    rc = pmu_disable();
    if (rc != ARM_DRIVER_OK) {return PMU_TEST_RC_FAIL;}

    return PMU_TEST_RC_OK;
}

/**
 * @brief	Test PMU add event tracker
 * @param	none
 * @return	Success/error code
 */
uint32_t pmu_test_add_event_tracker(void)
{
    int32_t rc;
    uint32_t event_num;
    uint32_t event_type;

    // #1 - Add event tracker to PMU
    event_num = 0;
    event_type = ARM_PMU_INST_RETIRED;
    rc = pmu_add_event_tracker(event_num, event_type);
    if (rc != ARM_DRIVER_OK) {return PMU_TEST_RC_FAIL;}

    // #2 - Add event tracker to PMU
    event_num = 1;
    event_type = ARM_PMU_L1D_CACHE_MISS_RD;
    rc = pmu_add_event_tracker(event_num, event_type);
    if (rc != ARM_DRIVER_OK) {return PMU_TEST_RC_FAIL;}

    return PMU_TEST_RC_OK;
}

/**
 * @brief	Test PMU remove event tracker
 * @param	none
 * @return	Success/error code
 */
uint32_t pmu_test_remove_event_tracker(void)
{
    int32_t rc;
    uint32_t event_num;

    // #1 - Remove event tracker from PMU
    event_num = 1;
    rc = pmu_remove_event_tracker(event_num);
    if (rc != ARM_DRIVER_OK) {return PMU_TEST_RC_FAIL;}

    return PMU_TEST_RC_OK;
}

/**
 * @brief	Test PMU start
 * @param	none
 * @return	Success/error code
 */
uint32_t pmu_test_start(void)
{
    int32_t rc;

    // #1 - Start PMU
    rc = pmu_start();
    if (rc != ARM_DRIVER_OK) {return PMU_TEST_RC_FAIL;}

    return PMU_TEST_RC_OK;
}

/**
 * @brief	Test PMU stop
 * @param	none
 * @return	Success/error code
 */
uint32_t pmu_test_stop(void)
{
    int32_t rc;

    // #1 - Stop PMU
    rc = pmu_stop();
    if (rc != ARM_DRIVER_OK) {return PMU_TEST_RC_FAIL;}

    return PMU_TEST_RC_OK;
}

/**
 * @brief	Test PMU get cycles
 * @param	none
 * @return	Success/error code
 */
uint32_t pmu_test_get_cycles(void)
{
    int32_t rc;
    uint32_t cycle_count;

    // #1 - Get cycles from PMU
    rc = pmu_get_cycles(&cycle_count);
    if (rc != ARM_DRIVER_OK) {return PMU_TEST_RC_FAIL;}

    return PMU_TEST_RC_OK;
}

/**
 * @brief	Test PMU get event count
 * @param	none
 * @return	Success/error code
 */
uint32_t pmu_test_get_event_count(void)
{
    int32_t rc;
    uint32_t event_num;
    uint32_t event_count;

    // #1 - Get event count from PMU
    event_num = 0;
    rc = pmu_get_event_count(event_num, &event_count);
    if (rc != ARM_DRIVER_OK) {return PMU_TEST_RC_FAIL;}

    return PMU_TEST_RC_OK;
}
