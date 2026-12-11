/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2026 Synaptics Incorporated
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
 * \file    can.c
 *
 * \brief   This file contains API and local functions of the Synaptics CAN driver.
 *
 */
/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <string.h>
#include <stddef.h>
#include "can.h"
#include "cache.h"
#include "clk.h"
#include "irq.h"
#include "can_registers.h"

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/

/** \brief Debug assert helper (no-op if configASSERT is unavailable). */
#ifndef CAN_ASSERT
#if defined(configASSERT)
#define CAN_ASSERT(cond) configASSERT(cond)
#else
#define CAN_ASSERT(cond) ((void)0)
#endif
#endif

/** \brief Default classic CAN bitrate used by the driver configuration. */
#define CAN_CONFIG_SPEED_CLASSIC_HZ             1000000U
/** \brief Default CAN FD bitrate used by the driver configuration. */
#define CAN_CONFIG_SPEED_FD_HZ                  8000000U
/** \brief Default CAN interrupt priority. */
#define CAN_IRQ_DEFAULT_PRIORITY                6U
/** \brief Default classic CAN sample point percentage. */
#define CAN_CONFIG_SPEED_CLASSIC_SAMPLE_POINT   80U
/** \brief Default CAN FD sample point percentage. */
#define CAN_CONFIG_SPEED_FD_SAMPLE_POINT        80U
/** \brief Number of nanoseconds in one second. */
#define CAN_NSEC_PER_SEC                        1000000000ULL
/** \brief Number of microseconds in one second. */
#define CAN_USEC_PER_SEC                        1000000ULL
/** \brief Minimum non-zero watchdog timeout accepted by the driver. */
#define CAN_MIN_WATCHDOG_TIMEOUT_US             1U
/** \brief Maximum timestamp resolution accepted by the driver. */
#define CAN_MAX_TIMESTAMP_RESOLUTION_NS         1000000000ULL
/** \brief Number of percent units in 100%. */
#define CAN_PERCENT_SCALE                       100U
/** \brief Number of PPM units in 100%. */
#define CAN_PPM_SCALE                           1000000ULL
/** \brief Maximum accepted timing error after integer clock division. */
#define CAN_BITRATE_ERROR_MAX_PPM               5000ULL
/** \brief Timestamp increment scaling factor required by the hardware. */
#define CAN_TIMESTAMP_INCREMENT_SCALE           0x20000U
/** \brief Default timestamp increment register value. */
#define CAN_TIMESTAMP_INCREMENT_DEFAULT         0x8000U
/** \brief Software reset settle delay in microseconds. */
#define CAN_SOFT_RESET_DELAY_US                 1U
/** \brief Encoded TX completion status for successful transmit. */
#define CAN_TX_COMPLETE_STATUS_OK               0
/** \brief Encoded TX completion status for aborted transmit. */
#define CAN_TX_COMPLETE_STATUS_ABORT            (-1)
/** \brief Internal helper failure return code. */
#define CAN_INTERNAL_ERROR                      (-1)
/** \brief Number of ECC parity bits used by the hardware ECC scheme. */
#define CAN_ECC_PARITY_BITS                     7U
/** \brief Number of bytes in one 32-bit word. */
#define CAN_DWORD_BYTES                         4U
/** \brief Cache line size used by CAN descriptor arrays. */
#define CAN_CACHE_LINE_BYTES                    CACHE_LINE_SIZE
/** \brief Minimum alignment required for externally supplied CAN buffers. */
#define CAN_DRIVER_BUFFER_ALIGNMENT             CAN_CACHE_LINE_BYTES
/** \brief Primary interrupt mask register index. */
#define CAN_INTERRUPT_MASK_PRIMARY              0U
/** \brief Secondary interrupt mask register index. */
#define CAN_INTERRUPT_MASK_SECONDARY            1U
/** \brief Register field value for disabled state. */
#define CAN_REG_FIELD_DISABLE                   0U
/** \brief Register field value for enabled state. */
#define CAN_REG_FIELD_ENABLE                    1U
/** \brief Divisor used to derive synchronization segment timing. */
#define CAN_SYNC_SEG_DIVISOR                    4U
/** \brief Divisor used to derive half-bit timing fields. */
#define CAN_TIMING_HALF_DIVISOR                 2U
/** \brief Minimum bit time accepted by the timing calculator. */
#define CAN_MIN_BIT_TIME_CLOCKS                 2U
/** \brief Minimum phase-segment-1 timing accepted by hardware programming. */
#define CAN_MIN_PHASE1_CLOCKS                   1U
/** \brief Register fields that encode N cycles as N-1. */
#define CAN_REGISTER_OFFSET_ADJUST              1U
/** \brief Shift used to assemble standard-ID upper bits. */
#define CAN_STD_ID_UPPER_SHIFT                  7U
/** \brief Shift used to place standard ID bits above low extended-ID bits. */
#define CAN_EXT_ID_COMPOSE_SHIFT                18U
/** \brief Number of low extended-ID bits stored in `ext_id` field. */
#define CAN_EXT_ID_LOW_BITS                     18U
/** \brief Nibble mask used by portable parity calculation. */
#define CAN_ECC_PARITY_NIBBLE_MASK              0x0FU
/** \brief Nibble parity lookup used by portable parity calculation. */
#define CAN_ECC_PARITY_NIBBLE_LOOKUP            0x6996U
/** \brief Single-bit mask used to extract calculated parity bits. */
#define CAN_ECC_PARITY_BIT_MASK                 1U
/** \brief PRIMASK bit value indicating interrupts were already disabled. */
#define CAN_PRIMASK_IRQ_DISABLED                1U
/** \brief Invalid subscription identifier marker. */
#define CAN_SUBID_INVALID                       (-1)
/** \brief Minimum allowed classic sample point percentage. */
#define CAN_CLASSIC_SAMPLE_POINT_MIN            50
/** \brief Maximum allowed classic sample point percentage. */
#define CAN_CLASSIC_SAMPLE_POINT_MAX            90
/** \brief Minimum allowed FD sample point percentage. */
#define CAN_FD_SAMPLE_POINT_MIN                 1
/** \brief Maximum allowed FD sample point percentage. */
#define CAN_FD_SAMPLE_POINT_MAX                 90
/** \brief Encoded type bits carried in used-buffer pointers. */
#define CAN_USED_BUFFER_TYPE_MASK               0x3U
/** \brief Used-buffer entry identifying a completed TX frame. */
#define CAN_USED_BUFFER_TYPE_TX                 0x1U
/** \brief Used-buffer entry identifying a completed RX frame. */
#define CAN_USED_BUFFER_TYPE_RX                 0x2U
/** \brief Used-buffer entry identifying an aborted TX frame. */
#define CAN_USED_BUFFER_TYPE_TX_ABORT           0x3U
/** \brief Default maximum automatic retransmission attempts. */
#define CAN_DEFAULT_MAX_RETRANSMISSIONS         20U
/** \brief Byte pattern used to initialize signed subscription slots to -1. */
#define CAN_SUBID_MAPPING_INVALID_PATTERN       0xFF
/** \brief Invalid TX descriptor slot marker. */
#define CAN_TX_SLOT_INVALID                     (-1)
/** \brief Maximum timestamp high/low/high read retries. */
#define CAN_TIMESTAMP_READ_RETRY_MAX            8U
/** \brief Maximum invalid used-buffer FIFO entries tolerated in one ISR pass. */
#define CAN_USED_BUFFER_INVALID_LIMIT           4U
/** \brief Maximum SSP delay accepted by the driver. */
#define CAN_MAX_SSP_DELAY                       UINT8_MAX
/** \brief Maximum retransmission count accepted by the driver. */
#define CAN_MAX_RETRANSMISSIONS                 31U
/** \brief Number of DLC table entries for CAN FD. */
#define CAN_FD_DLC_TABLE_SIZE                   16U
/** \brief First linear payload/DLC value shared by Classical CAN and CAN FD. */
#define CAN_DLC_LINEAR_MAX                      CAN_MAX_DATA_LENGTH_CLASSIC
/** \brief First nonlinear CAN FD DLC code. */
#define CAN_FD_DLC_12_BYTES_CODE                9U
/** \brief CAN FD DLC code for 16-byte payloads. */
#define CAN_FD_DLC_16_BYTES_CODE                10U
/** \brief CAN FD DLC code for 20-byte payloads. */
#define CAN_FD_DLC_20_BYTES_CODE                11U
/** \brief CAN FD DLC code for 24-byte payloads. */
#define CAN_FD_DLC_24_BYTES_CODE                12U
/** \brief CAN FD DLC code for 32-byte payloads. */
#define CAN_FD_DLC_32_BYTES_CODE                13U
/** \brief CAN FD DLC code for 48-byte payloads. */
#define CAN_FD_DLC_48_BYTES_CODE                14U
/** \brief CAN FD DLC code for 64-byte payloads. */
#define CAN_FD_DLC_64_BYTES_CODE                15U
/** \brief CAN FD payload threshold for DLC code 0. */
#define CAN_FD_PAYLOAD_0_BYTES                  0U
/** \brief CAN FD payload threshold for DLC code 1. */
#define CAN_FD_PAYLOAD_1_BYTES                  1U
/** \brief CAN FD payload threshold for DLC code 2. */
#define CAN_FD_PAYLOAD_2_BYTES                  2U
/** \brief CAN FD payload threshold for DLC code 3. */
#define CAN_FD_PAYLOAD_3_BYTES                  3U
/** \brief CAN FD payload threshold for DLC code 4. */
#define CAN_FD_PAYLOAD_4_BYTES                  4U
/** \brief CAN FD payload threshold for DLC code 5. */
#define CAN_FD_PAYLOAD_5_BYTES                  5U
/** \brief CAN FD payload threshold for DLC code 6. */
#define CAN_FD_PAYLOAD_6_BYTES                  6U
/** \brief CAN FD payload threshold for DLC code 7. */
#define CAN_FD_PAYLOAD_7_BYTES                  7U
/** \brief CAN FD payload threshold for DLC code 8. */
#define CAN_FD_PAYLOAD_8_BYTES                  CAN_MAX_DATA_LENGTH_CLASSIC
/** \brief CAN FD payload threshold for DLC code 9. */
#define CAN_FD_PAYLOAD_12_BYTES                 12U
/** \brief CAN FD payload threshold for DLC code 10. */
#define CAN_FD_PAYLOAD_16_BYTES                 16U
/** \brief CAN FD payload threshold for DLC code 11. */
#define CAN_FD_PAYLOAD_20_BYTES                 20U
/** \brief CAN FD payload threshold for DLC code 12. */
#define CAN_FD_PAYLOAD_24_BYTES                 24U
/** \brief CAN FD payload threshold for DLC code 13. */
#define CAN_FD_PAYLOAD_32_BYTES                 32U
/** \brief CAN FD payload threshold for DLC code 14. */
#define CAN_FD_PAYLOAD_48_BYTES                 48U
/** \brief CAN FD payload threshold for DLC code 15. */
#define CAN_FD_PAYLOAD_64_BYTES                 64U
/** \brief Low 64-bit bitmap for valid CAN FD payload lengths 0..63. */
#define CAN_FD_VALID_PAYLOAD_MASK_LOW           \
    ((1ULL << CAN_FD_PAYLOAD_0_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_1_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_2_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_3_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_4_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_5_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_6_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_7_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_8_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_12_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_16_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_20_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_24_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_32_BYTES) | \
     (1ULL << CAN_FD_PAYLOAD_48_BYTES))
/** \brief Default interrupt mask enabled during runtime configuration. */
#define CAN_DEFAULT_INTERRUPT_MASK              \
    (CAN_INTR_STATUS_MASK(RX_PTR_BUFS_FIFO_ALMOST_EMPTY) | \
     CAN_INTR_STATUS_MASK(USED_BUFFERS_NOT_EMPTY) | \
     CAN_INTR_STATUS_MASK(CLOSING_GOOD_RX_FRAME) | \
     CAN_INTR_STATUS_MASK(TX_RETRANSMIT_REQUEST) | \
     CAN_INTR_STATUS_MASK(INCREMENT_REC_8) | \
     CAN_INTR_STATUS_MASK(INCREMENT_REC_1) | \
     CAN_INTR_STATUS_MASK(INCREMENT_TEC_8) | \
     CAN_INTR_STATUS_MASK(ERROR_FRAME_DETECTED_SYS) | \
     CAN_INTR_STATUS_MASK(ABORTS_HAPPENED_SYS) | \
     CAN_INTR_STATUS_MASK(CLTX_NOACK) | \
     CAN_INTR_STATUS_MASK(FDTX_NOACK) | \
     CAN_INTR_STATUS_MASK(BUS_STATE1) | \
     CAN_INTR_STATUS_MASK(BUS_STATE2) | \
     CAN_INTR_STATUS_MASK(PANIC_TX_START_FAILED) | \
     CAN_INTR_STATUS_MASK(PANIC_TX_WRONG_FRAME) | \
     CAN_INTR_STATUS_MASK(PANICS) | \
     CAN_INTR_STATUS_MASK(CLTX_GOOD) | \
     CAN_INTR_STATUS_MASK(FDTX_GOOD))

#define CAN_READ_BUFFER_USED_BYTES \
    ((sizeof(can_tx_frame_t) * CAN_TX_FIFO_LEN) + \
     (sizeof(can_hw_filter_t) * CAN_RX_FILTER_LEN))
