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


/***************************************************************************//**
* \defgroup group_uart_driver UART
* \addtogroup group_uart_driver
* \{
* Driver API for Synaptics UART peripheral.
*
* The UART (Universal Asynchronous Receiver/Transmitter) protocol is a serial
* communication protocol that allows full-duplex data exchange.
*
* Features:
* * Support for 5 to 8 data bits
* * Configurable parity and stop bits
* * Flow control support
* * Interrupt-based and blocking/non-blocking communication APIs
* * RX FIFOs and TX FIFOs
*
* \note
* UART APIs are divided into two categories:
*
* - **High-level APIs**: These offer buffered I/O, interrupt-driven transfer,
*   and automatic flow control. They are ideal for general application-layer use.
*
* - **Low-level APIs**: These directly access hardware registers and offer
*   minimal abstraction. Ideal for bootloaders, custom protocol stacks,
*   or performance-critical operations.
*
* \warning
* Mixing high-level and low-level UART APIs in the same application is not
* supported. Each operates with different assumptions about interrupt handling,
* register state, and buffering. Using both on the same UART instance can lead to
* data loss, missed interrupts, and corrupted driver state. Choose one model per
* UART instance based on your use case.
*
********************************************************************************
* \section group_uart_configuration Configuration Considerations
********************************************************************************
* To initialize and use the UART driver:
* - Populate the ::uart_config_t structure with desired configuration.
* - Call ::uart_init followed by ::uart_set_configuration.
* - Use transmit and receive functions for data exchange.
*
* \subsection snippet_uart_pinmux_config PINMUX Configuration for UART
* \snippet snippets/uart_snippet.c UART_PINMUX_CONFIG
* \subsubsection snippets_gen_level General Functions.
* \subsubsection uart_init
* Initializes the UART hardware and internal driver structures for the specified UART instance.
* \snippet snippets/uart_snippet.c UART_INIT
*
* \subsubsection uart_deinit
* Deinitializes the UART hardware and releases any resources held by the driver
* for the specified UART instance.
* \snippet snippets/uart_snippet.c UART_DEINIT
*
* \subsubsection uart_set_config
* Sets the UART hardware configuration for the specified UART instance, including data bits,
* stop bits, parity, flow control, and baud rate. Programs the UART registers accordingly and
* returns the actual baud rate achieved.
* \snippet snippets/uart_snippet.c UART_SET_CONFIG
*
*
* \subsection snippet_high_level High-level Functions.
* \subsubsection uart_put_non_blocking
* Initiates a non-blocking transmit operation over UART for the specified instance.
* Data is written to the UART transmit FIFO and the function returns immediately.
* Completion is handled via callback.
* \snippet snippets/uart_snippet.c UART_PUT_NON_BLOCKING
* \subsubsection uart_get_non_blocking
* Initiates a non-blocking receive operation over UART for the specified instance.
* Attempts to read data from the UART receive FIFO into the provided buffer and
* returns immediately with the number of bytes received so far.
* \snippet snippets/uart_snippet.c UART_GET_NON_BLOCKING
*
* \subsection snippet_low_level Low-level Functions.
* \subsubsection uart_put_blocking
* Performs a blocking transmit operation over UART for the specified instance.
* Sends data from the provided buffer and blocks until all bytes are transmitted
* or the timeout occurs.
* \snippet snippets/uart_snippet.c UART_PUT_BLOCKING
* \subsubsection uart_get_blocking
* Performs a blocking receive operation over UART for the specified instance.
* Waits for the specified number of bytes to be received or until the timeout expires.
* \snippet snippets/uart_snippet.c UART_GET_BLOCKING
*

********************************************************************************
* \defgroup group_uart_enums Enumerated Types
* \defgroup group_uart_data_structures Data Structures
* \defgroup group_uart_functions Functions
*   \{
*     \defgroup group_uart_general_functions General
*     \defgroup group_uart_high_level_functions High Level
*     \defgroup group_uart_low_level_functions Low Level
*   \}
*/

#ifndef _UART_H_
#define _UART_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                               Include files
*******************************************************************************/

#include <stdint.h>
#include <stdbool.h>
#include "clk.h"
#include "syna_device.h"
#include "uart_registers.h"
#ifdef CONFIG_SERVICE_PM_ENABLED
#include "pm_runtime.h"
#endif

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/

