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
 * @file	processing_elements.c
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the...TBD
 *
 * @details
 */

 //****************************** Include files *********************************

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"
#include "event_groups.h"
#include "fw_bit_defs.h"
#include "queue.h"
#include "memblk.h"
#include "processing_elements.h"
#include "pe_internal.h"
#include "dfm_recorder.h"
#include "logger.h"

#define AUDIO_SAMPLING_RATE_HZ  16000
#define RECORDING_TIME_IN_SECONDS	3
#define NUMBER_OF_SAMPLES_2RECORD  (AUDIO_SAMPLING_RATE_HZ * RECORDING_TIME_IN_SECONDS)

#define TRUE 1
#define FALSE 0

const static int STOPPED_BIT = BIT0;
const static int STARTED_BIT = BIT1;
const static int BUFFER_REACH_LEVEL_BIT = BIT2;
const static int TASK_CREATED_BIT = BIT3;
const static int TASK_DESTROYED_BIT = BIT4;
const static int PAUSED_BIT = BIT5;
const static int RESUMED_BIT = BIT6;
extern volatile int32_t enable_recording;
extern volatile int8_t input_seconds;
void pe_process_task(void* pv);


static int counter = 0;
static int recounter = 0;
static int  processing_element_send_generic_msg(proc_elmnt_handle_t pe, uint16_t cmd)
{
    int retcode = 0;
    proc_elmnt_msg_t msg = { 0 };
    msg.msgID = PE_GENERIC_CNTRL_MSG;
    msg.cntrl_msg.cmd = cmd;
    xQueueSend(pe->pe_task_q, &msg, portMAX_DELAY);
    return retcode;

}

static void flush_in_out_memory_blocks(proc_elmnt_handle_t pe)
{
	for (int k = 0; k < pe->config.num_ins; k++)
	{
		if ((pe->mem_block_ins)[k])
		{
			memblk_pool_release((pe->mem_block_ins)[k]);
			(pe->mem_block_ins)[k] = NULL;
		}
	}
	// drop any output we have partially produced till now
	for (int k = 0; k < pe->config.num_outs; k++)
	{
		if ((pe->mem_block_outs)[k])
		{
			memblk_pool_release((pe->mem_block_outs)[k]);
			(pe->mem_block_outs)[k] = NULL;
		}
	}

}
static void  processing_element_handle_generic_msg (proc_elmnt_handle_t pe, uint16_t cmd)
{

    switch (cmd)
    {
    case PE_GENERIC_CNTRL_START:
        pe->processing_state = PROC_STATE_WAIT_4_IN;
        pe->state = PROC_ELMNT_STATE_RUNNING;
        pe->output_state = PROC_OUT_STATE_INIT;
        xEventGroupSetBits(pe->pe_state_event, STARTED_BIT);
        break;
    case PE_GENERIC_CNTRL_STOP:
        // drop all the inputs we received till now

    	flush_in_out_memory_blocks(pe);

        pe->output_state = PROC_OUT_STATE_DONE;
        pe->processing_state = PROC_STATE_PROC_DONE;
        pe->num_inputs_received = 0;
        pe->num_frames_processed = 0;
        pe->num_input_samples_recorded = 0;
        pe->num_output_samples_recorded = 0;
        pe->state = PROC_ELMNT_STATE_STOPPED;
        xEventGroupSetBits(pe->pe_state_event, STOPPED_BIT);
        break;
    case PE_GENERIC_CNTRL_KILL:
        pe->task_run = FALSE;
        pe->processing_state = PROC_STATE_NONE;
        pe->state = PROC_ELMNT_STATE_NONE;
        xEventGroupSetBits(pe->pe_state_event, TASK_DESTROYED_BIT);
        break;
    case PE_GENERIC_CNTRL_PAUSE:
    case PE_GENERIC_CNTRL_RESUME:
        printf("Error: received not supported command\n");
        break;
    default:
        printf("Error: received unknown command\n");
        break;

    }

}
static void check_recording_limit( proc_elmnt_handle_t pe)
{
	if (input_seconds > 0)
	{
		//1 - 480
		//2 - 960
		//3 - 1440
		// total = 144000
		//48000
        
		if (pe->num_input_samples_recorded >= ( input_seconds *(pe->config.audio_info.sampling_rate_khz * 1000)) )
		{
			LOG_INFO(LOG_MOD_SYSTEM," ****** finish recording %d for %d seconds for loop %d recloop=%d******\n",pe->num_input_samples_recorded,input_seconds,counter,recounter);
			//enable_recording = 0;
			pe->num_input_samples_recorded = 0;
			pe->num_output_samples_recorded = 0;
			pe->num_frames_processed = 0;
			enable_recording =0;
            pe->enable_recording = 0;
			dfm_stop_recorder();
		}
	}
	else
	{
		if(pe->num_input_samples_recorded >= NUMBER_OF_SAMPLES_2RECORD)
		{
			LOG_INFO(LOG_MOD_SYSTEM," ****** finish recording %d for %d seconds ******\n",pe->num_input_samples_recorded,RECORDING_TIME_IN_SECONDS);
			//enable_recording = 0;
			pe->num_input_samples_recorded = 0;
			pe->num_output_samples_recorded = 0;
			pe->num_frames_processed=0;
			enable_recording = 0;
             pe->enable_recording= 0;
			dfm_stop_recorder();
		}
	}
}

