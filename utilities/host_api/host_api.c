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
 * @file 	host_api.c
 *
 * @brief 	host-sr100 API implementation
 *
 * @details routing task manages requests from host, parses them and then routes them to the relevant service
 */

//****************************** Include files *********************************

#include "host_api.h"
#include "host_api_utils.h"
#include "semphr.h"
#include "dev_common.h"
#include "global_registers.h"
#include "clk.h"
#include "pinmux.h"
#if CONFIG_MODULE_USB_ENABLED
#include "usb.h"
#include "usb_cdc.h"
#endif //CONFIG_MODULE_USB_ENABLED

//**************************** Macro definitions *******************************
#define ONE_BYTE							1
#define NUMBER_OF_SYNC_BYTES				2
#define HEADER_LENGTH_NO_SYNC				6
#define HEADER_LENGTH						sizeof(h_api_header_t)
#define MAX_ACK_BUFFER_SIZE					HEADER_LENGTH
#define MAX_EVENT_BUFFER_SIZE				50
#define MAX_EVENTS							5

#define NO_PAYLOAD							0x0
#define PRINT_HEADER						0x1
#define PRINT_DATA							0x2
#define PRINT_ACK							0x3
#define PRINT_RESPONSE						0x4
#define PRINT_NACK							0x5

#define SEM_TAKE_TICK_WAIT					0
#define RESPONSE_READY_TIMEOUT				100

#define RX_READY_GPIO						38
#define HOST_WAKE_UP_GPIO					39
#define GPIO_HIGH							1
#define GPIO_LOW							0
#define SET_BIT_U64(bit_index) 				(1ULL << (bit_index))	///< Set Nth bit of a 64 bit number to be 1

#define MAX_SERVICES						15
#define NUM_OF_FIXED_SERVICES				3
#define MAX_EXTERNAL_SERVICES				(MAX_SERVICES - NUM_OF_FIXED_SERVICES)
#define SERVICE_MESSAGE_SIZE				4
#define QUEUE_LENGTH						1

#define HEADER_CRC_SHIFT					8

#define HOST_API_NON_BLOCKING_INTERFACE		1
#define HOST_API_BLOCKING_INTERFACE			2

#define USB_CDC_PORT						0
#define USB_CDC_RX_TIMEOUT					1000

#define CRC_POLYNOM							0x1021					// standard CCITT CRC-16

#define PULL_UP								1

#define SPI_TX_TIMEOUT						10000					// 10 sec
#define SPI_RX_TIMEOUT						10000					// 10 sec

#define I2CS_TX_TIMEOUT						1000					// 1 sec


//***************************** Type definitions *******************************

/**
 * @brief Structure contains active communication protocol APIs
 */
typedef struct communication_interface
{
	int32_t active;
	int32_t (*send)     (const void *data, uint32_t num);
	int32_t (*receive)  (      void *data, uint32_t num);
} communication_interface_t;


/**
 * @brief Structure contains all of the metadata of a request from host
 */
typedef struct st_request_metadata
{
	uint8_t		ack;			/// indicates if acknowledge is required
	uint8_t		response;		/// indicates if response is required
	uint8_t 	service_id;		/// describes the service that the request is intended for
	uint8_t		opcode;			/// describes the operation for execution
#if HOST_API_NEW_FORMAT
	uint32_t  	data_length;	/// indicates the request payload size (if any)
#else
	uint16_t  	data_length;	/// indicates the request payload size (if any)
#endif
} request_metadata_t;


/**
 * @brief Structure contains all service IDs and their matching function pointer
 */
static struct handler_entry services[MAX_SERVICES] =
{
	{ HOST_API_SERVICE_ID_SYSTEM,					service_system_handler },
#if CONFIG_MODULE_LOGGER_ENABLED
	{ HOST_API_SERVICE_ID_LOGGER,					service_logger_handler },
#endif
#if CONFIG_MODULE_FLASH_AUX_ENABLED
	{ HOST_API_SERVICE_ID_FLASH_AUX,				service_flash_aux_handler },
#endif
#if CONFIG_MODULE_TIMERS_ENABLED
	{ HOST_API_SERVICE_ID_TIMER,					service_timer_handler },
#endif
#if CONFIG_MODULE_WATCHDOG_ENABLED
	{ HOST_API_SERVICE_ID_WATCHDOG,					service_watchdog_handler },
#endif
#if CONFIG_MODULE_UC_MANAGER_ENABLED
//	{ UC_MANAGER_SERVICE_ID,							<OCCUPIED> },
#endif
#if CONFIG_MODULE_PINMUX_ENABLED
	{ HOST_API_SERVICE_ID_PINMUX,					service_pinmux_handler },
#endif
#if CONFIG_MODULE_GPIO_ENABLED
	{ HOST_API_SERVICE_ID_GPIO,						service_gpio_handler },
#endif
#if CONFIG_MODULE_I2S_ENABLED
	{ HOST_API_SERVICE_ID_I2S,						service_i2s_handler },
#endif
#if CONFIG_MODULE_IMAGE_SENSOR_ENABLED
	{ HOST_API_SERVICE_ID_IMG_SENSOR,				service_img_sensor_handler },
#endif
#if CONFIG_MODULE_PWR_MNG_ENABLED
	{ HOST_API_SERVICE_ID_PWR_MNG,					service_pwr_mng_handler }
#endif
};


/**
 * @brief Structure contains external service ID and its matching freeRTOS queue.
 */
typedef struct queue_entry
{
	uint16_t id;
	QueueHandle_t* queue;
} queue_entry_t;


/**
 * @brief Structure contains external service IDs and their matching freeRTOS queue
 */
static struct queue_entry service_queues[MAX_SERVICES] = {0};
static volatile uint32_t uart_event_flag;
static uart_cb_t fp_event_cb;
static uart_instance_en id;
static volatile uint32_t uart_event_type;

/**
 * @brief Structure contains buffer of a single event
 */
typedef struct event_buffer
{
	uint8_t event_buffer[MAX_EVENT_BUFFER_SIZE];
} event_buffer_t;


/**
 * @brief Structure contains all data and meta-data related to unsolicited events
 */
