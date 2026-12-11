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

#ifndef DMA_350_H
#define DMA_350_H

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
/*******************************************************************************
*                              Function Declarations
*******************************************************************************/
/**
* \addtogroup group_dma_functions
* \{
* General functions for DMA driver. These functions provide basic
* functionality on top of DMA hardware registers.
*/

/*******************************************************************************
* Function Name: dma_350_init
****************************************************************************//**
*
* Initializes the DMA controller instance and internal driver state.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
* \pre None - this is the first function that must be called.
* \post DMA controller instance is initialized and ready for channel requests.
*
* \note
* This function must be called before any other DMA API is used.
* Multiple calls to this function for the same instance are safe.
*
*******************************************************************************/
dma_status_en dma_350_init(dma_instance_en instance);

/*******************************************************************************
* Function Name: dma_350_deinit
****************************************************************************//**
*
* Deinitializes the DMA controller instance and resets internal driver state.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_deinit(dma_instance_en instance);

/*******************************************************************************
* Function Name: dma_request_channel
****************************************************************************//**
*
* Requests and reserves a free DMA channel for use based on requirements.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[out] channel
* Pointer to variable that receives the allocated channel number.
*
* \param[in] attr
* Pointer to channel requirements structure specifying desired channel attributes.
*
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
* \pre DMA controller instance must be initialized using ::dma_350_init.
* \post If successful, a channel is allocated and ready for configuration.
*
* \note
* The allocated channel number is returned via the channel parameter.
* Channel attributes specify requirements like 2D support, template support, etc.
*
*******************************************************************************/
dma_status_en dma_350_channel_request(dma_instance_en instance, uint32_t *channel,
                                 dma_channel_attr_t *attr);

/*******************************************************************************
* Function Name: dma_350_request_channel_specific
****************************************************************************//**
*
* Requests and reserves a specific DMA channel by channel number.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_request_channel_specific(dma_instance_en instance,
                                            uint32_t channel);

/*******************************************************************************
* Function Name: dma_350_free_channel
****************************************************************************//**
*
* Releases a previously requested DMA channel, making it available for reuse.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_free_channel(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_350_prepare_transfer
****************************************************************************//**
*
* Prepares and configures a DMA transfer, making it ready to start.
* This function validates parameters, configures hardware registers,
* and prepares the channel for execution.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \param[in] config
* Pointer to the complete DMA channel configuration structure containing
* transfer parameters, source/destination addresses, and callback settings.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
* \pre
* - DMA controller instance must be initialized using ::dma_350_init.
* - Channel must be allocated using ::dma_350_channel_request or ::dma_350_request_specific_channel.
* - Configuration structure must be properly initialized with valid parameters.
*
* \post
* - If successful, channel is configured and ready to start transfer.
* - Hardware registers are programmed with transfer parameters.
* - Callback function is registered if provided in configuration.
*
* \note
* This function validates all parameters before configuring the hardware.
* Any previous configuration on this channel will be overwritten.
*
*******************************************************************************/
dma_status_en dma_350_prepare_transfer(dma_instance_en instance,  uint32_t channel,
                                    dma_channel_config_t* config);

/*******************************************************************************
* Function Name: dma_350_start_transfer
****************************************************************************//**
*
* Starts the DMA transfer on the specified channel.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_start_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_350_peripheral_channel_request
****************************************************************************//**
*
* Requests and allocates a DMA channel using default attributes.
*
* For DMA-350, peripheral parameters are not used. The function allocates
* a free channel and optionally returns its attributes.
*
* \param[in] id
* DMA controller instance identifier.
*
* \param[out] channel
* Pointer to store the allocated DMA channel index (must not be NULL).
*
* \param[out] attr
* Pointer to store DMA channel attributes (optional, can be NULL).
*
* \param[in] periph
* Peripheral type (unused for DMA-350).
*
* \param[in] periph_instance
* Peripheral instance index (unused for DMA-350).
*
* \param[in] is_tx
* Transfer direction (unused for DMA-350).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_peripheral_channel_request(dma_instance_en id, uint32_t *channel,
                                                 dma_channel_attr_t *attr,
                                                 dma_peripheral_type_en periph,
                                                 uint32_t periph_instance,
                                                 bool is_tx);

/*******************************************************************************
* Function Name: dma_350_peripheral_get_trigger_sel
****************************************************************************//**
*
* Retrieves the DMA trigger selection for the specified peripheral.
*
* This function queries the SoC mapping to obtain the trigger input
* selection for a given peripheral instance and transfer direction.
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
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_peripheral_get_trigger_sel(dma_instance_en id,
                                                 dma_peripheral_type_en periph,
                                                 uint32_t periph_instance,
                                                 bool is_tx,
                                                 dma_trigger_in_sel_en *trig_sel);

/*******************************************************************************
* Function Name: dma_350_peripheral_unmask_request
****************************************************************************//**
*
* Unmasks peripheral request line for the selected channel and direction.
*
* \param id
* DMA controller instance identifier.
*
* \param channel
* Number of the channel being used (0 to max channels - 1).
*
* \param is_tx
* true for TX path, false for RX path.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*******************************************************************************/
dma_status_en dma_350_peripheral_unmask_request(dma_instance_en id, uint32_t channel,
                                                bool is_tx);

