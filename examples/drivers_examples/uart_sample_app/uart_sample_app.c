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

/****************************** Include files *********************************/

#include "uart_sample_app.h"
#include "logger.h"

/**************************** Macro definitions *******************************/

#define UART_RX_SIZE                         1000
#define UART_TX_TIMEOUT                      10000
#define UART_RX_TIMEOUT                      10000

#define SAMPLE_APP_STACK_DEPTH               2048

#define FLOW_CONTROL_ENABLED                 1

#if FLOW_CONTROL_ENABLED
    #define FLOW_CONTROL_HOST_SAMPLE_APP     1
    #define NON_BLOCKING_MODE                1
    #define TEST_BAUDRATE1                   115200
    #define TEST_BAUDRATE2                   3000000
#endif

/*************************** Variable Definitions *****************************/

uint32_t rc;

static char uart_tx_buf[] = "UART FLOW CONTROL TESTING: 0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ : Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum. Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunti anim id est laborum. Lorem ipsum dolor sit amet, consectetur elit.\n";

static volatile uint32_t uart_event_flag;
static volatile uint32_t uart_event_type;

static uart_cb_t fp_event_cb;
static uart_instance_en id;

/* Place in .bssNoInit section to allow larger static allocation */
static char uart_rx_buf[UART_RX_SIZE + 10]  __attribute__((section(".bssNoInit")));

StackType_t  xStackSampleApp[SAMPLE_APP_STACK_DEPTH];
StaticTask_t xTaskBufferSampleApp;

/**************************** Function definitions ****************************/

/**
 * \brief       UART event handler callback
 *
 * \details     This function is registered with the UART driver to handle asynchronous
 *              events such as transmission complete, reception complete, or error conditions.
 *              It is typically invoked by the driver when an event occurs.
 *
 * \param       event_mask Event reported by the UART driver
 * \param       user_data  User data provided
 *
 * \return      None
 */

static void uart_event_cb(uint32_t event_mask, void* user_data)
{
    LOG_DEBUG(LOG_MOD_UART, "uart: event 0x%x raised\n", event_mask);
    uart_event_type = event_mask;
    uart_event_flag = 1;
}

/**
 * \brief       Prepare UART for send or receive operation
 *
 * \details     This sample function initializes the UART and configures it with a predefined
 *              set of config (baud rate, stop bits, parity, character length, and flow control)
 *              before performing a tx or rx operation. It also sets the event callback handler 
 *              and checks whether the device is currently busy with the requested operation.
 *
 * \param       id   UART Instance ID
 * \param       mask    Direction of the operation: UART_TX_INT or UART_RX_INT
 *
 * \return      UART_OK if the UART is initialized and ready,
 *              UART_ERROR if initialization fails or the UART is busy
 */

uint32_t uart_sample_prepare_send_receive(uart_instance_en id, uint32_t mask)
{
    uint32_t achieved_baudrate = 0;

    if ((rc = uart_init(id)) != UART_OK) {
        return UART_ERROR;
    }

    uart_config_t cfg = {
        .baud_rate    = 230400,
        .flow_control = 0,
        .stop_bits    = UART_STOP_BITS_ONE,
        .parity       = UART_PARITY_NONE,
        .char_len     = UART_CHAR_LEN_EIGHT
    };

    LOG_DEBUG(LOG_MOD_UART, "Baudrate set: %d\n", cfg.baud_rate);

    /* configure to UART mode: 8 bits, no parity, 1 stop bit, no flow control */
    if ((rc = uart_set_configuration(id, &cfg, &achieved_baudrate)) != UART_OK) {
        return UART_ERROR;    
    }

    LOG_DEBUG(LOG_MOD_UART, "Achieved Baudrate: %d\n", achieved_baudrate);


    /* verify the device is not busy for the requested operation */
    uart_hw_status_t hw_status = uart_get_status(id);
    if (mask == UART_TX_INT) {
        if (hw_status.tx_busy) {
            return UART_ERROR;
        }
    }
    else {
        if (hw_status.rx_busy) {
            return UART_ERROR;
        }
    }

    return UART_OK;
}

/**
 * \brief       Perform a blocking UART transmit operation
 *
 * \details     This sample function demonstrates how to perform a blocking UART
 *              transmit using the driver API. It prepares the UART for transmission,
 *              transmits each character one at a time in a blocking manner, and
 *              verifies the transmit completion and driver status.
 *
 * \param       id   UART Instance ID
 *
 * \return      UART_OK on successful transmit operation,
 *              UART_ERROR on failure or transmit timeout
 */

