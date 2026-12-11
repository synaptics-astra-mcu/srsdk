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

#ifndef I2C_DRIVER_H
#define I2C_DRIVER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "clk.h"
#include "i2c_registers.h"    /* Hardware register definitions for I²C */
#include "syna_device.h"

/***************************************************************************//**
* \defgroup group_i2c_driver I2C
* \ingroup  api_ref
* \{
*
* The I²C driver provides a high-level, easy-to-use API for configuring and
* operating the I²C hardware block on Synaptics MCUs
* It supports both Controller (formerly “Master”) and
* Target (formerly “Slave”) roles, in blocking and non-blocking modes,
* with full control over timing, addressing, and error handling.
*
* \section group_i2c_features Key Features
* - Controller & Target roles
* - 7-bit & 10-bit addressing, General-Call support
* - Standard (100 kHz), Fast (400 kHz), Fast-Plus (1 MHz)
* - Automatic bus-recovery on stuck SDA
* - Comprehensive interrupt control in the driver
* - Blocking and interrupt-driven transfer APIs with user callbacks
* - Detailed status and error reporting, including TX_ABRT source flags
*
* \section group_i2c_api_organization API Organization
* - Initialization / Deinitialization
*       - i2c_init(), i2c_deinit()
* - Role Configuration
*       - i2c_controller_set_config()
* - Transfer
*       - Blocking:     i2c_controller_write_blocking(),i2c_controller_read_blocking()
*       - Non-blocking: i2c_controller_write_non_blocking(), i2c_controller_read_non_blocking()
*                       i2c_target_prep_controller_write(),i2c_target_prep_controller_read()
*       - Abort:        i2c_controller_abort(),i2c_target_abort()
* - Control Operations
*       - i2c_enable(), i2c_disable()
* - Status & Error Handling
*       - i2c_register_callback()
*
* \section group_i2c_usage Typical Usage
* 1. Configure the I2C-related pins using the pinmux driver (e.g., set SDA/SCL to I2C function).
* 2. Call i2c_init() to reset the block and enable its clock.
* 3. Configure timing and addressing via i2c_controller_set_config(), i2c_target_set_config()
* 4. Register a callback for non-blocking transfers.
* 5. Enable the I²C block with i2c_enable().
* 6. Perform transfers via blocking or non-blocking APIs.
* 7. When finished, disable the block via i2c_disable() and call i2c_deinit().
*
* \subsection i2c_init I2C Initialization and Pinmux Configuration
* This snippet handles the initialization of I2C modules (Controller 0, Controller 1, and Target)
* and configures the corresponding pinmux settings based on enabled configuration macros.
* \snippet snippets/i2c_snippet.c I2C_INIT
*
* \subsection i2c_enable I2C Enable
* This snippet enables the required I2C controllers and targets after pinmux configuration.
* \snippet snippets/i2c_snippet.c I2C_ENABLE
*
* \subsection i2c_controller_set_config Controller Configuration
* This snippet shows how to define a structure to configure the I2C controller.
* \snippet snippets/i2c_snippet.c I2C_CONTROLLER_CONFIG
*
* \subsection i2c_target_set_config Target Configuration
* This snippet demonstrates how to define a structure for configuring the I2C target.
* \snippet snippets/i2c_snippet.c I2C_TARGET_CONFIG
*
* \subsection i2c_controller_set_target_address Setting Target Address
* This snippet demonstrates how to set and retrieve the I2C controller's target address.
* \snippet snippets/i2c_snippet.c I2C_SET_TARGET_ADDR
*
* \subsection i2c_block Blocking Controller Write and Read
* This snippet shows how to perform blocking write and read operations.
* \snippet snippets/i2c_snippet.c I2C_BLK_WRITE
*
* \subsection i2c_non_block Non-Blocking Controller Write and Read
* This snippet shows how to perform non-blocking write and read operations.
* \snippet snippets/i2c_snippet.c I2C_NON_BLOCK
*
* \subsection i2c_target_non_block Non-Blocking Target Read
* This snippet shows how to perform non-blocking read operation.
* \snippet snippets/i2c_snippet.c I2C_TARGET_READ
*
* \subsection i2c_target_non_block Non-Blocking Target Write
* This snippet shows how to perform non-blocking write operation.
* \snippet snippets/i2c_snippet.c I2C_TARGET_WRITE
*
* \subsection i2c_callback Callback Handler
* This callback function is registered with the I2C driver and gets invoked
* asynchronously when an I2C event occurs. The function handles events such as
* transmission completion, reception, or error conditions.
* \snippet snippets/i2c_snippet.c CALLBACK_HANDLER
*
* \subsection i2c_disable I2C Disable
* This snippet disables the required I2C controllers and targets.
* \snippet snippets/i2c_snippet.c I2C_DISABLE
*
* \note
* For complete register listings and detailed descriptions, refer to the
* Technical Reference Manual of your device.
*
*/