/*******************************************************************************
* Function Name: dma_350_sw_trig_config
****************************************************************************//**
*
* Configures software trigger settings for the specified DMA channel.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \param[in] config
* Pointer to software trigger configuration structure.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_sw_trig_config(dma_instance_en instance, uint32_t channel,
                                const dma_sw_trigger_config_t* config);

/*******************************************************************************
* Function Name: dma_350_sw_trig
****************************************************************************//**
*
* Issues a software trigger to the specified DMA channel.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \param[in] trigger_target
* Source or destination trigger target (dma_trigger_target_en).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_sw_trig(dma_instance_en instance,  uint32_t channel,
                            dma_trigger_target_en trigger_target);

/*******************************************************************************
* Function Name: dma_350_hw_trig_configs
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
dma_status_en dma_350_hw_trig_configs(dma_instance_en id, uint32_t channel,
                                 const dma_hw_trigger_config_t *config);

/*******************************************************************************
* Function Name: dma_350_get_status
****************************************************************************//**
*
* Returns the current status flags of the specified DMA channel.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \param[out] status
* Pointer to store the current status flags (combination of dma_status_flags_en).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_get_status(dma_instance_en instance,  uint32_t channel,
                            uint32_t* status);

/*******************************************************************************
* Function Name: dma_350_clear_status
****************************************************************************//**
*
* Clears the specified status flags for the DMA channel.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \param[in] mask
* Status mask specifying which flags to clear (combination of dma_status_flags_en).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_clear_status(dma_instance_en instance,  uint32_t channel,
                                uint32_t mask);

/*******************************************************************************
* Function Name: dma_350_enable_int
****************************************************************************//**
*
* Enables interrupts for the specified DMA channel.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \param[in] mask
* Interrupt mask specifying which interrupts to enable (combination of dma_interrupt_flags_en).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_enable_int(dma_instance_en instance,  uint32_t channel,
                                uint32_t mask);

/*******************************************************************************
* Function Name: dma_350_disable_ints
****************************************************************************//**
*
* Disables the specified interrupt sources for the given DMA channel.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel for which interrupts need to be disabled (0 to max channels - 1).
*
* \param[in] mask
* Interrupt mask specifying which interrupts to disable
* (combination of dma_ch_interrupt_en flags).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_disable_ints(dma_instance_en instance,  uint32_t channel,
                                uint32_t mask);

/*******************************************************************************
* Function Name: dma_350_get_error
****************************************************************************//**
*
* Retrieves error information for the specified DMA channel.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \param[out] error
* Pointer to store the error information and error codes.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_get_error(dma_instance_en instance,  uint32_t channel,
                            uint32_t* error);

/*******************************************************************************
* Function Name: dma_350_pause_transfer
****************************************************************************//**
*
* Pauses the active DMA transfer on the specified channel.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_pause_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_350_resume_transfer
****************************************************************************//**
*
* Resumes a previously paused DMA transfer on the specified channel.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_resume_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_350_stop_transfer
****************************************************************************//**
*
* Stops the DMA transfer on the specified channel and resets channel state.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_stop_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_350_abort_transfer
****************************************************************************//**
*
* Aborts an ongoing DMA transfer on the specified channel.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_abort_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_350_get_remaining_bytes
****************************************************************************//**
*
* Retrieves the number of bytes remaining in the current DMA transfer.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \param[out] remaining
* Pointer to store the remaining byte count for the current transfer.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_get_remaining_bytes(dma_instance_en instance,  uint32_t channel,
                                        uint32_t* remaining);

/*******************************************************************************
* Function Name: dma_350_channel_is_active
****************************************************************************//**
*
* Checks if the specified DMA channel is currently active.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \param[out] active
* Pointer to store the channel active status (true if active, false if idle).
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_350_channel_is_active(dma_instance_en instance,  uint32_t channel, bool *active);

/*******************************************************************************
* Function Name: dma_350_create_descriptor
****************************************************************************//**
*
* Creates a DMA command descriptor based on the provided configuration.
* Automatically generates the header and includes only the relevant fields
* required for the DMA transfer.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used.
*
* \param[in] config
* Pointer to the DMA channel configuration structure.
*
* \param[out] descriptor_out
* Pointer to a variable that receives the created descriptor handle.
* The descriptor memory must be pre-allocated by the caller and aligned as per hardware
* requirements (typically 32-byte alignment). The caller is responsible for memory management.
*
* \return
* \ref dma_status_en - Error code indicating success or reason for failure.
*
* \note
* - The descriptor format includes a header followed by optional register
*   fields based on the provided configuration.
* - Descriptor linking must be performed using
*   \ref dma_350_link_descriptors before chain execution.
* - This function does NOT allocate memory for the descriptor. The caller must
*   provide pre-allocated, properly aligned memory via descriptor_out parameter.
*******************************************************************************/
dma_status_en dma_350_create_descriptor(dma_instance_en instance, uint32_t channel,
                                    const dma_channel_config_t *config,
                                    dma_descriptor_handle_t *descriptor_out);

