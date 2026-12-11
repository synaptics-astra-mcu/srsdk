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
 * @file	usb_cdc_image_downloader_sample_app.h
 *
 * @brief	Contains application related definitions and declarations
 */

 #ifndef __USB_DOWNLOADER_H__ 
 #define __USB_DOWNLOADER_H__
 
 #ifdef __cplusplus
 extern "C" {
 #endif

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <stdio.h>
#include <string.h>
#include "logger.h"

#include "Driver_Common.h"									// from CMSIS pack
#include "dev_common.h"										// taken from Synopsys embarc_osp
#include "timer.h"

#include "usb.h"
#include <usb_dev.h>
#include <usb_cdc.h>
#include "common/tusb_common.h"

/*******************************************************************************
*                              Function Prototypes
*******************************************************************************/

void usb_cdc_image_downloader_sample_app_task(void* params);

void usb_cdc_event_callback(void* arg, sys_event_base_t event_base, int32_t event_id, void* event_data);

 #ifdef __cplusplus
 }
 #endif
 
 #endif // __USB_DOWNLOADER_H__
 