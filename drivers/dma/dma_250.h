/**
 * \file    DMA_250.h
 * \version 2.00
 * \brief   ARM CoreLink DMA controller driver interface
 * \details This header contains the exported definitions, variables, and
 *          function declarations for the ARM CoreLink DMA driver.
 * Copyright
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
 *
 */

#ifndef DMA_250_H
#define DMA_250_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "dma_registers.h"
#include "dma.h"
#include "syna_device.h"
#include "FreeRTOS.h"
#include "semphr.h"

/*******************************************************************************
*                              Variable Declarations
*******************************************************************************/

extern SemaphoreHandle_t dma_250_done_semaphore;

/*******************************************************************************
*                              Function Declarations
*******************************************************************************/
/**
* \addtogroup group_dma_general_functions
* \{
* \brief General functions for DMA driver. These functions provide basic
* functionality on top of DMA hardware registers.
*/

/*******************************************************************************
* Function Name: dma_250_init
****************************************************************************//**
*
* Initializes the DMA controller instance and internal driver state.
*
* \param instance
* DMA controller instance identifier.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
* \note
* This function must be called before any other DMA API is used.
*
*******************************************************************************/
dma_status_en dma_250_init(dma_instance_en instance);

/*******************************************************************************
* Function Name: dma_250_deinit
****************************************************************************//**
*
* Deinitializes the DMA controller instance and resets internal driver state.
*
* \param instance
* DMA controller instance identifier.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_deinit(dma_instance_en instance);

/*******************************************************************************
* Function Name: dma_250_request_channel
****************************************************************************//**
*
* Requests and reserves a free DMA channel for use based on requirements.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Pointer to variable that receives the allocated channel.
*
* \param attr
* Pointer to channel requirements structure.
*
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_channel_request(dma_instance_en instance, uint32_t *channel,
                                 dma_channel_attr_t *attr);

/*******************************************************************************
* Function Name: dma_250_request_channel_specific
****************************************************************************//**
*
* Requests and reserves a specific DMA channel by channel number.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_request_channel_specific(dma_instance_en instance,
                                            uint32_t channel);

/*******************************************************************************
* Function Name: dma_250_free_channel
****************************************************************************//**
*
* Releases a previously requested DMA channel, making it available for reuse.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_free_channel(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_250_prepare_transfer
****************************************************************************//**
*
* Prepares and configures a DMA transfer, making it ready to start.
* This function validates parameters, configures hardware registers,
* and prepares the channel for execution.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \param config
* Pointer to the complete DMA channel configuration.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_prepare_transfer(dma_instance_en instance,  uint32_t channel,
                                    dma_channel_config_t* config);

/*******************************************************************************
* Function Name: dma_250_start_transfer
****************************************************************************//**
*
* Starts the DMA transfer on the specified channel.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_start_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_250_sw_trig_config
****************************************************************************//**
*
* Configures software trigger settings for the specified DMA channel.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \param config
* Pointer to software trigger configuration structure.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_sw_trig_config(dma_instance_en instance, uint32_t channel,
                                const dma_sw_trigger_config_t* config);

/*******************************************************************************
* Function Name: dma_250_sw_trig
****************************************************************************//**
*
* Issues a software trigger to the specified DMA channel.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \param trigger_target
* Source or destination trigger target.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_sw_trig(dma_instance_en instance,  uint32_t channel,
                            dma_trigger_target_en trigger_target);

/*******************************************************************************
* Function Name: dma_250_hw_trig_configs
****************************************************************************//**
*
* Configures hardware trigger settings for the specified DMA channel.
*
* \param[in] id
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \param[in] config
* Pointer to hardware trigger configuration structure.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_hw_trig_configs(dma_instance_en id, uint32_t channel,
                                 const dma_hw_trigger_config_t *config);

/*******************************************************************************
* Function Name: dma_250_peripheral_channel_request
****************************************************************************//**
*
* Allocates a DMA channel mapped to the specified peripheral.
*
* Retrieves the SoC-mapped channel for the given peripheral and direction,
* validates it, and requests that specific channel. On success, returns the
* allocated channel index and optionally its attributes.
*
* \param[in] id
* DMA controller instance identifier.
*
* \param[out] channel
* Pointer to store the allocated DMA channel index (must not be NULL).
*
* \param[out] attr
* Pointer to store channel attributes (optional, can be NULL).
*
* \param[in] periph
* Peripheral type.
*
* \param[in] periph_instance
* Peripheral instance index.
*
* \param[in] is_tx
* Transfer direction (true = TX, false = RX).
*
* \return \ref dma_status_en
* - DMA_OK                          : Channel allocated successfully
* - DMA_ERROR_INVALID_PARAMETER     : Invalid pointer or context
* - DMA_ERROR_INVALID_INSTANCE      : Invalid DMA instance
* - DMA_ERROR_PERIPH_INVALID_INSTANCE : No valid mapping for peripheral
* - DMA_ERROR_INVALID_CHANNEL       : Mapped channel out of range
* - Other error codes               : Channel allocation failure
*
*******************************************************************************/
dma_status_en dma_250_peripheral_channel_request(dma_instance_en id, uint32_t *channel,
                                                 dma_channel_attr_t *attr,
                                                 dma_peripheral_type_en periph,
                                                 uint32_t periph_instance,
                                                 bool is_tx);

