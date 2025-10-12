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

#define CONFIG_MAX_IN_SIGNALS            3 // Number of Input signals
#define CONFIG_MAX_OUT_SIGNALS           3 // Number of output signals
#define CONFIG_MAX_OUT_PE_2_FEED         3 // Number of processing element that one output signal can feed

#define CONFIG_PE_Q_SIZE                10

#define PE_DATA_MSG                     1
#define PE_GENERIC_CNTRL_MSG            2
#define PE_CUSTOM_CMD_MSG               3


#define PE_GENERIC_CNTRL_START          1
#define PE_GENERIC_CNTRL_STOP           2
#define PE_GENERIC_CNTRL_PAUSE          3
#define PE_GENERIC_CNTRL_RESUME         4
#define PE_GENERIC_CNTRL_KILL           5


#define PROC_STATE_NONE                 0
#define PROC_STATE_WAIT_4_IN            1
#define PROC_STATE_PARTIAL_IN_RECVD     2
#define PROC_STATE_PROC_START           3
#define PROC_STATE_PROC_DONE            4


#define PROC_OUT_STATE_INIT            0
#define PROC_OUT_STATE_PARTIAL         1
#define PROC_OUT_STATE_DONE            2

typedef struct out_pe_info
{
	proc_elmnt_id_t   out_id;
	proc_elmnt_handle_t out_pe_handle;
}out_pe_info_t;
typedef struct input_info
{
	proc_elmnt_id_t in_id;
	uint8_t           recording_on;

}input_info_t;
typedef struct proc_elmnt_out_processor
{
    uint8_t           num_out_pes; // number of output PEs actually fed by this signal
    out_pe_info_t     out_pe_list[CONFIG_MAX_OUT_PE_2_FEED];
    uint8_t           recording_on;
    uint8_t           do_not_free;
    uint32_t          threshold; //threshold in sample unit when the output should be generated. same for all out PEs conencted to this output signal
    pf_stream         output_cb_list[CONFIG_MAX_OUT_PE_2_FEED];
}proc_elmnt_out_processor_t;

typedef struct proc_elmnt_obj
{
    // Public struct as First parameter
    proc_elmnt_config_t config;
    input_info_t  input_info[CONFIG_MAX_IN_SIGNALS]; // number of blocks providing input to this PE
    proc_elmnt_out_processor_t output_2_pe_map[CONFIG_MAX_OUT_SIGNALS];
    // RTOS resources
    TaskHandle_t pe_task_handle;
    QueueHandle_t pe_task_q;
    SemaphoreHandle_t pe_lock;
    EventGroupHandle_t pe_state_event;
    mem_block_pool_t output_memblk_pool;
    volatile bool    task_run;
    uint8_t  processing_state;
    uint8_t output_state;
    mem_block_t* mem_block_ins[CONFIG_MAX_IN_SIGNALS];
    mem_block_t* mem_block_outs[CONFIG_MAX_OUT_SIGNALS];

    volatile proc_elmnt_state_t       state;
    uint8_t   num_inputs_received;
    uint8_t   enable_recording;
    uint32_t  num_input_samples_recorded;
    uint32_t  num_output_samples_recorded;
    uint32_t  private_data;
    uint32_t  num_frames_processed;
    uint8_t  output_reuse_loop_count;

}proc_elmnt_obj_t;

