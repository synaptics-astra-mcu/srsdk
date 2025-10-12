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
 * @file	i2s_dfm_asrp_integ.c
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the...TBD
 *
 * @details
 */

#include <stdio.h>
/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"
#include "memblk.h"

#include "logger.h"
#include "i2s.h"
#include "usb.h"
#include "usb_cdc.h"
#include "dfm_recorder.h"
#include "app_audio/lib/ASRP_IF.h"
#include "dfm_asrp_integ.h"
#include "dmem.h"
#include "sample_app_main/include/fw_tasks.h"
//#include "gpio.h"
#ifdef COMP_KNOWN_SINE_DATA
	#include "test_data.h"
#endif


#define NUM_AUDIO_BLOCKS (12)
#define AUDIO_BLOCK_SIZE_SAMPLES (480)
#define NUM_BYTES_PER_SAMPLE 2 // 16 bit
#define NUM_CHANNELS	2
#define AUDIO_SAMPLING_RATE_HZ  16000

#define PRODUCER_ID_AUDIO_ISR           0
#define PRODUCER_ID_ASRP			    1



#define DATA_FORMAT_UNKNOWN          0xFF
#define ENABLE_REC 1

#define ASRP_AUDIO_DRV_INPUT 2
#define ASRP_OUTPUT			 1

#define  ASRP_PROCESSING_Q_SIZE         12
#define TASK_STATE_ACTIVE 1

#define ASRP_CMD_CNTRL_MSG 0
#define ASRP_DATA_MSG 1
#define ASRP_READ_REG 2
#define ASRP_WRITE_REG 3

typedef struct mempool_init {
    mem_block_pool_t * pool_handle;
    void* pmem;
    int mem_size;
    int item_count;
    int item_size_bytes;
}mempool_init_t;


typedef struct asrp_msg
{
	uint32_t msgID;
	union
	{
		mem_block_t* mem_block;
		uint32_t cmd_data;
	};

}asrp_msg_t;



// intialize an area of memory
#if !defined(_MSC_VER)
// use the same I2S recording buffer
#define I2S_RECORDING_SIZE              400000
extern uint32_t i2s_recording_buff[I2S_RECORDING_SIZE];
#else
#define TOTAL_BUFFER_SIZE 400000
int16_t i2s_recording_buff[TOTAL_BUFFER_SIZE];
#endif
mem_block_pool_t audio_memblk_asrp_test_pool;

mempool_init_t mempool_asrp_test_table[]  =
{
    {&audio_memblk_asrp_test_pool,(void*)i2s_recording_buff,NUM_AUDIO_BLOCKS * (AUDIO_BLOCK_SIZE_SAMPLES * NUM_BYTES_PER_SAMPLE + sizeof(mem_block_header_t)),AUDIO_BLOCK_SIZE_SAMPLES,NUM_BYTES_PER_SAMPLE },
};





QueueHandle_t asrp_q = NULL;
//int i2s_drv_data_count = 0;
static mem_block_t* audio_isr_mem_blocks[NUM_CHANNELS] = {0};
static uint32_t sample_count = 0;
static volatile uint8_t asrp_task_state =TASK_STATE_ACTIVE;

TaskHandle_t  asrptask_handle = NULL;
StackType_t  xStackAsrpProcess[ASRP_STACK_DEPTH];
StaticTask_t xTaskAsrpTCB;


#define ASRP_CMD_CNTRL_MSG 0
#define ASRP_DATA_MSG 1
#define ASRP_READ_REG 2
#define ASRP_WRITE_REG 3


#define IDLE_STATE  0
#define ONE_BUF_STATE 1
#define BOTH_BUF_STATE 2
#define ASRP_INACTIVE 0
#define ASRP_ACTIVE   1
static uint8_t asrp_state = ASRP_INACTIVE;
 uint8_t asrp_bypass = 0;
#define BARGEIN_SCENARIO			1