static int processing_element_handle_data_msg (proc_elmnt_handle_t pe, proc_elmnt_msg_t* msg)
{
    int retcode = 0;
    int index = 0;
    int out_offset = 0;
    int in_offset = 0;
    int input_reuse_loop_count =0;
    int current_out_loop_index = 0;
    bool is_out_alloc_needed = FALSE;
    bool out_allocate_success = TRUE;
    pe->mem_block_ins[pe->num_inputs_received] = msg->data_msg.mem_block;

    if((msg->data_msg.mem_block->header.producer_id) > 10)
	{
		LOG_ERROR(LOG_MOD_SYSTEM,"processing_element_handle_data_msg(1) peinbeg->header.producer_id = %d ", msg->data_msg.mem_block->header.producer_id);
	}
    pe->num_inputs_received++;

    if (pe->num_inputs_received == pe->config.num_ins) // we got enough inputs now
    {
        if ((pe->config.num_outs) && (pe->output_state == PROC_OUT_STATE_INIT))
            is_out_alloc_needed = TRUE; // need to allocate output
        if (is_out_alloc_needed)
        {
            for (index = 0; index < pe->config.num_outs; index++)
            {
                if (memblk_pool_acquire(&(pe->output_memblk_pool), &((pe->mem_block_outs)[index]), 0))
                {
                    printf(" Error:  ##### Error in allocating output  memory block ##### \n");
                    // Free the  already received inputs
                    for (int k = 0; k < pe->config.num_ins; k++)
                    {
                        if ((pe->mem_block_ins)[k])
                        {
                            memblk_pool_release((pe->mem_block_ins)[k]);
                            (pe->mem_block_ins)[k] = NULL;
                        }

                    }
                    // Free already allocated output blocks
                    for (int k = 0; k < pe->config.num_outs; k++)
                    {
                        if ((pe->mem_block_outs)[k])
                        {
                            memblk_pool_release((pe->mem_block_outs)[k]);
                            (pe->mem_block_outs)[k] = NULL;
                        }
                    }

                    out_allocate_success = FALSE;
                    break;

                }
                else
                {
                    ((pe->mem_block_outs)[index])->header.producer_id = pe->config.own_id;
                    ((pe->mem_block_outs)[index])->header.num_channels = 1;
                    ((pe->mem_block_outs)[index])->header.data_format = DATA_FORMAT_SEGMENTED_CHN_L;//To be fixed
                    memblk_pool_usecount_increment((pe->mem_block_outs)[index], 1);

                }
            }
        }
        if (out_allocate_success)
        {
             // check input and output available versus the processing rates
            input_reuse_loop_count = (((pe->mem_block_ins)[0])->header.num_elements)/ (pe->config.input_blk_samples);
            if ((pe->config.num_outs) && (pe->output_state == PROC_OUT_STATE_INIT))
                pe->output_reuse_loop_count = (((pe->mem_block_outs)[0])->header.num_elements) / (pe->config.output_blk_samples);
            if ((pe->config.num_outs))
            {
                current_out_loop_index = (((((pe->mem_block_outs)[0])->header.num_elements) / (pe->config.output_blk_samples))  - pe->output_reuse_loop_count);
                out_offset = current_out_loop_index * (pe->config.output_blk_samples) * (((pe->mem_block_outs)[0])->header.element_size);
            }
            //call the process function
            for (index = 0; index < input_reuse_loop_count; index++)
            {
                in_offset = index * (pe->config.input_blk_samples) * (((pe->mem_block_ins)[0])->header.element_size);

                if (pe->config.process_fn)
                    (pe->config.process_fn) (pe, pe->mem_block_ins, in_offset, pe ->mem_block_outs, out_offset);
            }
            if ((pe->config.num_outs)) {
                pe->output_reuse_loop_count--;
                if (pe->output_reuse_loop_count == 0)
                {
                    // We got the enough output
                    // increment the processing count
                    pe->num_frames_processed++;
                    pe->output_state = PROC_OUT_STATE_INIT;
                    is_out_alloc_needed = FALSE;

                    //output 1 (up to 4)
                    for (int k = 0; k < pe->config.num_outs; k++)
                    {
                        for (int i = 0; i < pe->output_2_pe_map[k].num_out_pes; i++)
                        {
                            // call the call back
                            if ((((pe->output_2_pe_map)[k]).output_cb_list)[i])
                            {
                                memblk_pool_usecount_increment((pe->mem_block_outs)[k], 1);
                                ((((pe->output_2_pe_map)[k]).output_cb_list)[i]) (((((pe->output_2_pe_map)[k]).out_pe_list)[i].out_pe_handle), (pe->mem_block_outs)[k], NULL);
                            }
                        }
                        // record
                        if (pe->output_2_pe_map[k].recording_on)
                        {
                            if (enable_recording)
                            {
                                //LOG_DEBUG(LOG_MOD_GENERIC, "Audio Recording - pe->config.num_outs: %d\n", pe->config.num_outs);
                                //LOG_DEBUG(LOG_MOD_GENERIC, "Audio Recording - pe->output_2_pe_map[k].num_out_pes: %d\n", pe->output_2_pe_map[k].num_out_pes);
                                if(((pe->mem_block_outs)[k]->header.producer_id) >10)
                                {
                                    LOG_ERROR(LOG_MOD_SYSTEM,"ERROR peout->header.producer_id = %d ", (pe->mem_block_outs)[k]->header.producer_id);
                                }
                                dfm_record_audio_memblk ((pe->mem_block_outs)[k],pe->config.audio_info.sampling_rate_khz,  pe->num_frames_processed);
                                counter++;
                                pe->enable_recording = 1;
                            }
                        }

                        // Free
                        if ((pe->mem_block_outs)[k])
                        {
                        	// TBD: to be freed only when it is the last
                        	//if (pe->output_2_pe_map[k].do_not_free == FALSE)
                        		memblk_pool_release((pe->mem_block_outs)[k]);
                            (pe->mem_block_outs)[k] = NULL;
                        }
                    }
                    if ((enable_recording) && (pe->enable_recording))
                    {
                    	pe->num_output_samples_recorded = pe->num_output_samples_recorded + pe->config.output_blk_samples;
                    	//LOG_DEBUG(LOG_MOD_SYSTEM," OR%d\n",pe->num_output_samples_recorded);
                    }
                }
                else
                {
                    pe->output_state = PROC_OUT_STATE_PARTIAL; // we need to reuse the same output

                }
            }
            if ( enable_recording)
            {
            	  for (int k = 0; k < pe->config.num_ins; k++)
            	  {
            		  if ((pe->mem_block_ins)[k])
            		  {
						if ( pe->input_info[k].recording_on)
						{
							if(((pe->mem_block_ins)[k]->header.producer_id) >10)
														{
															LOG_ERROR(LOG_MOD_SYSTEM,"processing_element_handle_data_msg(2) pein->header.producer_id = %d ", (pe->mem_block_ins)[k]->header.producer_id);
														}
														dfm_record_audio_memblk ((pe->mem_block_ins)[k],pe->config.audio_info.sampling_rate_khz,  pe->num_frames_processed);
														recounter++;
                                                        pe->enable_recording =1;
                                                

						}
            		  }

            	  }
                   if (pe->enable_recording) {
            	     pe->num_input_samples_recorded = pe->num_input_samples_recorded + pe->config.input_blk_samples;
            	              	//LOG_DEBUG(LOG_MOD_SYSTEM," IR%d\n",pe->num_input_samples_recorded);
            	           	check_recording_limit(pe);
                   }

            }

            for (int k = 0; k < pe->config.num_ins; k++)
                        {
            	if ((pe->mem_block_ins)[k])
            	{
            		memblk_pool_release((pe->mem_block_ins)[k]);
            		    (pe->mem_block_ins)[k] = NULL;
            	}

                       }





            pe->num_inputs_received = 0;
            pe->processing_state = PROC_STATE_WAIT_4_IN;


        }

    }
    else
    {
        pe->processing_state = PROC_STATE_PARTIAL_IN_RECVD;

    }
    //LOG_DEBUG(LOG_MOD_SYSTEM," OR%d\n",pe->num_output_samples_recorded); //480
   //LOG_DEBUG(LOG_MOD_SYSTEM," IR%d\n",pe->num_input_samples_recorded);
    //4800
    return retcode;

}