/*******************************************************************************
 *                              Enumerations
 *******************************************************************************/
/**
* \defgroup group_i2c_enums Enumerated Types
* \ingroup group_i2c_driver
* \{
* \brief Enumerated types for I2C driver
*/

/**
 * \brief I²C bus speed configuration.
 *
 * This enumeration defines user-selectable bus speed configurations
 * for initializing the I²C hardware.
 */
typedef enum {
    I2C_SPEED_STANDARD = 1,  /**< 100 kHz */
    I2C_SPEED_FAST,          /**< 400 kHz */
    I2C_SPEED_FAST_PLUS      /**< 1000 kHz */
} i2c_speed_en;

/**
 * \brief I²C transfer direction.
 *
 * This enumeration specifies the direction of an I²C transfer operation,
 * used to distinguish between read and write transfers.
 */
typedef enum
{
    I2C_TRANSFER_WRITE  = 0,    /**< Controller sends data to the target */
    I2C_TRANSFER_READ   = 1,    /**< Controller reads data from the target */
} i2c_transfer_dir_en;

/**
 * \brief I²C driver return status codes.
 *
 * This enumeration defines the various return codes used by the I²C driver
 * to indicate operation results and specific error conditions.
 */
typedef enum
{
    /* I2C Driver */
    I2C_OK                     = 0,  /**< Operation completed successfully */
    I2C_ERROR                  = 1,  /**< General error */
    I2C_ERROR_BUSY             = 2,  /**< Bus or driver is busy */
    I2C_ERROR_TIMEOUT          = 3,  /**< Operation timed out */
    I2C_ERROR_UNSUPPORTED      = 4,  /**< Operation not supported on this instance */
    I2C_ERROR_PARAMETER        = 5,  /**< Invalid parameter provided */
    I2C_ERROR_SPECIFIC         = 6,  /**< Hardware/driver-specific error */
    I2C_ERROR_NACK             = 7,  /**< Target did not acknowledge transfer */
    I2C_ERROR_SDA_STUCK        = 8,  /**< SDA Stuck Error */
    I2C_ERROR_ARBITRATION_LOST = 9,  /**< Arbitration lost during transfer */
    I2C_ERROR_TX_FLUSHED       = 10  /**< TX FIFO flushed before all data was transmitted */
} i2c_status_en;

/**
 * \brief I²C operation modes.
 *
 * This enumeration defines whether the device operates as a controller or target
 * in I²C communication.
 */
typedef enum {
    I2C_MODE_CONTROLLER = 0,  /**< Controller (formerly “master”) */
    I2C_MODE_TARGET           /**< Target (formerly “slave”)  */
} i2c_mode_en;

/**
 * \brief I2C mode capability bitmask values.
 *
 * These flags describe which operating roles a given I2C instance supports.
 * An instance may support controller mode, target mode, or both.
 */
typedef enum {
    I2C_SUPPORTED_MODE_CONTROLLER = (1U << 0),  /**< Instance supports controller mode */
    I2C_SUPPORTED_MODE_TARGET     = (1U << 1)   /**< Instance supports target mode */
} i2c_supported_mode_en;

/**
 * \brief I²C callback event types.
 *
 * This enumeration defines the events that can be reported to the application
 * through a callback mechanism when using the I²C driver in asynchronous mode.
 */