typedef struct st_event_manager
{
	SemaphoreHandle_t 	event_sem;					/// enables mutual exclusion of num_of_events
	uint8_t				num_of_events;				/// indicates how many events occurred
	uint8_t				read_index;					/// indicates the buffer that should be read (FIFO)
	uint8_t				write_index;				/// indicates the buffer that should be written (FIFO)
	event_buffer_t 		events[MAX_EVENTS];			/// contains the data of each event
} event_manager_t;


//*************************** Variable Definitions *****************************

uint8_t request_buffer[MAX_REQUEST_BUFFER_SIZE];
uint8_t response_buffer[MAX_RESPONSE_BUFFER_SIZE] = {0};
uint8_t ack_buffer[MAX_ACK_BUFFER_SIZE] = {0};
communication_interface_t interface;
static SemaphoreHandle_t tx_rx_cb_semaphore;
static QueueHandle_t* service_queue;
static QueueHandle_t host_api_queue;
event_manager_t event_manager;
#if !HOST_API_NEW_FORMAT
static bool disable_crc = false;
#endif
const char* interfaces[] = {"UART", "USB", "I2C", "SPI"};


//**************************** Function definitions ****************************

static int service_external_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output);
static void fill_response(int type, uint8_t* output, uint16_t buffer_len);
static int check_params(uint8_t* buffer, uint16_t len);
#if CONFIG_MODULE_UART_ENABLED
static int32_t  host_api_uart_init();
#endif
static int32_t  host_api_i2cs_init();
static int32_t  host_api_usb_init(void);


//--------------------------------------//
//------------ External APIs -----------//
//--------------------------------------//

/**
 * @brief		Add a new service (ID + message queue) to the lists
 *
 * @param[in]	p_queue		pointer to service queue for receiving requests from host
 * @param[in]	service_id	service ID, both for service list and queue list
 * @return		The new service ID if service was registered successfully, negative value otherwise.
 */
int32_t h_api_register_service(QueueHandle_t* p_queue, uint32_t service_id)
{
	int i = 0, j = 0;

	while (i < MAX_SERVICES) // check if the service list is full
	{
		if (services[i].id == 0) // empty entry
			break;
		if ((service_id != EXTERNAL_SERVICE_REGISTRATION) && (services[i].id == service_id)) // if it's an internal service and ID is unavailable
			break;
		i++;
	}

	if (i == MAX_SERVICES) // check if the service list if full
	{
		LOG_ERROR(LOG_MOD_HOST_API, "h_api_register_service() failed, maximum services amount was reached.\n");
		return HOST_API_RC_TOO_MANY_SERVICES;
	}

	if ((service_id != 0) && (services[i].id == service_id)) // unavailable ID
	{
		LOG_ERROR(LOG_MOD_HOST_API, "h_api_register_service() failed, service ID %d already exist.\n", service_id);
		return HOST_API_RC_ALREADY_REGISTERED;
	}

	while (j < MAX_EXTERNAL_SERVICES) // check if service queue is duplicated
	{
		if (service_queues[j].id != 0) // not empty entry
		{
			if (service_queues[j].queue == p_queue) // same queue
			{
				LOG_ERROR(LOG_MOD_HOST_API, "h_api_register_service() failed, service is already registered.\n");
				return HOST_API_RC_ALREADY_REGISTERED;
			}
		}
		else // service_queues[j].id == 0
		{
			break;
		}
		j++;
	}

	if (service_id != EXTERNAL_SERVICE_REGISTRATION)// If it's an internal service registration (FW)
	{
		services[i].id = service_id;				// Add the given service ID to the service list
		service_queues[j].id = service_id;			// Add the same service ID as the queue ID in queue list
	}
	else											// If it's an external service registration (App)
	{
		services[i].id = i+1; 						// Add new service ID to the service list
		service_queues[j].id = i+1; 				// Add service queue for request routing
	}

	services[i].handler = service_external_handler; // add new service handler to the service list
	service_queues[j].queue = p_queue;				// add service queue for request routing

	LOG_INFO(LOG_MOD_HOST_API, "A new service was registered, service ID: %d.\n", services[i].id);
	return services[i].id;
}


/**
 * @brief		Notifies the host API that a command has been executed and the response is ready
 *
 * @param[in]	rc	equals to HOST_API_RC_OK if the opcode function was found
 * 					and executed successfully, negative value otherwise.
 * @return		HOST_API_RC_OK if response was received successfully, negative value otherwise.
 */
int32_t h_api_response_ready(int32_t* rc)
{
	if (xQueueSend(host_api_queue, rc, RESPONSE_READY_TIMEOUT) == pdPASS)
	{
		return HOST_API_RC_OK;
	}
	else
	{
		LOG_ERROR(LOG_MOD_HOST_API, "h_api_response_ready() failed, reached timeout.\n");
		return HOST_API_RC_TIMEOUT;
	}
}


/**
 * @brief		Allows a service to inform the host API that an event has occurred
 *
 * @param[in]	data_buffer Contains the information about the event (without header).
 * @param[in]	buffer_len	Indicates the size in bytes of the message inside the buffer.
 * @return		HOST_API_RC_OK if notification was transferred successfully, negative value otherwise.
 */
int32_t h_api_event_notify(uint8_t* data_buffer, uint16_t buffer_len)
{
	uint8_t* event_buffer;
	uint32_t pin_value;
	int32_t rc;

	LOG_DEBUG(LOG_MOD_HOST_API, "Call %s()\n", __func__);

	rc = check_params(data_buffer, buffer_len);
	if (rc != HOST_API_RC_OK)
		return rc;

	if (xSemaphoreTake(event_manager.event_sem, SEM_TAKE_TICK_WAIT) == pdTRUE)
	{
		event_buffer = event_manager.events[event_manager.write_index].event_buffer;
		event_manager.write_index = (event_manager.write_index + 1) % MAX_EVENTS;
		event_manager.num_of_events++;
		xSemaphoreGive(event_manager.event_sem);
	}
	else
	{
		LOG_ERROR(LOG_MOD_HOST_API, "h_api_event_notify() failed, semaphore was not acquired.\n");
		return HOST_API_RC_SEMAPHORE_TIMEOUT;
	}

	fill_response(HOST_API_EVENT_NOTIFY, event_buffer, buffer_len);
	memcpy(&event_buffer[HEADER_LENGTH], data_buffer, buffer_len);
	gpio_pin_write(GPIO_PORT1,GPIO_39,GPIO_HIGH);
 
    gpio_pin_read(GPIO_PORT1,GPIO_39,&pin_value);
	if (pin_value)
		return HOST_API_RC_GPIO_FAILURE;
//	LOG_DEBUG(LOG_MOD_GENERIC, "GPIO %d value is: 0x%016llx\n", HOST_WAKE_UP_GPIO, gpio_val);

	return HOST_API_RC_OK;
}

