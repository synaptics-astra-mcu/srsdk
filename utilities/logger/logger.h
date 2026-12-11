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
* @file logger.h
* @brief logging system implementation
* @details	Logging via mailbox utility. Logging into the interface is done by user defined priority task
* @bug No know bugs.
*/

#ifndef _LOGGER_H
#define _LOGGER_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup	MODULE_NAME
 * @brief	Defines for module name used by the logger macros
 * @details	All definitions represent the module bit in u_logger_modules_t (defined in logger.c) for filtering and printing module names into the log data.
 * 			must be aligned with u_logger_modules_t and with module_list in logger.c
 */
#define    LOG_MOD_GENERIC                      0
#define    LOG_MOD_UART                         1
#define    LOG_MOD_SPI_MST                      2
#define    LOG_MOD_SPI_SLV                      3
#define    LOG_MOD_XSPI                         4
#define    LOG_MOD_USB                          5
#define    LOG_MOD_GPIO                         6
#define    LOG_MOD_DMA                          7
#define    LOG_MOD_FLASH                        8
#define    LOG_MOD_CSI                          9
#define    LOG_MOD_CLOCK                        10
#define    LOG_MOD_MAILBOX                      11
#define    LOG_MOD_I2C_MST                      12
#define    LOG_MOD_I2C_SLV                      13
#define    LOG_MOD_I3C                          14
#define    LOG_MOD_SYSTEM                       15
#define    LOG_MOD_REG_SIM                      16
#define    LOG_MOD_LOGGER                       17
#define    LOG_MOD_PINMUX                       18
#define    LOG_MOD_TIMER                        19
#define    LOG_MOD_INFERENCE                    20
#define    LOG_MOD_HOST_API                     21
#define    LOG_MOD_WATCHDOG                     22
#define    LOG_MOD_CACHE                        23
#define    LOG_MOD_FLASH_AUX                    24
#define    LOG_MOD_MPU                          25
#define    LOG_MOD_PMU                          26
#define    LOG_MOD_DMEM                         27
#define    LOG_MOD_I2S                          28
#define    LOG_MOD_SENSOR                       29
#define    LOG_MOD_SYNAI                        30
#define    LOG_MOD_LP_SENSE                     31
#define    LOG_MOD_IPC                          32
#define    LOG_MOD_FW_UPDATE                    33
#define    LOG_MOD_AON                          34
#define    LOG_MOD_SPI                          35
#define    LOG_MOD_SDIO                         36
#define    LOG_MOD_EMMC                         37
#define    LOG_MOD_EMMC_ISR                     38
#define    LOG_MOD_SPWM                         39
#define    LOG_MOD_SYS_MGR						40
#define    LOG_MOD_DMIC							41
#define	   LOG_MOD_CAN                          42
#define	   LOG_MOD_FC                           43
#define    LOG_MOD_LCDC                         44
#define    LOG_MAX_MODULES                      45

/// Logger levels defines
#define 	LOG_LVL_NONE 						0
#define 	LOG_LVL_ERROR 						1
#define 	LOG_LVL_WARNING 					2
#define 	LOG_LVL_INFO 						3
#define 	LOG_LVL_DEBUG 						4
#define 	LOG_LVL_VERBOS 						5
#if CONFIG_INFRA_LOGGER_ENABLED

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include "mailbox.h"
#include "Driver_Common.h"
#include "FreeRTOS.h"
#include "task.h"

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
#include "uart.h"
#endif
#if REMOVE_SEMIHOSTING_USAGE
#ifdef assert
	#undef assert
#endif
#define assert(...) do{} while(0)

#ifdef printf
	#undef printf
#endif
#define printf(...) do{} while(0)

#ifdef exit
	#undef exit
#endif
#define exit(...) do{} while(0)

#endif // REMOVE_SEMIHOSTING_USAGE


///	logger_init modules set defines
#define 	LOGGER_DISABLE_ALL_MODULES			0
#define 	LOGGER_ENABLE_ALL_MODULES			1

/// number of words used for u_logger_modules
#define NUMBER_OF_MODULE_WORDS					((LOG_MAX_MODULES / 32) + 1)

/// logger data format
#define LOGGER_MODE_BINARY						0
#define LOGGER_MODE_ASCII						1

/// default init values
#define LOGGER_DEFAULT_MODE						LOGGER_MODE_ASCII