void pe_process_task(void* pv)
{
    proc_elmnt_msg_t msg = { 0 };
    proc_elmnt_handle_t handle = (proc_elmnt_handle_t) pv;
    handle->task_run = TRUE;
    xEventGroupSetBits(handle->pe_state_event, TASK_CREATED_BIT);

    while (handle->task_run)
    {
        if (xQueueReceive(handle->pe_task_q, &msg, portMAX_DELAY) == pdPASS)
        {
            if (msg.msgID == PE_DATA_MSG)
            {
                if (handle->state == PROC_ELMNT_STATE_RUNNING)
                {
                 	if((msg.data_msg.mem_block->header.producer_id) > 10)
					{
						LOG_ERROR(LOG_MOD_SYSTEM,"pe_process_task() msg.data_msg.mem_block->header.producer_id = %d ", msg.data_msg.mem_block->header.producer_id);
					}
                    processing_element_handle_data_msg(handle, &msg);
                }
                else
                {
                    // We are not running so we will drop this memory block
                    memblk_pool_release(msg.data_msg.mem_block);
                }
            }
            else if (msg.msgID == PE_GENERIC_CNTRL_MSG)
            {
                processing_element_handle_generic_msg(handle, msg.cntrl_msg.cmd);

            }
            else if (msg.msgID == PE_CUSTOM_CMD_MSG)
            {
                if (handle->config.control_fn)
                    (handle->config.control_fn)(handle, &msg);
            }
            else
            {
                printf(" Error : received invalid msg\n");

            }

        }
    }
     vTaskDelete(NULL);
}






