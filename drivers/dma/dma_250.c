/*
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
 * \file    dma_250.c
 *
 * \brief   This file contains API and local functions of the generic DMA 250 driver.
 *
 */
/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "dma_priv.h"
#include "dma_250.h"
#include "clk.h"
#include "cache.h"
#include <stdlib.h>
#include "mpu.h"
#include "irq.h"
/*******************************************************************************
*                               Macro definitions
*******************************************************************************/
#define DMA_WORD_SIZE               sizeof(uint32_t)
#define DMA_XSIZEHI_SHIFT           16
#define DMA_SEC_CHCFG_PRIO_MASK     0x7
#define DMA_2BIT_MAX                0x3U
#define DMA_8BIT_MAX                0xFFU
#define DMA_16BIT_MAX               0xFFFFU
#define DMA_32B_ALIGN_MASK          0x1FU

/*******************************************************************************
*                           Variable Declarations
*******************************************************************************/

extern dma_ctx_t * dma_ctx_map[DMA_INSTANCE_COUNT];
SemaphoreHandle_t dma_250_done_semaphore = NULL;
static SemaphoreHandle_t dma_250_mutex = NULL;
static uint32_t g_dma_250_channel = 0;
static volatile int g_dma_250_channel_acquired = 0;

/******************************************************************************
*                             Function definitions
******************************************************************************/
/**
 * \brief   Helper to get the DMA context struct based on instance id.
 *
 * \param   id DMA instance ID.
 *
 * \return  Context pointer from DMA context map.
 */
__STATIC_INLINE dma_ctx_t *get_dma_ctx(dma_instance_en id)
{
    return dma_ctx_map[id];
}

/**
 * \brief Update channel capability attributes for a DMA instance.
 *
 * \param ctx Pointer to DMA context.
 */
static void dma_250_update_channel_attrs(dma_ctx_t *ctx)
{
    /* Variable Declarations */
    uint32_t channel = 0;
    uint32_t cfg1 = 0;

    for (channel = 0; channel < ctx->number_of_channels; ++channel) {
        cfg1 = DMA_CH_BUILDCFG1(ctx->base_secure, channel);
        dma_channel_attr_t *attr = &ctx->channel_attrs[channel];
        attr->support_2d = DMA_CH_REG_GET_FIELD(DMACH_CH_BUILDCFG1, cfg1, HAS_2D);
        attr->wrap_supported = DMA_CH_REG_GET_FIELD(DMACH_CH_BUILDCFG1, cfg1, HAS_WRAP);
        attr->template_supported = DMA_CH_REG_GET_FIELD(DMACH_CH_BUILDCFG1, cfg1, HAS_TMPLT);
        attr->cmd_link_supported = DMA_CH_REG_GET_FIELD(DMACH_CH_BUILDCFG1, cfg1, HAS_CMDLINK);
        attr->is_free = true;
    }
}

/**
 * \brief Initialize the specified DMA instance.
 *
 * Sets up hardware, enables IRQs, and prepares DMA channels for use.
 *
 * \param id DMA instance ID.
 *
 * \return DMA_OK on success, or an error code if initialization fails.
 */
INIT_CODE dma_status_en dma_250_init(dma_instance_en id)
{
    /* Variable Declarations */
    uint32_t cfg0 = 0;

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (ctx->state == DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_ALREADY_INITIALIZED;
    }

    dma_soc_init(id);

    /* Get number of channels from BUILDCFG0 of channel 0 */
    cfg0 = ctx->base_secure->DMA_BUILDCFG0;
    uint32_t hw_num_channels = DMA_REG_GET_FIELD(DMA_BUILDCFG0, cfg0, NUM_CHANNELS);

    if (hw_num_channels == 0) {
        dma_soc_deinit(id);
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Bound active channel count to statically allocated capacity */
    if (hw_num_channels < ctx->number_of_channels) {
        ctx->number_of_channels = hw_num_channels;
    }

    /* Clear static buffers for fresh init */
    memset(ctx->channel_attrs, 0, sizeof(dma_channel_attr_t) * ctx->number_of_channels);
    memset(ctx->channel_configs, 0, sizeof(dma_channel_config_t) * ctx->number_of_channels);    /* Initialize channel attributes */

    /* Initialize channel attributes */
    dma_250_update_channel_attrs(ctx);

    ctx->num_of_in_trigger_lines = ((ctx->base_secure->DMA_BUILDCFG1 &
                                   DMA_DMA_BUILDCFG1__NUM_TRIGGER_IN_MASK) >>
                                   DMA_DMA_BUILDCFG1__NUM_TRIGGER_IN_POS);

    DMA_SCFG_TRIGINSEC0(ctx->base_secure) = 0x0UL;

    ctx->mutex = xSemaphoreCreateBinaryStatic(&ctx->mutex_buf);
    if (!ctx->mutex) {
        return DMA_ERROR_SEMAPHORE_ALLOC;
    }
    xSemaphoreGive(ctx->mutex);

    ctx->state = DMA_INSTANCE_INITIALIZED;

    return DMA_OK;
}

/**
 * \brief De-initialize a DMA instance.
 *
 * Stops all channels and releases resources for the given DMA instance.
 *
 * \param id DMA controller instance ID.
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_deinit(dma_instance_en id)
{
    /* Variable Declarations */
    dma_status_en rc = DMA_OK;

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (ctx->state == DMA_INSTANCE_NOT_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    for (uint32_t channel = 0; channel < ctx->number_of_channels; ++channel) {
        if ((rc = dma_250_abort_transfer(id, channel)) != DMA_OK) {
            return rc;
        }
    }

    DMA_SCFG_TRIGINSEC0(ctx->base_secure) = 0x0UL;

    dma_soc_deinit(id);

    if (ctx->mutex) {
        vSemaphoreDelete(ctx->mutex);
        ctx->mutex = NULL;
    }

    /* Static buffers: nothing to free. Clear minimal state */
    if (ctx->channel_attrs && ctx->number_of_channels) {
        memset(ctx->channel_attrs, 0, sizeof(dma_channel_attr_t) * ctx->number_of_channels);
    }

    if (ctx->channel_configs && ctx->number_of_channels) {
        memset(ctx->channel_configs, 0, sizeof(dma_channel_config_t) * ctx->number_of_channels);
    }

    ctx->state = DMA_INSTANCE_NOT_INITIALIZED;

    return rc;
}

/**
 * \brief Check if a DMA channel matches the requested attributes.
 *
 * \param req_attr Pointer to requested attributes.
 * \param ch_attr  Pointer to channel's current attributes.
 *
 * \return true if the channel matches all requested attributes, false otherwise.
 */
static inline bool dma_250_channel_matches_attr(const dma_channel_attr_t *req_attr,
                                              const dma_channel_attr_t *ch_attr)
{
    if (!ch_attr->is_free) {
        return false;
    }
    if (req_attr->required_fifo_depth != DMA_CHANNEL_FIFO_DEPTH_ANY &&
        req_attr->required_fifo_depth != ch_attr->required_fifo_depth) {
        return false;
    }
    if (req_attr->support_2d && !ch_attr->support_2d) {
        return false;
    }
    if (req_attr->template_supported && !ch_attr->template_supported) {
        return false;
    }
    if (req_attr->cmd_link_supported && !ch_attr->cmd_link_supported) {
        return false;
    }

    return true;
}

/**
 * \brief Request a DMA channel from the specified instance.
 *
 * Allocates a DMA channel based on the provided attributes.
 *
 * \param id DMA instance ID.
 * \param channel Pointer to store allocated channel index.
 * \param attr Desired channel attributes.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_channel_request(dma_instance_en id, uint32_t *channel, dma_channel_attr_t *attr)
{
    /* Variable Declarations */
    dma_status_en rc = DMA_ERROR_NO_CHANNELS;

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Validate input pointers */
    if (!channel || !attr) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    /* Take mutex for thread safety */
    if (xSemaphoreTake(ctx->mutex, portMAX_DELAY) != pdTRUE) {
        return DMA_ERROR_SEMAPHORE_ALLOC;
    }

    for (uint32_t i = 0; i < ctx->number_of_channels; i++) {
        dma_channel_attr_t *ch_attr = &ctx->channel_attrs[i];
        if (dma_250_channel_matches_attr(attr, ch_attr)) {
            ch_attr->is_free = false;

            /* Decide base address based on security attributes */
            if (attr->security == DMA_SECURITY_NON_SECURE) {
                ch_attr->base_address = (uint32_t)(ctx->base_non_secure);
            } else {
                ch_attr->base_address = (uint32_t)(ctx->base_secure);
            }

            DMA_SEC_CHPTR(ch_attr->base_address) |= i & DMA_SEC_CHPTR__CHPTR_MASK;
            DMA_SEC_CHCFG(ch_attr->base_address) |= DMA_SEC_CHCFG__CHPRIV_SET(1);
            /* Copy attributes back to user */
            *attr = *ch_attr;
            *channel = i;
            rc = DMA_OK;
            break;
        }
    }
    xSemaphoreGive(ctx->mutex);

    return rc;
}

/**
 * \brief Request a specific DMA channel.
 *
 * Attempts to allocate the given channel index.
 *
 * \param id DMA instance ID.
 * \param channel Channel index to allocate.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_request_channel_specific(dma_instance_en id, uint32_t channel)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    if (xSemaphoreTake(ctx->mutex, portMAX_DELAY) != pdTRUE) {
        return DMA_ERROR_SEMAPHORE_ALLOC;
    }

    dma_channel_attr_t *ch_attr = &ctx->channel_attrs[channel];

    /* Check if already in use */
    if (!ch_attr->is_free) {
        xSemaphoreGive(ctx->mutex);
        return DMA_ERROR_CHANNEL_BUSY;
    } else {
        /* Mark channel as used */
        ch_attr->is_free = false;
    }

    xSemaphoreGive(ctx->mutex);

    return DMA_OK;
}

