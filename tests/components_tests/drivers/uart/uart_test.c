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
 * \file uart_test.c
 *
 * \brief   This file contains functions to unit test the UART driver
 * 
 */

//****************************** Include files *********************************

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "Driver_Common.h"
#include "dev_common.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "hardware_defs.h"
#include "uart.h"
#include "uart_test.h"
#include "logger.h"
#include "clk.h"
#include "pinmux.h"

//************************ Local Variable Definitions **************************

static volatile uint32_t uart_event_type;
static volatile uint32_t uart_event_flag;

static uart_cb_t fp_event_cb;
static uart_instance_en uart_id;
uint32_t test_baud_rate;
TickType_t uart_timeout_ticks = pdMS_TO_TICKS(2000);

typedef enum {
    TX_BLOCK,       /* Transmit - blocking */
    TX_NONBLOCK,    /* Transmit - non-blocking */
    RX_BLOCK,       /* Receive - blocking */
    RX_NONBLOCK     /* Receive - non-blocking */
} uart_test_mode_t;

// Declare payload type
typedef struct {
    const char *name;
    char *data;
    uint32_t len;
    const char *type;
} uart_payload_t;

/* Buffers */
static char buf_1b_char[] = { 'A' };
static char buf_char_3[]  = { 'A', 'B', 'C' };
static char buf_hex_3[]   = { 0x31, 0x2A, 0x3F };
static char buf_bin_3[]   = { 0b00110010,0b00101101, 0b01000001   };
static char buf_char_10[] = { '1','2','3','4','5','6','7','8','9','0' };
static char buf_hex_10[]  = { 0x48, 0x65, 0x6C, 0x6C, 0x6F, 0x20, 0x57, 0x6F, 0x72, 0x6C };
static char buf_bin_10[]  = { 0b01010101, 0b01100001, 0b01110010, 0b01110100, 0b00100000,
                                0b01010100, 0b01100101, 0b01110011, 0b01110100, 0b01110011};
static char uart_tx_buf[] ="In the rapidly evolving world of embedded systems,  \
communication protocols play a pivotal role in ensuring seamless data exchange between \
devices. Among the various serial communication standards, RS485 stands out due to its \
differential signaling capabilities, which provide enhanced noise immunity and support for \
longer cable lengths compared to traditional single-ended interfaces like RS232. The \
differential format employed by RS485 sends complementary signals over two separate twisted \
pair wires, allowing the receiver to subtract the noise common to both lines and recover the \
original data signal with greater fidelity. This technology has made RS485 the backbone of \
industrial automation, building management systems, and many other applications where reliable \
communication over extended distances is essential. Moreover, the DW_apb_uart module supports \
RS485 protocol with hardware-controlled driver enable (DE) and receiver enable (RE) signals.\
These signals are programmable, allowing fine-tuning of assertion and de-assertion times to \
match specific hardware requirements and optimize performance. The ability to configure the \
active levels of DE and RE further adds flexibility to interface with various transceiver \
chips and system designs. As embedded systems continue to grow in complexity, the integration \
of such versatile communication modules becomes increasingly important, enabling developers \
to build robust, scalable, and efficient systems. Testing these communication interfaces with \
data sizes ranging from a few bytes to large buffers exceeding one kilobyte ensures reliability \
under different load conditions and helps detect potential issues early in the development cycle. \
In conclusion, RS485 and its support in UART drivers like DW_apb_uart provide essential tools \
for achieving stable and high-quality serial communication in modern embedded applications.";

static uart_payload_t test_payloads[] = {
    { "1B Char",  buf_1b_char,  sizeof(buf_1b_char),  "char" },
    { "3B Char",  buf_char_3,   sizeof(buf_char_3),   "char" },
    { "3B Hex",   buf_hex_3,    sizeof(buf_hex_3),    "hex" },
    { "3B Bin",   buf_bin_3,    sizeof(buf_bin_3),    "bin" },
    { "10B Char", buf_char_10,  sizeof(buf_char_10),  "char" },
    { "10B Hex",  buf_hex_10,   sizeof(buf_hex_10),   "hex" },
    { "10B Bin",  buf_bin_10,   sizeof(buf_bin_10),   "bin" },
};

static char uart_rx_buf[UART_RX_SIZE + 10];

//************************ Local Function Declarations *************************

#if CONFIG_MODULE_UART_0_ENABLED
    static void uart0_test_event_cb(uint32_t event, void *user_data);