/**
 * \addtogroup group_uart_enums
 * \{
 * \brief Enumerated types for UART driver
 */

/**
 * \brief UART driver status and error codes.
 *
 * This enumeration defines various return and error codes used by
 * the UART driver to indicate operation success, failure, and specific error conditions.
 */
typedef enum
{
    UART_OK,                           /**< Operation succeeded */
    UART_ERROR,                        /**< Unspecified error */
    UART_ERROR_BUSY,                   /**< Driver is busy */
    UART_ERROR_TIMEOUT,                /**< Timeout occurred */
    UART_ERROR_UNSUPPORTED,            /**< Operation not supported */
    UART_ERROR_PARAMETER,              /**< Parameter error */
    UART_ERROR_TX_UNDERFLOW,           /**< Transmit data underflow detected */
    UART_ERROR_RX_OVERFLOW,            /**< Receive data overflow detected */
    UART_ERROR_RX_BREAK_DETECTED,      /**< Break detected on receive */
    UART_ERROR_BAUDRATE,               /**< Baudrate is not supported with current clock source */
    UART_ERROR_NOT_INITIALIZED,        /**< Device instance was not initialized */
    UART_ERROR_RX_BUSY,                /**< Receiver busy error */
    UART_ERROR_TX_BUSY,                /**< Transmitter busy error */
    UART_ERROR_TX_TIMEOUT,             /**< Transmitter timeout error */
    UART_ERROR_RX_TIMEOUT,             /**< Receiver timeout error */
    UART_ERROR_FRAMING,                /**< UART framing error */
    UART_ERROR_PARITY,                 /**< Specified parity not supported */
    UART_ERROR_DATA_BITS,              /**< Specified number of data bits not supported */
    UART_ERROR_STOP_BITS,              /**< Specified number of stop bits not supported */
    UART_ERROR_INSTANCE,               /**< UART instance is not valid */
    UART_ERROR_FLOW_CONTROL,           /**< Specified flow control not supported */
    UART_ERROR_INTERRUPT_MODE,         /**< Interrupt mode not supported */
    UART_ERROR_SUSPENDED               /**< Driver is suspended (low-power state) */
} uart_status_en;

/**
 * \brief UART driver hardware and software events.
 *
 * This enumeration defines various events that can be passed to
 * the UART callback function to indicate status changes or errors.
 */
typedef enum
{
    UART_SUCCESS,                /**< TX/RX successfully completed */
    UART_RX_TIMEOUT,             /**< Receive character timeout */
    UART_BUSY,                   /**< Illegal operation while device is busy */
    UART_TX_DATA_NOT_READY,      /**< Tx FIFO interrupt occurred but data below level bit */
    UART_RX_DATA_NOT_READY,      /**< Rx FIFO interrupt occurred but data ready bit */
    UART_RX_BREAK,               /**< Break detected on receive */
    UART_RX_FRAMING_ERROR,       /**< Framing error detected on receive */
    UART_RX_PARITY_ERROR,        /**< Parity error detected on receive */
    UART_RX_OVERRUN_ERROR,       /**< Overrun error detected */
    UART_ABORT_TRANSFER,         /**< Abort UART_Transfer */
    UART_UNKNOWN_ERROR           /**< Unknown error */
} uart_cb_param_en;

/**
 * \brief UART character length configuration (data bits).
 *
 * This enumeration defines the number of data bits per character
 * used in UART transmission and reception.
 */
typedef enum
{
    UART_CHAR_LEN_FIVE   = 0x05,   /**< 5 data bits */
    UART_CHAR_LEN_SIX    = 0x06,   /**< 6 data bits */
    UART_CHAR_LEN_SEVEN  = 0x07,   /**< 7 data bits */
    UART_CHAR_LEN_EIGHT  = 0x08,   /**< 8 data bits */
} uart_char_len_en;

/**
 * \brief Stop bits configuration.
 *
 * This enumeration defines the number of stop bits used in UART communication.
 */
typedef enum
{
    UART_STOP_BITS_ONE,        /**< 1 Stop bit (default) */
    UART_STOP_BITS_ONE_FIVE,   /**< 1.5 Stop bits */
    UART_STOP_BITS_TWO         /**< 2 Stop bits */
} uart_stop_bits_en;

/**
 * \brief UART parity configuration.
 *
 * This enumeration specifies the parity mode used in UART communication.
 */
