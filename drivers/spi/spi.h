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


#ifndef SPI_H
#define SPI_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include "syna_device.h"

/***************************************************************************//**
* \defgroup group_spi_driver SPI
* \addtogroup group_spi_driver
* \{
* Driver API for Synaptics SPI peripheral.
*
* The SPI (Serial Peripheral Interface) protocol is a synchronous serial
* communication protocol that supports full-duplex or half-duplex data exchange
* between a controller and one or more peripherals.
*
* Features:
* * Configurable clock polarity and phase (CPOL, CPHA)
* * Support for controller and peripheral modes
* * Programmable data frame size
* * Hardware TX and RX FIFOs
* * Blocking and non-blocking transfer APIs
*
* \note
* SPI APIs are divided into two categories:
*
* - **High-level APIs**: These provide blocking and non-blocking transfer support
*   using data transfer structures. Ideal for application-layer SPI communication.
*
* - **Low-level APIs**: These provide direct control of SPI hardware and registers,
*   suitable for bootloaders, low-level initialization, and fine-tuned control.
*
* \warning
* Mixing high-level and low-level SPI APIs for the same instance is not
* recommended. Each has different expectations for FIFO management and
* interrupt handling. Use only one model per instance to avoid undefined behavior.
*
********************************************************************************
* \section group_spi_configuration Configuration Considerations
********************************************************************************
* To initialize and use the SPI driver:
* - Populate the ::spi_config_t structure with the required settings.
* - Call ::spi_init followed by ::spi_set_configuration.
* - Use the provided APIs to send and receive data as needed.
*
* \subsubsection spi_init
* Initialize the SPI hardware and internal driver structures for the specified SPI instance.
* \snippet snippets/spi_snippet.c SPI_INIT
* \subsubsection spi_deinit
* Deinitializes the SPI hardware and releases any resources held by the driver
* for the specified SPI instance.
* \snippet snippets/spi_snippet.c SPI_DEINIT
* \subsubsection spi_set_config
* Sets the SPI hardware configuration for the specified SPI instance, including FRF, NDF,
* Clk polarity, phase and baud rate.
* Programs the SPI registers accordingly and stores the baud rate achieved.
* \snippet snippets/spi_snippet.c SPI_SET_CONFIG
* \subsubsection snippet_spi_controller_pinmux_config Controller PINMUX Configuration for SPI
* \snippet snippets/spi_snippet.c SPI_CONTROLLER_PINMUX
* \subsubsection snippet_spi_peripheral_pinmux_config Peripheral PINMUX Configuration for SPI
* \snippet snippets/spi_snippet.c SPI_PERIPHERAL_PINMUX
*
***********************************************************************************
* \subsection snippet_high_level High-level Functions.
***********************************************************************************
* \subsubsection spi_transfer_non_blocking
* Initiates a non-blocking transmit operation over SPI for the specified instance.
* Data is written to the SPI transmit FIFO and the function returns immediately.
* Completion is handled via callback.
* \snippet snippets/spi_snippet.c SPI_TRANSFER_NON_BLOCKING
*
***********************************************************************************
* \subsection snippet_low_level Low-level Functions.
***********************************************************************************
* \subsubsection spi_write_tx_data
* Writes a single word to the SPI transmit FIFO.
* Should be used only when FIFO has available space.
* Non-blocking; does not wait for transmission to complete.
* \snippet snippets/spi_snippet.c SPI_WRITE_TX
********************************************************************************
* \defgroup group_spi_enums Enumerated Types
* \defgroup group_spi_data_structures Data Structures
* \defgroup group_spi_functions Functions
*   \{
*     \defgroup group_spi_general_functions General
*     \defgroup group_spi_high_level_functions High Level
*     \defgroup group_spi_low_level_functions Low Level
*   \}
*/

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/

/**
 * \addtogroup group_spi_enums
 * \{
 * \brief Enumerated types for SPI driver
 */

/**
 * \brief SPI driver status and error codes.
 *
 * This enumeration defines various return and error codes used by
 * the SPI driver to indicate operation success, failure, and specific error conditions.
 */
