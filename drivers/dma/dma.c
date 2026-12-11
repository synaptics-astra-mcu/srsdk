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
 * \file    dma.c
 *
 * \brief   This file contains API and local functions of the generic DMA driver.
 *
 */
/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "dma_250.h"
#include "dma_350.h"
#include "dma_priv.h"
#include "region_defs.h"
#include "irq.h"

/*******************************************************************************
*                             Static Constants
*******************************************************************************/
#define DMA_IRQ_DEFAULT_PRIORITY    6U

#define DMA_IRQ_PARAM(inst, ch)     (((unsigned int)(inst) << 16) | ((unsigned int)(ch) & 0xFFFFU))

ISR_CODE void dma_channel_interrupt_handler(dma_instance_en id, uint32_t channel);

#if CONFIG_MODULE_DMA_250_ENABLED
static const dma_ops_t dma250_ops = {
    .init              = dma_250_init,
    .deinit            = dma_250_deinit,
    .dma_prepare_transfer  = dma_250_prepare_transfer,
    .enable_int        = dma_250_enable_int,
    .disable_ints      = dma_250_disable_ints,
    .get_error         = dma_250_get_error,
    .start_transfer    = dma_250_start_transfer,
    .pause_transfer    = dma_250_pause_transfer,
    .resume_transfer   = dma_250_resume_transfer,
    .stop_transfer     = dma_250_stop_transfer,
    .abort_transfer    = NULL,
    .free_channel      = dma_250_free_channel,
    .get_status        = dma_250_get_status,
    .clear_status      = dma_250_clear_status,
    .dma_get_remaining_bytes = dma_250_get_remaining_bytes,
    .dma_create_descriptor = dma_250_create_descriptor,
    .link_descriptors  = dma_250_link_descriptors,
    .start_descriptor  = dma_250_start_descriptor_chain,
    .free_descriptor   = dma_250_free_descriptor,
    .sw_trigger        = dma_250_sw_trig,
    .sw_trig_config    = dma_250_sw_trig_config,
    .dma_hw_trig_config = dma_250_hw_trig_configs,
    .channel_request   = dma_250_channel_request,
    .peripheral_channel_request = dma_250_peripheral_channel_request,
    .peripheral_get_trigger_sel = dma_250_peripheral_get_trigger_sel,
    .peripheral_unmask_request = dma_250_peripheral_unmask_request,
    .channel_request_specific = dma_250_request_channel_specific,
    .dma_channel_interrupt_handler = dma_250_channel_interrupt_handler,
    .dma_channel_alloc    = dma_250_channel_alloc,
    .dma_memcpy           = dma_250_memcpy,
    .get_done_semaphore   = dma_250_get_done_semaphore,
};
#else
static const dma_ops_t dma250_ops = {NULL};
#endif
#if CONFIG_MODULE_DMA_350_ENABLED
static const dma_ops_t dma350_ops = {
    .init              = dma_350_init,
    .deinit            = dma_350_deinit,
    .dma_prepare_transfer  = dma_350_prepare_transfer,
    .enable_int        = dma_350_enable_int,
    .disable_ints      = dma_350_disable_ints,
    .get_error         = dma_350_get_error,
    .start_transfer    = dma_350_start_transfer,
    .pause_transfer    = dma_350_pause_transfer,
    .resume_transfer   = dma_350_resume_transfer,
    .stop_transfer     = dma_350_stop_transfer,
    .abort_transfer    = dma_350_abort_transfer,
    .free_channel      = dma_350_free_channel,
    .get_status        = dma_350_get_status,
    .clear_status      = dma_350_clear_status,
    .dma_get_remaining_bytes = dma_350_get_remaining_bytes,
    .dma_create_descriptor = dma_350_create_descriptor,
    .link_descriptors  = dma_350_link_descriptors,
    .start_descriptor  = dma_350_start_descriptor_chain,
    .free_descriptor   = dma_350_free_descriptor,
    .sw_trigger        = dma_350_sw_trig,
    .sw_trig_config    = dma_350_sw_trig_config,
    .dma_hw_trig_config = dma_350_hw_trig_configs,
    .channel_request   = dma_350_channel_request,
    .peripheral_channel_request = dma_350_peripheral_channel_request,
    .peripheral_get_trigger_sel = dma_350_peripheral_get_trigger_sel,
    .peripheral_unmask_request = dma_350_peripheral_unmask_request,
    .channel_request_specific = dma_350_request_channel_specific,
    .dma_channel_interrupt_handler = dma_350_channel_interrupt_handler,
    .dma_channel_alloc    = dma_350_channel_alloc,
    .dma_memcpy           = dma_350_memcpy,
    .get_done_semaphore   = dma_350_get_done_semaphore,
};
#else
static const dma_ops_t dma350_ops = {NULL};
#endif

