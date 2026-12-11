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


#ifndef _SERVICE_UC_MANAGER_H_
#define _SERVICE_UC_MANAGER_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include "service_uc_manager_opcodes.h"
#include "host_api_utils.h"
#include "host_api.h"


//**************************** Macro definitions *******************************

// Use case IDs
#define USECASE_PERSON_CLASSIFICATION					  1
#define USECASE_PERSON_DETECTION					      2
#define USECASE_PERSON_SEGMENTATION                       3
#define USECASE_PERSON_POSE_DETECTION                     4
#define USECASE_HAND_GESTURE_DETECTION                    5
#define USECASE_FID_HGD				                      7
#define USECASE_JPEG_PREROLL                              10
#define USECASE_AUDIO_MIC                                 12

#define UC_MANAGER_RC_OK					              0
#define UC_MANAGER_RC_ERROR				                 -1

#define MAX_TASK_PARAMETERS					              4


//***************************** Type definitions *******************************

/**
 * @brief Structure describes the fields of a message between use case tasks
 */
typedef struct uc_message
{
	uint8_t	command;
	uint8_t	data[MAX_TASK_PARAMETERS];
} uc_message_t;


//*************************** Function declarations ****************************

/**
 * @brief  Executes use case manager service opcodes
 *
 * @return None
 */
void service_uc_manager_task(void *pvParameters);

#ifdef __cplusplus
}
#endif
#endif /// _SERVICE_UC_MANAGER_H_

