/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2026 Synaptics Incorporated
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
 * \file    dmic.c
 *
 * \brief   This file contains API and local functions of the generic DMIC driver.
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <string.h>
#include "dmic.h"

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/

#define BASE_DB                     0.0f
#define BASE_REG                    0x95
#define STEP_DB                     0.5f
#define DMIC_RESET_SETTLE_US        100U
#define DMIC_SAMPLE_BYTES           ((uint32_t)sizeof(uint32_t))

#define DMIC_VALID_CHANNEL(ch)      ((ch) < DMIC_CH_COUNT)
#define DMIC_DMA_CHANNEL_INVALID    (0xFFFFFFFFU)

#if CONFIG_MODULE_DMA_ENABLED
#define DMIC_DMA_MAX_WORDS_PER_XFER     (0xFFFFU)
#define DMIC_DMA_DEFAULT_PERIOD_WORDS   (4096U)
#define DMIC_DMA_MAX_RING_PERIOD_COUNT  (16U)
#define DMIC_DMA_STOP_WAIT_TIMEOUT_US    (100000U)
#define DMIC_DMA_STOP_WAIT_STEP_US       (10U)
#endif

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

#if CONFIG_MODULE_DMA_ENABLED
/**
 * \brief DMIC DMA runtime context.
 *
 * Holds DMA-related runtime information for DMIC operation,
 * including channel allocation details, transfer state,
 * descriptor management, ring-buffer tracking, callback
 * synchronization state, and DMA storage buffers.
 */
typedef struct dmic_dma_ctx_s {
    dma_instance_en instance;
    uint32_t channel;
    bool channel_allocated;
    uint32_t period_words;
    uint32_t period_count;
    uint32_t read_idx;
    uint32_t periods_consumed;
    volatile uint32_t write_count;
    volatile uint32_t callback_active;
    volatile uint32_t last_event;
    volatile bool overflow;
    bool cleanup_pending;
    uint32_t *ring_buf;
    dma_descriptor_handle_t descs[DMIC_DMA_MAX_RING_PERIOD_COUNT];
    uint32_t desc_bufs[DMIC_DMA_MAX_RING_PERIOD_COUNT][DMA_DESCRIPTOR_BIT_COUNT]
                      __attribute__((aligned(32)));
    uint32_t desc_count;
} dmic_dma_ctx_t;
#endif

/**
 * \brief PDM/DMIC runtime context structure.
 *
 * Holds configuration, buffers, and callbacks for a PDM/DMIC instance.
 */
typedef struct dmic_ctx_s {
    dmic_instance_en instance_id;
    DMIC_REG_Type *base_address;
    uint32_t irqn;
    uint32_t clk_id;
    uint32_t clk_freq;
    uint32_t fifo_depth;
    uint32_t fifo_threshold;
    uint32_t clk_div;
    uint32_t decimator;
    dmic_event_cb_t event_cb_func;
    dmic_io_config_t dmic_cfg;
    dmic_channel_config_t adc_chn[DMIC_CH_COUNT];
    uint32_t interrupt_mask;
    bool capture_active;
    uint8_t nb_channel;
    void *user_data;
    const dmic_cutoff_map_t *cutoff_map;
    uint32_t cutoff_map_len;
    const dmicSampleRateMap_t *sr_map;
    uint32_t sr_map_len;
#if CONFIG_MODULE_DMA_ENABLED
    dmic_dma_ctx_t dma;
#endif
} dmic_ctx_t;

/**
 * \brief DMIC instance runtime state information.
 *
 * Holds the current DMIC instance state, including initialization
 * and enable status, buffer and transfer configurations, and
 * channel-specific runtime settings such as FIFO/DMA configuration,
 * volume, gain, and boost parameters.
 */
typedef struct dmic_state_s {
    bool initialized;
    bool enabled;
    dmic_buffer_mode_en buffer_mode;
    dmic_transfer_mode_en transfer_mode[DMIC_CH_COUNT];
    dmic_fifo_config_t fifo_cfg[DMIC_CH_COUNT];
    dmic_dma_config_t dma_cfg[DMIC_CH_COUNT];
} dmic_state_t;

/*******************************************************************************
*                             Variable definitions
*******************************************************************************/

#define DMIC_CTX(id, BASE, IRQn, FIFO_DEPTH, CLK, CUTOFF_MAP, CUTOFF_MAP_LEN, SR_MAP, SR_MAP_LEN) \
    static dmic_ctx_t ctx_##id = {                                              \
        .instance_id      = (id),                                                 \
        .base_address     = (DMIC_REG_Type *)(BASE),                              \
        .irqn             = (IRQn),                                               \
        .fifo_depth       = (FIFO_DEPTH),                                         \
        .clk_id           = (CLK),                                                \
        .event_cb_func    = NULL,                                                 \
        .user_data        = NULL,                                                 \
        .cutoff_map       = (CUTOFF_MAP),                                         \
        .cutoff_map_len   = (CUTOFF_MAP_LEN),                                     \
        .sr_map           = (SR_MAP),                                             \
        .sr_map_len       = (SR_MAP_LEN),                                         \
    };
SOC_DMIC_LIST
#undef DMIC_CTX

static dmic_ctx_t * const dmic_ctx_map[DMIC_INSTANCE_COUNT] = {
    #define DMIC_CTX(id, BASE, IRQn, FIFO_DEPTH, CLK, CUTOFF_MAP, CUTOFF_MAP_LEN, SR_MAP, SR_MAP_LEN) (&ctx_##id),
    SOC_DMIC_LIST
    #undef DMIC_CTX
};

static dmic_state_t dmic_state[DMIC_INSTANCE_COUNT];

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
 * \brief Retrieve the DMIC context for a given instance.
 *
 * This function returns the pointer to the DMIC context structure
 * associated with the specified instance. If the instance is invalid,
 * a NULL pointer is returned.
 *
 * \param instance  DMIC instance identifier.
 *
 * \return Pointer to the DMIC context structure on success,
 *         NULL if the instance is out of range.
 */
__STATIC_INLINE dmic_ctx_t *dmic_get_ctx(dmic_instance_en instance)
{
    if (instance >= DMIC_INSTANCE_COUNT) {
        return NULL;
    }

    return dmic_ctx_map[instance];
}

/**
 * \brief Retrieve the DMIC state for a given instance.
 *
 * This function returns a pointer to the DMIC state structure
 * corresponding to the specified instance. If the instance is
 * invalid, a NULL pointer is returned.
 *
 * \param instance  DMIC instance identifier.
 *
 * \return Pointer to the DMIC state structure on success,
 *         NULL if the instance is out of range.
 */
static dmic_state_t *dmic_get_state(dmic_instance_en instance)
{
    if (instance >= DMIC_INSTANCE_COUNT) {
        return NULL;
    }

    return &dmic_state[instance];
}

/**
 * \brief Validate the DMIC instance and retrieve associated context and state.
 *
 * This function checks whether the given DMIC instance is valid. If valid,
 * it retrieves the corresponding DMIC context and state pointers and returns
 * them via the output parameters.
 *
 * \param instance   DMIC instance identifier.
 * \param ctx_out    Double pointer to store the DMIC context.
 * \param state_out  Double pointer to store the DMIC state.
 *
 * \return Status of the operation:
 *         - DMIC_OK                  : Instance is valid and pointers retrieved
 *         - DMIC_ERROR_INVALID_PARAM : Invalid instance or NULL output pointers
 */
