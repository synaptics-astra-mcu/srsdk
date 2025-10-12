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

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "spi_sample_app.h"
#include "FreeRTOS.h"
#include "logger.h"
#include "pinmux.h"
#include "semphr.h"
#include "dev_common.h"
#include "usb_cdc.h"
#include "usb.h"

/*******************************************************************************
*                              Macro definitions
*******************************************************************************/
#define DEFAULT_STACK_DEPTH									(8 * configMINIMAL_STACK_SIZE)
#define UC_MANAGER_TASK_PRIORITY							(tskIDLE_PRIORITY + 1)

#define SPI_PROFILE_START(spiProfilingVar)  TickType_t spiProfilingVar = xTaskGetTickCount()
#define SPI_PROFILE_END(spiProfilingVar, api) \
    do { \
        TickType_t __end = xTaskGetTickCount(); \
        LOG_INFO(LOG_MOD_SPI, "Time for %s = %lu msec\n", api, (__end - spiProfilingVar)); \
    } while(0)

#if SPI_PREROLL_TRANSFER
#define USB_CDC_ENABLED             0
#define FRAME_START_TAG             0xA5A5
#define FRAME_END_TAG               0x5A5A

#define STREAM_START_TAG            0xAA55
#define STREAM_END_TAG              0x55AA

#define CMD_START_TAG               0x3C3C
#define CMD_END_TAG                 0xC3C3
#define CMD_ID_PREROLL              0x0001
#define CMD_LEN_BYTES               0x0000
#define CMD_CRC16_ZERO              0x0000

#define STREAM_HEADER_SIZE          6
#define NUM_FRAMES_TO_RECEIVE       20
#define PROTOCOL_VERSION            0x01
#define DATA_TYPE_RESERVED          0x00

#define JPEG_FRAME_SIZE_WORDS		(JPEG_FRAME_SIZE / 4)
#define JPEG_FRAME_COUNT            19
#define USB_CDC_TIMEOUT             8000

#define CRC16_MODBUS_POLY           0xA001

#define ALIGN_UP(size, align)       (((size) + ((align) - 1)) & ~((align) - 1))
#define BYTES_TO_WORDS(size)        (((size) + sizeof(uint32_t) - 1) / sizeof(uint32_t))
#define U16_LE(val)                 ((val) & 0xFF), ((val) >> 8)
#define U32_LE(val)                 ((val) & 0xFF), ((val) >> 8), ((val) >> 16), ((val) >> 24)
#define READ_U16_LE(ptr)            ((uint16_t)(ptr)[0] | ((uint16_t)(ptr)[1] << 8))
#define READ_U32_LE(ptr)            ((uint32_t)(ptr)[0] | ((uint32_t)(ptr)[1] << 8) | \
                                    ((uint32_t)(ptr)[2] << 16) | ((uint32_t)(ptr)[3] << 24))

#endif /* SPI_PREROLL_TRANSFER */

/*******************************************************************************
*                              Variable definitions
*******************************************************************************/
static SemaphoreHandle_t spi_c_semaphore;
static StaticSemaphore_t spi_c_semaphore_buf;

static SemaphoreHandle_t spi_p_semaphore;
static StaticSemaphore_t spi_p_semaphore_buf;

StackType_t  spi_sample_app_stack[DEFAULT_STACK_DEPTH];
StaticTask_t spi_sample_app_taskdef;

bool spi_timeout = false;

#if SPI_PREROLL_TRANSFER
static SemaphoreHandle_t g_cdc_1_irq_mutex;
static StaticSemaphore_t g_cdc_1_irq_mutex_buf;

typedef struct  __attribute__((packed, aligned(4))) {
    uint16_t stream_start;  /* 0xAA55 */
    uint16_t num_frames;    /* Number of frames */
    uint8_t  version;       /* 0x01 */
    uint8_t  reserved;      /* 0x00 */
} stream_header_t;

typedef struct  __attribute__((packed, aligned(4))) {
    uint16_t frame_start;   /* 0xA5A5 */
    uint16_t frame_index;   /* Frame number */
    uint32_t frame_len;     /* Frame size in bytes */
    uint16_t frame_crc;     /* CRC16 of image data */
} frame_header_t;

static uint8_t jpeg_lpsense_frame[JPEG_FRAME_COUNT * (MAX_JPEG_FRAME_SIZE)] SRAM_DATA_ATTRIBUTE;

uint8_t stream_header[STREAM_HEADER_SIZE];

