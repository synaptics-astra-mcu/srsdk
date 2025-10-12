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
 * @file	usb_queue.h
 *
 *      This file contains functions that implement RX Queue abstraction
 */

#ifndef _USB_QUEUE_H_

#define _USB_QUEUE_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>
#include "usb_dev.h"


//**************************** Macro definitions *******************************
#define USE_STREAM_BUFFER_IMPLEMENTATION 1


//*************************** Variable Declarations ****************************
#if USE_STREAM_BUFFER_IMPLEMENTATION

struct UsbQueueDef_t;

typedef struct UsbQueueDef_t * UsbQueueHandle_t;

#else

#define UsbQueueHandle_t xQueueHandle

#endif



//*************************** Function Declarations ****************************
UsbQueueHandle_t usb_queue_create( size_t xBufferSizeBytes,
								   size_t xTriggerLevelBytes) PRIVILEGED_FUNCTION;

BaseType_t usb_queue_data_send( UsbQueueHandle_t xQueue,
						   const void *pvTxData,
		                   size_t xDataLengthBytes,
                           TickType_t xTicksToWait) PRIVILEGED_FUNCTION;

BaseType_t usb_queue_data_receive( UsbQueueHandle_t xQueue,
                                   void *pvRxData,
		                           size_t xBufferLengthBytes,
		                           TickType_t xTicksToWait ) PRIVILEGED_FUNCTION;

UBaseType_t usb_queue_data_waiting( const UsbQueueHandle_t xQueue ) PRIVILEGED_FUNCTION;


UBaseType_t usb_queue_space_available( const UsbQueueHandle_t xQueue )  PRIVILEGED_FUNCTION;

BaseType_t usb_queue_is_empty( UsbQueueHandle_t xQueue )  PRIVILEGED_FUNCTION;

BaseType_t usb_queue_is_full( UsbQueueHandle_t xQueue ) PRIVILEGED_FUNCTION;

void usb_queue_delete(UsbQueueHandle_t xQueue)  PRIVILEGED_FUNCTION;


#ifdef __cplusplus
}
#endif

#endif	// _USB_QUEUE_H_
