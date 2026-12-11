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


#ifndef _SDIO_H_
#define _SDIO_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                                     Include Files
*******************************************************************************/

#include <stdbool.h>
#include <stddef.h>
#include "sdio_registers.h"
#include "syna_device.h"
#include "io_expander.h"
#include "logger.h"
#include "cache.h"
#include "clk.h"

/***************************************************************************//**
 * \defgroup group_sdio_driver SDIO
 * \ingroup api_ref
 * \addtogroup group_sdio_driver
 * \{
 * Driver for SDIO peripheral
 *
 * The SDIO driver provides functions to configure and control SDIO
 * functionalities for communication with SD cards and I/O Devices. Features include:
 * * Command and data transfer initialization
 * * Card status and information retrieval
 * * Write protection control
 * * Error handling and interrupt status
 *
 * 
********************************************************************************
* \section group_sdio_configuration Configuration Considerations
********************************************************************************
 * To initialize and use the SDIO driver:
 * - Call ::sdio_init to initialize the SDIO host controller.
 * - Use ::sdio_send_command to send commands to the SD card.
 * - Use ::sdio_init_data_transfer for data read/write operations.
 * 
 * \subsubsection PINMUX_CONFIG SDIO Pinmux Configuration
 * Configures the pin multiplexing for the SDIO interface to ensure proper routing of signals.
 * \snippet snippets/sdio_snippet.c PINMUX_CONFIG
 * 
********************************************************************************
* \section group_sd_card SD Card
********************************************************************************
 * \subsubsection SDIO_INIT SDIO Init Operation
 * Initializes the SDIO module and prepares it for communication.
 * \snippet snippets/sdio_snippet.c SDIO_INIT
 * 
 * \subsubsection SDIO_CONFIG SDIO Host Configuration and Initialization.
 * Sets up the host-side configuration, including DMA type and initializes the SDIO interface.
 * \snippet snippets/sdio_snippet.c SDIO_CONFIG
 * 
 * \subsubsection SDIO_SD_CARD_INIT  SDIO SD Card Configuration and Initialization.
 * Initializes the SD card connected to the specified SDIO instance
 * \snippet snippets/sdio_snippet.c SDIO_SD_CARD_INIT
 * 
 * \subsubsection SDIO_WRITE_OPERATION SDIO SD Card Write Operation.
 * Writes a data block to the SD card using the SDIO interface.
 * \snippet snippets/sdio_snippet.c SDIO_WRITE_OPERATION
 * 
 * \subsubsection SDIO_READ_OPERATION SDIO SD Card Read Operation.
 * Reads a data block from the SD card using the SDIO interface.
 * \snippet snippets/sdio_snippet.c SDIO_READ_OPERATION
 * 
********************************************************************************
* \section group_io_device I/O Device
********************************************************************************
 * \subsubsection SDIO_INIT_IO SDIO Init Operation
 * Initializes the SDIO module and prepares it for communication.
 * \snippet snippets/sdio_snippet.c SDIO_INIT_IO
 * 
 * \subsubsection SDIO_HOST_INIT_TEST SDIO Host Configuration and Initialization.
 * Sets up the host-side configuration, including DMA type and initializes the SDIO interface.
 * \snippet snippets/sdio_snippet.c SDIO_HOST_INIT_TEST
 * 
 * \subsubsection SDIO_DEVICE_INIT_TEST  SDIO I/O Device Configuration and Initialization.
 * Initializes the I/O Device connected to the specified SDIO instance
 * \snippet snippets/sdio_snippet.c SDIO_DEVICE_INIT_TEST
 * 
 * \subsubsection SDIO_CMD52_OPERATION Command 52 Operation.
 * Performs single-byte read/write to a specific register address in the I/O device.
 * \snippet snippets/sdio_snippet.c SDIO_CMD52_OPERATION
 * 
 * \subsubsection SDIO_CMD53_OPERATION Command 53 Operation.
 * Performs multi-byte (or block) read or write transfer between the host and the I/O device.
 * \snippet snippets/sdio_snippet.c SDIO_CMD53_OPERATION
 * 
 * \subsection section11 Cache Handling for SDIO Operations
 * 
 * \subsubsection section12 cache_clean_addr
 * - Before an SD Card write operation, cache_clean_addr is called to ensure that any data modified
 * in the CPU's cache for the transmit buffer is written back to main memory. This is crucial
 * because the SDIO controller, when using DMA, reads directly from main memory, bypassing
 * the CPU's cache.
 * \subsubsection section13 cache_invalidate_addr
 * - After an SD Card read operation, cache_invalidate_addr is called to invalidate the CPU's data 
 * cache entries for the receive buffer. This ensures that the CPU will read the newly updated data
 * from main memory, as the SDIO controller (via DMA) writes directly to main memory, bypassing
 * the CPU's cache.
 * 
 * \subsubsection section14 Note:
 * Incase SDIO DMA is enabled, do not place the read/write data buffers in the
 * DTCM region as SDIO DMA does not have access to it.
 *
 * 
 ********************************************************************************
 * \defgroup group_sdio_macros Macro Definitions
 * \defgroup group_sdio_enums Enumerated Types
 * \defgroup group_sdio_type_definitions Data Structures
 * \defgroup group_sdio_functions Functions
 */

/*******************************************************************************
* Macro definitions
*******************************************************************************/
/**
 * \addtogroup group_sdio_macros
 * \{
 * \brief Macro Definitions for SDIO Driver
 */
#if (CONFIG_SDIO_HOST_DMA_TYPE == 2)  /* ADMA */
#define SDIO_MIN_DMA_TXR_LIMIT          (SDIO_DMA_TXR_BLOCK_SIZE)
#define ALIGN(n, align)                 (((n)+((align) - 1)) & (~((align) - 1)))
#endif

#define SDIO_BLOCK_SIZE               (512UL) /**< The SD memory card block size. */

#define SDIO_SDSC_ADDR_SHIFT          (9U)    /**< This constant is used to get the
                                               * address for the SDSC card using the
                                               * shift operation instead of multiply to 512.
                                               */

/* SD output clock. */
#define SDIO_CLK_400K                 (400UL * 1000UL)          /**< Clk = 400 kHz. */
#define SDIO_CLK_10M                  (10UL * 1000UL * 1000UL) 	/**< Clk = 10 MHz. */
#define SDIO_CLK_20M                  (20UL * 1000UL * 1000UL) 	/**< Clk = 20 MHz. */
#define SDIO_CLK_25M                  (25UL * 1000UL * 1000UL) 	/**< Clk = 25 MHz. */
#define SDIO_CLK_50M                  (50UL * 1000UL * 1000UL) 	/**< Clk = 50 MHz. */
#define SDIO_CLK_100M                 (100UL * 1000UL * 1000UL) /**< Clk = 100 MHz. */

#define SDIO_CLK_RAMP_UP_TIME_MS      (100UL)  /**< The host power ramp up time. */

#ifndef SDIO_CLK_RAMP_UP_TIME_US_WAKEUP     /**< Define of the SDIO_CLK_RAMP_UP_TIME_US_WAKEUP
                                             * suppresses SDIO_CLK_RAMP_UP_TIME_MS_WAKEUP
                                             */

#ifndef SDIO_CLK_RAMP_UP_TIME_MS_WAKEUP     /**< This is legacy constant.
                                             * It is left here just for backward compatibility.
                                             * Do not use it in new designs.
                                             */