static const uint16_t crc16_table[256] = {
0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241, 0xC601, 0x06C0, 0x0780, 0xC741,
0x0500, 0xC5C1, 0xC481, 0x0440, 0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40,
0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841, 0xD801, 0x18C0, 0x1980, 0xD941,
0x1B00, 0xDBC1, 0xDA81, 0x1A40, 0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41,
0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641, 0xD201, 0x12C0, 0x1380, 0xD341,
0x1100, 0xD1C1, 0xD081, 0x1040, 0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240,
0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441, 0x3C00, 0xFCC1, 0xFD81, 0x3D40,
0xFF01, 0x3FC0, 0x3E80, 0xFE41, 0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840,
0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41, 0xEE01, 0x2EC0, 0x2F80, 0xEF41,
0x2D00, 0xEDC1, 0xEC81, 0x2C40, 0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640,
0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041, 0xA001, 0x60C0, 0x6180, 0xA141,
0x6300, 0xA3C1, 0xA281, 0x6240, 0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41, 0xAA01, 0x6AC0, 0x6B80, 0xAB41,
0x6900, 0xA9C1, 0xA881, 0x6840, 0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40, 0xB401, 0x74C0, 0x7580, 0xB541,
0x7700, 0xB7C1, 0xB681, 0x7640, 0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041,
0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241, 0x9601, 0x56C0, 0x5780, 0x9741,
0x5500, 0x95C1, 0x9481, 0x5440, 0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40,
0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841, 0x8801, 0x48C0, 0x4980, 0x8941,
0x4B00, 0x8BC1, 0x8A81, 0x4A40, 0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41,
0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641, 0x8201, 0x42C0, 0x4380, 0x8341,
0x4100, 0x81C1, 0x8081, 0x4040
};
#endif /* SPI_PREROLL_TRANSFER */

/*******************************************************************************
*                              Function definitions
*******************************************************************************/
#if SPI_PREROLL_TRANSFER
#if USB_CDC_ENABLED
/**
 * \brief USB CDC (Port 1) event callback
 *
 * \details Handles events from the USB CDC interface (port 1).
 *
 * \param arg        User-supplied argument (not used in this callback)
 * \param event_base Event source identifier (should be USB_CDC_1_EVENTS)
 * \param event_id   Specific CDC event ID (e.g., CONNECTED, DISCONNECTED, LINE_STATE, LINE_CODING)
 * \param event_data Pointer to event-specific data (usb_cdc_event_data_t)
 *
 * \return           None
 */
static void usb_cdc_1_event_callback(void* arg, sys_event_base_t event_base, int32_t event_id,
                                     void* event_data)
{
    if (event_base == USB_CDC_1_EVENTS) {
        usb_cdc_event_data_t * data = (usb_cdc_event_data_t*)event_data;

        switch (event_id) {
            case USB_CDC_CONNECTED_EVENT:
                LOG_INFO(LOG_MOD_USB, "SPI SAMPLE_APP: CDC CONNECTED\n");
                xSemaphoreGive(g_cdc_1_irq_mutex);
                break;
            case USB_CDC_DISCONNECTED_EVENT:
			    LOG_INFO(LOG_MOD_USB, "SPI SAMPLE_APP:CDC DISCONNECTED\n");
			    break;
            case USB_CDC_LINE_STATE_EVENT:
                LOG_INFO(LOG_MOD_USB, "SPI SAMPLE_APP: CDC LINE STATE: dtr: %u, rts: %u\n",     \
                        data->line_state.dtr, data->line_state.rts);
                break;
            case USB_CDC_LINE_CODING_EVENT:
			    LOG_INFO(LOG_MOD_USB, "SPI SAMPLE_APP: CDC LINE CODING: bit_rate: %u,            \
                        data_bits: %u, stop_bits: %u, parity: %u\n", data->line_coding.bit_rate, \
                        data->line_coding.data_bits, data->line_coding.stop_bits,                \
                        data->line_coding.parity);
                break;
            default:
                break;
        }
    }
}

/**
 * \brief Send a JPEG image over USB CDC
 *
 * \details Transmits a JPEG frame to the host via the given USB CDC device.
 *
 * \param p_cdc_dev Pointer to the USB CDC device handle
 * \param image     Pointer to the JPEG image buffer (size defined by JPEG_FRAME_SIZE)
 *
 * \note The function uses fixed values for `a_size` (290) and `b_size` (64).
 *       Update as needed for your protocol.
 *
 * \return      None
 */
