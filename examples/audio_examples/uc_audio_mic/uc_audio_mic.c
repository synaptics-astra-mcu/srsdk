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
  * @file uc_audio_mic.c
  *
  * @brief This file contains all the use case audio mic tasks(DDF->I2S and DDF->LP_SENSE) 
  *
  */
#if CONFIG_MODULE_I2S_ENABLED && CONFIG_APP_UC_AUDIO_MIC_ENABLED

//****************************** Include files *********************************

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "service_uc_manager.h"
#include "service_uc_manager_interface.h"
#include "ddf_plugin.h"
#include "i2s.h"
#include "queue.h"

#define DEFAULT_TASK_PRIORITY							(tskIDLE_PRIORITY + 1)
#define UC_AUDIO_MIC_TASK_STACK_DEPTH 		(8 * configMINIMAL_STACK_SIZE)

TaskHandle_t uc_audio_mic_task_handle;
static QueueHandle_t uc_audio_mic_message_queue = NULL;

// This is use case dependent
#define UC_AUDIO_MIC_BLOCK_FRAMES 256U

static i2s_word_size_en uc_audio_mic_word_size_from_bytes(uint32_t bytes_per_sample)
{
	switch (bytes_per_sample)
	{
	case 1U:
		return I2S_WORD_SIZE_8BIT;
	case 2U:
		return I2S_WORD_SIZE_16BIT;
	case 3U:
		return I2S_WORD_SIZE_24BIT;
	case 4U:
		return I2S_WORD_SIZE_32BIT;
	default:
		LOG_ERROR(LOG_MOD_GENERIC, "Invalid bytes/sample: %lu, defaulting to 16-bit\n",
				  (unsigned long)bytes_per_sample);
		return I2S_WORD_SIZE_16BIT;
	}
}

static size_t uc_audio_mic_block_size_bytes(uint8_t channels)
{
	/* Use 32-bit container size for safety across padded/non-padded backends. */
	return (size_t)(channels * 4U * UC_AUDIO_MIC_BLOCK_FRAMES);
}

// UC flow Task Commands
#define UC_AUDIO_MIC_COMMAND_CREATE 		0
#define UC_AUDIO_MIC_COMMAND_START 		1
#define UC_AUDIO_MIC_COMMAND_STOP 		2
#define UC_AUDIO_MIC_COMMAND_RESUME 		3
#define UC_AUDIO_MIC_COMMAND_KILL 		4

void uc_audio_mic_create_command(void);
void uc_audio_mic_start_command(void);
static void uc_audio_mic_stop_command(void);
static void uc_audio_mic_resume_command(void);
static void uc_audio_mic_kill_command(void);

//**************************** Function definitions ****************************

/**
 * @brief  This task will handle all operations for the uc audio mic
 *
 * @return None
 */
static void uc_audio_mic_task()
{
	uc_message_t message;
	while (uc_audio_mic_task_handle)
	{
		if (xQueueReceive(uc_audio_mic_message_queue, &message, portMAX_DELAY) == pdPASS) // Wait for a new frame
		{
			LOG_DEBUG(LOG_MOD_GENERIC, "uc_audio_mic_task : Received command: %d.\n", message.command);
			switch (message.command)
			{
			case UC_AUDIO_MIC_COMMAND_CREATE:
				uc_audio_mic_create_command();
				break;
			case UC_AUDIO_MIC_COMMAND_START:
				uc_audio_mic_start_command();
				break;
			case UC_AUDIO_MIC_COMMAND_STOP:
				uc_audio_mic_stop_command();
				break;
			case UC_AUDIO_MIC_COMMAND_RESUME:
				uc_audio_mic_resume_command();
				break;
			case UC_AUDIO_MIC_COMMAND_KILL:
				uc_audio_mic_kill_command();
				LOG_INFO(LOG_MOD_GENERIC, "Kill uc_audio_mic_task\n");
				/* DELETE ALL DYNAMIC MEMORY ALLOCATIONS */
				uc_audio_mic_task_handle = NULL;
				vTaskDelete(0);
				return;
			default:
				break;
			}

			LOG_DEBUG(LOG_MOD_GENERIC, "uc_audio_mic_task : Ending command: %d.\n", message.command);
		}
	}
}
/**
 * @brief  This function will initialize the i2s and ddf
 *
 * @return None
 */