/*****************************************************************************
*                             Variable definitions
******************************************************************************/

/* DMA Context Instances - Defined in platform SOC files */

#define DMA_CTX(ID, S_BASE, NS_BASE, CH_NUM, IRQ_LIST_PTR, DMA_TYPE)          \
static dma_channel_attr_t   chan_attrs_##ID[(CH_NUM)];                        \
static dma_channel_config_t chan_cfgs_##ID[(CH_NUM)];                         \
static dma_ctx_t ctx_##ID    = {                                              \
    .base_secure             = (DMA_REG_Type *)(S_BASE),                      \
    .base_non_secure         = (DMA_REG_Type *)(NS_BASE),                     \
    .number_of_channels      = (CH_NUM),                                      \
    .num_of_in_trigger_lines = 0,                                             \
    .irq_list                = (IRQ_LIST_PTR),                                \
    .channel_attrs           = chan_attrs_##ID,                               \
    .channel_configs         = chan_cfgs_##ID,                                \
    .state                   = DMA_INSTANCE_NOT_INITIALIZED,                  \
    .mutex                   = NULL,                                          \
    .mutex_buf               = {0},                                           \
    .ops                     = NULL,                                          \
    .type                    = DMA_TYPE,                                      \
};
SOC_DMA_LIST
#undef DMA_CTX

dma_ctx_t * dma_ctx_map[DMA_INSTANCE_COUNT] = {
    #define DMA_CTX(ID, S_BASE, NS_BASE, CH_NUM, IRQ_LIST_PTR, DMA_TYPE) (&ctx_##ID),
    SOC_DMA_LIST
    #undef DMA_CTX
};

/******************************************************************************
*                             Function definitions
******************************************************************************/

/**
 * \brief   Check if the given address lies in TCM memory region.
 * \details Returns true if the address belongs to either the TCM code or
 *          TCM data region.
 * \param   addr  Address to check.
 * \return  true if address is within TCM; false otherwise.
 */
bool is_tcm_memory(uint32_t addr)
{
	if(addr >= S_CODE_START && addr < (S_CODE_START + S_CODE_SIZE) )
		return true;

	if(addr >= S_DATA_START && addr < (S_DATA_START + S_DATA_SIZE) )
		return true;

	return false;
}

/**
 * \brief Retrieve DMA context for a given instance.
 *
 * Internal helper used to map a DMA instance ID to its context structure.
 *
 * \param id DMA instance ID.
 *
 * \return Pointer to DMA context on success, NULL if instance is invalid.
 */
static inline dma_ctx_t *dma_get_ctx(dma_instance_en id)
{
    if (id >= DMA_INSTANCE_COUNT) return NULL;
    return dma_ctx_map[id];
}

static int dma_irq_wrapper(unsigned int param)
{
    dma_instance_en inst = (dma_instance_en)((param >> 16) & 0xFFFFU);
    uint32_t channel = param & 0xFFFFU;
    dma_channel_interrupt_handler(inst, channel);
    return 0;
}

/**
 * \brief Initialize a DMA instance.
 *
 * Selects the appropriate backend implementation based on the DMA type
 * and initializes the DMA hardware.
 *
 * \param id DMA instance ID.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_init(dma_instance_en id)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx) return DMA_ERROR_INVALID_INSTANCE;

    /* Assign backend ops table */
    if (ctx->type == DMA_250) {
        ctx->ops = &dma250_ops;
    } else if (ctx->type == DMA_350) {
        ctx->ops = &dma350_ops;
    } else {
        return DMA_ERROR_INVALID_DMA_TYPE;
    }

    if (!ctx->ops || !ctx->ops->init)
        return DMA_ERROR_INVALID_INSTANCE;

    dma_status_en rc = ctx->ops->init(id);
    if (rc != DMA_OK) {
        return rc;
    }

    if (ctx->irq_list) {
        uint32_t channel = 0;
        for (channel = 0; channel < ctx->number_of_channels; ++channel) {
            if (ctx->irq_list[channel] != 0) {
                if (irq_request(ctx->irq_list[channel], DMA_IRQ_DEFAULT_PRIORITY,
                                dma_irq_wrapper, DMA_IRQ_PARAM(id, channel)) == 0) {
                    /* Keep IRQs disabled until dma_enable_int enables per-channel */
                    irq_disable(ctx->irq_list[channel]);
                }
            }
        }
    }

    return rc;
}

