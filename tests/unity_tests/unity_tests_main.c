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

#include <stdlib.h>
#include <assert.h>
#include "timer.h"
#include "FreeRTOS.h"
#include "task.h"
#include "logger.h"
#include "board.h"
#include "pinmux.h"
#include "irq.h"
#include "clk.h"
#include "syna_device.h"
#include "syna_system_init.h"

#if CONFIG_SERVICES_TEST_ENABLED
#include "services_unity_test.h"
#endif /* CONFIG_SERVICES_TEST_ENABLED */
#if CONFIG_DRIVERS_TEST_ENABLED
#include "drivers_unity_test.h"
#endif /* CONFIG_DRIVERS_TEST_ENABLED */
#if CONFIG_MODULE_HOST_API_ENABLED
    #include "host_unity_test.h"
#endif /* CONFIG_MODULE_HOST_API_ENABLED */
#if CONFIG_MODULE_DATA_FLOW_ENABLED
    #include "dfm_test.h"
#endif
#include "irq_unity_test.h"
#if CONFIG_MODULE_ARM_NPU_ENABLED
    #include "ethosu_unity_test.hpp"
    #include "infer_job_tests.hpp"
    #include "tflite_micro_unity_test.h"
#endif

#define UNITY_STACK_DEPTH                        2048
#define UC_MANAGER_TASK_PRIORITY                 (tskIDLE_PRIORITY + 1)

StackType_t  xStackUnity[UNITY_STACK_DEPTH];
StaticTask_t xTaskBufferUnity;

void unity_task(void* arg)
{

#if CONFIG_SERVICES_TEST_ENABLED
    services_unity_test_main();
#endif

/* init logger to consoles */
#if CONFIG_MODULE_LOGGER_ENABLED
    logger_init(LOGGER_IF_CONSOLE, LOGGER_BUFFER_DEFAULT_SIZE, LOGGER_ENABLE_ALL_MODULES, \
                CONFIG_LOG_LVL_LOWEST_AVAILABLE, LOGGER_MODE_ASCII);
#endif

    board_pinmux_init();

#if CONFIG_MODULE_DATA_FLOW_ENABLED
    do_dfm_test();
#endif

#if CONFIG_DRIVERS_TEST_ENABLED
    drivers_unity_test_main();
#endif

#if CONFIG_MODULE_HOST_API_ENABLED
    host_unity_test_main();
#endif
    vTaskDelete(NULL);
}

static void setup_buffering() {
    static char stdout_buf[256];
    setvbuf(stdout, stdout_buf, _IOLBF, sizeof(stdout_buf)); // Line buffered
}

void clk_test_init(void)
{
    clk_init_tree(CLK_PLL_CFG_HIGH);            // init clock tree
    SystemCoreClockUpdate();                    // set system clock
}

void unity_tests_main()
{
    /* initialize security bits for ethos-u */
    sse300_sec_acc_init();

    setup_buffering();
    clk_test_init();
    irq_init();
    /* irq_unity_test_main(); */
    /* NOTE: This call is intentionally disabled by default to avoid conflicts
     * with the Timer unit tests.
     *
     * To run IRQ tests:
     * - Ensure that Timer unit tests are disabled, OR
     * - Run the IRQ tests in isolation from other modules.
     *
     * Uncomment the above line only when it is safe to execute IRQ tests
     * independently.
     */
    timer_init();

    TaskHandle_t unity_handle;
    unity_handle = xTaskCreateStatic(unity_task,            // Task function
                        "Unity",                            // Task name (for debugging)
                        UNITY_STACK_DEPTH,                  // Stack depth (in words)
                        NULL,                               // Task parameter
                        UC_MANAGER_TASK_PRIORITY,           // Task priority
                        xStackUnity,                        // Stack buffer
                        &xTaskBufferUnity                   // Task control block (TCB)
                        );
}