static dmic_status_en dmic_validate_instance(dmic_instance_en instance,
                                            dmic_ctx_t **ctx_out,
                                            dmic_state_t **state_out)
{
    dmic_ctx_t *ctx = dmic_get_ctx(instance);
    dmic_state_t *state = dmic_get_state(instance);

    if ((ctx == NULL) || (state == NULL)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (ctx_out != NULL) {
        *ctx_out = ctx;
    }

    if (state_out != NULL) {
        *state_out = state;
    }

    return DMIC_OK;
}

/**
 * \brief Reset DMIC runtime context and state to default values.
 *
 * This function initializes or clears the runtime context and state
 * structures associated with the DMIC driver. It is typically used
 * during initialization or reconfiguration to ensure a clean and
 * consistent starting state.
 *
 * \param ctx    Pointer to the DMIC context structure.
 * \param state  Pointer to the DMIC state structure.
 *
 * \return void
 */
static void dmic_reset_runtime_defaults(dmic_ctx_t *ctx, dmic_state_t *state)
{
    ctx->clk_freq = 0U;
    ctx->fifo_threshold = 0U;
    ctx->clk_div = 0U;
    ctx->decimator = 0U;
    ctx->interrupt_mask = 0U;
    ctx->capture_active = false;
    ctx->nb_channel = DMIC_CH_0;
#if CONFIG_MODULE_DMA_ENABLED
    ctx->dma.instance               = DMA_0;
    ctx->dma.channel                = DMIC_DMA_CHANNEL_INVALID;
    ctx->dma.write_count         = 0U;
    ctx->dma.callback_active        = 0U;
    ctx->dma.last_event             = 0U;
    ctx->dma.cleanup_pending        = false;
    ctx->dma.channel_allocated      = false;
    ctx->dma.desc_count     = 0U;
    ctx->dma.period_words           = 0U;
    ctx->dma.period_count           = 0U;
    ctx->dma.read_idx = 0U;
    ctx->dma.periods_consumed       = 0U;
    ctx->dma.overflow               = false;
    ctx->dma.ring_buf          = NULL;
#endif
    (void)memset(&ctx->dmic_cfg, 0, sizeof(ctx->dmic_cfg));
    (void)memset(&ctx->adc_chn, 0, sizeof(ctx->adc_chn));

    (void)memset(state, 0, sizeof(*state));
    state->buffer_mode = DMIC_BUFFER_MODE_NONE;
    state->transfer_mode[DMIC_CH_0] = DMIC_TRANSFER_MODE_NONE;
    state->transfer_mode[DMIC_CH_1] = DMIC_TRANSFER_MODE_NONE;
}

#if CONFIG_MODULE_DMA_ENABLED

/**
 * \brief Validate a DMA data-path configuration before it is committed.
 *
 * This helper enforces the public DMA API contract and rejects fields that
 * are not supported by the current DMIC DMA implementation.
 *
 * \param cfg  Pointer to the DMA configuration to validate.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                  : Configuration is valid
 * - DMIC_ERROR_INVALID_PARAM : Configuration violates size/alignment rules
 * - DMIC_ERROR_NOT_SUPPORTED : Configuration requests an unsupported feature
 */
static dmic_status_en dmic_validate_dma_config(const dmic_dma_config_t *cfg)
{
    uintptr_t buffer_addr;
    uint32_t sample_bytes;

    if (cfg == NULL) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    if ((cfg->period_bytes == 0U) || (cfg->buffer_bytes == 0U) ||
        (cfg->frame_bytes == 0U)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    if ((cfg->buffer_bytes < cfg->period_bytes) ||
        ((cfg->buffer_bytes % cfg->period_bytes) != 0U) ||
        (cfg->period_bytes < cfg->frame_bytes) ||
        ((cfg->period_bytes % cfg->frame_bytes) != 0U)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    sample_bytes = DMIC_SAMPLE_BYTES;
    if ((cfg->frame_bytes < sample_bytes) ||
        ((cfg->frame_bytes % sample_bytes) != 0U)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    if (cfg->buffer == NULL) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    buffer_addr = (uintptr_t)cfg->buffer;
    if ((buffer_addr % 64U) != 0U) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    return DMIC_OK;
}

/**
 * \brief   Clean up DMIC DMA resources.
 * \details Releases and resets DMA-related resources associated with the
 *          DMIC context. Frees any allocated descriptors based on the
 *          created count and optionally releases the DMA channel if it
 *          was allocated.
 *
 * \param   ctx Pointer to the DMIC context structure.
 * \param   desc_created_count Number of DMA descriptors created.
 * \param   channel_allocated Flag indicating whether a DMA channel was allocated.
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_dma_cleanup(dmic_ctx_t *ctx,
                                       uint32_t desc_created_count,
                                       bool channel_allocated)
{
    uint32_t i;

    ctx->dma.cleanup_pending = false;
    ctx->dma.channel_allocated = false;
    ctx->dma.desc_count = 0U;
    ctx->dma.period_words = 0U;
    ctx->dma.period_count = 0U;
    ctx->dma.read_idx = 0U;
    ctx->dma.overflow = false;

    for (i = 0U; i < desc_created_count; ++i) {
        (void)dma_free_descriptor(ctx->dma.instance, ctx->dma.descs[i]);
    }

    if (channel_allocated) {
        (void)dma_stop_transfer(ctx->dma.instance, ctx->dma.channel);
        (void)dma_free_channel(ctx->dma.instance, ctx->dma.channel);
        ctx->dma.channel = DMIC_DMA_CHANNEL_INVALID;
    }

    return DMIC_OK;
}

#endif /* CONFIG_MODULE_DMA_ENABLED */

/**
 * \brief Report a DMIC event through the registered callback.
 *
 * Invokes the user-registered event callback with the provided
 * event information if a valid callback is registered.
 *
 * \param ctx      Pointer to the DMIC context structure.
 * \param channel  DMIC channel identifier.
 * \param event    DMIC event type.
 * \param offset   Buffer offset associated with the event.
 * \param size     Data size associated with the event.
 *
 * \return None.
 */
static void dmic_report_event(dmic_ctx_t *ctx,
                              uint8_t channel,
                              dmic_event_en event,
                              uint32_t offset,
                              uint32_t size)
{
    if ((ctx != NULL) && (ctx->event_cb_func != NULL)) {
        ctx->event_cb_func(ctx->instance_id,
                           channel,
                           event,
                           offset,
                           size,
                           ctx->user_data);
    }
}

/**
 * \brief Handle no-data condition during DMIC read operation.
 *
 * Resets buffer availability information and handles timeout
 * behavior when no data is available for reading. Reports a
 * read-not-ready event for non-blocking operation.
 *
 * \param ctx      Pointer to the DMIC context structure.
 * \param buf      Pointer to the buffer context structure.
 * \param timeout  Read timeout value.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK              : No data available in non-blocking mode
 * - DMIC_ERROR_TIMEOUT   : Timeout while waiting for data
 */
static dmic_status_en dmic_handle_no_data(dmic_ctx_t *ctx,
                                          dmic_buffer_context_t *buf,
                                          int32_t timeout)
{
    buf->offset_bytes = 0U;
    buf->available_bytes = 0U;

    if (timeout == 0) {
        if (ctx != NULL) {
            dmic_report_event(ctx, buf->channel, DMIC_EVENT_READ_NOT_READY, 0U, 0U);
        }
        return DMIC_OK;
    }

    return DMIC_ERROR_TIMEOUT;
}

/**
 * \brief Check for DMIC RX FIFO overflow condition.
 *
 * Reads the RX FIFO status register and checks whether an overflow
 * condition has occurred for the specified channel. Reports an
 * overflow event if detected.
 *
 * \param ctx      Pointer to the DMIC context structure.
 * \param channel  DMIC channel identifier.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                  : No overflow detected
 * - DMIC_ERROR_INVALID_PARAM : Invalid context or channel
 * - DMIC_ERROR_OVERFLOW      : RX FIFO overflow detected
 */
static dmic_status_en dmic_check_fifo_overflow(dmic_ctx_t *ctx,
                                               uint8_t channel)
{
    uint32_t status;
    uint32_t overflow_mask;

    if ((ctx == NULL) || !DMIC_VALID_CHANNEL(channel)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    status = RX_FIFO_STA(ctx->base_address);
    overflow_mask =
        DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_OVR_FLO_SET(1U << channel);

    if ((status & overflow_mask) != 0U) {
        dmic_report_event(ctx, channel, DMIC_EVENT_OVERFLOW, 0U, 0U);
        return DMIC_ERROR_OVERFLOW;
    }

    return DMIC_OK;
}

#if CONFIG_MODULE_DMA_ENABLED

/**
 * \brief Perform pending DMIC DMA cleanup operations.
 *
 * Invokes DMA cleanup if a cleanup request is pending in the
 * DMIC DMA context.
 *
 * \param ctx Pointer to the DMIC context structure.
 *
 * \return None.
 */
static void dmic_dma_service_cleanup(dmic_ctx_t *ctx)
{
    if (ctx->dma.cleanup_pending) {
        (void)dmic_dma_cleanup(ctx, ctx->dma.desc_count,
                               ctx->dma.channel_allocated);
    }
}

/**
 * \brief Wait for the DMIC DMA channel to become idle.
 *
 * Polls the DMA channel status until the transfer completes or
 * the timeout expires. Waits for any active DMA callback execution
 * to finish before checking DMA channel status.
 *
 * \param ctx Pointer to the DMIC context structure.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                  : DMA channel became idle
 * - DMIC_ERROR_INVALID_PARAM : Invalid context pointer
 * - DMIC_ERROR_DMA_FAILED    : Failed to retrieve DMA status
 * - DMIC_ERROR_TIMEOUT       : Timeout while waiting for channel idle
 */
static dmic_status_en dmic_dma_wait_channel_idle(const dmic_ctx_t *ctx)
{
    uint32_t waited_us = 0U;
    uint32_t dma_status = 0U;
    dma_status_en rc;

    if (ctx == NULL) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    while (waited_us < DMIC_DMA_STOP_WAIT_TIMEOUT_US) {
        if (ctx->dma.callback_active != 0U) {
            (void)timer_wait_us(DMIC_DMA_STOP_WAIT_STEP_US);
            waited_us += DMIC_DMA_STOP_WAIT_STEP_US;
            continue;
        }

        rc = dma_get_status(ctx->dma.instance, ctx->dma.channel, &dma_status);
        if (rc != DMA_OK) {
            return DMIC_ERROR_DMA_FAILED;
        }

        if ((dma_status & ((uint32_t)DMA_STATUS_BUSY |
                           (uint32_t)DMA_STATUS_WAITING)) == 0U) {
            return DMIC_OK;
        }

        (void)timer_wait_us(DMIC_DMA_STOP_WAIT_STEP_US);
        waited_us += DMIC_DMA_STOP_WAIT_STEP_US;
    }

    return DMIC_ERROR_TIMEOUT;
}

/**
 * \brief Stop an active DMIC DMA transfer.
 *
 * Stops the DMA transfer associated with the configured DMIC DMA
 * channel if the context and channel are valid.
 *
 * \param ctx Pointer to the DMIC context structure.
 *
 * \return None.
 */
static void dmic_dma_stop_transfer(dmic_ctx_t *ctx)
{
    if ((ctx != NULL) &&
        (ctx->dma.channel != DMIC_DMA_CHANNEL_INVALID)) {
        (void)dma_stop_transfer(ctx->dma.instance, ctx->dma.channel);
    }
}

/**
 * \brief Release DMA resources associated with the DMIC instance.
 *
 * Frees allocated DMA descriptors and releases the DMA channel.
 * Resets DMA-related runtime state and internal context fields
 * to their default values.
 *
 * \param ctx Pointer to the DMIC context structure.
 *
 * \return None.
 */
static void dmic_dma_release(dmic_ctx_t *ctx)
{
    uint32_t i;

    if (ctx == NULL) {
        return;
    }

    for (i = 0U; i < ctx->dma.desc_count; ++i) {
        (void)dma_free_descriptor(ctx->dma.instance, ctx->dma.descs[i]);
    }

    if (ctx->dma.channel_allocated) {
        (void)dma_free_channel(ctx->dma.instance, ctx->dma.channel);
    }

    ctx->dma.channel = DMIC_DMA_CHANNEL_INVALID;
    ctx->dma.channel_allocated = false;
    ctx->dma.desc_count = 0U;
    ctx->dma.period_words = 0U;
    ctx->dma.period_count = 0U;
    ctx->dma.read_idx = 0U;
    ctx->dma.cleanup_pending = false;
    ctx->dma.ring_buf = NULL;
}

/**
 * \brief Handle DMA period-complete and error callbacks for DMIC transfers.
 *
 * \param instance   DMA controller instance invoking the callback.
 * \param channel    DMA channel number associated with the transfer.
 * \param event      DMA event/status bitmask.
 * \param user_data  Pointer to the owning \ref dmic_ctx_t.
 */
static void dmic_dma_period_callback(dma_instance_en instance, uint32_t channel,
                                     uint32_t event, void *user_data)
{
    dmic_ctx_t *ctx = (dmic_ctx_t *)user_data;
    uint32_t period_idx;
    uint32_t period_bytes;
    uint32_t pending_periods;
    uint32_t offset;

    (void)instance;
    (void)channel;

    if (ctx == NULL) {
        return;
    }
    ++ctx->dma.callback_active;

    ctx->dma.last_event = event;

    if ((event & DMA_STATUS_ERROR) != 0U) {
        ctx->dma.cleanup_pending = true;
        dmic_report_event(ctx, ctx->nb_channel, DMIC_EVENT_ERROR, 0U, 0U);
        goto callback_exit;
    }

    if ((event & DMA_STATUS_DONE) == 0U) {
        goto callback_exit;
    }

    if ((ctx->dma.period_count == 0U) || (ctx->dma.period_words == 0U)) {
        goto callback_exit;
    }

    period_idx = ctx->dma.write_count % ctx->dma.period_count;
    period_bytes = ctx->dma.period_words * DMIC_SAMPLE_BYTES;
    offset = period_idx * period_bytes;
    ++ctx->dma.write_count;

    pending_periods = ctx->dma.write_count - ctx->dma.periods_consumed;
    if (pending_periods > ctx->dma.period_count) {
        ctx->dma.overflow = true;
        dmic_report_event(ctx, ctx->nb_channel, DMIC_EVENT_OVERFLOW, 0U, 0U);
        goto callback_exit;
    }

    dmic_report_event(ctx, ctx->nb_channel, DMIC_EVENT_READ_COMPLETE, offset,
                      period_bytes);

callback_exit:
    --ctx->dma.callback_active;
}

/**
 * \brief Return the DMA period size in 32-bit words.
 *
 * \param cfg  Pointer to the DMA configuration structure.
 *
 * \return Configured DMA period size in words, or the driver default if the
 *         configuration is NULL or invalid.
 */
static uint32_t dmic_dma_period_words(const dmic_dma_config_t *cfg)
{
    if (cfg != NULL) {
        uint32_t sample_bytes = DMIC_SAMPLE_BYTES;
        if ((cfg->period_bytes >= sample_bytes) &&
            ((cfg->period_bytes % sample_bytes) == 0U)) {
            return cfg->period_bytes / sample_bytes;
        }
    }

    return DMIC_DMA_DEFAULT_PERIOD_WORDS;
}

/**
 * \brief   Get number of DMA periods from configuration.
 * \details Computes the total number of DMA periods based on the
 *          provided DMA configuration parameters.
 *
 * \param   cfg Pointer to DMIC DMA configuration structure.
 *
 * \return  Number of DMA periods derived from the configuration.
 */
static uint32_t dmic_dma_period_count(const dmic_dma_config_t *cfg)
{
    if ((cfg != NULL) && (cfg->period_bytes != 0U) &&
        (cfg->buffer_bytes >= cfg->period_bytes) &&
        ((cfg->buffer_bytes % cfg->period_bytes) == 0U)) {
        return cfg->buffer_bytes / cfg->period_bytes;
    }

    return DMIC_DMA_MAX_RING_PERIOD_COUNT;
}

/**
 * \brief   Request a DMA channel for DMIC operation.
 * \details Attempts to allocate a DMA channel for the given DMIC context
 *          and configures channel attributes if provided. Updates the
 *          allocation status flag based on the result.
 *
 * \param   ctx Pointer to the DMIC context structure.
 * \param   attr Pointer to DMA channel attributes (optional, can be NULL).
 * \param   channel_allocated Pointer to flag indicating whether a channel
 *          was successfully allocated (must not be NULL).
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_dma_request_channel(dmic_ctx_t *ctx,
                                               dma_channel_attr_t *attr,
                                               bool *channel_allocated)
{
    dma_status_en rc = DMA_OK;

    attr->is_free = true;
    attr->required_fifo_depth = DMA_CHANNEL_FIFO_DEPTH_ANY;
    attr->security = DMA_SECURITY_NON_SECURE;
    attr->privilege = DMA_PRIVILEGE_UNPRIVILEGED;

    rc = dma_peripheral_channel_request(ctx->dma.instance, &ctx->dma.channel,
                                        attr, DMA_PERIPH_PDM,
                                        (uint32_t)ctx->instance_id, false);
    if (rc != DMA_OK) {
        return DMIC_ERROR_DMA_FAILED;
    }
    *channel_allocated = true;

    return DMIC_OK;
}

/**
 * \brief   Configure DMA source trigger for DMIC.
 * \details Retrieves and programs the DMA trigger selection corresponding
 *          to the DMIC peripheral into the DMA controller. Ensures that
 *          DMA transfers are initiated based on the correct hardware trigger.
 *
 * \param   ctx Pointer to the DMIC context structure.
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_dma_config_source_trigger(dmic_ctx_t *ctx)
{
    dma_status_en rc = DMA_OK;
    dma_hw_trigger_config_t hw_trig_cfg = {0};
    dma_trigger_in_sel_en trig_sel;

    hw_trig_cfg.trig_in_event = DMA_TRIGGER_SOURCE;
    hw_trig_cfg.trig_type = DMA_TRIG_HW_REQ;
    hw_trig_cfg.mode = DMA_HW_TRIG_MODE_PERIPHERAL;
    hw_trig_cfg.block_size = 0U;
    rc = dma_peripheral_get_trigger_sel(ctx->dma.instance, DMA_PERIPH_PDM,
                                        (uint32_t)ctx->instance_id, false, &trig_sel);
    if (rc != DMA_OK) {
        return DMIC_ERROR_DMA_FAILED;
    }
    hw_trig_cfg.trig_in_sel = trig_sel;

    rc = dma_hw_trig_config(ctx->dma.instance, ctx->dma.channel, &hw_trig_cfg);
    if (rc != DMA_OK) {
        return DMIC_ERROR_DMA_FAILED;
    }

    return DMIC_OK;
}

/**
 * \brief   Prepare DMA ring buffer state for DMIC transfers.
 * \details Initializes and configures the internal DMA ring buffer
 *          state in the DMIC context. Sets up buffer pointers,
 *          period configuration, transfer size, and mode flags
 *          required for cyclic DMA operation.
 *
 * \param   ctx Pointer to the DMIC context structure.
 * \param   ring_buf Pointer to the DMA ring buffer.
 * \param   period_words Number of words per DMA period.
 * \param   period_count Total number of periods in the ring.
 * \param   ring_words Total number of words in the ring buffer.
 * \param   word_count Total number of words to be processed.
 * \param   async_mode Flag indicating asynchronous (non-blocking) mode.
 * \param   channel_allocated Flag indicating whether DMA channel is allocated.
 *
 * \return  None.
 */
static void dmic_dma_prepare_ring_state(dmic_ctx_t *ctx,
                uint32_t *ring_buf, uint32_t period_words,
                uint32_t period_count, uint32_t ring_words,
                uint32_t word_count, bool async_mode,
                bool channel_allocated)
{
    ctx->dma.write_count = 0U;
    ctx->dma.last_event = 0U;
    (void)async_mode;
    (void)word_count;
    ctx->dma.channel_allocated = channel_allocated;
    ctx->dma.desc_count = 0U;
    ctx->dma.period_words = period_words;
    ctx->dma.period_count = period_count;
    ctx->dma.read_idx = 0U;
    ctx->dma.periods_consumed = 0U;
    ctx->dma.overflow = false;
    ctx->dma.ring_buf = ring_buf;

    (void)memset(ring_buf, 0, ring_words * DMIC_SAMPLE_BYTES);
}

/**
 * \brief   Create DMA ring descriptors for DMIC transfer.
 * \details Allocates and initializes a set of DMA descriptors arranged
 *          in a ring (cyclic) structure for continuous data transfer.
 *          Each descriptor corresponds to one period of data and is
 *          configured based on the selected buffer mode and channel.
 *          The total number of descriptors created is returned.
 *
 * \param   ctx Pointer to the DMIC context structure.
 * \param   period_words Number of words per DMA period.
 * \param   period_count Total number of periods in the ring.
 * \param   buffer_mode Buffer mode configuration (e.g., circular/linear).
 * \param   channel DMA channel index used for the transfer.
 * \param   desc_created_count Pointer to store number of descriptors created
 *          (must not be NULL).
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_dma_create_ring_descriptors(dmic_ctx_t *ctx,
                                                       uint32_t period_words,
                                                       uint32_t period_count,
                                                       dmic_buffer_mode_en buffer_mode,
                                                       uint8_t channel,
                                                       uint32_t *desc_created_count)
{
    dma_status_en rc = DMA_OK;
    dma_channel_config_t dma_cfg = {0};
    dma_trigger_in_sel_en trig_sel;
    uint32_t src_addr_offset;
    uint32_t i;

    if (buffer_mode == DMIC_BUFFER_MODE_INTERLEAVED) {
        src_addr_offset = DMIC_S_RX_FIFO_DAT_INTLEA_OFFSET;
    } else if (channel == DMIC_CH_0) {
        src_addr_offset = DMIC_S_RX_FIFO_DAT_CH0_OFFSET;
    } else {
        src_addr_offset = DMIC_S_RX_FIFO_DAT_CH1_OFFSET;
    }

    rc = dma_peripheral_get_trigger_sel(ctx->dma.instance, DMA_PERIPH_PDM,
                                        (uint32_t)ctx->instance_id, false, &trig_sel);
    if (rc != DMA_OK) {
        return DMIC_ERROR_DMA_FAILED;
    }

    for (i = 0U; i < period_count; ++i) {
        uint32_t chunk_dest_addr = (uint32_t)&ctx->dma.ring_buf[i * period_words];

        ctx->dma.descs[i] = ctx->dma.desc_bufs[i];
        (void)memset(&dma_cfg, 0, sizeof(dma_cfg));
        dma_cfg.mode = DMA_TRANSFER_MODE_1D;
        dma_cfg.config_1d.x_type = DMA_OP_CONTINUE;
        dma_cfg.config_1d.src_addr = (uint32_t)ctx->base_address + src_addr_offset;
        dma_cfg.config_1d.dest_addr = chunk_dest_addr;
        dma_cfg.config_1d.transfer_size = period_words;
        dma_cfg.config_1d.unit_size = DMA_UNIT_SIZE_4BYTES;
        dma_cfg.config_1d.src_burst_size = DMA_BURST_SIZE_1;
        dma_cfg.config_1d.dest_burst_size = DMA_BURST_SIZE_1;
        dma_cfg.config_1d.src_x_increment = 0;
        dma_cfg.config_1d.dest_x_increment = 1;
        dma_cfg.priority = 0U;
        dma_cfg.src_security = DMA_SECURITY_NON_SECURE;
        dma_cfg.dest_security = DMA_SECURITY_NON_SECURE;
        dma_cfg.src_privilege = DMA_PRIVILEGE_UNPRIVILEGED;
        dma_cfg.dest_privilege = DMA_PRIVILEGE_UNPRIVILEGED;
        dma_cfg.reg_reload_type = DMA_REG_RELOAD_DISABLED;
        dma_cfg.auto_restart.enable_auto_restart = false;
        dma_cfg.auto_restart.infinite_restart = false;
        dma_cfg.auto_restart.restart_count = 0U;
        dma_cfg.callback = dmic_dma_period_callback;
        dma_cfg.user_data = ctx;

        rc = dma_create_descriptor(ctx->dma.instance, ctx->dma.channel, &dma_cfg,
                                   &ctx->dma.descs[i]);
        if (rc != DMA_OK) {
            return DMIC_ERROR_DMA_FAILED;
        }

        ++(*desc_created_count);
        ctx->dma.desc_count = *desc_created_count;
    }

    return DMIC_OK;
}

/**
 * \brief   Link DMA ring descriptors for cyclic operation.
 * \details Connects the previously created DMA descriptors into a circular
 *          (ring) structure so that the DMA engine can continuously cycle
 *          through the buffer without interruption.
 *
 * \param   ctx Pointer to the DMIC context structure.
 * \param   period_count Number of descriptors (periods) to link.
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_dma_link_ring_descriptors(dmic_ctx_t *ctx,
                                                     uint32_t period_count)
{
    dma_status_en rc = DMA_OK;
    uint32_t i;

    for (i = 0U; i + 1U < period_count; ++i) {
        rc = dma_link_descriptors(ctx->dma.instance, ctx->dma.descs[i],
                                  ctx->dma.descs[i + 1U]);
        if (rc != DMA_OK) {
            return DMIC_ERROR_DMA_FAILED;
        }
    }

    rc = dma_link_descriptors(ctx->dma.instance,
                              ctx->dma.descs[period_count - 1U],
                              ctx->dma.descs[0]);
    if (rc != DMA_OK) {
        return DMIC_ERROR_DMA_FAILED;
    }

    return DMIC_OK;
}

/**
 * \brief   Start DMA transfer using ring descriptors.
 * \details Programs the DMA engine with the base address of the
 *          descriptor ring and initiates the cyclic transfer.
 *          This enables continuous data movement based on the
 *          previously configured ring descriptors.
 *
 * \param   ctx Pointer to the DMIC context structure.
 * \param   base_address Base address of the first DMA descriptor.
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_dma_start_ring(dmic_ctx_t *ctx,
                                          uint32_t base_address)
{
    dma_status_en rc = DMA_OK;

    (void)dma_clear_status(ctx->dma.instance, ctx->dma.channel,
                           DMA_DMACH_CH_STATUS__STAT_DONE_MASK |
                           DMA_DMACH_CH_STATUS__STAT_ERR_MASK);
    rc = dma_enable_int(ctx->dma.instance, ctx->dma.channel, DMA_INT_DONE_MASK);
    if (rc != DMA_OK) {
        return DMIC_ERROR_DMA_FAILED;
    }

    DMA_CH_AUTOCFG(base_address, ctx->dma.channel) = 0U;
    (void)dma_peripheral_unmask_request(ctx->dma.instance, ctx->dma.channel, false);
    rc = dma_start_descriptor_chain(ctx->dma.instance, ctx->dma.channel,
                                    &ctx->dma.descs[0]);
    if (rc != DMA_OK) {
        return DMIC_ERROR_DMA_FAILED;
    }

    return DMIC_OK;
}

/**
 * \brief   Start DMIC DMA data transfer.
 * \details Configures and initiates a DMA transfer for DMIC data capture
 *          using the specified channel and sample count. Supports both
 *          synchronous (blocking) and asynchronous (non-blocking) modes
 *          based on the provided flag.
 *
 * \param   ctx Pointer to the DMIC context structure.
 * \param   state Pointer to the DMIC state structure.
 * \param   channel DMA channel index to be used for transfer.
 * \param   sample_count Number of samples to be transferred.
 * \param   async_mode Flag indicating transfer mode (true = non-blocking,
 *          false = blocking).
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_dma_start_transfer(dmic_ctx_t *ctx,
                                              dmic_state_t *state,
                                              uint8_t channel,
                                              uint32_t sample_count,
                                              bool async_mode)
{
    const dmic_dma_config_t *cfg = &state->dma_cfg[channel];
    dmic_status_en dmic_rc = DMIC_OK;
    dma_status_en rc = DMA_OK;
    dma_channel_attr_t attr = {0};
    uint32_t desc_created_count = 0U;
    uint32_t period_words;
    uint32_t period_count;
    uint32_t ring_words;
    uint32_t *ring_buf;
    bool channel_allocated = false;

    dmic_dma_service_cleanup(ctx);

    period_words = dmic_dma_period_words(cfg);
    period_count = dmic_dma_period_count(cfg);
    ring_words = period_words * period_count;
    ring_buf = (uint32_t *)cfg->buffer;

    if ((period_words == 0U) || (period_words > DMIC_DMA_MAX_WORDS_PER_XFER) ||
        (period_count == 0U) || (period_count > DMIC_DMA_MAX_RING_PERIOD_COUNT)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    rc = dma_init(ctx->dma.instance);
    if ((rc != DMA_OK) && (rc != DMA_ERROR_ALREADY_INITIALIZED)) {
        return DMIC_ERROR_DMA_FAILED;
    }

    dmic_rc = dmic_dma_request_channel(ctx, &attr, &channel_allocated);
    if (dmic_rc != DMIC_OK) {
        return dmic_rc;
    }

    dmic_dma_prepare_ring_state(ctx, ring_buf, period_words, period_count, ring_words,
                                sample_count, async_mode, channel_allocated);

    dmic_rc = dmic_dma_config_source_trigger(ctx);
    if (dmic_rc != DMIC_OK) {
        (void)dmic_dma_cleanup(ctx, desc_created_count, channel_allocated);
        return dmic_rc;
    }

    dmic_rc = dmic_dma_create_ring_descriptors(ctx, period_words, period_count,
                                               state->buffer_mode, channel,
                                               &desc_created_count);
    if (dmic_rc != DMIC_OK) {
        (void)dmic_dma_cleanup(ctx, desc_created_count, channel_allocated);
        return dmic_rc;
    }

    dmic_rc = dmic_dma_link_ring_descriptors(ctx, period_count);
    if (dmic_rc != DMIC_OK) {
        (void)dmic_dma_cleanup(ctx, desc_created_count, channel_allocated);
        return dmic_rc;
    }

    dmic_rc = dmic_dma_start_ring(ctx, attr.base_address);
    if (dmic_rc != DMIC_OK) {
        (void)dmic_dma_cleanup(ctx, desc_created_count, channel_allocated);
        return dmic_rc;
    }

    return DMIC_OK;
}

/**
 * \brief   Read DMIC data using DMA.
 * \details Retrieves captured audio samples from the DMA buffer into the
 *          provided buffer context. Handles transfer completion and timeout
 *          conditions based on the specified timeout value.
 *
 * \param   ctx Pointer to the DMIC context structure.
 * \param   state Pointer to the DMIC state structure.
 * \param   buf Pointer to buffer context to store/read data.
 * \param   timeout Timeout value for the read operation (in ticks or ms
 *          depending on implementation).
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success, timeout, or failure.
 */
static dmic_status_en dmic_dma_read(dmic_ctx_t *ctx,
                                    dmic_state_t *state,
                                    dmic_buffer_context_t *buf,
                                    int32_t timeout)
{
    uint32_t period_idx;
    uint32_t period_bytes;
    uint32_t pending;
    uint8_t *ring;
    bool wait_forever;

    dmic_dma_service_cleanup(ctx);
    if ((ctx == NULL) || (state == NULL) || (buf == NULL)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    if (state->transfer_mode[buf->channel] != DMIC_TRANSFER_MODE_DMA) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    if ((ctx->dma.period_count == 0U) || (ctx->dma.period_words == 0U) ||
        (ctx->dma.ring_buf == NULL)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    ring = (uint8_t *)ctx->dma.ring_buf;
    if (buf->buffer != ring) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    period_bytes = ctx->dma.period_words * DMIC_SAMPLE_BYTES;
    if (buf->buffer_size < period_bytes) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    wait_forever = (timeout < 0);
    buf->offset_bytes = 0U;
    buf->available_bytes = 0U;

    do {
        if ((ctx->dma.last_event & DMA_STATUS_ERROR) != 0U) {
            return DMIC_ERROR_DMA_FAILED;
        }

        if (ctx->dma.overflow) {
            ctx->dma.overflow = false;
            return DMIC_ERROR_OVERFLOW;
        }

        pending = ctx->dma.write_count - ctx->dma.periods_consumed;
        if (pending > 0U) {
            break;
        }

        if (timeout == 0) {
            return DMIC_OK;
        }

        if (!wait_forever && timeout > 0) {
            (void)timer_wait_us(1000U);
            --timeout;
            if (timeout == 0) {
                return DMIC_ERROR_TIMEOUT;
            }
        } else if (wait_forever) {
            (void)timer_wait_us(1000U);
        }
    } while (1);

    period_idx = ctx->dma.read_idx;
    buf->offset_bytes = period_idx * period_bytes;
    buf->available_bytes = period_bytes;
    ctx->dma.read_idx =
        (period_idx + 1U) % ctx->dma.period_count;
    ++ctx->dma.periods_consumed;

    return DMIC_OK;
}
#endif

/**
 * \brief Converts the decibel value to Hex represenattion
 * \param db_level Volume in db
 * \return Corresponding Hex value
 */
__STATIC_INLINE uint8_t dmic_db_to_hex(float db_level)
{
    int steps = (int)((db_level - BASE_DB) / STEP_DB);
    int reg_value = BASE_REG + steps;

    /* Clamp to valid range */
    if (reg_value < 0x00) {
        reg_value = 0x00;
    }
    if (reg_value > 0xFF) {
        reg_value = 0xFF;
    }

    return (uint8_t)reg_value;
}

/**
 * \brief Delay execution for an approximate number of microseconds.
 *
 * \param n  Delay interval in microseconds.
 */
static void dmic_delay_us(uint32_t n)
{
    volatile uint32_t delay;
    uint32_t cycles;

    cycles = n * 4;
    for (delay = 0; delay < cycles; ++delay) {
        __asm volatile ("nop");
    }
}

/**
 * \brief   Configure PDM source selection for a DMIC instance.
 * \details Selects the PDM input source and master configuration for the
 *          specified DMIC instance. This controls whether the DMIC operates
 *          as a PDM master/slave and selects the SoC PDM interface.
 *
 * \param   instance DMIC instance identifier.
 * \param   pdm_master PDM master mode flag (non-zero = master, zero = slave).
 * \param   soc_pdm_sel SoC PDM interface selection.
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_sel(dmic_instance_en instance, uint8_t pdm_master,
                               uint8_t soc_pdm_sel)
{
    dmic_ctx_t *ctx = dmic_get_ctx(instance);
    uint32_t reg_val;

    if (ctx == NULL) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if ((pdm_master > 1U) || (soc_pdm_sel > 1U)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    reg_val = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_DMIC_CTRL_OFFSET);
    reg_val &= GLOBAL_PERIF_DMIC_CTRL__DM_CLK_MSTR_CLEAR;
    reg_val |= GLOBAL_PERIF_DMIC_CTRL__DM_CLK_MSTR_SET(pdm_master);
    reg_val &= GLOBAL_PERIF_DMIC_CTRL__ASOC_DM0_SEL_CLEAR;
    reg_val |= GLOBAL_PERIF_DMIC_CTRL__ASOC_DM0_SEL_SET(soc_pdm_sel);
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_DMIC_CTRL_OFFSET, reg_val);

    return DMIC_OK;
}

/**
 * \brief   Control mute state for a DMIC instance.
 * \details Enables or disables the mute functionality for the specified
 *          DMIC instance based on the provided flag. When muted, audio
 *          capture output is suppressed.
 *
 * \param   instance DMIC instance identifier.
 * \param   mute Mute control flag (non-zero to enable mute, zero to disable).
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_mute(dmic_instance_en instance, uint8_t mute)
{
    dmic_ctx_t *ctx = dmic_get_ctx(instance);
    uint32_t reg_val;

    if (ctx == NULL) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (mute > 1U) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    reg_val = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_DMIC_MUTE_CTRL_OFFSET);
    reg_val &= GLOBAL_PERIF_DMIC_MUTE_CTRL__SW_MUTE_CLEAR;
    reg_val |= GLOBAL_PERIF_DMIC_MUTE_CTRL__SW_MUTE_SET(mute);
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_DMIC_MUTE_CTRL_OFFSET, reg_val);

    return DMIC_OK;
}

/**
 * \brief   Reset the DMIC interface.
 * \details Performs a reset of the DMIC interface logic to bring it
 *          to a known default state. Typically used during
 *          initialization or recovery to clear previous configurations.
 *
 * \param   ctx Pointer to the DMIC context structure.
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_intf_reset(dmic_ctx_t *ctx)
{
    uint32_t rst_ctrl;

    if (ctx == NULL) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    rst_ctrl = ADC_RST_CTRL0(ctx->base_address);
    rst_ctrl |= DMIC_S_ADC_RST_CTRL0__O_DMIC_SOFT_RST_SET(1U);
    ADC_RST_CTRL0(ctx->base_address) = rst_ctrl;

    dmic_delay_us(DMIC_RESET_SETTLE_US);

    rst_ctrl &= DMIC_S_ADC_RST_CTRL0__O_DMIC_SOFT_RST_CLEAR;
    ADC_RST_CTRL0(ctx->base_address) = rst_ctrl;

    return DMIC_OK;
}

/**
 * \brief   Reset the DMIC ADC for a specific channel.
 * \details Performs a reset of the ADC path associated with the given
 *          DMIC channel to bring it to a known state. Typically used
 *          during reconfiguration or error recovery.
 *
 * \param   ctx Pointer to the DMIC context structure.
 * \param   channel DMIC channel identifier.
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_adc_reset(dmic_ctx_t *ctx, uint8_t channel)
{
    uint32_t rst_ctrl;

    if (ctx == NULL) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (channel >= DMIC_CH_COUNT) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    rst_ctrl = ADC_RST_CTRL0(ctx->base_address);
    rst_ctrl |= DMIC_S_ADC_RST_CTRL0__O_ADC_CH_SOFT_RST_SET(1U << channel);
    ADC_RST_CTRL0(ctx->base_address) = rst_ctrl;

    dmic_delay_us(DMIC_RESET_SETTLE_US);

    rst_ctrl &= ~DMIC_S_ADC_RST_CTRL0__O_ADC_CH_SOFT_RST_SET(1U << channel);
    ADC_RST_CTRL0(ctx->base_address) = rst_ctrl;

    return DMIC_OK;
}

/**
 * \brief Execute the DMIC hardware reset sequence for an initialized context.
 *
 * This helper performs the global, interface, and per-channel ADC reset steps
 * used both during first-time initialization and explicit driver reset.
 *
 * \param ctx  Pointer to the DMIC runtime context.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK    : Reset sequence completed successfully
 * - DMIC_ERROR : One of the reset stages failed
 */
static dmic_status_en dmic_hw_reset_sequence(dmic_ctx_t *ctx)
{
    if (dmic_global_reset() != 0) {
        return DMIC_ERROR;
    }

    if (dmic_intf_reset(ctx) != DMIC_OK) {
        return DMIC_ERROR;
    }

    if (dmic_adc_reset(ctx, DMIC_CH_0) != DMIC_OK) {
        return DMIC_ERROR;
    }

    if (dmic_adc_reset(ctx, DMIC_CH_1) != DMIC_OK) {
        return DMIC_ERROR;
    }

    return DMIC_OK;
}

/**
 * \brief   Find filter coefficients for the given DMIC configuration.
 * \details Determines appropriate filter coefficients based on the
 *          requested sample rate and cutoff frequency. The coefficients
 *          are returned via output parameters.
 *
 * \param   ctx Pointer to the DMIC context structure.
 * \param   sample_rate_hz Desired sample rate in Hz.
 * \param   cutoff_freq_hz Desired cutoff frequency.
 * \param   k1 Pointer to store coefficient K1 (must not be NULL).
 * \param   k2 Pointer to store coefficient K2 (must not be NULL).
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_find_filter_coefficients(dmic_ctx_t *ctx,
                                                    uint32_t sample_rate_hz,
                                                    dmic_cutoff_freq_t cutoff_freq_hz,
                                                    uint8_t *k1,
                                                    uint8_t *k2)
{
    uint32_t i;

    if ((ctx == NULL) || (k1 == NULL) || (k2 == NULL) || (ctx->cutoff_map == NULL)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    for (i = 0U; i < ctx->cutoff_map_len; ++i) {
        if ((ctx->cutoff_map[i].sample_rate_hz == sample_rate_hz) &&
            ((uint32_t)ctx->cutoff_map[i].cutoff_freq_hz == cutoff_freq_hz)) {
            *k1 = ctx->cutoff_map[i].coef_a;
            *k2 = ctx->cutoff_map[i].coef_b;
            return DMIC_OK;
        }
    }

    return DMIC_ERROR_INVALID_PARAM;
}

/**
 * \brief   Find matching DMIC configuration from sample rate map.
 * \details Searches the configuration map to find an entry that matches
 *          the given input clock frequency, desired sample frequency,
 *          and PDM clock frequency. Returns the corresponding configuration
 *          if a match is found.
 *
 * \param   ctx Pointer to the DMIC context structure.
 * \param   input_freq Input clock frequency in Hz.
 * \param   desired_sample_freq Desired output sample rate in Hz.
 * \param   desired_pdm_clk_hz Desired PDM clock frequency in Hz.
 *
 * \return  Pointer to matching configuration entry if found,
 *          NULL otherwise.
 */
static const dmicSampleRateMap_t *dmic_find_config_from_map(dmic_ctx_t *ctx,
                                                            uint32_t input_freq,
                                                            uint32_t desired_sample_freq,
                                                            uint32_t desired_pdm_clk_hz)
{
    const dmicSampleRateMap_t *best_match = NULL;
    const dmicSampleRateMap_t *entry;
    uint32_t i;

    if ((ctx == NULL) || (ctx->sr_map == NULL)) {
        return NULL;
    }

    for (i = 0U; i < ctx->sr_map_len; ++i) {
        entry = &ctx->sr_map[i];

        if ((entry->input_dmic_freq_hz == input_freq) &&
            (entry->sample_freq_hz == desired_sample_freq)) {
            if ((desired_pdm_clk_hz != 0U) &&
                (entry->derived_dmic_freq_hz != desired_pdm_clk_hz)) {
                continue;
            }

            if (entry->clk_divider == 1U) {
                best_match = entry;
                break;
            } else if (best_match == NULL) {
                best_match = entry;
            }
        }
    }

    return best_match;
}

/**
 * \brief   Set DMIC FIFO threshold level.
 * \details Configures the FIFO threshold level used to trigger
 *          data handling (e.g., interrupt or DMA request) when
 *          the FIFO reaches the specified level.
 *
 * \param   ctx Pointer to the DMIC context structure.
 * \param   fifo_threshold_level FIFO threshold level to be configured.
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_set_fifo_threshold_level(dmic_ctx_t *ctx, uint16_t fifo_threshold_level)
{
    uint32_t fifo_ctr;
    uint8_t channel;

    if (ctx == NULL) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if ((fifo_threshold_level == 0U) || (fifo_threshold_level > ctx->fifo_depth)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    fifo_ctr = RX_FIFO_CTR(ctx->base_address);

    for (channel = 0U; channel < DMIC_CH_COUNT; ++channel) {
        if (!ctx->adc_chn[channel].enable) {
            continue;
        }

        switch (channel) {
            case DMIC_CH_0:
                fifo_ctr &= DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_CLEAR;
                fifo_ctr |= DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_SET(fifo_threshold_level);
                break;
            case DMIC_CH_1:
                fifo_ctr &= DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_CLEAR;
                fifo_ctr |= DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_SET(fifo_threshold_level);
                break;
            default:
                break;
        }
    }

    RX_FIFO_CTR(ctx->base_address) = fifo_ctr;

    return DMIC_OK;
}

/**
 * \brief   Enable the ADC path for the DMIC instance.
 * \details Configures and enables the ADC stage associated with the
 *          DMIC data path. This is typically required before starting
 *          audio capture to ensure valid digital samples are produced.
 *
 * \param   ctx Pointer to the DMIC context structure.
 *
 * \return  \ref dmic_status_en
 *          Status code indicating success or the reason for failure.
 */
static dmic_status_en dmic_adc_enable(dmic_ctx_t *ctx)
{
    uint32_t fifo_ctrl;
    uint32_t adc_ctrl;
    uint32_t adc_clk_ctrl0;
    uint8_t channel;
    uint32_t fifo_en_mask = 0U;
    uint32_t adc_en_mask = 0U;
    uint32_t ll_filter_en_mask = 0U;
    uint32_t hpf_clk_en_mask = 0U;
    uint32_t anc_clk_en_mask = 0U;

    if (ctx == NULL) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    for (channel = 0U; channel < DMIC_CH_COUNT; ++channel) {
        if (!ctx->adc_chn[channel].enable) {
            continue;
        }

        fifo_en_mask |= (1U << channel);
        adc_en_mask |= (1U << channel);

        if (ctx->adc_chn[channel].enable_ll_filter ||
            ctx->adc_chn[channel].enable_iir) {
            ll_filter_en_mask |= (1U << channel);
            anc_clk_en_mask |= (1U << channel);
        }
        if (ctx->adc_chn[channel].enable_hpf) {
            hpf_clk_en_mask |= (1U << channel);
        }
    }

    fifo_ctrl = RX_FIFO_CTR(ctx->base_address);
    fifo_ctrl &= DMIC_S_RX_FIFO_CTR__O_RX_CFG_FIFO_EN_CLEAR;
    fifo_ctrl |= DMIC_S_RX_FIFO_CTR__O_RX_CFG_FIFO_EN_SET(fifo_en_mask);
    RX_FIFO_CTR(ctx->base_address) = fifo_ctrl;

    adc_ctrl = ADC_CTRL(ctx->base_address);
    adc_ctrl &= DMIC_S_ADC_CTRL__O_ADC_CH_EN_CLEAR;
    adc_ctrl |= DMIC_S_ADC_CTRL__O_ADC_CH_EN_SET(adc_en_mask);
    adc_ctrl &= DMIC_S_ADC_CTRL__O_LL_FILTER_EN_CLEAR;
    adc_ctrl |= DMIC_S_ADC_CTRL__O_LL_FILTER_EN_SET(ll_filter_en_mask);
    ADC_CTRL(ctx->base_address) = adc_ctrl;

    adc_clk_ctrl0 = ADC_CLK_CTRL0(ctx->base_address);
    adc_clk_ctrl0 &= DMIC_S_ADC_CLK_CTRL0__O_ADC_CLK_EN_CLEAR;
    adc_clk_ctrl0 |= DMIC_S_ADC_CLK_CTRL0__O_ADC_CLK_EN_SET(adc_en_mask);
    adc_clk_ctrl0 &= DMIC_S_ADC_CLK_CTRL0__O_ANC_CLK_EN_CLEAR;
    adc_clk_ctrl0 |= DMIC_S_ADC_CLK_CTRL0__O_ANC_CLK_EN_SET(anc_clk_en_mask);
    adc_clk_ctrl0 &= DMIC_S_ADC_CLK_CTRL0__O_ADC_CH_HPF_CLK_EN_CLEAR;
    adc_clk_ctrl0 |= DMIC_S_ADC_CLK_CTRL0__O_ADC_CH_HPF_CLK_EN_SET(hpf_clk_en_mask);
    ADC_CLK_CTRL0(ctx->base_address) = adc_clk_ctrl0;

    return DMIC_OK;
}

/**
 * \brief   Check if DMIC instance is initialized and ready.
 * \details Verifies that the given DMIC state pointer is valid and
 *          that the instance has been successfully initialized.
 *
 * \param   state Pointer to the DMIC state structure.
 *
 * \return  true  : Instance is valid and initialized
 * \return  false : State is NULL or instance not initialized
 */
static bool dmic_is_instance_ready(const dmic_state_t *state)
{
    return (state != NULL) && state->initialized;
}

/**
 * \brief Initialize the DMIC peripheral and internal driver structures.
 *
 * This function initializes the specified DMIC instance by setting up the
 * hardware, configuring internal data structures, and preparing the peripheral
 * for further configuration and use. It must be called before any other DMIC
 * operations such as setting the configuration or starting transfers.
 *
 * \param instance  DMIC instance identifier (e.g., DMIC0, DMIC1)
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK              : Initialization successful
 * - DMIC_ERROR_INVALID_CONTEXT : Invalid instance identifier
 */
INIT_CODE dmic_status_en dmic_init(dmic_instance_en instance)
{
    dmic_ctx_t *ctx = dmic_get_ctx(instance);
    dmic_state_t *state = dmic_get_state(instance);
    uint32_t clk_freq = 0U;
    bool dmic_clk_enabled = false;
    bool core_adc_clk_enabled = false;

    if ((ctx == NULL) || (state == NULL)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (state->initialized) {
        return DMIC_OK;
    }


    dmic_reset_runtime_defaults(ctx, state);
#if CONFIG_MODULE_DMA_ENABLED
    dmic_soc_get_dma_route(instance, &ctx->dma.instance);
#endif

    if (dmic_sel(instance, 1U, 0U) != DMIC_OK) {
        goto init_fail;
    }

    if (dmic_mute(instance, 0U) != DMIC_OK) {
        goto init_fail;
    }

    dmic_soc_init(instance);

    if (clk_enable((clk_ids_en)ctx->clk_id) != CLK_OK) {
        goto init_fail;
    }
    dmic_clk_enabled = true;

    if (clk_enable(CLK_CORE_ADC) != CLK_OK) {
        goto init_fail;
    }
    core_adc_clk_enabled = true;

    if (dmic_hw_reset_sequence(ctx) != DMIC_OK) {
        goto init_fail;
    }

    if (clk_get_rate((clk_ids_en)ctx->clk_id, &clk_freq) != CLK_OK) {
        goto init_fail;
    }
    ctx->clk_freq = clk_freq;
    state->initialized = true;


    return DMIC_OK;

init_fail:
    if (core_adc_clk_enabled) {
        (void)clk_disable(CLK_CORE_ADC);
    }
    if (dmic_clk_enabled) {
        (void)clk_disable((clk_ids_en)ctx->clk_id);
    }
    dmic_reset_runtime_defaults(ctx, state);

    return DMIC_ERROR;
}

/**
 * \brief Query the capability configuration of a DMIC instance.
 *
 * This function retrieves the capability information of the specified DMIC
 * instance, including supported data paths, channel count, buffer models,
 * clock limits, and gain/boost/filter support.
 *
 * \param instance    DMIC instance identifier.
 * \param capability  Pointer to capability output structure.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : Capability query successful
 * - DMIC_ERROR_INVALID_PARAM  : Null capability pointer
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC instance identifier
 */
dmic_status_en dmic_get_capability(dmic_instance_en instance,
                                  dmic_capability_t *capability)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    dmic_status_en status;

    if (capability == NULL) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    status = dmic_validate_instance(instance, &ctx, &state);
    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    capability->num_channels = DMIC_CH_COUNT;
    capability->transfer_modes = DMIC_TRANSFER_MODE_FIFO;
    capability->buffer_modes = DMIC_BUFFER_MODE_PER_CHANNEL |
                               DMIC_BUFFER_MODE_INTERLEAVED;
    capability->has_fifo = true;
#if CONFIG_MODULE_DMA_ENABLED
    capability->transfer_modes |= DMIC_TRANSFER_MODE_DMA;
    capability->has_dma = true;
#else
    capability->has_dma = false;
#endif
    capability->has_hwvad = false;
    capability->has_gain = true;
    capability->has_boost = true;
    capability->has_iir = true;
    capability->clk_id = ctx->clk_id;
    capability->max_clk_hz = ctx->clk_freq;

    return DMIC_OK;
}

/**
 * \brief Configure the channel settings of a DMIC instance.
 *
 * This function configures the specified DMIC channel by applying the
 * user-provided channel configuration parameters and preparing it for
 * data capture operations.
 *
 * \param instance  DMIC instance identifier (e.g., DMIC0, DMIC1)
 * \param channel   Channel number to configure
 * \param cfg       Pointer to the \ref dmic_channel_config_t structure
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : Configuration successful
 * - DMIC_ERROR_INVALID_PARAM  : Invalid channel or NULL configuration pointer
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC instance identifier
 */
dmic_status_en dmic_config_channel(dmic_instance_en instance, uint8_t channel,
                                  const dmic_channel_config_t *cfg)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    uint32_t down_sample_bitmask = 0U;
    uint32_t reg_val;
    uint8_t k1 = 0U;
    uint8_t k2 = 0U;
    dmic_channel_config_t channel_cfg;
    dmic_status_en status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (ctx->capture_active) {
        return DMIC_ERROR_INVALID_CONFIG;
    }

    if ((cfg == NULL) || !DMIC_VALID_CHANNEL(channel)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    channel_cfg = *cfg;
    if (channel_cfg.enable_iir) {
        channel_cfg.enable_ll_filter = true;
    }


    if (ctx->decimator == DMIC_DECIMATE_BY_64) {
        down_sample_bitmask = 0x0U;
    } else if (ctx->decimator == DMIC_DECIMATE_BY_32) {
        down_sample_bitmask = 0x1U;
    } else if (ctx->decimator == DMIC_DECIMATE_BY_16) {
        down_sample_bitmask = 0x2U;
    }

    switch (channel) {
        case DMIC_CH_0:
            reg_val = ADC_CH0_CTRL0(ctx->base_address);
            reg_val &= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_DOWN_SAMPLE_RATIO_CLEAR;
            reg_val |= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_DOWN_SAMPLE_RATIO_SET(down_sample_bitmask);
            
            reg_val &= DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_FILTER_SEL_CLEAR;
            reg_val |= DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_FILTER_SEL_SET(down_sample_bitmask);
    
            reg_val &= DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_LWF_REG_BYP_CLEAR;
            reg_val |= DMIC_S_ADC_CH0_CTRL0__O_LL_FILTER_CH0_LWF_REG_BYP_SET(channel_cfg.enable_ll_filter ? 0U : 1U);
    
            reg_val &= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HP_LP_SEL_CLEAR;
            reg_val |= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HP_LP_SEL_SET(channel_cfg.enable_low_power ? 1U : 0U);
    
            reg_val &= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_EN_CLEAR;
            reg_val &= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_BYPASS_CLEAR;
            if (channel_cfg.enable_hpf) {
                reg_val |= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_EN_SET(1U);
                reg_val |= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_BYPASS_SET(0U);
    
                status = dmic_find_filter_coefficients(ctx, ctx->dmic_cfg.fs_Hz,
                                                       channel_cfg.hpf_cutoff_freq, &k1, &k2);
                if (status != DMIC_OK) {
                    return status;
                }
    
                reg_val &= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K1_CLEAR;
                reg_val |= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K1_SET(k1);
                reg_val &= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K2_CLEAR;
                reg_val |= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_SEL_K2_SET(k2);
            } else {
                reg_val |= DMIC_S_ADC_CH0_CTRL0__O_ADC_CH0_HPF_BYPASS_SET(1U);
            }
    
            ADC_CH0_CTRL0(ctx->base_address) = reg_val;
            break;
        case DMIC_CH_1:
            reg_val = ADC_CH1_CTRL0(ctx->base_address);
            reg_val &= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_DOWN_SAMPLE_RATIO_CLEAR;
            reg_val |= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_DOWN_SAMPLE_RATIO_SET(down_sample_bitmask);

            reg_val &= DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_FILTER_SEL_CLEAR;
            reg_val |= DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_FILTER_SEL_SET(down_sample_bitmask);
    
            reg_val &= DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_LWF_REG_BYP_CLEAR;
            reg_val |= DMIC_S_ADC_CH1_CTRL0__O_LL_FILTER_CH1_LWF_REG_BYP_SET(channel_cfg.enable_ll_filter ? 0U : 1U);
    
            reg_val &= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HP_LP_SEL_CLEAR;
            reg_val |= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HP_LP_SEL_SET(channel_cfg.enable_low_power ? 1U : 0U);
    
            reg_val &= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_EN_CLEAR;
            reg_val &= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_BYPASS_CLEAR;
            if (channel_cfg.enable_hpf) {
                reg_val |= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_EN_SET(1U);
                reg_val |= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_BYPASS_SET(0U);
    
                status = dmic_find_filter_coefficients(ctx, ctx->dmic_cfg.fs_Hz,
                                                       channel_cfg.hpf_cutoff_freq, &k1, &k2);
                if (status != DMIC_OK) {
                    return status;
                }
    
                reg_val &= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K1_CLEAR;
                reg_val |= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K1_SET(k1);
                reg_val &= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K2_CLEAR;
                reg_val |= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_SEL_K2_SET(k2);
            } else {
                reg_val |= DMIC_S_ADC_CH1_CTRL0__O_ADC_CH1_HPF_BYPASS_SET(1U);
            }
    
            ADC_CH1_CTRL0(ctx->base_address) = reg_val;
            break;
        default:
            return DMIC_ERROR_INVALID_PARAM;
        }

    ctx->adc_chn[channel] = channel_cfg;

    return DMIC_OK;
}

/**
 * \brief Configure the I/O settings of a DMIC instance.
 *
 * This function configures the DMIC I/O interface by applying the
 * user-provided timing and polarity settings, preparing the interface
 * for data capture operations.
 *
 * \param instance     DMIC instance identifier (e.g., DMIC0, DMIC1)
 * \param dmic_config  Pointer to the \ref dmic_io_config_t structure
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : Configuration successful
 * - DMIC_ERROR_INVALID_PARAM  : NULL configuration pointer
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC instance identifier
 */
dmic_status_en dmic_configure_io(dmic_instance_en instance,
                                const dmic_io_config_t *dmic_config)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    dmic_io_config_t channel_cfg;
    const dmicSampleRateMap_t *clk_info;
    uint32_t ctrl0;
    uint32_t ctrl1;
    uint32_t clk_div_value;
    uint32_t decimator_value;
    dmic_status_en status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (ctx->capture_active) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (dmic_config == NULL) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    channel_cfg = *dmic_config;

    clk_info = dmic_find_config_from_map(ctx,
                                         ctx->clk_freq,
                                         channel_cfg.fs_Hz,
                                         channel_cfg.pdm_clk_Hz);
    if (clk_info == NULL) {
        return DMIC_ERROR_INVALID_CLK_DIV;
    }

    clk_div_value = clk_info->clk_divider;
    decimator_value = clk_info->decimator;

    if (clk_div_value == 0U) {
        return DMIC_ERROR_INVALID_CLK_DIV;
    }

    ctrl0 = DMIC_CTRL0(ctx->base_address);
    ctrl0 &= DMIC_S_DMIC_CTRL0__O_DMIC_CLK_CHG_EN_CLEAR;
    DMIC_CTRL0(ctx->base_address) = ctrl0;

    ctrl0 &= DMIC_S_DMIC_CTRL0__O_DMIC_CLK_DIV_CLEAR;
    ctrl0 |= DMIC_S_DMIC_CTRL0__O_DMIC_CLK_DIV_SET(clk_div_value - 1U);
    DMIC_CTRL0(ctx->base_address) = ctrl0;

    dmic_delay_us(1000U);
    ctrl0 |= DMIC_S_DMIC_CTRL0__O_DMIC_CLK_CHG_EN_SET(1U);
    DMIC_CTRL0(ctx->base_address) = ctrl0;
    dmic_delay_us(100U);
    ctrl0 &= DMIC_S_DMIC_CTRL0__O_DMIC_CLK_CHG_EN_CLEAR;
    DMIC_CTRL0(ctx->base_address) = ctrl0;

    ctrl1 = DMIC_CTRL1(ctx->base_address);
    ctrl1 &= DMIC_S_DMIC_CTRL1__O_DMIC_IN_PHASE_CLEAR;
    ctrl1 |= DMIC_S_DMIC_CTRL1__O_DMIC_IN_PHASE_SET(channel_cfg.input_phase);
    ctrl1 &= DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_CHL_REVS_CLEAR;
    ctrl1 |= DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_CHL_REVS_SET(channel_cfg.channel_swap ? 1U : 0U);
    ctrl1 &= DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_POL_REVS_CLEAR;
    ctrl1 |= DMIC_S_DMIC_CTRL1__O_DMIC_IF_OUT_POL_REVS_SET(channel_cfg.polarity_reversal ? 1U : 0U);
    DMIC_CTRL1(ctx->base_address) = ctrl1;

    ctx->dmic_cfg = channel_cfg;
    ctx->clk_div = clk_div_value;
    ctx->decimator = decimator_value;


    return DMIC_OK;
}

/**
 * \brief Enable interrupt sources of a DMIC instance.
 *
 * This function enables the specified DMIC interrupt sources based on
 * the provided bitmask. The enabled interrupts will be handled in the
 * ISR flow.
 *
 * \param instance  DMIC instance identifier.
 * \param mask      Bitwise OR of \ref dmic_int_en values to enable
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : Interrupts enabled successfully
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC instance identifier
 */
dmic_status_en dmic_enable_interrupts(dmic_instance_en instance, uint32_t mask)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    uint32_t int_en;
    uint32_t afull_mask = 0U;
    uint32_t full_mask = 0U;
    uint32_t overflow_mask = 0U;
    dmic_status_en status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    ctx->interrupt_mask = mask;
    if (ctx->adc_chn[DMIC_CH_0].enable) {
        if ((mask & DMIC_INT_AFULL) != 0U) {
            afull_mask |= (1U << DMIC_CH_0);
        }
        if ((mask & DMIC_INT_FULL) != 0U) {
            full_mask |= (1U << DMIC_CH_0);
        }
        if ((mask & DMIC_INT_OVER) != 0U) {
            overflow_mask |= (1U << DMIC_CH_0);
        }
    }

    if (ctx->adc_chn[DMIC_CH_1].enable) {
        if ((mask & DMIC_INT_AFULL) != 0U) {
            afull_mask |= (1U << DMIC_CH_1);
        }
        if ((mask & DMIC_INT_FULL) != 0U) {
            full_mask |= (1U << DMIC_CH_1);
        }
        if ((mask & DMIC_INT_OVER) != 0U) {
            overflow_mask |= (1U << DMIC_CH_1);
        }
    }

    int_en = RX_FIFO_INT_EN(ctx->base_address);
    int_en &= DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_CLEAR;
    int_en &= DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_CLEAR;
    int_en &= DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_CLEAR;
    int_en |= DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_SET(afull_mask);
    int_en |= DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_SET(full_mask);
    int_en |= DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_SET(overflow_mask);
    RX_FIFO_INT_EN(ctx->base_address) = int_en;


    return DMIC_OK;
}

/**
 * \brief Reset the DMIC instance and associated components.
 *
 * This function resets the specified DMIC instance, including hardware
 * interface/input channels and driver runtime/software state, bringing
 * the module back to its default state.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK : Reset successful
 */
dmic_status_en dmic_reset(dmic_instance_en instance)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    dmic_status_en status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

#if CONFIG_MODULE_DMA_ENABLED
    dmic_dma_service_cleanup(ctx);
    if (ctx->dma.channel != DMIC_DMA_CHANNEL_INVALID) {
        (void)dmic_dma_cleanup(ctx, ctx->dma.desc_count,
                               ctx->dma.channel_allocated);
    }
#endif

    if (dmic_hw_reset_sequence(ctx) != DMIC_OK) {
        return DMIC_ERROR;
    }

    dmic_reset_runtime_defaults(ctx, state);

    return DMIC_OK;
}

/**
 * \brief Enable the specified DMIC instance.
 *
 * This function enables the DMIC hardware interface for the given
 * instance. Data capture does not begin until \ref dmic_start is called.
 * It should be invoked after completing all required configurations.
 *
 * \param instance  DMIC instance identifier (e.g., DMIC0, DMIC1)
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : DMIC enabled successfully
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC instance identifier
 */
dmic_status_en dmic_enable(dmic_instance_en instance)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    uint32_t dmic_enable;
    dmic_status_en status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (state->enabled) {
        return DMIC_OK;
    }

    dmic_enable = ADC_CTRL(ctx->base_address);
    dmic_enable |= DMIC_S_ADC_CTRL__O_ADC_ALLCH_EN_SET(1U);
    ADC_CTRL(ctx->base_address) = dmic_enable;

    state->enabled = true;


    return DMIC_OK;
}

/**
 * \brief Disable the specified DMIC instance.
 *
 * This function disables the DMIC hardware interface for the given
 * instance.
 * Stop-vs-disable semantics:
 * - \ref dmic_stop is the streaming control API and, in current implementation,
 *   it also performs hardware disable as part of stop.
 * - \ref dmic_disable is a direct hardware disable API.
 * Calling \ref dmic_disable after a successful \ref dmic_stop is allowed and
 * behaves as an idempotent no-op on already-disabled hardware state.
 *
 * \param instance  DMIC instance identifier (e.g., DMIC0, DMIC1)
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : DMIC disabled successfully
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC instance identifier
 */
dmic_status_en dmic_disable(dmic_instance_en instance)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    uint32_t adc_ctrl;
    uint32_t fifo_ctrl;
    uint32_t adc_clk_ctrl0;
    dmic_status_en status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

#if CONFIG_MODULE_DMA_ENABLED
    dmic_dma_service_cleanup(ctx);
    if (ctx->dma.channel != DMIC_DMA_CHANNEL_INVALID) {
        (void)dmic_dma_cleanup(ctx, ctx->dma.desc_count,
                               ctx->dma.channel_allocated);
    }
#endif

    adc_ctrl = ADC_CTRL(ctx->base_address);
    adc_ctrl &= DMIC_S_ADC_CTRL__O_ADC_CH_EN_CLEAR;
    adc_ctrl &= DMIC_S_ADC_CTRL__O_ADC_ALLCH_EN_CLEAR;
    ADC_CTRL(ctx->base_address) = adc_ctrl;

    fifo_ctrl = RX_FIFO_CTR(ctx->base_address);
    fifo_ctrl &= DMIC_S_RX_FIFO_CTR__O_RX_CFG_FIFO_EN_CLEAR;
    RX_FIFO_CTR(ctx->base_address) = fifo_ctrl;

    adc_clk_ctrl0 = ADC_CLK_CTRL0(ctx->base_address);
    adc_clk_ctrl0 &= DMIC_S_ADC_CLK_CTRL0__O_ADC_CLK_EN_CLEAR;
    ADC_CLK_CTRL0(ctx->base_address) = adc_clk_ctrl0;

    ctx->capture_active = false;
    state->enabled = false;

    return DMIC_OK;
}

/**
 * \brief Handle interrupts for a DMIC instance.
 *
 * This function serves as the ISR for the DMIC interface, processing
 * interrupt events and delegating handling to the internal driver
 * context. It validates the instance before performing ISR handling.
 *
 * \param instance  DMIC instance identifier
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_ERROR_INVALID_CONTEXT : Invalid DMIC instance identifier
 * - Other return values        : Result of ISR handling
 */
dmic_status_en dmic_isr(dmic_instance_en instance)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    dmic_status_en status;
    uint32_t fifo_empty_bits;
    uint32_t fifo_status;
    uint32_t fifo_int_status;
    uint32_t fifo_afull_int_bits;
    uint32_t fifo_full_int_bits;
    uint32_t available_bytes = 0U;
    uint32_t interleaved_empty_mask = 0U;
    uint8_t channel;

    status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (!ctx->capture_active) {
        return DMIC_OK;
    }

#if CONFIG_MODULE_DMA_ENABLED
    if ((state->transfer_mode[DMIC_CH_0] == DMIC_TRANSFER_MODE_DMA) ||
        (state->transfer_mode[DMIC_CH_1] == DMIC_TRANSFER_MODE_DMA)) {
        return DMIC_OK;
    }
#endif

    fifo_status = RX_FIFO_STA(ctx->base_address);
    fifo_int_status = RX_FIFO_INT(ctx->base_address);
    fifo_afull_int_bits =
        (fifo_int_status & DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_AFULL_INT_MASK) >>
        DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_AFULL_INT_POS;
    fifo_full_int_bits =
        (fifo_int_status & DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_FULL_INT_MASK) >>
        DMIC_S_RX_FIFO_INT__ADC_RX_FIFO_FULL_INT_POS;
    for (channel = 0U; channel < DMIC_CH_COUNT; ++channel) {
        if (state->transfer_mode[channel] == DMIC_TRANSFER_MODE_FIFO) {
            interleaved_empty_mask |=
                DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_SET(1U << channel);
        }
    }

    for (channel = 0U; channel < DMIC_CH_COUNT; ++channel) {
        uint32_t empty_mask;

        if (state->transfer_mode[channel] != DMIC_TRANSFER_MODE_FIFO) {
            continue;
        }

        status = dmic_check_fifo_overflow(ctx, channel);
        if (status != DMIC_OK) {
            return status;
        }

        if (((ctx->interrupt_mask & DMIC_INT_AFULL) != 0U) &&
            ((fifo_afull_int_bits & (1U << channel)) != 0U)) {
            dmic_report_event(ctx, channel, DMIC_EVENT_ALMOST_FULL, 0U, 0U);
        }
        if (((ctx->interrupt_mask & DMIC_INT_FULL) != 0U) &&
            ((fifo_full_int_bits & (1U << channel)) != 0U)) {
            dmic_report_event(ctx, channel, DMIC_EVENT_FULL, 0U, 0U);
        }

        fifo_empty_bits = fifo_status & DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_MASK;
        available_bytes = 0U;
        if (state->buffer_mode == DMIC_BUFFER_MODE_INTERLEAVED) {
            if (interleaved_empty_mask == 0U) {
                interleaved_empty_mask = DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_SET(1U << channel);
            }
            if ((fifo_empty_bits & interleaved_empty_mask) !=
                interleaved_empty_mask) {
                available_bytes = state->fifo_cfg[channel].threshold * DMIC_SAMPLE_BYTES;
            }
        } else {
            empty_mask = DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_SET(1U << channel);
            if ((fifo_empty_bits & empty_mask) == 0U) {
                available_bytes = state->fifo_cfg[channel].threshold * DMIC_SAMPLE_BYTES;
            }
        }

        if (available_bytes != 0U) {
            dmic_report_event(ctx, channel, DMIC_EVENT_READ_COMPLETE, 0U, available_bytes);
        }
    }

    return DMIC_OK;
}

/**
 * \brief Start the DMIC operation for a specified instance.
 *
 * This function starts DMIC data capture/streaming after the instance
 * has been properly configured and enabled.
 *
 * \param instance  DMIC instance identifier (e.g., DMIC0, DMIC1)
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : DMIC started successfully
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid or uninitialized DMIC instance
 */
dmic_status_en dmic_start(dmic_instance_en instance)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    uint16_t fifo_threshold;
#if CONFIG_MODULE_DMA_ENABLED
    uint8_t channel;
#endif
    dmic_status_en status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if ((!dmic_is_instance_ready(state)) || !state->enabled) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (ctx->capture_active) {
        return DMIC_OK;
    }

    status = dmic_adc_enable(ctx);
    if (status != DMIC_OK) {
        return status;
    }

#if CONFIG_MODULE_DMA_ENABLED
    for (channel = 0U; channel < DMIC_CH_COUNT; ++channel) {
        if (state->transfer_mode[channel] == DMIC_TRANSFER_MODE_DMA) {
            uint32_t sample_count;
            uint16_t dma_fifo_threshold;

            dmic_dma_service_cleanup(ctx);
            /*
             * DMIC DMA request route uses AUDIO_THRS trigger.
             * Program FIFO threshold before starting DMA so requests are
             * paced by real FIFO fill level, not a default/reset state.
             */
            dma_fifo_threshold = (ctx->fifo_threshold != 0U) ?
                                 (uint16_t)ctx->fifo_threshold :
                                 6U;
            status = dmic_set_fifo_threshold_level(ctx, dma_fifo_threshold);
            if (status != DMIC_OK) {
                return status;
            }

            sample_count =
                state->dma_cfg[channel].buffer_bytes / DMIC_SAMPLE_BYTES;
            ctx->nb_channel = channel;

            status = dmic_dma_start_transfer(ctx,
                                             state,
                                             channel,
                                             sample_count,
                                             true);
            if (status != DMIC_OK) {
                return status;
            }

            ctx->capture_active = true;
            return DMIC_OK;
        }
    }
#endif

    fifo_threshold = (ctx->fifo_threshold != 0U) ?
                     (uint16_t)ctx->fifo_threshold :
                     6U;

    status = dmic_set_fifo_threshold_level(ctx, fifo_threshold);
    if (status != DMIC_OK) {
        return status;
    }

    ctx->capture_active = true;

    return DMIC_OK;
}

