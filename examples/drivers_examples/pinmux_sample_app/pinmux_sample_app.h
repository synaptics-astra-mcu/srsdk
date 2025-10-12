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

 #ifndef PINMUX_SAMPLE_APP_H
 #define PINMUX_SAMPLE_APP_H
 
/*******************************************************************************
*                          Include files
*******************************************************************************/
 
 #include <stdint.h>
 #include "syna_device.h"
 #include "pinmux.h"

/**
* \addtogroup group_pinmux_driver_sample_app
* \{
* Test Application for Pinmux peripheral
* This test application directly calls the Pinmux driver APIs to verify
* configuration of electrical characteristics and function routing for device pins.
* It tests:
* - Drive strength, input enable, pull-up,down,disabled, slew rate, Schmitt trigger settings
* - Configuring pin function
*
*/
/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/

/**
* \addtogroup group_pinmux_driver_test_function
* \{
* \brief Test functions for Pinmux driver
*/

/*******************************************************************************
* Function Name: pinmux_sample_app_task
****************************************************************************//**
*
* \brief Validates all Pinmux API Functionalities.
*
* \return void
*
*******************************************************************************/

void pinmux_sample_app_task(void);

/** \} group_pinmux_driver_test_function */
/** \} group_pinmux_driver_sample_app */


#endif /* PINMUX_SAMPLE_APP_H */

