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
 * \file    fc.h
 * \version 1.00
 * \brief   FC driver interface based on Synaptics Flight Control peripheral.
 * \details
 * This header defines the public API, enumerations, data types, and
 * configuration structures for the Synaptics Flight Control driver.
 *
 * The driver supports:
 * - Hardware fault input configuration
 * - Fault logging and software log injection
 * - Interrupt output configuration
 * - Fault-to-interrupt association programming
 * - Fault-to-trigger association programming
 * - Fault-to-reset association programming
 * - Interrupt timeout clear control
 * - Trigger and reset pulse width configuration
 * - Callback-based interrupt handling
 *
 * The implementation abstracts the Flight Control peripheral register model
 * into a compact, portable API for configuring fault routing, observing fault
 * status, and retrieving logged fault IDs.
 *
 */



#ifndef FC_H
#define FC_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "fc_registers.h"
#include "syna_device.h"

/***************************************************************************//**
* \defgroup group_fc_driver FC
* \ingroup api_ref
* \addtogroup group_fc_driver
* \{
*
* \details
*
* The FC driver provides a complete software interface for operating the
* Synaptics Flight Control peripheral.
*
* The driver configures hardware fault input handling, maps fault sources to
* interrupt, trigger, and reset outputs, and exposes the hardware fault log
* array for diagnostic or recovery software.
*
* Features:
* - Fault input type and log mask configuration
* - Interrupt timeout, mask, edge/level, status, and clear control
* - Fault association programming for interrupt, trigger, and reset outputs
* - Trigger and reset pulse width configuration
* - Fault log erase, read, count, and software log injection
* - ISR-driven callback dispatch
*
* The driver is structured around:
*
* - **Fault input APIs** for signal type and log mask configuration
* - **Output configuration APIs** for interrupt behavior and pulse timing
* - **Association APIs** for routing faults to interrupt, trigger, and reset
*   outputs
* - **Log APIs** for erasing, counting, reading, and injecting fault log entries
* - Callback-based interrupt handling for asynchronous fault notification
*
* \note
* Each fault association is represented by two 32-bit entries. Bit 0 of entry 0
* maps to fault ID 0, and bit 0 of entry 1 maps to fault ID 32.
*
* \note
* FC APIs are divided into three categories:
*
* - **Configuration APIs**:
*   Provides structured interfaces for fault input setup, interrupt output
*   setup, pulse/timeout timing, and fault association table programming.
*
* - **Log APIs**:
*   Provides access to the hardware fault log array, including erase, count,
*   indexed read, multi-entry read, and software log injection helpers.
*
* - **Interrupt APIs**:
*   Provides interrupt status access, status clear, callback registration, and
*   ISR dispatch for application-level fault handling.
*
********************************************************************************
* \section group_fc_configuration Configuration Considerations
********************************************************************************
* To initialize and operate the FC driver:
*
* -# Call ::fc_init to initialize the FC instance and internal driver state.
* -# Configure fault inputs using ::fc_config_fault.
* -# Configure interrupt outputs using ::fc_config_interrupt.
* -# Program fault associations using ::fc_set_fault_association for interrupt,
*    trigger, and reset outputs as required by the application.
* -# Configure timeout and pulse-width values using ::fc_config_timing, or the
*    individual helpers ::fc_set_interrupt_timeout,
*    ::fc_set_trigger_pulse_width, and ::fc_set_reset_pulse_width.
* -# Optionally register an interrupt callback using ::fc_register_callback.
* -# Use the log APIs to erase, read, count, or inject software log entries.
* -# Service interrupt notifications through ::fc_isr when callback dispatch is
*    required.
*
* All runtime APIs require the selected FC instance to be initialized. Calling
* them before ::fc_init returns \ref FC_ERROR_NOT_INITIALIZED. Calling
* ::fc_deinit before initialization is allowed and returns \ref FC_OK.
*
* \warning
* The FC block can drive interrupt, trigger, and reset outputs directly from
* hardware fault sources. Software should finish association and masking
* configuration before unmasking outputs that are connected to system control
* paths.
*
* \warning
* FC callbacks execute in the same context that calls ::fc_isr, normally ISR
* context. Callback implementations must be short, nonblocking, and must not
* reconfigure or deinitialize the FC instance.
*
********************************************************************************
* \subsubsection fc_init
* Initializes the FC peripheral and prepares the driver context.
*
* \subsubsection fc_config_fault
* Configures one hardware fault input source.
*
* \subsubsection fc_config_interrupt
* Configures one interrupt output and its timeout/mask/type behavior.
*
* \subsubsection fc_set_fault_association
* Programs a fault association table for interrupt, trigger, or reset output.
*
* \subsubsection fc_config_timing
* Configures one timing control field for interrupt timeout, trigger width, or
* reset width.
*
* \subsubsection fc_read_logs
* Reads multiple fault log entries from the hardware log array.
*
* \subsubsection fc_register_callback
* Registers an application callback for ISR-driven notifications.
*
* \subsubsection fc_deinit
* Deinitializes the FC instance and releases the peripheral clock.
*
********************************************************************************
*
* \defgroup group_fc_enums Enumerated Types
* \brief Enumerated types for FC driver
*
* \defgroup group_fc_data_structures Data Structures
* \brief Data structures for FC driver
*
* \defgroup group_fc_functions Functions
* \brief Public API functions for FC driver
*
* \}
*******************************************************************************/

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * \addtogroup group_fc_enums
 * \{
 */

/**
 * \brief FC driver return status codes.
 *
 * This enumeration defines the return codes used by the FC driver to report
 * operation results, parameter validation failures, and lifecycle state.
 */
typedef enum {
    FC_OK              = 0,                             /**< Operation completed successfully */
    FC_ERROR           = 1,                             /**< Generic or unspecified driver error */
    FC_ERROR_PARAMETER = 2,                             /**< Invalid parameter provided */
    FC_ERROR_BUSY      = 3,                             /**< Driver or hardware is busy */
    FC_ERROR_TIMEOUT   = 4,                             /**< Operation timed out */
    FC_ERROR_NOT_INITIALIZED = 5                        /**< Instance is not initialized */
} fc_status_en;

/**
 * \brief FC fault input signal type.
 *
 * This enumeration selects whether a fault input is interpreted as a level
 * signal or a pulse signal by the hardware.
 */
typedef enum {
    FC_FAULT_LEVEL = 0,                                 /**< Fault input is level based */
    FC_FAULT_PULSE = 1                                  /**< Fault input is pulse based */
} fc_fault_type_en;

/**
 * \brief FC interrupt output type.
 *
 * This enumeration selects whether an interrupt output is generated as a
 * level-sensitive or edge-sensitive signal.
 */
typedef enum {
    FC_INTR_LEVEL = 0,                                  /**< Interrupt output is level based */
    FC_INTR_EDGE  = 1                                   /**< Interrupt output is edge based */
} fc_intr_type_en;

/**
 * \brief FC output association type.
 *
 * This enumeration selects which hardware association table is accessed when
 * programming fault-to-output routing.
 */
typedef enum {
    FC_ASSOC_INTERRUPT = 0,                             /**< Interrupt association table */
    FC_ASSOC_TRIGGER   = 1,                             /**< Trigger association table */
    FC_ASSOC_RESET     = 2                              /**< Reset association table */
} fc_assoc_type_en;

/**
 * \brief FC timing control type.
 *
 * This enumeration selects the timing control field configured through
 * \ref fc_config_timing.
 */
typedef enum {
    FC_TIMING_INTERRUPT_TIMEOUT = 0,                    /**< Interrupt timeout clear counter */
    FC_TIMING_TRIGGER_WIDTH     = 1,                    /**< Trigger pulse width */
    FC_TIMING_RESET_WIDTH       = 2                     /**< Reset pulse width */
} fc_timing_type_en;

/** \} group_fc_enums */

/*******************************************************************************
*                               Data Structures
*******************************************************************************/
/**
 * \addtogroup group_fc_data_structures
 * \{
 */

/**
 * \brief FC fault input configuration.
 *
 * Defines one fault input source, including the fault ID, input signal type,
 * and whether the hardware fault log is masked for that source.
 */
typedef struct {
    uint8_t            fault_id;                        /**< Fault ID in range [0, (FC_CONFIG_FAULT_GRP_NUM * 32) - 1] */
    fc_fault_type_en   type;                            /**< Fault input signal type */
    bool               mask;                            /**< true disables logging for this fault */
} fc_fault_config_t;

/**
 * \brief FC interrupt output configuration.
 *
 * Defines one interrupt output, including timeout clear behavior, output mask,
 * and level/edge signaling mode.
 */
typedef struct {
    uint8_t           intr_id;                          /**< Interrupt ID in range [0, FC_CONFIG_INTERRUPT_NUM - 1] */
    bool              timeout_clear_enable;             /**< Enable timeout clear for this interrupt */
    bool              mask;                             /**< true disables this interrupt output */
    fc_intr_type_en   type;                             /**< Interrupt output signal type */
} fc_intr_config_t;

/**
 * \brief FC timing configuration.
 *
 * Selects one 12-bit timing control field and the value to program into it.
 */
typedef struct {
    fc_timing_type_en type;                             /**< Timing control selector */
    uint16_t          value;                            /**< Timing value, 12-bit */
} fc_timing_config_t;

/**
 * \brief FC fault association bitmap.
 *
 * Each entry bit maps one hardware fault source to a selected interrupt,
 * trigger, or reset output association table.
 */
typedef struct {
    uint32_t entry[FC_CONFIG_ASSO_ENTRY_NUM];           /**< Fault association bitmaps */
} fc_fault_assoc_t;

/**
 * \brief FC fault log entry.
 *
 * Represents one decoded hardware fault log entry returned by the log APIs.
 */
typedef struct {
    uint16_t id;                                        /**< Logged HW fault or SW log ID */
} fc_log_entry_t;

/**
 * \brief FC interrupt callback.
 *
 * This callback is invoked by \ref fc_isr after interrupt status and log count
 * have been sampled.
 *
 * \warning
 * The callback runs in the \ref fc_isr caller context, normally ISR context.
 * Keep the handler short and nonblocking. Do not call APIs that reconfigure,
 * deinitialize, or otherwise change the FC instance from this callback.
 *
 * \param id
 * FC instance ID.
 *
 * \param status
 * Interrupt status bits observed by the ISR.
 *
 * \param log_count
 * Current retained fault log count.
 *
 * \param user_data
 * User data passed at callback registration.
 */
typedef void (*fc_event_cb_t)(fc_instance_en id, uint32_t status,
                              uint16_t log_count, void *user_data);

/** \} group_fc_data_structures */

/*******************************************************************************
*                            Function Prototypes
*******************************************************************************/
/**
 * \addtogroup group_fc_functions
 * \{
 */

/*******************************************************************************
 *                          Function Name: fc_init
 ******************************************************************************//**
 *
 * Initialize the FC peripheral for the given instance. This function must be
 * called before any other FC operation. It performs SoC-specific initialization,
 * enables the peripheral clock, and resets the callback context. If the
 * instance is already initialized, this function returns \ref FC_ERROR_BUSY.
 *
 * \param id
 * FC instance ID.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Initialization successful.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid FC instance identifier.
 *
 * \retval FC_ERROR_BUSY
 * Instance already initialized.
 *
 * \retval FC_ERROR
 * SoC-level initialization failed.
 *
 *******************************************************************************/
INIT_CODE fc_status_en fc_init(fc_instance_en id);

/*******************************************************************************
 *                          Function Name: fc_deinit
 ****************************************************************************//**
 *
 * Deinitialize the FC peripheral for the given instance. This function clears
 * the callback context, performs SoC-specific deinitialization, and disables
 * the peripheral clock. Calling this function for an instance that is already
 * deinitialized returns \ref FC_OK.
 *
 * \param id
 * FC instance ID.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Deinitialization successful (also returned if instance was already deinitialized).
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid FC instance identifier.
 *
 *******************************************************************************/
INIT_CODE fc_status_en fc_deinit(fc_instance_en id);

/*******************************************************************************
*                         HAL Layer: Fault Configuration
*******************************************************************************/

/*******************************************************************************
 *                       Function Name: fc_config_fault
 ****************************************************************************//**
 *
 * Configure one hardware fault input source. The configuration selects whether
 * the source is pulse-based or level-based, and whether the source is masked
 * from hardware fault logging.
 *
 * \param id
 * FC instance ID.
 *
 * \param cfg
 * Pointer to fault input configuration.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Fault configuration applied successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance, NULL \p cfg pointer, invalid fault ID, or invalid fault type.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_config_fault(fc_instance_en id, const fc_fault_config_t *cfg);

/*******************************************************************************
*                        HAL Layer: Interrupt Control
*******************************************************************************/

/*******************************************************************************
 *                    Function Name: fc_config_interrupt
 ****************************************************************************//**
 *
 * Configure one interrupt output. The configuration controls timeout-based
 * clear behavior, interrupt masking, and level/edge output signaling.
 *
 * \param id
 * FC instance ID.
 *
 * \param cfg
 * Pointer to interrupt output configuration.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Interrupt configuration applied successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance, NULL \p cfg pointer, invalid interrupt ID, or invalid interrupt type.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_config_interrupt(fc_instance_en id, const fc_intr_config_t *cfg);

/*******************************************************************************
 *                     Function Name: fc_clear_interrupt
 ****************************************************************************//**
 *
 * Clear interrupt status bits selected by \p mask.
 *
 * \param id
 * FC instance ID.
 *
 * \param mask
 * Interrupt status bits to clear.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Interrupt bits cleared successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance or invalid bits in \p mask.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_clear_interrupt(fc_instance_en id, uint32_t mask);

/*******************************************************************************
 *                  Function Name: fc_get_interrupt_status
 ****************************************************************************//**
 *
 * Read the current interrupt status register.
 *
 * \param id
 * FC instance ID.
 *
 * \param status
 * Pointer to receive interrupt status bits.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Interrupt status read successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance or NULL \p status pointer.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_get_interrupt_status(fc_instance_en id, uint32_t *status);

/*******************************************************************************
*                          HAL Layer: Timing Control
*******************************************************************************/

/*******************************************************************************
 *                Function Name: fc_set_interrupt_timeout
 ****************************************************************************//**
 *
 * Configure the interrupt timeout clear counter value.
 *
 * \param id
 * FC instance ID.
 *
 * \param timeout
 * Interrupt timeout value, 12-bit.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Interrupt timeout configured successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance or timeout value out of 12-bit range.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_set_interrupt_timeout(fc_instance_en id, uint16_t timeout);

/*******************************************************************************
 *                Function Name: fc_set_trigger_pulse_width
 ****************************************************************************//**
 *
 * Configure the trigger output pulse width.
 *
 * \param id
 * FC instance ID.
 *
 * \param width
 * Trigger pulse width, 12-bit.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Trigger pulse width configured successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance or width value out of 12-bit range.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_set_trigger_pulse_width(fc_instance_en id, uint16_t width);

/*******************************************************************************
 *                  Function Name: fc_set_reset_pulse_width
 ****************************************************************************//**
 *
 * Configure the reset output pulse width.
 *
 * \param id
 * FC instance ID.
 *
 * \param width
 * Reset pulse width, 12-bit.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Reset pulse width configured successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance or width value out of 12-bit range.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_set_reset_pulse_width(fc_instance_en id, uint16_t width);

/*******************************************************************************
 *                     Function Name: fc_config_timing
 ****************************************************************************//**
 *
 * Configure one FC timing control field. The selected field is programmed from
 * \ref fc_timing_config_t.type and the 12-bit value in
 * \ref fc_timing_config_t.value.
 *
 * \param id
 * FC instance ID.
 *
 * \param cfg
 * Pointer to timing control configuration.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Timing control configured successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance, NULL \p cfg pointer, invalid timing type, or value out of 12-bit range.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_config_timing(fc_instance_en id, const fc_timing_config_t *cfg);

/*******************************************************************************
*                        HAL Layer: Fault Associations
*******************************************************************************/

/*******************************************************************************
 *                 Function Name: fc_set_fault_association
 ****************************************************************************//**
 *
 * Program one fault association table. The selected table maps fault IDs to an
 * interrupt, trigger, or reset output.
 *
 * \param id
 * FC instance ID.
 *
 * \param type
 * Association table type.
 *
 * \param assoc_id
 * Association table index.
 *
 * \param assoc
 * Pointer to fault association bitmap.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Fault association table programmed successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance, table type/index combination, or NULL \p assoc pointer.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_set_fault_association(fc_instance_en id, fc_assoc_type_en type,
                                      uint8_t assoc_id, const fc_fault_assoc_t *assoc);

/*******************************************************************************
 *                 Function Name: fc_get_fault_association
 ****************************************************************************//**
 *
 * Read one fault association table. The selected table is copied into the
 * caller-provided bitmap structure.
 *
 * \param id
 * FC instance ID.
 *
 * \param type
 * Association table type.
 *
 * \param assoc_id
 * Association table index.
 *
 * \param assoc
 * Pointer to receive fault association bitmap.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Fault association table read successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance, table type/index combination, or NULL \p assoc pointer.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_get_fault_association(fc_instance_en id, fc_assoc_type_en type,
                                      uint8_t assoc_id, fc_fault_assoc_t *assoc);

/*******************************************************************************
*                          HAL Layer: Fault Log APIs
*******************************************************************************/

/*******************************************************************************
 *                         Function Name: fc_erase_log
 ****************************************************************************//**
 *
 * Erase the hardware fault log array and reset the hardware write pointer.
 *
 * \param id
 * FC instance ID.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Fault logs erased successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid FC instance identifier.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_erase_log(fc_instance_en id);

/*******************************************************************************
 *                       Function Name: fc_write_sw_log
 ****************************************************************************//**
 *
 * Inject one software log value into the FC software log register.
 * Hardware accepts software log IDs in the range
 * (FAULT_NUM + 1) through (2^FLID_WIDTH - 1).
 *
 * \param id
 * FC instance ID.
 *
 * \param value
 * Software log value.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Software log value written successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance or \p value outside the accepted software log ID range.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_write_sw_log(fc_instance_en id, uint32_t value);

/*******************************************************************************
 *                       Function Name: fc_get_log_count
 ****************************************************************************//**
 *
 * Read the number of retained fault log entries currently available.
 *
 * \param id
 * FC instance ID.
 *
 * \param count
 * Pointer to receive current retained log count.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Log count read successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance or NULL \p count pointer.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_get_log_count(fc_instance_en id, uint16_t *count);

/*******************************************************************************
 *                         Function Name: fc_read_log
 ****************************************************************************//**
 *
 * Read one fault log entry from the hardware fault log array.
 *
 * \param id
 * FC instance ID.
 *
 * \param index
 * Fault log index.
 *
 * \param entry
 * Pointer to receive decoded log entry.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Log entry read successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance, NULL \p entry pointer, or out-of-range \p index.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_read_log(fc_instance_en id, uint16_t index, fc_log_entry_t *entry);

/*******************************************************************************
 *                        Function Name: fc_read_logs
 ****************************************************************************//**
 *
 * Read multiple fault log entries from the hardware fault log array in
 * chronological order from the oldest retained entry. The number of entries
 * copied is limited by the current retained log count, the hardware log depth,
 * and \p max_entries. If \p max_entries is zero, \p entries may be NULL and
 * \p read_count is set to zero.
 *
 * \param id
 * FC instance ID.
 *
 * \param entries
 * Output entry array.
 *
 * \param max_entries
 * Maximum entries to read.
 *
 * \param read_count
 * Pointer to receive number of entries read.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Log entries read successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid instance, NULL \p read_count pointer, or NULL \p entries when \p max_entries is nonzero.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_read_logs(fc_instance_en id, fc_log_entry_t *entries,
                          uint16_t max_entries, uint16_t *read_count);

/*******************************************************************************
*                         HAL Layer: Callback and ISR
*******************************************************************************/

/*******************************************************************************
 *                    Function Name: fc_register_callback
 ****************************************************************************//**
 *
 * Register an application callback for FC interrupt service routine dispatch.
 * Passing NULL for \p cb disables callback notification while preserving normal
 * ISR status clear behavior.
 *
 * \param id
 * FC instance ID.
 *
 * \param cb
 * Callback function pointer.
 *
 * \param user_data
 * User context passed to the callback.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * Callback registration updated successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid FC instance identifier.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
fc_status_en fc_register_callback(fc_instance_en id, fc_event_cb_t cb,
                                  void *user_data);

/*******************************************************************************
 *                          Function Name: fc_isr
 ****************************************************************************//**
 *
 * FC interrupt service routine. This function samples interrupt status and log
 * count, dispatches the registered callback when available, and clears
 * unmasked pending interrupt status bits.
 *
 * \param id
 * FC instance ID.
 *
 * \return \ref fc_status_en
 * Status code indicating success or failure.
 *
 * \retval FC_OK
 * ISR handled successfully.
 *
 * \retval FC_ERROR_PARAMETER
 * Invalid FC instance identifier.
 *
 * \retval FC_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
 *******************************************************************************/
ISR_CODE fc_status_en fc_isr(fc_instance_en id);

/** \} group_fc_functions */

#ifdef __cplusplus
}
#endif

#endif /* FC_H */