#define IH_ASRP_PARAMS 	1
#define BRING_UP		0
#if IH_ASRP_PARAMS
#if BARGEIN_SCENARIO
__attribute__((section("Asrp_Section"))) uint16_t ASRP_params[] =
{
	#include "app_audio/lib/AsrpParams_v4130_Melon_Aec_1Mic_1Spk.txt"
//	#include "app_audio/lib/AsrpParams_v4130_Samsung_SRSDK_Aec_1Mic_1Spk_w_DC_removal.txt"
};
#else
	__attribute__((section("Asrp_Section"))) uint16_t ASRP_params[] =
	{
//		#include "app_audio/lib/AsrpParams_v4130_Melon_Nr_2Mic.txt"
		//DC Removal
		#include "app_audio/lib/AsrpParams_v4130_Melon_Nr_2Mic_w_DC_removal.txt"
	};
#endif
#endif
extern int AlgParamMaxFileSize;
static uint8_t num_inputs_received = 0;
void i2s_comapre_drv_data(mem_block_t* mem_block, int16_t * ptr, int16_t chunk)
{

	int32_t loop_count = 0;
	// dump here if needed
						loop_count = ( (mem_block->header.element_size) * (mem_block->header.num_elements)) / chunk;
						for ( int index = 0 ; index < loop_count; index++)
						{
							if (memcmp((void*)(mem_block->data + index *chunk ), (void*)ptr, chunk))
							{
										LOG_ERROR(LOG_MOD_SYSTEM," ###### Error in receiving data from ISR in #####\n");
							}
							else
							{
								LOG_INFO(LOG_MOD_SYSTEM," ****** Received good  data ******\n");


							}
						}
}


static int asrpReadParam(short ParameterOffset)
{
	ASRP_set_register(0x24,0x21);
	ASRP_set_register(0x25,0x00);
	ASRP_set_register(0x26,ParameterOffset); // 0x4, tx in 0x8 tx out 12 rxin rxout 16

	return ASRP_get_register(0x27);
}
extern short enable_printf;

static void asrp_handle_cmd_cntrl ( uint8_t cmd)
{
	 static unsigned short *Block2AlgorithmParameters = NULL;
	asrp_task_data_st * pAsrpTask = (asrp_task_data_st *)dmem_malloc(sizeof(asrp_task_data_st));
	switch (cmd)
		{

			case ASRP_TASK_CMD_ASRP_PARAM_MB_ID:
				Block2AlgorithmParameters = ASRP_params;
				LOG_INFO(LOG_MOD_GENERIC,"Block2AlgorithmParameters   = 0x%08x\n", Block2AlgorithmParameters);
				AlgParamMaxFileSize = ASRP_params[0] + 2;
				LOG_INFO(LOG_MOD_GENERIC,"AlgParamMaxFileSize         = 0x%08x\n", AlgParamMaxFileSize);

				break;

			case ASRP_TASK_CMD_ASRP_PARAM_LOADED_IND:			     // indication that AModel for command was loaded
				enable_printf = 0; // Asrp Debug - Change to 1 to allow printed messages
				LOG_INFO(LOG_MOD_GENERIC,"ASRP Load Params: mb_ASRP_params->data = %x, AlgParamMaxFileSize = %x\n",Block2AlgorithmParameters, AlgParamMaxFileSize);
				LOG_INFO(LOG_MOD_GENERIC,"ASRP Load Params - start \n");
				if (Block2AlgorithmParameters)
				{
					ASRP_load_params(Block2AlgorithmParameters, ASRP_LOAD_SYSTEM_PARAMS);	// load new parameters file
					ASRP_load_params(Block2AlgorithmParameters, ASRP_LOAD_ALGO_PARAMS);
				}
				ASRP_get_register(1);
				LOG_INFO(LOG_MOD_GENERIC,"ASRP Load Params - done\n");

				pAsrpTask->frame_length 	= ASRP_algo1_frame_len;
				pAsrpTask->AsrpNumOfMics 	= asrpReadParam(ASRP_PARAM_MICS_OFFSET);
				pAsrpTask->AsrpNumOfTxOut 	= asrpReadParam(ASRP_PARAM_TX_OUT_OFFSET);
				pAsrpTask->AsrpNumOfRefs 	= asrpReadParam(ASRP_PARAM_REFS_OFFSET);
				pAsrpTask->AsrpNumOfRxOut 	= asrpReadParam(ASRP_PARAM_RX_OUT_OFFSET);

				LOG_INFO(LOG_MOD_GENERIC,"ASRP Load Params: frame length = %d (%d %d %d %d)\n",ASRP_algo1_frame_len,
						pAsrpTask->AsrpNumOfMics, pAsrpTask->AsrpNumOfTxOut, pAsrpTask->AsrpNumOfRefs, pAsrpTask->AsrpNumOfRxOut);
				break ;
			case ASRP_TASK_CMD_ASRP_CONFIG_ID:
				ASRP_set_register(0x9, 0x0000); // should be done by UC manager / host

				//ASRP_set_register(0x22, 0x0001); // should be done by UC manager / host

				ASRP_config(1);
				break;
			case ASRP_TASK_CMD_SET_BYPASS_ON:
				asrp_bypass =1;
				ASRP_set_register(0x22, 0x0001);
				ASRP_config(1);
				break;
			case ASRP_TASK_CMD_SET_BYPASS_OFF:
				asrp_bypass =0;
				ASRP_set_register(0x22, 0x0000);
				ASRP_config(1);
				break;
			case ASRP_TASK_CMD_ASRP_KILL_ID:
				ASRP_config(0);
				break;

			default:
				LOG_INFO(LOG_MOD_GENERIC, "Error - bad ASRP cmd %x\n", cmd);
		} // switch
}
static uint32_t asrp_processed_frame_count = 0;
extern  volatile int32_t enable_recording ;
extern  volatile int32_t input_seconds ;

