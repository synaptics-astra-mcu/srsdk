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
* \file    rpmsg_platform.c
*
* \brief   This file contains the SL2610 platform implementation for RPMsg-lite.
*
*/

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "rpmsg_env.h"
#include "rpmsg_platform.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "ipc.h"
#include "syna_device.h"
#include "logger.h"

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/

/* IPC configuration for RPMsg */
#define RPMSG_IPC_INSTANCE      IPC0
#define RPMSG_IPC_TX_ID         0
#define RPMSG_IPC_RX_ID         1
#define RPMSG_TEST              1
/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

/* ISR data storage */
static struct isr_info {
    void *data;
} isr_data_table[SOC_IPC_MBX_MAX][2];

/*******************************************************************************
*                             Variable definitions
*******************************************************************************/

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
* \brief IPC mailbox 0 interrupt handler for RPMsg RX.
*
* This interrupt handler is called when mailbox 0 receives data from the remote processor.
* It processes the interrupt, calls the environment ISR handler, and acknowledges the interrupt.
* This handler is FreeRTOS-aware and properly handles task switching.
*
*/
void mb0_callback(ipc_instance_en id, ipc_mailbox_en mailbox, uint32_t status, void *user_data)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if (status & (1U << mailbox)) {
        void *vq_data = platform_get_isr_data(SOC_IPC_MBX0, 1);
        if (vq_data != NULL) {
            virtqueue_notification((struct virtqueue *)vq_data);
        }
        vq_data = platform_get_isr_data(SOC_IPC_MBX0, 0);
        if (vq_data != NULL) {
            virtqueue_notification((struct virtqueue *)vq_data);
        }
    }
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/**
* \brief IPC mailbox 1 interrupt handler for RPMsg TX.
*
* This interrupt handler is called when mailbox 1 receives data from the remote processor.
* It processes the interrupt, calls the environment ISR handler, and acknowledges the interrupt.
* This handler is FreeRTOS-aware and properly handles task switching.
*
*/
void mb1_callback(ipc_instance_en id, ipc_mailbox_en mailbox, uint32_t status, void *user_data)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (status & (1U << mailbox)) {
        void *vq_data = platform_get_isr_data(SOC_IPC_MBX1, 1);
        if (vq_data != NULL) {
            virtqueue_notification((struct virtqueue *)vq_data);
        }
        vq_data = platform_get_isr_data(SOC_IPC_MBX1, 0);
        if (vq_data != NULL) {
            virtqueue_notification((struct virtqueue *)vq_data);
        }
    }
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/**
* \brief IPC mailbox 2 interrupt service routine handler.
*
* This ISR handles interrupts from IPC mailbox 2. It checks the interrupt status,
* calls the RPMsg environment ISR for TX vector (vector ID 1), acknowledges the
* interrupt, and yields to higher priority FreeRTOS tasks if needed.
*
* \note This is a FreeRTOS-aware ISR that properly handles task context switching.
*/
void mb2_callback(ipc_instance_en id, ipc_mailbox_en mailbox, uint32_t status, void *user_data)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (status & (1U << mailbox)) {
        void *vq_data = platform_get_isr_data(SOC_IPC_MBX2, 1);
        if (vq_data != NULL) {
            virtqueue_notification((struct virtqueue *)vq_data);
        }
        vq_data = platform_get_isr_data(SOC_IPC_MBX2, 0);
        if (vq_data != NULL) {
            virtqueue_notification((struct virtqueue *)vq_data);
        }
    }
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/**
* \brief IPC mailbox 3 interrupt service routine handler.
*
* This ISR handles interrupts from IPC mailbox 3. It checks the interrupt status,
* calls the RPMsg environment ISR for TX vector (vector ID 1), acknowledges the
* interrupt, and yields to higher priority FreeRTOS tasks if needed.
*
* \note This is a FreeRTOS-aware ISR that properly handles task context switching.
*/
void mb3_callback(ipc_instance_en id, ipc_mailbox_en mailbox, uint32_t status, void *user_data)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (status & (1U << mailbox)) {
        void *vq_data = platform_get_isr_data(SOC_IPC_MBX3, 1);
        if (vq_data != NULL) {
            virtqueue_notification((struct virtqueue *)vq_data);
        }
        vq_data = platform_get_isr_data(SOC_IPC_MBX3, 0);
        if (vq_data != NULL) {
            virtqueue_notification((struct virtqueue *)vq_data);
        }
    }
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/**
* \brief Lock interrupt handler for RPMsg.
*
* This interrupt handler is called when the lock is raised.
* It processes the interrupt, calls the environment ISR handler, and acknowledges the interrupt.
*
*/
void lock_callback(ipc_instance_en id, ipc_mailbox_en mailbox, uint32_t status, void *user_data)
{
    if (status & (1U << mailbox)) {
        LOG_INFO(LOG_MOD_SYSTEM, "Lock interrupt acknowledged\n");
    }
}


