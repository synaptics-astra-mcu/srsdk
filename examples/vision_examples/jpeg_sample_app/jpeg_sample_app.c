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
 * \file    jpeg_sample_app.c
 * \brief	This file contains a sample application
 */

#include <assert.h>
#include "jpeg_sample_app.h"
#include "img_sensor_common.h"
#include "imgproc_wrapper.h"
#include "sense_data_flow.h"
#include "fvf_sense.h"
#include "io_expander.h"
#include "usb_cdc.h"
#include "usb.h"
#include "dev_common.h"
#include "semphr.h"

/*******************************************************************************
*                           Macro Definitions
*******************************************************************************/
#define ALIGN(wt, x)										( ( (wt + x - 1) / x ) * x )
#define JPEG_COMPRESSION_MULTIPLIER		15
#define JPEG_TIMEOUT					2000
#define IMAGE_WIDTH  					648
#define IMAGE_HEIGHT 					368
#define FRAME_SIZE	 					(IMAGE_WIDTH * IMAGE_HEIGHT)
#define JPEG_SIZE						ALIGN((IMAGE_WIDTH * IMAGE_HEIGHT / 7), 64)
#define JPEG_DONE_STATUS_MASK			0x8000000
#define JPEG_INPUT_ERROR_STAT_MASK		0x20000
#define FRAME_PROCESSING_DONE_MASK		0x1
#define USB_CDC_PORT					1
#define COL_SIZE						416
#define ROW_SIZE						82
#define PROGRAMMER_MEMORY_SIZE			0x4000
#define FMIN0_SUB_BUFF_COUNT			10
#define USB_CONNECT_TIMEOUT             10000

/*******************************************************************************
*                           Variable Declarations
*******************************************************************************/
static SemaphoreHandle_t g_irq_mutex;
static StaticSemaphore_t g_irq_mutex_buf;
static SemaphoreHandle_t g_cdc_1_irq_mutex;
static StaticSemaphore_t g_cdc_1_irq_mutex_buf;

static uint32_t g_lps_status, g_dma_status, g_fvf_status1;

//**************************** Function definitions ****************************

/**
 * @brief USB CDC event callback handler.
 *
 * Handles USB CDC interface events such as connection, disconnection,
 * or data-related notifications. This callback is registered with the
 * USB CDC driver and is invoked when CDC events occur.
 *
 * @param[in] arg         User-defined argument passed during callback registration.
 * @param[in] event_base  Event base identifying the event source.
 * @param[in] event_id    Event identifier.
 * @param[in] event_data  Pointer to event-specific data.
 */
static void usb_cdc_1_event_callback(void* arg, sys_event_base_t event_base, int32_t event_id,
                                    void* event_data)
{
    if(event_base == USB_CDC_1_EVENTS) {
        usb_cdc_event_data_t * data = (usb_cdc_event_data_t*)event_data;

        switch (event_id) {
            case USB_CDC_CONNECTED_EVENT:
                LOG_INFO(LOG_MOD_USB, "JPEG Sample App: CDC CONNECTED\n");
                xSemaphoreGive(g_cdc_1_irq_mutex);
                break;
            case USB_CDC_DISCONNECTED_EVENT:
                LOG_INFO(LOG_MOD_USB, "JPEG Sample App: CDC DISCONNECTED\n");
                break;
            case USB_CDC_LINE_STATE_EVENT:
                LOG_INFO(LOG_MOD_USB, "JPEG Sample App: CDC LINE STATE: dtr: %u, rts: %u\n", \
                        data->line_state.dtr, data->line_state.rts);
                break;
            case USB_CDC_LINE_CODING_EVENT:
                LOG_INFO(LOG_MOD_USB, "JPEG Sample App: CDC LINE CODING: bit_rate: %u,       \
                        data_bits: %u, stop_bits: %u, parity: %u\n", data->line_coding.bit_rate, \
                        data->line_coding.data_bits, data->line_coding.stop_bits,
                        data->line_coding.parity);
                break;
            default:
                break;
        }
    }
}

/**
 * @brief JPEG encoder completion callback.
 *
 * Callback function invoked on JPEG encoder related events. It receives
 * status information from the JPEG encoder, LP Sense DMA, and frame valid
 * flags for further processing or error handling.
 *
 * @param[in] status          JPEG encoder status.
 * @param[in] lps_dma_status  LP Sense DMA status.
 * @param[in] dma_status      DMA status.
 * @param[in] fvf_status1     Frame valid flag status.
 */