#endif
#if CONFIG_MODULE_UART_1_ENABLED
    static void uart1_test_event_cb(uint32_t event, void *user_data);
#endif
#if CONFIG_MODULE_UART_LP_ENABLED
    static void uart_lp_test_event_cb(uint32_t event, void *user_data);
#endif

//**************************** Function definitions ****************************

/**
 * \brief   UART0/1 event handling functions
 * \param   event - event reported by the driver
 * \return  none
 */

#if CONFIG_MODULE_UART_0_ENABLED
static void uart0_test_event_cb(uint32_t event_mask, void *user_data)
{
    LOG_DEBUG(LOG_MOD_UART, "uart0: event 0x%x raised\n", event_mask);
    uart_event_type = event_mask;
    uart_event_flag = 1;
}
#endif

#if CONFIG_MODULE_UART_1_ENABLED
static void uart1_test_event_cb(uint32_t event_mask, void *user_data)
{
    LOG_DEBUG(LOG_MOD_UART, "uart1: event 0x%x raised\n", event_mask);
    uart_event_type = event_mask;
    uart_event_flag = 1;
}
#endif

#if CONFIG_MODULE_UART_LP_ENABLED
static void uart_lp_test_event_cb(uint32_t event_mask, void *user_data)
{
    LOG_DEBUG(LOG_MOD_UART, "lp_uart: event 0x%x raised\n", event_mask);
    uart_event_type = event_mask;
    uart_event_flag = 1;
}
#endif

/**
 * @brief	Configure the UART pin muxing
 * @return	none
 */
void uart_test_config_mux(void)
{
#if CONFIG_MODULE_UART_0_ENABLED
    /// configure UART0 pins - select port UART0_RX_C
    HW_REG_FIELD_WRITE(GLOBAL_BASE_ADDRESS, GLOBAL_PERIF_UART_PORT_CTRL, UART0_RX_SEL, 2)
    pinmux_set_pin_function(I2C_SLV_SDA, I2C_SLV_SDA__UART0_TX);
    pinmux_set_pin_function(I2C_SLV_SCL, I2C_SLV_SCL__UART0_RX);
#endif

#if CONFIG_MODULE_UART_1_ENABLED
    /// configure UART1 pins
    pinmux_set_pin_function(SPI_MSTR_MOSI, SPI_MSTR_MOSI__UART1_TX);
    pinmux_set_pin_function(SPI_MSTR_MISO, SPI_MSTR_MISO__UART1_RX);
#endif

#if CONFIG_MODULE_UART_LP_ENABLED
    /// configure LP_UART pins, use SPI_SLV_CLK/CS) as LP_UART_TX/RX
    pinmux_set_pin_function(SPI_SLV_CLK, SPI_SLV_CLK__UART_LP_TX);
    pinmux_set_pin_function(SPI_SLV_CS, SPI_SLV_CS__UART_LP_RX);
#endif
}

/**
 * \brief   Select the UART instance and baud rate to test.
 * \param   inst_id UART instance ID (e.g., UART0, UART1, UARTLP).
 * \param   baud_rate The desired UART baud rate for testing.
 * \return  UART_TEST_RC_OK if successful, UART_TEST_RC_FAIL otherwise.
 */
uint32_t uart_set_inst_baud_rate(uint32_t inst_id, uint32_t baud_rate)
{
    uint32_t rc = UART_TEST_RC_OK;

    uart_id = inst_id;
    test_baud_rate = baud_rate;

    switch (inst_id) {
#if CONFIG_MODULE_UART_0_ENABLED
        case UART0:
            fp_event_cb = uart0_test_event_cb;
            break;
#endif

#if CONFIG_MODULE_UART_1_ENABLED
        case UART1:
            fp_event_cb = uart1_test_event_cb;
            break;
#endif

#if CONFIG_MODULE_UART_LP_ENABLED
        case UARTLP:
            fp_event_cb = uart_lp_test_event_cb;
            break;
#endif

        default:
            rc = UART_TEST_RC_FAIL;
            break;
    }

    return rc;
}

/**
 * \brief   Prepares the specified UART instance for send/receive operations with given baud rate.
 * \param   id The UART instance ID.
 * \param   mask The interrupt mask (e.g., UART_TX_INT, UART_RX_INT) to check busy status.
 * \param   baud_rate The desired baud rate for the UART configuration.
 * \return  UART_TEST_RC_OK if preparation is successful, UART_TEST_RC_FAIL otherwise.
 */
