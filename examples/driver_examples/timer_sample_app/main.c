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

#include <assert.h>
#include <stdbool.h>
#include "logger.h"
#include "timer.h"
#include "fw_tasks.h"
#include "syna_version.h"
#include "timer_sample_app.h"
#include "syna_system_init.h"
#if CONFIG_SECLIB_ENABLED
#include "secure_definition.h"
#else
static inline void set_secure_attributes(void) {}
#endif
#include "dmem.h"
#include "hw_init.h"

#define DEFAULT_STACK_DEPTH                 (8 * configMINIMAL_STACK_SIZE)
#define UC_MANAGER_TASK_PRIORITY            (tskIDLE_PRIORITY + 1)

static StackType_t timer_sample_app_stack[DEFAULT_STACK_DEPTH];
static StaticTask_t timer_sample_app_taskdef;

#if REMOVE_SEMIHOSTING_USAGE
    __asm(".global __use_no_semihosting\n\t");
#endif

#if !defined(__ARMCC_VERSION)
    __attribute__((cmse_nonsecure_entry))
    void dummy_veneer(void)
    {
    }
#endif

#if DISABLE_SCATTER_LOADING
    void $sub$$__scatterload(void) {}
#endif

static void app_driver_init(void)
{
    int32_t rc = ARM_DRIVER_OK;
    bool error_occured = false;

    if ((rc = timer_init()) != ARM_DRIVER_OK) {
        LOG_INFO(LOG_MOD_TIMER, "timer_init() failed! rc = %d\n", rc);
        error_occured = true;
    }

    if (!error_occured) {
        LOG_INFO(LOG_MOD_SYSTEM, "Application drivers initialization complete without errors.\n");
    }
}

int main(void)
{
    dmem_init();

    syna_system_init();

    set_secure_attributes();

    app_board_init();

    syna_logger_init();

    app_driver_init();

    syna_service_init();

    sdk_version();

    xTaskCreateStatic((void*)timer_sample_app_main,
                      "Timer Sample App",
                      DEFAULT_STACK_DEPTH,
                      NULL,
                      UC_MANAGER_TASK_PRIORITY,
                      timer_sample_app_stack,
                      &timer_sample_app_taskdef);

    vTaskStartScheduler();

    assert(0);

    return 0;
}