static void jpeg_encoder_callback(uint32_t status, uint32_t lps_dma_status, uint32_t dma_status, uint32_t fvf_status1)
{
	g_lps_status |= status;
	g_dma_status |= dma_status;
	g_fvf_status1 |= fvf_status1;

	if (status & FRAME_PROCESSING_DONE_MASK)
	{
		BaseType_t xHigherPriorityTaskWoken = pdFALSE;
		if(xPortIsInsideInterrupt())
			xSemaphoreGiveFromISR(g_irq_mutex, &xHigherPriorityTaskWoken);
		else
			xSemaphoreGive(g_irq_mutex);
	}
}

/**
 * @brief Configure IIF parameters for LP Sense JPEG memory data flow.
 *
 * Initializes and configures the Image Interface (IIF) parameters required
 * for the LP Sense data flow where sensor data is processed and encoded to
 * JPEG and stored in memory.
 *
 * @param[in,out] p_df_iif_jpeg  Pointer to the LP Sense IIF–JPEG memory
 *                              configuration structure to be initialized
 *                              and updated.
 *
 * @details
 * - Sets IIF-related configuration parameters used by the LP Sense pipeline.
 * - Prepares the data flow for sensor → IIF → JPEG encoder → memory operation.
 * - The populated structure is later used to start or control the LP Sense
 *   JPEG memory data flow.
 *
 * @note
 * - This function only configures parameters and does not start the data flow.
 * - The caller must ensure that the structure pointer is valid before calling
 *   this function.
 *
 * @warning
 * - Passing a NULL pointer will result in undefined behavior.
 * - Incorrect parameter configuration may lead to invalid image capture or
 *   JPEG encoding failures.
 */
static void lp_sense_set_iif_params(st_lp_sense_df_iif_jpeg_mem *p_df_iif_jpeg)
{
	memset((void*)p_df_iif_jpeg, 0, sizeof(st_lp_sense_df_iif_jpeg_mem));

	p_df_iif_jpeg->frame_width = IMAGE_WIDTH;
	p_df_iif_jpeg->frame_height = IMAGE_HEIGHT;

	p_df_iif_jpeg->fc_block_width = IMAGE_WIDTH;
	p_df_iif_jpeg->fc_block_height = IMAGE_HEIGHT;

	//Raw buffer location
	p_df_iif_jpeg->frame_raw_offset_in_bytes = 0 + PROGRAMMER_MEMORY_SIZE;;

	p_df_iif_jpeg->demosaic_mode = LP_SENSE_DEMOSAIC_MODE_BGbGrR;        // BGGR

	p_df_iif_jpeg->rgb2yuv_avg_on = 0;
	p_df_iif_jpeg->rgb2yuv_out0_mode = LP_SENSE_RGB2YUV_OUT0_YUV444;     // RGB2YUV mode for memory MUX (output 0)
	p_df_iif_jpeg->rgb2yuv_out1_mode = LP_SENSE_RGB2YUV_OUT1_YUV422;     // RGB2YUV mode for JPEG encoder (output 1)

	p_df_iif_jpeg->input_type = LP_SENSE_JPEG_INPUT_YUV422;
	p_df_iif_jpeg->image_size = LP_SENSE_IMAGE_SIZE_648_368;

	p_df_iif_jpeg->is_single_shot = false;
	p_df_iif_jpeg->is_window_enable = 0;

	p_df_iif_jpeg->sense_callback = jpeg_encoder_callback;

	p_df_iif_jpeg->use_dma  = false;
	p_df_iif_jpeg->use_programmer = false;

	p_df_iif_jpeg->fmin0_sub_buff_count = FMIN0_SUB_BUFF_COUNT;
	p_df_iif_jpeg->fmin0_sub_buff_size = JPEG_SIZE;

	p_df_iif_jpeg->iif_type = LP_SENSE_IIF_PARALLEL;
	p_df_iif_jpeg->iif_bit_depth  = LP_SENSE_IIF_EIGHT_BIT;

	p_df_iif_jpeg->wb_mode = LP_SENSE_WHITE_BL_MODE_CONDUCT;
	//p_df_iif_jpeg->wb_mode = LP_SENSE_WHITE_BL_MODE_BYPASS;
	p_df_iif_jpeg->wb_p00_exponent = 0;
	p_df_iif_jpeg->wb_p00_mantissa = 53;
	p_df_iif_jpeg->wb_p01_exponent = 0;
	p_df_iif_jpeg->wb_p01_mantissa = 32;
	p_df_iif_jpeg->wb_p10_exponent = 0;
	p_df_iif_jpeg->wb_p10_mantissa = 32;
	p_df_iif_jpeg->wb_p11_exponent = 0;
	p_df_iif_jpeg->wb_p11_mantissa = 51;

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
	uint32_t* jpeg_buffer;
	*jpeg_buffer_address = (LPS_MEM_BASE_ADDRESS + PROGRAMMER_MEMORY_SIZE + FRAME_SIZE);
	jpeg_buffer = (uint32_t*)*jpeg_buffer_address;

	// Initialize FMIN0 buffer
	memset((uint32_t*)jpeg_buffer, 0x0, JPEG_SIZE * FMIN0_SUB_BUFF_COUNT);

	//Clear Full LpSense Memory
	uint8_t *lp_sense_memory = (uint8_t *) (LPS_MEM_BASE_ADDRESS);
	memset((void*)lp_sense_memory, 0x0, 645120);

	//Configure IIF->JPEG path
	if (hal_sense_iif_sense_jpeg_dfconfig(&iif_jpeg_cfg) != HAL_STATUS_OK) {
		LOG_ERROR(LOG_MOD_GENERIC,"hal_sense_iif_sense_jpeg_dfconfig failed \n");
		return LP_SENSE_RC_FAIL;
	} else {
		LOG_INFO(LOG_MOD_GENERIC, "hal_sense_iif_sense_jpeg_dfconfig success \n");
	}

	// Start Data flow
	if (hal_sense_df_start() != HAL_STATUS_OK) {
		LOG_INFO(LOG_MOD_GENERIC, " hal_sense_df_start is success \n");
		return LP_SENSE_RC_FAIL;
	}

	if (is_pgm == false) {
		LOG_INFO(LOG_MOD_GENERIC, "Taking iif out of reset \n");
		hal_sense_iif_reset(false);
	}

	LOG_DEBUG(LOG_MOD_LP_SENSE, "start_lp_sense_df_iif_to_jpeg <<< \n");

	return LP_SENSE_RC_OK;
}