void uc_audio_mic_create_command(void)
{
	i2s_status_en status;
	i2s_config_t i2s_mic_cfg;
	i2s_instance_en instance = I2S;

	ddf_pe_init();

	status = i2s_init(instance);
	if (status != I2S_OK) {
		LOG_ERROR(LOG_MOD_GENERIC, "i2s_init failed: %d\n", status);
		return;
	}

	memset(&i2s_mic_cfg, 0, sizeof(i2s_mic_cfg));
	i2s_mic_cfg.data_format = I2S_FMT_STANDARD_I2S;
	i2s_mic_cfg.clock_mode = I2S_MODE_MASTER;
	i2s_mic_cfg.word_size = uc_audio_mic_word_size_from_bytes(CONFIG_APP_NUM_BYTES_PER_SAMPLE);
	i2s_mic_cfg.channels = (uint8_t)CONFIG_APP_NUM_CHANNELS;
	i2s_mic_cfg.sample_rate = (uint32_t)CONFIG_APP_AUDIO_SAMPLING_RATE_HZ;
	i2s_mic_cfg.clock_config.bit_clk_inv = false;
	i2s_mic_cfg.clock_config.frame_clk_inv = false;
	i2s_mic_cfg.clock_config.bit_clk_gated = false;
	i2s_mic_cfg.mclk_present = false;
	i2s_mic_cfg.mclk_required = false;
	i2s_mic_cfg.mclk_ratio = 0U;
	i2s_mic_cfg.block_size = uc_audio_mic_block_size_bytes(i2s_mic_cfg.channels);
	i2s_mic_cfg.num_blocks = 0U; /* App-managed buffers (none queued here). */
	i2s_mic_cfg.enable_dma = true;

	status = i2s_configure(instance, I2S_DIR_TX, &i2s_mic_cfg);
	if (status != I2S_OK) {
		LOG_ERROR(LOG_MOD_GENERIC, "i2s_configure(TX) failed: %d\n", status);
		return;
	}
}
/**
 * @brief  This function will start the i2s and ddf
 *
 * @return None
 */

void uc_audio_mic_start_command(void)
{
	i2s_status_en status;
	i2s_instance_en instance = I2S;

	ddf_pe_start();

	status = i2s_trigger(instance, I2S_DIR_TX, I2S_TRIGGER_START);
	if (status != I2S_OK) {
		LOG_ERROR(LOG_MOD_GENERIC, "i2s_trigger(TX) start failed: %d\n", status);
	}
}
/**
 * @brief  This function will resume the i2s and ddf
 *
 * @return None
 */

void uc_audio_mic_resume_command(void){
	//TODO:Implementation pending
	return ;
}
/**
 * @brief  This function will stop the i2s and ddf
 *
 * @return None
 */

static void uc_audio_mic_stop_command(void)
{
	i2s_status_en status;
	i2s_instance_en instance = I2S;

	ddf_pe_stop();
	status = i2s_trigger(instance, I2S_DIR_TX, I2S_TRIGGER_STOP);
	if (status != I2S_OK) {
		LOG_ERROR(LOG_MOD_GENERIC, "i2s_trigger(TX) stop failed: %d\n", status);
	}
}
/**
 * @brief  This function will initialize the i2s and ddf
 *
 * @return None
 */
static void uc_audio_mic_kill_command(void)
{
	i2s_instance_en instance = I2S;
	(void)i2s_deinit(instance);
}

/**
 * @brief  Create use case audio mic configuring i2s->ddf		  
 */
int32_t uc_audio_mic_create()
{
	BaseType_t task_status;
	uc_message_t message;

	LOG_INFO(LOG_MOD_GENERIC, "uc_audio_mic_demo_create: pipe I2S -> DDF->\n");

	// Create message queue to communicate with the uc_audio_mic task
	if (uc_audio_mic_message_queue == NULL)
	{
		uc_audio_mic_message_queue = xQueueCreate(CONFIG_APP_UC_AUDIO_MIC_MAX_QUEUE_MESSAGES, sizeof(uc_message_t));
	}
	else
	{
		xQueueReset(uc_audio_mic_message_queue);
	}

	// Create the uc_audio_mic_task
	task_status = xTaskCreate(uc_audio_mic_task,			 // Task function
							  "UC_AUDIO_TASK",				 // Task name (for debugging)
							  UC_AUDIO_MIC_TASK_STACK_DEPTH, // Stack depth (in words)
							  NULL,							 // Task parameter
							  tskIDLE_PRIORITY + 1,			 // Task priority
							  &uc_audio_mic_task_handle);	 // Task handle
	if (task_status != pdPASS)
	{
		LOG_ERROR(LOG_MOD_SYSTEM, "Error creating uc audio mic task\n");
		return UC_MANAGER_RC_ERROR;
	}

	// Send create message to uc_audio_mic_task using the queue
	message.command = UC_AUDIO_MIC_COMMAND_CREATE;
	if (xQueueSend(uc_audio_mic_message_queue, &message, CONFIG_APP_UC_AUDIO_MIC_RESPONSE_READY_TIMEOUT) != pdPASS)
	{
		LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() failed, reached timeout.\n", __func__);
		return UC_MANAGER_RC_ERROR;
	}

	return UC_MANAGER_RC_OK;
}

