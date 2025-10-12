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


#ifndef IMAGE_STITCHING_H_
#define IMAGE_STITCHING_H_

#ifdef __cplusplus
extern "C" {
#endif
//****************************** Include files *********************************

#include <stdint.h>
#include "service_uc_manager.h"
#include "logger.h"

#include "uc_jpeg_preroll.h"
//*************************** Function Declarations ****************************

/**
 * @brief Create use case HD image stitching data flow by configuring the required hardware
 * 		   and connecting tasks via queues ()
 */
int32_t uc_image_stitching_create();

/**
 * @brief  Start running data flow
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_image_stitching_start();

#ifdef __cplusplus
}
#endif

#endif /* UC_IMAGE_STICHING_H_ */