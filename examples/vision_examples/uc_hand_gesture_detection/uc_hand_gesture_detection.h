/*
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

#ifndef _UC_HAND_GESTURE_DETECTION_H_
#define _UC_HAND_GESTURE_DETECTION_H_

#ifdef __cplusplus
extern "C" {
#endif


/****************************** Include files ************************************** */

#include <stdint.h>
#include "service_uc_manager.h"
#include "logger.h"

/******************************* Macro definitions ********************************** */

/**
 * \addtogroup group_uc_hand_gesture_detection_macro_definitions
 * \{
 * \brief Macro definitions for Hand Gesture Detection model configurations.
 */

#if CONFIG_HD_MODEL
#define IMAGE_FRAME_SIZE                (CONFIG_APP_CAPTURE_FRAME_WIDTH * IMAGE_HEIGHT) /* HD image frame size */
#endif
/** \} group_uc_hand_gesture_detection_macro_definitions */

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
 * \addtogroup group_uc_hand_gesture_detection
 * \{
 * \brief Functions for Hand Gesture Detection Use Case operations (create, start, stop, etc.)
 */

/**
 * \brief Create use case Hand Gesture Detection data flow by configuring the required hardware
 * and connecting tasks via queues (FE --> NN --> PP)
 * 
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_hand_gesture_detection_create();

/**
 * \brief Start running data flow
 * 
 * \param None
 * 
 * \return UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_hand_gesture_detection_start();

/**
 * \brief Stop all tasks associated with Hand Gesture Detection
 * 
 * \param None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_hand_gesture_detection_stop();

/**
 * \brief Resume all tasks
 *
 * \param None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_hand_gesture_detection_resume();

/**
 * \brief Kill all tasks
 *
 * \param None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_hand_gesture_detection_kill();

/**
 * \brief Configure Vision supported parameters
 *
 * Sends a configuration message to the control task if all required task handles are valid.
 *
 * \param message Configuration message containing command and associated data
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_hand_gesture_detection_config(uc_message_t message);

/**
 * \brief  Auto create and start the usecase hand_gesture_detection
 *
 * \param None
 * 
 * \return  UC_MANAGER_RC_OK on success, UC_MANAGER_RC_ERROR on failure
 */
usecase_status_t uc_hand_gesture_detection_autorun_task();

/**
 * @brief Prints name of the loaded application
 */
void uc_hand_gesture_detection_loaded_application(void);

/**
 * @brief Register hand gesture detection use case with the manager
 */
void uc_hand_gesture_detection_register(void);

/** \} */  /* end of group_uc_hand_gesture_detection */

#ifdef __cplusplus
}
#endif
#endif /* _UC_HAND_GESTURE_DETECTION_H_ */