/*******************************************************************************
* Function Name: dma_350_link_descriptors
****************************************************************************//**
*
* Links two descriptors together to form a command chain.
*
* \param[in] first_desc
* Handle to the first descriptor in the chain.
*
* \param[in] second_desc
* Handle to the second descriptor to link to the first descriptor.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
* \pre
* Both descriptors must be created using ::dma_350_create_descriptor.
*
* \post
* If successful, first_desc will point to second_desc in the chain.
*
* \note
* This function modifies the first descriptor to link to the second descriptor.
* Multiple descriptors can be chained by calling this function repeatedly.
*
*******************************************************************************/
dma_status_en dma_350_link_descriptors(dma_descriptor_handle_t first_desc,
                                    dma_descriptor_handle_t second_desc);

/*******************************************************************************
* Function Name: dma_350_start_descriptor_chain
****************************************************************************//**
*
* Starts execution of a descriptor chain by setting the initial command
* and linking to the first descriptor.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \param[in] channel
* Number of the channel being used (0 to max channels - 1).
*
* \param[in] first_desc
* Pointer to handle of the first descriptor in the chain to execute.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
* \pre
* - DMA controller instance must be initialized using ::dma_350_init.
* - Channel must be allocated and configured.
* - Descriptor chain must be properly created and linked.
*
* \post
* - If successful, descriptor chain execution begins on the specified channel.
*
* \note
* The first_desc parameter is a pointer to the descriptor handle, not the handle itself.
*
*******************************************************************************/
dma_status_en dma_350_start_descriptor_chain(dma_instance_en instance,
                                        uint32_t channel,
                                        dma_descriptor_handle_t* first_desc);

/*******************************************************************************
* Function Name: dma_350_free_descriptor
****************************************************************************//**
*
* Frees a descriptor handle and releases associated resources.
* This function only releases internal driver resources associated with the descriptor.
* It does NOT free the descriptor memory itself, as that memory was provided by the caller.
*
* \param[in] descriptor
* Descriptor handle to free and release associated driver resources.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
* \note
* This function does NOT free the descriptor memory. The caller is responsible
* for freeing the descriptor memory that was originally provided to ::dma_350_create_descriptor.
* Only internal driver resources and associations are released.
*
*******************************************************************************/
dma_status_en dma_350_free_descriptor(dma_descriptor_handle_t descriptor);

/*******************************************************************************
* Function Name: dma_350_channel_interrupt_handler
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
ISR_CODE void dma_350_channel_interrupt_handler(dma_instance_en id, uint32_t channel);

/*******************************************************************************
* Function Name: dma_350_channel_alloc
****************************************************************************//**
*
* Initialize DMA channel for memory-to-memory transfers
*
* \param[in] id
* DMA controller instance identifier.
*
* \return \ref dma_status_en
* DMA_OK
*
*******************************************************************************/
dma_status_en dma_350_channel_alloc(dma_instance_en id);

/*******************************************************************************
* Function Name: dma_350_memcpy
****************************************************************************//**
*
* Memory-to-memory data transfer using system DMA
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
* DMA_OK
*
*******************************************************************************/
dma_status_en dma_350_memcpy(dma_instance_en id, uint8_t* dest_buf, const uint8_t* src_buf,
                             uint32_t transfer_size, dma_event_callback_t callback);

/*******************************************************************************
* Function Name: dma_350_get_done_semaphore
****************************************************************************//**
*
* Returns the done semaphore for the DMA-350 instance.
*
* \details Semaphore is signaled by the DMA-250 interrupt handler on
*          transfer completion.
*
* \param[in] id
* DMA controller instance identifier.
*
* \return NULL
*******************************************************************************/
SemaphoreHandle_t dma_350_get_done_semaphore(dma_instance_en id);

/** \} group_dma_functions */

/** \} group_dma_driver */

#ifdef __cplusplus
}
#endif

#endif /* DMA_350_H */