#define SDIO_CLK_RAMP_UP_TIME_US_WAKEUP (1U)  /**< The default host power ramp up time during
                                               * wake up from deep sleep.
                                               */
#else
#define SDIO_CLK_RAMP_UP_TIME_US_WAKEUP (SDIO_CLK_RAMP_UP_TIME_MS_WAKEUP * 1000U)
#endif /* !defined SDIO_CLK_RAMP_UP_TIME_MS_WAKEUP */
#endif /* !defined SDIO_CLK_RAMP_UP_TIME_US_WAKEUP */


#define SDIO_INIT_CLK_FREQUENCY_KHZ   (400U)  /**< The CLK frequency in kHz during card
                                               * initialization
                                               */
#define SDIO_3_PERIODS_US             (((1000U * 3U) / SDIO_INIT_CLK_FREQUENCY_KHZ) + 1U)

#define SDIO_CARD_IDLE                (0x0UL)  /**< The card idle state. */
#define SDIO_CARD_READY               (0x1UL)  /**< The card ready state. */
#define SDIO_CARD_IDENT               (0x2UL)  /**< The card identification state. */
#define SDIO_CARD_STBY                (0x3UL)  /**< The card stand-by state. */
#define SDIO_CARD_TRAN                (0x4UL)  /**< The card transition state. */
#define SDIO_CARD_DATA                (0x5UL)  /**< The card sending-data state. */
#define SDIO_CARD_RCV                 (0x6UL)  /**< The card receive-data state. */
#define SDIO_CARD_PRG                 (0x7UL)  /**< The card programming state. */
#define SDIO_CARD_DIS                 (0x8UL)  /**< The card disconnect state. */

#define SDIO_CMD13_OUT_OF_RANGE       (31U) /**< The command's argument is out of range. */
#define SDIO_CMD13_ADDRESS_ERROR      (30U) /**< The address does not match the block length. */
#define SDIO_CMD13_BLOCK_LEN_ERROR    (29U) /**< The block length is not allowed for this card. */
#define SDIO_CMD13_ERASE_SEQ_ERROR    (28U) /**< An error in the sequence of erase
                                             * commands occurred.
                                             */
#define SDIO_CMD13_ERASE_PARAM        (27U) /**< An invalid selection of write blocks for
                                             * erase occurred.
					                         */
#define SDIO_CMD13_WP_VIOLATION       (26U) /**< The host attempts to write to a protected block
                                             * or to the permanent write-protected card.
                                             */
#define SDIO_CMD13_CARD_IS_LOCKED     (25U) /**< The card is locked by the host. */
#define SDIO_CMD13_LOCK_ULOCK_FAILED  (24U) /**< A sequence or password error occurred
                                             * has been detected in the lock/unlock card command.
                                             */
#define SDIO_CMD13_COM_CRC_ERROR      (23U) /**< The CRC of the previous command failed. */
#define SDIO_CMD13_ILLEGAL_COMMAND    (22U) /**< The command is not legal for the card state. */
#define SDIO_CMD13_CARD_ECC_FAILED    (21U) /**< The card internal ECC failed. */
#define SDIO_CMD13_CC_ERROR           (20U) /**< An internal card-controller error. */
#define SDIO_CMD13_ERROR              (19U) /**< A general or unknown error occurred. */
#define SDIO_CMD13_CSD_OVERWRITE      (16U) /**< Can be either one of the following
                                             * errors:
                                             * - The read only section of the CSD
                                             * does not match the card content.
                                             * - An attempt to reverse the copy (set
                                             * as original) or permanent WP
                                             * (unprotected) bits was made.
                                             */
#define SDIO_CMD13_WP_ERASE_SKIP      (15U) /**< Set when only partial address space
                                             * was erased due to existing write protected blocks
                                             * or a temporary or permanent write protected
                                             * card was erased.
                                             */

#define SDIO_CMD13_CARD_ECC_DISABLED  (14U) /**< The command has been executed
                                             * without using the internal ECC.
                                             */

#define SDIO_CMD13_CURRENT_STATE      (9U)  /**< The state of the card. */
#define SDIO_CMD13_READY_FOR_DATA     (8U)  /**< The buffer is empty on the bus. */
#define SDIO_CMD13_APP_CMD            (5U)  /**< The card will expect ACMD, or an
                                             * indication that the command has
                                             * been interpreted as ACMD.
                                             */
#define SDIO_CMD13_AKE_SEQ_ERROR      (3U)  /**< Error in the sequence of the
                                             * authentication process.
                                             */

#define SDIO_CMD13_CURRENT_STATE_MSK  (0x00001E00UL) /**< The current state mask of the card. */




/**
 * Command complete. In SD mode, this event is set
 * after detecting the end bit of a response except for Auto CMD12 and Auto CMD23.
 * This event is not generated when the Response Interrupt is disabled.
 */
#define SDIO_CMD_COMPLETE            (0x0001U)

/**
 * Transfer complete. This event is set when a read/write
 * transfer and a command with the Busy Status are completed.
 */
#define SDIO_XFER_COMPLETE           (0x0002U)

/**
 * Block gap. This event is set when both read/write
 * transactions are stopped at the block gap due to a
 * Stop-at-Block-Gap Request.
 */
#define SDIO_BGAP                    (0x0004U)

/**
 * DMA Interrupt. This event is set if the Host Controller
 * detects a SDMA Buffer Boundary during a transfer.
 * For ADMA, the Host controller generates this
 * interrupt by setting the Int field in the
 * descriptor table.
 * This interrupt is not generated after a Transfer
 * Complete.
 */
#define SDIO_DMA_INTERRUPT           (0x0008U)

/**
 * The Buffer Write is ready. This event is set if
 * the Buffer Write Enable changes from 0 to 1.
 */
#define SDIO_BUF_WR_READY            (0x0010U)

/**
 * The Buffer Read is ready. This event is set if
 * the Buffer Read Enable changes from 0 to 1.
 */
#define SDIO_BUF_RD_READY            (0x0020U)

/**
 * Card insertion. This event is set if
 * the Card Inserted in the Present State
 * register changes from 0 to 1.
 */
#define SDIO_CARD_INSERTION          (0x0040U)

/**
 * Card removal. This event is set if
 * the Card Inserted in the Present State
 * register changes from 1 to 0.
 */
#define SDIO_CARD_REMOVAL            (0x0080U)

/**
 * The Card interrupt. This event reflects the
 * synchronized value of DAT[1] Interrupt Input for SD Mode
 */
#define SDIO_CARD_INTERRUPT          (0x0100U)

/**
 * FX event.
 * This status is set when R[14] of the response register is set to 1
 * and Response Type R1/R5 is set to 0 in the Transfer Mode
 * register. This interrupt is used with the response check function.
 */
#define SDIO_FX_EVENT                (0x2000U)

/**
 * Error Interrupt.
 * If any of the bits in the Error Interrupt Status
 * register are set, then this bit is set.
 */
#define SDIO_ERR_INTERRUPT           (0x8000U)

/**
 * Current Limit error.
 * The SD Host driver does not support this function,
 * this bit is always set to 0.
 */
#define SDIO_CUR_LMT_ERR             (0x0080U)

/**
 * ADMA error.
 * This bit is set when the Host Controller detects an error during
 * an ADMA-based data transfer. The possible reasons for an error:
 * * An error response is received from the System bus;
 * * ADMA2 Descriptors are invalid;
 * * CQE Task or Transfer descriptors are invalid.
 * When an error occurs, the state of the ADMA is saved in the
 * ADMA Error Status register.
 */
