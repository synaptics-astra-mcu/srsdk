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
 * @file	ips_test.h
 *
 * @brief	This file contains exported definitions and function declarations
 * 		 	of the IPC driver unit test
 *
 * @details
 */

#ifndef _IPC_TEST_H_
#define _IPC_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************
#include <stdio.h>
#include "ipc.h"
#include "logger.h"

//**************************** Macro definitions *******************************

//***************************** Type definitions *******************************

typedef enum ipc_test_return
{
    IPC_TEST_RC_OK  		= 0,
    IPC_TEST_RC_FAIL		= 1
} en_ipc_test_rc;

//*************************** Function Declarations ****************************

/**
 * @brief Test for the return code of the ipc init function
 */
uint32_t ipc_test_init();

/**
 * @brief For ASIC only - test triggers functionality
 */
uint32_t ipc_test_test_all_triggers();

/**
 * @brief For ASIC only - test for the proper allocation of the mailboxes (shared memory)
 */
uint32_t ipc_test_check_mb_pointer_validity();


#ifdef __cplusplus
}
#endif
#endif	// _I2S_TEST_H_