/**
 * \brief Deinitialize a DMA instance.
 *
 * Shuts down the DMA hardware and releases any resources associated
 * with the instance.
 *
 * \param id DMA instance ID.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_deinit(dma_instance_en id)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->deinit)
        return DMA_ERROR_INVALID_INSTANCE;

    if (ctx->irq_list) {
        uint32_t channel = 0;
        for (channel = 0; channel < ctx->number_of_channels; ++channel) {
            if (ctx->irq_list[channel] != 0) {
                irq_release(ctx->irq_list[channel]);
            }
        }
    }

    return ctx->ops->deinit(id);
}

/**
 * \brief Get the status of a DMA channel.
 *
 * Retrieves the current status of the specified DMA channel.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 * \param status Pointer to store the channel status.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_get_status(dma_instance_en id, uint32_t channel, uint32_t *status)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->get_status)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->get_status(id, channel, status);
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
dma_status_en dma_clear_status(dma_instance_en id, uint32_t channel, uint32_t mask)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->clear_status)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->clear_status(id, channel, mask);
}

/**
 * \brief Get remaining bytes for an active DMA transfer.
 *
 * Returns the number of bytes remaining to be transferred
 * on the specified DMA channel.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 * \param remaining Pointer to store remaining byte count.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_get_remaining_bytes(dma_instance_en id, uint32_t channel, uint32_t *remaining)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->dma_get_remaining_bytes)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->dma_get_remaining_bytes(id, channel, remaining);
}

/**
 * \brief Prepare a DMA channel for transfer.
 *
 * Configures the DMA channel according to the provided channel
 * configuration but does not start the transfer.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 * \param cfg Pointer to DMA channel configuration structure.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_prepare_transfer(dma_instance_en id, uint32_t channel, dma_channel_config_t *cfg)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->dma_prepare_transfer)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->dma_prepare_transfer(id, channel, cfg);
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
void dma_channel_interrupt_handler(dma_instance_en id, uint32_t channel)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    return ctx->ops->dma_channel_interrupt_handler(id, channel);
}

/**
 * \brief Enable DMA interrupts for a channel.
 *
 * Enables the specified interrupt mask for the given DMA channel.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 * \param mask Interrupt enable mask.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_enable_int(dma_instance_en id, uint32_t channel, uint32_t mask)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->enable_int)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->enable_int(id, channel, mask);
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
dma_status_en dma_disable_ints(dma_instance_en id, uint32_t channel, uint32_t mask)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->disable_ints)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->disable_ints(id, channel, mask);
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
dma_status_en dma_get_error(dma_instance_en id, uint32_t channel, uint32_t *error)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->get_error)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->get_error(id, channel, error);
}

/**
 * \brief Start a DMA transfer on a channel.
 *
 * Initiates the DMA transfer previously configured for the channel.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_start_transfer(dma_instance_en id, uint32_t channel)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->start_transfer)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->start_transfer(id, channel);
}

/**
 * \brief Pause an active DMA transfer.
 *
 * Temporarily halts the DMA transfer without losing configuration state.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_pause_transfer(dma_instance_en id, uint32_t channel)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->pause_transfer)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->pause_transfer(id, channel);
}

/**
 * \brief Resume a paused DMA transfer.
 *
 * Restarts a previously paused DMA transfer.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_resume_transfer(dma_instance_en id, uint32_t channel)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->resume_transfer)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->resume_transfer(id, channel);
}

/**
 * \brief Stop a DMA transfer.
 *
 * Stops the DMA transfer on the specified channel.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_stop_transfer(dma_instance_en id, uint32_t channel)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->stop_transfer)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->stop_transfer(id, channel);
}

/**
 * \brief Abort a DMA transfer.
 *
 * Immediately terminates the DMA transfer and clears any pending state.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_abort_transfer(dma_instance_en id, uint32_t channel)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->abort_transfer)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->abort_transfer(id, channel);
}

/**
 * \brief Release a DMA channel.
 *
 * Frees the specified DMA channel and makes it available for reuse.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_free_channel(dma_instance_en id, uint32_t channel)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->free_channel)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->free_channel(id, channel);
}

/**
 * \brief Create DMA descriptors for a channel.
 *
 * Generates DMA descriptor(s) based on the provided channel configuration.
 * These descriptors may be used for standalone or linked transfers.
 *
 * The caller is responsible for performing any required cache maintenance
 * before starting the transfer.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 * \param cfg Pointer to DMA channel configuration.
 * \param desc_out Pointer to store the descriptor handle.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_create_descriptor(dma_instance_en id, uint32_t channel,
                                    const dma_channel_config_t *cfg,
                                    dma_descriptor_handle_t *desc_out)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->dma_create_descriptor)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->dma_create_descriptor(id, channel, cfg, desc_out);
}

/**
 * \brief Link two DMA descriptors.
 *
 * Links two DMA descriptors to form a chained transfer sequence.
 *
 * \param id DMA instance ID.
 * \param first First DMA descriptor handle.
 * \param second Second DMA descriptor handle.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_link_descriptors(dma_instance_en id,dma_descriptor_handle_t first,
                                    dma_descriptor_handle_t second)
{
    dma_ctx_t *ctx = dma_get_ctx(id); /* backend helper */
    if (!ctx || !ctx->ops || !ctx->ops->link_descriptors)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->link_descriptors(first, second);
}