/**
 * \brief Get the mapped DMA channel for a given peripheral.
 *
 * This function retrieves the DMA channel mapped to a specific peripheral
 * instance based on the DMA instance, peripheral type, and transfer direction.
 * The mapping is obtained from the SoC-specific configuration.
 *
 * \param id                 DMA instance identifier.
 * \param periph             Peripheral type.
 * \param periph_instance    Peripheral instance index.
 * \param is_tx              Transfer direction flag (true for TX, false for RX).
 * \param preferred_channel  Pointer to store the mapped DMA channel.
 *
 * \return Status of the operation:
 *         - DMA_OK                         : Successfully retrieved mapped channel
 *         - DMA_ERROR_INVALID_PARAMETER    : preferred_channel is NULL
 *         - DMA_ERROR_PERIPH_INVALID_INSTANCE : Invalid peripheral or mapping not found
 */
static dma_status_en dma_250_peripheral_get_mapped_channel(dma_instance_en id,
                                                           dma_peripheral_type_en periph,
                                                           uint32_t periph_instance,
                                                           bool is_tx,
                                                           uint32_t *preferred_channel)
{
    if (!preferred_channel) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (!dma_soc_get_peripheral_mapped_channel(id, periph, periph_instance, is_tx,
                                               preferred_channel)) {
        return DMA_ERROR_PERIPH_INVALID_INSTANCE;
    }

    return DMA_OK;
}

/**
 * \brief Allocate a DMA channel mapped to a given peripheral and apply default security attributes.
 *
 * This function:
 * - Validates input parameters and DMA instance.
 * - Retrieves the SoC-mapped DMA channel for the specified peripheral and direction.
 * - Allocates the mapped channel using a specific-channel request.
 * - Programs secure and privileged attributes for the allocated channel.
 * - Returns the allocated channel index and optionally its attributes.
 *
 * \param id                DMA instance identifier.
 * \param channel           Output pointer to store the allocated channel index (must not be NULL).
 * \param attr              Optional pointer to receive channel attributes (can be NULL).
 * \param periph            Peripheral type for which DMA is requested.
 * \param periph_instance   Peripheral instance index.
 * \param is_tx             Transfer direction (true = TX, false = RX).
 *
 * \return Status code:
 *         - DMA_OK                          : Success
 *         - DMA_ERROR_INVALID_PARAMETER     : NULL pointer (channel/ctx) or invalid context
 *         - DMA_ERROR_INVALID_INSTANCE      : Invalid DMA instance ID
 *         - DMA_ERROR_PERIPH_INVALID_INSTANCE : No valid mapping for given peripheral
 *         - DMA_ERROR_INVALID_CHANNEL       : Mapped channel exceeds available range
 *         - (propagated error)              : Failure from channel allocation API
 */
dma_status_en dma_250_peripheral_channel_request(dma_instance_en id, uint32_t *channel,
                                                 dma_channel_attr_t *attr,
                                                 dma_peripheral_type_en periph,
                                                 uint32_t periph_instance,
                                                 bool is_tx)
{
    dma_status_en rc = DMA_OK;
    dma_ctx_t *ctx = NULL;
    uint32_t preferred_channel = UINT32_MAX;

    if (!channel) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    rc = dma_250_peripheral_get_mapped_channel(id, periph, periph_instance, is_tx,
                                               &preferred_channel);
    if (rc != DMA_OK) {
        return rc;
    }

    if (preferred_channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    rc = dma_250_request_channel_specific(id, preferred_channel);
    if (rc != DMA_OK) {
        return rc;
    }

    ctx->channel_attrs[preferred_channel].base_address = (uint32_t)(ctx->base_secure);
    ctx->channel_attrs[preferred_channel].security = DMA_SECURITY_SECURE;
    ctx->channel_attrs[preferred_channel].privilege = DMA_PRIVILEGE_PRIVILEGED;
    DMA_SEC_CHPTR(ctx->channel_attrs[preferred_channel].base_address) |=
        preferred_channel & DMA_SEC_CHPTR__CHPTR_MASK;
    DMA_SEC_CHCFG(ctx->channel_attrs[preferred_channel].base_address) |=
        DMA_SEC_CHCFG__CHPRIV_SET(1);

    *channel = preferred_channel;
    if (attr) {
        *attr = ctx->channel_attrs[preferred_channel];
    }

    return DMA_OK;
}

/**
 * \brief Retrieve DMA trigger selection for a given peripheral.
 *
 * This function fetches the DMA trigger input selection associated with
 * a specific peripheral instance and transfer direction using SoC-specific
 * mapping.
 *
 * \param id               DMA instance identifier.
 * \param periph           Peripheral type.
 * \param periph_instance  Peripheral instance index.
 * \param is_tx            Transfer direction (true = TX, false = RX).
 * \param trig_sel         Output pointer to store trigger selection (must not be NULL).
 *
 * \return Status code:
 *         - DMA_OK                          : Successfully retrieved trigger selection
 *         - DMA_ERROR_INVALID_INSTANCE      : Invalid DMA instance ID
 *         - DMA_ERROR_INVALID_PARAMETER     : NULL trig_sel pointer
 *         - DMA_ERROR_PERIPH_INVALID_INSTANCE : No valid mapping for given peripheral
 */
dma_status_en dma_250_peripheral_get_trigger_sel(dma_instance_en id,
                                                 dma_peripheral_type_en periph,
                                                 uint32_t periph_instance,
                                                 bool is_tx,
                                                 dma_trigger_in_sel_en *trig_sel)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    if (!trig_sel) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (!dma_soc_get_peripheral_trigger_sel(id, periph, periph_instance, is_tx, trig_sel)) {
        return DMA_ERROR_PERIPH_INVALID_INSTANCE;
    }

    return DMA_OK;
}

/**
 * \brief Check if a DMA channel is active.
 *
 * \param id DMA instance ID.
 * \param channel Channel index to check.
 * \param active Sets whether channel is active or inactive
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_channel_is_active(dma_instance_en id, uint32_t channel, bool *active)
{
    /* Variable Declarations */
    uint32_t status = 0;

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx || !active) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    dma_250_get_status(id, channel, &status);

    *active = !(DMA_IS_DONE(status) || DMA_IS_STOPPED(status) || DMA_IS_DISABLED(status));

    return DMA_OK;
}

/**
 * \brief Release a DMA channel.
 *
 * Marks the specified channel as free.
 *
 * \param id DMA instance ID.
 * \param channel Channel index to release.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_free_channel(dma_instance_en id, uint32_t channel)
{
    /* Variable Declarations */
    dma_status_en rc = DMA_OK;

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    if (xSemaphoreTake(ctx->mutex, portMAX_DELAY) != pdTRUE) {
        return DMA_ERROR_SEMAPHORE_ALLOC;
    }

    dma_channel_attr_t *ch_attr = &ctx->channel_attrs[channel];

    if (ch_attr->is_free) {
        rc = DMA_ERROR_INVALID_CHANNEL;
        goto done;
    }

    ch_attr->is_free = true;
    memset(&ctx->channel_configs[channel], 0, sizeof(dma_channel_config_t));
    rc = DMA_OK;

    done:
    xSemaphoreGive(ctx->mutex);

    return rc;
}

/**
 * \brief Set the DMA source address.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param addr Source address.
 */
static inline void dma_250_set_src_addr(uint32_t base, uint32_t channel, uint32_t addr)
{
    DMA_CH_SRCADDR(base, channel) = addr;
    if (is_tcm_memory(addr)) {
        DMA_CH_SRCADDRHI(base, channel) = 1;
    }
}

/**
 * \brief Set the DMA destination address.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param addr Destination address.
 */
static inline void dma_250_set_dest_addr(uint32_t base, uint32_t channel, uint32_t addr)
{
    DMA_CH_DESADDR(base, channel) = addr;
    if (is_tcm_memory(addr)) {
        DMA_CH_DESADDRHI(base, channel) = 1;
    }
}

/**
 * \brief Configure DMA source transfer settings.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param nonsecure Non-secure attribute
 * \param maxburstlen Maximum burst length.
 * \param memattr Memory attribute
 * \param shareability Shareability attribute
 * \param src_trans_cfg Pointer to store source transfer config. (Descriptor use)
 */
static inline void dma_250_set_src_transcfg(uint32_t base, uint32_t channel, uint32_t nonsecure,
                                        uint32_t maxburstlen, uint32_t memattr,
                                        uint32_t shareability, uint32_t *src_trans_cfg)
{
    uint32_t val = DMA_DMACH_CH_SRCTRANSCFG__SRCNONSECATTR_SET(nonsecure) |
                   DMA_DMACH_CH_SRCTRANSCFG__SRCMAXBURSTLEN_SET(maxburstlen) |
                   DMA_DMACH_CH_SRCTRANSCFG__SRCMEMATTRLO_SET(memattr) |
                   DMA_DMACH_CH_SRCTRANSCFG__SRCSHAREATTR_SET(shareability) |
                   DMA_DMACH_CH_SRCTRANSCFG__SRCPRIVATTR_SET(1U);

    if (src_trans_cfg == NULL) {
        DMA_CH_SRCTRANSCFG(base, channel) = val;
    } else {
        *src_trans_cfg = val;
    }
}

