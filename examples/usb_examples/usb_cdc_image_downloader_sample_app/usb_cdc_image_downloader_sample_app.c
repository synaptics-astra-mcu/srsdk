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
 * @file usb_cdc_image_downloader_sample_app.c
 *
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <string.h>
#include "logger.h"

#include "Driver_Common.h"									// from CMSIS pack
#include "dev_common.h"										// taken from Synopsys embarc_osp
#include "timer.h"

#include "usb.h"
#include <usb_dev.h>
#include <usb_cdc.h>
#include "common/tusb_common.h"


//**************************** Macro definitions *******************************
#define USB_CDC_IMAGE_DOWNLOADER_SAMPLE_APP_STACK_SIZE    (10*configMINIMAL_STACK_SIZE)
#define USB_CDC_IMAGE_DOWNLOADER_SAMPLE_APP_TASK_PRIORITY    5
#define USB_CDC_IMAGE_DOWNLOADER_SAMPLE_APP_INPUT_PORT_ITF 1

//************************ Local Variable Definitions **************************
StackType_t  usb_cdc_image_downloader_sample_app_stack[USB_CDC_IMAGE_DOWNLOADER_SAMPLE_APP_STACK_SIZE];
StaticTask_t usb_cdc_image_downloader_sample_app_taskdef;


#define INPUT_IMAGE_WIDTH 320
#define INPUT_IMAGE_HEIGHT 320
#define INPUT_IMAGE_SIZE INPUT_IMAGE_HEIGHT * INPUT_IMAGE_WIDTH

__attribute__((section("imgproc_frame_dest"))) uint8_t image_buffer[INPUT_IMAGE_SIZE];

///////////////////////////////////////////////////////////////////////////////////////////

static bool checksum_compare(uint64_t checksum, uint8_t* buf, uint32_t length)
{
    uint64_t cur_checksum = 0;

    for (int index = 0; index < length; index += 2)
    {
        cur_checksum += *((uint16_t *)(&buf[index]));

        buf[index] = buf[index] - 128;
        buf[index+1] = buf[index+1] - 128;
    }

    if (cur_checksum != checksum)
    {
    	LOG_ERROR(LOG_MOD_USB, "ERROR!!! Checksum Mismatch Got: 0x%08X, Expected 0x%08X\n\r", cur_checksum, checksum);
        return false;
    }

    return true;
}


static uint16_t detect_header_and_checksum(int cur_char, uint16_t state, uint16_t* x_res, uint16_t* y_res, uint16_t* image_type, uint64_t* checksum, uint32_t len)
{
    switch(state)
    {
        case 0:
            if (cur_char == 0x5A)
                return 1;
            else
            	return 0;
        case 1:
            if (cur_char == 0x6B)
                return 2;
            else if(cur_char == 0x5A)
                return 1;
            else
                return 0;
        case 2:
            if (cur_char == 0x7C)
                return 3;
            else if(cur_char == 0x5A)
                return 1;
            else
                return 0;
        case 3:
            if (cur_char == 0x8D)
                return 4;
            else if(cur_char == 0x5A)
                return 1;
            else
                return 0;
        case 4:
            *x_res = (uint8_t)(cur_char & 0xFF);
            return 5;
        case 5:
            *x_res = (uint16_t)(((uint16_t)cur_char << 8) & 0xFF00) | (uint16_t)(*x_res);
            return 6;
        case 6:
            *y_res = (uint8_t)(cur_char & 0xFF);
            return 7;
        case 7:
            *y_res = (uint16_t)(((uint16_t)cur_char << 8) & 0xFF00) | (uint16_t)(*y_res);
            return 8;
        case 8:
            *image_type = (uint8_t)(cur_char & 0xFF);
            return 9;
        case 9:
            *image_type = (uint16_t)(((uint16_t)cur_char << 8) & 0xFF00) | (uint16_t)(*image_type);
            LOG_INFO(LOG_MOD_USB, "IMAGE Start Pattern found. Res [%dx%d], Type=0x%04X\n\r",
                    (int)(*x_res), (int)(*y_res), (int)(*image_type));

            if(((uint32_t)(*x_res) * (uint32_t)(*y_res)) != len)
            {
            	LOG_ERROR(LOG_MOD_USB, "ERROR!!! Resolution does not match Res [%dx%d] != %d\n\r",
                    (int)(*x_res), (int)(*y_res),(int)len);
                return false;
            }
            return 10;
        case 10:
            *checksum = (uint8_t)(cur_char & 0xFF);
            return 11;
        case 11:
            *checksum = (uint64_t)(((uint64_t)cur_char << 8) & 0xFF00) | (uint64_t)(*checksum);
            return 12;
        case 12:
            *checksum = (uint64_t)(((uint64_t)cur_char << 16) & 0xFF0000) | (uint64_t)(*checksum);
            return 13;
        case 13:
            *checksum = (uint64_t)(((uint64_t)cur_char << 24) & 0xFF000000) | (uint64_t)(*checksum);
            return 14;
        case 14:
            *checksum = (uint64_t)(((uint64_t)cur_char << 32) & 0xFF00000000) | (uint64_t)(*checksum);
            return 15;
        case 15:
            *checksum = (uint64_t)(((uint64_t)cur_char << 40) & 0xFF0000000000) | (uint64_t)(*checksum);
            return 16;
        case 16:
            *checksum = (uint64_t)(((uint64_t)cur_char << 48) & 0xFF000000000000) | (uint64_t)(*checksum);
            return 17;
        case 17:
            *checksum = (uint64_t)(((uint64_t)cur_char << 56)  & 0xFF00000000000000) | (uint64_t)(*checksum);
            return 18;

    }
 return 0;
}

