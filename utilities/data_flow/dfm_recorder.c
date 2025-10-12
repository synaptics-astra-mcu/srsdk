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
 * @file	dfm_recorder.c
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the...TBD
 *
 * @details
 */

#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"
#include "queue.h"
#include "memblk.h"
#include "logger.h"
#include "sample_app_main/include/fw_tasks.h"
#include "dfm_recorder.h"
#include "usb.h"
#include "usb_cdc.h"
//#include "gpio.h"

#define DFM_RECORDER_Q_SIZE 		20
#define DFM_RECORD_USB_CDC_PORT   	1
#define TASK_STATE_ACTIVE		 	1
#define TASK_STATE_INACTIVE			0

#define RECORDER_EXIT_MSG   0
#define RECORDER_DATA_MSG 1
#define RECORDER_START_MSG  2
#define RECORDER_STOP_MSG   3

#define RECORDER_STATE_INIT 0
#define RECORDER_STATE_STARTED 1
#define RECORDER_STATE_STOPPED 2
QueueHandle_t dfm_recorder_q = NULL;
TaskHandle_t  dfm_record_task_handle = NULL;
SemaphoreHandle_t recorder_sem = NULL;
uint8_t recorder_state = RECORDER_STATE_INIT;
StackType_t  xStackDfmRecorder[DFM_RECORDER_STACK_DEPTH];
StaticTask_t xTaskDfmRecorder;
static volatile uint8_t recorder_task_state =TASK_STATE_INACTIVE;
uint8_t sync_word[]={0x5B,0x5A};
usb_cdc* p_cdc_dev = NULL;

volatile int32_t enable_recording = 0;
volatile int8_t input_seconds;

typedef struct dfm_record_msg
{
	uint32_t msgID;
	mem_block_t* mem_block;

}dfm_record_msg_t;
uint32_t total_sent_count = 0;
static int32_t  usb_record (const uint8_t *buffer, size_t size)
{
	size_t sent = 0;
	int32_t retcode = 0;
  if (p_cdc_dev)
  {
	if (usb_cdc_is_online(p_cdc_dev) == true)
	{
		sent = usb_cdc_write_bytes(p_cdc_dev, buffer, size );
	}

	if (sent != size)
	{
		LOG_ERROR(LOG_MOD_SYSTEM," Error : sending data to USB\n");
		enable_recording = 0;
		retcode = -1;
	}
	total_sent_count = total_sent_count + sent;
  }

	return retcode;
}
static int en_recording_loop = 0;
static void transport_record_memblk(mem_block_t* mem_block)
{
	// send sync word
	//if (enable_recording)
	//{
		//en_recording_loop++;
		if(usb_record(sync_word,sizeof(sync_word)))
		{
			LOG_ERROR(LOG_MOD_SYSTEM," Error : recording sync data to USB\n");
			return;
		}
		if (2 != sizeof(sync_word))
				LOG_INFO(LOG_MOD_SYSTEM,"sync Bytes = %d",sizeof(sync_word));
		//LOG_ERROR(LOG_MOD_SYSTEM,"uct = %d\n", mem_block->header.usage_count);
		// send header
		if(usb_record((uint8_t *)(&(mem_block->header)),sizeof(mem_block_header_t)))
		{
			LOG_ERROR(LOG_MOD_SYSTEM," Error : recording memblk header to USB\n");
			return;
		}
		if (16 != sizeof(mem_block_header_t))
		LOG_INFO(LOG_MOD_SYSTEM,"header Bytes = %d",sizeof(mem_block_header_t));
#if 1
		// send data
		if(usb_record((uint8_t *)(mem_block->data), ((mem_block->header.element_size) * (mem_block->header.num_elements))))
		{
			LOG_ERROR(LOG_MOD_SYSTEM," Error : recording memblk data to USB\n");
			return;
		}
		if (960 != ((mem_block->header.element_size) * (mem_block->header.num_elements)))
		LOG_INFO(LOG_MOD_SYSTEM,"data Bytes = %d", ((mem_block->header.element_size) * (mem_block->header.num_elements)));
#endif
	//1111111111111111111111111111111111111111111111111111111111111111111111111111111111}

}

static void dfm_recorder_task(void* pvParameters)
{
	mem_block_t* mem_block_temp = NULL;
	dfm_record_msg_t msg ={0};
	while (recorder_task_state == TASK_STATE_ACTIVE)
	{
		if (xQueueReceive(dfm_recorder_q, &msg, portMAX_DELAY) == pdPASS)
		{
			if (msg.msgID == RECORDER_DATA_MSG)
			{
				//gpio_set_value(3,1);
				mem_block_temp= msg.mem_block;
				if (recorder_state == RECORDER_STATE_STARTED)
				{
					en_recording_loop++;
					if(mem_block_temp->header.producer_id >10)
					{
						LOG_ERROR(LOG_MOD_SYSTEM,"dfm_recorder_task() mem_block_temp->header.producer_id = %d ", mem_block_temp->header.producer_id);
					}
					transport_record_memblk(mem_block_temp);
				}
				// otherwise just drop
				memblk_pool_release(mem_block_temp);
				//gpio_set_value(3,0);
			}
			else if(msg.msgID == RECORDER_EXIT_MSG)
			{
				recorder_task_state =TASK_STATE_INACTIVE ;

			}
			else if (msg.msgID == RECORDER_START_MSG)
			{
				recorder_state = RECORDER_STATE_STARTED;
				xSemaphoreGive( recorder_sem );

			}
			else if (msg.msgID == RECORDER_STOP_MSG)
			{
				recorder_state = RECORDER_STATE_STOPPED;
				enable_recording = 0;

				LOG_INFO(LOG_MOD_SYSTEM,"Total Bytes = %d ,en_recording_loop=%d ", total_sent_count,en_recording_loop);
				xSemaphoreGive( recorder_sem );

			}
			else
			{
				LOG_ERROR(LOG_MOD_SYSTEM," Error : received invalid msg\n");
			}
		}
	}

	xSemaphoreGive( recorder_sem );
	vTaskDelete(NULL);


}