#define RECORDING_TIME_IN_SECONDS	3
#define NUMBER_OF_SAMPLES_2RECORD  (AUDIO_SAMPLING_RATE_HZ * RECORDING_TIME_IN_SECONDS)

static uint32_t num_samples_recorded = 0;
static void ASRP_process_task(void *pvParameters)
{
	mem_block_t* mem_block_ins[ASRP_AUDIO_DRV_INPUT] = {0};
	mem_block_t* mem_block_out = NULL; // Single output
	asrp_msg_t msg = {0};
	int index = 0 ;
	short *pFwBuffArray[ASRP_FWBUFFARRAY_SIZE] = {0};
	static uint8_t frame_count = 0;

	while (asrp_task_state == TASK_STATE_ACTIVE)
		{
			if (xQueueReceive(asrp_q, &msg, portMAX_DELAY) == pdPASS)
			{
				if (msg.msgID == ASRP_DATA_MSG)
				{

					if (asrp_state == ASRP_ACTIVE )
					{
					 // We will consume this memory block
						mem_block_ins[num_inputs_received] = msg.mem_block;
						num_inputs_received++;
						if (num_inputs_received ==ASRP_AUDIO_DRV_INPUT )
						{
							// Got enough input
							// allocate the output
							if (memblk_pool_acquire(&audio_memblk_asrp_test_pool, &(mem_block_out), 0))
							{
								//LOG_ERROR(LOG_MOD_SYSTEM," ##### Error in allocating output  memory block ##### \n");
								// Free the  already received inputs
								for (index = 0 ; index < ASRP_AUDIO_DRV_INPUT; index++)
								{
									memblk_pool_release(mem_block_ins[index]);
								}


							}
							else
							{
#ifdef COMP_KNOWN_SINE_DATA
								i2s_comapre_drv_data(mem_block_ins[0], i2s_sine_L, sizeof(i2s_sine_L));
								i2s_comapre_drv_data(mem_block_ins[1], i2s_sine_L, sizeof(i2s_sine_R));
#endif
								mem_block_out->header.producer_id = PRODUCER_ID_ASRP;
								mem_block_out->header.num_channels = 1;
								mem_block_out->header.data_format = DATA_FORMAT_SEGMENTED_CHN_L;
								memblk_pool_usecount_increment(mem_block_out, 1);

#ifndef BARGEIN_SCENARIO
								// Setup ASRP pointers for 2 MIC NR
								pFwBuffArray[ASRP_TX_IN1] 	= (short *)mem_block_ins[0]->data; //MIC 1
								pFwBuffArray[ASRP_TX_IN2] 	= (short *)mem_block_ins[1]->data; //MIC 2
								pFwBuffArray[ASRP_TX_OUT1] 	=(short *)mem_block_out->data; ; // Output
								pFwBuffArray[ASRP_RX_IN1] 	=0 ; // SPEAKER
								pFwBuffArray[ASRP_RX_OUT1] 	= 0;
#else
								// Setup ASRP pointers for 1MIC 1 SPEAKER AEC
								pFwBuffArray[ASRP_TX_IN1] 	= (short *)mem_block_ins[0]->data; //MIC 1
								pFwBuffArray[ASRP_TX_IN2] 	= 0; //MIC 2
								pFwBuffArray[ASRP_TX_OUT1] 	=(short *)mem_block_out->data; ; // Output
								pFwBuffArray[ASRP_RX_IN1] 	=(short *)mem_block_ins[1]->data ; //SPEAKER
								pFwBuffArray[ASRP_RX_OUT1] 	= 0;
#endif
								// call the processing function
								//gpio_set_value(2,1);
								ASRP_run(pFwBuffArray, 1);
								//gpio_set_value(2,0);
								asrp_processed_frame_count ++;

								// validate if needed
								if (asrp_bypass)

								{
									// out == in[0]
									if (memcmp((void*)(mem_block_out->data), (void*)(mem_block_ins[0]->data),  ( (mem_block_out->header.element_size) * (mem_block_out->header.num_elements))))
									{
										LOG_ERROR(LOG_MOD_SYSTEM," Mismatch in ASRP output in bypass #####\n");
									}
									else
									{
										//LOG_INFO(LOG_MOD_SYSTEM," ****** ASRP output good in bypass mode ******\n");
									}

								}
								// Record if needed
								if (enable_recording)
								{
									for (index = 0 ;  index < ASRP_AUDIO_DRV_INPUT; index ++)
									{
										// record inputs
										dfm_record_audio_memblk (mem_block_ins[index],16,  frame_count);
									}
									// record output
									dfm_record_audio_memblk (mem_block_out,16,  frame_count);
									num_samples_recorded = num_samples_recorded + (mem_block_out->header.num_elements);


									if (input_seconds > 0)
									{
										if (num_samples_recorded >= input_seconds * AUDIO_SAMPLING_RATE_HZ)
										{
											LOG_INFO(LOG_MOD_SYSTEM," ****** finish recording %d for %d seconds ******\n",num_samples_recorded,input_seconds);
											enable_recording = 0;
											num_samples_recorded = 0;
										}
									}
									else
									{
										if(num_samples_recorded >= NUMBER_OF_SAMPLES_2RECORD)
										{
											LOG_INFO(LOG_MOD_SYSTEM," ****** finish recording %d for %d seconds ******\n",num_samples_recorded,RECORDING_TIME_IN_SECONDS);
											enable_recording = 0;
											num_samples_recorded = 0;
										}
									}


									frame_count ++;
									if (frame_count == 255)
										frame_count = 0;
								}

								// Free all the inputs and output
								for (index = 0 ;  index < ASRP_AUDIO_DRV_INPUT; index ++)
								{
									memblk_pool_release(mem_block_ins[index]);
								}
								memblk_pool_release(mem_block_out);
								//LOG_INFO(LOG_MOD_SYSTEM," ****** ASRP frame count = %d ******\n",asrp_processed_frame_count );
							}

							// reset the num_inputs_received
							num_inputs_received = 0;
						}

					}
					else
					{
						// we will drop this memory block
						memblk_pool_release(msg.mem_block);
					}
				}


				else if(msg.msgID == ASRP_CMD_CNTRL_MSG)
				{

					uint8_t cmd = 0;
					cmd = ( (msg.cmd_data)>>24 ) & 0xFF;
					asrp_handle_cmd_cntrl(cmd);

				}
				else
				{
					LOG_ERROR(LOG_MOD_SYSTEM," Error : received invalid msg\n");
				}
			}
		}

}


