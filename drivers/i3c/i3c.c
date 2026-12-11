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
* \file    i3c.c
*
* \brief   This file contains API and local functions of the generic I3C driver.
*
*/

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "i3c.h"
#include "clk.h"
#include "irq.h"

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/
/** \brief Debug assert helper (no-op if configASSERT is unavailable). */
#ifndef I3C_ASSERT
#if defined(configASSERT)
#define I3C_ASSERT(cond) configASSERT(cond)
#else
#define I3C_ASSERT(cond) ((void)0)
#endif
#endif

#define I3C_IRQ_DEFAULT_PRIORITY 6U

ISR_CODE i3c_status_en i3c_isr(i3c_instance_en id);

static int i3c_irq_wrapper(unsigned int param)
{
    (void)i3c_isr((i3c_instance_en)param);
    return 0;
}

/** \brief Maximum loop count guard to avoid infinite polling. */
#define I3C_LOOP_GUARD_MAX_COUNT                    10000

/** \brief I3C timeout flag. */
#define I3C_TIMEOUT                                 10

/** \brief FIFO threshold level for ISR trigger. */
#define ISR_THRESHOLD                               4

/** \brief Convert to Gigabytes (UL). */
#define CONVERT_TO_GIGA                             (1000UL * 1000UL * 1000UL)

#define I3C_IBI_QUEUE_STATUS_IBI_ID_HJ              0x4

/** \brief I3C interrupt status mask for all interrupts. */
#define I3C_INTR_STATUS_ALL_MASK                    0x3F7F

#define I3C_CONTROLLER_INTR_STATUS_CFG_MASK         \
    (INTR_STATUS_EN__TRANSFER_ERR_STS_EN_MASK |     \
     INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_MASK |   \
     INTR_STATUS_EN__RESP_READY_STS_EN_MASK |       \
     INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_MASK |  \
     INTR_STATUS_EN__IBI_UPDATED_STS_EN_MASK |      \
     INTR_STATUS_EN__IBI_THLD_STS_EN_MASK)

#define I3C_CONTROLLER_INTR_SIGNAL_CFG_MASK         \
    (INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_MASK |  \
     INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_MASK |\
     INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_MASK |    \
     INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_MASK |\
     INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_MASK |   \
     INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_MASK)

/** \brief Max allowed TID with 4-bit field. */
#define I3C_RESP_MAX_TID                            16
#define I3C_RESP_USER_MAX_TID                       8

/** \brief TID used for controller write data status. */
#define I3C_RESP_TARGET_RX_TID                      0x8

/** \brief Size of device address table register (32-bit). */
#define I3C_REG_DEV_ADDR_TABLE_SIZE                 0x4

/** \brief Maximum number of devices supported. */
#define I3C_MAX_NUM_OF_DEVICES_SUPPORTED            18
#define I3C_PID_BYTE_COUNT                          6
#define I3C_BITS_PER_BYTE                           8

#define I3C_BROADCAST_ADDRESS                       0x7E

#define I3C_CONTROLLER_TRANSFER_STATE_HALTED        0x13

#define I3C_TARGET_TRANSFER_STATE_HALTED            0x6

#define I3C_MAX_SHORT_DATA_ARG_SIZE                 3
#define I3C_BYTES_PER_FIFO_ENTRY                    4
#define I3C_HDR_DDR_READ_CMD                        0xA0u

#define I3C_PID_MSB_SHIFT                           32
#define I3C_PID_DCT_MSB_SHIFT                       16
#define I3C_PID_LSB_MASK                            0xFFFFu
#define I3C_UINT32_BIT_WIDTH                        32
#define I3C_WORD_ALIGN_OFFSET                       (I3C_BYTES_PER_FIFO_ENTRY - 1)
#define I3C_TWO_BYTE_ARG_SIZE                       2
#define I3C_DEFAULT_DEV_NACK_RETRY_COUNT            2
#define I3C_BCR_IBI_PAYLOAD_CAPABLE_BIT             2

/** \brief Default timing values used for SDR timing presets */
#define I3C_TIMING_I2C_FM_T_HIGH_TYP_NS             1000u
#define I3C_TIMING_I2C_FM_T_LOW_TYP_NS              1500u
#define I3C_TIMING_I2C_FMP_T_HIGH_TYP_NS            400u
#define I3C_TIMING_I2C_FMP_T_LOW_TYP_NS             600u
#define I3C_TIMING_I3C_OD_T_HIGH_TYP_NS             40u
#define I3C_TIMING_I3C_OD_T_LOW_TYP_NS              200u
#define I3C_TIMING_I3C_PP_T_HIGH_TYP_NS             40u
#define I3C_TIMING_I3C_PP_T_LOW_TYP_NS              40u
#define I3C_TIMING_I3C_SDR1_PERIOD_NS               125u
#define I3C_TIMING_I3C_SDR2_PERIOD_NS               167u
#define I3C_TIMING_I3C_SDR3_PERIOD_NS               250u
#define I3C_TIMING_I3C_SDR4_PERIOD_NS               500u

#define I3C_MAX_THRESHOLD_VALUE                     64
#define I3C_VALID_THRESHOLD_32                      32
#define I3C_VALID_THRESHOLD_16                      16
#define I3C_VALID_THRESHOLD_8                       8
#define I3C_VALID_THRESHOLD_4                       4
#define I3C_VALID_THRESHOLD_2                       2
#define I3C_VALID_THRESHOLD_1                       1
#define I3C_ENCODED_THRESHOLD_64                    5
#define I3C_ENCODED_THRESHOLD_32                    4
#define I3C_ENCODED_THRESHOLD_16                    3
#define I3C_ENCODED_THRESHOLD_8                     2

/** \brief Hardware error status codes. */
#define I3C_HW_ERROR_STATUS_CRC_ERROR               1
#define I3C_HW_ERROR_STATUS_PARITY_ERROR            2
#define I3C_HW_ERROR_STATUS_FRAME_ERROR             3
#define I3C_HW_ERROR_STATUS_ILLEGAL_ADDRESS         4
#define I3C_HW_ERROR_STATUS_ADDRESS_NACK            5
#define I3C_HW_ERROR_STATUS_DATA_NACK               6
#define I3C_HW_ERROR_STATUS_TRANSFER_ABORT          8
#define I3C_HW_ERROR_STATUS_I2C_W_NACK_ERROR        9
#define I3C_HW_ERROR_STATUS_MASTER_ABORT            12
#define I3C_HW_ERROR_STATUS_QUEUE_FULL              13
#define I3C_HW_ERROR_STATUS_QUEUE_EMPTY             14
#define I3C_HW_ERROR_STATUS_UNSUPPORTED_MODE        15

/** \brief Maximum SIR payload size per I3C spec */
#define I3C_MAX_SIR_PAYLOAD_SIZE                    5
#define I3C_TRANSFER_ARG_MAX_DATA_LEN               0xFFFFu
#define I3C_TRANSFER_ARG_MAX_ALIGNED_DATA_LEN       65520
#define I3C_TARGET_MAX_RW_LENGTH                    0xFFFFu
#define I3C_SLV_CHAR_CTRL_BCR_POS                   0
#define I3C_SLV_CHAR_CTRL_BCR_MASK                  (0xFFu << I3C_SLV_CHAR_CTRL_BCR_POS)

/**
 * \brief IBI status values in SLV_IBI_RESP register (bits [1:0])
 */
#define I3C_IBI_STS_ACCEPTED                        0  /**< IBI accepted by controller */
#define I3C_IBI_STS_NOT_ATTEMPTED                   1  /**< IBI not attempted */
#define I3C_IBI_STS_EARLY_TERMINATE                 2  /**< IBI terminated early by controller */

/* ns → cycles (rounded) */
#define NS_TO_CNT(ns, clk) \
        (uint32_t)(((uint64_t)(ns) * (clk) + (CONVERT_TO_GIGA / 2)) / CONVERT_TO_GIGA)

/*-----------------------------------------------------------------------------
 * I3C Broadcast Common Command Codes (CCC)
 *----------------------------------------------------------------------------*/
#define I3C_CCC_ENEC                                0x00
#define I3C_CCC_DISEC                               0x01
#define I3C_CCC_XXEC_HJ_BIT                         0x8
#define I3C_CCC_XXEC_INT_BIT                        0x1
#define I3C_CCC_ENTAS0                              0x02
#define I3C_CCC_ENTAS1                              0x03
#define I3C_CCC_ENTAS2                              0x04
#define I3C_CCC_ENTAS3                              0x05
#define I3C_CCC_RSTDAA                              0x06
#define I3C_CCC_ENTDAA                              0x07
#define I3C_CCC_DEFTGTS                             0x08
#define I3C_CCC_SETMWL                              0x09
#define I3C_CCC_SETMRL                              0x0A
#define I3C_CCC_ENTTM                               0x0B
#define I3C_CCC_SETBUSCON                           0x0C
#define I3C_CCC_ENDXFER                             0x0C
#define I3C_CCC_ENTHDR0                             0x20
#define I3C_CCC_ENTHDR1                             0x21
#define I3C_CCC_ENTHDR2                             0x22
#define I3C_CCC_ENTHDR3                             0x23
#define I3C_CCC_ENTHDR4                             0x24
#define I3C_CCC_ENTHDR5                             0x25
#define I3C_CCC_ENTHDR6                             0x26
#define I3C_CCC_ENTHDR7                             0x27
#define I3C_CCC_SETXTIME                            0x28
#define I3C_CCC_SETAASA                             0x29
#define I3C_CCC_RSTACT                              0x2A
#define I3C_CCC_DEFGRPA                             0x2B
#define I3C_CCC_RSTGRPA                             0x2C
#define I3C_CCC_MLANE                               0x2D

/*-----------------------------------------------------------------------------
 * I3C Direct Common Command Codes (CCC)
 *----------------------------------------------------------------------------*/
#define I3C_CCC_ENEC_D                              0x80
#define I3C_CCC_DISEC_D                             0x81
#define I3C_CCC_ENTAS0_D                            0x82
#define I3C_CCC_ENTAS1_D                            0x83
#define I3C_CCC_ENTAS2_D                            0x84
#define I3C_CCC_ENTAS3_D                            0x85
#define I3C_CCC_SETDASA                             0x87
#define I3C_CCC_SETNEWDA                            0x88
#define I3C_CCC_SETMWL_D                            0x89
#define I3C_CCC_SETMRL_D                            0x8A
#define I3C_CCC_GETMWL_D                            0x8B
#define I3C_CCC_GETMRL_D                            0x8C
#define I3C_CCC_GETPID_D                            0x8D
#define I3C_CCC_GETBCR_D                            0x8E
#define I3C_CCC_GETDCR_D                            0x8F
#define I3C_CCC_GETSTATUS_D                         0x90
#define I3C_CCC_GETACCCR_D                          0x91
#define I3C_CCC_ENDXFER_D                           0x92
#define I3C_CCC_SETBRGTGT_D                         0x93
#define I3C_CCC_GETMXDS_D                           0x94
#define I3C_CCC_GETCAPS_D                           0x95
#define I3C_CCC_SETROUTE_D                          0x96
#define I3C_CCC_D2DXFER_D                           0x97
#define I3C_CCC_SETXTIME_D                          0x98
#define I3C_CCC_GETXTIME_D                          0x99
#define I3C_CCC_RSTACT_D                            0x9A
#define I3C_CCC_SETGRPA_D                           0x9B
#define I3C_CCC_RSTGRPA_D                           0x9C
#define I3C_CCC_MLANE_D                             0x9D

/*-----------------------------------------------------------------------------
 * I3C Command Queue Attributes
 *----------------------------------------------------------------------------*/
#define I3C_CMD_QUEUE_ATTR_TRANSFER_COMMAND         0x0
#define I3C_CMD_QUEUE_ATTR_TRANSFER_ARGUMENT        0x1
#define I3C_CMD_QUEUE_ATTR_SHORT_DATA_ARGUMENT      0x2
#define I3C_CMD_QUEUE_ATTR_ADDR_ASSIGN_COMMAND      0x3

#define I3C_CMD_QUEUE_RNW_WRITE                     0x0
#define I3C_CMD_QUEUE_RNW_READ                      0x1

/* SDR transfer. CMD field not valid */
#define I3C_CMD_QUEUE_CP_INVALID                    0x0
/* CCC/HDR transfer. CMD field valid */
#define I3C_CMD_QUEUE_CP_VALID                      0x1
#define I3C_CMD_QUEUE_ROC_REQUIRED                  1

#define I3C_CMD_QUEUE_TOC_RESTART                   0
#define I3C_CMD_QUEUE_TOC_STOP                      1

/* DAA Configuration */
#define I3C_ENTDAA_RESPONSE_BUFFER_SIZE             8        /* 6 bytes PID + 1 BCR + 1 DCR */
#define I3C_DYNAMIC_ADDRESS_RANGE_MIN               0x08     /* First valid dynamic address */
#define I3C_DYNAMIC_ADDRESS_RANGE_MAX               0x7D     /* Last valid (0x7E/0x7F reserved) */
#define I3C_STATIC_ADDR_7_BIT_MASK                  0x7F
#define I3C_DYNAMIC_ADDR_PARITY_BIT_POS             7

#define I3C_PROGRAM_TARGET_ID_REGS(base, target_id)                           \
    do {                                                                      \
        uint32_t reg_val;                                                     \
        I3C_SLV_PID_VALUE(base) = (uint32_t)((target_id).pid & 0xFFFFFFFFu);  \
        I3C_SLV_MIPI_ID_VALUE(base) =                                         \
            (uint32_t)((target_id).pid >> I3C_PID_MSB_SHIFT);                 \
        reg_val  = I3C_SLV_CHAR_CTRL(base);                                   \
        reg_val &= ~(I3C_SLV_CHAR_CTRL_BCR_MASK | SLV_CHAR_CTRL__DCR_MASK);   \
        reg_val |= (((target_id).bcr & 0xFFu) << I3C_SLV_CHAR_CTRL_BCR_POS);  \
        reg_val |= SLV_CHAR_CTRL__DCR_SET((target_id).dcr);                   \
        I3C_SLV_CHAR_CTRL(base) = reg_val;                                    \
    } while (0)

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/
/**
 * \brief Internal response handling path classification for ISR dispatch.
 */
typedef enum {
    I3C_RESP_PATH_NONE = 0,
    I3C_RESP_PATH_CTRL_WR,
    I3C_RESP_PATH_CTRL_RD,
    I3C_RESP_PATH_TGT_RD,
    I3C_RESP_PATH_TGT_WR
} i3c_resp_path_en;

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/
/**
 * \brief I³C Command Register Representation.
 *
 * This union represents various I³C command formats that are written to or
 * interpreted from command queues or registers in the I³C controller. Depending
 * on the context, the data format can be one of the following:
 *  - Transfer Command
 *  - Transfer Argument
 *  - Short Data Argument
 *  - Address Assignment Command
 *
 * Each format overlays the same 32-bit value and is used to configure or
 * interpret specific command behaviors in the I³C protocol.
 */
typedef union {
    uint32_t raw;                                /**< Raw 32-bit command value */

    /**
     * \brief I³C Transfer Command Format.
     *
     * Used to specify transfer operations such as read or write, with
     * parameters like transaction ID, command type, speed, and various control
     * flags.
     */
    struct {
        uint32_t cmd_attr : 3;                   /**< Command Attribute */
        uint32_t tid : 4;                        /**< Transaction ID */
        uint32_t cmd : 8;                        /**< Transfer Command */
        uint32_t cp : 1;                         /**< Command Present */
        uint32_t dev_indx : 5;                   /**< Device Index */
        uint32_t speed : 3;                      /**< Transfer Speed */
        uint32_t : 1;                            /**< Reserved */
        uint32_t dbp : 1;                        /**< Defining Byte Present */
        uint32_t roc : 1;                        /**< Response on Completion */
        uint32_t sdap : 1;                       /**< Short Data Argument Present */
        uint32_t rnw : 1;                        /**< Read/Write Indicator (0 = Write, 1 = Read) */
        uint32_t : 1;                            /**< Reserved */
        uint32_t toc : 1;                        /**< Termination On Completion */
        uint32_t pec : 1;                        /**< Parity Error Check Enable */
    } transfer_cmd;

    /**
     * \brief I³C Transfer Argument Format.
     *
     * Used to specify argument data for a command, including defining byte
     * and data length.
     */
    struct {
        uint32_t cmd_attr : 3;                   /**< Command Attribute */
        uint32_t : 5;                            /**< Reserved */
        uint32_t db : 8;                         /**< Defining Byte Value */
        uint32_t data_len : 16;                  /**< Transfer Data Length */
    } transfer_arg;

    /**
     * \brief I³C Short Data Argument Format.
     *
     * Used for sending short arguments (e.g., up to 3 bytes) directly within
     * the command.
     */
    struct {
        uint32_t cmd_attr : 3;                   /**< Command Attribute */
        uint32_t byte_strb : 3;                  /**< Byte Strobe (Indicates valid data bytes) */
        uint32_t : 2;                            /**< Reserved */
        uint32_t data_byte_0 : 8;                /**< Data Byte 0 / Defining Byte */
        uint32_t data_byte_1 : 8;                /**< Data Byte 1 */
        uint32_t data_byte_2 : 8;                /**< Data Byte 2 */
    } short_data_arg;

    /**
     * \brief I³C Address Assignment Command Format.
     *
     * Used during Dynamic Address Assignment to issue CCC commands such as
     * ENTDAA or SETDASA.
     */
    struct {
        uint32_t cmd_attr : 3;                   /**< Command Attribute */
        uint32_t tid : 4;                        /**< Transaction ID */
        uint32_t cmd : 8;                        /**< Address Assignment CCC Command */
        uint32_t : 1;                            /**< Reserved */
        uint32_t dev_indx : 5;                   /**< Device Index (target device) */
        uint32_t dev_count : 5;                  /**< Number of devices involved */
        uint32_t roc : 1;                        /**< Response On Completion */
        uint32_t : 3;                            /**< Reserved */
        uint32_t toc : 1;                        /**< Termination On Completion */
        uint32_t : 1;                            /**< Reserved */
    } addr_assignment_cmd;

    /**
     * \brief I³C Slave Transfer Command Format.
     *
     * Used for slave transfer command data structure.
     */
    struct {
        uint32_t cmd_attr : 3;                   /**< Command Attribute */
        uint32_t tid : 3;                        /**< Transaction ID */
        uint32_t : 10;                           /**< Reserved */
        uint32_t dl : 16;                        /**< Data Length */
    } slv_transfer_cmd;
} i3c_cmd_t;

/**
 * \brief I3C command response entry read from response queue.
 */
typedef union {
    uint32_t raw;
    /* Response Data Structure */
    struct {
        uint32_t dl : 16;                        /* Data Length */
        uint32_t ccct : 8;                       /* CCC/HDR Header Type */
        uint32_t tid : 4;                        /* Transaction ID */
        uint32_t err_sts : 4;                    /* Error Type */
    } response;
} i3c_cmd_response_t;

/**
 * \brief Device Characteristics Table (DCT) entry format.
 *
 * Represents identification and characteristic data for a device on the I³C bus.
 */
typedef union i3c_dct {
    uint32_t raw[4];                             /**< Raw 128-bit DCT entry (4 x 32-bit words) */

    struct {
        uint32_t msb_provisional_id : 32;        /**< Most significant bits of Provisional ID (PID) */
        uint32_t lsb_provisional_id : 16;        /**< Least significant bits of PID */
        uint32_t : 16;                           /**< Reserved */
        uint32_t dcr : 8;                        /**< Device Characteristics Register */
        uint32_t bcr : 8;                        /**< Bus Characteristics Register */
        uint32_t : 16;                           /**< Reserved */
        uint32_t dev_dynamic_addr : 8;           /**< Device dynamic address with parity */
        uint32_t : 24;                           /**< Reserved */
    } dct;
} i3c_dct_t;

/**
 * \brief Internal Device Address Table (DAT) register encoding.
 *
 * Keeps raw hardware field layout private to the driver while public APIs use
 * the flattened \ref i3c_dat_entry_t view from the header.
 */
typedef union {
    uint32_t raw;                                /**< Raw DAT register word */
    struct {
        uint32_t static_address : 7;             /**< Static address [6:0] */
        uint32_t : 4;                            /**< Reserved [10:7] */
        uint32_t ibi_pec_en : 1;                 /**< IBI PEC enable [11] */
        uint32_t ibi_with_data : 1;              /**< IBI with data [12] */
        uint32_t sir_reject : 1;                 /**< SIR reject [13] */
        uint32_t mr_reject : 1;                  /**< MR reject [14] */
        uint32_t : 1;                            /**< Reserved [15] */
        uint32_t dev_dynamic_addr : 8;           /**< Dynamic address + parity [23:16] */
        uint32_t : 5;                            /**< Reserved [28:24] */
        uint32_t dev_nack_retry_cnt : 2;         /**< NACK retry count [30:29] */
        uint32_t device : 1;                     /**< Legacy I2C device bit [31] */
    } dat;
} i3c_dat_t;

/**
 * \brief Internal CCC metadata entry used by lookup table.
 */
typedef struct {
    uint8_t ccc_id;           /**< CCC command identifier */
    uint8_t arg_size;         /**< Size of CCC arguments */
} i3c_ccc_info_t;

/**
 * \brief Per-TID CCC response metadata used to decode queued CCC responses.
 */
typedef struct {
    uint8_t ccc_id;           /**< CCC opcode associated with the queued response */
    uint8_t dat_index;        /**< DAT index for direct CCC, UINT8_MAX for broadcast */
    bool    valid;            /**< Metadata validity flag */
} i3c_ccc_resp_meta_t;

/**
 * \brief IBI Queue Status Data Structure (without payload configuration)
 *
 * Represents the 32-bit IBI status read from IBI_QUEUE_PORT register.
 * Format: DWC_mipi_i3c controller IBI without Payload Status Structure
 */
typedef union {
    uint32_t raw;                 /**< Raw 32-bit IBI queue entry */
    struct {
        uint32_t dl : 8;          /**< Data Length [7:0] */
        uint32_t ibi_id : 8;      /**< IBI ID [15:8] - Target dynamic address */
        uint32_t : 12;            /**< Reserved [27:16] */
        uint32_t ibi_sts : 4;     /**< IBI Status [31:28] */
    } ibi_status;
} i3c_ibi_queue_data_t;

/**
 * \brief Internal request descriptor for ns-to-count conversion helper.
 */
typedef struct {
    uint32_t ns;              /**< Timing value in nanoseconds. */
    uint32_t width;           /**< Target register field width in bits. */
    uint32_t *out;            /**< Output pointer for computed count. */
} i3c_ns_cnt_req_t;

/**
 * \brief Per-instance runtime context for I3C driver state.
 */
typedef struct {
    /* Hardware binding  */
    I3C_REG_Type *base;           /**< I3C register base address */
    IRQn_Type     irqn;           /**< Interrupt number */
    uint32_t      tx_fifo_depth;  /**< Depth of the transmit FIFO */
    uint32_t      rx_fifo_depth;  /**< Depth of the receive FIFO */
    clk_ids_en    clk_id;         /**< Clock ID */
    uint8_t       tid;            /**< Transaction ID */
    uint8_t       active_tid;   /**< Active transaction ID for current command response matching */

    /* Operating mode */
    i3c_mode_en mode;             /**< Controller or Target mode */

    /* Transfer state */
    bool xfer_active;             /**< Non-blocking transfer in progress */

    uint32_t  *tx_buf;            /**< TX buffer pointer */
    uint32_t  tx_len;             /**< TX buffer length */
    uint32_t  tx_idx;             /**< TX progress index */
    uint8_t   *tx_chain_ptr;      /**< Next TX chunk pointer for controller non-blocking write */
    uint32_t  tx_chain_remaining; /**< Remaining TX bytes across chained chunks */

    uint32_t  *rx_buf;            /**< RX buffer pointer */
    uint32_t  rx_len;             /**< RX buffer length */
    uint32_t  rx_idx;             /**< RX progress index */
    uint8_t   *rx_chain_ptr;      /**< Next RX chunk pointer for controller non-blocking read */
    uint32_t  rx_chain_remaining; /**< Remaining RX bytes across chained chunks */

    /* Current transfer metadata */
    i3c_current_xfer_t current_xfer; /**< Current transfer info */

    i3c_transfer_dir_en dir;       /**< Transfer direction */
    bool                send_stop; /**< Send STOP condition? */

    /* DAA Management */
    bool      daa_performed;      /**< DAA has been performed */
    uint8_t   next_dynamic_addr;  /**< Next dynamic address to assign */
    uint8_t   device_count;       /**< Number of configured devices */
    i3c_dat_entry_t device_addr_table[I3C_MAX_NUM_OF_DEVICES_SUPPORTED]; /**< DAT cache */
    i3c_dct_t device_char_table[I3C_MAX_NUM_OF_DEVICES_SUPPORTED]; /**< DCT cache */

    /* IBI handling */
    uint8_t  ibi_buf[UINT8_MAX];  /**< IBI data buffer (controller mode) */
    uint32_t ibi_len;             /**< IBI payload length */
    bool     ibi_updated;         /**< IBI updated flag */
    bool     mr_busowner_updated; /**< MR bus-owner update observed */
    uint8_t  hj_requested_count;  /**< Hot join request count */
    uint32_t controller_event_mask; /**< Controller callback notification mask */
    i3c_ccc_resp_meta_t ccc_resp_meta[I3C_RESP_MAX_TID]; /**< CCC metadata by TID */
    i3c_cmd_response_t  ccc_resp_peek; /**< Cached peeked CCC response word */
    bool                ccc_resp_peek_valid; /**< Cached peek validity */

    /* Callbacks */
    i3c_event_cb_t event_cb;      /**< User event callback */
    void          *user_data;     /**< User data */
} i3c_ctx_t;

/*******************************************************************************
*                             Variable definitions
*******************************************************************************/
#define I3C_CTX(ID, BASE, IRQn, TX_FIFO, RX_FIFO, CLK, MODE)      \
    static i3c_ctx_t ctx_##ID = {                                 \
        .base          = (I3C_REG_Type *)(BASE),                  \
        .irqn          = IRQn,                                    \
        .tx_fifo_depth = TX_FIFO,                                 \
        .rx_fifo_depth = RX_FIFO,                                 \
        .clk_id        = CLK,                                     \
        .mode          = MODE,                                    \
        .event_cb      = NULL,                                    \
        .user_data     = NULL,                                    \
    };
SOC_I3C_LIST
#undef I3C_CTX

static i3c_ctx_t * const i3c_ctx_map[I3C_INSTANCE_COUNT] = {
    #define I3C_CTX(ID, BASE, IRQ, TX_FIFO, RX_FIFO, CLK, MODE) (&ctx_##ID),
    SOC_I3C_LIST
    #undef I3C_CTX
};

/* Lookup table for CCC commands and their argument sizes */
static const i3c_ccc_info_t ccc_lookup_table[] = {
    /* Broadcast Commands */
    {I3C_CCC_ENEC,          1},   /* Enable Events Command  */
    {I3C_CCC_DISEC,         1},   /* Disable Events Command */
    {I3C_CCC_ENTAS0,        0},   /* Enter Activity State 0 */
    {I3C_CCC_ENTAS1,        0},   /* Enter Activity State 1 */
    {I3C_CCC_ENTAS2,        0},   /* Enter Activity State 2 */
    {I3C_CCC_ENTAS3,        0},   /* Enter Activity State 3 */
    {I3C_CCC_RSTDAA,        0},   /* Reset Dynamic Address Assignment */
    {I3C_CCC_ENTDAA,        0},   /* Enter Dynamic Address Assignment */
    {I3C_CCC_DEFTGTS,       255}, /* Define List of Targets (variable length) */
    {I3C_CCC_SETMWL,        2},   /* Set Max Write Length */
    {I3C_CCC_SETMRL,        3},   /* Set Max Read Length */
    {I3C_CCC_ENTTM,         1},   /* Enter Test Mode */
    {I3C_CCC_SETBUSCON,     1},   /* Set Bus Context */
    {I3C_CCC_ENDXFER,       2},   /* Data Transfer Ending Procedure Control */
    /* HDR Commands */
    {I3C_CCC_ENTHDR0,       0},   /* Enter HDR Mode 0 */
    {I3C_CCC_ENTHDR1,       0},   /* Enter HDR Mode 1 */
    {I3C_CCC_ENTHDR2,       0},   /* Enter HDR Mode 2 */
    {I3C_CCC_ENTHDR3,       0},   /* Enter HDR Mode 3 */
    {I3C_CCC_ENTHDR4,       0},   /* Enter HDR Mode 4 */
    {I3C_CCC_ENTHDR5,       0},   /* Enter HDR Mode 5 */
    {I3C_CCC_ENTHDR6,       0},   /* Enter HDR Mode 6 */
    {I3C_CCC_ENTHDR7,       0},   /* Enter HDR Mode 7 */
    {I3C_CCC_SETXTIME,      0},   /* Exchange Timing Information */
    {I3C_CCC_SETAASA,       0},   /* Set All Addresses to Static Addresses */
    {I3C_CCC_RSTACT,        1},   /* Target Reset Action */
    /* Direct Commands */
    {I3C_CCC_ENEC_D,        1},   /* Enable Events Command (Direct) */
    {I3C_CCC_DISEC_D,       1},   /* Disable Events Command (Direct) */
    {I3C_CCC_ENTAS0_D,      0},   /* Enter Activity State 0 (Direct) */
    {I3C_CCC_ENTAS1_D,      0},   /* Enter Activity State 1 (Direct) */
    {I3C_CCC_ENTAS2_D,      0},   /* Enter Activity State 2 (Direct) */
    {I3C_CCC_ENTAS3_D,      0},   /* Enter Activity State 3 (Direct) */
    {I3C_CCC_SETDASA,       0},   /* Set Dynamic Address from Static Address */
    {I3C_CCC_SETNEWDA,      1},   /* Set New Dynamic Address */
    {I3C_CCC_SETMWL_D,      2},   /* Set Max Write Length (Direct) */
    {I3C_CCC_SETMRL_D,      3},   /* Set Max Read Length (Direct) */
    {I3C_CCC_GETMWL_D,      2},   /* Get Max Write Length (Direct) */
    {I3C_CCC_GETMRL_D,      2},   /* Get Max Read Length (Direct) */
    {I3C_CCC_GETPID_D,      6},   /* Get 48-bit Provisioned ID */
    {I3C_CCC_GETBCR_D,      1},   /* Get Bus Characteristics Register */
    {I3C_CCC_GETDCR_D,      1},   /* Get Device Characteristic Register */
    {I3C_CCC_GETSTATUS_D,   2},   /* Get Current Status */
    {I3C_CCC_GETACCCR_D,    1},   /* Get Accept Controller Role */
    {I3C_CCC_ENDXFER_D,     2},   /* Data Transfer Ending Procedure Control (Direct) */
    {I3C_CCC_SETBRGTGT_D,   0},   /* Set Bridge Target */
    {I3C_CCC_GETMXDS_D,     5},   /* Get Max Data Speed */
    {I3C_CCC_GETCAPS_D,     4},   /* Get Device Capability */
    {I3C_CCC_SETXTIME_D,    0},   /* Exchange Timing Information (Direct) */
    {I3C_CCC_GETXTIME_D,    0},   /* Get Exchange Timing Information (Direct) */
    {I3C_CCC_RSTACT_D,      1}    /* Target Reset Action (Direct) */
};

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
 * \brief   Helper to get the context struct based on instance id.
 *
 * \param   id I3C instance ID.
 *
 * \return  Context from context map.
 */
