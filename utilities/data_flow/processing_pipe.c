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
 * @file	processing_pipe.c
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the...TBD
 *
 * @details
 */

#if CONFIG_MODULE_I2S_ENABLED && CONFIG_UC_AUDIO_ENABLED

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
#include "processing_pipe.h"
#include "pe_internal.h"
#include "dfm_recorder.h"
#if CONFIG_MODULE_LOGGER_ENABLED
#include "logger.h"
#endif //CONFIG_MODULE_LOGGER_ENABLED

#define TRUE 1
#define FALSE 0

#define MAX_PES_IN_A_PIPE 5
typedef enum
{
    PROC_PIPE_STATE_NONE,
    PROC_PIPE_STATE_INIT,
    PROC_PIPE_STATE_INITIALIZING,
    PROC_PIPE_STATE_CREATED,
    PROC_PIPE_STATE_RUNNING,
    PROC_PIPE_STATE_PAUSED,
    PROC_PIPE_STATE_STOPPED,
    PROC_PIPE_STATE_FINISHED,
    PROC_PIPE_STATE_ERROR
} proc_pipe_state_t;
typedef struct pe_info
{
    proc_elmnt_handle_t pe;
    void* private_data;

}pe_info_t;
typedef struct proc_pipe_obj
{
    proc_pipe_state_t  pipe_state;
    pe_info_t pe_list[MAX_PES_IN_A_PIPE];
    uint8_t current_insert_index;

}proc_pipe_obj_t;

typedef struct mempool_init {
    mem_block_pool_t* pool_handle;
    void* pmem;
    int mem_size;
    int item_count;
    int item_size_bytes;
}mempool_init_t;


#define NUM_AUDIO_BLOCKS (22)
#define AUDIO_BLOCK_SIZE_SAMPLES (480)
#define NUM_BYTES_PER_SAMPLE 2 // 16 bit
#define NUM_CHANNELS	2
#define AUDIO_SAMPLING_RATE_HZ  16000
#if !defined(_MSC_VER)
// use the same I2S recording buffer
#define I2S_RECORDING_SIZE              400000
extern uint32_t i2s_recording_buff[I2S_RECORDING_SIZE];
#else
#define TOTAL_BUFFER_SIZE 400000
int16_t i2s_recording_buff[TOTAL_BUFFER_SIZE];
#endif
mem_block_pool_t pipe_test_pool;
extern volatile int32_t enable_recording;
mempool_init_t mempool_pipe_test_table[] =
{
    {&pipe_test_pool,(void*)i2s_recording_buff,NUM_AUDIO_BLOCKS * (AUDIO_BLOCK_SIZE_SAMPLES * NUM_BYTES_PER_SAMPLE + sizeof(mem_block_header_t)),AUDIO_BLOCK_SIZE_SAMPLES,NUM_BYTES_PER_SAMPLE },
};

static void init_memory_blocks(void)
{

    int k;
    for (k = 0; k < sizeof(mempool_pipe_test_table) / sizeof(struct mempool_init); k++)
    {
        memblk_pool_init(mempool_pipe_test_table[k].pool_handle,
            mempool_pipe_test_table[k].pmem,
            mempool_pipe_test_table[k].mem_size,
            mempool_pipe_test_table[k].item_count,
            mempool_pipe_test_table[k].item_size_bytes
        );
    }
}


proc_pipe_handle_t processing_pipe_init()
{
    proc_pipe_handle_t handle = NULL;
    //printf("%s:%d entered %s()\n", __FILE__, __LINE__, __FUNCTION__);
    handle = (proc_pipe_obj_t*)calloc(1, sizeof(struct proc_pipe_obj)); //TBD: need to check C lib versus Dmem version
    if (handle)
    {

        handle->pipe_state = PROC_PIPE_STATE_INIT;
    }
    else
    {
    	LOG_ERROR(LOG_MOD_SYSTEM," Error: in allocating a pipe object \n");
    }
    //printf("%s() returned with return code =%x\n", __FUNCTION__, (unsigned int)handle);
    return handle;
}


int processing_pipe_deinit(proc_pipe_handle_t pipe)
{
    int retcode = 0;

    uint8_t index = 0;

    for (index = 0; index < pipe->current_insert_index; index++)
    {

        processing_element_destroy(pipe->pe_list[index].pe);
        processing_element_deinit(pipe->pe_list[index].pe);
    }
    dfm_record_deinit();

    for (int k = 0; k < sizeof(mempool_pipe_test_table) / sizeof(struct mempool_init); k++)
       {
    	// Free all memory block memory
    		memblk_pool_reset(mempool_pipe_test_table[k].pool_handle);
       }
    memblk_reset_pool_array();

    free(pipe);

    return retcode;
}

