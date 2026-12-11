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
 * @file usb.c
 *
 * @brief This file contains functions that handle instantiation of a UART device
 *
 * @details The SYNA chip contains 2 UART HW modules. The UART driver controls each
 *          module through a dedicated module handle (structure) which is initialized
 *          through instantiation functions in this file.
 */

//****************************** Include files *********************************

#include <string.h>											// for memset
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "syna_device.h"

#include "Driver_Common.h"									// from CMSIS pack
#include "dev_common.h"										// taken from Synopsys embarc_osp
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "logger.h"

#include "usb.h"
#include "usb_phy.h"
#include <usb_dev.h>
#include <usb_cdc.h>
#include <usb_cdc_priv.h>
#include <usb_dev_priv.h>
#include "usb_internal.h"
#include "tinyusb_device.h"
#include "tusb.h"
#if CONFIG_INFRA_DAP_ENABLED
#include "usb_hid.h"
#endif

#include "FreeRTOS.h"
#include "semphr.h"
#include "queue.h"
#include "task.h"
#include "timers.h"
#include "clk.h"


//*************************** Variable Definitions *****************************

/**
 * Local variables
 */
/// Driver version
#define ARM_USB_API_VERSION 1
#define USB_PCGCCTL_STOPPCLK_MASK (1<<0)
#define USB_APP_EVENT_HANDLER_MAX 8

static const ARM_DRIVER_VERSION usb_driver_version =
{
	ARM_USB_API_VERSION,
	ARM_USB_DRV_VERSION
};

/// Driver capabilities


/**
 * Global variables
 */
static usb_device_data_t *p_usb_dev = NULL;

static usb_cdc *p_usb_cdc_0;
static usb_cdc *p_usb_cdc_1;
#if CONFIG_INFRA_DAP_ENABLED
static usb_hid *p_usb_hid_0;
#endif

static int32_t g_usb_module_installed = 0;
static bool g_usb_driver_event_registered = false;

typedef struct {
	usb_app_event_handler_t callback;
	void *arg;
} usb_app_event_handler_entry_t;

static usb_app_event_handler_entry_t g_usb_app_event_handlers[USB_APP_EVENT_HANDLER_MAX];

#if CONFIG_MODULE_USB_USE_INTERNAL_TASK_BUFFERS
	size_t g_usb_event_loop_stack_size = USB_DEFAULT_EVENT_LOOP_STACK_SIZE;
	uint8_t g_usb_event_loop_task_priority = USB_DEFAULT_DEVICE_TASK_PRIORITY;
#else
	extern size_t g_usb_event_loop_stack_size;
	extern uint8_t g_usb_event_loop_task_priority;
#endif


#if configSUPPORT_STATIC_ALLOCATION
// Increase stack size when debug log is enabled
#if CONFIG_MODULE_USB_USE_INTERNAL_TASK_BUFFERS
	StackType_t  g_usb_event_loop_stack[USB_DEFAULT_EVENT_LOOP_STACK_SIZE];
	StaticTask_t g_usb_event_loop_taskdef;
#else
	extern StackType_t g_usb_event_loop_stack[];
	extern StaticTask_t g_usb_event_loop_taskdef;
#endif
#endif



//**************************** Function definitions ****************************
//--------------------------------------------------------------------+
// Main
//--------------------------------------------------------------------+

/**
 * @brief	Blocking read
 * @return	success/failure code
 */
int32_t usb_com_read(int port_id,void* buffer, uint32_t bufsize)
{
#if CONFIG_MODULE_USB_CDC_ENABLED
    return tud_cdc_n_read(port_id, buffer, bufsize);
#else
    (void)port_id;
    (void)buffer;
    (void)bufsize;
    return 0;
#endif
}


/**
 * @brief	Blocking write
 * @return	success/failure code
 */
int32_t usb_com_write(int port_id,void const* buffer, uint32_t bufsize)
{
#if CONFIG_MODULE_USB_CDC_ENABLED
    return tud_cdc_n_write(port_id, buffer, bufsize);
#else
    (void)port_id;
    (void)buffer;
    (void)bufsize;
    return 0;
#endif
}


//--------------------------------------------------------------------+
// USB CDC
//--------------------------------------------------------------------+
/**
 * @brief	set baud rate and enable UART instance
 * @param	none
 * @return	none
 */
__attribute__((unused)) static void usb_enable_device(void)
{

}

/**
 * @brief	clear baud rate and disable UART instance
 * @param	none
 * @return	none
 */
__attribute__((unused)) static void usb_disable_device(void)
{
}