typedef enum {
    I2C_EVENT_WRITE_COMPLETE,           /**< Controller write completed or target received full data */
    I2C_EVENT_READ_COMPLETE,            /**< Controller read completed or target sent all data */
    I2C_EVENT_BUS_ERROR,                /**< Arbitration lost or illegal START/STOP detected */
    I2C_EVENT_ABORT,                    /**< Transfer aborted due to error or explicit stop */
    I2C_EVENT_STOP_DET,                 /**< STOP condition detected on the I2C bus */
    I2C_EVENT_WRITE_IN_TX_FIFO,         /**< TX FIFO has been filled */
    I2C_EVENT_TX_OVERFLOW,              /**< FIFO overflow while writing data (TX FIFO full) */
    I2C_EVENT_RX_OVERFLOW,              /**< FIFO overflow while receiving data (RX FIFO full) */
    I2C_EVENT_RX_UNDERFLOW,             /**< FIFO underflow while receiving data (RX FIFO empty) */
    I2C_EVENT_ERROR                     /**< Generic/unclassified error occurred */
} i2c_event_en;

/**
* \brief Status codes for a non-blocking I²C transfer.
*
* This is returned by \c i2c_get_controller_transfer_status() and
* i2c_get_target_transfer_status().
* These let the application know where in the transfer lifecycle the driver is.
*/
typedef enum {
    I2C_TRANSFER_STATUS_IDLE = 0,      /**< No transfer is active. */
    I2C_TRANSFER_STATUS_IN_PROGRESS,   /**< Transfer is currently ongoing. */
    I2C_TRANSFER_STATUS_COMPLETE,      /**< Transfer completed successfully. */
    I2C_TRANSFER_STATUS_ABORTED,       /**< Transfer was aborted by the user. */
    I2C_TRANSFER_STATUS_ERROR,         /**< Transfer failed due to an error. */
    I2C_TRANSFER_INVALID_ID            /**< Transfer failed due to invalid id. */
} i2c_transfer_status_en;

/** \} group_i2c_enums */

/*******************************************************************************
 *                                  Type Definitions
 *******************************************************************************/
/**
* \defgroup group_i2c_data_structures Data Structures
* \ingroup group_i2c_driver
* \{
* \brief Data structures for I2C driver
*/

/**
* \brief I²C event callback.
*
* This callback is invoked on transfer-completion, error, or target events.
*
* \param id
* I²C Instance ID.
* \param event
* Event code (see \ref i2c_event_en).
* \param user_data
* Pointer to the user_data
*/
typedef void (*i2c_event_cb_t)(i2c_instance_en id, i2c_event_en event, void *user_data);

/**
* \brief I²C controller configuration structure.
*
* Configures mode, addressing, bus timing, and special features.
*/
typedef struct {
    bool          ten_bit_addr;            /**< true = 10-bit addressing */
    i2c_speed_en  speed;                   /**< Bus speed */
    bool          enable_bus_clear;        /**< Enable bus clear */
    bool          clear_stuck_sda;         /**< If SDA is detected as stuck automatically try and recover */
    uint32_t      scl_stuck_timeout_ms;    /**< SCL stuck-low timeout (loop count), set to 0 if not desired */
    uint32_t      sda_stuck_timeout_ms;    /**< SDA stuck-low timeout (loop count), set to 0 if not desired */
} i2c_controller_config_t;

/**
 * \brief I²C target configuration structure.
 *
 * Configures mode, addressing, bus timing, and special features.
 */
 typedef struct {
    bool          ten_bit_addr;           /**< true = 10-bit addressing */
    i2c_speed_en  speed;                  /**< Bus speed */
    uint32_t      target_address;         /**< Address of this device (7- or 10-bit) */
    bool          general_call_response;  /**< Respond to general calls */
    uint32_t      scl_stuck_timeout_ms;   /**< SCL stuck-low timeout (loop count), set to 0 if not desired */
    uint32_t      sda_stuck_timeout_ms;   /**< SDA stuck-low timeout (loop count), set to 0 if not desired */
} i2c_target_config_t;

/**
* \brief Blocking transfer configuration.
*
* Used to configure blocking I²C transfers with timeout and control flags.
*/
typedef struct {
    uint8_t        *buf;       /**< buffer to store either read or write data */
    uint32_t       size;       /**< Number of bytes to transfer */
    uint32_t       timeout;    /**< Timeout in loop count */
    bool           send_stop;  /**< Issue STOP (controller) or final response (target) */
} i2c_blocking_config_t;