/**
* \brief Platform-specific time delay function.
*
* This function provides a millisecond delay using FreeRTOS task delay.
* The calling task will be blocked for the specified duration.
*
* \param num_msec  Number of milliseconds to delay.
*/
void platform_time_delay(uint32_t num_msec)
{
    vTaskDelay(pdMS_TO_TICKS(num_msec));
}

/**
* \brief Enable platform interrupt for the specified vector.
*
* This function enables NVIC interrupts for the specified RPMsg vector ID.
* Vector 0 corresponds to RX mailbox, vector 1 to TX mailbox.
*
* \param vector_id  Vector ID (0 for RX, 1 for TX).
* \return           0 on success.
*/
int32_t platform_interrupt_enable(uint32_t vector_id)
{
    if (vector_id < SOC_IPC_MBX_MAX) {
/*         LOG_INFO(LOG_MOD_SYSTEM, "ENABLE vector_id %d, link_id %d, q_id %d\n",
                 vector_id, RL_GET_LINK_ID(vector_id), RL_GET_Q_ID(vector_id)); */
        ipc_enable_mailbox_interrupt(RPMSG_IPC_INSTANCE, RL_GET_LINK_ID(vector_id), IPC_INTR_WRITE);
        ipc_mailbox_irq_en(RPMSG_IPC_INSTANCE, RL_GET_LINK_ID(vector_id), true);
        ipc_register_mailbox_callback(RPMSG_IPC_INSTANCE, SOC_IPC_MBX0, mb0_callback, NULL);
        /*ipc_register_mailbox_callback(RPMSG_IPC_INSTANCE, SOC_IPC_MBX1, mb1_callback, NULL);
        ipc_register_mailbox_callback(RPMSG_IPC_INSTANCE, SOC_IPC_MBX2, mb2_callback, NULL);
        ipc_register_mailbox_callback(RPMSG_IPC_INSTANCE, SOC_IPC_MBX3, mb3_callback, NULL);
        ipc_register_mailbox_callback(RPMSG_IPC_INSTANCE, IPC_LOCK, lock_callback, NULL); */
    }

    return 0;
}

/**
* \brief Disable platform interrupt for the specified vector.
*
* This function disables NVIC interrupts for the specified RPMsg vector ID.
* Vector 0 corresponds to RX mailbox, vector 1 to TX mailbox.
*
* \param vector_id  Vector ID (0 for RX, 1 for TX).
* \return           0 on success.
*/
int32_t platform_interrupt_disable(uint32_t vector_id)
{
    if (vector_id < SOC_IPC_MBX_MAX) {
/*         LOG_INFO(LOG_MOD_SYSTEM, "DISABLE vector_id %d, link_id %d, q_id %d\n",
                 vector_id, RL_GET_LINK_ID(vector_id), RL_GET_Q_ID(vector_id)); */
        ipc_disable_mailbox_interrupt(RPMSG_IPC_INSTANCE, RL_GET_LINK_ID(vector_id), IPC_INTR_WRITE);
        ipc_mailbox_irq_en(RPMSG_IPC_INSTANCE, RL_GET_LINK_ID(vector_id), false);
    }

    return 0;
}