/**
 * \brief Stop an active DMIC capture operation.
 *
 * Stops the ongoing DMIC capture and performs resource cleanup.
 * For DMA-based operation, disables DMA interrupts, stops the
 * transfer, waits for the DMA channel to become idle, and releases
 * allocated DMA resources before disabling the DMIC instance.
 *
 * \param instance DMIC instance identifier.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                    : Capture stopped successfully
 * - DMIC_ERROR_INVALID_PARAM   : Invalid instance parameter
 * - DMIC_ERROR_INVALID_CONTEXT : DMIC instance not initialized
 * - DMIC_ERROR_DMA_FAILED      : DMA status retrieval failed
 * - DMIC_ERROR_TIMEOUT         : Timeout while waiting for DMA idle
 * - Other \ref dmic_status_en values returned by
 *   dmic_validate_instance() or dmic_disable()
 */
dmic_status_en dmic_stop(dmic_instance_en instance)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    dmic_status_en wait_status;
    dmic_status_en status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (!ctx->capture_active) {
        return DMIC_OK;
    }

    ctx->capture_active = false;

#if CONFIG_MODULE_DMA_ENABLED
    if (ctx->dma.channel != DMIC_DMA_CHANNEL_INVALID) {
        /* 1) Disable DMA callback sources before teardown. */
        (void)dma_disable_ints(ctx->dma.instance,
                               ctx->dma.channel,
                               (uint32_t)DMA_INT_DONE |
                               (uint32_t)DMA_INT_ERROR |
                               (uint32_t)DMA_INT_STOPPED |
                               (uint32_t)DMA_INT_DISABLED);

        /*
         * 2) Stop DMA transfer.
         * 3) Wait until any in-flight callback exits.
         * 4) Release descriptors/channel.
         */
        ctx->dma.cleanup_pending = false;
        dmic_dma_stop_transfer(ctx);
        wait_status = dmic_dma_wait_channel_idle(ctx);
        if (wait_status != DMIC_OK) {
            /* Keep allocated DMA state intact to avoid use-after-free race. */
            return wait_status;
        }
        dmic_dma_release(ctx);
    }
