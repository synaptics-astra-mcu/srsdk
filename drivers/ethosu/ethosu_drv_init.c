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


#include "syna_device.h"
#include "FreeRTOS.h"
#include "semphr.h"

#include "cache.h"
#include "ethosu_drv_init.h"
#include "ethosu_driver.h"

#include "ethosu_registers.h"								// defines ETHOSU_BASE_ADDRESS

#define ETHOSU_IRQ          	(ETHOS_U55_IRQn)

#define NPU_REG_STATUS    			 0x00000004

#include "hw_reg_macro.h"
#include "global_registers.h"
#include "clk.h"
#include "logger.h"

static uint32_t g_mutex_timeout;
static uint32_t g_sem_timeout;
/* max timeout is restored every semaphore success return */
static uint32_t g_sem_max_timeout;

struct ethosu_driver ethosu_drv; /* Ethos-U device driver instance*/

/**
 * @brief IRQ function for inference complete from ethos
 *
 * @return None.
 */
void ETHOS_U55_Handler(void)
{
    /* Call the default interrupt handler from the NPU driver */
    ethosu_irq_handler(&ethosu_drv);
}

void ethosu_reset(void)
{
	// Reset NPU sticky bit
	HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_TOP_STICKY_RST, NPU_CORE_RSTN, 0x1);
	ethosu_drv_wait_for_reset();
}

/**
 * @brief This a wrapper for initializing the ethosu core driver
 * 		  Function will register a callback for ethos u core driver
 * 		  and call the ethosu_init() ethos-u api to initialize the driver
 *
 * @return 0 on success, else negative error code
 * 		   if driver is already initialized, return 0
 */
int ethosu_drv_init(uint32_t sem_max_timeout)
{
	int err = 0;
	static int drv_initialized = 0;

	if (drv_initialized)
	{
		return 0;
	}
        g_sem_timeout       = sem_max_timeout;
	g_mutex_timeout     = sem_max_timeout;
	g_sem_max_timeout   = sem_max_timeout;

    const IRQn_Type ethosu_irqnum = (IRQn_Type)ETHOSU_IRQ;

	// NPU clock is disabled by default, must init it explicitly
	if (clk_enable(NPU_CLK) != CLK_OK)
	{
		return -1;
	}

    // Reset NPU sticky bit
    ethosu_reset();

    const void *ethosu_base_address = (void *)(ETHOSU_BASE_ADDRESS);

	// Call ARM ethosu initialization
    err = ethosu_init(
                &ethosu_drv,            /* Ethos-U driver device pointer */
                (void *const)ethosu_base_address,    /* Ethos-U NPU's base address. */
    			NULL,      /* Pointer to fast mem area - NULL for U55. */
                0, /* Fast mem region size. */
				1,    /* Security enable. */
				1);

    /* Enable the IRQ */
    NVIC_EnableIRQ(ethosu_irqnum);

    drv_initialized = (err == 0);
    return err;
}

// Function to read and write to a given memory mapped register
static inline uint32_t read_reg(uint32_t address)
{
    volatile uint32_t *reg = (uint32_t *)(uintptr_t)(ETHOSU_BASE_ADDRESS + address);
    return *reg;
}

//// Wait until reset status indicates that reset has been completed
bool ethosu_drv_wait_for_reset(void)
{
	uint32_t status_register = 0;
	bool reset_success = false;

	for (int i = 0; i < 1000; i++)
	{
		status_register =  read_reg(NPU_REG_STATUS);
		if (0 == (status_register & 0x8))
		{
			reset_success = true;
			break;
		}
	}

	return reset_success;
}

/**
 * Below is a set of weak functions in the ethos u driver and need to be implemented by the user
 * This will help to block and unblock the inference task when ethos is running an inference
 */

/**
 * @brief Creates and returns a mutex object for use in the Ethos-U driver
 *
 * @return None.
 */
void *ethosu_mutex_create(void)
{
    SemaphoreHandle_t sem = xSemaphoreCreateMutex();

    return (void *)sem;
}

/**
 * @brief Lock the mutex for use in the Ethos-U driver
 *
 * @return None.
 */
int ethosu_mutex_lock(void *mutex)
{
    SemaphoreHandle_t handle = (SemaphoreHandle_t)(mutex);
    //BaseType_t status;

    if (xSemaphoreTake(handle, g_mutex_timeout) != pdTRUE)
    {
		return -1;
	}

    return 0;
}

/**
 * @brief Unlock the mutex for use in the Ethos-U driver
 *
 * @return None.
 */
int ethosu_mutex_unlock(void *mutex)
{
    SemaphoreHandle_t handle = (SemaphoreHandle_t)(mutex);

    if (xSemaphoreGive(handle) != pdTRUE)
    {
		return -1;
	}
    return 0;
}

/**
 * @brief Create a semaphore which will be used to block the task for use in the Ethos-U driver
 *
 * @return None.
 */
void *ethosu_semaphore_create(void)
{
    SemaphoreHandle_t sem = xSemaphoreCreateBinary();

    return (void *)sem;
}

void ethosu_semaphore_set_sem_timeout(uint32_t timeout)
{
	g_sem_timeout = timeout;
}
void ethosu_semaphore_set_mutex_timeout(uint32_t timeout)
{
	g_mutex_timeout = timeout;
}

static inline TickType_t ms_to_ticks_clamped(uint64_t ms)
{
    if (ms == 0) {
        return 0;
    }
    /* Convert milliseconds to ticks, rounding up */
    uint64_t t = (ms + (portTICK_PERIOD_MS - 1)) / portTICK_PERIOD_MS;
        return (TickType_t)t;
}
/**
 * @brief Take the semaphore to block the task for use in the Ethos-U driver
 *
 * @return None.
 */
int ethosu_semaphore_take(void *sem, uint64_t timeout)
{
    SemaphoreHandle_t handle = (SemaphoreHandle_t)(sem);
    TickType_t wait = (timeout == ETHOSU_SEMAPHORE_WAIT_FOREVER)
                      ? portMAX_DELAY
                      : ms_to_ticks_clamped(timeout);

    if (xSemaphoreTake(handle, wait) != pdTRUE)
    {
		return -1;
	}
    return 0;
}

/**
 * @brief Release the semaphore to unblock the inference task for use in the Ethos-U driver
 *
 * @return None.
 */
int ethosu_semaphore_give(void *sem)
{
    SemaphoreHandle_t handle = (SemaphoreHandle_t)(sem);
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if (xPortIsInsideInterrupt())
    {
    	if (xSemaphoreGiveFromISR(handle, &xHigherPriorityTaskWoken) == pdTRUE)
    	{
            portYIELD_FROM_ISR(xHigherPriorityTaskWoken); // allows U55 to avoid idle state during inference
			return -1;
		}
    }
    else
    {
        /* A FreeRTOS binary semaphore is fundamentally a queue that can only hold one item. If the queue is full,
         * xSemaphoreGive will return a pdFALSE value. Ignoring the return value in here, as a semaphore give failure
         * does not affect the application correctness. */
        if (xSemaphoreGive(handle) != pdTRUE) {
            // do nothing
        }
    }
    return 0;
}

void ethosu_flush_dcache(uint32_t *p, size_t bytes)
{
    if (p && bytes > 0) {
        cache_clean_addr(p, bytes);
    }
}

void ethosu_invalidate_dcache(uint32_t *p, size_t bytes)
{
    if (p && bytes > 0) {
        cache_invalidate_addr(CACHE_TYPE_DATA, p, bytes);
    }
}