static void usb_send_jpeg(usb_cdc* p_cdc_dev, uint8_t* image)
{
    size_t sent = 0;
    uint16_t a_size = 290;
    uint16_t b_size = 64;
    sent = usb_cdc_write_string(p_cdc_dev, "JPEG");
    uint8_t bytes[4] = { (uint8_t)(a_size >> 8), (uint8_t)(a_size & 0xFF),
                         (uint8_t)(b_size >> 8), (uint8_t)(b_size & 0xFF) };
    sent = usb_cdc_write_bytes(p_cdc_dev, bytes, 4);
    sent = usb_cdc_write_bytes(p_cdc_dev, image, JPEG_FRAME_SIZE);
}
#endif /* USB_CDC_ENABLED */

/**
 * \brief Calculate CRC-16 checksum
 *
 * \details Computes a 16-bit CRC checksum for the given data buffer using
 *          a precomputed lookup table (`crc16_table`).
 *
 * \param data    Pointer to the input data buffer
 * \param length  Number of bytes in the input buffer
 *
 * \return 16-bit CRC value
 */
static uint16_t calculate_crc16(const uint8_t *data, size_t length)
{
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < length; ++i) {
        uint8_t index = (uint8_t)(crc ^ data[i]);
        crc = (crc >> 8) ^ crc16_table[index];
    }
    return crc;
}

/**
 * \brief Send preroll request over SPI
 *
 * \details Packs and aligns a preroll command frame (start tag, ID, length,
 *          CRC16=0, end tag) in little-endian format and transmits via SPI.
 *
 * \return None
 */
static void controller_send_preroll_request()
{
    uint8_t preroll_cmd_bytes[10] = {
        U16_LE(CMD_START_TAG),
        U16_LE(CMD_ID_PREROLL),
        U16_LE(CMD_LEN_BYTES),
        U16_LE(CMD_CRC16_ZERO),
        U16_LE(CMD_END_TAG)
    };

    /* Align to 32-bit for SPI transfer */
    uint32_t aligned_buffer[ALIGN_UP(sizeof(preroll_cmd_bytes),
                            sizeof(uint32_t)) / sizeof(uint32_t)] = {0};

    memcpy(aligned_buffer, preroll_cmd_bytes, sizeof(preroll_cmd_bytes));

    LOG_INFO(LOG_MOD_SPI, "Sending preroll command: start=0x%04X, id=0x%04X, end=0x%04X\n", \
             CMD_START_TAG, CMD_ID_PREROLL, CMD_END_TAG);

    controller_transfer(aligned_buffer, NULL, BYTES_TO_WORDS(sizeof(preroll_cmd_bytes)));
}

/**
 * \brief Receive preroll images over SPI
 *
 * \details Reads stream header, frame data, and footer from the controller.
 *          Validates start/end markers, CRC, and frame size.
 *
 * \return None
 */
static void controller_receive_preroll_images()
{
#if USB_CDC_ENABLED
    usb_cdc *p_cdc_dev = usb_cdc_get_device(1);
    usb_cdc_on_event(p_cdc_dev, usb_cdc_1_event_callback);
#endif

    LOG_INFO(LOG_MOD_SPI, "Starting to receive preroll images\n");

    /* Receive Start of Transmission Header (6 bytes) */
    uint32_t stream_header_aligned[2] = {0};
    controller_receive(NULL, stream_header_aligned, 2);
    if (spi_timeout) {
        return;
    }

    uint8_t *buf = (uint8_t *)stream_header_aligned;

    stream_header_t stm_hdr;
    stm_hdr.stream_start = READ_U16_LE(&buf[0]);
    stm_hdr.num_frames   = READ_U16_LE(&buf[2]);
    stm_hdr.version      = buf[4];
    stm_hdr.reserved     = buf[5];

    if (stm_hdr.stream_start != STREAM_START_TAG) {
        LOG_ERROR(LOG_MOD_SPI, "Stream start marker not received: got 0x%04X, expected 0x%04X\n",
                  stm_hdr.stream_start, STREAM_START_TAG);
        return;
    }
    LOG_INFO(LOG_MOD_SPI, "Stream header received: start=0x%04X, frames=%d, version=%d, type=%d\n",
             stm_hdr.stream_start, stm_hdr.num_frames, stm_hdr.version, stm_hdr.reserved);

#if USB_CDC_ENABLED
    LOG_DEBUG(LOG_MOD_GENERIC, "Connecting_with_the_cdc\n");
    LOG_DEBUG(LOG_MOD_GENERIC, "Started receiving the JPEG preroll frames\n");
    if (xSemaphoreTake(g_cdc_1_irq_mutex, USB_CDC_TIMEOUT / portTICK_PERIOD_MS) != pdPASS) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to connect with the USB CDC\n");
    }