/**
* \brief Non-blocking transfer configuration.
*
* Used to configure non-blocking I²C transfers.
*/
typedef struct {
    uint8_t        *buf;        /**< buffer to store either read or write data */
    uint32_t       size;        /**< size of the data to be written by controller or send to target */
    bool           send_stop;   /**< Issue STOP (controller) or final response (target) */
} i2c_nonblocking_config_t;

/** \} group_i2c_data_structures */

/*******************************************************************************
 *                             Function Prototypes
 *******************************************************************************/

/**
* \defgroup group_i2c_functions General Functions
* \ingroup group_i2c_driver
* \{
* \brief General functions for I2C driver
*/

/*******************************************************************************
*                           Function Name: i2c_init
****************************************************************************//**
*
* Initialize the I²C peripheral for the given instance.
* Must be called before any other I²C driver functions.
* Reset block to default state and enables clock to I²C peripheral registers interface.
*
* \param id
* I²C Instance ID.
*
* \return \ref i2c_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
INIT_CODE i2c_status_en i2c_init(i2c_instance_en id);

/*******************************************************************************
*                          Function Name: i2c_deinit
****************************************************************************//**
*
* Reset context structure and hardware registers to default state, disable interrupts,
* disable the I²C peripheral, and disable clock to I²C peripheral registers interface.
*
* \param id
* I²C Instance ID.
*
* \return \ref i2c_status_en.
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
INIT_CODE i2c_status_en i2c_deinit(i2c_instance_en id);

/*******************************************************************************
*                 Function Name: i2c_controller_set_config
****************************************************************************//**
*
* Configure the I²C peripheral for controller mode, formerly known as "master" mode.
* This includes configuring the following parameters:
* - Addressing mode (7-bit or 10-bit)
* - Bus speed (standard, fast, or high-speed)
* - Enable SDA recovery (if SDA is stuck low hardware will attempt to recover)
* - Set stuck low timers for SCL and SDA lines (if not required, set to 0)
*
* \param id
* I²C instance identifier.
*
* \param cfg
* Pointer to configuration struct.
*
* \return \ref i2c_status_en
* Status code indicating success or the reason for failure.
*
 *******************************************************************************/
i2c_status_en i2c_controller_set_config(i2c_instance_en id, i2c_controller_config_t *cfg);

/*******************************************************************************
*                     Function Name: i2c_controller_get_config
****************************************************************************//**
*
* Retrieve the current configuration of the I²C peripheral configured in controller mode.
*
* \param id
* I²C instance identifier.
*
* \param cfg
* Pointer to structure to receive current configuration.
*
* \return \ref i2c_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
i2c_status_en i2c_controller_get_config(i2c_instance_en id, i2c_controller_config_t *cfg);

/*******************************************************************************
*              Function Name: i2c_controller_set_target_address
****************************************************************************//**
*
* In Controller mode set the 7 or 10-bit address of the Target device.
* Must be called while the block is disabled.
*
* \param id
* I²C Instance ID.
*
* \param address
* 7- or 10-bit target address.
*
* \return \ref i2c_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
i2c_status_en i2c_controller_set_target_address(i2c_instance_en id, uint32_t address);

/*******************************************************************************
*              Function Name: i2c_controller_get_target_address
****************************************************************************//**
*
* Get the 7- or 10-bit Target address currently configured in Controller mode.
* Must be called while the block is disabled.
*
* \param id
* I²C Instance ID.
*
* \param tar_addr
* Pointer to a variable that receives the current Target address.
*
* \return \ref i2c_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
i2c_status_en i2c_controller_get_target_address(i2c_instance_en id, uint32_t *tar_addr);

/*******************************************************************************
*                           Function Name: i2c_enable
****************************************************************************//**
*
* Enable the I²C peripheral. After enabling, configuration cannot be changed,
* nor can the target address be changed until the block is disabled again.
*
* \param id
* I²C Instance ID.
*
*******************************************************************************/
i2c_status_en i2c_enable(i2c_instance_en id);