/**
 * \brief Configure DMA destination transfer settings.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param nonsecure Non-secure attribute
 * \param maxburstlen Maximum burst length.
 * \param memattr Memory attribute
 * \param shareability Shareability attribute.
 * \param dest_trans_cfg Pointer to store destination transfer config.(Descriptor use)
 */
static inline void dma_250_set_dest_transcfg(uint32_t base, uint32_t channel,
                                         uint32_t nonsecure, uint32_t maxburstlen,
                                         uint32_t memattr, uint32_t shareability,
                                         uint32_t *dest_trans_cfg)
{
    uint32_t val = DMA_DMACH_CH_DESTRANSCFG__DESNONSECATTR_SET(nonsecure ? 1U : 0U) |
                   DMA_DMACH_CH_DESTRANSCFG__DESMAXBURSTLEN_SET(maxburstlen) |
                   DMA_DMACH_CH_DESTRANSCFG__DESMEMATTRLO_SET(memattr & DMA_8BIT_MAX) |
                   DMA_DMACH_CH_DESTRANSCFG__DESSHAREATTR_SET(shareability & DMA_2BIT_MAX) |
                   DMA_DMACH_CH_DESTRANSCFG__DESPRIVATTR_SET(1U);

    if (dest_trans_cfg == NULL) {
        DMA_CH_DESTRANSCFG(base, channel) = val;
    } else {
        *dest_trans_cfg = val;
    }
}

/**
 * \brief Configure DMA transfer size.
 *
 * Sets source and destination transfer sizes, and optionally
 * their high bits, for large transfers. Writes to the register
 * or stores for descriptor usage.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param src_x_size Source transfer size.
 * \param dest_x_size Destination transfer size.
 * \param xsize Pointer to store xsize.(Descriptor use)
 * \param xsize_high Pointer to store xsize high.(Descriptor use)
 */
static inline void dma_250_set_xsize(uint32_t base, uint32_t channel,
                                 uint32_t src_x_size, uint32_t dest_x_size,
                                 uint32_t *xsize, uint32_t *xsize_high)
{
    uint32_t val = DMA_DMACH_CH_XSIZE__SRCXSIZE_SET(src_x_size) |
                   DMA_DMACH_CH_XSIZE__DESXSIZE_SET(dest_x_size);

    uint32_t val_high = 0;
    if (src_x_size > DMA_16BIT_MAX || dest_x_size > DMA_16BIT_MAX) {
        val_high = DMA_DMACH_CH_XSIZEHI__SRCXSIZEHI_SET(src_x_size >> DMA_XSIZEHI_SHIFT) |
                   DMA_DMACH_CH_XSIZEHI__DESXSIZEHI_SET(dest_x_size >> DMA_XSIZEHI_SHIFT);
    }

    if (xsize == NULL || xsize_high == NULL) {
        DMA_CH_XSIZE(base, channel) = val;
        DMA_CH_XSIZEHI(base, channel) = val_high;
    } else {
        *xsize = val;
        if (xsize_high) {
            *xsize_high = val_high;
        }
    }
}

/**
 * \brief Configure DMA address increment.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param src_inc Source increment.
 * \param dest_inc Destination increment.
 * \param xaddrinc Pointer to store address increment.(Descriptor use)
 */
static inline void dma_250_set_xaddrinc(uint32_t base, uint32_t channel, uint32_t src_inc,
                                    uint32_t dest_inc, uint32_t *xaddrinc)
{
    uint32_t val = DMA_DMACH_CH_XADDRINC__SRCXADDRINC_SET(src_inc) |
                   DMA_DMACH_CH_XADDRINC__DESXADDRINC_SET(dest_inc);

    if (xaddrinc == NULL) {
        DMA_CH_XADDRINC(base, channel) = val;
    } else {
        *xaddrinc = val;
    }
}

/**
 * \brief Configure DMA template settings.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param src_size Source template size.
 * \param dest_size Destination template size.
 * \param src_template Source template address.
 * \param dest_template Destination template address.
 * \param tmpltcfg Pointer to store template config.(Descriptor use)
 * \param srctmplt Pointer to store source template.(Descriptor use)
 * \param destmplt Pointer to store destination template.(Descriptor use)
 */
static inline void dma_250_set_template_cfg(uint32_t base, uint32_t channel,
                                        uint32_t src_size, uint32_t dest_size,
                                        uint32_t src_template, uint32_t dest_template,
                                        uint32_t *tmpltcfg, uint32_t *srctmplt,
                                        uint32_t *destmplt)
{
    uint32_t tmpltcfg_val = DMA_DMACH_CH_TMPLTCFG__SRCTMPLTSIZE_SET(src_size) |
                            DMA_DMACH_CH_TMPLTCFG__DESTMPLTSIZE_SET(dest_size);

    if (tmpltcfg == NULL || srctmplt == NULL || destmplt == NULL) {
        DMA_CH_TMPLTCFG(base, channel) = tmpltcfg_val;
        DMA_CH_SRCTMPLT(base, channel) = src_template;
        DMA_CH_DESTMPLT(base, channel) = dest_template;
    } else {
        *tmpltcfg = tmpltcfg_val;
        if (srctmplt) {
            *srctmplt = src_template;
        }
        if (destmplt) {
            *destmplt = dest_template;
        }
    }
}

/**
 * \brief Configure DMA control settings.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param unit_size Transfer unit size.
 * \param x_type X-axis transfer type.
 * \param y_type Y-axis transfer type (used only if is_2d is true).
 * \param is_2d True to enable 2D transfer mode, false for 1D mode.
 * \param ctrl Pointer to store the control value.(Descriptor use)
 */

static inline void dma_250_set_ctrl(uint32_t base, uint32_t channel, uint32_t unit_size,
                                uint32_t x_type, uint32_t y_type, bool is_2d, uint32_t *ctrl)
{
    uint32_t val = DMA_DMACH_CH_CTRL__TRANSIZE_SET(unit_size) |
                   DMA_DMACH_CH_CTRL__XTYPE_SET(x_type);

    if (is_2d) {
        val |= DMA_DMACH_CH_CTRL__YTYPE_SET(y_type);
    }

    if (ctrl == NULL) {
        DMA_CH_CTRL(base, channel) = val;
    } else {
        *ctrl = val;
    }
}

/**
 * \brief Configure DMA auto settings.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param cfg Auto-restart configuration.
 * \param autocfg Pointer to store the auto config value.(Descriptor use)
 */
static inline void dma_250_set_autocfg(uint32_t base, uint32_t channel,
                                   const dma_auto_restart_config_t *cfg,
                                   uint32_t *autocfg)
{
    uint32_t val = 0;

    if (cfg->enable_auto_restart) {
        if (cfg->infinite_restart) {
            val = DMA_DMACH_CH_AUTOCFG__CMDRESTARTINFEN_SET(1);
        } else {
            val = DMA_DMACH_CH_AUTOCFG__CMDRESTARTCNT_SET(cfg->restart_count);
        }
    }

    if (autocfg == NULL) {
        DMA_CH_AUTOCFG(base, channel) = val;
    } else {
        *autocfg = val;
    }
}

/**
 * \brief Configure DMA channel priority and privilege level.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param priority Priority value (masked with DMA_SEC_CHCFG_PRIO_MASK).
 * \param privileged Privilege level (true = privileged, false = unprivileged).
 * \param out_cfg Pointer to store the priority value.(Descriptor use)
 */
static inline void dma_250_set_priority_privilege(uint32_t base, uint32_t channel,
                                    uint32_t priority, bool privileged,
                                    uint32_t *out_cfg)
{
    if (out_cfg == NULL) {
        DMA_SEC_CHCFG(base) =
            (DMA_SEC_CHCFG(base) & ~(DMA_SEC_CHCFG_PRIO_MASK << (channel * 4))) |
            ((priority & DMA_SEC_CHCFG_PRIO_MASK) << (channel * 4));

        if (privileged) {
            DMA_SEC_CHCFG(base) |= (1 << channel);
        } else {
            DMA_SEC_CHCFG(base) &= ~(1 << channel);
        }
    } else {
        *out_cfg = priority;
    }
}

/**
 * \brief Configure DMA Y-dimension sizes.
 *
 * Sets the source and destination Y sizes for the specified channel,
 * or stores the configuration value for descriptor use.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param src_y_size Source Y size.
 * \param dest_y_size Destination Y size.
 * \param ysize Pointer to store the Y size value.(Descriptor use)
 */
static inline void dma_250_set_ysize(uint32_t base, uint32_t channel, uint32_t src_y_size,
                                 uint32_t dest_y_size, uint32_t *ysize)
{
    uint32_t val = DMA_DMACH_CH_YSIZE__SRCYSIZE_SET(src_y_size) |
                   DMA_DMACH_CH_YSIZE__DESYSIZE_SET(dest_y_size);

    if (ysize == NULL) {
        DMA_CH_YSIZE(base, channel) = val;
    } else {
        *ysize = val;
    }
}

/**
 * \brief Configure DMA Y-dimension address stride.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param src_stride Source Y address stride.
 * \param dest_stride Destination Y address stride.
 * \param yaddrstride Pointer to store the Y address stride value.(Descriptor use)
 */