/** \brief Padding bytes required to keep write buffer cache-line aligned. */
#define CAN_READ_BUFFER_ALIGNMENT_PAD_BYTES \
    ((CAN_CACHE_LINE_BYTES - \
      (CAN_READ_BUFFER_USED_BYTES % CAN_CACHE_LINE_BYTES)) % CAN_CACHE_LINE_BYTES)

#define CAN_TX_ECC_BYTES \
    (sizeof(can_tx_frame_t) / CAN_DWORD_BYTES)
#define CAN_RX_ECC_BYTES \
    (sizeof(can_rx_frame_t) / CAN_DWORD_BYTES)
#define CAN_FILTER_ECC_BYTES \
    (sizeof(can_hw_filter_t) / CAN_DWORD_BYTES)

#define CAN_ECC_SYNDROME_0                      0xC14840FFU
#define CAN_ECC_SYNDROME_1                      0x2124FF90U
#define CAN_ECC_SYNDROME_2                      0x6CFF0808U
#define CAN_ECC_SYNDROME_3                      0xFF01A444U
#define CAN_ECC_SYNDROME_4                      0x16F092A6U
#define CAN_ECC_SYNDROME_5                      0x101F7161U
#define CAN_ECC_SYNDROME_6                      0x8A820F1BU
/** \brief Interrupt sources supported by the public interrupt-control APIs. */
#define CAN_SUPPORTED_INTERRUPT_MASK            \
    (CAN_INTERRUPT_OVERLOAD_DETECTED | \
     CAN_INTERRUPT_CLOSING_GOOD_RX_FRAME | \
     CAN_INTERRUPT_TX_RETRANSMIT_REQUEST | \
     CAN_INTERRUPT_INCREMENT_REC_8 | \
     CAN_INTERRUPT_INCREMENT_REC_1 | \
     CAN_INTERRUPT_INCREMENT_TEC_8 | \
     CAN_INTERRUPT_ERROR_FRAME_DETECTED | \
     CAN_INTERRUPT_ABORTS_HAPPENED | \
     CAN_INTERRUPT_TX_FIFO_EMPTY | \
     CAN_INTERRUPT_RX_PTR_BUFS_FIFO_ALMOST_EMPTY | \
     CAN_INTERRUPT_RX_PTR_BUFS_FIFO_EMPTY | \
     CAN_INTERRUPT_USED_BUFFERS_NOT_EMPTY | \
     CAN_INTERRUPT_CLTX_NOACK | \
     CAN_INTERRUPT_FDTX_NOACK | \
     CAN_INTERRUPT_CLTX_GOOD | \
     CAN_INTERRUPT_FDTX_GOOD | \
     CAN_INTERRUPT_BUS_STATE1 | \
     CAN_INTERRUPT_BUS_STATE2 | \
     CAN_INTERRUPT_WATCHDOG | \
     CAN_INTERRUPT_GAP | \
     CAN_INTERRUPT_PANIC_NO_BUFFERS | \
     CAN_INTERRUPT_PANIC_TX_BYTE_UNAVAILABLE | \
     CAN_INTERRUPT_PANIC_TX_START_FAILED | \
     CAN_INTERRUPT_PANIC_TX_WRONG_FRAME | \
     CAN_INTERRUPT_CANNOT_FIX | \
     CAN_INTERRUPT_FIXED | \
     CAN_INTERRUPT_PANICS | \
     CAN_INTERRUPT_ILLEGAL_PARITY | \
     CAN_INTERRUPT_ILLEGAL_SM_STATES | \
     CAN_INTERRUPT_NEW_SAMPLE_TIMESTAMP)

#if UINTPTR_MAX > UINT32_MAX
#error "CAN hardware address registers are 32-bit; CAN buffers must be 32-bit addressable."
#endif

_Static_assert((CAN_CACHE_LINE_BYTES != 0u) &&
               ((CAN_CACHE_LINE_BYTES & (CAN_CACHE_LINE_BYTES - 1u)) == 0u),
               "CAN cache line size must be a power of two.");
_Static_assert((sizeof(can_tx_frame_t) % CAN_DWORD_BYTES) == 0u,
               "TX frame size must be DWORD aligned.");
_Static_assert((sizeof(can_rx_frame_t) % CAN_DWORD_BYTES) == 0u,
               "RX frame size must be DWORD aligned.");
_Static_assert(CAN_TX_FIFO_LEN <= UINT8_MAX, "TX FIFO length overflow.");
_Static_assert(CAN_RX_FIFO_LEN <= UINT8_MAX, "RX FIFO length overflow.");

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/
/**
 * \brief Software-visible read buffer layout programmed into the CAN block.
 */
typedef struct {
    uint32_t mask;       /**< Identifier mask */
    uint32_t id;         /**< Identifier value */
} can_hw_filter_t;

/**
 * \brief Bit timing values programmed into the CAN controller.
 */
typedef struct {
    uint32_t baud;       /**< Bit time in core clock cycles */
    uint32_t jump;       /**< Synchronization jump width */
    uint32_t end_sync;   /**< End of synchronization segment */
    uint32_t end_prop;   /**< End of propagation segment */
    uint32_t end_phase1; /**< End of phase 1 segment */
} can_timing_t;

/**
 * \brief Software-visible read buffer layout programmed into the CAN block.
 */
typedef struct {
    can_tx_frame_t tx_frames[CAN_TX_FIFO_LEN];                  /**< Transmit frame descriptors. */
    can_hw_filter_t rx_filters[CAN_RX_FILTER_LEN];              /**< Receive filter descriptors. */
    uint8_t alignment_pad[CAN_READ_BUFFER_ALIGNMENT_PAD_BYTES];  /**< Cache-line alignment padding. */
} can_read_buffer_t;

/**
 * \brief Software-visible write buffer layout programmed into the CAN block.
 */
typedef struct {
    can_rx_frame_t rx_frames[CAN_RX_FIFO_LEN]; /**< Receive frame descriptors. */
} can_write_buffer_t;

/**
 * \brief ECC shadow storage matching the CAN read/write buffer layout.
 */
typedef struct {
    /** ECC bytes for read-side TX frames and RX filters. */
    struct {
        uint8_t tx_frames[CAN_TX_FIFO_LEN][CAN_TX_ECC_BYTES];        /**< TX frame ECC bytes. */
        uint8_t rx_filters[CAN_RX_FILTER_LEN][CAN_FILTER_ECC_BYTES]; /**< RX filter ECC bytes. */
    } read;

    /** ECC bytes for write-side RX frames. */
    struct {
        uint8_t rx_frames[CAN_RX_FIFO_LEN][CAN_RX_ECC_BYTES]; /**< RX frame ECC bytes. */
    } write;
} can_ecc_buffer_t;

/**
 * \brief Aggregate memory block shared with the CAN hardware instance.
 */
typedef struct can_data {
    can_read_buffer_t r_buffer;   /**< Hardware read buffer. */
    can_write_buffer_t w_buffer;  /**< Hardware write buffer. */
    can_ecc_buffer_t ecc_buffer;  /**< ECC shadow buffer. */
} can_data_t;

/**
 * \brief Tracks ownership and completion callback state for one TX slot.
 */
typedef struct {
    can_tx_handler_t callback; /**< Completion callback for this TX slot. */
    void *callback_param;      /**< Application callback context. */
    bool in_use;               /**< Slot ownership flag. */
} can_tx_task_info_t;

/**
 * \brief Deferred TX callback event.
 */
typedef struct {
    can_tx_handler_t callback;          /**< Completion callback. */
    void *callback_param;               /**< Application callback context. */
    can_transfer_status_en status;      /**< Completion status. */
} can_tx_callback_event_t;

/**
 * \brief Tracks one installed RX filter and its subscription callback state.
 */
typedef struct {
    can_rx_handler_t callback; /**< Receive callback for this filter. */
    void *callback_param;      /**< Application callback context. */
    int subid;                 /**< Public subscription identifier. */
    uint32_t flags;            /**< Software filter flags. */
    bool in_use;               /**< Filter ownership flag. */
} can_rx_filter_info_t;

/**
 * \brief Direction-specific TX runtime state.
 */
typedef struct {
    can_tx_task_info_t task_info[CAN_TX_FIFO_LEN];  /**< TX slot state. */
    can_tx_callback_event_t callback_events[CAN_TX_FIFO_LEN]; /**< Deferred TX callback events. */
    uint8_t task_count;                             /**< Number of active TX slots. */
    uint8_t callback_head;                          /**< Next callback event to dispatch. */
    uint8_t callback_tail;                          /**< Next callback event slot to fill. */
    uint8_t callback_count;                         /**< Number of queued callback events. */
} can_tx_runtime_t;

/**
 * \brief Direction-specific RX runtime state.
 */
typedef struct {
    can_rx_filter_info_t filter_info[CAN_RX_FILTER_LEN]; /**< RX filter state. */
    int16_t subid_mapping[CAN_RX_FILTER_LEN];            /**< Subscription-to-filter map. */
    uint8_t last_subid_idx;                              /**< Next subscription search index. */
    uint8_t filter_count;                                /**< Number of active RX filters. */
    bool filter_count_changed;                           /**< Deferred filter compaction flag. */
} can_rx_runtime_t;

/**
 * \brief Per-instance software runtime state for the CAN driver.
 */
typedef struct {
    can_tx_runtime_t tx;                                /**< TX runtime state. */
    can_rx_runtime_t rx;                                /**< RX runtime state. */
    uint32_t timestamp_resolution_ns;                   /**< Timestamp resolution. */
    can_timestamp_handler_t timestamp_handler;          /**< Timestamp callback. */
    void *timestamp_callback_param;                     /**< Timestamp callback context. */
    bool isr_running;                                   /**< ISR execution flag. */
    bool is_running;                                    /**< Controller operational flag. */
    bool is_initialized;                                /**< Instance initialization flag. */
    bool is_configured;                                 /**< Runtime configuration flag. */
} can_status_t;

/**
 * \brief CAN runtime context structure.
 *
 * Holds complete configuration, hardware status, buffers, and callbacks for a CAN instance.
 */
typedef struct can_ctx {
    CAN_REG_Type *base;                    /**< Pointer to CAN peripheral base address */
    int int_vec_num;                       /**< Interrupt vector number */
    uint8_t id;                            /**< CAN instance ID */
    clk_ids_en clk_id;                     /**< Clock ID for CAN */
    uint32_t tx_fifo_len;                  /**< SoC TX FIFO descriptor count */
    uint32_t rx_fifo_len;                  /**< SoC RX FIFO descriptor count */
    uint32_t rx_filter_len;                /**< SoC RX filter pair count */
    can_data_t *data;                      /**< Shared memory block used by the CAN controller */
    can_config_t cfg;                      /**< CAN configuration parameters */
    can_status_t stat;                     /**< CAN runtime status */
    bool user_assigned_buffer;             /**< Active data buffer was provided by the user */
} can_ctx_t;

/*******************************************************************************
*                              Variable Definitions
*******************************************************************************/

#define CAN_CTX(ID, BASE, IRQn, CLK, TX_FIFO, RX_FIFO, RX_FILTER) \
    static can_ctx_t ctx_##ID = {                                 \
        .base           = (CAN_REG_Type *)(BASE),                 \
        .int_vec_num    = IRQn,                                   \
        .clk_id         = CLK,                                    \
        .id             = ID,                                     \
        .tx_fifo_len    = TX_FIFO,                                \
        .rx_fifo_len    = RX_FIFO,                                \
        .rx_filter_len  = RX_FILTER,                              \
    };
SOC_CAN_LIST
#undef CAN_CTX

/** \brief Lookup table mapping CAN instance IDs to their runtime contexts. */
static can_ctx_t * const can_ctx_map[CAN_COUNT] = {
    #define CAN_CTX(ID, BASE, IRQ, CLK, TX_FIFO, RX_FIFO, RX_FILTER) (&ctx_##ID),
    SOC_CAN_LIST
    #undef CAN_CTX
};

/** \brief Driver-owned deterministic storage used when the application does not provide a buffer. */
static _Alignas(CAN_DRIVER_BUFFER_ALIGNMENT) can_data_t can_data_pool[CAN_COUNT];

/** \brief Default runtime configuration applied during runtime reset. */
static const can_config_t can_config_default = {
    .classic_bitrate = CAN_CONFIG_SPEED_CLASSIC_HZ,
    .fd_bitrate = CAN_CONFIG_SPEED_FD_HZ,
    .classic_sample_point = CAN_CONFIG_SPEED_CLASSIC_SAMPLE_POINT,
    .fd_sample_point = CAN_CONFIG_SPEED_FD_SAMPLE_POINT,
    .ecc_enabled = true,
    .hw = {
        .mode = CAN_MODE_NORMAL,
        .max_retransmissions = CAN_DEFAULT_MAX_RETRANSMISSIONS,
    },
};

/** \brief ECC syndrome masks used to compute the 7-bit parity code. */
static const uint32_t can_ecc_syndrome[CAN_ECC_PARITY_BITS] = {
    CAN_ECC_SYNDROME_0,
    CAN_ECC_SYNDROME_1,
    CAN_ECC_SYNDROME_2,
    CAN_ECC_SYNDROME_3,
    CAN_ECC_SYNDROME_4,
    CAN_ECC_SYNDROME_5,
    CAN_ECC_SYNDROME_6,
};

/** \brief Convert an interrupt field token into the corresponding status bit mask. */
#define CAN_INTR_STATUS_MASK(field) \
    (CAN_INTERRUPTS_FROM_HW__##field##_MASK)

/** \brief Test whether a specific interrupt source is pending. */
#define CAN_INTR_PENDING(status, field) \
    (((status) & CAN_INTR_STATUS_MASK(field)) != 0u)

/** \brief Disable one interrupt source in interrupt mask register 0. */
#define CAN_INTR_DISABLE(field) \
    (CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_PRIMARY) &= ~CAN_INTR_STATUS_MASK(field))