#endif

    /* Receive each frame */
    for (uint16_t i = 0; i < stm_hdr.num_frames; i++) {
        vTaskDelay(200);

        uint8_t buf[sizeof(frame_header_t)];
        controller_receive(NULL, (uint32_t *)buf, BYTES_TO_WORDS(sizeof(buf)));
        if (spi_timeout) {
            return;
        }

        frame_header_t hdr;
        /* [0-1] FRAME_START_TAG (0xA5A5) */
        hdr.frame_start = READ_U16_LE(&buf[0]);
        /* [2-3] FRAME_INDEX (frame number) */
        hdr.frame_index = READ_U16_LE(&buf[2]);
        /* [4-7] FRAME_LEN (image data length in bytes) */
        hdr.frame_len   = READ_U32_LE(&buf[4]);
        /* [8-9] FRAME_CRC (CRC16 over frame payload) */
        hdr.frame_crc   = READ_U16_LE(&buf[8]);

        /* Validate frame header */
        if (hdr.frame_start != FRAME_START_TAG) {
            LOG_ERROR(LOG_MOD_SPI, "Frame start marker error for frame %d: got 0x%04X,            \
                      expected 0xA5A5\n", i + 1, hdr.frame_start);
            return;
        }

        if (hdr.frame_len == 0 || hdr.frame_len > MAX_JPEG_FRAME_SIZE) {
            LOG_ERROR(LOG_MOD_SPI, "Invalid frame size for frame %d: %u bytes (max: %u)\n",       \
                    i + 1, hdr.frame_len, MAX_JPEG_FRAME_SIZE);
            return;
        }

        if ((i + 1) * MAX_JPEG_FRAME_SIZE > sizeof(jpeg_lpsense_frame)) {
            LOG_ERROR(LOG_MOD_SPI, "Frame buffer overflow risk: index=%d\n", i + 1);
            return;
        }

        LOG_INFO(LOG_MOD_SPI, "Frame %d header: start=0x%04X, index=%d, len=%u, crc=0x%04X\n",    \
                i + 1, hdr.frame_start, hdr.frame_index, hdr.frame_len, hdr.frame_crc);

        uint8_t *frame_ptr = &jpeg_lpsense_frame[i * MAX_JPEG_FRAME_SIZE];
        /* Clear the buffer before receiving */
        memset(frame_ptr, 0, MAX_JPEG_FRAME_SIZE);

        uint32_t frame_len_words = BYTES_TO_WORDS(hdr.frame_len);

        LOG_INFO(LOG_MOD_SPI, "Receiving frame %d/%d\n", i + 1, stm_hdr.num_frames);
        controller_receive(NULL, (uint32_t *)frame_ptr, frame_len_words);
        if (spi_timeout) {
            return;
        }

        LOG_INFO(LOG_MOD_SPI, "Frame :%d received \n",i + 1);

        /* Verify CRC over the actual frame data */
        uint16_t crc_check = calculate_crc16(frame_ptr, hdr.frame_len);
        if (crc_check != hdr.frame_crc) {
            LOG_ERROR(LOG_MOD_SPI, "CRC mismatch on frame %d: expected 0x%04X, got 0x%04X\n",
                        i + 1, hdr.frame_crc, crc_check);
            return;
        } else {
            LOG_INFO(LOG_MOD_SPI, "CRC matched on frame %d: Expected CRC: %d, Calculated CRC: %d\n",
                        i + 1, hdr.frame_crc, crc_check);
        }
#if USB_CDC_ENABLED
        LOG_INFO(LOG_MOD_SPI, "Started sending the Frame :%d\n", i + 1);
        usb_send_jpeg(p_cdc_dev, frame_ptr);
        LOG_INFO(LOG_MOD_SPI, "Frame :%d sent\n", i + 1);
#endif

        /* Receive frame footer */
        uint32_t frame_footer_aligned = 0;
        controller_receive(NULL, &frame_footer_aligned, 1);
        if (spi_timeout) {
            return;
        }

        /* Extract frame end marker with consistent endianness */
        uint16_t frame_end = READ_U16_LE((uint8_t *)&frame_footer_aligned);

        if (frame_end != FRAME_END_TAG) {
            LOG_ERROR(LOG_MOD_SPI, "Frame end marker error for frame %d: got 0x%04X,        \
                      expected 0x5A5A\n", i + 1, frame_end);
            return;
        } else {
            LOG_INFO(LOG_MOD_SPI, "Frame %d footer received successfully\n", i + 1);
        }

    }
    vTaskDelay(200);
    /* Receive End of Transmission */
    uint32_t stream_footer_aligned = 0;
    controller_receive(NULL, &stream_footer_aligned, 1);
    if (spi_timeout) {
        return;
    }

    /* Extract stream end marker with consistent endianness */
    uint16_t stream_end = READ_U16_LE((uint8_t *)&stream_footer_aligned);

    if (stream_end != STREAM_END_TAG) {
        LOG_ERROR(LOG_MOD_SPI, "Stream end marker error: got 0x%04X, expected 0x%04X\n",    \
                  stream_end, STREAM_END_TAG);
    } else {
        LOG_INFO(LOG_MOD_SPI, "Stream end marker received successfully\n");
    }
}
#endif /* SPI_PREROLL_TRANSFER */

