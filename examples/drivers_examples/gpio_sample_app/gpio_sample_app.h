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
 * \file    gpio_sample_app.h
 * \brief	Header file of sample application for GPIO driver
 */

#ifndef __GPIO_SAMPLE_APP_H__
#define __GPIO_SAMPLE_APP_H__

#include "syna_device.h"

/**
 * \addtogroup group_gpio_sample_app
 * \{
 * Sample Application for GPIO Driver
 *
 */

/*******************************************************************************
*                           Macro Definitions
*******************************************************************************/
/**
 * \addtogroup group_gpio_sample_app_macro_definitions
 * \{
 * \brief Macro Definitions for GPIO sample application
 */

#define GPIO_SAMPLE_OUT_EN_TRUE                           true
#define GPIO_SAMPLE_OUT_EN_FALSE                          false
#define GPIO_SAMPLE_INT_EN_TRUE                           true
#define GPIO_SAMPLE_INT_EN_FALSE                          false
#define GPIO_SAMPLE_INT_MASK_TRUE                         true
#define GPIO_SAMPLE_INT_MASK_FALSE                        false
#define GPIO_SAMPLE_EDGE_INT_TRUE                         true
#define GPIO_SAMPLE_EDGE_INT_FALSE                        false
#define GPIO_SAMPLE_BOTH_EDGE_INT_TRUE                    true
#define GPIO_SAMPLE_BOTH_EDGE_INT_FALSE                   false
#define GPIO_SAMPLE_LEVEL_HIGH                            GPIO_INT_LEVEL_HIGH
#define GPIO_SAMPLE_LEVEL_LOW                             GPIO_INT_LEVEL_LOW
#define GPIO_SAMPLE_DEBOUNCE_TRUE                         true
#define GPIO_SAMPLE_DEBOUNCE_FALSE                        false

/** \} group_gpio_sample_app_macro_definitions */

/*******************************************************************************
*                           Function Prototypes
*******************************************************************************/
/**
 * \addtogroup group_gpio_sample_app_function_prototypes
 * \{
 * \brief Function Prototypes for GPIO driver sample application
 */

/**
 * \brief   Function to create task and call main of the GPIO sample application
 * \return  None
 */
void gpio_sample_app_start(void);

/** \} group_gpio_sample_app_function_prototypes */

/** \} group_gpio_sample_app */

#endif /* __GPIO_SAMPLE_APP_H__ */