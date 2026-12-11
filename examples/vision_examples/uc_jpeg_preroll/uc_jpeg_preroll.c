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
 * @file uc_jpeg_preroll.c
 *
 */

//****************************** Include files *********************************
#if CONFIG_MODULE_JPEG_ENCODER_ENABLED
#include "service_uc_manager.h"
#include "service_uc_manager_interface.h"
#include "imgproc_wrapper.h"
#include "pinmux.h"
#include "io_expander.h"
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
#include "img_sensor_common.h"
#endif
#include <semphr.h>
#if CONFIG_MODULE_LP_SENSE_ENABLED
#include "programmer_sense.h"
#endif
#include <semphr.h>
#include "projdefs.h"
#include "host_api.h"
#if CONFIG_MODULE_USB_ENABLED
#include "usb_cdc.h"
#include "usb.h"
#endif
#include "cache.h"

#include "fvf_sense.h"
#include "memory_if_sense.h"
#include "sense_data_flow.h"

#if CONFIG_MODULE_PWR_MNG_ENABLED
#include "pwr_mng.h"
#endif

#include "infer.hpp"
#include "pre_process.h"
#include "demosaic.h"
#include "tracker_manager.h"
#include "motion_detector.h"
#include "post_process.h"
#include "dev_common.h"
#if !CONFIG_IIF_SENSING
#include "image_stitching.h"
#endif
#if CONFIG_MODULE_SPI_ENABLED
#include "spi.h"
#endif
//**************************** Macro definitions *******************************

#define ALIGN(wt, x)										( ( (wt + x - 1) / x ) * x )
#define DEFAULT_TASK_PRIORITY								(tskIDLE_PRIORITY + 1)
#define UC_MANAGER_TASK_PRIORITY							(tskIDLE_PRIORITY + 1)
#define DEFAULT_STACK_DEPTH									(8 * configMINIMAL_STACK_SIZE)
#define IMAGE_FRAME_SIZE				                    (CONFIG_APP_IMAGE_FRAME_WIDTH * CONFIG_APP_IMAGE_FRAME_HEIGHT)
#define JPEG_FRAME_SIZE										ALIGN((CONFIG_APP_IMAGE_FRAME_WIDTH * CONFIG_APP_IMAGE_FRAME_HEIGHT / 7), 64)

#if CONFIG_APP_SPI_PREROLL_TRANSFER
#define IMAGE_SIZE_WORDS                           (IMAGE_FRAME_SIZE / 4)
#define JPEG_FRAME_SIZE_WORDS                      (JPEG_FRAME_SIZE / 4)

#define SPI_TRANSFER_TIMEOUT                       (((JPEG_FRAME_SIZE * CONFIG_APP_SPI_FRAME_SIZE * \
                                                    1000) / (CONFIG_APP_SPI_CLOCK_FREQ * 1000)) + 100)
#define SPI_SEM_TIMEOUT                            10000
#define SPI_PERIPHERAL_XFER_MODE                   SPI_TRANSMIT_AND_RECEIVE

#define ALIGN_UP(size, align)       (((size) + ((align) - 1)) & ~((align) - 1))
#define BYTES_TO_WORDS(size)        (((size) + sizeof(uint32_t) - 1) / sizeof(uint32_t))
#define U16_LE(val)                 ((val) & 0xFF), ((val) >> 8)
#define U32_LE(val)                 ((val) & 0xFF), ((val) >> 8), ((val) >> 16), ((val) >> 24)
#define READ_U16_LE(ptr)            ((uint16_t)(ptr)[0] | ((uint16_t)(ptr)[1] << 8))
#define READ_U32_LE(ptr)            ((uint32_t)(ptr)[0] | ((uint32_t)(ptr)[1] << 8) | \
                                    ((uint32_t)(ptr)[2] << 16) | ((uint32_t)(ptr)[3] << 24))

#define FRAME_PAYLOAD_BYTES         JPEG_FRAME_SIZE
#define FRAME_TOTAL_BYTES(payload)  (CONFIG_APP_FRAME_HEADER_BYTES + (payload) + CONFIG_APP_FRAME_FOOTER_BYTES)
#define FRAME_TOTAL_WORDS(payload)  (BYTES_TO_WORDS(FRAME_TOTAL_BYTES(payload)))
#endif /* CONFIG_APP_SPI_PREROLL_TRANSFER */

// UC flow Task Commands
#define UC_JPEG_PREROLL_COMMAND_KILL						0
#define UC_JPEG_PREROLL_COMMAND_CAPTURE						1
#define UC_JPEG_PREROLL_COMMAND_SWITCH_GEAR					2
#define UC_JPEG_PREROLL_COMMAND_SEND_JPEG					3
#define UC_JPEG_PREROLL_COMMAND_RUN							4

/* *************************** Variable Definitions ***************************** */

extern uint8_t tensor_arena[];
static int8_t* rgb = (int8_t*)tensor_arena;																			// Tensor arena memory is shared to store rgb data
static uint8_t *raw_lpsense_frame = (uint8_t *)(LPS_MEM_BASE_ADDRESS + CONFIG_APP_PROGRAMMER_MEMORY_SIZE);						// Raw frame will be stored at the LPS_MEM_BASE_ADDRESS + CONFIG_APP_PROGRAMMER_MEMORY_SIZE
static uint8_t *jpeg_lpsense_frame = (uint8_t *)(LPS_MEM_BASE_ADDRESS + CONFIG_APP_PROGRAMMER_MEMORY_SIZE + IMAGE_FRAME_SIZE); // JPEG frame will be stored at the LPS_MEM_BASE_ADDRESS + CONFIG_APP_PROGRAMMER_MEMORY_SIZE + IMAGE_FRAME_SIZE
static int usecase_id = 10;

#if CONFIG_APP_SPI_PREROLL_TRANSFER
static uint32_t image_tx_buffer[JPEG_FRAME_SIZE] SRAM_DATA_ATTRIBUTE;

/* Static tx buffer (aligned for header + image + footer) */
static uint8_t tx_buffer[FRAME_TOTAL_BYTES(FRAME_PAYLOAD_BYTES)] SRAM_DATA_ATTRIBUTE;
#endif

static io_exp_configs pi4ioe5v6416_exp_config = {0};

static StackType_t  xStackFE[DEFAULT_STACK_DEPTH];
static StaticTask_t xTaskBufferFE;
static TaskHandle_t fe_handle;
static QueueHandle_t fe_message_queue = NULL;

extern nms_params_t* g_nms_params;
extern short g_enable_module;
extern short g_active_trackers;
extern st_tracker g_trackers_array[MAX_TRACKERS];

int bayer_patern_type;
int8_t* g_infer_output;
st_tens_params* g_tens_params;
input_matrix_t g_input_matrix;
matrix_t g_output_matrix;

// adaptive threshold parameters
int conf_thresh_size = 1;                           					// number of conf thresholds
int CONF_BOX_AREA[10] = { 0, 700, 900 };                				// detections bounding box area
float conf_thresh[10] = { (float)0.45, (float)0.35, (float)0.45 };		// thresholds that match each box area
int motion_detection_enable;											// Default configuration: activated
int frame_id;
int num_of_detections;

static TickType_t inf_time, pp_time;

static SemaphoreHandle_t g_irq_mutex;
static StaticSemaphore_t g_irq_mutex_buf;

static SemaphoreHandle_t g_lpsense_irq_mutex;
static StaticSemaphore_t g_lpsense_irq_mutex_buf;

#if !CONFIG_APP_SPI_PREROLL_TRANSFER
static SemaphoreHandle_t g_cdc_1_irq_mutex;
static StaticSemaphore_t g_cdc_1_irq_mutex_buf;
#endif

static uint32_t g_cb_handler_lps_status = 0;	// lp sense status
static uint32_t g_cb_handler_dma_status = 0; //  dma status
static uint32_t g_cb_handler_fvf_status1 = 0; //  fvf status

static int config_done = 0;
#if CONFIG_APP_UC_PROFILING_INFO
static TickType_t capture_time;
#endif

#if CONFIG_APP_SPI_PREROLL_TRANSFER
static SemaphoreHandle_t spi_p_semaphore;
static StaticSemaphore_t spi_p_semaphore_buf;

typedef struct __attribute__((packed, aligned(4))) {
    uint16_t cmd_start;     /* 0x3C3C */
    uint16_t cmd_id;        /* 0x0001 */
    uint16_t cmd_len;       /* 0x0000 */
    uint16_t cmd_crc;       /* 0x0000 */
    uint16_t cmd_end;       /* 0xC3C3 */
} preroll_command_t;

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

/* **************************** Function definitions **************************** */

static uint16_t calculate_crc16(const uint8_t *data, size_t length)
{
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < length; ++i) {
        uint8_t index = (uint8_t)(crc ^ data[i]);
        crc = (crc >> 8) ^ crc16_table[index];
    }
    return crc;
}