typedef enum
{
    UART_PARITY_NONE,          /**< No Parity (default) */
    UART_PARITY_EVEN,          /**< Even Parity */
    UART_PARITY_ODD            /**< Odd Parity */
} uart_parity_en;

/**
 * \brief UART interrupt sources.
 *
 * These values represent individual UART interrupt enable bits.
 * They can be combined using bitwise OR to enable multiple interrupts.
 * They can be disabled by using ~ operator. Eg: ~UART_RX_INT
 */
typedef enum
{
    UART_RX_INT        = (1U << 0),  /**< UART interrupt: Received Data Available. */
    UART_TX_INT        = (1U << 1),  /**< UART interrupt: Transmit Holding Register Empty. */
    UART_ERROR_INT     = (1U << 2),  /**< UART interrupt: Receiver Line Status. */
    UART_MODEM_INT     = (1U << 3)   /**< UART interrupt: Modem Status. */
} uart_int_mask_en;

/**
 * \brief UART TX FIFO trigger level.
 *
 * This enumeration defines the trigger levels for TX FIFO interrupts.
 */
typedef enum
{
    UART_TX_FIFO_EMPTY   = 0x00,   /**< TX FIFO is empty */
    UART_TX_FIFO_TWO     = 0x01,   /**< TX FIFO trigger level is 2 bytes */
    UART_TX_FIFO_QUARTER = 0x02,   /**< TX FIFO trigger level is 1/4 full */
    UART_TX_FIFO_HALF    = 0x03    /**< TX FIFO trigger level is 1/2 full */
} uart_tx_fifo_trigger_en;

/**
 * \brief UART RX FIFO trigger level.
 *
 * This enumeration defines the trigger levels for RX FIFO interrupts.
 */
typedef enum
{
    UART_RX_FIFO_ONE     = 0x00,   /**< RX FIFO trigger level is 1 byte */
    UART_RX_FIFO_QUARTER = 0x01,   /**< RX FIFO trigger level is 1/4 full */
    UART_RX_FIFO_HALF    = 0x02,   /**< RX FIFO trigger level is 1/2 full */
    UART_RX_FIFO_TWO     = 0x03    /**< RX FIFO trigger level is 2 bytes */
} uart_rx_fifo_trigger_en;

/**
 * \brief UART interrupt ID types from IIR register.
 *
 * This enumeration defines possible interrupt identification values read from the IIR register.
 */
typedef enum
{
    IIR_IID_UART_MODEM_STATUS        = 0x0, /**< Modem status interrupt */
    IIR_IID_NO_INTERRUPT_PENDING     = 0x1, /**< No interrupt is pending */
    IIR_IID_THR_EMPTY                = 0x2, /**< Transmit holding register empty */
    IIR_IID_RECEIVED_DATA_AVAILABLE  = 0x4, /**< Received data available */
    IIR_IID_RECEIVER_LINE_STATUS     = 0x6, /**< Receiver line status */
    IIR_IID_BUSY_DETECT              = 0x7, /**< Busy detect */
    IIR_IID_CHARACTER_TIMEOUT        = 0xC  /**< Character timeout */
} uart_int_id_en;

/**
 * \brief UART transmission status.
 *
 * Indicates the current status of a UART transmission.
 */
typedef enum
{
    TX_IN_PROGRESS, /**< Transmission is ongoing */
    TX_COMPLETE,    /**< Transmission is complete */
    TX_ERROR        /**< Transmission error occurred */
} uart_put_status_en;

/**
 * \brief UART reception status.
 *
 * Indicates the current status of a UART reception.
 */
typedef enum
{
    RX_IN_PROGRESS, /**< Reception is ongoing */
    RX_COMPLETE,    /**< Reception is complete */
    RX_ERROR        /**< Reception error occurred */
} uart_get_status_en;

/** \} group_uart_enums */

/*******************************************************************************
*                            Type Definitions
*******************************************************************************/

/**
 * \addtogroup group_uart_data_structures UART Data Structures
 * \{
 * \brief Data structures for UART driver
 */

/**
 * \brief UART event callback function type.
 *
 * This type defines a function pointer used for event-driven UART communication.
 *
 * \param event_mask Bitmask representing the triggered UART events.
 * Refer to \ref uart_cb_param_en for valid event values.
 *
 * \param user_data   Opaque pointer provided by the application
 */
