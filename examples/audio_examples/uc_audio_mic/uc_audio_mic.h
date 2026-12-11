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


#ifndef _UC_AUDIO_MIC_H_
#define _UC_AUDIO_MIC_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "service_uc_manager.h"

//*************************** Function Declarations ****************************



/**
 * @brief  Create use case for running inference demo
 *
 */
int32_t uc_audio_mic_create();

/**
 * @brief  Start running data flow
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_audio_mic_start();

/**
 * @brief  Stop all running tasks (they could be resumed)
 *
 * @return SUCCESS/FAILURE
 */
void uc_audio_mic_stop();

/**
 * @brief  Resume all tasks
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_audio_mic_resume();

/**
 * @brief  Kill all tasks and free memory
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_audio_mic_kill();

/**
 * @brief   Configure the use case
 *
 *  @return SUCCESS/FAILURE
 */
int32_t uc_audio_mic_config(uc_message_t message);

/**
* \brief   Create UC audio mic application task
*
* \return  None
*/
void uc_audio_mic_autorun();

/**
 * @brief Prints name of the loaded application
 */
void uc_audio_mic_loaded_application(void);

/**
 * @brief Register audio mic use case with the manager
 */
void uc_audio_mic_register(void);

#ifdef __cplusplus
}
#endif
#endif /// _UC_AUDIO_MIC_H_