#define SDIO_ADMA_ERR                (0x0200U)

/**
 * Tuning error.
 * The SD Host driver does not support this function.
 */
#define SDIO_TUNING_ERR              (0x0400U)

/**
 * DAT[7:4] Line Signal Level.
 * These bits are used to check the DAT line level to recover from
 * errors and for debugging. These bits reflect the value of the
 * sd_dat_in (upper nibble) signal.
 */
#define SDIO_DAT_7_4                 (0x000000F0UL)

/**
 * Buffer Write Enable.
 * This bit is used for non-DMA transfers. This bit is set if space
 * is available for writing data.
 */
#define SDIO_BUF_WR_ENABLE           (0x00000400UL)

/**
 * Buffer Read Enable.
 * This bit is used for non-DMA transfers. This bit is set if valid
 * data exists in the Host buffer.
 */
#define SDIO_BUF_RD_ENABLE           (0x00000800UL)

/**
 * Card Inserted.
 * This bit indicates whether a card has been inserted. The
 * Host Controller debounces this signal so that the Host Driver
 * does not need to wait for the signal to stabilize.
 */
#define SDIO_CARD_INSERTED           (0x00010000UL)

/**
 * Card Stable.
 * This bit indicates the stability of the Card Detect Pin Level. A
 * card is not detected if this bit is set to 1 and the value of the
 * CARD_INSERTED bit is 0.
 */
#define SDIO_CARD_STABLE             (0x00020000UL)

/**
 * Card Detect Pin Level.
 * This bit reflects the inverse synchronized value of the
 * card_detect_n signal.
 */
#define SDIO_CARD_DETECT_PIN_LEVEL   (0x00040000UL)

/**
 * Write Protect Switch Pin Level.
 * This bit is supported only for memory and combo cards. This
 * bit reflects the synchronized value of the card_write_prot
 * signal.
 */
#define SDIO_WR_PROTECT_SW_LVL       (0x00080000UL)

/**
 * DAT[3:0] Line Signal Level.
 * This bit is used to check the DAT line level to recover from
 * errors and for debugging. These bits reflect the value of the
 * sd_dat_in (lower nibble) signal.
 */
#define SDIO_DAT_3_0                 (0x00F00000UL)

/**
 * DAT[0] Line Signal Level.
 * This bit is used to check the DAT0 line level to check R1b
 * response. This bit reflects the value of the sd_dat_in[0]
 * signal.
 */
#define SDIO_DAT_0_Msk               (0x00100000UL)

/**
 * Command-Line Signal Level.
 * This bit is used to check the CMD line level to recover from
 * errors and for debugging. These bits reflect the value of the
 * sd_cmd_in signal.
 */
#define SDIO_CMD_LINE_LVL            (0x01000000UL)

/**
 * Host Regulator Voltage Stable.
 * This bit is used to check whether the host regulator voltage is
 * stable for switching the voltage of UHS-I mode. This bit
 * reflects the synchronized value of the host_reg_vol_stable
 * signal.
 */
#define SDIO_HOST_REG_VOL            (0x02000000UL)

/**
 * Command Not Issued by Error.
 * This bit is set if a command cannot be issued after setting
 * the command register due to an error except an Auto
 * CMD12 error.
 */
#define SDIO_CMD_ISSU_ERR            (0x08000000UL)

/**
 * Sub Command Status.
 * This bit is used to distinguish between a main command and
 * a sub command status.
 */
#define SDIO_SUB_CMD_STAT            (0x10000000UL)
/** \} group_sdio_macros */

/******************************************************************************
 * Enumerations
 *****************************************************************************/

/**
 * \addtogroup group_sdio_enums
 * \{
 * \brief Enumerated Types for SDIO Driver
 */

/**
 * \brief SD command types.
 */
typedef enum
{
    SDIO_CMD_NORMAL     = 0U,  /**< Other commands */
    SDIO_CMD_SUSPEND    = 1U,  /**< CMD52 for writing "Bus Suspend" in CCCR */
    SDIO_CMD_RESUME     = 2U,  /**< CMD52 for writing "Function Select" in CCCR */
    SDIO_CMD_ABORT      = 3U   /**< CMD12, CMD52 for writing "I/O Abort" in CCCR */
}sdio_cmd_type_en;

/**
 * \brief SD Host auto command enable selection..
 */
typedef enum
{
    SDIO_AUTO_CMD_NONE  = 0U,  /**< Auto command disable. */
    SDIO_AUTO_CMD_12    = 1U,  /**< Auto command 12 enable. */
    SDIO_AUTO_CMD_23    = 2U,  /**< Auto command 23 enable. */
    SDIO_AUTO_CMD_AUTO  = 3U   /**< Auto command Auto enable. */
}sdio_auto_cmd_en;

/**
 * \brief SD Host reset types.
 */
typedef enum
{
    SDIO_RESET_DATALINE = 0U,  /**< Reset the data circuit only. */
    SDIO_RESET_CMD_LINE = 1U,  /**< Reset the command circuit only. */
    SDIO_RESET_ALL      = 2U   /**< Reset the whole SD Host controller. */
}sdio_reset_en;

/**
 * \brief SD Host error interrupt types..
 */
typedef enum
{
    SDIO_ADMA_ST_STOP   = 0U,   /**< Stop DMA - The SYS_ADR register points to
                                 * a location next to the error descriptor.
                                 */

    SDIO_ADMA_ST_FDS    = 1U,   /**< Fetch Descriptor - The SYS_ADR register
                                 * points to the error descriptor.
                                 */

    SDIO_ADMA_ST_TFR    = 3U,   /**< Transfer Data - SYS_ADR register points
                                 * to a location next to the error descriptor.
                                 */

    SDIO_ADMA_LEN_ERR   = 4U   /**< The ADMA Length Mismatch error. */
}sdio_adma_error_en;

/**
 * \brief Auto CMD Status error codes.
 */
typedef enum
{
    SDIO_AUTO_CMD12_NOT_EXEC         = 0U,  /**< Auto CMD12 Not Executed. */
    SDIO_AUTO_CMD_TOUT_ERR           = 1U,  /**< Auto CMD Timeout Error. */
    SDIO_AUTO_CMD_CRC_ERR            = 2U,  /**< Auto CMD CRC Error. */
    SDIO_AUTO_CMD_EBIT_ERR           = 3U,  /**< Auto CMD End Bit Error. */
    SDIO_AUTO_CMD_IDX_ERR            = 4U,  /**< Auto CMD Index Error. */
    SDIO_AUTO_CMD_RESP_ERR           = 5U,  /**< Auto CMD Response Error. */
    SDIO_CMD_NOT_ISSUED_AUTO_CMD12   = 7U   /**< Command Not Issued By Auto CMD12 Error. */
} sdio_auto_cmd_status_en;

/**
 * \brief SD host error codes
 */