/*******************************************************************************
 *                          Function Name: i2c_disable
 ****************************************************************************//**
 *
 * Disable the I²C peripheral. Masks and clears all interrupts.
 *
 * \param id
 * I²C Instance ID.
 *
 *******************************************************************************/
i2c_status_en i2c_disable(i2c_instance_en id);

/*******************************************************************************
 *                   Function Name: i2c_register_callback
 ****************************************************************************//**
 *
 * Register a callback. A majority of I²C block logic is handled in the driver ISR.
 * This callback will be called on various events such as:
 * - Non-blocking transfer complete (read or write)
 * - General call detected (target mode)
 * - Write started (target mode)
 * - Read request (target mode)
 * - Transmitter Abort
 * - SCL Stuck Low Timeout
 *
 * \note
 * That the callback can be called at anytime after the I²C block is enabled,
 * Especially in target mode if the controller sends a read request, start writing data, or general call.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param cb
 * User callback function.
 *
 *******************************************************************************/
i2c_status_en i2c_register_callback(i2c_instance_en id, i2c_event_cb_t cb, void *user_data);

/*******************************************************************************
 *              Function Name: i2c_controller_write_blocking
 ****************************************************************************//**
 *
 * Perform a blocking write as controller to the target with the address set in
 * \ref i2c_controller_set_target_address.
 * This function blocks until:
 * - All data is loaded into the TX FIFO (configurable via xfer.block_all)
 * - All data is sent and acknowledged by the target (configurable via xfer.block_all)
 * - Timeout occurs
 * - An error occurs (e.g., NACK from target, bus error, etc.)
 *
 * If this transfer should not end with a STOP condition, set xfer.send_stop to false.
 * This will force the next transfer to use a RESTART condition instead of a Start.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param xfer
 * Blocking transfer configuration.
 *
 * \return \ref i2c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i2c_status_en i2c_controller_write_blocking(i2c_instance_en id,
                                          i2c_blocking_config_t *xfer);

/*******************************************************************************
 *               Function Name: i2c_controller_read_blocking
 ****************************************************************************//**
 *
 * Perform a blocking read as controller to the target with the address set in
 * \ref i2c_controller_set_target_address.
 *
 * This function blocks until:
 * - All data has been recieved and written into passed buffer
 * - Timeout occurs
 * - An error occurs
 *
 * If this transfer should not end with a STOP condition, set xfer.send_stop to false.
 * This will force the next transfer to use a RESTART condition instead of a Start.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param xfer
 * Blocking transfer configuration.
 *
 * \return \ref i2c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i2c_status_en i2c_controller_read_blocking(i2c_instance_en id,
                                         i2c_blocking_config_t *xfer);

/*******************************************************************************
 *              Function Name: i2c_controller_write_non_blocking
 ****************************************************************************//**
 *
 * Start a non-blocking write as controller to the target with the address set in
 * \ref i2c_controller_set_target_address.
 * This function loads the TX FIFO with data and configures the the I²C interrupts
 * to handle the rest of the transfer in the driver ISR.
 *
 * The callback set in \ref i2c_register_callback will be called when:
 * - All data is loaded into the TX FIFO (configurable via xfer.block_all)
 * - All data is sent and acknowledged by the target (configurable via xfer.block_all)
 * - An error occurs (e.g., NACK from target, bus error, etc.)
 *
 * \param id
 * I²C Instance ID.
 *
 * \param xfer
 * Non-blocking transfer configuration.
 *
 * \return \ref i2c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
 i2c_status_en i2c_controller_write_non_blocking(i2c_instance_en id,
                                 i2c_nonblocking_config_t *xfer);

/*******************************************************************************
 *             Function Name: i2c_controller_read_non_blocking
 ****************************************************************************//**
 *
 * Start a non-blocking read as controller to the target with the address set in
 * \ref i2c_controller_set_target_address.
 * This function configures the I²C interrupts to handle the transfer in the driver ISR.
 *
 * The callback set in \ref i2c_register_callback will be called when:
 * - All data has been received and written into the passed buffer
 * - An error occurs
 *
 * \param id
 * I²C Instance ID.
 *
 * \param xfer
 * Non-blocking transfer configuration.
 *
 * \return \ref i2c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
 i2c_status_en i2c_controller_read_non_blocking(i2c_instance_en id,
                                 i2c_nonblocking_config_t *xfer);

/*******************************************************************************
 *                     Function Name: i2c_controller_abort
 ****************************************************************************//**
 *
 * Abort an ongoing controller transfer. Issues STOP and clears FIFOs.
 *
 * \param id
 * I²C Instance ID.
 *
 * \return i2c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
 i2c_status_en i2c_controller_abort(i2c_instance_en id);

/*******************************************************************************
 *             Function Name: i2c_controller_get_transfer_count
 ****************************************************************************//**
 *
 * Returns the number of bytes transferred since last call to a non-blocking
 * read or write function.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param count
 * Pointer to a variable where the function will store the number of bytes
 * transferred since the last non-blocking operation
 *
 * \return i2c_status_en
 * Status code indicating success or the reason for failure.
 *
*******************************************************************************/
 i2c_status_en i2c_controller_get_transfer_count(i2c_instance_en id, uint32_t *count);

 /*******************************************************************************
 *             Function Name: i2c_controller_get_transfer_status
 ****************************************************************************//**
 *
 * Returns the status of the ongoing non-blocking read or write transfer.
 *
 * \param id
 * I²C Instance ID.
 *
 * \return \ref i2c_transfer_status_en - Status:
 * - TRANSFER_STATUS_IDLE
 * - TRANSFER_STATUS_IN_PROGRESS
 * - TRANSFER_STATUS_COMPLETE
 * - TRANSFER_STATUS_ABORTED
 * - TRANSFER_STATUS_ERROR
 *
 *******************************************************************************/
 i2c_transfer_status_en i2c_controller_get_transfer_status(i2c_instance_en id);

 /*******************************************************************************
 *                  Function Name: i2c_target_set_config
 ****************************************************************************//**
 *
 * Configure the I²C peripheral for target mode, formerly known as "slave" mode.
 * This includes configuring the following parameters:
 *  - Addressing mode (7-bit or 10-bit)
 *  - Controller Address (formerly known as "slave address"), the addres of this device.
 *  - Bus speed (standard, fast, or high-speed)
 *  - Enable general call response (if target should respond to general calls)
 *  - Set stuck low timers for SCL and SDA lines (if not required, set to 0)
 *
 * \param id
 *  I²C instance identifier.
 *
 * \param cfg
 * Pointer to configuration struct.
 *
 * \return \ref i2c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
 i2c_status_en i2c_target_set_config(i2c_instance_en id, i2c_target_config_t *cfg);

 /*******************************************************************************
  *                   Function Name: i2c_target_get_config
  ****************************************************************************//**
  *
  * Retrieve the current configuration of the I²C peripheral configured in target mode.
  *
  * \param id
  * I²C Instance ID.
  *
  * \param cfg
  * Pointer to structure to receive current configuration.
  *
  * \return \ref i2c_status_en
  * Status code indicating success or the reason for failure.
  *
  *******************************************************************************/
 i2c_status_en i2c_target_get_config(i2c_instance_en id, i2c_target_config_t *cfg);

 /*******************************************************************************
 *                Function Name: i2c_target_get_transfer_count
 ****************************************************************************//**
 *
 * Returns the number of bytes transferred since last call to a non-blocking
 * read or write funciton.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param count
 * Pointer to a variable where the function will store the number of bytes
 * transferred since the last non-blocking operation.
 *
 * \return i2c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i2c_status_en i2c_target_get_transfer_count(i2c_instance_en id, uint32_t *count);

/*******************************************************************************
 *                     Function Name: i2c_target_abort
 ****************************************************************************//**
 *
 * Abort an ongoing target transfer. Issues STOP and clears FIFOs.
 *
 * \param id
 * I²C Instance ID.
 *
 * \return i2c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
 i2c_status_en i2c_target_abort(i2c_instance_en id);

 /*******************************************************************************
 *                     Function Name: i2c_target_get_transfer_status
 ****************************************************************************//**
 *
 * Get the status of an ongoing non-blocking I2C transfer.
 *
 * \param id I2C instance identifier (e.g., I2C2)
 *
 * \return Transfer status of type \ref i2c_transfer_status_en. Possible return values:
 * - I2C_TRANSFER_STATUS_IN_PROGRESS : Transfer is still ongoing
 * - I2C_TRANSFER_STATUS_COMPLETE    : Transfer completed successfully
 * - I2C_TRANSFER_STATUS_ABORTED     : Transfer was aborted
 * - I2C_TRANSFER_STATUS_ERROR       : Transfer encountered an error
 *
 *******************************************************************************/
 i2c_transfer_status_en i2c_target_get_transfer_status(i2c_instance_en id);

 /*******************************************************************************
 *              Function Name: i2c_target_prep_controller_write
 ****************************************************************************//**
 *
 * Prepare target to receive a write from controller. If there is already data
 * in the RX FIFO, it will first load that data into the provided buffer. The rest
 * of the data will be received in the driver ISR.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param buf
 * Buffer for incoming data.
 *
 * \param size
 * Number of bytes expected.
 *
 * \return \ref i2c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i2c_status_en i2c_target_prep_controller_write(i2c_instance_en id,
                                                uint8_t *buf,
                                                uint32_t size);

/*******************************************************************************
 *               Function Name: i2c_target_prep_controller_read
 ****************************************************************************//**
 *
 * Prepare target to send data to the controller, by writing data to the TX FIFO,
 * and configuring interrupts to load more data if required.
 * This could be called after a read request from the controller.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param buf
 * Data to send.
 *
* \param size
 * Number of bytes to send.
 *
 * \return \ref i2c_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
i2c_status_en i2c_target_prep_controller_read(i2c_instance_en id,
                                               uint8_t *buf,
                                               uint32_t size);

 /*******************************************************************************
 *            Function Name: i2c_s_get_standard_speed_high_low_count
 ****************************************************************************//**
 *
 * Retrieves the Standard-mode SCL low and high counts from the I²C registers.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param ss_low_count
 * Pointer to a variable that will receive the Standard-mode SCL low count value.
 *
 * \param ss_high_count
 * Pointer to a variable that will receive the Standard-mode SCL high count value.
 *
 * \return \ref i2c_status_en - Status:
 * - I2C_OK               : Counts retrieved successfully.
 * - I2C_ERROR_PARAMETER  : Invalid I²C instance or NULL pointer(s).
 *
 *******************************************************************************/