///Used to compile up to specific level. define NONE to disable the logger.
#ifndef CONFIG_LOG_LVL_LOWEST_AVAILABLE
	#define CONFIG_LOG_LVL_LOWEST_AVAILABLE			LOG_LVL_VERBOS
#endif

/// Used to define the binary header sync word for the post build DB create script
#define ENCODE_MODE								0

/// The max size of logger msg (bytes)
#define LOGGER_MAX_MSG_SIZE						500				// Internal implementation - must be over 100

/// temporary - constant size until init function malloc issue solve
#define LOGGER_BUFFER_DEFAULT_SIZE				(1024)			// must be larger then LOGGER_MAX_MSG_SIZE

/// Error codes
#define LOGGER_RC_OK   						 	0
#define	LOGGER_RC_MAILBOX_WRITE_FAIL  		 	(ARM_DRIVER_ERROR_SPECIFIC - 20)
#define	LOGGER_RC_MAILBOX_ALLOCATION_FAIL    	(ARM_DRIVER_ERROR_SPECIFIC - 21)
#define	LOGGER_RC_MODULE_NOT_SUPPORTED 		 	(ARM_DRIVER_ERROR_SPECIFIC - 22)
#define	LOGGER_RC_INTERFACE_NOT_SUPPORTED 	 	(ARM_DRIVER_ERROR_SPECIFIC - 23)
#define	LOGGER_RC_LEVEL_NOT_COMPILED 		 	(ARM_DRIVER_ERROR_SPECIFIC - 24)
#define	LOGGER_RC_WRONG_PARAM 				 	(ARM_DRIVER_ERROR_SPECIFIC - 25)

/// printable string for indicating an error - will be printed before and after error (ascii mode only)
#define	LOGGER_ERROR_INDICATION						"****************\n"

/// header size defines
#define LOGGER_HEADER_TIMESTAMP_SIZE			10
#define LOGGER_HEADER_MODULE_SIZE				6				// 4 chars and brackets
#define	LOGGER_HEADER_LEVEL_SIZE				5				// 3 chars and brackets
#define LOGGER_HEADER_CORE_SIZE					3				// one digit and brackets
#define LOGGER_HEADER_COLON						1				// after timestamp and end of header

/// Size of message header used in ASCII mode (include end of string char).
#define LOGGER_MSG_HEADER_SIZE					(LOGGER_HEADER_TIMESTAMP_SIZE + LOGGER_HEADER_CORE_SIZE + LOGGER_HEADER_LEVEL_SIZE + LOGGER_HEADER_MODULE_SIZE +  (2 * LOGGER_HEADER_COLON))

/// Defines the maximum message size - the maximum size data buffer of each mailbox message
#define LOGGER_ACTUAL_MAX_MESSAGE_SIZE			(LOGGER_MAX_MSG_SIZE + LOGGER_MSG_HEADER_SIZE + 2 * sizeof(LOGGER_ERROR_INDICATION))

//// Define the resolution of the logger timestamp - frequency of logger timestamp
#define LOGGER_TIMESTAMP_RESOLUTION				1000000

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
static const st_uart_api_funcs *uart_func_struct;
#endif
/**
 * @enum logger interfaces
 * @brief output interfaces for the logger
 */
typedef enum
{
    LOGGER_IF_CONSOLE_TEST      = 0,
    LOGGER_IF_CONSOLE           = 1,
    LOGGER_IF_UART_0            = 2,
    LOGGER_IF_UART_1            = 3,
    LOGGER_IF_UART_1_CONSOLE    = 4,           /* both printf and UART1 */
    LOGGER_IF_UART_LP           = 5,
    LOGGER_IF_UART_LP_CONSOLE   = 6,           /* both printf and LP_UART */
    LOGGER_IF_UART_2            = 7,
    LOGGER_IF_UART_2_CONSOLE    = 8,
    LOGGER_IF_UART_3            = 9,
    LOGGER_IF_UART_3_CONSOLE    = 10,
    LOGGER_IF_USB_CDC_0         = 11,
    LOGGER_IF_USB_CDC_1         = 12,
    LOGGER_IF_LAST              = 13
} en_logger_interface;

/**
 * @enum 		logger_module_en_params
 * @brief 		used as parameters for logger_en_module
 */
enum logger_module_en_params
{
    LOGGER_MODULE_CLEAR         = 0,
    LOGGER_MODULE_SET           = 1
};

