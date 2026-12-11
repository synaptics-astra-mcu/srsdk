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


#ifndef DMA_H
#define DMA_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <stdint.h>
#include <stdbool.h>
#include "dma_registers.h"
#include "syna_device.h"
#include "FreeRTOS.h"
#include "semphr.h"

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/
#define DMA_DESCRIPTOR_BIT_COUNT            32
/***************************************************************************//**

* \defgroup group_dma_driver DMA
* \ingroup api_ref
* \addtogroup group_dma_driver
* \{
* Driver API for ARM CoreLink DMA Controller.
*
* The DMA is a high-performance Direct Memory Access controller that supports
* multiple independent channels with advanced features including 2D transfers,
* hardware triggering, and scatter-gather operations.
*
* Features:
* * Multiple DMA channels per controller instance
* * 1D and 2D memory transfer operations
* * Memory-to-memory, memory-to-peripheral, and peripheral-to-memory transfers
* * Hardware and software trigger support
* * Scatter-gather and linked list operations
* * Security and privilege level control
* * Interrupt-driven operation with per-channel callbacks
* * Automatic error recovery and detailed error reporting
* * FIFO depth optimization per channel
*
* \note
* DMA APIs are divided into two categories:
*
* - **High-level APIs**: These provide simplified interfaces for common DMA operations
* such as memory-to-memory copies and peripheral transfers. They are ideal for
* application-level development.
*
* - **Low-level APIs**: These provide granular control over the DMA hardware,
* allowing for fine-tuned configuration of descriptors, triggers, and advanced
* features. They are suitable for system-level programming and performance
* optimization.
*
* \warning
* Mixing high-level and low-level DMA APIs for the same channel is not
* recommended. Each has different expectations for channel state and
* resource management. Use only one model per channel to avoid undefined behavior.
*
********************************************************************************
* \section group_dma_configuration Configuration Considerations
********************************************************************************
* To initialize and use the DMA driver:
* -# Call ::dma_init to initialize the DMA controller instance.
* -# Request a channel using ::dma_channel_request or ::dma_request_specific_channel.
* -# Configure the transfer using ::dma_prepare_transfer. For more complex
* scatter-gather operations, create and link descriptors using
* ::dma_create_descriptor and ::dma_link_descriptors.
* -# Start the transfer using ::dma_start_transfer or ::dma_start_descriptor_chain.
* -# Monitor the transfer status using ::dma_get_status or by providing a callback
* in the channel configuration.
* -# Once the transfer is complete, release the channel using ::dma_free_channel.
*
* \subsubsection dma_init
* Initialize the DMA hardware and internal driver structures for the specified DMA instance.
* \snippet snippets/dma_snippet.c DMA_INIT
* \subsubsection dma_deinit
* Deinitializes the DMA hardware and releases any resources held by the driver
* for the specified DMA instance.
* \snippet snippets/dma_snippet.c DMA_DEINIT
* \subsubsection dma_prepare_transfer
* Configures a DMA channel for a specific transfer type. This includes setting
* source and destination addresses, transfer size, and other parameters.
* \snippet snippets/dma_snippet.c DMA_PREPARE_TRANSFER
*
* \subsubsection dma_start_transfer
* Initiates a DMA transfer on a pre-configured channel. This is a non-blocking
* call, and the transfer completion can be monitored via interrupts or polling.
* \snippet snippets/dma_snippet.c DMA_START_TRANSFER
*
* \subsubsection dma_create_descriptor
* Creates a DMA descriptor for use in scatter-gather operations. The descriptor
* contains the configuration for a single DMA transfer.
* \snippet snippets/dma_snippet.c DMA_CREATE_DESCRIPTOR
* \snippet snippets/dma_snippet.c DMA_CREATE_2D_DESCRIPTOR
*
* \subsubsection dma_link_descriptors
* Link the two created descriptors. Once the first descriptor is done execting,
* the descriptor 2 is fetched and run using the Linkaddr.
* \snippet snippets/dma_snippet.c DMA_LINK_DESCRIPTOR
*
* \subsubsection dma_start_descriptor_chain
* Starts execution of the descriptor chain by starting the first descriptor in the chain.
* \snippet snippets/dma_snippet.c DMA_START_CHAIN
********************************************************************************
* \defgroup group_dma_type_def Type Definitions
* \brief Type Definition for DMA driver.
* \defgroup group_dma_enums Enumerated Types
* \brief Enumerated types for DMA driver.
* \defgroup group_dma_data_structures Data Structures
* \brief Data Structures for DMA driver.
* \defgroup group_dma_functions Functions
* \brief Functions for DMA driver.
* \defgroup group_dma_cmd_linking Command Linking Support
* \brief Command Linking Support for DMA driver.
* \defgroup group_dma_template_configs Template Configuration
* \brief Template Configurations for DMA driver
*/

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

/**
 * \addtogroup group_dma_type_def
 * \{
 */
/**
 * \brief SOC-agnostic DMA peripheral trigger identifier
 *
 * This type should be defined by SOC-specific headers to map to actual
 * peripheral trigger identifiers (e.g., DMA_TRIGGER_UART0_RX, DMA_TRIGGER_I2C_M0_TX).
 */