static void prepare_image_data(uint8_t* jpeg_frame, uint32_t actual_frame_size)
{
    /* Copy JPEG frame data to image_tx_buffer with proper word alignment */
    const uint8_t *src = jpeg_frame;
    uint32_t frame_size_words  = BYTES_TO_WORDS(actual_frame_size);

    /* Clear the buffer */
    memset(image_tx_buffer, 0, sizeof(image_tx_buffer));

    for (uint32_t i = 0; i < frame_size_words; i++) {
        uint32_t word = 0;
        for (int j = 0; j < 4 && (i * 4 + j) < actual_frame_size; j++) {
            word |= ((uint32_t)src[i * 4 + j]) << (j * 8);
        }
        image_tx_buffer[i] = word;
    }

    LOG_DEBUG(LOG_MOD_SPI, "Prepared image data: %u bytes -> %u words\n",
              actual_frame_size, frame_size_words);
}

void spi_periph_xfer_complete_cb(spi_transfer_status_en status, void* user_data)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    LOG_INFO(LOG_MOD_SPI, "Peripheral Transfer Status = %d\n", status);

    if (status == SPI_TRANSFER_DONE) {
        if(xPortIsInsideInterrupt()) {
            xSemaphoreGiveFromISR(spi_p_semaphore, &xHigherPriorityTaskWoken);
        }
        else {
            xSemaphoreGive(spi_p_semaphore);
        }
    }
}

void peripheral_init()
{
    LOG_INFO(LOG_MOD_SPI,"PERIPHERAL INIT\n");

    /* Initialize the Peripheral */
    spi_init(SPI_P);

    spi_disable(SPI_P);

    /* Set Pinmux Functions */
    pinmux_set_pin_function(GPIO6, GPIO6__SPI_SLV_CLK);
    pinmux_set_pin_function(GPIO7, GPIO7__SPI_SLV_MOSI);
    pinmux_set_pin_function(GPIO8, GPIO8__SPI_SLV_CS);
    pinmux_set_pin_function(GPIO9, GPIO9__SPI_SLV_MISO);

    /* Chosen port B*/
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_SPI_PORT_CTRL_OFFSET, 0x07);

    spi_config_t spi_cfg_peripheral = {
        .spi_controller = false,
        .clock_mode = SPI_CPHA0_CPOL0,
        .xfer_mode = SPI_PERIPHERAL_XFER_MODE,
        .frame_size = CONFIG_APP_SPI_FRAME_SIZE,
        .toggle_peripheral_select = false,
        .disable_peripheral_out = true,
        .spi_clk_freq_khz = CONFIG_APP_SPI_CLOCK_FREQ,
        .rx_sample_delay = 0,
    };

    uint32_t actual_clk = 0;

    if (spi_set_configuration(SPI_P, &spi_cfg_peripheral, &actual_clk) != 0) {
        LOG_ERROR(LOG_MOD_SPI, "SPI set cfg failed\n");
    }

    spi_enable(SPI_P);

    spi_p_semaphore = xSemaphoreCreateBinaryStatic(&spi_p_semaphore_buf);
}

void peripheral_deinit()
{
    LOG_INFO(LOG_MOD_SPI,"PERIPHERAL DE-INIT\n");
    spi_disable(SPI_P);
    spi_deinit(SPI_P);
}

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

    /* Wait for transfer completion */
    if (xSemaphoreTake(spi_p_semaphore, pdMS_TO_TICKS(SPI_SEM_TIMEOUT)) != pdTRUE) {
        LOG_ERROR(LOG_MOD_SPI, "Peripheral transfer timed out!\n");
    }
}

void peripheral_receive(uint32_t *tx_buf, uint32_t *rx_buf, int  len)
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

    /* Wait for transfer completion */
    if (xSemaphoreTake(spi_p_semaphore, pdMS_TO_TICKS(SPI_SEM_TIMEOUT)) != pdTRUE) {
        LOG_ERROR(LOG_MOD_SPI, "Peripheral receive timed out!\n");
    }
}

bool check_start_cmd(void)
{
    LOG_DEBUG(LOG_MOD_SPI, "Waiting for preroll command from master...\n");

    uint32_t cmd_aligned[3] = {0};
    peripheral_receive(NULL, cmd_aligned, sizeof(cmd_aligned) / sizeof(uint32_t));

    uint8_t *buf = (uint8_t *)cmd_aligned;

    preroll_command_t cmd;
    cmd.cmd_start = READ_U16_LE(&buf[0]);
    cmd.cmd_id    = READ_U16_LE(&buf[2]);
    cmd.cmd_len   = READ_U16_LE(&buf[4]);
    cmd.cmd_crc   = READ_U16_LE(&buf[6]);
    cmd.cmd_end   = READ_U16_LE(&buf[8]);

    LOG_INFO(LOG_MOD_SPI, "Received preroll command: start=0x%04X, id=0x%04X, end=0x%04X\n",
             cmd.cmd_start, cmd.cmd_id, cmd.cmd_end);

    /* Validate the command structure */
    if (cmd.cmd_start != CONFIG_APP_CMD_START_TAG) {
        LOG_ERROR(LOG_MOD_SPI, "Invalid command start tag: 0x%04X, expected 0x%04X\n",
                  cmd.cmd_start, CONFIG_APP_CMD_START_TAG);
        return false;
    }

    if (cmd.cmd_id != CONFIG_APP_CMD_PRE_ROLL) {
        LOG_ERROR(LOG_MOD_SPI, "Unexpected command ID: 0x%04X, expected 0x%04X\n",
                  cmd.cmd_id, CONFIG_APP_CMD_PRE_ROLL);
        return false;
    }

    if (cmd.cmd_end != CONFIG_APP_CMD_END_TAG) {
        LOG_ERROR(LOG_MOD_SPI, "Invalid command end tag: 0x%04X, expected 0x%04X\n",
                  cmd.cmd_end, CONFIG_APP_CMD_END_TAG);
        return false;
    }

    return true;
}

void send_stream_header(uint8_t frame_count)
{
    uint8_t stream_header_bytes[6] = {
        U16_LE(CONFIG_APP_STREAM_START_TAG),   /* 0xAA55 */
        U16_LE(frame_count),        /* 19 */
        CONFIG_APP_PROTOCOL_VERSION,           /* 0x01 */
        CONFIG_APP_FRAME_TYPE                  /* 0x01 */
    };

    LOG_INFO(LOG_MOD_SPI, "Sending stream header: start=0x%04X, frames=%d, version=%d, reserved=%d\n",
             CONFIG_APP_STREAM_START_TAG, frame_count, CONFIG_APP_PROTOCOL_VERSION, CONFIG_APP_FRAME_TYPE);

    uint32_t stream_header_aligned[ALIGN_UP(sizeof(stream_header_bytes), sizeof(uint32_t)) / sizeof(uint32_t)] = {0};
    memcpy(stream_header_aligned, stream_header_bytes, sizeof(stream_header_bytes));

    peripheral_transfer(stream_header_aligned, NULL, sizeof(stream_header_aligned)/sizeof(uint32_t));

    LOG_DEBUG(LOG_MOD_SPI, "Stream header sent successfully: %d frames\n", frame_count);
}

void send_preroll_images(uint8_t *jpeg_frame, uint16_t frame_index)
{
    const uint32_t frame_len = FRAME_PAYLOAD_BYTES;

    /* Calculate CRC over actual frame data */
    uint16_t frame_crc = calculate_crc16(jpeg_frame, frame_len);

    /* Prepare header */
    uint8_t frame_header_bytes[CONFIG_APP_FRAME_HEADER_BYTES] = {
        U16_LE(CONFIG_APP_FRAME_START_TAG),
        U16_LE(frame_index),
        U32_LE(frame_len),
        U16_LE(frame_crc)
    };

    /* Prepare footer */
    uint8_t frame_footer_bytes[CONFIG_APP_FRAME_FOOTER_BYTES] = {
        U16_LE(CONFIG_APP_FRAME_END_TAG)
    };

    /* Calculate total words */
    uint32_t total_words = FRAME_TOTAL_WORDS(frame_len);

    /* Copy header, image, footer */
    memset(tx_buffer, 0, total_words * sizeof(uint32_t));
    memcpy(tx_buffer, frame_header_bytes, CONFIG_APP_FRAME_HEADER_BYTES);
    memcpy(&tx_buffer[CONFIG_APP_FRAME_HEADER_BYTES], jpeg_frame, frame_len);
    memcpy(&tx_buffer[CONFIG_APP_FRAME_HEADER_BYTES + frame_len], frame_footer_bytes, CONFIG_APP_FRAME_FOOTER_BYTES);

    LOG_INFO(LOG_MOD_SPI, "Sending frame %u: total=%u bytes (%u words), image=%u, CRC=0x%04X\n",
                frame_index, FRAME_TOTAL_BYTES(frame_len), total_words, frame_len, frame_crc);

    /* Single transfer for header + image + footer */
    peripheral_transfer(tx_buffer, NULL, total_words);

    LOG_DEBUG(LOG_MOD_SPI, "Successfully sent frame %u: len=%u, CRC=0x%04X\n", frame_index,
                frame_len, frame_crc);
}

void send_stream_end(void)
{
    uint8_t stream_footer_bytes[2] = { U16_LE(CONFIG_APP_STREAM_END_TAG) };
    uint32_t stream_footer_aligned[1] = {0};
    memcpy(stream_footer_aligned, stream_footer_bytes, sizeof(stream_footer_bytes));

    LOG_INFO(LOG_MOD_SPI, "Sending stream end marker\n");
    peripheral_transfer(stream_footer_aligned, NULL, 1);
    LOG_DEBUG(LOG_MOD_SPI, "Stream end marker sent successfully\n");
}
#endif /* CONFIG_APP_SPI_PREROLL_TRANSFER */