int dfm_enable_record_with_duration(uint8_t seconds)
{
	if (seconds > 0)
	{
		input_seconds = seconds;
		LOG_INFO(LOG_MOD_SYSTEM,"Start audio recording for %d seconds... \n",input_seconds);
	}
	if (recorder_state != RECORDER_STATE_STARTED )
	{
		dfm_start_recroder();

	}

	enable_recording = 1;

	return 0;
}

void dfm_start_recroder(void)
{
	dfm_record_msg_t msg ={0};
	msg.msgID = RECORDER_START_MSG;
	xQueueSend(dfm_recorder_q, &msg, portMAX_DELAY);
	xSemaphoreTake(recorder_sem, portMAX_DELAY);

}


void dfm_stop_recorder(void)
{
	dfm_record_msg_t msg ={0};
	msg.msgID = RECORDER_STOP_MSG;
	xQueueSend(dfm_recorder_q, &msg, portMAX_DELAY);
	xSemaphoreTake(recorder_sem, portMAX_DELAY);

}

void dfm_record_audio_memblk (mem_block_t* mem_block,uint8_t sampling_rate_khz, uint32_t frame_count)
{
	dfm_record_msg_t msg ={0};
	mem_block->header.audio_aux_data.frame_count = frame_count;
	mem_block->header.audio_aux_data.sampling_rate_khz = sampling_rate_khz;
	if (mem_block->header.producer_id >10)
	{
		LOG_ERROR(LOG_MOD_SYSTEM,"dfm_record_audio_memblk(1) mem_block_temp->header.producer_id = %d ", mem_block->header.producer_id);

	}
	memblk_pool_usecount_increment ( mem_block,1);
	if (mem_block->header.producer_id >10)
	{
		LOG_ERROR(LOG_MOD_SYSTEM,"dfm_record_audio_memblk(2) mem_block_temp->header.producer_id = %d ", mem_block->header.producer_id);
	}
	msg.mem_block = mem_block;
	msg.msgID = RECORDER_DATA_MSG;
	if(dfm_recorder_q){
		xQueueSend(dfm_recorder_q, &(msg), portMAX_DELAY);
	}


}

 void  dfm_flush_recording(void)
{
	 UBaseType_t num_pending_msg = 0;
	 dfm_record_msg_t msg ={0};
	 //When this is called we assume all the PES are stopped

	// As PEs might be stopped
	 num_pending_msg= uxQueueMessagesWaiting( dfm_recorder_q );
	 for (int index = 0; index < num_pending_msg ; index++)
	 {
		 xQueueReceive(dfm_recorder_q, &msg, portMAX_DELAY);
		 if (msg.msgID == RECORDER_DATA_MSG)
		{

			memblk_pool_release(msg.mem_block);
		}
	 }

	return;

}

void dfm_record_deinit(void)
{

	dfm_record_msg_t msg ={0};
	msg.msgID = RECORDER_EXIT_MSG;
	xQueueSend(dfm_recorder_q, &(msg), portMAX_DELAY);
	//wait for the task to come out of the loop. it will die eventually
	xSemaphoreTake(recorder_sem, portMAX_DELAY);
	recorder_state = RECORDER_STATE_INIT;
	// flush all recordings which are pending
	dfm_flush_recording();

	vSemaphoreDelete(recorder_sem);
	vQueueDelete(dfm_recorder_q);
	 dfm_recorder_q = NULL;
	  dfm_record_task_handle = NULL;
	 recorder_sem = NULL;

}
void dfm_recorder_init(void)
{

	dfm_recorder_q =xQueueCreate(DFM_RECORDER_Q_SIZE, sizeof(dfm_record_msg_t));
	recorder_sem = xSemaphoreCreateBinary();

	recorder_task_state =TASK_STATE_ACTIVE;
	dfm_record_task_handle = xTaskCreateStatic(	dfm_recorder_task,		// Task function
														"DFM Recorder",		// Task name (for debugging)
														DFM_RECORDER_STACK_DEPTH,   	// Stack depth (in words)
														NULL,                 			// Task parameter
														DFM_RECORDER_TASK_PRIORITY,		// Task priority
														xStackDfmRecorder,			// Stack buffer
														&xTaskDfmRecorder	// Task control block (TCB)
														);

	//gpio_setup(3, 1, 1);
	p_cdc_dev = usb_cdc_get_device(DFM_RECORD_USB_CDC_PORT);	// USB device
	if (!p_cdc_dev)
	{
		LOG_ERROR(LOG_MOD_SYSTEM," Error : in getting USB device handle\n");
		return;
	}
}
#endif // CONFIG_MODULE_DATA_FLOW_ENABLED
