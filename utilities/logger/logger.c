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
* @file logger.c
* @brief logging system implementation
* @details	Logging via mailbox utility. Logging into the interface is done by user defined priority task
*/

#include <stdint.h>

#include "logger.h"
#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif
#if CONFIG_LOG_USE_HW_TIMER
#include "timer.h"
#endif /* CONFIG_LOG_USE_HW_TIMER */
#include "clk.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "dev_common.h"
#include "assert.h"
#if CONFIG_MODULE_USB_ENABLED
#include "usb.h"
#include "usb_dev.h"
#include "usb_cdc.h"
#endif
#include "mailbox.h"
#if CONFIG_MODULE_HW_SEM_ENABLED
	#include "hw_sem.h"
#endif //CONFIG_MODULE_HW_SEM_ENABLED

#if CONFIG_BT_SAMPLE_APP
#include "gpio.h"
#include "pinmux.h"
#endif

#include "board.h"

#define is_module_enabled(id)					(logger.modules.val[id / 32] & (LOGGER_MODULE_SET << (id % 32)))
#define set_module(id)							(logger.modules.val[id / 32] |= (LOGGER_MODULE_SET << (id % 32)))
#define clear_module(id)						(logger.modules.val[id / 32] &= ~(LOGGER_MODULE_SET << (id % 32)))

/// maximum size of loggers that can work in parallel
#define LOGGER_NUM_INSTANCES					2

/// defines for logger instance management
#define LOGGER_INSTANCE_IN_USE					0
#define LOGGER_INSTANCE_AVAILABLE				1

/// handle multicore HW semaphore usage
#define LOGGER_DEBUG_MULTICORE					0

/// defines related to semaphore handling (timeoutes and retrys)
#define LOGGER_HW_SEM_NUMBER_OF_RETRIES			20
#define LOGGER_HW_SEM_REQ_TIMEOUT				10			// rtos ticks
#define LOGGER_HW_SEM_TICKS_TO_WAIT				50			// delay between semaphore request retries (rtos ticks)


/// Used at first stage as a core default print
// #if SR100_CORE == SR100_CORE_CM55
#if 1
	#define CORE_IDENTIFIER						"[0]"
#elif SR100_CORE == SR100_CORE_CM4_FP
	#define CORE_IDENTIFIER						"[1]"
#else
	#define CORE_IDENTIFIER						"[x]"
#endif

/// defines for saving or retrieving vars ion case of logger_write recursion call
#define LOGGER_RECURTION_RECOVER_BUFS			0
#define LOGGER_RECURTION_SAVE_BUFS				1



/// Bit-field for all modules. used as enable/disable module logging
///	Must be aligned with LOGER_MOD defines in logger.h
typedef union modules
{
	uint32_t val[NUMBER_OF_MODULE_WORDS];
	struct st_logger_modules
	{
		unsigned generic:			1;	//	[0]
		unsigned uart_drv:			1;	//	[1]
		unsigned spi_mas_drv:		1;	//	[2]
		unsigned spi_slv_drv:		1;	//	[3]
		unsigned xspi_drv:			1;	// 	[4]
		unsigned usb_drv:			1;	// 	[5]
		unsigned gpio_drv:			1;	// 	[6]
		unsigned dma_drv:			1;	// 	[7]
		unsigned flash_drv:			1;	//	[8]
		unsigned csi_drv:			1;	//	[9]
		unsigned clk_mng:			1;  //  [10]
		unsigned mailbox:			1;  //  [11]
		unsigned i2c_mst_drv:		1;	// 	[12]
		unsigned i2c_slv_drv:		1;	// 	[13]
		unsigned i3c_drv:			1;	// 	[14]
		unsigned system:			1;	// 	[15]
		unsigned reg_sim:			1;	// 	[16]
		unsigned logger:			1;	// 	[17]
		unsigned pinmux:			1;	//  [18]
		unsigned timer:				1;	//  [19]
		unsigned inference:			1;	//	[20]
		unsigned host_api:			1;	//  [21]
		unsigned watchdog:			1;	//	[22]
		unsigned cache:				1;	//	[23]
		unsigned flash_aux:			1;	//	[24]
		unsigned mpu:				1;	//	[25]
		unsigned pmu:				1;	//	[26]
		unsigned dmem:				1;	//	[27]
		unsigned i2s:				1;	//	[28]
		unsigned sensor:			1;  //  [29]
		unsigned synai:				1;  //  [30]
		unsigned lp_sense:			1;	//	[31]
		unsigned ipc:				1;  //	[32]
		unsigned fw_update:			1;  //	[33]
		unsigned aon:				1;  //	[34]
		unsigned spi:				1;	//	[35]
		unsigned sdio:				1; 	//  [36]
		unsigned spwm:				1;  //  [37]
		unsigned can:				1;  //  [38]
		unsigned fc:				1;  //  [39]
	} modules;
} u_logger_modules;

/// configurations bit-field
typedef union
{
	unsigned int val;
	struct st_logger_conf
	{
		unsigned ascii_mode:		1;	// [0]
		unsigned encode:			1;	// [1]
		unsigned new_line:			1;	// [2]
		unsigned task_context:		1;  // [3]
	} part;
} u_logger_conf_t;