///	data structure for mailbox message
typedef struct st_logger_msg_data
{
    char buf[LOGGER_ACTUAL_MAX_MESSAGE_SIZE];
} st_logger_msg_data;

/// mailbox message structure
typedef struct st_logger_msg_format
{
    t_st_mb_msg_header msg_header;
    st_logger_msg_data data;
} st_logger_msg;


//extern struct st_mailbox* logger_mb;
#if CONFIG_INFRA_LOG_ROUTING_ENABLED
extern TaskHandle_t receiver_handle;							// handler for the Receiver task
#endif
extern TaskHandle_t logger_handle;								// handler for the logger task
extern TaskHandle_t shell_handle;								// handler for the logger task
extern TaskHandle_t shell_demo_handle;								// handler for the logger task
extern char * logger_test_buffer;								// buffer for unity testing - allocation is done in logger_unity_test.c


/**
 * @brief	parse log data into mailbox buffer, either in regular mode format (binary header with sync-word)
 * 			or ASCII mode format (ASCII chars without sync)
 * @details	current phase (first):
 * 					- support ASCII mode only
 * 					- print directly via printf
 * 					- no support in any kind of filtering
 * @param 	msg_level		values 1-5, used for printing and filtering by severity level
 * @param	module_bit		used to print and filter by modules
 * @param	format			+args, printable data (printf like)
 */
int logger_write(int msg_level, int module_id, const char *format, ...);

/**
 * @brief	int function for the logger - allocate mailbox buffer and sets parameters
 *
 * @param interface			output interface for the logger - reading the buffer via RTOS task into the interface
 * @param bufer_size
 * @param module_enable		mask for modules to be printed
 * @param level				lower level to be printed - from compiled levels
 * @param ascii_mode		enable/disable ascii mode - when disable - binary header is added
 * @return	0 - success
 * 			negative value - fail
 */
int logger_init(int interface, int buffer_size, int module_enable, int level, int ascii_mode);

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
/**
 * @brief int function for the log receiver - allocate mailbox buffer and sets parameters
 * @return	0 - success
 * 			negative value - fail
 */
int receiver_init();
#endif

/**
 * @brief terminate logger buffer - mailbox module
 */
void logger_release(void);

/**
 * @brief sets the lower level of printed data
 *
 * @param level
 * @return 0 - success
 * 		   negative value - fail (trying to set level lower then compiled level)
 */
int logger_set_level(int level);

/**
 * @brief 	return the lowest level that printed (runtime level)
 */

int logger_get_level(void);

/**
 * @brief enable or disable modules from print
 *
 * @param 	enable  0 - disable
 * 					1 -enable
 * @param 	module_id
 * @return  0 - success
 * 			negative value - fail - invalid module id
 */
int logger_en_module(int enable, int module_id);

/**
 * @brief return the module list that enabled for print
 */
uint32_t *logger_get_modules_list(void);

/**
 * @brief return the logger interface for output
 */
int logger_get_interface(void);

/**
 * @brief change the logger output interface. prints to the old interface a message about the change
 */
void logger_set_interface(int new_interface);

/**
 * @brief Notify the logger that the logger task is active
 */
void logger_activate_task_context(void);

/**
 * @brief Register the logger task handler
 */
void logger_register_handler(TaskHandle_t handle);

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
/**
 * @brief Register the receiver task handler
 */
void receiver_register_handler(TaskHandle_t handle);
#endif

/**
 * @brief logger task - manage loger mailbox prints into configured interface
 */