// Public functions


proc_elmnt_handle_t processing_element_init(proc_elmnt_config_t* config)
{
    proc_elmnt_handle_t handle = NULL;
    //printf("%s:%d entered %s()\n", __FILE__, __LINE__, __FUNCTION__);
    handle = (proc_elmnt_obj_t *)calloc(1, sizeof(struct proc_elmnt_obj)); //TBD: need to check C lib versus Dmem version
    if (handle)
    {
        memcpy((void*)(&(handle->config)), (void*)config, sizeof(proc_elmnt_config_t));
        handle->state = PROC_ELMNT_STATE_INIT;
        handle->enable_recording = 0;
    }
    else
    {
        printf(" Error: in allocating a pe object \n");
    }
    //printf("%s() returned with return code =%x\n", __FUNCTION__, (unsigned int) handle);
    return handle;

}

int  processing_element_deinit(proc_elmnt_handle_t pe)
{
    int retcode = 0;
    if (
        (pe) &&
        ((pe->state == PROC_ELMNT_STATE_NONE) ||
        (pe->state == PROC_ELMNT_STATE_INIT))
        )
    {
        free(pe);
    }
    else
    {
        retcode = -1;

    }
    return retcode;
}

int processing_element_create(proc_elmnt_handle_t pe, void* private_setting)
{
    bool success = FALSE;
    int retcode = 0;
    if ((pe) && (pe->state == PROC_ELMNT_STATE_INIT))
    {
        // If it is a task do RTOS allocatons
        if (pe->config.proc_elmnt_type == PROC_ELMNT_TYPE_TASK)
        {
            success =
                (
                    (pe->pe_task_q = xQueueCreate(CONFIG_PE_Q_SIZE, sizeof(proc_elmnt_msg_t))) &&
                    (pe->pe_lock = xSemaphoreCreateMutex()) &&
                    (pe->pe_state_event = xEventGroupCreate())
                    );
            if (!(success))
            {
                printf(" Error: in allocating RTOS objects for a pe task \n");
                retcode = -1;
                goto pe_create_failed;

            }
            // create the task
            xEventGroupClearBits(pe->pe_state_event, TASK_CREATED_BIT);

                pe->pe_task_handle = xTaskCreateStatic(pe_process_task,        	// Task function
                pe->config.task_name,           	// Task name (for debugging)
                pe->config.stack_depth,    	// Stack depth
                pe,                 	// Task parameter
                pe->config.task_priority,  	// Task priority
                pe->config.puxStackBuffer,      // Stack buffer
                pe->config.pxTaskBuffer     // Task control block (TCB)
            );
            if (!(pe->pe_task_handle))
            {
                printf(" Error: in creating the pe task for pe_id = %d \n",pe->config.own_id);
                retcode = -1;
                goto pe_create_failed;
            }
            pe->state = PROC_ELMNT_STATE_INITIALIZING;
            EventBits_t uxBits = xEventGroupWaitBits(pe->pe_state_event, TASK_CREATED_BIT, false, true, portMAX_DELAY); // wait for the task to run
            if (uxBits & TASK_CREATED_BIT)
            {
                pe->state = PROC_ELMNT_STATE_CREATED;
                // call the actual setup function now
                if(pe->config.create_fn)
                (pe->config.create_fn) (pe, private_setting);

            }
        }
        else
        {
            pe->state = PROC_ELMNT_STATE_CREATED;
            // call the actual setup function now
            if (pe->config.create_fn)
            (pe->config.create_fn) (pe, private_setting);
        }
    }
    else
    {
        retcode = -1;

    }
pe_create_failed:
    if (-1 == retcode)
    {
        if (pe)
        {
            if (pe->pe_lock)
            {
                vSemaphoreDelete(pe->pe_lock);
            }
            if (pe->pe_task_q)
            {
                vQueueDelete(pe->pe_task_q);
            }
            if (pe->pe_state_event)
            {
                vEventGroupDelete(pe->pe_state_event);
            }
        }
    }
    return retcode;
}