typedef enum
{
    SDIO_OK                          = 0U,   /**< Successful. */
    SDIO_ERROR                       = 1U,   /**< Non-specific error code. */
    SDIO_ERROR_INVALID_PARAMETER     = 2U,   /**< The provided parameter is not valid. */
    SDIO_ERROR_OPERATION_IN_PROGRESS = 3U,   /**< A conflicting or requested operation is
                                              * still in progress.
                                              */
    SDIO_ERROR_UNINITIALIZED         = 4U,   /**< The module (or part of it) was not
                                              * initialized properly.
                                              */
    SDIO_ERROR_TIMEOUT               = 5U,   /**< A Time Out error occurred */
    SDIO_ERROR_UNUSABLE_CARD         = 6U,   /**< The card is unusable. */
    SDIO_ERROR_DISCONNECTED          = 7U,   /**< The card is disconnected. */
    SDIO_ERROR_CRC                   = 8U,   /**< CRC failed */
    SDIO_ERROR_DATA_END_BIT          = 9U,   /**< Data enf bit error */
    SDIO_ERROR_GENERAL               = 10U,  /**< resource initialization fails */
    SDIO_ERROR_NOT_SUPPORTED         = 11U,  /**< No hardware support */
    SDIO_ERROR_DATA_INTEGRITY        = 12U,   /**< Data integrity error*/
    SDIO_ERROR_CMD_LINE_BUSY        = 13U,   /**< Command line is busy */
    SDIO_ERROR_DATA_LINE_BUSY       = 14U   /**< Data line is busy */
} sdio_status_en;

/**
 * \brief The widths of the data bus.
 */
typedef enum
{
    SDIO_BUS_WIDTH_1_BIT              = 0U,  /**< The 1-bit mode data transfer width.*/
    SDIO_BUS_WIDTH_4_BIT              = 1U,  /**< The 4-bit mode data transfer width.*/
} sdio_bus_width_en;

/**
 * \brief The bus speed modes.
 */
typedef enum
{
    SDIO_BUS_SPEED_DEFAULT      = 0U,  /**< Default Speed mode: 3.3V signaling at 25 MHz SDClk. */
    SDIO_BUS_SPEED_HIGHSPEED    = 1U,  /**< High Speed mode: 3.3V signaling at 50 MHz SDClk. */
    SDIO_BUS_SPEED_SDR12_5      = 2U,  /**< SDR12: UHS-I (1.8V signaling) at 25 MHz
                                        * SDClk (12.5 MB/sec).
                                        */
    SDIO_BUS_SPEED_SDR25        = 3U,  /**< SDR25: UHS-I (1.8V signaling) at 50 MHz
                                        * SDClk (25 MB/sec).
                                        */
    SDIO_BUS_SPEED_SDR50        = 4U,  /**< SDR50: UHS-I (1.8V signaling) at 100 MHz
                                        * SDClk (50 MB/sec).
                                        */
} sdio_bus_speed_mode_en;

/**
 * \brief Erase type.
 */
typedef enum
{
    SDIO_ERASE_ERASE               = 0U,  /**< The ERASE operation.*/
    SDIO_ERASE_DISCARD             = 1U,  /**< The DISCARD operation. */
    SDIO_ERASE_FULE                = 2U,  /**< The Full User Area Logical Erase (FULE) operation. */
    SDIO_ERASE_SECURE              = 3U,  /**< The secure purge according to
                                           * Secure Removal Type in EXT_CSD
                                           * on the erase groups identified by the
                                           * startAddr&endAddr parameters and
                                           * any copies of those erase groups.
                                           */
    SDIO_ERASE_SECURE_TRIM_STEP_2  = 4U,  /**< The secure purge operation on
                                           * the write blocks according to
                                           * Secure Removal Type in EXT_CSD
                                           * and copies of those write blocks
                                           * that were previously identified
                                           * using \ref sdio_sd_card_erase with
                                           * SDIO_ERASE_SECURE_TRIM_STEP_1
                                           */
    SDIO_ERASE_SECURE_TRIM_STEP_1  = 5U,  /**< Mark the write blocks, indicated
                                           * by the startAddr&endAddr parameters,
                                           * for secure erase.
                                           */
    SDIO_ERASE_TRIM                = 6U   /**< Trim the write blocks identified by
                                           * the startAddr&endAddr parameters. The controller
                                           * can perform the actual erase at convenient time.
                                           */
} sdio_erase_type_en;

/**
 * \brief Card type.
 */
typedef enum
{
    SDIO_SD               = 0U,  /**< The Secure Digital card (SD). */
    SDIO_SDIO             = 1U,  /**< The CD Input Output card (SDIO). */
    SDIO_COMBO            = 3U,  /**< The Combo card (SD + SDIO). */
    SDIO_UNUSABLE         = 4U,  /**< The unusable or not supported. */
} sdio_card_type_en;

/**
 * \brief The card capacity type.
 */
typedef enum
{
    SDIO_SDSC             = 0U,   /**< SDSC - Secure Digital Standard Capacity (up to 2 GB). */
    SDIO_SDHC             = 1U,   /**< SDHC - Secure Digital High Capacity (up to 32 GB). */
    SDIO_SDXC             = 2U,   /**< SDXC - Secure Digital Extended Capacity (up to 2 TB). */
    SDIO_UNSUPPORTED      = 4U    /**< Not supported. */
}sdio_card_capacity_en;

/**
 * \brief SDHC response types.
 */
typedef enum
{
    SDIO_RESPONSE_NONE    = 0U, /**< No Response
                                 *  - Length: 0 bytes
                                 *  - Example: CMD0 (GO_IDLE_STATE),
                                 *    CMD15 (GO_INACTIVE_STATE) */
    
    SDIO_RESPONSE_LEN_136 = 1U, /**< Response Length 136 (R2 type)
                                 *  - Length: 136 bits = 17 bytes
                                 *  - Example: CMD2 (ALL_SEND_CID), CMD9 (SEND_CSD) */
    
    SDIO_RESPONSE_LEN_48  = 2U, /**< Response Length 48 (R1, R3, R6, R7 types)
                                 *  - Length: 48 bits = 6 bytes
                                 *  - Example: 
                                 *      R1: CMD13 (SEND_STATUS)
                                 *      R3: CMD58 (READ_OCR)
                                 *      R6: CMD3 (SEND_RELATIVE_ADDR)
                                 *      R7: CMD8 (SEND_IF_COND) */
    
    SDIO_RESPONSE_LEN_48B = 3U, /**< Response Length 48 with Busy (R1b type)
                                 *  - Length: 48 bits + Busy signal on DAT0
                                 *  - Example: CMD7 (SELECT/DESELECT_CARD),
                                 *   CMD12 (STOP_TRANSMISSION) */
} sdio_response_type_en;


/**
 * \brief The DMA type enum
 */
typedef enum
{
    SDIO_DMA_SDMA         = 0U, /**< SDMA mode. */
    SDIO_DMA_ADMA2        = 2U, /**< ADMA2 mode. */
}sdio_dma_type_en;

/**
 * \brief Write Protect type enum.
 */
typedef enum
{
    SDIO_PERMANENT         = 0U, /**< The permanent write protect. */
    SDIO_ENABLE_TEMPORARY  = 1U, /**< The temporary write protect. */
    SDIO_DISABLE_TEMPORARY = 2U  /**< Clear the temporary write protect. */
} sdio_write_protect_en;

/**
 * \brief Card status in R1 response type enum.
 */