int insert_pe_in_pipe(proc_pipe_handle_t pipe, proc_elmnt_handle_t pe, void * cfg)
{
    bool found_match = FALSE;
    int retcode = 0;
    for (int index = 0; index < MAX_PES_IN_A_PIPE; index++)
    {
        if (pipe->pe_list[index].pe == pe)
        {
            found_match = TRUE;
            break;
        }

    }
    if (!found_match)
    {
        pipe->pe_list[pipe->current_insert_index].pe = pe;
        pipe->pe_list[pipe->current_insert_index].private_data = cfg;
        pipe->current_insert_index++;

    }
    return retcode;
}

int processing_pipe_link(proc_pipe_handle_t pipe, proc_elmnt_handle_t source, void* src_cfg, int num_connections, proc_elmnt_handle_t dest, src_dest_map_t* map)
{

	 int retcode = 0;
    pipe->pipe_state = PROC_PIPE_STATE_INITIALIZING;
    uint8_t src_out_signal;
    uint8_t dest_in_signal;
    insert_pe_in_pipe(pipe, source,src_cfg);
    insert_pe_in_pipe(pipe, dest, NULL);
    // Now based on src_dest map arrange the outputs of source pe and their callbacks
    // arrange the inputs of dest pe
    // calculate the memory needs also
    for (int index = 0; index < num_connections; index ++ )
    {
        src_out_signal = map[index].src_out_signal;
        dest_in_signal = map[index].dest_in_signal;

        source->output_2_pe_map[src_out_signal].output_cb_list[source->output_2_pe_map[src_out_signal].num_out_pes] = dest->config.input_cb;
        source->output_2_pe_map[src_out_signal].out_pe_list[source->output_2_pe_map[src_out_signal].num_out_pes].out_id = dest->config.own_id;
        source->output_2_pe_map[src_out_signal].out_pe_list[source->output_2_pe_map[src_out_signal].num_out_pes].out_pe_handle = dest;
        source->output_2_pe_map[src_out_signal].num_out_pes++;
        source->output_2_pe_map[src_out_signal].threshold = dest->config.input_blk_samples;
        source->output_2_pe_map[src_out_signal].do_not_free = TRUE;
        //  TBD: set recording
        //  TBD: find mem block optimum size
        dest->input_info[dest_in_signal].in_id= source->config.own_id;

    }
    return retcode ;

}

int processing_pipe_setup(proc_pipe_handle_t pipe)
{
    int retcode = 0;
	int8_t index = 0;
    // init the memory pool
    init_memory_blocks(); // TBD
    // set the ouput memory pool for all PEs
    pipe->pe_list[0].pe->output_memblk_pool = pipe_test_pool; // TBD
    pipe->pe_list[1].pe->output_memblk_pool = pipe_test_pool;
    // set up the recording

    // Recording init
    dfm_recorder_init();
    index = pipe->current_insert_index -1;
    // call create of all the pes
    while( index >= 0)
        {
            processing_element_create(pipe->pe_list[index].pe, pipe->pe_list[index].private_data);
            index--;
        }


        pipe->pipe_state = PROC_PIPE_STATE_CREATED;

        return retcode;

}

int processing_pipe_start(proc_pipe_handle_t pipe)
{
	int retcode = 0;
	int8_t index = 0;
if ((pipe->pipe_state  == PROC_PIPE_STATE_CREATED) || ((pipe->pipe_state  == PROC_PIPE_STATE_STOPPED)))
{
	dfm_start_recroder();
	enable_recording =0; // default recording ON
    index = pipe->current_insert_index -1;
    while (index >= 0)
    {

        processing_element_start(pipe->pe_list[index].pe, NULL);
        index--;
    }

    pipe->pipe_state = PROC_PIPE_STATE_RUNNING;
}
else
{
	retcode = -1;

}
    return retcode;

}

int processing_pipe_stop(proc_pipe_handle_t pipe)
{
    uint8_t index = 0;
    int retcode = 0;
   if ( pipe->pipe_state  == PROC_PIPE_STATE_RUNNING)
   {
		if (enable_recording)
		{
			enable_recording = 0;
		}
		for  (index= 0; index< pipe->current_insert_index; index++)
		{

			processing_element_stop(pipe->pe_list[index].pe);
		}
		dfm_stop_recorder();
		pipe->pipe_state = PROC_PIPE_STATE_STOPPED;
   }
   else
   {
	   retcode =-1;
   }
    return retcode;

}

#endif // CONFIG_MODULE_I2S_ENABLED && CONFIG_UC_AUDIO_ENABLED

