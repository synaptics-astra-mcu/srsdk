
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
 * @file hw_sem.c
 *
 * @brief This file contains all function definitions for handling hardware semaphores
 *
 */

//******************************  Include files   ***********************************//

#include "lp_top_registers.h"
#include "hw_reg_macro.h"
#include "hardware_defs.h"
#include "FreeRTOS.h"
#include "task.h"
#include "hw_sem.h"

//*****************************  Macro Definitions   ***********************************//

#define SEMA_STATUS_WIDTH 			LP_PROC_SEMA_STATUS__ID0_WIDTH
#define SEMA_STATUS_MASK			LP_PROC_SEMA_STATUS__ID0_MASK
#define SEMA_REQ_OFFSET 			LP_PROC_SEMA_REQ0_OFFSET
#define SEMA_REQ_WIDTH				LP_PROC_SEMA_REQ0__ID_WIDTH
#define SEMA_REQ_MASK				LP_PROC_SEMA_REQ0__ID_MASK
#define SEMA_REQ_POS				LP_PROC_SEMA_REQ0__ID_POS
#define SEMA_REL_POS				LP_PROC_SEMA_REL0__ID_POS
#define SEMA_REL_WIDTH				LP_PROC_SEMA_REL0__ID_WIDTH

#define SEMA_REQ_ADDR_INTERVAL		(LP_PROC_SEMA_REQ1_OFFSET - LP_PROC_SEMA_REQ0_OFFSET)
#define SEMA_REL_ADDR_INTERVAL		(LP_PROC_SEMA_REL0_OFFSET - LP_PROC_SEMA_REQ0_OFFSET)
#define SEMA_STATUS_FIELD_WIDTH		LP_PROC_SEMA_REQ0__ID_WIDTH

//**************************  Function Definitions   ***********************************//

/**
 * 	Full header in hw_sem.h
 */
uint32_t hw_sem_status(uint8_t sem_id)
{
	return hw_reg_read_field(LP_TOP_BASE_ADDRESS + LP_PROC_SEMA_STATUS_OFFSET, SEMA_STATUS_WIDTH * sem_id, SEMA_STATUS_FIELD_WIDTH);
}

/**
 * 	Full header in hw_sem.h
 */
uint32_t  hw_sem_req (uint8_t sem_id,uint8_t core_id, uint32_t timeout)
{
	uint32_t end_time = 0;

	if (sem_id >= HW_SEM_NUMBER_OF_SEMAPHORES)
		return HW_SEM_INVALID_SEM_ID;

	end_time = xTaskGetTickCount() + timeout;
	while (core_id != hw_sem_status(sem_id))
	{
    	hw_reg_write_field(LP_TOP_BASE_ADDRESS +  SEMA_REQ_ADDR_INTERVAL * sem_id, SEMA_REQ_POS, SEMA_REQ_WIDTH, core_id);
    	if (xTaskGetTickCount() > end_time)
		{
    		return HW_SEM_TIMEOUT; 	// reached timeout
		}
    }

    return HW_SEM_REQ_SUCCESS;
}

/**
 * 	Full header in hw_sem.h
 */
void hw_sem_rel (uint8_t sem_id, uint8_t core_id)
{
	hw_reg_write_field(LP_TOP_BASE_ADDRESS + SEMA_REQ_ADDR_INTERVAL * sem_id + SEMA_REL_ADDR_INTERVAL, SEMA_REL_POS, SEMA_REL_WIDTH, core_id);
}
