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


/* ****************************** Include files ********************************* */

#include <assert.h>
#include "FreeRTOS.h"
#include "task.h"

#include <stdio.h>
#include "logger.h"
#include "syna_system_init.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"

#include "syna_system_init.h"
#include "uc_person_classification.h"


/* *************************** Variable declarations **************************** */

#if REMOVE_SEMIHOSTING_USAGE
	__asm(".global __use_no_semihosting\n\t");
#endif


/* **************************** Function definitions **************************** */

#if DISABLE_SCATTER_LOADING
	void $sub$$__scatterload(void) {}
#endif

int main(void)
{
    syna_system_init();                 /* Initializes all the drivers */
    syna_service_init();                /* Creates logger task and host API services */
#if CONFIG_UC_AUTO_RUN
    uc_person_classification_autorun_task();  /* Automatically creates and starts the Person classification use case */
#endif
    systick_init();                    /* Initializes system tick timer */
    vTaskStartScheduler();             /* Schedules idle and user tasks */

    assert(0);                         /* Should never reach here, ensures control never returns */
}
