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
 * \file    sample_demo_app.h
 * \brief	Header file of sample application
 */

#ifndef __SAMPLE_DEMO_APP_H__
#define __SAMPLE_DEMO_APP_H__

#include "syna_device.h"
#include "FreeRTOS.h"
#include "task.h"
#include "logger.h"
#include "fw_tasks.h"

/**
 * \addtogroup group_sample_demo_app
 * \{
 * Sample Demo Application
 *
 */

/*******************************************************************************
*                           Function Prototypes
*******************************************************************************/
/**
 * \addtogroup group_sample_demo_app_function_prototypes
 * \{
 * \brief Function Prototypes for sample demo application
 */

/**
 * \brief   Main function for the sample demo application
 * \return  None
 */
void sample_demo_app_main(void);

/** \} group_sample_demo_app_function_prototypes */

/** \} group_sample_demo_app */

#endif /* __SAMPLE_DEMO_APP_H__ */