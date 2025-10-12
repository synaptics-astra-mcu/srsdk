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
  * @file ddf_plugin.c
  *
  * @brief This file contains functions that handle ddf initialisation, start and stop  
  *
  */
#if CONFIG_UC_AUDIO_MIC_ENABLED

#include "sense_data_flow.h"
#include "ddf_plugin.h"

enum lp_sense_test_rc
{
	LP_SENSE_OK = 0,
	LP_SENSE_FAIL = 1
};

/**
 * @brief  Initialize the DDF
 *         Sets up required resources and configurations for DDF operations
 *
 * @return SUCCESS/FAILURE 
 */
int ddf_pe_init(void)
{
	st_lp_sense_df_audio df_audio;

	// Initialize Data flow
	en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
	if (hal_sense_df_init(mode) != HAL_STATUS_OK)
		return LP_SENSE_FAIL;

	lp_sense_config_test_points();

	memset((void *)&df_audio, 0, sizeof(df_audio));

	// Configure Data flow - fill in all configurable parameters of the data flow
	// df_audio.audio_sense_callback = lp_sense_df_audio_cb_handler; ///< callback for status result of SENSE
	df_audio.num_of_channels = 2; // 1 - 4
	df_audio.vad_enable = true;
	df_audio.vad_input_channel_number = 0; // 0 - 3

	df_audio.bit_depth = LP_SENSE_SAMPLE_SIZE_16BIT;

	df_audio.audio_buf_offset_in_bytes = 0;
	// 48Ksamples per second = 48*1024, 2sec=48*1024*2=147456=0x18000 samples = 0x9000 entries
	df_audio.audio_buf_size_in_bytes = LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES * 0x10000;		// 0x10000 entries of 64 bit
	df_audio.audio_buf_block_size_in_bytes = LPS_MEM_AUDIO_ENTRY_SIZE_IN_BYTES * 0x400; // 0x400 entries of 64 bit (2 samples of 24bit in 1 entry of 64 bit, each sample in 32bit)

	if (hal_sense_audio_dfconfig(&df_audio) != HAL_STATUS_OK)
		return LP_SENSE_FAIL;


	return LP_SENSE_OK;
}

/**
 * @brief  Start the DDF 
 *
 * @return SUCCESS/FAILURE
 */
int ddf_pe_start(void)
{
	// Start Data flow
	if (hal_sense_df_start() != HAL_STATUS_OK)
		return LP_SENSE_FAIL;

	return LP_SENSE_OK;
}

/**
 * @brief  Stop the DDF 
 *
 * @return SUCCESS/FAILURE 
 */
int ddf_pe_stop(void)
{
	// Stop Data flow
	if (hal_sense_df_stop() != HAL_STATUS_OK)
		return LP_SENSE_FAIL;

	return LP_SENSE_OK;
}

#endif