static void eof_lpsense_cb(uint32_t status)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (status & CONFIG_APP_FRAME_PROCESSING_DONE_MASK) {
        if(xPortIsInsideInterrupt())
            xSemaphoreGiveFromISR(g_lpsense_irq_mutex, &xHigherPriorityTaskWoken);
        else
            xSemaphoreGive(g_lpsense_irq_mutex);
    }
}

static void lp_sense_df_cb_handler(uint32_t status, uint32_t lps_dma_status, uint32_t dma_status, uint32_t fvf_status1)
{
    g_cb_handler_lps_status |= status;
    g_cb_handler_dma_status |= dma_status;
    g_cb_handler_fvf_status1 |= fvf_status1;
    eof_lpsense_cb(status);
}

#if !CONFIG_APP_SPI_PREROLL_TRANSFER
static void usb_cdc_1_event_callback(void* arg, sys_event_base_t event_base, int32_t event_id,
                                     void* event_data)
{
    if(event_base == USB_CDC_1_EVENTS) {
        usb_cdc_event_data_t * data = (usb_cdc_event_data_t*)event_data;

        switch (event_id) {
            case USB_CDC_CONNECTED_EVENT:
                LOG_INFO(LOG_MOD_USB, "UC DOORBELL: CDC CONNECTED\n");
                xSemaphoreGive(g_cdc_1_irq_mutex);
                break;
            case USB_CDC_DISCONNECTED_EVENT:
                LOG_INFO(LOG_MOD_USB, "UC DOORBELL:CDC DISCONNECTED\n");
                break;
            case USB_CDC_LINE_STATE_EVENT:
                LOG_INFO(LOG_MOD_USB, "UC DOORBELL: CDC LINE STATE: dtr: %u, rts: %u\n", \
                        data->line_state.dtr, data->line_state.rts);
                break;
            case USB_CDC_LINE_CODING_EVENT:
                LOG_INFO(LOG_MOD_USB, "UC DOORBELL: CDC LINE CODING: bit_rate: %u,               \
                        data_bits: %u, stop_bits: %u, parity: %u\n", data->line_coding.bit_rate, \
                        data->line_coding.data_bits, data->line_coding.stop_bits,
                        data->line_coding.parity);
                break;
            default:
                break;
        }
    }
}
#endif

void get_model_output_params()
{
    g_input_matrix.p_array = g_infer_output;
    g_input_matrix.rows = g_tens_params->dim[1];
    g_input_matrix.cols = g_tens_params->dim[2];
    g_nms_params->scale = g_tens_params->scale;
    g_nms_params->shift = g_tens_params->offset;
}

#if CONFIG_IIF_SENSING
static void lp_sense_set_iif_params(st_lp_sense_df_iif_jpeg_mem *p_df_iif_jpeg)
{
    memset((void*)p_df_iif_jpeg, 0, sizeof(st_lp_sense_df_iif_jpeg_mem));

#if CONFIG_SENSOR_K351_SERIAL
    //Frame size
    p_df_iif_jpeg->frame_width = CONFIG_APP_IMAGE_FRAME_WIDTH;
    p_df_iif_jpeg->frame_height = CONFIG_APP_IMAGE_FRAME_HEIGHT;

    //Raw buffer location
    p_df_iif_jpeg->frame_raw_offset_in_bytes = 0 + CONFIG_APP_PROGRAMMER_MEMORY_SIZE;;

    p_df_iif_jpeg->demosaic_mode = LP_SENSE_DEMOSAIC_MODE_BGbGrR;        // BGGR

    p_df_iif_jpeg->rgb2yuv_avg_on = 0;
    p_df_iif_jpeg->rgb2yuv_out0_mode = LP_SENSE_RGB2YUV_OUT0_YUV444;     // RGB2YUV mode for memory MUX (output 0)
    p_df_iif_jpeg->rgb2yuv_out1_mode = LP_SENSE_RGB2YUV_OUT1_YUV422;     // RGB2YUV mode for JPEG encoder (output 1)

    p_df_iif_jpeg->input_type = LP_SENSE_JPEG_INPUT_YUV422;
    p_df_iif_jpeg->image_size = LP_SENSE_IMAGE_SIZE_500_500;

    p_df_iif_jpeg->is_single_shot = 0;

    p_df_iif_jpeg->sense_callback = lp_sense_df_cb_handler;

    p_df_iif_jpeg->use_dma  = false;
    p_df_iif_jpeg->use_programmer = false;

    p_df_iif_jpeg->fmin0_sub_buff_count = CONFIG_APP_FMIN0_SUB_BUFF_COUNT;
    p_df_iif_jpeg->fmin0_sub_buff_size = ALIGN((CONFIG_APP_IMAGE_FRAME_WIDTH * CONFIG_APP_IMAGE_FRAME_HEIGHT / 7), 64);

    p_df_iif_jpeg->iif_type = LP_SENSE_IIF_SERIAL; // serial
    p_df_iif_jpeg->iif_bit_depth  = LP_SENSE_IIF_ONE_BIT; // 1 bit
    p_df_iif_jpeg->pack_mode = 1; // endian swap
    p_df_iif_jpeg->start_of_frame_header_exist = 1;
    p_df_iif_jpeg->end_of_frame_header_exist = 1;
    p_df_iif_jpeg->data_header_exist = 1;
    p_df_iif_jpeg->data_header_last_index = 3;
    p_df_iif_jpeg->error_check_enable = 0x1f;

    p_df_iif_jpeg->start_of_frame_header_last_index = 3;
    p_df_iif_jpeg->end_of_frame_header_last_index = 3;

    p_df_iif_jpeg->start_of_frame_header_value_096_127_cfg = 0xffffff01;
    p_df_iif_jpeg->start_of_frame_header_mask_096_127_cfg = 0xffffffff;

    p_df_iif_jpeg->end_of_frame_header_value_096_127_cfg = 0xffffff00;
    p_df_iif_jpeg->end_of_frame_header_mask_096_127_cfg = 0xffffffff;

    p_df_iif_jpeg->data_header_value_096_127_cfg = 0xffffff02;
    p_df_iif_jpeg->data_header_mask_096_127_cfg = 0xffffffff;
#elif CONFIG_SENSOR_PS5416_PARALLEL
    p_df_iif_jpeg->frame_width = CONFIG_APP_IMAGE_FRAME_WIDTH;
    p_df_iif_jpeg->frame_height = CONFIG_APP_IMAGE_FRAME_HEIGHT;

    p_df_iif_jpeg->fc_block_width = CONFIG_APP_IMAGE_FRAME_WIDTH;
    p_df_iif_jpeg->fc_block_height = CONFIG_APP_IMAGE_FRAME_HEIGHT;

    // Raw buffer location
    p_df_iif_jpeg->frame_raw_offset_in_bytes = 0 + CONFIG_APP_PROGRAMMER_MEMORY_SIZE;

    p_df_iif_jpeg->demosaic_mode = LP_SENSE_DEMOSAIC_MODE_BGbGrR;        // BGGR

    p_df_iif_jpeg->rgb2yuv_avg_on = 0;
    p_df_iif_jpeg->rgb2yuv_out0_mode = LP_SENSE_RGB2YUV_OUT0_YUV444;     // RGB2YUV mode for memory MUX (output 0)
    p_df_iif_jpeg->rgb2yuv_out1_mode = LP_SENSE_RGB2YUV_OUT1_YUV422;     // RGB2YUV mode for JPEG encoder (output 1)

    p_df_iif_jpeg->input_type = LP_SENSE_JPEG_INPUT_YUV422;
    p_df_iif_jpeg->image_size = LP_SENSE_IMAGE_SIZE_648_368;

    p_df_iif_jpeg->is_single_shot = 0;
    p_df_iif_jpeg->is_window_enable = 0;

    p_df_iif_jpeg->sense_callback = lp_sense_df_cb_handler;

    p_df_iif_jpeg->use_dma  = false;
    p_df_iif_jpeg->use_programmer = false;

    p_df_iif_jpeg->fmin0_sub_buff_count = CONFIG_APP_FMIN0_SUB_BUFF_COUNT;
    p_df_iif_jpeg->fmin0_sub_buff_size = ALIGN((CONFIG_APP_IMAGE_FRAME_WIDTH * CONFIG_APP_IMAGE_FRAME_HEIGHT / 7), 64);

    p_df_iif_jpeg->iif_type = LP_SENSE_IIF_PARALLEL; // parallel
    p_df_iif_jpeg->iif_bit_depth  = LP_SENSE_IIF_EIGHT_BIT; // 8 bit

    p_df_iif_jpeg->wb_mode = LP_SENSE_WHITE_BL_MODE_CONDUCT;
    p_df_iif_jpeg->wb_p00_exponent = 0;
    p_df_iif_jpeg->wb_p00_mantissa = 53;
    p_df_iif_jpeg->wb_p01_exponent = 0;
    p_df_iif_jpeg->wb_p01_mantissa = 32;
    p_df_iif_jpeg->wb_p10_exponent = 0;
    p_df_iif_jpeg->wb_p10_mantissa = 32;
    p_df_iif_jpeg->wb_p11_exponent = 0;
    p_df_iif_jpeg->wb_p11_mantissa = 51;
#else
    //Frame size
    p_df_iif_jpeg->frame_width = CONFIG_APP_IMAGE_FRAME_WIDTH;
    p_df_iif_jpeg->frame_height = CONFIG_APP_IMAGE_FRAME_HEIGHT;

    //Raw buffer location
    p_df_iif_jpeg->frame_raw_offset_in_bytes = 0 + CONFIG_APP_PROGRAMMER_MEMORY_SIZE;;

    p_df_iif_jpeg->demosaic_mode = LP_SENSE_DEMOSAIC_MODE_BGbGrR;        // BGGR

    p_df_iif_jpeg->rgb2yuv_avg_on = 0;
    p_df_iif_jpeg->rgb2yuv_out0_mode = LP_SENSE_RGB2YUV_OUT0_YUV444;     // RGB2YUV mode for memory MUX (output 0)
    p_df_iif_jpeg->rgb2yuv_out1_mode = LP_SENSE_RGB2YUV_OUT1_YUV422;     // RGB2YUV mode for JPEG encoder (output 1)

    p_df_iif_jpeg->input_type = LP_SENSE_JPEG_INPUT_YUV422;
    p_df_iif_jpeg->image_size = LP_SENSE_IMAGE_SIZE_240_136;

    p_df_iif_jpeg->is_single_shot = 0;

    p_df_iif_jpeg->sense_callback = lp_sense_df_cb_handler;

    p_df_iif_jpeg->use_dma  = false;
    p_df_iif_jpeg->use_programmer = false;

    p_df_iif_jpeg->fmin0_sub_buff_count = CONFIG_APP_FMIN0_SUB_BUFF_COUNT;
    p_df_iif_jpeg->fmin0_sub_buff_size = JPEG_FRAME_SIZE;

    p_df_iif_jpeg->iif_type = LP_SENSE_IIF_SERIAL; // serial
    p_df_iif_jpeg->iif_bit_depth  = LP_SENSE_IIF_ONE_BIT; // 1 bit
    p_df_iif_jpeg->start_of_frame_header_exist = 1;
    p_df_iif_jpeg->end_of_frame_header_exist = 1;
    p_df_iif_jpeg->data_header_exist = 1;
    p_df_iif_jpeg->data_header_last_index = 5;
    p_df_iif_jpeg->error_check_enable = 0x1f;

    p_df_iif_jpeg->start_of_frame_header_last_index = 8;
    p_df_iif_jpeg->end_of_frame_header_last_index = 3;

    p_df_iif_jpeg->start_of_frame_header_value_096_127_cfg = 0xffffff01;
    p_df_iif_jpeg->start_of_frame_header_value_064_095_cfg = 0x02F00088;
    p_df_iif_jpeg->start_of_frame_header_value_032_063_cfg = 0x00000000;
    p_df_iif_jpeg->start_of_frame_header_mask_096_127_cfg = 0xffffffff;
    p_df_iif_jpeg->start_of_frame_header_mask_064_095_cfg = 0xffffffff;
    p_df_iif_jpeg->start_of_frame_header_mask_032_063_cfg = 0xff000000;

    p_df_iif_jpeg->end_of_frame_header_value_096_127_cfg = 0xffffff00;
    p_df_iif_jpeg->end_of_frame_header_mask_096_127_cfg = 0xffffffff;

    p_df_iif_jpeg->data_header_value_096_127_cfg = 0xffffff40;
    p_df_iif_jpeg->data_header_value_064_095_cfg = 0xf0000000;
    p_df_iif_jpeg->data_header_mask_096_127_cfg = 0xffffffff;
    p_df_iif_jpeg->data_header_mask_064_095_cfg =  0xffff0000;
#endif	// CONFIG_SENSOR_K351_SERIAL
}

