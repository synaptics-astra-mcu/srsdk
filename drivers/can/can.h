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
 * \file    can.h
 * \version 1.00
 * \brief   CAN / CAN FD driver interface for the Synaptics CAN controller.
 * \details
 * This header defines the public API, status codes, frame types, filter
 * descriptors, and configuration structures used by the Synaptics CAN driver.
 *
 * The driver supports:
 * - Classical CAN and CAN FD frame formats
 * - RX filter installation with callback-based subscriptions
 * - Interrupt-driven transmit completion and receive dispatch
 * - Timestamp capture and scheduled transmit support
 * - Runtime control of bitrate, sampling, loopback, ECC, and watchdog settings
 *
 */



#ifndef CAN_H
#define CAN_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "syna_device.h"

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                             Macro Definitions
*******************************************************************************/

/** Maximum payload length supported by a Classical CAN frame. */
#define CAN_MAX_DATA_LENGTH_CLASSIC  8U

/** Maximum payload length supported by a CAN FD frame. */
#define CAN_MAX_DATA_LENGTH_FD      64U

/** Maximum payload length supported by the driver. */
#define CAN_MAX_DATA_LENGTH         CAN_MAX_DATA_LENGTH_FD

/** Mask for an 11-bit standard CAN identifier. */
#define CAN_STD_ID_MASK             0x7FFU

/** Mask for a 29-bit extended CAN identifier. */
#define CAN_EXT_ID_MASK             0x1FFFFFFFU

/** RX filter must match the frame IDE/extended-ID state. */
#define CAN_FILTER_IDE              (1UL << 0)

/** RX filter must match remote frames. */
#define CAN_FILTER_RTR              (1UL << 1)

/** RX filter must match CAN FD frames. */
#define CAN_FILTER_FD               (1UL << 2)

/** TX descriptor reserved bytes used to keep arrays cache-line friendly. */
#define CAN_TX_DESCRIPTOR_RESERVED_BYTES 20U

/** RX descriptor reserved bytes used to keep arrays cache-line friendly. */
#define CAN_RX_DESCRIPTOR_RESERVED_BYTES 8U

/** Number of raw header words in one RX descriptor. */
#define CAN_RX_HEADER_RAW_WORDS     6U