/*******************************************************************************
* Function Name: dma_250_peripheral_get_trigger_sel
****************************************************************************//**
*
* Retrieves the DMA trigger selection mapped to the specified peripheral.
*
* This function queries the SoC-specific mapping to obtain the DMA trigger
* input selection corresponding to the given peripheral instance and
* transfer direction.
*
* \param[in] id
* DMA controller instance identifier.
*
* \param[in] periph
* Peripheral type.
*
* \param[in] periph_instance
* Peripheral instance index.
*
* \param[in] is_tx
* Transfer direction (true = TX, false = RX).
*
* \param[out] trig_sel
* Pointer to store the trigger selection (must not be NULL).
*
* \return \ref dma_status_en
* - DMA_OK                          : Trigger selection retrieved successfully
* - DMA_ERROR_INVALID_INSTANCE      : Invalid DMA instance
* - DMA_ERROR_INVALID_PARAMETER     : NULL pointer for trig_sel
* - DMA_ERROR_PERIPH_INVALID_INSTANCE : No valid mapping for peripheral
*
*******************************************************************************/
dma_status_en dma_250_peripheral_get_trigger_sel(dma_instance_en id,
                                                 dma_peripheral_type_en periph,
                                                 uint32_t periph_instance,
                                                 bool is_tx,
                                                 dma_trigger_in_sel_en *trig_sel);

/*******************************************************************************
* Function Name: dma_250_peripheral_unmask_request
****************************************************************************//**
*
* Unmasks peripheral request line for the selected channel and direction.
*
* \param[in] id
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \param[in] is_tx
* true for TX path, false for RX path.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_peripheral_unmask_request(dma_instance_en id, uint32_t channel,
                                                bool is_tx);

/*******************************************************************************
* Function Name: dma_250_get_status
****************************************************************************//**
*
* Returns the current status flags of the specified DMA channel.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \param status
* Pointer to store the status flags.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_get_status(dma_instance_en instance,  uint32_t channel,
                            uint32_t* status);

/*******************************************************************************
* Function Name: dma_250_clear_status
****************************************************************************//**
*
* Clears the specified status flags for the DMA channel.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \param mask
* Status mask to clear (combination of dma_250_status_flags_en).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_clear_status(dma_instance_en instance,  uint32_t channel,
                                uint32_t mask);

/*******************************************************************************
* Function Name: dma_250_enable_int
****************************************************************************//**
*
* Enables interrupts for the specified DMA channel.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \param mask
* Interrupt mask (combination of dma_interrupt_flags_en).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_enable_int(dma_instance_en instance,  uint32_t channel,
                                uint32_t mask);

/*******************************************************************************
* Function Name: dma_250_disable_ints
****************************************************************************//**
*
* Disables the specified interrupt sources for the given DMA channel.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel for which interrupts need to be disabled.
*
* \param mask
* Interrupt mask specifying which interrupts to disable
* (combination of dma_ch_interrupt_en flags).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_disable_ints(dma_instance_en instance,  uint32_t channel,
                                uint32_t mask);

/*******************************************************************************
* Function Name: dma_250_get_error
****************************************************************************//**
*
* Retrieves error information for the specified DMA channel.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \param error
* Pointer to store the error information.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_get_error(dma_instance_en instance,  uint32_t channel,
                            uint32_t* error);

/*******************************************************************************
* Function Name: dma_250_pause_transfer
****************************************************************************//**
*
* Pauses the active DMA transfer on the specified channel.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_pause_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_250_resume_transfer
****************************************************************************//**
*
* Resumes a previously paused DMA transfer on the specified channel.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_resume_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_250_stop_transfer
****************************************************************************//**
*
* Stops the DMA transfer on the specified channel and resets channel state.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_stop_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_250_abort_transfer
****************************************************************************//**
*
* Aborts an ongoing DMA transfer on the specified channel.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_abort_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_250_get_remaining_bytes
****************************************************************************//**
*
* Retrieves the number of bytes remaining in the current DMA transfer.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \param remaining
* Pointer to store the remaining byte count.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_get_remaining_bytes(dma_instance_en instance,  uint32_t channel,
                                        uint32_t* remaining);

/*******************************************************************************
* Function Name: dma_250_channel_is_active
****************************************************************************//**
*
* Checks if the specified DMA channel is currently active.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \param active
* Channel active status
*
* \return
* true if the channel is active; false otherwise.
*
*******************************************************************************/
dma_status_en dma_250_channel_is_active(dma_instance_en instance,  uint32_t channel, bool *active);