#endif

    status = dmic_disable(instance);
    if (status != DMIC_OK) {
        return status;
    }

    return DMIC_OK;
}

/**
 * \brief Read audio data from a DMIC instance.
 *
 * This function retrieves audio samples using a polling mechanism. In DMA mode,
 * one completed period is returned, while in FIFO mode data may be returned as
 * complete or partial based on availability.
 *
 * \param instance  DMIC instance identifier
 * \param buf       Pointer to buffer descriptor containing data buffer and size
 * \param timeout   Timeout in milliseconds (negative value for infinite wait)
 *
 * \return Error type \ref dmic_status_en
 */
static dmic_status_en dmic_fifo_read(dmic_ctx_t *ctx,
                                     dmic_state_t *state,
                                     dmic_buffer_context_t *buf,
                                     int32_t timeout)
{
    uint32_t rx_words = 0U;
    uint32_t capacity_words;
    uint32_t fifo_status;
    uint32_t fifo_empty_bits;
    uint32_t fifo_empty_mask;
    uint32_t interleaved_empty_mask;
    uint32_t raw_word;
    dmic_status_en status;
    bool wait_forever;
    bool read_this_iter;
    uint8_t ch;

    if ((ctx == NULL) || (state == NULL) || (buf == NULL)) {
        return DMIC_ERROR_INVALID_PARAM;
    }
    if ((buf->buffer == NULL) ||
        (buf->buffer_size == 0U) ||
        ((buf->buffer_size % DMIC_SAMPLE_BYTES) != 0U)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    wait_forever = (timeout < 0);
    capacity_words = buf->buffer_size / DMIC_SAMPLE_BYTES;
    fifo_empty_mask = DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_SET(1U << buf->channel);
    interleaved_empty_mask = 0U;

    for (ch = 0U; ch < DMIC_CH_COUNT; ++ch) {
        if (state->transfer_mode[ch] == DMIC_TRANSFER_MODE_FIFO) {
            interleaved_empty_mask |=
                DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_SET(1U << ch);
        }
    }
    if (interleaved_empty_mask == 0U) {
        interleaved_empty_mask = fifo_empty_mask;
    }

    buf->offset_bytes = 0U;
    buf->available_bytes = 0U;

    do {
        read_this_iter = false;
        status = dmic_check_fifo_overflow(ctx, buf->channel);
        if (status != DMIC_OK) {
            return status;
        }

        fifo_status = RX_FIFO_STA(ctx->base_address);
        fifo_empty_bits = fifo_status & DMIC_S_RX_FIFO_STA__ADC_RX_FIFO_EMPTY_MASK;

        if (state->buffer_mode == DMIC_BUFFER_MODE_INTERLEAVED) {
            if ((fifo_empty_bits & interleaved_empty_mask) !=
                interleaved_empty_mask) {
                raw_word = RX_FIFO_DAT_INTLEA(ctx->base_address);
                ((uint32_t *)buf->buffer)[rx_words++] = raw_word;
                read_this_iter = true;
            }
        } else if ((fifo_empty_bits & fifo_empty_mask) == 0U) {
            if (buf->channel == DMIC_CH_0) {
                raw_word = RX_FIFO_DAT_CH0(ctx->base_address);
            } else {
                raw_word = RX_FIFO_DAT_CH1(ctx->base_address);
            }
            ((uint32_t *)buf->buffer)[rx_words++] = raw_word;
            read_this_iter = true;
        }

        if (rx_words > 0U) {
            buf->available_bytes = rx_words * DMIC_SAMPLE_BYTES;
            if (rx_words >= capacity_words) {
                return DMIC_OK;
            }
        }

        if (timeout == 0) {
            if (read_this_iter) {
                /*
                 * Nonblocking read:
                 * keep draining immediately available FIFO words, then return
                 * once FIFO appears empty in a subsequent iteration.
                 */
                continue;
            }
            return (rx_words > 0U) ? DMIC_OK :
                   dmic_handle_no_data(ctx, buf, timeout);
        }

        if (!read_this_iter) {
            if (!wait_forever && (timeout > 0)) {
                (void)timer_wait_us(1000U);
                --timeout;
                if (timeout == 0) {
                    return (rx_words > 0U) ? DMIC_OK : DMIC_ERROR_TIMEOUT;
                }
            } else if (wait_forever) {
                (void)timer_wait_us(1000U);
            }
        }
    } while (rx_words < capacity_words);

    return DMIC_OK;
}

/**
 * \brief Read audio data from a DMIC instance in non-blocking mode.
 *
 * This function retrieves available audio samples without waiting. It is
 * intended for asynchronous operation where data readiness is typically
 * indicated via callback notification.
 *
 * \param instance  DMIC instance identifier
 * \param buf       Pointer to buffer descriptor for available data
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK            : Returns available data; may be 0 bytes when not ready
 */
dmic_status_en dmic_read_nonblocking(dmic_instance_en instance,
                                    dmic_buffer_context_t *buf)
{
    return dmic_read(instance, buf, 0);
}

/**
 * \brief Read captured audio data from the DMIC instance.
 *
 * Reads audio samples for the specified channel using the configured
 * transfer mode. Supports FIFO and DMA-based data paths and updates
 * buffer availability information upon successful read.
 *
 * \param instance DMIC instance identifier.
 * \param buf      Pointer to the buffer context structure.
 * \param timeout  Read timeout value.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                    : Read completed successfully
 * - DMIC_ERROR_INVALID_PARAM   : Invalid parameter or buffer
 * - DMIC_ERROR_INVALID_CONTEXT : Instance not ready, capture inactive,
 *                                or transfer mode invalid
 * - Other \ref dmic_status_en values returned by
 *   dmic_dma_read() or dmic_fifo_read()
 */
dmic_status_en dmic_read(dmic_instance_en instance, dmic_buffer_context_t *buf,
                         int32_t timeout)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    dmic_status_en status;

    if (buf == NULL) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    status = dmic_validate_instance(instance, &ctx, &state);
    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (!ctx->capture_active) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (!DMIC_VALID_CHANNEL(buf->channel) || (buf->buffer == NULL)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    buf->offset_bytes = 0U;
    buf->available_bytes = 0U;

#if CONFIG_MODULE_DMA_ENABLED
    if (state->transfer_mode[buf->channel] == DMIC_TRANSFER_MODE_DMA) {
        return dmic_dma_read(ctx, state, buf, timeout);
    }
#endif

    if (state->transfer_mode[buf->channel] == DMIC_TRANSFER_MODE_FIFO) {
        return dmic_fifo_read(ctx, state, buf, timeout);
    }

    return DMIC_ERROR_INVALID_CONTEXT;
}

/**
 * \brief Set the input volume for a DMIC channel.
 *
 * This function configures the volume level for the specified DMIC channel.
 * The provided dB value is internally converted to the corresponding
 * hardware register encoding.
 *
 * \param instance  DMIC instance identifier
 * \param channel   Channel number
 * \param volume_db Volume level in dB
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : Volume set successfully
 * - DMIC_ERROR_INVALID_PARAM  : Invalid channel
 */
dmic_status_en dmic_set_channel_volume(dmic_instance_en instance, uint8_t channel,
                                      float volume_db)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    uint8_t adc_volume;
    uint32_t ch_ctrl1;
    dmic_status_en status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (ctx->capture_active) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (!DMIC_VALID_CHANNEL(channel)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    adc_volume = dmic_db_to_hex(volume_db);

    if (channel == DMIC_CH_0) {
        ch_ctrl1 = ADC_CH0_CTRL1(ctx->base_address);
        ch_ctrl1 &= DMIC_S_ADC_CH0_CTRL1__O_CH0_VOLUME_CTRL_CLEAR;
        ch_ctrl1 |= DMIC_S_ADC_CH0_CTRL1__O_CH0_VOLUME_CTRL_SET(adc_volume);
        ADC_CH0_CTRL1(ctx->base_address) = ch_ctrl1;
    } else if (channel == DMIC_CH_1) {
        ch_ctrl1 = ADC_CH1_CTRL1(ctx->base_address);
        ch_ctrl1 &= DMIC_S_ADC_CH1_CTRL1__O_CH1_VOLUME_CTRL_CLEAR;
        ch_ctrl1 |= DMIC_S_ADC_CH1_CTRL1__O_CH1_VOLUME_CTRL_SET(adc_volume);
        ADC_CH1_CTRL1(ctx->base_address) = ch_ctrl1;
    } else {
        return DMIC_ERROR_INVALID_PARAM;
    }

    return DMIC_OK;
}

/**
 *
 * \brief Set the gain configuration of a DMIC channel.
 *
 * This function programs the DMIC hardware registers based on the user-supplied
 * gain control value. The configuration includes:
 * - Channel selection (SoC-defined DMIC channel)
 * - Gain level setting
 *
 * This function must be called after DMIC initialization and before starting
 * audio capture.
 *
 * \param instance   DMIC instance identifier.
 * \param channel    Channel number.
 * \param gain_ctrl  Gain control setting.
 *
 * \return Status code of type \ref dmic_status_en:
 * - DMIC_OK                  : Gain set successfully
 * - DMIC_ERROR_INVALID_PARAM : Invalid channel
 * - DMIC_ERROR_INVALID_GAIN  : Invalid gain level
 *
 */
dmic_status_en dmic_set_channel_gain(dmic_instance_en instance,
                                     dmic_channel_en channel,
                                     dmic_gain_ctrl_en gain_ctrl)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    uint32_t ch_ctrl1;
    dmic_status_en status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (ctx->capture_active) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (!DMIC_VALID_CHANNEL(channel)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    if ((gain_ctrl < DMIC_GAIN_NEG_3DB) || (gain_ctrl > DMIC_GAIN_POS_3DB)) {
        return DMIC_ERROR_INVALID_GAIN;
    }

    if (channel == DMIC_CH_0) {
        ch_ctrl1 = ADC_CH0_CTRL1(ctx->base_address);
        ch_ctrl1 &= DMIC_S_ADC_CH0_CTRL1__O_CH0_MIC_GAIN_CTRL_CLEAR;
        ch_ctrl1 |= DMIC_S_ADC_CH0_CTRL1__O_CH0_MIC_GAIN_CTRL_SET(gain_ctrl);
        ADC_CH0_CTRL1(ctx->base_address) = ch_ctrl1;
    }

    if (channel == DMIC_CH_1) {
        ch_ctrl1 = ADC_CH1_CTRL1(ctx->base_address);
        ch_ctrl1 &= DMIC_S_ADC_CH1_CTRL1__O_CH1_MIC_GAIN_CTRL_CLEAR;
        ch_ctrl1 |= DMIC_S_ADC_CH1_CTRL1__O_CH1_MIC_GAIN_CTRL_SET(gain_ctrl);
        ADC_CH1_CTRL1(ctx->base_address) = ch_ctrl1;
    }

    return DMIC_OK;
}

/**
 * \brief Set the digital boost level for a DMIC channel.
 *
 * This function configures the digital boost for the specified DMIC channel
 * by applying the provided boost level to the hardware.
 *
 * \param instance     DMIC instance identifier
 * \param channel      Channel number
 * \param boost_level  Boost setting value
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : Boost set successfully
 * - DMIC_ERROR_INVALID_PARAM  : Invalid channel
 * - DMIC_ERROR_INVALID_BOOST  : Invalid boost level
 */
dmic_status_en dmic_set_channel_boost(dmic_instance_en instance,
                                     dmic_channel_en channel,
                                     dmic_boost_en boost_level)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    uint32_t ch_ctrl1;
    dmic_status_en status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (ctx->capture_active) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (!DMIC_VALID_CHANNEL(channel)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    if ((boost_level < DMIC_BOOST_0DB) || (boost_level > DMIC_BOOST_24DB)) {
        return DMIC_ERROR_INVALID_BOOST;
    }

    if (channel == DMIC_CH_0) {
        ch_ctrl1 = ADC_CH0_CTRL1(ctx->base_address);
        ch_ctrl1 &= DMIC_S_ADC_CH0_CTRL1__O_ADC_CH0_BOOST_CLEAR;
        ch_ctrl1 |= DMIC_S_ADC_CH0_CTRL1__O_ADC_CH0_BOOST_SET(boost_level);
        ADC_CH0_CTRL1(ctx->base_address) = ch_ctrl1;
    } else if (channel == DMIC_CH_1) {
        ch_ctrl1 = ADC_CH1_CTRL1(ctx->base_address);
        ch_ctrl1 &= DMIC_S_ADC_CH1_CTRL1__O_ADC_CH1_BOOST_CLEAR;
        ch_ctrl1 |= DMIC_S_ADC_CH1_CTRL1__O_ADC_CH1_BOOST_SET(boost_level);
        ADC_CH1_CTRL1(ctx->base_address) = ch_ctrl1;
    } else {
        return DMIC_ERROR_INVALID_PARAM;
    }

    return DMIC_OK;
}

/**
 * \brief Register a callback for DMIC events.
 *
 * This function registers a user-defined callback that is invoked
 * on DMIC interrupt/events, passing the provided user context.
 *
 * \param instance   DMIC instance identifier
 * \param callback   User-defined callback function
 * \param user_data  User context passed to the callback
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK : Callback registered successfully
 */
dmic_status_en dmic_register_callback(dmic_instance_en instance,
                                     dmic_event_cb_t event_cb,
                                     void *user_data)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    dmic_status_en status = dmic_validate_instance(instance, &ctx, &state);

    if (status != DMIC_OK) {
        return status;
    }

    if (!dmic_is_instance_ready(state)) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    ctx->event_cb_func = event_cb;
    ctx->user_data = user_data;


    return DMIC_OK;
}

