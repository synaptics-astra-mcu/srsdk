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

#include <stdint.h>
#include <stddef.h>

typedef void* QueueHandle_t;
typedef void* StaticQueue_t;
typedef int BaseType_t;
typedef unsigned int UBaseType_t;

#define pdTRUE 1
#define pdFALSE 0

// Simulate xQueueGenericCreateStatic used in xSemaphoreCreateBinaryStatic
QueueHandle_t xQueueGenericCreateStatic(UBaseType_t uxQueueLength,
                                        UBaseType_t uxItemSize,
                                        uint8_t *pucQueueStorage,
                                        StaticQueue_t *pxStaticQueue,
                                        uint8_t ucQueueType)
{
    return (QueueHandle_t)pxStaticQueue;
}

// Simulate xQueueGenericSend used by xSemaphoreGive
BaseType_t xQueueGenericSend(QueueHandle_t xQueue,
                                const void * pvItemToQueue,
                                uint32_t xTicksToWait,
                                BaseType_t xCopyPosition)
{
    return pdTRUE;
}

// Simulate xQueueSemaphoreTake used by xSemaphoreTake
BaseType_t xQueueSemaphoreTake(QueueHandle_t xQueue,
                                uint32_t xTicksToWait)
{
    return pdTRUE;
}

QueueHandle_t xQueueCreateMutex( const uint8_t ucQueueType )
{
    return (QueueHandle_t)pdTRUE;
}

void vPortExitCritical( void )
{

}

void vPortEnterCritical( void )
{

}
