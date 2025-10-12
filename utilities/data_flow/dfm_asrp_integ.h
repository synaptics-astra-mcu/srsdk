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

#ifndef __ASRP_H__
#define __ASRP_H__

#ifdef __cplusplus
extern "C" {
#endif



#define ASRP_TASK_CMD_KILL_TASK				0
#define ASRP_TASK_CMD_SET_BYPASS_ON			1
#define ASRP_TASK_CMD_REFERENCE_TDM_MB_ID	2
#define ASRP_TASK_CMD_SET_BYPASS_OFF		3
#define ASRP_TASK_CMD_OUTPUT2_MB_ID			4
#define ASRP_TASK_CMD_ASRP_PARAM_LOADED_IND	5
#define ASRP_TASK_CMD_ASRP_PARAM_MB_ID		6
#define ASRP_TASK_CMD_RX_OUTPUT_MB_ID		7
#define ASRP_TASK_CMD_ASRP_CONFIG_ID		8
#define ASRP_TASK_CMD_ASRP_RECORDING_ID		9
#define ASRP_TASK_CMD_ASRP_KILL_ID			0xA
#define ASRP_TASK_CMD_ASRP_OPR_MODE			0xB
#define ASRP_TASK_CMD_READ_ASRP_LIB_REG		0xC
#define ASRP_TASK_CMD_INVOKE_CHSEL_CB		0xD
#define ASRP_TASK_CMD_INIT_FILE_LOADED_IND	0xE
#define ASRP_TASK_CMD_INIT_FILE_STORE_REQ	0xF


#define QUEUE_ASRP_REG_NOTIFICATION			0xF000
#define ASRP_WRITE_REGISTER					0x1000
#define ASRP_READ_REGISTER					0x2000
#define WRITE_REGISTER_NOTIFICATION			(1<<24)

#define ASRP_PARAM_MICS_OFFSET 				(5)
#define ASRP_PARAM_TX_OUT_OFFSET 			(9)
#define ASRP_PARAM_REFS_OFFSET 				(13)
#define ASRP_PARAM_RX_OUT_OFFSET			(17)


#define ASRP_RC_OK   						0

typedef struct asrp_task_data_st
{
	int frame_length ;
	int frame_counter ;
	int EnbaleRecording;
	short AsrpNumOfMics;
	short AsrpNumOfRefs;
	short AsrpNumOfTxOut;
	short AsrpNumOfRxOut;
} asrp_task_data_st;

void asrp_task_create();
void ASRP_task(void *pvParameters);
int asrp_init();
void asrp_demo_init( void );



#define ASRP_BYPASS_ON 	1
#define ASRP_BYPASS_OFF 0
// exported functions
void i2s_asrp_test_create(void);
void i2s_asrp_test_start(void); // starts the pumping of Audio data
void i2s_asrp_test_config(void);
void asrp_set_bypass_mode ( uint8_t mode);

#ifdef __cplusplus
}
#endif
#endif /* __ASRP_H__ */