__STATIC_INLINE i3c_ctx_t *get_i3c_ctx(i3c_instance_en id)
{
    if ((uint32_t)id >= (uint32_t)I3C_INSTANCE_COUNT) {
        I3C_ASSERT(false);
        return NULL;
    }
    return i3c_ctx_map[id];
}

/**
 * \brief   Maps hardware error code to driver status code.
 *
 * \param   hw_err  Hardware response error status.
 *
 * \return  Driver status corresponding to hardware error.
 */
static i3c_status_en i3c_map_hw_error_to_status(uint8_t hw_err)
{
    switch (hw_err) {
        case I3C_HW_ERROR_STATUS_CRC_ERROR:
            return I3C_ERROR_CRC;
        case I3C_HW_ERROR_STATUS_PARITY_ERROR:
            return I3C_ERROR_PARITY;
        case I3C_HW_ERROR_STATUS_FRAME_ERROR:
            return I3C_ERROR_FRAME;
        case I3C_HW_ERROR_STATUS_ILLEGAL_ADDRESS:
            return I3C_ERROR_BROADCAST_ADDR_NACK;
        case I3C_HW_ERROR_STATUS_ADDRESS_NACK:
            return I3C_ERROR_ADDR_NACK;
        case I3C_HW_ERROR_STATUS_DATA_NACK:
            return I3C_ERROR_TRANSFER;
        case I3C_HW_ERROR_STATUS_TRANSFER_ABORT:
            return I3C_ERROR_TRANSFER_TERMINATED;
        case I3C_HW_ERROR_STATUS_I2C_W_NACK_ERROR:
            return I3C_ERROR_I2C_WR_DATA_NACK;
        case I3C_HW_ERROR_STATUS_MASTER_ABORT:
            return I3C_ERROR_TRANSFER_TERMINATED;
        case I3C_HW_ERROR_STATUS_QUEUE_FULL:
            return I3C_ERROR_QUEUE_FULL;
        case I3C_HW_ERROR_STATUS_QUEUE_EMPTY:
            return I3C_ERROR_QUEUE_EMPTY;
        case I3C_HW_ERROR_STATUS_UNSUPPORTED_MODE:
            return I3C_ERROR_UNSUPPORTED_MODE;
        default:
            return I3C_ERROR_TRANSFER;
    }
}

/**
 * \brief   Reset cached CCC response queue state and per-TID metadata.
 *
 * \param   ctx I3C runtime context.
 */
static void i3c_reset_ccc_response_state(i3c_ctx_t *ctx)
{
    if (!ctx) {
        for (uint32_t idx = 0u; idx < I3C_RESP_MAX_TID; idx++) {
            ctx->ccc_resp_meta[idx].valid = false;
        }
        ctx->ccc_resp_peek_valid = false;
    }
}

/**
 * \brief   Reset runtime state in the I3C context.
 *
 * \param   ctx I3C runtime context.
 */
static void i3c_reset_runtime_state(i3c_ctx_t *ctx)
{
    if (!ctx) {
        return;
    }

    ctx->tid = 0u;
    ctx->active_tid = 0u;
    ctx->xfer_active = false;

    ctx->tx_buf = NULL;
    ctx->tx_len = 0u;
    ctx->tx_idx = 0u;
    ctx->tx_chain_ptr = NULL;
    ctx->tx_chain_remaining = 0u;

    ctx->rx_buf = NULL;
    ctx->rx_len = 0u;
    ctx->rx_idx = 0u;
    ctx->rx_chain_ptr = NULL;
    ctx->rx_chain_remaining = 0u;

    memset(&ctx->current_xfer, 0, sizeof(ctx->current_xfer));
    ctx->dir = I3C_TRANSFER_WRITE;
    ctx->send_stop = false;

    ctx->daa_performed = false;
    ctx->next_dynamic_addr = I3C_DYNAMIC_ADDRESS_RANGE_MIN;
    ctx->device_count = 0u;
    memset(ctx->device_addr_table, 0, sizeof(ctx->device_addr_table));
    memset(ctx->device_char_table, 0, sizeof(ctx->device_char_table));

    ctx->ibi_len = 0u;
    ctx->ibi_updated = false;
    ctx->mr_busowner_updated = false;
    ctx->hj_requested_count = 0u;
    ctx->controller_event_mask = I3C_EVENT_MASK_ALL;

    i3c_reset_ccc_response_state(ctx);

    ctx->event_cb = NULL;
    ctx->user_data = NULL;
}

/**
 * \brief   Allocate and return the next transaction ID.
 *
 * \details TID values are limited to the user TID range and wrap back to 0
 *          after reaching the configured maximum.
 *
 * \param   ctx Pointer to I3C context.
 *
 * \return  TID value in range [0, I3C_RESP_USER_MAX_TID - 1].
 */
__STATIC_INLINE uint8_t get_i3c_tid(i3c_ctx_t *ctx)
{
    uint8_t tid = ctx->tid;

    if (++ctx->tid >= I3C_RESP_USER_MAX_TID) {
        ctx->tid = 0u;
    }

    return tid;
}

/**
 * \brief   Initialize the I3C interface.
 *
 * Sets up the I3C peripheral with default or initial configuration.
 *
 * \param   id I3C instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
INIT_CODE i3c_status_en i3c_init(i3c_instance_en id, i3c_peripheral_mode_t mode)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }

    I3C_ASSERT(ctx->tx_fifo_depth > 0u);
    I3C_ASSERT(ctx->rx_fifo_depth > 0u);
    i3c_reset_runtime_state(ctx);
    i3c_soc_init(id, mode);
    clk_enable(ctx->clk_id);
    if (irq_request((unsigned int)ctx->irqn, I3C_IRQ_DEFAULT_PRIORITY,
                    i3c_irq_wrapper, (unsigned int)id) == 0) {
        /* Keep IRQs disabled until transfer paths enable them */
        irq_disable((unsigned int)ctx->irqn);
    }

    return I3C_OK;
}

/**
 * \brief   Deinitialize the I3C interface.
 *
 * Shuts down the I3C peripheral, disables clocks, and restores registers
 * to their reset states.
 *
 * \param   id I3C instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
INIT_CODE i3c_status_en i3c_deinit(i3c_instance_en id)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }

    irq_disable((unsigned int)ctx->irqn);
    irq_release((unsigned int)ctx->irqn);
    i3c_soc_deinit(id);
    clk_disable(ctx->clk_id);
    i3c_reset_runtime_state(ctx);

    return I3C_OK;
}

/**
 * \brief   Enables the I3C hardware block.
 *
 * \details This function enables the I3C controller or target hardware
 *          by setting the ENABLE bit in the DEVICE_CTRL register.
 *          The I3C block must be enabled after configuration is complete
 *          and before initiating any transfers.
 *
 * \param   id   I3C instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_enable(i3c_instance_en id)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }

    /* Enable I3C block */
    SET_REG_FIELD(I3C_DEVICE_CTRL(ctx->base), DEVICE_CTRL__ENABLE_POS,
                  DEVICE_CTRL__ENABLE_WIDTH, 1);

    return I3C_OK;
}

/**
 * \brief   Disables the I3C hardware block.
 *
 * \details This function disables the I3C controller or target hardware
 *          by clearing the ENABLE bit in the DEVICE_CTRL register.
 *          The I3C block must be disabled before reconfiguration.
 *
 * \param   id   I3C instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_disable(i3c_instance_en id)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }

    /* Disable I3C block */
    SET_REG_FIELD(I3C_DEVICE_CTRL(ctx->base), DEVICE_CTRL__ENABLE_POS,
                  DEVICE_CTRL__ENABLE_WIDTH, 0);

    return I3C_OK;
}

/**
 * \brief   Encodes a requested FIFO threshold to hardware threshold bits.
 *
 * \details First quantizes the requested dword threshold to one of supported
 *          values (1, 4, 8, 16, 32, 64), then returns the register encoding
 *          used by DATA_BUFFER_THLD_CTRL and QUEUE_THLD_CTRL fields.
 *
 * \param   threshold  Requested threshold value in dwords.
 *
 * \return  Encoded threshold value for hardware programming.
 */
static inline uint8_t i3c_encode_buffer_threshold(uint32_t threshold)
{
    if (threshold >= I3C_MAX_THRESHOLD_VALUE) {
        return I3C_ENCODED_THRESHOLD_64; /* 64 dwords */
    }
    if (threshold >= I3C_VALID_THRESHOLD_32) {
        return I3C_ENCODED_THRESHOLD_32; /* 32 dwords */
    }
    if (threshold >= I3C_VALID_THRESHOLD_16) {
        return I3C_ENCODED_THRESHOLD_16; /* 16 dwords */
    }
    if (threshold >= I3C_VALID_THRESHOLD_8) {
        return I3C_ENCODED_THRESHOLD_8; /* 8 dwords */
    }
    if (threshold >= I3C_VALID_THRESHOLD_4) {
        return 1u; /* 4 dwords */
    }
    return 0u;     /* 1 dword */
}

/**
 * \brief   Convert callback event identifier to controller notification mask.
 *
 * \param   event Event identifier.
 *
 * \return  Matching mask bit, or 0 when the event is not mask-controlled.
 */
static inline uint32_t i3c_event_to_mask(i3c_event_type_en event)
{
    switch (event) {
        case I3C_EVENT_TRANSFER_ERR:
            return I3C_EVENT_MASK_TRANSFER_ERR;
        case I3C_EVENT_TRANSFER_ABORT:
            return I3C_EVENT_MASK_TRANSFER_ABORT;
        case I3C_EVENT_RESP_READY:
            return I3C_EVENT_MASK_RESP_READY;
        case I3C_EVENT_IBI_SIR_RECEIVED:
            return I3C_EVENT_MASK_IBI_SIR_RECEIVED;
        case I3C_EVENT_IBI_HJ_REQ_RECEIVED:
            return I3C_EVENT_MASK_IBI_HJ_REQ_RECEIVED;
        case I3C_EVENT_READ_COMPLETE:
            return I3C_EVENT_MASK_READ_COMPLETE;
        case I3C_EVENT_WRITE_COMPLETE:
            return I3C_EVENT_MASK_WRITE_COMPLETE;
        case I3C_EVENT_MR_RECEIVED:
            return I3C_EVENT_MASK_MR_RECEIVED;
        case I3C_EVENT_MR_RESPONSE:
            return I3C_EVENT_MASK_MR_RESPONSE;
        default:
            return 0u;
    }
}

/**
 * \brief   Dispatch an application callback when enabled by controller policy.
 *
 * \param   ctx   I3C runtime context.
 * \param   id    I3C instance identifier.
 * \param   event Event identifier to report.
 */
static void i3c_dispatch_event(i3c_ctx_t *ctx, i3c_instance_en id,
                               i3c_event_type_en event)
{
    uint32_t event_mask;
    i3c_event_info_t event_info = {0};

    if (!ctx || !ctx->event_cb) {
        return;
    }

    event_info.event_type = event;
    event_info.status = I3C_OK;
    if (event == I3C_EVENT_TRANSFER_ERR) {
        event_info.status = I3C_ERROR_TRANSFER;
    } else if (event == I3C_EVENT_TRANSFER_ABORT) {
        event_info.status = I3C_ERROR_TRANSFER_TERMINATED;
    }

    if (ctx->dir == I3C_TRANSFER_READ) {
        event_info.transferred_length = ctx->rx_idx;
    } else if (ctx->dir == I3C_TRANSFER_WRITE) {
        event_info.transferred_length = ctx->tx_idx;
    }

    if ((ctx->mode == I3C_MODE_CONTROLLER) &&
        (ctx->current_xfer.dat_index < ctx->device_count)) {
        const i3c_dat_entry_t *dat = &ctx->device_addr_table[ctx->current_xfer.dat_index];

        event_info.dat_index = ctx->current_xfer.dat_index;
        event_info.target_addr = dat->dynamic_address;
        if (event_info.target_addr == 0u) {
            event_info.target_addr = dat->static_address;
        }
    }

    if (ctx->mode != I3C_MODE_CONTROLLER) {
        ctx->event_cb(id, &event_info, ctx->user_data);
        return;
    }

    event_mask = i3c_event_to_mask(event);
    if ((event_mask == 0u) || ((ctx->controller_event_mask & event_mask) != 0u)) {
        ctx->event_cb(id, &event_info, ctx->user_data);
    }
}

/**
 * \brief   Program controller interrupt and queue notification policy.
 *
 * \param   ctx   I3C runtime context.
 * \param   cfg   Controller interrupt configuration.
 */
static void i3c_controller_apply_interrupt_config(i3c_ctx_t *ctx,
                                                  const i3c_interrupt_config_t *cfg)
{
    I3C_REG_Type *base = ctx->base;
    uint32_t intr_status_en;
    uint32_t intr_signal_en;
    uint32_t ibi_queue_ctrl;
    uint32_t ibi_event_mask;

    intr_status_en = I3C_INTR_STATUS_EN(base);
    intr_signal_en = I3C_INTR_SIGNAL_EN(base);

    intr_status_en &= ~I3C_CONTROLLER_INTR_STATUS_CFG_MASK;
    intr_signal_en &= ~I3C_CONTROLLER_INTR_SIGNAL_CFG_MASK;

    intr_status_en |= INTR_STATUS_EN__TRANSFER_ERR_STS_EN_MASK |
                      INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_MASK |
                      INTR_STATUS_EN__RESP_READY_STS_EN_MASK |
                      INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_MASK;
    intr_signal_en |= INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_MASK |
                      INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_MASK |
                      INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_MASK |
                      INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_MASK;

    ibi_event_mask = I3C_EVENT_MASK_IBI_SIR_RECEIVED |
                     I3C_EVENT_MASK_IBI_HJ_REQ_RECEIVED |
                     I3C_EVENT_MASK_MR_RECEIVED;
    if (((cfg->event_mask & ibi_event_mask) != 0u) ||
        cfg->notify_sir_rejected ||
        cfg->notify_mr_rejected ||
        cfg->notify_hj_rejected) {
        intr_status_en |= INTR_STATUS_EN__IBI_UPDATED_STS_EN_MASK;
        intr_signal_en |= INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_MASK;
    }

    if ((cfg->event_mask & I3C_EVENT_MASK_IBI_SIR_RECEIVED) != 0u) {
        intr_status_en |= INTR_STATUS_EN__IBI_THLD_STS_EN_MASK;
        intr_signal_en |= INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_MASK;
    }

    I3C_INTR_STATUS_EN(base) = intr_status_en;
    I3C_INTR_SIGNAL_EN(base) = intr_signal_en;

    ibi_queue_ctrl = I3C_IBI_QUEUE_CTRL(base);
    ibi_queue_ctrl &= ~(IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_MASK |
                        IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_MASK |
                        IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_MASK);
    ibi_queue_ctrl |= ((uint32_t)cfg->notify_hj_rejected
                       << IBI_QUEUE_CTRL__NOTIFY_HJ_REJECTED_POS) |
                      ((uint32_t)cfg->notify_mr_rejected
                       << IBI_QUEUE_CTRL__NOTIFY_MR_REJECTED_POS) |
                      ((uint32_t)cfg->notify_sir_rejected
                       << IBI_QUEUE_CTRL__NOTIFY_SIR_REJECTED_POS);
    I3C_IBI_QUEUE_CTRL(base) = ibi_queue_ctrl;
}

/**
 * \brief   Returns the maximum value representable by a field width.
 *
 * \param   width  Field width in bits.
 *
 * \return  Maximum unsigned value for the field width.
 */
static inline uint32_t i3c_get_field_max(uint32_t width)
{
    if (width >= I3C_UINT32_BIT_WIDTH) {
        return UINT32_MAX;
    }
    return (1u << width) - 1u;
}

/**
 * \brief   Converts nanoseconds to register count with range validation.
 *
 * \details Converts a nanosecond timing value using core clock frequency,
 *          then validates that the result fits in the destination register
 *          field width.
 *
 * \param   ns           Timing value in nanoseconds.
 * \param   clk_hz       Core clock frequency in Hz.
 * \param   field_width  Destination register field width in bits.
 * \param   count        Output pointer for computed count.
 *
 * \return  Status code indicating success or parameter/range failure.
 */
static i3c_status_en i3c_ns_to_cnt_checked(uint32_t ns, uint32_t clk_hz,
                                           uint32_t field_width,
                                           uint32_t *count)
{
    uint64_t raw;
    uint32_t max_val;

    if ((!count) || (clk_hz == 0u)) {
        return I3C_ERROR_PARAMETER;
    }

    raw = NS_TO_CNT(ns, clk_hz);
    max_val = i3c_get_field_max(field_width);
    if (raw > max_val) {
        return I3C_ERROR_PARAMETER;
    }

    *count = (uint32_t)raw;
    return I3C_OK;
}

/**
 * \brief   Apply default SCL timing values for the selected SDR timing preset.
 *
 * \param   cfg  Controller configuration structure to update.
 *
 * \return  Status code indicating success or invalid preset selection.
 */
static i3c_status_en i3c_apply_sdr_timing_preset(i3c_controller_config_t *cfg)
{
    if (!cfg) {
        return I3C_ERROR_PARAMETER;
    }

    if (cfg->sdr_timing_preset == I3C_SDR_TIMING_PRESET_MANUAL) {
        return I3C_OK;
    }

    switch (cfg->sdr_timing_preset) {
        case I3C_SDR_TIMING_PRESET_SDR0_FM:
        case I3C_SDR_TIMING_PRESET_SDR1_FMP:
        case I3C_SDR_TIMING_PRESET_SDR2:
        case I3C_SDR_TIMING_PRESET_SDR3:
        case I3C_SDR_TIMING_PRESET_SDR4:
            break;
        default:
            return I3C_ERROR_PARAMETER;
    }

    cfg->scl_timing.open_drain_timing.od_high_ns = I3C_TIMING_I3C_OD_T_HIGH_TYP_NS;
    cfg->scl_timing.open_drain_timing.od_low_ns = I3C_TIMING_I3C_OD_T_LOW_TYP_NS;
    cfg->scl_timing.push_pull_timing.pp_high_ns = I3C_TIMING_I3C_PP_T_HIGH_TYP_NS;
    cfg->scl_timing.push_pull_timing.pp_low_ns = I3C_TIMING_I3C_PP_T_LOW_TYP_NS;
    cfg->scl_timing.fast_mode_timing.fm_high_ns = I3C_TIMING_I2C_FM_T_HIGH_TYP_NS;
    cfg->scl_timing.fast_mode_timing.fm_low_ns = I3C_TIMING_I2C_FM_T_LOW_TYP_NS;
    cfg->scl_timing.fast_mode_plus_timing.fmp_high_ns = I3C_TIMING_I2C_FMP_T_HIGH_TYP_NS;
    cfg->scl_timing.fast_mode_plus_timing.fmp_low_ns = I3C_TIMING_I2C_FMP_T_LOW_TYP_NS;
    cfg->scl_timing.ext_low_count_timing.ext_low_ns_1 =
        I3C_TIMING_I3C_SDR1_PERIOD_NS - I3C_TIMING_I3C_PP_T_HIGH_TYP_NS;
    cfg->scl_timing.ext_low_count_timing.ext_low_ns_2 =
        I3C_TIMING_I3C_SDR2_PERIOD_NS - I3C_TIMING_I3C_PP_T_HIGH_TYP_NS;
    cfg->scl_timing.ext_low_count_timing.ext_low_ns_3 =
        I3C_TIMING_I3C_SDR3_PERIOD_NS - I3C_TIMING_I3C_PP_T_HIGH_TYP_NS;
    cfg->scl_timing.ext_low_count_timing.ext_low_ns_4 =
        I3C_TIMING_I3C_SDR4_PERIOD_NS - I3C_TIMING_I3C_PP_T_HIGH_TYP_NS;

    return I3C_OK;
}

/**
 * \brief   Returns supported DAT capacity for the given instance.
 *
 * \details Reads hardware queue capacity and clamps it to the software
 *          supported device table size.
 *
 * \param   ctx  Pointer to I3C context.
 *
 * \return  DAT capacity in number of devices.
 */
static uint8_t i3c_get_dat_capacity(i3c_ctx_t *ctx)
{
    uint32_t hw_capacity;
    uint8_t max_capacity = I3C_MAX_NUM_OF_DEVICES_SUPPORTED;
    uint8_t dat_capacity;

    if (!ctx) {
        return max_capacity;
    }

    hw_capacity = (I3C_QUEUE_SIZE_CAPABILITY(ctx->base) &
                  QUEUE_SIZE_CAPABILITY___MASK) >>
                  QUEUE_SIZE_CAPABILITY___POS;
    if (hw_capacity == 0u) {
        return max_capacity;
    }

    dat_capacity = (uint8_t)hw_capacity;
    if (dat_capacity > max_capacity) {
        dat_capacity = max_capacity;
    }

    return dat_capacity;
}

/**
 * \brief   Checks whether current controller transfer targets a legacy I2C device.
 *
 * \param   ctx  I3C context.
 *
 * \return  true when selected DAT entry is an I2C target, false otherwise.
 */
static inline bool i3c_is_selected_i2c_target(const i3c_ctx_t *ctx)
{
    if (!ctx || (ctx->mode != I3C_MODE_CONTROLLER)) {
        return false;
    }

    if (ctx->current_xfer.dat_index >= ctx->device_count) {
        return false;
    }

    return (ctx->device_addr_table[ctx->current_xfer.dat_index].device_type == I3C_TARGET_TYPE_I2C);
}

/**
 * \brief   Computes odd parity bit for a 7-bit dynamic address.
 *
 * \param   addr  Dynamic address value.
 *
 * \return  Odd parity bit associated with \p addr.
 */
static inline uint8_t i3c_get_odd_parity_bit(uint8_t addr)
{
    uint8_t parity = 1u;

    while (addr > 0u) {
        if (addr & 1u) {
            parity = (uint8_t)!parity;
        }
        addr >>= 1u;
    }

    return parity;
}

/**
 * \brief   Pack a public DAT entry into internal DAT register encoding.
 *
 * \param   src  Public API-facing DAT entry.
 * \param   dst  Internal DAT register view.
 */
static void i3c_pack_dat_entry(const i3c_dat_entry_t *src, i3c_dat_t *dst)
{
    uint8_t parity;

    if (!src || !dst) {
        return;
    }

    dst->raw = 0u;
    dst->dat.device = (src->device_type == I3C_TARGET_TYPE_I2C) ? 1u : 0u;
    dst->dat.dev_nack_retry_cnt = src->nack_retry_count;
    dst->dat.sir_reject = src->accept_ibi ? 0u : 1u;
    dst->dat.ibi_with_data = src->ibi_has_payload ? 1u : 0u;
    dst->dat.ibi_pec_en = src->enable_ibi_pec ? 1u : 0u;
    dst->dat.mr_reject = 0u;
    dst->dat.static_address = src->static_address;
    if (src->dynamic_address != 0u) {
        parity = i3c_get_odd_parity_bit(src->dynamic_address);
        dst->dat.dev_dynamic_addr = (src->dynamic_address & I3C_STATIC_ADDR_7_BIT_MASK) |
                                    ((uint8_t)parity << I3C_DYNAMIC_ADDR_PARITY_BIT_POS);
    }
}

/**
 * \brief   Populate a public DAT entry from internal DAT register encoding.
 *
 * \param   src  Internal DAT register view.
 * \param   dst  Public API-facing DAT entry.
 */
static void i3c_fill_dat_entry(const i3c_dat_t *src, i3c_dat_entry_t *dst)
{
    if (!src || !dst) {
        return;
    }

    dst->device_type = (src->dat.device != 0u) ? I3C_TARGET_TYPE_I2C : I3C_TARGET_TYPE_I3C;
    dst->static_address = src->dat.static_address;
    dst->dynamic_address = src->dat.dev_dynamic_addr & I3C_STATIC_ADDR_7_BIT_MASK;
    dst->nack_retry_count = src->dat.dev_nack_retry_cnt;
    dst->accept_ibi = (src->dat.sir_reject == 0u);
    dst->ibi_has_payload = (src->dat.ibi_with_data != 0u);
    dst->enable_ibi_pec = (src->dat.ibi_pec_en != 0u);
}

/**
 * \brief   Validates and resolves a controller transfer descriptor.
 *
 * \param   id         I3C instance ID.
 * \param   xfer       Transfer descriptor.
 * \param   direction  Expected transfer direction for the API.
 * \param   send_stop  Output flag derived from transfer descriptor flags.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static i3c_status_en i3c_controller_prepare_transfer(i3c_instance_en id,
                                                     const i3c_transfer_t *xfer,
                                                     i3c_transfer_dir_en direction,
                                                     bool *send_stop)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    uint32_t supported_flags = I3C_XFER_FLAG_STOP |
                               I3C_XFER_FLAG_RESTART |
                               I3C_XFER_FLAG_HDR |
                               I3C_XFER_FLAG_CCC;

    if (!ctx || !xfer || !send_stop || !xfer->buf ||
        (ctx->mode != I3C_MODE_CONTROLLER) ||
        (xfer->size == 0u) ||
        (xfer->size > I3C_MAX_TRANSFER_SIZE_BYTES) ||
        (xfer->direction != direction) ||
        ((xfer->flags & ~supported_flags) != 0u) ||
        ((xfer->flags & I3C_XFER_FLAG_CCC) != 0u)) {
        return I3C_ERROR_PARAMETER;
    }

    switch (xfer->addr_mode) {
    case I3C_ADDR_MODE_STATIC:
        if (i3c_controller_set_target_device_by_addr(id, xfer->address, xfer->speed) != I3C_OK) {
            return I3C_ERROR_PARAMETER;
        }
        break;
    case I3C_ADDR_MODE_DYNAMIC:
        if (i3c_controller_set_target_device_by_dynamic_addr(id,
                                                             xfer->address,
                                                             xfer->speed) != I3C_OK) {
            return I3C_ERROR_PARAMETER;
        }
        break;
    case I3C_ADDR_MODE_DAT:
        if (xfer->dat_index >= ctx->device_count) {
            I3C_ASSERT(xfer->dat_index < ctx->device_count);
            return I3C_ERROR_PARAMETER;
        }
        ctx->current_xfer.dat_index = xfer->dat_index;
        ctx->current_xfer.xfer_speed = xfer->speed;
        break;
    case I3C_ADDR_MODE_BROADCAST:
    default:
        return I3C_ERROR_PARAMETER;
    }

    *send_stop = ((xfer->flags & I3C_XFER_FLAG_STOP) != 0u);

    return I3C_OK;
}

static uint64_t i3c_build_pid_from_dct(const i3c_dct_t *dct)
{
    if (!dct) {
        return 0u;
    }

    return ((uint64_t)dct->dct.msb_provisional_id << I3C_PID_DCT_MSB_SHIFT) |
           (uint64_t)(dct->dct.lsb_provisional_id & I3C_PID_LSB_MASK);
}

/**
 * \brief   Populate an API-facing device descriptor from cached DAT/DCT state.
 *
 * \param   ctx           I3C context.
 * \param   device_index  Internal device list index.
 * \param   device        Output descriptor.
 */