/**
 * @brief	Start LP Sense data flow - image sensor to LP Sense memory
 *
 * @details	Configure and start LP Sense data flow - image sensor (IIF) to LP Sense memory
 *
 * 			Data flow components:
 * 									(BGGR)			(4:2:2)			   (1:15)
 * 			----------------     ------------     -----------     ----------------     -------------------
 * 			| Image sensor | --> | Demosaic | --> | RGB2YUV | --> | JPEG Encoder | --> | LP Sense Memory |
 *          ----------------     ------------     -----------     ----------------     -------------------
 *
 * @return	LP_SENSE_RC_OK/FAIL
 */
static uint32_t start_lp_sense_df_iif_to_jpeg(uint32_t* jpeg_buffer_address, bool is_pgm)
{
    LOG_DEBUG(LOG_MOD_LP_SENSE, "start_lp_sense_df_iif_to_jpeg >>> \n");

    st_lp_sense_df_iif_jpeg_mem iif_jpeg_cfg = {0};

    //Keep IIF module in reset state
    hal_sense_iif_reset(true);

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if (hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_RC_FAIL;

    lp_sense_set_iif_params(&iif_jpeg_cfg);
    iif_jpeg_cfg.use_programmer = is_pgm;

    // Set JPEG buffer location in LP Sense memory
    *jpeg_buffer_address = (LPS_MEM_BASE_ADDRESS + CONFIG_APP_PROGRAMMER_MEMORY_SIZE + IMAGE_FRAME_SIZE);

    //Clear Full LpSense Memory
    uint8_t *lp_sense_memory = (uint8_t *) (LPS_MEM_BASE_ADDRESS);
    memset((void*)lp_sense_memory, 0x0, 645120);
    __ISB();
    __DSB();

    //Configure IIF->JPEG path
    if (hal_sense_iif_sense_jpeg_dfconfig(&iif_jpeg_cfg) != HAL_STATUS_OK) {
        LOG_ERROR(LOG_MOD_GENERIC,"hal_sense_iif_sense_jpeg_dfconfig failed \n");
        return LP_SENSE_RC_FAIL;
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "hal_sense_iif_sense_jpeg_dfconfig success \n");
    }

    // Start Data flow
    if (hal_sense_df_start() != HAL_STATUS_OK)
        return LP_SENSE_RC_FAIL;

    if (is_pgm == false) {
        hal_sense_iif_reset(false);
    }

    LOG_DEBUG(LOG_MOD_LP_SENSE, "start_lp_sense_df_iif_to_jpeg <<< \n");

    return LP_SENSE_RC_OK;
}
#endif


static void lp_sense_set_params(st_lp_sense_df_jpeg* p_df_cfg)
{
    memset((void*)p_df_cfg, 0, sizeof(st_lp_sense_df_jpeg));

    // Frame size
    p_df_cfg->frame_width  = CONFIG_APP_IMAGE_FRAME_WIDTH;
    p_df_cfg->frame_height = CONFIG_APP_IMAGE_FRAME_HEIGHT;

    // Buffer location
    p_df_cfg->frame_raw_offset_in_bytes = 0 + CONFIG_APP_PROGRAMMER_MEMORY_SIZE;

    // Demosaic
    p_df_cfg->demosaic_mode = LP_SENSE_DEMOSAIC_MODE_BGbGrR;		// BGGR

    // RGB2YUV
    p_df_cfg->rgb2yuv_avg_on = 0;									// Enable averaging, only for YUV422 / YUV420
    p_df_cfg->rgb2yuv_out0_mode = LP_SENSE_RGB2YUV_OUT0_YUV444;		// RGB2YUV mode for memory MUX (output 0)
    p_df_cfg->rgb2yuv_out1_mode = LP_SENSE_RGB2YUV_OUT1_YUV422;		// RGB2YUV mode for JPEG encoder (output 1)

    // JPEG encoder
    p_df_cfg->input_type = LP_SENSE_JPEG_INPUT_YUV422;				// JPEG encoder input type 	(Disabled / YUV444 / YUV422 / MONO)
    p_df_cfg->image_size = LP_SENSE_IMAGE_SIZE_480_270;				// Valid image size 		(480x270 / 640x480 / 500x500)

    p_df_cfg->is_single_shot = LP_SENSE_ENABLE;						// LP_SENSE_ENABLE for single shot

    p_df_cfg->sense_callback = lp_sense_df_cb_handler;				// Callback for status result of SENSE and DMA

    p_df_cfg->use_dma  = false;
    p_df_cfg->use_programmer = false;

    p_df_cfg->fmin0_sub_buff_count = CONFIG_APP_FMIN0_SUB_BUFF_COUNT;
    p_df_cfg->fmin0_sub_buff_size = JPEG_FRAME_SIZE;


    // MIPI CSI - sesnor ov02c10
    p_df_cfg->csi_host_config.csi_id = LP_SENSE_CSI_RX1 ;
    p_df_cfg->csi_host_config.code = 0;								// 0: COLOR_FMT_BAYER8, 1: COLOR_FMT_BAYER10
    p_df_cfg->csi_host_config.lanes = 1;
    p_df_cfg->csi_host_config.dphy_freq = 160000;
    p_df_cfg->csi_host_config.timing = 0;        					// 0: CAMERA_TIMING,	1: CONTROLLER_TIMING
    p_df_cfg->csi_host_config.interface = 1;     					// 0: 48-bit interface, 1: 16-bit interface
    p_df_cfg->csi_host_config.virt_ch = 0;       					// virtual channel - 3
    p_df_cfg->csi_host_config.auto_flush = 1;    					// auto flush
}

