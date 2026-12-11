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
 * \file service_usb_boot.c
 *
 * \brief USB Boot Service wrapper interface.
 * 
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "host_api.h"
#include "service_usb_boot.h"
#include "service_usb_boot_opcodes.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "logger.h"
#include "image_header.h"
#include "usb_cdc.h"
#include "dma.h"

/*******************************************************************************
 *                               Variables Definitions
 *******************************************************************************/
static volatile int g_usb_boot_start = 1;

/**
 * \brief USB boot opcode dispatch table.
 *
 * Maps opcode identifiers to corresponding handler functions.
 */
static h_api_handler_entry_t usb_boot_commands[MAX_USB_BOOT_OPCODES] =
{
    { OPCODE_DOWNLOAD,          usb_boot_download_opcode },
    { OPCODE_READ_VERSION,      usb_boot_read_version },
    { OPCODE_RUN_A_CORE,        usb_run_a_core_img},
    { OPCODE_XSPI_SERVICE,      usb_xspi_service_handler},
    { OPCODE_EMMC_SERVICE,      usb_emmc_service_handler},
};

/******************************************************************************
*                             Function definitions
******************************************************************************/
/**
 * \brief Entry point for USB Boot service.
 * This function is invoked by the Host API layer whenever a USB Boot
 * request is received. It performs:
 *
 * - Input buffer validation
 * - Boot header validation
 * - Service ID verification
 * - Opcode dispatch to appropriate handler
 *
 * \param[in] opcode_id
 * Opcode identifier received from host.
 *
 * \param[in] p_input
 * Pointer to input buffer containing host request.
 *
 * \param[out] p_output
 * Pointer to output buffer for response.
 *
 * \return
 * SERVICE_USB_BOOT_RC_OK on success,
 * SERVICE_USB_BOOT_RC_ERROR on failure.
 *
 * \pre
 * Host API must have validated packet framing.
 *
 * \post
 * Corresponding opcode handler is executed if valid.
 *
 */
int service_usb_boot_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output)
{
    h_api_request_handler_t opcode;
    h_api_header_t *req = NULL;
    boot_hdr32_t *boot_hdr = NULL;
    if (!p_input || !p_output) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                "USB_BOOT: NULL buffer (in=%p out=%p)",
                p_input, p_output);
        return SERVICE_USB_BOOT_RC_ERROR;
    }

    if (g_usb_boot_start) {
        usb_cdc_set_performance_mode(USB_CDC_PERFORMANCE_MODE_DEV_READ_WRITE_HIGH);

        if (dma_channel_alloc(DMA_0) != DMA_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "USB_BOOT: DMA memcpy init failed");
            return SERVICE_USB_BOOT_RC_ERROR;
        }

        g_usb_boot_start = 0;
    }
    
    req =(h_api_header_t *)p_input;

    if (req->data_length < sizeof(boot_hdr32_t)) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                  "USB_BOOT: Payload too small (%u)",
                  req->data_length);
        return SERVICE_USB_BOOT_RC_ERROR;
    }
    boot_hdr = (boot_hdr32_t *)(p_input + sizeof(h_api_header_t));

    if (boot_hdr->service != SERVICE_ID) {   // 0x33
        LOG_ERROR(LOG_MOD_SYSTEM,
                  "USB_BOOT: Invalid service ID: 0x%02X",
                  boot_hdr->service);
        return SERVICE_USB_BOOT_RC_ERROR;
    }

    opcode = h_api_find_handler(opcode_id, usb_boot_commands, MAX_USB_BOOT_OPCODES);
    if (opcode)
    {
        return opcode(opcode_id, p_input, p_output);
    }

    return SERVICE_USB_BOOT_RC_ERROR;
}
