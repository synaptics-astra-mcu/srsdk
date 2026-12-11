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
 * \file service_usb_boot.h
 *
 * \brief USB Boot Service wrapper interface.
 *
 */

#ifndef _SERVICE_USB_BOOT_H_
#define _SERVICE_USB_BOOT_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
 *                              Include files
 *******************************************************************************/

#include "host_api_utils.h"
#include "image_header.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/*******************************************************************************
 *                               Macro definitions
 *******************************************************************************/
/**
 * \brief Maximum number of supported USB boot opcodes.
 */
#define MAX_USB_BOOT_OPCODES  5

/*******************************************************************************
 *                           Function Declarations
 *******************************************************************************/

/*******************************************************************************
 * Function Name: service_usb_boot_handler
 *******************************************************************************
 *
 * Main entry point for USB Boot service.
 *
 * Called by the Host API framework when a USB Boot command
 * is received from the host.
 *
 * \param[in] opcode_id
 * Opcode identifier received from host.
 *
 * \param[in] p_input
 * Pointer to input buffer containing request data.
 *
 * \param[out] p_output
 * Pointer to output buffer where response must be written.
 *
 * \return
 * SERVICE_USB_BOOT_RC_OK on success,
 * SERVICE_USB_BOOT_RC_ERROR on failure.
 *
 * \pre
 * Host API must have validated transport framing.
 *
 * \post
 * Corresponding opcode handler is executed if valid.
 *
 *******************************************************************************/
int service_usb_boot_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output);

#ifdef __cplusplus
}
#endif

#endif /* _SERVICE_USB_BOOT_H_ */