typedef uint8_t dma_peripheral_trigger_t;
/**
 * \brief DMA event callback function type
 *
 * This callback function is invoked when DMA events occur on a channel.
 * The callback is executed in interrupt context, so it should be kept short
 * and avoid blocking operations.
 *
 * \param[in] instance    DMA controller instance identifier
 * \param[in] channel     Channel number that generated the event
 * \param[in] event       Event flags indicating what occurred (combination of dma_status_flags_en)
 * \param[in] user_data   User-provided data pointer passed during channel configuration
 *
 * \note This function is called from interrupt context. Keep processing minimal.
 */
typedef void (*dma_event_callback_t)(dma_instance_en instance, uint32_t channel, uint32_t event,
                                    void* user_data);


/**
 * \brief Handle to a DMA descriptor.
 *
 * Represents a pointer to a DMA descriptor in memory. This handle
 * is used to configure, link, and manage DMA descriptor chains for
 * advanced transfer operations.
 *
 * \note The descriptor must be allocated and aligned as per DMA
 *       hardware requirements (typically 32-byte alignment). The handle has
 *       to be assigned with a descriptor buffer.
 */
typedef uint32_t* dma_descriptor_handle_t;

/** \} group_dma_type_def */


/**
 * \addtogroup group_dma_enums
 * \{
 */

/**
 * \brief DMA instance state indicators.
 */
typedef enum {
    DMA_INSTANCE_INITIALIZED = 0,       /**< DMA instance is initialized */
    DMA_INSTANCE_NOT_INITIALIZED = 1    /**< DMA instance is not initialized */
} dma_state_en;

/**
 * \brief DMA transfer modes
 */
typedef enum {
    DMA_TRANSFER_MODE_1D = 0,        /**< 1D transfer mode */
    DMA_TRANSFER_MODE_2D = 1,        /**< 2D transfer mode */
} dma_transfer_mode_en;

/**
 * \brief DMA operation types (maps to hardware XTYPE/YTYPE fields)
 *
 * Controls how data is handled when source and destination dimensions differ.
 * Used for both X-direction (CH_CTRL.XTYPE) and Y-direction (CH_CTRL.YTYPE) operations.
 *
 * Operation behavior:
 * - Source smaller than destination: Determines how to handle extra space
 * - Source larger than destination: Determines how to handle excess data
 * - Equal sizes: CONTINUE is most efficient
 *
 * Examples (X-direction with src=100, dest=150):
 * - CONTINUE: Copy 100 elements, leave 50 undefined
 * - WRAP: Copy 100, then wrap and copy first 50 again
 * - FILL: Copy 100, then fill remaining 50 with FILLVAL
 * - DISABLE: No transfer (useful for Y-direction in 1D transfers)
 */
typedef enum {
    DMA_OP_DISABLE = 0,          /**< No data transfer (useful for 1D Y-direction) */
    DMA_OP_CONTINUE = 1,         /**< Continuous copy (most common, best performance) */
    DMA_OP_WRAP = 2,             /**< Wrap source data when destination is larger */
    DMA_OP_FILL = 3              /**< Fill remainder with FILLVAL when destination is larger */
} dma_operation_type_en;

/**
 * \brief DMA security attributes
 */
typedef enum {
    DMA_SECURITY_SECURE = 0,     /**< Secure access */
    DMA_SECURITY_NON_SECURE = 1  /**< Non-secure access */
} dma_security_en;

/**
 * \brief DMA privilege attributes
 */
typedef enum {
    DMA_PRIVILEGE_PRIVILEGED = 0,    /**< Privileged access */
    DMA_PRIVILEGE_UNPRIVILEGED = 1   /**< Unprivileged access */
} dma_privilege_en;

/**
 * \brief DMA transfer unit sizes (maps to hardware TRANSIZE field)
 *
 * Defines the size of each individual transfer unit. This sets the
 * CH_SRCTRANSCFG.TRANSIZE and CH_DESTRANSCFG.TRANSIZE fields.
 *
 * The total bytes per burst = unit_size × burst_size
 * Example: DMA_UNIT_SIZE_4BYTES + DMA_BURST_SIZE_8 = 32 bytes per burst
 */
typedef enum {
    DMA_UNIT_SIZE_1BYTE = 0,   /**< 1-byte per transfer unit */
    DMA_UNIT_SIZE_2BYTES = 1,  /**< 2-bytes per transfer unit */
    DMA_UNIT_SIZE_4BYTES = 2,  /**< 4-bytes per transfer unit */
    DMA_UNIT_SIZE_8BYTES = 3,  /**< 8-bytes per transfer unit */
    DMA_UNIT_SIZE_16BYTES = 4  /**< 16-bytes per transfer unit */
} dma_unit_size_en;

/**
 * \brief DMA burst lengths (maps to hardware MAXBURSTLEN field)
 *
 * Defines how many transfer units are grouped together in a single burst
 * before releasing the bus. This sets the CH_SRCTRANSCFG.MAXBURSTLEN and
 * CH_DESTRANSCFG.MAXBURSTLEN fields.
 *
 * Burst size affects:
 * - Bus efficiency (larger bursts = better efficiency)
 * - FIFO requirements (burst_size × transfer_size must fit in FIFO)
 * - Latency (larger bursts hold bus longer)
 *
 * Example: DMA_BURST_SIZE_8 with DMA_TRANSFER_SIZE_4BYTES = 32 bytes per burst
 */
typedef enum {
    DMA_BURST_SIZE_1 = 0,        /**< 1 transfer unit per burst */
    DMA_BURST_SIZE_2 = 1,        /**< 2 transfer units per burst */
    DMA_BURST_SIZE_4 = 2,        /**< 4 transfer units per burst */
    DMA_BURST_SIZE_8 = 3,        /**< 8 transfer units per burst */
    DMA_BURST_SIZE_16 = 4        /**< 16 transfer units per burst */
} dma_burst_size_en;

