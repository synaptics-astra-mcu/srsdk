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

#ifndef _SPI_SAMPLE_APP_H_
#define _SPI_SAMPLE_APP_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "syna_device.h"
#include "spi.h"
/*******************************************************************************
*                              Macro definitions
*******************************************************************************/
#define SPI_PREROLL_TRANSFER                           0

#if SPI_PREROLL_TRANSFER
#define     SPI_NON_BLOCKING_XFER                      1   /* Only Non-blocking mode supported as
                                                              of now with pre-roll transfer */
#else
#define     SPI_BLOCKING_XFER                          0
#define     SPI_NON_BLOCKING_XFER                      1
#endif

#define     SPI_SINGLE_BOARD_MODE                      1
#define     SPI_DOUBLE_BOARD_MODE                      0

#if SPI_DOUBLE_BOARD_MODE
    #define SPI_CONTROLLER_MODE                        1
    #define SPI_PERIPHERAL_MODE                        0
#elif   SPI_SINGLE_BOARD_MODE
    #define SPI_CONTROLLER_MODE                        1
    #define SPI_PERIPHERAL_MODE                        1
#endif

#define SPI_CONTROLLER_XFER_MODE                       SPI_TRANSMIT_AND_RECEIVE
#define SPI_PERIPHERAL_XFER_MODE                       SPI_TRANSMIT_AND_RECEIVE

#define     SPI_TRANSFER_LENGTH                        256        /* Data to be sent */
#define     SPI_FRAME_SIZE                             32        /* If left as 8, data
                                                                  will wrap back to 1 after 255 */
#define     SPI_CLOCK_FREQ                             1000      /* 1 MHz */

#if SPI_PREROLL_TRANSFER
#define ALIGN(wt, x)		                           ( ( (wt + x - 1) / x ) * x )
#define JPEG_FRAME_SIZE		                           ALIGN((480 * 270 / 7), 64)
#define MAX_JPEG_FRAME_SIZE                            (480 * 270)
#define SPI_TRANSFER_TIMEOUT                           (((JPEG_FRAME_SIZE * SPI_FRAME_SIZE * \
                                                       1000) / (SPI_CLOCK_FREQ * 1000)) + 100)
#else
#define SPI_TRANSFER_TIMEOUT                           (((SPI_TRANSFER_LENGTH * SPI_FRAME_SIZE * \
                                                       1000) / (SPI_CLOCK_FREQ * 1000)) + 100)
#endif

#define     SPI_SEM_TIMEOUT                            (5 * SPI_TRANSFER_TIMEOUT)

/*******************************************************************************
*                              Function declarations
*******************************************************************************/

/*******************************************************************************
* Function Name: spi_sample_app_start
********************************************************************************
*
* Initializes and starts the SPI sample application. This function sets up
* the necessary resources and prepares the application for execution.
*
* \return void
*
*******************************************************************************/
void spi_sample_app_start(void);

/*******************************************************************************
* Function Name: spi_sample_app_main
********************************************************************************
*
* The main function of the SPI sample application. This function contains
* the core logic and runs the sample operations using the SPI interface.
*
* \return void
*
*******************************************************************************/
void spi_sample_app_main(void);
/*******************************************************************************
* Function Name: spi_driver_test
********************************************************************************
*
* Executes a set of tests to validate the functionality of the SPI driver.
* This function is typically used to ensure correct configuration, data
* transfer, and error handling of the SPI driver implementation.
*
* \return void
*
*******************************************************************************/
void spi_driver_test(void);

/*******************************************************************************
* Function Name: spi_preroll_test
********************************************************************************
*
* Runs a pre-roll test over the SPI interface. This function receives/send
* pre-roll image/data transfers to verify SPI communication before
* full data streaming operations are executed.
*
* \return void
*
*******************************************************************************/
void spi_preroll_test(void);

/*******************************************************************************
* Function Name: spi_contr_xfer_complete_cb
********************************************************************************
*
* SPI controller transfer complete callback. This function is called when a
* non-blocking SPI transfer from the controller side completes. It sets a
* completion flag and gives a semaphore to notify waiting tasks.
*
* \param status     Status of the SPI transfer
* \param user_data  Optional user data pointer
*
* \return void
*
*******************************************************************************/
void spi_contr_xfer_complete_cb(spi_transfer_status_en status, void* user_data);

/*******************************************************************************
* Function Name: spi_periph_xfer_complete_cb
********************************************************************************
*
* SPI peripheral transfer complete callback. This function is called when a
* non-blocking SPI transfer from the peripheral side completes. It sets a
* completion flag and gives a semaphore to notify waiting tasks.
*
* \param status     Status of the SPI transfer
* \param user_data  Optional user data pointer
*
* \return void
*
*******************************************************************************/
void spi_periph_xfer_complete_cb(spi_transfer_status_en status, void* user_data);

/*******************************************************************************
* Typedef Name: spi_callback_t
********************************************************************************
*
* Function pointer type for SPI transfer completion callbacks. Functions of this
* type are called when a non-blocking SPI transfer completes, either on the
* controller or peripheral side.
*
* \param status     Status of the SPI transfer
* \param user_data  Optional user data pointer
*
*******************************************************************************/
typedef void (*spi_callback_t)(spi_transfer_status_en status, void* user_data);

/*******************************************************************************
* Function Name: controller_init
********************************************************************************
*
* Initializes the SPI controller (controller). This function sets the controller
* configuration such as clock polarity, phase, frame size, and enables the
* peripheral for communication.
*
* \return void
*
*******************************************************************************/
void controller_init();

/*******************************************************************************
* Function Name: peripheral_init
********************************************************************************
*
* Initializes the SPI peripheral (peripheral). This function sets the required
* configurations and prepares the peripheral for SPI communication.
*
* \return void
*
*******************************************************************************/
void peripheral_init();

/*******************************************************************************
* Function Name: controller_transfer
********************************************************************************
*
* Starts a data transfer from the SPI controller (controller). This function can
* perform blocking or non-blocking transfers depending on the implementation.
*
* \param tx_buf
* Pointer to the transmit buffer.
*
* \param rx_buf
* Pointer to the receive buffer.
*
* \param len
* Length of the data to transfer (in bytes or words depending on config).
*
* \return void
*
*******************************************************************************/
void controller_transfer(uint32_t *tx_buf, uint32_t *rx_buf, int  len);
/*******************************************************************************
* Function Name: controller_receive
********************************************************************************
*
* Starts receiving data from the SPI peripheral. This function can
* perform blocking or non-blocking transfers depending on the implementation.
*
* \param tx_buf
* Pointer to the transmit buffer.
*
* \param rx_buf
* Pointer to the receive buffer.
*
* \param len
* Length of the data to transfer (in bytes or words depending on config).
*
* \return void
*
*******************************************************************************/
void controller_receive(uint32_t *tx_buf, uint32_t *rx_buf, int  len);

/*******************************************************************************
* Function Name: peripheral_transfer
********************************************************************************
*
* Starts a data transfer from the SPI peripheral (peripheral). This function
* initiates a non-blocking SPI transfer using the provided transmit and
* receive buffers. It waits for the transfer to complete using a semaphore.
*
* \param tx_buf
* Pointer to the transmit buffer.
*
* \param rx_buf
* Pointer to the receive buffer.
*
* \param len
* Length of the data to transfer (in bytes or words depending on config).
*
* \return void
*
*******************************************************************************/
void peripheral_transfer(uint32_t *tx_buf, uint32_t *rx_buf, int len);

#ifdef __cplusplus
}
#endif

#endif  /* _SPI_SAMPLE_APP_H_ */
