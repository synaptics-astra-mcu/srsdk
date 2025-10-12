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
 * @file service_uc_manager_opcodes.c
 *
 * @brief This file contains all supported opcodes of use-case manager service
 */

//****************************** Include files *********************************

#include "service_uc_manager.h"
#include "host_api_utils.h"
#if CONFIG_UC_PERSON_CLASSIFICATION_ENABLED
#include "uc_person_classification.h"
#elif CONFIG_UC_PERSON_DETECTION_ENABLED
#include "uc_person_detection.h"
#elif CONFIG_UC_PERSON_SEGMENTATION_ENABLED
#include "uc_person_segmentation.h"
#elif CONFIG_UC_PERSON_POSE_DETECTION_ENABLED
#include "uc_person_pose_detection.h"
#elif CONFIG_UC_JPEG_PREROLL_ENABLED || CONFIG_UC_DOORBELL_ENABLED
#include "uc_jpeg_preroll.h"
#elif CONFIG_UC_AUDIO_MIC_ENABLED
#include "uc_audio_mic.h"
#endif
//***************************** Type definitions *******************************

/**
 * @brief Structure describes input buffer fields
 */
#pragma pack(push, 1)

	typedef struct input
	{
		h_api_header_t	header;
		uint8_t     	usecase_id;
		uc_message_t 	message;
	} input_t;

#pragma pack(pop)

//**************************** Function definitions ****************************

/**
 * @brief  Create a use case data flow by configuring the required hardware
 * 		   and connecting tasks via queues (FE --> NN --> PP)
 *
 * @return SUCCESS/FAILURE
 */
int uc_manager_create_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
	input_t p_input;
	memcpy(&p_input, input_data, sizeof(input_t));

	switch (p_input.usecase_id)
	{
#if CONFIG_UC_PERSON_CLASSIFICATION_ENABLED
		case USECASE_PERSON_CLASSIFICATION:
			return uc_person_classification_create();
#elif CONFIG_UC_PERSON_DETECTION_ENABLED
		case USECASE_PERSON_DETECTION:
			return uc_person_detection_create();
#elif CONFIG_UC_PERSON_SEGMENTATION_ENABLED
		case USECASE_PERSON_SEGMENTATION:
			return uc_person_segmentation_create();
#elif CONFIG_UC_PERSON_POSE_DETECTION_ENABLED
		case USECASE_PERSON_POSE_DETECTION:
			return uc_person_pose_detection_create();
#elif CONFIG_MODULE_JPEG_ENCODER_ENABLED && CONFIG_UC_JPEG_PREROLL_ENABLED
		case USECASE_JPEG_PREROLL:
			return uc_jpeg_preroll_create();
#elif CONFIG_UC_AUDIO_MIC_ENABLED
		case USECASE_AUDIO_MIC:
			return uc_audio_mic_create();
#endif
		default:
			LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d was not enabled.\n", p_input.usecase_id);
			break;
	}

	return UC_MANAGER_RC_ERROR;
}


/**
 * @brief  Start running a use case
 *
 * @return SUCCESS/FAILURE
 */