i2c_status_en i2c_s_get_standard_speed_high_low_count(i2c_instance_en id,
                                                      uint32_t *ss_low_count,
                                                      uint32_t *ss_high_count);

 /*******************************************************************************
 *               Function Name: i2c_s_get_fast_speed_high_low_count
 ****************************************************************************//**
 *
 * Retrieves the Fast-mode SCL low and high counts from the I²C registers.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param fs_low_count
 * Pointer to a variable that will receive the Fast-mode SCL low count value.
 *
 * \param fs_high_count
 * Pointer to a variable that will receive the Fast-mode SCL high count value.
 *
 * \return \ref i2c_status_en - Status:
 * - I2C_OK               : Counts retrieved successfully.
 * - I2C_ERROR_PARAMETER  : Invalid I²C instance or NULL pointer(s).
 *
 *******************************************************************************/
i2c_status_en i2c_s_get_fast_speed_high_low_count(i2c_instance_en id,
                                                  uint32_t *fs_low_count,
                                                  uint32_t *fs_high_count);

 /*******************************************************************************
 *                  Function Name: i2c_s_get_sda_hold_config
 ****************************************************************************//**
 *
 * Retrieves the SDA RX and TX hold times from the I²C registers.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param sda_hold_time_rx
 * Pointer to a variable that will receive the SDA RX hold time value.
 *
 * \param sda_hold_time_tx
 * Pointer to a variable that will receive the SDA TX hold time value.
 *
 * \return \ref i2c_status_en - Status:
 * - I2C_OK               : Hold times retrieved successfully.
 * - I2C_ERROR_PARAMETER  : Invalid I²C instance or NULL pointer(s).
 *
 *******************************************************************************/
