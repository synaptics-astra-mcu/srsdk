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
#include "FreeRTOS.h"
#include "task.h"

#include <stdio.h>
#include "logger.h"
#include "syna_system_init.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"

#include "syna_system_init.h"
#include "usb_cdc_camera_sensor_tx_sample_app.h"


//*************************** Variable declarations ****************************

#if REMOVE_SEMIHOSTING_USAGE
	__asm(".global __use_no_semihosting\n\t");
#endif


//**************************** Function definitions ****************************

#if DISABLE_SCATTER_LOADING
	void $sub$$__scatterload(void) {}
#endif

int main(void)
{

	syna_system_init();

	syna_service_init();

	usb_cdc_camera_sensor_tx_sample_app();

    systick_init();

    vTaskStartScheduler();

	assert(0);

}