uint32_t uart_sample_tx_blocking(uart_instance_en id)
{
    bool wait_for_tx_fifo_drain = true;

    if ((rc = uart_sample_prepare_send_receive(id, UART_TX_INT)) != UART_OK) {
        return rc;
    }

    LOG_INFO(LOG_MOD_UART, "UART blocking send: start\n");

    /* send buffer to UART Tx FIFO */
    if ((rc = uart_put_blocking(id, uart_tx_buf, sizeof(uart_tx_buf), UART_TX_TIMEOUT, 
                                                            wait_for_tx_fifo_drain)) != UART_OK) {
        return rc;
    }

    uint32_t count = uart_get_num_transmitted(id);

    LOG_INFO(LOG_MOD_SYSTEM, "TX blocking count: %d\n", count);

    /* verify driver status is correct */
    uart_hw_status_t hw_status = uart_get_status(id);
    if (hw_status.tx_busy) {
        return UART_ERROR;
    }

    /**
     * release UART instance
     */

    if (uart_deinit(id) != UART_OK) {
        return UART_ERROR;
    }

    return UART_OK;
}

/**
 * \brief       Perform a blocking UART receive operation
 *
 * \details     This sample function demonstrates how to perform a blocking UART
 *              receive using the driver API. It prepares the UART for reception,
 *              receives data byte-by-byte in a blocking manner, and validates the
 *              received data and driver status after completion.
 *
 * \param       id   UART Instance ID
 *
 * \return      UART_OK on successful receive operation,
 *              UART_ERROR on failure or receive timeout
 */

uint32_t uart_sample_rx_blocking(uart_instance_en id)
{
    /**
     * Check valid receive operation
     */
    if ((rc = uart_sample_prepare_send_receive(id, UART_RX_INT)) != UART_OK) {
        return rc;
    }

    LOG_INFO(LOG_MOD_UART, "UART blocking receive: start\n");

    /* receive buffer from UART Rx FIFO */
    if ((rc = uart_get_blocking(id, uart_rx_buf, UART_RX_SIZE, UART_RX_TIMEOUT)) != UART_OK) {
        return rc;
    }

    /* verify driver status is correct */
    uart_hw_status_t hw_status = uart_get_status(id);
    if (hw_status.rx_busy || hw_status.uart_status.framing_error || 
                        hw_status.uart_status.parity_error || hw_status.uart_status.break_detected) {
        return UART_ERROR;
    }

    uint32_t count = uart_get_num_received(id);

    LOG_INFO(LOG_MOD_SYSTEM, "RX blocking count: %d\n", count);

    uart_rx_buf[UART_RX_SIZE] = '\0';
    LOG_DEBUG(LOG_MOD_SYSTEM, "%s: Received: %s\n", __FUNCTION__, uart_rx_buf);

    /**
     * release UART instance
     */

    if (uart_deinit(id) != UART_OK) {
        return UART_ERROR;
    }

    return UART_OK;

}

/**
 * \brief       Perform a non-blocking UART transmit operation
 *
 * \details     This sample function demonstrates how to perform a non-blocking UART
 *              transmit operation using the driver API. It prepares the UART for transmission,
 *              sends data from a static buffer, waits for the transmit complete event,
 *              and verifies the transmission result and driver status.
 *
 * \param       id   UART Instance ID
 *
 * \return      UART_OK on successful transmit operation,
 *              UART_ERROR on failure or event errors
 */

uint32_t uart_sample_tx_nonblocking(uart_instance_en id)
{
    uint32_t tx_count;

    if ((rc = uart_sample_prepare_send_receive(id, UART_TX_INT)) != UART_OK) {
        return rc;
    }

    uart_event_flag = 0;

    uart_put_config_t put_config = {
        .put_buff                = uart_tx_buf,
        .num                     = sizeof(uart_tx_buf),
        .callback                = fp_event_cb,
        .user_data               = NULL,
        .wait_for_tx_fifo_drain  = true
    };

    LOG_INFO(LOG_MOD_UART, "UART non-blocking send: start\n");

    /* send buffer to UART Tx FIFO */
    if (uart_put_non_blocking(id, &put_config) != UART_OK) {
        return UART_ERROR;
    }

    /* wait for send complete event */

    while (uart_event_flag == 0) {
        ;
    }    


    if (uart_event_type != UART_SUCCESS) {
        LOG_ERROR(LOG_MOD_SYSTEM, "%s: unexpected event = 0x%x\n", __FUNCTION__, uart_event_type);
        return UART_ERROR;
    }

    uint32_t count = uart_get_num_transmitted(id);

    LOG_INFO(LOG_MOD_SYSTEM, "TX non blocking count: %d\n", count);

    /* verify driver status is correct */
    uart_hw_status_t hw_status = uart_get_status(id);
    if (hw_status.tx_busy) {
        return UART_ERROR;
    }

    if (uart_deinit(id) != UART_OK) {
        return UART_ERROR;
    }

    return UART_OK;
}