/**
 * \brief DMA FIFO depths (extensible for future hardware)
 */
typedef enum {
    DMA_FIFO_DEPTH_1 = 0,               /**< 1 entry FIFO depth */
    DMA_FIFO_DEPTH_2 = 1,               /**< 2 entries FIFO depth */
    DMA_FIFO_DEPTH_4 = 2,               /**< 4 entries FIFO depth */
    DMA_FIFO_DEPTH_8 = 3,               /**< 8 entries FIFO depth */
    DMA_FIFO_DEPTH_16 = 4,              /**< 16 entries FIFO depth */
    DMA_FIFO_DEPTH_32 = 5,              /**< 32 entries FIFO depth */
    DMA_FIFO_DEPTH_64 = 6,              /**< 64 entries FIFO depth */
    DMA_FIFO_DEPTH_128 = 7,             /**< 128 entries FIFO depth */
    DMA_CHANNEL_FIFO_DEPTH_ANY = 0xFF   /**< Any FIFO depth */
} dma_fifo_depth_en;

/**
 * \brief DMA register reload types (maps to hardware AUTOCFG register)
 *
 * Defines how the DMA command reloads initial values at the end of a DMA cmd
 * before autorestarting, ending, or linking to a new DMA command.
 *
 * Register reload affects:
 * - Source/destination addresses (CH_SRCADDR/CH_DESADDR)
 * - Source/destination size registers (CH_XSIZE/CH_YSIZE)
 *
 * Hardware behavior:
 * - Reloads happen before autorestart, command end, or linking
 * - When CLEARCMD is set, reloaded registers are also cleared
 * - Allows continuous operation without CPU intervention
 *
 * Use cases:
 * - DISABLED: One-shot transfers, no reload
 * - SIZE_ONLY: Circular buffer (same addresses, reset sizes)
 * - SRC_ADDR_AND_SIZES: Reload source address + all sizes
 * - DEST_ADDR_AND_SIZES: Reload destination address + all sizes
 * - ALL_ADDR_AND_SIZES: Reload all addresses + all sizes
 */
typedef enum {
    DMA_REG_RELOAD_DISABLED = 0,            /**< 000: Reload disabled */
    DMA_REG_RELOAD_SIZE_ONLY = 1,           /**< 001: Reload source and
                                                 destination size registers only */
    DMA_REG_RELOAD_SRC_ADDR_AND_SIZES = 3,  /**< 011: Reload source address + all size registers */
    DMA_REG_RELOAD_DEST_ADDR_AND_SIZES = 5, /**< 101: Reload destination address
                                                 + all size registers */
    DMA_REG_RELOAD_ALL_ADDR_AND_SIZES = 7   /**< 111: Reload source/destination addresses
                                                 + all size registers */
} dma_reg_reload_type_en;

/**
 * \brief DMA trigger targets
 */
typedef enum {
    DMA_TRIGGER_SOURCE = 0,      /**< Source trigger */
    DMA_TRIGGER_DEST = 1         /**< Destination trigger */
} dma_trigger_target_en;

/**
 * \brief DMA software trigger types (maps to hardware CMD register fields)
 *
 * Controls the granularity and scope of software-triggered transfers.
 * Used when manually triggering DMA transfers via software rather than
 * hardware triggers or continuous operation.
 *
 * Transfer hierarchy:
 * - Single: One transfer unit (size defined by TRANSIZE)
 * - Block: One complete X-dimension (XSIZE transfer units)
 *
 * "Last" variants signal final transfer in a sequence:
 * - Useful for peripheral flow control
 * - Triggers completion processing
 * - May affect auto-restart behavior
 *
 * Examples:
 * - SINGLE: Transfer 4 bytes (if TRANSIZE=4)
 * - BLOCK: Transfer complete line (XSIZE × TRANSIZE bytes)
 * - LAST_SINGLE: Final 4-byte transfer in sequence
 * - LAST_BLOCK: Final line transfer, trigger completion
 */

typedef enum {
    DMA_SW_TRIG_SINGLE = 0,         /**< Single transfer unit (TRANSIZE bytes) */
    DMA_SW_TRIG_LAST_SINGLE = 1,    /**< Last single transfer unit (signals completion) */
    DMA_SW_TRIG_BLOCK = 2,          /**< Complete X-dimension block (XSIZE units) */
    DMA_SW_TRIG_LAST_BLOCK = 3      /**< Last block transfer (signals end of operation) */
} dma_sw_trigger_type_en;

/**
 * \brief DMA software trigger types
 */
typedef enum {
    DMA_TRIG_SW_REQ = 0,        /**< DMA software request */
    DMA_TRIG_RESERVED = 1,      /**< Reserved: do not use */
    DMA_TRIG_HW_REQ = 2,        /**< DMA hardware request */
    DMA_TRIG_INTERNAL_REQ = 3   /**< DMA internal request */
} dma_trigger_type_en;

/**
 * \brief DMA hardware trigger modes
 */
typedef enum {
    DMA_HW_TRIG_MODE_COMMAND    = 0,    /**< Command mode: triggers transfer command */
    DMA_HW_TRIG_MODE_RESERVED   = 1,    /**< Reserved: do not use */
    DMA_HW_TRIG_MODE_FLOW       = 2,    /**< Flow mode: flow control or pacing (DMA Driven) */
    DMA_HW_TRIG_MODE_PERIPHERAL = 3     /**< Peripheral driven Flow control */
} dma_hw_trigger_mode_en;