static void i3c_fill_device_descriptor(const i3c_ctx_t *ctx,
                                       uint8_t device_index,
                                       i3c_device_t *device)
{
    const i3c_dat_entry_t *dat;
    const i3c_dct_t *dct;

    if (!ctx || !device || (device_index >= ctx->device_count)) {
        return;
    }

    dat = &ctx->device_addr_table[device_index];
    dct = &ctx->device_char_table[device_index];

    device->device_type = dat->device_type;
    device->target_id.pid = i3c_build_pid_from_dct(dct);
    device->target_id.bcr = dct->dct.bcr;
    device->target_id.dcr = dct->dct.dcr;
    device->static_address = dat->static_address;
    device->dynamic_address = dat->dynamic_address;
    device->dat_index = device_index;
    device->accept_ibi = dat->accept_ibi;
    device->ibi_has_payload = dat->ibi_has_payload;
    device->enable_ibi_pec = dat->enable_ibi_pec;
}

/**
 * \brief   Classifies response handling path for current transfer context.
 *
 * \param   ctx  I3C context.
 *
 * \return  Response handling path.
 */
static i3c_resp_path_en i3c_get_resp_path(const i3c_ctx_t *ctx)
{
    if (!ctx || !ctx->xfer_active) {
        return I3C_RESP_PATH_NONE;
    }

    if (ctx->mode == I3C_MODE_CONTROLLER) {
        if (ctx->dir == I3C_TRANSFER_WRITE) {
            return I3C_RESP_PATH_CTRL_WR;
        }
        if (ctx->dir == I3C_TRANSFER_READ) {
            return I3C_RESP_PATH_CTRL_RD;
        }
        return I3C_RESP_PATH_NONE;
    }

    if (ctx->mode == I3C_MODE_TARGET) {
        if (ctx->dir == I3C_TRANSFER_READ) {
            return I3C_RESP_PATH_TGT_RD;
        }
        if (ctx->dir == I3C_TRANSFER_WRITE) {
            return I3C_RESP_PATH_TGT_WR;
        }
    }

    return I3C_RESP_PATH_NONE;
}

/**
 * \brief   Convert a timeout unit value into guarded poll-loop iterations.
 *
 * \param   timeout  Timeout value in driver timeout units.
 *
 * \return  Poll-loop iteration budget.
 */
static inline uint64_t i3c_get_timeout_loops(uint32_t timeout)
{
    return (uint64_t)timeout * (uint64_t)I3C_LOOP_GUARD_MAX_COUNT;
}

/* Read the current CM transfer state. */
static inline uint32_t i3c_get_transfer_state(I3C_REG_Type *base)
{
    return (I3C_PRESENT_STATE(base) & PRESENT_STATE__CM_TFR_ST_STS_MASK) >>
           PRESENT_STATE__CM_TFR_ST_STS_POS;
}

/* Check whether transfer state matches a halted value. */
static inline bool i3c_is_transfer_halted(I3C_REG_Type *base, uint32_t halted_state)
{
    return (i3c_get_transfer_state(base) == halted_state);
}

/* Wait until transfer state changes away from a specific value. */
static bool i3c_wait_transfer_state_exit(I3C_REG_Type *base, uint32_t state,
                                         uint64_t timeout_loops)
{
    while (timeout_loops-- > 0u) {
        if (i3c_get_transfer_state(base) != state) {
            return true;
        }
    }

    return false;
}

/* Resume the controller when transfer state is halted. */
static i3c_status_en i3c_resume_controller_if_halted(I3C_REG_Type *base, uint32_t timeout)
{
    if (!i3c_is_transfer_halted(base, I3C_CONTROLLER_TRANSFER_STATE_HALTED)) {
        return I3C_OK;
    }

    I3C_DEVICE_CTRL(base) |= DEVICE_CTRL__RESUME_MASK;
    if (!i3c_wait_transfer_state_exit(base, I3C_CONTROLLER_TRANSFER_STATE_HALTED,
                                      i3c_get_timeout_loops(timeout))) {
        return I3C_ERROR_BUSY;
    }

    return I3C_OK;
}

/* Read the response queue fill level. */
static inline uint32_t i3c_get_response_queue_level(I3C_REG_Type *base)
{
    return (I3C_QUEUE_STATUS_LEVEL(base) & QUEUE_STATUS_LEVEL__RESP_BUF_BLR_MASK) >>
           QUEUE_STATUS_LEVEL__RESP_BUF_BLR_POS;
}

/**
 * \brief   Waits until controller reports idle state.
 *
 * \param   base           I3C register base.
 * \param   timeout_loops  Maximum polling iterations.
 *
 * \return  true if controller became idle, false on timeout.
 */
static bool i3c_wait_controller_idle(I3C_REG_Type *base, uint64_t timeout_loops)
{
    while (timeout_loops-- > 0u) {
        if (I3C_PRESENT_STATE(base) & PRESENT_STATE__CONTROLLER_IDLE_MASK) {
            return true;
        }
    }

    return false;
}

/**
 * \brief   Returns transfer chunk length constrained by command-argument limit.
 *
 * \param   remaining  Remaining payload bytes.
 *
 * \return  Chunk length for next command.
 */
static inline uint32_t i3c_get_transfer_chunk_len(uint32_t remaining)
{
    return (remaining > I3C_TRANSFER_ARG_MAX_ALIGNED_DATA_LEN) ?
           I3C_TRANSFER_ARG_MAX_ALIGNED_DATA_LEN : remaining;
}

/**
 * \brief   Prepares interrupt-driven transfer path.
 *
 * \details Disables IRQ, clears pending IRQ/status, and resets selected
 *          queue/FIFO blocks before scheduling a new interrupt-driven transfer.
 *
 * \param   ctx         I3C context.
 * \param   reset_mask  RESET_CTRL bitmask to apply.
 */
static void i3c_prepare_irq_transfer(i3c_ctx_t *ctx, uint32_t reset_mask)
{
    I3C_REG_Type *base = ctx->base;

    irq_disable((unsigned int)ctx->irqn);
    irq_clear_pending((unsigned int)ctx->irqn);
    I3C_INTR_STATUS(base) = I3C_INTR_STATUS_ALL_MASK;
    I3C_RESET_CTRL(base) |= reset_mask;
    if ((reset_mask & RESET_CTRL__RESP_QUEUE_RST_MASK) != 0u) {
        i3c_reset_ccc_response_state(ctx);
    }
}

/**
 * \brief   Initializes I3C master timing parameters.
 *
 * \details This internal function programs all I3C and I2C timing-related
 *          registers for controller mode operation, including open-drain,
 *          push-pull, I2C Fast/Fast-Plus, extended low count, and bus free
 *          timing. Timing values are derived from nanosecond inputs and
 *          the controller core clock frequency.
 *
 * \param   id    I3C instance ID.
 * \param   cfg   Pointer to controller configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static i3c_status_en i3c_controller_timing_init(i3c_instance_en id,
                                                i3c_controller_config_t *cfg)
{
    i3c_ctx_t *   ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t      core_clk_hz;
    uint32_t      od_hcnt, od_lcnt, pp_hcnt, pp_lcnt, fmp_hcnt;
    uint32_t      ext_lcnt1, ext_lcnt2, ext_lcnt3, ext_lcnt4;
    uint32_t      fm_hcnt, fm_lcnt, fmp_lcnt;
    uint32_t      bus_free_cnt;
    uint32_t      bus_available_cnt;
    i3c_status_en rc;

    if (!ctx || !cfg) {
        return I3C_ERROR_PARAMETER;
    }

    base        = ctx->base;
    clk_get_rate(ctx->clk_id, &core_clk_hz);

    if (core_clk_hz == 0U) {
        return I3C_ERROR_PARAMETER;
    }

    const i3c_ns_cnt_req_t req[] = {
        {cfg->scl_timing.open_drain_timing.od_high_ns,
            SCL_I3C_OD_TIMING__I3C_OD_HCNT_WIDTH, &od_hcnt},
        {cfg->scl_timing.open_drain_timing.od_low_ns,
            SCL_I3C_OD_TIMING__I3C_OD_LCNT_WIDTH, &od_lcnt},
        {cfg->scl_timing.push_pull_timing.pp_high_ns,
            SCL_I3C_PP_TIMING__I3C_PP_HCNT_WIDTH, &pp_hcnt},
        {cfg->scl_timing.push_pull_timing.pp_low_ns,
            SCL_I3C_PP_TIMING__I3C_PP_LCNT_WIDTH, &pp_lcnt},
        {cfg->scl_timing.fast_mode_timing.fm_high_ns,
            SCL_I2C_FM_TIMING__I2C_FM_HCNT_WIDTH, &fm_hcnt},
        {cfg->scl_timing.fast_mode_timing.fm_low_ns,
            SCL_I2C_FM_TIMING__I2C_FM_LCNT_WIDTH, &fm_lcnt},
        {cfg->scl_timing.fast_mode_plus_timing.fmp_high_ns,
            SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_WIDTH, &fmp_hcnt},
        {cfg->scl_timing.fast_mode_plus_timing.fmp_low_ns,
            SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_WIDTH, &fmp_lcnt},
        {cfg->scl_timing.ext_low_count_timing.ext_low_ns_1,
            SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_WIDTH, &ext_lcnt1},
        {cfg->scl_timing.ext_low_count_timing.ext_low_ns_2,
            SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_WIDTH, &ext_lcnt2},
        {cfg->scl_timing.ext_low_count_timing.ext_low_ns_3,
            SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_WIDTH, &ext_lcnt3},
        {cfg->scl_timing.ext_low_count_timing.ext_low_ns_4,
            SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_WIDTH, &ext_lcnt4},
    };
    for (size_t idx = 0; idx < (sizeof(req) / sizeof(req[0])); idx++) {
        rc = i3c_ns_to_cnt_checked(req[idx].ns, core_clk_hz, req[idx].width, req[idx].out);
        if (rc != I3C_OK) {
            return rc;
        }
    }

    /* Program timing registers */
    I3C_SCL_I3C_OD_TIMING(base) =
        ((uint32_t)od_lcnt << SCL_I3C_OD_TIMING__I3C_OD_LCNT_POS) |
        ((uint32_t)od_hcnt << SCL_I3C_OD_TIMING__I3C_OD_HCNT_POS);

    I3C_SCL_I3C_PP_TIMING(base) =
        ((uint32_t)pp_lcnt << SCL_I3C_PP_TIMING__I3C_PP_LCNT_POS) |
        ((uint32_t)pp_hcnt << SCL_I3C_PP_TIMING__I3C_PP_HCNT_POS);

    I3C_SCL_I2C_FM_TIMING(base) =
        ((uint32_t)fm_lcnt << SCL_I2C_FM_TIMING__I2C_FM_LCNT_POS) |
        ((uint32_t)fm_hcnt << SCL_I2C_FM_TIMING__I2C_FM_HCNT_POS);

    I3C_SCL_I2C_FMP_TIMING(base) =
        ((uint32_t)fmp_lcnt << SCL_I2C_FMP_TIMING__I2C_FMP_LCNT_POS) |
        ((uint32_t)fmp_hcnt << SCL_I2C_FMP_TIMING__I2C_FMP_HCNT_POS);

    I3C_SCL_EXT_LCNT_TIMING(base) =
        ((uint32_t)ext_lcnt4 << SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_4_POS) |
        ((uint32_t)ext_lcnt3 << SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_3_POS) |
        ((uint32_t)ext_lcnt2 << SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_2_POS) |
        ((uint32_t)ext_lcnt1 << SCL_EXT_LCNT_TIMING__I3C_EXT_LCNT_1_POS);

    /* Program extended terminate and SDA hold/switch timing with reset-safe values. */
    I3C_SCL_EXT_TERMN_LCNT_TIMING(base) =
        ((uint32_t)SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_RESET
            << SCL_EXT_TERMN_LCNT_TIMING__STOP_HLD_CNT_POS) |
        ((uint32_t)SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_RESET
            << SCL_EXT_TERMN_LCNT_TIMING__I3C_EXT_TERMN_LCNT_POS);

    I3C_SDA_HOLD_SWITCH_DLY_TIMING(base) =
        ((uint32_t)SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_RESET
            << SDA_HOLD_SWITCH_DLY_TIMING__SDA_TX_HOLD_POS) |
        ((uint32_t)SDA_HOLD_SWITCH_DLY_TIMING__SDA_PP_OD_SWITCH_DLY_RESET
            << SDA_HOLD_SWITCH_DLY_TIMING__SDA_PP_OD_SWITCH_DLY_POS) |
        ((uint32_t)SDA_HOLD_SWITCH_DLY_TIMING__SDA_OD_PP_SWITCH_DLY_RESET
            << SDA_HOLD_SWITCH_DLY_TIMING__SDA_OD_PP_SWITCH_DLY_POS);

    /* Bus Free Timing */
    rc = i3c_ns_to_cnt_checked(cfg->i2c_target_present ?
                                   cfg->bus_avail_timing.bus_free_time_mixed_ns :
                                   cfg->bus_avail_timing.bus_free_time_pure_ns,
                               core_clk_hz, BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_WIDTH,
                               &bus_free_cnt);
    if (rc != I3C_OK) {
        return rc;
    }
    rc = i3c_ns_to_cnt_checked(cfg->slave_bus_available_time_ns, core_clk_hz,
                               BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_WIDTH,
                               &bus_available_cnt);
    if (rc != I3C_OK) {
        return rc;
    }

    SET_REG_FIELD(I3C_BUS_FREE_AVAIL_TIMING(base),
                  BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_POS,
                  BUS_FREE_AVAIL_TIMING__BUS_FREE_TIME_WIDTH,
                  bus_free_cnt);
    SET_REG_FIELD(I3C_BUS_FREE_AVAIL_TIMING(base),
                  BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_POS,
                  BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_WIDTH,
                  bus_available_cnt);

    return I3C_OK;
}

/**
 * \brief   Initializes I3C target timing parameters.
 *
 * \details Programs bus-available, bus-idle, and target-side device control
 *          timing-related fields for target mode operation.
 *
 * \param   id   I3C instance ID.
 * \param   cfg  Pointer to target configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static i3c_status_en i3c_target_timing_init(i3c_instance_en id,
                                             i3c_target_config_t *cfg)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t core_clk_hz;
    uint32_t bus_available_cnt;
    uint32_t bus_idle_cnt;
    i3c_status_en rc;

    if ((!ctx) || (!cfg)) {
        return I3C_ERROR_PARAMETER;
    }
    if (cfg->idle_cnt_multiplier > i3c_get_field_max(DEVICE_CTRL__IDLE_CNT_MULTPLIER_WIDTH)) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    clk_get_rate(ctx->clk_id, &core_clk_hz);

    const i3c_ns_cnt_req_t req[] = {
        {cfg->bus_available_time_ns, BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_WIDTH, &bus_available_cnt},
        {cfg->bus_idle_time_ns, BUS_IDLE_TIMING__BUS_IDLE_TIME_WIDTH, &bus_idle_cnt},
    };
    for (size_t idx = 0; idx < (sizeof(req) / sizeof(req[0])); idx++) {
        rc = i3c_ns_to_cnt_checked(req[idx].ns, core_clk_hz, req[idx].width, req[idx].out);
        if (rc != I3C_OK) {
            return rc;
        }
    }

    SET_REG_FIELD(I3C_BUS_FREE_AVAIL_TIMING(base),
                  BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_POS,
                  BUS_FREE_AVAIL_TIMING__BUS_AVAILABLE_TIME_WIDTH,
                  bus_available_cnt);
    SET_REG_FIELD(I3C_BUS_IDLE_TIMING(base),
                  BUS_IDLE_TIMING__BUS_IDLE_TIME_POS,
                  BUS_IDLE_TIMING__BUS_IDLE_TIME_WIDTH,
                  bus_idle_cnt);
    SET_REG_FIELD(I3C_DEVICE_CTRL(base),
                  DEVICE_CTRL__IDLE_CNT_MULTPLIER_POS,
                  DEVICE_CTRL__IDLE_CNT_MULTPLIER_WIDTH,
                  cfg->idle_cnt_multiplier);
    SET_REG_FIELD(I3C_DEVICE_CTRL(base),
                  DEVICE_CTRL__ADAPTIVE_I2C_I3C_POS,
                  DEVICE_CTRL__ADAPTIVE_I2C_I3C_WIDTH,
                  cfg->is_adaptive_i2c);

    return I3C_OK;
}

/**
 * \brief   Configures the I3C controller mode parameters.
 *
 * \details This API configures the I3C controller operating mode, queue
 *          thresholds, data buffer thresholds, timing parameters, device
 *          address table entries, interrupt configuration, and controller
 *          capabilities.
 *
 * \param   id    I3C instance ID.
 * \param   cfg   Pointer to controller configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_set_config(i3c_instance_en id, i3c_controller_config_t *cfg)
{
    i3c_ctx_t *   ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t      reg_val;
    uint8_t       dat_capacity;
    i3c_status_en rc;
    volatile uint32_t *dat_base;

    if (!ctx || !cfg || cfg->op_mode != I3C_MODE_CONTROLLER) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    dat_capacity = i3c_get_dat_capacity(ctx);
    I3C_ASSERT(dat_capacity > 0u);
    I3C_ASSERT(dat_capacity <= I3C_MAX_NUM_OF_DEVICES_SUPPORTED);
    if (cfg->num_of_devices > dat_capacity) {
        return I3C_ERROR_PARAMETER;
    }

    /* Device Operation Mode */
    SET_REG_FIELD(I3C_DEVICE_CTRL_EXTENDED(base),
                  DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_POS,
                  DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_WIDTH,
                  cfg->op_mode);
    ctx->mode = cfg->op_mode;

    /* Queue Threshold Control Register */
    reg_val =
        ((uint32_t)cfg->threshold_ctrl.queue_thld.ibi_status_thld
             << QUEUE_THLD_CTRL__IBI_STATUS_THLD_POS) |
        ((uint32_t)cfg->threshold_ctrl.queue_thld.ibi_data_thld
             << QUEUE_THLD_CTRL__IBI_DATA_THLD_POS) |
        ((uint32_t)cfg->threshold_ctrl.queue_thld.resp_buf_thld
             << QUEUE_THLD_CTRL__RESP_BUF_THLD_POS) |
        ((uint32_t)cfg->threshold_ctrl.queue_thld.cmd_empty_buf_thld
             << QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_POS);
    I3C_QUEUE_THLD_CTRL(base) = reg_val;

    /* Data Buffer Threshold Control Register */
    reg_val =
        (i3c_encode_buffer_threshold(
             cfg->threshold_ctrl.data_buffer_thld.rx_start_thld)
             << DATA_BUFFER_THLD_CTRL__RX_START_THLD_POS) |
        (i3c_encode_buffer_threshold(
             cfg->threshold_ctrl.data_buffer_thld.tx_start_thld)
             << DATA_BUFFER_THLD_CTRL__TX_START_THLD_POS) |
        (i3c_encode_buffer_threshold(
             cfg->threshold_ctrl.data_buffer_thld.rx_buf_thld)
             << DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_POS) |
        (i3c_encode_buffer_threshold(
             cfg->threshold_ctrl.data_buffer_thld.tx_empty_buf_thld)
             << DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_POS);
    I3C_DATA_BUFFER_THLD_CTRL(base) = reg_val;

    /* Clear all pending interrupts */
    I3C_INTR_STATUS(base) = I3C_INTR_STATUS_ALL_MASK;

    /* Enable interrupt status bits */
    I3C_INTR_STATUS_EN(base) =
        INTR_STATUS_EN__TRANSFER_ERR_STS_EN_MASK |
        INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_MASK |
        INTR_STATUS_EN__RESP_READY_STS_EN_MASK |
        INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_MASK;

    /* Enable interrupt signals */
    I3C_INTR_SIGNAL_EN(base) =
        INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_MASK |
        INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_MASK |
        INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_MASK |
        INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_MASK;

    /* Controller dynamic address */
    SET_REG_FIELD(I3C_DEVICE_ADDR(base),
                  DEVICE_ADDR__DYNAMIC_ADDR_POS,
                  DEVICE_ADDR__DYNAMIC_ADDR_WIDTH,
                  cfg->self_dynamic_addr);

    SET_REG_FIELD(I3C_DEVICE_ADDR(base),
                  DEVICE_ADDR__DYNAMIC_ADDR_VALID_POS,
                  DEVICE_ADDR__DYNAMIC_ADDR_VALID_WIDTH,
                  (cfg->self_dynamic_addr != 0));

    rc = i3c_apply_sdr_timing_preset(cfg);
    if (rc != I3C_OK) {
        return rc;
    }

    /* Timing configuration */
    rc = i3c_controller_timing_init(id, cfg);
    if (rc != I3C_OK) {
        return rc;
    }

    /* Clear Device Address Table entries */
    dat_base = (volatile uint32_t *)&I3C_DEV_ADDR_TABLE1_LOC1(base);
    for (uint32_t i = 0; i < cfg->num_of_devices; i++) {

        reg_val = dat_base[i];

        reg_val &= ~(DEV_ADDR_TABLE1_LOC1__DEVICE_MASK |
                     DEV_ADDR_TABLE1_LOC1__DEV_NACK_RETRY_CNT_MASK |
                     DEV_ADDR_TABLE1_LOC1__DEV_DYNAMIC_ADDR_MASK |
                     DEV_ADDR_TABLE1_LOC1__MR_REJECT_MASK |
                     DEV_ADDR_TABLE1_LOC1__SIR_REJECT_MASK |
                     DEV_ADDR_TABLE1_LOC1__IBI_WITH_DATA_MASK |
                     DEV_ADDR_TABLE1_LOC1__IBI_PEC_EN_MASK |
                     DEV_ADDR_TABLE1_LOC1__STATIC_ADDRESS_MASK);

        dat_base[i] = reg_val;
        memset(&ctx->device_addr_table[i], 0, sizeof(ctx->device_addr_table[i]));
    }
    ctx->device_count = 0u;

    /* Device control flags */
    SET_REG_FIELD(I3C_DEVICE_CTRL(base),
                  DEVICE_CTRL__I2C_SLAVE_PRESENT_POS,
                  DEVICE_CTRL__I2C_SLAVE_PRESENT_WIDTH,
                  cfg->i2c_target_present);

    return I3C_OK;
}

/**
 * \brief   Configures controller runtime policy separate from timing setup.
 *
 * \param   id   I3C instance identifier.
 * \param   cfg  Pointer to controller policy configuration.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_set_policy_config(i3c_instance_en id,
                                               const i3c_controller_policy_config_t *cfg)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;

    if (!ctx || !cfg || (ctx->mode != I3C_MODE_CONTROLLER)) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;

    if (cfg->enable_hot_join &&
        (((I3C_HW_CAPABILITY(base) & HW_CAPABILITY__SLV_HJ_CAP_MASK) >>
          HW_CAPABILITY__SLV_HJ_CAP_POS) == 0u)) {
        return I3C_ERROR_HW_INCAPABLE;
    }

    SET_REG_FIELD(I3C_DEVICE_CTRL(base),
                  DEVICE_CTRL__HOT_JOIN_CTRL_POS,
                  DEVICE_CTRL__HOT_JOIN_CTRL_WIDTH,
                  cfg->enable_hot_join ? 0u : 1u);
    SET_REG_FIELD(I3C_DEVICE_CTRL(base),
                  DEVICE_CTRL__IBA_INCLUDE_POS,
                  DEVICE_CTRL__IBA_INCLUDE_WIDTH,
                  cfg->iba_include ? 1u : 0u);

    return I3C_OK;
}

/**
 * \brief   Configures controller callback filtering and IBI notification policy.
 *
 * \param   id   I3C instance identifier.
 * \param   cfg  Pointer to interrupt configuration.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_set_interrupt_config(i3c_instance_en id,
                                                  const i3c_interrupt_config_t *cfg)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;

    if (!ctx || !cfg || (ctx->mode != I3C_MODE_CONTROLLER) ||
        ((cfg->event_mask & ~I3C_EVENT_MASK_ALL) != 0u)) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;

    if ((cfg->notify_hj_rejected ||
         ((cfg->event_mask & I3C_EVENT_MASK_IBI_HJ_REQ_RECEIVED) != 0u)) &&
        (((I3C_HW_CAPABILITY(base) & HW_CAPABILITY__SLV_HJ_CAP_MASK) >>
          HW_CAPABILITY__SLV_HJ_CAP_POS) == 0u)) {
        return I3C_ERROR_HW_INCAPABLE;
    }

    if ((cfg->notify_sir_rejected ||
         ((cfg->event_mask & I3C_EVENT_MASK_IBI_SIR_RECEIVED) != 0u)) &&
        (((I3C_HW_CAPABILITY(base) & HW_CAPABILITY__SLV_IBI_CAP_MASK) >>
          HW_CAPABILITY__SLV_IBI_CAP_POS) == 0u)) {
        return I3C_ERROR_HW_INCAPABLE;
    }

    ctx->controller_event_mask = cfg->event_mask;
    i3c_controller_apply_interrupt_config(ctx, cfg);

    return I3C_OK;
}

/**
 * \brief   Validates requested HDR mode against controller capabilities.
 *
 * \param   id   I3C instance identifier.
 * \param   cfg  Pointer to HDR configuration.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_config_hdr_mode(i3c_instance_en id,
                                             const i3c_hdr_config_t *cfg)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;

    if (!ctx || !cfg || (ctx->mode != I3C_MODE_CONTROLLER)) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;

    switch (cfg->mode) {
    case I3C_HDR_MODE_DISABLED:
        return I3C_OK;

    case I3C_HDR_MODE_TS:
        if ((I3C_HW_CAPABILITY(base) & HW_CAPABILITY__HDR_TS_EN_MASK) == 0u) {
            return I3C_ERROR_HW_INCAPABLE;
        }
        break;

    case I3C_HDR_MODE_DDR:
        if ((I3C_HW_CAPABILITY(base) & HW_CAPABILITY__HDR_DDR_EN_MASK) == 0u) {
            return I3C_ERROR_HW_INCAPABLE;
        }
        break;

    default:
        return I3C_ERROR_PARAMETER;
    }

    /* Current transfer flow derives HDR command/data phases from the
     * requested transfer speed. Keep that behavior and use this API as the
     * explicit capability/configuration validation hook exposed by the header.
     */
    (void)cfg->enable_cmd;
    (void)cfg->enable_data;

    return I3C_OK;
}

