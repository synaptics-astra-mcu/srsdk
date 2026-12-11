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
 * @file service_usb_verify.c
 *
 * @brief USB Boot image verification task implementation
 * 
 */

/*******************************************************************************
 *                              Include files
 *******************************************************************************/
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "logger.h"
#include "service_usb_verify.h"
#include "seclib.h"
#include "image_header.h"

/*******************************************************************************
 *                              Global variables
 *******************************************************************************/
QueueHandle_t verify_queue;
volatile int g_verify_result = -1;
SemaphoreHandle_t verify_done_sem;

/*******************************************************************************
*                              Functions definitions
*******************************************************************************/

/**
 * \brief FreeRTOS task responsible for image verification.
 *
 * Waits indefinitely on verify_queue for verification requests.
 * Upon receiving a message, it invokes sec_lib_verify_sw_image()
 * to authenticate the image and stores the verification result.
 * Signals completion via verify_done_sem.
 *
 * \param[in] arg
 *
 * \return
 * None.
 *
 * \note
 * This function runs in an infinite loop and must be created
 * using xTaskCreate().
 *
 */
static void verify_task(void *arg)
{
    verify_msg_t msg;
    int rc;

    for (;;)
    {
        if (xQueueReceive(verify_queue, &msg, portMAX_DELAY) == pdPASS)
        {
            rc = sec_lib_verify_sw_image(
                msg.image_id,
                SSCHEME_SHA512_ECDSA_P521,
                msg.image_ptr,
                msg.payload_ptr
            );

            g_verify_result = rc;

            xSemaphoreGive(verify_done_sem);
        }
    }
}

/**
 * \brief Initializes USB verification infrastructure.
 *
 * Creates the verification queue and completion semaphore,
 * then spawns the verification FreeRTOS task.
 *
 * \return
 * None.
 *
 * \pre
 * FreeRTOS scheduler must be initialized.
 *
 * \post
 * - verify_queue is created.
 * - verify_done_sem is created.
 * - verify_task is running and ready to process requests.
 */
void service_usb_verify_task_create(void)
{
    verify_queue = xQueueCreate(5, sizeof(verify_msg_t));
    configASSERT(verify_queue != NULL);

    verify_done_sem = xSemaphoreCreateBinary();
    configASSERT(verify_done_sem != NULL);

    if(xTaskCreate(
        verify_task,
        "USB_VERIFY",
        2048,
        NULL,
        7,
        NULL
    ) != pdPASS)
    {
        LOG_ERROR(LOG_MOD_SYSTEM, "Failed to create USB verify task\n");
        configASSERT(0);
    }
}