/**
 * \brief Configure the data path for a DMIC instance.
 *
 * This function configures the DMIC data path by selecting and applying
 * either FIFO or DMA settings based on the active backend capability.
 *
 * \param instance  DMIC instance identifier
 * \param cfg       Pointer to the \ref dmic_data_path_config_t structure
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : Configuration successful
 * - DMIC_ERROR_INVALID_PARAM  : Invalid argument(s)
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC context or backend
 * - DMIC_ERROR_NOT_SUPPORTED  : Operation or option not supported in active backend
 */
static dmic_status_en dmic_config_fifo_data_path(dmic_ctx_t *ctx,
                                                  dmic_state_t *state,
                                                  const dmic_data_path_config_t *cfg)
{
    dmic_fifo_config_t staged_fifo_cfg;
    uint32_t fifo_ctr;
    uint32_t fifo_int_en;
    uint32_t threshold;
    uint32_t int_mask;
    staged_fifo_cfg = cfg->cfg.fifo;
    threshold = staged_fifo_cfg.threshold;
    if ((staged_fifo_cfg.enable) &&
        ((threshold == 0U) || (threshold > ctx->fifo_depth))) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    fifo_ctr = RX_FIFO_CTR(ctx->base_address);
    if (cfg->channel == DMIC_CH_0) {
        fifo_ctr &= DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_CLEAR;
        fifo_ctr |= DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH0_SET(threshold);
    } else {
        fifo_ctr &= DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_CLEAR;
        fifo_ctr |= DMIC_S_RX_FIFO_CTR__O_RX_CFG_AFULL_THRESHOLD_CH1_SET(threshold);
    }
    RX_FIFO_CTR(ctx->base_address) = fifo_ctr;

    fifo_int_en = RX_FIFO_INT_EN(ctx->base_address);
    int_mask = (fifo_int_en & DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_MASK) >>
               DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_POS;
    int_mask &= ~(1U << cfg->channel);
    if (staged_fifo_cfg.int_almost_full_enable) {
        int_mask |= (1U << cfg->channel);
    }
    fifo_int_en &= DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_CLEAR;
    fifo_int_en |= DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_AFULL_INT_EN_SET(int_mask);

    int_mask = (fifo_int_en & DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_MASK) >>
               DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_POS;
    int_mask &= ~(1U << cfg->channel);
    if (staged_fifo_cfg.int_full_enable) {
        int_mask |= (1U << cfg->channel);
    }
    fifo_int_en &= DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_CLEAR;
    fifo_int_en |= DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_FULL_INT_EN_SET(int_mask);

    int_mask = (fifo_int_en & DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_MASK) >>
               DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_POS;
    int_mask &= ~(1U << cfg->channel);
    if (staged_fifo_cfg.int_overflow_enable) {
        int_mask |= (1U << cfg->channel);
    }
    fifo_int_en &= DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_CLEAR;
    fifo_int_en |= DMIC_S_RX_FIFO_INT_EN__ADC_RX_FIFO_OVR_FLO_INT_EN_SET(int_mask);
    RX_FIFO_INT_EN(ctx->base_address) = fifo_int_en;

    state->fifo_cfg[cfg->channel] = staged_fifo_cfg;
    state->transfer_mode[cfg->channel] = DMIC_TRANSFER_MODE_FIFO;
    ctx->fifo_threshold = threshold;

    if (state->fifo_cfg[DMIC_CH_0].enable && state->fifo_cfg[DMIC_CH_1].enable) {
        state->buffer_mode = DMIC_BUFFER_MODE_INTERLEAVED;
    } else if (staged_fifo_cfg.enable) {
        state->buffer_mode = DMIC_BUFFER_MODE_PER_CHANNEL;
    } else if ((!state->fifo_cfg[DMIC_CH_0].enable) && (!state->fifo_cfg[DMIC_CH_1].enable)) {
        state->buffer_mode = DMIC_BUFFER_MODE_NONE;
    }

    return DMIC_OK;
}

