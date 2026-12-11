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

#ifndef __SM_IPC_H__
#define __SM_IPC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "task.h"
#include "ipc.h"
#include <stdint.h>

/// Used to define all tasks stack depth

#define IDLE_TASK_PRIORITY                 (tskIDLE_PRIORITY)
#define IPC_MNG_TASK_PRIORITY              (tskIDLE_PRIORITY + 1)

/**************************** System Management Commands ************************ */
#define SM_SYSTEM_RESET                     0xAFF1500E
#define SM_SYSTEM_OFF                       0xAFF2500D
#define SM_SYSTEM_SUSPEND_POWEROFF          0xAFF3500C
#define SM_SYSTEM_SUSPEND_WFI               0xAFF4500B
#define SM_SYSTEM_WARMUP                    0xAFF5500A

/* IPC Manager task API */
void vIpcMngTask(void *pvParameters);

void SmIpcInit(void);

/**
 * \brief Re-establish SM IPC after a PM resume (suspend/standby exit).
 *
 * Forces a clean re-initialization (deinit + init) so hardware/NVIC state lost
 * across the low-power transition is restored. Safe to call repeatedly and
 * returns status instead of deleting the calling task.
 *
 * \return IPC_OK on success, error code otherwise.
 */
ipc_status_en SmIpcReinit(void);

#ifdef __cplusplus
}
#endif

#endif /* __SM_IPC_H__ */