static inline void dma_250_set_yaddrstride(uint32_t base, uint32_t channel,
                                       uint32_t src_stride, uint32_t dest_stride,
                                       uint32_t *yaddrstride)
{
    uint32_t val = DMA_DMACH_CH_YADDRSTRIDE__SRCYADDRSTRIDE_SET(src_stride) |
                   DMA_DMACH_CH_YADDRSTRIDE__DESYADDRSTRIDE_SET(dest_stride);

    if (yaddrstride == NULL) {
        DMA_CH_YADDRSTRIDE(base, channel) = val;
    } else {
        *yaddrstride = val;
    }
}

/**
 * \brief Configure DMA source trigger input.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param trig_type Source trigger type.
 * \param trig_mode Source trigger mode.
 * \param block_size Source trigger block size.
 */
static inline void dma_250_set_srctrigincfg(uint32_t base, uint32_t channel,
                                        uint32_t trig_type, uint32_t trig_mode,
                                        uint32_t block_size)
{
    uint32_t val = DMA_DMACH_CH_SRCTRIGINCFG__SRCTRIGINTYPE_SET(trig_type) |
                   DMA_DMACH_CH_SRCTRIGINCFG__SRCTRIGINMODE_SET(trig_mode) |
                   DMA_DMACH_CH_SRCTRIGINCFG__SRCTRIGINBLKSIZE_SET(block_size);
    DMA_CH_SRCTRIGINCFG(base, channel) = val;
}

/**
 * \brief Configure DMA destination trigger input.
 *
 * \param base DMA base address.
 * \param channel DMA channel number.
 * \param trig_type Destination trigger type.
 * \param trig_mode Destination trigger mode.
 * \param block_size Destination trigger block size.
 * \param trig_in_sel Destination trigger selector.
 */
static inline void dma_250_set_destrigincfg(uint32_t base, uint32_t channel,
                                        uint32_t trig_type, uint32_t trig_mode,
                                        uint32_t block_size, uint32_t trig_in_sel)
{
    uint32_t val = DMA_DMACH_CH_DESTRIGINCFG__DESTRIGINTYPE_SET(trig_type) |
                   DMA_DMACH_CH_DESTRIGINCFG__DESTRIGINMODE_SET(trig_mode) |
                   DMA_DMACH_CH_DESTRIGINCFG__DESTRIGINBLKSIZE_SET(block_size) |
                   DMA_DMACH_CH_DESTRIGINCFG__DESTRIGINSEL_SET(trig_in_sel);
    DMA_CH_DESTRIGINCFG(base, channel) = val;
}

/**
 * \brief Enable DMA source trigger input in control register.
 *
 * \param base DMA instance base address.
 * \param channel DMA channel index.
 */
static inline void dma_250_enable_src_trigger_in_ctrl(uint32_t base, uint32_t channel)
{
    uint32_t ctrl_val = DMA_CH_CTRL(base, channel);
    ctrl_val |= DMA_DMACH_CH_CTRL__USESRCTRIGIN_MASK;
    DMA_CH_CTRL(base, channel) = ctrl_val;
}

/**
 * \brief Enable DMA destination trigger input in control register.
 *
 * \param base DMA instance base address.
 * \param channel DMA channel index.
 */
static inline void dma_250_enable_des_trigger_in_ctrl(uint32_t base, uint32_t channel)
{
    uint32_t ctrl_val = DMA_CH_CTRL(base, channel);
    ctrl_val |= DMA_DMACH_CH_CTRL__USEDESTRIGIN_MASK;
    DMA_CH_CTRL(base, channel) = ctrl_val;
}

/**
 * \brief Set DMA source software trigger type.
 *
 * \param base DMA instance base address.
 * \param channel DMA channel index.
 * \param sw_trig_type Trigger type.
 */
static inline void dma_250_set_src_swtrig_type(uint32_t base, uint32_t channel, uint32_t sw_trig_type)
{
    uint32_t cmd_val = DMA_CH_CMD(base, channel);
    cmd_val &= ~DMA_DMACH_CH_CMD__SRCSWTRIGINTYPE_MASK;
    cmd_val |= DMA_DMACH_CH_CMD__SRCSWTRIGINTYPE_SET(sw_trig_type);
    DMA_CH_CMD(base, channel) = cmd_val;
}

/**
 * \brief Set DMA done type.
 *
 * \param base DMA instance base address.
 * \param channel DMA channel index.
 * \param done_type Done type value to set.
 */
static inline void dma_250_set_done_type(uint32_t base, uint32_t channel, uint32_t done_type)
{
    DMA_CH_CTRL(base, channel) =
        (DMA_CH_CTRL(base, channel) & ~DMA_DMACH_CH_CTRL__DONETYPE_MASK) |
        DMA_DMACH_CH_CTRL__DONETYPE_SET(done_type);
}

/**
 * \brief Configure register reload type for a DMA channel.
 *
 * \param base DMA instance base address.
 * \param channel DMA channel index.
 * \param reload_type Value to set for register reload type
 */
static inline void dma_250_set_reg_reload_type(uint32_t base, uint32_t channel, uint32_t reload_type)
{
    DMA_CH_CTRL(base, channel) |= DMA_DMACH_CH_CTRL__REGRELOADTYPE_SET(reload_type);
}

/**
 * \brief Configure source memory attributes for a DMA channel.
 *
 * \param base       DMA base address.
 * \param channel    Channel index.
 * \param memattr    Memory attribute value.
 * \param shareattr  Shareability attribute value.
 */
static void dma_250_channel_set_srcmemattr(uint32_t base, uint32_t channel,
                                       uint32_t memattr, uint32_t shareattr)
{
    uint32_t reg_val = DMA_CH_SRCTRANSCFG(base, channel);

    reg_val &= ~(DMA_DMACH_CH_SRCTRANSCFG__SRCMEMATTRLO_MASK |
                 DMA_DMACH_CH_SRCTRANSCFG__SRCMEMATTRHI_MASK |
                 DMA_DMACH_CH_SRCTRANSCFG__SRCSHAREATTR_MASK);

    reg_val |= DMA_DMACH_CH_SRCTRANSCFG__SRCMEMATTRLO_SET(memattr & DMA_8BIT_MAX) |
               DMA_DMACH_CH_SRCTRANSCFG__SRCMEMATTRHI_SET((memattr >> 8) & DMA_8BIT_MAX) |
               DMA_DMACH_CH_SRCTRANSCFG__SRCSHAREATTR_SET(shareattr & DMA_2BIT_MAX);

    DMA_CH_SRCTRANSCFG(base, channel) = reg_val;
}

/**
 * \brief Configure destination memory attributes for a DMA channel.
 *
 * \param base       DMA base address.
 * \param channel    Channel index.
 * \param memattr    Memory attribute value.
 * \param shareattr  Shareability attribute value.
 */
static void dma_250_channel_set_desmemattr(uint32_t base, uint32_t channel,
                                       uint32_t memattr, uint32_t shareattr)
{
    uint32_t reg_val = DMA_CH_DESTRANSCFG(base, channel);

    /* Clear memory attribute and shareability fields */
    reg_val &= ~(DMA_DMACH_CH_DESTRANSCFG__DESMEMATTRLO_MASK |
                 DMA_DMACH_CH_DESTRANSCFG__DESMEMATTRHI_MASK |
                 DMA_DMACH_CH_DESTRANSCFG__DESSHAREATTR_MASK);

    /* Set new memory attributes and shareability */
    reg_val |= DMA_DMACH_CH_DESTRANSCFG__DESMEMATTRLO_SET(memattr & DMA_8BIT_MAX) |
               DMA_DMACH_CH_DESTRANSCFG__DESMEMATTRHI_SET((memattr >> 8) & DMA_8BIT_MAX) |
               DMA_DMACH_CH_DESTRANSCFG__DESSHAREATTR_SET(shareattr & DMA_2BIT_MAX);

    DMA_CH_DESTRANSCFG(base, channel) = reg_val;
}

