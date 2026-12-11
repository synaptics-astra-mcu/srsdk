/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2026 Synaptics Incorporated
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

#ifndef IIM423XX_SAMPLE_APP_H
#define IIM423XX_SAMPLE_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdint.h>
#include "i3c.h"

/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/
/*******************************************************************************
* Function Name: iim423xx_configure_controller
********************************************************************************
*
* Configures the I3C controller instance for the IIM423xx sample application.
*
* \return i3c_status_en Status of the controller configuration.
*
*******************************************************************************/
i3c_status_en iim423xx_configure_controller(void);

/*******************************************************************************
* Function Name: iim423xx_init_and_set_configuration_test
********************************************************************************
*
* Initializes I3C and applies base controller configuration for the sample.
*
* \return i3c_status_en Status of initialization/configuration.
*
*******************************************************************************/
i3c_status_en iim423xx_init_and_set_configuration_test(void);

/*******************************************************************************
* Function Name: iim423xx_dynamic_address_assignment_test
********************************************************************************
*
* Executes Dynamic Address Assignment (DAA) and prints discovered targets.
*
* \return i3c_status_en Status of DAA execution.
*
*******************************************************************************/
i3c_status_en iim423xx_dynamic_address_assignment_test(void);

/*******************************************************************************
* Function Name: iim423xx_accel_data_read_test
********************************************************************************
*
* Runs the accelerometer polling/read validation flow.
*
* \return i3c_status_en Status of the accelerometer test.
*
*******************************************************************************/
i3c_status_en iim423xx_accel_data_read_test(void);

/*******************************************************************************
* Function Name: iim423xx_fifo_read_test
********************************************************************************
*
* Runs the FIFO burst-read validation flow.
*
* \return i3c_status_en Status of the FIFO read test.
*
*******************************************************************************/
i3c_status_en iim423xx_fifo_read_test(void);

/*******************************************************************************
* Function Name: iim423xx_tilt_detection_test
********************************************************************************
*
* Runs the APEX tilt-detection validation flow.
*
* \return i3c_status_en Status of the tilt detection test.
*
*******************************************************************************/
i3c_status_en iim423xx_tilt_detection_test(void);

/*******************************************************************************
* Function Name: iim423xx_tap_detection_test
********************************************************************************
*
* Runs the APEX tap-detection validation flow.
*
* \return i3c_status_en Status of the tap detection test.
*
*******************************************************************************/
i3c_status_en iim423xx_tap_detection_test(void);

/*******************************************************************************
* Function Name: iim423xx_wake_on_motion_test
********************************************************************************
*
* Runs the wake-on-motion validation flow and runtime motion classification.
*
* \return i3c_status_en Status of the wake-on-motion test.
*
*******************************************************************************/
i3c_status_en iim423xx_wake_on_motion_test(void);

/*******************************************************************************
* Function Name: inv_iim423xx_sleep_us
********************************************************************************
*
* Platform delay hook used by the IIM423xx driver.
*
* \param us Delay in microseconds.
*
* \return void
*
*******************************************************************************/
void inv_iim423xx_sleep_us(uint32_t us);

/*******************************************************************************
* Function Name: inv_iim423xx_get_time_us
********************************************************************************
*
* Platform timestamp hook used by the IIM423xx driver.
*
* \return uint64_t Time in microseconds.
*
*******************************************************************************/
uint64_t inv_iim423xx_get_time_us(void);

/*******************************************************************************
* Function Name: iim423xx_sample_app_task
********************************************************************************
*
* Entry point for the IIM423xx sample application task.
*
* \return void
*
*******************************************************************************/
void iim423xx_sample_app_task(void);

#ifdef __cplusplus
}
#endif

#endif /* IIM423XX_SAMPLE_APP_H */