/**
 * \brief       Perform a non-blocking UART receive operation
 *
 * \details     This sample function demonstrates how to perform a non-blocking UART
 *              receive operation using the driver API. It prepares the UART for reception,
 *              receives data into a pre-defined buffer, waits for the receive event, and
 *              validates the received data and hardware status.
 *
 * \param       id   UART Instance ID
 *
 * \return      UART_OK on successful receive operation,
 *              UART_ERROR on failure or event errors
 */

uint32_t uart_sample_rx_nonblocking(uart_instance_en id)
{
    /**
     * Check valid receive operation
     */
    if ((rc = uart_sample_prepare_send_receive(id, UART_RX_INT)) != UART_OK) {
        return rc;
    }

    uint32_t received_chars = 0;

    uart_event_flag = 0;

    uart_get_config_t get_config = {
        .get_buff   = uart_rx_buf,
        .num        = UART_RX_SIZE,
        .callback   = fp_event_cb,
        .user_data  = NULL
    };


    LOG_INFO(LOG_MOD_UART, "UART non-blocking receive: start\n");

    /* receive buffer from UART Rx FIFO */
    if (uart_get_non_blocking(id, &get_config, &received_chars) != UART_OK) {
        return UART_ERROR;
    }

    /* wait for receive complete event */
    while (uart_event_flag == 0) {
        ;
    }

    if (uart_event_type != UART_SUCCESS) {
        LOG_DEBUG(LOG_MOD_UART, "%s: unexpected event = 0x%x\n", __FUNCTION__, uart_event_type);
        return UART_ERROR;
    }

    uint32_t count = uart_get_num_received(id);

    LOG_INFO(LOG_MOD_SYSTEM, "RX non blocking count: %d\n", count);

    uart_rx_buf[UART_RX_SIZE] = '\0';
    LOG_DEBUG(LOG_MOD_SYSTEM, "%s: Received: %s\n", __FUNCTION__, uart_rx_buf);

    /* verify driver status is correct */
    uart_hw_status_t hw_status = uart_get_status(id);
    if (hw_status.rx_busy || hw_status.uart_status.framing_error || 
                    hw_status.uart_status.parity_error || hw_status.uart_status.break_detected) {
        return UART_ERROR;
    }

    /**
     * release UART instance
     */

    if (uart_deinit(id) != UART_OK) {
        return UART_ERROR;
    }

    return UART_OK;
}


/**
 * \brief       Entry point for the UART sample application
 *
 * \details     Demonstrates UART transmission and reception in both blocking
 *              and non-blocking modes across enabled UART instances.
 *              Outputs results to the console for functional verification.
 *
 * \param       None
 *
 * \return      None
 */

/******************************************************************************
 * UART Sample Application - Setup & Usage Guide
 *
 * 1. Disconnect DAP Power Supply
 *    - Ensure the DAP (Debug Access Port) power supply is removed before
 *      running the UART sample application.
 *
 * 2. Connect External UART Bridges
 *    - Connect external UART-to-USB bridges to UART0 and UART1 for testing
 *      and logging purposes.
 *
 * 3. Boot & Delay
 *    - After flashing and booting the image, a 10-second delay is introduced
 *      to give you time to open a terminal connection.
 *
 * 4. Open Serial Terminal
 *    - Use a terminal like PuTTY, Tera Term, or minicom to connect:
 *        * UART0: Functional testing
 *        * UART1: Logging output
 *    - Default baud rate: 230400 bps
 *
 * 5. TX Phase
 *    - After the 10-second delay, data is transmitted in:
 *        * TX blocking mode
 *        * TX non-blocking mode
 *    - The application then enters RX mode to listen for incoming data.
 *
 * 6. RX Phase
 *    - Type 10 characters in the serial terminal to test RX functionality.
 *    - Both RX blocking and non-blocking modes will be demonstrated.
 *    - Note: Default RX buffer size is 10 characters.
 *
 * 7. Changing UART Under Test
 *    - To change the UART instance used for testing, modify the selection
 *      in uart_sample_app_main().
 *    - Logger UART can be configured via menuconfig.
 *
 * 8. UART Parameter Configuration
 *    - UART settings such as baud rate, data bits, stop bits, and parity
 *      can be updated in uart_sample_prepare_send_receive().
 *
 ******************************************************************************/