typedef void (*uart_cb_t)(uint32_t event_mask, void *user_data);

/**
 * \brief Combined UART USR (Status Register) and LSR (Line Status Register) bitfield.
 *
 * This bitfield structure represents the combined 16-bit value of the UART status.
 * - Bits [0–7] : USR (UART Status Register)
 * - Bits [8–15]: LSR (Line Status Register)
 */
typedef struct {
    /* USR bits [0:7] */
    uint16_t busy_not_used      : 1; /**< Bit 0: UART is busy (not used on SR110) */
    uint16_t tx_fifo_not_full   : 1; /**< Bit 1: TFNF - Transmit FIFO Not Full */
    uint16_t tx_fifo_empty      : 1; /**< Bit 2: TFE  - Transmit FIFO Empty */
    uint16_t rx_fifo_not_empty  : 1; /**< Bit 3: RFNE - Receive FIFO Not Empty */
    uint16_t rx_fifo_full       : 1; /**< Bit 4: RFF  - Receive FIFO Full */
    uint16_t reserved_5         : 1; /**< Bit 5: Reserved */
    uint16_t reserved_6         : 1; /**< Bit 6: Reserved */
    uint16_t reserved_7         : 1; /**< Bit 7: Reserved */

    /* LSR bits [8:15] */
    uint16_t data_ready         : 1; /**< Bit 8: DR   - Data Ready */
    uint16_t overrun_error      : 1; /**< Bit 9: OE   - Overrun Error */
    uint16_t parity_error       : 1; /**< Bit 10: PE  - Parity Error */
    uint16_t framing_error      : 1; /**< Bit 11: FE  - Framing Error */
    uint16_t break_detected     : 1; /**< Bit 12: BI  - Break Interrupt Detected */
    uint16_t thr_empty          : 1; /**< Bit 13: THRE - Transmit Holding Register Empty */
    uint16_t tx_empty           : 1; /**< Bit 14: TEMT - Transmitter Empty */
    uint16_t rx_fifo_error      : 1; /**< Bit 15: RFE  - Receive FIFO Error */
} uart_usr_lsr_status_bits_t;

/**
 * \brief UART instance hardware status structure.
 *
 * Contains current status information of UART hardware including combined status registers
 * and flags indicating if transmitter or receiver is busy.
 */
typedef struct
{
    uart_usr_lsr_status_bits_t uart_status; /**< Combined USR & LSR status bits */
    bool tx_busy;                           /**< True if UART is currently transmitting */
    bool rx_busy;                           /**< True if UART is currently receiving */
} uart_hw_status_t;

/**
 * \brief UART control configuration structure.
 *
 * Contains parameters for setting UART communication configuration such as parity, data bits,
 * stop bits, flow control, and baud rate.
 */
typedef struct
{
    uart_parity_en parity;            /**< Parity configuration (none, even, odd) */
    uart_char_len_en char_len;        /**< Character length (data bits count) */
    uart_stop_bits_en stop_bits;      /**< Number of stop bits (1, 1.5, 2) */
    bool flow_control;                /**< Enable or disable UART flow control */
    uint32_t baud_rate;               /**< UART Baud rate in bps */
} uart_config_t;

/**
 * \brief UART transmit configuration structure.
 *
 * This structure contains configuration parameters for initiating a UART transmit operation.
 * It includes the transmit buffer, number of bytes to send, an optional callback function
 * for completion notification, user-defined data to be passed to the callback, and a flag
 * to indicate whether the callback should wait until the TX FIFO is drained.
 */
typedef struct
{
    const char *put_buff;               /**< Pointer to transmit buffer data */
    uint32_t num;                 /**< Number of elements to transmit */
    uart_cb_t callback;           /**< Callback function called after transmission completes */
    void *user_data;              /**< Pointer for the user data passed to the callback function */
    bool wait_for_tx_fifo_drain;  /**< True: Callback after FIFO is empty.
                                   *   False: Callback after data is loaded into TX FIFO.
                                   */

} uart_put_config_t;

/**
 * \brief UART receive configuration structure.
 *
 * This structure contains configuration parameters for initiating a UART receive operation.
 * It includes the buffer to store received data, the expected number of bytes,
 * a callback function to be invoked upon completion, and user-defined data to be
 * passed to the callback.
 */