typedef enum
{
    SDIO_AKE_SEQ_ERROR_R1_RESP         = 3U,  /**< Error in the sequence of the authentication
                                               * process.
                                               */
    SDIO_APP_CMD_R1_RESP               = 5U,  /**< The card will expect ACMD, or an indication that
                                               * the command has been interpreted as ACMD.
                                               */
    SDIO_FX_EVENT_R1_RESP              = 6U,  /**< Extension Functions may set this bit to get host
                                               * to deal with events.
                                               */
    SDIO_READY_FOR_DATA_R1_RESP        = 8U,  /**< Corresponds to buffer empty signaling on
                                               * the bus.
                                               */
    SDIO_CURRENT_STATE_0_R1_RESP       = 9U,  /**< The state of the card when receiving the command.
                                               * The four bits are interpreted as a binary coded
                                               * number between 0 and 15. It is 0th bit.
                                               */
    SDIO_CURRENT_STATE_1_R1_RESP       = 10U, /**< The state of the card when receiving the command.
                                               * The four bits are interpreted as a binary coded
                                               * number between 0 and 15. It is 1st bit.
                                               */
    SDIO_CURRENT_STATE_2_R1_RESP       = 11U, /**< The state of the card when receiving the command.
                                               * The four bits are interpreted as a binary coded
                                               * number between 0 and 15. It is 2nd bit.
                                               */
    SDIO_CURRENT_STATE_3_R1_RESP       = 12U, /**< The state of the card when receiving the command.
                                               * The four bits are interpreted as a binary coded
                                               * number between 0 and 15. It is 3rd bit.
                                               */
    SDIO_ERASE_RESET_R1_RESP           = 13U, /**< It indicates if an erase sequence was cleared
                                               * before executing because an out of erase sequence
                                               * command was received.
                                               */
    SDIO_CARD_ECC_DISABLED_R1_RESP     = 14U, /**< It indicates if the command has been executed
                                               * without using the internal ECC.
                                               */
    SDIO_WP_ERASE_SKIP_R1_RESP         = 15U, /**< It is set when only partial address space was
                                               * erased due to existing write protected blocks
                                               * or the temporary or permanent write protected
                                               * card was erased.
                                               */
    SDIO_CSD_OVERWRITE_R1_RESP         = 16U, /**< It indicates read only section of the CSD does
                                               * not match the card content or there was an attempt
                                               * to reverse the copy or permanent WP bits was made.
                                               */
    SDIO_ERROR_R1_RESP                 = 19U, /**< A general or an unknown error occurred during
                                               * the operation.
                                               */
    SDIO_CC_ERROR_R1_RESP              = 20U, /**< Internal card controller error. */
    SDIO_CARD_ECC_FAILED_R1_RESP       = 21U, /**< Card internal ECC was applied but failed to
                                               * correct the data.
                                               */
    SDIO_ILLEGAL_COMMAND_R1_RESP       = 22U, /**< Command  not  legal  for  the  card. */
    SDIO_COM_CRC_ERROR_R1_RESP         = 23U, /**< The CRC check of the previous command failed. */
    SDIO_LOCK_UNLOCK_FAILED_R1_RESP    = 24U, /**< Set when a sequence or password error has been
                                               * detected in lock/unlock card command.
                                               */
    SDIO_CARD_IS_LOCKED_R1_RESP        = 25U, /**< When set, signals that the card is locked
                                               * by the host.
                                               */
    SDIO_WP_VIOLATION_R1_RESP          = 26U, /**< Set when the host attempts to write to a protected
                                               * block or to the temporary or permanent write
                                               * protected card.
                                               */
    SDIO_ERASE_PARAM_R1_RESP           = 27U, /**< An invalid selection of write-blocks for erase
                                               * occurred.
                                               */
    SDIO_ERASE_SEQ_ERROR_R1_RESP       = 28U, /**< An error in the sequence of erase commands
                                               * occurred.
                                               */
    SDIO_BLOCK_LEN_ERROR_R1_RESP       = 29U, /**< The transferred block length is not allowed
                                               * for this card,or the number of transferred
                                               * bytes does not match the block length.
                                               */
    SDIO_ADDRESS_ERROR_R1_RESP         = 30U, /**< A misaligned address which did not match the
                                               * block length was used in the command.
                                               */
    SDIO_OUT_OF_RANGE_R1_RESP          = 31U, /**< The command's argument was out of the allowed
                                               * range for this card.
                                               */
} sdio_r1_response_en;

/** \} group_sdio_enums */

/*******************************************************************************
* Type Definitions
*******************************************************************************/
/**
 * \addtogroup group_sdio_type_definitions
 * \{
 * \brief Data Structures for SDIO Driver
 */

#if (CONFIG_SDIO_HOST_DMA_TYPE == 2)  /* ADMA */
 typedef struct sdio_adma_desc
{
    unsigned int valid         :1;
    unsigned int end        :1;
    unsigned int interrupt    :1;
    unsigned int zero        :1;
    unsigned int act1        :1;
    unsigned int act2        :1;
    unsigned int resvered    :10;
    unsigned int length        :16;
    unsigned int addr;
} sdio_adma_desc, *sdio_adma_desc_ptr;
#endif

/**
 * \brief SD Host initialization configuration structure.
 */
typedef struct
{
	sdio_dma_type_en      	dmaType;          /**< Selects the DMA type to be used 
                                               * (e.g., SDMA, ADMA2). 
                                               */
}sdio_config_t;

/**
 * \brief SD card configuration structure.
 */
typedef struct
{
    bool                    lowVoltageSignaling;/**< If true, the host supports 1.8V signaling
                                                 * for UHS-I cards. 
                                                 */
    sdio_bus_width_en       busWidth;           /**< The desired bus width for data transfer */
    sdio_card_type_en       *cardType;          /**< Pointer to store the detected card type
                                                 * (SD, SDIO, Combo, or Unusable). 
                                                 */
    uint32_t                *rca;               /**< Pointer to where the Relative Card Address
                                                 * (RCA) of the card will be stored. 
                                                 */
    sdio_card_capacity_en   *cardCapacity;      /**< Stores the card capacity type (SDSC,
                                                 * SDHC, SDXC, or Unsupported). 
                                                 */
    uint32_t                clockSpeed;         /**< Configures the SDIO clock speed in Hz. */
    uint32_t                busSpeed;           /**< Configures the bus speed mode (e.g., Default,
                                                 * High Speed, SDR50). 
                                                 */
}sdio_sd_card_config_t;


/**
 * \brief SD Host command configuration structure.
 */
typedef struct
{
    uint32_t                  commandIndex;      	        /**< The index of the command to be 
                                                             * sent (e.g., 0 for CMD0). 
                                                             */
    uint32_t                  commandArgument;              /**< The argument for the command,
                                                             * specific to each command. 
                                                             */
    bool                      enableCrcCheck;               /**< Enables or disables CRC check on 
                                                             * the command response. 
                                                             */
    bool                      enableAutoResponseErrorCheck; /**< If true, hardware automatically 
                                                             * checks the response for errors. 
                                                             */
    sdio_response_type_en 	  respType;          	        /**< The expected response type 
                                                             * (e.g., R1, R2, R3, R6, R7). 
                                                             */
    bool                      enableIdxCheck;    	        /**< Enables or disables index check
                                                             * of the response. 
                                                             */
    bool                      dataPresent;       	        /**< True if data transfer is expected
                                                             * on DAT lines; false for CMD-only 
                                                             * operations. 
                                                             */
    sdio_cmd_type_en           cmdType;                     /**< The type of command (Normal,
                                                             * Suspend, Resume, Abort). 
                                                             */
} sdio_cmd_config_t;

/**
 * \brief The SD Host data transfer configuration structure.
 */