/**
 * \brief   Configures the I3C target mode parameters.
 *
 * \details This API configures the I3C peripheral to operate in target mode.
 *          It programs queue thresholds, data buffer thresholds, interrupt
 *          enables, timing parameters, target identification information,
 *          and static address configuration.
 *
 * \param   id    I3C instance ID.
 * \param   cfg   Pointer to target configuration structure.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_target_set_config(i3c_instance_en id, i3c_target_config_t *cfg)
{
    i3c_ctx_t *   ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t      reg_val;
    i3c_status_en rc;

    if (!ctx || !cfg || cfg->op_mode != I3C_MODE_TARGET) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;

    /* Device Operation Mode */
    SET_REG_FIELD(I3C_DEVICE_CTRL_EXTENDED(base),
                  DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_POS,
                  DEVICE_CTRL_EXTENDED__DEV_OPERATION_MODE_WIDTH,
                  cfg->op_mode);
    ctx->mode = cfg->op_mode;

    /* Queue Threshold Control Register */
    reg_val =
        ((uint32_t)cfg->threshold_ctrl.queue_thld.ibi_status_thld
             << QUEUE_THLD_CTRL__IBI_STATUS_THLD_POS) |
        ((uint32_t)cfg->threshold_ctrl.queue_thld.ibi_data_thld
             << QUEUE_THLD_CTRL__IBI_DATA_THLD_POS) |
        ((uint32_t)cfg->threshold_ctrl.queue_thld.resp_buf_thld
             << QUEUE_THLD_CTRL__RESP_BUF_THLD_POS) |
        ((uint32_t)cfg->threshold_ctrl.queue_thld.cmd_empty_buf_thld
             << QUEUE_THLD_CTRL__CMD_EMPTY_BUF_THLD_POS);
    I3C_QUEUE_THLD_CTRL(base) = reg_val;

    /* Data Buffer Threshold Control Register */
    reg_val =
        (i3c_encode_buffer_threshold(
             cfg->threshold_ctrl.data_buffer_thld.rx_start_thld)
             << DATA_BUFFER_THLD_CTRL__RX_START_THLD_POS) |
        (i3c_encode_buffer_threshold(
             cfg->threshold_ctrl.data_buffer_thld.tx_start_thld)
             << DATA_BUFFER_THLD_CTRL__TX_START_THLD_POS) |
        (i3c_encode_buffer_threshold(
             cfg->threshold_ctrl.data_buffer_thld.rx_buf_thld)
             << DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_POS) |
        (i3c_encode_buffer_threshold(
             cfg->threshold_ctrl.data_buffer_thld.tx_empty_buf_thld)
             << DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_POS);
    I3C_DATA_BUFFER_THLD_CTRL(base) = reg_val;

    /* Clear all pending interrupts */
    I3C_INTR_STATUS(base) = I3C_INTR_STATUS_ALL_MASK;

    /* Enable interrupt status bits */
    I3C_INTR_STATUS_EN(base) =
        INTR_STATUS_EN__BUSOWNER_UPDATED_STS_EN_MASK |
        INTR_STATUS_EN__IBI_UPDATED_STS_EN_MASK |
        INTR_STATUS_EN__READ_REQ_RECV_STS_EN_MASK |
        INTR_STATUS_EN__DEFSLV_STS_EN_MASK |
        INTR_STATUS_EN__TRANSFER_ERR_STS_EN_MASK |
        INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_MASK |
        INTR_STATUS_EN__DYN_ADDR_ASSGN_STS_EN_MASK |
        INTR_STATUS_EN__CCC_UPDATED_STS_EN_MASK |
        INTR_STATUS_EN__RESP_READY_STS_EN_MASK;

    /* Enable interrupt signals */
    I3C_INTR_SIGNAL_EN(base) =
        INTR_SIGNAL_EN__BUSOWNER_UPDATED_SIGNAL_EN_MASK |
        INTR_SIGNAL_EN__IBI_UPDATED_SIGNAL_EN_MASK |
        INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_MASK |
        INTR_SIGNAL_EN__DEFSLV_SIGNAL_EN_MASK |
        INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_MASK |
        INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_MASK |
        INTR_SIGNAL_EN__DYN_ADDR_ASSGN_SIGNAL_EN_MASK |
        INTR_SIGNAL_EN__CCC_UPDATED_SIGNAL_EN_MASK |
        INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_MASK;

    rc = i3c_target_timing_init(id, cfg);
    if (rc != I3C_OK) {
        return rc;
    }

    /* Static address */
    SET_REG_FIELD(I3C_DEVICE_ADDR(base),
                  DEVICE_ADDR__STATIC_ADDR_POS,
                  DEVICE_ADDR__STATIC_ADDR_WIDTH,
                  cfg->self_static_addr);

    SET_REG_FIELD(I3C_DEVICE_ADDR(base),
                  DEVICE_ADDR__STATIC_ADDR_VALID_POS,
                  DEVICE_ADDR__STATIC_ADDR_VALID_WIDTH,
                  (cfg->self_static_addr != 0));

    SET_REG_FIELD(I3C_DEVICE_ADDR(base),
                  DEVICE_ADDR__DYNAMIC_ADDR_VALID_POS,
                  DEVICE_ADDR__DYNAMIC_ADDR_VALID_WIDTH,
                  0);

    /* Max data speed */
    I3C_MAX_DATA_SPEED(base) =
        ((uint32_t)cfg->clk_data_turn
             << MAX_DATA_SPEED__MXDS_CLK_DATA_TURN_POS) |
        ((uint32_t)cfg->max_read_speed
             << MAX_DATA_SPEED__MXDS_MAX_RD_SPEED_POS)  |
        ((uint32_t)cfg->max_write_speed
             << MAX_DATA_SPEED__MXDS_MAX_WR_SPEED_POS);

    /* Allow large controller read/write payload lengths for target mode. */
    SET_REG_FIELD(I3C_SLV_MAX_LEN(base),
                  SLV_MAX_LEN__MRL_POS,
                  SLV_MAX_LEN__MRL_WIDTH,
                  I3C_TARGET_MAX_RW_LENGTH);
    SET_REG_FIELD(I3C_SLV_MAX_LEN(base),
                  SLV_MAX_LEN__MWL_POS,
                  SLV_MAX_LEN__MWL_WIDTH,
                  I3C_TARGET_MAX_RW_LENGTH);

    if (cfg->self_device.device_type == I3C_TARGET_TYPE_I3C)
    {
        I3C_PROGRAM_TARGET_ID_REGS(base, cfg->self_device.target_id);
    }

    /* Disable Hot-Join by default */
    I3C_SLV_EVENT_STATUS(base) &= ~SLV_EVENT_STATUS__HJ_EN_MASK;

    return I3C_OK;
}

/**
 * \brief   Copy one FIFO word into a byte buffer using bus byte order.
 *
 * \param   dst         Destination byte buffer.
 * \param   word        Source FIFO word.
 * \param   byte_count  Number of bytes to copy.
 */
static inline void i3c_copy_word_to_bytes(uint8_t *dst, uint32_t word, uint32_t byte_count)
{
    uint32_t idx;

    if (!dst) {
        return;
    }

    for (idx = 0u; idx < byte_count; idx++) {
        dst[idx] = (uint8_t)(word >> (idx * I3C_BITS_PER_BYTE));
    }
}

/**
 * \brief   Pack bytes into one FIFO word using bus byte order.
 *
 * \param   src         Source byte buffer.
 * \param   byte_count  Number of bytes to pack.
 *
 * \return  Packed FIFO word.
 */
static inline uint32_t i3c_copy_bytes_to_word(const uint8_t *src, uint32_t byte_count)
{
    uint32_t word = 0u;
    uint32_t idx;

    if (!src) {
        return 0u;
    }

    for (idx = 0u; idx < byte_count; idx++) {
        word |= ((uint32_t)src[idx]) << (idx * I3C_BITS_PER_BYTE);
    }

    return word;
}

/**
 * \brief   Reads received data from the I3C RX FIFO.
 *
 * \details This internal helper function reads available RX FIFO entries
 *          from the XFER_DATA_PORT register and copies the received bytes
 *          into the user-provided buffer until the requested length is met
 *          or the FIFO becomes empty.
 *
 * \param   id   I3C instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static i3c_status_en i3c_read_data_from_fifo(i3c_instance_en id)
{
    i3c_ctx_t    *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t      rx_filled;
    uint32_t      remaining;
    uint32_t      bytes_to_read;
    uint32_t      rx_data;
    uint8_t      *rx_byte_ptr;

    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    rx_byte_ptr = (uint8_t *)ctx->rx_buf;

    rx_filled = (I3C_DATA_BUFFER_STATUS_LEVEL(base) &
                 DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_MASK) >>
                DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_POS;

    while (rx_filled > 0u && ctx->rx_idx < ctx->rx_len) {
        rx_data = I3C_XFER_DATA_PORT(base);

        remaining = ctx->rx_len - ctx->rx_idx;
        bytes_to_read = (remaining >= I3C_BYTES_PER_FIFO_ENTRY) ?
                        I3C_BYTES_PER_FIFO_ENTRY : remaining;

        i3c_copy_word_to_bytes(&rx_byte_ptr[ctx->rx_idx], rx_data, bytes_to_read);

        ctx->rx_idx += bytes_to_read;
        rx_filled--;
    }

    return I3C_OK;
}

/**
 * \brief   Writes transmit data into the I3C TX FIFO.
 *
 * \details This internal helper function packs up to one FIFO word of
 *          transmit data and writes it to the XFER_DATA_PORT register.
 *          The function continues until either the FIFO is full or all
 *          data bytes are written.
 *
 * \param   id   I3C instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static i3c_status_en write_data_to_fifo(i3c_instance_en id)
{
    i3c_ctx_t    *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t      remaining;
    uint32_t      bytes_to_write;
    uint32_t      tx_data;
    uint8_t      *tx_byte_ptr;

    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    tx_byte_ptr = (uint8_t *)ctx->tx_buf;

    uint32_t tx_empty = (I3C_DATA_BUFFER_STATUS_LEVEL(base) &
                         DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_MASK) >>
                         DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_POS;

    while ((ctx->tx_idx < ctx->tx_len) && (tx_empty > 0u)) {
        remaining = ctx->tx_len - ctx->tx_idx;
        bytes_to_write = (remaining >= I3C_BYTES_PER_FIFO_ENTRY) ?
                         I3C_BYTES_PER_FIFO_ENTRY : remaining;

        tx_data = i3c_copy_bytes_to_word(&tx_byte_ptr[ctx->tx_idx], bytes_to_write);

        I3C_XFER_DATA_PORT(base) = tx_data;
        ctx->tx_idx += bytes_to_write;
        tx_empty--;
    }

    return I3C_OK;
}

/**
 * \brief   Clear stored CCC metadata for a transaction ID.
 *
 * \param   ctx I3C runtime context.
 * \param   tid Transaction identifier.
 */
static void i3c_clear_ccc_response_meta(i3c_ctx_t *ctx, uint8_t tid)
{
    if (ctx && (tid < I3C_RESP_MAX_TID)) {
        ctx->ccc_resp_meta[tid].valid = false;
    }
}

/**
 * \brief   Queues a controller private-transfer argument/command pair.
 *
 * \param   base       I3C register base.
 * \param   ctx        I3C runtime context.
 * \param   tid        Transaction identifier.
 * \param   data_len   Transfer length in bytes.
 * \param   direction  Transfer direction.
 * \param   send_stop  true to terminate with STOP, false to RESTART.
 */
static void i3c_queue_controller_transfer(I3C_REG_Type *base,
                                          const i3c_ctx_t *ctx,
                                          uint8_t tid,
                                          uint32_t data_len,
                                          i3c_transfer_dir_en direction,
                                          bool send_stop)
{
    i3c_cmd_t           cmd;
    i3c_dat_t           dat;
    volatile uint32_t  *dat_base;

    cmd.raw = 0;
    cmd.transfer_arg.cmd_attr = I3C_CMD_QUEUE_ATTR_TRANSFER_ARGUMENT;
    cmd.transfer_arg.data_len = (uint16_t)data_len;
    I3C_COMMAND_QUEUE_PORT(base) = cmd.raw;

    cmd.raw = 0;
    cmd.transfer_cmd.cmd_attr = I3C_CMD_QUEUE_ATTR_TRANSFER_COMMAND;
    cmd.transfer_cmd.tid      = tid;
    cmd.transfer_cmd.cp       = I3C_CMD_QUEUE_CP_INVALID;
    cmd.transfer_cmd.dev_indx = ctx->current_xfer.dat_index;
    cmd.transfer_cmd.speed    = ctx->current_xfer.xfer_speed;
    cmd.transfer_cmd.roc      = I3C_CMD_QUEUE_ROC_REQUIRED;
    cmd.transfer_cmd.rnw      = (direction == I3C_TRANSFER_READ) ?
                                I3C_CMD_QUEUE_RNW_READ :
                                I3C_CMD_QUEUE_RNW_WRITE;
    cmd.transfer_cmd.toc      = send_stop ? I3C_CMD_QUEUE_TOC_STOP :
                                            I3C_CMD_QUEUE_TOC_RESTART;

    if ((ctx->current_xfer.xfer_speed >= I3C_SPEED_HDR_DDR) &&
        (ctx->current_xfer.dat_index < ctx->device_count)) {
        dat_base = (volatile uint32_t *)&I3C_DEV_ADDR_TABLE1_LOC1(base);
        dat.raw = dat_base[ctx->current_xfer.dat_index];

        if (!dat.dat.device) {
            cmd.transfer_cmd.cp = I3C_CMD_QUEUE_CP_VALID;
            cmd.transfer_cmd.cmd = (direction == I3C_TRANSFER_READ) ?
                                   I3C_HDR_DDR_READ_CMD :
                                   I3C_CCC_ENTHDR0;
        }
    }

    I3C_COMMAND_QUEUE_PORT(base) = cmd.raw;
}

/**
 * \brief   Queues one controller-write chunk for non-blocking flow.
 *
 * \param   id  I3C instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static i3c_status_en i3c_controller_queue_write_chunk(i3c_instance_en id)
{
    i3c_ctx_t    *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint8_t       tid;
    uint32_t      chunk_len;
    bool          chunk_send_stop;
    i3c_status_en rc;

    if (!ctx || (ctx->mode != I3C_MODE_CONTROLLER) || (ctx->tx_chain_remaining == 0u) ||
        (ctx->current_xfer.dat_index >= ctx->device_count)) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    tid  = get_i3c_tid(ctx);
    i3c_clear_ccc_response_meta(ctx, tid);
    ctx->active_tid = tid;

    chunk_len = i3c_get_transfer_chunk_len(ctx->tx_chain_remaining);
    chunk_send_stop = (ctx->tx_chain_remaining == chunk_len) ? ctx->send_stop : true;

    ctx->tx_buf = (uint32_t *)ctx->tx_chain_ptr;
    ctx->tx_len = chunk_len;
    ctx->tx_idx = 0u;
    ctx->tx_chain_ptr += chunk_len;
    ctx->tx_chain_remaining -= chunk_len;

    i3c_queue_controller_transfer(base, ctx, tid, chunk_len,
                                  I3C_TRANSFER_WRITE, chunk_send_stop);

    /* Feed TX FIFO after command is queued. */
    rc = write_data_to_fifo(id);
    if (rc != I3C_OK) {
        return rc;
    }

    return I3C_OK;
}

/**
 * \brief   Queues one controller-read chunk for non-blocking flow.
 *
 * \param   id  I3C instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static i3c_status_en i3c_controller_queue_read_chunk(i3c_instance_en id)
{
    i3c_ctx_t    *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint8_t       tid;
    uint32_t      chunk_len;
    bool          chunk_send_stop;

    if (!ctx || (ctx->mode != I3C_MODE_CONTROLLER) || (ctx->dir != I3C_TRANSFER_READ) ||
        (ctx->rx_chain_remaining == 0u) ||
        (ctx->current_xfer.dat_index >= ctx->device_count)) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    tid  = get_i3c_tid(ctx);
    i3c_clear_ccc_response_meta(ctx, tid);
    ctx->active_tid = tid;

    chunk_len = i3c_get_transfer_chunk_len(ctx->rx_chain_remaining);
    chunk_send_stop = (ctx->rx_chain_remaining == chunk_len) ? ctx->send_stop : true;

    if (i3c_resume_controller_if_halted(base, I3C_TIMEOUT) != I3C_OK) {
        return I3C_ERROR_BUSY;
    }

    ctx->rx_buf = (uint32_t *)ctx->rx_chain_ptr;
    ctx->rx_len = chunk_len;
    ctx->rx_idx = 0u;
    ctx->rx_chain_ptr += chunk_len;
    ctx->rx_chain_remaining -= chunk_len;
    ctx->current_xfer.transfer_status = I3C_TRANSFER_STATUS_READ_PENDING;
    i3c_queue_controller_transfer(base, ctx, tid, chunk_len,
                                  I3C_TRANSFER_READ, chunk_send_stop);

    return I3C_OK;
}

/**
 * \brief   Queues a target transfer command entry.
 *
 * \param   base      I3C register base.
 * \param   tid       Transaction ID.
 * \param   data_len  Transfer length in bytes.
 */
static void i3c_queue_target_transfer_cmd(I3C_REG_Type *base, uint8_t tid, uint32_t data_len)
{
    i3c_cmd_t cmd;

    cmd.raw = 0;
    cmd.slv_transfer_cmd.cmd_attr = I3C_CMD_QUEUE_ATTR_TRANSFER_COMMAND;
    cmd.slv_transfer_cmd.tid = tid;
    cmd.slv_transfer_cmd.dl  = (uint16_t)data_len;
    I3C_COMMAND_QUEUE_PORT(base) = cmd.raw;
}

/**
 * \brief   Queues one target-write chunk for controller-read flow.
 *
 * \param   id  I3C instance ID.
 *
 * \return  Status code indicating success or the reason for failure.
 */
static i3c_status_en i3c_target_queue_write_chunk(i3c_instance_en id)
{
    i3c_ctx_t    *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t      chunk_len;
    i3c_status_en rc;
    uint8_t      *next_chain_ptr;
    uint32_t      next_chain_remaining;

    if (!ctx || (ctx->mode != I3C_MODE_TARGET) || (ctx->dir != I3C_TRANSFER_WRITE) ||
        (ctx->tx_chain_remaining == 0u)) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    chunk_len = i3c_get_transfer_chunk_len(ctx->tx_chain_remaining);
    ctx->tx_buf = (uint32_t *)ctx->tx_chain_ptr;
    ctx->tx_len = chunk_len;
    ctx->tx_idx = 0u;
    next_chain_ptr = ctx->tx_chain_ptr + chunk_len;
    next_chain_remaining = ctx->tx_chain_remaining - chunk_len;
    ctx->current_xfer.transfer_status = I3C_TRANSFER_STATUS_WRITE_PENDING;

    i3c_queue_target_transfer_cmd(base, I3C_RESP_TARGET_RX_TID, chunk_len);

    /* Preload current chunk into TX FIFO. */
    rc = write_data_to_fifo(id);
    if (rc != I3C_OK) {
        return rc;
    }
    if (ctx->tx_idx >= ctx->tx_len) {
        ctx->tx_buf = NULL;
    }

    /* Commit chain progress only after command queue + preload succeeds. */
    ctx->tx_chain_ptr = next_chain_ptr;
    ctx->tx_chain_remaining = next_chain_remaining;

    return I3C_OK;
}

/**
 * \brief   Store CCC metadata for a transaction ID.
 *
 * \param   ctx       I3C runtime context.
 * \param   tid       Transaction identifier.
 * \param   ccc_id    CCC opcode.
 * \param   dat_index DAT index, or UINT8_MAX for broadcast.
 */
static void i3c_store_ccc_response_meta(i3c_ctx_t *ctx, uint8_t tid,
                                        uint8_t ccc_id, uint8_t dat_index)
{
    if (ctx && (tid < I3C_RESP_MAX_TID)) {
        ctx->ccc_resp_meta[tid].ccc_id = ccc_id;
        ctx->ccc_resp_meta[tid].dat_index = dat_index;
        ctx->ccc_resp_meta[tid].valid = true;
    }
}

/**
 * \brief Lookup CCC command information
 *
 * \param ccc_id CCC command code
 * \param cmd_entry Pointer to store command info
 *
 * \return  Status code indicating success or the reason for failure.
 */
static i3c_status_en i3c_lookup_ccc_command(uint8_t ccc_id, i3c_ccc_info_t *cmd_entry)
{
    const uint32_t table_size = sizeof(ccc_lookup_table) / sizeof(ccc_lookup_table[0]);

    for (uint32_t i = 0; i < table_size; i++) {
        if (ccc_lookup_table[i].ccc_id == ccc_id) {
            *cmd_entry = ccc_lookup_table[i];
            return I3C_OK;
        }
    }

    return I3C_ERROR_INVALID_CCC;
}

/**
 * \brief Determine whether a CCC opcode is direct-addressed.
 *
 * \param ccc_id CCC opcode.
 *
 * \return true when the opcode is a direct CCC, false otherwise.
 */
static inline bool i3c_ccc_is_direct(uint8_t ccc_id)
{
    return (ccc_id >= I3C_CCC_ENEC_D);
}

/**
 * \brief Determine whether a CCC returns payload data from a target.
 *
 * \param ccc_id CCC opcode.
 *
 * \return true when the CCC expects a response payload, false otherwise.
 */
static inline bool i3c_ccc_is_read(uint8_t ccc_id)
{
    switch (ccc_id) {
        case I3C_CCC_GETMWL_D:
        case I3C_CCC_GETMRL_D:
        case I3C_CCC_GETPID_D:
        case I3C_CCC_GETBCR_D:
        case I3C_CCC_GETDCR_D:
        case I3C_CCC_GETSTATUS_D:
        case I3C_CCC_GETACCCR_D:
        case I3C_CCC_GETMXDS_D:
        case I3C_CCC_GETCAPS_D:
        case I3C_CCC_GETXTIME_D:
            return true;
        default:
            return false;
    }
}

/**
 * \brief Send Common Command Code (CCC) to I3C bus
 *
 * \param id I3C controller instance
 * \param ccc_id CCC command code
 * \param ccc_type Broadcast or direct CCC routing type
 * \param dat_index Device Address Table index for direct CCCs
 * \param req_buffer Data buffer for CCC request payload (NULL if no data)
 * \param req_length Request payload length in bytes
 * \param resp_buffer Destination buffer for CCC response payload
 * \param resp_max_length Capacity of response payload buffer
 * \param resp_length Optional pointer to store actual response payload length
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_send_ccc(i3c_instance_en id, uint8_t ccc_id,
                                      i3c_ccc_type_en ccc_type,
                                      int8_t dat_index,
                                      uint8_t *req_buffer,
                                      uint16_t req_length,
                                      uint8_t *resp_buffer,
                                      uint16_t resp_max_length,
                                      uint16_t *resp_length)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    i3c_cmd_t cmd;
    i3c_cmd_response_t resp;
    i3c_ccc_info_t ccc_info;
    uint8_t tid;
    uint32_t i, leftover, bytes_remaining, tx_data;
    uint32_t intr_status, resp_count;
    uint32_t done_intr_mask;
    uint64_t timeout = i3c_get_timeout_loops(I3C_TIMEOUT);
    uint8_t setnewda_arg0 = 0u;
    uint16_t expected_length;
    uint16_t payload_length;
    uint16_t actual_resp_length = 0u;
    bool is_direct;
    bool is_read;
    bool is_variable_length;
    bool use_short_data = false;
    bool setnewda_arg0_valid = false;
    bool matching_resp_found = false;
    i3c_status_en rc = I3C_ERROR_RESP_TIMEOUT;
    I3C_REG_Type *base;
    volatile uint32_t *dat_base;
    uint32_t dat_raw = 0u;

    if (!ctx || ctx->mode != I3C_MODE_CONTROLLER) {
        return I3C_ERROR_PARAMETER;
    }
    if (i3c_lookup_ccc_command(ccc_id, &ccc_info) != I3C_OK) {
        return I3C_ERROR_INVALID_CCC;
    }
    if (ctx->xfer_active) {
        return I3C_ERROR_BUSY;
    }

    is_direct = i3c_ccc_is_direct(ccc_id);
    is_read = i3c_ccc_is_read(ccc_id);
    expected_length = ccc_info.arg_size;
    is_variable_length = (!is_read && (ccc_info.arg_size == UINT8_MAX));
    payload_length = is_variable_length ? req_length : expected_length;

    if (((ccc_type == I3C_CCC_DIRECT) && !is_direct) ||
        ((ccc_type == I3C_CCC_BROADCAST) && is_direct)) {
        return I3C_ERROR_CCC_ROUTE;
    }

    if (ccc_type == I3C_CCC_DIRECT) {
        if ((dat_index < 0) || ((uint8_t)dat_index >= i3c_get_dat_capacity(ctx))) {
            return I3C_ERROR_CCC_TARGET;
        }

        dat_base = (volatile uint32_t *)&I3C_DEV_ADDR_TABLE1_LOC1(ctx->base);
        dat_raw = dat_base[(uint8_t)dat_index];
        if (dat_raw == 0u) {
            return I3C_ERROR_CCC_TARGET;
        }
    } else {
        dat_index = -1;
    }

    if (resp_length) {
        *resp_length = 0u;
    }

    if (is_read) {
        if (req_buffer || (req_length != 0u)) {
            return I3C_ERROR_PARAMETER;
        }
        if ((expected_length > 0u) && !resp_buffer) {
            return I3C_ERROR_PARAMETER;
        }
        if ((expected_length > resp_max_length) && resp_buffer) {
            return I3C_ERROR_BUFFER_TOO_SMALL;
        }
    } else {
        if (resp_buffer || (resp_max_length != 0u)) {
            return I3C_ERROR_PARAMETER;
        }
        if ((expected_length == 0u) && (req_buffer || (req_length != 0u))) {
            return I3C_ERROR_PARAMETER;
        }
        if (!is_variable_length && (expected_length != req_length)) {
            return I3C_ERROR_PARAMETER;
        }
        if ((payload_length > 0u) && !req_buffer) {
            return I3C_ERROR_PARAMETER;
        }
    }

    done_intr_mask = INTR_STATUS__RESP_READY_STS_MASK | INTR_STATUS__CCC_UPDATED_STS_MASK |
                     INTR_STATUS__DYN_ADDR_ASSGN_STS_MASK;

    base = ctx->base;
    if (i3c_resume_controller_if_halted(base, I3C_TIMEOUT) != I3C_OK) {
        return I3C_ERROR_BUSY;
    }

    I3C_RESET_CTRL(base) |= RESET_CTRL__CMD_QUEUE_RST_MASK | RESET_CTRL__RESP_QUEUE_RST_MASK;
    i3c_reset_ccc_response_state(ctx);
    I3C_INTR_STATUS(base) = I3C_INTR_STATUS_ALL_MASK;
    ctx->xfer_active = true;
    tid = get_i3c_tid(ctx);
    i3c_clear_ccc_response_meta(ctx, tid);
    i3c_store_ccc_response_meta(ctx, tid, ccc_id,
                                (ccc_type == I3C_CCC_DIRECT) ? (uint8_t)dat_index : UINT8_MAX);

    if (!is_read && (payload_length > 0u)) {
        if (payload_length <= I3C_MAX_SHORT_DATA_ARG_SIZE) {
            cmd.raw = 0;
            cmd.short_data_arg.cmd_attr = I3C_CMD_QUEUE_ATTR_SHORT_DATA_ARGUMENT;
            cmd.short_data_arg.byte_strb = (1u << payload_length) - 1u;
            if (ccc_id == I3C_CCC_SETNEWDA) {
                uint8_t new_dynamic_addr = (uint8_t)((req_buffer[0] >> 1u) &
                                            I3C_STATIC_ADDR_7_BIT_MASK);
                uint8_t parity = i3c_get_odd_parity_bit(new_dynamic_addr);
                setnewda_arg0 = (uint8_t)((new_dynamic_addr << 1u) | parity);
                cmd.short_data_arg.data_byte_0 = setnewda_arg0;
                setnewda_arg0_valid = true;
            } else {
                cmd.short_data_arg.data_byte_0 = req_buffer[0];
            }
            if (payload_length >= I3C_TWO_BYTE_ARG_SIZE) {
                cmd.short_data_arg.data_byte_1 = req_buffer[1];
            }
            if (payload_length >= I3C_MAX_SHORT_DATA_ARG_SIZE) {
                cmd.short_data_arg.data_byte_2 = req_buffer[2];
            }

            I3C_COMMAND_QUEUE_PORT(base) = cmd.raw;
            use_short_data = true;
        } else {
            I3C_RESET_CTRL(base) |= RESET_CTRL__TX_FIFO_RST_MASK;
            for (i = 0; i < payload_length; i += I3C_BYTES_PER_FIFO_ENTRY) {
                bytes_remaining = payload_length - i;
                tx_data = i3c_copy_bytes_to_word(&req_buffer[i],
                             (bytes_remaining >= I3C_BYTES_PER_FIFO_ENTRY) ?
                             I3C_BYTES_PER_FIFO_ENTRY : bytes_remaining);
                I3C_XFER_DATA_PORT(base) = tx_data;
            }
            cmd.raw = 0;
            cmd.transfer_arg.cmd_attr = I3C_CMD_QUEUE_ATTR_TRANSFER_ARGUMENT;
            cmd.transfer_arg.data_len = payload_length;
            I3C_COMMAND_QUEUE_PORT(base) = cmd.raw;
        }
    } else if (is_read && (expected_length > 0u)) {
        I3C_RESET_CTRL(base) |= RESET_CTRL__RX_FIFO_RST_MASK;
        ctx->rx_buf = (uint32_t *)resp_buffer;
        ctx->rx_len = 0u;
        ctx->rx_idx = 0;
        cmd.raw = 0;
        cmd.transfer_arg.cmd_attr = I3C_CMD_QUEUE_ATTR_TRANSFER_ARGUMENT;
        cmd.transfer_arg.data_len = expected_length;
        I3C_COMMAND_QUEUE_PORT(base) = cmd.raw;
    }

    cmd.raw = 0;
    cmd.transfer_cmd.cmd_attr = I3C_CMD_QUEUE_ATTR_TRANSFER_COMMAND;
    cmd.transfer_cmd.tid = tid;
    cmd.transfer_cmd.cp = I3C_CMD_QUEUE_CP_VALID;
    cmd.transfer_cmd.cmd = ccc_id;
    cmd.transfer_cmd.dev_indx = (ccc_type == I3C_CCC_DIRECT) ? (uint8_t)dat_index : 0u;
    cmd.transfer_cmd.speed = I3C_SPEED_SDR0_FM;
    cmd.transfer_cmd.roc = I3C_CMD_QUEUE_ROC_REQUIRED;
    cmd.transfer_cmd.sdap = use_short_data ? 1 : 0;
    cmd.transfer_cmd.rnw = is_read ? I3C_CMD_QUEUE_RNW_READ : I3C_CMD_QUEUE_RNW_WRITE;
    cmd.transfer_cmd.toc = I3C_CMD_QUEUE_TOC_STOP;
    I3C_COMMAND_QUEUE_PORT(base) = cmd.raw;

    while (timeout-- > 0u) {
        intr_status = I3C_INTR_STATUS(base);
        resp_count = i3c_get_response_queue_level(base);
        if (intr_status & (INTR_STATUS__TRANSFER_ERR_STS_MASK |
                          INTR_STATUS__TRANSFER_ABORT_STS_MASK)) {
            rc = I3C_ERROR_TRANSFER;
            while (resp_count--) {
                resp.raw = I3C_RESPONSE_QUEUE_PORT(base);
                if ((resp.response.tid == tid) && resp.response.err_sts) {
                    rc = i3c_map_hw_error_to_status(resp.response.err_sts);
                    break;
                }
            }
            if (rc == I3C_ERROR_TRANSFER) {
                I3C_INTR_STATUS(base) = INTR_STATUS__TRANSFER_ERR_STS_MASK |
                                       INTR_STATUS__TRANSFER_ABORT_STS_MASK;
            }
            break;
        }

        if ((intr_status & done_intr_mask) || (resp_count > 0)) {
            I3C_INTR_STATUS(base) = done_intr_mask;
            rc = I3C_OK;
            while (resp_count--) {
                resp.raw = I3C_RESPONSE_QUEUE_PORT(base);
                if (resp.response.tid != tid) {
                    continue;
                }

                matching_resp_found = true;
                actual_resp_length = resp.response.dl;
                if (resp.response.err_sts) {
                    rc = i3c_map_hw_error_to_status(resp.response.err_sts);
                }
                break;
            }

            if (!matching_resp_found) {
                rc = I3C_ERROR_RESPONSE;
            } else if ((rc == I3C_OK) && is_read && (actual_resp_length > resp_max_length)) {
                rc = I3C_ERROR_BUFFER_TOO_SMALL;
            } else if ((rc == I3C_OK) && is_read && (actual_resp_length > 0u)) {
                ctx->rx_buf = (uint32_t *)resp_buffer;
                ctx->rx_len = actual_resp_length;
                ctx->rx_idx = 0u;
                (void)i3c_read_data_from_fifo(id);
            }
            break;
        }
    }

    if (rc == I3C_ERROR_RESP_TIMEOUT) {
        leftover = (I3C_QUEUE_STATUS_LEVEL(base) &
                    QUEUE_STATUS_LEVEL__RESP_BUF_BLR_MASK) >>
                   QUEUE_STATUS_LEVEL__RESP_BUF_BLR_POS;
        while (leftover--) {
            resp.raw = I3C_RESPONSE_QUEUE_PORT(base);
        }
    } else if ((rc == I3C_OK) && (ccc_id == I3C_CCC_SETNEWDA) &&
               !is_read && (dat_index >= 0) && req_buffer) {
        i3c_dat_t dat_raw_entry;
        uint8_t new_dynamic_addr, parity;

        /* SETNEWDA payload uses bits[7:1] for 7-bit dynamic address. */
        new_dynamic_addr = (uint8_t)((((uint32_t)(setnewda_arg0_valid ? setnewda_arg0 :
                                   req_buffer[0])) >> 1u) & I3C_STATIC_ADDR_7_BIT_MASK);

        dat_base = (volatile uint32_t *)&I3C_DEV_ADDR_TABLE1_LOC1(base);
        dat_raw_entry.raw = dat_base[(uint8_t)dat_index];

        /* Keep software DAT cache aligned with hardware post-SETNEWDA state. */
        if ((dat_raw_entry.dat.dev_dynamic_addr & I3C_STATIC_ADDR_7_BIT_MASK) ==
            new_dynamic_addr) {
            i3c_fill_dat_entry(&dat_raw_entry, &ctx->device_addr_table[(uint8_t)dat_index]);
        } else {
            /* Fallback if hardware DAT did not reflect the new address yet. */
            ctx->device_addr_table[(uint8_t)dat_index].dynamic_address = new_dynamic_addr;
            i3c_pack_dat_entry(&ctx->device_addr_table[(uint8_t)dat_index], &dat_raw_entry);
            parity = i3c_get_odd_parity_bit(new_dynamic_addr);
            dat_raw_entry.dat.dev_dynamic_addr =
                (new_dynamic_addr & I3C_STATIC_ADDR_7_BIT_MASK) |
                ((uint8_t)parity << I3C_DYNAMIC_ADDR_PARITY_BIT_POS);
            dat_base[(uint8_t)dat_index] = dat_raw_entry.raw;
        }
    }

    if ((rc == I3C_OK) && resp_length) {
        *resp_length = actual_resp_length;
    }
    i3c_clear_ccc_response_meta(ctx, tid);
    ctx->rx_buf = NULL;
    ctx->rx_len = 0u;
    ctx->rx_idx = 0u;
    ctx->xfer_active = false;
    return rc;
}