static bool download_image_with_checksum(usb_cdc * p_cdc_dev, uint8_t* buf, uint32_t length, uint32_t timeout_ms)
{

  bool downloadAbort = false;
  uint16_t pattern_start = 0;
  bool pattern_found = false;
  uint16_t x_res, y_res, image_type;
  uint64_t checksum = 0;
  char buf_out[64];
  size_t sent, recv;
  size_t img_recv = 0;
  uint8_t cur_char;
  size_t count = 0;
  size_t cur_chunk_size = 0;
  size_t max_recv_size = 512;

  uint32_t syscount_low_start, syscount_high_start;
  uint32_t syscount_low_cur, syscount_high_cur;
  uint32_t timeout_in_ticks = timeout_ms / portTICK_PERIOD_MS;
  uint32_t cur_timeout = timeout_in_ticks;
  snprintf(buf_out, sizeof(buf_out), "IMAGE_DOWNLOAD_WINDOW_OPEN  .\n\r");
  sent = usb_cdc_write_string(p_cdc_dev, buf_out);
  int stall_detect = 0;

  LOG_INFO(LOG_MOD_USB, "Starting Image Download window\n");
  if (sent < strlen(buf_out)) {
	  LOG_ERROR(LOG_MOD_USB, "Size mismatch during write\n");
  }

  timer_get_system_count(&syscount_low_start, &syscount_high_start);
  syscount_high_cur = syscount_high_start;
  while(1) {
	  timer_get_system_count(&syscount_low_cur, &syscount_high_cur);

  	if ((syscount_high_cur - syscount_high_start) > timeout_in_ticks) {
  	   snprintf(buf_out, sizeof(buf_out), "Timeout: IMAGE_DOWNLOAD_WINDOW_CLOSED.\n\r");
  	   sent = usb_cdc_write_string(p_cdc_dev, buf_out);
  	   if (sent < strlen(buf_out)) {
  		 LOG_ERROR(LOG_MOD_USB, "Size mismatch during write\n");
  	   }
  	   LOG_INFO(LOG_MOD_USB, "Timeout: IMAGE_DOWNLOAD_WINDOW_CLOSED.\n\r");
       downloadAbort = true;
	} else {
		cur_timeout = timeout_in_ticks - (syscount_high_cur - syscount_high_start);
	}

  	if(downloadAbort) {
      LOG_INFO(LOG_MOD_USB, "Aborting, Received %d bytes\n\r", (int)count);
      return false;
    }

    if ( !usb_cdc_is_online(p_cdc_dev) ) {
    	vTaskDelay(1000);
    	continue;
    }

    if (!pattern_found) {
      recv = usb_cdc_read_bytes_blocking(p_cdc_dev, &cur_char, 1, 1000);
      if (recv < 1) {
    	  stall_detect++;
    	  if (stall_detect >= 2)
    		  downloadAbort = true;
    	  continue;
      }
      stall_detect = 0;
      count ++;

      pattern_start = detect_header_and_checksum(cur_char, pattern_start, &x_res, &y_res, &image_type, &checksum, length);
      if (pattern_start == 18)
          pattern_found = true;

      continue;
    } else {

    	if (length - img_recv > max_recv_size)
    		cur_chunk_size = max_recv_size;
    	else
    		cur_chunk_size = length - img_recv;

    	//LOG_INFO(LOG_MOD_USB, "IMAGE_DOWNLOAD_IN_PROCESS. Reading %d bytes\n\r", (int)cur_chunk_size);
    	recv = usb_cdc_read_bytes_blocking(p_cdc_dev, buf + img_recv, cur_chunk_size, 1000/*cur_timeout * portTICK_PERIOD_MS*/);
    	if (recv > 0) {
    		//LOG_INFO(LOG_MOD_USB, "IMAGE_DOWNLOAD_IN_PROCESS. Received %d bytes\n\r", (int)recv);
    		img_recv += recv;
    		count += recv;
    		stall_detect = 0;

    	} else {
    		stall_detect++;
      	    if (stall_detect >= 10)
      		  downloadAbort = true;

    	}
    }

    if(img_recv >= length) {
   	   snprintf(buf_out, sizeof(buf_out), "IMAGE_DOWNLOAD_FINISHED. Received %d bytes\n\r", (int)length);
   	   sent = usb_cdc_write_string(p_cdc_dev, buf_out);
   	   if (sent < strlen(buf_out)) {
   		 LOG_ERROR(LOG_MOD_USB, "Size mismatch during write\n");
   	   }

   	    LOG_INFO(LOG_MOD_USB, "IMAGE_DOWNLOAD_FINISHED. Received %d bytes\n\r", (int)length);
    	return checksum_compare(checksum, buf, length);
    }

        LOG_INFO(LOG_MOD_USB, "IMAGE_DOWNLOAD_IN_PROCESS. Received %d bytes\n\r", (int)img_recv);

  }

  return false;
}