//--------------------------------------//
//             end of section           //
//--------------------------------------//


/**
 * @brief	UART0 Rx ISR function
 *
 * @param	event - event reported by the driver
 * @return	none
 */
ISR_CODE void uart0_event_cb(uint32_t event_mask, void* user_data)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    uart_event_type = event_mask;
    switch (uart_event_type)
    {
        case UART_SUCCESS:
        case UART_RX_TIMEOUT:
        case UART_BUSY:
        case UART_TX_DATA_NOT_READY:
        case UART_RX_DATA_NOT_READY:
        case UART_RX_BREAK:
        case UART_RX_FRAMING_ERROR:
        case UART_RX_PARITY_ERROR:
        case UART_RX_OVERRUN_ERROR:
        case UART_ABORT_TRANSFER:
        {
            // These all indicate completion (success or failure)
            xSemaphoreGiveFromISR(tx_rx_cb_semaphore, &xHigherPriorityTaskWoken);
            break;
        }
 
        default:
        {
            // Catch-all for any unexpected event
            if (uxSemaphoreGetCount(tx_rx_cb_semaphore) == 0)
            {
                xSemaphoreGiveFromISR(tx_rx_cb_semaphore, &xHigherPriorityTaskWoken);
            }
            break;
        }
    }
 
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}


/**
 * @brief	I2CS ISR function
 *
 * @param	event - event reported by the driver
 * @return	none
 */
#if CONFIG_MODULE_CMSIS_I2C_S_ENABLED
ISR_CODE void i2cs_callback(uint32_t event)
{
	static BaseType_t xHigherPriorityTaskWoken;
	xHigherPriorityTaskWoken = pdFALSE;
	if (event == ARM_I2C_EVENT_TRANSFER_DONE)
	{
		xSemaphoreGiveFromISR(tx_rx_cb_semaphore, &xHigherPriorityTaskWoken);
	}
	else if	((event == ARM_I2C_EVENT_SLAVE_RECEIVE) || (event == ARM_I2C_EVENT_SLAVE_TRANSMIT))
	{
		// No need to release semaphore here 
	}
	else
	{	// Error Case
		if(uxSemaphoreGetCount(tx_rx_cb_semaphore) == 0)
			xSemaphoreGiveFromISR(tx_rx_cb_semaphore, &xHigherPriorityTaskWoken);
	}
	portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

#endif /* CONFIG_MODULE_CMSIS_I2C_S_ENABLED */

/**
 * @brief
 *
 * @param[in]	opcode_id Indicates which opcode should be executed.
 * @param[in]	p_input Contains the data of the request sent by the host.
 * @param[in]	p_output Response buffer.
 * @return		HOST_API_RC_OK if notification was transferred successfully, negative value otherwise.
 */
static int service_external_handler(uint8_t opcode_id, uint8_t* p_input, uint8_t* p_output)
{
	h_api_message_t message;
	message.opcode_id = opcode_id;
	message.p_input = p_input;
	message.p_output = p_output;

	if (xQueueSend(*service_queue, &message, 0) == pdPASS)
	{
		return HOST_API_RC_OK;
	}
	else
	{
		return HOST_API_RC_TIMEOUT;
	}
}


/**
 * @brief		Checks that all input parameters of h_api_event_notify() are valid.
 *
 * @param[in]	data_buffer Contains the information about the event.
 * @param[in]	buffer_len	Indicates the size of the message inside the buffer.
 * @return		HOST_API_RC_OK if all parameters are valid, negative value otherwise.
 */
static int check_params(uint8_t* buffer, uint16_t len)
{
	if (buffer == NULL)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "h_api_event_notify() failed, buffer pointer is null.\n");
		return HOST_API_RC_NULL_POINTER;
	}
	if (len == 0)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "h_api_event_notify() failed, buffer length is 0.\n");
		return HOST_API_RC_BUFFER_LEN_0;
	}
	if (event_manager.num_of_events == MAX_EVENTS)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "h_api_event_notify() failed, maximum events amount was reached.\n");
		return HOST_API_RC_TOO_MANY_EVENTS;
	}
	if (len > MAX_EVENT_BUFFER_SIZE)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "h_api_event_notify() failed, buffer size is too big.\n");
		return HOST_API_RC_DATA_TOO_LONG;
	}

	return HOST_API_RC_OK;
}


void notify_external_host_ready()
{
	if(gpio_pin_write(GPIO_PORT1,GPIO_38,GPIO_HIGH)!=GPIO_OK)
        LOG_ERROR(LOG_MOD_HOST_API, "gpio_pin_write() failed\n");
}


/**
 * @brief		Sends data over the active interface
 *
 * @param[in]	data	pointer to buffer to write received data
 * @param[in]	num		number of data bytes to receive
 *
 * @return		HOST_API_RC_OK if data sent /// HOST_API_RC_ERROR on error
 */