/** \brief Clear one interrupt source in the hardware status register. */
#define CAN_INTR_CLEAR(field) \
    (CAN_INTERRUPTS_FROM_HW(ctx->base) = CAN_INTR_STATUS_MASK(field))

/** \brief Handle a pending interrupt by clearing it. */
#define CAN_ISR_HANDLE(field)                                            \
    do {                                                                 \
        if (CAN_INTR_PENDING(intr_stat, field)) {                        \
            CAN_INTR_CLEAR(field);                                       \
        }                                                                \
    } while (0)

/** \brief Handle and then disable a pending interrupt source. */
#define CAN_ISR_HANDLE_AND_DISABLE(field)                                \
    do {                                                                 \
        if (CAN_INTR_PENDING(intr_stat, field)) {                        \
            CAN_INTR_CLEAR(field);                                       \
            CAN_INTR_DISABLE(field);                                     \
        }                                                                \
    } while (0)

/** \brief Read the hardware bus-state field and map it to the public enum. */
static can_bus_state_en can_read_bus_state(can_ctx_t *ctx)
{
    uint32_t status;
    uint32_t bus_state;

    CAN_ASSERT(ctx);
    if (!ctx) {
        return CAN_BUS_BUS_OFF;
    }

    status = CAN_STATUS(ctx->base);
    bus_state = GET_REG_FIELD(status, CAN_STATUS__STATUS_BUS_STATE_POS,
                              CAN_STATUS__STATUS_BUS_STATE_WIDTH);

    if (bus_state >= (uint32_t)CAN_BUS_BUS_OFF) {
        return CAN_BUS_BUS_OFF;
    }

    return (can_bus_state_en)bus_state;
}

/** \brief Fail fast when the controller is already bus-off. */
static can_status_en can_check_bus_ready(can_ctx_t *ctx)
{
    if (can_read_bus_state(ctx) == CAN_BUS_BUS_OFF) {
        return CAN_ERROR_BUS_OFF;
    }

    return CAN_OK;
}

/** \brief Enter a short critical section used around shared ISR state. */
static uint32_t can_enter_critical(void)
{
    uint32_t primask = __get_PRIMASK();

    __disable_irq();
    __DSB();
    __ISB();
    return primask;
}

/** \brief Leave a critical section while preserving the previous IRQ state. */
static void can_exit_critical(uint32_t primask)
{
    __DSB();
    if ((primask & CAN_PRIMASK_IRQ_DISABLED) == 0u) {
        __enable_irq();
        __ISB();
    }
}

/** \brief Disable CPU IRQ delivery and synchronize the execution stream. */
static void can_disable_irq(can_ctx_t *ctx)
{
    (void)irq_disable((unsigned int)ctx->int_vec_num);
    (void)irq_clear_pending((unsigned int)ctx->int_vec_num);
    __DSB();
    __ISB();
}

/** \brief Return a pointer aligned for hardware descriptor and cache access. */
static inline uintptr_t can_align_up(uintptr_t value, uintptr_t alignment)
{
    CAN_ASSERT((alignment != 0u) && ((alignment & (alignment - 1u)) == 0u));
    if ((alignment == 0u) || ((alignment & (alignment - 1u)) != 0u)) {
        return value;
    }

    return (value + (alignment - 1u)) & ~(alignment - 1u);
}

/** \brief Clean one descriptor range before handing it to CAN hardware. */
static void can_cache_clean_desc(void *ptr, uint32_t size)
{
    uintptr_t start;
    uintptr_t end;

    if (!ptr || (size == 0u)) {
        return;
    }

    start = (uintptr_t)ptr & ~((uintptr_t)CAN_CACHE_LINE_BYTES - 1u);
    end = can_align_up((uintptr_t)ptr + size, CAN_CACHE_LINE_BYTES);

    if (cache_clean_addr((void *)start, (uint32_t)(end - start)) != CACHE_OK) {
        CAN_ASSERT(false);
    }
}

/** \brief Invalidate one descriptor range after CAN hardware writes it. */
static void can_cache_invalidate_desc(void *ptr, uint32_t size)
{
    uintptr_t start;
    uintptr_t end;

    if (!ptr || (size == 0u)) {
        return;
    }

    start = (uintptr_t)ptr & ~((uintptr_t)CAN_CACHE_LINE_BYTES - 1u);
    end = can_align_up((uintptr_t)ptr + size, CAN_CACHE_LINE_BYTES);

    if (cache_invalidate_addr(CACHE_TYPE_DATA, (void *)start,
                              (uint32_t)(end - start)) != CACHE_OK) {
        CAN_ASSERT(false);
    }
}

/** \brief Clean active hardware RX filter entries and their ECC shadow. */
static void can_cache_clean_filter_table(can_ctx_t *ctx, uint32_t active_count)
{
    uint32_t clean_count;

    if (!ctx || !ctx->data) {
        return;
    }

    clean_count = (active_count <= ctx->rx_filter_len) ? active_count : ctx->rx_filter_len;
    if (clean_count == 0u) {
        return;
    }

    can_cache_clean_desc(ctx->data->r_buffer.rx_filters,
                         (uint32_t)(clean_count *
                                    sizeof(ctx->data->r_buffer.rx_filters[0])));
    if (ctx->cfg.ecc_enabled) {
        can_cache_clean_desc(ctx->data->ecc_buffer.read.rx_filters,
                             (uint32_t)(clean_count *
                                        sizeof(ctx->data->ecc_buffer.read.rx_filters[0])));
    }
}

/** \brief Check that a hardware-used pointer maps exactly to one descriptor slot. */
static bool can_buffer_ptr_valid(uintptr_t ptr, uintptr_t base, size_t elem_size,
                                 uint32_t elem_count)
{
    uintptr_t end;
    uintptr_t offset;

    if ((elem_size == 0u) || (elem_count == 0u)) {
        return false;
    }

    end = base + (elem_size * elem_count);
    if ((ptr < base) || (ptr >= end)) {
        return false;
    }

    offset = ptr - base;
    return ((offset % elem_size) == 0u);
}

/*******************************************************************************
*                              Function Definitions
*******************************************************************************/
/**
 * \brief Reset runtime configuration, queues, counters, and subscription state.
 *
 * \param ctx CAN instance context.
 * \param id CAN instance ID.
 * \param preserve_initialized Preserve the initialized state flag when true.
 */
static void can_reset_runtime_state(can_ctx_t *ctx, bool preserve_initialized)
{
    bool initialized;

    initialized = (preserve_initialized && ctx->stat.is_initialized);
    ctx->cfg = can_config_default;
    memset(&ctx->stat, 0, sizeof(ctx->stat));
    memset(ctx->stat.rx.subid_mapping, CAN_SUBID_MAPPING_INVALID_PATTERN,
           sizeof(ctx->stat.rx.subid_mapping));
    ctx->stat.is_initialized = initialized;
    ctx->stat.is_configured = false;
}

/**
 * \brief Convert a CAN FD payload length in bytes to the encoded DLC value.
 *
 * \param data_length Payload length in bytes.
 *
 * \return Encoded CAN FD DLC value.
 */
static inline uint32_t can_fd_bytes_to_dlc(uint32_t data_length)
{
    if (data_length <= CAN_DLC_LINEAR_MAX) {
        return data_length;
    }
    if (data_length <= CAN_FD_PAYLOAD_12_BYTES) {
        return CAN_FD_DLC_12_BYTES_CODE;
    }
    if (data_length <= CAN_FD_PAYLOAD_16_BYTES) {
        return CAN_FD_DLC_16_BYTES_CODE;
    }
    if (data_length <= CAN_FD_PAYLOAD_20_BYTES) {
        return CAN_FD_DLC_20_BYTES_CODE;
    }
    if (data_length <= CAN_FD_PAYLOAD_24_BYTES) {
        return CAN_FD_DLC_24_BYTES_CODE;
    }
    if (data_length <= CAN_FD_PAYLOAD_32_BYTES) {
        return CAN_FD_DLC_32_BYTES_CODE;
    }
    if (data_length <= CAN_FD_PAYLOAD_48_BYTES) {
        return CAN_FD_DLC_48_BYTES_CODE;
    }

    return CAN_FD_DLC_64_BYTES_CODE;
}

/**
 * \brief Convert an encoded CAN FD DLC value to payload length in bytes.
 *
 * \param dlc Encoded CAN FD DLC value.
 *
 * \return Decoded payload length in bytes, or 0 for an invalid DLC.
 */
static inline uint32_t can_fd_dlc_to_bytes(uint32_t dlc)
{
    if (dlc <= CAN_DLC_LINEAR_MAX) {
        return dlc;
    }

    switch (dlc) {
        case CAN_FD_DLC_12_BYTES_CODE:
            return CAN_FD_PAYLOAD_12_BYTES;
        case CAN_FD_DLC_16_BYTES_CODE:
            return CAN_FD_PAYLOAD_16_BYTES;
        case CAN_FD_DLC_20_BYTES_CODE:
            return CAN_FD_PAYLOAD_20_BYTES;
        case CAN_FD_DLC_24_BYTES_CODE:
            return CAN_FD_PAYLOAD_24_BYTES;
        case CAN_FD_DLC_32_BYTES_CODE:
            return CAN_FD_PAYLOAD_32_BYTES;
        case CAN_FD_DLC_48_BYTES_CODE:
            return CAN_FD_PAYLOAD_48_BYTES;
        case CAN_FD_DLC_64_BYTES_CODE:
            return CAN_FD_PAYLOAD_64_BYTES;
        default:
            break;
    }

    return 0u;
}

/** \brief Check whether a CAN FD payload length is representable by DLC. */
static bool can_fd_payload_valid(uint32_t len)
{
    if (len == CAN_FD_PAYLOAD_64_BYTES) {
        return true;
    }

    if (len >= CAN_FD_PAYLOAD_64_BYTES) {
        return false;
    }

    return (((CAN_FD_VALID_PAYLOAD_MASK_LOW >> len) & 1ULL) != 0ULL);
}

/**
 * \brief Determine whether a TX frame should be treated as CAN FD.
 *
 * \param tx_frame Pointer to the frame under validation.
 *
 * \return `true` when the frame requires CAN FD encoding, otherwise `false`.
 */
static inline bool can_tx_frame_is_fd(const can_tx_frame_t *tx_frame)
{
    CAN_ASSERT(tx_frame);
    if (!tx_frame) {
        return false;
    }

    return (tx_frame->header.signal_desc.fields.frame_type == CAN_FRAME_FD);
}

/** \brief Calculate one timing register set from bitrate/sample point. */
static can_status_en can_calculate_timing(uint32_t core_clk_hz, uint32_t bitrate,
                                          uint32_t sample_point,
                                          can_timing_t *timing)
{
    uint32_t bit_time;
    uint32_t half;
    uint32_t phase1;
    uint64_t actual;
    uint64_t error_ppm;

    if ((core_clk_hz == 0u) || (bitrate == 0u) || !timing) {
        return CAN_ERROR_PARAMETER;
    }

    bit_time = (uint32_t)(((uint64_t)core_clk_hz + (bitrate / 2u)) / bitrate);
    if (bit_time < CAN_MIN_BIT_TIME_CLOCKS) {
        return CAN_ERROR_PARAMETER;
    }

    actual = (uint64_t)core_clk_hz / bit_time;
    error_ppm = (actual > bitrate) ?
                ((actual - bitrate) * CAN_PPM_SCALE) / bitrate :
                (((uint64_t)bitrate - actual) * CAN_PPM_SCALE) / bitrate;
    if (error_ppm > CAN_BITRATE_ERROR_MAX_PPM) {
        return CAN_ERROR_PARAMETER;
    }

    half = bit_time / CAN_TIMING_HALF_DIVISOR;
    phase1 = (uint32_t)((((uint64_t)bit_time * sample_point) +
                         (CAN_PERCENT_SCALE / 2u)) / CAN_PERCENT_SCALE);
    if ((half == 0u) ||
        (phase1 < CAN_MIN_PHASE1_CLOCKS) ||
        (phase1 >= bit_time) ||
        ((bit_time / CAN_SYNC_SEG_DIVISOR) == 0u)) {
        return CAN_ERROR_PARAMETER;
    }

    timing->baud = bit_time;
    timing->jump = half;
    timing->end_sync = bit_time / CAN_SYNC_SEG_DIVISOR;
    timing->end_prop = half - CAN_REGISTER_OFFSET_ADJUST;
    timing->end_phase1 = phase1;
    if ((timing->jump == 0u) ||
        (timing->jump >= bit_time) ||
        (timing->end_sync >= bit_time) ||
        (timing->end_prop >= bit_time) ||
        (timing->end_phase1 >= bit_time)) {
        return CAN_ERROR_PARAMETER;
    }

    return CAN_OK;
}

/**
 * \brief   Helper to get the context struct based on instance id.
 *
 * \param   id CAN instance ID.
 *
 * \return  Context from context map.
 */
static inline can_ctx_t *get_can_ctx(can_instance_en id)
{
    if ((uint32_t)id >= (uint32_t)CAN_COUNT) {
        CAN_ASSERT(false);
        return NULL;
    }

    return can_ctx_map[id];
}

ISR_CODE void can_isr(can_instance_en id);