int i2s_drv_data_count = 0;
static void i2s_drv_cb(uint32_t* p_buffer, uint32_t buf_lens)
{
#if DFM_GPIO_MEASUREMENT
    toggle_GPIO(2);
#endif
    int index = 0;
    BaseType_t xHigherPriorityTaskWoken = 0;
    asrp_msg_t msg;

   // LOG_INFO(LOG_MOD_SYSTEM," ##### buf_lens = %d sample_count =%d ##### \n",buf_lens, sample_count );
    if ( sample_count == 0)

    {
    	// allocate memory blocks
    	for (  index = 0; index < NUM_CHANNELS;index++)
    	{
    		if (memblk_pool_acquire(& audio_memblk_asrp_test_pool, &(audio_isr_mem_blocks[index]), 0))
    		{
    			//LOG_ERROR(LOG_MOD_SYSTEM," ##### Error in allocating a memory block ##### \n");
    			return;
    		}
    	}
    }
    // We are here means we already have valid memory blocks
    // now separate sample form I2S driver buf to different  memblocks data

  for (i2s_drv_data_count = 0 ; i2s_drv_data_count < buf_lens;  )
  {
	  for (  index = 0; index < NUM_CHANNELS;index++,i2s_drv_data_count++)
	  {


		  ((int16_t *) ( audio_isr_mem_blocks[index]->data))[sample_count] = (int16_t)(p_buffer[i2s_drv_data_count] >> 16);
	  }
	  sample_count ++; //TBD: optimise here
	  //i2s_drv_data_count ++; // For each Sample count i2s_drv_data_count gets incremented twice
	 // LOG_INFO(LOG_MOD_SYSTEM," ##### i2s_drv_data_count = %d sample_count =%d ##### \n",i2s_drv_data_count, sample_count );
	  if (sample_count ==audio_memblk_asrp_test_pool.num_elements )

	  {
		  //LOG_INFO(LOG_MOD_SYSTEM," ##### Sending data to proce task with %d samples ##### \n",sample_count );
		  // Now we have got enough samples inform the processing task
          // Send the data to the processing task Q
		  for (  index = 0; index < NUM_CHANNELS;index++)
		  {
			  audio_isr_mem_blocks[index]->header.producer_id = PRODUCER_ID_AUDIO_ISR;
			  audio_isr_mem_blocks[index]->header.num_channels = 1;
			  audio_isr_mem_blocks[index]->header.data_format = ((index %2) == 0)? DATA_FORMAT_SEGMENTED_CHN_L : DATA_FORMAT_SEGMENTED_CHN_R;
			  memblk_pool_usecount_increment(audio_isr_mem_blocks[index], 1);
			  // make a msg to asrp task


			 msg.msgID = ASRP_DATA_MSG;
			 msg.mem_block = audio_isr_mem_blocks[index];

			  xQueueSendFromISR(asrp_q, &msg,  &xHigherPriorityTaskWoken);

             if(i2s_drv_data_count != buf_lens ) // more data is there

             {
            	 //LOG_INFO(LOG_MOD_SYSTEM," ##### %d more data to be read ##### \n",buf_lens - i2s_drv_data_count );
            	 // alllocate new memory block for reading remaining data here
            	 if (memblk_pool_acquire(&audio_memblk_asrp_test_pool, &(audio_isr_mem_blocks[index]), 0))
            	 {

            	 	 //LOG_ERROR(LOG_MOD_SYSTEM," ##### Error in allocating a memory block ##### \n");
            	 	 return;
            	   }
             }

		  }
		  // reset sample count
		  sample_count = 0;


	  }


  }
  //LOG_ERROR(LOG_MOD_SYSTEM," ##### ISR exit ##### \n");
#if DFM_GPIO_MEASUREMENT
    toggle_GPIO(2);
#endif

    if (xHigherPriorityTaskWoken)
    {
    	portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
    }
}