int32_t send(const void *data, uint32_t num)
{
	int32_t rc = HOST_API_RC_ERROR;
	bool	blocking = false;

	switch (interface.active)
	{
#if CONFIG_MODULE_UART_0_ENABLED
        case ACTIVE_INTERFACE_UART:
        {
            id = UART0;
 
            uart_put_config_t put_config;
            uart_event_flag = 0;
 
            put_config.put_buff = data;
            put_config.num = num;
            put_config.callback = uart0_event_cb;
            put_config.user_data = NULL;
            put_config.wait_for_tx_fifo_drain = true;
 
            rc = uart_put_non_blocking(id, &put_config);
            if (rc != UART_OK)
            {
                break;
            }
 
            blocking = true;  // Wait for the event in ISR
            rc = HOST_API_RC_OK;
            break;
        }
#endif
#if CONFIG_MODULE_CMSIS_I2C_S_ENABLED
		case ACTIVE_INTERFACE_I2C:
			// send header:
			rc = p_i2c_s_funcs->aux.slave_transmit_blocking(data, HEADER_LENGTH, I2CS_TX_TIMEOUT);
			// send payload
			rc = p_i2c_s_funcs->aux.slave_transmit_blocking(&data[HEADER_LENGTH], num - HEADER_LENGTH, I2CS_TX_TIMEOUT);
			if (rc == ARM_DRIVER_OK)
			{
				blocking = false;
				rc = HOST_API_RC_OK;
			}
			break;

#endif /* CONFIG_MODULE_CMSIS_I2C_S_ENABLED */
#if CONFIG_MODULE_USB_ENABLED
		case ACTIVE_INTERFACE_USB:
		{
	        usb_cdc *p_cdc_dev = usb_cdc_get_device(USB_CDC_PORT);
			while (usb_cdc_is_online(p_cdc_dev) != true)
				vTaskDelay(10);
			if(usb_cdc_write_bytes(p_cdc_dev, data, num) != 0)     // TODO: ethan this one return size ?????
				rc = HOST_API_RC_OK;
			//return rc;										 // TODO: ethan this one return size ????
			break;
		}
#endif

		default:
			break;
	}

	if(blocking)
		xSemaphoreTake(tx_rx_cb_semaphore, portMAX_DELAY);

	if(rc != HOST_API_RC_OK)
		LOG_ERROR(LOG_MOD_HOST_API, "Error Sending response to host \n");

	return rc;
}


/**
 * @brief		Receives data over the active interface
 *
 * @param[in]	data	pointer to buffer to write received data
 * @param[in]	num		number of data bytes to receive
 * @return		HOST_API_RC_OK if GPIO is high, HOST_API_RC_GPIO_FAILURE otherwise.
 */
int32_t receive(void *data, uint32_t num)
{
	int32_t rc = HOST_API_RC_ERROR;
	bool	blocking = false;

	switch (interface.active)
	{
#if CONFIG_MODULE_UART_0_ENABLED
        case ACTIVE_INTERFACE_UART:
        {
            uart_get_config_t get_config;
            uint32_t received_chars = 0;
            id = UART0;
 
            uart_event_flag = 0;
 
            get_config.get_buff = data;
            get_config.num = num;
            get_config.callback = uart0_event_cb;  // Make sure this was assigned in init
            get_config.user_data = NULL;
 
            rc = uart_get_non_blocking(id, &get_config, &received_chars);
            if (rc != UART_OK)
            {
                break;
            }
 
            // Wait for the ISR to give the semaphore
            blocking = true;
            rc = HOST_API_RC_OK;
            break;
        }
#endif
#if CONFIG_MODULE_CMSIS_I2C_S_ENABLED
		case ACTIVE_INTERFACE_I2C:
			rc = p_i2c_s_funcs->cmsis.SlaveReceive(data, num);
			if (rc == ARM_DRIVER_OK)
			{
				blocking = true;
				rc = HOST_API_RC_OK;
			}
			notify_external_host_ready();
			break;
#endif /* CONFIG_MODULE_CMSIS_I2C_S_ENABLED */

#if CONFIG_MODULE_USB_ENABLED
		case ACTIVE_INTERFACE_USB:
		{
			usb_cdc *p_cdc_dev = usb_cdc_get_device(USB_CDC_PORT);
			while (usb_cdc_is_online(p_cdc_dev) != true)
				vTaskDelay(10);

			int received = 0;
			while (received < num)
			{
				rc = usb_cdc_read_bytes_blocking(p_cdc_dev, &data[received], (num-received), USB_CDC_RX_TIMEOUT);
				received += rc;
			}

			return HOST_API_RC_OK;
		}
#endif
		default:
			break;
	}

	if (blocking)
		xSemaphoreTake(tx_rx_cb_semaphore, portMAX_DELAY);

	if (rc != HOST_API_RC_OK)
		LOG_ERROR(LOG_MOD_HOST_API, "Error Receiving data \n");

	return rc;
}


/**
 * @brief		Checks if header is empty
 *
 * @param[in]	buffer	Host request buffer.
 * @return		True if header is empty, false otherwise.
 */
static bool is_header_empty(uint8_t* buffer)
{
	bool empty = false;

	if (buffer == NULL)
	{
		empty = true;
	}
#if HOST_API_NEW_FORMAT
	else if ((buffer[2] == 0) && (buffer[3] == 0))
#else
	else if ((buffer[0] == 0) && (buffer[1] == 0))
#endif
	{
		empty = true;
	}

//	if (!empty)
//		LOG_DEBUG(LOG_MOD_HOST_API, "empty = %d\n", empty);
	return empty;
}


/**
 * @brief  		Validates that header CRC matches calculated CRC.
 * 				Generates CRC if generate_crc in true.
 *
 * @param[in]	buffer	Host request buffer.
 * @return		True if there is a match, false otherwise.
 */
#if !HOST_API_NEW_FORMAT
static bool gen_and_valid_header_crc(bool generate_crc, uint8_t* buffer)
{
    uint16_t crc = 0xFFFF;
    uint16_t sent_crc = 0;
    uint16_t header = 0;
	bool match = false;
	h_api_header_t* p_header = (h_api_header_t*)buffer;

	if (disable_crc)
	{
		return true;
	}

    for (int i = 0, j = 0; i < 2; i++, j += 2)
	{
    	header = (buffer[j] << HEADER_CRC_SHIFT) | buffer[j+1];
    	crc ^= header;

    	for (int j = 0; j < 16; j++)
    	{
    		if (crc & 0x8000)
    		{
    			crc = (crc << 1) ^ CRC_POLYNOM;
    		}
    		else
    		{
    			crc <<= 1;
    		}
    	}
    }

    crc &= 0xFFFF;
    sent_crc = p_header->header_crc;

//    LOG_DEBUG(LOG_MOD_HOST_API, "calculated CRC = %x\tsent CRC = %x\n", (int)crc, sent_crc);

    if (generate_crc)
    {
    	p_header->header_crc = crc;
    }

    match = (crc == sent_crc ? true : false);
    return match;
}
#endif

/**
 * @brief  		Copies header from request to ack/response
 *
 * @param[in]	ack		Indicates if output is ack buffer.
 * @param[out]	output	Response/ack buffer.
 * @param[in]	input	Host request buffer.
 * @return		None.
 */
