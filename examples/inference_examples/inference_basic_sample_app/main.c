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

//****************************** Include files *********************************

#include <assert.h>
#include "logger.h"
#include "board.h"
#include "timer.h"
#include "fw_tasks.h"
#include "inference_basic_sample_app.hpp"
#include "syna_version.h"
#include "syna_system_init.h"
#include "hw_init.h"

/*******************************************************************************
*                          Variable declarations
*******************************************************************************/

#if REMOVE_SEMIHOSTING_USAGE
    __asm(".global __use_no_semihosting\n\t");
#endif

#if !defined(__ARMCC_VERSION)
    __attribute__((cmse_nonsecure_entry))
    void dummy_veneer(void) {
    }
#endif

#if DISABLE_SCATTER_LOADING
    void $sub$$__scatterload(void) {}
#endif

/*******************************************************************************
*                          Function definitions
*******************************************************************************/

/**
 * \brief Application specific driver initialization
 */
static void app_driver_init(void)
{
    int32_t rc = ARM_DRIVER_OK;
    bool error_occured = false;

    /* Init system timers. */
    if ((rc = timer_init()) != ARM_DRIVER_OK) {
        LOG_INFO(LOG_MOD_TIMER, "timer_init() failed! rc = %d\n", rc);
        error_occured = true;
    }

    if(error_occured != true) {
        LOG_INFO(LOG_MOD_SYSTEM, "Application drivers initialization complete without errors.\n");
    }
}

int main(void)
{
    /* Initilaize System drivers*/
    syna_system_init();

    /* Configure app and board initialization sequence. */
    app_board_init();

    /* Initialize runtime logger from centralized service setup. */
    syna_logger_init();

    /* Initialize app specific drivers */
    app_driver_init();

    /* Create syna services task */
    syna_service_init();

    /* Print SDK version */
    sdk_version();

    /* Start Inference basic sample app. */

    /* Create task from which the inference will be triggered */
    BaseType_t task_status = xTaskCreate (single_model_sample_app,
                                            "single_model",
                                            512,
                                            NULL,
                                            tskIDLE_PRIORITY+1,
                                            NULL);
    if(task_status != pdPASS)
    {
        LOG_ERROR(LOG_MOD_INFERENCE, "Error creating single model task !!!!!!\n");
    }

    /* Schedules idle and user tasks */
    vTaskStartScheduler();

    /* Should never reach here, ensures control never returns */
    assert(0);

    return 0;
}