/**
 * @brief Send an image buffer over USB CDC.
 *
 * Transmits an image stored in memory to the host system using the USB CDC
 * interface. The image buffer may contain raw or encoded image data, depending
 * on the caller’s usage and the configured image pipeline.
 *
 * @param[in] p_cdc_dev  Pointer to the USB CDC device instance used for
 *                       transmission.
 * @param[in] image      Pointer to the start address of the image buffer in
 *                       memory.
 *
 * @note
 * - The USB CDC interface must be online before calling this function.
 * - The image buffer must contain a complete image frame before transmission.
 *
 * @warning
 * - The image pointer must reference a valid and accessible memory region.
 * - Invoking this function when the USB CDC interface is not connected may
 *   result in incomplete or lost data.
 */
static void usb_send_image(usb_cdc * p_cdc_dev, uint8_t* image)
{
	uint32_t sizes;
	size_t sent;

	usb_cdc_write_string(p_cdc_dev, "[$MAGIC~IMAGE~INT8!$]");
	sizes = (uint32_t)IMAGE_WIDTH | ((uint32_t)IMAGE_HEIGHT) << 16;
	sent = usb_cdc_write_uint32_be(p_cdc_dev, sizes);
	uint8_t sense_temp[8]; //64 bit for a line
	sent = 0;
	for(int inx = 0; inx < (IMAGE_WIDTH * IMAGE_HEIGHT); inx += 8)
	{
		memcpy((void *)sense_temp, (void *)&image[inx], 8);
		sent += usb_cdc_write_bytes(p_cdc_dev, sense_temp, 8);
	}
	if (sent != (IMAGE_WIDTH*IMAGE_HEIGHT))
		LOG_ERROR(LOG_MOD_USB, "Send size mismatch: %d bytes instead of %d\n", sent, IMAGE_WIDTH*IMAGE_HEIGHT);	
}