/**
 * @brief	Start LP Sense data flow - image sensor to LP Sense memory
 *
 * @details	Configure and start LP Sense data flow - image sensor (MIPI CSI RX) to LP Sense memory
 *
 * 			Data flow components:
 * 									(BGGR)			(4:2:2)			   (1:15)
 * 			----------------     ------------     -----------     ----------------     -------------------
 * 			| Image sensor | --> | Demosaic | --> | RGB2YUV | --> | JPEG Encoder | --> | LP Sense Memory |
 *          ----------------     ------------     -----------     ----------------     -------------------
 *
 * @return	LP_SENSE_RC_OK/FAIL
 */
static uint32_t start_lp_sense_df_sensor_to_memory_G3(uint32_t* jpeg_buffer_address, bool is_pgm)
{
    LOG_DEBUG(LOG_MOD_LP_SENSE, "Start LP Sense data flow - image sensor to memory\n");

    st_lp_sense_df_jpeg df_cfg = {0};

    // Initialize Data flow
    en_lp_sense_df_clock_mode mode = LP_SENSE_CLOCK_MD_G2_3_MODE2;
    if (hal_sense_df_init(mode) != HAL_STATUS_OK)
        return LP_SENSE_RC_FAIL;

    lp_sense_set_params(&df_cfg);
    df_cfg.use_programmer = is_pgm;

    // Set JPEG buffer location in LP Sense memory
    uint32_t* jpeg_buffer;
    *jpeg_buffer_address = (LPS_MEM_BASE_ADDRESS + CONFIG_APP_PROGRAMMER_MEMORY_SIZE + IMAGE_FRAME_SIZE);
    jpeg_buffer = (uint32_t*)*jpeg_buffer_address;

    // Initialize FMIN0 buffer
    memset((uint32_t*)jpeg_buffer, 0x0, JPEG_FRAME_SIZE);

    //Clear Full LpSense Memory
    uint8_t *lp_sense_memory = (uint8_t *) (LPS_MEM_BASE_ADDRESS);
    memset((void*)lp_sense_memory, 0x0, 645120);

    // Configure LP Sense Data flow
    if (hal_sense_config_df_sensor_to_memory(&df_cfg) != HAL_STATUS_OK)
        return LP_SENSE_RC_FAIL;

    // Start Data flow
    if (hal_sense_df_start() != HAL_STATUS_OK)
        return LP_SENSE_RC_FAIL;

    return LP_SENSE_RC_OK;
}

#if !CONFIG_APP_SPI_PREROLL_TRANSFER
static void usb_send_image(usb_cdc * p_cdc_dev, uint8_t* image)
{
    uint32_t sizes;
    size_t sent;

    usb_cdc_write_string(p_cdc_dev, "[$MAGIC~IMAGE~INT8!$]");
    sizes = (uint32_t)CONFIG_APP_IMAGE_FRAME_WIDTH | ((uint32_t)CONFIG_APP_IMAGE_FRAME_HEIGHT) << 16;
    sent = usb_cdc_write_uint32_be(p_cdc_dev, sizes);
    uint8_t sense_temp[8]; //64 bit for a line
    sent = 0;
    for(int inx = 0; inx < (CONFIG_APP_IMAGE_FRAME_WIDTH * CONFIG_APP_IMAGE_FRAME_HEIGHT); inx += 8)
    {
        memcpy((void *)sense_temp, (void *)&image[inx], 8);
        sent += usb_cdc_write_bytes(p_cdc_dev, sense_temp, 8);
    }
}

static void usb_send_jpeg(usb_cdc* p_cdc_dev, uint8_t* image)
{
    size_t sent = 0;
    uint16_t a_size;
    uint16_t b_size;
#if CONFIG_IIF_SENSING
#if CONFIG_SENSOR_PS5416_PARALLEL
    a_size = 416;
    b_size = 82;
#else
    a_size = 688;
    b_size = 52;
#endif
#else
    a_size = 290;
    b_size =  64;
#endif
    sent = usb_cdc_write_string(p_cdc_dev, "JPEG");
    uint8_t bytes[4] = { (uint8_t)(a_size >> 8), (uint8_t)(a_size & 0xFF), (uint8_t)(b_size >> 8), (uint8_t)(b_size & 0xFF) };
    sent = usb_cdc_write_bytes(p_cdc_dev, bytes, 4);
    uint8_t sense_temp[8]; //64 bit for a line
    for(int inx = 0; inx < JPEG_FRAME_SIZE; inx += 8)
    {
        memcpy((void *)sense_temp, (void *)&image[inx], 8);
        sent += usb_cdc_write_bytes(p_cdc_dev, sense_temp, 8);
    }
}

static void application_post_process(int num_of_detections)
{
    short active_trackers, disable, i;
    char void_metadata[] = "BoundingBox 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0 END";
    char metadata[70] = {0};
    usb_cdc *p_cdc_dev = usb_cdc_get_device(CONFIG_APP_USB_CDC_PORT);
#if CONFIG_IIF_SENSING
#if CONFIG_SENSOR_PS5416_PARALLEL
    int padding_shift_y = (CONFIG_APP_MODEL_INPUT_HEIGHT - CONFIG_APP_IMAGE_FRAME_HEIGHT) / 2;
    int padding_shift_x = 0;
#else
    float padding_shift_y = 0;
    int padding_shift_x = (CONFIG_APP_MODEL_INPUT_WIDTH - CONFIG_APP_IMAGE_FRAME_WIDTH) / 2;
#endif
#else
    int padding_shift_y = (CONFIG_APP_MODEL_INPUT_HEIGHT - CONFIG_APP_IMAGE_FRAME_HEIGHT) / 2;
    int padding_shift_x = (CONFIG_APP_MODEL_INPUT_WIDTH - CONFIG_APP_IMAGE_FRAME_WIDTH) / 2;
#endif
    int inference_fps = 1000/inf_time;
    int j;

    active_trackers = g_active_trackers;
    if (num_of_detections == 0)
    {
        usb_cdc_write_string(p_cdc_dev, (const char*)void_metadata);
        return;
    }

    usb_cdc_write_string(p_cdc_dev, "BoundingBox ");

    for(j = 1; j <= num_of_detections; j++)
    {
        i = trackers_get_active_tracker(active_trackers);
        LOG_INFO(LOG_MOD_GENERIC, "UC JPEG Preroll - [Frame %d] Detection number %d: Class [%d], Box [%3.3f, %3.3f, %3.3f, %3.3f], Score [%3.3f] \n",
                frame_id, j,  g_trackers_array[i].cls_idx, (g_trackers_array[i].box[X1_POS] - padding_shift_x), (g_trackers_array[i].box[Y1_POS] - padding_shift_y),
                (g_trackers_array[i].box[X2_POS] - padding_shift_x), (g_trackers_array[i].box[Y2_POS] - padding_shift_y), g_trackers_array[i].score);

		sprintf(metadata, "[%d, %3.3f, %3.3f, %3.3f, %3.3f, %3.3f, %d, %d] ",
				frame_id, (g_trackers_array[i].box[X1_POS] - padding_shift_x), (g_trackers_array[i].box[Y1_POS] - padding_shift_y), (g_trackers_array[i].box[X2_POS] - padding_shift_x),
				(g_trackers_array[i].box[Y2_POS] - padding_shift_y), g_trackers_array[i].score, g_trackers_array[i].cls_idx, usecase_id);

        usb_cdc_write_string(p_cdc_dev, (const char*)metadata);

        disable = (1 << i);
        active_trackers = (active_trackers & (~disable));
    }

    usb_cdc_write_string(p_cdc_dev, "END");
}
#endif	/* !CONFIG_APP_SPI_PREROLL_TRANSFER */

uint32_t uc_jpeg_preroll_config_programmer()
{
    uint32_t image;
    st_image_sense_fvf_count fvf;
    uint32_t rc;
#if ENABLE_G3_G1_SWITCH
    bool is_pgm = false;
#else
    bool is_pgm = true;
#endif
    LOG_DEBUG(LOG_MOD_GENERIC, "uc_jpeg_preroll_config_programmer >>> \n");

    g_lpsense_irq_mutex = xSemaphoreCreateBinaryStatic(&g_lpsense_irq_mutex_buf);

    pi4ioe5v6416_exp_config.i2c_instance = board_get_i2c_instance();
    pi4ioe5v6416_exp_config.expander_type = PI4IOE5V6416;
    pi4ioe5v6416_exp_config.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;
    pi4ioe5v6416_exp_config.gpio_id = 0;
    pi4ioe5v6416_exp_config.value = 1;
    pi4ioe5v6416_exp_config.port = 1;

    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); /* 3.3v en pin from expander */

    pi4ioe5v6416_exp_config.gpio_id = 5;
    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); /* shutdown pin from expander */

#if CONFIG_SENSOR_K351_SERIAL
    gpio_pin_write(GPIO_PORT0, GPIO_2, 1);
    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); // 3.3v en pin from expander

    pi4ioe5v6416_exp_config.gpio_id = 5;
    pi4ioe5v6416_exp_config.value = 0;
    pi4ioe5v6416_exp_config.port = 1;
    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); // shutdown pin from expander
#else
    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); // 3.3v en pin from expander
    pi4ioe5v6416_exp_config.gpio_id = 5;
    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); // shutdown pin from expander
#endif
    // Configure image sensor
#if CONFIG_IIF_SENSING
    vTaskDelay(300);