typedef struct
{
    uint32_t                  blockSize;            /**< The size of each data block in bytes. */
    uint32_t                  numberOfBlock;        /**< The number of blocks to be transferred. */
    bool                      enableDma;            /**< Enables or disables DMA for the data
                                                     * transaction. 
                                                     */
    bool                      blockMode;           /**< True for block mode transfer; false for
                                                     * byte mode transfer. 
                                                     */
    sdio_auto_cmd_en          autoCommand;          /**< Selects if and which auto commands
                                                     * (e.g., CMD12, CMD23) are used. 
                                                     */
    bool                      read;                 /**< True for a read operation from card;
                                                     * false for a write operation to card. 
                                                     */
    uint32_t*                 data;                 /**< Pointer to the data buffer for 
                                                     * send/receive, or to the DMA descriptor. 
                                                     */
    uint32_t                  dataTimeout;          /**< The timeout value in clock cycles for 
                                                     * the data transfer. 
                                                     */
    bool                      enableIntAtBlockGap;  /**< Enables interrupt generation at block gaps
                                                     * during multi-block transfers. 
                                                     */
    bool                      enReliableWrite;      /**< Enables reliable write mechanism for cards
                                                     * that support it. 
                                                     */
#if (CONFIG_SDIO_HOST_DMA_TYPE == 2)  /* ADMA */
    uint32_t                  byteCnt;
#endif
}sdio_data_config_t;

/**
 * \brief SD Host Write/Read structure.
 */
typedef struct
{
    uint32_t*                 data;            /**< Pointer to the data buffer for the write
                                                * or read operation. 
                                                */
    uint32_t                  address;         /**< The starting address on the SD card for
                                                * the operation. 
                                                */
    uint32_t                  numberOfBlocks;  /**< The number of blocks to write or read. */
    sdio_auto_cmd_en          autoCommand;     /**< Selects if and which auto commands are used
                                                * (e.g., CMD12, CMD23). 
                                                */
    uint32_t                  dataTimeout;     /**< The timeout value in clock cycles for
                                                * the data transfer. 
                                                */
    bool                      enReliableWrite; /**< For cards, enables the reliable 
                                                * write feature. 
                                                */
    bool                      enableDma;       /**< Enables or disables DMA for the transaction. */
} sdio_write_read_config_t;
/** \} group_sdio_type_definitions */


/*******************************************************************************
* Function Prototypes
*******************************************************************************/
/**
 * \addtogroup group_sdio_functions
 * \{
 * \brief Functions for SDIO Driver
 */

/* High level section */

/*******************************************************************************
* Function Name: sdio_init
****************************************************************************//**
*
* Initializes the specified SDIO host controller. This function typically
* enables clocks and performs basic register configuration for the SDIO
* peripheral. This function must be called before any other SDIO function is used.
*
* \param id
* SDIO instance ID.
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*******************************************************************************/