/**
 * @brief Send a JPEG image over USB CDC.
 *
 * Transmits a JPEG-encoded image stored in memory to the host system using
 * the USB CDC interface. The image buffer is expected to contain a complete
 * JPEG frame starting at the provided memory address.
 *
 * @param[in] p_cdc_dev  Pointer to the USB CDC device instance used for
 *                       transmission.
 * @param[in] image      Pointer to the start address of the JPEG image buffer
 *                       in memory.
 *
 * @note
 * - The USB CDC interface must be online before calling this function.
 * - The function assumes the JPEG image is already fully encoded and valid.
 *
 * @warning
 * - The image pointer must reference a valid and accessible memory region.
 * - Calling this function when the USB CDC interface is not connected may
 *   result in data loss.
 */
static void usb_send_jpeg(usb_cdc* p_cdc_dev, uint8_t* image)
{
    size_t sent = 0;
    uint16_t a_size = COL_SIZE;
    uint16_t b_size = ROW_SIZE;

    sent = usb_cdc_write_string(p_cdc_dev, "JPEG");
    uint8_t bytes[4] = { (uint8_t)(a_size >> 8), (uint8_t)(a_size & 0xFF), (uint8_t)(b_size >> 8), (uint8_t)(b_size & 0xFF) };
    sent = usb_cdc_write_bytes(p_cdc_dev, bytes, 4);
#if 0
    uint8_t sense_temp[8]; //64 bit for a line
    for(int inx = 0; inx < JPEG_SIZE; inx += 8)
    {
        memcpy((void *)sense_temp, (void *)&image[inx], 8);
        sent += usb_cdc_write_bytes(p_cdc_dev, sense_temp, 8);
    }
#else
	sent = usb_cdc_write_bytes(p_cdc_dev, image, a_size*b_size);
	if (sent != (a_size*b_size))
		LOG_ERROR(LOG_MOD_USB, "Send size mismatch: %d bytes instead of %d\n", sent, a_size*b_size);

#endif
}

/**
 * @brief JPEG encoder task: capture sensor frames, encode to JPEG, and send over USB CDC.
 *
 * This FreeRTOS task configures the image sensor and JPEG encoder pipeline to
 * capture frames from the sensor, encode them into JPEG format, and store the
 * encoded frames in memory. The JPEG frames are organized in a circular
 * sub-buffer (preroll) region in memory. The task continuously reads the
 * previously completed sub-buffer and transmits the JPEG frame to a host
 * system over USB CDC.
 *
 * @details
 * - Initializes synchronization primitives used for IRQ and USB CDC events.
 * - Configures the I2C expander GPIOs to power up and release the image sensor
 *   from shutdown.
 * - Initializes the image sensor and starts the low-power sense data flow
 *   from sensor → IIF → JPEG encoder.
 * - Waits for the USB CDC interface to become available before starting
 *   transmission.
 * - Monitors LP Sense frame counters and status for error detection.
 * - Uses a circular buffer mechanism and always accesses the previously
 *   completed JPEG sub-buffer to avoid reading an active buffer.
 * - Sends the JPEG frames over USB CDC when the interface is online.
 *
 * @note
 * - The function runs as a long-lived FreeRTOS task and does not return.
 * - JPEG frames are transmitted from memory only after encoding is complete.
 * - Designed primarily for sensor-to-memory JPEG streaming and debug use cases.
 *
 * @warning
 * - The memory addresses used for raw and JPEG frames must be valid and
 *   correctly mapped.
 * - USB CDC must be enumerated on the host side to receive JPEG data.
 */