void uart_sample_app_main(void)
{
    /* Adding 10 seconds delay to allow user to connect the terminal */
    vTaskDelay(10000);

    LOG_INFO(LOG_MOD_UART,"Starting UART Sample App! \n");

    id = UART0;
    fp_event_cb = uart_event_cb;

    if ((rc = uart_sample_tx_blocking(id)) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART,"TX BLOCKING FAILED! rc = %d\n", rc);
    }
    else {
        LOG_INFO(LOG_MOD_UART,"TX BLOCKING SUCCESSFULL\n");
        LOG_INFO(LOG_MOD_UART, "UART blocking send: end\n");
    }

    if ((rc = uart_sample_tx_nonblocking(id)) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART,"TX NON BLOCKING FAILED! rc = %d\n", rc);
    }
    else {
        LOG_INFO(LOG_MOD_UART,"TX NON BLOCKING SUCCESSFULL\n");
        LOG_INFO(LOG_MOD_UART, "UART non-blocking send: end\n");
    }

    if ((rc = uart_sample_rx_blocking(id)) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART,"RX BLOCKING FAILED! rc = %d\n", rc);
    }
    else {
        LOG_INFO(LOG_MOD_UART,"RX BLOCKING SUCCESSFULL\n");
        LOG_INFO(LOG_MOD_UART, "UART blocking receive: end\n");
    }

    if ((rc = uart_sample_rx_nonblocking(id)) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART,"RX NON BLOCKING FAILED! rc = %d\n", rc);
    }
    else {
        LOG_INFO(LOG_MOD_UART,"RX NON BLOCKING SUCCESSFULL\n");
        LOG_INFO(LOG_MOD_UART, "UART non-blocking receive: end\n");
    }

    LOG_INFO(LOG_MOD_UART,"UART Sample App Completed!\n");

    while(1) {
        ;
    }

    return;
}


/**
 * \brief       Demonstrates UART receive and transmit with flow control (Host side)
 *
 * \details     This sample function configures a UART instance to perform both
 *              data reception and transmission with RTS/CTS hardware flow control enabled.
 *              It demonstrates dynamic baudrate switching between receive and transmit phases.
 *              The function supports both blocking and non-blocking modes, based on the
 *              compile-time macro `NON_BLOCKING_MODE`.
 *
 *              The sequence includes:
 *              - UART initialization and configuration at the initial baudrate
 *              - Data reception using blocking or non-blocking mode
 *              - Receive event/status validation and byte count logging
 *              - Switching to a second baudrate dynamically
 *              - Data transmission using blocking or non-blocking mode
 *              - Transmit event/status validation and byte count logging
 *              - UART deinitialization
 *
 * \param       id               UART instance ID to be used
 * \param       test_baudrate1   Baudrate used for receiving data
 * \param       test_baudrate2   Baudrate used for transmitting data
 *
 * \return      UART_OK on successful operation,
 *              UART_ERROR on failure, invalid event, or hardware error
 */