static void init_memory_blocks(void)
{

int k;
	for (k = 0; k < sizeof(mempool_asrp_test_table) / sizeof(struct mempool_init); k++)
	{
				memblk_pool_init(mempool_asrp_test_table[k].pool_handle,
				mempool_asrp_test_table[k].pmem,
				mempool_asrp_test_table[k].mem_size,
				mempool_asrp_test_table[k].item_count,
				mempool_asrp_test_table[k].item_size_bytes
			);
	}
}

static void I2S_configure(void)
{
	st_i2s_init i2s_init_cfg = {0};
	i2s_init_cfg.mode = I2S_MODE_I2S;
	i2s_init_cfg.control = I2S_MASTER;
	i2s_init_cfg.num_of_channels = NUM_CHANNELS;
	i2s_init_cfg.dma_based = 0;
	i2s_init_cfg.bit_depth = NUM_BYTES_PER_SAMPLE * 8;
	i2s_init_cfg.sample_rate = AUDIO_SAMPLING_RATE_HZ;
	i2s_init(&i2s_init_cfg);
}





static void init_asrp(void)
{
//gpio_setup(2, 1, 1);

ASRP_powerup(0);
// create the Q
asrp_q = xQueueCreate(ASRP_PROCESSING_Q_SIZE, sizeof(asrp_msg_t));

// create the task
asrptask_handle = xTaskCreateStatic(	ASRP_process_task,        	// Task function
										"ASRP_TASK",           	// Task name (for debugging)
										ASRP_STACK_DEPTH,    	// Stack depth (in words)
										NULL,                 	// Task parameter
										ASRP_TASK_PRIORITY,  	// Task priority
										xStackAsrpProcess,      // Stack buffer
										&xTaskAsrpTCB      // Task control block (TCB)
										);

}


