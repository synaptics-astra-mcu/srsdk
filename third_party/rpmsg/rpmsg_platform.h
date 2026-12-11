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

#ifndef RPMSG_PLATFORM_H_
#define RPMSG_PLATFORM_H_

#include <stdint.h>

/*
 * Linux-aligned RPMSG configuration
 * Buffer and vring parameters aligned with Linux syna-rpmsg.c implementation
 */

/* Number of buffers - aligned with Linux RPMSG_NUM_BUFS */
#ifndef RPMSG_NUM_BUFS
#define RPMSG_NUM_BUFS (512)
#endif

/* Buffer size - aligned with Linux RPMSG_BUF_SIZE */
#ifndef RPMSG_BUF_SIZE
#define RPMSG_BUF_SIZE (512)
#endif

/* Total buffer space */
#ifndef RPMSG_BUFS_SPACE
#define RPMSG_BUFS_SPACE (RPMSG_NUM_BUFS * RPMSG_BUF_SIZE)
#endif

/* Vring alignment - 4KB aligned with Linux PAGE_SIZE */
#ifndef VRING_ALIGN
#define VRING_ALIGN (0x1000U)
#endif

/* Vring size calculation aligned with Linux implementation */
#ifndef VRING_SIZE
#define VRING_SIZE (0x8000UL)  /* Will be updated to dynamic calculation */
#endif

/* size of shared memory + 2*VRING_SIZE */
#ifndef RL_VRING_OVERHEAD
#define RL_VRING_OVERHEAD (2UL * VRING_SIZE)
#endif

/* Linux-aligned VQ ID handling - uses absolute vq_id values, not packed format */
#define RL_GET_VQ_ID(link_id, queue_id) ((link_id) * 2U + (queue_id))
#define RL_GET_LINK_ID(vq_id)            ((vq_id) / 2U)
#define RL_GET_Q_ID(vq_id)               ((vq_id) % 2U)

/* Maximum number of virtual devices - aligned with Linux MAX_VDEV_NUMS */
#ifndef MAX_VDEV_NUMS
#define MAX_VDEV_NUMS (8)
#endif

#define RL_PLATFORM_SL2610_LINK_ID (0U)
#define RL_PLATFORM_HIGHEST_LINK_ID (4U)

/**
 * @defgroup platform_interrupt Platform Interrupt Functions
 * @brief Platform-specific interrupt management functions for RPMsg communication
 * @{
 */

/**
 * @brief Initialize platform interrupt for specified vector
 * @param vector_id Vector ID (0 for RX, 1 for TX)
 * @param isr_data Pointer to ISR data for callback purposes
 * @return 0 on success, -1 on error
 */
int32_t platform_init_interrupt(uint32_t vector_id, void *isr_data);

/**
 * @brief Deinitialize platform interrupt for specified vector
 * @param vector_id Vector ID (0 for RX, 1 for TX)
 * @return 0 on success, -1 on error
 */
int32_t platform_deinit_interrupt(uint32_t vector_id);

/**
 * @brief Enable platform interrupt for specified vector
 * @param vector_id Vector ID (0 for RX, 1 for TX)
 * @return 0 on success
 */
int32_t platform_interrupt_enable(uint32_t vector_id);

/**
 * @brief Disable platform interrupt for specified vector
 * @param vector_id Vector ID (0 for RX, 1 for TX)
 * @return 0 on success
 */
int32_t platform_interrupt_disable(uint32_t vector_id);

/**
 * @brief Notify remote processor via platform-specific mechanism
 * @param vector_id Vector ID (0 for RX, 1 for TX)
 * @return 0 on success, -1 on error
 */
int32_t platform_notify(uint32_t vector_id);

/**
 * @brief Check if currently executing in interrupt service routine context
 * @return Non-zero if in ISR context, 0 if in task context
 */
int32_t platform_in_isr(void);

/** @} */

/**
 * @defgroup platform_timing Platform Timing Functions
 * @brief Platform-specific timing and delay functions
 * @{
 */