uint32_t uart_fc_sample_host(uart_instance_en id, uint32_t test_baudrate1,
                             uint32_t test_baudrate2)
{
    uint32_t achieved_baudrate = 0, received_chars = 0, tx_count, rx_count, chunk_size;
    size_t bytes_received = 0, current_chunk;
    bool fifo_drain = true;

    if ((uart_init(id)) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART init failed!\n");
        return UART_ERROR;
    }

    uart_config_t cfg = {
        .baud_rate    = test_baudrate1,
        .flow_control = 1,
        .stop_bits    = UART_STOP_BITS_ONE,
        .parity       = UART_PARITY_NONE,
        .char_len     = UART_CHAR_LEN_EIGHT
    };

    LOG_DEBUG(LOG_MOD_UART, "Baudrate set: %d\n", cfg.baud_rate);

    /* configure to UART mode: 8 bits, no parity, 1 stop bit, auto flow control enabled */
    if (uart_set_configuration(id, &cfg, &achieved_baudrate) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART set configuration failed!\n");
        return UART_ERROR;
    }

    LOG_DEBUG(LOG_MOD_UART, "Achieved Baudrate: %d\n", achieved_baudrate);

    LOG_INFO(LOG_MOD_UART, "UART receive: start\n");

#if NON_BLOCKING_MODE
    uart_event_flag = 0;

    uart_get_config_t get_config = {
        .get_buff   = uart_rx_buf,
        .num        = UART_RX_SIZE,
        .callback   = fp_event_cb,
        .user_data  = NULL
    };

    /* receive buffer from UART Rx FIFO */
    if (uart_get_non_blocking(id, &get_config, &received_chars) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART get nonblocking failed!\n");
        return UART_ERROR;
    }

    /* wait for receive complete event */
    while (uart_event_flag == 0) {
        ;
    }

    if (uart_event_type != UART_SUCCESS) {
        LOG_DEBUG(LOG_MOD_UART, "%s: unexpected event = 0x%x\n", __FUNCTION__, uart_event_type);
        return UART_ERROR;
    }

    rx_count = uart_get_num_received(id);
#else
    bytes_received = 0;
    chunk_size = UART_RX_SIZE/10;

    while (bytes_received < UART_RX_SIZE) {
        current_chunk = (UART_RX_SIZE - bytes_received > chunk_size) ?
                         chunk_size : (UART_RX_SIZE - bytes_received);

        if (uart_get_blocking(id, uart_rx_buf + bytes_received,
                              current_chunk, UART_RX_TIMEOUT) != UART_OK) {
            LOG_ERROR(LOG_MOD_UART, "UART get blocking failed!\n");
            return UART_ERROR;
        }

        bytes_received += current_chunk;
        vTaskDelay(100);
    }

    rx_count = bytes_received;
#endif /* NON_BLOCKING_MODE */

    LOG_INFO(LOG_MOD_SYSTEM, "Received bytes count: %d\n", rx_count);

    uart_rx_buf[UART_RX_SIZE] = '\0';
    LOG_DEBUG(LOG_MOD_SYSTEM, "%s: Received: %s\n", __FUNCTION__, uart_rx_buf);

    /* verify driver status is correct */
    uart_hw_status_t hw_status = uart_get_status(id);
    if (hw_status.rx_busy || hw_status.uart_status.framing_error ||
        hw_status.uart_status.parity_error || hw_status.uart_status.break_detected) {
        return UART_ERROR;
    }

    LOG_INFO(LOG_MOD_UART, "UART receive: end\n");

    vTaskDelay(3000);

    /*Switch to different baudrate and transmit the data */

    LOG_INFO(LOG_MOD_UART, "Switching from %d baudrate to %d baudrate\n", 
             test_baudrate1, test_baudrate2);

    cfg.baud_rate = test_baudrate2;

    LOG_DEBUG(LOG_MOD_UART, "Baudrate set: %d\n", cfg.baud_rate);

    /* configure to UART mode: 8 bits, no parity, 1 stop bit, auto flow control enabled */
    if (uart_set_configuration(id, &cfg, &achieved_baudrate) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART set configuration failed!\n");
        return UART_ERROR;
    }

    LOG_DEBUG(LOG_MOD_UART, "Achieved Baudrate: %d\n", achieved_baudrate);

    LOG_INFO(LOG_MOD_UART, "UART send: start\n");

#if NON_BLOCKING_MODE
    uart_event_flag = 0;

    uart_put_config_t put_config = {
        .put_buff                = uart_tx_buf,
        .num                     = sizeof(uart_tx_buf),
        .callback                = fp_event_cb,
        .user_data               = NULL,
        .wait_for_tx_fifo_drain  = fifo_drain
    };

    /* send buffer to UART Tx FIFO */
    if (uart_put_non_blocking(id, &put_config) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART put nonblocking failed!\n");
        return UART_ERROR;
    }

    /* wait for send complete event */
    while (uart_event_flag == 0) {
        ;
    }

    if (uart_event_type != UART_SUCCESS) {
        LOG_ERROR(LOG_MOD_SYSTEM, "%s: unexpected event = 0x%x\n", __FUNCTION__, uart_event_type);
        return UART_ERROR;
    }
#else
    /* send buffer to UART Tx FIFO */
    if (uart_put_blocking(id, uart_tx_buf, sizeof(uart_tx_buf),
                          UART_TX_TIMEOUT,fifo_drain) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART put blocking failed!\n");
        return UART_ERROR;
    }
#endif /* NON_BLOCKING_MODE */

    tx_count = uart_get_num_transmitted(id);

    LOG_INFO(LOG_MOD_SYSTEM, "Transmitted bytes count: %d\n", tx_count);

    LOG_INFO(LOG_MOD_UART, "UART send: end\n");

    vTaskDelay(3000);

    /**
     * release UART instance
     */
    if (uart_deinit(id) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART deinit failed!\n");
        return UART_ERROR;
    }

    return UART_OK;
}