uint32_t uart_sample_prepare_send_receive_with_baud(uart_instance_en id, uint32_t mask ,
                                                        uint32_t baud_rate)
{
    uint32_t achieved_baudrate = 0;
    uart_status_en rc;

    if ((rc = uart_init(id)) != UART_OK) {
        return UART_TEST_RC_FAIL;
    }

    uart_config_t cfg = {
        .baud_rate    = baud_rate,
        .flow_control = 0,
        .stop_bits    = UART_TEST_DEFAULT_STOP_BITS,
        .parity       = UART_TEST_DEFAULT_PARITY,
        .char_len     = UART_TEST_DEFAULT_DATA_BITS
    };

    LOG_DEBUG(LOG_MOD_UART, "Baudrate set: %d\n", cfg.baud_rate);

    /* configure to UART mode: 8 bits, no parity, 1 stop bit, no flow control */
    if ((rc = uart_set_configuration(id, &cfg, &achieved_baudrate)) != UART_OK) {
        return UART_TEST_RC_FAIL;
    }

    LOG_DEBUG(LOG_MOD_UART, "Achieved Baudrate: %d\n", achieved_baudrate);

    /* verify the device is not busy for the requested operation */
    uart_hw_status_t hw_status = uart_get_status(id);
    if (mask == UART_TX_INT) {
        if (hw_status.tx_busy) {
            return UART_TEST_RC_FAIL;
        }
    } else {
        if (hw_status.rx_busy) {
            return UART_TEST_RC_FAIL;
        }
    }

    return UART_TEST_RC_OK;
}

/**
 * \brief   test initialization and de-initialization of the selected UART instance
 * \return  UART_TEST_RC_OK if initialization and de-initialization
 *          are successful, UART_TEST_RC_FAIL otherwise.
 */
uint32_t uart_test_init_uninit(void)
{
    uart_status_en rc;

    if ((rc = uart_init(uart_id)) != UART_OK) {
        return rc;
    }

    if ((rc = uart_deinit(uart_id)) != UART_OK) {
        return rc;
    }

    return UART_TEST_RC_OK;
}

/**
 * \brief   Test blocking transmission using the selected instance.
 * \return  UART_TEST_RC_OK if the blocking transmission is successful,
 * UART_TEST_RC_FAIL otherwise.
 */
uint32_t uart_test_tx_blocking(void)
{
    uart_status_en rc;
    bool wait_for_tx_fifo_drain = true;

    if ((rc = uart_sample_prepare_send_receive_with_baud(uart_id, UART_TX_INT,
            test_baud_rate)) != UART_OK) {
        return rc;
    }

    LOG_INFO(LOG_MOD_UART, "UART blocking send: start\n");

    /* send buffer to UART Tx FIFO */
    if ((rc = uart_put_blocking(uart_id, uart_tx_buf, sizeof(uart_tx_buf), UART_TEST_TX_TIMEOUT,
                                                            wait_for_tx_fifo_drain)) != UART_OK) {
        return rc;
    }

    /* verify driver status is correct */
    uart_hw_status_t hw_status = uart_get_status(uart_id);
    if (hw_status.tx_busy) {
        return UART_TEST_RC_FAIL;
    }

    /* release UART instance */
    if (uart_deinit(uart_id) != UART_OK) {
        return UART_TEST_RC_FAIL;
    }

    return UART_TEST_RC_OK;
}

/**
 * \brief   Test blocking reception using the selected instance.
 * \return  UART_TEST_RC_OK if the blocking reception is successful, UART_TEST_RC_FAIL otherwise.
 */
uint32_t uart_test_rx_blocking(void)
{
    uart_status_en rc;
    /* Check valid receive operation */
    if ((rc = uart_sample_prepare_send_receive_with_baud(uart_id, UART_RX_INT,
            test_baud_rate)) != UART_OK) {
        return rc;
    }

    LOG_INFO(LOG_MOD_UART, "UART blocking receive: start\n");

    /* receive buffer from UART Rx FIFO */
    if ((rc = uart_get_blocking(uart_id, uart_rx_buf, UART_TEST_DATA_RECIEVE_SIZE,
        UART_TEST_RX_TIMEOUT)) != UART_OK) {
        return rc;
    }

    /* verify driver status is correct */
    uart_hw_status_t hw_status = uart_get_status(uart_id);
    if (hw_status.rx_busy || hw_status.uart_status.framing_error ||
                    hw_status.uart_status.parity_error || hw_status.uart_status.break_detected) {
        return UART_TEST_RC_FAIL;
    }

    uart_rx_buf[UART_RX_SIZE] = '\0';
    LOG_DEBUG(LOG_MOD_SYSTEM, "%s: Received: %s\n", __FUNCTION__, uart_rx_buf);

    /* release UART instance */

    if (uart_deinit(uart_id) != UART_OK) {
        return UART_TEST_RC_FAIL;
    }

    return UART_TEST_RC_OK;
}