/// configurations structure
typedef struct logger_cfg
{
    u_logger_modules      modules;
    en_logger_interface   interface;
    uint8_t               level;
    u_logger_conf_t       cfg;
#if CONFIG_MODULE_UART_ENABLED
    uart_instance_en      uart_id;
#endif /* CONFIG_MODULE_UART_ENABLED */
} st_logger_cfg;

/**
 * level and module list are strings list aligned with module structures bit and level defines
 * used for adding the string into the logging buffer
 */
/// the following list is tightly coupled with logger level defines (logger.h)
static const char *level_list[] =
{
    "[ERR]", "[WRN]", "[INF]", "[DBG]", "[VER]"
};

/// the following list is tightly coupled with u_logger_modules_t and LOG_MOD_XXX defines in logger.h
static const char *module_list[] =
{
    "[GENR]", "[UART]", "[SPIM]", "[SPIS]", "[XSPI]",
    "[USB ]", "[GPIO]", "[DMA ]", "[FLSH]", "[CSI ]",
    "[CLK ]", "[MLBX]", "[I2CM]", "[I2CS]", "[I3C ]",
    "[SYS ]", "[REG ]", "[LOGR]", "[PMUX]", "[TMR ]",
    "[INFR]", "[HAPI]", "[WDT ]", "[CACH]", "[FAUX]",
    "[MPU ]", "[PMU ]", "[DMEM]", "[I2S ]", "[SNSR]",
    "[SNAI]", "[SNSE]", "[IPC ]", "[FUPD]", "[AON ]",
    "[SPI ]", "[SDIO]", "[EMMC]", "[EMMC_ISR]", "[SPWM]",
	"[EIRQ]", "[SM]", "[CAN]", "[FC]", "[LCDC]"
};

/// the following list must stay aligned with en_logger_interface in logger.h
static const char *interface_string_list[LOGGER_IF_LAST] =
{
    "LOGGER_IF_CONSOLE_TEST", "LOGGER_IF_CONSOLE",
    "LOGGER_IF_UART_0",
    "LOGGER_IF_UART_1", "LOGGER_IF_UART_1_CONSOLE",
    "LOGGER_IF_UART_LP", "LOGGER_IF_UART_LP_CONSOLE",
    "LOGGER_IF_UART_2", "LOGGER_IF_UART_2_CONSOLE",
    "LOGGER_IF_UART_3", "LOGGER_IF_UART_3_CONSOLE",
    "LOGGER_IF_USB_CDC_0", "LOGGER_IF_USB_CDC_1"
};

uint64_t logger_timer;
char * logger_test_buffer;														// for testing only! memory allocated in logger_unity_test.c
static st_logger_cfg logger;
static char header_buff[LOGGER_NUM_INSTANCES][LOGGER_MSG_HEADER_SIZE + 1];		// +1 for string end '\0'
static char timestamp[LOGGER_NUM_INSTANCES][LOGGER_HEADER_TIMESTAMP_SIZE + 1];	// +1 for string end '\0'
static MB_DEFINE(logger_mb, LOGGER_BUFFER_DEFAULT_SIZE);

static st_logger_msg log_msg[LOGGER_NUM_INSTANCES];
static char format_args_buff[LOGGER_NUM_INSTANCES][LOGGER_MAX_MSG_SIZE];
static char format_args_buff_backup[LOGGER_NUM_INSTANCES][LOGGER_MAX_MSG_SIZE];
static int logger_instance_list[LOGGER_NUM_INSTANCES];
static uint32_t system_clk_val;													// the system clock - used for timestamp calculations
static st_logger_msg msg_read;													// in use when scheduler is not running

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
static st_logger_cfg receiver;
static int receiver_instance_list[LOGGER_NUM_INSTANCES];
static MB_DEFINE(receiver_mb, LOGGER_BUFFER_DEFAULT_SIZE);
static st_logger_msg receive_msg[LOGGER_NUM_INSTANCES];
static st_logger_msg receive_read;
#endif
static SemaphoreHandle_t logger_lock;											// mutex for logger critical section
static SemaphoreHandle_t logger_instances_counter;								// semaphore for logger instances

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
static SemaphoreHandle_t receiver_lock;											// mutex for log receiver critical section
static SemaphoreHandle_t receiver_instances_counter;							// semaphore for log receiver instances
#endif
/*********************** STATIC FUNCTION DECLERATIONS ***************************/

static void __logger_handle_buffer_backup(uint8_t instance, uint8_t operation);
static void __logger_print_mb_msg(void);
static inline int __is_new_line(char buffer[]);

/********************************************************************************/
/**
 * Full header in logger.h
 */