/**
 * \brief DMA status flags (maps to hardware CH_STATUS register)
 */
typedef enum {
    DMA_STATUS_DONE = (1U << 0),     /**< Transfer done */
    DMA_STATUS_ERROR = (1U << 1),    /**< Transfer error */
    DMA_STATUS_DISABLED = (1U << 2), /**< Channel disabled */
    DMA_STATUS_STOPPED = (1U << 3),  /**< Channel stopped */
    DMA_STATUS_PAUSED = (1U << 4),   /**< Channel paused */
    DMA_STATUS_BUSY = (1U << 5),     /**< Channel busy/active */
    DMA_STATUS_WAITING = (1U << 6)   /**< Channel waiting for trigger */
} dma_status_flags_en;

/**
 * \brief DMA interrupt flags
 */
typedef enum {
    DMA_INT_DONE = (1U << 0),        /**< Transfer done interrupt */
    DMA_INT_ERROR = (1U << 1),       /**< Transfer error interrupt */
    DMA_INT_DISABLED = (1U << 2),    /**< Channel disabled interrupt */
    DMA_INT_STOPPED = (1U << 3)      /**< Channel stopped interrupt */
} dma_interrupt_flags_en;

/**
 * \brief DMA error codes
 */
typedef enum {

    DMA_OK = 0,                             /**< No error */
    DMA_ERROR_INVALID_INSTANCE = 1,         /**< Invalid instance */
    DMA_ERROR_INVALID_CHANNEL = 2,          /**< Invalid channel */
    DMA_ERROR_INVALID_CONFIG = 3,           /**< Invalid configuration */
    DMA_ERROR_CHANNEL_BUSY = 4,             /**< Channel is busy */
    DMA_ERROR_NO_CHANNELS = 5,              /**< No channels available */
    DMA_ERROR_HARDWARE_ERROR = 6,           /**< Hardware error */
    DMA_ERROR_INVALID_ADDRESS = 7,          /**< Invalid memory address */
    DMA_ERROR_INVALID_SIZE = 8,             /**< Invalid transfer size */
    DMA_ERROR_BURST_MISMATCH = 9,           /**< Burst size larger than FIFO */
    DMA_ERROR_ALIGNMENT = 10,               /**< Address alignment error */
    DMA_ERROR_TEMPLATE_NOT_SUPPORTED = 11,  /**< Template not supported on this channel */
    DMA_ERROR_2D_NOT_SUPPORTED = 12,        /**< 2D transfer not supported on this channel */
    DMA_ERROR_TRIGGER_CONFLICT = 13,        /**< Trigger port already in use */
    DMA_ERROR_INVALID_PARAMETER = 14,       /**< Invalid input */
    DMA_ERROR_ALREADY_INITIALIZED = 15,     /**< Already init */
    DMA_ERROR_NOT_INITIALIZED = 16,         /**< Not initialized yet */
    DMA_ERROR_SEMAPHORE_ALLOC = 17,         /**< Semaphore allocation */
    DMA_ERROR_MEMORY_ALLOC = 18,            /**< Memory allocation */
    DMA_ERROR_TRANSFER_FAIL = 19,           /**< Transfer Fail */
    DMA_ERROR_PERIPH_INVALID_INSTANCE = 20, /**< Invalid peripheral instance */
    DMA_ERROR_INVALID_DMA_TYPE = 21         /**< Invalid DMA Type */
} dma_status_en;

/**
 * \brief DMA transfer options for simple API
 */
typedef enum {
    DMA_OPTION_NONE = 0,             /**< Default options */
    DMA_OPTION_HIGH_PRIORITY = 1,    /**< Use high priority */
    DMA_OPTION_SECURE = 4,           /**< Use secure mode */
    DMA_OPTION_PRIVILEGED = 8        /**< Use privileged mode */
} dma_transfer_options_en;

/**
 * \brief DMA transfer types
 */
typedef enum {
    DMA_TRANSFER_TYPE_MEM2MEM = 0,   /**< Memory to memory */
    DMA_TRANSFER_TYPE_PERIPH2MEM,    /**< Peripheral to memory */
    DMA_TRANSFER_TYPE_MEM2PERIPH,    /**< Memory to peripheral */
    DMA_TRANSFER_TYPE_STATIC         /**< Static descriptor */
} dma_transfer_type_en;


/**
 * \brief DMA software trigger modes (maps to trigger mode field in hardware)
 *
 * This controls how the software trigger interacts with the channel.
 * Modes:
 * - COMMAND: Directly triggers a command
 * - FLOW: Used for flow control / pacing
 * - RESERVED: Reserved by hardware
 * - INTERNAL: Used for internal logic, not exposed normally
 */
typedef enum {

    DMA_TRIG_MODE_COMMAND = 0,     /**< Command mode: triggers transfer command */
    DMA_TRIG_MODE_RESERVED = 1,    /**< Reserved: do not use */
    DMA_TRIG_MODE_FLOW = 2,        /**< Flow mode: flow control or pacing */
    DMA_TRIG_MODE_INTERNAL = 3     /**< Internal: triggered between channels */
} dma_sw_trigger_mode_en;


/**
 * \brief DMA Done Types
 */