int uc_manager_start_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
	input_t p_input;
	memcpy(&p_input, input_data, sizeof(input_t));

	switch (p_input.usecase_id)
	{
#if CONFIG_UC_PERSON_CLASSIFICATION_ENABLED
		case USECASE_PERSON_CLASSIFICATION:
			return uc_person_classification_start();
#elif CONFIG_UC_PERSON_DETECTION_ENABLED
		case USECASE_PERSON_DETECTION:
			return uc_person_detection_start();
#elif CONFIG_UC_PERSON_SEGMENTATION_ENABLED
		case USECASE_PERSON_SEGMENTATION:
			return uc_person_segmentation_start();
#elif CONFIG_UC_PERSON_POSE_DETECTION_ENABLED
		case USECASE_PERSON_POSE_DETECTION:
			return uc_person_pose_detection_start();
#elif CONFIG_MODULE_JPEG_ENCODER_ENABLED && CONFIG_UC_JPEG_PREROLL_ENABLED
		case USECASE_JPEG_PREROLL:
			return uc_jpeg_preroll_capture();
#elif CONFIG_UC_AUDIO_MIC_ENABLED
		case USECASE_AUDIO_MIC:
			return uc_audio_mic_start();
#endif

		default:
			if ((p_input.usecase_id == USECASE_PERSON_CLASSIFICATION) || 
				(p_input.usecase_id == USECASE_PERSON_DETECTION)      || 
				(p_input.usecase_id == USECASE_PERSON_SEGMENTATION)   ||
				(p_input.usecase_id == USECASE_PERSON_POSE_DETECTION) ||
				(p_input.usecase_id == USECASE_AUDIO_MIC))
				LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d was not enabled.\n", p_input.usecase_id);
			else
				LOG_WARNING(LOG_MOD_GENERIC, "Use case ID %d does not support this command.\n", p_input.usecase_id);
			break;
	}

	return UC_MANAGER_RC_ERROR;
}


/**
 * @brief  Stop running a use case (it could be resumed)
 *
 * @return SUCCESS/FAILURE
 */
int uc_manager_stop_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
	input_t p_input;
	memcpy(&p_input, input_data, sizeof(input_t));

	switch (p_input.usecase_id)
	{
#if CONFIG_UC_PERSON_CLASSIFICATION_ENABLED
		case USECASE_PERSON_CLASSIFICATION:
			uc_person_classification_stop();
			break;
#elif CONFIG_UC_PERSON_DETECTION_ENABLED
		case USECASE_PERSON_DETECTION:
			uc_person_detection_stop();
			break;
#elif CONFIG_UC_PERSON_SEGMENTATION_ENABLED
		case USECASE_PERSON_SEGMENTATION:
			uc_person_segmentation_stop();
			break;
#elif CONFIG_UC_PERSON_POSE_DETECTION_ENABLED
		case USECASE_PERSON_POSE_DETECTION:
			uc_person_pose_detection_stop();
			break;
#elif CONFIG_UC_AUDIO_MIC_ENABLED
		case USECASE_AUDIO_MIC:
			uc_audio_mic_stop();
			break;
#endif

		default:
			if ((p_input.usecase_id == USECASE_PERSON_CLASSIFICATION) || 
				(p_input.usecase_id == USECASE_PERSON_DETECTION)      || 
				(p_input.usecase_id == USECASE_PERSON_SEGMENTATION)   ||
				(p_input.usecase_id == USECASE_PERSON_POSE_DETECTION) ||
				(p_input.usecase_id == USECASE_AUDIO_MIC))

				LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d was not enabled.\n", p_input.usecase_id);
			else
				LOG_WARNING(LOG_MOD_GENERIC, "Use case ID %d does not support this command.\n", p_input.usecase_id);
			break;
	}

	return UC_MANAGER_RC_OK;
}



/**
 * @brief  Resume a suspended use case
 *
 * @return SUCCESS/FAILURE
 */
