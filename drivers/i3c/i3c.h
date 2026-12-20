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
 * \file    i3c.h
 * \version 1.00
 * \brief   I3C driver interface based on Synaptics DWC MIPI I3C controller.
 * \details
 * This header defines the public API, enumerations, data types, and
 * configuration structures for the Synaptics I3C driver.
 *
 * The driver supports:
 * - Controller (Primary Controller) mode
 * - Target (Secondary Controller) mode
 * - Dynamic Address Assignment (DAA)
 * - Common Command Code (CCC) handling
 * - Blocking and non-blocking transfers
 * - In-Band Interrupt (IBI) support
 * - Hot-Join handling
 * - Master Request (MR) support
 * - Device Address Table (DAT) management
 * - Device Characteristics Table (DCT) access
 *
 * The implementation is built around the Synopsys DesignWare
 * MIPI I3C controller IP and abstracts hardware details
 * into a clean, portable API.
 *
 */



#ifndef I3C_H
#define I3C_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "i3c_registers.h"
#include "syna_device.h"

/** Maximum supported payload size for one logical transfer (in bytes). */
#define I3C_MAX_TRANSFER_SIZE_BYTES (UINT32_MAX)

/***************************************************************************//**
* \defgroup group_i3c_driver I3C
* \ingroup api_ref
* \addtogroup group_i3c_driver
* \{
*
* \details
*
* The I3C driver provides a complete software interface for operating the
* Synaptics I3C peripheral in both Controller and Target modes.
*
* The driver supports standard I3C and mixed I3C/I2C bus environments,
* enabling dynamic device management, high-speed data transfers,
* interrupt-driven communication, and advanced bus arbitration features.
*
* Features:
* - SDR and HDR transfer modes
* - Dynamic Address Assignment (ENTDAA / SETDASA)
* - Direct and Broadcast CCC command support
* - Mixed I3C + I2C device coexistence
* - In-Band Interrupt (IBI) handling
* - Hot-Join detection and processing
* - Master Request arbitration support
* - FIFO-based data buffering with programmable thresholds
* - Blocking and non-blocking transfer models
* - ISR-driven asynchronous operation
*
* The driver is structured around:
*
* - **Controller APIs** for device discovery, configuration, and transfers
* - **Target APIs** for target-mode operation and event generation
* - Unified configuration structures for controller and target modes
* - Callback-based interrupt handling for asynchronous events
*
* \note
* I3C APIs are divided into two categories:
*
* - **High-level APIs**:
*   Provides structured configuration and transaction-oriented interfaces
*   for operating the I3C peripheral in Controller or Target mode using
*   well-defined configuration structures and transfer descriptors.
*   These APIs abstract queue management, command formatting,
*   and protocol sequencing, and are intended for most
*   application-level use cases.
*
* - **Low-level APIs**:
*   Provides direct control over hardware state and protocol behavior,
*   including fine-grained interrupt management, FIFO handling,
*   response queue inspection, and manual Hot-Join or IBI processing.
*
*   This model is intended for system-level software,
*   performance-sensitive applications, protocol validation,
*   or custom arbitration and timing control scenarios.
*
* \warning
* Once enabled, core configuration such as operating mode, timing parameters,
* and dynamic addressing must not be modified until the peripheral is
* disabled using ::i3c_disable.
*
********************************************************************************
* \section group_i3c_configuration Configuration Considerations
********************************************************************************
* To initialize and operate the I3C driver:
*
* -# Call ::i3c_init to initialize the peripheral instance and reset the
*    internal driver context.
*
* -# Populate either ::i3c_controller_config_t or
*    ::i3c_target_config_t depending on the intended operating mode.
*
* -# Apply configuration using ::i3c_controller_set_config or
*    ::i3c_target_set_config. This programs timing, thresholds,
*    addressing behavior, and bus characteristics.
*
* -# Optionally register an application callback using
*    ::i3c_register_callback to enable interrupt-driven event handling.
*
* -# Enable the peripheral using ::i3c_enable to allow bus participation.
*
*
* Controller Mode Operation:
*
* -# Configure controller behavior policy and notifications using
*    ::i3c_controller_set_policy_config and
*    ::i3c_controller_set_interrupt_config.
*
* -# Perform Dynamic Address Assignment using
*    ::i3c_controller_perform_daa.
*
* -# Optionally configure HDR behavior using
*    ::i3c_controller_config_hdr_mode before HDR transfers.
*
* -# Use ::i3c_controller_send_ccc for broadcast/direct CCC operations
*    (and response helpers for queued CCC responses).
*
* -# Build an ::i3c_transfer_t descriptor with target address,
*    address mode, buffer, length, speed, direction, and flags.
*
* -# Execute data transfers using blocking or non-blocking APIs:
*    (::i3c_controller_write_blocking,
*     ::i3c_controller_read_blocking,
*     ::i3c_controller_write_non_blocking,
*     ::i3c_controller_read_non_blocking).
*
* -# Optionally enable advanced features such as
*    ::i3c_controller_enable_ibi or
*    ::i3c_controller_process_hot_join_and_enumerate.
*
********************************************************************************
* \subsection group_i3c_daa_usage Using Dynamic Address Assignment (DAA)
********************************************************************************
* DAA is typically used once after bus bring-up, and again when new target
* devices are introduced (for example after Hot-Join).
*
* Recommended controller-side flow:
* -# Fill an array of ::i3c_device_config_t with known target capabilities.
* -# Call ::i3c_controller_perform_daa.
* -# Read discovered devices from the internal list using
*    ::i3c_controller_get_device_count and ::i3c_controller_get_device,
*    or from the optional output buffer passed to
*    ::i3c_controller_perform_daa.
* -# Use the assigned dynamic address or DAT index in ::i3c_transfer_t for
*    subsequent private transfers.
*
* \note
* Legacy I²C targets do not participate in ENTDAA. Configure them with static
* addressing and use matching transfer speed constraints.
*
********************************************************************************
* \subsection group_i3c_speed_modes Using Speed Modes (SDR/HDR)
********************************************************************************
* Speed is selected per transfer through ::i3c_transfer_t.speed.
*
* Practical guidance:
* - Use ::I3C_SPEED_SDR0_FM or ::I3C_SPEED_SDR1_FMP when the bus includes
*   legacy I²C targets.
* - Use ::I3C_SPEED_SDR2 / ::I3C_SPEED_SDR3 / ::I3C_SPEED_SDR4 for pure I3C
*   high-throughput traffic when targets support it.
* - Use ::I3C_SPEED_HDR_TS or ::I3C_SPEED_HDR_DDR only after configuring HDR
*   behavior via ::i3c_controller_config_hdr_mode and verifying target support.
*
* Controller timing can be selected using
* ::i3c_controller_config_t.sdr_timing_preset. Choose
* ::I3C_SDR_TIMING_PRESET_MANUAL when explicit nanosecond timing values are
* required in ::i3c_scl_timing_t.
*
********************************************************************************
* \subsection group_i3c_ccc_usage Using Common Command Codes (CCC)
********************************************************************************
* CCC transactions are initiated with ::i3c_controller_send_ccc.
*
* Recommended flow:
* -# Select ::I3C_CCC_BROADCAST for bus-wide commands, or ::I3C_CCC_DIRECT
*    with a valid DAT index for per-target commands.
* -# Provide request payload in req_buffer/req_length when required by CCC.
* -# Provide resp_buffer/resp_max_length for read/response CCCs.
* -# Read queued response metadata using
*    ::i3c_controller_ccc_response_get_count and
*    ::i3c_controller_ccc_response_read.
*
* \note
* When using direct CCC, DAT index must refer to a currently enumerated target
* in the controller internal device list.
*
********************************************************************************
* \subsection group_i3c_hot_join_usage Using Hot-Join
********************************************************************************
* Hot-Join allows a new target to request participation after initial bus setup.
*
* Recommended controller-side flow:
* -# Enable policy using ::i3c_controller_set_policy_config and/or
*    ::i3c_controller_config_hot_join.
* -# Enable notification via ::i3c_controller_set_interrupt_config with
*    ::I3C_EVENT_MASK_IBI_HJ_REQ_RECEIVED.
* -# On event notification, call ::i3c_controller_process_hot_join_req, or use
*    ::i3c_controller_process_hot_join_and_enumerate for one-step handling.
* -# Re-run targeted enumeration/DAA as needed and refresh active device
*    descriptors used by transfers.
*
*
* Target Mode Operation:
*
* -# After configuration and enable, wait for Dynamic Address Assignment
*    from the controller.
*
* -# Expect controller-driven CCCs and address changes as part of
*    enumeration and capability negotiation.
*
* -# Prepare transfer buffers using
*    ::i3c_target_prep_controller_read or
*    ::i3c_target_prep_controller_write.
*
* -# Optionally generate events such as
*    ::i3c_target_raise_ibi_sir or
*    ::i3c_target_raise_master_request.
*
* -# Ensure non-blocking target buffers remain valid until transfer
*    completion/abort is reported through status or callback.
*
* -# Disable the peripheral using ::i3c_disable before modifying
*    core configuration parameters or switching operating mode.
*
********************************************************************************
* \subsubsection i3c_init
* Initializes the I3C peripheral and prepares the hardware for configuration.
*
* \snippet snippets/i3c_snippet.c I3C_INIT
*
* \subsubsection i3c_controller_set_config
* Configures controller timing, thresholds, and bus behavior.
*
* \snippet snippets/i3c_snippet.c I3C_CONTROLLER_CONFIG
*
* \subsubsection i3c_target_set_config
* Configures target mode parameters and identification fields.
*
* \snippet snippets/i3c_snippet.c I3C_TARGET_CONFIG
*
* \subsubsection i3c_enable
* Enables the I3C peripheral and allows bus participation.
*
* \snippet snippets/i3c_snippet.c I3C_ENABLE
*
* \subsubsection i3c_controller_perform_daa
* Performs Dynamic Address Assignment for connected devices.
*
* \snippet snippets/i3c_snippet.c I3C_DAA
*
* \subsubsection i3c_controller_write_blocking
* Executes a blocking write transfer.
*
* \snippet snippets/i3c_snippet.c I3C_WRITE_BLOCKING
*
* \subsubsection i3c_controller_read_blocking
* Executes a blocking read transfer.
*
* \snippet snippets/i3c_snippet.c I3C_READ_BLOCKING
*
* \subsubsection i3c_controller_write_non_blocking
* Starts an interrupt-driven write transfer.
*
* \snippet snippets/i3c_snippet.c I3C_WRITE_NONBLOCKING
*
* \subsubsection i3c_controller_read_non_blocking
* Starts an interrupt-driven read transfer.
*
* \snippet snippets/i3c_snippet.c I3C_READ_NONBLOCKING
*
* \subsubsection i3c_disable
* Disables the I3C peripheral.
*
* \snippet snippets/i3c_snippet.c I3C_DISABLE
*
* \subsubsection i3c_deinit
* Deinitializes the I3C instance and returns hardware to reset state.
*
* \snippet snippets/i3c_snippet.c I3C_DEINIT
********************************************************************************
*
* \defgroup group_i3c_enums Enumerated Types
* \brief Enumerated types for I3C driver
*
* \defgroup group_i3c_data_structures Data Structures
* \brief Data structures for I3C driver
*
* \defgroup group_i3c_functions Functions
* \brief Public API functions for I3C driver
*
* \}
*******************************************************************************/

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * \addtogroup group_i3c_enums
 * \{
 */

/**
 * \brief I³C device type
 *
 * This enumeration defines which type of device (I³C or Legacy I²C) is connected to the bus
 */
typedef enum {
    I3C_TARGET_TYPE_I3C   = 0,                   /**< I³C device */
    I3C_TARGET_TYPE_I2C   = 1,                   /**< Legacy I²C device */
} i3c_target_type_t;

/**
 * \brief I³C bus speed configuration.
 *
 * This enumeration defines user-selectable bus speed configurations
 * for initializing the I³C hardware.
 */
typedef enum {
    I3C_SPEED_SDR0_FM  = 0,                      /**< SDR0 for i3c, FM for i2c */
    I3C_SPEED_SDR1_FMP = 1,                      /**< SDR1 for i3c, FMP for i2c */
    I3C_SPEED_SDR2     = 2,                      /**< SDR2 speed mode */
    I3C_SPEED_SDR3     = 3,                      /**< SDR3 speed mode */
    I3C_SPEED_SDR4     = 4,                      /**< SDR4 speed mode */
    I3C_SPEED_HDR_TS   = 5,                      /**< HDR Ternary Symbol mode */
    I3C_SPEED_HDR_DDR  = 6,                      /**< HDR Double Data Rate mode */
} i3c_xfer_speed_en;

/**
 * \brief Controller SDR timing preset selection.
 */
typedef enum {
    I3C_SDR_TIMING_PRESET_MANUAL = 0,            /**< Use explicit \ref i3c_scl_timing_t values */
    I3C_SDR_TIMING_PRESET_SDR0_FM,
    I3C_SDR_TIMING_PRESET_SDR1_FMP,
    I3C_SDR_TIMING_PRESET_SDR2,
    I3C_SDR_TIMING_PRESET_SDR3,
    I3C_SDR_TIMING_PRESET_SDR4
} i3c_sdr_timing_preset_en;

/**
 * \brief HDR operation mode selection.
 */
typedef enum {
    I3C_HDR_MODE_DISABLED = 0,
    I3C_HDR_MODE_TS,
    I3C_HDR_MODE_DDR
} i3c_hdr_mode_en;

/**
 * \brief CCC routing type.
 */
typedef enum {
    I3C_CCC_BROADCAST = 0,                       /**< Broadcast CCC on 0x7E */
    I3C_CCC_DIRECT    = 1                        /**< Direct CCC to a specific DAT target */
} i3c_ccc_type_en;

/**
 * \brief I³C transfer direction.
 *
 * This enumeration specifies the direction of an I³C transfer operation,
 * used to distinguish between read and write transfers.
 */
typedef enum {
    I3C_TRANSFER_WRITE     = 0,                  /**< Controller sends data to the target */
    I3C_TRANSFER_READ      = 1,                  /**< Controller reads data from the target */
} i3c_transfer_dir_en;

/**
 * \brief Address selection mode for transfer descriptors.
 */
typedef enum {
    I3C_ADDR_MODE_STATIC    = 0,                 /**< Use static address in transfer descriptor */
    I3C_ADDR_MODE_DYNAMIC   = 1,                 /**< Use dynamic address in transfer descriptor */
    I3C_ADDR_MODE_DAT       = 2,                 /**< Use DAT index in transfer descriptor */
    I3C_ADDR_MODE_BROADCAST = 3                  /**< Broadcast address transfer */
} i3c_addr_mode_en;

/**
 * \brief Transfer option flags.
 *
 * These flags can be OR'ed together in \ref i3c_transfer_t.flags.
 */
typedef enum {
    I3C_XFER_FLAG_NONE     = 0u,                 /**< No optional behavior */
    I3C_XFER_FLAG_STOP     = (1u << 0),          /**< Send STOP at end of transfer */
    I3C_XFER_FLAG_RESTART  = (1u << 1),          /**< Issue repeated-start before transfer */
    I3C_XFER_FLAG_HDR      = (1u << 2),          /**< Perform transfer in HDR mode */
    I3C_XFER_FLAG_CCC      = (1u << 3)           /**< Treat transfer as a CCC transaction */
} i3c_transfer_flags_en;

/**
 * \brief I³C driver return status codes.
 *
 * This enumeration defines the various return codes used by the I³C driver
 * to indicate operation results and specific error conditions.
 */
typedef enum {
    I3C_OK                        = 0,           /**< Operation completed successfully */
    I3C_ERROR                     = 1,           /**< Generic/unspecified error */
    I3C_ERROR_PARAMETER           = 2,           /**< Invalid parameter provided */
    I3C_ERROR_BUSY                = 3,           /**< Bus or driver is busy */
    I3C_ERROR_TIMEOUT             = 4,           /**< Operation timed out */
    I3C_ERROR_TRANSFER            = 5,           /**< Generic transfer error */
    I3C_ERROR_HW_INCAPABLE        = 6,           /**< HW does not support the feature */
    I3C_ERROR_QUEUE_EMPTY         = 7,           /**< Response/FIFO queue empty */
    I3C_ERROR_QUEUE_FULL          = 8,           /**< Response/FIFO queue full */
    I3C_ERROR_UNSUPPORTED_MODE    = 9,           /**< Requested mode not supported */
    I3C_ERROR_ADDR_NACK           = 10,          /**< NACK for target address */
    I3C_ERROR_BROADCAST_ADDR_NACK = 11,          /**< NACK for broadcast address */
    I3C_ERROR_I2C_WR_DATA_NACK    = 12,          /**< NACK for I²C write data */
    I3C_ERROR_IBI_NACK            = 13,          /**< NACK for IBI request */
    I3C_ERROR_CCC_ROUTE           = 14,          /**< CCC route mismatch (broadcast/direct) */
    I3C_ERROR_CCC_TARGET          = 15,          /**< CCC target selection is invalid */
    I3C_ERROR_CRC                 = 20,          /**< CRC error in HDR-DDR transfers */
    I3C_ERROR_PARITY              = 21,          /**< Parity error in HDR transfers */
    I3C_ERROR_FRAME               = 22,          /**< Frame error in HDR-TS transfers */
    I3C_ERROR_HDR_BUF_OVF_UNF     = 23,          /**< RX FIFO overflow/TX FIFO underflow in HDR */
    I3C_ERROR_PEC                 = 24,          /**< PEC validation error */
    I3C_ERROR_TRANSFER_TERMINATED = 30,          /**< Transfer terminated by hardware */
    I3C_ERROR_INVALID_CCC         = 40,          /**< Invalid CCC command */
    I3C_ERROR_RESPONSE            = 41,          /**< CCC response error */
    I3C_ERROR_RESP_TIMEOUT        = 42,          /**< CCC response timeout */
    I3C_ERROR_RESP_BUFFER_FULL    = 43,          /**< Response buffer full */
    I3C_ERROR_RESP_BUFFER_SMALL   = 44,          /**< Response destination buffer too small */
    I3C_ERROR_IBI_EARLY_TERMINATE = 50,          /**< IBI terminated early */
    I3C_ERROR_IBI_NOT_ATTEMPTED   = 51,          /**< IBI not attempted */
    I3C_ERROR_NO_DATA             = 52,          /**< No IBI data available */

    I3C_ERROR_INVALID_ARGUMENT    = I3C_ERROR_PARAMETER,        /**< Backward-compatible alias */
    I3C_ERROR_UNAVAILABLE         = I3C_ERROR_NO_DATA,          /**< Backward-compatible alias */
    I3C_ERROR_BUFFER_TOO_SMALL    = I3C_ERROR_RESP_BUFFER_SMALL /**< Backward-compatible alias */
} i3c_status_en;

/**
 * \brief I³C operation modes.
 *
 * This enumeration defines whether the device operates as a controller or target
 * in I³C communication.
 */
typedef enum {
    I3C_MODE_CONTROLLER = 0,                     /**< Controller mode */
    I3C_MODE_TARGET,                             /**< Target mode */
    I3C_MODE_INVALID                             /**< Invalid mode */
} i3c_mode_en;

/**
 * \brief I³C callback event types.
 *
 * This enumeration defines various events reported to the application through
 * a callback mechanism when the I³C driver operates in asynchronous or interrupt-driven mode.
 * These events notify the application about transfer status, buffer thresholds,
 * or protocol-specific occurrences.
 */
typedef enum {
    I3C_EVENT_TRANSFER_ERR        = 0,           /**< Error occurred during a transfer */
    I3C_EVENT_TRANSFER_ABORT      = 1,           /**< Transfer aborted */
    I3C_EVENT_RESP_READY          = 2,           /**< Response queue has reached the threshold value */
    I3C_EVENT_IBI_SIR_RECEIVED    = 3,           /**< A SIR type IBI was received */
    I3C_EVENT_IBI_HJ_REQ_RECEIVED = 4,           /**< Hot join request received */
    I3C_EVENT_READ_COMPLETE       = 5,           /**< Read transfer completed successfully */
    I3C_EVENT_WRITE_COMPLETE      = 6,           /**< Write transfer completed successfully */
    I3C_EVENT_MR_RECEIVED         = 7,           /**< Master Request received */
    I3C_EVENT_MR_RESPONSE         = 8            /**< Master Request response available */
} i3c_event_type_en;

/**
 * \brief Event notification mask bits.
 *
 * Applications can OR these bits and pass to
 * \ref i3c_controller_set_interrupt_config to receive only required notifications.
 */
typedef enum {
    I3C_EVENT_MASK_TRANSFER_ERR        = (1u << 0),  /**< Notify \ref I3C_EVENT_TRANSFER_ERR */
    I3C_EVENT_MASK_TRANSFER_ABORT      = (1u << 1),  /**< Notify \ref I3C_EVENT_TRANSFER_ABORT */
    I3C_EVENT_MASK_RESP_READY          = (1u << 2),  /**< Notify \ref I3C_EVENT_RESP_READY */
    I3C_EVENT_MASK_IBI_SIR_RECEIVED    = (1u << 3),  /**< Notify \ref I3C_EVENT_IBI_SIR_RECEIVED */
    I3C_EVENT_MASK_IBI_HJ_REQ_RECEIVED = (1u << 4),  /**< Notify \ref I3C_EVENT_IBI_HJ_REQ_RECEIVED */
    I3C_EVENT_MASK_READ_COMPLETE       = (1u << 5),  /**< Notify \ref I3C_EVENT_READ_COMPLETE */
    I3C_EVENT_MASK_WRITE_COMPLETE      = (1u << 6),  /**< Notify \ref I3C_EVENT_WRITE_COMPLETE */
    I3C_EVENT_MASK_MR_RECEIVED         = (1u << 7),  /**< Notify \ref I3C_EVENT_MR_RECEIVED */
    I3C_EVENT_MASK_MR_RESPONSE         = (1u << 8),  /**< Notify \ref I3C_EVENT_MR_RESPONSE */
    I3C_EVENT_MASK_ALL                 = 0x1FFu      /**< Enable all callback events */
} i3c_event_mask_en;

/**
* \brief Status codes for a non-blocking I³C transfer.
*
* This is returned by \c i3c_get_controller_transfer_status() and
* i3c_get_target_transfer_status().
* These let the application know where in the transfer lifecycle the driver is.
*/
typedef enum {
    I3C_TRANSFER_STATUS_IDLE            = 0,     /**< No transfer is active. */
    I3C_TRANSFER_STATUS_IN_PROGRESS     = 1,     /**< Transfer is currently ongoing. */
    I3C_TRANSFER_STATUS_READ_PENDING    = 2,     /**< Read transfer is pending. */
    I3C_TRANSFER_STATUS_WRITE_PENDING   = 3,     /**< Write transfer is pending. */
    I3C_TRANSFER_STATUS_COMPLETE        = 4,     /**< Transfer completed successfully. */
    I3C_TRANSFER_STATUS_ABORTED         = 5,     /**< Transfer was aborted by the user. */
    I3C_TRANSFER_STATUS_ERROR           = 6,     /**< Transfer failed due to an error. */
    I3C_TRANSFER_INVALID_ID             = 7,     /**< Transfer failed due to invalid id. */
    I3C_TRANSFER_RESPONSE_PENDING       = 8,     /**< Response is pending. */
    I3C_TRANSFER_RESPONSE_READY         = 9,     /**< Response is ready. */
} i3c_transfer_status_en;

/** \} group_i3c_enums */


/*******************************************************************************
*                               Data Structures
*******************************************************************************/
/**
 * \addtogroup group_i3c_data_structures
 * \{
 */

/**
 * \brief Abstracted I³C device configuration structure
 *
 * This structure provides a user-friendly interface for configuring I³C devices
 * without exposing hardware register details. It hides the complexity of the
 * underlying hardware register format and provides logical, validated fields.
 *
 * \note This structure replaces direct usage of internal DAT hardware entries
 * and improves API portability and maintainability.
 */
typedef struct {
    i3c_target_type_t device_type;               /**< Device type: I³C or I²C */
    uint8_t            static_address;           /**< Static address (I²C devices only) */
    uint8_t            dynamic_address;          /**< Dynamic address (0 = auto-assign) */
    uint8_t            nack_retry_count;         /**< NACK retry count (0-3) */
    bool               accept_ibi;               /**< Accept In-Band Interrupts */
    bool               ibi_has_payload;          /**< IBI includes payload data */
    bool               enable_ibi_pec;           /**< Enable IBI Packet Error Check */
} i3c_device_config_t;

/**
 * \brief BCR, DCR, PID details of the i3c target
 */
typedef struct {
    uint8_t  bcr;                                /**< Bus Characteristic Register */
    uint8_t  dcr;                                /**< Device Characteristic Register */
    uint64_t pid;                                /**< 48-bit Provisional ID */
} i3c_target_id_t;

/**
 * \brief Persistent descriptor for an I³C/I²C target device.
 *
 * This object is reused after DAA and can be used directly in transfer APIs.
 */
typedef struct {
    i3c_target_type_t device_type;               /**< I³C or legacy I²C device type */
    i3c_target_id_t   target_id;                 /**< PID/BCR/DCR identity information */
    uint8_t           static_address;            /**< Static address when available */
    uint8_t           dynamic_address;           /**< Dynamic address when assigned */
    uint8_t           dat_index;                 /**< DAT index associated with this device */
    bool              accept_ibi;                /**< IBI accepted for this device */
    bool              ibi_has_payload;           /**< Device emits IBI payload */
    bool              enable_ibi_pec;            /**< Device IBI PEC checking enabled */
} i3c_device_t;

/**
 * \brief Logical DAT entry view exposed by API.
 *
 * The raw DAT hardware encoding stays internal to the driver.
 */
typedef struct {
    i3c_target_type_t device_type;               /**< Device type: I³C or I²C */
    uint8_t           static_address;            /**< Static address if available */
    uint8_t           dynamic_address;           /**< Dynamic address if assigned */
    uint8_t           nack_retry_count;          /**< NACK retry count */
    bool              accept_ibi;                /**< Accept IBI from this device */
    bool              ibi_has_payload;           /**< IBI payload expected */
    bool              enable_ibi_pec;            /**< Enable IBI PEC validation */
} i3c_dat_entry_t;

/**
 * \brief Information about the current I³C transfer.
 */
typedef struct {
    i3c_transfer_status_en transfer_status;      /**< Status of the current transfer */
    i3c_xfer_speed_en xfer_speed;                /**< Transfer speed used */
    uint8_t dat_index;                           /**< Index in the Device Address Table */
} i3c_current_xfer_t;

/**
 * \brief One CCC response queue entry.
 */
typedef struct {
    uint8_t dat_index;                           /**< DAT index that generated the response */
    uint8_t ccc_id;                              /**< CCC command associated with this response */
    i3c_status_en status;                        /**< Per-response status */
    uint16_t payload_length;                     /**< Number of bytes copied to payload buffer */
} i3c_ccc_response_entry_t;

/**
 * \brief Structured I³C callback event information.
 */
typedef struct {
    i3c_event_type_en event_type;                /**< Type of callback event */
    i3c_status_en     status;                    /**< Operation/result status */
    uint8_t           target_addr;               /**< Source/target device address (if available) */
    uint8_t           dat_index;                 /**< Source/target DAT index (if available) */
    uint32_t          transferred_length;        /**< Bytes transferred for related operation */
    uint32_t          flags;                     /**< Optional event-specific flags */
} i3c_event_info_t;

/**
 * \brief I³C event callback.
 *
 * This callback is invoked on transfer-completion, error, or target events.
 *
 * \param id
 * I³C Instance ID.
 * \param event_info
 * Structured event details (see \ref i3c_event_info_t).
 * \param user_data
 * Pointer to user context.
 */
typedef void (*i3c_event_cb_t)(i3c_instance_en id,
                               const i3c_event_info_t *event_info,
                               void *user_data);

/**
 * \brief Threshold configuration for I³C queues.
 */
typedef struct {
    uint8_t ibi_status_thld;                     /**< Threshold for IBI status queue */
    uint8_t ibi_data_thld;                       /**< Threshold for IBI data queue */
    uint8_t resp_buf_thld;                       /**< Threshold for response buffer */
    uint8_t cmd_empty_buf_thld;                  /**< Threshold for command queue empty space */
} queue_thld_t;

/**
 * \brief Threshold configuration for I³C data buffers.
 * Supported values in dwords are 1, 4, 8, 16, 32, 64
 */
typedef struct {
    uint8_t rx_start_thld;                       /**< RX start threshold */
    uint8_t tx_start_thld;                       /**< TX start threshold */
    uint8_t rx_buf_thld;                         /**< RX buffer threshold */
    uint8_t tx_empty_buf_thld;                   /**< TX empty buffer threshold */
} data_buffer_thld_t;

/**
 * \brief Combined threshold configuration for I³C.
 */
typedef struct {
    queue_thld_t queue_thld;                     /**< Queue threshold settings */
    data_buffer_thld_t data_buffer_thld;         /**< Data buffer threshold settings */
} i3c_threshold_ctrl_t;

/**
 * \brief I³C open-drain timing for SCL.
 */
typedef struct {
    uint32_t od_high_ns;                         /**< Open-drain high time in nanoseconds */
    uint32_t od_low_ns;                          /**< Open-drain low time in nanoseconds */
} scl_open_drain_timing_t;

/**
 * \brief I³C push-pull timing for SCL.
 */
typedef struct {
    uint32_t pp_high_ns;                         /**< Push-pull high time in nanoseconds */
    uint32_t pp_low_ns;                          /**< Push-pull low time in nanoseconds */
} scl_push_pull_timing_t;

/**
 * \brief I²C Fast Mode timing for SCL.
 */
typedef struct {
    uint32_t fm_high_ns;                         /**< Fast mode high time in nanoseconds */
    uint32_t fm_low_ns;                          /**< Fast mode low time in nanoseconds */
} scl_fast_mode_timing_t;

/**
 * \brief I²C Fast Mode Plus timing for SCL.
 */
typedef struct {
    uint32_t fmp_high_ns;                        /**< Fast mode plus high time in nanoseconds */
    uint32_t fmp_low_ns;                         /**< Fast mode plus low time in nanoseconds */
} scl_fast_mode_plus_timing_t;

/**
 * \brief Extended low count timing configuration.
 */
typedef struct {
    uint32_t ext_low_ns_4;                       /**< Extended low time for level 4 */
    uint32_t ext_low_ns_3;                       /**< Extended low time for level 3 */
    uint32_t ext_low_ns_2;                       /**< Extended low time for level 2 */
    uint32_t ext_low_ns_1;                       /**< Extended low time for level 1 */
} scl_ext_low_count_timing_t;

/**
 * \brief Bus availability timing configuration.
 */
typedef struct {
    uint32_t bus_free_time_mixed_ns;             /**< Bus free time for mixed bus */
    uint32_t bus_free_time_pure_ns;              /**< Bus free time for pure I³C bus */
} i3c_bus_avail_timing_t;

/**
 * \brief Complete SCL timing configuration for I³C.
 */
typedef struct {
    scl_open_drain_timing_t     open_drain_timing;       /**< Open-drain timing */
    scl_push_pull_timing_t      push_pull_timing;        /**< Push-pull timing */
    scl_fast_mode_timing_t      fast_mode_timing;        /**< Fast mode timing */
    scl_fast_mode_plus_timing_t fast_mode_plus_timing;   /**< Fast mode plus timing */
    scl_ext_low_count_timing_t  ext_low_count_timing;    /**< Extended low count timing */
} i3c_scl_timing_t;

/**
 * \brief HDR mode configuration.
 */
typedef struct {
    i3c_hdr_mode_en mode;                       /**< HDR mode to configure */
    bool enable_cmd;                            /**< Enable issuing HDR commands */
    bool enable_data;                           /**< Enable HDR data phase */
} i3c_hdr_config_t;

/**
 * \brief Notification and interrupt policy for controller mode.
 */
typedef struct {
    uint32_t event_mask;                        /**< OR-ed \ref i3c_event_mask_en bits */
    bool notify_sir_rejected;                   /**< Report SIR reject notifications */
    bool notify_mr_rejected;                    /**< Report MR reject notifications */
    bool notify_hj_rejected;                    /**< Report Hot-Join reject notifications */
} i3c_interrupt_config_t;

/**
 * \brief Controller behavior policy independent from hardware timing/setup.
 */
typedef struct {
    bool enable_hot_join;                       /**< ACK/NACK policy for Hot-Join requests */
    bool iba_include;                           /**< Include broadcast address (0x7E) in private transfer */
} i3c_controller_policy_config_t;

/**
 * \brief I³C controller configuration structure.
 *
 * Holds configuration parameters for I³C controller operation,
 * including mode, addressing, timing, and thresholds.
 * Event policy and notification behavior are configured separately via
 * \ref i3c_controller_set_policy_config and
 * \ref i3c_controller_set_interrupt_config.
 */
typedef struct {
    uint32_t                 slave_bus_idle_time_ns;      /**< Idle time before entering target-bus
                                                               available state (in ns) */
    i3c_mode_en              op_mode;                     /**< Operating mode (I³C controller/target) */
    i3c_threshold_ctrl_t     threshold_ctrl;              /**< Threshold control settings */
    i3c_sdr_timing_preset_en sdr_timing_preset;           /**< SDR timing preset; manual uses scl_timing */
    i3c_scl_timing_t         scl_timing;                  /**< SCL timing configuration */
    i3c_bus_avail_timing_t   bus_avail_timing;            /**< Bus availability timing settings */
    uint16_t                 slave_bus_available_time_ns; /**< Bus available time in target mode
                                                               (in ns) */
    uint8_t                  self_static_addr;            /**< Controller's static
                                                               address (if applicable) */
    uint8_t                  self_dynamic_addr;           /**< Controller's dynamic
                                                               address (if applicable) */
    uint8_t                  num_of_devices;              /**< Number of connected devices
                                                               on the bus */
    bool                     i2c_target_present;          /**< Indicates whether any Legacy I²C
                                                               devices are present in the system. */
} i3c_controller_config_t;

/**
 * \brief I³C target mode configuration structure.
 * Contains timing, addressing, and operational parameters for target device
 * initialization.
 */
typedef struct {
    uint32_t             bus_idle_time_ns;      /**< Idle time before entering target bus
                                                     available state (in ns) */
    i3c_mode_en          op_mode;               /**< Operating mode (I³C controller/target) */
    i3c_target_type_t    target_type;           /**< Target type (I³C target/ I²C target) */
    i3c_threshold_ctrl_t threshold_ctrl;        /**< Threshold control settings */
    i3c_device_t         self_device;           /**< Persistent target descriptor (PID/BCR/DCR + addresses) */
    uint16_t             bus_available_time_ns; /**< Bus available time in target mode (in ns) */
    uint8_t              self_static_addr;      /**< Static address for this target device */
    uint8_t              idle_cnt_multiplier;   /**< Idle count multiplier */
    uint8_t              clk_data_turn;         /**< Clock data turnaround time */
    uint8_t              max_read_speed;        /**< Maximum Sustained Data Rate for non-CCC
                                                     messages sent by Target to controller */
    uint8_t              max_write_speed;       /**< Maximum Sustained Data Rate for non-CCC
                                                     messages sent by controller to target */
    bool                 is_adaptive_i2c;       /**< Enable adaptive I²C mode */
} i3c_target_config_t;

/**
 * \brief Unified transfer descriptor.
 *
 * Used by blocking and non-blocking controller transfer APIs.
 * The descriptor contains addressing information, byte payload buffer,
 * transfer length/speed/direction, timeout, and transfer flags.
 *
 * \note Maximum supported transfer size is
 * \ref I3C_MAX_TRANSFER_SIZE_BYTES.
 */
typedef struct {
    i3c_addr_mode_en     addr_mode;             /**< Address interpretation mode */
    uint8_t              address;               /**< Target address when addr_mode selects
                                                     static/dynamic routing */
    uint8_t              dat_index;             /**< DAT index when addr_mode is \ref I3C_ADDR_MODE_DAT */
    uint8_t             *buf;                   /**< Byte-oriented transfer buffer. For non-blocking APIs,
                                                     align buffer to 32-bit boundary when platform/FIFO access
                                                     path requires word-aligned accesses.
                                                     buffer ownership remains with caller and must stay valid
                                                     and unmodified until completion callback or abort/status
                                                     indicates transfer end. */
    uint32_t             size;                  /**< Number of bytes to transfer */
    uint32_t             timeout;               /**< Timeout in loop count (blocking APIs) */
    i3c_xfer_speed_en    speed;                 /**< Transfer speed */
    i3c_transfer_dir_en  direction;             /**< Transfer direction */
    uint32_t             flags;                 /**< OR-ed \ref i3c_transfer_flags_en bits */
} i3c_transfer_t;

/**
 * \brief IBI (In-Band Interrupt) configuration.
 *
 * Defines behavior for handling IBIs from target devices.
 */
typedef struct {
    bool set_reject;          /**< Reject Target Interrupt Request (SIR) from the target if true */
    bool is_ibi_with_data;    /**< Indicates if the IBI includes one or more mandatory data bytes */
} i3c_ibi_config_t;

/**
 * \brief SIR (Target-Initiated Request) configuration.
 *
 * Configuration for the buffer used to handle SIR data.
 */
typedef struct {
    uint8_t  *buf;            /**< Pointer to data buffer for read/write */
    uint16_t  size;           /**< Size of the data buffer in bytes */
} i3c_sir_config_t;

/** \} group_i3c_data_structures */


/*******************************************************************************
*                               Function Prototypes
*******************************************************************************/
/**
 * \addtogroup group_i3c_functions
 * \{
 */

/*******************************************************************************
*                               HAL Layer: Core Control
*******************************************************************************/

/*******************************************************************************
 *                          Function Name: i3c_init
 ******************************************************************************//**
 *
 * Initialize the I³C peripheral for the given instance (e.g., I3C0 for controller,
 * I3C1 for target). This function must be called before any other I³C operations.
 * It resets the peripheral to its default state and enables the interface clock.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param mode
 * Peripheral mode configuration (I³C or I²C).
 *
 * \return \ref i3c_status_en
 * Status code indicating success or failure reason.
 *
 *******************************************************************************/
INIT_CODE i3c_status_en i3c_init(i3c_instance_en id, i3c_peripheral_mode_t mode);

/*******************************************************************************
 *                          Function Name: i3c_deinit
 ****************************************************************************//**
*
* Reset context structure and hardware registers to default state, disable interrupts,
* disable the I³C peripheral, and disable clock to I³C peripheral registers interface.
*
* \param id
* I³C Instance ID.
*
* \return \ref i3c_status_en.
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
INIT_CODE i3c_status_en i3c_deinit(i3c_instance_en id);

/*******************************************************************************
 *                           Function Name: i3c_enable
 ****************************************************************************//**
*
* Enable the I³C peripheral. After enabling, configuration cannot be changed,
* nor can the target address be changed until the block is disabled again.
*
* \param id
* I³C Instance ID.
*
* \return \ref i3c_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
i3c_status_en i3c_enable(i3c_instance_en id);

/*******************************************************************************
 *                          Function Name: i3c_disable
 ****************************************************************************//**
 *
 * Disable the I³C peripheral. Masks and clears all interrupts.
 *
 * \param id
 * I³C Instance ID.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_disable(i3c_instance_en id);

/*******************************************************************************
*                       HAL Layer: Controller Configuration
*******************************************************************************/

/*******************************************************************************
 *                 Function Name: i3c_controller_set_config
 ******************************************************************************//**
 *
 * Configures the I³C peripheral for controller mode (formerly "master" mode).
 * This includes:
 * - Setting thresholds for command/response and data buffers
 * - Assigning the controller's dynamic address
 * - Selecting timing preset (or manual SCL timing) and bus timing parameters
 * - Setting bus free and idle times
 * - Resetting the Device Address Table (DAT)
 *
 * \param id
 * I³C instance identifier.
 *
 * \param cfg
 * Pointer to the controller configuration structure.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_set_config(i3c_instance_en id, i3c_controller_config_t *cfg);

/*******************************************************************************
 *         Function Name: i3c_controller_set_policy_config
 ****************************************************************************//**
 *
 * Configure controller behavior policy independent from hardware timing setup.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param cfg
 * Pointer to controller policy configuration.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_set_policy_config(i3c_instance_en id,
                                                const i3c_controller_policy_config_t *cfg);

/*******************************************************************************
 *         Function Name: i3c_controller_set_interrupt_config
 ****************************************************************************//**
 *
 * Configure notification and interrupt policy for controller mode.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param cfg
 * Pointer to interrupt configuration.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_set_interrupt_config(i3c_instance_en id,
                                                  const i3c_interrupt_config_t *cfg);

/*******************************************************************************
 *         Function Name: i3c_controller_config_hdr_mode
 ****************************************************************************//**
 *
 * Explicitly enable/disable and configure HDR mode behavior.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param cfg
 * Pointer to HDR mode configuration.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_config_hdr_mode(i3c_instance_en id,
                                             const i3c_hdr_config_t *cfg);

/*******************************************************************************
*                         HAL Layer: Controller Operations
*******************************************************************************/

/*******************************************************************************
 *                   Function Name: i3c_controller_perform_daa
 ******************************************************************************//**
 *
 * Performs Dynamic Address Assignment (DAA) for I³C devices on the bus.
 * Resets existing dynamic addresses and assigns new ones using CCC commands.
 * Discovered devices are always persisted in an internal controller device list.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param device_configs
 * Pointer to array of device configuration structures.
 *
 * \param device_count
 * Number of devices in the device_configs array.
 *
 * \param discovered_devices
 * Optional output array to copy discovered device descriptors.
 *
 * \param discovered_count
 * Input: capacity of discovered_devices array.
 * Output: number of descriptors filled (or internal discovered count if
 * discovered_devices is NULL).
 *
 * \note
 * I²C devices do not participate in the DAA process.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_perform_daa(i3c_instance_en id,
                           const i3c_device_config_t *device_configs,
                           uint8_t device_count,
                           i3c_device_t *discovered_devices,
                           uint8_t *discovered_count);

/*******************************************************************************
 *           Function Name: i3c_controller_get_device_count
 ****************************************************************************//**
 *
 * Get number of devices currently cached in the internal controller device list.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param device_count
 * Pointer to receive device count.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_get_device_count(i3c_instance_en id, uint8_t *device_count);

/*******************************************************************************
 *           Function Name: i3c_controller_get_device
 ****************************************************************************//**
 *
 * Read one device descriptor from the internal controller device list.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param device_index
 * Internal device list index.
 *
 * \param device
 * Pointer to receive device descriptor.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_get_device(i3c_instance_en id,
                                        uint8_t device_index,
                                        i3c_device_t *device);

/*******************************************************************************
 *           Function Name: i3c_controller_find_device_by_dynamic_addr
 ****************************************************************************//**
 *
 * Find a device descriptor from internal controller list by dynamic address.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param dynamic_addr
 * Dynamic address to look up.
 *
 * \param device
 * Pointer to receive matching device descriptor.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_find_device_by_dynamic_addr(i3c_instance_en id,
                                                         uint8_t dynamic_addr,
                                                         i3c_device_t *device);

/*******************************************************************************
 *           Function Name: i3c_controller_find_device_by_pid
 ****************************************************************************//**
 *
 * Find a device descriptor from internal controller list by PID value.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param pid
 * 48-bit provisional ID value to look up.
 *
 * \param device
 * Pointer to receive matching device descriptor.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_find_device_by_pid(i3c_instance_en id,
                                                uint64_t pid,
                                                i3c_device_t *device);

/*******************************************************************************
 *             Function Name: i3c_controller_config_targets
 ******************************************************************************//**
 *
 * Configures controller DAT entries (cache + hardware) without issuing
 * any address-assignment CCC on the bus.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param device_configs
 * Pointer to array of device configuration structures.
 *
 * \param device_count
 * Number of devices in the device_configs array.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_config_targets(i3c_instance_en id,
                         const i3c_device_config_t *device_configs, uint8_t device_count);

/*******************************************************************************
 *         Function Name: i3c_controller_send_ccc
 ******************************************************************************//**
 *
 * Sends a Common Command Code (CCC) to I³C devices on the bus.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param ccc_id
 * CCC command identifier (0x00-0x7F for broadcast, 0x80+ for direct).
 *
 * \param ccc_type
 * CCC routing type (broadcast/direct). API validates ccc_id and route matching.
 *
 * \param dat_index
 * Device Address Table index for direct CCCs. Ignored for broadcast CCC.
 *
 * HAL validation rules:
 * - Broadcast CCC requires \ref I3C_CCC_BROADCAST and ignores dat_index.
 * - Direct CCC requires \ref I3C_CCC_DIRECT and a valid dat_index
 *   referencing an enumerated target.
 * - Payload pointers/lengths are validated against CCC direction and expected
 *   request/response behavior.
 * - For response CCC, resp_buffer/resp_max_length must be sufficient to hold
 *   controller-returned payload or \ref I3C_ERROR_BUFFER_TOO_SMALL is returned.
 *
 * \param req_buffer
 * Pointer to request payload buffer (NULL if no request payload).
 *
 * \param req_length
 * Number of request payload bytes.
 *
 * \param resp_buffer
 * Pointer to response payload destination buffer (NULL if response not required).
 *
 * \param resp_max_length
 * Maximum response bytes allowed in resp_buffer.
 *
 * \param resp_length
 * Pointer to receive actual response payload length.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_send_ccc(i3c_instance_en id, uint8_t ccc_id,
                                      i3c_ccc_type_en ccc_type,
                                      int8_t dat_index,
                                      uint8_t *req_buffer,
                                      uint16_t req_length,
                                      uint8_t *resp_buffer,
                                      uint16_t resp_max_length,
                                      uint16_t *resp_length);

/*******************************************************************************
 * Function Name: i3c_controller_ccc_response_get_count
 ******************************************************************************/
/**
 *
 * Get the number of pending entries in the CCC response queue.
 *
 * \param id
 * I3C instance identifier.
 *
 * \param count
 * Pointer to a variable that will receive the number of pending
 * CCC response entries currently available in the response queue.
 *
 * \return \ref i3c_status_en
 * - I3C_OK                : Operation successful
 * - I3C_ERROR_PARAMETER   : Invalid pointer provided
 *
 *******************************************************************************/
i3c_status_en i3c_controller_ccc_response_get_count(i3c_instance_en id,
                                                    uint8_t *count);


/*******************************************************************************
 * Function Name: i3c_controller_ccc_response_read
 ******************************************************************************/
/**
 *
 * Pop one entry from the CCC response queue and optionally copy the
 * associated payload data.
 *
 * If the response entry contains payload data and \p payload_buffer is not
 * NULL, up to \p payload_capacity bytes will be copied into the buffer.
 *
 * The actual payload length returned by the controller is stored in
 * \p entry->payload_length.
 *
 * \param id
 * I3C instance identifier.
 *
 * \param entry
 * Pointer to a structure that will receive metadata describing the
 * CCC response entry (e.g. CCC ID, DAT index, status, payload length).
 *
 * \param payload_buffer
 * Optional pointer to a buffer where the payload data will be copied.
 * Can be NULL if the payload is not required.
 *
 * \param payload_capacity
 * Size of the destination payload buffer in bytes.
 * Ignored if \p payload_buffer is NULL.
 *
 * \return \ref i3c_status_en
 * - I3C_OK                      : Response entry successfully read
 * - I3C_ERROR_NO_DATA           : Response queue is empty
 * - I3C_ERROR_PARAMETER         : Invalid parameter provided
 * - I3C_ERROR_BUFFER_TOO_SMALL  : Payload buffer smaller than payload length
 *
 *******************************************************************************/
i3c_status_en i3c_controller_ccc_response_read(i3c_instance_en id,
                                               i3c_ccc_response_entry_t *entry,
                                               uint8_t *payload_buffer,
                                               uint16_t payload_capacity);

/*******************************************************************************
 * Function Name: i3c_controller_ccc_response_peek
 ******************************************************************************/
/**
 *
 * Inspect the next CCC response queue entry without popping it.
 *
 * \param id
 * I3C instance identifier.
 *
 * \param entry
 * Pointer to a structure that will receive metadata for the next response entry.
 *
 * \return \ref i3c_status_en
 * - I3C_OK              : Entry metadata available
 * - I3C_ERROR_NO_DATA   : Response queue is empty
 * - I3C_ERROR_PARAMETER : Invalid parameter provided
 *
 *******************************************************************************/
i3c_status_en i3c_controller_ccc_response_peek(i3c_instance_en id,
                                               i3c_ccc_response_entry_t *entry);

/*******************************************************************************
 *     Function Name: i3c_controller_get_dat_entry
 ****************************************************************************//**
 *
 * Read a cached Device Address Table (DAT) entry by index.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param dat_index
 * DAT index to read.
 *
 * \param dat_entry
 * Pointer to receive DAT entry contents.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_get_dat_entry(i3c_instance_en id,
                                           uint8_t dat_index,
                                           i3c_dat_entry_t *dat_entry);

/*******************************************************************************
*                           HAL Layer: Transfer APIs
*******************************************************************************/

/*******************************************************************************
 *         Function Name: i3c_controller_set_target_device_by_addr
 ******************************************************************************//**
 *
 * Sets the target I²C device for communication by using its static address.
 *
 * \deprecated
 * Descriptor-based transfer APIs no longer require stateful target selection.
 * Prefer passing address information via \ref i3c_transfer_t.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param static_addr
 * Static address of the target device.
 *
 * \param speed
 * Desired transfer speed (e.g., FM, FMP).
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 * Returns \ref I3C_ERROR_NO_DATA when no cached target matches \p static_addr.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_set_target_device_by_addr(i3c_instance_en id,
                                                       uint8_t static_addr,
                                                       i3c_xfer_speed_en speed);

/*******************************************************************************
 *   Function Name: i3c_controller_set_target_device_by_dynamic_addr
 ******************************************************************************//**
 *
 * Sets the target I²C device for communication by using its dynamic address.
 *
 * \deprecated
 * Descriptor-based transfer APIs no longer require stateful target selection.
 * Prefer passing address information via \ref i3c_transfer_t.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param dynamic_addr
 * Dynamic address of the target device.
 *
 * \param speed
 * Desired transfer speed (e.g., FM, FMP).
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 * Returns \ref I3C_ERROR_NO_DATA when no cached target matches \p dynamic_addr.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_set_target_device_by_dynamic_addr(i3c_instance_en id,
                                                               uint8_t dynamic_addr,
                                                               i3c_xfer_speed_en speed);

/*******************************************************************************
 *         Function Name: i3c_controller_set_target_device_by_id
 ******************************************************************************//**
 *
 * Sets the target I³C device for communication using its device ID.
 *
 * \param id
 * I³C instance identifier.
 *
 * \param device_id
 * Device ID from the Device Address Table (DAT).
 *
 * \param speed
 * Desired transfer speed (e.g., SDR, HDR).
 *
 * \return \ref i3c_status_en
 * Status code indicating success or reason for failure.
 * Returns \ref I3C_ERROR_NO_DATA when no cached target matches \p device_id.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_set_target_device_by_id(i3c_instance_en id,
                                                     i3c_target_id_t device_id,
                                                     i3c_xfer_speed_en speed);

/*******************************************************************************
 *                     Function Name: i3c_controller_abort
 ****************************************************************************//**
 *
 * Abort an ongoing controller transfer. Issues STOP and clears FIFOs.
 *
 * \param id
 * I³C Instance ID.
 *
 * \return i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_abort(i3c_instance_en id);

/*******************************************************************************
 *             Function Name: i3c_controller_get_transfer_status
 ****************************************************************************//**
 *
 * Returns the status of the ongoing non-blocking read or write transfer.
 *
 * \param id
 * I³C Instance ID.
 *
 * \return \ref i3c_transfer_status_en - Status:
 * - I3C_TRANSFER_STATUS_IDLE
 * - I3C_TRANSFER_STATUS_IN_PROGRESS
 * - I3C_TRANSFER_STATUS_COMPLETE
 * - I3C_TRANSFER_STATUS_ABORTED
 * - I3C_TRANSFER_STATUS_ERROR
 * - I3C_TRANSFER_INVALID_ID
 *
 *******************************************************************************/
i3c_transfer_status_en i3c_controller_get_transfer_status(i3c_instance_en id);

/*******************************************************************************
 *                     Function Name: i3c_clear_all_interrupts
 ****************************************************************************//**
 *
 * Clears all interrupts.
 *
 * \param id
 * I³C Instance ID.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_clear_all_interrupts(i3c_instance_en id);

/*******************************************************************************
*                    HAL Layer: Low-level Diagnostics APIs
*******************************************************************************/

/*******************************************************************************
 *         Function Name: i3c_controller_get_queue_status
 ****************************************************************************//**
 *
 * Low-level queue/FIFO occupancy snapshot for debugging and advanced tuning.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param cmd_queue_level
 * Pointer to receive command queue occupancy.
 *
 * \param resp_queue_level
 * Pointer to receive response queue occupancy.
 *
 * \param tx_fifo_level
 * Pointer to receive TX FIFO occupancy.
 *
 * \param rx_fifo_level
 * Pointer to receive RX FIFO occupancy.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_get_queue_status(i3c_instance_en id,
                                              uint8_t *cmd_queue_level,
                                              uint8_t *resp_queue_level,
                                              uint8_t *tx_fifo_level,
                                              uint8_t *rx_fifo_level);

/*******************************************************************************
 *         Function Name: i3c_controller_peek_response_word
 ****************************************************************************//**
 *
 * Read one raw response queue word for low-level debugging.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param response_word
 * Pointer to receive raw response queue word.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_peek_response_word(i3c_instance_en id, uint32_t *response_word);

/*******************************************************************************
 *                   Function Name: i3c_register_callback
 ****************************************************************************//**
 *
 * Register a callback. A majority of I³C block logic is handled in the driver ISR.
 * Notification filtering is configured by \ref i3c_controller_set_interrupt_config.
 *
 * \note
 * That the callback can be called at anytime after the I³C block is enabled,
 * Especially in target mode if the controller sends a read request,
 * start writing data, or general call.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param cb
 * User callback function.
 *
 * \param user_data
 * User context passed back in callback.
 *
 *******************************************************************************/
i3c_status_en i3c_register_callback(i3c_instance_en id,
                                    i3c_event_cb_t cb,
                                    void *user_data);

/*******************************************************************************
 *              Function Name: i3c_controller_write_blocking
 ******************************************************************************//**
 *
 * Performs a blocking write transfer as controller using descriptor-supplied
 * target addressing and flags.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param xfer
 * Unified transfer descriptor. \ref i3c_transfer_t.direction shall be
 * \ref I3C_TRANSFER_WRITE.
 * \ref i3c_transfer_t.size shall be <= \ref I3C_MAX_TRANSFER_SIZE_BYTES.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_write_blocking(i3c_instance_en id, i3c_transfer_t *xfer);

/*******************************************************************************
 *              Function Name: i3c_controller_read_blocking
 ******************************************************************************//**
 *
 * Performs a blocking read transfer as controller using descriptor-supplied
 * target addressing and flags.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param xfer
 * Unified transfer descriptor. \ref i3c_transfer_t.direction shall be
 * \ref I3C_TRANSFER_READ.
 * \ref i3c_transfer_t.size shall be <= \ref I3C_MAX_TRANSFER_SIZE_BYTES.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_read_blocking(i3c_instance_en id, i3c_transfer_t *xfer);

/*******************************************************************************
 *              Function Name: i3c_controller_write_non_blocking
 ****************************************************************************//**
 *
 * Start a non-blocking write as controller using descriptor-supplied
 * target addressing and flags.
 * This function loads the TX FIFO with data and configures the I³C interrupts
 * to handle the rest of the transfer in the driver ISR.
 *
 * The callback set in \ref i3c_register_callback will be called when:
 * - Data is loaded into the TX FIFO and transmitted to the target
 * - An error occurs (e.g., NACK from target, bus error, etc.)
 *
 * \note
 * The caller retains ownership of \ref i3c_transfer_t.buf. The buffer must
 * remain allocated, 32-bit aligned when required by platform/FIFO access path,
 * and not be
 * modified until the transfer completes (callback/status) or is aborted.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param xfer
 * Unified transfer descriptor. \ref i3c_transfer_t.direction shall be
 * \ref I3C_TRANSFER_WRITE.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_write_non_blocking(i3c_instance_en id, i3c_transfer_t *xfer);

/*******************************************************************************
 *             Function Name: i3c_controller_read_non_blocking
 ****************************************************************************//**
 *
 * Start a non-blocking read as controller using descriptor-supplied
 * target addressing and flags.
 * This function configures the I³C interrupts to handle the transfer in the driver ISR.
 *
 * The callback set in \ref i3c_register_callback will be called when:
 * - All data has been received and written into the passed buffer
 * - An error occurs
 *
 * \note
 * The caller retains ownership of \ref i3c_transfer_t.buf. The buffer must
 * remain allocated, writable, and 32-bit aligned when required by
 * platform/FIFO access path until transfer completion (callback/status)
 * or explicit abort.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param xfer
 * Unified transfer descriptor. \ref i3c_transfer_t.direction shall be
 * \ref I3C_TRANSFER_READ.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_read_non_blocking(i3c_instance_en id, i3c_transfer_t *xfer);

/*******************************************************************************
 *           Function Name: i3c_controller_enable_ibi
 ****************************************************************************//**
 *
 * Configures IBI handling for the target device selected using
 * \ref i3c_controller_set_target_device_by_addr or \ref i3c_controller_set_target_device_by_id.
 * Enables IBI and sets mandatory byte requirement.
 * IBI payload (if present) is processed via the registered IBI handler.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param ibi_cfg
 * Pointer to IBI configuration structure.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_enable_ibi(i3c_instance_en id, i3c_ibi_config_t *ibi_cfg);

/*******************************************************************************
 *           Function Name: i3c_controller_read_ibi_data
 ****************************************************************************//**
 *
 * Read IBI data from controller buffer.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param buffer
 * Buffer to store IBI data.
 *
 * \param data_length
 * Pointer to store data length.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_read_ibi_data(i3c_instance_en id, uint8_t *buffer,
                                           uint16_t *data_length);

/*******************************************************************************
 *           Function Name: i3c_controller_config_hot_join
 ****************************************************************************//**
 *
 * Configure hot join functionality for controller.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param enable_hot_join
 * Enable or disable hot join.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_config_hot_join(i3c_instance_en id, bool enable_hot_join);

/*******************************************************************************
 *           Function Name: i3c_controller_process_hot_join_req
 ****************************************************************************//**
 *
 * Process hot join request from target device.
 *
 * \param id
 * I³C Instance ID.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_process_hot_join_req(i3c_instance_en id);

/*******************************************************************************
 *     Function Name: i3c_controller_process_hot_join_and_enumerate
 ****************************************************************************//**
 *
 * Process Hot-Join request and perform automatic enumeration helper flow.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param discovered_devices
 * Optional output array for newly discovered devices.
 *
 * \param discovered_count
 * Input: output array capacity. Output: number of devices discovered.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or failure.
 *
 *******************************************************************************/
i3c_status_en i3c_controller_process_hot_join_and_enumerate(i3c_instance_en id,
                                                             i3c_device_t *discovered_devices,
                                                             uint8_t *discovered_count);

/*******************************************************************************
*                             HAL Layer: Target APIs
*******************************************************************************/

/*******************************************************************************
 *           Function Name: i3c_target_set_config
 ****************************************************************************//**
 *
 * Initializes the I³C target configuration such as static address, vendor ID,
 * part ID, and max read/write length. Must be called before target enable.
 * This information is used during DAA or SETDASA operations by the controller.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param cfg
 * Pointer to target device configuration structure.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_target_set_config(i3c_instance_en id, i3c_target_config_t *cfg);

/*******************************************************************************
 *        Function Name: i3c_target_prep_controller_write
 ****************************************************************************//**
 *
 * Prepares the target to receive data from the controller by assigning the
 * buffer where incoming data will be stored.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param buf
 * Pointer to buffer where the received data should be stored.
 *
 * \param size
 * Size of the buffer in bytes.
 * Must be <= \ref I3C_MAX_TRANSFER_SIZE_BYTES.
 *
 * \note
 * Align \p buf to 32-bit boundary when platform/FIFO access path requires
 * word-aligned accesses.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_target_prep_controller_write(i3c_instance_en id, uint8_t *buf, uint32_t size);

/*******************************************************************************
 *        Function Name: i3c_target_prep_controller_read
 ****************************************************************************//**
 *
 * Prepares the target with data to be sent when the controller initiates
 * a read operation. The data in the buffer will be transmitted to the
 * controller upon request.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param buf
 * Pointer to buffer containing data to send to the controller.
 *
 * \param size
 * Number of bytes to send from the buffer.
 * Must be <= \ref I3C_MAX_TRANSFER_SIZE_BYTES.
 *
 * \note
 * Align \p buf to 32-bit boundary when platform/FIFO access path requires
 * word-aligned accesses.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_target_prep_controller_read(i3c_instance_en id, uint8_t *buf, uint32_t size);

/*******************************************************************************
 *           Function Name: i3c_target_raise_ibi_sir
 ****************************************************************************//**
 *
 * Used by an I³C target to raise an In-Band Interrupt (IBI) with SIR payload.
 * The controller must have previously enabled IBI for this request to succeed.
 * Data in the provided config will be transmitted as part of the IBI request.
 *
 * \param id
 * I³C Instance ID (in target mode).
 *
 * \param xfer
 * Pointer to SIR transfer configuration structure.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_target_raise_ibi_sir(i3c_instance_en id, i3c_sir_config_t *xfer);

/*******************************************************************************
 *       Function Name: i3c_target_get_ibi_sir_response
 ****************************************************************************//**
 *
 * Retrieves the response status of the previously sent IBI SIR by the target.
 * This can indicate if the controller accepted or rejected the IBI request.
 * Should be called after initiating an IBI using \ref i3c_target_raise_ibi_sir.
 * Useful for error recovery or retry logic in the target firmware.
 *
 * \param id
 * I³C Instance ID (in target mode).
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
*******************************************************************************/
i3c_status_en i3c_target_get_ibi_sir_response(i3c_instance_en id);

/*******************************************************************************
 *           Function Name: i3c_target_raise_master_request
 ****************************************************************************//**
 *
 * Used by an I3C secondary controller (target mode) to generate a Master
 * Request (MR) and request bus ownership from the active controller.
 * Callback subscribers can observe \ref I3C_EVENT_MR_RESPONSE to track result.
 *
 * \param id
 * I3C Instance ID (in target mode).
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_target_raise_master_request(i3c_instance_en id);

/*******************************************************************************
 *     Function Name: i3c_target_get_master_request_response
 ****************************************************************************//**
 *
 * Retrieves the response status of a previously raised Master Request (MR).
 * Should be called after \ref i3c_target_raise_master_request.
 *
 * \param id
 * I3C Instance ID (in target mode).
 *
 * \return \ref i3c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i3c_status_en i3c_target_get_master_request_response(i3c_instance_en id);

/*******************************************************************************
 *           Function Name: i3c_target_config_hot_join
 ****************************************************************************//**
 *
 * Configure hot join functionality for target device.
 *
 * \param id
 * I³C Instance ID.
 *
 * \param enable
 * Enable or disable hot join.
 *
 * \return \ref i3c_status_en
 * Status code indicating success or failure.
 *
 *******************************************************************************/
i3c_status_en i3c_target_config_hot_join(i3c_instance_en id, bool enable);

/** \} group_i3c_functions */
/** \} group_i3c_driver */

#ifdef __cplusplus
}
#endif

#endif /* I3C_H */
