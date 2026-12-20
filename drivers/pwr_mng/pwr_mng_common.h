/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright 2024 Synaptics Incorporated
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
 * @file	pwr_mng_common.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the Power Manager common
 *
 * @details
 */

#ifndef _PWR_MNG_COMMON_H_
#define _PWR_MNG_COMMON_H_


#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>
// #include "lp_top_registers.h"
#include "dev_common.h"
#include "hal_common.h"
#include "hardware_reg.h"


typedef enum lp_sense_divider_set_group_en{
	DIVIDER_GROUP0 = 0,
	DIVIDER_GROUP1 = 1
} en_divider_set_group;

/**
 * @brief   0: divider settings group0
			1: divider settings group1

			Case M4 active - we postpone the action to M4
 */
void pwr_mng_cmn_set_div_group(en_divider_set_group group);


/**
 * 	@brief	M4 Set to Idle
 *
 * 		Set Group 0 if hardware semaphore is free ( M55 did not take it )
 * 		and move to 24 MHZ
 *
 * 		IPC Initialize so mailbox is empty when in IDLE
 *
 * 		G2 IDLE
 *
 *		On Error
 * 		G2 can not go to idle due to
 * 			G3 Wake or G2 source wakeup
 * 			Set group 1 if semaphore is free
 *
 *  @return false if failed to set IDLE, will not return if OK as will be in G2 IDLE
 */
// bool pwr_mng_cmn_set_m4_idle(void);


/**
 * Get divider group
 */
en_divider_set_group pwr_mng_cmn_get_div_group(void);

#ifdef __cplusplus
}
#endif


#endif	// _PWR_MNG_COMMON_H_
