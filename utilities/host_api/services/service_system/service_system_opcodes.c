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
 * @file service_system_opcodes.c
 *
 * @brief This file contains all supported opcodes of system service
 */

#if CONFIG_SERVICE_HOST_API_ENABLED

//****************************** Include files *********************************

#include "service_system.h"
#include "hw_reg_macro.h"
#include "syna_version.h"
#include "timers.h"
#include "aon_main_registers.h"
#include "aon.h"
#include "board.h"
#include "global_registers.h"
#include "service_uc_manager_opcodes.h"

//**************************** Macro definitions *******************************

#define HOST_API_VERSION_MAJOR_MSB				0x0
#define HOST_API_VERSION_MAJOR_LSB				0x4
#define HOST_API_VERSION_MINOR 					0x0
#define HOST_API_VERSION_PATCH 					0x0

#define HOST_API_RESET_DELAY                    (100)

#if CONFIG_MODULE_I2C_ENABLED

#define I2C_WRITE_TIMEOUT_MS                    (10)
#define I2C_READ_TIMEOUT_MS                     (100)

static i2c_controller_config_t i2c_ctrl_config =
{
    .ten_bit_addr           = false,
    .speed                  = I2C_SPEED_FAST,
    .enable_bus_clear       = false,
    .clear_stuck_sda        = false,
    .scl_stuck_timeout_ms   = 1,
    .sda_stuck_timeout_ms   = 1
};

#endif /* CONFIG_MODULE_I2C_ENABLED */

//**************************** Function definitions ****************************

int not_first_call = 0;

/**
 * @brief
 *   Reads and returns the Host API and SRSDK version to the host.
 *   On the first call, logs which UC application is currently loaded.
 *
 * Opcode: 0x1 (OPCODE_HOST_API_VERSION)
 *
 * @param  id        Command ID (unused)
 * @param  p_input   Pointer to input buffer (unused)
 * @param  p_output  Pointer to output buffer where the response is written
 *
 * @return SERVICE_SYSTEM_RC_OK Always returns success.
 */
int system_get_host_api_version(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
//	LOG_DEBUG(LOG_MOD_GENERIC, "Call %s()\n", __func__);

	h_api_header_t* header = (h_api_header_t*)p_output;
	header->data_length = 0x4;
	uint8_t* payload = (uint8_t*)&p_output[sizeof(h_api_header_t)];
	payload[0] = 0;
	payload[1] = SDK_VER_MAJOR;
	payload[2] = SDK_VER_MINOR;
	payload[3] = SDK_VER_REVISION;
	vTaskDelay(10);

	LOG_INFO(LOG_MOD_GENERIC, "SRSDK version is: %d.%d.%d\n", SDK_VER_MAJOR, SDK_VER_MINOR, SDK_VER_REVISION);
	LOG_INFO(LOG_MOD_GENERIC, "Host API version is: %d.%d.%d\n", HOST_API_VERSION_MAJOR_LSB, HOST_API_VERSION_MINOR, HOST_API_VERSION_PATCH);

	if (not_first_call)
		return SERVICE_SYSTEM_RC_OK;

	LOG_INFO(LOG_MOD_GENERIC, "Loaded applications are:\n");

    uc_get_loaded_application();

	not_first_call = 1;

	return SERVICE_SYSTEM_RC_OK;
}


/**
 * @brief  Reads a 32-bit value from a hardware register at a given address.
 *
 *         This function receives a register address from the host input buffer,
 *         reads the value at that address, and writes it to the output buffer.
 *
 * Opcode: 0x2 (OPCODE_READ_REGISTER)
 *
 * @param  id        Command ID (unused)
 * @param  p_input   Pointer to input buffer (contains header + register address)
 * @param  p_output  Pointer to output buffer where the register value will be returned
 *
 * @return SERVICE_SYSTEM_RC_OK Always returns success.
 */