typedef enum {
    DMA_DONE_TYPE_NONE = 0,             /**< Done flag (STAT_DONE) won't be set */
    DMA_DONE_TYPE_DEFAULT = 1,          /**< Default Done Type */
    DMA_DONE_TYPE_AUTO_RESTART = 3      /**< Done Type for auto restart mode */
} dma_donetype_en;


/** \} group_dma_enums */

/**
 * \addtogroup group_dma_data_structures
 * \{
*/

/**
 * \brief DMA auto-restart configuration
 *
 * Controls automatic restart behavior when a DMA command completes.
 * Works in conjunction with register reload settings to enable continuous
 * operation without CPU intervention.
 *
 * Auto-restart sequence:
 * 1. DMA command completes
 * 2. Register reload occurs (if enabled via reg_reload_type)
 * 3. Command automatically restarts (if auto-restart enabled):
 *    - If link_addr = 0: Restart the SAME command
 *    - If link_addr != 0: Jump to the LINKED command
 * 4. Process repeats until count reached or manually stopped
 *
 * Use cases:
 * - Continuous circular buffer operations
 * - Repeated transfers with same or reloaded parameters
 * - Periodic data movement without CPU intervention
 * - Multi-buffer ping-pong operations
 *
 * Note: Auto-restart interacts with:
 * - Register reload settings (determines what gets restored)
 * - Command linking (link_addr determines restart target)
 * - CLEARCMD behavior (affects reloaded register values)
 *
 * Auto-restart behavior:
 * - link_addr = 0: Restart same command (circular operation)
 * - link_addr != 0: Restart at linked command (chain operation)
 */
typedef struct {

    bool enable_auto_restart;     /**< Enable automatic restart after command completion */
    bool infinite_restart;        /**< true = restart infinitely, false = use restart_count */
    uint16_t restart_count;       /**< Number of restarts (when infinite_restart = false) */
} dma_auto_restart_config_t;

/**
 * \brief DMA software trigger configuration
 */

typedef struct {

    dma_trigger_type_en trig_type;       /**< Trigger type: SW Req, Reserved, HW Req, Internal */
    dma_sw_trigger_type_en sw_trig_type; /**< Trigger type: Single, Last Single, Block,
                                              Last Block */
    dma_sw_trigger_mode_en mode;         /**< Trigger mode: Command, Reserved, Flow, Internal */
    uint8_t block_size;                  /**< Number of beats per trigger (block size = N + 1) */

} dma_sw_trigger_config_t;

/**
 * \brief DMA hardware trigger configuration
 */
typedef struct __attribute__((aligned(4))) {

    dma_trigger_target_en   trig_in_event;   /**< Trigger input source or destination */
    dma_trigger_type_en     trig_type;       /**< Trigger type: SW Req, Reserved,
                                                  HW Req, Internal */
    dma_hw_trigger_mode_en  mode;            /**< Trigger mode: Single, Last Single,
                                                  Block, Last Block */
    uint8_t                 block_size;      /**< Number of beats per trigger
                                                 (block size = N + 1) */
    dma_trigger_in_sel_en   trig_in_sel;     /**< Trigger input source or destination */
} dma_hw_trigger_config_t;

/**
 * \brief DMA template configuration (used with 1D transfers only)
 *
 * Templated transfers allow 1D transfers to selectively copy
 * data using predefined
 * bit-mask patterns. The patterns define which addresses in a
 * repetitive sequence should be transferred.
 *
 * Key features:
 * - Only works with 1D transfers
 * - Uses single transfers (no burst combining)
 * - Lowest bit of template registers is fixed to 1 (no initial gaps)
 * - Template size = template_size_field + 1 (0 = disabled)
 * - Source and destination templates can be configured independently
 *
 * Hardware registers:
 * - TMPLTCFG: Template configuration
 * - SRCTMPLT: Source template bit-mask pattern
 * - DESTMPLT: Destination template bit-mask pattern
 *
 * Note: Driver automatically builds TMPLTCFG register from size fields
 */
typedef struct {
    bool enable_template;               /**< Enable template functionality */
    uint8_t src_template_size;          /**< Source template size (0 = disabled, max 31) */
    uint8_t dest_template_size;         /**< Destination template size (0 = disabled, max 31) */
    uint32_t src_template;              /**< Source template bit-mask (SRCTMPLT register) */
    uint32_t dest_template;             /**< Destination template bit-mask (DESTMPLT register) */
} dma_template_config_t;

/**
 * \brief DMA 1D transfer configuration
 */
typedef struct {
    dma_operation_type_en x_type;           /**< X-direction operation type */

    uint32_t src_addr;                      /**< Source address (32-bit) */
    uint32_t dest_addr;                     /**< Destination address (32-bit) */

    uint32_t transfer_size;                 /**< Number of transfer units */
    dma_unit_size_en unit_size;             /**< Size of 1 transfer unit in bytes */

    dma_burst_size_en src_burst_size;       /**< Source burst size */
    dma_burst_size_en dest_burst_size;      /**< Destination burst size */

    int32_t src_x_increment;                /**< Source X increment */
    int32_t dest_x_increment;               /**< Destination X increment */

    uint32_t fill_value;                    /**< Fill value */

    dma_template_config_t template_config;  /**< Template configuration */

    uint32_t link_addr;                     /**< Link address (0 = no link) */
} dma_1d_config_t;

/**
 * \brief DMA 2D transfer configuration
 */