/**
 * \brief   SPI controller transfer complete callback.
 *
 * \details Called when a non-blocking controller SPI transfer completes.
 *          Sets completion flag and releases a semaphore to notify tasks.
 *
 * \param   status      SPI transfer status.
 * \param   user_data   Optional user data.
 */
void spi_contr_xfer_complete_cb(spi_transfer_status_en status, void* user_data)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    LOG_INFO(LOG_MOD_SPI, "Controller Transfer Status = %d\n", status);

    if (status == SPI_TRANSFER_DONE) {
    	if (xPortIsInsideInterrupt()) {
    		xSemaphoreGiveFromISR(spi_c_semaphore, &xHigherPriorityTaskWoken);
        }
    	else {
    		xSemaphoreGive(spi_c_semaphore);
        }
    }
}

/**
 * \brief   SPI peripheral transfer complete callback
 *
 * \details Called when a non-blocking peripheral SPI transfer completes.
 *          Sets completion flag and releases a semaphore to notify tasks.
 *
 * \param   status      SPI transfer status
 * \param   user_data   Optional user data
 */
void spi_periph_xfer_complete_cb(spi_transfer_status_en status, void* user_data)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    LOG_INFO(LOG_MOD_SPI, "Peripheral Transfer Status = %d\n", status);

    if (status == SPI_TRANSFER_DONE) {
    	if (xPortIsInsideInterrupt()) {
    		xSemaphoreGiveFromISR(spi_p_semaphore, &xHigherPriorityTaskWoken);
        }
    	else {
    		xSemaphoreGive(spi_p_semaphore);
        }
    }
}

/**
 * \brief       Initialize SPI Controller.
 *
 * \details     This function initializes the SPI controller instance.
 *              It sets configuration parameters such as clock polarity, clock phase,
 *              and data frame size, and enables the controller for communication.
 *
 * \return      None.
 */
void controller_init()
{
    spi_deinit(SPI_C);
    LOG_INFO(LOG_MOD_SPI,"CONTROLLER INIT\n");

    /* Init the function */
    spi_init(SPI_C);

    spi_disable(SPI_C);

    /* Set pin functions */
    pinmux_set_pin_function(SPI_MSTR_MISO, SPI_MSTR_MISO__SPI_MSTR_MISO);
    pinmux_set_pin_function(SPI_MSTR_MOSI, SPI_MSTR_MOSI__SPI_MSTR_MOSI);
    pinmux_set_pin_function(SPI_MSTR_CLK, SPI_MSTR_CLK__SPI_MSTR_CLK);
    pinmux_set_pin_function(SPI_MSTR_CS, SPI_MSTR_CS__SPI_MSTR_CS);

    spi_config_t spi_cfg_controller = {
        .spi_controller = true,
        .clock_mode = SPI_CPHA0_CPOL0,
        .xfer_mode = SPI_CONTROLLER_XFER_MODE,
        .frame_size = SPI_FRAME_SIZE,
        .toggle_peripheral_select = true,
        .disable_peripheral_out = false,
        .spi_clk_freq_khz = SPI_CLOCK_FREQ,
        .rx_sample_delay = 0,
    };

    uint32_t actual_clk = 0;

    if (spi_set_configuration(SPI_C, &spi_cfg_controller, &actual_clk) != 0) {
        LOG_ERROR(LOG_MOD_SPI, "SPI set cfg failed\n");
    }

    spi_controller_select_peripheral(SPI_C, 1);

    spi_enable(SPI_C);

#if SPI_NON_BLOCKING_XFER
    spi_c_semaphore = xSemaphoreCreateBinaryStatic(&spi_c_semaphore_buf);
#endif

#if SPI_PREROLL_TRANSFER
    g_cdc_1_irq_mutex = xSemaphoreCreateBinaryStatic(&g_cdc_1_irq_mutex_buf);
#endif

}

/**
 * \brief       Initialize SPI Peripheral (peripheral)
 *
 * \details     This function initializes the SPI peripheral (peripheral) instance.
 *              It configures the SPI hardware with appropriate frame settings
 *              and prepares it to receive data from the SPI controller.
 *
 * \return      None
 */