int system_read_register(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	LOG_DEBUG(LOG_MOD_GENERIC, "Call %s()\n", __func__);

#pragma pack(push, 1)

	typedef struct input
	{
		h_api_header_t	header;     ///< Host API header
		uint32_t     	address;    ///< Address of the register to read
	} input_t;

#pragma pack(pop)

	uint32_t value;
	input_t p_st_input;
    /* Copy and parse input structure from input buffer */
	memcpy(&p_st_input, p_input, sizeof(input_t));
    /* Read value from hardware register */
	value = hw_reg_read(p_st_input.address);
	LOG_DEBUG(LOG_MOD_GENERIC, "address = 0x%x, value = 0x%x\n", p_st_input.address, value);
    /* Prepare output: set header and copy read value into payload */
	h_api_header_t* p_header = (h_api_header_t*)p_output;
	p_header->data_length = sizeof(uint32_t); 								// fill response data length in bytes (return type of hw_reg_read)
	memcpy(&p_output[sizeof(h_api_header_t)], &value, sizeof(uint32_t));	// copy response data to output buffer

	return SERVICE_SYSTEM_RC_OK;
}


/**
 * @brief  Writes a 32-bit value to a hardware register at the specified address.
 *
 *         The function receives a register address and value from the host input buffer,
 *         writes the value to that register, and returns a zero-length response.
 *
 * Opcode: 0x3 (OPCODE_WRITE_REGISTER)
 *
 * @param  id        Command ID (unused)
 * @param  p_input   Pointer to input buffer (contains header, address, and value)
 * @param  p_output  Pointer to output buffer where a response header is written
 *
 * @return SERVICE_SYSTEM_RC_OK on success
 */
int system_write_register(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	LOG_DEBUG(LOG_MOD_GENERIC, "Call %s()\n", __func__);

    /* Avoid unused parameter warnings */
    (void)id;
#pragma pack(push, 1)

	typedef struct input
	{
		h_api_header_t	header;    ///< Host API header
		uint32_t     	address;   ///< Register address to write to
		uint32_t     	value;     ///< Value to write
	} input_t;

#pragma pack(pop)

	input_t p_st_input;
    /* Parse input buffer into structured input */
	memcpy(&p_st_input, p_input, sizeof(input_t));
    /* Perform the register write */
	hw_reg_write(p_st_input.address, p_st_input.value);
	LOG_DEBUG(LOG_MOD_GENERIC, "address = 0x%x, value = 0x%x\n", p_st_input.address, p_st_input.value);
    /* Prepare output response (no payload, just header) */
	h_api_header_t* header = (h_api_header_t*)p_output;
	header->data_length = 0; /* No data returned for write */

	return SERVICE_SYSTEM_RC_OK;
}


/**
 * @brief  Logs which Use case (UC) application is currently loaded.
 *
 *         This function writes a zero-length response to the output buffer,
 *         and logs the currently enabled UC app based on compile-time macros.
 *
 * Opcode: 0x6 (OPCODE_GET_LOADED_APPS)
 *
 * @param  id        Command ID (unused)
 * @param  p_input   Pointer to input buffer (unused)
 * @param  p_output  Pointer to output buffer (header with zero-length response)
 *
 * @return SERVICE_SYSTEM_RC_OK on success
 */
int system_get_loaded_apps(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
    /* Optional: uncomment for debug tracing */
    //LOG_DEBUG(LOG_MOD_GENERIC, "Call %s()\n", __func__);

    /* Mark unused parameters to avoid compiler warnings */
    (void)id;
    (void)p_input;
    /* Prepare output header with no data payload */
	h_api_header_t* header = (h_api_header_t*)p_output;
	header->data_length = 0x0;
    /* Short delay before logging */
	vTaskDelay(10);

    /* Log the loaded UC application */
	LOG_INFO(LOG_MOD_GENERIC, "\nLoaded applications are:\n");

    uc_get_loaded_application();

    return SERVICE_SYSTEM_RC_OK;
}

