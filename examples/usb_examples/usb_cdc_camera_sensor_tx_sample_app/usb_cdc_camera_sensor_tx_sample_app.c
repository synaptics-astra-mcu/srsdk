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
 * @file usb_cdc_camera_sensor_tx_sample_app.c
 *
 * @brief	This file contains functions to unit sample_app the USB driver
 *
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include "logger.h"

#include "Driver_Common.h"									// from CMSIS pack
#include "dev_common.h"										// taken from Synopsys embarc_osp
#include "logger.h"

#include "usb.h"
#include <usb_dev.h>
#include <usb_cdc.h>
#include "common/tusb_common.h"

#include "imgproc_wrapper.h"
#include "pinmux.h"
#include "img_sensor_common.h"
#include "io_expander.h"


//**************************** Macro definitions *******************************
#define USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_STACK_SIZE      (10 * configMINIMAL_STACK_SIZE)
#define USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_TASK_PRIORITY    5
#define USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_PORT_ITF         1



//************************ Local Variable Definitions **************************
StackType_t  usb_cdc_camera_sensor_tx_sample_app_stack[USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_STACK_SIZE];
StaticTask_t usb_cdc_camera_sensor_tx_sample_app_taskdef;

#if !USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_USE_BUSY_WAIT
static SemaphoreHandle_t 	g_irq_mutex;
static StaticSemaphore_t    g_irq_mutex_buf;  // static allocation for the mutex
#else
volatile static uint32_t g_eof_received_interrupts_cs_sample_app = 0;
#endif


#define USB_CDC_CAMERA_SENSOR_OV02C10  	1
#define USB_CDC_CAMERA_SENSOR_OV08X40  	0			//ov08x40
#define USB_CDC_CAMERA_SENSOR_OV05647  	0			//ov05647
#define USB_CDC_CAMERA_SENSOR_OS02H10  	0

#define USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_DISPLAY_IMG_STATUS 0

#define USB_CDC_CAMERA_SESNOR_TX_SAMPLE_APP_SEND_METADATA      1
#define USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_TIMEOUT            2000

#if USB_CDC_CAMERA_SENSOR_OV05647
	#define FRAME_WIDTH    480
	#define FRAME_HEIGHT   270
#elif USB_CDC_CAMERA_SENSOR_OV08X40
	#define FRAME_WIDTH    480
	#define FRAME_HEIGHT   270
#else
	#define FRAME_WIDTH    480
	#define FRAME_HEIGHT   270

#endif

#define FRAM_SIZE_LOOP (FRAME_WIDTH * FRAME_HEIGHT)

static unsigned  char volatile frame_dest[FRAM_SIZE_LOOP] __attribute__((section("imgproc_frame_dest")));

///////////////////////////////////////////////////////////////////////////////////////////