/**
 * \brief   Test non-blocking transmission using the selected instance.
 * \return  UART_TEST_RC_OK if the non-blocking transmission is successful,
 *          UART_TEST_RC_FAIL otherwise.
 */
uint32_t uart_test_tx_nonblocking(void)
{
    uart_status_en rc;

    if ((rc = uart_sample_prepare_send_receive_with_baud(uart_id, UART_TX_INT,
            test_baud_rate)) != UART_OK) {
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
    if (uart_put_non_blocking(uart_id, &put_config) != UART_OK) {
        return UART_TEST_RC_FAIL;
    }

    /* wait for send complete event */
    TickType_t start_tick = xTaskGetTickCount();

    while (uart_event_flag == 0) {
    if ((xTaskGetTickCount() - start_tick) > uart_timeout_ticks) {
        LOG_ERROR(LOG_MOD_UART, "Timeout waiting for UART event\n");
        return UART_TEST_RC_FAIL;
    }
    vTaskDelay(1);
    }

    if (uart_event_type != UART_SUCCESS) {
        LOG_ERROR(LOG_MOD_SYSTEM, "%s: unexpected event = 0x%x\n", __FUNCTION__, uart_event_type);
        return UART_TEST_RC_FAIL;
    }

    /* verify driver status is correct */
    uart_hw_status_t hw_status = uart_get_status(uart_id);
    if (hw_status.tx_busy) {
        return UART_TEST_RC_FAIL;
    }

    if (uart_deinit(uart_id) != UART_OK) {
        return UART_TEST_RC_FAIL;
    }

    return UART_TEST_RC_OK;
}

/**
 * \brief   Test non-blocking reception using the selected instance.
 * \return  UART_TEST_RC_OK if the non-blocking reception is successful,
 *          UART_TEST_RC_FAIL otherwise.
 */
uint32_t uart_test_rx_nonblocking(void)
{
    uart_status_en rc;
    /**
     * Check valid receive operation
     */
    if ((rc = uart_sample_prepare_send_receive_with_baud(uart_id, UART_RX_INT,
            test_baud_rate)) != UART_OK) {
        return rc;
    }

    uint32_t received_chars = 0;

    uart_event_flag = 0;

    uart_get_config_t get_config = {
        .get_buff   = uart_rx_buf,
        .num        = UART_TEST_DATA_RECIEVE_SIZE,
        .callback   = fp_event_cb,
        .user_data  = NULL
    };


    LOG_INFO(LOG_MOD_UART, "UART non-blocking receive: start\n");

    /* receive buffer from UART Rx FIFO */
    if (uart_get_non_blocking(uart_id, &get_config, &received_chars) != UART_OK) {
        return UART_TEST_RC_FAIL;
    }

    LOG_INFO(LOG_MOD_UART,"Received Char %d ",received_chars);
    /* wait for receive complete event */
    TickType_t start_tick = xTaskGetTickCount();

    while (uart_event_flag == 0) {
    if ((xTaskGetTickCount() - start_tick) > uart_timeout_ticks) {
        LOG_ERROR(LOG_MOD_UART, "Timeout waiting for UART event\n");
        return UART_TEST_RC_FAIL;
    }
    vTaskDelay(1);
    }

    if (uart_event_type != UART_SUCCESS) {
        LOG_DEBUG(LOG_MOD_UART, "%s: unexpected event = 0x%x\n", __FUNCTION__, uart_event_type);
        return UART_TEST_RC_FAIL;
    }

    uart_rx_buf[UART_TEST_DATA_RECIEVE_SIZE] = '\0';
    LOG_DEBUG(LOG_MOD_SYSTEM, "%s: Received: %s\n", __FUNCTION__, uart_rx_buf);

    /* verify driver status is correct */
    uart_hw_status_t hw_status = uart_get_status(uart_id);
    if (hw_status.rx_busy || hw_status.uart_status.framing_error || 
                    hw_status.uart_status.parity_error || hw_status.uart_status.break_detected) {
        return UART_TEST_RC_FAIL;
    }
    /* release UART instance */

    if (uart_deinit(uart_id) != UART_OK) {
        return UART_TEST_RC_FAIL;
    }

    return UART_TEST_RC_OK;
}

/**
 * \brief   Initiates a non-blocking transmission of a specified data buffer.
 * \param   uart_id The UART instance ID.
 * \param   data Pointer to the data buffer to be transmitted.
 * \param   len The number of bytes to transmit.
 * \return  UART_TEST_RC_OK if the non-blocking transmission is initiated successfully
 *          and completes, UART_TEST_RC_FAIL otherwise.
 */
uint32_t uart_put_non_blocking_all(uart_instance_en uart_id, char *data, uint32_t len)
{
    uart_status_en rc;

    uart_event_flag = 0;

    uart_put_config_t put_config = {
        .put_buff                = data,
        .num                     = len,
        .callback                = fp_event_cb,
        .user_data               = NULL,
        .wait_for_tx_fifo_drain  = true
    };

    LOG_INFO(LOG_MOD_UART, "UART non-blocking send: start\n");

    /* send buffer to UART Tx FIFO */
    if (uart_put_non_blocking(uart_id, &put_config) != UART_OK) {
        return UART_TEST_RC_FAIL;
    }

    /* wait for send complete event */
    TickType_t start_tick = xTaskGetTickCount();

    while (uart_event_flag == 0) {
    if ((xTaskGetTickCount() - start_tick) > uart_timeout_ticks) {
        LOG_ERROR(LOG_MOD_UART, "Timeout waiting for UART event\n");
        return UART_TEST_RC_FAIL;
    }
    vTaskDelay(1);
    }

    if (uart_event_type != UART_SUCCESS) {
        LOG_ERROR(LOG_MOD_SYSTEM, "%s: unexpected event = 0x%x\n", __FUNCTION__, uart_event_type);
        return UART_TEST_RC_FAIL;
    }

    return UART_TEST_RC_OK;
}

/**
 * \brief   Initiates a non-blocking reception of a specified number of bytes.
 * \param   uart_id The UART instance ID.
 * \param   len The number of bytes to receive.
 * \return  UART_TEST_RC_OK/UART_TEST_RC_FAIL
 */
uint32_t uart_get_non_blocking_all(uart_instance_en uart_id, uint32_t len)
{
    uart_status_en rc;
    uint32_t received_chars = 0;
    uart_event_flag = 0;

    uart_get_config_t get_config = {
        .get_buff   = uart_rx_buf,
        .num        = len,
        .callback   = fp_event_cb,
        .user_data  = NULL
    };

    LOG_INFO(LOG_MOD_UART, "UART non-blocking receive: start\n");

    /* receive buffer from UART Rx FIFO */
    if (uart_get_non_blocking(uart_id, &get_config, &received_chars) != UART_OK) {
        return UART_TEST_RC_FAIL;
    }

    /* wait for receive complete event */
    TickType_t start_tick = xTaskGetTickCount();

    while (uart_event_flag == 0) {
    if ((xTaskGetTickCount() - start_tick) > uart_timeout_ticks) {
        LOG_ERROR(LOG_MOD_UART, "Timeout waiting for UART event\n");

        return UART_TEST_RC_FAIL;
    }
    vTaskDelay(1);
    }

    if (uart_event_type != UART_SUCCESS) {
        LOG_DEBUG(LOG_MOD_UART, "%s: unexpected event = 0x%x\n", __FUNCTION__, uart_event_type);

        return UART_TEST_RC_FAIL;
    }

    uart_rx_buf[len] = '\0';

    /* verify driver status is correct */
    uart_hw_status_t hw_status = uart_get_status(uart_id);
    if (hw_status.rx_busy || hw_status.uart_status.framing_error || 
                    hw_status.uart_status.parity_error || hw_status.uart_status.break_detected) {
        return UART_TEST_RC_FAIL;
    }

    return UART_TEST_RC_OK;
}

/**
 * \brief   Runs all defined UART test cases (blocking/non-blocking TX/RX with various payload).
 * \return  UART_TEST_RC_OK/UART_TEST_RC_FAIL
 */
uint32_t uart_test_run_all_cases(void)
{
    const uart_test_mode_t modes[] = { TX_BLOCK, TX_NONBLOCK, RX_BLOCK, RX_NONBLOCK };
    const char* mode_names[] = { "TX_BLOCKING","TX_NON_BLOCKING","RX_BLOCKING","RX_NON_BLOCKING"};
    int total = 0, passed = 0;
    uart_status_en rc;

    for (int m = 0; m < sizeof(modes)/sizeof(modes[0]); m++) {
        uart_test_mode_t mode = modes[m];

        for (int i = 0; i < sizeof(test_payloads)/sizeof(test_payloads[0]); i++) {
            uart_payload_t *p = &test_payloads[i];
            total++;

            char msg[128];
            snprintf(msg, sizeof(msg), "TC_%d [%s, %s]", total, p->name, mode_names[m]);
            LOG_INFO(LOG_MOD_UART, "Running %s\n", msg);

            /* Init UART */
            rc = uart_sample_prepare_send_receive_with_baud(uart_id,
                (mode == RX_BLOCK || mode == RX_NONBLOCK) ? UART_RX_INT : UART_TX_INT,
                test_baud_rate);
            if (rc != UART_OK) {
                LOG_ERROR(LOG_MOD_UART, "%s - UART prepare failed\n", msg);
                continue;
            }

            /* Perform send/receive */
            if (mode == TX_BLOCK) {
                rc = uart_put_blocking(uart_id, p->data, p->len, UART_TEST_TX_TIMEOUT, true);
            } else if (mode == TX_NONBLOCK) {
                rc = uart_put_non_blocking_all(uart_id, p->data, p->len);
            } else if (mode == RX_BLOCK) {
                memset(uart_rx_buf, 0, sizeof(uart_rx_buf));

                rc = uart_get_blocking(uart_id, uart_rx_buf, p->len, UART_TEST_RX_TIMEOUT);
                uart_rx_buf[p->len] = '\0';
                LOG_INFO(LOG_MOD_UART, "Received Data: %s \n", uart_rx_buf);
                if (memcmp(uart_rx_buf, p->data, p->len) != 0) {
                    LOG_ERROR(LOG_MOD_UART, "Data Mismatch! Expected: %s, Received: %s\n",
                        p->data, uart_rx_buf);
                    rc = UART_ERROR;
                }
            } else if (mode == RX_NONBLOCK) {
                memset(uart_rx_buf, 0, sizeof(uart_rx_buf));

                rc = uart_get_non_blocking_all(uart_id, p->len);
                LOG_INFO(LOG_MOD_UART, "Received Data: %s \n", uart_rx_buf);
                if (memcmp(uart_rx_buf, p->data, p->len) != 0) {
                    LOG_ERROR(LOG_MOD_UART, "Data Mismatch! Expected: %s, Received: %s\n",
                        p->data, uart_rx_buf);
                    rc = UART_ERROR;
                }
            }

            /* verify driver status is correct */
            uart_hw_status_t hw_status = uart_get_status(uart_id);
            if (hw_status.tx_busy) {
                return UART_TEST_RC_FAIL;
            }

            if (rc != UART_OK) {
                LOG_ERROR(LOG_MOD_UART, "%s - Transfer failed\n", msg);
                uart_deinit(uart_id);
                continue;
            }

            if (uart_deinit(uart_id) != UART_OK) {
                LOG_ERROR(LOG_MOD_UART, "%s - Deinit failed\n", msg);
                continue;
            }

            LOG_INFO(LOG_MOD_UART, "%s - PASS\n", msg);
            passed++;
        }
    }

    LOG_INFO(LOG_MOD_UART, "UART Test Summary: %d/%d Passed\n", passed, total);

    return (passed == total) ? UART_TEST_RC_OK : UART_TEST_RC_FAIL;
}

/**
 * \brief   Test UART API behavior when passed invalid parameters.
 *
 * \details This test verifies that the UART driver correctly returns error codes
 *          or handles scenarios when invalid arguments are passed to its APIs.
 *          Each parameter has a valid range as noted in the macro definitions.
 *
 * \return  UART_TEST_RC_OK if all invalid parameter checks pass ,
 *          otherwise UART_TEST_RC_FAIL.
 */
uint32_t uart_test_invalid_parameter(void)
{
    uart_status_en rc;
    uint32_t achieved_baudrate = 0, received_chars = 0;
    char tx_buf[8] = {0};
    uart_config_t cfg = {
        .baud_rate    = UART_TEST_DEFAULT_BAUD_RATE,
        .flow_control = 0,
        .stop_bits    = UART_TEST_DEFAULT_STOP_BITS,   /* Valid range: 0 to 2 */
        .parity       = UART_TEST_DEFAULT_PARITY,      /* Valid range: 0 to 2 */
        .char_len     = UART_TEST_DEFAULT_DATA_BITS    /* Valid range: 0 to 2 */
    };
    uart_put_config_t put_config = {
        .put_buff                = tx_buf,
        .num                     = sizeof(tx_buf),
        .callback                = fp_event_cb,
        .user_data               = NULL,
        .wait_for_tx_fifo_drain  = true
    };
    uart_get_config_t get_config = {
        .get_buff = tx_buf,
        .num = sizeof(tx_buf),
        .callback = fp_event_cb,
        .user_data = NULL
    };

    /* Invalid stop bits: valid range is 0 to 2 */
    cfg.stop_bits = UART_TEST_ERROR_STOP_BITS;
    if ((rc = uart_set_configuration(UART_TEST_VALID_INSTANCE_ID,
        &cfg, &achieved_baudrate)) != UART_ERROR_STOP_BITS) {
        LOG_DEBUG(LOG_MOD_UART, "uart_set_configuration() invalid stop_bits = %d - failed\n",
            cfg.stop_bits);

        return UART_TEST_RC_FAIL;
    }

    /* Invalid parity: valid range is 0 to 2 */
    cfg.stop_bits = UART_TEST_DEFAULT_STOP_BITS;
    cfg.parity = UART_TEST_ERROR_PARITY;
    if ((rc = uart_set_configuration(UART_TEST_VALID_INSTANCE_ID,
        &cfg, &achieved_baudrate)) != UART_ERROR_PARITY) {
        LOG_DEBUG(LOG_MOD_UART, "uart_set_configuration() invalid parity = %d - failed\n",
            cfg.parity);

        return UART_TEST_RC_FAIL;
    }

    /* Invalid character length: valid range is 0 to 2 */
    cfg.parity = UART_TEST_DEFAULT_PARITY;
    cfg.char_len = UART_TEST_ERROR_CHAR_LEN;
    if ((rc = uart_set_configuration(UART_TEST_VALID_INSTANCE_ID,
        &cfg, &achieved_baudrate)) != UART_ERROR_DATA_BITS) {
        LOG_DEBUG(LOG_MOD_UART, "uart_set_configuration() invalid char_len = %d - failed \n",
            cfg.char_len);

        return UART_TEST_RC_FAIL;
    }

    /* Invalid baud rate */
    cfg.char_len = UART_TEST_DEFAULT_DATA_BITS;
    cfg.baud_rate = UART_TEST_ERROR_BAUD_RATE;
    if ((rc = uart_set_configuration(UART_TEST_VALID_INSTANCE_ID,
        &cfg, &achieved_baudrate)) != UART_ERROR_BAUDRATE) {
        LOG_DEBUG(LOG_MOD_UART, "uart_set_configuration() invalid baud_rate = %d - failed \n",
            cfg.baud_rate);

        return UART_TEST_RC_FAIL;
    }

    /* UART not initalized */
    rc = uart_put_non_blocking(UART_TEST_VALID_INSTANCE_ID, &put_config);
    if (rc != UART_ERROR_NOT_INITIALIZED) {
        LOG_DEBUG(LOG_MOD_UART, "uart_put_non_blocking(): UART_NOT_INITIALIZED failed\n");

        return UART_TEST_RC_FAIL;
    }

    rc = uart_put_blocking(UART_TEST_VALID_INSTANCE_ID, tx_buf,
        sizeof(tx_buf),UART_TEST_TX_TIMEOUT, true);
    if (rc != UART_ERROR_NOT_INITIALIZED) {
        LOG_DEBUG(LOG_MOD_UART, "uart_put_blocking(): UART_NOT_INITIALIZED failed\n");

        return UART_TEST_RC_FAIL;
    }

    rc = uart_get_non_blocking(UART_TEST_VALID_INSTANCE_ID, &get_config, &received_chars);
    if (rc != UART_ERROR_NOT_INITIALIZED) {
        LOG_DEBUG(LOG_MOD_UART, "uart_get_non_blocking(): UART_NOT_INITIALIZED failed\n");

        return UART_TEST_RC_FAIL;
    }

    rc = uart_get_blocking(UART_TEST_VALID_INSTANCE_ID, tx_buf,
        sizeof(tx_buf), UART_TEST_TX_TIMEOUT);
    if (rc != UART_ERROR_NOT_INITIALIZED) {
        LOG_DEBUG(LOG_MOD_UART, "uart_get_blocking(): UART_NOT_INITIALIZED failed\n");

        return UART_TEST_RC_FAIL;
    }

    /* -------- uart_put_non_blocking tests -------- */

    rc = uart_init(UART_TEST_VALID_INSTANCE_ID);

    /* NULL buffer */
    put_config.put_buff = NULL;
    rc = uart_put_non_blocking(UART_TEST_VALID_INSTANCE_ID, &put_config);
    if (rc != UART_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_UART, "uart_put_non_blocking(): NULL buffer failed\n");

        return UART_TEST_RC_FAIL;
    }

    /* Zero size */
    put_config.put_buff = tx_buf;
    put_config.num = 0;
    rc = uart_put_non_blocking(UART_TEST_VALID_INSTANCE_ID, &put_config);
    if (rc != UART_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_UART, "uart_put_non_blocking(): zero size failed\n");

        return UART_TEST_RC_FAIL;
    }

    /* -------- uart_put_blocking tests -------- */

    /* NULL buffer */
    rc = uart_put_blocking(UART_TEST_VALID_INSTANCE_ID, NULL, 8, UART_TEST_TX_TIMEOUT, true);
    if (rc != UART_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_UART, "uart_put_blocking(): NULL buffer failed\n");

        return UART_TEST_RC_FAIL;
    }

    /* Zero size */
    rc = uart_put_blocking(UART_TEST_VALID_INSTANCE_ID, tx_buf, 0, UART_TEST_TX_TIMEOUT, true);
    if (rc != UART_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_UART, "uart_put_blocking(): zero size failed\n");

        return UART_TEST_RC_FAIL;
    }

    /* -------- uart_get_non_blocking tests -------- */

    /* NULL transfer config */
    rc = uart_get_non_blocking(UART_TEST_VALID_INSTANCE_ID, NULL, &received_chars);
    if (rc != UART_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_UART, "uart_get_non_blocking(): NULL config failed\n");

        return UART_TEST_RC_FAIL;
    }

    /* NULL received_chars pointer */
    rc = uart_get_non_blocking(UART_TEST_VALID_INSTANCE_ID, &get_config, NULL);
    if (rc != UART_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_UART, "uart_get_non_blocking(): NULL received_chars failed\n");

        return UART_TEST_RC_FAIL;
    }

    /* NULL buffer in config */
    get_config.get_buff = NULL;
    rc = uart_get_non_blocking(UART_TEST_VALID_INSTANCE_ID, &get_config, &received_chars);
    if (rc != UART_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_UART, "uart_get_non_blocking(): NULL buffer failed\n");

        return UART_TEST_RC_FAIL;
    }

    /* Zero transfer size */
    get_config.get_buff = tx_buf;
    get_config.num = 0;
    rc = uart_get_non_blocking(UART_TEST_VALID_INSTANCE_ID, &get_config, &received_chars);
    if (rc != UART_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_UART, "uart_get_non_blocking(): zero transfer size failed\n");

        return UART_TEST_RC_FAIL;
    }

    /* -------- uart_get_blocking tests -------- */

    /* NULL buffer */
    rc = uart_get_blocking(UART_TEST_VALID_INSTANCE_ID, NULL,
        sizeof(tx_buf), UART_TEST_TX_TIMEOUT);
    if (rc != UART_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_UART, "uart_get_blocking(): NULL buffer failed\n");

        return UART_TEST_RC_FAIL;
    }

    /* Zero transfer size */
    rc = uart_get_blocking(UART_TEST_VALID_INSTANCE_ID, tx_buf, 0, UART_TEST_TX_TIMEOUT);
    if (rc != UART_ERROR_PARAMETER) {
        LOG_DEBUG(LOG_MOD_UART, "uart_get_blocking(): zero transfer size failed\n");

        return UART_TEST_RC_FAIL;
    }

    rc = uart_deinit(UART_TEST_VALID_INSTANCE_ID);

    return UART_TEST_RC_OK;
}