/***************************************************************************//**
* \defgroup group_can_driver CAN
* \ingroup api_ref
* \addtogroup group_can_driver
* \{
*
* \details
*
* The CAN driver provides a complete software interface for operating the
* Synaptics CAN peripheral in Classical CAN and CAN FD modes.
*
* The driver supports standard and extended identifiers, callback-driven
* transmit/receive operation, scheduled transmission, timestamp sampling,
* and runtime control of protocol and controller behavior.
*
* Features:
* - Classical CAN and CAN FD transfer support
* - Standard (11-bit) and Extended (29-bit) identifier handling
* - RX filter subscription with callback dispatch
* - Blocking-style status tracking through callback completion state
* - Scheduled TX support using 64-bit controller timestamps
* - Timestamp capture callback support
* - Runtime configuration of bitrate, sample point, loopback, and watchdog
* - Interrupt mask management APIs for fine-grained event control
*
* The driver is structured around:
*
* - **Core lifecycle APIs** for initialization, configuration, and enable flow
* - **Transfer APIs** for TX queueing and RX filter subscription
* - **Runtime-control APIs** for protocol and timing behavior
* - **Interrupt/timestamp APIs** for asynchronous status and timing events
*
* \note
* CAN APIs are divided into two categories:
*
* - **High-level APIs**:
*   Provides structured lifecycle and transfer interfaces for most
*   application-level use cases, including configuration, frame transmission,
*   and RX filter subscription with callback dispatch.
*
* - **Low-level APIs**:
*   Provides direct runtime control and event handling for advanced use cases,
*   including timestamp sampling hooks and controller behavior tuning
*   (ECC, retransmit, watchdog, and framing mode).
*
* \warning
* Reconfigure operating mode, bitrate, sampling, or ECC behavior only while the
* controller is disabled.
*
********************************************************************************
* \section group_can_configuration Configuration Considerations
********************************************************************************
* To initialize and operate the CAN driver:
*
* -# Call ::can_init to initialize the peripheral instance and reset internal
*    driver context.
*
* -# Fill a ::can_config_t, or pass `NULL` to use the driver defaults.
*
* -# Call ::can_configure to allocate driver-managed resources and apply the
*    controller runtime state.
*
* -# Register optional timestamp callback using
*    ::can_set_timestamp_sample_handler.
*
* -# Install receive filters using ::can_rx_subscribe.
*
* -# Call ::can_enable to start controller operation and bus participation.
*
* -# Submit frames using ::can_tx; pass a per-transfer callback when TX
*    completion notification is required.
*
********************************************************************************
* \subsection group_can_transfer_usage Using TX and RX Paths
********************************************************************************
* Recommended transfer flow:
* -# Build a ::can_tx_frame_t descriptor with frame format, identifier, DLC,
*    and payload.
* -# Submit the frame using ::can_tx (immediate or scheduled).
* -# Track completion through transfer callback status.
* -# Install one or more ::can_rx_filter_t entries using ::can_rx_subscribe
*    to receive matching traffic.
* -# Remove filters when no longer needed using ::can_rx_unsubscribe.
*
* \subsubsection can_init
* Initializes the CAN peripheral and prepares hardware/software context.
*
* \snippet snippets/can_snippet.c CAN_INIT
*
* \subsubsection can_configure
* Configures driver resources and default controller runtime behavior.
*
* \snippet snippets/can_snippet.c CAN_CONFIGURE
*
* \subsubsection can_enable
* Enables CAN controller operation.
*
* \snippet snippets/can_snippet.c CAN_ENABLE
*
* \subsubsection can_tx
* Queues a frame for immediate or scheduled transmission.
*
* \snippet snippets/can_snippet.c CAN_TX
*
* \subsubsection can_rx_subscribe
* Installs an RX filter and callback subscription.
*
* \snippet snippets/can_snippet.c CAN_RX_SUBSCRIBE
*
* \subsubsection can_disable
* Disables CAN controller operation.
*
* \snippet snippets/can_snippet.c CAN_DISABLE
*
* \subsubsection can_deinit
* Deinitializes CAN instance resources.
*
* \snippet snippets/can_snippet.c CAN_DEINIT
********************************************************************************
*
* \defgroup group_can_enums Enumerated Types
* \brief Enumerated types for CAN driver
*
* \defgroup group_can_data_structures Data Structures
* \brief Data structures for CAN driver
*
* \defgroup group_can_apis APIs
* \brief APIs for CAN driver
*
* \}
*******************************************************************************/

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * \addtogroup group_can_enums
 * \{
 */

/**
 * \brief CAN API status codes.
 *
 * `CAN_ERROR_NOT_INITIALIZED` is returned when an API requires the selected
 * instance to be initialized or configured before use.
 */
typedef enum {
    CAN_OK = 0,                          /**< Operation succeeded */
    CAN_ERROR,                           /**< Internal or unspecified driver error */
    CAN_ERROR_PARAMETER,                 /**< Invalid parameter */
    CAN_ERROR_BUSY,                      /**< Driver is busy */
    CAN_ERROR_TIMEOUT,                   /**< Timeout occurred */
    CAN_ERROR_UNSUPPORTED,               /**< Operation not supported */
    CAN_ERROR_NOT_INITIALIZED,           /**< Instance is not initialized or configured */
    CAN_ERROR_NOT_RUNNING,               /**< CAN controller not running */
    CAN_ERROR_NO_RESOURCE,               /**< No TX buffer / RX filter available */
    CAN_ERROR_TX_FAILED,                 /**< Transmission failed */
    CAN_ERROR_RX_FAILED,                 /**< Reception failed */
    CAN_ERROR_DMA_FAILED,                /**< DMA transfer failed (if applicable) */
    CAN_ERROR_BUS_OFF,                   /**< CAN bus-off state */
    CAN_ERROR_ECC,                       /**< ECC / parity error */
} can_status_en;

/**
 * \brief CAN transfer status.
 *
 * This enumeration defines various CAN transfer states.
 */
typedef enum {
    CAN_TRANSFER_IN_PROGRESS,            /**< Transfer in progress */
    CAN_TRANSFER_TIMEOUT,                /**< Transfer timeout */
    CAN_TRANSFER_ERROR,                  /**< Transfer error */
    CAN_TRANSFER_DONE,                   /**< Transfer completed successfully */
    CAN_TRANSFER_ABORTED,                /**< Transfer aborted */
} can_transfer_status_en;

/**
 * \brief CAN frame format.
 *
 * This enumeration defines supported CAN frame formats.
 */
typedef enum {
    CAN_FRAME_CLASSIC = 0U,              /**< Classical CAN frame */
    CAN_FRAME_FD      = 1U,              /**< CAN FD frame */
} can_frame_format_en;

/**
 * \brief Encoded frame type values reported in received CAN headers.
 *
 * These values reflect the raw hardware encoding placed in RX descriptors.
 */
typedef enum {
    CAN_RX_FRAME_TYPE_CLASSIC = 1U,      /**< Classical CAN RX descriptor */
    CAN_RX_FRAME_TYPE_FD      = 2U,      /**< CAN FD RX descriptor */
} can_rx_frame_type_en;

/**
 * \brief CAN identifier type.
 *
 * This enumeration selects standard or extended CAN identifiers.
 */
typedef enum {
    CAN_ID_STANDARD = 0U,                /**< 11-bit standard identifier */
    CAN_ID_EXTENDED = 1U,                /**< 29-bit extended identifier */
} can_id_type_en;

/**
 * \brief CAN remote frame type.
 *
 * This enumeration defines whether a frame is a data or remote frame.
 */
typedef enum {
    CAN_FRAME_DATA   = 0U,               /**< Data frame */
    CAN_FRAME_REMOTE = 1U,               /**< Remote (RTR) frame */
} can_rtr_type_en;

/**
 * \brief CAN operating mode.
 *
 * This enumeration defines the CAN controller operating mode.
 */
typedef enum {
    CAN_MODE_NORMAL        = 0U,         /**< Normal operation */
    CAN_MODE_LOOPBACK      = 1U,         /**< Internal loopback mode */
} can_operating_mode_en;

/**
 * \brief CAN bus state.
 *
 * This enumeration defines the CAN bus error state.
 */
typedef enum {
    CAN_BUS_ERROR_ACTIVE   = 0U,         /**< Error-active state */
    CAN_BUS_ERROR_PASSIVE  = 1U,         /**< Error-passive but still operational */
    CAN_BUS_BUS_OFF        = 2U,         /**< Bus-off; controller is no longer operational */
} can_bus_state_en;

/**
 * \brief Hardware interrupt mask bits for CAN interrupt control APIs.
 */
typedef enum {
    CAN_INTERRUPT_OVERLOAD_DETECTED             = (1UL << 0),
    CAN_INTERRUPT_CLOSING_GOOD_RX_FRAME         = (1UL << 1),
    CAN_INTERRUPT_TX_RETRANSMIT_REQUEST         = (1UL << 2),
    CAN_INTERRUPT_INCREMENT_REC_8               = (1UL << 3),
    CAN_INTERRUPT_INCREMENT_REC_1               = (1UL << 4),
    CAN_INTERRUPT_INCREMENT_TEC_8               = (1UL << 5),
    CAN_INTERRUPT_ERROR_FRAME_DETECTED          = (1UL << 6),
    CAN_INTERRUPT_ABORTS_HAPPENED               = (1UL << 7),
    CAN_INTERRUPT_TX_FIFO_EMPTY                 = (1UL << 8),
    CAN_INTERRUPT_RX_PTR_BUFS_FIFO_ALMOST_EMPTY = (1UL << 9),
    CAN_INTERRUPT_RX_PTR_BUFS_FIFO_EMPTY        = (1UL << 10),
    CAN_INTERRUPT_USED_BUFFERS_NOT_EMPTY        = (1UL << 11),
    CAN_INTERRUPT_CLTX_NOACK                    = (1UL << 12),
    CAN_INTERRUPT_FDTX_NOACK                    = (1UL << 13),
    CAN_INTERRUPT_CLTX_GOOD                     = (1UL << 14),
    CAN_INTERRUPT_FDTX_GOOD                     = (1UL << 15),
    CAN_INTERRUPT_BUS_STATE1                    = (1UL << 16),
    CAN_INTERRUPT_BUS_STATE2                    = (1UL << 17),
    CAN_INTERRUPT_WATCHDOG                      = (1UL << 18),
    CAN_INTERRUPT_GAP                           = (1UL << 19),
    CAN_INTERRUPT_PANIC_NO_BUFFERS              = (1UL << 20),
    CAN_INTERRUPT_PANIC_TX_BYTE_UNAVAILABLE     = (1UL << 21),
    CAN_INTERRUPT_PANIC_TX_START_FAILED         = (1UL << 22),
    CAN_INTERRUPT_PANIC_TX_WRONG_FRAME          = (1UL << 23),
    CAN_INTERRUPT_CANNOT_FIX                    = (1UL << 24),
    CAN_INTERRUPT_FIXED                         = (1UL << 25),
    CAN_INTERRUPT_PANICS                        = (1UL << 26),
    CAN_INTERRUPT_ILLEGAL_PARITY                = (1UL << 27),
    CAN_INTERRUPT_ILLEGAL_SM_STATES             = (1UL << 28),
    CAN_INTERRUPT_NEW_SAMPLE_TIMESTAMP          = (1UL << 31),
} can_interrupt_en;

/** \} group_can_enums */

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/
/**
 * \addtogroup group_can_data_structures
 * \{
 */

/**
 * \brief Transmit frame layout written into CAN hardware memory.
 */
typedef struct {
    struct {
        union {
            struct {
                uint32_t dlc         :12; /**< Payload length in bytes before CAN FD DLC encoding */
                uint32_t id          :11; /**< 11-bit identifier */
                uint32_t reserved    :1;  /**< Reserved bit */
                uint32_t esi         :1;  /**< Error state indicator (FD) */
                uint32_t brs         :1;  /**< Bit rate switch (FD) */
                uint32_t rtr         :1;  /**< Remote transmission request */
                uint32_t ide         :1;  /**< Identifier extension */
                uint32_t frame_type  :4;  /**< ::CAN_FRAME_CLASSIC or ::CAN_FRAME_FD only */
            } fields;
            uint32_t raw;               /**< Raw header value */
        } signal_desc;
        uint32_t ext_id;               /**< Extended 29-bit identifier */
        uint32_t reserved;             /**< Reserved field */
    } header;
    uint8_t data[CAN_MAX_DATA_LENGTH];    /**< Frame data payload */
    uint8_t reserved[CAN_TX_DESCRIPTOR_RESERVED_BYTES]; /**< Reserved for cache-line aligned descriptor arrays */
} can_tx_frame_t;

/**
 * \brief 64-bit timestamp used for scheduled transmit requests.
 */
typedef struct {
    uint32_t timestamp_low;       /**< Lower 32 bits of timestamp */
    uint32_t timestamp_high;      /**< Higher 32 bits of timestamp */
} can_tx_schedule_time_t;

/**
 * \brief Header layout reported for a received Classical CAN frame.
 *
 * The bitfield layout matches the hardware RX descriptor format exactly.
 */
typedef struct {
    union {
        struct {
            uint32_t frame_type    :2;  /**< Frame type */
            uint32_t is_extended   :1;  /**< Extended identifier flag */
            uint32_t is_rtr        :1;  /**< Remote transmission request */
            uint32_t status        :10; /**< Frame status */
            uint32_t dlc           :11; /**< Data length code */
            uint32_t id_0_6        :7;  /**< Identifier bits 0-6 */
            uint32_t id_7_10       :4;  /**< Identifier bits 7-10 */
            uint32_t ext_id        :18; /**< Extended identifier */
            uint32_t reserved_53_55:3;  /**< Reserved bits 53-55 */
            uint32_t crc_0_6       :7;  /**< CRC bits 0-6 */
            uint32_t crc_7_14      :8;  /**< CRC bits 7-14 */
            uint32_t rtr           :1;  /**< Remote transmission request */
            uint32_t ide           :1;  /**< Identifier extension */
            uint32_t reserved_74_95:22; /**< Reserved bits 74-95 */
            uint32_t reserved_96_127;   /**< Reserved bits 96-127 */
            uint32_t timestamp_low;      /**< Lower 32 bits of timestamp */
            uint32_t timestamp_high;     /**< Higher 32 bits of timestamp */
        };
    };
} can_rx_classic_header_t;

/**
 * \brief Header layout reported for a received CAN FD frame.
 *
 * The bitfield layout matches the hardware RX descriptor format exactly.
 */
typedef struct {
    union {
        struct {
            uint32_t frame_type    :2;  /**< Frame type */
            uint32_t is_extended   :1;  /**< Extended identifier flag */
            uint32_t is_rtr        :1;  /**< Remote transmission request */
            uint32_t status        :10; /**< Frame status */
            uint32_t dlc           :11; /**< Data length code */
            uint32_t id_0_6        :7;  /**< Identifier bits 0-6 */
            uint32_t id_7_10       :4;  /**< Identifier bits 7-10 */
            uint32_t ext_id        :18; /**< Extended identifier */
            uint32_t reserved_53_55:3;  /**< Reserved bits 53-55 */
            uint32_t crc_0_6       :7;  /**< CRC bits 0-6 */
            uint32_t crc_7_20      :14; /**< CRC bits 7-20 */
            uint32_t sbc           :4;  /**< Stuff bit count */
            uint32_t ide           :1;  /**< Identifier extension */
            uint32_t esi           :1;  /**< Error state indicator */
            uint32_t brs           :1;  /**< Bit rate switch */
            uint32_t reserved_85_95:11; /**< Reserved bits 85-95 */
            uint32_t reserved_96_127;   /**< Reserved bits 96-127 */
            uint32_t timestamp_low;      /**< Lower 32 bits of timestamp */
            uint32_t timestamp_high;     /**< Higher 32 bits of timestamp */
        };
    };
} can_rx_fd_header_t;

/**
 * \brief Receive frame container returned to RX callbacks.
 */
typedef struct {
    union {
        can_rx_classic_header_t classic; /**< Classical CAN header */
        can_rx_fd_header_t fd;          /**< CAN FD header */
        uint32_t raw[CAN_RX_HEADER_RAW_WORDS]; /**< Debug/raw descriptor access only */
    } header;
    uint8_t data[CAN_MAX_DATA_LENGTH];  /**< Frame data payload */
    uint8_t reserved[CAN_RX_DESCRIPTOR_RESERVED_BYTES]; /**< Reserved for cache-line aligned descriptor arrays */
} can_rx_frame_t;

/**
 * \brief Receive filter entry matched against incoming CAN identifiers.
 */
typedef struct {
    uint32_t mask;  /**< Identifier mask */
    uint32_t id;    /**< Identifier value */
    uint32_t flags; /**< Filter flags, Ex ::CAN_FILTER_IDE, ::CAN_FILTER_RTR, or ::CAN_FILTER_FD */
} can_rx_filter_t;

/**
 * \brief Hardware-specific CAN controller configuration.
 */
typedef struct {
    uint32_t watchdog_timeout_us;          /**< Watchdog timeout in microseconds */
    uint32_t ssp_delay;                    /**< Secondary sample point delay */
    can_operating_mode_en mode;            /**< Controller operating mode */
    bool self_ack_enabled;                 /**< Enable controller self-acknowledge */
    bool iso_fd_enabled;                   /**< Enable ISO CAN FD behavior */
    bool fd_disable_sbc;                   /**< Disable CAN FD stuff-bit count handling */
    bool disable_ack_check;                /**< Disable ACK checking for transmitted frames */
    uint8_t max_retransmissions;           /**< Maximum automatic retransmission count */
} can_hw_config_t;

/**
 * \brief Runtime CAN controller configuration.
 */
typedef struct {
    uint32_t timestamp_resolution_ns;      /**< Timestamp resolution in nanoseconds */
    uint32_t classic_bitrate;              /**< Classical CAN bitrate in bps */
    uint32_t fd_bitrate;                   /**< CAN FD bitrate in bps */
    uint32_t classic_sample_point;         /**< Classical CAN sample point in percent */
    uint32_t fd_sample_point;              /**< CAN FD sample point in percent */
    bool ecc_enabled;                      /**< Enable ECC protection for driver buffers */
    can_hw_config_t hw;                    /**< Hardware-specific controller settings */
} can_config_t;

/**
 * \brief CAN TX completion callback type.
 *
 * \param user_data Application-supplied callback context.
 * \param status    Transfer completion status.
 *
 * \note This callback executes in CAN ISR context. Do not call blocking CAN
 * APIs or reconfigure the controller from this callback.
 */
typedef void (*can_tx_handler_t)(void *user_data, can_transfer_status_en status);

/**
 * \brief CAN RX frame callback type.
 *
 * \param user_data Application-supplied callback context.
 * \param frame     Pointer to the received frame. The frame pointer remains
 *                  valid only during the callback.
 *
 * \note This callback executes in CAN ISR context. The frame pointer must not
 * be retained after the callback returns.
 */
typedef void (*can_rx_handler_t)(void *user_data, const can_rx_frame_t *frame);

/**
 * \brief CAN timestamp capture callback type.
 *
 * \param user_data Application-supplied callback context.
 * \param timestamp_low Lower 32 bits of the sampled timestamp.
 * \param timestamp_high Higher 32 bits of the sampled timestamp.
 *
 * \note This callback executes in CAN ISR context. Do not call blocking CAN
 * APIs or reconfigure the controller from this callback.
 */
typedef void (*can_timestamp_handler_t)(void *user_data, uint32_t timestamp_low, uint32_t timestamp_high);

/** \} group_can_data_structures */

/*******************************************************************************
*                             Function Prototypes
*******************************************************************************/
/**
 * \addtogroup group_can_apis
 * \{
 */

/*******************************************************************************
 *                          Function Name: can_init
 ******************************************************************************//**
 *
 * Initialize a CAN instance and reset its software context.
 *
 * \param id
 * CAN controller identifier.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_init(can_instance_en id);

/*******************************************************************************
 *                          Function Name: can_configure
 ****************************************************************************//**
 *
 * Configure driver-owned resources and controller runtime state.
 *
 * \param id
 * CAN controller identifier.
 *
 * \param config
 * Optional runtime configuration, or `NULL` to reuse current defaults.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_configure(can_instance_en id, const can_config_t *config);

/*******************************************************************************
 *                          Function Name: can_deinit
 ****************************************************************************//**
 *
 * Deinitialize a CAN instance and release driver-owned resources.
 *
 * \param id
 * CAN controller identifier.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_deinit(can_instance_en id);

/*******************************************************************************
 *                          Function Name: can_enable
 ****************************************************************************//**
 *
 * Enable CAN controller operation.
 *
 * \param id
 * CAN controller identifier.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_enable(can_instance_en id);

/*******************************************************************************
 *                          Function Name: can_disable
 ****************************************************************************//**
 *
 * Disable CAN controller operation.
 *
 * \param id
 * CAN controller identifier.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_disable(can_instance_en id);

/*******************************************************************************
 *                          Function Name: can_tx
 ****************************************************************************//**
 *
 * Queue a CAN or CAN FD frame for transmission.
 *
 * \param id
 * CAN controller identifier.
 *
 * \param high_priority
 * `true` to use the high-priority TX FIFO, `false` to use the low-priority TX FIFO.
 *
 * \param frame
 * Pointer to transmit frame descriptor.
 *
 * \param time
 * Optional scheduled transmit timestamp, or `NULL` for immediate transmission.
 *
 * \param callback
 * Optional completion callback.
 *
 * \param callback_param
 * Application callback context.
 *
 * \note CAN FD payload lengths must be one of 0-8, 12, 16, 20, 24, 32, 48,
 * or 64 bytes. Applications must provide legal descriptor combinations.
 * Completion callbacks execute in CAN ISR context.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_tx(can_instance_en id, bool high_priority, const can_tx_frame_t *frame,
                     const can_tx_schedule_time_t *time, can_tx_handler_t callback,
                     void *callback_param);

/*******************************************************************************
 *                          Function Name: can_rx_subscribe
 ****************************************************************************//**
 *
 * Install an RX filter and subscribe a callback for matching frames.
 *
 * \param id
 * CAN controller identifier.
 *
 * \param filter
 * Pointer to the RX filter definition.
 *
 * \param callback
 * Callback invoked for matching received frames.
 *
 * \param callback_param
 * Application callback context.
 *
 * \param subid
 * Output subscription identifier on success.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_rx_subscribe(can_instance_en id, const can_rx_filter_t *filter,
                               can_rx_handler_t callback, void *callback_param,
                               int *subid);

/*******************************************************************************
 *                          Function Name: can_rx_unsubscribe
 ****************************************************************************//**
 *
 * Remove a previously installed RX subscription.
 *
 * \param id
 * CAN controller identifier.
 *
 * \param sub_id
 * Subscription identifier returned by ::can_rx_subscribe.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_rx_unsubscribe(can_instance_en id, int sub_id);

/*******************************************************************************
 *                          Function Name: can_set_speed
 ****************************************************************************//**
 *
 * Update Classical CAN/CAN FD bitrates and sample points.
 *
 * \param id
 * CAN controller identifier.
 *
 * \param cl
 * Classical CAN bitrate in bits per second.
 *
 * \param fd
 * CAN FD bitrate in bits per second.
 *
 * \param cl_sample
 * Classical CAN sample point percentage.
 *
 * \param fd_sample
 * CAN FD sample point percentage.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_set_speed(can_instance_en id, int cl, int fd, int cl_sample, int fd_sample);

/*******************************************************************************
 *                          Function Name: can_set_timestamp_sample_handler
 ****************************************************************************//**
 *
 * Register a callback for sampled timestamp capture events.
 *
 * \param id
 * CAN controller identifier.
 *
 * \param callback
 * Timestamp callback function.
 *
 * \param callback_param
 * Application callback context.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_set_timestamp_sample_handler(can_instance_en id, can_timestamp_handler_t callback, void *callback_param);

/*******************************************************************************
 *                          Function Name: can_get_timestamp
 ****************************************************************************//**
 *
 * Read the current timestamp counter and its resolution.
 *
 * \param id
 * CAN controller identifier.
 *
 * \param ts_l
 * Optional output pointer for the lower 32 bits of timestamp.
 *
 * \param ts_h
 * Optional output pointer for the upper 32 bits of timestamp.
 *
 * \param ts_res_ns
 * Optional output pointer for the timestamp resolution in nanoseconds.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_get_timestamp(can_instance_en id, uint32_t *ts_l, uint32_t *ts_h, uint32_t *ts_res_ns);

/*******************************************************************************
 *                          Function Name: can_set_driver_buffer
 ****************************************************************************//**
 *
 * Provide an externally allocated driver buffer block.
 *
 * \param id
 * CAN controller identifier.
 *
 * \param buffer
 * Base address of a 32-byte aligned `can_data_t` storage block. The memory
 * must be accessible by the CAN hardware and compatible with the platform
 * cache-maintenance policy.
 *
 * \param size
 * Size of the supplied storage block in bytes.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_set_driver_buffer(can_instance_en id, void *buffer, size_t size);

/*******************************************************************************
 *                          Function Name: can_enable_interrupt
 ****************************************************************************//**
 *
 * Enable selected hardware interrupt sources.
 *
 * \param id
 * CAN controller identifier.
 *
 * \param mask
 * Interrupt mask composed from ::can_interrupt_en values.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_enable_interrupt(can_instance_en id, uint32_t mask);

/*******************************************************************************
 *                          Function Name: can_enable_all_interrupts
 ****************************************************************************//**
 *
 * Enable all hardware interrupt sources.
 *
 * \param id
 * CAN controller identifier.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_enable_all_interrupts(can_instance_en id);

/*******************************************************************************
 *                          Function Name: can_disable_interrupt
 ****************************************************************************//**
 *
 * Disable selected hardware interrupt sources.
 *
 * \param id
 * CAN controller identifier.
 *
 * \param mask
 * Interrupt mask composed from ::can_interrupt_en values.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_disable_interrupt(can_instance_en id, uint32_t mask);

/*******************************************************************************
 *                          Function Name: can_disable_all_interrupts
 ****************************************************************************//**
 *
 * Disable all hardware interrupt sources.
 *
 * \param id
 * CAN controller identifier.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_disable_all_interrupts(can_instance_en id);

/*******************************************************************************
 *                          Function Name: can_clear_interrupt
 ****************************************************************************//**
 *
 * Clear selected pending hardware interrupt sources.
 *
 * \param id
 * CAN controller identifier.
 *
 * \param mask
 * Interrupt mask composed from ::can_interrupt_en values.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_clear_interrupt(can_instance_en id, uint32_t mask);

/*******************************************************************************
 *                          Function Name: can_clear_all_interrupts
 ****************************************************************************//**
 *
 * Clear all pending hardware interrupt sources.
 *
 * \param id
 * CAN controller identifier.
 *
 * \return \ref can_status_en
 * Status code indicating success or reason for failure.
 *
 *******************************************************************************/
can_status_en can_clear_all_interrupts(can_instance_en id);

/** \} group_can_apis */
/** \} group_can_driver */

#ifdef __cplusplus
}
#endif

#endif /* CAN_H */