int system_toggle_crc(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	h_api_header_t* header = (h_api_header_t*)p_output;

	header->data_length = 0x0;
	internal_opcode_toggle_crc();

	return SERVICE_SYSTEM_RC_OK;
}

/**
 * @brief  Triggers internal logic to read any pending system message.
 *
 * Opcode: 0x4 (OPCODE_READ_PENDING_MESSAGE)
 *
 * @param  id        Command ID (unused)
 * @param  p_input   Pointer to input buffer (unused)
 * @param  p_output  Pointer to output buffer (header only)
 *
 * @return SERVICE_SYSTEM_RC_OK on success
 */
int system_read_pending_message(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	h_api_header_t* header = (h_api_header_t*)p_output;

	header->data_length = 0x0;
	internal_opcode_read_pending_message();

	return SERVICE_SYSTEM_RC_OK;
}

/**
 * @brief  Configures the active interface used by the system (e.g., I2C, SPI).
 *
 * Opcode: 0x5 (OPCODE_CONFIG_ACTIVE_INTERFACE)
 *
 * @param  id        Command ID (unused)
 * @param  p_input   Pointer to input buffer (contains header + 1 byte interface ID)
 * @param  p_output  Pointer to output buffer (header only)
 *
 * @return SERVICE_SYSTEM_RC_OK on success
 */
int system_config_active_interface(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	h_api_header_t* header = (h_api_header_t*)p_output;
	uint32_t req_interface = (uint32_t)p_input[sizeof(h_api_header_t)];

	header->data_length = 0x0;
	internal_opcode_config_active_interface(req_interface);

	return SERVICE_SYSTEM_RC_OK;
}

/**
 * @brief Callback function invoked when the software reset timer expires.
 *        Triggers a system reset by writing to the appropriate reset register.
 *
 *
 *
 * @param xTimer Timer handle (unused)
 */
static void system_initiate_sw_reset_timer_cb(TimerHandle_t xTimer)
{
    (void)xTimer;  /* Unused parameter */
	aon_por_set_reset_events(AON_POR_RST_EVENT_SW_RESET_MASK);
	hw_reg_write((GLOBAL_BASE_ADDRESS + GLOBAL_RESET_TRIGGER_OFFSET), 1);

}

/**
 * @brief Initiates a software-triggered system reset using a one-shot FreeRTOS timer.
 *
 * This function creates and starts a one-shot timer that will invoke the
 * reset callback after the specified delay (in milliseconds).
 *
 * @param timer_period_ms Delay before reset trigger, in milliseconds
 */
static void system_initiate_sw_reset_with_timer(uint32_t timer_period_ms)
{
	TimerHandle_t  timer_handle = xTimerCreate(	"Timer1",             		// Text name for the task.  Helps debugging only.  Not used by FreeRTOS.
								timer_period_ms, 							// The period of the timer in ticks.
								pdFALSE,            						// The timer will not auto-reload itself when they expire.
								NULL,
								system_initiate_sw_reset_timer_cb);  					// The function to execute when the timer expires.

	if ( timer_handle == NULL ) 											// ensure timer created
	{
		LOG_ERROR(LOG_MOD_GENERIC, "CREATE TIMER ERROR!");					// The timer was not created.
	}
	else
	{
	  if ( xTimerStart( timer_handle, 0 ) != pdPASS )						// Start the timer
	  {
		  LOG_ERROR(LOG_MOD_GENERIC, "START TIMER ERROR!");					// The timer could not be set into the Active state
	  }
	  else
	  {
		  LOG_INFO(LOG_MOD_GENERIC, "Chip Reset in %d MS !!!!\n", timer_period_ms);
	  }
	}
}