i2c_status_en i2c_s_get_sda_hold_config(i2c_instance_en id,
                                        uint32_t *sda_hold_time_rx,
                                        uint32_t *sda_hold_time_tx);

 /*******************************************************************************
 *             Function Name: i2c_s_set_standard_speed_high_low_count
 ****************************************************************************//**
 *
 * Sets the I²C Standard-mode SCL low and high counts to the specified values.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param ss_low_count
 * Standard-mode SCL low count value to program.
 *
 * \param ss_high_count
 * Standard-mode SCL high count value to program.
 *
 * \return \ref i2c_status_en - Status:
 * - I2C_OK               : Configuration applied successfully.
 * - I2C_ERROR_PARAMETER  : Invalid I²C instance.
 *
 *******************************************************************************/
i2c_status_en i2c_s_set_standard_speed_high_low_count(i2c_instance_en id,
                                                      uint32_t ss_low_count,
                                                      uint32_t ss_high_count);

 /*******************************************************************************
 *             Function Name: i2c_s_set_fast_speed_high_low_count
 ****************************************************************************//**
 *
 * Sets the I²C Fast-mode SCL low and high counts to the specified values.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param fs_low_count
 * Fast-mode SCL low count value to program.
 *
 * \param fs_high_count
 * Fast-mode SCL high count value to program.
 *
 * \return \ref i2c_status_en - Status:
 * - I2C_OK               : Configuration applied successfully.
 * - I2C_ERROR_PARAMETER  : Invalid I²C instance.
 *
 *******************************************************************************/