/*******************************************************************************
* Function Name: dma_250_create_descriptor
****************************************************************************//**
*
* Creates a DMA command descriptor based on the provided configuration.
* Automatically generates the header and includes only the relevant fields
* required for the DMA transfer.
*
* \param config
* Pointer to the DMA channel configuration structure.
*
* \param descriptor
* Pointer to a variable that receives the created descriptor handle.
* The descriptor must be pre-allocated and aligned as per hardware
* requirements (typically 32-byte alignment).
*
* \return
* \ref dma_status_en - Error code indicating success or reason for failure.
*
* \note
* - The descriptor format includes a header followed by optional register
*   fields based on the provided configuration.
* - Descriptor linking must be performed using
*   \ref dma_link_descriptors before chain execution.
*******************************************************************************/
dma_status_en dma_250_create_descriptor(dma_instance_en instance, uint32_t channel,
                                    const dma_channel_config_t *config,
                                    dma_descriptor_handle_t *descriptor_out);

/*******************************************************************************
* Function Name: dma_250_link_descriptors
****************************************************************************//**
*
* Links two descriptors together to form a command chain.
*
* \param first_desc
* Handle to the first descriptor.
*
* \param second_desc
* Handle to the second descriptor to link to.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_link_descriptors(dma_descriptor_handle_t first_desc,
                                    dma_descriptor_handle_t second_desc);

/*******************************************************************************
* Function Name: dma_250_start_descriptor_chain
****************************************************************************//**
*
* Starts execution of a descriptor chain by setting the initial command
* and linking to the first descriptor.
*
* \param instance
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used.
*
* \param first_desc
* Handle to the first descriptor in the chain.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_start_descriptor_chain(dma_instance_en instance,
                                        uint32_t channel,
                                        dma_descriptor_handle_t* first_desc);

/*******************************************************************************
* Function Name: dma_250_free_descriptor
****************************************************************************//**
*
* Frees a descriptor handle and releases associated resources.
*
* \param descriptor
* Descriptor handle to free.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_free_descriptor(dma_descriptor_handle_t descriptor);

/*******************************************************************************
* Function Name: dma_250_channel_interrupt_handler
****************************************************************************//**
*
* Handles the interrupt for a specific DMA channel.
*
* \param[in] id
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \return void
*
*******************************************************************************/
ISR_CODE void dma_250_channel_interrupt_handler(dma_instance_en id, uint32_t channel);

/*******************************************************************************
* Function Name: dma_250_channel_alloc
****************************************************************************//**
*
* Initialize DMA channel for memory-to-memory transfers.
*
* \param[in] id
* DMA controller instance identifier.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_channel_alloc(dma_instance_en id);

/*******************************************************************************
* Function Name: dma_250_memcpy
****************************************************************************//**
*
* Memory-to-memory data transfer using system DMA.
*
* \param[in] id
* DMA controller instance identifier.
*
* \param[out] dest_buf      Destination buffer address
* \param[in]  src_buf       Source buffer address
* \param[in]  transfer_size Size of data to transfer in bytes
* \param[in]  callback      DMA event callback
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_250_memcpy(dma_instance_en id, uint8_t* dest_buf, const uint8_t* src_buf,
                             uint32_t transfer_size, dma_event_callback_t callback);

/*******************************************************************************
* Function Name: dma_250_get_done_semaphore
****************************************************************************//**
*
* Returns the done semaphore for the DMA-250 instance.
*
* \details Semaphore is signaled by the DMA-250 interrupt handler on
*          transfer completion.
*
* \param[in] id
* DMA controller instance identifier.
*
* \return SemaphoreHandle_t on success, NULL if not initialized.
*
*******************************************************************************/
SemaphoreHandle_t dma_250_get_done_semaphore(dma_instance_en id);

/** \} group_dma_general_functions */

/** \} group_dma_driver */

#ifdef __cplusplus
}
#endif

#endif /* DMA_250_H */