/**
 * \brief Read controller queue and FIFO occupancy levels.
 *
 * \param id                I3C controller instance.
 * \param cmd_queue_level   Optional command queue occupancy output.
 * \param resp_queue_level  Optional response queue occupancy output.
 * \param tx_fifo_level     Optional TX FIFO occupancy output.
 * \param rx_fifo_level     Optional RX FIFO occupancy output.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_get_queue_status(i3c_instance_en id,
                                              uint8_t *cmd_queue_level,
                                              uint8_t *resp_queue_level,
                                              uint8_t *tx_fifo_level,
                                              uint8_t *rx_fifo_level)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    uint32_t queue_status;
    uint32_t data_status;
    uint32_t cmd_empty_loc;
    uint32_t resp_count;
    uint32_t tx_empty_loc;
    uint32_t rx_count;

    if (!ctx || (ctx->mode != I3C_MODE_CONTROLLER) ||
        (!cmd_queue_level && !resp_queue_level &&
         !tx_fifo_level && !rx_fifo_level)) {
        return I3C_ERROR_PARAMETER;
    }

    queue_status = I3C_QUEUE_STATUS_LEVEL(ctx->base);
    data_status = I3C_DATA_BUFFER_STATUS_LEVEL(ctx->base);

    cmd_empty_loc = (queue_status & QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_MASK) >>
                    QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_POS;
    if (cmd_empty_loc > QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_RESET) {
        cmd_empty_loc = QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_RESET;
    }

    resp_count = (queue_status & QUEUE_STATUS_LEVEL__RESP_BUF_BLR_MASK) >>
                 QUEUE_STATUS_LEVEL__RESP_BUF_BLR_POS;
    if (ctx->ccc_resp_peek_valid) {
        resp_count++;
    }
    if (resp_count > UINT8_MAX) {
        resp_count = UINT8_MAX;
    }

    tx_empty_loc = (data_status & DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_MASK) >>
                   DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_POS;
    if (tx_empty_loc > ctx->tx_fifo_depth) {
        tx_empty_loc = ctx->tx_fifo_depth;
    }

    rx_count = (data_status & DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_MASK) >>
               DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_POS;
    if (rx_count > UINT8_MAX) {
        rx_count = UINT8_MAX;
    }

    if (cmd_queue_level) {
        *cmd_queue_level =
            (uint8_t)(QUEUE_STATUS_LEVEL__CMD_QUEUE_EMPTY_LOC_RESET - cmd_empty_loc);
    }
    if (resp_queue_level) {
        *resp_queue_level = (uint8_t)resp_count;
    }
    if (tx_fifo_level) {
        *tx_fifo_level = (uint8_t)(ctx->tx_fifo_depth - tx_empty_loc);
    }
    if (rx_fifo_level) {
        *rx_fifo_level = (uint8_t)rx_count;
    }

    return I3C_OK;
}

/**
 * \brief Read the current number of queued CCC response entries.
 *
 * \param id     I3C controller instance.
 * \param count  Output response entry count.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_ccc_response_get_count(i3c_instance_en id,
                                                    uint8_t *count)
{
    if (!count) {
        return I3C_ERROR_PARAMETER;
    }
    return i3c_controller_get_queue_status(id, NULL, count, NULL, NULL);
}

/**
 * \brief   Drain CCC payload bytes from RX FIFO and optionally copy them out.
 *
 * \param   base              I3C register base.
 * \param   payload_buffer    Optional destination buffer.
 * \param   payload_capacity  Destination capacity in bytes.
 * \param   payload_length    Total payload bytes to drain.
 *
 * \return  Status code indicating success or buffer-too-small.
 */
static i3c_status_en i3c_read_ccc_response_payload(I3C_REG_Type *base,
                                                   uint8_t *payload_buffer,
                                                   uint16_t payload_capacity,
                                                   uint16_t payload_length)
{
    uint16_t remaining = payload_length;
    uint16_t copied = 0u;

    while (remaining > 0u) {
        uint32_t word = I3C_XFER_DATA_PORT(base);
        uint16_t chunk = (remaining > I3C_BYTES_PER_FIFO_ENTRY) ?
                         I3C_BYTES_PER_FIFO_ENTRY : remaining;

        if (payload_buffer && (copied < payload_capacity)) {
            uint16_t to_copy = ((payload_capacity - copied) < chunk) ?
                               (payload_capacity - copied) : chunk;
            i3c_copy_word_to_bytes(&payload_buffer[copied], word, to_copy);
            copied = (uint16_t)(copied + to_copy);
        }

        remaining = (uint16_t)(remaining - chunk);
    }

    if (payload_buffer && (payload_capacity < payload_length)) {
        return I3C_ERROR_BUFFER_TOO_SMALL;
    }

    return I3C_OK;
}

/**
 * \brief   Decode one raw response word into a structured CCC response entry.
 *
 * \param   ctx    I3C runtime context.
 * \param   resp   Raw response word.
 * \param   entry  Output structured entry.
 */
static void i3c_fill_ccc_response_entry(const i3c_ctx_t *ctx,
                                        i3c_cmd_response_t resp,
                                        i3c_ccc_response_entry_t *entry)
{
    uint8_t tid = (uint8_t)resp.response.tid;

    entry->status = (resp.response.err_sts == 0u) ?
                    I3C_OK : i3c_map_hw_error_to_status(resp.response.err_sts);
    entry->payload_length = (uint16_t)resp.response.dl;
    entry->ccc_id = (uint8_t)resp.response.ccct;
    entry->dat_index = UINT8_MAX;

    if (ctx && (tid < I3C_RESP_MAX_TID) && ctx->ccc_resp_meta[tid].valid) {
        entry->ccc_id = ctx->ccc_resp_meta[tid].ccc_id;
        entry->dat_index = ctx->ccc_resp_meta[tid].dat_index;
    }
}

/**
 * \brief Pop one CCC response queue entry and optionally drain its payload.
 *
 * \param id                I3C controller instance.
 * \param entry             Output response metadata.
 * \param payload_buffer    Optional payload destination.
 * \param payload_capacity  Capacity of payload buffer in bytes.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_ccc_response_read(i3c_instance_en id,
                                               i3c_ccc_response_entry_t *entry,
                                               uint8_t *payload_buffer,
                                               uint16_t payload_capacity)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    i3c_cmd_response_t resp;
    i3c_status_en rc = I3C_OK;
    uint8_t tid;

    if (!ctx || !entry || (ctx->mode != I3C_MODE_CONTROLLER)) {
        return I3C_ERROR_PARAMETER;
    }
    if (ctx->xfer_active) {
        return I3C_ERROR_BUSY;
    }

    if (ctx->ccc_resp_peek_valid) {
        resp = ctx->ccc_resp_peek;
        ctx->ccc_resp_peek_valid = false;
    } else {
        uint32_t resp_count = i3c_get_response_queue_level(ctx->base);
        if (resp_count == 0u) {
            return I3C_ERROR_NO_DATA;
        }
        resp.raw = I3C_RESPONSE_QUEUE_PORT(ctx->base);
    }

    i3c_fill_ccc_response_entry(ctx, resp, entry);

    if (entry->payload_length > 0u) {
        rc = i3c_read_ccc_response_payload(ctx->base, payload_buffer,
                                           payload_capacity, entry->payload_length);
    }

    tid = (uint8_t)resp.response.tid;
    i3c_clear_ccc_response_meta(ctx, tid);

    return rc;
}

/**
 * \brief Inspect the next CCC response queue entry without consuming it.
 *
 * \param id     I3C controller instance.
 * \param entry  Output response metadata.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_ccc_response_peek(i3c_instance_en id,
                                               i3c_ccc_response_entry_t *entry)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    uint32_t response_word;
    i3c_status_en rc;

    if (!ctx || !entry || (ctx->mode != I3C_MODE_CONTROLLER)) {
        return I3C_ERROR_PARAMETER;
    }
    rc = i3c_controller_peek_response_word(id, &response_word);
    if (rc != I3C_OK) {
        return rc;
    }

    i3c_fill_ccc_response_entry(ctx, (i3c_cmd_response_t){ .raw = response_word }, entry);
    return I3C_OK;
}

/**
 * \brief Peek the next raw response queue word without consuming it.
 *
 * \param id             I3C controller instance.
 * \param response_word  Output raw response word.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_peek_response_word(i3c_instance_en id, uint32_t *response_word)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    uint32_t resp_count;

    if (!ctx || !response_word || (ctx->mode != I3C_MODE_CONTROLLER)) {
        return I3C_ERROR_PARAMETER;
    }
    if (ctx->xfer_active) {
        return I3C_ERROR_BUSY;
    }

    if (!ctx->ccc_resp_peek_valid) {
        resp_count = i3c_get_response_queue_level(ctx->base);
        if (resp_count == 0u) {
            return I3C_ERROR_NO_DATA;
        }

        ctx->ccc_resp_peek.raw = I3C_RESPONSE_QUEUE_PORT(ctx->base);
        ctx->ccc_resp_peek_valid = true;
    }

    *response_word = ctx->ccc_resp_peek.raw;
    return I3C_OK;
}

/**
 * \brief Read cached DAT entry for a controller instance.
 *
 * \param id        I3C controller instance.
 * \param dat_index DAT index to query.
 * \param dat_entry Output DAT entry.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_get_dat_entry(i3c_instance_en id, uint8_t dat_index,
                                           i3c_dat_entry_t *dat_entry)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);

    if (!ctx || !dat_entry || (ctx->mode != I3C_MODE_CONTROLLER) ||
        (dat_index >= ctx->device_count)) {
        I3C_ASSERT(ctx);
        I3C_ASSERT(dat_entry);
        I3C_ASSERT(!ctx || (ctx->mode == I3C_MODE_CONTROLLER));
        I3C_ASSERT(!ctx || (dat_index < ctx->device_count));
        return I3C_ERROR_PARAMETER;
    }

    *dat_entry = ctx->device_addr_table[dat_index];
    return I3C_OK;
}

/**
 * \brief Send CCC address assignment command
 *
 * \param id I3C controller instance
 * \param ccc_id CCC command code for address assignment
 * \param dat_index Device Address Table index
 * \param device_count Number of devices to assign addresses
 * \param response_data Buffer to store response data (for ENTDAA)
 *
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en i3c_send_ccc_address_assignment(i3c_instance_en id, uint8_t ccc_id,
                                                      uint8_t dat_index, uint8_t device_count,
                                                      uint8_t *response_data)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    i3c_cmd_t cmd;
    i3c_cmd_response_t resp;
    uint8_t tid;
    uint64_t timeout;
    uint32_t intr, resp_count, cnt, leftover;
    uint32_t done_intr_mask;
    i3c_status_en rc = I3C_ERROR_TIMEOUT;

    if (!ctx || ctx->mode != I3C_MODE_CONTROLLER) {
        return I3C_ERROR_PARAMETER;
    }
    if (ctx->xfer_active) {
        return I3C_ERROR_BUSY;
    }
    if ((ccc_id >= I3C_CCC_ENEC_D) &&
        (dat_index >= i3c_get_dat_capacity(ctx))) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    if (i3c_resume_controller_if_halted(base, I3C_TIMEOUT) != I3C_OK) {
        return I3C_ERROR_BUSY;
    }

    I3C_RESET_CTRL(base) = RESET_CTRL__RX_FIFO_RST_MASK |
                           RESET_CTRL__RESP_QUEUE_RST_MASK |
                           RESET_CTRL__CMD_QUEUE_RST_MASK;
    i3c_reset_ccc_response_state(ctx);
    I3C_INTR_STATUS(base) = I3C_INTR_STATUS_ALL_MASK;
    ctx->xfer_active = true;
    done_intr_mask = INTR_STATUS__RESP_READY_STS_MASK |
                     INTR_STATUS__DYN_ADDR_ASSGN_STS_MASK;
    tid = get_i3c_tid(ctx);
    i3c_clear_ccc_response_meta(ctx, tid);
    if (ccc_id == I3C_CCC_ENTDAA && response_data) {
        ctx->rx_buf = (uint32_t *)response_data;
        ctx->rx_len = I3C_ENTDAA_RESPONSE_BUFFER_SIZE;
        ctx->rx_idx = 0;
        I3C_RESET_CTRL(base) |= RESET_CTRL__RX_FIFO_RST_MASK;
    }

    cmd.raw = 0;
    cmd.addr_assignment_cmd.cmd_attr = I3C_CMD_QUEUE_ATTR_ADDR_ASSIGN_COMMAND;
    cmd.addr_assignment_cmd.tid = tid;
    cmd.addr_assignment_cmd.cmd = ccc_id;
    cmd.addr_assignment_cmd.dev_indx = dat_index;
    cmd.addr_assignment_cmd.dev_count = device_count;
    cmd.addr_assignment_cmd.roc = I3C_CMD_QUEUE_ROC_REQUIRED;
    cmd.addr_assignment_cmd.toc = I3C_CMD_QUEUE_TOC_STOP;

    I3C_COMMAND_QUEUE_PORT(base) = cmd.raw;

    timeout = i3c_get_timeout_loops(I3C_TIMEOUT);
    while (timeout--) {
        intr = I3C_INTR_STATUS(base);
        resp_count = i3c_get_response_queue_level(base);
        if (intr & (INTR_STATUS__TRANSFER_ERR_STS_MASK |
                   INTR_STATUS__TRANSFER_ABORT_STS_MASK)) {
            rc = I3C_ERROR_TRANSFER;
            while (resp_count--) {
                resp.raw = I3C_RESPONSE_QUEUE_PORT(base);
                if ((resp.response.tid == tid) && resp.response.err_sts) {
                    rc = i3c_map_hw_error_to_status(resp.response.err_sts);
                    break;
                }
            }
            if (rc == I3C_ERROR_TRANSFER) {
                I3C_INTR_STATUS(base) = INTR_STATUS__TRANSFER_ERR_STS_MASK |
                                       INTR_STATUS__TRANSFER_ABORT_STS_MASK;
            }
            break;
        }

        if ((intr & done_intr_mask) || (resp_count > 0)) {
            I3C_INTR_STATUS(base) = done_intr_mask;
            cnt = i3c_get_response_queue_level(base);
            if (cnt == 0) {
                continue;
            }
            rc = I3C_OK;
            bool matched_tid = false;
            while (cnt--) {
                resp.raw = I3C_RESPONSE_QUEUE_PORT(base);
                if (resp.response.tid != tid) {
                    continue;
                }
                matched_tid = true;
                if (resp.response.err_sts) {
                    rc = i3c_map_hw_error_to_status(resp.response.err_sts);
                } else if (ccc_id == I3C_CCC_ENTDAA && response_data) {
                    (void)i3c_read_data_from_fifo(id);
                }
                break;
            }
            if (matched_tid) {
                break;
            }
        }
    }

    if (rc == I3C_ERROR_TIMEOUT) {
        leftover = i3c_get_response_queue_level(base);
        while (leftover--) {
            resp.raw = I3C_RESPONSE_QUEUE_PORT(base);
        }
    }

    i3c_clear_ccc_response_meta(ctx, tid);
    ctx->xfer_active = false;
    return rc;
}

/**
 * \brief Reset DAA state and issue broadcast RSTDAA.
 */
static i3c_status_en i3c_daa_reset_and_start(i3c_instance_en id,
                                             i3c_ctx_t *ctx,
                                             I3C_REG_Type *base)
{
    i3c_status_en rc;

    I3C_RESET_CTRL(base) |= RESET_CTRL__CMD_QUEUE_RST_MASK;

    rc = i3c_controller_send_ccc(id, I3C_CCC_RSTDAA, I3C_CCC_BROADCAST,
                                 -1, NULL, 0u, NULL, 0u, NULL);
    if (rc != I3C_OK) {
        return rc;
    }

    ctx->next_dynamic_addr = I3C_DYNAMIC_ADDRESS_RANGE_MIN;
    ctx->device_count = 0u;
    return I3C_OK;
}

/**
 * \brief Build a DAT entry and resolve static/dynamic address policy.
 *
 * \param allow_auto_dynamic  When true, assigns a dynamic address if one is not
 *                            provided in the device configuration.
 */
static i3c_status_en i3c_daa_build_entry(i3c_ctx_t *ctx,
                                         const i3c_device_config_t *cfg,
                                         bool allow_auto_dynamic,
                                         i3c_dat_entry_t *dat_entry,
                                         bool *use_setdasa,
                                         bool *auto_dynamic_addr)
{
    uint8_t static_addr;
    uint8_t dynamic_addr;

    if (!ctx || !cfg || !dat_entry || !use_setdasa || !auto_dynamic_addr) {
        return I3C_ERROR_PARAMETER;
    }

    *use_setdasa = false;
    *auto_dynamic_addr = false;

    memset(dat_entry, 0, sizeof(*dat_entry));
    dat_entry->device_type = cfg->device_type;
    dat_entry->nack_retry_count = cfg->nack_retry_count;
    dat_entry->accept_ibi = cfg->accept_ibi;
    dat_entry->ibi_has_payload = cfg->ibi_has_payload;
    dat_entry->enable_ibi_pec = cfg->enable_ibi_pec;

    if (cfg->device_type == I3C_TARGET_TYPE_I2C) {
        static_addr = cfg->static_address;
        if ((static_addr == 0u) || (static_addr > I3C_STATIC_ADDR_7_BIT_MASK)) {
            return I3C_ERROR_PARAMETER;
        }
        *use_setdasa = true;
        dat_entry->static_address = static_addr;
        dat_entry->dynamic_address = 0u;
        return I3C_OK;
    }

    static_addr = cfg->static_address;
    if (static_addr != 0u) {
        if (static_addr > I3C_STATIC_ADDR_7_BIT_MASK) {
            return I3C_ERROR_PARAMETER;
        }
        *use_setdasa = true;
    }

    if (cfg->dynamic_address != 0u) {
        dynamic_addr = cfg->dynamic_address;
    } else if (allow_auto_dynamic) {
        if (ctx->next_dynamic_addr > I3C_DYNAMIC_ADDRESS_RANGE_MAX) {
            return I3C_ERROR_PARAMETER;
        }
        dynamic_addr = ctx->next_dynamic_addr++;
        *auto_dynamic_addr = true;
    } else {
        dynamic_addr = 0u;
    }

    if (dynamic_addr != 0u) {
        if ((dynamic_addr < I3C_DYNAMIC_ADDRESS_RANGE_MIN) ||
            (dynamic_addr > I3C_DYNAMIC_ADDRESS_RANGE_MAX) ||
            (dynamic_addr == I3C_BROADCAST_ADDRESS) ||
            (dynamic_addr == I3C_STATIC_ADDR_7_BIT_MASK)) {
            if (*auto_dynamic_addr) {
                ctx->next_dynamic_addr--;
            }
            return I3C_ERROR_PARAMETER;
        }
    }

    dat_entry->static_address = static_addr;
    dat_entry->dynamic_address = dynamic_addr;
    return I3C_OK;
}

/**
 * \brief Program hardware DAT entry from abstracted config.
 */
static void i3c_daa_program_dat(I3C_REG_Type *base,
                                const i3c_dat_entry_t *dat_entry,
                                uint8_t dat_index)
{
    volatile uint32_t *dat_reg_ptr;
    i3c_dat_t dat_raw_entry;

    i3c_pack_dat_entry(dat_entry, &dat_raw_entry);
    dat_reg_ptr = (volatile uint32_t *)((uint8_t *)base +
                  DEV_ADDR_TABLE1_LOC1_OFFSET +
                  ((uint32_t)dat_index * I3C_REG_DEV_ADDR_TABLE_SIZE));
    *dat_reg_ptr = dat_raw_entry.raw;
}

/**
 * \brief Store PID bytes into the cached DCT entry.
 */
static void i3c_daa_store_identity(i3c_ctx_t *ctx, uint8_t dat_index,
                                   const uint8_t *buffer)
{
    uint64_t read_pid = 0u;

    for (uint8_t k = 0; k < I3C_PID_BYTE_COUNT; k++) {
        read_pid = (read_pid << I3C_BITS_PER_BYTE) | buffer[k];
    }

    ctx->device_char_table[dat_index].dct.msb_provisional_id =
        (uint32_t)(read_pid >> I3C_PID_DCT_MSB_SHIFT);
    ctx->device_char_table[dat_index].dct.lsb_provisional_id =
        (uint16_t)(read_pid & I3C_PID_LSB_MASK);
}

/**
 * \brief Read PID/BCR/DCR from target after DAA.
 */
static i3c_status_en i3c_daa_read_device_info(i3c_instance_en id,
                                              i3c_ctx_t *ctx,
                                              uint8_t dat_index,
                                              uint8_t *buffer)
{
    const uint8_t read_ccc[] = {
        I3C_CCC_GETPID_D,
        I3C_CCC_GETBCR_D,
        I3C_CCC_GETDCR_D,
    };
    i3c_status_en rc;

    memset(&ctx->device_char_table[dat_index], 0, sizeof(ctx->device_char_table[dat_index]));

    for (uint8_t j = 0; j < (uint8_t)(sizeof(read_ccc) / sizeof(read_ccc[0])); j++) {
        memset(buffer, 0, I3C_ENTDAA_RESPONSE_BUFFER_SIZE);
        rc = i3c_controller_send_ccc(id, read_ccc[j],
                                     I3C_CCC_DIRECT,
                                     dat_index,
                                     NULL, 0u,
                                     buffer, I3C_ENTDAA_RESPONSE_BUFFER_SIZE, NULL);
        if (rc != I3C_OK) {
            return rc;
        }
        if (j == 0u) {
            i3c_daa_store_identity(ctx, dat_index, buffer);
        } else if (j == 1u) {
            ctx->device_char_table[dat_index].dct.bcr = buffer[0];
        } else {
            ctx->device_char_table[dat_index].dct.dcr = buffer[0];
        }
    }

    return I3C_OK;
}

/**
 * \brief Issue SETDASA/ENTDAA and read device identity fields.
 */
static i3c_status_en i3c_daa_assign_and_read(i3c_instance_en id,
                                             i3c_ctx_t *ctx,
                                             uint8_t dat_index,
                                             bool use_setdasa,
                                             uint8_t *buffer)
{
    i3c_status_en rc;

    if (use_setdasa) {
        rc = i3c_send_ccc_address_assignment(id, I3C_CCC_SETDASA,
                                             dat_index, 1, NULL);
    } else {
        rc = i3c_send_ccc_address_assignment(id, I3C_CCC_ENTDAA,
                                             dat_index, 1, buffer);
    }
    if (rc != I3C_OK) {
        return rc;
    }

    return i3c_daa_read_device_info(id, ctx, dat_index, buffer);
}

/**
 * \brief Process one target during DAA.
 */
static i3c_status_en i3c_daa_process_device(i3c_instance_en id,
                                            i3c_ctx_t *ctx,
                                            I3C_REG_Type *base,
                                            const i3c_device_config_t *cfg,
                                            uint8_t dat_index,
                                            uint8_t *buffer)
{
    i3c_dat_entry_t dat_entry;
    bool use_setdasa = false;
    bool auto_dynamic_addr = false;
    i3c_status_en rc;

    rc = i3c_daa_build_entry(ctx, cfg, true, &dat_entry, &use_setdasa, &auto_dynamic_addr);
    if (rc != I3C_OK) {
        return rc;
    }

    i3c_daa_program_dat(base, &dat_entry, dat_index);

    if (cfg->device_type == I3C_TARGET_TYPE_I3C) {
        rc = i3c_daa_assign_and_read(id, ctx, dat_index, use_setdasa, buffer);
        if (rc != I3C_OK) {
            if (auto_dynamic_addr) {
                ctx->next_dynamic_addr--;
            }
            return rc;
        }
    }

    ctx->device_addr_table[dat_index] = dat_entry;
    ctx->device_count++;
    return I3C_OK;
}

/**
 * \brief Perform Dynamic Address Assignment for I3C and I2C devices
 *
 * For I3C devices: Dynamically assigns addresses using ENTDAA
 * For I2C devices: Assigns static addresses using SETDASA
 *
 * \param id I3C controller instance
 * \param device_configs Array of device configurations
 * \param device_count Number of devices to assign addresses
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_perform_daa(i3c_instance_en id,
                                         const i3c_device_config_t *device_configs,
                                         uint8_t device_count,
                                         i3c_device_t *discovered_devices,
                                         uint8_t *discovered_count)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    i3c_status_en rc;
    uint8_t dat_capacity;
    uint8_t buffer[I3C_ENTDAA_RESPONSE_BUFFER_SIZE];
    uint8_t i;
    uint8_t copy_count;

    if (!ctx || ctx->mode != I3C_MODE_CONTROLLER ||
        !device_configs || device_count == 0u ||
        (discovered_devices && !discovered_count)) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    dat_capacity = i3c_get_dat_capacity(ctx);

    rc = i3c_daa_reset_and_start(id, ctx, base);
    if (rc != I3C_OK) {
        return rc;
    }

    /* Process each device */
    for (i = 0; i < device_count; i++) {
        /* Check if device table is full */
        if (ctx->device_count >= dat_capacity) {
            return I3C_ERROR_PARAMETER;
        }

        rc = i3c_daa_process_device(id, ctx, base, &device_configs[i],
                                    ctx->device_count, buffer);
        if (rc != I3C_OK) {
            return rc;
        }
    }

    ctx->daa_performed = true;
    if (discovered_count) {
        if (!discovered_devices) {
            *discovered_count = ctx->device_count;
        } else {
            copy_count = (*discovered_count < ctx->device_count) ?
                         *discovered_count : ctx->device_count;
            for (i = 0u; i < copy_count; i++) {
                i3c_fill_device_descriptor(ctx, i, &discovered_devices[i]);
            }
            *discovered_count = copy_count;
        }
    }
    return I3C_OK;
}