/**
 * @brief Handles a software reset request from the host API.
 *
 * This function prepares the output response and schedules a delayed
 * software reset via a one-shot timer.
 *
 * Opcode: 0x7 (OPCODE_INITIATE_SW_RESET)
 *
 * @param id       Host command ID (unused)
 * @param p_input  Pointer to input buffer (unused)
 * @param p_output Pointer to output buffer for response header
 *
 * @return SERVICE_SYSTEM_RC_OK on success
 */
int system_initiate_sw_reset(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	h_api_header_t* header = (h_api_header_t*)p_output;
	uint32_t req_interface = (uint32_t)p_input[sizeof(h_api_header_t)];

	system_initiate_sw_reset_with_timer(HOST_API_RESET_DELAY);

	header->data_length = 0x0;

	return SERVICE_SYSTEM_RC_OK;
}

#if CONFIG_MODULE_I2C_ENABLED

/**
 * @brief Reads a byte from an I2C slave device register.
 *
 * Opcode: 0x9 (OPCODE_READ_I2C_REGISTER)
 *
 * @param id            Command ID (unused)
 * @param p_input       Pointer to input buffer (contains header, slave address, register address)
 * @param p_output_data Pointer to output buffer for response (contains read value and status)
 *
 * @return SERVICE_SYSTEM_RC_OK on success, or error code on failure
 */
int system_read_i2c_register(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
    (void)id; /* Unused parameter */

#pragma pack(push, 1)
    typedef struct {
        h_api_header_t header;
        uint8_t addr;
        uint8_t reg_addr;
    } input_t;
    typedef struct {
        i2c_status_en rc;
        uint8_t val;
    } output_payload_t;
#pragma pack(pop)

    const input_t* input = (const input_t*)p_input;
    h_api_header_t* header = (h_api_header_t*)p_output;
    output_payload_t* payload = (output_payload_t*)&p_output[sizeof(h_api_header_t)];
    i2c_status_en ret = I2C_OK;
    i2c_instance_en i2c_instance = board_get_i2c_instance();

    header->data_length = sizeof(output_payload_t);

    LOG_DEBUG(LOG_MOD_HOST_API, "I2C Read - Slave Addr: 0x%X, Register Addr: 0x%X\n",
        input->addr, input->reg_addr);

    if ((ret = i2c_init(i2c_instance)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "Failed to init I2C Master\n");
        payload->rc = ret;
        return SERVICE_SYSTEM_RC_OK;
    }
    if ((ret = i2c_disable(i2c_instance)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "Failed to disable I2C Master\n");
        payload->rc = ret;
        return SERVICE_SYSTEM_RC_OK;
    }
    if ((ret = i2c_controller_set_config(i2c_instance, &i2c_ctrl_config)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "Failed to set I2C config\n");
        payload->rc = ret;
        return SERVICE_SYSTEM_RC_OK;
    }
    if ((ret = i2c_controller_set_target_address(i2c_instance, input->addr)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "Failed to set I2C target address\n");
        payload->rc = ret;
        return SERVICE_SYSTEM_RC_OK;
    }
    if ((ret = i2c_enable(i2c_instance)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "Failed to enable I2C Master\n");
        payload->rc = ret;
        return SERVICE_SYSTEM_RC_OK;
    }

    uint8_t reg_addr_val = input->reg_addr;
    i2c_blocking_config_t write_config = {
        .buf = &reg_addr_val,
        .size = 1,
        .timeout = I2C_WRITE_TIMEOUT_MS,
        .send_stop = false
    };

    ret = i2c_controller_write_blocking(i2c_instance, &write_config);
    if (ret != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "I2C failed to write register address: %d\n", ret);
        payload->rc = ret;
        if (i2c_deinit(i2c_instance) != I2C_OK) {
            LOG_ERROR(LOG_MOD_HOST_API, "Failed to de-init I2C Master\n");
        }

        return SERVICE_SYSTEM_RC_OK;
    }

    i2c_blocking_config_t read_config = {
        .buf = &payload->val,
        .size = 1,
        .timeout = I2C_READ_TIMEOUT_MS,
        .send_stop = true
    };

    ret = i2c_controller_read_blocking(i2c_instance, &read_config);
    payload->rc = ret;
    if (ret != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "I2C blocking read failed: %d\n", ret);
    } else {
        LOG_DEBUG(LOG_MOD_HOST_API, "I2C Read Success - Value Read: 0x%02X\n", payload->val);
    }

    if (i2c_deinit(i2c_instance) != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "Failed to de-init I2C Master\n");
    }

    return SERVICE_SYSTEM_RC_OK;
}