/**
 * \brief Prepare a DMA transfer for a channel.
 *
 * Configures the channel with the given transfer settings.
 *
 * \param id DMA instance ID.
 * \param ch Channel index to configure.
 * \param config Pointer to DMA channel configuration.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_prepare_transfer(dma_instance_en id, uint32_t channel,
                                   dma_channel_config_t *config)
{
    bool is_1d, is_2d = false;
    dma_1d_config_t *cfg1d = NULL;
    dma_2d_config_t *cfg2d = NULL;
    uint32_t src_addr = 0, dest_addr = 0;
    struct mpu_memattr memattr;
    uint32_t base = 0;

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    if (!config) {
        return DMA_ERROR_INVALID_CONFIG;
    }

    is_1d = (config->mode == DMA_TRANSFER_MODE_1D);
    is_2d = (config->mode == DMA_TRANSFER_MODE_2D);
    if (!is_1d && !is_2d) {
        return DMA_ERROR_INVALID_CONFIG;
    }

    cfg1d = &config->config_1d;
    cfg2d = &config->config_2d;

    src_addr  = is_1d ? cfg1d->src_addr  : cfg2d->src_addr;
    dest_addr = is_1d ? cfg1d->dest_addr : cfg2d->dest_addr;

    if (!src_addr || !dest_addr) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    base = ctx->channel_attrs[channel].base_address;
    DMA_CH_CMD(base, channel) = DMA_CH_CMD_CLEARCMD;

    dma_250_set_src_addr(base, channel, src_addr);
    dma_250_set_dest_addr(base, channel, dest_addr);

    if (mpu_get_memattr((void *)src_addr, &memattr, false) != MPU_OK) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    dma_250_channel_set_srcmemattr(base, channel,
                               memattr.mpu_attribute, memattr.mpu_shareability);
    dma_250_set_src_transcfg(base, channel, memattr.nonsecure,
                         is_1d ? cfg1d->src_burst_size : cfg2d->src_burst_size,
                         memattr.mpu_attribute, memattr.mpu_shareability, NULL);

    if (mpu_get_memattr((void *)dest_addr, &memattr, true) != MPU_OK) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    dma_250_channel_set_desmemattr(base, channel,
                               memattr.mpu_attribute, memattr.mpu_shareability);
    dma_250_set_dest_transcfg(base, channel, memattr.nonsecure,
                          is_1d ? cfg1d->dest_burst_size : cfg2d->dest_burst_size,
                          memattr.mpu_attribute, memattr.mpu_shareability, NULL);

    if (is_1d) {
        dma_250_set_xsize(base, channel, cfg1d->transfer_size, cfg1d->transfer_size,
                      NULL, NULL);

        dma_250_set_ctrl(base, channel, cfg1d->unit_size, cfg1d->x_type, 0, false, NULL);

        dma_250_set_xaddrinc(base, channel, cfg1d->src_x_increment, cfg1d->dest_x_increment, NULL);

        if (cfg1d->template_config.enable_template) {
            dma_250_set_template_cfg(base, channel,
                                 cfg1d->template_config.src_template_size,
                                 cfg1d->template_config.dest_template_size,
                                 cfg1d->template_config.src_template,
                                 cfg1d->template_config.dest_template,
                                 NULL, NULL, NULL);
        }
    } else {
        dma_250_set_xsize(base, channel, cfg2d->src_x_size, cfg2d->dest_x_size,
                      NULL, NULL);

        dma_250_set_ctrl(base, channel, cfg2d->unit_size, cfg2d->x_type, cfg2d->y_type, true, NULL);

        dma_250_set_xaddrinc(base, channel, cfg2d->src_x_increment, cfg2d->dest_x_increment, NULL);

        dma_250_set_ysize(base, channel, cfg2d->src_y_size, cfg2d->dest_y_size, NULL);

        dma_250_set_yaddrstride(base, channel, cfg2d->src_y_stride, cfg2d->dest_y_stride, NULL);

        if (cfg2d->x_type == DMA_OP_FILL || cfg2d->y_type == DMA_OP_FILL) {
            DMA_CH_FILLVAL(base, channel) = cfg2d->fill_value;
        }
    }

    dma_250_set_autocfg(base, channel, &config->auto_restart, NULL);

    dma_250_set_priority_privilege(base, channel, config->priority,
                               config->src_privilege == DMA_PRIVILEGE_PRIVILEGED, NULL);

    dma_250_set_done_type(base, channel,
                    config->auto_restart.enable_auto_restart == 0 ?
                    DMA_DONE_TYPE_DEFAULT : DMA_DONE_TYPE_AUTO_RESTART);

    dma_250_set_reg_reload_type(base, channel, config->reg_reload_type);

    ctx->channel_configs[channel] = *config;

    return DMA_OK;
}

/**
 * \brief Start a DMA transfer on a channel.
 *
 * Enables the configured channel and begins transfer.
 *
 * \param id DMA instance ID.
 * \param channel Channel index to start.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_start_transfer(dma_instance_en id, uint32_t channel)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    /* Enable DMA transfer on the specified channel */
    DMA_CH_CMD(ctx->channel_attrs[channel].base_address, channel) |= DMA_CH_CMD_ENABLECMD;

    return DMA_OK;
}

/**
 * \brief Pause an active DMA transfer.
 *
 * Temporarily halts the transfer on the given channel.
 *
 * \param id DMA instance ID.
 * \param channel Channel index to pause.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_pause_transfer(dma_instance_en id, uint32_t channel)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    /* Pause the DMA transfer for the given channel */
    DMA_CH_CMD(ctx->channel_attrs[channel].base_address, channel) |= DMA_CH_CMD_PAUSECMD;

    return DMA_OK;
}

/**
 * \brief Resume a paused DMA transfer.
 *
 * Resumes the transfer on the specified channel.
 *
 * \param id DMA instance ID.
 * \param channel Channel index to resume.
 *
 * \return DMA_OK on success, error code otherwise.
 */

dma_status_en dma_250_resume_transfer(dma_instance_en id, uint32_t channel)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    /* Resume the DMA transfer for the given channel */
    DMA_CH_CMD(ctx->channel_attrs[channel].base_address, channel) |= DMA_CH_CMD_RESUMECMD;

    return DMA_OK;
}

/**
 * \brief Stop an active DMA transfer.
 *
 * Halts the current transfer on the given channel.
 *
 * \param id DMA instance ID.
 * \param channel Channel index to stop.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_stop_transfer(dma_instance_en id, uint32_t channel)
{
    /* Variable Declarations */
    dma_status_en rc = DMA_OK;

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    /* Stop the DMA transfer for the given channel */
    DMA_CH_CMD(ctx->channel_attrs[channel].base_address, channel) |= DMA_CH_CMD_STOPCMD;

    return DMA_OK;
}

/**
 * \brief Abort an active DMA transfer.
 *
 * Stops the transfer and releases the channel.
 *
 * \param id DMA instance ID.
 * \param channel Channel index to abort.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_abort_transfer(dma_instance_en id, uint32_t channel)
{
    /* Variable Declarations */
    dma_status_en rc = DMA_OK;

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    /* Stop the DMA transfer first */
    if ((rc = dma_250_stop_transfer(id, channel)) != DMA_OK) {
        return rc;
    }

    /* Clear the channel state in hardware and disable*/
    DMA_CH_CMD(ctx->channel_attrs[channel].base_address, channel) = DMA_CH_CMD_CLEARCMD;
    DMA_CH_CMD(ctx->channel_attrs[channel].base_address, channel) = DMA_CH_CMD_DISABLECMD;

    /* Free the channel for future use */
    if ((rc = dma_250_free_channel(id, channel)) != DMA_OK) {
        return rc;
    }

    return DMA_OK;
}