static void copy_header(int ack, uint8_t* output, uint8_t* input)
{
#if HOST_API_NEW_FORMAT
	output[0] = input[0];
	output[1] = input[1];
	output[2] = input[2];
	output[3] = input[3];

	if (ack)
	{
		memcpy(&output[4], &input[4], sizeof(uint32_t));
	}
#else
	output[0] = input[0];
	output[1] = input[1];

	if (ack)
	{
		memcpy(&output[2], &input[2], sizeof(uint32_t));
	}
#endif
}


/**
 * @brief  		Fills response buffer after receiving request error
 *
 * @param[in]	type	Describes which error occurred.
 * @param[out]	output	Response buffer.
 * @return		None.
 */
static void fill_response(int type, uint8_t* output, uint16_t buffer_len)
{
	h_api_header_t* header = (h_api_header_t*)output;
#if HOST_API_NEW_FORMAT
	uint32_t data_length = (type == HOST_API_EVENT_NOTIFY ? buffer_len : 0x00);
#else 
	uint16_t data_length = (type == HOST_API_EVENT_NOTIFY ? buffer_len : 0x00);
#endif	
#if HOST_API_NEW_FORMAT
	output[0] = 0x5B;
	output[1] = 0x5A;
	output[2] = type; 								// response type
	output[3] = 0x00;
	header->data_length = data_length;
#else
	output[0] = type; 								// response type
	output[1] = 0x00;
	header->data_length = data_length;
	gen_and_valid_header_crc(true, output); 		// generate header CRC
#endif
}


/**
 * @brief  		Prints host-sr100 communication debug information
 *
 * @param[in]	type		Describes which print format wanted.
 * @param[in]	buffer		Contains the data to be printed.
 * @param[in]	data_len	Describes the buffer's data length.
 * @return		None.
 */
static void print_info(int type, uint8_t* buffer, int data_len)
{
	switch (type)
	{
		case PRINT_HEADER:
#if HOST_API_NEW_FORMAT
			LOG_DEBUG(LOG_MOD_HOST_API, "Header received = 0x%02x%02x 0x%02x%02x 0x%02x%02x 0x%02x%02x \n",
					buffer[0], buffer[1], buffer[2], buffer[3], buffer[4], buffer[5], buffer[6], buffer[7]);
#else
			LOG_DEBUG(LOG_MOD_HOST_API, "Header received = 0x%02x%02x 0x%02x%02x 0x%02x%02x\n",
					buffer[0], buffer[1], buffer[2], buffer[3], buffer[4], buffer[5]);
#endif
			break;

		case PRINT_DATA:
			LOG_DEBUG(LOG_MOD_HOST_API, "Data received =");
			for (int i = HEADER_LENGTH; i < (HEADER_LENGTH + data_len); i += 2)
			{
				LOG_DEBUG(LOG_MOD_HOST_API, " 0x%02x%02x", buffer[i], buffer[i+1]);
			}
			LOG_DEBUG(LOG_MOD_HOST_API, "\n");
			break;

		case PRINT_ACK:
#if HOST_API_NEW_FORMAT
			LOG_DEBUG(LOG_MOD_HOST_API, "Send ack: 0x%02x%02x 0x%02x%02x 0x%02x%02x 0x%02x%02x\n",
					buffer[0], buffer[1], buffer[2], buffer[3], buffer[4], buffer[5], buffer[6], buffer[7]);
#else
			LOG_DEBUG(LOG_MOD_HOST_API, "Send ack: 0x%02x%02x 0x%02x%02x 0x%02x%02x\n",
					buffer[0], buffer[1], buffer[2], buffer[3], buffer[4], buffer[5]);
#endif		
			break;

		case PRINT_RESPONSE:
			LOG_DEBUG(LOG_MOD_HOST_API, "Send response: 0x%02x%02x 0x%02x%02x 0x%02x%02x 0x%02x%02x 0x%02x%02x\n",
					buffer[0], buffer[1], buffer[2], buffer[3], buffer[4],
					buffer[5], buffer[6], buffer[7], buffer[8], buffer[9]);
			break;

		case PRINT_NACK:
			LOG_DEBUG(LOG_MOD_HOST_API, "Send nack: 0x%02x%02x 0x%02x%02x 0x%02x%02x\n",
					buffer[0], buffer[1], buffer[2], buffer[3], buffer[4], buffer[5]);
			break;
	}
}


/**
 * @brief  	Delete old data from all buffers.
 *
 * @return 	None.
 */
static void clean_buffers()
{
	memset(request_buffer, 0, MAX_REQUEST_BUFFER_SIZE);
	memset(response_buffer, 0, MAX_RESPONSE_BUFFER_SIZE);
	memset(ack_buffer, 0, MAX_ACK_BUFFER_SIZE);
}


/**
 * @brief  		Toggle disable_crc if opcode is "toggle CRC"
 *
 * @param[in]	metadata	Contains all of the metadata of a request from the host.
 * @return		None.
 */
#if !HOST_API_NEW_FORMAT
static void toggle_crc()
{
	disable_crc = !disable_crc;
	LOG_DEBUG(LOG_MOD_HOST_API, "disable_crc = %d\n", disable_crc);
}
#endif

/**
 * @brief  		Consume one event from buffer if opcode is "read pending message"
 *
 * @return		True if it is opcode "read pending message", false otherwise.
 */
static void read_pending_message()
{
	LOG_DEBUG(LOG_MOD_HOST_API, "Call %s()\n", __func__);

	if (event_manager.num_of_events == 0)
	{
		LOG_INFO(LOG_MOD_HOST_API, "No pending messages for the host now.\n");
		fill_response(HOST_API_ERROR_READ_PENDING_MESSAGE, response_buffer, NO_PAYLOAD);
		interface.send(response_buffer, HEADER_LENGTH);										// Send response
		return;
	}

	uint8_t* event_buffer = event_manager.events[event_manager.read_index].event_buffer;
	h_api_header_t* p_header = (h_api_header_t*)event_buffer;

	if (xSemaphoreTake(event_manager.event_sem, SEM_TAKE_TICK_WAIT) == pdTRUE)
	{
		event_manager.num_of_events--;
		xSemaphoreGive(event_manager.event_sem);
	}
	else
	{
		LOG_ERROR(LOG_MOD_HOST_API, "is_opcode_read_pending_message() failed, semaphore was not acquired.\n");
		fill_response(HOST_API_ERROR_READ_PENDING_MESSAGE, response_buffer, NO_PAYLOAD);
		return;
	}

	event_manager.read_index = (event_manager.read_index + 1) % MAX_EVENTS;
	copy_header(false, event_buffer, request_buffer);

#if !HOST_API_NEW_FORMAT
	gen_and_valid_header_crc(true, event_buffer);											// Generate header CRC
#endif

	interface.send(event_buffer, (HEADER_LENGTH + p_header->data_length));					// Send response
	print_info(PRINT_RESPONSE, event_buffer, NO_PAYLOAD);
	memset(event_buffer, 0, MAX_EVENT_BUFFER_SIZE);											// Clear event buffer

	if (event_manager.num_of_events == 0)													// All events were consumed from the buffers
	{
		if(gpio_pin_write(GPIO_PORT1,GPIO_39,GPIO_LOW)!=GPIO_OK)
        {
            LOG_ERROR(LOG_MOD_HOST_API, "gpio_pin_write() failed\n");
        }
	}
}