static void send_image(usb_cdc * p_cdc_dev, uint8_t *image_buf, uint32_t image_w, uint32_t image_h)
{
    static char void_metadata[] = "BoundingBox 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0 END";
    uint32_t sizes;
    size_t sent;

	sent = usb_cdc_write_string(p_cdc_dev, "[$MAGIC~IMAGE!$]");

	if (sent < strlen("[$MAGIC~IMAGE!$]")) {
		LOG_ERROR(LOG_MOD_USB, "Size mismatch during write\n");
	}

	sizes = (uint32_t)image_w | ((uint32_t)image_h) << 16;

	sent = usb_cdc_write_uint32_be(p_cdc_dev, sizes);

	if (sent != 4) {
		LOG_ERROR(LOG_MOD_USB, "Size mismatch during write\n");
	}
	sent = usb_cdc_write_bytes(p_cdc_dev, image_buf, image_w * image_h);
	if (sent != image_w * image_h) {
		LOG_ERROR(LOG_MOD_USB, "Send size mismatch %ul bytes instead of %ul\n", sent, image_w*image_h);
    }
    usb_cdc_write_string(p_cdc_dev, (const char*)void_metadata);
}


static void usb_cdc_image_downloader_sample_app_task(void* params)
{
  LOG_INFO(LOG_MOD_USB, "Usb CDC Image Downloader Test Task Enter\n");

  usb_cdc *p_cdc_dev  = (usb_cdc *)params;
  bool res;

  // RTOS forever loop
  while (1)
  {
	  if ( !usb_cdc_is_online(p_cdc_dev) ) {
		  vTaskDelay(1000);
    	  continue;
      }
	  res = download_image_with_checksum(p_cdc_dev, image_buffer, INPUT_IMAGE_SIZE, 100);
	  if (res) {
		  send_image(p_cdc_dev, image_buffer, INPUT_IMAGE_WIDTH, INPUT_IMAGE_HEIGHT);
	  }
  }

  vTaskDelete(NULL);

}




static void usb_cdc_event_callback(void* arg, sys_event_base_t event_base, int32_t event_id, void* event_data)
{
#if	USB_CDC_IMAGE_DOWNLOADER_SAMPLE_APP_INPUT_PORT_ITF == 0
	if(event_base == USB_CDC_0_EVENTS) {
#else
	if(event_base == USB_CDC_1_EVENTS) {
#endif
		usb_cdc_event_data_t * data = (usb_cdc_event_data_t*)event_data;

		switch (event_id){
		  case USB_CDC_CONNECTED_EVENT:
			  LOG_INFO(LOG_MOD_USB, "USB CDC RX SAMPLE_APP: CDC CONNECTED\n");
			break;
		  case USB_CDC_DISCONNECTED_EVENT:
			  LOG_INFO(LOG_MOD_USB, "USB CDC RX SAMPLE_APP:CDC DISCONNECTED\n");
			break;
		  case USB_CDC_LINE_STATE_EVENT:
			  LOG_INFO(LOG_MOD_USB, "USB CDC RX SAMPLE_APP: CDC LINE STATE: dtr: %u, rts: %u\n", data->line_state.dtr, data->line_state.rts);
			break;
		  case USB_CDC_LINE_CODING_EVENT:
			  LOG_INFO(LOG_MOD_USB, "USB CDC RX SAMPLE_APP: CDC LINE CODING: bit_rate: %u, data_bits: %u, stop_bits: %u, parity: %u\n", data->line_coding.bit_rate, data->line_coding.data_bits, data->line_coding.stop_bits, data->line_coding.parity);
			break;

		  default:
			break;
		}
  }
}



void usb_cdc_image_downloader_sample_app(void)
{

	usb_cdc * p_cdc_dev  = usb_cdc_get_device(USB_CDC_IMAGE_DOWNLOADER_SAMPLE_APP_INPUT_PORT_ITF);

	if (!p_cdc_dev) {
		LOG_ERROR(LOG_MOD_USB, "No input USB CDC devices\n");
		return;
	}

	usb_cdc_on_event(p_cdc_dev, usb_cdc_event_callback);

	xTaskCreateStatic(usb_cdc_image_downloader_sample_app_task, "usb_cdc_image_downloader_sample_app_task", USB_CDC_IMAGE_DOWNLOADER_SAMPLE_APP_STACK_SIZE, (void *)(p_cdc_dev), USB_CDC_IMAGE_DOWNLOADER_SAMPLE_APP_TASK_PRIORITY, usb_cdc_image_downloader_sample_app_stack, &usb_cdc_image_downloader_sample_app_taskdef);

}