/**
 * \brief   Returns the number of devices cached by the controller.
 *
 * \param   id            I3C instance identifier.
 * \param   device_count  Output pointer for cached device count.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_get_device_count(i3c_instance_en id, uint8_t *device_count)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);

    if (!ctx || !device_count || (ctx->mode != I3C_MODE_CONTROLLER)) {
        return I3C_ERROR_PARAMETER;
    }

    *device_count = ctx->device_count;

    return I3C_OK;
}

/**
 * \brief   Reads one device descriptor from the cached controller list.
 *
 * \param   id            I3C instance identifier.
 * \param   device_index  Cached device index.
 * \param   device        Output descriptor.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_get_device(i3c_instance_en id,
                                        uint8_t device_index,
                                        i3c_device_t *device)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);

    if (!ctx || !device || (ctx->mode != I3C_MODE_CONTROLLER) ||
        (device_index >= ctx->device_count)) {
        return I3C_ERROR_PARAMETER;
    }

    i3c_fill_device_descriptor(ctx, device_index, device);

    return I3C_OK;
}

/**
 * \brief   Finds a cached device descriptor by dynamic address.
 *
 * \param   id            I3C instance identifier.
 * \param   dynamic_addr  Dynamic address to search.
 * \param   device        Output descriptor.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_find_device_by_dynamic_addr(i3c_instance_en id,
                                                         uint8_t dynamic_addr,
                                                         i3c_device_t *device)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);

    if (!ctx || !device || (ctx->mode != I3C_MODE_CONTROLLER) ||
        (dynamic_addr < I3C_DYNAMIC_ADDRESS_RANGE_MIN) ||
        (dynamic_addr > I3C_DYNAMIC_ADDRESS_RANGE_MAX) ||
        (dynamic_addr == I3C_BROADCAST_ADDRESS) ||
        (dynamic_addr == I3C_STATIC_ADDR_7_BIT_MASK)) {
        return I3C_ERROR_PARAMETER;
    }

    for (uint8_t i = 0u; i < ctx->device_count; i++) {
        if (ctx->device_addr_table[i].dynamic_address == dynamic_addr) {
            i3c_fill_device_descriptor(ctx, i, device);
            return I3C_OK;
        }
    }

    return I3C_ERROR_NO_DATA;
}

/**
 * \brief   Finds a cached device descriptor by PID.
 *
 * \param   id      I3C instance identifier.
 * \param   pid     48-bit provisional ID value.
 * \param   device  Output descriptor.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_find_device_by_pid(i3c_instance_en id,
                                                uint64_t pid,
                                                i3c_device_t *device)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);

    if (!ctx || !device || (ctx->mode != I3C_MODE_CONTROLLER)) {
        return I3C_ERROR_PARAMETER;
    }

    for (uint8_t i = 0u; i < ctx->device_count; i++) {
        uint64_t cached_pid = i3c_build_pid_from_dct(&ctx->device_char_table[i]);

        if (cached_pid == pid) {
            i3c_fill_device_descriptor(ctx, i, device);
            return I3C_OK;
        }
    }

    return I3C_ERROR_NO_DATA;
}

/**
 * \brief Configure controller target entries without bus-side DAA CCC flow
 *
 * Programs controller DAT cache and hardware DAT entries based on supplied
 * device configurations. No broadcast/direct address-assignment CCC is issued.
 *
 * \param id I3C controller instance
 * \param device_configs Array of device configurations
 * \param device_count Number of devices to configure
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_config_targets(i3c_instance_en id,
                                            const i3c_device_config_t *device_configs,
                                            uint8_t device_count)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint8_t dat_capacity;
    uint8_t i;

    if (!ctx || (ctx->mode != I3C_MODE_CONTROLLER) || !device_configs || (device_count == 0u)) {
        return I3C_ERROR_PARAMETER;
    }
    if (ctx->xfer_active) {
        return I3C_ERROR_BUSY;
    }

    base = ctx->base;
    dat_capacity = i3c_get_dat_capacity(ctx);
    if (device_count > dat_capacity) {
        return I3C_ERROR_PARAMETER;
    }

    for (i = 0u; i < dat_capacity; i++) {
        volatile uint32_t *dat_reg_ptr = (volatile uint32_t *)((uint8_t *)base +
                                      DEV_ADDR_TABLE1_LOC1_OFFSET +
                                      ((uint32_t)i * I3C_REG_DEV_ADDR_TABLE_SIZE));
        *dat_reg_ptr = 0u;
        memset(&ctx->device_addr_table[i], 0, sizeof(ctx->device_addr_table[i]));
    }

    ctx->device_count = 0u;
    ctx->next_dynamic_addr = I3C_DYNAMIC_ADDRESS_RANGE_MIN;

    for (i = 0u; i < device_count; i++) {
        i3c_dat_entry_t dat_entry;
        bool use_setdasa = false;
        bool auto_dynamic_addr = false;
        i3c_status_en rc;

        rc = i3c_daa_build_entry(ctx, &device_configs[i], false,
                                 &dat_entry, &use_setdasa, &auto_dynamic_addr);
        if (rc != I3C_OK) {
            return rc;
        }
        (void)use_setdasa;
        (void)auto_dynamic_addr;

        i3c_daa_program_dat(base, &dat_entry, i);
        ctx->device_addr_table[i] = dat_entry;
        ctx->device_count++;

        if ((dat_entry.dynamic_address >= ctx->next_dynamic_addr) &&
            (dat_entry.dynamic_address < I3C_DYNAMIC_ADDRESS_RANGE_MAX) &&
            (dat_entry.dynamic_address != 0u)) {
            ctx->next_dynamic_addr = (uint8_t)(dat_entry.dynamic_address + 1u);
        }
    }

    ctx->daa_performed = false;
    return I3C_OK;
}

/**
 * \brief Select target device by static address for subsequent transfers
 *
 * \param id I3C controller instance
 * \param static_addr Static address of the target device
 * \param speed Transfer speed for subsequent operations
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_set_target_device_by_addr(i3c_instance_en id,
                                                       uint8_t static_addr,
                                                       i3c_xfer_speed_en speed)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);

    if (!ctx || ctx->mode != I3C_MODE_CONTROLLER) {
        return I3C_ERROR_PARAMETER;
    }

    for (uint8_t i = 0; i < ctx->device_count; i++) {
        if (static_addr == ctx->device_addr_table[i].static_address) {
            ctx->current_xfer.dat_index  = i;
            ctx->current_xfer.xfer_speed = speed;
            return I3C_OK;
        }
    }

    return I3C_ERROR_NO_DATA;
}

/**
 * \brief Select target device by dynamic address for subsequent transfers
 *
 * \param id I3C controller instance
 * \param dynamic_addr Dynamic address of the target device
 * \param speed Transfer speed for subsequent operations
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_set_target_device_by_dynamic_addr(i3c_instance_en id,
                                                               uint8_t dynamic_addr,
                                                               i3c_xfer_speed_en speed)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);

    if (!ctx || ctx->mode != I3C_MODE_CONTROLLER) {
        return I3C_ERROR_PARAMETER;
    }
    if ((dynamic_addr < I3C_DYNAMIC_ADDRESS_RANGE_MIN) ||
        (dynamic_addr > I3C_DYNAMIC_ADDRESS_RANGE_MAX) ||
        (dynamic_addr == I3C_BROADCAST_ADDRESS) ||
        (dynamic_addr == I3C_STATIC_ADDR_7_BIT_MASK)) {
        return I3C_ERROR_PARAMETER;
    }

    for (uint8_t i = 0; i < ctx->device_count; i++) {
        if (dynamic_addr == ctx->device_addr_table[i].dynamic_address) {
            ctx->current_xfer.dat_index  = i;
            ctx->current_xfer.xfer_speed = speed;
            return I3C_OK;
        }
    }

    return I3C_ERROR_NO_DATA;
}

/**
 * \brief Select target device by PID/BCR/DCR for subsequent transfers
 *
 * \param id I3C controller instance
 * \param device_id Device identifier containing PID, BCR, and DCR
 * \param speed Transfer speed for subsequent operations
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_set_target_device_by_id(i3c_instance_en id,
                                                     i3c_target_id_t device_id,
                                                     i3c_xfer_speed_en speed)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);

    if (!ctx || ctx->mode != I3C_MODE_CONTROLLER) {
        return I3C_ERROR_PARAMETER;
    }

    for (uint8_t i = 0; i < ctx->device_count; i++) {
        i3c_dct_t *i3c_dct = &ctx->device_char_table[i];
        uint64_t device_pid = i3c_build_pid_from_dct(i3c_dct);

        if ((device_id.pid == device_pid) &&
            (device_id.bcr == i3c_dct->dct.bcr) &&
            (device_id.dcr == i3c_dct->dct.dcr)) {
            ctx->current_xfer.dat_index  = i;
            ctx->current_xfer.xfer_speed = speed;
            return I3C_OK;
        }
    }

    return I3C_ERROR_NO_DATA;
}

/**
 * \brief Abort ongoing I3C transfer
 *
 * Issues an abort command to the I3C controller to terminate
 * the current transfer operation.
 *
 * \param id I3C controller instance
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_abort(i3c_instance_en id)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }
    if (ctx->mode != I3C_MODE_CONTROLLER) {
        return I3C_ERROR;
    }

    I3C_REG_Type *base = ctx->base;
    if (!(I3C_DEVICE_CTRL(base) & DEVICE_CTRL__ENABLE_MASK) ||
        (I3C_RESET_CTRL(base) & RESET_CTRL__SOFT_RST_MASK)) {
        return I3C_ERROR;
    }

    I3C_DEVICE_CTRL(base) |= DEVICE_CTRL__ABORT_MASK;

    return I3C_OK;
}

/**
 * \brief Get current transfer status
 *
 * Queries the I3C controller hardware to determine the current
 * state of ongoing or completed transfers.
 *
 * \param id I3C controller instance
 *
 * \return Transfer status code indicating current state.
 */
i3c_transfer_status_en i3c_controller_get_transfer_status(i3c_instance_en id)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    uint8_t resp_buf_level;
    if (!ctx || ctx->mode != I3C_MODE_CONTROLLER) {
        return I3C_TRANSFER_INVALID_ID;
    }

    I3C_REG_Type *base = ctx->base;
    uint32_t intr_status = I3C_INTR_STATUS(base);

    if (intr_status & INTR_STATUS__TRANSFER_ERR_STS_MASK) {
        return I3C_TRANSFER_STATUS_ERROR;
    }
    if (intr_status & INTR_STATUS__TRANSFER_ABORT_STS_MASK) {
        return I3C_TRANSFER_STATUS_ABORTED;
    }

    resp_buf_level = (uint8_t)i3c_get_response_queue_level(base);

    if (!ctx->xfer_active) {
        return (resp_buf_level > 0u) ? I3C_TRANSFER_RESPONSE_PENDING :
                                       I3C_TRANSFER_STATUS_IDLE;
    }

    if (ctx->dir == I3C_TRANSFER_READ) {
        uint8_t rx_buf_level = (I3C_DATA_BUFFER_STATUS_LEVEL(base) &
                                DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_MASK) >>
                               DATA_BUFFER_STATUS_LEVEL__RX_BUF_BLR_POS;

        if ((ctx->rx_idx < ctx->rx_len) || (rx_buf_level > 0u)) {
            return I3C_TRANSFER_STATUS_READ_PENDING;
        }
        return (resp_buf_level > 0u) ? I3C_TRANSFER_RESPONSE_READY :
                                       I3C_TRANSFER_RESPONSE_PENDING;
    }

    if (ctx->dir == I3C_TRANSFER_WRITE) {
        uint8_t tx_empty_loc = (I3C_DATA_BUFFER_STATUS_LEVEL(base) &
                                DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_MASK) >>
                               DATA_BUFFER_STATUS_LEVEL__TX_BUF_EMPTY_LOC_POS;

        if (ctx->tx_idx < ctx->tx_len || tx_empty_loc < ctx->tx_fifo_depth) {
            return I3C_TRANSFER_STATUS_WRITE_PENDING;
        }
        return (resp_buf_level > 0u) ? I3C_TRANSFER_RESPONSE_READY :
                                       I3C_TRANSFER_RESPONSE_PENDING;
    }

    return I3C_TRANSFER_STATUS_IN_PROGRESS;
}

/**
 * \brief Clear all pending interrupt status bits for the I3C instance.
 *
 * \param id I3C instance ID.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_clear_all_interrupts(i3c_instance_en id)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }

    I3C_INTR_STATUS(ctx->base) = I3C_INTR_STATUS_ALL_MASK;
    irq_clear_pending((unsigned int)ctx->irqn);

    return I3C_OK;
}

/**
 * \brief   Performs a blocking read transfer in controller mode.
 *
 * \details This API initiates an I3C read transfer and blocks until the
 *          transfer completes, an error occurs, or a timeout expires.
 *          RX FIFO and response queue are polled until all requested
 *          data is received.
 *
 * \param   id    I3C instance ID.
 * \param   xfer  Pointer to blocking transfer configuration.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_read_blocking(i3c_instance_en id, i3c_transfer_t *xfer)
{
    i3c_ctx_t           *ctx;
    I3C_REG_Type        *base;
    i3c_cmd_response_t   resp;
    uint8_t              tid;
    uint64_t             timeout;
    uint32_t             intr_status_en_prev, intr_signal_en_prev;
    uint32_t             remaining;
    uint8_t             *rx_ptr;
    bool                 send_stop;
    i3c_status_en        rc = I3C_OK;

    ctx = get_i3c_ctx(id);
    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }
    if (ctx->xfer_active) {
        return I3C_ERROR_BUSY;
    }
    rc = i3c_controller_prepare_transfer(id, xfer, I3C_TRANSFER_READ, &send_stop);
    if (rc != I3C_OK) {
        return rc;
    }

    base = ctx->base;

    timeout = i3c_get_timeout_loops(xfer->timeout);

    /* Disable all interrupts during blocking mode - polling owns completion. */
    intr_status_en_prev = I3C_INTR_STATUS_EN(base);
    intr_signal_en_prev = I3C_INTR_SIGNAL_EN(base);
    I3C_INTR_STATUS_EN(base) = 0u;
    I3C_INTR_SIGNAL_EN(base) = 0u;

    /* Reset queues & FIFOs for controller read path */
    I3C_RESET_CTRL(base) |= RESET_CTRL__RX_FIFO_RST_MASK |
                            RESET_CTRL__RESP_QUEUE_RST_MASK |
                            RESET_CTRL__CMD_QUEUE_RST_MASK;
    i3c_reset_ccc_response_state(ctx);
    I3C_INTR_STATUS(base) = I3C_INTR_STATUS_ALL_MASK;

    /* Setup context */
    ctx->dir         = I3C_TRANSFER_READ;
    ctx->xfer_active = true;
    ctx->send_stop   = send_stop;

    rx_ptr = (uint8_t *)xfer->buf;
    remaining = xfer->size;

    while ((rc == I3C_OK) && (remaining > 0u)) {
        uint32_t chunk_len = i3c_get_transfer_chunk_len(remaining);
        uint64_t loop_cnt = 0u;
        bool done = false;
        bool resp_received = false;
        bool chunk_send_stop = (remaining == chunk_len) ? send_stop : true;
        tid            = get_i3c_tid(ctx);
        i3c_clear_ccc_response_meta(ctx, tid);
        ctx->rx_buf    = (uint32_t *)rx_ptr;
        ctx->rx_len    = chunk_len;
        ctx->rx_idx    = 0;
        ctx->send_stop = chunk_send_stop;

        if (i3c_resume_controller_if_halted(base, I3C_TIMEOUT) != I3C_OK) {
            rc = I3C_ERROR_BUSY;
            break;
        }

        i3c_queue_controller_transfer(base, ctx, tid, chunk_len, I3C_TRANSFER_READ, ctx->send_stop);

        while ((rc == I3C_OK) && (!done)) {
            uint32_t resp_count;
            uint32_t intr_status;

            if (++loop_cnt >= timeout) {
                rc = I3C_ERROR_TIMEOUT;
                break;
            }

            if (ctx->rx_idx < ctx->rx_len) {
                rc = i3c_read_data_from_fifo(id);
                if (rc != I3C_OK) {
                    break;
                }
            }

            /* Response can arrive before final RX words are drained. */
            if (resp_received && (ctx->rx_idx >= ctx->rx_len)) {
                done = true;
                continue;
            }

            resp_count = i3c_get_response_queue_level(base);
            intr_status = I3C_INTR_STATUS(base);

            if (intr_status & (INTR_STATUS__TRANSFER_ERR_STS_MASK |
                               INTR_STATUS__TRANSFER_ABORT_STS_MASK)) {
                while (resp_count > 0u) {
                    resp.raw = I3C_RESPONSE_QUEUE_PORT(base);
                    if ((resp.response.tid == tid) && resp.response.err_sts) {
                        rc = i3c_map_hw_error_to_status(resp.response.err_sts);
                    }
                    resp_count--;
                }
                if (rc == I3C_OK) {
                    rc = I3C_ERROR_TRANSFER;
                }
                I3C_INTR_STATUS(base) =
                    INTR_STATUS__TRANSFER_ERR_STS_MASK |
                    INTR_STATUS__TRANSFER_ABORT_STS_MASK;
                break;
            }

            if ((intr_status & INTR_STATUS__RESP_READY_STS_MASK) ||
                (resp_count > 0u)) {
                while (resp_count > 0u) {
                    resp.raw = I3C_RESPONSE_QUEUE_PORT(base);
                    resp_count--;

                    if (resp.response.tid != tid) {
                        continue;
                    }

                    resp_received = true;
                    if (resp.response.err_sts) {
                        rc = i3c_map_hw_error_to_status(resp.response.err_sts);
                    } else {
                        if (ctx->rx_idx >= ctx->rx_len) {
                            done = true;
                        }
                    }
                    break;
                }

                I3C_INTR_STATUS(base) = INTR_STATUS__RESP_READY_STS_MASK;
            }
        }

        if (rc == I3C_OK && ((!resp_received) || (ctx->rx_idx != ctx->rx_len))) {
            rc = I3C_ERROR_TRANSFER;
        }

        if (rc == I3C_OK) {
            rx_ptr    += chunk_len;
            remaining -= chunk_len;
        }
    }

    /* Cleanup */
    ctx->xfer_active = false;
    ctx->rx_buf      = NULL;
    ctx->rx_len      = 0;
    ctx->rx_idx      = 0;
    I3C_INTR_STATUS_EN(base) = intr_status_en_prev;
    I3C_INTR_SIGNAL_EN(base) = intr_signal_en_prev;

    return rc;
}

/**
 * \brief   Performs a blocking write transfer in controller mode.
 *
 * \details This API initiates an I3C write transfer and blocks until the
 *          transfer completes, an error occurs, or a timeout expires.
 *          TX FIFO is filled as space becomes available, and the response
 *          queue is polled for completion status.
 *
 * \param   id    I3C instance ID.
 * \param   xfer  Pointer to blocking transfer configuration.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_write_blocking(i3c_instance_en id, i3c_transfer_t *xfer)
{
    i3c_ctx_t           *ctx;
    I3C_REG_Type        *base;
    i3c_cmd_response_t   resp;
    uint8_t              tid;
    uint64_t             timeout;
    uint32_t             intr_status_en_prev;
    uint32_t             intr_signal_en_prev;
    uint32_t             remaining;
    const uint8_t       *tx_ptr;
    bool                 is_i2c_target;
    bool                 send_stop;
    i3c_status_en        rc = I3C_OK;

    ctx = get_i3c_ctx(id);
    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }
    if (ctx->xfer_active) {
        return I3C_ERROR_BUSY;
    }
    rc = i3c_controller_prepare_transfer(id, xfer, I3C_TRANSFER_WRITE, &send_stop);
    if (rc != I3C_OK) {
        return rc;
    }
    if ((xfer->size > I3C_TRANSFER_ARG_MAX_DATA_LEN) && (!send_stop)) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    is_i2c_target = i3c_is_selected_i2c_target(ctx);

    timeout = i3c_get_timeout_loops(xfer->timeout);

    /* Disable ALL interrupts during blocking mode */
    intr_status_en_prev = I3C_INTR_STATUS_EN(base);
    intr_signal_en_prev = I3C_INTR_SIGNAL_EN(base);
    I3C_INTR_STATUS_EN(base) = 0;  /* Disable all interrupt status */
    I3C_INTR_SIGNAL_EN(base) = 0;  /* Disable all interrupt signals */

    /* Reset queues & status */
    I3C_RESET_CTRL(base) |= RESET_CTRL__TX_FIFO_RST_MASK |
                            RESET_CTRL__RESP_QUEUE_RST_MASK |
                            RESET_CTRL__CMD_QUEUE_RST_MASK;
    i3c_reset_ccc_response_state(ctx);
    I3C_INTR_STATUS(base) = I3C_INTR_STATUS_ALL_MASK;

    /* Context setup */
    ctx->dir         = I3C_TRANSFER_WRITE;
    ctx->xfer_active = true;
    ctx->send_stop   = send_stop;

    /* NOTE: No threshold configuration needed - blocking mode polls TX FIFO level directly */

    tx_ptr = (const uint8_t *)xfer->buf;
    remaining = xfer->size;

    while ((rc == I3C_OK) && (remaining > 0u)) {
        uint32_t chunk_len = i3c_get_transfer_chunk_len(remaining);
        uint64_t loop_cnt = 0u;
        bool done = false;
        bool resp_received = false;
        bool chunk_send_stop = (remaining == chunk_len) ? send_stop : true;

        tid            = get_i3c_tid(ctx);
        i3c_clear_ccc_response_meta(ctx, tid);
        ctx->tx_buf    = (uint32_t *)tx_ptr;
        ctx->tx_len    = chunk_len;
        ctx->tx_idx    = 0;
        ctx->send_stop = chunk_send_stop;

        /* Wait for controller to be idle */
        if (!is_i2c_target && !i3c_wait_controller_idle(base, timeout)) {
            rc = I3C_ERROR_TIMEOUT;
            break;
        }

        i3c_queue_controller_transfer(base, ctx, tid, chunk_len, I3C_TRANSFER_WRITE, chunk_send_stop);

        /* Write initial data to TX FIFO (fills FIFO) */
        rc = write_data_to_fifo(id);
        if (rc != I3C_OK) {
            break;
        }

        /* Poll for completion */
        while ((rc == I3C_OK) && (!done)) {
            uint32_t resp_count;
            uint32_t intr_status;

            if (++loop_cnt >= timeout) {
                rc = I3C_ERROR_TIMEOUT;
                break;
            }

            /* Continue feeding TX FIFO as space becomes available */
            if ((ctx->tx_idx < ctx->tx_len) && (write_data_to_fifo(id) != I3C_OK)) {
                rc = I3C_ERROR_TRANSFER;
                break;
            }

            /* Check for errors */
            intr_status = I3C_INTR_STATUS(base);
            if (intr_status & (INTR_STATUS__TRANSFER_ERR_STS_MASK |
                               INTR_STATUS__TRANSFER_ABORT_STS_MASK)) {

                /* Read response queue to get error details */
                resp_count = i3c_get_response_queue_level(base);

                while (resp_count > 0u) {
                    resp.raw = I3C_RESPONSE_QUEUE_PORT(base);
                    if ((resp.response.tid == tid) && resp.response.err_sts) {
                        rc = i3c_map_hw_error_to_status(resp.response.err_sts);
                    }
                    resp_count--;
                }

                if (rc == I3C_OK) {
                    rc = I3C_ERROR_TRANSFER;
                }

                /* Clear error status */
                I3C_INTR_STATUS(base) = INTR_STATUS__TRANSFER_ERR_STS_MASK |
                                        INTR_STATUS__TRANSFER_ABORT_STS_MASK;
                break;
            }

            if (is_i2c_target &&
                (ctx->tx_idx >= ctx->tx_len) &&
                ((I3C_PRESENT_STATE(base) & PRESENT_STATE__CONTROLLER_IDLE_MASK) != 0u)) {
                resp_received = true;
                done = true;
                continue;
            }

            /* Check for response (transfer complete) */
            resp_count = i3c_get_response_queue_level(base);

            if ((intr_status & INTR_STATUS__RESP_READY_STS_MASK) || (resp_count > 0u)) {
                while (resp_count > 0u) {
                    resp.raw = I3C_RESPONSE_QUEUE_PORT(base);
                    resp_count--;

                    if (resp.response.tid != tid) {
                        continue;  /* Not our response */
                    }

                    resp_received = true;

                    if (resp.response.err_sts) {
                        rc = i3c_map_hw_error_to_status(resp.response.err_sts);
                    } else {
                        done = true;
                    }
                    break;
                }

                /* Clear response ready status */
                I3C_INTR_STATUS(base) = INTR_STATUS__RESP_READY_STS_MASK;
            }
        }

        /* Verify chunk completed successfully */
        if (rc == I3C_OK && ((!resp_received) || (ctx->tx_idx != ctx->tx_len))) {
            rc = I3C_ERROR_TRANSFER;
        }

        /* Advance to next chunk */
        if (rc == I3C_OK) {
            tx_ptr    += chunk_len;
            remaining -= chunk_len;
        }
    }

    /* Cleanup */
    ctx->xfer_active = false;
    ctx->tx_buf      = NULL;
    ctx->tx_len      = 0;
    ctx->tx_idx      = 0;

    /* Restore interrupt configuration */
    I3C_INTR_STATUS_EN(base) = intr_status_en_prev;
    I3C_INTR_SIGNAL_EN(base) = intr_signal_en_prev;

    return rc;
}

/**
 * \brief   Registers an application callback for I3C events.
 *
 * \details The callback is invoked from interrupt context when transfer,
 *          response, or protocol-related events occur for the selected
 *          I3C instance.
 *
 * \param   id         I3C instance ID.
 * \param   cb         Event callback function pointer.
 * \param   user_data  User-provided context pointer passed to callback.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_register_callback(i3c_instance_en id, i3c_event_cb_t cb,
                                    void *user_data)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }
    ctx->event_cb  = cb;
    ctx->user_data = user_data;

    return I3C_OK;
}

/**
 * \brief ISR execution state snapshot for split handlers.
 */
typedef struct {
    bool is_error;
    bool transfer_err_reported;
    bool is_err_resp_ready;
    bool ctrl_rd_advanced;
    bool controller_abort_seen;
    i3c_cmd_response_t err_response;
} i3c_isr_state_t;

/**
 * \brief Handle status-latch interrupts and fast-path events.
 */
static void i3c_isr_handle_status(i3c_ctx_t *ctx, i3c_instance_en id,
                                  I3C_REG_Type *base, uint32_t intr_status,
                                  i3c_isr_state_t *state)
{
    if (intr_status & INTR_STATUS__IBI_UPDATED_STS_MASK) {
        I3C_INTR_STATUS(base) = INTR_STATUS__IBI_UPDATED_STS_MASK;
        ctx->ibi_updated = true;
    }

    if (intr_status & INTR_STATUS__BUSOWNER_UPDATED_STS_MASK) {
        I3C_INTR_STATUS(base) = INTR_STATUS__BUSOWNER_UPDATED_STS_MASK;
        ctx->ibi_updated = true;
        ctx->mr_busowner_updated = true;
    }

    if (intr_status & INTR_STATUS__TRANSFER_ERR_STS_MASK) {
        I3C_INTR_STATUS(base) = INTR_STATUS__TRANSFER_ERR_STS_MASK;
        state->is_error = true;
    }

    if (intr_status & INTR_STATUS__DYN_ADDR_ASSGN_STS_MASK) {
        I3C_INTR_STATUS(base) = INTR_STATUS__DYN_ADDR_ASSGN_STS_MASK;
    }

    if (intr_status & INTR_STATUS__READ_REQ_RECV_STS_MASK) {
        I3C_INTR_STATUS(base) = INTR_STATUS__READ_REQ_RECV_STS_MASK;
        if ((ctx->mode == I3C_MODE_TARGET) &&
            (ctx->dir == I3C_TRANSFER_WRITE) &&
            ctx->xfer_active &&
            (ctx->tx_chain_remaining > 0u) &&
            (!ctx->tx_buf || (ctx->tx_idx >= ctx->tx_len))) {
            if (i3c_target_queue_write_chunk(id) != I3C_OK) {
                ctx->xfer_active = false; ctx->tx_chain_ptr = NULL;
                ctx->tx_chain_remaining = 0u;
                i3c_dispatch_event(ctx, id, I3C_EVENT_TRANSFER_ERR);
            }
        }
    }
}

/**
 * \brief Handle transfer-abort interrupt for controller/target flows.
 */