/**
 * \brief Create a DMA descriptor from a channel configuration.
 *
 * Generates a descriptor for use in linked transfers.
 *
 * \param id DMA instance ID.
 * \param config Pointer to DMA channel configuration.
 * \param descriptor_out Pointer to store the descriptor handle.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_create_descriptor(dma_instance_en id, uint32_t channel,
                                    const dma_channel_config_t *config,
                                    dma_descriptor_handle_t *descriptor_out)
{
    /* Variable Declarations */
    dma_descriptor_handle_t descriptor = NULL;
    struct mpu_memattr memattr;
    const dma_1d_config_t *cfg1d = NULL;
    const dma_2d_config_t *cfg2d = NULL;
    bool is_1d = false;
    bool is_2d = false;
    uint32_t word_count = 1;
    uint32_t header = 0, idx = 0, ctrl_val = 0, xsize_val = 0, xsizehigh_val = 0, ysize_val = 0,
             ystride_val = 0, src_transcfg_val = 0, dest_transcfg_val = 0, xaddrinc_val = 0,
             autocfg_val = 0, intren_val = 0, linkaddr_val = 0, linkattr_val = 0,
             fill_val = 0, tmpltcfg_val = 0, srctmplt_val = 0, desttmplt_val = 0,
             existing_ctrl = 0;

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    if (!config || !descriptor_out || !(*descriptor_out)) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    descriptor = *descriptor_out;

    cfg1d = &config->config_1d;
    cfg2d = &config->config_2d;

    is_1d = (config->mode == DMA_TRANSFER_MODE_1D);
    is_2d = (config->mode == DMA_TRANSFER_MODE_2D);

    if (!is_1d && !is_2d) {
        return DMA_ERROR_INVALID_CONFIG;
    }

    fill_val = cfg2d->fill_value;

    /* ---------------- Prepare CTRL word ---------------- */
    if (!(is_1d ? (cfg1d->unit_size == 0 || cfg1d->x_type == 0)
                : (cfg2d->unit_size == 0 || cfg2d->x_type == 0))) {
        dma_250_set_ctrl(0, channel,
                    is_1d ? cfg1d->unit_size : cfg2d->unit_size,
                    is_1d ? cfg1d->x_type : cfg2d->x_type,
                    is_1d ? 0 : cfg2d->y_type, !is_1d, &ctrl_val);

        /*
         * Linked descriptors reload CH_CTRL on every command switch. Preserve
         * any already-programmed source-trigger enable bit and bake the
         * requested done type into the descriptor so chained HW-request DMA
         * stays armed after each link transition.
         */
        existing_ctrl = DMA_CH_CTRL(ctx->channel_attrs[channel].base_address, channel);
        ctrl_val |= (existing_ctrl & DMA_DMACH_CH_CTRL__USESRCTRIGIN_MASK);
        ctrl_val = (ctrl_val & ~DMA_DMACH_CH_CTRL__DONETYPE_MASK) |
                   DMA_DMACH_CH_CTRL__DONETYPE_SET(
                       config->auto_restart.enable_auto_restart == 0 ?
                       DMA_DONE_TYPE_DEFAULT : DMA_DONE_TYPE_AUTO_RESTART);

        header |= DESC_HDR_CTRL;
        word_count++;
    }

    /* ---------------- Prepare SRC & DEST configs ---------------- */
    if (!(is_1d ? (cfg1d->src_addr == 0 || cfg1d->dest_addr == 0)
                : (cfg2d->src_addr == 0 || cfg2d->dest_addr == 0))) {
        header |= DESC_HDR_SRCADDR | DESC_HDR_DESTADDR;
        word_count += 2;

        if (mpu_get_memattr(is_1d ? ((void *)cfg1d->src_addr) :
            ((void *)cfg2d->src_addr), &memattr, false) != MPU_OK) {
            return DMA_ERROR_INVALID_PARAMETER;
        }

        dma_250_set_src_transcfg(0, channel, memattr.nonsecure ? 1 : 0,
                            is_1d ? cfg1d->src_burst_size : cfg2d->src_burst_size,
                            memattr.mpu_attribute, memattr.mpu_shareability, &src_transcfg_val);

        header |= DESC_HDR_SRCTRANS;
        word_count++;

        if (mpu_get_memattr((void *)(is_1d ? cfg1d->dest_addr : cfg2d->dest_addr),
            &memattr, true) != MPU_OK) {
            return DMA_ERROR_INVALID_PARAMETER;
        }

        dma_250_set_dest_transcfg(0, channel, memattr.nonsecure ? 1 : 0,
                              is_1d ? cfg1d->dest_burst_size : cfg2d->dest_burst_size,
                              memattr.mpu_attribute & DMA_8BIT_MAX,
                              memattr.mpu_shareability & DMA_2BIT_MAX,
                              &dest_transcfg_val);

        header |= DESC_HDR_DESTRANS;
        word_count++;
    }

    /* ---------------- Transfer size and increments ---------------- */
    if (is_1d) {
        if (!(cfg1d->transfer_size == 0)) {
            dma_250_set_xsize(0, channel, cfg1d->transfer_size, cfg1d->transfer_size,
                          &xsize_val, &xsizehigh_val);

            header |= DESC_HDR_XSIZE;
            word_count++;
            if (cfg1d->transfer_size > DMA_16BIT_MAX) {
                header |= DESC_HDR_XSIZEHI;
                word_count++;
            }
        }
    } else if (is_2d) {
        if (!(cfg2d->src_x_size == 0 || cfg2d->dest_x_size == 0)) {
            dma_250_set_xsize(0, channel, cfg2d->src_x_size, cfg2d->dest_x_size,
                          &xsize_val, &xsizehigh_val);
            header |= DESC_HDR_XSIZE;
            word_count++;

            if (cfg2d->src_x_size > DMA_16BIT_MAX || cfg2d->dest_x_size > DMA_16BIT_MAX) {
                header |= DESC_HDR_XSIZEHI;
                word_count++;
            }
        }
        if (!(cfg2d->src_y_size == 0 || cfg2d->dest_y_size == 0)) {
            dma_250_set_ysize(0, channel, cfg2d->src_y_size, cfg2d->dest_y_size, &ysize_val);
            header |= DESC_HDR_YSIZE;
            word_count++;
        }
    }

    dma_250_set_xaddrinc(0, channel,
                    is_1d ? cfg1d->src_x_increment : cfg2d->src_x_increment,
                    is_1d ? cfg1d->dest_x_increment : cfg2d->dest_x_increment,
                    &xaddrinc_val);
    header |= DESC_HDR_XADDRINC;
    word_count++;

    if (is_2d) {
        dma_250_set_yaddrstride(0, channel, cfg2d->src_y_stride, cfg2d->dest_y_stride, &ystride_val);
        header |= DESC_HDR_YADDRSTRIDE;
        word_count++;
    }

    if ((is_1d && cfg1d->x_type == DMA_OP_FILL) ||
        (is_2d && (cfg2d->x_type == DMA_OP_FILL ||
                   cfg2d->y_type == DMA_OP_FILL))) {
        header |= DESC_HDR_FILLVAL;
        word_count++;
    }

    if (is_tcm_memory(cfg1d->src_addr)) {
        header |= DESC_HDR_SRCADDRHI;
        word_count++;
    }
    if (is_tcm_memory(cfg1d->dest_addr)) {
        header |= DESC_HDR_DESTADDRHI;
        word_count++;
    }

    if (is_1d && cfg1d->template_config.enable_template) {
        dma_250_set_template_cfg(0, channel,
                            cfg1d->template_config.src_template_size,
                            cfg1d->template_config.dest_template_size,
                            cfg1d->template_config.src_template,
                            cfg1d->template_config.dest_template,
                            &tmpltcfg_val, &srctmplt_val, &desttmplt_val);

        header |= DESC_HDR_TMPLTCFG | DESC_HDR_SRCTMPLT | DESC_HDR_DESTMPLT;
        word_count += 3;
    }

    if (config->auto_restart.enable_auto_restart) {
        dma_250_set_autocfg(0, channel, &config->auto_restart, &autocfg_val);
        header |= DESC_HDR_AUTOCFG;
        word_count++;
    }

    if (config->callback) {
        intren_val = DMA_DMACH_CH_INTREN__INTREN_DONE_MASK;
        header |= DESC_HDR_INTREN;
        word_count++;
    }

    header |= DESC_HDR_LINKADDR;
    word_count++;

    /* Ensure the DMA descriptor fits within the allocated descriptor word limit */
    if (word_count > DMA_DESCRIPTOR_BIT_COUNT) {
        return DMA_ERROR_INVALID_CONFIG;
    }

    /* ---------------- Populate Descriptor ---------------- */
    descriptor[idx++] = header;
    if ((header & DESC_HDR_INTREN) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = intren_val;
    }
    if ((header & DESC_HDR_CTRL) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = ctrl_val;
    }
    if ((header & DESC_HDR_SRCADDR) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = is_1d ? cfg1d->src_addr : cfg2d->src_addr;
    }
    if ((header & DESC_HDR_SRCADDRHI) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = 0;
    }
    if ((header & DESC_HDR_DESTADDR) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = is_1d ? cfg1d->dest_addr : cfg2d->dest_addr;
    }
    if ((header & DESC_HDR_DESTADDRHI) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = 0;
    }
    if ((header & DESC_HDR_XSIZE) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = xsize_val;
    }
    if ((header & DESC_HDR_XSIZEHI) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = xsizehigh_val;
    }
    if ((header & DESC_HDR_SRCTRANS) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = src_transcfg_val;
    }
    if ((header & DESC_HDR_DESTRANS) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = dest_transcfg_val;
    }
    if ((header & DESC_HDR_XADDRINC) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = xaddrinc_val;
    }
    if ((header & DESC_HDR_YADDRSTRIDE) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = ystride_val;
    }
    if ((header & DESC_HDR_FILLVAL) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = fill_val;
    }
    if ((header & DESC_HDR_YSIZE) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = ysize_val;
    }
    if ((header & DESC_HDR_TMPLTCFG) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = tmpltcfg_val;
    }
    if ((header & DESC_HDR_SRCTMPLT) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = srctmplt_val;
    }
    if ((header & DESC_HDR_DESTMPLT) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = desttmplt_val;
    }
    if ((header & DESC_HDR_LINKATTR) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = linkattr_val;
    }
    if ((header & DESC_HDR_AUTOCFG) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = autocfg_val;
    }
    if ((header & DESC_HDR_LINKADDR) && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        descriptor[idx++] = linkaddr_val;
    }

    *descriptor_out = descriptor;

    ctx->channel_configs[channel] = *config;

    return DMA_OK;
}

/**
 * \brief Count set bits in a DMA descriptor header.
 *
 * \param header DMA descriptor header value.
 * \return Number of set bits.
 */
static inline int dma_250_get_header_flag_count(uint32_t header) {
    /* Variable Declarations */
    int header_flag_count = 0;

    while (header) {
        header_flag_count += header & 1;
        header >>= 1;
    }

    return header_flag_count;
}

/**
 * \brief Link two DMA descriptors for chained transfers.
 *
 * Sets the next descriptor address in the first descriptor.
 *
 * \param first Handle to the first descriptor.
 * \param next Handle to the next descriptor.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_link_descriptors(dma_descriptor_handle_t first, dma_descriptor_handle_t next)
{
    /* Variable Declarations */
    uint32_t *desc = (uint32_t *)first;
    uint32_t header = desc[0];
    uint32_t idx = 0;

    /* Validate input descriptors */
    if (!first || !next) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (((uintptr_t)first & DMA_32B_ALIGN_MASK) != 0) {
        return DMA_ERROR_ALIGNMENT;
    }

    /* Validate alignment of the next descriptor (32-byte aligned) */
    if (((uintptr_t)next & DMA_32B_ALIGN_MASK) != 0) {
        return DMA_ERROR_ALIGNMENT;
    }

    /* Calculate offset based on present fields in header */
    idx = dma_250_get_header_flag_count(header);

    /* Validate if LINKADDR field exists */
    if (!(header & DESC_HDR_LINKADDR)) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Set link address and mark valid with LSB as '1' */
    desc[idx] = ((uint32_t)next) | 0x1;

    /* Clean cache for next descriptor to ensure DMA visibility */
    cache_clean_addr((void *)next, DMA_DESCRIPTOR_BIT_COUNT * DMA_WORD_SIZE);

    return DMA_OK;
}