int processing_element_destroy(proc_elmnt_handle_t pe)
{
    int retcode = 0;
    if( PROC_ELMNT_STATE_RUNNING == pe->state)
    {
    	processing_element_stop(pe);
    }
    if (pe->config.destroy_fn)
        (pe->config.destroy_fn) (pe, NULL);
    if (pe->config.proc_elmnt_type == PROC_ELMNT_TYPE_TASK)
    {
        xEventGroupClearBits(pe->pe_state_event, TASK_DESTROYED_BIT);
        processing_element_send_generic_msg(pe, PE_GENERIC_CNTRL_KILL);
        EventBits_t uxBits = xEventGroupWaitBits(pe->pe_state_event, TASK_DESTROYED_BIT, false, true, portMAX_DELAY); // wait for the Actual start to happen
        if ((uxBits & TASK_DESTROYED_BIT))
        {
            if (pe->pe_lock)
            {
                vSemaphoreDelete(pe->pe_lock);
            }
            if (pe->pe_task_q)
            {
                vQueueDelete(pe->pe_task_q);
            }
            if (pe->pe_state_event)
            {
                vEventGroupDelete(pe->pe_state_event);
            }

        }

    }
    pe->state = PROC_ELMNT_STATE_NONE;
    return retcode;
}
int processing_element_start(proc_elmnt_handle_t pe, void * context)
{
    int retcode = 0;
    if ((pe) && ((pe->state == PROC_ELMNT_STATE_CREATED) || (pe->state ==PROC_ELMNT_STATE_STOPPED)))
    {
        if (pe->config.proc_elmnt_type == PROC_ELMNT_TYPE_TASK)
        {
            xEventGroupClearBits(pe->pe_state_event, STARTED_BIT);
            if (pe->config.start_fn)
            {
                (pe->config.start_fn) (pe, context);
            }
            processing_element_send_generic_msg(pe, PE_GENERIC_CNTRL_START);
            EventBits_t uxBits = xEventGroupWaitBits(pe->pe_state_event, STARTED_BIT, false, true, portMAX_DELAY); // wait for the Actual start to happen
            if (!(uxBits & STARTED_BIT))
            {
                retcode = -1;

            }

        }
        else
        {
            pe->state = PROC_ELMNT_STATE_RUNNING;
            if (pe->config.start_fn)
            {
                (pe->config.start_fn) (pe, context);
            }
        }

    }
    else
    {
        retcode = -1;
    }
    return retcode;
}