/**
 * \brief       Demonstrates UART transmit and receive with flow control (Client side)
 *
 * \details     This sample function configures a UART instance to perform both
 *              data transmission and reception with RTS/CTS hardware flow control enabled.
 *              It demonstrates dynamic baudrate switching between transmit and receive phases.
 *              The function supports both blocking and non-blocking modes, based on the
 *              compile-time macro `NON_BLOCKING_MODE`.
 *
 *              The sequence includes:
 *              - UART initialization and configuration at the initial baudrate
 *              - Data transmission using blocking or non-blocking mode
 *              - Transmit event/status validation and byte count logging
 *              - Switching to a second baudrate dynamically
 *              - Data reception using blocking or non-blocking mode
 *              - Receive event/status validation and byte count logging
 *              - UART deinitialization
 *
 * \param       id               UART instance ID to be used
 * \param       test_baudrate1   Baudrate used for transmitting data
 * \param       test_baudrate2   Baudrate used for receiving data
 *
 * \return      UART_OK on successful operation,
 *              UART_ERROR on failure, invalid event, or hardware error
 */

uint32_t uart_fc_sample_client(uart_instance_en id, uint32_t test_baudrate1,
                               uint32_t test_baudrate2)
{
    uint32_t achieved_baudrate = 0, received_chars = 0, tx_count, rx_count, chunk_size;
    size_t bytes_received = 0, current_chunk;
    bool fifo_drain = true;

    if (uart_init(id) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART init failed!\n");
        return UART_ERROR;
    }

    uart_config_t cfg = {
        .baud_rate    = test_baudrate1,
        .flow_control = 1,
        .stop_bits    = UART_STOP_BITS_ONE,
        .parity       = UART_PARITY_NONE,
        .char_len     = UART_CHAR_LEN_EIGHT
    };

    LOG_DEBUG(LOG_MOD_UART, "Baudrate set: %d\n", cfg.baud_rate);

    /* configure to UART mode: 8 bits, no parity, 1 stop bit, auto flow control enabled */
    if (uart_set_configuration(id, &cfg, &achieved_baudrate) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART set configuration failed!\n");
        return UART_ERROR;
    }

    LOG_DEBUG(LOG_MOD_UART, "Achieved Baudrate: %d\n", achieved_baudrate);

    LOG_INFO(LOG_MOD_UART, "UART send: start\n");

#if NON_BLOCKING_MODE
    uart_event_flag = 0;

    uart_put_config_t put_config = {
        .put_buff                = uart_tx_buf,
        .num                     = sizeof(uart_tx_buf),
        .callback                = fp_event_cb,
        .user_data               = NULL,
        .wait_for_tx_fifo_drain  = fifo_drain
    };

    /* send buffer to UART Tx FIFO */
    if (uart_put_non_blocking(id, &put_config) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART put nonblocking failed!\n");
        return UART_ERROR;
    }

    /* wait for send complete event */
    while (uart_event_flag == 0) {
        ;
    }

    if (uart_event_type != UART_SUCCESS) {
        LOG_ERROR(LOG_MOD_SYSTEM, "%s: unexpected event = 0x%x\n", __FUNCTION__, uart_event_type);
        return UART_ERROR;
    }
#else
    /* send buffer to UART Tx FIFO */
    if (uart_put_blocking(id, uart_tx_buf, sizeof(uart_tx_buf),
                          UART_TX_TIMEOUT, fifo_drain) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART put blocking failed!\n");
        return UART_ERROR;
    }
#endif /* NON_BLOCKING_MODE */

    tx_count = uart_get_num_transmitted(id);

    LOG_INFO(LOG_MOD_SYSTEM, "Transmitted bytes count: %d\n", tx_count);

    LOG_INFO(LOG_MOD_UART, "UART send: end\n");

    vTaskDelay(3000);

    /*Switch to different baudrate and receive the data */

    LOG_INFO(LOG_MOD_UART, "Switching from %d baudrate to %d baudrate\n",
             test_baudrate1, test_baudrate2);

    cfg.baud_rate = test_baudrate2;

    LOG_DEBUG(LOG_MOD_UART, "Baudrate set: %d\n", cfg.baud_rate);

    /* configure to UART mode: 8 bits, no parity, 1 stop bit, auto flow control enabled */
    if (uart_set_configuration(id, &cfg, &achieved_baudrate) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART set configuration failed!\n");
        return UART_ERROR;
    }

    LOG_DEBUG(LOG_MOD_UART, "Achieved Baudrate: %d\n", achieved_baudrate);

    LOG_INFO(LOG_MOD_UART, "UART receive: start\n");

#if NON_BLOCKING_MODE
    uart_event_flag = 0;

    uart_get_config_t get_config = {
        .get_buff   = uart_rx_buf,
        .num        = UART_RX_SIZE,
        .callback   = fp_event_cb,
        .user_data  = NULL
    };

    /* receive buffer from UART Rx FIFO */
    if (uart_get_non_blocking(id, &get_config, &received_chars) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART get nonblocking failed!\n");
        return UART_ERROR;
    }

    /* wait for receive complete event */
    while (uart_event_flag == 0) {
        ;
    }

    if (uart_event_type != UART_SUCCESS) {
        LOG_DEBUG(LOG_MOD_UART, "%s: unexpected event = 0x%x\n", __FUNCTION__, uart_event_type);
        return UART_ERROR;
    }

    rx_count = uart_get_num_received(id);
#else
    bytes_received = 0;
    chunk_size = UART_RX_SIZE/10;

    while (bytes_received < UART_RX_SIZE) {
        current_chunk = (UART_RX_SIZE - bytes_received > chunk_size) ?
                         chunk_size : (UART_RX_SIZE - bytes_received);

        if (uart_get_blocking(id, uart_rx_buf + bytes_received,
                              current_chunk, UART_RX_TIMEOUT) != UART_OK) {
            LOG_ERROR(LOG_MOD_UART, "UART get blocking failed!\n");
            return UART_ERROR;
        }

        bytes_received += current_chunk;
        vTaskDelay(100);
    }

    rx_count = bytes_received;
#endif /* NON_BLOCKING_MODE */

    LOG_INFO(LOG_MOD_SYSTEM, "Received bytes count: %d\n", rx_count);

    uart_rx_buf[UART_RX_SIZE] = '\0';
    LOG_DEBUG(LOG_MOD_SYSTEM, "%s: Received: %s\n", __FUNCTION__, uart_rx_buf);

    /* verify driver status is correct */
    uart_hw_status_t hw_status = uart_get_status(id);
    if (hw_status.rx_busy || hw_status.uart_status.framing_error ||
        hw_status.uart_status.parity_error || hw_status.uart_status.break_detected) {
        return UART_ERROR;
    }

    LOG_INFO(LOG_MOD_UART, "UART receive: end\n");

    vTaskDelay(3000);

    /**
     * release UART instance
     */
    if (uart_deinit(id) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART, "UART deinit failed!\n");
        return UART_ERROR;
    }

    return UART_OK;
}

