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
 * @file 	host_api.h
 *
 * @brief 	host-sr100 API declarations
 *
 * @details This file contains service list, error list and function declaration
 * 			of the host API
 */

#ifndef _HOST_API_H_
#define _HOST_API_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

// Utility includes
#include <stdbool.h>
#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif //CONFIG_MODULE_UART_ENABLED
#if CONFIG_MODULE_I2C_ENABLED
#include "i2c.h"
#endif //CONFIG_MODULE_I2C_ENABLED
#if CONFIG_MODULE_LOGGER_ENABLED
#include "logger.h"
#endif //CONFIG_MODULE_LOGGER_ENABLED
#if CONFIG_MODULE_GPIO_ENABLED
#include "gpio.h"
#endif //CONFIG_MODULE_GPIO_ENABLED
#if CONFIG_MODULE_SPI_ENABLED
#include "spi.h"
#endif //CONFIG_MODULE_SPI_ENABLED
#include "FreeRTOS.h"
#include "queue.h"

// Service includes
#include "service_system.h"
#if CONFIG_MODULE_FLASH_AUX_ENABLED
#include "service_flash_aux.h"
#endif
#if CONFIG_MODULE_FW_UPDATE_ENABLED
#include "service_fw_update.h"
#endif
#if CONFIG_MODULE_TIMERS_ENABLED
#include "service_timer.h"
#endif
#if CONFIG_MODULE_WATCHDOG_ENABLED
#include "service_watchdog.h"
#endif
#if CONFIG_MODULE_LOGGER_ENABLED
#include "service_logger.h"
#endif
#if CONFIG_MODULE_PINMUX_ENABLED
#include "service_pinmux.h"
#endif
#if CONFIG_MODULE_GPIO_ENABLED
#include "service_gpio.h"
#endif
#if CONFIG_MODULE_I2S_ENABLED
#include "service_i2s.h"
#endif
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
#include "service_img_sensor.h"
#endif
#if CONFIG_MODULE_PWR_MNG_ENABLED
  #include "service_pwr_mng.h"
#endif

//**************************** Macro definitions *******************************

#define MAX_REQUEST_BUFFER_SIZE						1000
#define MAX_RESPONSE_BUFFER_SIZE					100

#define EXTERNAL_SERVICE_REGISTRATION				0

/// Fixed services
#define HOST_API_SERVICE_ID_SYSTEM 					0x1
#define HOST_API_SERVICE_ID_LOGGER					0x2
#define HOST_API_SERVICE_ID_FLASH_AUX				0x3
#define HOST_API_SERVICE_ID_TIMER				    0x4
#define HOST_API_SERVICE_ID_WATCHDOG				0x5

#define HOST_API_SERVICE_ID_PINMUX					0x7
#define HOST_API_SERVICE_ID_GPIO					0x8
#define HOST_API_SERVICE_ID_I2S                     0x9
#define HOST_API_SERVICE_ID_IMG_SENSOR              0xA

/// ext service (out of Host API context)
//#define HOST_API_SERVICE_ID_AUDIO_MANAGER			0xA
#define HOST_API_SERVICE_ID_FW_UPDATE				0xB

#if CONFIG_MODULE_PWR_MNG_ENABLED
#define HOST_API_SERVICE_ID_PWR_MNG					0xC
#endif

/// Error types
#define HOST_API_ERROR_CRC							0x1
#define HOST_API_ERROR_SERVICE_ID					0x2
#define HOST_API_ERROR_OPCODE						0x3
#define HOST_API_ERROR_READ_PENDING_MESSAGE			0x4
#define HOST_API_ERROR_FIFO_OVERFLOW				0x5

/// Response types
#define HOST_API_EVENT_NOTIFY						0xA

/// Communication interfaces IDs
#define ACTIVE_INTERFACE_UART						1
#define ACTIVE_INTERFACE_USB						2
#define ACTIVE_INTERFACE_I2C						3
#define ACTIVE_INTERFACE_SPI						4

/// External APIs return codes
#define HOST_API_RC_OK								0
#define HOST_API_RC_ERROR							-1

// h_api_register_service()
#define HOST_API_RC_ALREADY_REGISTERED				-1
#define HOST_API_RC_TOO_MANY_SERVICES				-2

// h_api_response_ready()
#define HOST_API_RC_TIMEOUT							-1

// h_api_event_notify()
#define HOST_API_RC_NULL_POINTER					-1
#define HOST_API_RC_BUFFER_LEN_0					-2
#define HOST_API_RC_GPIO_FAILURE					-3
#define HOST_API_RC_TOO_MANY_EVENTS					-4
#define HOST_API_RC_DATA_TOO_LONG					-5
#define HOST_API_RC_SEMAPHORE_TIMEOUT				-6


//*************************** Function Declarations ****************************

void vTaskHostAPI();


//******************************* External APIs ********************************

int32_t h_api_register_service(QueueHandle_t* queue, uint32_t service_id);
int32_t h_api_response_ready(int32_t* rc);
int32_t h_api_event_notify(uint8_t* data_buffer, uint16_t buffer_len);
uint32_t h_api_get_active_interface();

// internal opcode export - for the use of system service
void internal_opcode_config_active_interface(uint32_t interface);
void internal_opcode_read_pending_message();
void internal_opcode_toggle_crc();

#ifdef __cplusplus
}
#endif

#endif /// _HOST_API_H_
