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
 * @file	watchdog_test.c
 *
 * @brief	This file contains functions to unit test the Watchdog driver
 *
 * @details The tests are divided into 2 types:
 *			positive tests - check functionality, expected to pass
 *			negative tests - check error conditions, expected to fail
 */

//****************************** Include files *********************************

#include "Driver_Common.h"
#include "watchdog.h"
#include "watchdog_test.h"
#include "timer.h"
#include "logger.h"


//**************************** Macro definitions *******************************

//************************ Local Variable Definitions **************************

//**************************** Function definitions ****************************

/**
 * @brief	Test watchdog driver start
 * @param	none
 * @return	Success/error code
 */
uint32_t watchdog_test_start(void)
{
    int32_t rc;
    uint32_t timeout_seconds;

    // #1 - Check for value above maximum
    timeout_seconds = UINT32_MAX;
    rc = watchdog_start(timeout_seconds);
    if (rc != WATCHDOG_ERROR_INVALID_TIMEOUT) {return WATCHDOG_TEST_RC_FAIL;}

    // #2 - Check for value below minimum
    timeout_seconds = 0;
    rc = watchdog_start(timeout_seconds);
    if (rc != WATCHDOG_ERROR_INVALID_TIMEOUT) {return WATCHDOG_TEST_RC_FAIL;}

    // #3 - Check successful start
    timeout_seconds = 1;
    rc = watchdog_start(timeout_seconds);
    if (rc != ARM_DRIVER_OK) {return WATCHDOG_TEST_RC_FAIL;}

    // #4 - Check handling of busy error
    timeout_seconds = 1;
    rc = watchdog_start(timeout_seconds);
    if (rc != WATCHDOG_ERROR_BUSY) {return WATCHDOG_TEST_RC_FAIL;}

    // #5 - Successfully stop a watchdog timer
    rc = watchdog_stop();
    if (rc != ARM_DRIVER_OK) {return WATCHDOG_TEST_RC_FAIL;}
    
    return WATCHDOG_TEST_RC_OK;
}

/**
 * @brief	Test watchdog driver stop
 * @param	none
 * @return	Success/error code
 */
uint32_t watchdog_test_stop(void)
{
    int32_t rc;
    uint32_t timeout_seconds;

    // #1 - Attempt to stop an idle watchdog timer
    rc = watchdog_stop();
    if (rc != WATCHDOG_ERROR_NOT_RUNNING) {return WATCHDOG_TEST_RC_FAIL;}

    // #2 - Successfully start a watchdog timer
    timeout_seconds = 1;
    rc = watchdog_start(timeout_seconds);
    if (rc != ARM_DRIVER_OK) {return WATCHDOG_TEST_RC_FAIL;}

    // #3 - Successfully stop a watchdog timer
    rc = watchdog_stop();
    if (rc != ARM_DRIVER_OK) {return WATCHDOG_TEST_RC_FAIL;}

    return WATCHDOG_TEST_RC_OK;
}

/**
 * @brief	Test getting the status of the watchdog timer
 * @param	none
 * @return	Success/error code
 */
uint32_t watchdog_test_get_status(void)
{
    int32_t rc;
    uint32_t timeout_seconds;
    en_watchdog_status watchdog_status;

    // #1 - Check idle watchdog timer
    rc = watchdog_get_status(&watchdog_status);
    if ((rc != ARM_DRIVER_OK) || (watchdog_status != WATCHDOG_IDLE)) {return WATCHDOG_TEST_RC_FAIL;}

    // #2 - Successfully start a watchdog timer
    timeout_seconds = 1;
    rc = watchdog_start(timeout_seconds);
    if (rc != ARM_DRIVER_OK) {return WATCHDOG_TEST_RC_FAIL;}

    // #3 - Check running watchdog timer
    rc = watchdog_get_status(&watchdog_status);
    if ((rc != ARM_DRIVER_OK) || (watchdog_status != WATCHDOG_RUNNING)) {return WATCHDOG_TEST_RC_FAIL;}

    // #4 - Successfully stop a watchdog timer
    rc = watchdog_stop();
    if (rc != ARM_DRIVER_OK) {return WATCHDOG_TEST_RC_FAIL;}

    return WATCHDOG_TEST_RC_OK;
}

/**
 * @brief	Test refreshing the watchdog timer
 * @param	none
 * @return	Success/error code
 */
uint32_t watchdog_test_refresh(void)
{
    int32_t rc;
    uint32_t timeout_seconds;

    timer_init();

    // #1 - Refresh an idle watchdog timer
    rc = watchdog_refresh();
    if (rc != WATCHDOG_ERROR_NOT_RUNNING) {return WATCHDOG_TEST_RC_FAIL;}

    // #2 - Successfully start a watchdog timer
    timeout_seconds = 1;
    rc = watchdog_start(timeout_seconds);
    if (rc != ARM_DRIVER_OK) {return WATCHDOG_TEST_RC_FAIL;}

    // #3 - Refresh the watchdog several times
    rc = watchdog_refresh();
    if (rc != ARM_DRIVER_OK) {return WATCHDOG_TEST_RC_FAIL;}
    timer_wait_us(500000); // Wait half a second
    rc = watchdog_refresh();
    if (rc != ARM_DRIVER_OK) {return WATCHDOG_TEST_RC_FAIL;}
    timer_wait_us(500000); // Wait half a second
    rc = watchdog_refresh();
    if (rc != ARM_DRIVER_OK) {return WATCHDOG_TEST_RC_FAIL;}
    timer_wait_us(500000); // Wait half a second
    rc = watchdog_refresh();
    if (rc != ARM_DRIVER_OK) {return WATCHDOG_TEST_RC_FAIL;}

    // #4 - Refresh the watchdog after an NMI to test recovery
    timer_wait_us(2000000); // Wait more than 1 second
    rc = watchdog_refresh();

    // #5 - Successfully stop a watchdog timer
    rc = watchdog_stop();
    if (rc != ARM_DRIVER_OK) {return WATCHDOG_TEST_RC_FAIL;}

    return WATCHDOG_TEST_RC_OK;
}

#if CONFIG_UNITY_TEST
void watchdog_hook(uint32_t* sp)
{
    watchdog_refresh();
    LOG_DEBUG(LOG_MOD_WATCHDOG, "Watchdog test hook triggered\n");
}
#endif // CONFIG_UNITY_TEST