static void usb_cdc_event_callback(void* arg, sys_event_base_t event_base, int32_t event_id, void* event_data)
{
#if	USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_PORT_ITF == 0
	if(event_base == USB_CDC_0_EVENTS) {
#else
	if(event_base == USB_CDC_1_EVENTS) {
#endif
		usb_cdc_event_data_t * data = (usb_cdc_event_data_t*)event_data;

		switch (event_id){
		  case USB_CDC_CONNECTED_EVENT:
			  LOG_INFO(LOG_MOD_USB, "USB TX SAMPLE_APP: CDC CONNECTED\n");
			break;
		  case USB_CDC_DISCONNECTED_EVENT:
			  LOG_INFO(LOG_MOD_USB, "USB TX SAMPLE_APP:CDC DISCONNECTED\n");
			break;
		  case USB_CDC_LINE_STATE_EVENT:
			  LOG_INFO(LOG_MOD_USB, "USB TX SAMPLE_APP: CDC LINE STATE: dtr: %u, rts: %u\n", data->line_state.dtr, data->line_state.rts);
			break;
		  case USB_CDC_LINE_CODING_EVENT:
			  LOG_INFO(LOG_MOD_USB, "USB TX SAMPLE_APP: CDC LINE CODING: bit_rate: %u, data_bits: %u, stop_bits: %u, parity: %u\n", data->line_coding.bit_rate, data->line_coding.data_bits, data->line_coding.stop_bits, data->line_coding.parity);
			break;
		  default:
			break;
		}
  }
}

#if	USB_CDC_CAMERA_SESNOR_TX_SAMPLE_APP_SEND_METADATA
static char void_metadata[] = "BoundingBox 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0 END";
#endif

static void send_image(usb_cdc * p_cdc_dev,uint8_t *image_buf, uint32_t image_w, uint32_t image_h)
{
	static int current_image = 0;
    uint32_t sizes;
    size_t sent;

//    LOG_INFO(LOG_MOD_CSI, "Frame #%d is ready, sending out...\n", current_image);
	usb_cdc_write_string(p_cdc_dev, "[$MAGIC~IMAGE~INT8!$]");

	sizes = (uint32_t)image_w | ((uint32_t)image_h) << 16;

	sent = usb_cdc_write_uint32_be(p_cdc_dev, sizes);

	sent = usb_cdc_write_bytes(p_cdc_dev, image_buf, image_w * image_h);

	if (sent != image_w * image_h) {
		LOG_ERROR(LOG_MOD_CSI, "Send size mismatch %ul bytes instead of %ul\n", sent, image_w*image_h);
    }
#if	USB_CDC_CAMERA_SESNOR_TX_SAMPLE_APP_SEND_METADATA
	usb_cdc_write_string(p_cdc_dev, (const char*)void_metadata);
#endif

	current_image++;
}

static unsigned  char volatile *get_image_process_frame_buffer()
{
    return frame_dest;
}

static void get_image_process_frame_buffer_dimension(uint32_t *image_w, uint32_t *image_h)
{
    *image_h = FRAME_HEIGHT;
    *image_w = FRAME_WIDTH;
}


static uint32_t image_process_config_start_receive(uint8_t *handle_rx, frame_ready_cb_f ready_cb)
{
	// ************ Config RX
	image_proc_configure_t config_rx;

	memset(&config_rx, 0, sizeof(config_rx));

	// IMGP SETPARAM
	config_rx.image_prop.timing = 0;        // CAMERA_TIMING = 0, CONTROLLER_TIMING = 1
	config_rx.image_prop.interface = 0;     // 0 - 48-bit interface, 1 - 16-bit interface
	config_rx.image_prop.virt_ch = 0;       // virtual channel  - 3
	config_rx.image_prop.auto_flush = 1;    // auto flush


#if USB_CDC_CAMERA_SENSOR_OV02C10

	// IMGP SETINFO OV2
	config_rx.image_prop.fmt = COLOR_FMT_BAYER8; //COLOR_FMT_BAYER8;
	config_rx.image_prop.width = 480;		// hres
	config_rx.image_prop.height = 270;		// vres
	config_rx.image_prop.lanes = 1;
	config_rx.image_prop.dphy_freq = 160000;

#elif USB_CDC_CAMERA_SENSOR_OV08X40
	config_rx.image_prop.fmt = COLOR_FMT_BAYER8; //COLOR_FMT_BAYER8;
	config_rx.image_prop.width = FRAME_WIDTH;		// hres
	config_rx.image_prop.height = FRAME_HEIGHT;		// vres
	config_rx.image_prop.lanes = 2;
	config_rx.image_prop.dphy_freq = 140000;

#elif USB_CDC_CAMERA_SENSOR_OV05647
		// IMGP SETINFO OV05647_Sensor_640x480
		config_rx.image_prop.fmt = COLOR_FMT_BAYER10; //COLOR_FMT_BAYER8;
		config_rx.image_prop.width = FRAME_WIDTH;		// hres
		config_rx.image_prop.height = FRAME_HEIGHT;		// vres
		config_rx.image_prop.lanes = 2;
		config_rx.image_prop.dphy_freq = 280000;
#elif USB_CDC_CAMERA_SENSOR_OS02H10
		config_rx.image_prop.fmt = COLOR_FMT_BAYER10; //COLOR_FMT_BAYER8;
		config_rx.image_prop.width = 640;		// hres
		config_rx.image_prop.height = 480;		// vres
		config_rx.image_prop.lanes = 2;
		config_rx.image_prop.dphy_freq = 282000;
#else
#error "Unknown sensor"
#endif
	//Configure Capture frame: [skip_frame] [capture_mode 0:continuous 1:single_hw 2:single_sw 3:n_hw 4:n_sw] [capture_interval]
	config_rx.capture_behave.skip_frame_num = 0 ;
	config_rx.capture_behave.capture_frame_mode = SINGLE_CAPTURE_HW; // CONTINUOUS_CAPTURE_SW; // NTH_CAPTURE_HW;
	config_rx.capture_behave.capture_frame_interval = 0 ;
	config_rx.capture_behave.hblank =  0  ;


	// clear destination buffer
	memset((void *)frame_dest, 0x0, FRAM_SIZE_LOOP);

	// HOST0 to DHUB
	// IMGP SETUP_PL 0 1 -- source=0   sink=1
	if (image_proc_datapath_select(handle_rx, IMG_PROC_PATH_CSI2HOST1_TO_DH, (uint32_t)frame_dest, FRAM_SIZE_LOOP, &config_rx ) != IMAGE_PROC_RC_OK)
		return -1;

	// IMGP START
	if(image_proc_start_capture(*handle_rx, ready_cb) != IMAGE_PROC_RC_OK )
		return -1;

	return 0;
}

#if USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_USE_BUSY_WAIT

void usb_cdc_cs_sample_app_eof_interrupt_cb(uint32_t status)
{
    g_eof_received_interrupts_cs_sample_app++;
}


#else

static void usb_cdc_cs_sample_app_eof_interrupt_cb(uint32_t status)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if(xPortIsInsideInterrupt()) {
        xSemaphoreGiveFromISR(g_irq_mutex, &xHigherPriorityTaskWoken);
	}
	else {
        xSemaphoreGive(g_irq_mutex);
    }
}