/**
 * @brief Writes data to an I2C slave device register.
 *
 * Opcode: 0x8 (OPCODE_WRITE_I2C_REGISTER)
 *
 * @param id            Command ID (unused)
 * @param p_input       Pointer to input buffer (contains header, slave address, and data)
 * @param p_output_data Pointer to output buffer for response
 *
 * @return SERVICE_SYSTEM_RC_OK on success, or error code on failure
 */
int system_write_i2c_register(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
    (void)id; /* Unused parameter */

#pragma pack(push, 1)
    typedef struct {
        h_api_header_t header;
        uint8_t addr;
        uint8_t reg_addr;
        uint8_t val;
    } input_t;
    typedef struct {
        i2c_status_en rc;
    } output_payload_t;
#pragma pack(pop)

    const input_t* input = (const input_t*)p_input;
    h_api_header_t* header = (h_api_header_t*)p_output;
    output_payload_t* payload = (output_payload_t*)&p_output[sizeof(h_api_header_t)];
    i2c_status_en ret = I2C_OK;
    i2c_instance_en i2c_instance = board_get_i2c_instance();

    header->data_length = sizeof(output_payload_t);

    LOG_DEBUG(LOG_MOD_HOST_API, "I2C Write - Slave Addr: 0x%X, Register Addr: 0x%X,\
            Value: 0x%02X\n",input->addr, input->reg_addr, input->val);

    if ((ret = i2c_init(i2c_instance)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "Failed to init I2C Master\n");
        payload->rc = ret;
        return SERVICE_SYSTEM_RC_OK;
    }
    if ((ret = i2c_disable(i2c_instance)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "Failed to disable I2C Master\n");
        payload->rc = ret;
        return SERVICE_SYSTEM_RC_OK;
    }
    if ((ret = i2c_controller_set_config(i2c_instance, &i2c_ctrl_config)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "Failed to set I2C config\n");
        payload->rc = ret;
        return SERVICE_SYSTEM_RC_OK;
    }
    if ((ret = i2c_controller_set_target_address(i2c_instance, input->addr)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "Failed to set I2C target address\n");
        payload->rc = ret;
        return SERVICE_SYSTEM_RC_OK;
    }
    if ((ret = i2c_enable(i2c_instance)) != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "Failed to enable I2C Master\n");
        payload->rc = ret;
        return SERVICE_SYSTEM_RC_OK;
    }

    uint8_t write_buffer[2];
    write_buffer[0] = input->reg_addr;
    write_buffer[1] = input->val;

    i2c_blocking_config_t write_config = {
        .buf = write_buffer,
        .size = 2,
        .timeout = I2C_WRITE_TIMEOUT_MS,
        .send_stop = true
    };

    ret = i2c_controller_write_blocking(i2c_instance, &write_config);
    payload->rc = ret;
    if (ret != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "I2C master write failed: %d\n", ret);
    } else {
        LOG_DEBUG(LOG_MOD_HOST_API, "I2C Write Success\n");
    }

    if (i2c_deinit(i2c_instance) != I2C_OK) {
        LOG_ERROR(LOG_MOD_HOST_API, "Failed to de-init I2C Master\n");
    }

    return SERVICE_SYSTEM_RC_OK;
}
#endif /* CONFIG_MODULE_I2C_ENABLED */

#endif // CONFIG_SERVICE_HOST_API_ENABLED