static int can_irq_wrapper(unsigned int param)
{
    can_isr((can_instance_en)param);
    return 0;
}

/**
 * \brief Issue a hardware and DMA soft reset to the CAN controller.
 *
 * \param id CAN instance ID.
 *
 * \return CAN_OK on success, error code otherwise.
 */
static can_status_en can_sw_reset(can_instance_en id)
{
    can_ctx_t *ctx = get_can_ctx(id);
    uint32_t control_reg;
    uint32_t reset_mask;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    reset_mask = CAN_CONTROL_REG__SOFTRESET_MASK |
                 CAN_CONTROL_REG__DMA_SOFT_RESET_MASK;
    control_reg = CAN_CONTROL_REG(ctx->base);
    control_reg |= reset_mask;
    CAN_CONTROL_REG(ctx->base) = control_reg;

    vTaskDelayUs(CAN_SOFT_RESET_DELAY_US);

    control_reg = CAN_CONTROL_REG(ctx->base);
    control_reg &= ~reset_mask;
    CAN_CONTROL_REG(ctx->base) = control_reg;

    return CAN_OK;
}

/**
 * \brief Enable CAN controller operation.
 *
 * \param id CAN instance ID.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_enable(can_instance_en id)
{
    can_ctx_t *ctx = get_can_ctx(id);

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    if (!ctx->stat.is_configured) {
        return CAN_ERROR_NOT_INITIALIZED;
    }

    if (can_check_bus_ready(ctx) != CAN_OK) {
        return CAN_ERROR_BUS_OFF;
    }

    /* Set OPERATIONAL only after buffers and interrupt masks are ready. */
    SET_REG_FIELD(CAN_OPERATIONAL_REG(ctx->base),
                  CAN_OPERATIONAL_REG__OPERATIONAL_POS,
                  CAN_OPERATIONAL_REG__OPERATIONAL_WIDTH, CAN_REG_FIELD_ENABLE);
    ctx->stat.is_running = true;
    (void)irq_clear_pending((unsigned int)ctx->int_vec_num);
    (void)irq_enable((unsigned int)ctx->int_vec_num);

    return CAN_OK;
}

/**
 * \brief Disable CAN controller operation.
 *
 * \param id CAN instance ID.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_disable(can_instance_en id)
{
    can_ctx_t *ctx = get_can_ctx(id);

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    if (!ctx->stat.is_initialized) {
        return CAN_ERROR_NOT_INITIALIZED;
    }

    /* Clear OPERATIONAL before masking the CPU interrupt line. */
    SET_REG_FIELD(CAN_OPERATIONAL_REG(ctx->base),
                  CAN_OPERATIONAL_REG__OPERATIONAL_POS,
                  CAN_OPERATIONAL_REG__OPERATIONAL_WIDTH, CAN_REG_FIELD_DISABLE);
    ctx->stat.is_running = false;
    ctx->stat.isr_running = false;
    ctx->stat.rx.filter_count_changed = false;
    ctx->stat.tx.callback_count = 0u;
    ctx->stat.tx.callback_head = 0u;
    ctx->stat.tx.callback_tail = 0u;
    can_disable_irq(ctx);

    return CAN_OK;
}

/**
 * \brief Program CAN classic and FD timing registers from the current config.
 *
 * \param id CAN instance ID.
 *
 * \return CAN_OK on success, error code otherwise.
 */
static can_status_en can_update_timing(can_instance_en id)
{
    can_ctx_t *ctx = get_can_ctx(id);
    uint32_t core_clk_hz;
    can_timing_t classic_timing;
    can_timing_t fd_timing;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    if ((clk_get_rate(ctx->clk_id, &core_clk_hz) != CLK_OK) ||
        (core_clk_hz == 0u)) {
        return CAN_ERROR_PARAMETER;
    }

    if ((ctx->cfg.classic_bitrate == 0u) ||
        (ctx->cfg.fd_bitrate == 0u)) {
        return CAN_ERROR_PARAMETER;
    }

    if (can_calculate_timing(core_clk_hz, ctx->cfg.classic_bitrate,
                             ctx->cfg.classic_sample_point,
                             &classic_timing) != CAN_OK) {
        return CAN_ERROR_PARAMETER;
    }
    if (can_calculate_timing(core_clk_hz, ctx->cfg.fd_bitrate,
                             ctx->cfg.fd_sample_point,
                             &fd_timing) != CAN_OK) {
        return CAN_ERROR_PARAMETER;
    }

    CAN_LVL_CLASSIC_BAUD(ctx->base) = classic_timing.baud;
    CAN_LVL_ALLOW_CLASSIC_JUMP(ctx->base) = classic_timing.jump;
    CAN_LVL_CLASSIC_END_SYNC(ctx->base) = classic_timing.end_sync;
    CAN_LVL_CLASSIC_END_PROP(ctx->base) = classic_timing.end_prop;
    CAN_LVL_CLASSIC_END_PHASE1(ctx->base) = classic_timing.end_phase1;

    CAN_LVL_FD_BAUD(ctx->base) = fd_timing.baud;
    CAN_LVL_ALLOW_FD_JUMP(ctx->base) = fd_timing.jump;
    CAN_LVL_FD_END_SYNC(ctx->base) = fd_timing.end_sync;
    CAN_LVL_FD_END_PROP(ctx->base) = fd_timing.end_prop;
    CAN_LVL_FD_END_PHASE1(ctx->base) = fd_timing.end_phase1;

    return CAN_OK;
}

/**
 * \brief Update classic/CAN FD bitrates and sample points.
 *
 * \param id CAN instance ID.
 * \param cl Classical CAN bitrate in bits per second.
 * \param fd CAN FD bitrate in bits per second.
 * \param cl_sample Classical CAN sample point percentage.
 * \param fd_sample CAN FD sample point percentage.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_set_speed(can_instance_en id, int cl, int fd, int cl_sample, int fd_sample)
{
    can_ctx_t *ctx = get_can_ctx(id);
    uint32_t prev_cl;
    uint32_t prev_fd;
    uint8_t prev_cl_sample;
    uint8_t prev_fd_sample;
    can_status_en ret;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    if (!ctx->stat.is_initialized) {
        return CAN_ERROR_NOT_INITIALIZED;
    }

    if (ctx->stat.is_running) {
        return CAN_ERROR_BUSY;
    }

    if ((cl <= 0) || (fd <= 0) ||
        (cl_sample < CAN_CLASSIC_SAMPLE_POINT_MIN) ||
        (cl_sample > CAN_CLASSIC_SAMPLE_POINT_MAX) ||
        (fd_sample < CAN_FD_SAMPLE_POINT_MIN) ||
        (fd_sample > CAN_FD_SAMPLE_POINT_MAX)) {
        return CAN_ERROR_PARAMETER;
    }

    prev_cl = ctx->cfg.classic_bitrate;
    prev_fd = ctx->cfg.fd_bitrate;
    prev_cl_sample = ctx->cfg.classic_sample_point;
    prev_fd_sample = ctx->cfg.fd_sample_point;

    ctx->cfg.classic_bitrate = (uint32_t)cl;
    ctx->cfg.fd_bitrate = (uint32_t)fd;
    ctx->cfg.classic_sample_point = (uint8_t)cl_sample;
    ctx->cfg.fd_sample_point = (uint8_t)fd_sample;

    if (ctx->stat.is_configured) {
        ret = can_update_timing(id);
        if (ret != CAN_OK) {
            ctx->cfg.classic_bitrate = prev_cl;
            ctx->cfg.fd_bitrate = prev_fd;
            ctx->cfg.classic_sample_point = prev_cl_sample;
            ctx->cfg.fd_sample_point = prev_fd_sample;
            return ret;
        }
    }

    return CAN_OK;
}

/** \brief Validate a controller configuration before it is committed. */
static can_status_en can_validate_config(const can_config_t *cfg)
{
    if (!cfg) {
        return CAN_ERROR_PARAMETER;
    }

    if ((cfg->classic_bitrate == 0u) ||
        (cfg->fd_bitrate == 0u) ||
        (cfg->timestamp_resolution_ns > CAN_MAX_TIMESTAMP_RESOLUTION_NS) ||
        (cfg->classic_sample_point < CAN_CLASSIC_SAMPLE_POINT_MIN) ||
        (cfg->classic_sample_point > CAN_CLASSIC_SAMPLE_POINT_MAX) ||
        (cfg->fd_sample_point < CAN_FD_SAMPLE_POINT_MIN) ||
        (cfg->fd_sample_point > CAN_FD_SAMPLE_POINT_MAX)) {
        return CAN_ERROR_PARAMETER;
    }

    if ((cfg->hw.mode != CAN_MODE_NORMAL) &&
        (cfg->hw.mode != CAN_MODE_LOOPBACK)) {
        return CAN_ERROR_UNSUPPORTED;
    }

    if ((cfg->hw.ssp_delay > CAN_MAX_SSP_DELAY) ||
        (cfg->hw.max_retransmissions > CAN_MAX_RETRANSMISSIONS)) {
        return CAN_ERROR_PARAMETER;
    }

    if ((cfg->hw.watchdog_timeout_us != 0u) &&
        (cfg->hw.watchdog_timeout_us < CAN_MIN_WATCHDOG_TIMEOUT_US)) {
        return CAN_ERROR_PARAMETER;
    }

    return CAN_OK;
}

/**
 * \brief   Initialize the CAN interface.
 *
 * Sets up the CAN peripheral with default or initial configuration.
 *
 * \param   id CAN instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
INIT_CODE can_status_en can_init(can_instance_en id)
{
    can_ctx_t *ctx = get_can_ctx(id);
    can_status_en ret;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    if (ctx->stat.is_initialized || ctx->stat.is_running) {
        return CAN_ERROR_BUSY;
    }

    can_reset_runtime_state(ctx, false);
    if (can_soc_init(id) != 0) {
        return CAN_ERROR;
    }
    if (clk_enable(ctx->clk_id) != CLK_OK) {
        return CAN_ERROR;
    }
    if (irq_request((unsigned int)ctx->int_vec_num, CAN_IRQ_DEFAULT_PRIORITY,
                    can_irq_wrapper, (unsigned int)id) != 0) {
        (void)clk_disable(ctx->clk_id);
        can_soc_deinit(id);
        return CAN_ERROR;
    }
    (void)irq_disable((unsigned int)ctx->int_vec_num);
    ctx->stat.is_initialized = true;

    ret = can_sw_reset(id);
    if (ret == CAN_OK) {
        return CAN_OK;
    }

    (void)irq_release((unsigned int)ctx->int_vec_num);
    ctx->stat.is_initialized = false;
    return ret;
}

/**
 * \brief Configure CAN runtime resources, controller settings, and interrupt state.
 *
 * \param id CAN instance ID.
 * \param config Optional runtime configuration, or `NULL` to reuse current defaults.
 *
 * \return Status code indicating success or the reason for failure.
 */