/**
* \brief Initialize platform interrupt for the specified vector.
*
* This function stores the ISR data for the specified vector ID and prepares
* the interrupt handling infrastructure. The actual IPC interrupt configuration
* is handled by the IPC driver.
*
* \param vector_id  Vector ID (0 for RX, 1 for TX).
* \param isr_data   Pointer to ISR data for callback purposes.
* \return           0 on success, -1 on error.
*/
int32_t platform_init_interrupt(uint32_t vector_id, void *isr_data)
{
    if (vector_id < SOC_IPC_MBX_MAX) {
        /* IPC interrupt configuration is handled by the IPC driver */
        /* Just store the ISR data for callback purposes */
/*         LOG_INFO(LOG_MOD_SYSTEM, "INIT vector_id %d, link_id %d, q_id %d\n",
                 vector_id, RL_GET_LINK_ID(vector_id), RL_GET_Q_ID(vector_id)); */
        isr_data_table[RL_GET_LINK_ID(vector_id)][RL_GET_Q_ID(vector_id)].data = isr_data;
        return 0;
    }
    return -1;
}

/**
* \brief Deinitialize platform interrupt for the specified vector.
*
* This function disables the interrupt for the specified vector ID and clears
* the associated ISR data. The actual IPC interrupt cleanup is handled by the IPC driver.
*
* \param vector_id  Vector ID (0 for RX, 1 for TX).
* \return           0 on success, -1 on error.
*/
int32_t platform_deinit_interrupt(uint32_t vector_id)
{
    if (vector_id < SOC_IPC_MBX_MAX) {
        /* IPC interrupt cleanup is handled by the IPC driver */
        /* Just clear the ISR data */
/*         LOG_INFO(LOG_MOD_SYSTEM, "DEINIT vector_id %d, link_id %d, q_id %d\n",
                 vector_id, RL_GET_LINK_ID(vector_id), RL_GET_Q_ID(vector_id)); */
        platform_interrupt_disable(vector_id);
        isr_data_table[RL_GET_LINK_ID(vector_id)][RL_GET_Q_ID(vector_id)].data = NULL;
        return 0;
    }
    return -1;
}

/**
* \brief Notify remote processor via platform-specific mechanism.
*
* This function triggers an interrupt on the remote processor by writing to
* the appropriate IPC mailbox. Vector 0 uses RX mailbox, vector 1 uses TX mailbox.
*
* \param vector_id  Vector ID (0 for RX, 1 for TX).
* \return           0 on success, -1 on error.
*/
int32_t platform_notify(uint32_t vector_id)
{
   /* LOG_INFO(LOG_MOD_SYSTEM, "NOTIFY vector_id %d\n", vector_id); */
    if (vector_id < SOC_IPC_MBX_MAX) {
/*         LOG_INFO(LOG_MOD_SYSTEM, "NOTIFY vector_id %d, link_id %d, q_id %d\n",
                 vector_id, RL_GET_LINK_ID(vector_id), RL_GET_Q_ID(vector_id)); */
        ipc_write_comailbox(RPMSG_IPC_INSTANCE, RL_GET_LINK_ID(vector_id) , RL_GET_Q_ID(vector_id));
        return 0;
    }
    return -1;
}

/**
* \brief Map memory region (no-op on SL2610).
*
* This function is a no-op on SL2610 as there is no MMU and virtual addresses
* are the same as physical addresses.
*
* \param vrt_addr  Virtual address (unused).
* \param phy_addr  Physical address (unused).
* \param size      Size of region (unused).
* \param flags     Mapping flags (unused).
*/
void platform_map_mem_region(uint32_t vrt_addr, uint32_t phy_addr, uint32_t size, uint32_t flags)
{
    /* No MMU on SL2610, virtual == physical */
}

