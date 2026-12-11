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
 * \file service_usb_verify.h
 *
 * \brief USB Boot image verification task interface.
 *
 */

#ifndef SERVICE_USB_VERIFY_H
#define SERVICE_USB_VERIFY_H

/*******************************************************************************
 *                              Include files
 *******************************************************************************/
#include <stdint.h>
#include "queue.h"
#include "semphr.h"

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

/**
 * \brief Verification message structure.
 *
 * Used to pass image information from USB boot service
 * to the verification task.
 */
typedef struct {
    uint32_t image_id;
    uint32_t scheme;
    uint8_t *image_ptr;
    uint8_t *payload_ptr;
} verify_msg_t;

/*******************************************************************************
 *                              Variable Definitions
 *******************************************************************************/
/**
 * \brief Queue used to send verification requests to verify task.
 */
extern QueueHandle_t verify_queue;

/**
 * \brief Stores last verification result.
 */
extern volatile int g_verify_result;

/**
 * \brief Semaphore used to signal verification completion.
 */
extern SemaphoreHandle_t verify_done_sem; 

/*******************************************************************************
*                           Function Declarations
*******************************************************************************/

/*******************************************************************************
 * Function Name: service_usb_verify_task_create
 ********************************************************************************
 *
 * Creates the USB image verification task.
 *
 * Initializes:
 * - Verification queue
 * - Completion semaphore
 * - FreeRTOS task responsible for secure verification
 *
 * \return None
 *
 * \pre
 * FreeRTOS scheduler must be initialized.
 *
 * \post
 * Verification task is ready to receive requests.
 *
 *******************************************************************************/
void service_usb_verify_task_create(void);

#endif