#if CONFIG_INFRA_LOG_ROUTING_ENABLED
INIT_CODE int receiver_init()
{
	int i;
	receiver.interface = LOGGER_IF_USB_CDC_1;
	receiver.cfg.part.task_context = 0;

	receiver_lock = xSemaphoreCreateMutex();
	assert(receiver_lock != NULL);
	receiver_instances_counter = xSemaphoreCreateCounting(LOGGER_NUM_INSTANCES, LOGGER_NUM_INSTANCES);
	assert(receiver_instances_counter != NULL);

	for (i = 0; i < LOGGER_NUM_INSTANCES; i++)
		receiver_instance_list[i] = LOGGER_INSTANCE_AVAILABLE;

	mb_init((t_mailbox_st*)&MB_GET(receiver_mb), LOGGER_BUFFER_DEFAULT_SIZE, NULL, NULL);

	return LOGGER_RC_OK;
}
#endif // CONFIG_INFRA_LOG_ROUTING_ENABLED

INIT_CODE uint32_t logger_init_instance(void)
{
	switch (logger.interface)
	{
		case LOGGER_IF_CONSOLE:
			break;

		case LOGGER_IF_UART_0:
		case LOGGER_IF_UART_1:
		case LOGGER_IF_UART_1_CONSOLE:
		case LOGGER_IF_UART_2:
		case LOGGER_IF_UART_2_CONSOLE:
		case LOGGER_IF_UART_3:
		case LOGGER_IF_UART_3_CONSOLE:
		case LOGGER_IF_UART_LP:
		case LOGGER_IF_UART_LP_CONSOLE:
#if CONFIG_MODULE_UART_ENABLED
			/* Init UART driver for logger Instance. */
			if ((board_uart_init(logger.uart_id)) != UART_OK) {
				LOG_ERROR(LOG_MOD_UART, "board_uart_init() failed!\n");
				return LOGGER_RC_INTERFACE_NOT_SUPPORTED;
			}
#endif /* CONFIG_MODULE_UART_ENABLED */
			break;
		default:
			break;
	}
	return LOGGER_RC_OK;
}

INIT_CODE int logger_init(int interface, int buffer_size, int module_enable, int level, int ascii_mode)
{
	int i;

	if (level > CONFIG_LOG_LVL_LOWEST_AVAILABLE)		// temporary - until error handling system is available
	{
//		printf("error in level parameter - lower then compiled level : %d\n", level);
		return LOGGER_RC_LEVEL_NOT_COMPILED;
	}
	if (interface >= LOGGER_IF_LAST)			// temporary - until error handling system is available
	{
//		printf("error in interface parameter : %d\n", interface);
		return LOGGER_RC_INTERFACE_NOT_SUPPORTED;
	}

#if CONFIG_MODULE_UART_ENABLED
	/* Get the uart instance only if the logger interface is valid*/
	if ((interface > LOGGER_IF_CONSOLE) && (interface < LOGGER_IF_USB_CDC_0))
	{
		if ((logger.uart_id = board_get_uart_logger_instance(interface)) >= UART_COUNT)
		{
			return LOGGER_RC_INTERFACE_NOT_SUPPORTED;
		}
	}
#endif /* CONFIG_MODULE_UART_ENABLED */

	logger.interface = interface;

	if (logger_init_instance() != LOGGER_RC_OK)
	{
		return LOGGER_RC_INTERFACE_NOT_SUPPORTED;
	}

	logger.level = level;
	logger.cfg.part.ascii_mode = ascii_mode;
	logger.cfg.part.encode = ENCODE_MODE;
	logger.cfg.part.new_line = 1;
	clk_get_rate(SOC_BASE_CLK, &system_clk_val);									// used for time stamp calculation
	logger.cfg.part.task_context = 0;
	for (i = 0; i < NUMBER_OF_MODULE_WORDS; i++)
	{
		if (module_enable == LOGGER_ENABLE_ALL_MODULES)
			logger.modules.val[i] = 0xFFFFFFFF;
		else
			logger.modules.val[i] = 0x0;
	}
	logger_lock = xSemaphoreCreateMutex();
	assert(logger_lock != NULL);
	logger_instances_counter = xSemaphoreCreateCounting(LOGGER_NUM_INSTANCES, LOGGER_NUM_INSTANCES);
	assert(logger_instances_counter != NULL);

	for (i = 0; i < LOGGER_NUM_INSTANCES; i++)
		logger_instance_list[i] = LOGGER_INSTANCE_AVAILABLE;

	// create mailbox buffer:
	mb_init((t_mailbox_st*)&MB_GET(logger_mb), LOGGER_BUFFER_DEFAULT_SIZE, NULL, NULL);

    return LOGGER_RC_OK;

}

// Converts a uint64_t to a zero-padded 10-digit string
void u64_to_10_digit_str(uint64_t value, char *buf) {
    for (int i = 9; i >= 0; i--) {
        buf[i] = '0' + (value % 10);
        value /= 10;
    }
    buf[10] = '\0';  // Null-terminate
}

/**
 * Full header in logger.h
 */
