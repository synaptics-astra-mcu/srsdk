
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


 // This file has all the interfaces to represent a memory block

#ifndef _PROC_ELMNT_H
#define _PROC_ELMNT_H

#ifdef __cplusplus
extern "C" {
#endif
#include "memblk.h"
#include "FreeRTOS.h"

#define PROC_ELMNT_TYPE_TASK 0
#define PROC_ELMNT_TYPE_ISR  1



typedef enum proc_elmnt_id
{
    AUDIO_ISR_PID = 0x00,
	AUDIO_NR_ASRP_PID,
    AUDIO_FILTER_DECIMATOR_PID,
    AUDIO_AEC_ASRP_PID,
    AUDIO_CIRC_BUF_PID,
    AUDIO_VR_SENSORY,
	AUDIO_TASK_GENERIC
}proc_elmnt_id_t;




typedef enum {
    PROC_ELMNT_STATE_NONE,
    PROC_ELMNT_STATE_INIT,
    PROC_ELMNT_STATE_INITIALIZING ,
    PROC_ELMNT_STATE_CREATED,
    PROC_ELMNT_STATE_RUNNING,
    PROC_ELMNT_STATE_PAUSED,
    PROC_ELMNT_STATE_STOPPED,
    PROC_ELMNT_STATE_FINISHED,
    PROC_ELMNT_STATE_ERROR
} proc_elmnt_state_t;

typedef struct proc_elmnt_data_msg
{
    uint16_t     input_num;
    mem_block_t* mem_block;

}proc_elmnt_data_msg_t;
typedef struct proc_elmnt_cntrl_msg
{
    uint16_t    cmd;
    uint32_t    data;
}proc_elmnt_cntrl_msg;
typedef struct proc_elmnt_msg
{
    uint16_t msgID;
    union
    {
        proc_elmnt_data_msg_t data_msg;
        proc_elmnt_cntrl_msg  cntrl_msg;

    };
}proc_elmnt_msg_t;

typedef struct proc_elmnt_obj * proc_elmnt_handle_t; //TBD: revisit ( static index v/s dynamic)

typedef int (*pf_stream)  (proc_elmnt_handle_t self, mem_block_t* mem_block, void* context); // To read and write one input or output data
typedef int (*pf_generic) (proc_elmnt_handle_t self, void* context);
typedef int (*pf_control) (proc_elmnt_handle_t self, proc_elmnt_msg_t* msg);
typedef int (*pf_process) (proc_elmnt_handle_t self, mem_block_t** in_data,int32_t in_offset, mem_block_t** out_data, int32_t out_offset);
typedef int (*pf_event)   (proc_elmnt_handle_t self, int event_type, void* event_data, uint32_t data_length);

typedef struct audio_pe_info
{
    uint8_t	sampling_rate_khz;
    uint8_t num_channels; // 1 mono 2 stereo
    uint8_t data_fromat; // interlevaed,segmented
    uint8_t  one_sample_size; // In bytes. Ex 16 bit samples = 2

}audio_pe_info_t;

typedef struct proc_elmnt_config
{
    proc_elmnt_id_t own_id;
    uint8_t         num_ins;
    uint8_t	        num_outs;
    uint8_t         proc_elmnt_type;
    uint8_t         in_place_procesing;
    pf_generic      create_fn;
    pf_generic      start_fn;
    pf_generic      stop_fn;
    pf_generic      destroy_fn;
    pf_control      control_fn;
    pf_process      process_fn;
    pf_stream       input_cb;
    pf_event        event_fn;
    uint32_t        input_blk_samples; // In samples. Like 480 for ASRP, 240 for VR engine etc.
    uint32_t        output_blk_samples; // Out samples Like 480 for ASRP, 240 for VR engine etc.
    const char*     task_name;
    uint32_t        task_priority;
    uint32_t        stack_depth;
    StackType_t*    puxStackBuffer;
    StaticTask_t*   pxTaskBuffer;
    uint32_t        user_data;
    union
    {
        audio_pe_info_t audio_info;

    };
}proc_elmnt_config_t;


proc_elmnt_handle_t processing_element_init(proc_elmnt_config_t* config);
int processing_element_deinit(proc_elmnt_handle_t pe);
int processing_element_create(proc_elmnt_handle_t pe, void* private_setting);
int processing_element_destroy(proc_elmnt_handle_t pe);
int processing_element_start(proc_elmnt_handle_t pe, void * context);
int processing_element_stop(proc_elmnt_handle_t pe);
int processing_element_cntrl_cmd(proc_elmnt_handle_t pe, uint16_t cmd, uint32_t data);
proc_elmnt_handle_t processing_element_get_handle(proc_elmnt_id_t pe_id);
proc_elmnt_state_t processing_element_get_state(proc_elmnt_id_t pe_id);
int processing_element_set_recording (proc_elmnt_handle_t pe,uint32_t input_mask,uint32_t output_mask );

#ifdef __cplusplus
}
#endif

#endif
