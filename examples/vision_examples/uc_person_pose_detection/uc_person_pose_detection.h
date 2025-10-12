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


#ifndef _UC_PERSON_POSE_DETECTION_H_
#define _UC_PERSON_POSE_DETECTION_H_

#ifdef __cplusplus
extern "C" {
#endif


/****************************** Include files ************************************** */

#include <stdint.h>
#include "service_uc_manager.h"
#include "logger.h"

/******************************* Macro definitions ********************************** */

/**
 * \addtogroup group_uc_person_pose_detection_macro_definitions
 * \{
 * \brief Macro definitions for Person Pose detection model configurations.
 */
#if CONFIG_WQVGA_MODEL
#define MODEL_INPUT_WIDTH               480                         /* WQVGA model input width */
#define MODEL_INPUT_HEIGHT              256                         /* WQVGA model input height */
#elif CONFIG_VGA_MODEL
#define MODEL_INPUT_WIDTH               640                         /* VGA model input width */
#define MODEL_INPUT_HEIGHT              480                         /* VGA model input height */
#define CAPTURE_FRAME_WIDTH             648                         /* VGA capture frame width */
#endif

#if CONFIG_VGA_MODEL
#define IMAGE_FRAME_SIZE                (CAPTURE_FRAME_WIDTH * IMAGE_HEIGHT) /* VGA image frame size */
#elif CONFIG_WQVGA_MODEL
#define IMAGE_FRAME_SIZE                (IMAGE_WIDTH * IMAGE_HEIGHT) /* WQVGA image frame size */
#endif
/** \} group_uc_person_pose_detection_macro_definitions */

/******************************* Type Definitions ****************************** */

/**
 * \typedef usecase_status_t
 * \brief 32-bit signed integer used for usecase status codes.
 *
 * Used with \ref UC_MANAGER_RC_OK and \ref UC_MANAGER_RC_ERROR.
 */
typedef int32_t usecase_status_t;

/*************************** Function Declarations ***************************** */

/**
 * \addtogroup group_uc_person_pose_detection
 * \{
 * \brief Functions for Person Pose detection Use Case operations (create, start, stop, etc.)
 */

/**
 * \brief Create use case person pose_detection data flow by configuring the required hardware
 * and connecting tasks via queues (FE --> NN --> PP)
 * 
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_create();

/**
 * \brief Start running data flow
 * 
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_start();

/**
 * \brief Stop all tasks associated with person pose detection
 * 
 * \param None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_stop();

/**
 * \brief Resume all tasks
 *
 * \param None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_resume();

/**
 * \brief Kill all tasks
 *
 * \param None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_kill();

/**
 * \brief Configure Vision supported parameters
 *
 * Sends a configuration message to the control task if all required task handles are valid.
 *
 * \param message Configuration message containing command and associated data
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_config(uc_message_t message);

/**
 * \brief  Auto create and start the usecase person_pose_detection
 *
 * \param None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_person_pose_detection_autorun_task();

/** \} */  /* end of group_uc_person_pose_detection */

#ifdef __cplusplus
}
#endif
#endif /* _UC_PERSON_POSE_DETECTION_H_ */