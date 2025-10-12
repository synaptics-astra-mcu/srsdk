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
#if CONFIG_MODULE_I2S_ENABLED && CONFIG_UC_AUDIO_MIC_ENABLED

//****************************** Include files *********************************

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#include "service_uc_manager.h"
#include "ddf_plugin.h"
#include "i2s.h"
#include "queue.h"
#include "fw_tasks.h"

#define DEFAULT_TASK_PRIORITY							(tskIDLE_PRIORITY + 1)
#define UC_MANAGER_TASK_PRIORITY						(tskIDLE_PRIORITY + 2)
#define DEFAULT_STACK_DEPTH							    (8 * configMINIMAL_STACK_SIZE)

#define NUM_BYTES_PER_SAMPLE 2 // 16 bit
#define NUM_CHANNELS 2
#define AUDIO_SAMPLING_RATE_HZ 48000

static StackType_t  xStackAutonrun[DEFAULT_STACK_DEPTH];
static StaticTask_t xTaskBufferAutorun;

TaskHandle_t uc_audio_mic_task_handle;
static QueueHandle_t uc_audio_mic_message_queue = NULL;

// This is use case dependent
st_i2s_init i2s_mic_init_cfg ={
		.mode = I2S_MODE_I2S,
		.control = I2S_MASTER,
		.num_of_channels = NUM_CHANNELS,
		.dma_based = 1,
		.bit_depth = NUM_BYTES_PER_SAMPLE * 8,
		.sample_rate = AUDIO_SAMPLING_RATE_HZ,
		.audio_src = 1,
};

// UC flow Task Commands
#define UC_AUDIO_MIC_COMMAND_CREATE 		0
#define UC_AUDIO_MIC_COMMAND_START 		1
#define UC_AUDIO_MIC_COMMAND_STOP 		2
#define UC_AUDIO_MIC_COMMAND_RESUME 		3
#define UC_AUDIO_MIC_COMMAND_KILL 		4

#define UC_AUDIO_MIC_RESPONSE_READY_TIMEOUT 	100
#define UC_AUDIO_MIC_MAX_QUEUE_MESSAGES 	4

#define UC_AUDIO_MIC_TASK_STACK_DEPTH 		(8 * configMINIMAL_STACK_SIZE)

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
	ddf_pe_init();
	i2s_init(&i2s_mic_init_cfg);
}
/**
 * @brief  This function will start the i2s and ddf
 *
 * @return None
 */

void uc_audio_mic_start_command(void)
{
	ddf_pe_start();
	i2s_start(I2S_DIR_TX, NULL);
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
	ddf_pe_stop();
	i2s_stop(I2S_DIR_TX);
}
/**
 * @brief  This function will initialize the i2s and ddf
 *
 * @return None
 */
static void uc_audio_mic_kill_command(void)
{
	i2s_uninit();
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
		uc_audio_mic_message_queue = xQueueCreate(UC_AUDIO_MIC_MAX_QUEUE_MESSAGES, sizeof(uc_message_t));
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
	if (xQueueSend(uc_audio_mic_message_queue, &message, UC_AUDIO_MIC_RESPONSE_READY_TIMEOUT) != pdPASS)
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

	if (xQueueSend(uc_audio_mic_message_queue, &message, UC_AUDIO_MIC_RESPONSE_READY_TIMEOUT) != pdPASS)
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
	if (xQueueSend(uc_audio_mic_message_queue, &message, UC_AUDIO_MIC_RESPONSE_READY_TIMEOUT) != pdPASS)
	{
		LOG_INFO(LOG_MOD_GENERIC, "UC Audio mic - Stop task.\n");
		vTaskSuspend(uc_audio_mic_task_handle);
		return UC_MANAGER_RC_ERROR;

	}
	else
	{
		LOG_INFO(LOG_MOD_GENERIC, "%s: Failed -  Use case task is not running.\n", __func__);
	}
}

/**
 * @brief  Resume all tasks
 *
 * @return SUCCESS/FAILURE
 */
void uc_audio_mic_resume()
{
	uc_message_t message;
	message.command = UC_AUDIO_MIC_COMMAND_RESUME;
	if (xQueueSend(uc_audio_mic_message_queue, &message, UC_AUDIO_MIC_RESPONSE_READY_TIMEOUT) != pdPASS)
	{
		LOG_INFO(LOG_MOD_GENERIC, "UC Audio mic - Resume task.\n");
		vTaskResume(uc_audio_mic_task_handle);
	}
	else
	{
		LOG_INFO(LOG_MOD_GENERIC, "%s: Failed - Use case task is not running.\n", __func__);
	}
}

/**
 * @brief  Kill all tasks and free memory
 *
 * @return SUCCESS/FAILURE
 */
void uc_audio_mic_kill()
{
	uc_message_t message;
	message.command = UC_AUDIO_MIC_COMMAND_KILL;

	if (uc_audio_mic_task_handle)
	{
		LOG_INFO(LOG_MOD_GENERIC, "UC Audio mic - Kill task.\n");

		if (xQueueSend(uc_audio_mic_message_queue, &message, UC_AUDIO_MIC_RESPONSE_READY_TIMEOUT) != pdPASS) // Kill uc_audio_mic_task
		{
			LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() to uc_audio_mic_task failed, reached timeout.\n", __func__);
		}
		vTaskDelay(50);
	}
	else
	{
		LOG_INFO(LOG_MOD_GENERIC, "%s: Failed - Use case task is not running.\n", __func__);
	}
}

/**
 * @brief  Configure the use case
 *
 * @return SUCCESS/FAILURE
 */
void uc_audio_mic_config()
{
	//TODO:
	return;
}

void uc_audio_mic_autorun(){
	LOG_INFO(LOG_MOD_SYSTEM, "Auto-running UC audio mic usecase\n");
    uc_audio_mic_create();
    vTaskDelay(500);
    uc_audio_mic_start();
    vTaskDelete(NULL);
}
void uc_audio_mic_autorun_task(){
    xTaskCreateStatic((void*)uc_audio_mic_autorun,      // Task function
                        "UC audio mic Create",          // Task name (for debugging)
                        DEFAULT_STACK_DEPTH,            // Stack depth (in words)
                        NULL,                           // Task parameter
                        UC_MANAGER_TASK_PRIORITY,       // Task priority
                        xStackAutonrun,                 // Stack buffer
                        &xTaskBufferAutorun             // Task control block (TCB)
                    );
}

#endif