void peripheral_init()
{
    spi_deinit(SPI_P);
    LOG_INFO(LOG_MOD_SPI,"PERIPHERAL INIT\n");

    /* Initialize the Peripheral */
    spi_init(SPI_P);

    spi_disable(SPI_P);

    /* Set Pinmux Functions */
    pinmux_set_pin_function(GPIO6,GPIO6__SPI_SLV_CLK);
    pinmux_set_pin_function(GPIO7,GPIO7__SPI_SLV_MOSI);
    pinmux_set_pin_function(GPIO8,GPIO8__SPI_SLV_CS);
    pinmux_set_pin_function(GPIO9,GPIO9__SPI_SLV_MISO);

    /* Chosen port B*/
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_SPI_PORT_CTRL_OFFSET, 0x07);

    spi_config_t spi_cfg_peripheral = {
        .spi_controller = false,
        .clock_mode = SPI_CPHA0_CPOL0,
        .xfer_mode = SPI_PERIPHERAL_XFER_MODE,
        .frame_size = SPI_FRAME_SIZE,
        .toggle_peripheral_select = false,
        .disable_peripheral_out = true,
        .spi_clk_freq_khz = SPI_CLOCK_FREQ,
        .rx_sample_delay = 0,
    };

    uint32_t actual_clk = 0;

    if (spi_set_configuration(SPI_P, &spi_cfg_peripheral, &actual_clk) != 0) {
        LOG_ERROR(LOG_MOD_SPI, "SPI set cfg failed\n");
    }

    spi_enable(SPI_P);

    spi_p_semaphore = xSemaphoreCreateBinaryStatic(&spi_p_semaphore_buf);
}

/**
 * \brief       Start SPI controller data transfer
 *
 * \details     This function initiates a data transfer from the SPI controller
 *              to the SPI peripheral. Depending on implementation,
 *              this transfer may be blocking or non-blocking.
 *
 * \param       tx_buf   Pointer to the transmit buffer
 * \param       rx_buf   Pointer to the receive buffer
 * \param       len      Number of data units to transfer
 *
 * \return      None
 */
void controller_transfer(uint32_t *tx_buf, uint32_t *rx_buf, int  len)
{
    static spi_xfer_config_t xfer_controller;
    xfer_controller.tx_buff = tx_buf;
    xfer_controller.rx_buff = rx_buf;
    xfer_controller.xfer_size = len;
    xfer_controller.tx_dummy = 0xff;
    xfer_controller.callback = spi_contr_xfer_complete_cb;
    xfer_controller.wait_for_tx_fifo_drain = false;
    xfer_controller.timeout = SPI_TRANSFER_TIMEOUT;

#if SPI_NON_BLOCKING_XFER
    spi_transfer_non_blocking(SPI_C, &xfer_controller);
#else
    spi_transfer_blocking(SPI_C, &xfer_controller);
#endif

#if SPI_NON_BLOCKING_XFER && SPI_DOUBLE_BOARD_MODE
    if (xSemaphoreTake(spi_c_semaphore, SPI_SEM_TIMEOUT) != pdTRUE) {
        LOG_ERROR(LOG_MOD_SPI, "Controller transfer timed out!\n");
        spi_timeout = true;
        spi_transfer_abort(SPI_C);
    }
#endif
}

/**
 * \brief       Start SPI controller data receive
 *
 * \details     This function starts receiving data from the SPI peripheral
 *              Depending on implementation, this transfer may be blocking or non-blocking.
 *
 * \param       tx_buf   Pointer to the transmit buffer
 * \param       rx_buf   Pointer to the receive buffer
 * \param       len      Number of data units to transfer
 *
 * \return      None
 */
void controller_receive(uint32_t *tx_buf, uint32_t *rx_buf, int  len)
{
    static spi_xfer_config_t xfer_controller;
    xfer_controller.tx_buff = tx_buf;
    xfer_controller.rx_buff = rx_buf;
    xfer_controller.xfer_size = len;
    xfer_controller.tx_dummy = 0xff;
    xfer_controller.callback = spi_contr_xfer_complete_cb;
    xfer_controller.wait_for_tx_fifo_drain = false;
    xfer_controller.timeout = SPI_TRANSFER_TIMEOUT;

#if SPI_NON_BLOCKING_XFER
    spi_transfer_non_blocking(SPI_C, &xfer_controller);
#else
    spi_transfer_blocking(SPI_C, &xfer_controller);
#endif

#if SPI_NON_BLOCKING_XFER
    if (xSemaphoreTake(spi_c_semaphore, SPI_SEM_TIMEOUT) != pdTRUE) {
        LOG_ERROR(LOG_MOD_SPI, "Controller receive timed out!\n");
        spi_timeout = true;
        spi_transfer_abort(SPI_C);
    }
#endif
}