can_status_en can_configure(can_instance_en id, const can_config_t *config)
{
    can_ctx_t *ctx = get_can_ctx(id);
    uint32_t core_clk_hz;
    uint32_t clk_period_ns;
    uint32_t operational_reg;
    uint32_t tur_increment;
    uint32_t timestamp_ticks;
    uint32_t timestamp_resolution_ns;
    uint64_t watchdog_ticks;
    uint32_t i;
    can_config_t new_config;
    can_status_en ret;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    if (!ctx->stat.is_initialized) {
        return CAN_ERROR_NOT_INITIALIZED;
    }

    if (ctx->stat.is_running) {
        return CAN_ERROR_BUSY;
    }

    /* Copy the caller configuration only after lifecycle checks pass. */
    new_config = config ? *config : ctx->cfg;
    ret = can_validate_config(&new_config);
    if (ret != CAN_OK) {
        return ret;
    }
    ctx->cfg = new_config;

    if ((clk_get_rate(ctx->clk_id, &core_clk_hz) != CLK_OK) ||
        (core_clk_hz == 0u)) {
        return CAN_ERROR_PARAMETER;
    }

    /* Convert the core clock to one controller tick in nanoseconds. */
    clk_period_ns = (uint32_t)((CAN_NSEC_PER_SEC + (core_clk_hz / 2u)) /
                               core_clk_hz);
    if (clk_period_ns == 0u) {
        return CAN_ERROR_PARAMETER;
    }

    /* Use the hardware default timestamp increment unless the app overrides it. */
    tur_increment = CAN_TIMESTAMP_INCREMENT_DEFAULT;
    timestamp_resolution_ns =
        (CAN_TIMESTAMP_INCREMENT_SCALE / tur_increment) * clk_period_ns;
    if (ctx->cfg.timestamp_resolution_ns != 0u) {
        if ((ctx->cfg.timestamp_resolution_ns % clk_period_ns) != 0u) {
            return CAN_ERROR_PARAMETER;
        }

        timestamp_ticks = ctx->cfg.timestamp_resolution_ns / clk_period_ns;
        if ((timestamp_ticks == 0u) ||
            ((CAN_TIMESTAMP_INCREMENT_SCALE % timestamp_ticks) != 0u)) {
            return CAN_ERROR_PARAMETER;
        }

        tur_increment = CAN_TIMESTAMP_INCREMENT_SCALE / timestamp_ticks;
        timestamp_resolution_ns = ctx->cfg.timestamp_resolution_ns;
    }

    watchdog_ticks = ((uint64_t)ctx->cfg.hw.watchdog_timeout_us * core_clk_hz) /
                     CAN_USEC_PER_SEC;
    if (watchdog_ticks > UINT32_MAX) {
        return CAN_ERROR_PARAMETER;
    }

    ret = can_update_timing(id);
    if (ret != CAN_OK) {
        return ret;
    }

    CAN_ASSERT(ctx->tx_fifo_len <= CAN_TX_FIFO_LEN);
    CAN_ASSERT(ctx->rx_fifo_len <= CAN_RX_FIFO_LEN);
    CAN_ASSERT(ctx->rx_filter_len <= CAN_RX_FILTER_LEN);
    if ((ctx->tx_fifo_len > CAN_TX_FIFO_LEN) ||
        (ctx->rx_fifo_len > CAN_RX_FIFO_LEN) ||
        (ctx->rx_filter_len > CAN_RX_FILTER_LEN)) {
        return CAN_ERROR_PARAMETER;
    }

    if (!ctx->data) {
        ctx->data = &can_data_pool[id];
        ctx->user_assigned_buffer = false;
    }

    if (((uintptr_t)ctx->data % CAN_DRIVER_BUFFER_ALIGNMENT) != 0u) {
        CAN_ASSERT(((uintptr_t)ctx->data % CAN_DRIVER_BUFFER_ALIGNMENT) == 0u);
        return CAN_ERROR_PARAMETER;
    }

    /* Start configuration with hardware interrupt delivery disabled. */
    memset(ctx->data, 0, sizeof(*ctx->data));

    /* Keep the controller stopped while timing, mode, and buffers are programmed. */
    CAN_SELF_ADDRESS(ctx->base) = 0u;
    operational_reg = CAN_OPERATIONAL_REG(ctx->base);
    operational_reg &= ~CAN_OPERATIONAL_REG__OPERATIONAL_MASK;

    /* Program internal loopback while the controller is non-operational. */
    SET_REG_FIELD(operational_reg,
                  CAN_OPERATIONAL_REG__LVL_LOOPBACK_POS,
                  CAN_OPERATIONAL_REG__LVL_LOOPBACK_WIDTH,
                  (ctx->cfg.hw.mode == CAN_MODE_LOOPBACK) ? 1u : 0u);

    /* Select whether the controller acknowledges its own transmitted frame. */
    SET_REG_FIELD(operational_reg,
                  CAN_OPERATIONAL_REG__LVL_DO_SELF_ACK_POS,
                  CAN_OPERATIONAL_REG__LVL_DO_SELF_ACK_WIDTH,
                  ctx->cfg.hw.self_ack_enabled ? 1u : 0u);
    CAN_OPERATIONAL_REG(ctx->base) = operational_reg;

    /* Select ISO CAN FD framing before any FD traffic is queued. */
    SET_REG_FIELD(CAN_CONTROL_REG(ctx->base),
                  CAN_CONTROL_REG__LVL_ISOFD_POS,
                  CAN_CONTROL_REG__LVL_ISOFD_WIDTH,
                  ctx->cfg.hw.iso_fd_enabled ? 1u : 0u);

    /* Configure non-ISO FD-without-SBC behavior for Bosch-compatible tests. */
    SET_REG_FIELD(CAN_CONTROL_REG(ctx->base),
                  CAN_CONTROL_REG__LVL_FD_WITHOUT_SBC_POS,
                  CAN_CONTROL_REG__LVL_FD_WITHOUT_SBC_WIDTH,
                  ctx->cfg.hw.fd_disable_sbc ? 1u : 0u);

    /* Control ACK checking for transmit error reporting. */
    SET_REG_FIELD(CAN_CONTROL_REG(ctx->base),
                  CAN_CONTROL_REG__LVL_DONTCHECKACK_POS,
                  CAN_CONTROL_REG__LVL_DONTCHECKACK_WIDTH,
                  ctx->cfg.hw.disable_ack_check ? 1u : 0u);

    /* Keep hardware ECC enablement aligned with software ECC generation. */
    SET_REG_FIELD(CAN_CONTROL_REG(ctx->base),
                  CAN_CONTROL_REG__DISABLE_ECC_POS,
                  CAN_CONTROL_REG__DISABLE_ECC_WIDTH,
                  ctx->cfg.ecc_enabled ? 0u : 1u);

    /* Program static runtime knobs that must be set before the controller runs. */
    CAN_LVL_SSP_DELAY(ctx->base) = ctx->cfg.hw.ssp_delay;
    CAN_ALLOWED_RETRANSMITS(ctx->base) = (uint32_t)ctx->cfg.hw.max_retransmissions;
    CAN_WATCHDOG_LIMIT(ctx->base) = (uint32_t)watchdog_ticks;

    /* Mask and acknowledge all hardware interrupt sources before enabling defaults. */
    CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_PRIMARY) = 0u;
    CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_SECONDARY) = 0u;
    CAN_INTERRUPTS_FROM_HW(ctx->base) = UINT32_MAX;

    /* Program timestamp resolution after validating the requested tick divisor. */
    CAN_LVL_TUR_INCREMENT(ctx->base) = tur_increment;
    ctx->stat.timestamp_resolution_ns = timestamp_resolution_ns;

    /* Point the controller at driver-owned read, write, and ECC buffer memory. */
    CAN_R_BASE_ADDR(ctx->base) = (uint32_t)(uintptr_t)&ctx->data->r_buffer;
    CAN_R_ECC_ADDR(ctx->base) = (uint32_t)(uintptr_t)&ctx->data->ecc_buffer.read;
    CAN_W_BASE_ADDR(ctx->base) = (uint32_t)(uintptr_t)&ctx->data->w_buffer;
    CAN_W_ECC_ADDR(ctx->base) = (uint32_t)(uintptr_t)&ctx->data->ecc_buffer.write;
    CAN_BASE_ADDRESS(ctx->base) = (uint32_t)(uintptr_t)&ctx->data->r_buffer.rx_filters[0];
    /* Reset the hardware filter-pair count before any subscriptions are installed. */
    CAN_NUMBER_OF_PAIRS(ctx->base) = 0u;

    /* Seed the RX free-buffer FIFO with all receive frame descriptors. */
    can_cache_clean_desc(ctx->data->w_buffer.rx_frames,
                         (uint32_t)(ctx->rx_fifo_len *
                                    sizeof(ctx->data->w_buffer.rx_frames[0])));
    if (ctx->cfg.ecc_enabled) {
        can_cache_clean_desc(ctx->data->ecc_buffer.write.rx_frames,
                             (uint32_t)(ctx->rx_fifo_len *
                                        sizeof(ctx->data->ecc_buffer.write.rx_frames[0])));
    }
    for (i = 0u; i < ctx->rx_fifo_len; i++) {
        CAN_RX_PTR_BUFS(ctx->base) = (uint32_t)(uintptr_t)&ctx->data->w_buffer.rx_frames[i];
    }

    /* Enable the interrupt sources used by the driver ISR. */
    CAN_INTERRUPTS_FROM_HW(ctx->base) = UINT32_MAX;
    CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_PRIMARY) = CAN_DEFAULT_INTERRUPT_MASK;
    CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_SECONDARY) = 0u;
    ctx->stat.is_configured = true;
    return CAN_OK;
}

/**
 * \brief Deinitialize a CAN instance and release driver-managed resources.
 *
 * \param id CAN instance ID.
 *
 * \return CAN_OK on success, error code otherwise.
 */
INIT_CODE can_status_en can_deinit(can_instance_en id)
{
    can_ctx_t *ctx = get_can_ctx(id);
    can_status_en ret;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    if (!ctx->stat.is_initialized) {
        return CAN_OK;
    }

    can_disable(id);
    (void)irq_release((unsigned int)ctx->int_vec_num);

    ret = can_sw_reset(id);
    if (ret != CAN_OK) {
        CAN_ASSERT(false);
    }

    if (!ctx->user_assigned_buffer) {
        memset(&can_data_pool[id], 0, sizeof(can_data_pool[id]));
        can_cache_clean_desc(&can_data_pool[id], sizeof(can_data_pool[id]));
    }

    ctx->data = NULL;
    ctx->user_assigned_buffer = false;
    can_soc_deinit(id);
    if (clk_disable(ctx->clk_id) != CLK_OK) {
        CAN_ASSERT(false);
    }
    can_reset_runtime_state(ctx, false);

    return ret;
}

/**
 * \brief Compact the active RX filters and synchronize the hardware count.
 *
 * \param id CAN instance ID.
 *
 * \return CAN_OK on success, error code otherwise.
 */
static int can_rx_filter_update(can_instance_en id)
{
    can_ctx_t *ctx = get_can_ctx(id);
    uint32_t primask;
    uint32_t old_count;
    uint32_t read_idx;
    uint32_t write_idx;
    can_data_t *data;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    data = ctx->data;
    if (!data) {
        return CAN_ERROR_NOT_INITIALIZED;
    }

    primask = can_enter_critical();
    old_count = ctx->stat.rx.filter_count;
    write_idx = 0u;
    for (read_idx = 0u; read_idx < old_count; read_idx++) {
        if (!ctx->stat.rx.filter_info[read_idx].in_use) {
            continue;
        }

        if (write_idx != read_idx) {
            ctx->stat.rx.filter_info[write_idx] =
                ctx->stat.rx.filter_info[read_idx];
            data->r_buffer.rx_filters[write_idx] =
                data->r_buffer.rx_filters[read_idx];

            if (ctx->cfg.ecc_enabled) {
                memcpy(data->ecc_buffer.read.rx_filters[write_idx],
                       data->ecc_buffer.read.rx_filters[read_idx],
                       sizeof(data->ecc_buffer.read.rx_filters[write_idx]));
            }

            ctx->stat.rx.filter_info[read_idx].in_use = false;
        }

        ctx->stat.rx.subid_mapping[ctx->stat.rx.filter_info[write_idx].subid] =
            (int16_t)write_idx;
        write_idx++;
    }

    for (read_idx = write_idx; read_idx < old_count; read_idx++) {
        memset(&ctx->stat.rx.filter_info[read_idx], 0,
               sizeof(ctx->stat.rx.filter_info[read_idx]));
        memset(&data->r_buffer.rx_filters[read_idx], 0,
               sizeof(data->r_buffer.rx_filters[read_idx]));
        if (ctx->cfg.ecc_enabled) {
            memset(data->ecc_buffer.read.rx_filters[read_idx], 0,
                   sizeof(data->ecc_buffer.read.rx_filters[read_idx]));
        }
    }

    ctx->stat.rx.filter_count = (uint8_t)write_idx;
    can_cache_clean_filter_table(ctx, write_idx);
    if (old_count > write_idx) {
        can_cache_clean_desc(&data->r_buffer.rx_filters[write_idx],
                             (uint32_t)((old_count - write_idx) *
                                        sizeof(data->r_buffer.rx_filters[0])));
        if (ctx->cfg.ecc_enabled) {
            can_cache_clean_desc(data->ecc_buffer.read.rx_filters[write_idx],
                                 (uint32_t)((old_count - write_idx) *
                                            sizeof(data->ecc_buffer.read.rx_filters[0])));
        }
    }
    CAN_NUMBER_OF_PAIRS(ctx->base) = (uint32_t)ctx->stat.rx.filter_count;
    can_exit_critical(primask);

    return CAN_OK;
}

/** \brief Queue a TX completion callback event for deferred dispatch. */
static int can_queue_tx_callback_event(can_ctx_t *ctx, can_tx_handler_t callback,
                                       void *callback_param,
                                       can_transfer_status_en status)
{
    can_tx_callback_event_t *event;

    if (!ctx || !callback) {
        return CAN_ERROR_PARAMETER;
    }

    if (ctx->stat.tx.callback_count >= ctx->tx_fifo_len) {
        return CAN_ERROR_NO_RESOURCE;
    }

    event = &ctx->stat.tx.callback_events[ctx->stat.tx.callback_tail];
    event->callback = callback;
    event->callback_param = callback_param;
    event->status = status;

    ctx->stat.tx.callback_tail =
        (uint8_t)((ctx->stat.tx.callback_tail + 1u) % ctx->tx_fifo_len);
    ctx->stat.tx.callback_count++;

    return CAN_OK;
}

/** \brief Dispatch queued TX completion callbacks after hardware ISR work. */
static void can_dispatch_tx_callback_events(can_ctx_t *ctx)
{
    can_tx_callback_event_t event;

    if (!ctx) {
        return;
    }

    while (ctx->stat.tx.callback_count > 0u) {
        event = ctx->stat.tx.callback_events[ctx->stat.tx.callback_head];
        memset(&ctx->stat.tx.callback_events[ctx->stat.tx.callback_head], 0,
               sizeof(ctx->stat.tx.callback_events[ctx->stat.tx.callback_head]));
        ctx->stat.tx.callback_head =
            (uint8_t)((ctx->stat.tx.callback_head + 1u) % ctx->tx_fifo_len);
        ctx->stat.tx.callback_count--;

        if (event.callback) {
            event.callback(event.callback_param, event.status);
        }
    }
}

/**
 * \brief Finalize one TX slot and invoke its completion callback if present.
 *
 * \param id CAN instance ID.
 * \param tx_frame Pointer to the completed TX frame buffer.
 * \param status Raw completion status where zero means success.
 *
 * \return CAN_OK on success, error code otherwise.
 */
