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
 * @file usb_cdc_tx_counter_sample_app.c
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
#include "tusb_common.h"


//**************************** Macro definitions *******************************
#define USB_CDC_TX_COUNTER_SAMPLE_APP_STACK_SIZE    (10*configMINIMAL_STACK_SIZE)
#define USB_CDC_TX_COUNTER_SAMPLE_APP_TASK_PRIORITY    5
#define USB_CDC_TX_COUNTER_SAMPLE_APP_PORT_ITF 1



//************************ Local Variable Definitions **************************
static StackType_t  usb_cdc_tx_counter_sample_app_stack[USB_CDC_TX_COUNTER_SAMPLE_APP_STACK_SIZE];
static StaticTask_t usb_cdc_tx_counter_sample_app_taskdef;



///////////////////////////////////////////////////////////////////////////////////////////

static void usb_cdc_event_callback(void* arg, sys_event_base_t event_base, int32_t event_id, void* event_data)
{
#if	USB_CDC_TX_COUNTER_SAMPLE_APP_PORT_ITF == 0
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

static void usb_cdc_tx_counter_sample_app_task(void* param)
{
  uint32_t counter = 0;
  char buf[64];

  LOG_INFO(LOG_MOD_USB, "Usb CDC Tx Counter Keep Alive Test Task Enter\n");

  usb_cdc * p_cdc_dev  = (usb_cdc *)param;

  // RTOS forever loop
  while (1)
  {
      if (usb_cdc_is_online(p_cdc_dev)) {
			counter++;

			if (! (counter % 100)) {
			  snprintf(buf, sizeof(buf), "Keep Alive: %u\r\n", counter);
    	      usb_cdc_write_string(p_cdc_dev, buf);
    	      LOG_DEBUG(LOG_MOD_USB, "Sent keep alive message: %u\n", counter);
			}
	  }
 	  vTaskDelay(10);
  }

  vTaskDelete(NULL);
}




void usb_cdc_tx_counter_sample_app(void)
{
	usb_cdc * p_cdc_dev  = usb_cdc_get_device(USB_CDC_TX_COUNTER_SAMPLE_APP_PORT_ITF);

	if (!p_cdc_dev) {
		LOG_ERROR(LOG_MOD_USB, "No USB CDC devices\n");
		return;
	}

	usb_cdc_on_event(p_cdc_dev, usb_cdc_event_callback);

	xTaskCreateStatic(usb_cdc_tx_counter_sample_app_task, "usb_cdc_tx_counter_sample_app_task", USB_CDC_TX_COUNTER_SAMPLE_APP_STACK_SIZE, (void *)p_cdc_dev, USB_CDC_TX_COUNTER_SAMPLE_APP_TASK_PRIORITY, usb_cdc_tx_counter_sample_app_stack, &usb_cdc_tx_counter_sample_app_taskdef);

}