/**
 * \brief Start a DMA descriptor chain.
 *
 * Starts a DMA transfer using a previously created descriptor chain.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 * \param first Pointer to the first descriptor in the chain.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_start_descriptor_chain(dma_instance_en id,
                                        uint32_t channel,
                                        dma_descriptor_handle_t *first)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->start_descriptor)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->start_descriptor(id, channel, first);
}

/**
 * \brief Free a DMA descriptor.
 *
 * Releases the resources associated with a DMA descriptor.
 *
 * \param id DMA instance ID.
 * \param desc DMA descriptor handle.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_free_descriptor(dma_instance_en id, dma_descriptor_handle_t desc)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->free_descriptor)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->free_descriptor(desc);
}

/**
 * \brief Trigger a DMA transfer via software.
 *
 * Issues a software trigger to the specified DMA channel.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 * \param trigger_target Target of the software trigger.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_sw_trig(dma_instance_en id,  uint32_t channel,
                            dma_trigger_target_en trigger_target)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->sw_trigger)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->sw_trigger(id, channel, trigger_target);
}

/**
 * \brief Configure software trigger parameters for a DMA channel.
 *
 * Sets up software trigger configuration for the specified DMA channel.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 * \param config Pointer to software trigger configuration structure.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_sw_trig_config(dma_instance_en id, uint32_t channel,
                                    const dma_sw_trigger_config_t *config)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->sw_trig_config)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->sw_trig_config(id, channel, config);
}

/**
 * \brief Configure hardware trigger parameters for a DMA channel.
 *
 * Configures a hardware trigger source for the specified DMA channel.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 * \param config Pointer to hardware trigger configuration structure.
 *
 * \return DMA_OK on success, error code otherwise.
 */

dma_status_en dma_hw_trig_config(dma_instance_en id, uint32_t channel,
                                    const dma_hw_trigger_config_t *config)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->dma_hw_trig_config)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->dma_hw_trig_config(id, channel, config);
}

/**
 * \brief Request a DMA channel.
 *
 * Allocates a DMA channel based on the requested attributes.
 *
 * \param id DMA instance ID.
 * \param channel Pointer to store allocated channel number.
 * \param attr Pointer to channel attribute requirements.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_channel_request(dma_instance_en id, uint32_t *channel,
                                 dma_channel_attr_t *attr)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->channel_request)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->channel_request(id, channel, attr);
}

/**
 * \brief Request a DMA peripheral channel.
 */