int logger_write(int msg_level, int module_id, const char *format, ...)
{
	va_list args;
	uint16_t msg_size;
#if CONFIG_LOG_USE_HW_TIMER
	uint32_t count_high, count_low;
	uint64_t cycle_count;		// try use only cycle_count
#endif /* CONFIG_LOG_USE_HW_TIMER */
	int i;
	uint8_t	inst;

	va_start(args, format);
	if (module_id >= LOG_MAX_MODULES)
	{
		return LOGGER_RC_WRONG_PARAM;
	}
	if ((msg_level > logger.level) || !is_module_enabled(module_id))			// discard log if level is not supported or module is disabled
		return LOGGER_RC_OK;

#if CONFIG_LOG_USE_HW_TIMER
	timer_get_system_count(&count_low, &count_high);							// get high and low values from timer module
	cycle_count = ((uint64_t)count_high << 32) | (uint64_t)count_low;
	logger_timer = (cycle_count * LOGGER_TIMESTAMP_RESOLUTION) / system_clk_val;
#else
	logger_timer = xTaskGetTickCount();
#endif

	inst = 0;																	// when schedular is not active - logger uses only one instance
	if (logger.cfg.part.task_context == 1)										// manage instences only when called from task context
	{
		xSemaphoreTake(logger_instances_counter, portMAX_DELAY);				// test from availlable instance
		xSemaphoreTake(logger_lock, 100);										// critical section - gives the logger unique instance number
		for (i = 0; i < LOGGER_NUM_INSTANCES; i++)
		{
			if (logger_instance_list[i] == LOGGER_INSTANCE_AVAILABLE)			// assaign the first available instance number
			{
				logger_instance_list[i] = LOGGER_INSTANCE_IN_USE;
				inst = i;
				break;
			}
		}
		xSemaphoreGive(logger_lock);											// end of critical section
	}

	if (vsnprintf(format_args_buff[inst],sizeof(format_args_buff[inst]) - 1, format, args) >= LOGGER_MAX_MSG_SIZE)
	{
		strcpy(&format_args_buff[inst][strlen(format_args_buff[inst]) - 1], "\n");	// log message is partial - therefore adding \n to it
		__logger_handle_buffer_backup(inst, LOGGER_RECURTION_SAVE_BUFS);		// save current global strings
		__logger_handle_buffer_backup(inst, LOGGER_RECURTION_RECOVER_BUFS);		// retrieve global strings
	}

	msg_size = 0;

	if (logger.cfg.part.ascii_mode)												// add string header : "<timestamp>:[<core>][<level>][<module>]:"
	{
		if (logger.cfg.part.new_line)											// if previous log had new line indicator
		{
			// snprintf(timestamp[inst], LOGGER_HEADER_TIMESTAMP_SIZE + 1, "%010lld", logger_timer);														// in to string in 10 digit format
			u64_to_10_digit_str(logger_timer, timestamp[inst]);
			strncpy(header_buff[inst], timestamp[inst], LOGGER_MSG_HEADER_SIZE);																		// add timestamp
			strncpy(header_buff[inst] + strlen(header_buff[inst]), ":", LOGGER_MSG_HEADER_SIZE - strlen(header_buff[inst]));							// add ":"
			strncpy(header_buff[inst] + strlen(header_buff[inst]), CORE_IDENTIFIER, LOGGER_MSG_HEADER_SIZE - strlen(header_buff[inst]));				// add default core number
			strncpy(header_buff[inst] + strlen(header_buff[inst]), level_list[(msg_level) - 1], LOGGER_MSG_HEADER_SIZE - strlen(header_buff[inst]));	// add level
			strncpy(header_buff[inst] + strlen(header_buff[inst]), module_list[module_id],LOGGER_MSG_HEADER_SIZE - strlen(header_buff[inst]));			// add module name
			strncpy(header_buff[inst] + strlen(header_buff[inst]), ":", LOGGER_MSG_HEADER_SIZE - strlen(header_buff[inst]));							// add ":"
			msg_size += LOGGER_MSG_HEADER_SIZE;
		}
		if (msg_level == LOG_LVL_ERROR)											// assuming that error message always end with '\n'
			msg_size += (2 * strlen(LOGGER_ERROR_INDICATION));

		if ((msg_level == LOG_LVL_ERROR) &&
			(format_args_buff[inst][strlen(format_args_buff[inst]) - 1] != '\n')) {
			strcpy(&format_args_buff[inst][strlen(format_args_buff[inst])], "\n");
		}

		/* append CR in format string*/
		if (format_args_buff[inst][strlen(format_args_buff[inst]) - 1] == '\n') {
			strcpy(&format_args_buff[inst][strlen(format_args_buff[inst]) -1], "\r\n");
		}

		msg_size += strlen(format_args_buff[inst]);

		log_msg[inst].msg_header.length = msg_size; 							// +1 for the \0;

		if (msg_level == LOG_LVL_ERROR)																								// add error indication
			strncpy(log_msg[inst].data.buf +  strlen(log_msg[inst].data.buf), LOGGER_ERROR_INDICATION, LOGGER_ACTUAL_MAX_MESSAGE_SIZE - strlen(log_msg[inst].data.buf));
		if (logger.cfg.part.new_line)																								// add header
			strncpy(log_msg[inst].data.buf +  strlen(log_msg[inst].data.buf), header_buff[inst], LOGGER_ACTUAL_MAX_MESSAGE_SIZE - strlen(log_msg[inst].data.buf));
		strncpy(log_msg[inst].data.buf +  strlen(log_msg[inst].data.buf), format_args_buff[inst], LOGGER_ACTUAL_MAX_MESSAGE_SIZE - strlen(log_msg[inst].data.buf));
		if (msg_level == LOG_LVL_ERROR)																								// add error indication
			strncpy(log_msg[inst].data.buf +  strlen(log_msg[inst].data.buf), LOGGER_ERROR_INDICATION, LOGGER_ACTUAL_MAX_MESSAGE_SIZE - strlen(log_msg[inst].data.buf));
		if (mb_write(MB_GET_PTR(logger_mb), (t_st_mb_msg *)(&log_msg[inst])) != MAIL_BOX_RC_OK)
		{
			if (logger.cfg.part.task_context == 1)								// if error - break from logger, rlease logger instance and return error code
			{
				logger_instance_list[inst] = LOGGER_INSTANCE_AVAILABLE;			// release logger instance
				xSemaphoreGive(logger_instances_counter);
			}
			return LOGGER_RC_MAILBOX_WRITE_FAIL;
		}
		memset(&log_msg[inst], 0, sizeof(st_logger_msg));
		logger.cfg.part.new_line = __is_new_line(format_args_buff[inst]);
	}
	else if (logger.cfg.part.encode)
	{
		// make binary header with sync-word for encoded data
	}
	else
	{
		// make binary header with sync-word for non-encoded data
	}
	va_end(args);
	if (logger.cfg.part.task_context)
	{
		logger_instance_list[inst] = LOGGER_INSTANCE_AVAILABLE;					// release logger instance
		xSemaphoreGive(logger_instances_counter);
		xTaskNotify(logger_handle, 1, 1);										// notify the logger task that there is msg pending
	}
	else
	{
		__logger_print_mb_msg();
	}

	return LOGGER_RC_OK;
}