int set_ASRP_mode(int mode)
{
    LOG_INFO(LOG_MOD_SYSTEM,"###### Set ASRP mode %d #### \n",mode);
	if (mode)
		ASRP_set_register(0x9, 0x0000); // should be done by UC manager / host
	else
		ASRP_set_register(0x20, 0x0001); // should be done by UC manager / host

	return 0;
}


static void asrp_config( void )
{
	asrp_msg_t msg;

	msg.msgID = ASRP_CMD_CNTRL_MSG;

	msg.cmd_data = TASK_CONFIG_CREATE_CMD_AND_DATA(ASRP_TASK_CMD_ASRP_PARAM_MB_ID, 0);

	xQueueSend(asrp_q, &msg, portMAX_DELAY);

	vTaskDelay(500);

	msg.cmd_data = TASK_CONFIG_CREATE_CMD_AND_DATA(ASRP_TASK_CMD_ASRP_PARAM_LOADED_IND, 0);

	xQueueSend(asrp_q, &msg, portMAX_DELAY);

	vTaskDelay(2000);

	msg.cmd_data = TASK_CONFIG_CREATE_CMD_AND_DATA(ASRP_TASK_CMD_ASRP_CONFIG_ID, 0);

	xQueueSend(asrp_q, &msg, portMAX_DELAY);

	vTaskDelay(2000);

}

void asrp_set_bypass_mode ( uint8_t mode)
{
	asrp_msg_t msg;

	msg.msgID = ASRP_CMD_CNTRL_MSG;

   if ( mode == ASRP_BYPASS_ON)
	   msg.cmd_data = TASK_CONFIG_CREATE_CMD_AND_DATA(ASRP_TASK_CMD_SET_BYPASS_ON, 0);
   if (mode == ASRP_BYPASS_OFF)
	   msg.cmd_data = TASK_CONFIG_CREATE_CMD_AND_DATA(ASRP_TASK_CMD_SET_BYPASS_OFF, 0);

	xQueueSend(asrp_q, &msg, portMAX_DELAY);

}

#define AUTO_START 1

void i2s_asrp_test_create(void)
{
	//Init memory block
	init_memory_blocks();

	// Configure I2S
	I2S_configure();

#if ENABLE_REC
	dfm_recorder_init();
#endif
	//ASRP init
	init_asrp();
	vTaskDelay(100);
	i2s_asrp_test_config();
}

void i2s_asrp_test_config(void)
{
#if !AUTO_START
	asrp_state = ASRP_ACTIVE;
	asrp_config();
	asrp_set_bypass_mode (ASRP_BYPASS_OFF);
    LOG_INFO(LOG_MOD_SYSTEM,"###### Configure ASRP  #### \n");
#endif
}

void i2s_asrp_test_start(void)
{
    LOG_INFO(LOG_MOD_SYSTEM,"###### Start ASRP Demo  #### \n");
#if AUTO_START
	asrp_state = ASRP_ACTIVE;
	asrp_config();
	asrp_set_bypass_mode (ASRP_BYPASS_OFF);
#endif

	i2s_start(I2S_DIR_RX, i2s_drv_cb/*Insert callback function here*/);
}

void i2s_asrp_test_main(void)
{
#if AUTO_START
    LOG_INFO(LOG_MOD_SYSTEM,"###### ASRP integration #### \n");
	i2s_asrp_test_create();
	vTaskDelay(2000);
	i2s_asrp_test_start();
#endif

}

#endif // CONFIG_MODULE_DATA_FLOW_ENABLED