/**
 * \brief       Start SPI peripheral data transfer.
 *
 * \details     This function initiates a non-blocking data transfer from the SPI peripheral.
 *              It sets up the transfer configuration, provides transmit and receive buffers,
 *              and waits (with timeout) for the transfer to complete using a binary semaphore.
 *
 *              The transfer will continue asynchronously and invoke a callback once complete.
 *              The function blocks until the semaphore is given or timeout occurs.
 *
 * \param       tx_buf   Pointer to the transmit buffer.
 * \param       rx_buf   Pointer to the receive buffer.
 * \param       len      Number of data units to transfer.
 *
 * \return      None.
 */
void peripheral_transfer(uint32_t *tx_buf, uint32_t *rx_buf, int  len)
{
    static spi_xfer_config_t xfer_peripheral;
    xfer_peripheral.tx_buff = tx_buf;
    xfer_peripheral.rx_buff = rx_buf;
    xfer_peripheral.xfer_size = len;
    xfer_peripheral.tx_dummy = 0xff;
    xfer_peripheral.callback = spi_periph_xfer_complete_cb;
    xfer_peripheral.wait_for_tx_fifo_drain = false;
    xfer_peripheral.timeout = SPI_TRANSFER_TIMEOUT;

    spi_transfer_non_blocking(SPI_P, &xfer_peripheral);
#if SPI_DOUBLE_BOARD_MODE
    if (xSemaphoreTake(spi_p_semaphore, SPI_SEM_TIMEOUT) != pdTRUE) {
        LOG_ERROR(LOG_MOD_SPI, "Peripheral transfer timed out!\n");
        spi_timeout = true;
        spi_transfer_abort(SPI_P);
    }
#endif
}