/**
 * Full header in logger.h
 */
void logger_activate_task_context(void)
{
	logger.cfg.part.task_context = 1;
}

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
void receiver_activate_task_context(void)
{
	receiver.cfg.part.task_context = 1;
}
#endif // CONFIG_INFRA_LOG_ROUTING_ENABLED

/**
 * @brief Disable the usageof the logger task
 */
static void logger_disable_task_context(void)
{
	logger.cfg.part.task_context = 0;
}

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
/**
 * @brief Disable the usageof the log receiver task
 */
static void receiver_disable_task_context(void)
{
	receiver.cfg.part.task_context = 0;
}
#endif // CONFIG_INFRA_LOG_ROUTING_ENABLED

/**
 * Full header in logger.h
 */
void logger_release(void)
{

	memset(&logger, 0, sizeof(logger));
	if (logger_lock != NULL)
		vSemaphoreDelete(logger_lock);
	if (logger_instances_counter != NULL)
		vSemaphoreDelete(logger_instances_counter);
	logger_lock = NULL;
	logger_instances_counter = NULL;
}

/**
 * Full header in logger.h
 */
int logger_set_level(int level)
{
	if (level > CONFIG_LOG_LVL_LOWEST_AVAILABLE)
	{
//		printf("wrong parameter - level %d is not compiled\n", level);
		return LOGGER_RC_LEVEL_NOT_COMPILED;
	}
	logger.level = level;
	return LOGGER_RC_OK;
}

/**
 * Full header in logger.h
 */
int logger_get_level(void)
{
	return logger.level;
}

/**
 * Full header in logger.h
 */
int logger_en_module(int enable, int module_id)
{
	if (module_id >= LOG_MAX_MODULES)
	{
//		printf("wrong id num %d - not supported", module_id);
		return LOGGER_RC_MODULE_NOT_SUPPORTED;
	}

	if (enable == LOGGER_MODULE_SET)
		set_module(module_id);
	else
		clear_module(module_id);
	return LOGGER_RC_OK;
}

/**
 * Full header in logger.h
 */
uint32_t *logger_get_modules_list(void)
{
	return logger.modules.val;
}

/**
 * Full header in logger.h
 */
int logger_get_interface(void)
{
	return logger.interface;
}

/**
 *	Full header in logger.h
 */
void logger_set_interface(int new_interface)
{
	LOG_WARNING(LOG_MOD_LOGGER, "Changing logger interface to %s\n", interface_string_list[new_interface]);
	logger.interface = new_interface;
}

/**
 * Full header in logger.h
 */
void logger_register_handler(TaskHandle_t handle)
{
	logger_handle = handle;
}

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
/**
 * Full header in logger.h
 */
void receiver_register_handler(TaskHandle_t handle)
{
	receiver_handle = handle;
}
#endif // CONFIG_INFRA_LOG_ROUTING_ENABLED

/**
 * Full header in logger.h
 */
void logger_task_blocking_mode()
{
	logger_disable_task_context();												// stop the logger usage of the task

	while (mb_empty(MB_GET_PTR(logger_mb)) != MAIL_BOX_RC_OK)
	{
		__logger_print_mb_msg();												// clear the mailbox after closing the task
	}

//	vTaskDelete(logger_handle);													// delete the task
}

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
/**
 * Full header in logger.h
 */