/**
 * @brief
 *
 * @param[in]	metadata	Contains all of the metadata of a request from the host.
 * @return		None.
 */
void config_active_interface(uint32_t interface_type)  //inout: data
{
	switch (interface_type)
	{
#if CONFIG_MODULE_UART_ENABLED
		case ACTIVE_INTERFACE_UART:
			if (host_api_uart_init() == ARM_DRIVER_OK)
			{
				interface.active = ACTIVE_INTERFACE_UART;
			}
			else
			{
				LOG_ERROR(LOG_MOD_HOST_API, "Error changing interface to UART\n");
			}
			break;
#endif

#if CONFIG_MODULE_USB_ENABLED
		case ACTIVE_INTERFACE_USB:
			if (host_api_usb_init() == ARM_DRIVER_OK)
			{
				interface.active = ACTIVE_INTERFACE_USB;
			}
			else
			{
				LOG_ERROR(LOG_MOD_HOST_API, "Error changing interface to USB\n");
			}
			break;
#endif

#if CONFIG_MODULE_CMSIS_I2C_S_ENABLED
		case ACTIVE_INTERFACE_I2C:
			if (host_api_i2cs_init() == ARM_DRIVER_OK)
			{
				interface.active = ACTIVE_INTERFACE_I2C;
			}
			else
			{
				LOG_ERROR(LOG_MOD_HOST_API, "Error changing interface to I2C\n");
			}
			break;
#endif

		default:
			break;
	}

	LOG_INFO(LOG_MOD_HOST_API, "Current active interface ID = %d\n", interface.active);
}


uint32_t h_api_get_active_interface()
{
	return interface.active;
}


/**
 * @brief		Wrapper function for the use of system service
 *
 * @param[in]	data - new host api interface
 */
void internal_opcode_config_active_interface(uint32_t req_interface)
{
	config_active_interface(req_interface);
}

/**
 * @brief		Wrapper function for the use of system service
 */
 void internal_opcode_read_pending_message()
 {
	read_pending_message();
 }

 /**
  * @brief		Wrapper function for the use of system service
  */
void internal_opcode_toggle_crc()
{
#if !HOST_API_NEW_FORMAT
	toggle_crc();
#endif
}

/**
 * @brief  		Finds the Service/Opcode handler that matches id parameter
 *
 * @param[in]	id			Describes which service/opcode should handle the request.
 * @param[in]	list		Service/Opcode list.
 * @param[in]	list_len	List length.
 * @return		Pointer to service/opcode callback function.
 */
h_api_request_handler_t h_api_find_handler(uint8_t id, h_api_handler_entry_t* list, int list_len)
{
	for (int i = 0; i < list_len; i++)
	{
		if (list[i].id == id)
			return list[i].handler;
	}

	return NULL;
}


/**
 * @brief  		Finds the queue that matches id parameter
 *
 * @param[in]	id			Describes which service should handle the request.
 * @param[in]	list		Queue list.
 * @param[in]	list_len	List length.
 * @return		None.
 */
void find_queue(uint8_t id, queue_entry_t* list, int list_len)
{
	for (int i = 0; i < list_len; i++)
	{
		if (list[i].id == id)
		{
			service_queue = service_queues[i].queue;
		}
	}
}


/**
 * @brief  		Parses header request bits
 *
 * @param[in]	buffer	Host request buffer.
 * @param[out]	metadata	Fills in all of the metadata of a request from the host.
 * @return 		None.
 */
static void parse_header(uint8_t* buffer, request_metadata_t* metadata)
{
	h_api_header_t* p_header = (h_api_header_t*)buffer;

	metadata->ack = p_header->ack;
	metadata->response = (p_header->no_response ? 0 : 1);
	metadata->service_id = p_header->service_id;
	metadata->opcode = p_header->opcode;
	metadata->data_length = p_header->data_length;
}


/**
 * @brief  	Initialize GPIOs for host API task
 *
 * @return 	ARM_DRIVER_OK // != ARM_DRIVER_OK
 */
INIT_CODE static int32_t host_api_gpio_init()
{
    uint32_t rc;
    int32_t err;
    gpio_pin_config_t pin_cfg;
    static pinmux_elec_config_t pin_cfg_gpio39 = {
    .drive_str           = PINMUX_DRIVE_STRENGTH_0,
    .enable_input        = true,
    .enable_hold         = false,
    .pull_type           = PINMUX_PULL_UP,
    .enable_slew_rate    = true,
    .enable_schmitt_trig = false,
    };
    static pinmux_config_all_t cfg_all=
    {
        .pin_name    = SD1_D3,
        .elec_config = &pin_cfg_gpio39,
        .function    = SD1_D3__GPIO39,
    };
    /* Configure a pin as output */
    pin_cfg.out_en        = true;
    pin_cfg.int_en        = false;
    pin_cfg.int_mask      = true;
    pin_cfg.edge_int      = false;
    pin_cfg.both_edge_int = false;
    pin_cfg.level         = GPIO_INT_LEVEL_HIGH;
    pin_cfg.debounce      = false;
 
    /* Configure both the electrical parameters and function for a pin */
    err = pinmux_config_all(&cfg_all);
    if(err != PINMUX_OK)
    {
        LOG_ERROR(LOG_MOD_PINMUX,"pinmux_config_all failed with %d\n",err);
        return err;
    }
 
    if ((rc = gpio_pin_set_config(GPIO_PORT1,GPIO_39, &pin_cfg)) != GPIO_OK)
    {
        return rc;
    }
 
    return ARM_DRIVER_OK;
}


