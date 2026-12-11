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

#include "i2s_memintf.h"

#if CONFIG_MODULE_DMA_ENABLED
#include "dma.h"
#endif

#if CONFIG_MODULE_I2S_DHUB_ENABLED
#include "i2s_dhub.h"
#endif

#if CONFIG_MODULE_I2S_DHUB_ENABLED

/**
* \brief Initialize the DHUB (DMA Hub) for I²S transfers.
*
* Performs initialization of the DHUB hardware used for I²S data transfers.
* This function internally invokes the platform-specific DHUB initialization
* routine.
*
* The backend parameter carries the prepared shared backend state.
*
* \param backend Pointer to DHUB backend state.
*
* \return I2S_OK on successful initialization.
*/
i2s_status_en i2s_dhub_mem_init(void *backend)
{
    i2s_dhub_mem_backend_t *dhub_backend = (i2s_dhub_mem_backend_t *)backend;

    if ((dhub_backend == NULL) || (dhub_backend->handle == NULL)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    i2s_dhub_backend_init(0);
    return I2S_OK;
}

/**
* \brief Retrieve the backend-owned DHUB channel for the requested direction.
*
* The upper layer is responsible for preparing the backend runtime with the
* correct TX and RX channel assignments. This helper only returns the already
* configured channel for the requested direction.
*
* \param backend    Pointer to DHUB backend state.
* \param is_tx      true for TX direction, false for RX direction.
*
* \return Active channel ID for the requested direction, or -1 if unavailable.
*/
int i2s_dhub_mem_get_channel(void *backend, bool is_tx)
{
    i2s_dhub_mem_backend_t *dhub_backend = (i2s_dhub_mem_backend_t *)backend;

    if (dhub_backend == NULL) {
        return -1;
    }

    return is_tx ? dhub_backend->rt.tx_channel : dhub_backend->rt.rx_channel;
}

/**
* \brief Submit a transfer request to the DHUB.
*
* Initiates a DMA transfer on the specified DHUB channel using the given
* buffer address and transfer size. This function triggers the hardware
* to start data movement.
*
* The backend parameter carries the prepared shared backend state.
*
* \param backend  Pointer to DHUB backend state.
* \param channel  DHUB channel identifier.
* \param addr     Source or destination buffer address (SoC-visible).
* \param size     Transfer size in bytes.
*
* \return I2S_OK after successfully submitting the transfer request.
*/
i2s_status_en i2s_dhub_mem_submit(void *backend, int channel, uint32_t addr, uint32_t size)
{
    i2s_dhub_mem_backend_t *dhub_backend = (i2s_dhub_mem_backend_t *)backend;

    if ((dhub_backend == NULL) || (dhub_backend->handle == NULL)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (i2s_dhub_channel_submit(channel, addr, size, dhub_backend->handle) == 0) {
        return I2S_ERROR_HW_FAULT;
    }

    return I2S_OK;
}

/**
* \brief Wait for DHUB transfer completion.
*
* Blocks until the specified DHUB channel completes the transfer or the
* timeout expires.
*
* This function internally polls or waits on the DHUB completion mechanism.
*
* \param backend     Pointer to DHUB backend state.
* \param channel     DHUB channel identifier.
* \param timeout_ms  Timeout duration in milliseconds.
*
* \return I2S_OK if the transfer completes successfully,
*         I2S_ERROR_TIMEOUT if the operation times out.
*/
i2s_status_en i2s_dhub_mem_wait_complete(void *backend, int channel, int timeout_ms)
{
    i2s_dhub_mem_backend_t *dhub_backend = (i2s_dhub_mem_backend_t *)backend;

    if ((dhub_backend == NULL) || (dhub_backend->handle == NULL)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    return (i2s_dhub_channel_wait_complete(channel, timeout_ms, dhub_backend->handle) == 0) ?
            I2S_OK : I2S_ERROR_TIMEOUT;
}

/**
* \brief Clear DHUB channel state.
*
* Clears or resets the specified DHUB channel, ensuring it is ready for
* subsequent transfers. This may involve clearing interrupts, internal
* buffers, or hardware state.
*
* The backend parameter carries the prepared shared backend state.
*
* \param backend  Pointer to DHUB backend state.
* \param channel  DHUB channel identifier.
*
* \return I2S_OK after successfully clearing the channel.
*/
i2s_status_en i2s_dhub_mem_clear(void *backend, int channel)
{
    i2s_dhub_mem_backend_t *dhub_backend = (i2s_dhub_mem_backend_t *)backend;

    if ((dhub_backend == NULL) || (dhub_backend->handle == NULL)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    i2s_dhub_channel_clear(channel, dhub_backend->handle);

    return I2S_OK;
}

int i2s_dhub_mem_intr_status(void *backend, int channel)
{
    i2s_dhub_mem_backend_t *dhub_backend = (i2s_dhub_mem_backend_t *)backend;

    if ((dhub_backend == NULL) || (dhub_backend->handle == NULL)) {
        return 0;
    }

    return i2s_dhub_intr_check_status(dhub_backend->handle, channel);
}

#else

/* -------------------------------------------------------------------------- */
/*                       DHUB Stub Implementations                            */
/* -------------------------------------------------------------------------- */

i2s_status_en i2s_dhub_mem_init(void *backend)
{
    (void)backend;
    return I2S_ERROR_NOT_SUPPORTED;
}

int i2s_dhub_mem_get_channel(void *backend, bool is_tx)
{
    (void)backend;
    (void)is_tx;
    return -1;   /* No channel available */
}

i2s_status_en i2s_dhub_mem_submit(void *backend, int channel, uint32_t addr, uint32_t size)
{
    (void)backend;
    (void)channel;
    (void)addr;
    (void)size;
    return I2S_ERROR_NOT_SUPPORTED;
}

i2s_status_en i2s_dhub_mem_wait_complete(void *backend, int channel, int timeout_ms)
{
    (void)backend;
    (void)channel;
    (void)timeout_ms;
    return I2S_ERROR_NOT_SUPPORTED;
}

i2s_status_en i2s_dhub_mem_clear(void *backend, int channel)
{
    (void)backend;
    (void)channel;
    return I2S_ERROR_NOT_SUPPORTED;
}

int i2s_dhub_mem_intr_status(void *backend, int channel)
{
    (void)backend;
    (void)channel;
    return -1;
}

#endif

#if CONFIG_MODULE_DMA_ENABLED

static int *i2s_dma_channel_ptr(i2s_dma_mem_backend_t *backend, bool is_tx)
{
    return is_tx ? &backend->rt.tx_channel : &backend->rt.rx_channel;
}

static i2s_status_en i2s_dma_map_status(dma_status_en st)
{
    if (st == DMA_OK) {
        return I2S_OK;
    }

    if ((st == DMA_ERROR_INVALID_CHANNEL) ||
        (st == DMA_ERROR_INVALID_CONFIG) ||
        (st == DMA_ERROR_INVALID_INSTANCE) ||
        (st == DMA_ERROR_INVALID_PARAMETER)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (st == DMA_ERROR_CHANNEL_BUSY) {
        return I2S_ERROR_BUSY;
    }
    return I2S_ERROR_HW_FAULT;
}

i2s_status_en i2s_dma_init(void *backend)
{
    i2s_dma_mem_backend_t *dma_backend = (i2s_dma_mem_backend_t *)backend;

    if (dma_backend == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    return (dma_init(dma_backend->dma_instance) == DMA_OK) ? I2S_OK : I2S_ERROR_HW_FAULT;
}

static dma_status_en i2s_dma_request_channel(i2s_dma_mem_backend_t *backend, bool is_tx)
{
    dma_status_en rc = DMA_OK;
    dma_channel_attr_t req_attr = {
        .is_free              = true,
        .security             = DMA_SECURITY_SECURE,
        .required_fifo_depth  = DMA_CHANNEL_FIFO_DEPTH_ANY,
        .support_2d           = false,
        .template_supported   = false,
        .cmd_link_supported   = false,
    };

    int *channel_ptr = i2s_dma_channel_ptr(backend, is_tx);
    if (channel_ptr == NULL) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (*channel_ptr >= 0) {
        return DMA_OK;
    }

    uint32_t channel = I2S_DMA_CHANNEL_INVALID;
    rc = dma_channel_request(backend->dma_instance, &channel, &req_attr);
    if (rc != DMA_OK) {
        return rc;
    }

    *channel_ptr = (int)channel;
    return rc;
}

/**
 * \brief Release DMA channels owned by the backend.
 *
 * \param backend Pointer to DMA backend state.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_dma_free_channel(void *backend)
{
    i2s_dma_mem_backend_t *dma_backend = (i2s_dma_mem_backend_t *)backend;
    i2s_status_en result = I2S_OK;

    if (dma_backend == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (dma_backend->rt.tx_channel >= 0) {
        dma_status_en rc = dma_free_channel(dma_backend->dma_instance,
                                            (uint32_t)dma_backend->rt.tx_channel);
        if (rc != DMA_OK) {
            result = i2s_dma_map_status(rc);
        } else {
            dma_backend->rt.tx_channel = -1;
        }
    }

    if (dma_backend->rt.rx_channel >= 0) {
        dma_status_en rc = dma_free_channel(dma_backend->dma_instance,
                                            (uint32_t)dma_backend->rt.rx_channel);
        if (rc != DMA_OK) {
            result = i2s_dma_map_status(rc);
        } else {
            dma_backend->rt.rx_channel = -1;
        }
    }

    return result;
}

static dma_status_en i2s_dma_config_channel(const i2s_dma_mem_backend_t *backend, int channel, bool is_tx,
                                            uint32_t addr, uint32_t size_bytes)
{
    uint32_t units = (size_bytes + sizeof(uint32_t) - 1U) / sizeof(uint32_t);

    if (units == 0U) {
        return DMA_ERROR_INVALID_SIZE;
    }

    dma_channel_config_t config_1d_i2s = {
        .mode = DMA_TRANSFER_MODE_1D,
        .config_1d = {
            .x_type           = DMA_OP_CONTINUE,
            .src_addr         = 0U,
            .dest_addr        = 0U,
            .transfer_size    = units,
            .unit_size        = DMA_UNIT_SIZE_4BYTES,
            .src_burst_size   = DMA_BURST_SIZE_4,
            .dest_burst_size  = DMA_BURST_SIZE_4,
            .src_x_increment  = 1,
            .dest_x_increment = 0,
            .fill_value       = 0U,
            .template_config  = { 0 },
            .link_addr        = 0U
        },
        .priority       = 0,
        .src_security   = DMA_SECURITY_SECURE,
        .dest_security  = DMA_SECURITY_SECURE,
        .src_privilege  = DMA_PRIVILEGE_PRIVILEGED,
        .dest_privilege = DMA_PRIVILEGE_PRIVILEGED,
        .src_trigger    = { 0 },
        .dest_trigger   = { 0 },
        .auto_restart.enable_auto_restart = 0,
        .auto_restart.infinite_restart = 0,
        .reg_reload_type = DMA_REG_RELOAD_DISABLED,
        .callback = NULL,
        .user_data = NULL
    };

    if (is_tx) {
        config_1d_i2s.config_1d.src_addr = addr;
        config_1d_i2s.config_1d.dest_addr = backend->tx_fifo_addr;
        config_1d_i2s.config_1d.src_x_increment = 1;
        config_1d_i2s.config_1d.dest_x_increment = 0;
    } else {
        config_1d_i2s.config_1d.src_addr = backend->rx_fifo_addr;
        config_1d_i2s.config_1d.dest_addr = addr;
        config_1d_i2s.config_1d.src_x_increment = 0;
        config_1d_i2s.config_1d.dest_x_increment = 1;
    }

    return dma_prepare_transfer(backend->dma_instance, (uint32_t)channel, &config_1d_i2s);
}

static bool i2s_dma_get_trigger_sel(const i2s_dma_mem_backend_t *backend, bool is_tx,
                                    dma_trigger_in_sel_en *sel)
{
    if ((backend == NULL) || (sel == NULL)) {
        return false;
    }

    *sel = is_tx ? backend->tx_trigger_sel : backend->rx_trigger_sel;
    return true;
}

static dma_status_en i2s_dma_config_hw_trigger(const i2s_dma_mem_backend_t *backend,
                                               int channel, bool is_tx)
{
    dma_hw_trigger_config_t hw_cfg = {
        .trig_type  = DMA_TRIG_HW_REQ,
        .mode       = DMA_HW_TRIG_MODE_PERIPHERAL,
        .block_size = 1
    };
    dma_trigger_in_sel_en trig_sel;

    if (!i2s_dma_get_trigger_sel(backend, is_tx, &trig_sel)) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    hw_cfg.trig_in_event = is_tx ? DMA_TRIGGER_DEST : DMA_TRIGGER_SOURCE;
    hw_cfg.trig_in_sel = trig_sel;
    return dma_hw_trig_config(backend->dma_instance, (uint32_t)channel, &hw_cfg);
}

static dma_status_en i2s_dma_start(const i2s_dma_mem_backend_t *backend, int channel)
{
    dma_status_en rc = DMA_OK;

    rc = dma_start_transfer(backend->dma_instance, (uint32_t)channel);
    if (rc != DMA_OK) {
        return rc;
    }

    return rc;
}

/**
 * \brief Return the active DMA channel for the requested direction.
 *
 * \param backend Pointer to DMA backend state.
 * \param is_tx true for TX, false for RX.
 *
 * \return Channel ID or -1 if unavailable.
 */
int i2s_dma_mem_get_channel(void *backend, bool is_tx)
{
    i2s_dma_mem_backend_t *dma_backend = (i2s_dma_mem_backend_t *)backend;

    if (dma_backend == NULL) {
        return -1;
    }

    if (i2s_dma_request_channel(dma_backend, is_tx) != DMA_OK) {
        return -1;
    }
    return is_tx ? dma_backend->rt.tx_channel : dma_backend->rt.rx_channel;
}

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
i2s_status_en i2s_dma_mem_submit(void *backend, int channel, uint32_t addr, uint32_t size)
{
    i2s_dma_mem_backend_t *dma_backend = (i2s_dma_mem_backend_t *)backend;
    dma_status_en rc;
    bool is_tx;

    if (dma_backend == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    if (channel == dma_backend->rt.tx_channel) {
        is_tx = true;
    } else if (channel == dma_backend->rt.rx_channel) {
        is_tx = false;
    } else {
        return I2S_ERROR_INVALID_PARAM;
    }

    rc = i2s_dma_config_channel(dma_backend, channel, is_tx, addr, size);
    if (rc != DMA_OK) {
        return i2s_dma_map_status(rc);
    }

    rc = i2s_dma_config_hw_trigger(dma_backend, channel, is_tx);
    if (rc != DMA_OK) {
        return i2s_dma_map_status(rc);
    }

    rc = i2s_dma_start(dma_backend, channel);

    return i2s_dma_map_status(rc);
}

/**
 * \brief Wait for DMA completion.
 *
 * \param backend Pointer to DMA backend state.
 * \param channel DMA channel identifier.
 * \param timeout_ms Timeout in milliseconds.
 *
 * \return I2S_OK on success, I2S_ERROR_TIMEOUT on timeout, or error code otherwise.
 */
i2s_status_en i2s_dma_mem_wait_complete(void *backend, int channel, int timeout_ms)
{
    i2s_dma_mem_backend_t *dma_backend = (i2s_dma_mem_backend_t *)backend;

    uint32_t status = 0U;
    uint32_t remaining = 0U;
    uint32_t loops;
    dma_status_en rc;

    if ((dma_backend == NULL) || (timeout_ms <= 0)) {
        return I2S_ERROR_INVALID_PARAM;
    }

    loops = (uint32_t)timeout_ms * 100U;
    while (loops-- > 0U) {
        rc = dma_get_status(dma_backend->dma_instance, (uint32_t)channel, &status);
        if (rc != DMA_OK) {
            return i2s_dma_map_status(rc);
        }
        rc = dma_get_remaining_bytes(dma_backend->dma_instance, (uint32_t)channel, &remaining);
        if (rc != DMA_OK) {
            return i2s_dma_map_status(rc);
        }

        if ((status & DMA_STATUS_ERROR) != 0U) {
            return I2S_ERROR_HW_FAULT;
        }
        if (((status & DMA_STATUS_DONE) != 0U) && (remaining == 0U)) {
            return I2S_OK;
        }
        if (((status & DMA_STATUS_BUSY) == 0U) &&
            ((status & DMA_STATUS_WAITING) == 0U) &&
            (remaining == 0U)) {
            return I2S_OK;
        }

        vTaskDelayUs(10);
    }

    return I2S_ERROR_TIMEOUT;
}

/**
 * \brief Clear DMA state for a channel.
 *
 * \param backend Pointer to DMA backend state.
 * \param channel DMA channel identifier.
 *
 * \return I2S_OK on success, error code otherwise.
 */
i2s_status_en i2s_dma_mem_clear(void *backend, int channel)
{
    i2s_dma_mem_backend_t *dma_backend = (i2s_dma_mem_backend_t *)backend;
    dma_status_en rc;

    if (dma_backend == NULL) {
        return I2S_ERROR_INVALID_PARAM;
    }

    rc = dma_abort_transfer(dma_backend->dma_instance, (uint32_t)channel);
    if ((rc != DMA_OK) && (rc != DMA_ERROR_INVALID_CHANNEL)) {
        return i2s_dma_map_status(rc);
    }

    rc = dma_clear_status(dma_backend->dma_instance, (uint32_t)channel,
                          DMA_STATUS_DONE | DMA_STATUS_ERROR |
                          DMA_STATUS_STOPPED | DMA_STATUS_PAUSED);
    if (rc != DMA_OK) {
        return i2s_dma_map_status(rc);
    }

    return I2S_OK;
}

/**
 * \brief Return non-zero when DMA completion is pending for the channel.
 *
 * \param backend Pointer to DMA backend state.
 * \param channel DMA channel identifier.
 *
 * \return Non-zero when pending, zero otherwise.
 */
int i2s_dma_mem_intr_status(void *backend, int channel)
{
    i2s_dma_mem_backend_t *dma_backend = (i2s_dma_mem_backend_t *)backend;
    uint32_t status = 0U;
    if (dma_backend == NULL) {
        return 0;
    }
    if (dma_get_status(dma_backend->dma_instance, (uint32_t)channel, &status) != DMA_OK) {
        return 0;
    }
    return ((status & (DMA_STATUS_DONE | DMA_STATUS_ERROR)) != 0U) ? 1 : 0;
}

#else

/* -------------------------------------------------------------------------- */
/*                       DMA Stub Implementations                             */
/* -------------------------------------------------------------------------- */

i2s_status_en i2s_dma_init(void *backend)
{
    (void)backend;
    return I2S_ERROR_NOT_SUPPORTED;
}

i2s_status_en i2s_dma_free_channel(void *backend)
{
    (void)backend;
    return I2S_ERROR_NOT_SUPPORTED;
}

i2s_status_en i2s_dma_mem_submit(void *backend, int channel, uint32_t addr, uint32_t size)
{
    (void)backend;
    (void)channel;
    (void)addr;
    (void)size;
    return I2S_ERROR_NOT_SUPPORTED;
}

i2s_status_en i2s_dma_mem_wait_complete(void *backend, int channel, int timeout_ms)
{
    (void)backend;
    (void)channel;
    (void)timeout_ms;
    return I2S_ERROR_NOT_SUPPORTED;
}

i2s_status_en i2s_dma_mem_clear(void *backend, int channel)
{
    (void)backend;
    (void)channel;
    return I2S_ERROR_NOT_SUPPORTED;
}

int i2s_dma_mem_get_channel(void *backend, bool is_tx)
{
    (void)backend;
    (void)is_tx;
    return -1;   /* No channel available */
}

int i2s_dma_mem_intr_status(void *backend, int channel)
{
    (void)backend;
    (void)channel;
    return -1;
}

#endif