void receiver_task_blocking_mode()
{
	receiver_disable_task_context();												// stop the log receiver usage of the task

	while (mb_empty(MB_GET_PTR(logger_mb)) != MAIL_BOX_RC_OK)
	{
		__forward_log_cdc();												// clear the mailbox after closing the task
	}
}
#endif // CONFIG_INFRA_LOG_ROUTING_ENABLED

/**
 * @fn static int __is_new_line(char buffer[])
 * @brief this function test for a new line indicator
 * @return 0 when no new line indicator found, 1 when found
 */
static inline int __is_new_line(char buffer[])
{
	if (buffer[strlen(buffer) - 1] == '\n' || buffer[strlen(buffer) - 1] == '\r')
		return 1;
	return 0;
}

/**
 * @fn void __logger_handle_vars(int)
 * @brief for the case of recursion call of logger_write - save or retrieve global vars
 */
static void  __logger_handle_buffer_backup(uint8_t instance, uint8_t operation)
{
	if (operation == LOGGER_RECURTION_SAVE_BUFS)
	{
		strncpy(format_args_buff_backup[instance], format_args_buff[instance], sizeof(format_args_buff_backup[instance]));
	}
	else
	{
		strncpy(format_args_buff[instance], format_args_buff_backup[instance], sizeof(format_args_buff_backup[instance]));
	}
}

/***************************************  HW semaphore functions for UART LP  ********************************************************/
#if CONFIG_MODULE_HW_SEM_ENABLED

static int logger_req_uart_lp_hw_sem(void)
{
	if (logger.cfg.part.task_context)
		return hw_sem_req(HW_SEM_ID_UART, HW_SEM_CORE_ID, LOGGER_HW_SEM_REQ_TIMEOUT);
	else
		return hw_sem_req(HW_SEM_ID_UART, HW_SEM_CORE_ID, 0);
}

#if LOGGER_DEBUG_MULTICORE
/// Called in task context
/**
*
*/
static void error_handler_uart_hw_sem(void)
{
	switch (SR100_CORE)
	{
		case SR100_CORE_CM55:
			LOG_WARNING(LOG_MOD_LOGGER,"M4 UART hw semaphore is stuck, release by M55\n");
			hw_sem_rel(HW_SEM_ID_UART, SR100_CORE_CM4_FP);
			break;
		case SR100_CORE_CM4_FP:
			LOG_WARNING(LOG_MOD_LOGGER,"M55 UART hw semaphore is stuck, release by M4\n");
			hw_sem_rel(HW_SEM_ID_UART, SR100_CORE_CM55);
			break;
		default:
			break;
	}
	logger_uart_lp_hw_sem_req();
}
#endif

/// Called in task context
static void get_uart_hw_sem_blocking(void)
{
#if LOGGER_DEBUG_MULTICORE
	uint32_t counter = 0;
#endif
	uint32_t sem_status;

	while (1)
	{
		sem_status = hw_sem_status(HW_SEM_ID_UART);
		if (sem_status == 0 || sem_status == HW_SEM_CORE_ID)
		{
			if (logger_req_uart_lp_hw_sem() == HW_SEM_REQ_SUCCESS)
				break;
		}
#if LOGGER_DEBUG_MULTICORE
		else																	// other core holds the semaphore
		{
			if (counter == LOGGER_HW_SEM_NUMBER_OF_RETRY)
			{
				error_handler_uart_hw_sem();
				counter = 0;
				continue;
			}
			counter++;
		}
#endif
		if (logger.cfg.part.task_context)
			vTaskDelay(LOGGER_HW_SEM_TICKS_TO_WAIT);
#if LOGGER_DEBUG_MULTICORE
		else
			counter = 0;														// Can't debug when not in task context
#endif
	}
}

#endif // CONFIG_MODULE_HW_SEM_ENABLED

/***************************************************************************************************************************************/

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
/**
 * Full header in logger.h
 */
void __forward_log_cdc(void)
{
	mb_read(MB_GET_PTR(receiver_mb) , (t_st_mb_msg *)(&receive_read) ,LOGGER_ACTUAL_MAX_MESSAGE_SIZE);
	if (receive_read.msg_header.length < sizeof(t_st_mb_msg_header))
    {
		return;
    }
	// Ensure the log message ends with a newline
	if (receive_read.msg_header.length > 0 && receive_read.data.buf[receive_read.msg_header.length - 1] != '\n') {
		receive_read.data.buf[receive_read.msg_header.length] = '\n';  // Append newline to the end of the log data
		receive_read.msg_header.length++;  // Increase the size since we added a newline
	}
	switch (receiver.interface)
	{
	case LOGGER_IF_USB_CDC_1:
	{
		usb_cdc *p_cdc_dev = usb_cdc_get_device(1);
		if (usb_cdc_is_online(p_cdc_dev))
			usb_cdc_write_string_len(p_cdc_dev, receive_read.data.buf,receive_read.msg_header.length);
	}

	default:
		break;
	}
	memset(&receive_read, 0, sizeof(receive_read));
}
#endif // CONFIG_INFRA_LOG_ROUTING_ENABLED

