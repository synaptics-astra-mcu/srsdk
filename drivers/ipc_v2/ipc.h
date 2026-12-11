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
 * @file	ipc.h
 * @brief	General ipc functionalities
 * @details	Header file of IPC driver, contains definitions, function declarations for IPC
 */

 #ifndef _IPC_H_
 #define _IPC_H_

 #ifdef __cplusplus
 extern "C" {
 #endif

 /*******************************************************************************
 *                              Include files
 *******************************************************************************/

#include <stdint.h>
#include <stdbool.h>
#include "syna_device.h"
#include "ipc_registers.h"    /* Hardware register definitions for IPC */

 /*******************************************************************************
 *                              Macro definitions
 *******************************************************************************/

 /***************************************************************************//**
 * \defgroup group_ipc_driver IPC
 * \{
 * \brief Synaptics IPC Driver
 *
 */

 /*******************************************************************************
  *                              Enumerations
  *******************************************************************************/
 /**
 * \defgroup group_ipc_enums Enumerated Types
 * \ingroup group_ipc_driver
 * \{
 * \brief Enumerated types for IPC driver
 */

 /**
  * \brief IPC driver return status codes.
  *
  * This enumeration defines the various return codes used by the IPC driver
  * to indicate operation results and specific error conditions.
  */
 typedef enum {
     /* IPC Driver */
     IPC_OK                     = 0,  /**< Operation completed successfully */
     IPC_ERROR                  = 1,  /**< General error */
     IPC_ERROR_BUSY             = 2,  /**< Bus or driver is busy */
     IPC_ERROR_TIMEOUT          = 3,  /**< Operation timed out */
     IPC_ERROR_UNSUPPORTED      = 4,  /**< Operation not supported on this instance */
     IPC_ERROR_PARAMETER        = 5,  /**< Invalid parameter provided */
     IPC_ERROR_LOCK_BUSY        = 6,  /**< Requested lock is already held by another core */
 } ipc_status_en;

 /**
  * \brief   IPC interrupt trigger types
  */
 typedef enum {
     IPC_INTR_WRITE  = 0,
     IPC_INTR_CHANGE = 1
 } ipc_intr_type_t;

 typedef void (*ipc_mailbox_cb_t)(ipc_instance_en id, ipc_mailbox_en mailbox, uint32_t status, void *user_data);
 typedef void (*ipc_lock_cb_t)(ipc_instance_en id, uint32_t status, void *user_data);
 /** \} group_ipc_enums */

 /*******************************************************************************
  *                                  Type Definitions
  *******************************************************************************/
 /**
 * \defgroup group_ipc_data_structures Data Structures
 * \ingroup group_ipc_driver
 * \{
 * \brief Data structures for IPC driver
 */

 /** \} group_ipc_data_structures */

 /*******************************************************************************
  *                             Function Prototypes
  *******************************************************************************/

 /**
 * \defgroup group_ipc_functions General Functions
 * \ingroup group_ipc_driver
 * \{
 * \brief General functions for IPC driver
 */

/*******************************************************************************
 *                         Function Name: ipc_init
 ********************************************************************************/
 /**
  * \brief Initialize the IPC instance and underlying hardware resources.
  *
  * This function performs low-level initialization of the IPC peripheral,
  * enables the associated clock, and clears any stale configuration.
  *
  * \param id
  * IPC instance identifier.
  *
  * \return \ref INIT_CODE
  * Status code indicating success or parameter validation failure.
  */
 INIT_CODE ipc_status_en ipc_init(ipc_instance_en id);

/*******************************************************************************
 *                         Function Name: ipc_deinit
 ********************************************************************************/
/**
* \brief Deinitialize the IPC peripheral and release driver resources.
*
* This function deinitializes the specified IPC instance, resets the hardware state,
* disables clocks and interrupts, and releases any internal resources used by the driver.
* After calling this function, the IPC instance must be reinitialized before use.
*
* \param id  IPC instance identifier (e.g., IPC0)
*
* \return Status code of type \ref ipc_status_en:
* -  IPC_OK              : Deinitialization successful
* -  IPC_ERROR_PARAMETER : Invalid IPC instance identifier
*/
ipc_status_en ipc_deinit(ipc_instance_en id);

 /*******************************************************************************
 *                      Function Name: ipc_write_comailbox
 ********************************************************************************/
 /**
  * Write a 32-bit value to a specified mailbox.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param mbox
  * Mailbox number (SOC_IPC_MBX0 to SOC_IPC_MBX3).
  *
  * \param value
  * The 32-bit value to write.
  */
  void ipc_write_comailbox(ipc_instance_en id, ipc_mailbox_en mbox, uint32_t value);

  /*******************************************************************************
  *                      Function Name: ipc_read_comailbox
  ********************************************************************************/
  /**
   * Read a 32-bit value from a specified mailbox.
   *
   * \param id
   * IPC instance identifier.
   *
   * \param mbox
   * Mailbox number (SOC_IPC_MBX0 to SOC_IPC_MBX3).
   *
   * \param out_value
   * Pointer to store the read value.
   *
   * \return
   * The current 32-bit value in the mailbox.
   */
  ipc_status_en ipc_read_comailbox(ipc_instance_en id, ipc_mailbox_en mbox, uint32_t *out_value);


 /*******************************************************************************
 *                      Function Name: ipc_write_mailbox
 ********************************************************************************/
 /**
  * Write a 32-bit value to a specified mailbox.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param mbox
  * Mailbox number (SOC_IPC_MBX0 to SOC_IPC_MBX3).
  *
  * \param value
  * The 32-bit value to write.
  */
 void ipc_write_mailbox(ipc_instance_en id, ipc_mailbox_en mbox, uint32_t value);

 /*******************************************************************************
 *                      Function Name: ipc_read_mailbox
 ********************************************************************************/
 /**
  * Read a 32-bit value from a specified mailbox.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param mbox
  * Mailbox number (SOC_IPC_MBX0 to SOC_IPC_MBX3).
  *
  * \param out_value
  * Pointer to store the read value.
  *
  * \return
  * Status code indicating success or failure.
  */
 ipc_status_en ipc_read_mailbox(ipc_instance_en id, ipc_mailbox_en mbox, uint32_t *out_value);

 /*******************************************************************************
 *                   Function Name: ipc_acquire_lock
 ********************************************************************************/
 /**
  * Attempt to acquire a hardware lock.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param lock_id
  * Lock bit index (0–31).
  *
  * \return
  * IPC_OK if the lock was successfully acquired, IPC_ERROR_BUSY if already held.
  */
 ipc_status_en ipc_acquire_lock(ipc_instance_en id, uint32_t lock_id);

 /*******************************************************************************
 *                  Function Name: ipc_release_lock
 ********************************************************************************/
 /**
  * Release a previously acquired lock.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param lock_id
  * Lock bit index to release.
  */
 void ipc_release_lock(ipc_instance_en id, uint8_t lock_id);

 /*******************************************************************************
 *                   Function Name: ipc_check_lock
 ********************************************************************************/
 /**
  * Check if a given lock is currently held.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param lock_id
  * Lock bit index.
  *
  * \return
  * true if the lock is currently held; false otherwise.
  */
 bool ipc_check_lock(ipc_instance_en id, uint8_t lock_id);

 /*******************************************************************************
 *            Function Name: ipc_enable_mailbox_interrupt
 ********************************************************************************/
 /**
  * Enable mailbox interrupt for write or change events.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param mbox
  * Mailbox number (SOC_IPC_MBX0 to SOC_IPC_MBX3).
  *
  * \param type
  * Interrupt type (IPC_INTR_WRITE or IPC_INTR_CHANGE).
  */
 void ipc_enable_mailbox_interrupt(ipc_instance_en id, ipc_mailbox_en mbox, ipc_intr_type_t type);

 /*******************************************************************************
 *           Function Name: ipc_disable_mailbox_interrupt
 ********************************************************************************/
 /**
  * Disable mailbox interrupt for write or change events.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param mbox
  * Mailbox number (SOC_IPC_MBX0 to SOC_IPC_MBX3).
  *
  * \param type
  * Interrupt type (IPC_INTR_WRITE or IPC_INTR_CHANGE).
  */
 void ipc_disable_mailbox_interrupt(ipc_instance_en id, ipc_mailbox_en mbox, ipc_intr_type_t type);

 /*******************************************************************************
 *            Function Name: ipc_enable_lock_interrupt
 ********************************************************************************/
 /**
  * Enable interrupt for a specific lock bit.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param lock_id
  * Lock bit index (0–31).
  */
 void ipc_enable_lock_interrupt(ipc_instance_en id, uint8_t lock_id);

 /*******************************************************************************
 *            Function Name: ipc_disable_lock_interrupt
 ********************************************************************************/
 /**
  * Disable interrupt for a specific lock bit.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param lock_id
  * Lock bit index (0–31).
  */
 void ipc_disable_lock_interrupt(ipc_instance_en id, uint8_t lock_id);

 /*******************************************************************************
 *            Function Name: ipc_get_interrupt_status
 ********************************************************************************/
 /**
  * Get the raw interrupt status register value.
  *
  * \param id
  * IPC instance identifier.
  *
  * \return
  * Bitfield representing interrupt status.
  */
 uint32_t ipc_get_interrupt_status(ipc_instance_en id);

 /*******************************************************************************
 *           Function Name: ipc_acknowledge_interrupt
 ********************************************************************************/
 /**
  * Acknowledge and clear specified interrupt sources.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param intr_mask
  * Bitmask of interrupts to acknowledge (write-1-to-clear).
  */
 void ipc_acknowledge_interrupt(ipc_instance_en id, uint32_t intr_mask);

 /*******************************************************************************
 *           Function Name: ipc_mailbox_irq_en
 ********************************************************************************/
 /**
  * Enable or disable mailbox interrupt mask.
  *
  * \param id
  * IPC instance identifier.
  * 
  * \param mailbox_id
  * Mailbox identifier (0-3 for SOC_IPC_MBX0 to SOC_IPC_MBX3).
  *
  * \param enable
  * 1 to enable mailbox interrupts, 0 to disable mailbox interrupts.
  *
  * \return
  * IPC_OK on success, IPC_ERROR_PARAMETER on error.
  */
 ipc_status_en ipc_mailbox_irq_en(ipc_instance_en id, int mailbox_id, bool enable);

 /*******************************************************************************
 *           Function Name: ipc_lock_irq_mask_set
 ********************************************************************************/
 /**
  * \brief Set or clear the lock interrupt mask.
  *
  * Controls the lock interrupt mask bit
  *
  * - mask = 1 → lock interrupts are unmasked (enabled)
  * - mask = 0 → lock interrupts are masked (disabled)
  *
  * \param id
  * IPC instance identifier.
  *
  * \param mask
  * 0 to unmask lock interrupts, 1 to mask lock interrupts.
  *
  * \return
  * IPC_OK on success, IPC_ERROR_PARAMETER on error.
  */
ipc_status_en ipc_lock_irq_mask_set(ipc_instance_en id, bool mask);

 /*******************************************************************************
 *                Function Name: ipc_register_mailbox_callback
 ********************************************************************************/
 /**
  * \brief Register a callback function for a specific IPC mailbox.
  *
  * This function allows the application to register a callback function that will
  * be invoked when the specified mailbox receives an interrupt. The callback will
  * be called from interrupt context.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param mailbox
  * Mailbox identifier (SOC_IPC_MBX0, SOC_IPC_MBX1, SOC_IPC_MBX2, or SOC_IPC_MBX3).
  *
  * \param cb
  * Pointer to the callback function. Pass NULL to unregister the callback.
  *
  * \param user_data
  * User-defined data pointer that will be passed to the callback function.
  * This can be used to pass context or configuration data.
  *
  * \return
  * IPC_OK on success, IPC_ERROR_PARAMETER if invalid parameters provided.
  *
  * \note
  * - The callback function will be called from interrupt context.
  * - The callback should be kept as short as possible to avoid blocking interrupts.
  * - The user_data pointer is not validated and can be NULL if not needed.
  */

 ipc_status_en ipc_register_mailbox_callback(ipc_instance_en id, ipc_mailbox_en mailbox,
                                            ipc_mailbox_cb_t cb, void *user_data);

 /*******************************************************************************
 *                Function Name: ipc_register_lock_callback
 ********************************************************************************/
 /**
  * \brief Register a callback function for IPC lock interrupts.
  *
  * The registered callback will be invoked from interrupt context whenever the
  * IPC lock interrupt (bit IPC_LOCK in IPC_INT_STATUS) is asserted and routed to
  * this core. Pass NULL to unregister.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param cb
  * Pointer to the callback function. Pass NULL to unregister the callback.
  *
  * \param user_data
  * User-defined data pointer that will be passed to the callback function.
  *
  * \return
  * IPC_OK on success, IPC_ERROR_PARAMETER if invalid parameters provided.
  */
  ipc_status_en ipc_register_lock_callback(ipc_instance_en id, ipc_lock_cb_t cb, void *user_data);

 /*******************************************************************************
 *                Function Name: ipc_isr
 ********************************************************************************/
 /**
  * \brief Common IPC interrupt service routine.
  *
  * This function handles IPC interrupts for both mailbox and lock events.
  * It reads the interrupt status, invokes registered callbacks, and acknowledges
  * the interrupts.
  *
  * \param id
  * IPC instance identifier.
  *
  * \param mailbox_id
  * Mailbox ID (SOC_IPC_MBX0-SOC_IPC_MBX3) or special value for lock interrupt.
  *
  * \note
  * - This function is called from interrupt context.
  * - It handles both mailbox interrupts (IPC_MBX0-IPC_MBX3) and lock interrupts.
  * - For lock interrupts, use a special value (0xFF) as interrupt_type.
  */
 void ipc_isr(ipc_instance_en id, int32_t mailbox_id, int32_t lock_id);

 /**  \} group_ipc_functions */
 /** \} group_ipc_driver */
 #ifdef __cplusplus
 }
 #endif

 #endif     /* _IPC_H_ */
