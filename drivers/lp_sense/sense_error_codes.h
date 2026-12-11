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
 * @file	sense_error_codes.h
 *
 * @brief	Error codes for sense module
*
*
* @details	Contains the following built in scenarios
* 			1. ECHO -- Memory to Memory
*
*/

#ifndef _LP_SENSE_ERROR_CODES_H_
#define _LP_SENSE_ERROR_CODES_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************


#include "dev_common.h"
#include "hal_common.h"


//***************************** Type definitions *******************************


/**
 * @brief	Sense data flow specific errors
 */
#define HAL_SENSE_ERROR_INIT_STATE					(HAL_ERROR_LAST - 1)		///<trying to init in a wrong state
#define HAL_SENSE_ERROR_UNINIT_STATE				(HAL_ERROR_LAST - 2)		///<trying to un init in a wrong state
#define HAL_SENSE_ERROR_START_STATE					(HAL_ERROR_LAST - 3)		///<Start in a wrong state
#define HAL_SENSE_ERROR_NUM_Of_SUB_BUF				(HAL_ERROR_LAST - 4)		///<number of sub buf must be > 0
#define HAL_SENSE_ERROR_PATH_NOT_CONFIGURED			(HAL_ERROR_LAST - 5)		///<Path should be configured
#define HAL_SENSE_ERROR_STOP_STATE					(HAL_ERROR_LAST - 6)		///<Stop in a wrong state
#define HAL_SENSE_ERROR_OUT_BUF_LINE_LEN_8			(HAL_ERROR_LAST - 7)		///< The length of a line in the frame contained in FMOUT Must be a multiple of 8
#define HAL_SENSE_ERROR_NOT_INITIAZLIZED			(HAL_ERROR_LAST - 8)		///<trying to configure without init
#define HAL_SENSE_ERROR_INPUT_CDM_THLD_BUF_TOO_BIG	(HAL_ERROR_LAST - 9)		///<trying to init CDM threshold buffer with buffer of size that exceeds 150K
#define HAL_SENSE_ERROR_LPS_AUDIO_WRONG_CH_NUM		(HAL_ERROR_LAST - 10)		///<Wrong Ch count, should be 2 or 4
#define HAL_SENSE_ERROR_LPS_MEM_CHECK_FAILED		(HAL_ERROR_LAST - 11)		///<frames allocation in LPSense memory is illegal (overwrites Programmer or CDM buffer, or exceeds available size




#ifdef __cplusplus
}
#endif

#endif	// _LP_SENSE_ERROR_CODES_H_
