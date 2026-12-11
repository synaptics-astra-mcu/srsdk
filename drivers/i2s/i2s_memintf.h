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

#ifndef __I2S_MEMINTF_H__
#define __I2S_MEMINTF_H__

#include <stdbool.h>
#include <stdint.h>

#include "i2s.h"

#if CONFIG_MODULE_DMA_ENABLED
#include "dma.h"
#endif

#if CONFIG_MODULE_I2S_DHUB_ENABLED
#include "i2s_dhub.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Runtime channel ownership maintained by a memory backend.
 */
typedef struct {
    int tx_channel;   /**< Active TX channel, or -1 when not allocated. */
    int rx_channel;   /**< Active RX channel, or -1 when not allocated. */
} i2s_mem_channel_rt_t;

/**
 * \brief DMA backend configuration and runtime state.
 */
typedef struct {
    uint32_t dma_instance;                 /**< DMA instance selected by the backend. */
    uint32_t tx_fifo_addr;                /**< FIFO register address used for TX. */
    uint32_t rx_fifo_addr;                /**< FIFO register address used for RX. */
#if CONFIG_MODULE_DMA_ENABLED
    dma_trigger_in_sel_en tx_trigger_sel; /**< HW trigger used for TX. */
    dma_trigger_in_sel_en rx_trigger_sel; /**< HW trigger used for RX. */
#else
    uint32_t tx_trigger_sel;              /**< Placeholder when DMA is disabled. */
    uint32_t rx_trigger_sel;              /**< Placeholder when DMA is disabled. */
#endif
    i2s_mem_channel_rt_t rt;              /**< Backend-owned channel runtime. */
} i2s_dma_mem_backend_t;

/**
 * \brief DHUB backend configuration and runtime state.
 */
typedef struct {
#if CONFIG_MODULE_I2S_DHUB_ENABLED
    HDL_dhub2d *handle;                   /**< DHUB handle used by this backend. */
#else
    void *handle;                         /**< Placeholder when DHUB is disabled. */
#endif
    i2s_mem_channel_rt_t rt;              /**< Backend-owned logical channel mapping. */
} i2s_dhub_mem_backend_t;

/**
 * \brief Initialize the DHUB backend described by \p backend.
 *
 * \param backend Pointer to DHUB backend state.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_dhub_mem_init(void *backend);

/**
 * \brief Submit a DHUB transfer.
 *
 * \param backend Pointer to DHUB backend state.
 * \param channel DHUB channel identifier.
 * \param addr SoC-visible buffer address.
 * \param size Transfer size in bytes.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_dhub_mem_submit(void *backend, int channel, uint32_t addr, uint32_t size);

/**
 * \brief Wait for DHUB completion.
 *
 * \param backend Pointer to DHUB backend state.
 * \param channel DHUB channel identifier.
 * \param timeout_ms Timeout in milliseconds. Zero means no wait.
 *
 * \return I2S_OK on success, I2S_ERROR_TIMEOUT on timeout, or error code otherwise.
 */
i2s_status_en i2s_dhub_mem_wait_complete(void *backend, int channel, int timeout_ms);

/**
 * \brief Clear DHUB state for a channel.
 *
 * \param backend Pointer to DHUB backend state.
 * \param channel DHUB channel identifier.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_dhub_mem_clear(void *backend, int channel);

/**
 * \brief Return the active DHUB channel for the requested direction.
 *
 * \param backend Pointer to DHUB backend state.
 * \param is_tx true for TX, false for RX.
 *
 * \return Channel ID or -1 if unavailable.
 */
int i2s_dhub_mem_get_channel(void *backend, bool is_tx);

/**
 * \brief Return non-zero when the requested DHUB channel has a pending interrupt.
 *
 * \param backend Pointer to DHUB backend state.
 * \param channel DHUB channel identifier.
 *
 * \return Non-zero when pending, zero otherwise.
 */
int i2s_dhub_mem_intr_status(void *backend, int channel);

/**
 * \brief Initialize the DMA backend described by \p backend.
 *
 * \param backend Pointer to DMA backend state.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_dma_init(void *backend);

/**
 * \brief Release DMA channels owned by \p backend.
 *
 * \param backend Pointer to DMA backend state.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_dma_free_channel(void *backend);

/**
 * \brief Submit a DMA transfer.
 *
 * \param backend Pointer to DMA backend state.
 * \param channel DMA channel identifier.
 * \param addr SoC-visible buffer address.
 * \param size Transfer size in bytes.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_dma_mem_submit(void *backend, int channel, uint32_t addr, uint32_t size);

/**
 * \brief Wait for DMA completion.
 *
 * \param backend Pointer to DMA backend state.
 * \param channel DMA channel identifier.
 * \param timeout_ms Timeout in milliseconds.
 *
 * \return I2S_OK on success, I2S_ERROR_TIMEOUT on timeout, or error code otherwise.
 */
i2s_status_en i2s_dma_mem_wait_complete(void *backend, int channel, int timeout_ms);

/**
 * \brief Clear DMA state for a channel.
 *
 * \param backend Pointer to DMA backend state.
 * \param channel DMA channel identifier.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_dma_mem_clear(void *backend, int channel);

/**
 * \brief Return the active DMA channel for the requested direction.
 *
 * \param backend Pointer to DMA backend state.
 * \param is_tx true for TX, false for RX.
 *
 * \return Channel ID or -1 if unavailable.
 */
int i2s_dma_mem_get_channel(void *backend, bool is_tx);

/**
 * \brief Return non-zero when DMA completion is pending for the channel.
 *
 * \param backend Pointer to DMA backend state.
 * \param channel DMA channel identifier.
 *
 * \return Non-zero when pending, zero otherwise.
 */
int i2s_dma_mem_intr_status(void *backend, int channel);

#ifdef __cplusplus
}
#endif

#endif // __I2S_MEMINTF_H__