i2c_status_en i2c_s_set_fast_speed_high_low_count(i2c_instance_en id,
                                                  uint32_t fs_low_count,
                                                  uint32_t fs_high_count);

 /*******************************************************************************
 *             Function Name: i2c_s_set_sda_hold_config
 ****************************************************************************//**
 *
 * Sets the I²C SDA RX and TX hold times to the specified values.
 *
 * \param id
 * I²C Instance ID.
 *
 * \param sda_hold_time_rx
 * SDA RX hold time value to program.
 *
 * \param sda_hold_time_tx
 * SDA TX hold time value to program.
 *
 * \return \ref i2c_status_en - Status:
 * - I2C_OK               : Configuration applied successfully.
 * - I2C_ERROR_PARAMETER  : Invalid I²C instance.
 *
 *******************************************************************************/
i2c_status_en i2c_s_set_sda_hold_config(i2c_instance_en id,
                                         uint32_t sda_hold_time_rx,
                                         uint32_t sda_hold_time_tx);

/*******************************************************************************
 *                       Function Name: i2c_suspend
 ****************************************************************************//**
 *
 * Save all critical I²C hardware registers, disable peripheral interrupts,
 * disable the I²C block, and gate the peripheral clock. Must be called before
 * entering a low-power sleep state. All active transfers must be completed or
 * aborted before calling this function.
 *
 * \param id
 * I²C Instance ID.
 *
 * \return \ref i2c_status_en - Status:
 * - I2C_OK               : Peripheral suspended successfully.
 * - I2C_ERROR_PARAMETER  : Invalid I²C instance identifier.
 * - I2C_ERROR_BUSY       : A transfer is currently in progress.
 *
 *******************************************************************************/
i2c_status_en i2c_suspend(i2c_instance_en id);

/*******************************************************************************
 *                       Function Name: i2c_resume
 ****************************************************************************//**
 *
 * Restore the I²C peripheral to the state it was in before \ref i2c_suspend was
 * called. Re-enables the peripheral clock, restores all saved configuration
 * registers, and re-enables the I²C block and its NVIC interrupt.
 *
 * \param id
 * I²C Instance ID.
 *
 * \return \ref i2c_status_en - Status:
 * - I2C_OK               : Peripheral resumed successfully.
 * - I2C_ERROR_PARAMETER  : Invalid I²C instance identifier.
 * - I2C_ERROR            : Instance was not previously suspended.
 *
 *******************************************************************************/
i2c_status_en i2c_resume(i2c_instance_en id);

/**  \} group_i2c_functions */
/** \} group_i2c_driver */

#ifdef __cplusplus
}
#endif

#endif /* I2C_DRIVER_H */
