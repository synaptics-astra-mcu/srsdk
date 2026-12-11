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