#if CONFIG_SENSOR_PS5416_PARALLEL
    rc = sensor_init_control(0, ps5416_p_sensor_e);
#else
    rc = sensor_init_control(0, k351_s_sensor_e);
#endif
    if (rc != SENSOR_SUCCESS)
    {
        LOG_ERROR(LOG_MOD_SENSOR, "%s: sensor_init_control failed.\n",  __func__);
        return HOST_API_RC_ERROR;
    } else {
        LOG_INFO(LOG_MOD_SENSOR, "sensor_init_control success \n");
    }
    rc = start_lp_sense_df_iif_to_jpeg(&image, is_pgm);
    if (rc != LP_SENSE_RC_OK)
    {
        LOG_ERROR(LOG_MOD_LP_SENSE, "start_lp_sense_df_iif_to_jpeg failed.\n");
        vTaskDelay(100);
        return HOST_API_RC_ERROR;
    } else {
        LOG_INFO(LOG_MOD_LP_SENSE, "start_lp_sense_df_iif_to_jpeg success \n");
    }
    //Start sensor streaming
#if CONFIG_SENSOR_K351_SERIAL
    sensor_set_reg_value(0x12, 3);
#endif
#else
    rc = sensor_init_control(cold_wake_up_reason_e, ov02c10_sensor_e);
    if (rc != SENSOR_SUCCESS)
    {
        LOG_ERROR(LOG_MOD_SENSOR, "%s: sensor_init_control failed.\n",  __func__);
        return HOST_API_RC_ERROR;
    }

    rc = start_lp_sense_df_sensor_to_memory_G3(&image, is_pgm);
    if (rc != LP_SENSE_RC_OK)
    {
        LOG_ERROR(LOG_MOD_LP_SENSE, "start_lp_sense_df_sensor_to_memory_G3 failed.\n");
        vTaskDelay(100);
        return HOST_API_RC_ERROR;
    }
#endif

    LOG_DEBUG(LOG_MOD_GENERIC, "uc_jpeg_preroll_config_programmer <<< \n");
    return UC_MANAGER_RC_OK;
}