sdio_status_en sdio_init(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_deinit
****************************************************************************//**
*
* Deinitializes the specified SDIO host controller. This typically disables
* clocks and resets the peripheral.
*
* \param id
* SDIO instance ID.
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*******************************************************************************/
sdio_status_en sdio_deinit(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_enable
****************************************************************************//**
*
* Enables the specified SDIO host controller.
*
* \param id
* SDIO instance ID.
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*******************************************************************************/
sdio_status_en sdio_enable(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_disable
****************************************************************************//**
*
* Disables the specified SDIO host controller.
*
* \param id
* SDIO instance ID.
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_disable(sdio_instance_en id);


/*******************************************************************************
* Function Name: sdio_config
****************************************************************************//**
*
* Configures the SDIO host controller with the provided settings.
*
* \param id
* SDIO instance ID.
*
* \param config
* Pointer to the SDIO initialization configuration structure (\ref sdio_config_t).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_config(sdio_instance_en id,
                                      const sdio_config_t* config);


/*******************************************************************************
* Function Name: sdio_sd_card_init
****************************************************************************//**
*
* Initializes the SD card connected to the specified SDIO instance. This
* function handles the necessary steps to bring the SD card to an operational
* state, including power-up sequence, command issuance, and configuration.
*
* \param id
* SDIO instance ID.
*
* \param config
* Pointer to the SD card configuration structure (\ref sdio_sd_card_config_t).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_sd_card_init(sdio_instance_en id,
                                     sdio_sd_card_config_t *config);

/*******************************************************************************
* Function Name: sdio_sd_card_read
****************************************************************************//**
*
* Reads data from the SD card. This function can be used for single or multiple
* block reads based on the configuration provided.
*
* \param id
* SDIO instance ID.
*
* \param config
* Pointer to the read configuration structure (\ref sdio_write_read_config_t).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_sd_card_read(sdio_instance_en id,
                                     sdio_write_read_config_t *config);

/*******************************************************************************
* Function Name: sdio_sd_card_write
****************************************************************************//**
*
* Writes data to the SD card. This function can be used for single or multiple
* block writes based on the configuration provided.
*
* \param id
* SDIO instance ID.
*
* \param config
* Pointer to the write configuration structure (\ref sdio_write_read_config_t).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_sd_card_write(sdio_instance_en id,
                                      sdio_write_read_config_t *config);

/*******************************************************************************
* Function Name: sdio_sd_card_erase
****************************************************************************//**
*
* Erases a specified range of blocks on the SD card.
*
* \param id
* SDIO instance ID.
*
* \param startAddr
* Starting address for the erase operation.
*
* \param endAddr
* Ending address for the erase operation.
*
* \param eraseType
* Type of erase operation (\ref sdio_erase_type_en).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_sd_card_erase(sdio_instance_en id,
                          uint32_t startAddr,
                          uint32_t endAddr,
                          sdio_erase_type_en eraseType);

/*******************************************************************************
* Function Name: sdio_set_sd_clk_div
****************************************************************************//**
*
* Sets the SD clock divider for the specified SDIO instance. This controls
* the clock frequency provided to the SD card.
*
* \param id
* SDIO instance ID.
*
* \param clkDiv
* Clock divider value.
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_set_sd_clk_div(sdio_instance_en id, uint16_t clkDiv);

/*******************************************************************************
* Function Name: sdio_is_wp_set
****************************************************************************//**
*
* Checks if the write protection is set on the SD card connected to the
* specified SDIO instance.
*
* \param id
* SDIO instance ID.
*
* \return bool
* True if write protection is set, false otherwise.
*
*******************************************************************************/
bool sdio_is_wp_set(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_set_host_bus_width
****************************************************************************//**
*
* Sets the host bus width for the specified SDIO instance. This configures
* how many data lines are used for communication with the SD card.
*
* \param id
* SDIO instance ID.
*
* \param width
* Bus width to set (\ref sdio_bus_width_en).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_set_host_bus_width(sdio_instance_en id,
                                             sdio_bus_width_en width);

/*******************************************************************************
* Function Name: sdio_set_bus_width
****************************************************************************//**
*
* Sets the bus width for the SD card. This sends the appropriate command to
* the SD card to change its bus width mode.
*
* \param id
* SDIO instance ID.
*
* \param width
* Bus width to set (\ref sdio_bus_width_en).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_set_bus_width(sdio_instance_en id,sdio_bus_width_en width);

/*******************************************************************************
* Function Name: sdio_set_host_speed_mode
****************************************************************************//**
*
* Sets the host speed mode for the specified SDIO instance. This configures
* the host controller's operational speed.
*
* \param id
* SDIO instance ID.
*
* \param speedMode
* Bus speed mode to set (\ref sdio_bus_speed_mode_en).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_set_host_speed_mode(sdio_instance_en id,
                                             sdio_bus_speed_mode_en speedMode);

/*******************************************************************************
* Function Name: sdio_set_bus_speed_mode
****************************************************************************//**
*
* Sets the bus speed mode for the SD card. This sends the appropriate command
* to the SD card to change its speed mode.
*
* \param id
* SDIO instance ID.
*
* \param speedMode
* Bus speed mode to set (\ref sdio_bus_speed_mode_en).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_set_bus_speed_mode(sdio_instance_en id,
                                               sdio_bus_speed_mode_en speedMode);

/*******************************************************************************
* Function Name: sdio_sel_bus_voltage
****************************************************************************//**
*
* Selects the bus voltage for the SDIO interface. This is typically used for
* voltage switching operations (e.g., 3.3V to 1.8V).
*
* \param id
* SDIO instance ID.
*
* \param enable18VSignal
* True to enable 1.8V signaling, false for other voltages (e.g., 3.3V).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_sel_bus_voltage(sdio_instance_en id,
                                              bool enable18VSignal);

/*******************************************************************************
* Function Name: sdio_enable_card_voltage
****************************************************************************//**
*
* Enables the power supply to the SD card.
*
* \param id
* SDIO instance ID.
*
* \return void
*
*******************************************************************************/
void sdio_enable_card_voltage(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_disable_card_voltage
****************************************************************************//**
*
* Disables the power supply to the SD card.
*
* \param id
* SDIO instance ID.
*
* \return void
*
*******************************************************************************/
void sdio_disable_card_voltage(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_get_response
****************************************************************************//**
*
* Retrieves the response from the last SDIO command.
*
* \param id
* SDIO instance ID.
*
* \param responsePtr
* Pointer to a buffer to store the response.
*
* \param largeResponse
* True if a large response (e.g., R2) is expected, false for short responses.
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_get_response(sdio_instance_en id,
                                          uint32_t *responsePtr,
                                          bool largeResponse);

/*******************************************************************************
* Function Name: sdio_send_command
****************************************************************************//**
*
* Sends a command to the SD card.
*
* \param id
* SDIO instance ID.
*
* \param config
* Pointer to the command configuration structure (\ref sdio_cmd_config_t).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_send_command(sdio_instance_en id,
                                          sdio_cmd_config_t const *config);

/*******************************************************************************
* Function Name: sdio_init_data_transfer
****************************************************************************//**
*
* Initializes a data transfer operation (read or write) with the SD card.
*
* \param id
* SDIO instance ID.
*
* \param dataConfig
* Pointer to the data transfer configuration structure (\ref sdio_data_config_t).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_init_data_transfer(sdio_instance_en id,
                                              sdio_data_config_t const *dataConfig);

/*******************************************************************************
* Function Name: sdio_abort_transfer
****************************************************************************//**
*
* Aborts any ongoing data transfer operation.
*
* \param id
* SDIO instance ID.
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_abort_transfer(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_write_protect
****************************************************************************//**
*
* Sets or clears the write protection on the SD card.
*
* \param id
* SDIO instance ID.
*
* \param writeProtect
* Write protect state to set (\ref sdio_write_protect_en).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_write_protect(sdio_instance_en id,sdio_write_protect_en writeProtect);

/*******************************************************************************
* Function Name: sdio_get_card_status
****************************************************************************//**
*
* Retrieves the current status of the SD card.
*
* \param id
* SDIO instance ID.
*
* \return uint32_t
* The card status register value.
*
*******************************************************************************/
uint32_t sdio_get_card_status(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_get_ocr
****************************************************************************//**
*
* Retrieves the Operation Condition Register (OCR) value from the SD card.
*
* \param id
* SDIO instance ID.
* \param ocrReg
* Pointer to a variable where the OCR register value will be stored.
* \return uint32_t
* The OCR register value.
*
*******************************************************************************/
uint32_t sdio_get_ocr(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_get_cid
****************************************************************************//**
*
* Retrieves the Card Identification (CID) register from the SD card.
*
* \param id
* SDIO instance ID.
*
* \param cid
* Pointer to a buffer to store the CID register value (typically 4 32-bit words).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_get_cid(sdio_instance_en id, uint32_t *cid);

/*******************************************************************************
* Function Name: sdio_get_csd
****************************************************************************//**
*
* Retrieves the Card-Specific Data (CSD) register from the SD card.
*
* \param id
* SDIO instance ID.
*
* \param csd
* Pointer to a buffer to store the CSD register value (typically 4 32-bit words).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_get_csd(sdio_instance_en id,
                                      uint32_t *csd);

/*******************************************************************************
* Function Name: sdio_get_rca
****************************************************************************//**
*
* Retrieves the Relative Card Address (RCA) of the SD card.
*
* \param id
* SDIO instance ID.
*
* \return uint32_t
* The RCA value.
*
*******************************************************************************/
uint32_t sdio_get_rca(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_get_scr
****************************************************************************//**
*
* Retrieves the SD Configuration Register (SCR) from the SD card.
*
* \param id
* SDIO instance ID.
*
* \param scr
* Pointer to a buffer to store the SCR register value.
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_get_scr(sdio_instance_en id,
                                      uint32_t *scr);

/*******************************************************************************
* Function Name: sdio_get_present_state
****************************************************************************//**
*
* Retrieves the present state register of the SDIO host controller. This
* register provides information about various aspects of the host controller's
* current status and the connected card's state.
*
* \param id
* SDIO instance ID.
*
* \return uint32_t
* The present state register value.
*
*******************************************************************************/
uint32_t sdio_get_present_state(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_is_card_connected
****************************************************************************//**
*
* Checks if a card is currently connected to the specified SDIO instance.
*
* \param id
* SDIO instance ID.
*
* \return bool
* True if a card is connected, false otherwise.
*
*******************************************************************************/
bool sdio_is_card_connected(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_software_reset
****************************************************************************//**
*
* Performs a software reset of the SDIO host controller or parts of it.
*
* \param id
* SDIO instance ID.
*
* \param reset
* Type of reset to perform (\ref sdio_reset_en).
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*******************************************************************************/
sdio_status_en sdio_software_reset(sdio_instance_en id, sdio_reset_en reset);

/*******************************************************************************
* Function Name: sdio_get_block_count
****************************************************************************//**
*
* Retrieves the total number of blocks available on the SD card.
*
* \param id
* SDIO instance ID.
*
* \param block_count
* Pointer to a uint32_t variable to store the block count.
*
* \return sdio_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
sdio_status_en sdio_get_block_count(sdio_instance_en id,uint32_t *block_count);

/*******************************************************************************
* Function Name: sdio_get_normal_interrupt_status
****************************************************************************//**
*
* Retrieves the normal interrupt status register of the SDIO host controller.
* This indicates various non-error interrupt events.
*
* \param id
* SDIO instance ID.
*
* \return uint32_t
* The normal interrupt status register value.
*
*******************************************************************************/
uint32_t sdio_get_normal_interrupt_status(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_clear_normal_interrupt_status
****************************************************************************//**
*
* Clears the specified bits in the normal interrupt status register.
*
* \param id
* SDIO instance ID.
*
* \param status
* Mask of status bits to clear.
*
* \return void
*
*******************************************************************************/
void sdio_clear_normal_interrupt_status(sdio_instance_en id, uint32_t status);

/*******************************************************************************
* Function Name: sdio_set_error_interrupt_enable
****************************************************************************//**
*
* Setting a bit in this register allows for the bit to be active in
* the Int status register.
*
* \param id
* SDIO instance ID.
*
* \param interrupt
* The Bit field of which error interrupt status to enable.
*
*******************************************************************************/
void sdio_set_error_interrupt_enable(sdio_instance_en id, uint32_t interrupt);

/*******************************************************************************
* Function Name: sdio_clear_error_interrupt_status
****************************************************************************//**
*
* Clears the error interrupt status.
*
* \param id
* SDIO instance ID.
*
* \param status
* The bitmask of statuses to clear.
*
*******************************************************************************/
void sdio_clear_error_interrupt_status(sdio_instance_en id, uint32_t status);

/*******************************************************************************
* Function Name: sdio_set_normal_interrupt_enable
****************************************************************************//**
*
* Sets the bit to be active in the Int status register.
*
* \param id
* SDIO instance ID.
*
* \param interrupt
* The Bit field of which normal interrupt status to enable.
*
*******************************************************************************/
void sdio_set_normal_interrupt_enable(sdio_instance_en id, uint32_t interrupt);

/*******************************************************************************
* Function Name: sdio_buffer_write
****************************************************************************//**
*
* Writes 32-bits of data into the write buffer.
* Only use this function if not using SD block DMA to transfer data to buffer.
*
* \param id
* SDIO instance ID.
*
* \param data
* Data to be written.
*
* \return \ref sdio_status_en
*
*******************************************************************************/
sdio_status_en  sdio_buffer_write(sdio_instance_en id, uint32_t data);

/*******************************************************************************
* Function Name: sdio_buffer_read
****************************************************************************//**
*
* Reads 32-bits of data from the read buffer.
* Only use this function if not using SD block DMA to transfer data from buffer.
*
* \param id
* SDIO instance ID.
*
* \return uint32_t
* Data that is being read.
*
*******************************************************************************/
uint32_t  sdio_buffer_read(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_ops_go_idle
****************************************************************************//**
* Send CMD0 (Go idle).
* \param id
* SDIO instance ID.
* \return \ref sdio_status_en
*
*******************************************************************************/
sdio_status_en sdio_ops_go_idle(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_set_host_voltage
****************************************************************************//**
* Sets the host controller voltage.
*
* \param id  
* SDIO instance ID.
*
* \return \ref sdio_status_en
*
*******************************************************************************/
sdio_status_en sdio_set_host_voltage(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_change_clock
****************************************************************************//**
* Changes the Host controller SD clock.
*
* \param id  
* SDIO instance ID.
*
* \param frequency  
* The frequency in Hz.
*
* \return \ref sdio_status_en
*
*******************************************************************************/
sdio_status_en sdio_change_clock(sdio_instance_en id, uint32_t frequency);

/*******************************************************************************
* Function Name: sdio_set_block_size_count
****************************************************************************//**
* Sets the block size and count.
*
* \param id  
* SDIO instance ID.
*
* \return void
*
*******************************************************************************/
void sdio_set_block_size_count(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_ops_send_io_rw_direct_cmd
****************************************************************************//**
* Sends CMD52 (Reads/writes 1 byte to the SDIO register).
*
* \param id  
* SDIO instance ID.
*
* \param rwFlag  
* Read/Write flag. Set to 1 for write, 0 for read.
*
* \param functionNumber  
* SDIO function number to access.
*
* \param rawFlag  
* Read After Write flag. Used when performing write with readback verification.
*
* \param registerAddress  
* The register address to access.
*
* \param data  
* Data to write or dummy value for read.
*
* \return \ref sdio_status_en
*
*******************************************************************************/
sdio_status_en sdio_ops_send_io_rw_direct_cmd(sdio_instance_en id,
                                              uint32_t rwFlag,
                                              uint32_t functionNumber,
                                              uint32_t rawFlag,
                                              uint32_t registerAddress,
                                              uint32_t data);

/*******************************************************************************
* Function Name: sdio_ops_sdio_send_op_cond
****************************************************************************//**
* Send CMD5 (Send SDIO operation condition command).
*
* \param id  
* SDIO instance ID.
*
* \param ocrReg  
* Pointer to the Operation Condition Register (OCR) to store the response.
*
* \param cmdArgument  
* The command argument to send with CMD5.
*
* \return \ref sdio_status_en
*
*******************************************************************************/
sdio_status_en sdio_ops_sdio_send_op_cond(sdio_instance_en id,
                                          uint32_t *ocrReg,
                                          uint32_t cmdArgument);

/*******************************************************************************
* Function Name: sdio_ops_select_card
****************************************************************************//**
* Send CMD7 (Send select card command).
*
* \param id  
* SDIO instance ID.
*
* \return \ref sdio_status_en
*
*******************************************************************************/
sdio_status_en sdio_ops_select_card(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_fetch_rca
****************************************************************************//**
* Sends CMD3 to get the Relative Card Address (RCA).
*
* \param id  
* SDIO instance ID.
*
* \return \ref sdio_status_en
*
*******************************************************************************/
sdio_status_en sdio_fetch_rca(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_cmd_rx_data
****************************************************************************//**
* Reads the command data using a non-DMA data transfer.
*
* \param id  
* SDIO instance ID.
*
* \param pcmd  
* Pointer to the current command data structure.
*
* \return \ref sdio_status_en
*
*******************************************************************************/
sdio_status_en sdio_cmd_rx_data(sdio_instance_en id, sdio_data_config_t *pcmd);

/*******************************************************************************
* Function Name: sdio_cmd_tx_data
****************************************************************************//**
* Writes the command data using a non-DMA data transfer.
*
* \param id  
* SDIO instance ID.
*
* \param pcmd  
* Pointer to the current command data structure.
*
* \return \ref sdio_status_en
*
*******************************************************************************/
sdio_status_en sdio_cmd_tx_data(sdio_instance_en id, sdio_data_config_t *pcmd);

/*******************************************************************************
* Function Name: sdio_set_normal_interrupt_mask
****************************************************************************//**
* Sets bits in the register that allow enabled status bits to cause interrupts.
*
* \param id  
* SDIO instance ID.
*
* \param interruptMask  
* Bit field specifying which normal interrupts can cause an interrupt.
*
* \return void
*
*******************************************************************************/
void sdio_set_normal_interrupt_mask(sdio_instance_en id, uint32_t interruptMask);

/*******************************************************************************
* Function Name: sdio_set_normal_interrupt_mask
****************************************************************************//**
* Get bits in the register that allow enabled status bits to cause interrupts.
*
* \param id
* SDIO instance ID.
*
* \return uint32_t
* Returns the bit mask of interrupts that were enabled.
*******************************************************************************/
uint32_t sdio_get_normal_interrupt_mask(sdio_instance_en id);

/*******************************************************************************
* Function Name: sdio_isr
****************************************************************************//**
*
* SDIO interrupt service routine for the specified instance.
*
* \param id 
* SDIO Instance ID.
*
* \return uint32_t
* Returns the bit mask of interrupts that were handled.
*******************************************************************************/
ISR_CODE uint32_t sdio_isr(sdio_instance_en id);

#if (CONFIG_SDIO_HOST_DMA_TYPE == 2)  /* ADMA */
sdio_status_en sdio_set_dma_type(sdio_instance_en id, sdio_dma_type_en dmaType);
#endif

/** \} group_sdio_general_functions */
/** \} group_sdio_driver */

#ifdef __cplusplus
}
#endif

#endif  /*_SDIO_H_*/