/**
 * \brief Configure the DMIC data transfer path.
 *
 * Configures the data path for the specified DMIC channel using
 * FIFO or DMA transfer mode. Validates the configuration and
 * updates channel-specific transfer settings.
 *
 * \param instance DMIC instance identifier.
 * \param cfg      Pointer to the data path configuration.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                    : Configuration successful
 * - DMIC_ERROR_INVALID_PARAM   : Invalid parameter or configuration
 * - DMIC_ERROR_INVALID_CONTEXT : Capture active or instance not ready
 * - DMIC_ERROR_NOT_SUPPORTED   : Transfer mode not supported
 * - Other \ref dmic_status_en values returned by
 *   dmic_validate_instance() or dmic_validate_dma_config()
 */
dmic_status_en dmic_config_data_path(dmic_instance_en instance,
                                    const dmic_data_path_config_t *cfg)
{
    dmic_ctx_t *ctx;
    dmic_state_t *state;
    dmic_status_en status;

    status = dmic_validate_instance(instance, &ctx, &state);
    if (status != DMIC_OK) {
        return status;
    }

    if ((!dmic_is_instance_ready(state)) || (cfg == NULL) ||
        !DMIC_VALID_CHANNEL(cfg->channel)) {
        return DMIC_ERROR_INVALID_PARAM;
    }

    if (ctx->capture_active) {
        return DMIC_ERROR_INVALID_CONTEXT;
    }

    if (cfg->transfer_mode == DMIC_TRANSFER_MODE_FIFO) {
        return dmic_config_fifo_data_path(ctx, state, cfg);
    }

#if CONFIG_MODULE_DMA_ENABLED
    if (cfg->transfer_mode == DMIC_TRANSFER_MODE_DMA) {
        dmic_dma_config_t staged_dma_cfg;

        staged_dma_cfg = cfg->cfg.dma;
        status = dmic_validate_dma_config(&staged_dma_cfg);
        if (status != DMIC_OK) {
            return status;
        }

        state->dma_cfg[cfg->channel] = staged_dma_cfg;
        state->transfer_mode[cfg->channel] = DMIC_TRANSFER_MODE_DMA;

        if (staged_dma_cfg.frame_bytes > DMIC_SAMPLE_BYTES) {
            state->buffer_mode = DMIC_BUFFER_MODE_INTERLEAVED;
        } else {
            state->buffer_mode = DMIC_BUFFER_MODE_PER_CHANNEL;
        }

        return DMIC_OK;
    }
#endif

    return DMIC_ERROR_NOT_SUPPORTED;
}