/**
 * @brief Provide millisecond delay using FreeRTOS task delay
 * @param num_msec Number of milliseconds to delay
 * @note The calling task will be blocked for the specified duration
 */
void platform_time_delay(uint32_t num_msec);

/** @} */

/**
 * @defgroup platform_memory Platform Memory Functions
 * @brief Platform-specific memory management and address translation functions
 * @{
 */

/**
 * @brief Map memory region (no-op on SL2610)
 * @param vrt_addr Virtual address (unused)
 * @param phy_addr Physical address (unused)
 * @param size Size of region (unused)
 * @param flags Mapping flags (unused)
 * @note No-op on SL2610 as there is no MMU and virtual addresses are the same as physical addresses
 */
void platform_map_mem_region(uint32_t vrt_addr, uint32_t phy_addr, uint32_t size, uint32_t flags);

/**
 * @brief Flush and invalidate all cache lines
 * @note Implementation depends on SL2610 cache architecture requirements
 */
void platform_cache_all_flush_invalidate(void);

/**
 * @brief Disable cache operations
 * @note Implementation depends on SL2610 cache control requirements
 */
void platform_cache_disable(void);

/**
 * @brief Convert virtual address to physical address
 * @param addr Virtual address pointer
 * @return Physical address as uintptr_t
 * @note On SL2610, virtual and physical addresses are identical due to lack of MMU
 */
uintptr_t platform_vatopa(void *addr);

/**
 * @brief Convert physical address to virtual address
 * @param addr Physical address as uintptr_t
 * @return Virtual address pointer
 * @note On SL2610, physical and virtual addresses are identical due to lack of MMU
 */
void *platform_patova(uintptr_t addr);

/** @} */

/**
 * @defgroup platform_shmem Platform Shared Memory Configuration
 * @brief Platform-specific shared memory configuration structures and functions
 * @{
 */

/**
 * @brief RPMsg platform shared memory configuration structure
 * @details Contains platform-specific parameters for RPMsg shared memory setup
 */
typedef struct rpmsg_platform_shmem_config {
    /** Custom buffer payload size setting that overwrites RL_BUFFER_PAYLOAD_SIZE global config,
     *  must be equal to (240, 496, 1008, ...) [2^n - 16] */
    uint32_t buffer_payload_size;

    /** Custom buffer count setting that overwrites RL_BUFFER_COUNT global config,
     *  must be power of two (2, 4, ...) */
    uint16_t buffer_count;

    /** Custom vring size */
    uint32_t vring_size;

    /** Custom vring alignment */
    uint32_t vring_align;
} rpmsg_platform_shmem_config_t;

/**
 * @brief Get custom shared memory configuration for RPMsg
 * @param link_id Link ID (unused on SL2610)
 * @param config Pointer to configuration structure to fill
 * @return 0 on success, 1 on error (null config pointer)
 * @note Provides platform-specific shared memory configuration parameters for RPMsg communication
 */
uint32_t platform_get_custom_shmem_config(uint32_t link_id, rpmsg_platform_shmem_config_t *config);

/** @} */

/**
 * @defgroup platform_lifecycle Platform Lifecycle Functions
 * @brief Platform initialization and cleanup functions
 * @{
 */

/**
 * @brief Initialize the RPMsg platform
 * @return 0 on success, -1 on error
 * @note Initializes IPC driver instance and creates platform mutex for thread-safe operations.
 *       Must be called before any other platform operations.
 */
int32_t platform_init(void);

/**
 * @brief Deinitialize the RPMsg platform
 * @return 0 on success
 * @note Performs cleanup of platform resources including IPC driver, NVIC interrupts,
 *       mutex, and ISR data table. Should be called when RPMsg communication is no longer needed.
 */
int32_t platform_deinit(void);

/**
 * @brief Get ISR data for specified link and queue IDs
 * @param link_id Link ID (0-3)
 * @param queue_id Queue ID (0-1)
 * @return Pointer to ISR data, or NULL if invalid parameters
 */
void *platform_get_isr_data(uint32_t link_id, uint32_t queue_id);

/** @} */

#endif /* RPMSG_PLATFORM_H_ */