#endif

static void usb_cdc_camera_sensor_tx_sample_app_task(void* param)
{
	LOG_INFO(LOG_MOD_CSI, "USB CDC Camera Sensor Tx Test Task Enter\n");

	usb_cdc * p_cdc_dev  = (usb_cdc *)param;
	uint32_t image_w;
	uint32_t image_h;
	uint32_t rc;
	unsigned  char volatile *frame_dest;

#if USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_USE_BUSY_WAIT
	volatile uint32_t n_eof_handled_interrupts = 0;
 	 int eof_stuck_count = 0;
#endif

 	 frame_dest = get_image_process_frame_buffer();

  if (!frame_dest) {

  }
  get_image_process_frame_buffer_dimension(&image_w, &image_h);

  vTaskDelay(100);

  i2c_expander_configs i2c_exp_cfg={0};
  i2c_exp_cfg.value = 1;
#if CONFIG_BOARD_SR110_RDK
  i2c_exp_cfg.gpio_id = 0;
  i2c_exp_cfg.port = 1;
  i2c_exp_gpio_output_set(&i2c_exp_cfg); // 3.3v en pin from expander
  i2c_exp_cfg.gpio_id = 5;
  i2c_exp_gpio_output_set(&i2c_exp_cfg); // shutdown pin from expander
#else
  // Sensor shutdown via expander GPIO
  i2c_exp_cfg.gpio_id = 0;
  i2c_exp_gpio_output_set(&i2c_exp_cfg);
  i2c_exp_cfg.gpio_id = 1;
  i2c_exp_gpio_output_set(&i2c_exp_cfg);
#endif

  vTaskDelay(100);

  // configure sensor
#if  USB_CDC_CAMERA_SENSOR_OV02C10
  	rc = sensor_init_control(0, ov02c10_sensor_e);
#elif USB_CDC_CAMERA_SENSOR_OV08X40
	rc = sensor_init_control(0, ov08x40_sensor_e);
#elif USB_CDC_CAMERA_SENSOR_OV05647
	rc = sensor_init_control(0, ov05647_sensor_e);
#elif USB_CDC_CAMERA_SENSOR_OS02H10
	rc = sensor_init_control(0, os02h10_sensor_e);
#else
#error "Unknown sensor"
#endif

	if (rc != SENSOR_SUCCESS)
	{
		LOG_ERROR(LOG_MOD_SENSOR, "%s: sensor_init_control failed!!!\n",  __func__);
		vTaskDelay(100);
		while(1);
	}

  vTaskDelay(100);
  uint8_t handle_rx = -1;
  LOG_INFO(LOG_MOD_CSI, "Task image_process\n");

  image_process_config_start_receive(&handle_rx, usb_cdc_cs_sample_app_eof_interrupt_cb);
  vTaskDelay(1000);
  usb_cdc_performance_mode_t org_usb_perf_mode = usb_cdc_get_performance_mode();
  usb_cdc_set_performance_mode(USB_CDC_PERFORMANCE_MODE_DEV_WRITE_HIGH);

  while(1)
  {
#if USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_USE_BUSY_WAIT
	  n_eof_handled_interrupts = g_eof_received_interrupts_cs_sample_app;
#endif

	  image_proc_trigger_capture(handle_rx);

#if USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_USE_BUSY_WAIT
	  eof_stuck_count = 0;

	  while(n_eof_handled_interrupts == g_eof_received_interrupts_cs_sample_app) {

#if USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_DISPLAY_IMG_STATUS
    	image_proc_status(handle_rx);
#endif
        vTaskDelay(10);
        eof_stuck_count++;
        if (eof_stuck_count == 80) {
        	LOG_INFO(LOG_MOD_CSI, "EOF IS STUCK\r\n");
        	break;
        }
	  }

	  if (eof_stuck_count == 80) {
    	  continue;
      }
#else
      if(xSemaphoreTake(g_irq_mutex, USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_TIMEOUT / portTICK_PERIOD_MS) != pdPASS) {
          LOG_INFO(LOG_MOD_CSI, "EOF IS STUCK\r\n");
          continue;
      }
#endif
      // detected
      // start trigger
#if USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_DISPLAY_IMG_STATUS
      image_proc_status(handle_rx);
#endif
      if (usb_cdc_is_online(p_cdc_dev)) {
    	  send_image(p_cdc_dev, (uint8_t *)frame_dest, image_w, image_h);
	  }

  }

  if(image_proc_stop_capture(handle_rx) != IMAGE_PROC_RC_OK )
    LOG_ERROR(LOG_MOD_CSI, "image_proc_stop_capture error \n");

  if(image_proc_datapath_release(handle_rx)  != IMAGE_PROC_RC_OK )
    LOG_ERROR(LOG_MOD_CSI, "image_proc_datapath_release error \n");

  usb_cdc_set_performance_mode(org_usb_perf_mode);

  vTaskDelete(NULL);
}

void usb_cdc_camera_sensor_tx_sample_app(void)
{
	usb_cdc * p_cdc_dev  = usb_cdc_get_device(USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_PORT_ITF);

	if (!p_cdc_dev) {
		LOG_ERROR(LOG_MOD_USB, "No USB CDC devices\n");
		return;
	}

#if !USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_USE_BUSY_WAIT
	// create the semaphore and take
	g_irq_mutex = xSemaphoreCreateBinaryStatic(&g_irq_mutex_buf);
#endif

	usb_cdc_on_event(p_cdc_dev, usb_cdc_event_callback);
    vTaskDelay(5000);

    xTaskCreateStatic(usb_cdc_camera_sensor_tx_sample_app_task,
			          "usb_cdc_camera_sample_app_tx_sample_app_task",
					  USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_STACK_SIZE,
					  (void *)p_cdc_dev,
					  USB_CDC_CAMERA_SENSOR_TX_SAMPLE_APP_TASK_PRIORITY,
					  usb_cdc_camera_sensor_tx_sample_app_stack,
					  &usb_cdc_camera_sensor_tx_sample_app_taskdef);
}