static void usb_event_callback(void* arg, sys_event_base_t event_base, int32_t event_id, void* event_data)
{
	usb_app_event_t app_event = USB_APP_EVENT_MAX;
	usb_app_event_data_t app_event_data = {0};
	usb_event_data_t * data = (usb_event_data_t*)event_data;
    uint32_t val = 0;
    if(event_base == USB_EVENTS){
        switch (event_id){
            case USB_STARTED_EVENT:
            	app_event = USB_APP_EVENT_STARTED;
                break;
            case USB_STOPPED_EVENT:
            	app_event = USB_APP_EVENT_STOPPED;
                break;
            case USB_SUSPEND_EVENT:
            	app_event = USB_APP_EVENT_SUSPEND;
            	if (data != NULL) {
            		app_event_data.suspend.remote_wakeup_en = data->suspend.remote_wakeup_en;
            	}
		val = hw_reg_read(MEMMAP_USB_CTRL_BASE_ADDRESS	+ /*RA_usbPHY_USB_CTRL1*/ 0xe00);
		val |= USB_PCGCCTL_STOPPCLK_MASK;
		hw_reg_write(MEMMAP_USB_CTRL_BASE_ADDRESS  + /*RA_usbPHY_USB_CTRL1*/ 0xe00 , val); // Stop PHY clock
      	        LOG_INFO(LOG_MOD_USB, "USB suspended: remote_wakeup_en: %u\n", app_event_data.suspend.remote_wakeup_en);
                break;
            case USB_RESUME_EVENT:
            	app_event = USB_APP_EVENT_RESUME;
		        val = hw_reg_read(MEMMAP_USB_CTRL_BASE_ADDRESS	+ /*RA_usbPHY_USB_CTRL1*/ 0xe00);
		        val &= ~ USB_PCGCCTL_STOPPCLK_MASK;
		        hw_reg_write(MEMMAP_USB_CTRL_BASE_ADDRESS  + /*RA_usbPHY_USB_CTRL1*/ 0xe00 , val); // Start PHY clock
      	  	LOG_INFO(LOG_MOD_USB, "USB resumed\n");
          	break;

            default:
          	break;
        }
    }

	if (app_event != USB_APP_EVENT_MAX) {
		for (size_t i = 0; i < USB_APP_EVENT_HANDLER_MAX; i++) {
			if (g_usb_app_event_handlers[i].callback != NULL) {
				g_usb_app_event_handlers[i].callback(g_usb_app_event_handlers[i].arg, app_event, &app_event_data);
			}
		}
	}
}


//****************************** API functions *********************************
extern int dwc2_check_if_alive(uint8_t rhport);
/**
 * @brief	See full documentation of usb_all_install() in usb.h
 */

#ifdef SYS_EVENT_LOOP_TASK_STATIC
static int32_t _usb_all_install(size_t usb_event_loop_task_stack_size,
								StackType_t  *x_usb_event_loop_task_stack_buffer,
								StaticTask_t  *x_usb_event_loop_task,
								uint8_t usb_event_loop_task_priority)
#else
static int32_t _usb_all_install(size_t usb_event_loop_task_stack_size,
								uint8_t usb_event_loop_task_priority)
#endif
{
	int32_t ret;
	fw_err_t err;

	if (g_usb_module_installed)
	{
		LOG_INFO(LOG_MOD_USB, "USB Device (DWC) has been already installed\n");
		return ARM_DRIVER_OK;
    }

	usb_soc_init(0, USB_ROLE_DEVICE);

	usb2_phy_status(0);
	bool res = dwc2_check_if_alive(BOARD_TUD_RHPORT);
	if (!res)
	{
		LOG_WARNING(LOG_MOD_USB, "!!!! USB Device (DWC) is not connected, exiting !!!!\n");
		return USB_ERROR_NOT_CONNECTED;
    }

	p_usb_dev =  usbdev_get_device();

#ifdef SYS_EVENT_LOOP_TASK_STATIC
	err = usbdev_init_device_data(p_usb_dev,
								usb_event_loop_task_stack_size,
								x_usb_event_loop_task_stack_buffer,
								x_usb_event_loop_task,
								usb_event_loop_task_priority);
#else
	err = usbdev_init_device_data(p_usb_dev,
								usb_event_loop_task_stack_size,
								usb_event_loop_task_priority);
#endif

	if (err != FW_OK)
		return ARM_DRIVER_ERROR;

	if (!g_usb_driver_event_registered)
	{
		usbdev_on_event(p_usb_dev, usb_event_callback);
		g_usb_driver_event_registered = true;
	}

#if CONFIG_MODULE_USB_CDC_ENABLED
#if CONFIG_USB_CDC0_INSTANCE_ENABLED
	p_usb_cdc_0 = usb_cdc_create(0);
	if (!p_usb_cdc_0)
	{
		LOG_ERROR(LOG_MOD_USB, "Error creating USB CDC 0 device\n");
	}
	usb_cdc_begin(p_usb_cdc_0);
#endif

#if CONFIG_USB_CDC1_INSTANCE_ENABLED
	p_usb_cdc_1 = usb_cdc_create(1);
	if (!p_usb_cdc_1)
	{
		LOG_ERROR(LOG_MOD_USB, "Error creating USB CDC 1 device\n");
	}
	usb_cdc_begin(p_usb_cdc_1);
#endif

	usb_cdc_set_performance_mode(USB_CDC_PERFORMANCE_MODE_NORMAL);
#else
	usbdev_on_event(p_usb_dev, usb_event_callback);
#endif
#if CONFIG_INFRA_DAP_ENABLED
	LOG_INFO(LOG_MOD_USB, "Creating hid device\n");

	p_usb_hid_0 = usb_hid_create(0);
	if (!p_usb_hid_0)
	{
		LOG_ERROR(LOG_MOD_USB, "Error creating USB HID device\n");
		return ARM_DRIVER_ERROR;
	}

	usb_hid_begin(p_usb_hid_0);
#endif

	if (!usbdev_begin(p_usb_dev))
	{
		LOG_ERROR(LOG_MOD_USB, "Error starting USB device\n");
	}

	g_usb_module_installed = 1;
	return ARM_DRIVER_OK;
}