/**
* \brief Flush and invalidate all cache lines.
*
* This function performs cache maintenance operations to ensure data coherency.
* Implementation depends on SL2610 cache architecture requirements.
*/
void platform_cache_all_flush_invalidate(void)
{
    /* Cache operations if needed */
}

/**
* \brief Disable cache operations.
*
* This function disables cache operations if required by the platform.
* Implementation depends on SL2610 cache control requirements.
*/
void platform_cache_disable(void)
{
    /* Cache disable if needed */
}

/**
* \brief Convert virtual address to physical address.
*
* On SL2610, virtual and physical addresses are identical due to lack of MMU.
*
* \param addr  Virtual address pointer.
* \return      Physical address as uintptr_t.
*/
uintptr_t platform_vatopa(void *addr)
{
    return ((uintptr_t)(char *)addr - 0xB0000000);
}

/**
* \brief Convert physical address to virtual address.
*
* On SL2610, physical and virtual addresses are identical due to lack of MMU.
*
* \param addr  Physical address as uintptr_t.
* \return      Virtual address pointer.
*/
void *platform_patova(uintptr_t addr)
{
    return ((void *)(char *)addr + 0xB0000000);
}

/**
* \brief Initialize the RPMsg platform.
*
* This function initializes the IPC driver instance and creates the platform mutex
* for thread-safe operations. Must be called before any other platform operations.
*
* \return  0 on success, -1 on error.
*/
int32_t platform_init(void)
{
    /* Initialize IPC */
    if (ipc_init(RPMSG_IPC_INSTANCE) != 0) {
        return -1;
    }

    return 0;
}

/**
* \brief Deinitialize the RPMsg platform.
*
* This function performs cleanup of platform resources including IPC driver,
* NVIC interrupts, mutex, and ISR data table. Should be called when RPMsg
* communication is no longer needed.
*
* \return  0 on success.
*/
int32_t platform_deinit(void)
{
    /* Disable interrupts */
    platform_deinit_interrupt(0);

    return 0;
}

/**
* \brief Get custom shared memory configuration for RPMsg.
*
* This function provides platform-specific shared memory configuration parameters
* for RPMsg communication including buffer sizes, counts, and vring alignment.
*
* \param link_id  Link ID (unused on SL2610).
* \param config   Pointer to configuration structure to fill.
* \return         0 on success, 1 on error (null config pointer).
*/
uint32_t platform_get_custom_shmem_config(uint32_t link_id, rpmsg_platform_shmem_config_t *config)
{
    (void)link_id; /* Unused parameter */

    if (config == NULL) {
        return 1; /* Error */
    }

    /* Configure shared memory parameters for SL2610 */
    config->buffer_payload_size = RL_BUFFER_PAYLOAD_SIZE;
    config->buffer_count = RL_BUFFER_COUNT;
    config->vring_size = VRING_SIZE;
    config->vring_align = VRING_ALIGN;

    return 0; /* Success */
}

/**
* \brief Check if currently executing in interrupt service routine context.
*
* This function determines whether the current execution context is within an ISR.
* Uses FreeRTOS API to detect interrupt context for proper synchronization.
*
* \return  Non-zero if in ISR context, 0 if in task context.
*/
int32_t platform_in_isr(void)
{
    return (int32_t)xPortIsInsideInterrupt();
}

/**
 * \brief Get ISR data for specified link and queue IDs.
 *
 * This function provides access to the ISR data table for external modules
 * that need to access virtqueue pointers for callback purposes.
 *
 * \param link_id   Link ID (0 to IPC_MBX_MAX-1).
 * \param queue_id  Queue ID (0 or 1).
 * \return          Pointer to ISR data, or NULL if invalid parameters.
 */
void *platform_get_isr_data(uint32_t link_id, uint32_t queue_id)
{
    /* Validate parameters */
    if (link_id >= SOC_IPC_MBX_MAX || queue_id >= 2) {
        return NULL;
    }

    return isr_data_table[link_id][queue_id].data;
}