/**
 * @brief  	Initialize UART for host API task
 *
 * @return 	ARM_DRIVER_OK / !=ARM_DRIVER_OK
 */

#if CONFIG_MODULE_UART_ENABLED
INIT_CODE static int32_t host_api_uart_init()
{
#if CONFIG_MODULE_UART_0_ENABLED
    int32_t rc;
    uart_config_t ctl;
    uint32_t achieved_baudrate = 0;
    id = UART0;
 
    // Assign the callback
    fp_event_cb = uart0_event_cb;
 
    // --------- UART0 disable sequence ---------
    rc = uart_deinit(id);
    if (rc != UART_OK)
    {
        LOG_ERROR(LOG_MOD_HOST_API, "UART deinit failed, rc: %d\n", rc);
        return rc;
    }
    // ---------------------------------------
 
    // --------- UART0 enable and configure -----
    rc = uart_init(id);
    if (rc != UART_OK)
    {
        LOG_ERROR(LOG_MOD_HOST_API, "UART init failed, rc: %d\n", rc);
        return rc;
    }
 
    ctl.baud_rate = CONFIG_MODULE_UART_HIGH_BAUD_RATE;
    ctl.flow_control = 0;
    ctl.stop_bits = UART_STOP_BITS_ONE;
    ctl.parity = UART_PARITY_NONE;
    ctl.char_len = UART_CHAR_LEN_EIGHT;
 
    rc = uart_set_configuration(id, &ctl, &achieved_baudrate);
    if (rc != UART_OK)
    {
        LOG_ERROR(LOG_MOD_HOST_API, "UART config failed, rc: %d\n", rc);
        return rc;
    }
 
    LOG_DEBUG(LOG_MOD_HOST_API, "UART0 initialized. Baudrate achieved: %d\n", achieved_baudrate);
    return HOST_API_RC_OK;
#else
#if CONFIG_BOARD_SR110_RDK
    /* UART0 is shared by DAP chip
    and Application chip in RDK,
    hence UART0 is disabled in RDK */
    return HOST_API_RC_OK;
#else
    return HOST_API_RC_ERROR;
#endif
#endif
}
#endif

static int32_t host_api_usb_init(void)
{
	int32_t rc = ARM_DRIVER_ERROR;
#if CONFIG_MODULE_USB_ENABLED
	rc = usb_all_install();
#endif
	return rc;
}


/**
 * @brief  	Initialize i2c to work with host api
 * 			Register callback for completion notifications
 *
 * @return 	  ARM_DRIVER_OK // != ARM_DRIVER_OK
 */
#if CONFIG_MODULE_CMSIS_I2C_S_ENABLED
INIT_CODE static int32_t host_api_i2cs_init()
{
	int32_t rc;

	// ------- I2CS disable sequence --------
	if ((rc = p_i2c_s_funcs->cmsis.PowerControl(ARM_POWER_OFF)) != ARM_DRIVER_OK)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "PowerControl(ARM_POWER_OFF) failed rc: %d\n", rc);
		return rc;
	}

	// ------- I2CS enable sequence ---------
	if ((rc = p_i2c_s_funcs->cmsis.Initialize(i2cs_callback)) != ARM_DRIVER_OK)
		return rc;

	/// configure data speed to 400 KHz (master) / 1000 KHz (slave)
	if ((rc = p_i2c_s_funcs->cmsis.Control(ARM_I2C_BUS_SPEED, ARM_I2C_BUS_SPEED_FAST)) != ARM_DRIVER_OK)
		return rc;

	/// configure slave address
	if ((rc = p_i2c_s_funcs->cmsis.Control(ARM_I2C_OWN_ADDRESS, 0x42)) != ARM_DRIVER_OK)
		return rc;

	if ((rc = p_i2c_s_funcs->cmsis.PowerControl(ARM_POWER_FULL)) != ARM_DRIVER_OK)
		return rc;
	// ---------------------------------------

	return ARM_DRIVER_OK;
}
#endif

/**
 * @brief  	Initialize parameters for host API task
 *
 * @return 	  HOST_API_RC_OK // HOST_API_RC_ERROR.
 */
INIT_CODE int32_t host_api_init()
{
	event_manager.num_of_events = 0;
	event_manager.read_index = 0;
	event_manager.write_index = 0;

	// Clean event buffers
	for (int i = 0; i < MAX_EVENTS; i++)
		memset(event_manager.events[i].event_buffer, 0, MAX_EVENT_BUFFER_SIZE);

	if (host_api_gpio_init() != ARM_DRIVER_OK)
	{
		LOG_DEBUG(LOG_MOD_HOST_API, "gpio_init() failed\n");
		return HOST_API_RC_ERROR;
	}
#if CONFIG_MODULE_UART_ENABLED
	if (host_api_uart_init() != ARM_DRIVER_OK)
	{
		LOG_DEBUG(LOG_MOD_HOST_API, "uart_init() failed\n");
		return HOST_API_RC_ERROR;
	}
#endif

#if CONFIG_MODULE_CMSIS_I2C_S_ENABLED
	if (host_api_i2cs_init() != ARM_DRIVER_OK)
	{
		LOG_DEBUG(LOG_MOD_HOST_API, "i2cs_init() failed\n");
		return HOST_API_RC_ERROR;
	}
#endif

	// Create semaphore for UART0 non-blocking receive
	tx_rx_cb_semaphore = xSemaphoreCreateBinary();
	if (tx_rx_cb_semaphore == NULL)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "non-blocking receive semaphore creation failed\n\r");
		return HOST_API_RC_ERROR;
	}

	// Create semaphore for mutual exclusion of event_manager.num_of_events
    // while using h_api_event_notify API
    event_manager.event_sem = xSemaphoreCreateBinary();
	if (event_manager.event_sem == NULL)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "Event semaphore creation failed\n\r");
		return HOST_API_RC_ERROR;
	}
	xSemaphoreGive(event_manager.event_sem);

	host_api_queue = xQueueCreate(QUEUE_LENGTH, SERVICE_MESSAGE_SIZE);

	// initialize interface structure
