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

#ifndef DMA_PRIV_H
#define DMA_PRIV_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "dma_registers.h"
#include "dma.h"
#include "FreeRTOS.h"
#include "semphr.h"

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

/**
 * @brief DMA operations table.
 *
 * This structure defines a function pointer table (virtual function table)
 * for DMA driver implementations.
 */
typedef struct dma_ops {

    dma_status_en (*init)(dma_instance_en id);
    dma_status_en (*deinit)(dma_instance_en id);
    dma_status_en (*dma_prepare_transfer)(dma_instance_en id, uint32_t channel,
                                      dma_channel_config_t *config);
    dma_status_en (*enable_int)(dma_instance_en id, uint32_t channel,
                                uint32_t mask);
    dma_status_en (*disable_ints)(dma_instance_en id, uint32_t channel,
                                uint32_t mask);
    dma_status_en (*get_error)(dma_instance_en id, uint32_t channel,
                                uint32_t *error);
    dma_status_en (*start_transfer)(dma_instance_en id, uint32_t channel);
    dma_status_en (*pause_transfer)(dma_instance_en id, uint32_t channel);
    dma_status_en (*resume_transfer)(dma_instance_en id, uint32_t channel);
    dma_status_en (*stop_transfer)(dma_instance_en id, uint32_t channel);
    dma_status_en (*abort_transfer)(dma_instance_en id, uint32_t channel);
    dma_status_en (*free_channel)(dma_instance_en id, uint32_t channel);
    dma_status_en (*dma_create_descriptor)(dma_instance_en id, uint32_t channel,
                                       const dma_channel_config_t *config,
                                       dma_descriptor_handle_t *descriptor_out);
    dma_status_en (*link_descriptors)(dma_descriptor_handle_t first,
                                        dma_descriptor_handle_t second);
    dma_status_en (*start_descriptor)(dma_instance_en id, uint32_t channel,
                                      dma_descriptor_handle_t *first_desc);
    dma_status_en (*free_descriptor)(dma_descriptor_handle_t descriptor);
    dma_status_en (*get_status)(dma_instance_en id, uint32_t channel,
                                uint32_t *status);
    dma_status_en (*clear_status)(dma_instance_en id, uint32_t channel,
                                uint32_t mask);
    dma_status_en (*dma_get_remaining_bytes)(dma_instance_en instance, uint32_t channel,
                                        uint32_t* remaining);
    dma_status_en (*sw_trigger)(dma_instance_en id, uint32_t channel,
                                dma_trigger_target_en trigger_target);
    dma_status_en (*channel_request)(dma_instance_en id, uint32_t *channel,
                                     dma_channel_attr_t *attr);
    dma_status_en (*peripheral_channel_request)(dma_instance_en id, uint32_t *channel,
                                     dma_channel_attr_t *attr, dma_peripheral_type_en periph,
                                     uint32_t periph_instance, bool is_tx);
    dma_status_en (*peripheral_get_trigger_sel)(dma_instance_en id,
                                     dma_peripheral_type_en periph,
                                     uint32_t periph_instance, bool is_tx,
                                     dma_trigger_in_sel_en *trig_sel);
    dma_status_en (*peripheral_unmask_request)(dma_instance_en id, uint32_t channel,
                                               bool is_tx);
    dma_status_en (*channel_request_specific)(dma_instance_en id, uint32_t channel);
    dma_status_en (*sw_trig_config)(dma_instance_en id, uint32_t channel,
                                    const dma_sw_trigger_config_t *config);
    dma_status_en (*dma_hw_trig_config)(dma_instance_en id, uint32_t channel,
                                    const dma_hw_trigger_config_t *config);
    void (*dma_channel_interrupt_handler)(dma_instance_en id, uint32_t channel);
    dma_status_en (*dma_channel_alloc)(dma_instance_en id);
    dma_status_en (*dma_memcpy)(dma_instance_en id, uint8_t* dest_buf, const uint8_t* src_buf,
                                uint32_t transfer_size, dma_event_callback_t callback);
    SemaphoreHandle_t (*get_done_semaphore)(dma_instance_en id);
} dma_ops_t;

/**
 * @brief DMA context structure.
 *
 * Holds runtime information for a DMA hardware instance. 
 */
typedef struct dma_ctx {
    DMA_REG_Type *base_secure;
    DMA_REG_Type *base_non_secure;
    uint32_t number_of_channels;
    uint16_t num_of_in_trigger_lines;
    const uint32_t *irq_list;
    dma_channel_attr_t *channel_attrs;
    dma_channel_config_t *channel_configs;
    dma_state_en state;
    SemaphoreHandle_t mutex;
    StaticSemaphore_t mutex_buf;
    dma_ops_t const *ops;
    uint32_t type;
} dma_ctx_t;

#ifdef __cplusplus
}
#endif

#endif /* DMA_PRIV_H */