static void i3c_isr_handle_transfer_abort(i3c_ctx_t *ctx, i3c_instance_en id,
                                          I3C_REG_Type *base,
                                          uint32_t intr_status,
                                          i3c_isr_state_t *state)
{
    if (!(intr_status & INTR_STATUS__TRANSFER_ABORT_STS_MASK)) {
        return;
    }

    I3C_INTR_STATUS(base) = INTR_STATUS__TRANSFER_ABORT_STS_MASK;
    if (ctx->mode != I3C_MODE_TARGET) {
        ctx->xfer_active = false;
        state->controller_abort_seen = true;
        i3c_dispatch_event(ctx, id, I3C_EVENT_TRANSFER_ABORT);
    } else if (ctx->dir == I3C_TRANSFER_READ) {
        (void)i3c_read_data_from_fifo(id);
        uint32_t remaining = (ctx->rx_len > ctx->rx_idx) ?
                             (ctx->rx_len - ctx->rx_idx) : 0u;
        if (remaining > 0u) {
            i3c_queue_target_transfer_cmd(base, I3C_RESP_TARGET_RX_TID,
                                          i3c_get_transfer_chunk_len(remaining));
        } else {
            ctx->rx_idx = ctx->rx_len;
            ctx->xfer_active = false;
            I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__RX_THLD_STS_EN_MASK;
            I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK;
            i3c_dispatch_event(ctx, id, I3C_EVENT_READ_COMPLETE);
        }
    } else if (ctx->dir == I3C_TRANSFER_WRITE) {
        bool tx_empty = (!ctx->tx_buf || (ctx->tx_idx >= ctx->tx_len));
        if (tx_empty) {
            if (ctx->tx_chain_remaining > 0u) {
                if (i3c_target_queue_write_chunk(id) != I3C_OK) {
                    ctx->xfer_active = false; ctx->tx_chain_ptr = NULL;
                    ctx->tx_chain_remaining = 0u;
                    i3c_dispatch_event(ctx, id, I3C_EVENT_TRANSFER_ERR);
                }
            } else {
                ctx->xfer_active = false; ctx->tx_chain_ptr = NULL;
                ctx->tx_chain_remaining = 0u;
                I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__TX_THLD_STS_EN_MASK;
                I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK;
                i3c_dispatch_event(ctx, id, I3C_EVENT_WRITE_COMPLETE);
            }
        }
    } else {
        ctx->xfer_active = false;
        i3c_dispatch_event(ctx, id, I3C_EVENT_TRANSFER_ABORT);
    }
}

/**
 * \brief Drain response queue and complete transfers if possible.
 */
static void i3c_isr_handle_resp_ready(i3c_ctx_t *ctx, i3c_instance_en id,
                                      I3C_REG_Type *base, uint32_t intr_status,
                                      i3c_isr_state_t *state,
                                      i3c_status_en *rc)
{
    uint32_t resp_buffer_entries = i3c_get_response_queue_level(base);

    if (!(intr_status & INTR_STATUS__RESP_READY_STS_MASK) &&
        (resp_buffer_entries == 0u)) {
        return;
    }

    i3c_resp_path_en resp_path = i3c_get_resp_path(ctx);
    i3c_event_type_en complete_event = I3C_EVENT_READ_COMPLETE;
    bool resp_seen = false, resp_ok = false, report_transfer_err = false;
    bool report_complete = false;
    bool tx_empty, rx_done, abort_seen;
    i3c_status_en resp_rc = I3C_OK;
    i3c_cmd_response_t cmd_response;
    uint32_t guard = I3C_RESP_MAX_TID;

    do {
        resp_buffer_entries = i3c_get_response_queue_level(base);

        for (int i = 0; i < (int)resp_buffer_entries; i++) {
            cmd_response.raw = I3C_RESPONSE_QUEUE_PORT(base);

            if (state->is_error && cmd_response.response.err_sts != 0u) {
                state->err_response = cmd_response;
                state->is_err_resp_ready = true;
            }

            if ((resp_path == I3C_RESP_PATH_CTRL_WR ||
                 resp_path == I3C_RESP_PATH_CTRL_RD) &&
                (cmd_response.response.tid != ctx->active_tid)) {
                continue;
            }

            if (resp_path != I3C_RESP_PATH_NONE) {
                resp_seen = true;
                if (cmd_response.response.err_sts == 0u) {
                    resp_ok = true;
                    ctx->current_xfer.transfer_status = I3C_TRANSFER_STATUS_COMPLETE;
                } else {
                    resp_rc = i3c_map_hw_error_to_status(cmd_response.response.err_sts);
                    if (resp_rc == I3C_OK) {
                        resp_rc = I3C_ERROR_TRANSFER;
                    }
                    ctx->current_xfer.transfer_status = I3C_TRANSFER_STATUS_ERROR;
                }
            } else {
                ctx->current_xfer.transfer_status =
                    (cmd_response.response.err_sts == 0u) ?
                    I3C_TRANSFER_STATUS_COMPLETE : I3C_TRANSFER_STATUS_ERROR;
            }
        }
    } while ((resp_buffer_entries > 0u) && (guard-- > 0u));

    if (resp_seen) {
        tx_empty = (!ctx->tx_buf || (ctx->tx_idx >= ctx->tx_len));
        rx_done = (ctx->rx_idx >= ctx->rx_len);
        abort_seen = ((intr_status & INTR_STATUS__TRANSFER_ABORT_STS_MASK) != 0u);
        switch (resp_path) {
        case I3C_RESP_PATH_CTRL_WR:
            if (resp_rc != I3C_OK) {
                ctx->xfer_active = false; ctx->tx_buf = NULL; ctx->tx_len = ctx->tx_idx = 0u;
                ctx->tx_chain_ptr = NULL; ctx->tx_chain_remaining = 0u;
                I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__TX_THLD_STS_EN_MASK;
                I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK;
                *rc = resp_rc;
                report_transfer_err = true;
            } else if (resp_ok) {
                if (ctx->tx_chain_remaining > 0u) {
                    i3c_status_en chunk_rc = i3c_controller_queue_write_chunk(id);
                    if (chunk_rc != I3C_OK) {
                        ctx->xfer_active = false; ctx->tx_chain_ptr = NULL;
                        ctx->tx_chain_remaining = 0u;
                        *rc = chunk_rc;
                        report_transfer_err = true;
                    } else {
                        I3C_INTR_STATUS_EN(base) |= INTR_STATUS_EN__TX_THLD_STS_EN_MASK;
                        I3C_INTR_SIGNAL_EN(base) |= INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK;
                    }
                } else {
                    ctx->xfer_active = false; ctx->tx_buf = NULL;
                    ctx->tx_len = ctx->tx_idx = 0u;
                    ctx->tx_chain_ptr = NULL;
                    I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__TX_THLD_STS_EN_MASK;
                    I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK;
                    complete_event = I3C_EVENT_WRITE_COMPLETE;
                    report_complete = true;
                }
            }
            break;
        case I3C_RESP_PATH_CTRL_RD:
            if (resp_rc != I3C_OK) {
                ctx->xfer_active = false; ctx->rx_buf = NULL; ctx->rx_len = ctx->rx_idx = 0u;
                ctx->rx_chain_ptr = NULL; ctx->rx_chain_remaining = 0u;
                I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__RX_THLD_STS_EN_MASK;
                I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK;
                *rc = resp_rc;
                report_transfer_err = true;
            } else if (resp_ok && rx_done) {
                if (ctx->rx_chain_remaining > 0u) {
                    i3c_status_en chunk_rc = i3c_controller_queue_read_chunk(id);
                    if (chunk_rc != I3C_OK) {
                        ctx->xfer_active = false; ctx->rx_chain_ptr = NULL;
                        ctx->rx_chain_remaining = 0u;
                        *rc = chunk_rc;
                        report_transfer_err = true;
                    }
                } else {
                    ctx->xfer_active = false;
                    ctx->rx_buf = NULL;
                    ctx->rx_len = ctx->rx_idx = 0u;
                    ctx->rx_chain_ptr = NULL;
                    ctx->rx_chain_remaining = 0u;
                    I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__RX_THLD_STS_EN_MASK;
                    I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK;
                    complete_event = I3C_EVENT_READ_COMPLETE;
                    report_complete = true;
                }
                state->ctrl_rd_advanced = true;
            }
            break;
        case I3C_RESP_PATH_TGT_RD:
            if (resp_rc != I3C_OK) {
                ctx->xfer_active = false;
                ctx->rx_buf = NULL;
                ctx->rx_len = ctx->rx_idx = 0u;
                I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__RX_THLD_STS_EN_MASK;
                I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK;
                *rc = resp_rc;
                report_transfer_err = true;
            } else {
                (void)i3c_read_data_from_fifo(id);
                rx_done = (ctx->rx_idx >= ctx->rx_len);
                if (rx_done) {
                    ctx->rx_idx = ctx->rx_len;
                    ctx->xfer_active = false;
                    I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__RX_THLD_STS_EN_MASK;
                    I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK;
                    complete_event = I3C_EVENT_READ_COMPLETE;
                    report_complete = true;
                } else if (!abort_seen) {
                    i3c_queue_target_transfer_cmd(base, I3C_RESP_TARGET_RX_TID,
                                        i3c_get_transfer_chunk_len(ctx->rx_len - ctx->rx_idx));
                }
            }
            break;
        case I3C_RESP_PATH_TGT_WR:
            if (resp_rc != I3C_OK) {
                ctx->xfer_active = false; ctx->tx_buf = NULL; ctx->tx_len = ctx->tx_idx = 0u;
                ctx->tx_chain_ptr = NULL;
                I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__TX_THLD_STS_EN_MASK;
                I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK;
                *rc = resp_rc;
                report_transfer_err = true;
            } else if (resp_ok) {
                tx_empty = (!ctx->tx_buf || (ctx->tx_idx >= ctx->tx_len));
                if (tx_empty) {
                    if (ctx->tx_chain_remaining > 0u) {
                        if (!abort_seen) {
                            i3c_status_en chunk_rc = i3c_target_queue_write_chunk(id);
                            if (chunk_rc != I3C_OK) {
                                ctx->xfer_active = false; ctx->tx_chain_ptr = NULL;
                                ctx->tx_chain_remaining = 0u;
                                *rc = chunk_rc;
                                report_transfer_err = true;
                            }
                        }
                    } else {
                        ctx->xfer_active = false; ctx->tx_buf = NULL;
                        ctx->tx_len = ctx->tx_idx = 0u;
                        ctx->tx_chain_ptr = NULL;
                        I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__TX_THLD_STS_EN_MASK;
                        I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK;
                        complete_event = I3C_EVENT_WRITE_COMPLETE;
                        report_complete = true;
                    }
                }
            }
            break;
        default:
            break;
        }
        if (report_transfer_err) {
            i3c_dispatch_event(ctx, id, I3C_EVENT_TRANSFER_ERR);
            state->transfer_err_reported = true;
        } else if (report_complete) {
            i3c_dispatch_event(ctx, id, complete_event);
        }
    }

    if (ctx->mode == I3C_MODE_CONTROLLER) {
        i3c_dispatch_event(ctx, id, I3C_EVENT_RESP_READY);
    }
    I3C_INTR_STATUS(base) = INTR_STATUS__RESP_READY_STS_MASK;
}

/**
 * \brief Handle command-queue-ready notification.
 */
static void i3c_isr_handle_cmd_queue_ready(I3C_REG_Type *base, uint32_t intr_status)
{
    if (intr_status & INTR_STATUS__CMD_QUEUE_READY_STS_MASK) {
        I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__CMD_QUEUE_READY_STS_EN_MASK;
        I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__CMD_QUEUE_READY_SIGNAL_EN_MASK;
    }
}

/**
 * \brief Handle IBI threshold interrupt and notify callback.
 */
static void i3c_isr_handle_ibi_threshold(i3c_ctx_t *ctx, i3c_instance_en id,
                                         I3C_REG_Type *base, uint32_t intr_status)
{
    if (intr_status & INTR_STATUS__IBI_THLD_STS_MASK) {
        I3C_INTR_STATUS(base) = INTR_STATUS__IBI_THLD_STS_MASK;
        I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__IBI_THLD_STS_EN_MASK;
        I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_MASK;
        ctx->ibi_len = 0;
        i3c_dispatch_event(ctx, id, I3C_EVENT_IBI_SIR_RECEIVED);
    }
}

/**
 * \brief Handle RX FIFO threshold processing.
 */
static void i3c_isr_handle_rx_threshold(i3c_ctx_t *ctx, i3c_instance_en id,
                                        I3C_REG_Type *base, uint32_t intr_status,
                                        const i3c_isr_state_t *state)
{
    uint32_t remaining, remaining_dwords, rx_threshold, rx_threshold_encoded;

    if ((intr_status & INTR_STATUS__RX_THLD_STS_MASK) && state->controller_abort_seen) {
        I3C_INTR_STATUS(base) = INTR_STATUS__RX_THLD_STS_MASK;
        return;
    }
    if (!(intr_status & INTR_STATUS__RX_THLD_STS_MASK)) {
        return;
    }

    I3C_INTR_STATUS(base) = INTR_STATUS__RX_THLD_STS_MASK;
    i3c_read_data_from_fifo(id);

    if (ctx->rx_idx >= ctx->rx_len) {
        ctx->rx_idx = ctx->rx_len;
        if ((ctx->mode == I3C_MODE_CONTROLLER) &&
            (ctx->dir == I3C_TRANSFER_READ) &&
            ctx->xfer_active) {
            if (!state->is_error &&
                ((ctx->current_xfer.xfer_speed >= I3C_SPEED_HDR_DDR) ||
                i3c_is_selected_i2c_target(ctx)) &&
                (ctx->current_xfer.transfer_status == I3C_TRANSFER_STATUS_READ_PENDING)) {
                ctx->current_xfer.transfer_status = I3C_TRANSFER_STATUS_COMPLETE;
            }
            if (!state->ctrl_rd_advanced &&
                (ctx->current_xfer.transfer_status == I3C_TRANSFER_STATUS_COMPLETE)) {
                if (ctx->rx_chain_remaining > 0u) {
                    if (i3c_controller_queue_read_chunk(id) != I3C_OK) {
                        ctx->xfer_active = false;
                        ctx->rx_chain_ptr = NULL;
                        ctx->rx_chain_remaining = 0u;
                        i3c_dispatch_event(ctx, id, I3C_EVENT_TRANSFER_ERR);
                    }
                } else {
                    I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__RX_THLD_STS_EN_MASK;
                    I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK;
                    ctx->xfer_active = false;
                    ctx->rx_buf = NULL;
                    ctx->rx_len = ctx->rx_idx = 0u;
                    ctx->rx_chain_ptr = NULL;
                    ctx->rx_chain_remaining = 0u;
                    i3c_dispatch_event(ctx, id, I3C_EVENT_READ_COMPLETE);
                }
            }
        } else {
            I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__RX_THLD_STS_EN_MASK;
            I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK;
            ctx->xfer_active = false;
            i3c_dispatch_event(ctx, id, I3C_EVENT_READ_COMPLETE);
        }
        return;
    }

    remaining = ctx->rx_len - ctx->rx_idx;
    remaining_dwords = (remaining + I3C_WORD_ALIGN_OFFSET) / I3C_BYTES_PER_FIFO_ENTRY;

    if ((ctx->mode == I3C_MODE_TARGET) && (ctx->dir == I3C_TRANSFER_READ)) {
        rx_threshold = I3C_VALID_THRESHOLD_4;
    } else if (remaining_dwords <= 1u) {
        rx_threshold = I3C_VALID_THRESHOLD_1;
    } else if (ctx->rx_fifo_depth > ISR_THRESHOLD) {
        uint32_t max_threshold = ctx->rx_fifo_depth - ISR_THRESHOLD;
        uint32_t requested = remaining_dwords - 1u;
        rx_threshold = (requested < max_threshold) ? requested : max_threshold;
    } else {
        rx_threshold = I3C_VALID_THRESHOLD_1;
    }

    rx_threshold_encoded = i3c_encode_buffer_threshold(rx_threshold);
    SET_REG_FIELD(I3C_DATA_BUFFER_THLD_CTRL(base),
                  DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_POS,
                  DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_WIDTH,
                  rx_threshold_encoded);
}

/**
 * \brief Handle TX FIFO threshold processing.
 */
static void i3c_isr_handle_tx_threshold(i3c_ctx_t *ctx, i3c_instance_en id,
                                        I3C_REG_Type *base, uint32_t intr_status,
                                        const i3c_isr_state_t *state)
{
    if ((intr_status & INTR_STATUS__TX_THLD_STS_MASK) && state->controller_abort_seen) {
        I3C_INTR_STATUS(base) = INTR_STATUS__TX_THLD_STS_MASK;
        return;
    }
    if (!(intr_status & INTR_STATUS__TX_THLD_STS_MASK)) {
        return;
    }

    I3C_INTR_STATUS(base) = INTR_STATUS__TX_THLD_STS_MASK;
    if (ctx->dir == I3C_TRANSFER_WRITE && ctx->tx_buf) {
        if (write_data_to_fifo(id) == I3C_OK) {
            if (ctx->tx_idx >= ctx->tx_len) {
                ctx->tx_idx = ctx->tx_len;
                ctx->tx_buf = NULL;
                if (!(((ctx->mode == I3C_MODE_CONTROLLER) ||
                       (ctx->mode == I3C_MODE_TARGET)) && ctx->xfer_active)) {
                    ctx->xfer_active = false;
                    I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__TX_THLD_STS_EN_MASK;
                    I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK;
                    i3c_dispatch_event(ctx, id, I3C_EVENT_WRITE_COMPLETE);
                }
            }
        }
    }
}

/**
 * \brief Capture error response entry after a transfer error.
 */
static void i3c_isr_capture_error_response(I3C_REG_Type *base, i3c_isr_state_t *state)
{
    if (!(state->is_error) || state->is_err_resp_ready) {
        return;
    }

    uint32_t resp_buffer_entries = i3c_get_response_queue_level(base);
    while (resp_buffer_entries-- > 0u) {
        i3c_cmd_response_t cmd_response;
        cmd_response.raw = I3C_RESPONSE_QUEUE_PORT(base);
        if (cmd_response.response.err_sts != 0u) {
            state->err_response = cmd_response;
            state->is_err_resp_ready = true;
        }
    }
}

/**
 * \brief Finalize error handling and reset affected FIFOs/queues.
 */
static void i3c_isr_finalize_error(i3c_ctx_t *ctx, i3c_instance_en id,
                                   I3C_REG_Type *base, i3c_isr_state_t *state,
                                   i3c_status_en *rc)
{
    if (!(state->is_error && state->is_err_resp_ready)) {
        return;
    }

    if ((state->err_response.response.err_sts == I3C_HW_ERROR_STATUS_CRC_ERROR) ||
        (state->err_response.response.err_sts == I3C_HW_ERROR_STATUS_PARITY_ERROR)) {
        I3C_RESET_CTRL(base) |= RESET_CTRL__RX_FIFO_RST_MASK;
    } else {
        I3C_RESET_CTRL(base) |= RESET_CTRL__TX_FIFO_RST_MASK;
        I3C_RESET_CTRL(base) |= RESET_CTRL__CMD_QUEUE_RST_MASK;
    }

    ctx->xfer_active = false;
    ctx->tx_chain_ptr = NULL;
    ctx->tx_chain_remaining = 0u;
    ctx->rx_chain_ptr = NULL;
    ctx->rx_chain_remaining = 0u;
    *rc = I3C_ERROR_TRANSFER;

    if (!state->transfer_err_reported) {
        i3c_dispatch_event(ctx, id, I3C_EVENT_TRANSFER_ERR);
    }
}

/**
 * \brief I3C Interrupt Service Routine
 *
 * Handles all I3C interrupt events including transfers, IBIs, and errors.
 * Processes hardware interrupts and triggers appropriate user callbacks.
 *
 * \param id I3C instance identifier
 * \return  Status code indicating success or the reason for failure.
 */
ISR_CODE i3c_status_en i3c_isr(i3c_instance_en id)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    i3c_status_en rc = I3C_OK;
    I3C_REG_Type *base;
    uint32_t intr_status;
    i3c_isr_state_t state = {0};

    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    intr_status = I3C_INTR_STATUS(base);

    i3c_isr_handle_status(ctx, id, base, intr_status, &state);
    i3c_isr_handle_transfer_abort(ctx, id, base, intr_status, &state);
    i3c_isr_handle_resp_ready(ctx, id, base, intr_status, &state, &rc);
    i3c_isr_handle_cmd_queue_ready(base, intr_status);
    i3c_isr_handle_ibi_threshold(ctx, id, base, intr_status);
    i3c_isr_handle_rx_threshold(ctx, id, base, intr_status, &state);
    i3c_isr_handle_tx_threshold(ctx, id, base, intr_status, &state);
    i3c_isr_capture_error_response(base, &state);
    i3c_isr_finalize_error(ctx, id, base, &state, &rc);

    return rc;
}

/**
 * \brief   Initiates a non-blocking read transfer in controller mode.
 *
 * \details This API starts an I3C read transfer and returns immediately.
 *          Data reception is handled asynchronously using RX FIFO threshold
 *          interrupts. Transfer completion and errors are reported through
 *          interrupt handling logic.
 *
 * \param   id    I3C instance ID.
 * \param   xfer  Pointer to non-blocking transfer configuration.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_read_non_blocking(i3c_instance_en id, i3c_transfer_t *xfer)
{
    i3c_ctx_t     *ctx  = get_i3c_ctx(id);
    I3C_REG_Type  *base;
    uint32_t       rx_len_dwords;
    uint8_t        rx_threshold, rx_threshold_encoded;
    bool           send_stop;
    i3c_status_en  rc;

    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }

    if (ctx->xfer_active) {
        return I3C_ERROR_BUSY;
    }
    rc = i3c_controller_prepare_transfer(id, xfer, I3C_TRANSFER_READ, &send_stop);
    if (rc != I3C_OK) {
        return rc;
    }

    base = ctx->base;
    if (i3c_is_transfer_halted(base, I3C_CONTROLLER_TRANSFER_STATE_HALTED)) {
        return I3C_ERROR_BUSY;
    }

    ctx->dir         = I3C_TRANSFER_READ;
    ctx->xfer_active = true;
    ctx->rx_buf      = NULL;
    ctx->rx_len      = ctx->rx_idx = 0u;
    ctx->rx_chain_ptr = (uint8_t *)xfer->buf;
    ctx->rx_chain_remaining = xfer->size;
    ctx->send_stop   = send_stop;
    ctx->current_xfer.transfer_status = I3C_TRANSFER_STATUS_READ_PENDING;

    i3c_prepare_irq_transfer(ctx, RESET_CTRL__RX_FIFO_RST_MASK |
                                  RESET_CTRL__RESP_QUEUE_RST_MASK |
                                  RESET_CTRL__CMD_QUEUE_RST_MASK);

    rx_len_dwords = (i3c_get_transfer_chunk_len(ctx->rx_chain_remaining) +
                    I3C_WORD_ALIGN_OFFSET) / I3C_BYTES_PER_FIFO_ENTRY;
    rx_threshold = (rx_len_dwords <= I3C_VALID_THRESHOLD_2) ? I3C_VALID_THRESHOLD_1 :
                   (rx_len_dwords <= ctx->rx_fifo_depth) ?
                   (uint8_t)(rx_len_dwords / I3C_VALID_THRESHOLD_2) :
                   (uint8_t)(ctx->rx_fifo_depth / I3C_VALID_THRESHOLD_2);

    rx_threshold_encoded = i3c_encode_buffer_threshold(rx_threshold);

    SET_REG_FIELD(I3C_DATA_BUFFER_THLD_CTRL(base),
                  DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_POS,
                  DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_WIDTH,
                  rx_threshold_encoded);

    rc = i3c_controller_queue_read_chunk(id);
    if (rc != I3C_OK) {
        ctx->xfer_active = false; ctx->rx_chain_ptr = NULL; ctx->rx_chain_remaining = 0u;
        return rc;
    }

    I3C_INTR_STATUS_EN(base) |= INTR_STATUS_EN__RX_THLD_STS_EN_MASK |
                                INTR_STATUS_EN__RESP_READY_STS_EN_MASK |
                                INTR_STATUS_EN__TRANSFER_ERR_STS_EN_MASK |
                                INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_MASK;
    I3C_INTR_SIGNAL_EN(base) |= INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK |
                                INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_MASK |
                                INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_MASK |
                                INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_MASK;

    irq_enable((unsigned int)ctx->irqn);

    return I3C_OK;
}

/**
 * \brief   Initiates a non-blocking write transfer in controller mode.
 *
 * \details This API starts an I3C write transfer and returns immediately.
 *          TX FIFO threshold interrupts are used to stream data until the
 *          transfer completes. Completion status is handled asynchronously
 *          by the interrupt service routine.
 *
 * \param   id    I3C instance ID.
 * \param   xfer  Pointer to non-blocking transfer configuration.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_write_non_blocking(i3c_instance_en id, i3c_transfer_t *xfer)
{
    i3c_ctx_t     *ctx = get_i3c_ctx(id);
    I3C_REG_Type  *base;
    bool           send_stop;
    i3c_status_en  rc;

    if (!ctx) {
        return I3C_ERROR_PARAMETER;
    }
    if (ctx->xfer_active) {
        return I3C_ERROR_BUSY;
    }
    rc = i3c_controller_prepare_transfer(id, xfer, I3C_TRANSFER_WRITE, &send_stop);
    if (rc != I3C_OK) {
        return rc;
    }

    base = ctx->base;
    if (i3c_is_transfer_halted(base, I3C_CONTROLLER_TRANSFER_STATE_HALTED)) {
        return I3C_ERROR_BUSY;
    }

    i3c_prepare_irq_transfer(ctx, RESET_CTRL__TX_FIFO_RST_MASK |
                                  RESET_CTRL__RESP_QUEUE_RST_MASK |
                                  RESET_CTRL__CMD_QUEUE_RST_MASK);

    ctx->dir         = I3C_TRANSFER_WRITE;
    ctx->xfer_active = true;
    ctx->tx_buf      = NULL;
    ctx->tx_len      = ctx->tx_idx = 0u;
    ctx->tx_chain_ptr = (uint8_t *)xfer->buf;
    ctx->tx_chain_remaining = xfer->size;
    ctx->send_stop   = send_stop;
    ctx->current_xfer.transfer_status = I3C_TRANSFER_STATUS_WRITE_PENDING;

    rc = i3c_controller_queue_write_chunk(id);
    if (rc != I3C_OK) {
        ctx->xfer_active = false; ctx->tx_chain_ptr = NULL; ctx->tx_chain_remaining = 0u;
        return rc;
    }

    I3C_INTR_STATUS_EN(base) |= INTR_STATUS_EN__TX_THLD_STS_EN_MASK |
                                INTR_STATUS_EN__RESP_READY_STS_EN_MASK |
                                INTR_STATUS_EN__TRANSFER_ERR_STS_EN_MASK |
                                INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_MASK;
    I3C_INTR_SIGNAL_EN(base) |= INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK |
                                INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_MASK |
                                INTR_SIGNAL_EN__TRANSFER_ERR_SIGNAL_EN_MASK |
                                INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_MASK;

    irq_enable((unsigned int)ctx->irqn);

    return I3C_OK;
}

/**
 * \brief   Prepares the target to transmit data for a controller read.
 *
 * \details Sets up the target TX buffer, configures FIFO thresholds, and
 *          enables TX interrupts so data can be sent when the controller
 *          initiates a read operation.
 *
 * \param   id    I3C instance ID.
 * \param   buf   Transmit data buffer.
 * \param   size  Number of bytes to transmit.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_target_prep_controller_read(i3c_instance_en id,
                                              uint8_t *buf,
                                              uint32_t size)
{
    i3c_ctx_t *   ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t      size_dwords;
    uint8_t       tx_threshold;
    uint8_t       tx_threshold_encoded;

    /* Parameter validation */
    if (!ctx || ctx->mode != I3C_MODE_TARGET || !buf || size == 0u ||
        size > I3C_MAX_TRANSFER_SIZE_BYTES) {
        return I3C_ERROR_PARAMETER;
    }

    if (ctx->xfer_active) {
        return I3C_ERROR_BUSY;
    }

    base = ctx->base;
    if (i3c_is_transfer_halted(base, I3C_TARGET_TRANSFER_STATE_HALTED)) {
        return I3C_ERROR_BUSY;
    }

    i3c_prepare_irq_transfer(ctx, RESET_CTRL__TX_FIFO_RST_MASK |
                                  RESET_CTRL__RESP_QUEUE_RST_MASK |
                                  RESET_CTRL__CMD_QUEUE_RST_MASK);

    ctx->dir         = I3C_TRANSFER_WRITE;
    ctx->xfer_active = true;
    ctx->tx_buf      = NULL;
    ctx->tx_len      = ctx->tx_idx = 0u;
    ctx->tx_chain_ptr = (uint8_t *)buf;
    ctx->tx_chain_remaining = size;

    ctx->rx_buf = NULL;
    ctx->rx_len = ctx->rx_idx = 0u;

    size_dwords = (size + I3C_WORD_ALIGN_OFFSET) / I3C_BYTES_PER_FIFO_ENTRY;
    tx_threshold = (size_dwords <= 1u) ? I3C_VALID_THRESHOLD_1 : I3C_VALID_THRESHOLD_4;
    tx_threshold_encoded = i3c_encode_buffer_threshold(tx_threshold);

    SET_REG_FIELD(I3C_DATA_BUFFER_THLD_CTRL(base),
                DATA_BUFFER_THLD_CTRL__TX_START_THLD_POS,
                DATA_BUFFER_THLD_CTRL__TX_START_THLD_WIDTH,
                tx_threshold_encoded);
    SET_REG_FIELD(I3C_DATA_BUFFER_THLD_CTRL(base),
                DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_POS,
                DATA_BUFFER_THLD_CTRL__TX_EMPTY_BUF_THLD_WIDTH,
                tx_threshold_encoded);

    /* Queue and preload first chunk. */
    if (i3c_target_queue_write_chunk(id) != I3C_OK) {
        ctx->xfer_active = false;
        ctx->tx_buf = NULL; ctx->tx_len = ctx->tx_idx = 0u;
        ctx->tx_chain_ptr = NULL; ctx->tx_chain_remaining = 0u;
        return I3C_ERROR_TRANSFER;
    }

    I3C_INTR_STATUS_EN(base) |= INTR_STATUS_EN__TX_THLD_STS_EN_MASK |
                                INTR_STATUS_EN__READ_REQ_RECV_STS_EN_MASK |
                                INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_MASK |
                                INTR_STATUS_EN__RESP_READY_STS_EN_MASK;
    I3C_INTR_SIGNAL_EN(base) |= INTR_SIGNAL_EN__TX_THLD_SIGNAL_EN_MASK |
                                INTR_SIGNAL_EN__READ_REQ_RECV_SIGNAL_EN_MASK |
                                INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_MASK |
                                INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_MASK;

    irq_enable((unsigned int)ctx->irqn);

    return I3C_OK;
}