#if CONFIG_BOARD_SR110_EVB
	#if !CONFIG_UC_AUTO_RUN
		interface.active = ACTIVE_INTERFACE_USB;
	#elif CONFIG_UC_AUTO_RUN && CONFIG_MODULE_USB_ENABLED
		interface.active = ACTIVE_INTERFACE_USB;
	#else
		interface.active = ACTIVE_INTERFACE_USB;
	#endif
#elif CONFIG_BOARD_SR110_RDK
	interface.active = ACTIVE_INTERFACE_USB;
#else
	interface.active = ACTIVE_INTERFACE_USB;
#endif
	interface.send = send;									// TODO: Remove when HAL is ready
	interface.receive = receive;							// TODO: Remove when HAL is ready

	LOG_INFO(LOG_MOD_HOST_API, "------------------------------------------\n");
	LOG_INFO(LOG_MOD_HOST_API, "       Host API Router task               \n");
	LOG_INFO(LOG_MOD_HOST_API, "------------------------------------------\n");
	LOG_INFO(LOG_MOD_HOST_API, "Active interface is %s\n", interfaces[interface.active-1]);

	return HOST_API_RC_OK;
}


/**
 * @brief  	Main host API function
 * @details	The routing task manages requests from the host, parse them and then
 * 			routes them to the relevant service.
 *
 * @return 	None.
 */
void handle_single_request()
{
	request_metadata_t metadata;
	h_api_request_handler_t service_cb;
	h_api_header_t* p_header;
	bool empty;
	int32_t rc;

	parse_header(request_buffer, &metadata);
	empty = is_header_empty(request_buffer);
#if HOST_API_NEW_FORMAT
	if (!empty) 																					// Check if header is valid
#else
	if (!empty && gen_and_valid_header_crc(false, request_buffer)) 									// Check if header is valid
#endif
	{
		LOG_DEBUG(LOG_MOD_HOST_API, "--- Header is valid! len %d ---\n", metadata.data_length );
		print_info(PRINT_HEADER, request_buffer, NO_PAYLOAD);

		if (metadata.ack)
		{
			copy_header(true, ack_buffer, request_buffer);
			interface.send(ack_buffer, HEADER_LENGTH);												// Send ack (request header)
			print_info(PRINT_ACK, ack_buffer, NO_PAYLOAD);
		}

		LOG_DEBUG(LOG_MOD_HOST_API, "Routing request to service ID: %d\n", metadata.service_id);

		copy_header(false, response_buffer, request_buffer);										// Prepare response buffer

		service_cb = h_api_find_handler(metadata.service_id, services, MAX_SERVICES);
		if (service_cb) 																			// Service ID found
		{
			if ((metadata.data_length > 0) && (metadata.data_length < MAX_REQUEST_BUFFER_SIZE))
			{
				interface.receive(&request_buffer[sizeof(h_api_header_t)], metadata.data_length);	// Get request payload
				LOG_DEBUG(LOG_MOD_HOST_API, "--- Header is valid! ---\n");
				print_info(PRINT_HEADER, request_buffer, NO_PAYLOAD);
				LOG_DEBUG(LOG_MOD_HOST_API, "Data length is %d bytes.\n", metadata.data_length);
		    	print_info(PRINT_DATA, request_buffer, metadata.data_length);
			}
			else if (metadata.data_length > MAX_REQUEST_BUFFER_SIZE)
				return;

			find_queue(metadata.service_id, service_queues, MAX_SERVICES);
			rc = service_cb(metadata.opcode, request_buffer, response_buffer);						// Route request and execute opcode
			if (metadata.service_id > NUM_OF_FIXED_SERVICES)										// External service executing the request
				xQueueReceive(host_api_queue, &rc, portMAX_DELAY);									// Wait until response from service task is ready

			if (rc < 0)																				// Opcode execution failed
				fill_response(HOST_API_ERROR_OPCODE, response_buffer, NO_PAYLOAD);
#if !HOST_API_NEW_FORMAT
			else																					// Opcode execution succeeded
				gen_and_valid_header_crc(true, response_buffer);									// Generate header CRC
#endif
		}
		else 																						// Wrong service ID
			fill_response(HOST_API_ERROR_SERVICE_ID, response_buffer, NO_PAYLOAD);

		if (metadata.response)
		{
			p_header = (h_api_header_t*)response_buffer;
			interface.send(response_buffer, (HEADER_LENGTH + p_header->data_length));				// Send response
			print_info(PRINT_RESPONSE, response_buffer, NO_PAYLOAD);
		}
	}
	else
	{
		LOG_DEBUG(LOG_MOD_HOST_API, "--- Header is invalid ---\n");
		print_info(PRINT_HEADER, request_buffer, NO_PAYLOAD);

		fill_response(HOST_API_ERROR_CRC, ack_buffer, NO_PAYLOAD);
		interface.send(ack_buffer, HEADER_LENGTH);													// Send nack
		print_info(PRINT_NACK, ack_buffer, NO_PAYLOAD);
	}
}


/**
 * @brief	Host API task function
 * @details	The routing task manages requests from the host, parse them and then
 * 			routes them to the relevant service, all of that using function call
 * 			to handle_single_request().
 * 			This task is being created in fw_tasks.c (as well as all other tasks)
 *
 * @return	None.
 */
void vTaskHostAPI()
{
	int32_t rc;
	rc = host_api_init();

	if (rc != HOST_API_RC_OK)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "Host API initialization failed, rc: %d\n", rc);
		return;
	}

    while (1)
    {
    	clean_buffers();

	   	rc = interface.receive(request_buffer, ONE_BYTE);								// Get first sync byte
    	if (request_buffer[0] != 0x5B)
    	{
    		LOG_DEBUG(LOG_MOD_HOST_API, "First sync byte is not 0x5B\n");
    		continue;
    	}

    	rc = interface.receive(&request_buffer[1], ONE_BYTE);							// Get second sync byte
    	if (request_buffer[1] != 0x5A)
    	{
    		LOG_DEBUG(LOG_MOD_HOST_API, "Second sync byte is not 0x5A\n");
    	    continue;
    	}

#if HOST_API_NEW_FORMAT
    	rc = interface.receive(&request_buffer[2], HEADER_LENGTH_NO_SYNC);				// Get request header - use the buffer from the point after sync bytes
#else
    	rc = interface.receive(request_buffer, HEADER_LENGTH);							// Get request header
#endif

    	handle_single_request();
    }
}