/******************************************************************************
 * UART Flow Control Sample Application - Setup & Usage Guide
 *
 * 1. Hardware Setup (RDK ↔ RDK)
 *    - Connect two RDK boards via UART0 Port C.
 *    - Ensure the following signal connections between the boards:
 *        * TX ↔ RX
 *        * RX ↔ TX
 *        * RTS ↔ CTS
 *        * CTS ↔ RTS
 *
 * 2. Role Selection
 *    - One RDK acts as the Host (receiver), and the other as the Client (transmitter).
 *    - To select the role, set the following macro in your build configuration:
 *        * `FLOW_CONTROL_HOST_SAMPLE_APP = 1` → Host mode
 *        * `FLOW_CONTROL_HOST_SAMPLE_APP = 0` → Client mode
 *
 * 3. Flashing & Booting
 *    - Flash the appropriate firmware image to each board based on the selected role.
 *    - After boot, a 10-second delay is introduced for setting up.
 *
 * 4. Communication Behavior
 *    - The Client first transmits a fixed-size buffer (default: 1000 bytes) using
 *      `TEST_BAUDRATE1` (default: 115200 bps).
 *    - The Host receives the data using the same baudrate.
 *    - After a delay, roles reverse for a second data exchange using `TEST_BAUDRATE2`
 *      (default: 3000000 bps).
 *    - Transmission and reception support:
 *        * Non-blocking mode (default)
 *        * Blocking mode (by setting `NON_BLOCKING_MODE = 0`)
 *
 * 5. Verification & Logging
 *    - After each operation, the following are validated:
 *        * Transmitted or received byte count
 *        * UART hardware status (errors like framing/parity)
 *        * Event callbacks (only in non-blocking mode)
 *    - Logs are printed to help debug baudrate changes and transmission flow.
 *
 * 6. Customization
 *    - Modify the following macros for testing and tuning:
 *        * `TEST_BAUDRATE1` → Baudrate for phase 1 (Client TX, Host RX)
 *        * `TEST_BAUDRATE2` → Baudrate for phase 2 (Host TX, Client RX)
 *        * `NON_BLOCKING_MODE` → Enable blocking mode by setting to 0
 *    - Adjust transmit/receive buffer size in source if needed.
 *    - The application uses `uart_event_cb()` as the registered UART callback.
 *
 ******************************************************************************/