int32_t uc_image_preroll_switch_gear()
{
    uc_message_t message;
    message.command = UC_JPEG_PREROLL_COMMAND_SWITCH_GEAR;

    if (fe_handle)
    {
        if (xQueueSend(fe_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS)	// Start data flow (FE --> NN --> PP)
        {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() failed, reached timeout.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        else
            return UC_MANAGER_RC_OK;
    }
    else
    {
        LOG_ERROR(LOG_MOD_GENERIC, "%s: Failed -  Use case is not available.\n", __func__);
        return UC_MANAGER_RC_OK;
    }
}

#define WRAP_ROUND(a, b) (a > b) ? 1: a
static void fe_task()
{
    uint32_t index;
    uint8_t* img;
    uint8_t *raw_address_padded = tensor_arena + (CONFIG_APP_MODEL_INPUT_WIDTH * CONFIG_APP_MODEL_INPUT_HEIGHT *3); // The Raw image is kept after demosaic buffer in VM memory to pad the image for inference
    int max_frame = CONFIG_APP_FMIN0_SUB_BUFF_COUNT;
    int start_index, step_count, frame_index;
    uc_message_t message;
    st_image_sense_fvf_count fvf;
#if !CONFIG_APP_SPI_PREROLL_TRANSFER
    usb_cdc *p_cdc_dev = usb_cdc_get_device(CONFIG_APP_USB_CDC_PORT);
    usb_cdc_on_event(p_cdc_dev, usb_cdc_1_event_callback);
#endif
#if CONFIG_IIF_SENSING
#if CONFIG_SENSOR_PS5416_PARALLEL
    in_out_sizes_t pad_size = {.input_width = CONFIG_APP_IMAGE_FRAME_WIDTH, .input_height = CONFIG_APP_IMAGE_FRAME_HEIGHT,
								.output_width = CONFIG_APP_IMAGE_FRAME_WIDTH, .output_height = IMAGE_HEIGHT};

    in_out_sizes_t crop_size = {.input_width = CONFIG_APP_IMAGE_FRAME_WIDTH, .input_height = IMAGE_HEIGHT,
								.output_width = IMAGE_WIDTH, .output_height = IMAGE_HEIGHT};
#else
    in_out_sizes_t pad_size = {.input_width = CONFIG_APP_IMAGE_FRAME_WIDTH, .input_height = CONFIG_APP_IMAGE_FRAME_HEIGHT,
                                .output_width = IMAGE_WIDTH, .output_height = CONFIG_APP_IMAGE_FRAME_HEIGHT};

    in_out_sizes_t crop_size = {.input_width = IMAGE_WIDTH, .input_height = CONFIG_APP_IMAGE_FRAME_HEIGHT,
                                .output_width = IMAGE_WIDTH, .output_height = IMAGE_HEIGHT};
#endif
#else
    in_out_sizes_t pad_size = {.input_width = CONFIG_APP_IMAGE_FRAME_WIDTH, .input_height = CONFIG_APP_IMAGE_FRAME_HEIGHT,
                                .output_width = CONFIG_APP_MODEL_INPUT_WIDTH, .output_height = CONFIG_APP_MODEL_INPUT_HEIGHT};
#endif

#if CONFIG_APP_UC_PROFILING_INFO
    TickType_t d_time, r_time;
#endif

    LOG_DEBUG(LOG_MOD_GENERIC, " raw frame addr:%p Jpeg Frame lpsense Addr:%p Jpeg Frame Size:%x\n", raw_lpsense_frame, jpeg_lpsense_frame, JPEG_FRAME_SIZE);
    while (1)
    {
        if (xQueueReceive(fe_message_queue, &message, portMAX_DELAY) == pdPASS)							// Wait for a new frame
        {
            switch (message.command)
            {
                case UC_JPEG_PREROLL_COMMAND_KILL:
                    LOG_INFO(LOG_MOD_GENERIC, "Kill UC Jpe Preroll - FE task\n");
                    fe_handle = NULL;
                    vTaskDelete(0);
                    break;

                case UC_JPEG_PREROLL_COMMAND_CAPTURE:
                    if (config_done == 0) {
                        LOG_DEBUG(LOG_MOD_GENERIC, "Trigger capture after UC_JPEG_PREROLL_CONFIG  \n");
                        continue;
                    }
                    hal_sense_df_fmin0_get_subbuff_index(&index);
                    LOG_DEBUG(LOG_MOD_GENERIC, "LP Sense Fmin0 Sub buff count before trigger:%d\n", index);

                    /* Initiate FMOUT-> JPEG transfer */
                    hal_sense_one_shot_retrigger();
                    if (xSemaphoreTake(g_lpsense_irq_mutex, CONFIG_APP_MIPI_CSI_TIMEOUT / portTICK_PERIOD_MS) != pdPASS)	// Wait until camera frame is ready
                    {
                        LOG_ERROR(LOG_MOD_GENERIC, "LPSENSE EOF IS STUCK\r\n");									// MIPI CSI error, reset the EVB to recover
                        continue;
                    }
                    break;

                case UC_JPEG_PREROLL_COMMAND_SWITCH_GEAR:
                    LOG_DEBUG(LOG_MOD_GENERIC, "Switching to G1 mode \n");
                    if (CONFIG_APP_WAKEUP_TRIGGER == 1) {
#if CONFIG_IIF_SENSING
                        /* GPI number : 3 CIU_VSYNC as G1 wake trigger */
#if ENABLE_G3_G1_SWITCH
                        pwr_mng_g3_g1_wake_by_timer(10);
#else
                        pwr_mng_g3_wake_by_timer_g0_g1_wake_by_gpio(10, 3, 1);
#endif
#else
                        pwr_mng_g3_g0_g1_wake_by_timer(10);
#endif
                        LOG_DEBUG(LOG_MOD_GENERIC, "Switching to G1 failed \n");
                        vTaskDelay(1000);
                    }
                    else if (CONFIG_APP_WAKEUP_TRIGGER == 2) {
                        while (1) {
#if CONFIG_BOARD_SR110_RDK
#if CONFIG_IIF_SENSING
#if ENABLE_G3_G1_SWITCH
                            pwr_mng_g3_g1_wake_by_gpio(0, 0);
#else
                            pwr_mng_g3_wake_by_gpio_g0_g1_wake_by_gpio(0, 0, 3, 1);
#endif
#else
#if ENABLE_G3_G1_SWITCH
                            pwr_mng_g3_g1_wake_by_gpio(0, 0);
#else
                            pwr_mng_g3_g0_g1_wake_by_timer_gpio(0, 0);
#endif
#endif
#else
#if CONFIG_IIF_SENSING
#if ENABLE_G3_G1_SWITCH
                            pwr_mng_g3_g1_wake_by_gpio(1, 1);
#else
                            pwr_mng_g3_wake_by_gpio_g0_g1_wake_by_gpio(1, 1, 3, 1);
#endif
#else
#if ENABLE_G3_G1_SWITCH
                            pwr_mng_g3_g1_wake_by_gpio(1, 1);
#else
                            pwr_mng_g3_g0_g1_wake_by_timer_gpio(1, 1);
#endif
#endif
#endif
                        }
                    }
                    break;

                case UC_JPEG_PREROLL_COMMAND_SEND_JPEG:
#if CONFIG_APP_SPI_PREROLL_TRANSFER
                    peripheral_init();
#endif
                    hal_sense_df_fmin0_get_subbuff_index(&index);
                    img_sense_fvf_count(&fvf);
                    vTaskDelay(5);
                    LOG_INFO(LOG_MOD_GENERIC, "LpSense Sub buff index:%d \n", index);
                    LOG_INFO(LOG_MOD_GENERIC, "LP Sense - frame_id: %d  processed_frame_id: %d \n", fvf.frame_count , fvf.processed_frame_count);
#if ENABLE_G1_G0_SWITCH
                    uint32_t imgcap_event_value = 0;
                    aon_timer_get_counter(AON_TIMER_ID_FRM_COUNTER, &imgcap_event_value);
                    fvf.processed_frame_count = imgcap_event_value;
                    LOG_DEBUG(LOG_MOD_GENERIC, "ImgCap Wakeup count:%d \n", fvf.processed_frame_count);
#endif
                    if (fvf.processed_frame_count <= 0) {
                        LOG_ERROR(LOG_MOD_GENERIC, "Error in populating JPEG frame \n");
                        uint32_t addr, value;
                        addr = 0xB4810008;
                        value = hw_reg_read(addr);
                        LOG_ERROR(LOG_MOD_GENERIC, "csi start addr:%x value:%x \n", addr, value);

                        addr = 0xB480001c;
                        value = hw_reg_read(addr);
                        LOG_ERROR(LOG_MOD_GENERIC, "LP STATUS: addr:%x val:%x \n",addr,value);
                        continue;
                    } else if (fvf.processed_frame_count > 0 && fvf.processed_frame_count < max_frame) {
                        start_index = 0;
                        step_count  = index;
                    } else {
                        start_index = index;
                        step_count  = max_frame;
                    }
                    img = raw_lpsense_frame;

#if CONFIG_APP_UC_PROFILING_INFO
                    d_time = xTaskGetTickCount();
#endif
                    memcpy(raw_address_padded, img, CONFIG_APP_RAW_FRAME_WIDTH * CONFIG_APP_RAW_FRAME_HEIGHT);
                    LOG_DEBUG(LOG_MOD_GENERIC,"Inference Begin\n");

                    image_padding(pad_size, raw_address_padded);
#if CONFIG_IIF_SENSING
                    image_crop(crop_size, raw_address_padded);
#endif
                    demosaic(raw_address_padded, rgb, FAST_DEMOSAIC);
#if CONFIG_APP_UC_PROFILING_INFO
                    d_time = xTaskGetTickCount() - d_time;
#endif
#if CONFIG_APP_UC_PROFILING_INFO
                    r_time = xTaskGetTickCount();
#endif
#if CONFIG_APP_UC_PROFILING_INFO
                    r_time = xTaskGetTickCount() - r_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Pre process - Demosaic time: %d msec\n", d_time);
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Pre process - Resize time: %d msec\n", r_time);
#endif
                    infer_setup();

                    inf_time = xTaskGetTickCount();
                    infer_run(rgb, NULL);								// Run inference on the new frame received

                    inf_time = xTaskGetTickCount() - inf_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "---- Inference Done\n");
#if CONFIG_APP_UC_PROFILING_INFO
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Inference time: %d msec\n", inf_time);
#endif
#if CONFIG_APP_UC_PROFILING_INFO
                    pp_time = xTaskGetTickCount();
#endif
                    get_model_output_params();
                    post_process(&g_input_matrix, &g_output_matrix);
                    motion_detector_filter(motion_detection_enable, &g_output_matrix);

                    // Track each detected object and keep its detection (even when score gets a little bit lower than confidence threshold)
                    trackers_update(g_output_matrix.p_array, g_output_matrix.rows, g_output_matrix.cols, conf_thresh_size, CONF_BOX_AREA, conf_thresh);

                    num_of_detections = (g_enable_module ? trackers_get_number_of_active_trackers(g_active_trackers) : g_output_matrix.rows);
                    LOG_INFO(LOG_MOD_GENERIC, "UC JPEG Preroll - [Frame %d]: %d detections found.\n", ++frame_id, num_of_detections);
#if CONFIG_APP_UC_PROFILING_INFO
                    pp_time = xTaskGetTickCount() - pp_time;
                    LOG_DEBUG(LOG_MOD_GENERIC, "----- Post process time: %d msec\n", pp_time);
#endif
                    if (num_of_detections > 0)
                    {
#if CONFIG_APP_SEND_JPEG_PREROLL && !CONFIG_APP_SPI_PREROLL_TRANSFER
                        vTaskDelay(200);
                        LOG_DEBUG(LOG_MOD_GENERIC, "Connecting_with_the_cdc\n");
                        LOG_DEBUG(LOG_MOD_GENERIC, "Started sending the JPEG preroll frames\n");
                        // Waiting to connect with the USB CDC. Waits until 2 seconds.
                        if (xSemaphoreTake(g_cdc_1_irq_mutex, CONFIG_APP_USB_CONNECT_TIMEOUT / portTICK_PERIOD_MS) != pdPASS)	// Wait until camera frame is ready
                        {
                            LOG_ERROR(LOG_MOD_GENERIC, "Failed to connect with the USB CDC\r\n");
                            /* CDC connection failure - Moving platform to G0*/
                            uc_jpeg_preroll_config_programmer();
                            uc_image_preroll_switch_gear();		/* MIPI CSI error, reset the EVB to recover */
                        }
                        vTaskDelay(300);
                        usb_send_image(p_cdc_dev, img);
                        vTaskDelay(100);
                        application_post_process(num_of_detections);
#endif
#if CONFIG_APP_SPI_PREROLL_TRANSFER
                        LOG_INFO(LOG_MOD_SPI, "Waiting for preroll command...\n");
                        if (!check_start_cmd()) {
                            LOG_ERROR(LOG_MOD_SPI, "Failed to receive valid preroll command\n");
                            continue;
                        }
                        LOG_INFO(LOG_MOD_GENERIC, "Started sending stream header\n");
                        /* Send the stream header */
#if CONFIG_SENSOR_PS5416_PARALLEL
                        send_stream_header((step_count > 2) ? (step_count - 2) : 0);
#else
                        send_stream_header((step_count > 1) ? (step_count - 1) : 0);
#endif
#endif

#if CONFIG_SENSOR_PS5416_PARALLEL
                        for (int i = 1; i < step_count - 1; ++i) {
#else
                        for (int i = 1; i < step_count; ++i) {
#endif
                            frame_index = (start_index + i) % max_frame;
                            uint8_t *jpeg_frame = (uint8_t *)(LPS_MEM_BASE_ADDRESS + CONFIG_APP_PROGRAMMER_MEMORY_SIZE + IMAGE_FRAME_SIZE + (frame_index * JPEG_FRAME_SIZE) );
                            uint32_t *start_addr = (uint32_t*)jpeg_frame;
#if !CONFIG_APP_SPI_PREROLL_TRANSFER
                            LOG_DEBUG(LOG_MOD_GENERIC, "Sending jpeg capture via CDC port addr:%p index:%d start_marker:%x\n", jpeg_frame, frame_index, *start_addr);
                            usb_send_jpeg(p_cdc_dev, jpeg_frame);
#else
                            LOG_DEBUG(LOG_MOD_GENERIC, "Sending jpeg capture via SPI port addr:%p index:%d start_marker:%x\n", jpeg_frame, frame_index, *start_addr);
                            send_preroll_images(jpeg_frame, frame_index);
#endif
                        }
#if CONFIG_APP_SPI_PREROLL_TRANSFER
                        /* Send the stream end marker */
                        send_stream_end();
                        peripheral_deinit();
#endif
#if !CONFIG_APP_SPI_PREROLL_TRANSFER
                        LOG_DEBUG(LOG_MOD_GENERIC, "USB CDC - JPEG Preroll Frame Transmission done\n");
#endif
#if !CONFIG_IIF_SENSING
                        uc_image_stitching_create();
                        uc_image_stitching_start();
#else
                        uc_jpeg_preroll_config_programmer();
                        uc_image_preroll_switch_gear();
#endif
                    }
                    else {
                        LOG_INFO(LOG_MOD_GENERIC, " No detections found, Going into Hibernation\n");
                        uc_jpeg_preroll_config_programmer();
                        uc_image_preroll_switch_gear();
                    }
                }
        }
    }
}

int32_t uc_jpeg_preroll_create()
{
    frame_id = 0;
    motion_detection_enable = ENABLED;
    bayer_patern_type = INPUT_BGGR;

    LOG_DEBUG(LOG_MOD_GENERIC, "uc_jpeg_preroll_create >>> \n");
    if (fe_handle) {
        LOG_DEBUG(LOG_MOD_GENERIC, "UC Jpeg PreRoll Task was already created.\n");
        return HOST_API_RC_OK;
    }

    demosaic_bayer_init();
    trackers_init();
    motion_detector_init(ENABLED);
    post_process_init();
    g_output_matrix.p_array = (float*)malloc(/*column*/(DETECTION_COLS + KPTS_NUM) * /*rows*/MAX_DETECTION * sizeof(float));

    g_irq_mutex = xSemaphoreCreateBinaryStatic(&g_irq_mutex_buf);
#if !CONFIG_APP_SPI_PREROLL_TRANSFER
    g_cdc_1_irq_mutex = xSemaphoreCreateBinaryStatic(&g_cdc_1_irq_mutex_buf);
#endif

    if (fe_message_queue == NULL)
        fe_message_queue = xQueueCreate(CONFIG_APP_MAX_QUEUE_MESSAGES, sizeof(uc_message_t));
    else
        xQueueReset(fe_message_queue);

    fe_handle = xTaskCreateStatic(fe_task,						// Task function
                                "UC Jpeg Preroll - Capture",	// Task name (for debugging)
                                DEFAULT_STACK_DEPTH,			// Stack depth (in words)
                                NULL,							// Task parameter
                                UC_MANAGER_TASK_PRIORITY,		// Task priority
                                xStackFE,						// Stack buffer
                                &xTaskBufferFE					// Task control block (TCB)
                                );

    if (fe_handle)
    {
        LOG_DEBUG(LOG_MOD_GENERIC, "UC Jpeg Preroll - use case flow was created.\n");
        return UC_MANAGER_RC_OK;
    }
    else
    {
        LOG_ERROR(LOG_MOD_GENERIC, "UC Jpeg Preroll creation Failed.\n");
        return UC_MANAGER_RC_ERROR;
    }
    LOG_DEBUG(LOG_MOD_GENERIC, "uc_jpeg_preroll_create <<< \n");
}

int32_t uc_jpeg_preroll_capture()
{
    uc_message_t message;
    message.command = UC_JPEG_PREROLL_COMMAND_CAPTURE;

    if (fe_handle)
    {
        if (xQueueSend(fe_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS)	// Start data flow (FE --> NN --> PP)
        {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() failed, reached timeout.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        else
            return UC_MANAGER_RC_OK;
    }
    else
    {
        LOG_ERROR(LOG_MOD_GENERIC, "%s: Failed -  Use case is not available.\n", __func__);
        return UC_MANAGER_RC_OK;
    }
}

int32_t uc_jpeg_preroll_send_jpeg_frame()
{
    uc_message_t message;
    message.command = UC_JPEG_PREROLL_COMMAND_SEND_JPEG;

    if (fe_handle)
    {
        if (xQueueSend(fe_message_queue, &message, CONFIG_APP_RESPONSE_READY_TIMEOUT) != pdPASS)	// Start data flow (FE --> NN --> PP)
        {
            LOG_ERROR(LOG_MOD_GENERIC, "%s: xQueueSend() failed, reached timeout.\n", __func__);
            return UC_MANAGER_RC_ERROR;
        }
        else
            return UC_MANAGER_RC_OK;
    }
    else
    {
        LOG_ERROR(LOG_MOD_GENERIC, "%s: Failed -  Use case is not available.\n", __func__);
        return UC_MANAGER_RC_OK;
    }
}

int32_t uc_jpeg_preroll_config(uc_message_t message)
{
    uint32_t image;
    uint32_t rc;
    bool is_pgm = false;
    LOG_DEBUG(LOG_MOD_GENERIC, "uc_jpeg_preroll_config >>> \n");
    if (config_done == 0) {
        config_done = 1;
    } else {
        LOG_DEBUG(LOG_MOD_GENERIC, "UC Jpeg PreRoll config already completed.\n");
        return HOST_API_RC_OK;
    }
    g_lpsense_irq_mutex = xSemaphoreCreateBinaryStatic(&g_lpsense_irq_mutex_buf);

    pi4ioe5v6416_exp_config.i2c_instance = board_get_i2c_instance();
    pi4ioe5v6416_exp_config.expander_type = PI4IOE5V6416;
    pi4ioe5v6416_exp_config.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;
    pi4ioe5v6416_exp_config.gpio_id = 0;
    pi4ioe5v6416_exp_config.value = 1;
    pi4ioe5v6416_exp_config.port = 1;

    // shutdown of sensor via expander GPIO, I2C address is 0x27
#if CONFIG_SENSOR_K351_SERIAL
    gpio_pin_write(GPIO_PORT0, GPIO_2, 1);

    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); // 3.3v en pin from expander

    pi4ioe5v6416_exp_config.gpio_id = 5;
    pi4ioe5v6416_exp_config.value = 0;
    pi4ioe5v6416_exp_config.port = 1;
    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); // shutdown pin from expander
#else
    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); // 3.3v en pin from expander
    pi4ioe5v6416_exp_config.gpio_id = 5;
    io_exp_gpio_out_set(&pi4ioe5v6416_exp_config); // shutdown pin from expander
#endif
    vTaskDelay(100);
    // Configure image sensor
#if CONFIG_IIF_SENSING
    rc = sensor_init_control(0, k351_s_sensor_e);
    if (rc != SENSOR_SUCCESS)
    {
        LOG_ERROR(LOG_MOD_SENSOR, "%s: sensor_init_control failed.\n",  __func__);
        return HOST_API_RC_ERROR;
    } else {
        LOG_INFO(LOG_MOD_SENSOR, "sensor_init_control success \n");
    }

    rc = start_lp_sense_df_iif_to_jpeg(&image, is_pgm);
    if (rc != LP_SENSE_RC_OK)
    {
        LOG_ERROR(LOG_MOD_LP_SENSE, "start_lp_sense_df_iif_to_jpeg failed.\n");
        vTaskDelay(100);
        return HOST_API_RC_ERROR;
    } else {
        LOG_INFO(LOG_MOD_LP_SENSE, "start_lp_sense_df_iif_to_jpeg success \n");
    }

    //Take IIF out of reset
    hal_sense_iif_reset(false);

    sensor_set_reg_value(0x12, 3); //Start sensor streaming for K351

    while (1)
    {
        uint32_t reg_val;

        reg_val = hw_reg_read(0xb480001c);
        LOG_DEBUG(LOG_MOD_AON, "Value of b480001c = 0x%x\n", reg_val);
        reg_val = hw_reg_read(0xb48000ec);
        LOG_DEBUG(LOG_MOD_AON, "Value of b48000ec = 0x%x\n", reg_val);
        reg_val = hw_reg_read(0xb4900054);
        LOG_DEBUG(LOG_MOD_AON, "Value of b49000054 = 0x%x\n", reg_val);

        vTaskDelay(3000);
    }
#else
    rc = sensor_init_control(cold_wake_up_reason_e, ov02c10_sensor_e);
    if (rc != SENSOR_SUCCESS)
    {
        LOG_ERROR(LOG_MOD_SENSOR, "%s: sensor_init_control failed.\n",  __func__);
        return HOST_API_RC_ERROR;
    }
    vTaskDelay(100);
    rc = start_lp_sense_df_sensor_to_memory_G3(&image, is_pgm);
    if (rc != LP_SENSE_RC_OK)
    {
        LOG_ERROR(LOG_MOD_LP_SENSE, "start_lp_sense_df_sensor_to_memory_G3 failed.\n");
        vTaskDelay(100);
        return HOST_API_RC_ERROR;
    }
#endif

    LOG_DEBUG(LOG_MOD_GENERIC, "uc_jpeg_preroll_config <<< \n");
    return UC_MANAGER_RC_OK;
}

void uc_jpeg_preroll_autorun()
{
    LOG_INFO(LOG_MOD_SYSTEM, "Auto-running Doorbell usecase\n");
    uint32_t g3_wake_causes_mask = pwr_mng_get_g3_wake_causes();
    uint8_t bit_position = bitmask_to_bit_position(g3_wake_causes_mask);
    if (bit_position == 0) // PoR - 0
    {
        uc_jpeg_preroll_create();
        uc_jpeg_preroll_config_programmer();
        uc_image_preroll_switch_gear();
    }
    else if(bit_position == 13 || bit_position == 15
            || bit_position == 16 || bit_position == 19)
    {
        // Wake by Timer2 - 13, Wake by GPIO - 15, 16, 19
        uc_jpeg_preroll_create();
        uc_jpeg_preroll_send_jpeg_frame();
    }
    vTaskDelete(NULL);
}

/**
 * @brief Prints name of the loaded application
 */
void uc_jpeg_preroll_loaded_application(void)
{
	LOG_INFO(LOG_MOD_GENERIC, "UC JPEG Preroll\n");
}

/**
 * @brief Register jpeg preroll use case with the manager
 */
void uc_jpeg_preroll_register(void)
{
    uc_operations_t ops = {
        .stop = NULL,
        .resume = NULL,
        .kill = NULL,
#if CONFIG_APP_UC_JPEG_PREROLL_ENABLED && CONFIG_MODULE_JPEG_ENCODER_ENABLED
        .create = uc_jpeg_preroll_create,
        .start = uc_jpeg_preroll_capture,
        .config = uc_jpeg_preroll_config,
        .switch_gear = uc_image_preroll_switch_gear,
        .send_jpeg = uc_jpeg_preroll_send_jpeg_frame,
        .config_programmer = uc_jpeg_preroll_config_programmer,
#else
        .create = NULL,
        .start = NULL,
        .config = NULL,
        .switch_gear = NULL,
        .send_jpeg = NULL,
        .config_programmer = NULL,
#endif
        .get_loaded_application = uc_jpeg_preroll_loaded_application
    };

    uc_manager_register_usecase(USECASE_JPEG_PREROLL, &ops);
}

#endif	// CONFIG_MODULE_JPEG_ENCODER_ENABLED