/**
 * \brief   Prepares the target to receive data from a controller write.
 *
 * \details Configures the target RX buffer, FIFO thresholds, and RX interrupts
 *          so incoming write data from the controller can be received.
 *
 * \param   id    I3C instance ID.
 * \param   buf   Receive data buffer.
 * \param   size  Number of bytes expected from the controller.
 *
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_target_prep_controller_write(i3c_instance_en id,
                                               uint8_t *buf,
                                               uint32_t size)
{
    i3c_ctx_t *   ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;

    /* Parameter validation */
    if (!ctx || ctx->mode != I3C_MODE_TARGET || !buf || size == 0u ||
        size > I3C_MAX_TRANSFER_SIZE_BYTES) {
        return I3C_ERROR_PARAMETER;
    }

    if (ctx->xfer_active) {
        return I3C_ERROR_BUSY;
    }

    base = ctx->base;
    if (i3c_is_transfer_halted(base, I3C_TARGET_TRANSFER_STATE_HALTED)) {
        return I3C_ERROR_BUSY;
    }

    i3c_prepare_irq_transfer(ctx, RESET_CTRL__RX_FIFO_RST_MASK |
                                  RESET_CTRL__RESP_QUEUE_RST_MASK |
                                  RESET_CTRL__CMD_QUEUE_RST_MASK);

    ctx->dir         = I3C_TRANSFER_READ;   /* Target reads */
    ctx->xfer_active = true;
    ctx->rx_buf      = (uint32_t *)buf;
    ctx->rx_len      = size;
    ctx->rx_idx      = 0u;

    ctx->tx_buf = NULL;
    ctx->tx_len = ctx->tx_idx = 0u;
    ctx->tx_chain_ptr = NULL; ctx->tx_chain_remaining = 0u;

    SET_REG_FIELD(I3C_DATA_BUFFER_THLD_CTRL(base),
                  DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_POS,
                  DATA_BUFFER_THLD_CTRL__RX_BUF_THLD_WIDTH,
                  i3c_encode_buffer_threshold(I3C_VALID_THRESHOLD_4));

    i3c_queue_target_transfer_cmd(base, I3C_RESP_TARGET_RX_TID, i3c_get_transfer_chunk_len(size));

    I3C_INTR_STATUS_EN(base) |= INTR_STATUS_EN__RX_THLD_STS_EN_MASK |
                                INTR_STATUS_EN__TRANSFER_ABORT_STS_EN_MASK |
                                INTR_STATUS_EN__RESP_READY_STS_EN_MASK;
    I3C_INTR_SIGNAL_EN(base) |= INTR_SIGNAL_EN__RX_THLD_SIGNAL_EN_MASK |
                                INTR_SIGNAL_EN__TRANSFER_ABORT_SIGNAL_EN_MASK |
                                INTR_SIGNAL_EN__RESP_READY_SIGNAL_EN_MASK;

    irq_enable((unsigned int)ctx->irqn);

    return I3C_OK;
}

/**
 * \brief Enable or disable In-Band Interrupt for selected target device
 *
 * Uses the currently selected target device (set via set_target_device APIs).
 * Configures IBI queue threshold and sends ENEC/DISEC CCC to the target.
 *
 * \param id I3C controller instance
 * \param ibi_cfg IBI configuration (enable/disable)
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_enable_ibi(i3c_instance_en id,
                                        i3c_ibi_config_t *ibi_cfg)
{
    i3c_ctx_t     *ctx = get_i3c_ctx(id);
    I3C_REG_Type  *base;
    i3c_dat_entry_t dat_entry;
    i3c_dat_t      dat_raw_entry;
    uint8_t        dat_index, ccc_arg;
    uint32_t       queue_thld;
    i3c_status_en  rc;
    volatile uint32_t *dat_base;

    if (!ctx || !ibi_cfg || ctx->mode != I3C_MODE_CONTROLLER) {
        return I3C_ERROR_PARAMETER;
    }

    if (ctx->xfer_active) {
        return I3C_ERROR_BUSY;
    }

    base      = ctx->base;
    dat_index = ctx->current_xfer.dat_index;
    if ((dat_index >= ctx->device_count) ||
        (dat_index >= i3c_get_dat_capacity(ctx))) {
        return I3C_ERROR_PARAMETER;
    }

    if (!(I3C_DEVICE_CTRL(base) & DEVICE_CTRL__ENABLE_MASK)) {
        return I3C_ERROR;
    }

    if (ibi_cfg->is_ibi_with_data &&
        !(ctx->device_char_table[dat_index].dct.bcr &
          (1U << I3C_BCR_IBI_PAYLOAD_CAPABLE_BIT))) {
        return I3C_ERROR_HW_INCAPABLE;
    }

    dat_entry = ctx->device_addr_table[dat_index];
    dat_entry.accept_ibi = !ibi_cfg->set_reject;
    dat_entry.ibi_has_payload = ibi_cfg->is_ibi_with_data;
    i3c_pack_dat_entry(&dat_entry, &dat_raw_entry);
    dat_base = (volatile uint32_t *)&I3C_DEV_ADDR_TABLE1_LOC1(base);
    dat_base[dat_index] = dat_raw_entry.raw;
    ctx->device_addr_table[dat_index] = dat_entry;

    ccc_arg = I3C_CCC_XXEC_INT_BIT;
    rc = i3c_controller_send_ccc(id,
                                 ibi_cfg->set_reject ? I3C_CCC_DISEC_D : I3C_CCC_ENEC_D,
                                 I3C_CCC_DIRECT,
                                 dat_index,
                                 &ccc_arg, sizeof(ccc_arg),
                                 NULL, 0u, NULL);
    if (rc != I3C_OK) {
        return rc;
    }

    if (!ibi_cfg->set_reject) {
        queue_thld  = I3C_QUEUE_THLD_CTRL(base);
        queue_thld &= ~QUEUE_THLD_CTRL__IBI_STATUS_THLD_MASK;
        queue_thld |= (1U << QUEUE_THLD_CTRL__IBI_STATUS_THLD_POS);
        I3C_QUEUE_THLD_CTRL(base) = queue_thld;

        I3C_INTR_STATUS_EN(base) |= INTR_STATUS_EN__IBI_THLD_STS_EN_MASK;
        I3C_INTR_SIGNAL_EN(base) |= INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_MASK;
        irq_enable((unsigned int)ctx->irqn);
    } else {
        I3C_INTR_STATUS(base) = INTR_STATUS__IBI_THLD_STS_MASK;
        I3C_INTR_STATUS_EN(base) &= ~INTR_STATUS_EN__IBI_THLD_STS_EN_MASK;
        I3C_INTR_SIGNAL_EN(base) &= ~INTR_SIGNAL_EN__IBI_THLD_SIGNAL_EN_MASK;
        ctx->ibi_len = 0u;
    }

    return I3C_OK;
}

/**
 * \brief Read In-Band Interrupt data from IBI queue
 *
 * Reads IBI payload data from the hardware IBI queue.
 * The payload length is cached in the context for subsequent queries.
 *
 * \param id I3C controller instance
 * \param buffer Buffer to store IBI payload data
 * \param data_length Pointer to store the actual data length received
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_read_ibi_data(i3c_instance_en id, uint8_t *buffer,
                                           uint16_t *data_length)
{
    i3c_ctx_t    *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t      idx = 0u;
    uint16_t      max_len;
    uint32_t      ibi_sts_count;

    if (!ctx || !buffer || !data_length) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    max_len = ((*data_length == 0u) || (*data_length > sizeof(ctx->ibi_buf))) ?
              sizeof(ctx->ibi_buf) : *data_length;

    /* No pending IBI status */
    ibi_sts_count = (I3C_QUEUE_STATUS_LEVEL(base) &
                     QUEUE_STATUS_LEVEL__IBI_STS_CNT_MASK) >>
                     QUEUE_STATUS_LEVEL__IBI_STS_CNT_POS;
    if (ibi_sts_count == 0u) {
        return I3C_ERROR_NO_DATA;
    }

    /* Drain all IBI entries */
    while (ibi_sts_count-- > 0u) {

        i3c_ibi_queue_data_t ibi;
        uint8_t payload_len;

        ibi.raw = I3C_IBI_QUEUE_PORT(base);
        payload_len = ibi.ibi_status.dl;
        /* Drain payload if present */
        while (payload_len > 0) {
            uint32_t word = I3C_IBI_QUEUE_PORT(base);
            uint8_t  copy = (payload_len > I3C_BYTES_PER_FIFO_ENTRY) ?
                            I3C_BYTES_PER_FIFO_ENTRY : payload_len;
            uint32_t avail = (idx < sizeof(ctx->ibi_buf)) ? (sizeof(ctx->ibi_buf) - idx) : 0u;
            uint32_t to_store = (copy < avail) ? copy : avail;
            if (to_store > 0u) {
                i3c_copy_word_to_bytes(&ctx->ibi_buf[idx], word, to_store);
                idx += to_store;
            }
            payload_len -= copy;
        }
    }

    ctx->ibi_len = idx;
    if (ctx->ibi_len > max_len) {
        ctx->ibi_len = max_len;
    }

    if (ctx->ibi_len > 0u) {
        memcpy(buffer, ctx->ibi_buf, ctx->ibi_len);
    }
    *data_length = (uint16_t)ctx->ibi_len;

    return I3C_OK;
}

/**
 * \brief Configure Hot-Join capability on the I3C bus
 *
 * Configures the controller to accept or reject Hot-Join requests
 * and sends broadcast ENEC/DISEC CCC to all targets on the bus.
 *
 * \param id I3C controller instance
 * \param enable_hot_join True to enable Hot-Join, false to disable
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_config_hot_join(i3c_instance_en id,
                                             bool enable_hot_join)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    if (!ctx || ctx->mode != I3C_MODE_CONTROLLER) {
        return I3C_ERROR_PARAMETER;
    }

    I3C_REG_Type *base = ctx->base;
    uint8_t ccc_arg = I3C_CCC_XXEC_HJ_BIT;

    SET_REG_FIELD(I3C_DEVICE_CTRL(base),
                  DEVICE_CTRL__HOT_JOIN_CTRL_POS,
                  DEVICE_CTRL__HOT_JOIN_CTRL_WIDTH,
                  enable_hot_join ? 0u : 1u);

    return i3c_controller_send_ccc(id,
                                   enable_hot_join ? I3C_CCC_ENEC : I3C_CCC_DISEC,
                                   I3C_CCC_BROADCAST,
                                   -1,
                                   &ccc_arg, sizeof(ccc_arg),
                                   NULL, 0u, NULL);
}

/**
 * \brief Process pending Hot-Join requests
 *
 * Performs Dynamic Address Assignment for devices that have
 * issued Hot-Join requests. Temporarily disables Hot-Join
 * during the assignment process to prevent re-entry.
 *
 * \param id I3C controller instance
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_process_hot_join_req(i3c_instance_en id)
{
    i3c_ctx_t *ctx;
    I3C_REG_Type *base;
    i3c_status_en rc;
    i3c_dat_entry_t dat_entry;
    i3c_dat_t dat_raw_entry;
    i3c_ibi_queue_data_t ibi_entry;
    bool hot_join_was_enabled;
    uint8_t devices_remaining, dat_capacity, dynamic_addr;
    uint8_t ccc_buf[I3C_ENTDAA_RESPONSE_BUFFER_SIZE];
    uint32_t ibi_sts_count;
    uint8_t dat_index, prev_dat_index;
    i3c_xfer_speed_en prev_xfer_speed;
    i3c_device_config_t cfg;
    bool use_setdasa = false;
    bool auto_dynamic_addr = false;

    ctx = get_i3c_ctx(id);
    if (!ctx || ctx->mode != I3C_MODE_CONTROLLER) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    prev_dat_index = ctx->current_xfer.dat_index;
    prev_xfer_speed = ctx->current_xfer.xfer_speed;

    if (ctx->hj_requested_count == 0u) {
        ibi_sts_count = (I3C_QUEUE_STATUS_LEVEL(base) &
                        QUEUE_STATUS_LEVEL__IBI_STS_CNT_MASK) >>
                        QUEUE_STATUS_LEVEL__IBI_STS_CNT_POS;

        while (ibi_sts_count-- > 0u) {
            ibi_entry.raw = I3C_IBI_QUEUE_PORT(base);
            if (ibi_entry.ibi_status.ibi_id == I3C_IBI_QUEUE_STATUS_IBI_ID_HJ) {
                if (ctx->hj_requested_count < UINT8_MAX) {
                    ctx->hj_requested_count++;
                }
                i3c_dispatch_event(ctx, id, I3C_EVENT_IBI_HJ_REQ_RECEIVED);
            }
            while (ibi_entry.ibi_status.dl > 0u) {
                (void)I3C_IBI_QUEUE_PORT(base);
                ibi_entry.ibi_status.dl = (ibi_entry.ibi_status.dl > I3C_BYTES_PER_FIFO_ENTRY) ?
                                           (ibi_entry.ibi_status.dl - I3C_BYTES_PER_FIFO_ENTRY) :
                                           0u;
            }
        }
    }

    if (ctx->hj_requested_count == 0u) {
        return I3C_ERROR_NO_DATA;
    }

    dat_capacity = i3c_get_dat_capacity(ctx);
    hot_join_was_enabled = !(I3C_DEVICE_CTRL(base) & DEVICE_CTRL__HOT_JOIN_CTRL_MASK);
    devices_remaining = ctx->hj_requested_count;
    if ((uint16_t)ctx->device_count + (uint16_t)devices_remaining > (uint16_t)dat_capacity) {
        return I3C_ERROR_PARAMETER;
    }
    rc = i3c_controller_config_hot_join(id, false);
    if (rc != I3C_OK) {
        return rc;
    }
    if (ctx->next_dynamic_addr < I3C_DYNAMIC_ADDRESS_RANGE_MIN) {
        ctx->next_dynamic_addr = I3C_DYNAMIC_ADDRESS_RANGE_MIN;
    }
    while (devices_remaining > 0u) {
        if (ctx->next_dynamic_addr > I3C_DYNAMIC_ADDRESS_RANGE_MAX) {
            rc = I3C_ERROR_PARAMETER;
            break;
        }

        dynamic_addr = ctx->next_dynamic_addr++;

        memset(&cfg, 0, sizeof(cfg));
        cfg.device_type = I3C_TARGET_TYPE_I3C;
        cfg.nack_retry_count = I3C_DEFAULT_DEV_NACK_RETRY_COUNT;
        cfg.accept_ibi = true;
        cfg.dynamic_address = dynamic_addr;

        dat_index = ctx->device_count;
        rc = i3c_daa_build_entry(ctx, &cfg, false, &dat_entry,
                                 &use_setdasa, &auto_dynamic_addr);
        if (rc != I3C_OK) {
            break;
        }
        (void)use_setdasa;
        (void)auto_dynamic_addr;

        i3c_daa_program_dat(base, &dat_entry, dat_index);
        ctx->device_addr_table[dat_index] = dat_entry;

        rc = i3c_send_ccc_address_assignment(id, I3C_CCC_ENTDAA,
                                             dat_index,
                                             1u,
                                             ccc_buf);
        if (rc != I3C_OK) {
            ctx->next_dynamic_addr--;
            break;
        }

        ctx->device_count = (uint8_t)(dat_index + 1u);
        rc = i3c_controller_set_target_device_by_dynamic_addr(id, dynamic_addr,
                                                               I3C_SPEED_SDR0_FM);
        if (rc != I3C_OK) {
            ctx->device_count = dat_index;
            break;
        }

        rc = i3c_daa_read_device_info(id, ctx, dat_index, ccc_buf);
        if (rc != I3C_OK) {
            break;
        }

        rc = I3C_OK;

        ctx->device_count = (uint8_t)(dat_index + 1u);
        ctx->hj_requested_count--;
        devices_remaining--;
    }

    i3c_controller_config_hot_join(id, hot_join_was_enabled);
    ctx->current_xfer.dat_index = prev_dat_index;
    ctx->current_xfer.xfer_speed = prev_xfer_speed;

    return rc;
}

/**
 * \brief Process pending Hot-Join requests and return newly enumerated devices
 *
 * \param id I3C controller instance
 * \param discovered_devices Optional output array for newly discovered devices
 * \param discovered_count Input array capacity, output number of devices discovered
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_controller_process_hot_join_and_enumerate(i3c_instance_en id,
                                                            i3c_device_t *discovered_devices,
                                                            uint8_t *discovered_count)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    i3c_status_en rc;
    uint8_t prev_device_count;
    uint8_t new_device_count;
    uint8_t copy_capacity = 0u;
    uint8_t copy_count;
    uint8_t i;

    if (!ctx || (ctx->mode != I3C_MODE_CONTROLLER) ||
        (discovered_devices && !discovered_count)) {
        return I3C_ERROR_PARAMETER;
    }

    prev_device_count = ctx->device_count;
    if (discovered_count) {
        copy_capacity = *discovered_count;
        *discovered_count = 0u;
    }

    rc = i3c_controller_process_hot_join_req(id);
    if (rc != I3C_OK) {
        return rc;
    }

    new_device_count = (ctx->device_count >= prev_device_count) ?
                       (uint8_t)(ctx->device_count - prev_device_count) : 0u;
    if (discovered_count) {
        *discovered_count = new_device_count;
    }

    if (!discovered_devices || (new_device_count == 0u)) {
        return I3C_OK;
    }

    copy_count = (new_device_count < copy_capacity) ? new_device_count : copy_capacity;
    for (i = 0u; i < copy_count; i++) {
        i3c_fill_device_descriptor(ctx, (uint8_t)(prev_device_count + i), &discovered_devices[i]);
    }

    return I3C_OK;
}

/**
 * \brief Raise In-Band Interrupt (IBI) with SIR payload from target device
 *
 * Issues a Slave Interrupt Request (SIR) to the I3C controller with optional payload.
 * The first byte is sent as Mandatory Data Byte (MDB), remaining bytes (up to 4) are
 * sent as optional payload. Controller must have previously enabled IBI via ENEC CCC.
 *
 * \param id I3C instance identifier
 * \param xfer SIR configuration containing:
 *             - buf: Payload buffer (byte[0] = MDB, byte[1-4] = optional data)
 *             - size: Payload size (0-5 bytes, 0 = no payload, 1 = MDB only)
 * \return  Status code indicating success or the reason for failure.
 *
 * \note Only valid in target mode
 * \note Maximum payload is 5 bytes (1 MDB + 4 optional)
 * \note Controller must have sent ENEC CCC to enable IBI
 * \note Payload size is automatically clamped to maximum if exceeded
 */
i3c_status_en i3c_target_raise_ibi_sir(i3c_instance_en id,
                                       i3c_sir_config_t *xfer)
{
    i3c_ctx_t    *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t      reg;
    uint8_t       mdb = 0;
    uint32_t      payload = 0;
    uint8_t       payload_len = 0;

    if (!ctx || ctx->mode != I3C_MODE_TARGET) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    if (!((I3C_HW_CAPABILITY(base) & HW_CAPABILITY__SLV_IBI_CAP_MASK) >>
          HW_CAPABILITY__SLV_IBI_CAP_POS)) {
        return I3C_ERROR_HW_INCAPABLE;
    }

    /* SIR requires a valid dynamic address (post DAA/SETDASA). */
    if (!(I3C_DEVICE_ADDR(base) & DEVICE_ADDR__DYNAMIC_ADDR_VALID_MASK)) {
        return I3C_ERROR_IBI_NOT_ATTEMPTED;
    }

    if (!(I3C_SLV_EVENT_STATUS(base) & SLV_EVENT_STATUS__SIR_EN_MASK)) {
        return I3C_ERROR_IBI_NOT_ATTEMPTED;
    }

    if (I3C_SLV_INTR_REQ(base) & SLV_INTR_REQ__SIR_MASK) {
        return I3C_ERROR_BUSY;
    }

    if (xfer && (xfer->size > 0u) && !xfer->buf) {
        return I3C_ERROR_PARAMETER;
    }

    /* Start a fresh SIR transaction: clear stale update latch. */
    ctx->ibi_updated = false;
    I3C_INTR_STATUS(base) = INTR_STATUS__IBI_UPDATED_STS_MASK;

    /* Payload present? */
    if (xfer && xfer->size > 0) {

        payload_len = (xfer->size > I3C_MAX_SIR_PAYLOAD_SIZE) ?
                       I3C_MAX_SIR_PAYLOAD_SIZE : xfer->size;

        mdb = xfer->buf[0];

        for (uint8_t i = 1; i < payload_len; i++) {
            payload |= ((uint32_t)xfer->buf[i]) << ((i - 1) * 8);
        }

        if (payload_len > 1) {
            I3C_SLV_SIR_DATA(base) = payload;
        }
    }

    reg  = I3C_SLV_INTR_REQ(base);
    reg &= ~(SLV_INTR_REQ__MDB_MASK |
             SLV_INTR_REQ__SIR_DATA_LENGTH_MASK |
             SLV_INTR_REQ__SIR_CTRL_MASK);

    reg |= SLV_INTR_REQ__SIR_CTRL_SET(0);
    reg |= SLV_INTR_REQ__MDB_SET(mdb);
    reg |= SLV_INTR_REQ__SIR_DATA_LENGTH_SET(
                (payload_len > 0) ? (payload_len - 1) : 0);

    I3C_SLV_INTR_REQ(base) = reg;
    I3C_SLV_INTR_REQ(base) |= SLV_INTR_REQ__SIR_MASK;

    return I3C_OK;
}

/**
 * \brief Raise Master Request (MR) from target mode
 *
 * Asserts SLV_INTR_REQ.MR to request bus ownership from the active controller.
 * The request outcome is reported through IBI_UPDATED, and can be read using
 * \ref i3c_target_get_master_request_response.
 *
 * \param id I3C instance identifier
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_target_raise_master_request(i3c_instance_en id)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t reg;

    if (!ctx || ctx->mode != I3C_MODE_TARGET) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    if (!((I3C_HW_CAPABILITY(base) & HW_CAPABILITY__SLV_IBI_CAP_MASK) >>
          HW_CAPABILITY__SLV_IBI_CAP_POS)) {
        return I3C_ERROR_HW_INCAPABLE;
    }

    if (!(I3C_SLV_EVENT_STATUS(base) & SLV_EVENT_STATUS__MR_EN_MASK)) {
        return I3C_ERROR_IBI_NOT_ATTEMPTED;
    }

    reg = I3C_SLV_INTR_REQ(base);
    if ((reg & SLV_INTR_REQ__MR_MASK) || (reg & SLV_INTR_REQ__SIR_MASK)) {
        return I3C_ERROR_BUSY;
    }

    /* Start a fresh MR transaction: clear stale update latches. */
    ctx->ibi_updated = false;
    ctx->mr_busowner_updated = false;
    I3C_INTR_STATUS(base) = INTR_STATUS__IBI_UPDATED_STS_MASK |
                            INTR_STATUS__BUSOWNER_UPDATED_STS_MASK;

    I3C_SLV_INTR_REQ(base) = reg | SLV_INTR_REQ__MR_MASK;
    return I3C_OK;
}

/**
 * \brief Get IBI/SIR response status from controller
 *
 * Retrieves the controller's response to a previously issued IBI/SIR request.
 * Should be called after i3c_target_raise_ibi_sir() to check if controller
 * accepted, rejected, or early-terminated the interrupt request.
 *
 * \param id I3C instance identifier
 * \return  Status code indicating success or the reason for failure.
 *
 * \note Only valid in target mode
 * \note Works with either ISR-updated context or direct status polling
 * \note Clears ibi_updated flag on successful read
 */
i3c_status_en i3c_target_get_ibi_sir_response(i3c_instance_en id)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t intr_status;
    uint32_t reg;
    uint8_t sir_ctrl;
    i3c_status_en rc;

    if (!ctx || ctx->mode != I3C_MODE_TARGET) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    intr_status = I3C_INTR_STATUS(base);
    if (intr_status & INTR_STATUS__IBI_UPDATED_STS_MASK) {
        ctx->ibi_updated = true;
        I3C_INTR_STATUS(base) = INTR_STATUS__IBI_UPDATED_STS_MASK;
    }

    if (!ctx->ibi_updated) {
        return I3C_ERROR_NO_DATA;
    }

    reg = I3C_SLV_INTR_REQ(base);
    sir_ctrl = (uint8_t)((reg & SLV_INTR_REQ__SIR_CTRL_MASK) >>
                         SLV_INTR_REQ__SIR_CTRL_POS);

    switch (sir_ctrl) {
        case I3C_IBI_STS_ACCEPTED:
            rc = I3C_OK;
            break;
        case I3C_IBI_STS_NOT_ATTEMPTED:
            rc = I3C_ERROR_IBI_NOT_ATTEMPTED;
            break;
        case I3C_IBI_STS_EARLY_TERMINATE:
            rc = I3C_ERROR_IBI_EARLY_TERMINATE;
            break;
        default:
            rc = I3C_ERROR;
            break;
    }

    ctx->ibi_updated = false;
    ctx->xfer_active = false;
    return rc;
}

/**
 * \brief Get MR response status from controller
 *
 * Retrieves controller response for the previously raised Master Request (MR).
 * Uses the same hardware response status semantics as SIR/IBI response.
 *
 * \param id I3C instance identifier
 * \return  Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_target_get_master_request_response(i3c_instance_en id)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    I3C_REG_Type *base;
    uint32_t intr_status;
    uint32_t reg;
    uint8_t sir_ctrl;
    i3c_status_en rc;

    if (!ctx || ctx->mode != I3C_MODE_TARGET) {
        return I3C_ERROR_PARAMETER;
    }

    base = ctx->base;
    reg = I3C_SLV_INTR_REQ(base);
    sir_ctrl = (uint8_t)((reg & SLV_INTR_REQ__SIR_CTRL_MASK) >>
                         SLV_INTR_REQ__SIR_CTRL_POS);
    if (reg & SLV_INTR_REQ__MR_MASK) {
        return I3C_ERROR_NO_DATA;
    }

    intr_status = I3C_INTR_STATUS(base);
    if (intr_status & INTR_STATUS__IBI_UPDATED_STS_MASK) {
        ctx->ibi_updated = true;
    }
    if (intr_status & INTR_STATUS__BUSOWNER_UPDATED_STS_MASK) {
        ctx->ibi_updated = true;
        ctx->mr_busowner_updated = true;
    }

    if (intr_status & (INTR_STATUS__IBI_UPDATED_STS_MASK |
                       INTR_STATUS__BUSOWNER_UPDATED_STS_MASK)) {
        I3C_INTR_STATUS(base) = intr_status &
                                (INTR_STATUS__IBI_UPDATED_STS_MASK |
                                 INTR_STATUS__BUSOWNER_UPDATED_STS_MASK);
    }

    if (!ctx->ibi_updated) {
        return I3C_ERROR_NO_DATA;
    }

    switch (sir_ctrl) {
        case I3C_IBI_STS_ACCEPTED:
            if (!ctx->mr_busowner_updated) {
                return I3C_ERROR_NO_DATA;
            }
            rc = I3C_OK;
            break;
        case I3C_IBI_STS_NOT_ATTEMPTED:
            rc = I3C_ERROR_IBI_NOT_ATTEMPTED;
            break;
        case I3C_IBI_STS_EARLY_TERMINATE:
            rc = I3C_ERROR_IBI_EARLY_TERMINATE;
            break;
        default:
            rc = I3C_ERROR;
            break;
    }

    ctx->ibi_updated = false;
    ctx->mr_busowner_updated = false;
    ctx->xfer_active = false;
    return rc;
}

/**
 * \brief Configure Hot-Join capability in target mode
 *
 * Enables or disables Hot-Join capability for an I3C target device.
 * When enabling, invalidates dynamic address and keeps adaptive mode as
 * previously configured by i3c_target_set_config().
 *
 * \param id I3C target instance
 * \param enable True to enable Hot-Join, false to disable
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en i3c_target_config_hot_join(i3c_instance_en id, bool enable)
{
    i3c_ctx_t *ctx = get_i3c_ctx(id);
    if (!ctx || ctx->mode != I3C_MODE_TARGET) {
        return I3C_ERROR_PARAMETER;
    }

    I3C_REG_Type *base = ctx->base;
    if (!((I3C_HW_CAPABILITY(base) & HW_CAPABILITY__SLV_HJ_CAP_MASK) >>
          HW_CAPABILITY__SLV_HJ_CAP_POS)) {
        return I3C_ERROR_HW_INCAPABLE;
    }

    I3C_SLV_EVENT_STATUS(base) &= ~SLV_EVENT_STATUS__HJ_EN_MASK;
    if (enable) {
        I3C_DEVICE_ADDR(base) &= ~DEVICE_ADDR__DYNAMIC_ADDR_VALID_MASK;
        I3C_SLV_EVENT_STATUS(base) |= SLV_EVENT_STATUS__HJ_EN_MASK;
    }

    return I3C_OK;
}