void spi_driver_test() {
    static uint32_t controller_tx_data[SPI_TRANSFER_LENGTH] SRAM_DATA_ATTRIBUTE;

    for (int i = 0; i < SPI_TRANSFER_LENGTH; i++) {
        controller_tx_data[i] = i * 2;
    }

    static uint32_t peripheral_tx_data[SPI_TRANSFER_LENGTH] SRAM_DATA_ATTRIBUTE;

    for (int i = 0; i < SPI_TRANSFER_LENGTH; i++) {
        peripheral_tx_data[i] = i * 3;
    }

    static uint32_t controller_rx_data[SPI_TRANSFER_LENGTH] SRAM_DATA_ATTRIBUTE = { 0 };

    static uint32_t peripheral_rx_data[SPI_TRANSFER_LENGTH] SRAM_DATA_ATTRIBUTE = { 0 };

    if (SPI_SINGLE_BOARD_MODE) {
        controller_init();
        peripheral_init();

        SPI_PROFILE_START(peri_start);
        peripheral_transfer(peripheral_tx_data, peripheral_rx_data, SPI_TRANSFER_LENGTH);
        SPI_PROFILE_END(peri_start, "peripheral_transfer");

        SPI_PROFILE_START(ctrl_start);
        controller_transfer(controller_tx_data, controller_rx_data, SPI_TRANSFER_LENGTH);
        SPI_PROFILE_END(ctrl_start, "controller_transfer");

        if (xSemaphoreTake(spi_p_semaphore, SPI_SEM_TIMEOUT) != pdTRUE) {
            LOG_ERROR(LOG_MOD_SPI, "Peripheral transfer timed out!\n");
            spi_timeout = true;
            spi_transfer_abort(SPI_P);
        }
#if SPI_NON_BLOCKING_XFER
        if (xSemaphoreTake(spi_c_semaphore, SPI_SEM_TIMEOUT) != pdTRUE) {
            LOG_ERROR(LOG_MOD_SPI, "Controller transfer timed out!\n");
            spi_timeout = true;
            spi_transfer_abort(SPI_C);
        }
#endif
    }
    else if (SPI_DOUBLE_BOARD_MODE) {
        if (SPI_CONTROLLER_MODE) {
            controller_init();
            SPI_PROFILE_START(ctrl_start);
            controller_transfer(controller_tx_data, controller_rx_data, SPI_TRANSFER_LENGTH);
            SPI_PROFILE_END(ctrl_start, "controller_transfer");
        }
        else if (SPI_PERIPHERAL_MODE) {
            peripheral_init();
            SPI_PROFILE_START(peri_start);
            peripheral_transfer(peripheral_tx_data, peripheral_rx_data, SPI_TRANSFER_LENGTH);
            SPI_PROFILE_END(peri_start, "peripheral_transfer");
        }
    }

    if (!spi_timeout) {
#if SPI_CONTROLLER_MODE
        if (SPI_CONTROLLER_XFER_MODE == SPI_RECEIVE_ONLY ||
            SPI_CONTROLLER_XFER_MODE == SPI_TRANSMIT_AND_RECEIVE) {
            LOG_INFO(LOG_MOD_SPI, "CONTROLLER RX\n");
            int count_controller = 0;
            for (int i = 0; i < SPI_TRANSFER_LENGTH; i++) {
                if (controller_rx_data[i] == peripheral_tx_data[i]) {
                    count_controller++;
                }
            }
            LOG_INFO(LOG_MOD_SPI, "Controller Match Count: %d / %d\n", count_controller,
                        SPI_TRANSFER_LENGTH);

            if (count_controller == SPI_TRANSFER_LENGTH) {
                LOG_INFO(LOG_MOD_SPI, "Expected match count does match\n");
            }
            else {
                LOG_ERROR(LOG_MOD_SPI, "Expected match count does not match\n");
            }
        }
        else {
            LOG_INFO(LOG_MOD_SPI, "[SKIPPED] Controller not in RX mode\n");
        }
#endif /* SPI_CONTROLLER_MODE */
#if SPI_PERIPHERAL_MODE
        if (SPI_PERIPHERAL_XFER_MODE == SPI_RECEIVE_ONLY ||
            SPI_PERIPHERAL_XFER_MODE == SPI_TRANSMIT_AND_RECEIVE) {
            LOG_INFO(LOG_MOD_SPI, "PERIPHERAL RX\n");
            int count_peripheral = 0;
            for (int i = 0; i < SPI_TRANSFER_LENGTH; i++) {
                if (peripheral_rx_data[i] == controller_tx_data[i]) {
                    count_peripheral++;
                }
            }
            LOG_INFO(LOG_MOD_SPI, "Peripheral Match Count: %d / %d\n", count_peripheral,
                        SPI_TRANSFER_LENGTH);

            if (count_peripheral == SPI_TRANSFER_LENGTH) {
                LOG_INFO(LOG_MOD_SPI, "Expected match count does match\n");
            }
            else {
                LOG_ERROR(LOG_MOD_SPI, "Expected match count does not match\n");
            }
        }
        else {
            LOG_INFO(LOG_MOD_SPI, "[SKIPPED] Peripheral not in RX mode\n");
        }
#endif /* SPI_PERIPHERAL_MODE */
    }
}
#if SPI_PREROLL_TRANSFER
void spi_preroll_test()
{
    controller_init();
    SPI_PROFILE_START(ctrl_start);
    controller_send_preroll_request();
    if (!spi_timeout) {
        LOG_INFO(LOG_MOD_SPI, "Preroll command sent successfully\n");
    } else {
        return;
    }

    /* Wait briefly for slave to process */
    vTaskDelay(200);

    /* Receive preroll images */
    controller_receive_preroll_images();
    SPI_PROFILE_END(ctrl_start, "controller_transfer");
}
#endif /* SPI_PREROLL_TRANSFER */
/**
 * \brief       Main function of the SPI Sample App.
 *
 * \details     This is the main execution function for the SPI sample app.
 *              It typically contains the tx and rx buffer datas, init and transfer calls
 *              for both controller and peripheral.
 *
 * \return      None.
 */
void spi_sample_app_main()
{
#if !SPI_PREROLL_TRANSFER
    spi_driver_test();
#else
    spi_preroll_test();
#endif
    LOG_DEBUG(LOG_MOD_SPI, "SPI Sample App Completed\n");
    vTaskDelete(NULL);
}

/**
 * \brief       Starts the SPI Sample App
 *
 * \details     This function initializes and launches the SPI sample application.
 *              It sets up the required SPI context, configures default parameters,
 *              and starts any background tasks needed for SPI communication.
 *
 * \return      None
 */
void spi_sample_app_start()
{
    xTaskCreateStatic((void*)spi_sample_app_main,       /* Task function */
                        "Spi Sample APP",               /* Task name (for debugging) */
                        DEFAULT_STACK_DEPTH,            /* Stack depth (in words) */
                        NULL,                           /* Task parameter */
                        UC_MANAGER_TASK_PRIORITY,       /* Task priority */
                        spi_sample_app_stack,           /* Stack buffer */
                        &spi_sample_app_taskdef         /* Task control block (TCB) */
                    );
}