dma_status_en dma_peripheral_channel_request(dma_instance_en id, uint32_t *channel,
                                 dma_channel_attr_t *attr, dma_peripheral_type_en periph,
                                 uint32_t periph_instance, bool is_tx)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->peripheral_channel_request)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->peripheral_channel_request(id, channel, attr, periph,
                                                periph_instance, is_tx);
}

/**
 * \brief Get peripheral DMA trigger selector.
 */
dma_status_en dma_peripheral_get_trigger_sel(dma_instance_en id, dma_peripheral_type_en periph,
                                             uint32_t periph_instance, bool is_tx,
                                             dma_trigger_in_sel_en *trig_sel)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->peripheral_get_trigger_sel)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->peripheral_get_trigger_sel(id, periph, periph_instance, is_tx, trig_sel);
}

/**
 * \brief Unmask a peripheral DMA request for the selected channel and direction.
 *
 * \param id DMA instance ID.
 * \param channel DMA channel number.
 * \param is_tx true for TX request mask, false for RX request mask.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_peripheral_unmask_request(dma_instance_en id, uint32_t channel, bool is_tx)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->peripheral_unmask_request)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->peripheral_unmask_request(id, channel, is_tx);
}

/**
 * \brief Request and reserve a specific DMA channel.
 *
 * Allocates the requested channel index and initializes channel context
 * to secure/privileged defaults.
 *
 * \param id DMA instance ID.
 * \param channel Channel index to allocate.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_request_specific_channel(dma_instance_en id, uint32_t channel)
{
    dma_status_en rc = DMA_OK;
    dma_ctx_t *ctx = dma_get_ctx(id);

    if (!ctx || !ctx->ops || !ctx->ops->channel_request_specific)
        return DMA_ERROR_INVALID_INSTANCE;

    if (channel >= ctx->number_of_channels)
        return DMA_ERROR_INVALID_CHANNEL;

    rc = ctx->ops->channel_request_specific(id, channel);
    if (rc != DMA_OK)
        return rc;

    ctx->channel_attrs[channel].base_address = (uint32_t)(ctx->base_secure);
    ctx->channel_attrs[channel].security = DMA_SECURITY_SECURE;
    ctx->channel_attrs[channel].privilege = DMA_PRIVILEGE_PRIVILEGED;
    DMA_SEC_CHPTR(ctx->channel_attrs[channel].base_address) |=
        channel & DMA_SEC_CHPTR__CHPTR_MASK;
    DMA_SEC_CHCFG(ctx->channel_attrs[channel].base_address) |=
        DMA_SEC_CHCFG__CHPRIV_SET(1);

    return DMA_OK;
}

/**
 * \brief Initialize DMA channel for memory-to-memory transfers.
 *
 * \details Pre-allocates a DMA channel and semaphore to avoid
 *          per-transfer allocation overhead.
 *
 * \param id DMA instance ID.
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_channel_alloc(dma_instance_en id)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->dma_channel_alloc)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->dma_channel_alloc(id);
}

/**
 * \brief Get the done semaphore for a DMA instance.
 *
 * \details Returns the semaphore signaled by the DMA interrupt handler
 *          on transfer completion.
 *
 * \param id DMA instance ID.
 *
 * \return SemaphoreHandle_t on success, NULL if not supported or not initialized.
 */
SemaphoreHandle_t dma_get_done_semaphore(dma_instance_en id)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->get_done_semaphore)
        return NULL;
    return ctx->ops->get_done_semaphore(id);
}

/**
 * \brief M2M data using system DMA
 *
 * \details Uses pre-allocated DMA channel with maximum burst size
 *          for optimal throughput.
 *
 * \param id            DMA instance ID.
 * \param dest_buf      Destination buffer address
 * \param src_buf       Source buffer address
 * \param transfer_size Size of data to transfer in bytes
 * \param callback      DMA event callback
 *
 * \return DMA_OK on success, error code otherwise.
 */
dma_status_en dma_memcpy(dma_instance_en id, uint8_t* dest_buf, const uint8_t* src_buf,
                         uint32_t transfer_size, dma_event_callback_t callback)
{
    dma_ctx_t *ctx = dma_get_ctx(id);
    if (!ctx || !ctx->ops || !ctx->ops->dma_memcpy)
        return DMA_ERROR_INVALID_INSTANCE;

    return ctx->ops->dma_memcpy(id, dest_buf, src_buf, transfer_size, callback);
}
