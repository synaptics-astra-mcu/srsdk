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

 #ifndef I2C_SAMPLE_APP_H
 #define I2C_SAMPLE_APP_H
 
/*******************************************************************************
*                          Include files
*******************************************************************************/
 
#include "semphr.h"
#include <stdint.h>
#include "i2c.h"

/*******************************************************************************
*                              Variable definitions
*******************************************************************************/
extern SemaphoreHandle_t target_ready_semaphore;
extern SemaphoreHandle_t i2c_controller_semaphore;
extern SemaphoreHandle_t i2c_target_semaphore;

/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/

/**
* \addtogroup group_i2c_driver_test_function
* \{
* \brief Test functions for I2C driver
*/

/*******************************************************************************
* Function Name: i2c_controller_task
****************************************************************************//**
 * \brief        Execute the I²C controller task for validating I²C controller APIs.
 * \param[in]    pvParams
 *
 * \return       void
 */
void i2c_controller_task(void *pvParams);

/*******************************************************************************
* Function Name: i2c_controller_task
****************************************************************************//**
 * \brief     Execute the I²C target task for validating I²C target mode APIs.
 * \param[in] pvParams
 *
 * \return    void
 */
void i2c_target_task(void *pvParams);



/** \} group_i2c_driver_test_function */
/** \} group_i2c_driver_sample_app */


#endif /* I2C_SAMPLE_APP_H */