/**
 * @fn void __logger_temp_print_mb_msg(void)
 * @brief Used only when logger task is not active. Reads single message from the logger mailbox and prints it into interface
 */
void __logger_print_mb_msg(void)
{
    mb_read(MB_GET_PTR(logger_mb) , (t_st_mb_msg *)(&msg_read) ,LOGGER_ACTUAL_MAX_MESSAGE_SIZE);
    if (msg_read.msg_header.length < sizeof(t_st_mb_msg_header))
    {
        return;
    }

    switch (logger.interface)
    {
        case LOGGER_IF_CONSOLE:
            printf("%s", msg_read.data.buf);
            break;

#if CONFIG_MODULE_UART_ENABLED
        case LOGGER_IF_UART_0:
        case LOGGER_IF_UART_1:
        case LOGGER_IF_UART_2:
        case LOGGER_IF_UART_3:
        case LOGGER_IF_UART_LP:
#if CONFIG_MODULE_HW_SEM_ENABLED
            get_uart_hw_sem_blocking();
#endif
            uart_put_blocking(logger.uart_id, msg_read.data.buf, msg_read.msg_header.length, CONFIG_LOGGER_TIMEOUT_MS, true);
#if CONFIG_MODULE_HW_SEM_ENABLED
            hw_sem_rel(HW_SEM_ID_UART, HW_SEM_CORE_ID);
#endif
            break;

        case LOGGER_IF_UART_1_CONSOLE:
        case LOGGER_IF_UART_2_CONSOLE:
        case LOGGER_IF_UART_3_CONSOLE:
#if CONFIG_MODULE_HW_SEM_ENABLED
            get_uart_hw_sem_blocking();
#endif
            uart_put_blocking(logger.uart_id, msg_read.data.buf, msg_read.msg_header.length, CONFIG_LOGGER_TIMEOUT_MS, true);
#if CONFIG_MODULE_HW_SEM_ENABLED
            hw_sem_rel(HW_SEM_ID_UART, HW_SEM_CORE_ID);
#endif
            printf("%s", msg_read.data.buf);
            break;
#endif /* CONFIG_MODULE_UART_ENABLED */

#if CONFIG_MODULE_USB_ENABLED
        case LOGGER_IF_USB_CDC_0:
        {
            usb_cdc *p_cdc_dev = usb_cdc_get_device(0);

            if (usb_cdc_is_online(p_cdc_dev))
                usb_cdc_write_string(p_cdc_dev, msg_read.data.buf);
            break;
        }

        case LOGGER_IF_USB_CDC_1:
        {
            usb_cdc *p_cdc_dev = usb_cdc_get_device(1);

            if (usb_cdc_is_online(p_cdc_dev))
                usb_cdc_write_string(p_cdc_dev, msg_read.data.buf);
            break;
        }
#endif

#if RUN_UNITY_TEST
		case LOGGER_IF_CONSOLE_TEST:
			printf("%s", msg_read.data.buf);
			strncpy(logger_test_buffer, msg_read.data.buf, LOGGER_ACTUAL_MAX_MESSAGE_SIZE);
			break;
#endif

		default:
			break;
	}
	memset(&msg_read, 0, sizeof(msg_read));
}

//*********************** LOGGER TASK ***********************/

TaskHandle_t logger_handle;														// handler for the logger task

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
TaskHandle_t receiver_handle;													// handler for the log receiver task
#endif
void vTaskLogger(void *pvParameters)
{
	logger_activate_task_context();												// notify logger that logger task is active

    while (1)
    {
    	ulTaskNotifyTake(pdTRUE, portMAX_DELAY);								// wait for logger notification

    	while (mb_empty(MB_GET_PTR(logger_mb)) != MAIL_BOX_RC_OK)
    	{
    		__logger_print_mb_msg();
    	}
    }
}