static int can_tx_done(can_instance_en id, const can_tx_frame_t *tx_frame, int status)
{
    uintptr_t frame_addr;
    uintptr_t base_addr;
    uintptr_t offset;
    uint32_t tx_idx;
    can_tx_handler_t callback;
    can_transfer_status_en transfer_status;
    void *param;
    can_ctx_t *ctx = get_can_ctx(id);
    can_data_t *data;

    if (!ctx || !tx_frame) {
        return CAN_ERROR_PARAMETER;
    }

    data = ctx->data;
    if (!data) {
        return CAN_ERROR_NOT_INITIALIZED;
    }

    frame_addr = (uintptr_t)tx_frame;
    base_addr = (uintptr_t)data->r_buffer.tx_frames;
    if ((frame_addr < base_addr) ||
        (frame_addr >= (base_addr + sizeof(data->r_buffer.tx_frames)))) {
        return CAN_INTERNAL_ERROR;
    }

    offset = frame_addr - base_addr;
    if ((offset % sizeof(data->r_buffer.tx_frames[0])) != 0u) {
        return CAN_INTERNAL_ERROR;
    }

    tx_idx = (uint32_t)(offset / sizeof(data->r_buffer.tx_frames[0]));
    CAN_ASSERT(tx_idx < ctx->tx_fifo_len);
    if (tx_idx >= ctx->tx_fifo_len) {
        return CAN_INTERNAL_ERROR;
    }

    transfer_status = (status == CAN_TX_COMPLETE_STATUS_OK) ?
                      CAN_TRANSFER_DONE : CAN_TRANSFER_ABORTED;

    if (!ctx->stat.tx.task_info[tx_idx].in_use) {
        return CAN_ERROR;
    }

    callback = ctx->stat.tx.task_info[tx_idx].callback;
    param = ctx->stat.tx.task_info[tx_idx].callback_param;
    ctx->stat.tx.task_info[tx_idx].in_use = false;
    ctx->stat.tx.task_info[tx_idx].callback = NULL;
    ctx->stat.tx.task_info[tx_idx].callback_param = NULL;
    if (ctx->stat.tx.task_count > 0u) {
        ctx->stat.tx.task_count--;
    }

    memset(&data->r_buffer.tx_frames[tx_idx], 0, sizeof(data->r_buffer.tx_frames[tx_idx]));
    if (ctx->cfg.ecc_enabled) {
        memset(data->ecc_buffer.read.tx_frames[tx_idx], 0,
               sizeof(data->ecc_buffer.read.tx_frames[tx_idx]));
    }
    can_cache_clean_desc(&data->r_buffer.tx_frames[tx_idx],
                         sizeof(data->r_buffer.tx_frames[tx_idx]));
    if (ctx->cfg.ecc_enabled) {
        can_cache_clean_desc(data->ecc_buffer.read.tx_frames[tx_idx],
                             sizeof(data->ecc_buffer.read.tx_frames[tx_idx]));
    }

    if (callback &&
        (can_queue_tx_callback_event(ctx, callback, param, transfer_status) != CAN_OK)) {
        callback(param, transfer_status);
    }

    return CAN_OK;
}

/**
 * \brief Compute the 7-bit ECC parity code for one 32-bit data word.
 *
 * \param data Input data word.
 *
 * \return Encoded 7-bit ECC value.
 */
static uint8_t can_ecc_calculate(uint32_t data)
{
    uint32_t i;
    uint8_t parity = 0;

    for (i = 0; i < CAN_ECC_PARITY_BITS; i++) {
        uint32_t v = data & can_ecc_syndrome[i];
        v ^= v >> 16;
        v ^= v >> 8;
        v ^= v >> 4;
        v &= CAN_ECC_PARITY_NIBBLE_MASK;
        parity |= (uint8_t)((((CAN_ECC_PARITY_NIBBLE_LOOKUP >> v) &
                              CAN_ECC_PARITY_BIT_MASK)) << i);
    }

    return parity;
}

/**
 * \brief Validate a block of data against its stored ECC bytes.
 *
 * \param data Pointer to the input data array.
 * \param ecc Pointer to the ECC byte array.
 * \param data_size_dword Number of 32-bit words to validate.
 *
 * \return CAN_OK when all words match, otherwise a negative error code.
 */
static int can_ecc_check_block(const uint32_t *data, const uint8_t *ecc, uint32_t data_size_dword)
{
    uint32_t i;
    uint8_t exp_ecc;

    CAN_ASSERT(data);
    CAN_ASSERT(ecc);
    if (!data || !ecc) {
        return CAN_INTERNAL_ERROR;
    }

    for (i = 0; i < data_size_dword; i++) {
        exp_ecc = can_ecc_calculate(data[i]);
        if (exp_ecc != ecc[i]) {
            return CAN_INTERNAL_ERROR;
        }
    }

    return CAN_OK;
}

/** \brief Clear and clean one RX descriptor before returning it to hardware. */
static void can_rx_cleanup(can_ctx_t *ctx, can_rx_frame_t *rx_frame, uint32_t rx_idx)
{
    if (!ctx || !ctx->data || !rx_frame || (rx_idx >= ctx->rx_fifo_len)) {
        return;
    }

    memset(rx_frame, 0, sizeof(*rx_frame));
    if (ctx->cfg.ecc_enabled) {
        memset(ctx->data->ecc_buffer.write.rx_frames[rx_idx], 0,
               sizeof(ctx->data->ecc_buffer.write.rx_frames[rx_idx]));
    }
    can_cache_clean_desc(rx_frame, sizeof(*rx_frame));
    if (ctx->cfg.ecc_enabled) {
        can_cache_clean_desc(ctx->data->ecc_buffer.write.rx_frames[rx_idx],
                             sizeof(ctx->data->ecc_buffer.write.rx_frames[rx_idx]));
    }
}

/**
 * \brief Process one received frame and dispatch matching RX callbacks.
 *
 * \param id CAN instance ID.
 * \param rx_frame Pointer to the received frame buffer.
 *
 * \return CAN_OK on success, error code otherwise.
 */
static int can_rx_process(can_instance_en id, can_rx_frame_t *rx_frame)
{
    can_ctx_t *ctx = get_can_ctx(id);
    uintptr_t frame_addr;
    uintptr_t base_addr;
    uintptr_t offset;
    uint32_t rx_idx;
    uint32_t *frame_data;
    uint8_t *ecc_data;
    uint32_t filter_id;
    uint32_t filter_mask;
    uint32_t rx_dlc;
    uint32_t can_addr;
    uint32_t i;
    bool rx_extended;
    bool rx_rtr;
    bool rx_fd;
    can_rx_handler_t callback;
    void *param;
    can_data_t *data;

    if (!ctx || !rx_frame) {
        return CAN_ERROR_PARAMETER;
    }

    data = ctx->data;
    if (!data) {
        return CAN_ERROR_NOT_INITIALIZED;
    }

    frame_addr = (uintptr_t)rx_frame;
    base_addr = (uintptr_t)data->w_buffer.rx_frames;
    if ((frame_addr < base_addr) ||
        (frame_addr >= (base_addr + sizeof(data->w_buffer.rx_frames)))) {
        return CAN_INTERNAL_ERROR;
    }

    offset = frame_addr - base_addr;
    if ((offset % sizeof(data->w_buffer.rx_frames[0])) != 0u) {
        return CAN_INTERNAL_ERROR;
    }

    rx_idx = (uint32_t)(offset / sizeof(data->w_buffer.rx_frames[0]));
    CAN_ASSERT(rx_idx < ctx->rx_fifo_len);
    if (rx_idx >= ctx->rx_fifo_len) {
        return CAN_INTERNAL_ERROR;
    }

    can_cache_invalidate_desc(rx_frame, sizeof(*rx_frame));
    if (ctx->cfg.ecc_enabled) {
        can_cache_invalidate_desc(data->ecc_buffer.write.rx_frames[rx_idx],
                                  sizeof(data->ecc_buffer.write.rx_frames[rx_idx]));
    }

    if (ctx->cfg.ecc_enabled) {
        frame_data = (uint32_t *)rx_frame;
        ecc_data = (uint8_t *)data->ecc_buffer.write.rx_frames[rx_idx];

        if (can_ecc_check_block(frame_data, ecc_data,
                                sizeof(can_rx_frame_t) / CAN_DWORD_BYTES) != 0) {
            can_rx_cleanup(ctx, rx_frame, rx_idx);
            return CAN_ERROR_ECC;
        }
    }

    if (rx_frame->header.classic.status != 0u) {
        can_rx_cleanup(ctx, rx_frame, rx_idx);
        return CAN_ERROR_RX_FAILED;
    }

    rx_dlc = rx_frame->header.classic.dlc;
    if (rx_frame->header.classic.frame_type == CAN_RX_FRAME_TYPE_FD) {
        if ((rx_dlc >= CAN_FD_DLC_TABLE_SIZE) ||
            (can_fd_dlc_to_bytes(rx_dlc) == 0u && rx_dlc != 0u)) {
            can_rx_cleanup(ctx, rx_frame, rx_idx);
            return CAN_ERROR_PARAMETER;
        }
    } else if (rx_dlc > CAN_MAX_DATA_LENGTH_CLASSIC) {
        can_rx_cleanup(ctx, rx_frame, rx_idx);
        return CAN_ERROR_PARAMETER;
    }

    rx_extended = (rx_frame->header.classic.is_extended != 0u);
    CAN_ASSERT(rx_frame->header.classic.is_rtr == rx_frame->header.classic.rtr);
    rx_rtr = (rx_frame->header.classic.is_rtr != 0u) ||
             (rx_frame->header.classic.rtr != 0u);
    rx_fd = (rx_frame->header.classic.frame_type == CAN_RX_FRAME_TYPE_FD);
    if (rx_extended) {
        can_addr = ((rx_frame->header.classic.id_0_6 |
                     (rx_frame->header.classic.id_7_10 << CAN_STD_ID_UPPER_SHIFT))
                    << CAN_EXT_ID_COMPOSE_SHIFT) |
                   rx_frame->header.classic.ext_id;
    } else {
        can_addr = rx_frame->header.classic.id_0_6 |
                   (rx_frame->header.classic.id_7_10 << CAN_STD_ID_UPPER_SHIFT);
    }

    for (i = 0; i < ctx->stat.rx.filter_count; i++) {
        filter_id = data->r_buffer.rx_filters[i].id;
        filter_mask = data->r_buffer.rx_filters[i].mask;

        if (ctx->stat.rx.filter_info[i].in_use) {
            callback = ctx->stat.rx.filter_info[i].callback;

            if ((can_addr ^ filter_id) & filter_mask) {
                continue;
            }
            if (((ctx->stat.rx.filter_info[i].flags & CAN_FILTER_IDE) != 0u) &&
                !rx_extended) {
                continue;
            }
            if (((ctx->stat.rx.filter_info[i].flags & CAN_FILTER_RTR) != 0u) &&
                !rx_rtr) {
                continue;
            }
            if (((ctx->stat.rx.filter_info[i].flags & CAN_FILTER_FD) != 0u) &&
                !rx_fd) {
                continue;
            }

            if (callback) {
                param = ctx->stat.rx.filter_info[i].callback_param;
                callback(param, rx_frame);
            }
        }
    }

    can_rx_cleanup(ctx, rx_frame, rx_idx);

    return CAN_OK;
}

/**
 * \brief Drain the hardware used-buffer FIFO and dispatch completed work.
 *
 * \param id CAN instance ID.
 *
 * \return CAN_OK on success, error code otherwise.
 */
static int can_used_buffers_not_empty_isr(can_instance_en id)
{
    can_ctx_t *ctx = get_can_ctx(id);
    uint32_t buf_cnt;
    uint32_t buf_ptr_val;
    uint32_t buf_ptr;
    uintptr_t cpu_buf_ptr;
    uint32_t type;
    uint32_t invalid_count;
    int ret;
    int status;
    can_data_t *data;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    data = ctx->data;
    if (!data) {
        return CAN_ERROR_NOT_INITIALIZED;
    }

    buf_cnt = CAN_USED_BUFS_PTR_COUNT(ctx->base);
    status = CAN_OK;
    invalid_count = 0u;

    while (buf_cnt != 0u) {
        buf_ptr_val = CAN_USED_BUFS_PTR(ctx->base);
        /* Databook encodes the buffer type in the low bits. */
        buf_ptr = buf_ptr_val & (~CAN_USED_BUFFER_TYPE_MASK);
        type = buf_ptr_val & CAN_USED_BUFFER_TYPE_MASK;
        if ((buf_ptr % CAN_DWORD_BYTES) != 0u) {
            status = CAN_ERROR;
            invalid_count++;
            if (invalid_count > CAN_USED_BUFFER_INVALID_LIMIT) {
                (void)can_sw_reset(id);
                ctx->stat.is_running = false;
                return CAN_ERROR;
            }
            buf_cnt = CAN_USED_BUFS_PTR_COUNT(ctx->base);
            continue;
        }
        cpu_buf_ptr = (uintptr_t)buf_ptr;

        switch (type) {
        case CAN_USED_BUFFER_TYPE_TX:
            if (!can_buffer_ptr_valid(cpu_buf_ptr,
                                      (uintptr_t)data->r_buffer.tx_frames,
                                      sizeof(data->r_buffer.tx_frames[0]),
                                      ctx->tx_fifo_len)) {
                status = CAN_ERROR;
                invalid_count++;
                break;
            }
            ret = can_tx_done(id, (can_tx_frame_t *)cpu_buf_ptr, CAN_TX_COMPLETE_STATUS_OK);
            if (ret != CAN_OK) {
                status = ret;
            }
            break;
        case CAN_USED_BUFFER_TYPE_RX:
            if (!can_buffer_ptr_valid(cpu_buf_ptr,
                                      (uintptr_t)data->w_buffer.rx_frames,
                                      sizeof(data->w_buffer.rx_frames[0]),
                                      ctx->rx_fifo_len)) {
                status = CAN_ERROR;
                invalid_count++;
                break;
            }
            ret = can_rx_process(id, (can_rx_frame_t *)cpu_buf_ptr);
            CAN_RX_PTR_BUFS(ctx->base) = buf_ptr;
            if (ret != CAN_OK) {
                status = ret;
            }
            break;
        case CAN_USED_BUFFER_TYPE_TX_ABORT:
            if (!can_buffer_ptr_valid(cpu_buf_ptr,
                                      (uintptr_t)data->r_buffer.tx_frames,
                                      sizeof(data->r_buffer.tx_frames[0]),
                                      ctx->tx_fifo_len)) {
                status = CAN_ERROR;
                invalid_count++;
                break;
            }
            ret = can_tx_done(id, (can_tx_frame_t *)cpu_buf_ptr, CAN_TX_COMPLETE_STATUS_ABORT);
            if (ret != CAN_OK) {
                status = ret;
            }
            break;
        default:
            status = CAN_ERROR;
            invalid_count++;
            break;
        }

        if (invalid_count > CAN_USED_BUFFER_INVALID_LIMIT) {
            (void)can_sw_reset(id);
            ctx->stat.is_running = false;
            return CAN_ERROR;
        }

        buf_cnt = CAN_USED_BUFS_PTR_COUNT(ctx->base);
    }

    return status;
}