typedef struct
{
    char *get_buff;         /**< Pointer to the receive buffer where incoming data is stored */
    uint32_t num;           /**< Number of elements to receive */
    uart_cb_t callback;     /**< Pointer to the callback function invoked after reception */
    void *user_data;        /**< Pointer to store the user data passed to the callback function */
} uart_get_config_t;

/** \} group_uart_data_structures */

/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/

/**
 * \addtogroup group_uart_general_functions
 * \{
 * \brief General functions for UART driver
 */

/*******************************************************************************
* Function Name: uart_init
****************************************************************************//**
*
* Initializes the UART hardware and internal driver structures for the specified UART instance.
*
* \param id
* UART Instance ID.
*
* \return uart_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/

INIT_CODE uart_status_en uart_init(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_deinit
****************************************************************************//**
*
* Deinitializes the UART hardware and releases any resources held by the driver
* for the specified UART instance.
*
* \param id
* UART Instance ID.
*
* \return uart_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/

INIT_CODE uart_status_en uart_deinit(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_set_configuration
****************************************************************************//**
*
* Sets the UART hardware configuration for the specified UART instance, including data bits,
* stop bits, parity, flow control, and baud rate. Programs the UART registers accordingly and
* returns the actual baud rate achieved.
*
* \param id
* UART Instance ID.
*
* \param cfg
* Pointer to the UART configuration structure specifying desired settings.
*
* \param achieved_baudrate
* Pointer to a variable to store the actual baud rate configured in bps.
*
* \return uart_status_en
* Status code indicating success or type of error.
*
*******************************************************************************/

uart_status_en uart_set_configuration(uart_instance_en id, uart_config_t *cfg,
                                                                    uint32_t* achieved_baudrate);

/*******************************************************************************
* Function Name: uart_get_configuration
****************************************************************************//**
*
* Retrieves the current UART hardware configuration for the specified UART instance,
* including data bits, stop bits, parity, flow control status, and the baud rate currently set.
* The configuration is populated into the provided structure and the actual baud rate is returned.
*
* \param id
* UART Instance ID.
*
* \param cfg
* Pointer to the UART configuration structure to be populated with current settings.
*
* \param achieved_baudrate
* Pointer to a variable to receive the current baud rate (optional, can be NULL).
*
* \return uart_status_en
* Status code indicating success or type of error.
*
*******************************************************************************/

uart_status_en uart_get_configuration(uart_instance_en id, uart_config_t *cfg,
                                                                    uint32_t* achieved_baudrate);

/** \} group_uart_general_functions */

/*******************************************************************************
*                          High level functions definitions
*******************************************************************************/

/**
 * \defgroup group_uart_high_level_functions High Level Functions
 * \brief High Level functions for UART
 */
/**
 * \addtogroup group_uart_high_level_functions
 * \{
 */

 /*******************************************************************************
* Function Name: uart_put_non_blocking
****************************************************************************//**
*
* Initiates a non-blocking transmit operation over UART for the specified instance.
* Data is written to the UART transmit FIFO and the function returns immediately.
* If there is more data to write the interrupt is configured to write the remainder.
* Completion is handled via callback.
*
* \param id
* UART Instance ID.
*
* \param put_config
* Pointer to the transmit configuration structure.
*
* \return uart_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/

uart_status_en uart_put_non_blocking(uart_instance_en id, uart_put_config_t *put_config);

/*******************************************************************************
* Function Name: uart_get_non_blocking
****************************************************************************//**
*
* Initiates a non-blocking receive operation over UART for the specified instance.
* Attempts to read data from the UART receive FIFO into the provided buffer and
* returns immediately with the number of bytes received so far.
* If there is still data to receive the interrupt is configured to read the remainder.
* Completion is handled via callback.
*
* \param id
* UART Instance ID.
*
* \param xfer
* Pointer to the receive configuration structure.
*
* \param received_chars
* Pointer to a variable that stores the number of bytes already available in the RX FIFO
*
* \return uart_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/

uart_status_en uart_get_non_blocking(uart_instance_en id, uart_get_config_t *xfer,
                                                                uint32_t* received_chars);

/*******************************************************************************
* Function Name: uart_abort_put
****************************************************************************//**
*
* Aborts any ongoing UART transmit (put) operation for the specified instance,
* releasing the transmitter and resetting the transmit state to idle.
*
* \param id
* UART Instance ID.
*
* \return uart_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/

uart_status_en uart_abort_put(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_abort_get
****************************************************************************//**
*
* Aborts any ongoing UART receive (get) operation for the specified instance,
* releasing the receiver and resetting the receive state to idle.
* The RX FIFO will be retained.
*
* \param id
* UART Instance ID.
*
* \return uart_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/

uart_status_en uart_abort_get(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_get_num_transmitted
****************************************************************************//**
*
* Returns number of characters that have been shifted out since last call to
* uart_put_non_blocking for the specified instance.
*
* \param id UART Instance ID.
*
* \return Number of bytes transmitted.
*
*******************************************************************************/