typedef enum
{
    SPI_OK = 0,                         /**< Operation succeeded */
    SPI_ERROR,                          /**< Unspecified error */
    SPI_ERROR_PARAMETER,                /**< Invalid parameter */
    SPI_ERROR_BUSY,                     /**< Driver is busy */
    SPI_ERROR_TIMEOUT,                  /**< Timeout occurred */
    SPI_ERROR_UNSUPPORTED,              /**< Operation not supported */
    SPI_ERROR_BAUDRATE,                 /**< Baudrate is not supported in current clock source */
    SPI_ERROR_NOT_INITIALIZED,          /**< Device instance was not initialized */
    SPI_ERROR_TX_OVERFLOW,              /**< SPI TX overflow */
    SPI_ERROR_DMA_FAILED,               /**< DMA transfer failed */
} spi_status_en;

/**
 * \brief SPI transfer status.
 *
 * This enumeration defines various transfer status used by the SPI driver. */
typedef enum
{
    SPI_TRANSFER_IN_PROGRESS    = 0x01,            /**< SPI transfer is in progress */
    SPI_TRANSFER_TIMEOUT        = 0x02,            /**< SPI transfer timeout */
    SPI_TRANSFER_ERROR          = 0x03,            /**< SPI transfer error */
    SPI_TRANSFER_DONE           = 0x04,            /**< SPI transfer done */
    SPI_FIFO_DRAINED            = 0x05,            /**< SPI fifo drained */
    SPI_ALL_DATA_IN_FIFO        = 0x06,            /**< SPI datas written in TX fifo */
} spi_transfer_status_en;

/**
 * \brief SPI clock mode.
 *
 * This enumeration defines the SPI clock polarity and phase.
 */
typedef enum
{
    SPI_CPHA0_CPOL0 = 0U,           /**< Clock is active low, data is changed on first edge */
    SPI_CPHA1_CPOL0 = 1U,           /**< Clock is active low, data is changed on second edge */
    SPI_CPHA0_CPOL1 = 2U,           /**< Clock is active high, data is changed on first edge */
    SPI_CPHA1_CPOL1 = 3U,           /**< Clock is active high, data is changed on second edge */
} spi_sclk_mode_en;

/**
 * \brief SPI transfer mode.
 *
 * This enumeration selects the direction and type of SPI data transfer.
 */
typedef enum
{
    /**
    * Both transmit and receive are enabled
    */
    SPI_TRANSMIT_AND_RECEIVE = 0u,

    /**
    * Only transmit is enabled, receive data is dropped
    */
    SPI_TRANSMIT_ONLY = 1u,

    /**
    * Only receive is enabled, first word written to TX FIFO is repeated,
    * Total data received is specified in \ref spi_config_t
    */
    SPI_RECEIVE_ONLY  = 2u,

    /**
    * First send all control data (address, opcode),
    * While sending control data receive data is ignored
    * Once TX FIFO is empty receive data is stored in RX FIFO;
    * amount received is specified in \ref spi_config_t
    */
    SPI_EEPROM_READ   = 3u,

} spi_xfer_mode_en;

/**
* \} group_spi_enums
*/

/*******************************************************************************
*                            Type Definitions
*******************************************************************************/

/**
 * \addtogroup group_spi_data_structures SPI Data Structures
 * \{
 * \brief Data structures for SPI driver
 */

/**
* \brief SPI event callback function type.
*
* This type defines a function pointer used for event-driven SPI communication.
*
* Typedef for callback function called by either
* \ref spi_transfer_non_blocking_interrupt or
*  to notify user about transfer completion
* \param status representing the triggered SPI events.
* Refer to \ref spi_transfer_status_en for valid event values.
*
* \param user_data Opaque pointer provided by the application
*/
typedef void (*spi_cb_t)(spi_transfer_status_en status, void *user_data);

/**
 * \brief SPI configuration structure.
 *
 * This structure defines SPI mode, clock, data format, and other controller/peripheral options.
 */
typedef struct spi_config
{
    bool                spi_controller;           /**< true for controller mode,
                                                        false for peripheral */
    spi_sclk_mode_en    clock_mode;               /**< Clock polarity and phase configuration */
    spi_xfer_mode_en    xfer_mode;                /**< Transfer mode (TX, RX, EEPROM read, etc.) */
    uint32_t            frame_size;               /**< Frame size in bits (valid: 4 to 32) */
    bool                toggle_peripheral_select; /**< Toggle CS between frames */
    bool                disable_peripheral_out;   /**< Disable output in peripheral mode */
    uint32_t            spi_clk_freq_khz;         /**< Desired SPI clock in kHz */
    uint32_t            rx_sample_delay;          /**< Delay (in cycles) before sampling RX data */
} spi_config_t;