/**
 * \brief Register a callback for sampled timestamp capture events.
 *
 * \param id CAN instance ID.
 * \param callback Callback invoked on sampled timestamp interrupts.
 * \param callback_param User-supplied callback context.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_set_timestamp_sample_handler(can_instance_en id,
                                               can_timestamp_handler_t callback,
                                               void *callback_param)
{
    can_ctx_t *ctx = get_can_ctx(id);

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    ctx->stat.timestamp_handler = callback;
    ctx->stat.timestamp_callback_param = callback_param;

    return CAN_OK;
}


/**
 * \brief Generate ECC bytes for a contiguous block of 32-bit words.
 *
 * \param data Pointer to the input data array.
 * \param ecc Output pointer receiving ECC bytes.
 * \param data_size_dword Number of 32-bit words to encode.
 *
 * \return CAN_OK on success.
 */
static int can_ecc_generate_block(const uint32_t *data, uint8_t *ecc, uint32_t data_size_dword)
{
    uint32_t i;

    CAN_ASSERT(data);
    CAN_ASSERT(ecc);
    if (!data || !ecc) {
        return CAN_INTERNAL_ERROR;
    }

    for (i = 0; i < data_size_dword; i++) {
        ecc[i] = can_ecc_calculate(data[i]);
    }

    return CAN_OK;
}

/**
 * \brief Install an RX filter and subscribe a callback to matching frames.
 *
 * \param id CAN instance ID.
 * \param filter Pointer to the filter definition to install.
 * \param callback Callback invoked for matching RX frames.
 * \param callback_param User-supplied callback context.
 *
 * \param subid Output subscription identifier on success.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_rx_subscribe(can_instance_en id, const can_rx_filter_t *filter,
                               can_rx_handler_t callback, void *callback_param,
                               int *subid)
{
    can_ctx_t *ctx = get_can_ctx(id);
    can_data_t *data;
    can_hw_filter_t hw_filter;
    uint32_t filter_idx;
    uint32_t primask;
    int empty_filter_idx;
    int start_subid_idx;
    int new_subid;

    if (!ctx || !filter || !subid) {
        return CAN_ERROR_PARAMETER;
    }

    *subid = CAN_SUBID_INVALID;
    data = ctx->data;
    if (!data) {
        return CAN_ERROR_NOT_INITIALIZED;
    }

    if (ctx->stat.rx.filter_count >= ctx->rx_filter_len) {
        return CAN_ERROR_NO_RESOURCE;
    }

    for (filter_idx = 0u; filter_idx < ctx->stat.rx.filter_count; filter_idx++) {
        if (ctx->stat.rx.filter_info[filter_idx].in_use &&
            (data->r_buffer.rx_filters[filter_idx].id == filter->id) &&
            (data->r_buffer.rx_filters[filter_idx].mask == filter->mask) &&
            (ctx->stat.rx.filter_info[filter_idx].flags == filter->flags)) {
            *subid = ctx->stat.rx.filter_info[filter_idx].subid;
            return CAN_OK;
        }
    }

    new_subid = CAN_SUBID_INVALID;
    start_subid_idx = ctx->stat.rx.last_subid_idx;
    do {
        if (ctx->stat.rx.subid_mapping[ctx->stat.rx.last_subid_idx] == CAN_SUBID_INVALID) {
            new_subid = ctx->stat.rx.last_subid_idx;
            ctx->stat.rx.last_subid_idx =
                (uint8_t)((ctx->stat.rx.last_subid_idx + 1u) % ctx->rx_filter_len);
            break;
        }
        ctx->stat.rx.last_subid_idx =
            (uint8_t)((ctx->stat.rx.last_subid_idx + 1u) % ctx->rx_filter_len);
    } while (ctx->stat.rx.last_subid_idx != start_subid_idx);

    if (new_subid == CAN_SUBID_INVALID) {
        return CAN_ERROR_NO_RESOURCE;
    }

    hw_filter.mask = filter->mask;
    hw_filter.id = filter->id;

    primask = can_enter_critical();
    empty_filter_idx = ctx->stat.rx.filter_count;
    ctx->stat.rx.filter_info[empty_filter_idx].in_use = true;
    ctx->stat.rx.filter_info[empty_filter_idx].callback = callback;
    ctx->stat.rx.filter_info[empty_filter_idx].callback_param = callback_param;
    ctx->stat.rx.filter_info[empty_filter_idx].flags = filter->flags;
    memcpy(&data->r_buffer.rx_filters[empty_filter_idx], &hw_filter,
           sizeof(hw_filter));

    if (ctx->cfg.ecc_enabled) {
        can_ecc_generate_block((const uint32_t *)&hw_filter,
                               data->ecc_buffer.read.rx_filters[empty_filter_idx],
                               sizeof(hw_filter) / CAN_DWORD_BYTES);
    }
    ctx->stat.rx.filter_count++;

    can_cache_clean_filter_table(ctx, ctx->stat.rx.filter_count);

    ctx->stat.rx.filter_info[empty_filter_idx].subid = new_subid;
    ctx->stat.rx.subid_mapping[new_subid] = empty_filter_idx;
    CAN_NUMBER_OF_PAIRS(ctx->base) = (uint32_t)ctx->stat.rx.filter_count;
    *subid = new_subid;
    can_exit_critical(primask);

    return CAN_OK;
}

/**
 * \brief Remove a previously installed RX subscription.
 *
 * \param id CAN instance ID.
 * \param sub_id Subscription identifier returned by `can_rx_subscribe()`.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_rx_unsubscribe(can_instance_en id, int sub_id)
{
    can_ctx_t *ctx = get_can_ctx(id);
    int16_t rx_filter_id;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    if ((sub_id < 0) || ((uint32_t)sub_id >= ctx->rx_filter_len)) {
        return CAN_ERROR_PARAMETER;
    }

    rx_filter_id = ctx->stat.rx.subid_mapping[sub_id];
    if (rx_filter_id < 0) {
        return CAN_ERROR_PARAMETER;
    }

    ctx->stat.rx.filter_info[rx_filter_id].in_use = false;
    ctx->stat.rx.subid_mapping[sub_id] = CAN_SUBID_INVALID;

    if (!ctx->stat.isr_running) {
        can_status_en ret = (can_status_en)can_rx_filter_update(id);
        return ret;
    } else {
        ctx->stat.rx.filter_count_changed = true;
    }

    return CAN_OK;
}

/**
 * \brief Read the current timestamp counter and its resolution.
 *
 * \param id CAN instance ID.
 * \param ts_l Optional output pointer for the lower 32 bits.
 * \param ts_h Optional output pointer for the upper 32 bits.
 * \param ts_res_ns Optional output pointer for resolution in nanoseconds.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_get_timestamp(can_instance_en id, uint32_t *ts_l, uint32_t *ts_h, uint32_t *ts_res_ns)
{
    can_ctx_t *ctx = get_can_ctx(id);
    uint32_t high_first;
    uint32_t high_second;
    uint32_t low;
    uint32_t retry;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    for (retry = 0u; retry < CAN_TIMESTAMP_READ_RETRY_MAX; retry++) {
        high_first = CAN_TIMESTAMP(ctx->base, 1);
        low = CAN_TIMESTAMP(ctx->base, 0);
        high_second = CAN_TIMESTAMP(ctx->base, 1);
        if (high_first == high_second) {
            break;
        }
    }

    if (retry == CAN_TIMESTAMP_READ_RETRY_MAX) {
        return CAN_ERROR_TIMEOUT;
    }

    if (ts_l) {
        *ts_l = low;
    }
    if (ts_h) {
        *ts_h = high_second;
    }
    if (ts_res_ns) {
        *ts_res_ns = ctx->stat.timestamp_resolution_ns;
    }

    return CAN_OK;
}

/**
 * \brief Provide an externally allocated driver buffer block.
 *
 * \param id CAN instance ID.
 * \param buffer Base address of a 32-byte aligned, hardware-accessible
 * `can_data_t` storage block compatible with the cache-maintenance policy.
 * \param size Size of the supplied storage block in bytes.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_set_driver_buffer(can_instance_en id, void *buffer, size_t size)
{
    can_ctx_t *ctx = get_can_ctx(id);
    uintptr_t buffer_addr;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    if (!buffer || (size < sizeof(can_data_t))) {
        return CAN_ERROR_PARAMETER;
    }

    buffer_addr = (uintptr_t)buffer;
    if ((buffer_addr % CAN_DRIVER_BUFFER_ALIGNMENT) != 0u) {
        return CAN_ERROR_PARAMETER;
    }

    if (ctx->stat.is_running || ctx->stat.is_configured) {
        return CAN_ERROR_BUSY;
    }

    ctx->data = (can_data_t *)buffer;
    ctx->user_assigned_buffer = true;

    return CAN_OK;
}

/**
 * \brief Enable selected hardware interrupt sources.
 *
 * \param id CAN instance ID.
 * \param mask Interrupt mask composed from ::can_interrupt_en values.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_enable_interrupt(can_instance_en id, uint32_t mask)
{
    can_ctx_t *ctx = get_can_ctx(id);
    uint32_t primask;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    if ((mask & ~CAN_SUPPORTED_INTERRUPT_MASK) != 0u) {
        return CAN_ERROR_PARAMETER;
    }

    primask = can_enter_critical();
    CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_PRIMARY) |=
        (mask & CAN_SUPPORTED_INTERRUPT_MASK);
    can_exit_critical(primask);

    return CAN_OK;
}

/**
 * \brief Enable all hardware interrupt sources.
 *
 * \param id CAN instance ID.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_enable_all_interrupts(can_instance_en id)
{
    can_ctx_t *ctx = get_can_ctx(id);

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_PRIMARY) = CAN_SUPPORTED_INTERRUPT_MASK;
    /* Secondary interrupt bank is reserved by this CAN HW revision. */
    CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_SECONDARY) = 0u;

    return CAN_OK;
}

/**
 * \brief Disable selected hardware interrupt sources.
 *
 * \param id CAN instance ID.
 * \param mask Interrupt mask composed from ::can_interrupt_en values.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_disable_interrupt(can_instance_en id, uint32_t mask)
{
    can_ctx_t *ctx = get_can_ctx(id);
    uint32_t primask;

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    if ((mask & ~CAN_SUPPORTED_INTERRUPT_MASK) != 0u) {
        return CAN_ERROR_PARAMETER;
    }

    primask = can_enter_critical();
    CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_PRIMARY) &=
        ~(mask & CAN_SUPPORTED_INTERRUPT_MASK);
    can_exit_critical(primask);

    return CAN_OK;
}

/**
 * \brief Disable all hardware interrupt sources.
 *
 * \param id CAN instance ID.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_disable_all_interrupts(can_instance_en id)
{
    can_ctx_t *ctx = get_can_ctx(id);

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_PRIMARY) = 0u;
    CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_SECONDARY) = 0u;

    return CAN_OK;
}

/**
 * \brief Clear selected pending hardware interrupt sources.
 *
 * \param id CAN instance ID.
 * \param mask Interrupt mask composed from ::can_interrupt_en values.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_clear_interrupt(can_instance_en id, uint32_t mask)
{
    can_ctx_t *ctx = get_can_ctx(id);

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    if ((mask & ~CAN_SUPPORTED_INTERRUPT_MASK) != 0u) {
        return CAN_ERROR_PARAMETER;
    }

    CAN_INTERRUPTS_FROM_HW(ctx->base) = (mask & CAN_SUPPORTED_INTERRUPT_MASK);

    return CAN_OK;
}

/**
 * \brief Clear all pending hardware interrupt sources.
 *
 * \param id CAN instance ID.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_clear_all_interrupts(can_instance_en id)
{
    can_ctx_t *ctx = get_can_ctx(id);

    if (!ctx) {
        return CAN_ERROR_PARAMETER;
    }

    CAN_INTERRUPTS_FROM_HW(ctx->base) = UINT32_MAX;
    /* Keep the reserved secondary interrupt bank disabled while clearing pending status. */
    CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_SECONDARY) = 0u;

    return CAN_OK;
}

/**
 * \brief Validate a TX frame before it is queued into hardware memory.
 *
 * \param tx_frame Pointer to the frame under validation.
 *
 * \return CAN_OK when valid, otherwise a negative error code.
 */