typedef struct {
    dma_operation_type_en x_type;       /**< X-direction operation type */
    dma_operation_type_en y_type;       /**< Y-direction operation type */

    /* Address configuration */
    uint32_t src_addr;                  /**< Source address (32-bit) */
    uint32_t dest_addr;                 /**< Destination address (32-bit) */

    /* Size configuration */
    uint32_t src_x_size;                /**< Source X size in transfer units */
    uint32_t dest_x_size;               /**< Destination X size in transfer units */
    uint32_t src_y_size;                /**< Source Y size in lines */
    uint32_t dest_y_size;               /**< Destination Y size in lines */

    dma_unit_size_en unit_size;         /**< Size of each transfer unit in bytes */
    dma_burst_size_en src_burst_size;   /**< Source burst size */
    dma_burst_size_en dest_burst_size;  /**< Destination burst size */

    int32_t src_x_increment;            /**< Source X increment */
    int32_t dest_x_increment;           /**< Destination X increment */
    int32_t src_y_stride;               /**< Source Y stride */
    int32_t dest_y_stride;              /**< Destination Y stride */

    uint32_t fill_value;                /**< Fill value */

    uint32_t link_addr;                 /**< Link address (0 = no link) */
} dma_2d_config_t;

/**
 * \brief DMA channel configuration
 */
typedef struct {
    dma_transfer_mode_en mode;              /**< Transfer mode (1D or 2D) */

    union {
        dma_1d_config_t config_1d;          /**< 1D configuration */
        dma_2d_config_t config_2d;          /**< 2D configuration */
    };

    uint8_t priority;                       /**< Channel priority (0-7, 0=highest) */
    dma_security_en src_security;           /**< Source security attribute */
    dma_security_en dest_security;          /**< Destination security attribute */
    dma_privilege_en src_privilege;         /**< Source privilege attribute */
    dma_privilege_en dest_privilege;        /**< Destination privilege attribute */

    /* Trigger configuration */
    dma_hw_trigger_config_t src_trigger;    /**< Source trigger config */
    dma_hw_trigger_config_t dest_trigger;   /**< Destination trigger config */

    /* Auto-configuration */
    dma_auto_restart_config_t auto_restart; /**< Auto-restart config */
    dma_reg_reload_type_en reg_reload_type; /**< Register reload type */

    /* Callback configuration */
    dma_event_callback_t callback;          /**< Event callback function */
    void *user_data;                        /**< User data passed to callback */
} dma_channel_config_t;

/**
 * \brief DMA channel request configuration and capabilities
 */
typedef struct {
    bool is_free;                           /**< Channel availability flag */

    bool support_2d;                        /**< Indicates if 2D transfers are supported */
    bool template_supported;                /**< Template-based transfers supported */
    uint32_t wrap_supported;                /**< Supported wrap modes (bitmask) */
    uint32_t cmd_link_supported;            /**< Support for cmd linking */
    dma_fifo_depth_en required_fifo_depth;  /**< Required FIFO depth */

    /* Constraints / policy */
    dma_security_en security;               /**< Source security attribute */
    dma_privilege_en privilege;             /**< Source privilege attribute */

    uint8_t trig_in_sel;                    /**< Trigger input selection index */

    uint32_t base_address;                  /**< Channel Specific base address */
} dma_channel_attr_t;


/** \} group_dma_data_structures */


/*******************************************************************************
*                              Command Linking Support
*******************************************************************************/
/**
 *
 * \addtogroup group_dma_cmd_linking
 * \{
 * Command linking enables chaining multiple DMA operations together
 *
 * Command linking allows the DMA controller to automatically execute a sequence
 * of operations by loading descriptors from memory. This enables complex
 * scatter-gather operations and multi-step transfers without CPU intervention.
 *
 * Usage workflow:
 * 1. Create DMA configurations for each step in the chain
 * 2. Create descriptors with dma_create_descriptor()
 * 3. Link descriptors together with dma_link_descriptors()
 * 4. Start execution with dma_start_descriptor_chain()
 * 5. Free descriptors with dma_free_descriptor() when done
 *
 * Example:
 * ```c
 * dma_channel_config_t config1, config2, config3;
 *
 * // Buffers & descriptors (aligned for DMA)
 * __attribute__((aligned(32))) static uint32_t descbuf1
 *                              [DMA_DESCRIPTOR_BIT_COUNT] SRAM_DATA_ATTRIBUTE;
 * __attribute__((aligned(32))) static uint32_t descbuf2
 *                              [DMA_DESCRIPTOR_BIT_COUNT] SRAM_DATA_ATTRIBUTE;
 * __attribute__((aligned(32))) static uint32_t descbuf3
 *                              [DMA_DESCRIPTOR_BIT_COUNT] SRAM_DATA_ATTRIBUTE;
 *
 * static dma_descriptor_handle_t desc1 = descbuf1;
 * static dma_descriptor_handle_t desc2 = descbuf2;
 * static dma_descriptor_handle_t desc3 = descbuf3;
 *
 * // We assign desc buffers of size 32 bits (matching no.of bits in command linking header)
 *
 * // Configure first transfer
 * config1.mode = DMA_TRANSFER_MODE_1D;
 * config1.config_1d.src_addr = 0x20000000;
 * config1.config_1d.dest_addr = 0x30000000;
 * config1.config_1d.transfer_size = 1024;
 * config1.config_1d.unit_size = DMA_UNIT_SIZE_4BYTES;
 * config1.callback = my_callback;
 *
 * // Configure second transfer
 * config2 = config1;
 * config2.config_1d.src_addr = 0x20001000;
 * config2.config_1d.dest_addr = 0x30001000;
 *
 * // Configure third transfer
 * config3 = config2;
 * config3.config_1d.src_addr = 0x20002000;
 * config3.config_1d.dest_addr = 0x30002000;
 *
 * // Create descriptors
 * dma_create_descriptor(DMA_INSTANCE_0, &config1, NULL,
 *                       0x40000000, &desc1);
 * dma_create_descriptor(DMA_INSTANCE_0, &config2, &config1,
 *                       0x40000100, &desc2);
 * dma_create_descriptor(DMA_INSTANCE_0, &config3, &config2,
 *                       0x40000200, &desc3);
 *
 * // Link descriptors
 * dma_link_descriptors(desc1, desc2);
 * dma_link_descriptors(desc2, desc3);
 *
 * // Start execution
 * dma_start_descriptor_chain(DMA_INSTANCE_0, desc1);
 *
 * // Clean up
 * dma_free_descriptor(desc1);
 * dma_free_descriptor(desc2);
 * dma_free_descriptor(desc3);
 * ```
 */

