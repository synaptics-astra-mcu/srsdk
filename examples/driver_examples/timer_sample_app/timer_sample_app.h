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
 * \file    timer_sample_app.h
 *
 * \brief   Timer sample application interfaces
 */

#ifndef TIMER_SAMPLE_APP_H
#define TIMER_SAMPLE_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "syna_device.h"

/*******************************************************************************
*                              Type definitions
*******************************************************************************/
/**
 * \brief Result codes returned by timer sample-app testcases.
 */
typedef enum {
    TIMER_TEST_PASS = 0,  /**< Testcase completed successfully */
    TIMER_TEST_FAIL = 1,  /**< Testcase detected an error */
    TIMER_TEST_SKIP = 2   /**< Testcase was skipped for this configuration */
} timer_test_result_t;

/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/
/*******************************************************************************
* Function Name: timer_test_blocking_wait_apis
********************************************************************************
*
* Validates the blocking wait APIs in microsecond and tick units.
*
* \return timer_test_result_t Result of the testcase execution.
*
*******************************************************************************/
timer_test_result_t timer_test_blocking_wait_apis(void);

/*******************************************************************************
* Function Name: timer_test_oneshot_mode
********************************************************************************
*
* Validates one-shot timer behavior and idle transition after expiry.
*
* \return timer_test_result_t Result of the testcase execution.
*
*******************************************************************************/
timer_test_result_t timer_test_oneshot_mode(void);

/*******************************************************************************
* Function Name: timer_test_periodic_mode
********************************************************************************
*
* Validates periodic timer behavior and stop handling.
*
* \return timer_test_result_t Result of the testcase execution.
*
*******************************************************************************/
timer_test_result_t timer_test_periodic_mode(void);

/*******************************************************************************
* Function Name: timer_test_system_count_and_remaining
********************************************************************************
*
* Validates system counter progression and remaining-time query APIs.
*
* \return timer_test_result_t Result of the testcase execution.
*
*******************************************************************************/
timer_test_result_t timer_test_system_count_and_remaining(void);

/*******************************************************************************
* Function Name: timer_test_cancel_running_oneshot
********************************************************************************
*
* Validates stopping a running one-shot timer before expiry.
*
* \return timer_test_result_t Result of the testcase execution.
*
*******************************************************************************/
timer_test_result_t timer_test_cancel_running_oneshot(void);

/*******************************************************************************
* Function Name: timer_test_slowclk_modes
********************************************************************************
*
* Validates slow-clock one-shot and periodic timer behavior.
*
* \return timer_test_result_t Result of the testcase execution.
*
*******************************************************************************/
timer_test_result_t timer_test_slowclk_modes(void);

/*******************************************************************************
* Function Name: timer_sample_app_main
********************************************************************************
*
* Executes the configured timer sample application test flow.
*
* \return void
*
*******************************************************************************/
void timer_sample_app_main(void);

#ifdef __cplusplus
}
#endif

#endif /* TIMER_SAMPLE_APP_H */