void vTaskLogger(void *pvParameters);
void vTaskShell(void *pvParameters);
void vTaskShell_demo(void *pvParameters);
#define debug_printf(fmt, ...) \
    LOG_DEBUG(LOG_MOD_UART, fmt, ##__VA_ARGS__)

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
/**
 * @brief log receiver task - manage log receiver mailbox prints into configured interface
 */
void vTaskReceiver(void *pvParameters);

/**
 * @brief get uart status
 * @param	uart_id
 * @return	uart status
 */
int32_t check_idle_uart_status(int uart_id);

/**
 * @brief uart_ReceiveBlocking_dynamic - Reveives the data via UART Dynamically
 * @param	p_data - data buffer pointer
 * @param	max_items - Maximum read buffer size
 * @param	timeout - maximum read timeout
 * @param	uart_id - uart id (1 or 0)
 */
int32_t uart_ReceiveBlocking_dynamic(char *p_data, uint32_t max_items, uint32_t timeout, int uart_id);

/**
 * @brief handle_received_log - Handles the received log data
 * @param	uart_id - uart id (1 or 0)
 */
void handle_received_log(int uart_id);

/**
 * @brief
 */
void __forward_log_cdc(void);

/**
 * @brief disable usage of log receiver task
 */
void receiver_task_blocking_mode();
#endif // CONFIG_INFRA_LOG_ROUTING_ENABLED

/**
 * @brief disable usage of logger task
 */
void logger_task_blocking_mode();

/**
 * @def LOG_MACROS
 * @brief Used to compile only specific levels for logging - as determine by CONFIG_LOG_LVL_LOWEST_AVAILABLE
 */

#if CONFIG_LOG_LVL_LOWEST_AVAILABLE >= LOG_LVL_ERROR
	#define	LOG_ERROR(module_id, ...)			logger_write(LOG_LVL_ERROR, module_id, __VA_ARGS__)
#else
	#define	LOG_ERROR(module_id, ...)			do{} while(0)
#endif

#if CONFIG_LOG_LVL_LOWEST_AVAILABLE >= LOG_LVL_WARNING
	#define	LOG_WARNING(module_id, ...)			logger_write(LOG_LVL_WARNING,module_id, __VA_ARGS__)
#else
	#define	LOG_WARNING(module_id, ...)			do{} while(0)
#endif

#if CONFIG_LOG_LVL_LOWEST_AVAILABLE >= LOG_LVL_INFO
	#define	LOG_INFO(module_id, ...)			logger_write(LOG_LVL_INFO,module_id, __VA_ARGS__)
#else
	#define	LOG_INFO(module_id, ...)			do{} while(0)
#endif

#if CONFIG_LOG_LVL_LOWEST_AVAILABLE >= LOG_LVL_DEBUG
	#define	LOG_DEBUG(module_id, ...)			logger_write(LOG_LVL_DEBUG, module_id, __VA_ARGS__)
#else
	#define	LOG_DEBUG(module_id, ...)			do{} while(0)
#endif

#if CONFIG_LOG_LVL_LOWEST_AVAILABLE >= LOG_LVL_VERBOS
	#define	LOG_VERBOS(module_id, ...)			logger_write(LOG_LVL_VERBOS, module_id, __VA_ARGS__)
#else
	#define	LOG_VERBOS(module_id, ...)			do{} while(0)
#endif

#elif CONFIG_BL_LOGGER_ENABLED
/**
 * @brief Print debug message
 *
 * @param fmt Format string
 * @param ... Variable arguments
 */
extern void p_utils_dbg_msg(const char *fmt, ...);

#define LOG_ERROR(module_id, ...)           p_utils_dbg_msg(__VA_ARGS__)
#define LOG_WARNING(module_id, ...)         p_utils_dbg_msg(__VA_ARGS__)
#define LOG_INFO(module_id, ...)            p_utils_dbg_msg(__VA_ARGS__)
#define LOG_DEBUG(module_id, ...)           do{} while(0)
#define LOG_VERBOS(module_id, ...)          do{} while(0)

#else
	#include <stdio.h>
	#include <stdarg.h>

	static inline void logger_task_blocking_mode() {}
	static inline void logger_set_level(int level) {}

	static inline void LOG_ERROR(unsigned int module_id, char *format, ...)
	{
		va_list args;

		va_start(args, format);
		vprintf(format, args);
		va_end(args);
	}

	static inline void LOG_WARNING(unsigned int module_id, const char *format, ...)
	{
		va_list args;

		va_start(args, format);
		vprintf(format, args);
		va_end(args);
	}

	static inline void LOG_INFO(unsigned int module_id, const char *format, ...)
	{
		va_list args;

		va_start(args, format);
		vprintf(format, args);
		va_end(args);
	}

	static inline void LOG_DEBUG(unsigned int module_id, const char *format, ...)
	{
		va_list args;

		va_start(args, format);
		vprintf(format, args);
		va_end(args);
	}

	static inline void LOG_VERBOS(unsigned int module_id, const char *format, ...)
	{
		va_list args;

		va_start(args, format);
		vprintf(format, args);
		va_end(args);
	}
#endif // CONFIG_INFRA_LOGGER_ENABLED

#ifdef __cplusplus
}
#endif

#endif // LOGGER_H