/**
 * \brief SPI transfer configuration structure.
 *
 * This structure describes parameters for an SPI transfer operation.
 */
typedef struct spi_xfer_config
{
    bool            wait_for_tx_fifo_drain;  /**< Wait until TX FIFO is drained before
                                                    completing transfer */
    void            *tx_buff;                /**< Pointer to TX buffer.
                                                    Buffer element width follows frame_size */
    void            *rx_buff;                /**< Pointer to RX buffer.
                                                    Buffer element width follows frame_size */
    uint32_t        tx_dummy;                /**< Dummy data to send if tx_buff is NULL */
    uint32_t        xfer_size;               /**< Number of data elements to transfer */
    spi_cb_t        callback;                /**< Callback on transfer completion
                                                    (non-blocking only) */
    void            *user_data;              /**< User context data for callback */
    uint32_t        timeout;                 /**< Timeout duration in loop count */
} spi_xfer_config_t;


/**
* \} group_spi_data_structures
*/

/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/

/**
* \addtogroup group_spi_general_functions
* \{
* \brief General functions for SPI driver. These functions provide basic
* functionality on top of SPI hardware registers.
*/

/*******************************************************************************
* Function Name: spi_init
****************************************************************************//**
*
* Initializes the SPI block
*
* \param id
* SPI Instance ID.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
* \note
* This function must be called before any other SPI API is used.
*
*******************************************************************************/
INIT_CODE spi_status_en spi_init(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_deinit
****************************************************************************//**
*
* Deinitializes the SPI block
*
* \param id
* SPI Instance ID.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
INIT_CODE spi_status_en spi_deinit(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_set_configuration
****************************************************************************//**
*
* Configures the SPI block. This function should only be called when the SPI block
* is disabled. This function checks each parameter to ensure they are valid,
* it sets the clock divider to achieve desired SPI clock rate.
*
* \param id
* SPI Instance ID.
*
* \param config
* Configuration structure - See \ref spi_config_t for details.
*
* \param achieved_clk_rate_khz
* Pointer to location to return achieved clock rate in kHz.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_set_configuration(spi_instance_en id, spi_config_t *config,
                                uint32_t *achieved_clk_rate_khz);

/*******************************************************************************
* Function Name: spi_get_configuration
****************************************************************************//**
*
* Gets current SPI block configuration.
*
* \param id
* SPI Instance ID.
*
* \param config
* Configuration structure - See \ref spi_config_t for details.
*
* \param achieved_clk_rate_khz
* Pointer to location to return achieved clock rate in kHz.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_get_configuration(spi_instance_en id, spi_config_t *config,
                                uint32_t *achieved_clk_rate_khz);

/*******************************************************************************
* Function Name: spi_enable
****************************************************************************//**
*
* Enables the SPI block. Note that if the SPI block is enabled the configuration
* can't be changed. First set the configuration and then enable the SPI.
*
* \param id
* SPI Instance ID.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_enable(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_disable
****************************************************************************//**
*
* Disables the SPI block. Note that if the SPI block is enabled the
* configuration can't be changed. Call this function before changing any
* configuration settings.
*
* \param id
* SPI Instance ID.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_disable(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_controller_select_peripheral
****************************************************************************//**
*
* Selects which peripheral select to enable during communication. Note that this
* function is only valid in controller mode, it will be ignored if block is peripheral.
*
* \param id
* SPI Instance ID.
*
* \param peripheral_select
* Bit mask of peripheral select lines to enable.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_controller_select_peripheral(spi_instance_en id,
                                            uint32_t peripheral_select);

/** \} group_spi_general_functions */

/*******************************************************************************
*                          Low level functions definitions
*******************************************************************************/

/**
 * \defgroup group_spi_low_level_functions Low Level Functions
 * \brief Low Level functions for SPI
 */
/**
 * \addtogroup group_spi_low_level_functions
 * \{
 */

/*******************************************************************************
* Function Name: spi_write_tx_data
****************************************************************************//**
*
* Writes data to TX FIFO, data must be right aligned. Function only valid if
* SPI is enabled. This function does not check if the FIFO is full, it is
* the user's responsibility to check first. Frames written to a full FIFO
* are discarded.
*
* \param id
* SPI Instance ID.
*
* \param tx_data
* Right aligned tx_data.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_write_tx_data(spi_instance_en id, uint32_t tx_data);

/*******************************************************************************
* Function Name: spi_read_rx_data
****************************************************************************//**
*
* Reads data from the RX FIFO. This function is only valid if SPI is enabled.
* This function does not check to see if there is data in the RX FIFO, it is the
* user's responsibility to check first. If the FIFO is empty when this is called
* the RX FIFO underflow interrupt is triggered. call \ref spi_get_num_in_rx_fifo
* to determine if there is data avaliable.
*
* \param id
* SPI Instance ID.
*
* \return  rx data
* Returned RX data.
*
*******************************************************************************/
uint32_t spi_read_rx_data(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_tx_fifo_not_full
****************************************************************************//**
*
* Checks whether the TX FIFO has space to accept more data.
* This function is used to ensure the transmit FIFO is not full before writing.
* Writing to the FIFO when it is full may result in data loss or trigger a TX
* overflow condition. Use this function in a loop or conditionally to manage
* flow control during transmission.
*
* \param id
* SPI Instance ID.
*
* \return
* true  - If there is space in the TX FIFO to write more data.
* false - If the TX FIFO is full and cannot accept more data.
*
*******************************************************************************/
bool spi_tx_fifo_not_full(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_rx_fifo_not_empty
****************************************************************************//**
*
* Checks whether the RX FIFO contains any received data.
* This function is used to verify if there is unread data in the receive FIFO.
* Attempting to read from an empty FIFO may lead to underflow or return invalid
* data. Always call this function before reading RX data via \ref spi_read_rx_data.
*
* \param id
* SPI Instance ID.
*
* \return
* true  - If there is data available in the RX FIFO.
* false - If the RX FIFO is empty and no data can be read.
*
*******************************************************************************/
bool spi_rx_fifo_not_empty(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_set_tx_fifo_trig_level
****************************************************************************//**
*
* Threshold value for TX FIFO. When number of entries in TX FIFO is at or below
* this level TX FIFO Empty status is set.
* Note any writes greater than or equal to the FIFO size are ignored.
*
* \param id
* SPI Instance ID.
*
* \param fifo_level
* TX FIFO level: If TX FIFO is at or below this level then TX FIFO empty status
* is set.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_set_tx_fifo_trig_level(spi_instance_en id, uint32_t fifo_level);

/*******************************************************************************
* Function Name: spi_get_tx_fifo_trig_level
****************************************************************************//**
*
* Returns TX FIFO Level
*
* \param id
* SPI Instance ID.
*
* \return TX FIFO level.
*
*******************************************************************************/
uint32_t spi_get_tx_fifo_trig_level(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_set_rx_fifo_trig_level
****************************************************************************//**
*
* Threshold value for RX FIFO. When number of entries in RX FIFO is at or above
* this level RX FIFO Full status is set.
* Note any writes greater than or equal to the FIFO size are ignored.
*
* \param id
* SPI Instance ID.
*
* \param fifo_level
* RX FIFO level: If RX FIFO is at or above this level then RX FIFO full status
* is set.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_set_rx_fifo_trig_level(spi_instance_en id, uint32_t fifo_level);

/*******************************************************************************
* Function Name: spi_get_rx_fifo_trig_level
****************************************************************************//**
*
* Returns RX FIFO Level
*
* \param id
* SPI Instance ID.
*
* \return RX FIFO level.
*
*******************************************************************************/
uint32_t spi_get_rx_fifo_trig_level(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_get_num_in_tx_fifo
****************************************************************************//**
*
* Returns number of valid entries in the TX FIFO.
*
* \param id
* SPI Instance ID.
*
* \return Number of entries in TX FIFO.
*
*******************************************************************************/
uint32_t spi_get_num_in_tx_fifo(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_get_num_in_rx_fifo
****************************************************************************//**
*
* Returns number of valid entries in the RX FIFO.
*
* \param id
* SPI Instance ID.
*
* \return Number of entries in RX FIFO.
*
*******************************************************************************/
uint32_t spi_get_num_in_rx_fifo(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_get_status
****************************************************************************//**
*
* Read SPI Status Register.
*
* \param id
* SPI Instance ID.
*
* \return SPI status register value.
*
*******************************************************************************/
uint32_t spi_get_status(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_set_interrupt_mask
****************************************************************************//**
*
* Set SPI interrupt mask, a 1 at a bit position indicates the interrupt is
* unmasked and can trigger the interrupt, a 0 indicates it is masked and cannot
* trigger the interrupt. Multiple interrupts can be unmasked at a time
*
* \param id
* SPI Instance ID.
*
* \param mask
* Bit mask of interrupts to unmask.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_set_interrupt_mask(spi_instance_en id, int mask);

/*******************************************************************************
* Function Name: spi_get_interrupt_mask
****************************************************************************//**
*
* Get SPI interrupt mask, a 1 at a bit position indicates the interrupt is
* unmasked and can trigger the interrupt, a 0 indicates it is masked and cannot
* trigger the interrupt. Multiple interrupts can be unmasked at a time
*
* \param id
* SPI Instance ID.
*
* \return Bitmask representing enabled SPI interrupts.
*
*******************************************************************************/
uint32_t spi_get_interrupt_mask(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_get_masked_interrupt_status
****************************************************************************//**
*
* Read current interrupt status. OR of interrupt mask and raw interrupt
*
* \param id
* SPI Instance ID.
*
* \return Masked interrupt status value.
*
*******************************************************************************/
int spi_get_masked_interrupt_status(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_get_raw_interrupt_status
****************************************************************************//**
*
* Read current interrupt status, regardless of mask
*
* \param id
* SPI Instance ID.
*
* \return Raw interrupt status value.
*
*******************************************************************************/
int spi_get_raw_interrupt_status(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_clear_tx_fifo_overflow_interrupt
****************************************************************************//**
*
* Reads and clears TX FIFO overflow interrupt status.
*
* \param id
* SPI Instance ID.
*
* \return
* - true: The interrupt was set.
* - false: The interrupt was not set.
*
*******************************************************************************/
bool spi_clear_tx_fifo_overflow_interrupt(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_clear_rx_fifo_overflow_interrupt
****************************************************************************//**
*
* Reads and clears RX FIFO overflow interrupt status.
*
* \param id
* SPI Instance ID.
*
* \return
* - true: The interrupt was set.
* - false: The interrupt was not set.
*
*******************************************************************************/
bool spi_clear_rx_fifo_overflow_interrupt(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_clear_rx_fifo_underflow_interrupt
****************************************************************************//**
*
* Reads and clears RX FIFO underflow interrupt status.
*
* \param id
* SPI Instance ID.
*
* \return
* - true: The interrupt was set.
* - false: The interrupt was not set.
*
*******************************************************************************/
bool spi_clear_rx_fifo_underflow_interrupt(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_clear_multi_controller_interrupt
****************************************************************************//**
*
* Reads and clears multi controller collision interrupt status.
*
* \param id
* SPI Instance ID.
*
* \return
* - true: The interrupt was set.
* - false: The interrupt was not set.
*
*******************************************************************************/
bool spi_controller_clear_multi_controller_interrupt(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_clear_interrupts
****************************************************************************//**
*
* Reads and clears TX FIFO overflow, RX FIFO overflow, RX FIFO underflow, and
* multi controller collision interrupts.
*
* \param id
* SPI Instance ID.
*
* \return Bitmask of interrupt flags that were cleared.
*
*******************************************************************************/
uint32_t spi_clear_interrupts(spi_instance_en id);

/** \} group_spi_low_level_functions */

/*******************************************************************************
*                          High level functions definitions
*******************************************************************************/
/**
 * \defgroup group_spi_high_level_functions High Level Functions
 * \brief High Level functions for SPI
 */
/**
 * \addtogroup group_spi_high_level_functions
 * \{
 */
/*******************************************************************************
* Function Name: spi_transfer_blocking
****************************************************************************//**
*
* Transfers specified number of data elements. Does not return until all
* data elements are transferred or timeout. This function blocks all other code
* from running until it completes.
* If tx_buff is NULL then tx_dummy is sent for each data element.
* If rx_buff is NULL all received data is discarded.
*
* If receive is not important pass a NULL pointer for rx_buff
* If TX is not required pass a NULL pointer for tx_buff, and set tx_dummy.
* Setting both tx_buff and rx_buff NULL is an invalid use case.
*
* When this function exits both the RX and TX FIFO shall be empty and
* all level sensitive statuses and interrupts cleared.
*
* Note both the tx_buff and rx_buff must have equal to or greater data elements
* than the specified xfer_size.
*
* \param id
* SPI Instance ID.
*
* \param xfer
* \ref spi_xfer_config_t
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_transfer_blocking(spi_instance_en id,
                                spi_xfer_config_t *xfer);

/*******************************************************************************
* Function Name: spi_transfer_non_blocking
****************************************************************************//**
*
* Initiates a non-blocking SPI transfer in full-duplex or half-duplex mode.
*
* This function sets up the hardware SPI configuration, preloads available data
* into the TX FIFO (if applicable), and enables relevant interrupts. Once the
* initial setup is complete, the function returns immediately. All remaining
* data transmission and reception are managed by the interrupt handler
* \ref spi_transfer_non_blocking_interrupt.
*
* If transmit data (tx_buff) is provided, data is loaded into the TX FIFO;
* otherwise, the tx_dummy value is used. If receive data (rx_buff) is provided,
* the ISR copies received words from the RX FIFO; otherwise, received data is discarded.
*
* The caller must ensure that tx_buff and rx_buff (if used) remain valid and unmodified
* for the duration of the transfer. The completion callback specified in the
* \ref spi_xfer_config_t structure is invoked from the interrupt context when
* the transfer ends.
*
* \param id
* SPI Instance ID.
*
* \param xfer
* Pointer to a \ref spi_xfer_config_t structure containing transfer details such
* as buffers, transfer size, dummy data, and completion callback.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
* \note
* - Do not modify or free tx_buff or rx_buff during the transfer.
* - Both tx_buff and rx_buff must have space for at least xfer_size elements.
* - This function does not support the SPI_EEPROM_READ transfer mode.
* - If there is more data to be transmitted after the initial preload,
*   it will be handled by the driver interrupt logic.
*******************************************************************************/
spi_status_en spi_transfer_non_blocking(spi_instance_en id,
                                    spi_xfer_config_t *xfer);

/*******************************************************************************
* Function Name: spi_transfer_abort
****************************************************************************//**
*
* Stop current SPI Transfer, clears TX and RX buffers, disables SPI interrupts.
* Disables SPI block.
*
* Note this could stop a data transfer in the middle of a data element.
*
* \param id
* SPI Instance ID.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_transfer_abort(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_transfer_status
****************************************************************************//**
*
* Returns current transfer status, complete and error status are
* cleared when reading the status.
*
* \param id
* SPI Instance ID.
*
* \return \ref spi_transfer_status_en
*
*******************************************************************************/
spi_transfer_status_en spi_transfer_status(spi_instance_en id);

/*******************************************************************************
* Function Name: spi_transfer_elements_transferred
****************************************************************************//**
*
* Returns how many elements have been transferred since last call to transfer_non_blocking.
*
* \param id
* SPI Instance ID.
*
* \return Number of elements transferred.
*
*******************************************************************************/
uint32_t spi_transfer_elements_transferred(spi_instance_en id);

#if CONFIG_MODULE_DMA_ENABLED
/*******************************************************************************
* Function Name: spi_dma_transfer
****************************************************************************//**
*
* Transfers data using DMA.
*
* \param id
* SPI Instance ID.
*
* \param xfer
* \ref spi_xfer_config_t
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_dma_transfer(spi_instance_en id, dma_instance_en dma_id,
                               spi_xfer_config_t *xfer);

/*******************************************************************************
* Function Name: spi_wait_dma_xfer_done
****************************************************************************//**
*
* Releases DMA resources after a DMA transfer has completed.
*
* \param id
* SPI Instance ID.
*
* \param timeout_us
* Timeout in microseconds.
*
* \return \ref spi_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spi_status_en spi_dma_xfer_done(spi_instance_en id, uint32_t timeout_us);
#endif /* CONFIG_MODULE_DMA_ENABLED */

/** \} group_spi_high_level_functions */

/** \} group_spi_driver */

#ifdef __cplusplus
}
#endif

#endif /* SPI_H */