int processing_element_stop(proc_elmnt_handle_t pe)
{
    int retcode = 0;
    if ((pe) && (pe->state == PROC_ELMNT_STATE_RUNNING))
    {
        if (pe->config.proc_elmnt_type == PROC_ELMNT_TYPE_TASK)
        {
            xEventGroupClearBits(pe->pe_state_event, STOPPED_BIT);
            if (pe->config.stop_fn)
            {
                (pe->config.stop_fn) (pe, NULL);
            }
            processing_element_send_generic_msg(pe, PE_GENERIC_CNTRL_STOP);
            EventBits_t uxBits = xEventGroupWaitBits(pe->pe_state_event, STOPPED_BIT, false, true, portMAX_DELAY); // wait for the Actual start to happen
            if (!(uxBits & STOPPED_BIT))
            {
                retcode = -1;

            }

        }
        else
        {
            pe->state = PROC_ELMNT_STATE_STOPPED;
            if (pe->config.stop_fn)
            {
                (pe->config.stop_fn) (pe, NULL);
                // stopped
                //Give away any aquired memory blocks
                flush_in_out_memory_blocks(pe);

            }
        }
    }
    else
    {
        retcode = -1;
    }
    return retcode;
}

int processing_element_cntrl_cmd(proc_elmnt_handle_t pe, uint16_t cmd, uint32_t data)
{
    int retcode = 0; //TBD : deal with errors
    proc_elmnt_msg_t msg = { 0 };
    msg.msgID = PE_CUSTOM_CMD_MSG;
    msg.cntrl_msg.cmd = cmd;
    msg.cntrl_msg.data = data;
    xQueueSend(pe->pe_task_q, &msg, portMAX_DELAY);
    return retcode;
}

int processing_element_set_recording (proc_elmnt_handle_t pe,uint32_t input_mask,uint32_t output_mask )
{
	for (int k = 0; k < pe->config.num_outs; k++)
	{
		pe->output_2_pe_map[k].recording_on = (output_mask) & (1<< k);

	}
	for (int k = 0; k < pe->config.num_ins; k++)
		{
		pe->input_info[k].recording_on = (input_mask) & (1<< k);

		}

}