/**
 * @brief  Start running data flow
 *
 * @return SUCCESS/FAILURE
 */

int32_t uc_audio_mic_start()
{
	uc_message_t message;
	message.command = UC_AUDIO_MIC_COMMAND_START;

	if (xQueueSend(uc_audio_mic_message_queue, &message, CONFIG_APP_UC_AUDIO_MIC_RESPONSE_READY_TIMEOUT) != pdPASS)
	{
		LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() failed, reached timeout.\n", __func__);
		return UC_MANAGER_RC_ERROR;
	}

	// TODO: Check if using xTaskNotify might optimize speed

	return UC_MANAGER_RC_OK;
}

/**
 * @brief  Stop all running tasks (they could be resumed)
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_audio_mic_stop()
{
	uc_message_t message;
	message.command = UC_AUDIO_MIC_COMMAND_STOP;
	if (xQueueSend(uc_audio_mic_message_queue, &message, CONFIG_APP_UC_AUDIO_MIC_RESPONSE_READY_TIMEOUT) != pdPASS)
	{
		LOG_INFO(LOG_MOD_GENERIC, "UC Audio mic - Stop task.\n");
		vTaskSuspend(uc_audio_mic_task_handle);
		return UC_MANAGER_RC_ERROR;

	}
	else
	{
		LOG_INFO(LOG_MOD_GENERIC, "%s: Failed -  Use case task is not running.\n", __func__);
		return UC_MANAGER_RC_ERROR;
	}
}

/**
 * @brief  Resume all tasks
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_audio_mic_resume()
{
	uc_message_t message;
	message.command = UC_AUDIO_MIC_COMMAND_RESUME;
	if (xQueueSend(uc_audio_mic_message_queue, &message, CONFIG_APP_UC_AUDIO_MIC_RESPONSE_READY_TIMEOUT) != pdPASS)
	{
		LOG_INFO(LOG_MOD_GENERIC, "UC Audio mic - Resume task.\n");
		vTaskResume(uc_audio_mic_task_handle);
		return 0;
	}
	else
	{
		LOG_INFO(LOG_MOD_GENERIC, "%s: Failed - Use case task is not running.\n", __func__);
		return -1;
	}
}

/**
 * @brief  Kill all tasks and free memory
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_audio_mic_kill()
{
	uc_message_t message;
	message.command = UC_AUDIO_MIC_COMMAND_KILL;

	if (uc_audio_mic_task_handle)
	{
		LOG_INFO(LOG_MOD_GENERIC, "UC Audio mic - Kill task.\n");

		if (xQueueSend(uc_audio_mic_message_queue, &message, CONFIG_APP_UC_AUDIO_MIC_RESPONSE_READY_TIMEOUT) != pdPASS) // Kill uc_audio_mic_task
		{
			LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to uc_audio_mic_task failed, reached timeout.\n", __func__);
		}
		vTaskDelay(50);
		return 0;
	}
	else
	{
		LOG_INFO(LOG_MOD_GENERIC, "%s: Failed - Use case task is not running.\n", __func__);
		return -1;
	}
}

/**
 * @brief  Configure the use case
 *
 * @return SUCCESS/FAILURE
 */
int32_t uc_audio_mic_config(uc_message_t message)
{
	//TODO:
	return 0;
}

void uc_audio_mic_autorun(){
	LOG_INFO(LOG_MOD_SYSTEM, "Auto-running UC audio mic usecase\n");
    uc_audio_mic_create();
    vTaskDelay(500);
    uc_audio_mic_start();
    vTaskDelete(NULL);
}

/**
 * @brief Prints name of the loaded application
 */
void uc_audio_mic_loaded_application(void)
{
	LOG_INFO(LOG_MOD_GENERIC, "UC Audio\n");
}

/**
 * @brief Register audio mic use case with the manager
 */
void uc_audio_mic_register(void)
{
    uc_operations_t ops = {
        .create = uc_audio_mic_create,
        .start = uc_audio_mic_start,
        .stop = uc_audio_mic_stop,
        .resume = uc_audio_mic_resume,
        .kill = uc_audio_mic_kill,
        .config = uc_audio_mic_config,
        .switch_gear = NULL,
        .send_jpeg = NULL,
        .config_programmer = NULL,
        .get_loaded_application = uc_audio_mic_loaded_application
    };

    uc_manager_register_usecase(USECASE_AUDIO_MIC, &ops);
}

#endif