static int can_check_tx_frame(const can_tx_frame_t *tx_frame)
{
    uint32_t frame_type;
    uint32_t payload_length;
    bool is_fd;

    if (!tx_frame) {
        return CAN_INTERNAL_ERROR;
    }

    frame_type = tx_frame->header.signal_desc.fields.frame_type;
    switch (frame_type) {
    case CAN_FRAME_CLASSIC:
    case CAN_FRAME_FD:
        break;
    default:
        return CAN_INTERNAL_ERROR;
    }

    if ((tx_frame->header.signal_desc.fields.ide != 0u) &&
        (tx_frame->header.ext_id >= (1u << CAN_EXT_ID_LOW_BITS))) {
        return CAN_INTERNAL_ERROR;
    }

    is_fd = can_tx_frame_is_fd(tx_frame);
    if (is_fd) {
        payload_length = tx_frame->header.signal_desc.fields.dlc;
        if (!can_fd_payload_valid(payload_length)) {
            return CAN_INTERNAL_ERROR;
        }
    } else if (tx_frame->header.signal_desc.fields.dlc > CAN_MAX_DATA_LENGTH_CLASSIC) {
        return CAN_INTERNAL_ERROR;
    }

    return CAN_TX_COMPLETE_STATUS_OK;
}

/**
 * \brief Queue a CAN or CAN FD frame for transmission.
 *
 * \param id CAN instance ID.
 * \param high_priority `true` for the high-priority TX FIFO, `false` for the
 * low-priority TX FIFO.
 * \param frame Pointer to the TX frame description.
 * \param time Optional scheduled transmit timestamp, or `NULL` for immediate send.
 * \param callback Optional completion callback.
 * \param callback_param User-supplied callback context.
 *
 * \return CAN_OK on success, error code otherwise.
 */
can_status_en can_tx(can_instance_en id, bool high_priority, const can_tx_frame_t *frame,
                     const can_tx_schedule_time_t *time, can_tx_handler_t callback,
                     void *callback_param)
{
    can_ctx_t *ctx = get_can_ctx(id);
    can_data_t *data;
    can_tx_frame_t *tx_frame;
    int empty_task_idx;
    uint32_t i;
    uint32_t primask;
    uint32_t payload_length;
    uint32_t *frame_data;
    uint32_t hw_addr;
    uint8_t *ecc_data;
    bool is_fd;
    can_status_en ret;

    if (!ctx || !frame) {
        return CAN_ERROR_PARAMETER;
    }

    if (!ctx->stat.is_running) {
        return CAN_ERROR_NOT_RUNNING;
    }

    data = ctx->data;
    if (!data) {
        return CAN_ERROR_NOT_INITIALIZED;
    }

    if (can_check_tx_frame(frame) != 0) {
        return CAN_ERROR_PARAMETER;
    }

    ret = can_check_bus_ready(ctx);
    if (ret != CAN_OK) {
        return ret;
    }

    if (ctx->stat.tx.task_count >= ctx->tx_fifo_len) {
        return CAN_ERROR_NO_RESOURCE;
    }

    empty_task_idx = CAN_TX_SLOT_INVALID;
    for (i = 0; i < ctx->tx_fifo_len; i++) {
        if (!ctx->stat.tx.task_info[i].in_use) {
            empty_task_idx = (int)i;
            break;
        }
    }

    if (empty_task_idx == CAN_TX_SLOT_INVALID) {
        return CAN_ERROR_NO_RESOURCE;
    }

    tx_frame = &data->r_buffer.tx_frames[empty_task_idx];
    memcpy(tx_frame, frame, sizeof(*tx_frame));
    is_fd = can_tx_frame_is_fd(tx_frame);
    payload_length = tx_frame->header.signal_desc.fields.dlc;
    tx_frame->header.signal_desc.fields.frame_type =
        is_fd ? CAN_RX_FRAME_TYPE_FD : CAN_RX_FRAME_TYPE_CLASSIC;
    if (is_fd) {
        tx_frame->header.signal_desc.fields.dlc = can_fd_bytes_to_dlc(payload_length);
    }

    if (ctx->cfg.ecc_enabled) {
        frame_data = (uint32_t *)tx_frame;
        ecc_data = (uint8_t *)data->ecc_buffer.read.tx_frames[empty_task_idx];
        can_ecc_generate_block(frame_data, ecc_data,
                               sizeof(can_tx_frame_t) / CAN_DWORD_BYTES);
        can_cache_clean_desc(ecc_data,
                             sizeof(data->ecc_buffer.read.tx_frames[empty_task_idx]));
    }

    can_cache_clean_desc(tx_frame, sizeof(*tx_frame));
    hw_addr = (uint32_t)(uintptr_t)tx_frame;

    primask = can_enter_critical();
    if ((CAN_TXFIFOCOUNT(ctx->base) & 0xFFu) >= ctx->tx_fifo_len) {
        can_exit_critical(primask);
        memset(tx_frame, 0, sizeof(*tx_frame));
        if (ctx->cfg.ecc_enabled) {
            memset(data->ecc_buffer.read.tx_frames[empty_task_idx], 0,
                   sizeof(data->ecc_buffer.read.tx_frames[empty_task_idx]));
        }
        can_cache_clean_desc(tx_frame, sizeof(*tx_frame));
        if (ctx->cfg.ecc_enabled) {
            can_cache_clean_desc(data->ecc_buffer.read.tx_frames[empty_task_idx],
                                 sizeof(data->ecc_buffer.read.tx_frames[empty_task_idx]));
        }
        return CAN_ERROR_NO_RESOURCE;
    }

    ctx->stat.tx.task_info[empty_task_idx].in_use = true;
    ctx->stat.tx.task_info[empty_task_idx].callback = callback;
    ctx->stat.tx.task_info[empty_task_idx].callback_param = callback_param;
    ctx->stat.tx.task_count++;
    __DSB();
    __ISB();
    if (time) {
        CAN_TXSCHEDULETIME_L(ctx->base) = time->timestamp_low;
        CAN_TXSCHEDULETIME_H(ctx->base) = time->timestamp_high;
        CAN_TXSCHEDULEPTR(ctx->base) = hw_addr;
    } else {
        if (high_priority) {
            CAN_HITXFIFO(ctx->base) = hw_addr;
        } else {
            CAN_LOTXFIFO(ctx->base) = hw_addr;
        }
    }
    can_exit_critical(primask);

    return CAN_OK;
}

/** \brief Acknowledge CAN status interrupts that do not require callbacks. */
static void can_handle_status_interrupts(can_ctx_t *ctx, uint32_t intr_stat)
{
    CAN_ISR_HANDLE(OVERLOAD_DETECTED);
    CAN_ISR_HANDLE(CLOSING_GOOD_RX_FRAME);
    CAN_ISR_HANDLE(TX_RETRANSMIT_REQUEST);
    CAN_ISR_HANDLE(INCREMENT_REC_8);
    CAN_ISR_HANDLE(INCREMENT_REC_1);
    CAN_ISR_HANDLE(INCREMENT_TEC_8);
    CAN_ISR_HANDLE(ERROR_FRAME_DETECTED_SYS);
    CAN_ISR_HANDLE(ABORTS_HAPPENED_SYS);
    CAN_ISR_HANDLE(TX_FIFO_EMPTY);
    CAN_ISR_HANDLE(RX_PTR_BUFS_FIFO_ALMOST_EMPTY);
    CAN_ISR_HANDLE(RX_PTR_BUFS_FIFO_EMPTY);
}

/** \brief Dispatch CAN transfer-completion interrupts. */
static void can_handle_transfer_interrupts(can_instance_en id, can_ctx_t *ctx,
                                           uint32_t intr_stat)
{
    int ret;

    if (CAN_INTR_PENDING(intr_stat, USED_BUFFERS_NOT_EMPTY)) {
        /* Used-buffer FIFO carries completed TX slots and received RX frames. */
        CAN_INTR_CLEAR(USED_BUFFERS_NOT_EMPTY);
        ret = can_used_buffers_not_empty_isr(id);
        if (ret != CAN_OK) {
            if (ret == CAN_ERROR_ECC) {
                (void)can_sw_reset(id);
                ctx->stat.is_running = false;
                SET_REG_FIELD(CAN_OPERATIONAL_REG(ctx->base),
                              CAN_OPERATIONAL_REG__OPERATIONAL_POS,
                              CAN_OPERATIONAL_REG__OPERATIONAL_WIDTH, CAN_REG_FIELD_DISABLE);
            } else if (ret == CAN_ERROR_BUS_OFF) {
                ctx->stat.is_running = false;
                SET_REG_FIELD(CAN_OPERATIONAL_REG(ctx->base),
                              CAN_OPERATIONAL_REG__OPERATIONAL_POS,
                              CAN_OPERATIONAL_REG__OPERATIONAL_WIDTH, CAN_REG_FIELD_DISABLE);
            } else {
                CAN_ASSERT(false);
            }
        }
    }

    /* Acknowledge transmit-completion/error and bus-state status bits. */
    CAN_ISR_HANDLE(CLTX_NOACK);
    CAN_ISR_HANDLE(FDTX_NOACK);
    CAN_ISR_HANDLE(CLTX_GOOD);
    CAN_ISR_HANDLE(FDTX_GOOD);
    CAN_ISR_HANDLE_AND_DISABLE(BUS_STATE1);
    CAN_ISR_HANDLE_AND_DISABLE(BUS_STATE2);
    if (can_read_bus_state(ctx) == CAN_BUS_BUS_OFF) {
        /* Force the controller stopped when hardware reports bus-off. */
        SET_REG_FIELD(CAN_OPERATIONAL_REG(ctx->base),
                      CAN_OPERATIONAL_REG__OPERATIONAL_POS,
                      CAN_OPERATIONAL_REG__OPERATIONAL_WIDTH, CAN_REG_FIELD_DISABLE);
        ctx->stat.is_running = false;
    }
}

/** \brief Acknowledge CAN watchdog, panic, and ECC/parity diagnostics. */
static void can_handle_diagnostic_interrupts(can_ctx_t *ctx, uint32_t intr_stat)
{
    CAN_ISR_HANDLE(WATCHDOG_INTERRUPT);
    CAN_ISR_HANDLE(GAP);
    CAN_ISR_HANDLE(PANIC_NO_BUFFERS);
    CAN_ISR_HANDLE(PANIC_TX_BYTE_UNAVALABLE);
    CAN_ISR_HANDLE(PANIC_TX_START_FAILED);
    CAN_ISR_HANDLE(PANIC_TX_WRONG_FRAME);
    CAN_ISR_HANDLE(CANNOT_FIX);
    CAN_ISR_HANDLE(FIXED);
    CAN_ISR_HANDLE_AND_DISABLE(PANICS);
    CAN_ISR_HANDLE(ILLEGAL_PARITY);
    CAN_ISR_HANDLE(ILLEGAL_SM_STATES);
}

/** \brief Dispatch sampled timestamp interrupts. */
static void can_handle_timestamp_interrupts(can_ctx_t *ctx, uint32_t intr_stat)
{
    uint32_t timestamp_l;
    uint32_t timestamp_h;

    if (CAN_INTR_PENDING(intr_stat, NEW_SAMPLE_TIMESTAMP)) {
        /* Deliver sampled timestamp events through the optional callback. */
        CAN_INTR_CLEAR(NEW_SAMPLE_TIMESTAMP);

        if (ctx->stat.timestamp_handler) {
            timestamp_l = CAN_SAMPLED_TIMESTAMP_L(ctx->base);
            timestamp_h = CAN_SAMPLED_TIMESTAMP_H(ctx->base);
            ctx->stat.timestamp_handler(ctx->stat.timestamp_callback_param, timestamp_l, timestamp_h);
        }
    }
}

/**
 * \brief CAN interrupt service routine.
 *
 * \param id CAN instance ID.
 */
ISR_CODE void can_isr(can_instance_en id)
{
    can_ctx_t *ctx = get_can_ctx(id);
    uint32_t intr_stat;
    uint32_t intr_mask;

    if (!ctx) {
        return;
    }

    /* Process only interrupt sources that the driver enabled during configure. */
    intr_mask = CAN_INTERRUPT_MASK(ctx->base, CAN_INTERRUPT_MASK_PRIMARY);
    intr_stat = CAN_INTERRUPTS_FROM_HW(ctx->base);
    intr_stat &= intr_mask;

    if (intr_stat == 0u) {
        return;
    }

    /* CAN ISR is non-reentrant and assumes one active execution context per instance. */
    ctx->stat.isr_running = true;

    if (!ctx->stat.is_running) {
        /* Drop stale hardware status if an IRQ races with stop/deinit. */
        CAN_INTERRUPTS_FROM_HW(ctx->base) = intr_stat;
        ctx->stat.isr_running = false;
        return;
    }

    can_handle_status_interrupts(ctx, intr_stat);
    can_handle_transfer_interrupts(id, ctx, intr_stat);
    can_handle_diagnostic_interrupts(ctx, intr_stat);
    can_handle_timestamp_interrupts(ctx, intr_stat);

    ctx->stat.isr_running = false;
    /* Callbacks must not invoke blocking CAN APIs or reconfigure the controller. */
    can_dispatch_tx_callback_events(ctx);

    if (ctx->stat.rx.filter_count_changed) {
        /* Apply deferred RX filter compaction after callbacks finish. */
        can_rx_filter_update(id);
        ctx->stat.rx.filter_count_changed = false;
    }
}