int uc_manager_resume_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
	input_t p_input;
	memcpy(&p_input, input_data, sizeof(input_t));

	switch (p_input.usecase_id)
	{
#if CONFIG_UC_PERSON_CLASSIFICATION_ENABLED
		case USECASE_PERSON_CLASSIFICATION:
			uc_person_classification_resume();
			break;
#elif CONFIG_UC_PERSON_DETECTION_ENABLED
		case USECASE_PERSON_DETECTION:
			uc_person_detection_resume();
			break;
#elif CONFIG_UC_PERSON_SEGMENTATION_ENABLED
		case USECASE_PERSON_SEGMENTATION:
			uc_person_segmentation_resume();
			break;
#elif CONFIG_UC_PERSON_POSE_DETECTION_ENABLED
		case USECASE_PERSON_POSE_DETECTION:
			uc_person_pose_detection_resume();
			break;
#elif CONFIG_UC_AUDIO_MIC_ENABLED
		case USECASE_AUDIO_MIC:
			uc_audio_mic_resume();
			break;
#endif

		default:
			if ((p_input.usecase_id == USECASE_PERSON_CLASSIFICATION) || 
				(p_input.usecase_id == USECASE_PERSON_DETECTION)      || 
				(p_input.usecase_id == USECASE_PERSON_SEGMENTATION)   ||
				(p_input.usecase_id == USECASE_PERSON_POSE_DETECTION) ||
				(p_input.usecase_id == USECASE_AUDIO_MIC))
				LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d was not enabled.\n", p_input.usecase_id);
			else
				LOG_WARNING(LOG_MOD_GENERIC, "Use case ID %d does not support this command.\n", p_input.usecase_id);
			break;
	}

	return UC_MANAGER_RC_OK;
}


/**
 * @brief  Kill use case and free memory
 *
 * @return SUCCESS/FAILURE
 */
int uc_manager_kill_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
	input_t p_input;
	memcpy(&p_input, input_data, sizeof(input_t));

	switch (p_input.usecase_id)
	{
#if CONFIG_UC_PERSON_CLASSIFICATION_ENABLED
		case USECASE_PERSON_CLASSIFICATION:
			uc_person_classification_kill();
			break;
#elif CONFIG_UC_PERSON_DETECTION_ENABLED
		case USECASE_PERSON_DETECTION:
			uc_person_detection_kill();
			break;
#elif CONFIG_UC_PERSON_SEGMENTATION_ENABLED
		case USECASE_PERSON_SEGMENTATION:
			uc_person_segmentation_kill();
			break;
#elif CONFIG_UC_PERSON_POSE_DETECTION_ENABLED
		case USECASE_PERSON_POSE_DETECTION:
			uc_person_pose_detection_kill();
			break;
#elif CONFIG_UC_AUDIO_MIC_ENABLED
		case USECASE_AUDIO_MIC:
			uc_audio_mic_kill();
			break;
#endif

		default:
			if ((p_input.usecase_id == USECASE_PERSON_CLASSIFICATION) || 
				(p_input.usecase_id == USECASE_PERSON_DETECTION)      || 
				(p_input.usecase_id == USECASE_PERSON_SEGMENTATION)   ||
				(p_input.usecase_id == USECASE_PERSON_POSE_DETECTION) ||
				(p_input.usecase_id == USECASE_AUDIO_MIC))
				LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d was not enabled.\n", p_input.usecase_id);
			else
				LOG_WARNING(LOG_MOD_GENERIC, "Use case ID %d does not support this command.\n", p_input.usecase_id);
			break;
	}

	return UC_MANAGER_RC_OK;
}


/**
 * @brief  Configure use case supported parameters
 *
 * @return SUCCESS/FAILURE
 */
