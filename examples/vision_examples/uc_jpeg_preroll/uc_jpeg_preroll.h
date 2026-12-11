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


#ifndef UC_JPEG_PREROLL_H_
#define UC_JPEG_PREROLL_H_

#ifdef __cplusplus
extern "C" {
#endif
//****************************** Include files *********************************

#include <stdint.h>
#include "service_uc_manager.h"
#include "logger.h"


//*************************** Function Declarations ****************************

/**
 * @brief Create use case HD image stitching data flow by configuring the required hardware
 * 		   and connecting tasks via queues ()
 */
int32_t uc_jpeg_preroll_create();

/**
 * @brief  Start running data flow
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_jpeg_preroll_capture();

/**
 * @brief  Stop all running tasks (they could be resumed)
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_image_preroll_switch_gear();

/**
 * @brief  Resume all tasks
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_jpeg_preroll_send_jpeg_frame();

/**
 * @brief  Kill all tasks and free memory
 *
 * @return SUCCESS/FAILURE
 */
void uc_jpeg_preroll_kill();

/**
 * @brief  Configure UC Vision supported parameters
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_jpeg_preroll_config(uc_message_t message);

uint32_t uc_jpeg_preroll_config_programmer();

void get_model_output_params();

void uc_jpeg_preroll_autorun();

/**
 * @brief Prints name of the loaded application
 */
void uc_jpeg_preroll_loaded_application(void);

/**
 * @brief Register jpeg preroll use case with the manager
 */
void uc_jpeg_preroll_register(void);

#ifdef __cplusplus
}
#endif

#endif /* UC_IMAGE_STICHING_H_ */