int32_t usb_all_install(void)
{
#if configSUPPORT_STATIC_ALLOCATION
	return _usb_all_install(g_usb_event_loop_stack_size, g_usb_event_loop_stack, &g_usb_event_loop_taskdef, g_usb_event_loop_task_priority);
#else
	return _usb_all_install(g_usb_event_loop_stack_size, g_usb_event_loop_task_priority);
#endif
}

void get_usb_version(void)
{
    LOG_INFO(LOG_MOD_USB, "USB Version: %s\n", CONFIG_TINYUSB_VERSION);
}

bool usb_register_event_handler(usb_app_event_handler_t callback, void *arg)
{
	if (callback == NULL)
	{
		return false;
	}

	taskENTER_CRITICAL();

	for (size_t i = 0; i < USB_APP_EVENT_HANDLER_MAX; i++)
	{
		if (g_usb_app_event_handlers[i].callback == callback &&
		    g_usb_app_event_handlers[i].arg == arg)
		{
			taskEXIT_CRITICAL();
			return true;
		}
	}

	for (size_t i = 0; i < USB_APP_EVENT_HANDLER_MAX; i++)
	{
		if (g_usb_app_event_handlers[i].callback == NULL)
		{
			g_usb_app_event_handlers[i].callback = callback;
			g_usb_app_event_handlers[i].arg = arg;
			taskEXIT_CRITICAL();
			return true;
		}
	}

	taskEXIT_CRITICAL();
	return false;
}

bool usb_unregister_event_handler(usb_app_event_handler_t callback, void *arg)
{
	if (callback == NULL)
	{
		return false;
	}

	taskENTER_CRITICAL();

	for (size_t i = 0; i < USB_APP_EVENT_HANDLER_MAX; i++)
	{
		if (g_usb_app_event_handlers[i].callback == callback &&
		    g_usb_app_event_handlers[i].arg == arg)
		{
			g_usb_app_event_handlers[i].callback = NULL;
			g_usb_app_event_handlers[i].arg = NULL;
			taskEXIT_CRITICAL();
			return true;
		}
	}

	taskEXIT_CRITICAL();
	return false;
}

/**
 * @brief	See full documentation of usb_all_uninstall() in usb.h
 */
int32_t usb_all_uninstall(void)
{
    if (!g_usb_module_installed) {
        return ARM_DRIVER_OK;
    }
    if (tinyusb_stop() != FW_OK) {
        return ARM_DRIVER_ERROR;
    }
 
    if (p_usb_dev) {
        usbdev_end(p_usb_dev);
    }
 
    usb_soc_deinit(0);
 
    g_usb_module_installed = 0;
    return ARM_DRIVER_OK;
}

/**
 * @brief	Get API and driver versions
 *
 * @details	This function returns version information of the driver implementation in \ref ARM_DRIVER_VERSION
 *			- API version is the version of the CMSIS-Driver specification used to implement this driver.
 *			- Driver version is source code version of the actual driver implementation
 *			Can be called at any time
 *
 * @param	none
 * @return	Version details
 */
ARM_DRIVER_VERSION usb_GetVersion(void)
{
	return usb_driver_version;
}
