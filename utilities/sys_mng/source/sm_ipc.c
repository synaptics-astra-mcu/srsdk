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
 * @file    sm_ipc.c
 * @brief   IPC Manager task for handling MB3 mailbox System Management commands
 */

/* ****************************** Include files ********************************* */
#include "sm_ipc.h"
#include "ipc.h"
#include "logger.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "queue.h"
#include "sm_rt_module.h"
#include "sys_mng.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "pm_core.h"

/* --------------------------- Local configuration --------------------------- */

/* IPC instance selection for SM IPC (default to IPC0) */
#ifndef SM_IPC_INSTANCE
#define SM_IPC_INSTANCE IPC0
#endif

/* System Management Commands*/
#ifndef SM_SYSTEM_RESET
#define SM_SYSTEM_RESET                     0xAFF1500E
#endif
#ifndef SM_SYSTEM_OFF
#define SM_SYSTEM_OFF                       0xAFF2500D
#endif
#ifndef SM_SYSTEM_SUSPEND_POWEROFF
#define SM_SYSTEM_SUSPEND_POWEROFF          0xAFF3500C
#endif
#ifndef SM_SYSTEM_SUSPEND_WFI
#define SM_SYSTEM_SUSPEND_WFI               0xAFF4500B
#endif
#ifndef SM_SYSTEM_WARMUP
#define SM_SYSTEM_WARMUP                    0xAFF5500A
#endif

/**
 * Mailbox used for system management commands.
 * Adjust as needed per platform configuration.
 */
#ifndef SM_IPC_MAILBOX
#define SM_IPC_MAILBOX SOC_IPC_MBX3
#endif

/*************************** Function definitions *****************************/

/**
 * \brief Validate a system management command value.
 *
 * \param value Command value to validate.
 * \return true if the value represents a supported command, false otherwise.
 */
static bool is_valid_sm_command(uint32_t value)
{
    return (value == SM_SYSTEM_RESET ||
            value == SM_SYSTEM_OFF ||
            value == SM_SYSTEM_SUSPEND_POWEROFF ||
            value == SM_SYSTEM_SUSPEND_WFI ||
            value == SM_SYSTEM_WARMUP);
}

static const char *sm_command_to_string(uint32_t value)
{
    switch (value) {
    case SM_SYSTEM_RESET:
        return "SM_SYSTEM_RESET";
    case SM_SYSTEM_OFF:
        return "SM_SYSTEM_OFF";
    case SM_SYSTEM_SUSPEND_POWEROFF:
        return "SM_SYSTEM_SUSPEND_POWEROFF";
    case SM_SYSTEM_SUSPEND_WFI:
        return "SM_SYSTEM_SUSPEND_WFI";
    case SM_SYSTEM_WARMUP:
        return "SM_SYSTEM_WARMUP";
    default:
        return "SM_SYSTEM_UNKNOWN";
    }
}

/* *************************** Interrupt Callback ******************************* */
static void sm_ipc_interrupt_callback(ipc_instance_en id, ipc_mailbox_en mailbox, uint32_t status, void *user_data)
{
    (void)mailbox;
    (void)status;
    (void)user_data;

    uint32_t value = 0;
    ipc_status_en st = ipc_read_mailbox(id, SM_IPC_MAILBOX, &value);
    if (st != IPC_OK) {
        LOG_INFO(LOG_MOD_SYSTEM, "[sm_ipc] ERROR: read mailbox failed: %d\n", st);
        return;
    }
    bool valid = is_valid_sm_command(value);

    if (valid) {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;

        /* Forward the raw command to the sys_mng task queue; all processing
         * happens in vTask_SysMng, not here. */
        if (sys_mng_enqueue_req(value, &xHigherPriorityTaskWoken) != pdTRUE) {
            LOG_INFO(LOG_MOD_SYSTEM, "[sm_ipc] ERROR: failed to queue command: 0x%08X\n", value);
        }
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    } else {
        LOG_INFO(LOG_MOD_SYSTEM,
                 "[sm_ipc] invalid command received: %s (0x%08X)\n",
                 sm_command_to_string(value),
                 value);
    }
}


static ipc_status_en sm_ipc_configure(void)
{
    ipc_status_en ipc_status;

    ipc_status = ipc_init(SM_IPC_INSTANCE);
    if (ipc_status != IPC_OK) {
        LOG_INFO(LOG_MOD_SYSTEM, "[sm_ipc] ERROR: IPC initialization failed: %d\n", ipc_status);
        return ipc_status;
    }

    ipc_status = ipc_register_mailbox_callback(SM_IPC_INSTANCE, SM_IPC_MAILBOX, sm_ipc_interrupt_callback, NULL);
    if (ipc_status != IPC_OK) {
        LOG_INFO(LOG_MOD_SYSTEM, "[sm_ipc] ERROR: failed to register mailbox callback: %d\n", ipc_status);
        return ipc_status;
    }

    ipc_enable_mailbox_interrupt(SM_IPC_INSTANCE, SM_IPC_MAILBOX, IPC_INTR_WRITE);
    ipc_status = ipc_mailbox_irq_en(SM_IPC_INSTANCE, SM_IPC_MAILBOX, true);
    if (ipc_status != IPC_OK) {
        LOG_INFO(LOG_MOD_SYSTEM, "[sm_ipc] ERROR: failed to enable mailbox IRQ: %d\n", ipc_status);
        return ipc_status;
    }

    return IPC_OK;
}

void SmIpcInit(void)
{
    if (sm_ipc_configure() != IPC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "[sm_ipc] ERROR: IPC initialization failed\n");
    }
}

ipc_status_en SmIpcReinit(void)
{
    /*
     * Dedicated IPC re-initialization for the resume path.
     *
     * ipc_init() is idempotent and returns early once the instance is already
     * marked initialized, so it will NOT re-establish hardware/NVIC state that
     * was lost across suspend/standby. Deinitialize first to force a clean
     * re-initialization, and return status instead of deleting the caller task.
     */
    (void)ipc_deinit(SM_IPC_INSTANCE);
    return sm_ipc_configure();
}


/* *************************** Main Task Function ******************************** */
void __attribute__((used)) sm_ipc_task(void)
{
    /* This task only owns IPC init/re-arm. Received commands are queued to the
     * sys_mng task (see sm_ipc_interrupt_callback) and processed there. */
    SmIpcInit();
}

DECLARE_RT_MODULE(sm_ipc, MV_SM_ID_IPC, NULL, sm_ipc_task, NULL, NULL);