static void jpeg_encoder_sensor_to_memory()
{
	LOG_INFO(LOG_MOD_GENERIC, "JPEG Encoder (sensor --> memory) task started\n");

	st_image_sense_fvf_count fvf;
	int8_t is_dma = false;
    bool is_pgm = false;
	uint32_t image, rc;

	g_irq_mutex = xSemaphoreCreateBinaryStatic(&g_irq_mutex_buf);
    g_cdc_1_irq_mutex = xSemaphoreCreateBinaryStatic(&g_cdc_1_irq_mutex_buf);

	usb_cdc *p_cdc_dev = usb_cdc_get_device(USB_CDC_PORT);
    usb_cdc_on_event(p_cdc_dev, usb_cdc_1_event_callback);

    /* Waiting to connect with the USB CDC. Waits until 10 seconds */

    io_exp_configs exp_cfg = {0};
    exp_cfg.i2c_instance = board_get_i2c_instance();
    exp_cfg.expander_type = PI4IOE5V6416;
    exp_cfg.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;
    exp_cfg.value = 1;
#if CONFIG_BOARD_SR110_RDK
    exp_cfg.gpio_id = 0;
    exp_cfg.port = 1;
    io_exp_gpio_out_set(&exp_cfg); // 3.3v en pin from expander
    exp_cfg.gpio_id = 5;
    io_exp_gpio_out_set(&exp_cfg); // shutdown pin from expander
#else
    exp_cfg.gpio_id = 0;
    exp_cfg.port = 0;
    io_exp_gpio_out_set(&exp_cfg);
    exp_cfg.gpio_id = 1;
    io_exp_gpio_out_set(&exp_cfg);
#endif
	vTaskDelay(100);

	// Configure image sensor
	rc = sensor_init_control(0, ps5416_p_sensor_e);
	if (rc != SENSOR_SUCCESS)
	{
		LOG_ERROR(LOG_MOD_SENSOR, "%s: sensor_init_control failed.\n",  __func__);
		return;
	}
	vTaskDelay(500);

	rc = start_lp_sense_df_iif_to_jpeg(&image, is_pgm);
	if (rc != LP_SENSE_RC_OK)
	{
		LOG_ERROR(LOG_MOD_LP_SENSE, "start_lp_sense_df_sensor_to_memory_G3 failed.\n");
		vTaskDelay(100);
		return;
	}
	vTaskDelay(500);
    
    LOG_ERROR(LOG_MOD_LP_SENSE, "Jpeg Preroll start address:%x \n", image);
	
	LOG_DEBUG(LOG_MOD_GENERIC, "Connecting_with_the_cdc\n");
	LOG_DEBUG(LOG_MOD_GENERIC, "Started sending the JPEG preroll frames\n");
	// Waiting to connect with the USB CDC. Waits until 2 seconds.
	if (xSemaphoreTake(g_cdc_1_irq_mutex, USB_CONNECT_TIMEOUT / portTICK_PERIOD_MS) != pdPASS)	// Wait until camera frame is ready
	{
		LOG_ERROR(LOG_MOD_GENERIC, "Failed to connect with the USB CDC\r\n");
	}

	while (1)
	{
		uint32_t reg_val = 0;
		uint32_t lps_status = 0;
		uint32_t curr_index;
		uint32_t max_frames = FMIN0_SUB_BUFF_COUNT;
		uint32_t prev_index;
		img_sense_fvf_count(&fvf);
		LOG_DEBUG(LOG_MOD_GENERIC, "LP Sense - frame_id: %d  processed_frame_id: %d\n", 
									fvf.frame_count ,fvf.processed_frame_count);
		if (fvf.processed_frame_count <= 0) {
			lp_sense_lps_status(&lps_status);
			LOG_ERROR(LOG_MOD_GENERIC, "Error in populating JPEG frame"
						"LpSense Status:%x\n", lps_status);
			vTaskDelay(2000);
		}
		hal_sense_df_fmin0_get_subbuff_index(&curr_index);
		LOG_DEBUG(LOG_MOD_GENERIC, "Fmin0 Preroll SubBuf Index:%d \n", curr_index);
		
		if (curr_index == 0) {
			prev_index = max_frames - 1;
		} else {
			prev_index = curr_index - 1;
		}
		
		uint8_t *jpeg_frame = (uint8_t *)(LPS_MEM_BASE_ADDRESS + PROGRAMMER_MEMORY_SIZE + 
								FRAME_SIZE + (prev_index * JPEG_SIZE) );
		uint8_t *raw_frame 	= (uint8_t *)(LPS_MEM_BASE_ADDRESS + PROGRAMMER_MEMORY_SIZE);
		LOG_INFO(LOG_MOD_GENERIC," Raw Frame Location:%x Jpeg frame location:%x \n",
							raw_frame, jpeg_frame);

		if (usb_cdc_is_online(p_cdc_dev)) {
			LOG_DEBUG(LOG_MOD_GENERIC, "Sending Jpeg frame from address :%x \n", jpeg_frame);
			usb_send_jpeg(p_cdc_dev, jpeg_frame);
		} else {
			LOG_DEBUG(LOG_MOD_GENERIC, "USB CDC is not available \n");	
		}
		vTaskDelay(3100);

		g_lps_status &= (~JPEG_DONE_STATUS_MASK);
	}
}




/**
 * \brief   Main function for the Jpeg sample application
 * \return  None
 */
void jpeg_sample_app_main(void)
{
    jpeg_encoder_sensor_to_memory();    
}