/** \} group_dma_cmd_linking */

/*******************************************************************************
*                              Template Configurations
*******************************************************************************/
/**
 * \addtogroup group_dma_template_configs
 * \{
 * Predefined DMA configurations for common use cases
 */

/** \brief Basic memory-to-memory copy */
extern const dma_channel_config_t DMA_CONFIG_MEMORY_COPY;
/** \brief Memory-to-peripheral transfer */
extern const dma_channel_config_t DMA_CONFIG_MEMORY_TO_PERIPHERAL;
/** \brief Peripheral-to-memory transfer */
extern const dma_channel_config_t DMA_CONFIG_PERIPHERAL_TO_MEMORY;
/** \brief 2D image/buffer copy */
extern const dma_channel_config_t DMA_CONFIG_2D_IMAGE_COPY;

/** \} group_dma_template_configs */

/** \} group_dma_driver */

/*******************************************************************************
*                           Function Declarations
*******************************************************************************/

/*******************************************************************************
* Function Name: is_tcm_memory
****************************************************************************//**
*
* Checks whether the provided address falls within the TCM region.
*
* \param addr
* Address to be checked.
*
* \return
* true if the address is within TCM memory, false otherwise.
*******************************************************************************/
bool is_tcm_memory(uint32_t addr);

/*******************************************************************************
* Function Name: dma_init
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
dma_status_en dma_init(dma_instance_en id);

/*******************************************************************************
* Function Name: dma_deinit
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
dma_status_en dma_deinit(dma_instance_en id);

/*******************************************************************************
* Function Name: dma_prepare_transfer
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
* - DMA controller instance must be initialized using ::dma_init.
* - Channel must be allocated using ::dma_channel_request or ::dma_request_specific_channel.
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
dma_status_en dma_prepare_transfer(dma_instance_en id, uint32_t channel,
                                   dma_channel_config_t *config);

/*******************************************************************************
* Function Name: dma_hw_trig_config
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
dma_status_en dma_hw_trig_config(dma_instance_en id, uint32_t channel,
                                    const dma_hw_trigger_config_t *config);

/*******************************************************************************
* Function Name: dma_enable_int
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
dma_status_en dma_enable_int(dma_instance_en instance,  uint32_t channel,
                                uint32_t mask);

/*******************************************************************************
* Function Name: dma_disable_ints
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
dma_status_en dma_disable_ints(dma_instance_en instance,  uint32_t channel,
                                uint32_t mask);

/*******************************************************************************
* Function Name: dma_get_error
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
dma_status_en dma_get_error(dma_instance_en instance,  uint32_t channel,
                            uint32_t *error);

/*******************************************************************************
* Function Name: dma_start_transfer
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
dma_status_en dma_start_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_pause_transfer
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
dma_status_en dma_pause_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_resume_transfer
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
dma_status_en dma_resume_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_stop_transfer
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
dma_status_en dma_stop_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_abort_transfer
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
dma_status_en dma_abort_transfer(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_free_channel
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
dma_status_en dma_free_channel(dma_instance_en instance,  uint32_t channel);

/*******************************************************************************
* Function Name: dma_create_descriptor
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
*   \ref dma_link_descriptors before chain execution.
* - This function does NOT allocate memory for the descriptor. The caller must
*   provide pre-allocated, properly aligned memory via descriptor_out parameter.
*******************************************************************************/
dma_status_en dma_create_descriptor(dma_instance_en instance, uint32_t channel,
                                    const dma_channel_config_t *config,
                                    dma_descriptor_handle_t *descriptor_out);

/*******************************************************************************
* Function Name: dma_link_descriptors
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
* Both descriptors must be created using ::dma_create_descriptor.
*
* \post
* If successful, first_desc will point to second_desc in the chain.
*
* \note
* This function modifies the first descriptor to link to the second descriptor.
* Multiple descriptors can be chained by calling this function repeatedly.
*
*******************************************************************************/
dma_status_en dma_link_descriptors(dma_instance_en id, dma_descriptor_handle_t first_desc,
                                    dma_descriptor_handle_t second_desc);

/*******************************************************************************
* Function Name: dma_start_descriptor_chain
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
* - DMA controller instance must be initialized using ::dma_init.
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
dma_status_en dma_start_descriptor_chain(dma_instance_en instance,
                                        uint32_t channel,
                                        dma_descriptor_handle_t* first_desc);

/*******************************************************************************
* Function Name: dma_free_descriptor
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
* for freeing the descriptor memory that was originally provided to ::dma_create_descriptor.
* Only internal driver resources and associations are released.
*
*******************************************************************************/
dma_status_en dma_free_descriptor(dma_instance_en id, dma_descriptor_handle_t descriptor);

