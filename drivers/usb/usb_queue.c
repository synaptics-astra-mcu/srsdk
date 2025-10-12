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
 * @file usb_queue.c
 *
 * @brief	This file contains functions that implement RX Queue abstraction
 *
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include "Driver_Common.h"
#include <stdlib.h>
#include "common/tusb_common.h"
#include "usb_queue.h"
//**************************** Macro definitions *******************************

//************************ Local Variable Definitions **************************
#if USE_STREAM_BUFFER_IMPLEMENTATION
#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "stream_buffer.h"

struct UsbQueueDef_t {
	StreamBufferHandle_t xStreamBuffer;
    xSemaphoreHandle usb_queue_lock;
};

#endif



UsbQueueHandle_t usb_queue_create( size_t xBufferSizeBytes,
								   size_t xTriggerLevelBytes) PRIVILEGED_FUNCTION
{
#if USE_STREAM_BUFFER_IMPLEMENTATION
	UsbQueueHandle_t new_queue = (UsbQueueHandle_t)malloc(sizeof(struct UsbQueueDef_t));

	if (!new_queue)
		return NULL;

	new_queue->xStreamBuffer = xStreamBufferCreate(xBufferSizeBytes,
			                                       xTriggerLevelBytes);
	new_queue->usb_queue_lock = xSemaphoreCreateMutex();
	return new_queue;
#else
    (void)xTriggerLevelBytes;
	return xQueueCreate(xBufferSizeBytes, sizeof(uint8_t));
#endif
}


BaseType_t usb_queue_data_send( UsbQueueHandle_t xQueue,
						   const void *pvTxData,
		                   size_t xDataLengthBytes,
                           TickType_t xTicksToWait)
{
#if USE_STREAM_BUFFER_IMPLEMENTATION
	size_t xBytesSent = xStreamBufferSend( xQueue->xStreamBuffer,
			( void * ) pvTxData, xDataLengthBytes, xTicksToWait );

	return xBytesSent;
#else
    for(uint32_t i=0; i < xDataLengthBytes; i++) {
        if(!xQueueSend(xQueue, pvTxData+i, xTicksToWait)) {
            return i;
        }
    }
    return xDataLengthBytes;
#endif
}

BaseType_t usb_queue_data_receive( UsbQueueHandle_t xQueue,
                                   void *pvRxData,
		                           size_t xBufferLengthBytes,
		                           TickType_t xTicksToWait )
{
#if USE_STREAM_BUFFER_IMPLEMENTATION

	if(xSemaphoreTake(xQueue->usb_queue_lock, xTicksToWait) != pdPASS){
		TU_LOG1("Cannot Take RX Queue Semaphore\n");
        return 0;
    }

	size_t recv = xStreamBufferReceive(xQueue->xStreamBuffer,
			                    pvRxData,
								xBufferLengthBytes,
								xTicksToWait);

	xSemaphoreGive(xQueue->usb_queue_lock);

	return recv;

#else
	uint8_t c = 0;
    size_t count = 0;

	while(count < xBufferLengthBytes && xQueueReceive(xQueue, &c, xTicksToWait))
		((uint8_t *)pvRxData)[count++] = c;

    return count;
#endif

}

UBaseType_t usb_queue_data_waiting( const UsbQueueHandle_t xQueue )
{
#if USE_STREAM_BUFFER_IMPLEMENTATION
	return xStreamBufferBytesAvailable(xQueue->xStreamBuffer);
#else
    return uxQueueMessagesWaiting(xQueue);
#endif
}

UBaseType_t usb_queue_space_available( const UsbQueueHandle_t xQueue )
{
#if USE_STREAM_BUFFER_IMPLEMENTATION
    return xStreamBufferSpacesAvailable(xQueue->xStreamBuffer);
#else
	return uxQueueSpacesAvailable(xQueue);
#endif
}

BaseType_t usb_queue_is_empty( UsbQueueHandle_t xQueue )
{
#if USE_STREAM_BUFFER_IMPLEMENTATION

	return xStreamBufferIsEmpty(xQueue->xStreamBuffer);

#else

	if (uxQueueMessagesWaiting(xQueue) == 0)
      return pdTRUE;

	return pdFALSE;

#endif

}

BaseType_t usb_queue_is_full( UsbQueueHandle_t xQueue )
{

#if USE_STREAM_BUFFER_IMPLEMENTATION

	return xStreamBufferIsFull(xQueue->xStreamBuffer);

#else

    if (uxQueueSpacesAvailable(xQueue) == 0)
      return pdTRUE;

	return pdFALSE;

#endif
}


void usb_queue_delete(UsbQueueHandle_t xQueue)
{
#if USE_STREAM_BUFFER_IMPLEMENTATION

	vStreamBufferDelete(xQueue->xStreamBuffer);
    if(xQueue->usb_queue_lock != NULL) {
        vSemaphoreDelete(xQueue->usb_queue_lock);
        xQueue->usb_queue_lock = NULL;
    }
    free(xQueue);
#else
    vQueueDelete(xQueue);
#endif
}

//**************************** Function definitions ****************************