uint32_t uart_get_num_transmitted(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_get_num_received
****************************************************************************//**
*
* Returns number of characters that have been written into user buffer since last call to
* uart_get_non_blocking for the specified instance.
*
* \param id UART Instance ID.
*
* \return Number of bytes received.
*
*******************************************************************************/

uint32_t uart_get_num_received(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_get_put_status
****************************************************************************//**
*
* Returns the current transmit status of the UART for the specified instance.
*
* \param id UART Instance ID.
*
* \return \ref uart_put_status_en - Transmit status:
*                                 - TX_IN_PROGRESS
*                                 - TX_COMPLETE
*                                 - TX_ERROR
*
*******************************************************************************/

uart_put_status_en uart_get_put_status(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_get_get_status
****************************************************************************//**
*
* Returns the current receive status of the UART for the specified instance.
*
* \param id UART Instance ID.
*
* \return \ref uart_get_status_en - Receive status:
*                                 - RX_IN_PROGRESS
*                                 - RX_COMPLETE
*                                 - RX_ERROR
*
*******************************************************************************/

uart_get_status_en uart_get_get_status(uart_instance_en id);


/** \} group_uart_high_level_functions */


/*******************************************************************************
*                          Low level functions declarations
*******************************************************************************/

/**
 * \defgroup group_uart_low_level_functions Low Level Functions
 * \brief Low level access functions
 * \{
 */

 /*******************************************************************************
* Function Name: uart_put_blocking
****************************************************************************//**
*
* Performs a blocking transmit operation over UART for the specified instance.
* Sends data from the provided buffer and blocks until all bytes are transmitted
* or the timeout occurs.
*
* \param id
* UART Instance ID.
*
* \param put_buff
* Pointer to the buffer containing data to be transmitted.
*
* \param num
* Number of bytes to transmit.
*
* \param timeout
* Loop count to wait before timing out.
*
* \param wait_for_tx_fifo_drain
* If true, wait until all data is fully sent. If false, return after writing to the TX FIFO.
*
* \return uart_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/

uart_status_en uart_put_blocking(uart_instance_en id, char *put_buff, uint32_t num,
                                                uint32_t timeout, bool wait_for_tx_fifo_drain);

/*******************************************************************************
* Function Name: uart_put_char_blocking
****************************************************************************//**
*
* Transmits a single character through UART in a blocking manner for the specified instance.
*
* Waits until there is room in the transmit FIFO to write the character.
* Uses a loop counter as a timeout mechanism to avoid indefinite blocking if FIFO remains full.
*
* \param id          UART Instance ID.
* \param chr         Character to transmit
* \param timeout     Loop count to wait before timing out
*
* \return uart_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/

uart_status_en uart_put_char_blocking(uart_instance_en id, char chr, uint32_t timeout);

/*******************************************************************************
* Function Name: uart_get_blocking
****************************************************************************//**
*
* Performs a blocking receive operation over UART for the specified instance.
* Waits for the specified number of bytes to be received or until the timeout expires.
*
* \param id
* UART Instance ID.
*
* \param get_buff
* Pointer to the buffer where received data will be stored.
*
* \param num
* Number of bytes to receive.
*
* \param timeout
* Loop count to wait before timing out.
*
* \return uart_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/

uart_status_en uart_get_blocking(uart_instance_en id, char *get_buff, uint32_t num,
                                                                        uint32_t timeout);

/*******************************************************************************
* Function Name: uart_get_char_blocking
****************************************************************************//**
*
* Receives a single character from UART in a blocking manner for the specified instance.
*
* Waits until a character is available in the receive FIFO, then reads it into the pointer.
* Uses a loop counter as a timeout mechanism to prevent indefinite blocking if no char arrives.
*
* \param id          UART Instance ID.
* \param p_chr       Pointer to variable where received character will be stored
* \param timeout     Loop count to wait before timing out
*
* \return uart_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/

uart_status_en uart_get_char_blocking(uart_instance_en id, char *p_chr, uint32_t timeout);

/*******************************************************************************
* Function Name: uart_enable_ints
****************************************************************************//**
*
* Enables/Disables UART interrupts by setting bits in the IER register for the specified
* UART instance.
* Performs a read-modify-write to preserve other control bits.
*
* The interrupt mask bit values:
* - 1: Interrupt enable
* - 0: Interrupt disable
*
* \param id   UART Instance ID.
* \param mask Bitmask of UART interrupts to enable/disable.
*
* Refer to \ref uart_int_id_en for the list of valid interrupt IDs.
*
* \return None
*
*******************************************************************************/

void uart_enable_ints(uart_instance_en id, uint32_t mask);

/*******************************************************************************
* Function Name: uart_get_enabled_ints
****************************************************************************//**
*
* Gets the currently enabled UART interrupts for the specified instance.
*
* \param id UART Instance ID.
*
* \return Bitmask of currently enabled UART interrupts.
*
* Refer to \ref uart_int_id_en for the list of valid interrupt IDs.
*
*******************************************************************************/

uint32_t uart_get_enabled_ints(uart_instance_en id);

/* \cond */
/*******************************************************************************
* Function Name: uart_isr
****************************************************************************//**
*
* UART interrupt service routine for the specified instance.
*
* Handles UART interrupts including transmit, receive, and error conditions.
*
* \param id UART Instance ID.
*
* \return None
*
*******************************************************************************/

ISR_CODE void uart_isr(uart_instance_en id);
/* \endcond */

/*******************************************************************************
* Function Name: uart_get_status
****************************************************************************//**
*
* Retrieves the current UART hardware status for the specified instance by reading
* and combining the USR (UART Status Register) and LSR (Line Status Register).
* The combined status is returned as a structured bitfield representation.
*
* \param id UART Instance ID.
*
* \return uart_hw_status_t
* Updated UART hardware status structure.
*
*******************************************************************************/

uart_hw_status_t uart_get_status(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_set_tx_fifo_trigger
****************************************************************************//**
*
* Sets the transmit FIFO trigger threshold for the specified UART instance.
*
* This threshold defines when the UART transmit interrupt is generated based
* on the number of bytes remaining in the transmit FIFO.
*
* \param id
* UART Instance ID.
*
* \param thres
* Threshold value to set for the transmit FIFO trigger.
* Refer to \ref uart_tx_fifo_trigger_en for the list of TX FIFO trigger levels.
*
* \return None
*
*******************************************************************************/
void uart_set_tx_fifo_trigger(uart_instance_en id, uart_tx_fifo_trigger_en thres);

/*******************************************************************************
* Function Name: uart_set_rx_fifo_trigger
****************************************************************************//**
*
* Sets the receive FIFO trigger threshold for the specified UART instance.
*
* This threshold defines when the UART receive interrupt is generated based
* on the number of bytes in the receive FIFO.
*
* \param id
* UART Instance ID.
*
* \param thres
* Threshold value to set for the receive FIFO trigger.
* Refer to \ref uart_rx_fifo_trigger_en for the list of RX FIFO trigger levels.
*
* \return None
*
*******************************************************************************/
void uart_set_rx_fifo_trigger(uart_instance_en id, uart_rx_fifo_trigger_en thres);

/*******************************************************************************
* Function Name: uart_get_tx_fifo_trigger
****************************************************************************//**
*
* Gets the transmit FIFO trigger threshold for the specified UART instance.
*
* \param id
* UART Instance ID.
*
* \return uart_tx_fifo_trigger_en
* The current transmit FIFO trigger threshold value.
*
*******************************************************************************/
uart_tx_fifo_trigger_en uart_get_tx_fifo_trigger(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_get_rx_fifo_trigger
****************************************************************************//**
*
* Gets the receive FIFO trigger threshold for the specified UART instance.
*
* \param id
* UART Instance ID.
*
* \return uart_rx_fifo_trigger_en
* The current receive FIFO trigger threshold value.
*
*******************************************************************************/
uart_rx_fifo_trigger_en uart_get_rx_fifo_trigger(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_get_num_in_tx_fifo
****************************************************************************//**
*
* Retrieves the number of bytes currently present in the UART Transmit FIFO.
*
* \param id
* UART Instance ID.
*
* \return Number of bytes currently stored in the TX FIFO
*
*******************************************************************************/
uint32_t uart_get_num_in_tx_fifo(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_get_num_in_rx_fifo
****************************************************************************//**
*
* Retrieves the number of bytes currently present in the UART Receive FIFO.
*
* \param id
* UART Instance ID.
*
* \return Number of bytes currently stored in the RX FIFO
*
*******************************************************************************/
uint32_t uart_get_num_in_rx_fifo(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_put_break
****************************************************************************//**
*
* Sends or stops sending a break signal on the UART TX line.
*
* \param id
* UART Instance ID.
*
* \param send_break
* Boolean flag to start (True) or stop (False) break
*
* \return None
*
*******************************************************************************/
void uart_put_break(uart_instance_en id, bool send_break);

/*******************************************************************************
* Function Name: uart_get_interrupt_id
****************************************************************************//**
*
* Retrieves the current UART Interrupt Identification value.
*
* \param id
* UART Instance ID.
*
* \return uart_int_id_en
* Interrupt ID value indicating the current interrupt source/status
*
*******************************************************************************/
uart_int_id_en uart_get_interrupt_id(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_room_to_transmit
****************************************************************************//**
*
* Checks whether there is room available in the UART transmitter buffer to accept new data.
*
* \param id
* UART Instance ID.
*
* \return True if there is room to transmit,
*         False if there is no room to transmit
*
*******************************************************************************/

bool uart_room_to_transmit(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_recv_char_avail
****************************************************************************//**
*
* Checks if a character has been received by the UART.
*
* This function checks the Data Ready (DR) bit in the Line Status Register (LSR)
* to determine whether data is available in the UART receive FIFO.
*
* \param id  UART Instance ID.
*
* \return True if data is available to be read,
*         False if no data is available.
*
*******************************************************************************/
bool uart_recv_char_avail(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_put_char
****************************************************************************//**
*
* Writes a single character to the UART transmit holding register without
* checking if there is room.
*
* This function writes a character directly to the UART's Transmit Holding Register (THR),
* initiating transmission if the UART is ready. It does **not** check whether there is
* room available before writing; calling code must ensure the transmitter is ready.
*
* \param id  UART Instance ID.
* \param chr Character to transmit
*
* \return None
*
*******************************************************************************/
void uart_put_char(uart_instance_en id, char chr);

/*******************************************************************************
* Function Name: uart_get_char
****************************************************************************//**
*
* Reads a single character from the UART receive buffer without checking if there
* is data available or not.
*
* This function reads the next available character from the UART's Receive Buffer Register (RBR).
* It assumes that data is already available to read.
*
* \param id  UART Instance ID.
*
* \return The received character from the UART
*
*******************************************************************************/
char uart_get_char(uart_instance_en id);

/** \} group_uart_low_level_functions */

/*******************************************************************************
* Function Name: uart_suspend
****************************************************************************//**
*
* Save all critical UART hardware registers, disable peripheral interrupts,
* and gate the peripheral clock. Must be called before entering a low-power
* sleep state. All active transfers must be completed or aborted first.
*
* \param id  UART Instance ID.
*
* \return uart_status_en:
* - UART_OK               : Peripheral suspended successfully.
* - UART_ERROR_PARAMETER  : Invalid instance identifier.
* - UART_ERROR_BUSY       : A transfer is currently in progress.
*
*******************************************************************************/
uart_status_en uart_suspend(uart_instance_en id);

/*******************************************************************************
* Function Name: uart_resume
****************************************************************************//**
*
* Restore the UART peripheral to the state it was in before uart_suspend().
* Re-enables the peripheral clock, restores all saved configuration registers,
* and re-enables the NVIC interrupt.
*
* \param id  UART Instance ID.
*
* \return uart_status_en:
* - UART_OK               : Peripheral resumed successfully.
* - UART_ERROR_PARAMETER  : Invalid instance identifier.
* - UART_ERROR            : Instance was not previously suspended.
*
*******************************************************************************/
uart_status_en uart_resume(uart_instance_en id);

/** \} group_uart_driver */

#ifdef __cplusplus
}
#endif

#endif /* _UART_H_ */