#if CONFIG_INFRA_LOG_ROUTING_ENABLED
void vTaskReceiver(void *pvParameters)
{
	receiver_activate_task_context();
	while (1)
    {
    	ulTaskNotifyTake(pdTRUE, portMAX_DELAY);								// wait for log receiver notification

    	while (mb_empty(MB_GET_PTR(receiver_mb)) != MAIL_BOX_RC_OK)
    	{
			__forward_log_cdc();
    	}
    }
}
int32_t check_idle_uart_status(int uart_id)
{

	uart_func_struct = p_uart_1_funcs;

	ARM_USART_STATUS current_uart_status = uart_func_struct->cmsis.GetStatus();
	LOG_DEBUG(LOG_MOD_UART, "=== ARM_USART_STATUS tx_busy 			= 0x%x \n", current_uart_status.tx_busy );
	LOG_DEBUG(LOG_MOD_UART, "=== ARM_USART_STATUS rx_busy 			= 0x%x \n", current_uart_status.rx_busy );
	LOG_DEBUG(LOG_MOD_UART, "=== ARM_USART_STATUS tx_underflow 		= 0x%x \n", current_uart_status.tx_underflow );
	LOG_DEBUG(LOG_MOD_UART, "=== ARM_USART_STATUS rx_overflow 		= 0x%x \n", current_uart_status.rx_overflow );
	LOG_DEBUG(LOG_MOD_UART, "=== ARM_USART_STATUS rx_break 			= 0x%x \n", current_uart_status.rx_break );
	LOG_DEBUG(LOG_MOD_UART, "=== ARM_USART_STATUS rx_framing_error	= 0x%x \n", current_uart_status.rx_framing_error );
	LOG_DEBUG(LOG_MOD_UART, "=== ARM_USART_STATUS rx_parity_error 	= 0x%x \n", current_uart_status.rx_parity_error );

	if (current_uart_status.tx_busy 		||
		current_uart_status.rx_busy 		||
		current_uart_status.tx_underflow 	||
		current_uart_status.rx_overflow 	||
		current_uart_status.rx_break		||
		current_uart_status.rx_framing_error||
		current_uart_status.rx_parity_error)
	{
		LOG_ERROR(LOG_MOD_UART,"=== Function %s Failed === \n", __func__);
		return -1;
	}
	else
	{
		LOG_DEBUG(LOG_MOD_UART,"=== Function %s Passed === \n", __func__);
		return	0;
	}
}


int32_t uart_ReceiveBlocking_dynamic(char *p_data, uint32_t max_items, uint32_t timeout, int uart_id)
{
	ARM_USART_STATUS drv_status;
	uint32_t received_bytes = 0;
	uint8_t *data_buffer = (uint8_t*)p_data;
	uart_func_struct = p_uart_1_funcs;

	// Check if uart_func_struct is valid
	if (uart_func_struct == NULL) {
		LOG_ERROR(LOG_MOD_UART, "Invalid UART function structure.\n");
		return -1;
	}

	// Receive data byte by byte until we reach the end of the message or the timeout
	while (received_bytes < max_items) {
		int status = uart_func_struct->aux.receive_blocking(&data_buffer[received_bytes], 1, timeout);
		if (status != ARM_DRIVER_OK) {
			LOG_ERROR(LOG_MOD_UART, "Error during UART receive operation\n");
			return -1;
		}

		// If you have a specific end-of-message marker (like '\n'), check for it.
		if (data_buffer[received_bytes] == '\n') {
			break;  // End of message reached
		}

		received_bytes++;
	}

	// Verify the driver status to ensure there were no errors
	drv_status = uart_func_struct->cmsis.GetStatus();
	if (drv_status.rx_busy || drv_status.rx_framing_error || drv_status.rx_overflow || drv_status.rx_parity_error || drv_status.rx_break) {
		LOG_ERROR(LOG_MOD_UART, "Driver status indicates an error during UART reception\n");
		check_idle_uart_status(uart_id);  // Handle UART errors or reset
		return -1;
	}

	// Return the number of bytes successfully received
	return received_bytes;
}

void handle_received_log(int uart_id)
{
	uint8_t	inst;
	int i;
	uint32_t received_size;
	if (receiver.cfg.part.task_context == 1)										// manage instences only when called from task context
	{
		xSemaphoreTake(receiver_instances_counter, portMAX_DELAY);				// test from availlable instance
		xSemaphoreTake(receiver_lock, 100);										// critical section - gives the logger unique instance number
		inst = 0;
		for (i = 0; i < LOGGER_NUM_INSTANCES; i++)
		{
			if (receiver_instance_list[i] == LOGGER_INSTANCE_AVAILABLE)			// assaign the first available instance number
			{
				receiver_instance_list[i] = LOGGER_INSTANCE_IN_USE;
				inst = i;
				break;
			}
		}
	}
	xSemaphoreGive(receiver_lock);											// end of critical section
	received_size = uart_ReceiveBlocking_dynamic(&receive_msg[inst].data.buf, 1024, 2000, uart_id);  // Adjust timeout if necessary
	receive_msg[inst].msg_header.length = received_size;
	if (mb_write(MB_GET_PTR(receiver_mb), (t_st_mb_msg *)(&receive_msg[inst])) != MAIL_BOX_RC_OK)
	{
		if (receiver.cfg.part.task_context == 1)								// if error - break from log receiver, release log receiver instance and return error code
		{
			receiver_instance_list[inst] = LOGGER_INSTANCE_AVAILABLE;			// release log receiver instance
			xSemaphoreGive(receiver_instances_counter);
		}

		// return LOGGER_RC_MAILBOX_WRITE_FAIL;
	}
	memset(&receive_msg[inst], 0, sizeof(st_logger_msg));
	if (receiver.cfg.part.task_context)
	{
		receiver_instance_list[inst] = LOGGER_INSTANCE_AVAILABLE;					// release log receiver instance
		xSemaphoreGive(receiver_instances_counter);
		xTaskNotify(receiver_handle, 1, 1);										// notify the log receiver task that there is msg pending
	}
	else
	{
		__forward_log_cdc();
	}
}
#endif // CONFIG_INFRA_LOG_ROUTING_ENABLED