/**
 * \brief       Entry point for the UART Flow Control Host sample application
 *
 * \details     This function acts as the main application logic for the host side
 *              of the UART flow control demonstration. It performs the following steps:
 *              - Waits 10 seconds
 *              - Initializes the UART instance and sets the event callback
 *              - Invokes the host-side flow control test
 *              - Logs the result of the test (success or failure)
 *              - Enters an infinite loop after test completion
 *
 * \param       test_baudrate1   Baudrate used for receiving data
 * \param       test_baudrate2   Baudrate used for transmitting data
 */

void uart_fc_sample_host_app_main(uint32_t test_baudrate1, uint32_t test_baudrate2)
{
    /* Adding 10 seconds delay for setting up */
    vTaskDelay(10000);

    LOG_INFO(LOG_MOD_UART,"Starting UART Flow control host Sample App! \n");

    id = UART0;
    fp_event_cb = uart_event_cb;

    if ((rc = uart_fc_sample_host(id, test_baudrate1, test_baudrate2)) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART,"UART_FLOW_CONTROL_HOST FAILED! rc = %d\n", rc);
    }
    else {
        LOG_INFO(LOG_MOD_UART,"UART_FLOW_CONTROL_HOST SUCCESSFULL\n");
    }

    LOG_INFO(LOG_MOD_UART,"UART Flow control host Sample App Completed!\n");

    while(1) {
        ;
    }

    return;
}

/**
 * \brief       Entry point for the UART Flow Control Client sample application
 *
 * \details     This function acts as the main application logic for the client side
 *              of the UART flow control demonstration. It performs the following steps:
 *              - Waits 10 seconds
 *              - Initializes the UART instance and sets the event callback
 *              - Invokes the client-side flow control test
 *              - Logs the result of the test (success or failure)
 *              - Enters an infinite loop after test completion
 *
 * \param       test_baudrate1   Baudrate used for transmitting data
 * \param       test_baudrate2   Baudrate used for receiving data
 */

void uart_fc_sample_client_app_main(uint32_t test_baudrate1, uint32_t test_baudrate2)
{
    /* Adding 10 seconds delay for setting up*/
    vTaskDelay(10000);

    LOG_INFO(LOG_MOD_UART,"Starting UART Flow control client Sample App! \n");

    id = UART0;
    fp_event_cb = uart_event_cb;

    if ((rc = uart_fc_sample_client(id, test_baudrate1, test_baudrate2)) != UART_OK) {
        LOG_ERROR(LOG_MOD_UART,"UART_FLOW_CONTROL_CLIENT FAILED! rc = %d\n", rc);
    }
    else {
        LOG_INFO(LOG_MOD_UART,"UART_FLOW_CONTROL_CLIENT SUCCESSFULL\n");
    }

    LOG_INFO(LOG_MOD_UART,"UART Flow control client Sample App Completed!\n");

    while(1) {
        ;
    }

    return;
}

/**
 * Task wrapper for UART test
 */
void uart_sample_task(void *pvParameters)
{
#if FLOW_CONTROL_ENABLED
    #if FLOW_CONTROL_HOST_SAMPLE_APP
        uart_fc_sample_host_app_main(TEST_BAUDRATE1, TEST_BAUDRATE2);
    #else
        uart_fc_sample_client_app_main(TEST_BAUDRATE1, TEST_BAUDRATE2);
    #endif
#else
    uart_sample_app_main();
#endif /* FLOW_CONTROL_ENABLED */

    vTaskDelete(NULL);  
}

/**
 * Application entry point to create UART sample task
 */
void uart_sample_app_task(void)
{
    xTaskCreateStatic(
        uart_sample_task,
        "UART_SAMPLE_APP",
        SAMPLE_APP_STACK_DEPTH,
        NULL,
        tskIDLE_PRIORITY + 1,
        xStackSampleApp,
        &xTaskBufferSampleApp
    );
}