int uc_manager_config_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
	input_t p_input;
	memcpy(&p_input, input_data, sizeof(input_t));

	switch (p_input.usecase_id)
	{
#if CONFIG_UC_PERSON_CLASSIFICATION_ENABLED
		case USECASE_PERSON_CLASSIFICATION:
			uc_person_classification_config(p_input.message);
			break;
#elif CONFIG_UC_PERSON_DETECTION_ENABLED
		case USECASE_PERSON_DETECTION:
			uc_person_detection_config(p_input.message);
			break;
#elif CONFIG_UC_PERSON_SEGMENTATION_ENABLED
		case USECASE_PERSON_SEGMENTATION:
			uc_person_segmentation_config(p_input.message);
			break;
#elif CONFIG_UC_PERSON_POSE_DETECTION_ENABLED
		case USECASE_PERSON_POSE_DETECTION:
			uc_person_pose_detection_config(p_input.message);
			break;
#elif CONFIG_MODULE_JPEG_ENCODER_ENABLED && CONFIG_UC_JPEG_PREROLL_ENABLED
		case USECASE_JPEG_PREROLL:
			return uc_jpeg_preroll_config();
#elif CONFIG_UC_AUDIO_MIC_ENABLED
		case USECASE_AUDIO_MIC:
			uc_audio_mic_config();
			break;
#endif

		default:
			if ((p_input.usecase_id == USECASE_PERSON_CLASSIFICATION) || 
				(p_input.usecase_id == USECASE_PERSON_DETECTION)      || 
				(p_input.usecase_id == USECASE_PERSON_SEGMENTATION)   ||
				(p_input.usecase_id == USECASE_PERSON_POSE_DETECTION) ||
				(p_input.usecase_id == USECASE_AUDIO_MIC))
				LOG_ERROR(LOG_MOD_GENERIC, "Use case ID %d was not enabled.\n", p_input.usecase_id);
			else
				LOG_WARNING(LOG_MOD_GENERIC, "Use case ID %d does not support this command.\n", p_input.usecase_id);
			break;
	}

	return UC_MANAGER_RC_OK;
}

int uc_manager_gearswitch_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
	input_t p_input;
	memcpy(&p_input, input_data, sizeof(input_t));

	switch (p_input.usecase_id)
	{
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED && CONFIG_UC_JPEG_PREROLL_ENABLED
		case USECASE_JPEG_PREROLL:
			return uc_image_preroll_switch_gear();
#endif
		default:
			LOG_WARNING(LOG_MOD_GENERIC, "Use case ID %d does not support this command.\n", p_input.usecase_id);
			break;
	}
	return UC_MANAGER_RC_OK;
}

int uc_manager_sendjpeg_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
	input_t p_input;
	memcpy(&p_input, input_data, sizeof(input_t));

	switch (p_input.usecase_id)
	{
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED && CONFIG_UC_JPEG_PREROLL_ENABLED
		case USECASE_JPEG_PREROLL:
			return uc_jpeg_preroll_send_jpeg_frame();
#endif
		default:
			LOG_WARNING(LOG_MOD_GENERIC, "Use case ID %d does not support this command.\n", p_input.usecase_id);
			break;
	}
	return UC_MANAGER_RC_OK;
}

int uc_manager_configprogrammer_usecase(uint8_t id, uint8_t* input_data, uint8_t* output)
{
	input_t p_input;
	memcpy(&p_input, input_data, sizeof(input_t));

	switch (p_input.usecase_id)
	{
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED && CONFIG_UC_JPEG_PREROLL_ENABLED
		case USECASE_JPEG_PREROLL:
			return uc_jpeg_preroll_config_programmer();
#endif
		default:
			LOG_WARNING(LOG_MOD_GENERIC, "Use case ID %d does not support this command.\n", p_input.usecase_id);
			break;
	}
	return UC_MANAGER_RC_OK;
}

#if CONFIG_UC_AUTO_RUN
/**
 * @brief  Stop use case in auto run (it could be resumed)
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_auto_stop_usecase(void)
{
	int32_t rc = UC_MANAGER_RC_OK;
#if CONFIG_UC_PERSON_CLASSIFICATION_ENABLED
    rc = uc_person_classification_stop();
#elif CONFIG_UC_PERSON_DETECTION_ENABLED
    rc = uc_person_detection_stop();
#elif CONFIG_UC_PERSON_SEGMENTATION_ENABLED
    rc = uc_person_segmentation_stop();
#elif CONFIG_UC_PERSON_POSE_DETECTION_ENABLED
    rc = uc_person_pose_detection_stop();
#elif CONFIG_UC_AUDIO_MIC_ENABLED
    rc = uc_audio_mic_stop();
#endif
	return rc;
}
#endif /* CONFIG_UC_AUTO_RUN */