/**
 * \brief Start DMA transfer using a descriptor chain.
 *
 * Begins transfer from the first descriptor in the chain.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel index.
 * \param first_desc Pointer to the first descriptor handle.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_start_descriptor_chain(dma_instance_en id, uint32_t channel,
                                        dma_descriptor_handle_t *first_desc)
{
    /* Variable Declarations */
    dma_state_en rc = DMA_OK;
    uint32_t *desc = NULL;
    uint32_t header = 0;
    uint32_t idx = 1;

    /* Validate input descriptor pointer and contents */
    if (!first_desc || !*first_desc) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    desc   = (uint32_t *)(*first_desc);
    header = desc[0];

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    /* Clean cache for the start descriptor to ensure DMA visibility */
    cache_clean_addr((void *)first_desc, DMA_DESCRIPTOR_BIT_COUNT * DMA_WORD_SIZE);

    /* Configure registers based on descriptor fields */
    if (header & DESC_HDR_INTREN && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_INTREN(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_CTRL && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_CTRL(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_SRCADDR && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_SRCADDR(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_SRCADDRHI && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_SRCADDRHI(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_DESTADDR && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_DESADDR(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_DESTADDRHI && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_DESADDRHI(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_XSIZE && idx < DMA_DESCRIPTOR_BIT_COUNT ) {
        DMA_CH_XSIZE(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_XSIZEHI && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_XSIZEHI(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_SRCTRANS && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_SRCTRANSCFG(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_DESTRANS && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_DESTRANSCFG(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_XADDRINC && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_XADDRINC(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_YADDRSTRIDE && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_YADDRSTRIDE(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_FILLVAL && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_FILLVAL(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_YSIZE && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_YSIZE(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_TMPLTCFG && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_TMPLTCFG(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_SRCTMPLT && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_SRCTMPLT(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_DESTMPLT && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_DESTMPLT(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_LINKATTR && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_LINKATTR(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_AUTOCFG && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_AUTOCFG(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }
    if (header & DESC_HDR_LINKADDR && idx < DMA_DESCRIPTOR_BIT_COUNT) {
        DMA_CH_LINKADDR(ctx->channel_attrs[channel].base_address, channel) = desc[idx++];
    }

    /* Enable channel to start DMA chain */
    if ((rc = dma_250_start_transfer(id, channel)) != DMA_OK) {
        return rc;
    }

    return DMA_OK;
}

/**
 * \brief Free a DMA descriptor.
 *
 * Releases memory allocated for the descriptor after use.
 *
 * \param descriptor Pointer to the descriptor.
 *
 * \return DMA_OK on success, or an error if the descriptor is NULL.
 */
dma_status_en dma_250_free_descriptor(dma_descriptor_handle_t descriptor)
{
    if (!descriptor) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Clear the descriptor contents to ensure a clean state */
    memset(descriptor, 0, sizeof(uint32_t) * DMA_DESCRIPTOR_BIT_COUNT);

    return DMA_OK;
}

/**
 * \brief Enable DMA channel interrupts.
 *
 * Enables channel-specific interrupts using the provided mask and activates
 * the NVIC interrupt.
 *
 * \param id      DMA instance ID.
 * \param channel Channel index.
 * \param mask    Interrupt mask.
 *
 * \return DMA_OK on success, or error if parameters are invalid.
 */
dma_status_en dma_250_enable_int(dma_instance_en id, uint32_t channel, uint32_t mask)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    /* Enable DMA channel interrupts by setting mask */
    DMA_CH_INTREN(ctx->channel_attrs[channel].base_address, channel) |= mask;

    /* Enable NVIC interrupt if available */
    if (ctx->irq_list && ctx->irq_list[channel] != 0) {
        irq_enable((unsigned int)ctx->irq_list[channel]);
    }

    return DMA_OK;
}

/**
 * \brief Disable DMA channel interrupts.
 *
 * Clears the specified interrupt mask for a channel and disables the NVIC
 * interrupt if applicable.
 *
 * \param id      DMA instance ID.
 * \param channel Channel index.
 * \param mask    Interrupt mask.
 *
 * \return DMA_OK on success, or error if parameters are invalid.
 */
dma_status_en dma_250_disable_ints(dma_instance_en id, uint32_t channel, uint32_t mask)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    DMA_CH_INTREN(ctx->channel_attrs[channel].base_address, channel) &= ~mask;

    /* Enable NVIC interrupt if available */
    if (ctx->irq_list && ctx->irq_list[channel] != 0) {
        irq_disable((unsigned int)ctx->irq_list[channel]);
    }

    return DMA_OK;
}

/**
 * \brief Configure DMA software trigger settings.
 *
 * Sets the source trigger input configuration, enables trigger usage in the control register,
 * and sets the source software trigger type for the specified DMA channel.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel index.
 * \param config Pointer to software trigger configuration structure.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_sw_trig_config(dma_instance_en id, uint32_t channel,
                                 const dma_sw_trigger_config_t *config)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx || !config) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    uint32_t base = ctx->channel_attrs[channel].base_address;

    /* Configure SRCTRIGINCFG: Trigger mode, type, block size */
    dma_250_set_srctrigincfg(base, channel, config->trig_type, config->mode, config->block_size);

    /* Enable use of trigger input in CH_CTRL */
    dma_250_enable_src_trigger_in_ctrl(base, channel);

    /* Configure trigger type in CH_CMD */
    dma_250_set_src_swtrig_type(base, channel, config->sw_trig_type);

    return DMA_OK;
}

/**
 * \brief Issue a software trigger for a DMA channel.
 *
 * Manually triggers DMA transfer on the specified channel for the
 * given source or destination target.
 *
 * \param id      DMA instance ID.
 * \param channel Channel index.
 * \param trigger_target Source or destination trigger target.
 *
 * \return DMA_OK on success, or error if parameters are invalid.
 *
 * \note Waits until trigger input is ready before issuing.
 */
dma_status_en dma_250_sw_trig(dma_instance_en id, uint32_t channel,
                             dma_trigger_target_en trigger_target)
{
    /* Variable Declarations */
    dma_status_en rc = DMA_OK;
    uint32_t status = 0;

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    /* Issue software trigger for source or destination */
    rc = dma_250_get_status(id, channel, &status);
    if (rc != DMA_OK) {
        return rc;
    }

    if (trigger_target == DMA_TRIGGER_SOURCE) {
        while (!DMA_IS_SRCTRIGINWAIT(status)) {
            /* Poll again by refreshing status */
            rc = dma_250_get_status(id, channel, &status);
            if (rc != DMA_OK) {
                return rc;
            }
        }
        DMA_CH_CMD(ctx->channel_attrs[channel].base_address, channel) |=
                                                        DMA_DMACH_CH_CMD__SRCSWTRIGINREQ_MASK;
    } else if (trigger_target == DMA_TRIGGER_DEST) {
        while (!DMA_IS_DESTRIGINWAIT(status)) {
            /* Poll again by refreshing status */
            rc = dma_250_get_status(id, channel, &status);
            if (rc != DMA_OK) {
                return rc;
            }
        }
        DMA_CH_CMD(ctx->channel_attrs[channel].base_address, channel) |=
                                                        DMA_DMACH_CH_CMD__DESSWTRIGINREQ_MASK;
    } else {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    return rc;
}

/**
 * \brief Configure DMA hardware trigger settings.
 *
 * Sets the source or destination trigger input configuration and enables
 * trigger usage in the control register for the specified DMA channel.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel index.
 * \param config Pointer to hardware trigger configuration structure.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_hw_trig_configs(dma_instance_en id, uint32_t channel,
                                 const dma_hw_trigger_config_t *config)
{
    dma_ctx_t *ctx;
    uint32_t base;

    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    ctx = get_dma_ctx(id);
    if ((ctx == NULL) || (config == NULL)) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    base = ctx->channel_attrs[channel].base_address;

    if (config->trig_in_event == DMA_TRIGGER_SOURCE) {
        dma_250_set_srctrigincfg(base, channel, config->trig_type, config->mode,
                                 config->block_size);
        DMA_CH_SRCTRIGINCFG(base, channel) |=
            DMA_DMACH_CH_SRCTRIGINCFG__SRCTRIGINSEL_SET(config->trig_in_sel);
        DMA_CH_DESTRIGINCFG(base, channel) = 0U;
        DMA_CH_CTRL(base, channel) &= ~DMA_DMACH_CH_CTRL__USEDESTRIGIN_MASK;
        dma_250_enable_src_trigger_in_ctrl(base, channel);
    } else if (config->trig_in_event == DMA_TRIGGER_DEST) {
        dma_250_set_destrigincfg(base, channel, config->trig_type, config->mode,
                                 config->block_size, config->trig_in_sel);
        DMA_CH_SRCTRIGINCFG(base, channel) = 0U;
        DMA_CH_CTRL(base, channel) &= ~DMA_DMACH_CH_CTRL__USESRCTRIGIN_MASK;
        dma_250_enable_des_trigger_in_ctrl(base, channel);
    } else {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    return DMA_OK;
}

/**
 * \brief Unmask a DMA channel for peripheral hardware-triggered transfers.
 *
 * \param id DMA instance ID.
 * \param channel Channel index to unmask.
 * \param is_tx true for TX path, false for RX path.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_peripheral_unmask_request(dma_instance_en id, uint32_t channel, bool is_tx)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    dma_soc_unmask_peripheral_request(id, channel, is_tx);

    return DMA_OK;
}

/**
 * \brief Get DMA channel status.
 *
 * Reads the hardware status register for the given DMA channel.
 *
 * \param id      DMA instance ID.
 * \param channel Channel index.
 * \param status  Pointer to store status value.
 *
 * \return DMA_OK on success, or error if parameters are invalid.
 *
 * \note Status is raw register value. Use macros like DMA_IS_DONE()
 *       for interpretation.
 */
dma_status_en dma_250_get_status(dma_instance_en id, uint32_t channel, uint32_t *status)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx || !status) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    /* Read STATUS register from channel */
    *status = DMA_CH_STATUS(ctx->channel_attrs[channel].base_address, channel);

    return DMA_OK;
}

/**
 * \brief Clear DMA channel status flags.
 *
 * Clears status bits in the DMA channel STATUS register by writing '1' to
 * the specified mask (W1C - Write 1 to Clear).
 *
 * \param id      DMA instance ID.
 * \param channel DMA channel index.
 * \param mask    Bitmask of status flags to clear.
 *
 * \return DMA_OK on success, or error if parameters are invalid.
 *
 * \note Only W1C-supported bits should be cleared.
 */
dma_status_en dma_250_clear_status(dma_instance_en id, uint32_t channel,
                                uint32_t mask)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    DMA_CH_STATUS(ctx->channel_attrs[channel].base_address, channel) = mask;

    return DMA_OK;
}

/**
 * \brief Get remaining bytes for an active DMA transfer.
 *
 * Reads the remaining transfer size for the specified channel from
 * the hardware register.
 *
 * \param id        DMA instance ID.
 * \param channel   DMA channel index.
 * \param remaining Pointer to store remaining byte count.
 *
 * \return DMA_OK on success, or error if parameters are invalid.
 *
 * \note Value may represent units depending on hardware.
 */
dma_status_en dma_250_get_remaining_bytes(dma_instance_en id, uint32_t channel, uint32_t *remaining)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* Check if DMA instance is initialized */
    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    if (!remaining) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    /* XSIZE register represents remaining transfer units */
    *remaining = DMA_CH_XSIZE(ctx->channel_attrs[channel].base_address, channel);

    return DMA_OK;
}

/**
 * \brief Retrieve the error status of a DMA channel.
 *
 * Reads the error status register and provides the result.
 *
 * \param id      DMA instance ID.
 * \param channel Channel index to retrieve error status from.
 * \param error   Pointer to store retrieved error status.
 *
 * \return DMA_OK on success, or error if parameters are invalid.
 *
 * \note Value may represent units depending on hardware.
 */
dma_status_en dma_250_get_error(dma_instance_en id,  uint32_t channel, uint32_t* error)
{
    if (id >= DMA_INSTANCE_COUNT) {
        return DMA_ERROR_INVALID_INSTANCE;
    }

    dma_ctx_t *ctx = get_dma_ctx(id);
    if (!ctx) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (ctx->state != DMA_INSTANCE_INITIALIZED) {
        return DMA_ERROR_NOT_INITIALIZED;
    }

    if (channel >= ctx->number_of_channels) {
        return DMA_ERROR_INVALID_CHANNEL;
    }

    *error = DMA_CH_ERRINFO(ctx->channel_attrs[channel].base_address, channel);

    return DMA_OK;
}

/**
 * \brief DMA channel interrupt handler.
 *
 * Handles DMA interrupt for the given instance and channel by checking
 * status flags, clearing them, and invoking the user callback if set.
 *
 * \param id       DMA instance ID.
 * \param channel  DMA channel index.
 *
 * \return None.
 *
 * \note Should be called from the DMA ISR.
 */
ISR_CODE void dma_250_channel_interrupt_handler(dma_instance_en id, uint32_t channel)
{
    /* Variable Declarations */
    uint32_t status = 0, clear_mask = 0;

    dma_ctx_t *ctx = get_dma_ctx(id);

    dma_250_get_status(id, channel, &status);

    /* Prepare clear mask for interrupt flags */
    if (status & DMA_DMACH_CH_STATUS__INTR_DONE_MASK)
    {
        clear_mask |= DMA_DMACH_CH_STATUS__STAT_DONE_MASK;
    }
    if (status & DMA_DMACH_CH_STATUS__INTR_ERR_MASK) {
        clear_mask |= DMA_DMACH_CH_STATUS__STAT_ERR_MASK;
    }
    if (status & DMA_DMACH_CH_STATUS__INTR_STOPPED_MASK) {
        clear_mask |= DMA_DMACH_CH_STATUS__STAT_STOPPED_MASK;
    }

    /* Clear handled interrupt flags */
    if (clear_mask) {
        dma_250_clear_status(id, channel, clear_mask);
    }

    /* Invoke callback if registered */
    if (ctx->channel_configs &&
        ctx->channel_configs[channel].callback) {
        ctx->channel_configs[channel].callback(id, channel, status,
        ctx->channel_configs[channel].user_data);
    }
}

/**
 * \brief Initialize DMA channel for memory-to-memory transfers.
 *
 * \details Pre-allocates a DMA channel and semaphore to avoid
 *          per-transfer allocation overhead in dma_memcpy().
 *
 * \param id DMA instance ID.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_channel_alloc(dma_instance_en id)
{
    dma_status_en rc = DMA_OK;

    if (dma_250_mutex == NULL) {
        dma_250_mutex = xSemaphoreCreateMutex();
        if (dma_250_mutex == NULL) {
            return DMA_ERROR_SEMAPHORE_ALLOC;
        }
    }

    if (dma_250_done_semaphore == NULL) {
        dma_250_done_semaphore = xSemaphoreCreateBinary();
        if (dma_250_done_semaphore == NULL) {
            return DMA_ERROR_SEMAPHORE_ALLOC;
        }
    }

    if (!g_dma_250_channel_acquired) {
        dma_channel_attr_t attr = { .is_free = true, .security = DMA_SECURITY_SECURE };
        if ((rc = dma_channel_request(id, &g_dma_250_channel, &attr)) != DMA_OK) {
            return rc;
        }
        g_dma_250_channel_acquired = 1;
    }

    return DMA_OK;
}

/**
 * \brief Get the done semaphore for the DMA-250 instance.
 *
 * \details Returns the semaphore signaled by the DMA-250 interrupt
 *          handler on transfer completion.
 *
 * \param id DMA instance ID.
 *
 * \return SemaphoreHandle_t on success, NULL if not initialized.
 */
SemaphoreHandle_t dma_250_get_done_semaphore(dma_instance_en id)
{
    return dma_250_done_semaphore;
}

/**
 * \brief M2M data copy using system DMA
 *
 * \details Memory to Memory data transfer using the pre-allocated DMA channel
 *
 * \param id            DMA instance ID.
 * \param dest_buf      Destination buffer address
 * \param src_buf       Source buffer address
 * \param transfer_size Size of data to transfer in bytes
 * \param callback      DMA event callback
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_250_memcpy(dma_instance_en id, uint8_t* dest_buf, const uint8_t* src_buf,
                             uint32_t transfer_size, dma_event_callback_t callback)
{
    dma_status_en rc = DMA_OK;
    uint32_t timeout = pdMS_TO_TICKS(5000);

    if (!dest_buf || !src_buf) {
        return DMA_ERROR_INVALID_PARAMETER;
    }

    if (transfer_size == 0 || (transfer_size % 4) != 0) {
        return DMA_ERROR_INVALID_SIZE;
    }

    if (!g_dma_250_channel_acquired) {
        if ((rc = dma_250_channel_alloc(id)) != DMA_OK) {
            return rc;
        }
    }

    if (xSemaphoreTake(dma_250_mutex, portMAX_DELAY) != pdTRUE) {
        return DMA_ERROR_SEMAPHORE_ALLOC;
    }

    dma_channel_config_t config_1d = {
        .mode = DMA_TRANSFER_MODE_1D,
        .config_1d = {
            .x_type           = DMA_OP_CONTINUE,
            .src_addr         = (uint32_t)src_buf,
            .dest_addr        = (uint32_t)dest_buf,
            .transfer_size    = transfer_size / 4,
            .unit_size        = DMA_UNIT_SIZE_4BYTES,
            .src_burst_size   = DMA_BURST_SIZE_16,
            .dest_burst_size  = DMA_BURST_SIZE_16,
            .src_x_increment  = 1,
            .dest_x_increment = 1,
            .fill_value       = 0,
            .template_config  = { 0 },
            .link_addr        = 0
        },
        .priority        = 0,
        .src_security    = DMA_SECURITY_SECURE,
        .dest_security   = DMA_SECURITY_SECURE,
        .src_privilege   = DMA_PRIVILEGE_PRIVILEGED,
        .dest_privilege  = DMA_PRIVILEGE_PRIVILEGED,
        .src_trigger     = { 0 },
        .dest_trigger    = { 0 },
        .auto_restart.infinite_restart = 0,
        .reg_reload_type = DMA_REG_RELOAD_DISABLED,
        .callback        = callback,
        .user_data       = NULL
    };

    if ((rc = dma_prepare_transfer(id, g_dma_250_channel, &config_1d)) != DMA_OK) {
        xSemaphoreGive(dma_250_mutex);
        return rc;
    }

    if ((rc = dma_enable_int(id, g_dma_250_channel, DMA_INT_DONE_MASK)) != DMA_OK) {
        xSemaphoreGive(dma_250_mutex);
        return rc;
    }

    if ((rc = dma_start_transfer(id, g_dma_250_channel)) != DMA_OK) {
        xSemaphoreGive(dma_250_mutex);
        return rc;
    }

    if (xSemaphoreTake(dma_250_done_semaphore, timeout) != pdTRUE) {
        dma_stop_transfer(id, g_dma_250_channel);
        xSemaphoreGive(dma_250_mutex);
        return DMA_ERROR_TRANSFER_FAIL;
    }

    if ((rc = dma_stop_transfer(id, g_dma_250_channel)) != DMA_OK) {
        xSemaphoreGive(dma_250_mutex);
        return rc;
    }

    xSemaphoreGive(dma_250_mutex);
    return DMA_OK;
}