/*******************************************************************************
* Function Name: dma_sw_trig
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
dma_status_en dma_sw_trig(dma_instance_en id,  uint32_t channel,
                            dma_trigger_target_en trigger_target);

/*******************************************************************************
* Function Name: dma_sw_trig_config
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
dma_status_en dma_sw_trig_config(dma_instance_en id, uint32_t channel,
                                 const dma_sw_trigger_config_t *config);

/*******************************************************************************
* Function Name: dma_channel_request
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
* \pre DMA controller instance must be initialized using ::dma_init.
* \post If successful, a channel is allocated and ready for configuration.
*
* \note
* The allocated channel number is returned via the channel parameter.
* Channel attributes specify requirements like 2D support, template support, etc.
*
*******************************************************************************/
dma_status_en dma_channel_request(dma_instance_en id, uint32_t *channel,
                                 dma_channel_attr_t *attr);

/*******************************************************************************
* Function Name: dma_peripheral_channel_request
****************************************************************************//**
*
* Requests and reserves a DMA channel for hardware-triggered peripheral traffic.
*
* \param id
* DMA controller instance identifier.
*
* \param channel
* Pointer to variable that receives the allocated channel number.
*
* \param attr
* Pointer to channel requirements structure.
*
* \param periph
* Peripheral class identifier.
*
* \param periph_instance
* Peripheral instance index.
*
* \param is_tx
* true for TX path, false for RX path.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_peripheral_channel_request(dma_instance_en id, uint32_t *channel,
                                 dma_channel_attr_t *attr, dma_peripheral_type_en periph,
                                 uint32_t periph_instance, bool is_tx);

/*******************************************************************************
* Function Name: dma_peripheral_get_trigger_sel
****************************************************************************//**
*
* Returns hardware trigger selector for a peripheral path.
*
* \param id
* DMA controller instance identifier.
*
* \param periph
* Peripheral class identifier.
*
* \param periph_instance
* Peripheral instance index.
*
* \param is_tx
* true for TX path, false for RX path.
*
* \param trig_sel
* Receives DMA trigger input selector.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_peripheral_get_trigger_sel(dma_instance_en id, dma_peripheral_type_en periph,
                                             uint32_t periph_instance, bool is_tx,
                                             dma_trigger_in_sel_en *trig_sel);

/*******************************************************************************
* Function Name: dma_peripheral_unmask_request
****************************************************************************//**
*
* Unmasks a peripheral DMA request for the selected channel and direction.
*
* \param id
* DMA controller instance identifier.
*
* \param channel
* DMA channel number.
*
* \param is_tx
* true for TX request mask, false for RX request mask.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_peripheral_unmask_request(dma_instance_en id, uint32_t channel, bool is_tx);

/*******************************************************************************
* Function Name: dma_request_specific_channel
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
dma_status_en dma_request_specific_channel(dma_instance_en instance, uint32_t channel);

/*******************************************************************************
* Function Name: dma_get_status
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
dma_status_en dma_get_status(dma_instance_en id, uint32_t channel, uint32_t *status);

/*******************************************************************************
* Function Name: dma_clear_status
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
dma_status_en dma_clear_status(dma_instance_en instance,  uint32_t channel,
                                uint32_t mask);

/*******************************************************************************
* Function Name: dma_get_remaining_bytes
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
dma_status_en dma_get_remaining_bytes(dma_instance_en instance,  uint32_t channel,
                                        uint32_t* remaining);

/*******************************************************************************
* Function Name: dma_channel_interrupt_handler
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
void dma_channel_interrupt_handler(dma_instance_en id, uint32_t channel);

/*******************************************************************************
* Function Name: dma_channel_alloc
****************************************************************************//**
*
* Initializes DMA channel for memory-to-memory transfers.
*
* \details Pre-allocates a DMA channel and semaphore to avoid
*          per-transfer allocation overhead in dma_memcpy().
*
* \param[in] instance
* DMA controller instance identifier.
*
* \return \ref dma_status_en
* Error code indicating success or the reason for failure.
*
*******************************************************************************/
dma_status_en dma_channel_alloc(dma_instance_en instance);

/*******************************************************************************
* Function Name: dma_memcpy
****************************************************************************//**
*
* Memory-to-memory data transfer using system DMA.
*
* \details Uses pre-allocated DMA channel for data copy
*
* \param[in] instance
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
* \pre dma_channel_alloc() must be called first
*
*******************************************************************************/
dma_status_en dma_memcpy(dma_instance_en instance, uint8_t* dest_buf, const uint8_t* src_buf,
                         uint32_t transfer_size, dma_event_callback_t callback);

/*******************************************************************************
* Function Name: dma_get_done_semaphore
****************************************************************************//**
*
* Returns the done semaphore for the specified DMA instance.
*
* \details Semaphore is signaled by the DMA interrupt handler on transfer
*          completion.
*
* \param[in] instance
* DMA controller instance identifier.
*
* \return SemaphoreHandle_t on success, NULL if not supported or not initialized.
*
*******************************************************************************/
SemaphoreHandle_t dma_get_done_semaphore(dma_instance_en instance);

#ifdef __cplusplus
}
#endif

#endif /* DMA_H */
