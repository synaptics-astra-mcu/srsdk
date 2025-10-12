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
 * @defgroup	DEVICE_HAL_COMMON	Common Device Layer Definitions
 * @ingroup	DEVICE_HAL_DEF
 * @brief	common definitions for device layer (@ref dev_common.h)
 *
 * @{
 *
 * @file
 * @brief	header file to define common definitions for device layer
 * @details	Here in this file provide definitions that need by other
 * 	devices in device layer
 */

#ifndef _DEVICE_HAL_COMMON_H_
#define _DEVICE_HAL_COMMON_H_

#include <stdint.h>
#include "fw_bit_defs.h"
#include "global_registers.h"
#include "hw_reg_macro.h"
#include "Driver_Common.h"


/**
 * @defgroup	DEVICE_HAL_COMMON_DEVSTATE	Common Device State
 * @ingroup	DEVICE_HAL_COMMON
 * @brief	definitions for device state
 * @details	here defines macros for device open/close,
 * 	device working good/error, used in
 * 	@ref DEVICE_HAL_UART, @ref DEVICE_HAL_SPI,
 * 	@ref DEVICE_HAL_IIC, @ref DEVICE_HAL_GPIO
 * @{
 */
/*
 * macros for device open and close state
 */
#define DEV_CLOSED                              (0)     /*!< Indicate that device was closed */
#define DEV_OPENED                              (1)     /*!< Indicate that the device was opened */

/*
 * macros for device good and error state
 */
#define DEV_GOOD                                (0)     /*!< Indicate device is good */
#define DEV_ERROR                               (1)     /*!< Indicate device error */
/** @} */

/**
 * @defgroup	DEVICE_HAL_COMMON_DEVMTHD	Common Device Working Method
 * @ingroup	DEVICE_HAL_COMMON
 * @brief	definitions for device working method(interrupt or poll)
 * @details	here defines macros for working method,
 * 	interrupt or poll method,used in
 * 	@ref DEVICE_HAL_UART, @ref DEVICE_HAL_SPI,
 * 	@ref DEVICE_HAL_IIC, @ref DEVICE_HAL_GPIO
 * @{
 */
/*
 * macros for device working method
 */
#define DEV_POLL_METHOD                         (0)     /*!< Indicate that the device running in poll method */
#define DEV_INTERRUPT_METHOD                    (1)     /*!< Indicate that the device running in interrupt method */
/** @} */

/**
 * @defgroup	DEVICE_HAL_COMMON_DEVMODE	Common Device Working Mode
 * @ingroup	DEVICE_HAL_COMMON
 * @brief	definitions for device working mode(master or slave)
 * @details	here defines macros for working mode,
 * 	Master or Slave mode,used in
 * 	@ref DEVICE_HAL_IIC, @ref DEVICE_HAL_SPI.
 * @{
 */
/*
 * macros for device working mode
 */
#define DEV_MASTER_MODE                         (0)     /*!< Indicate that the device working as master */
#define DEV_SLAVE_MODE                          (1)     /*!< Indicate that the device working as slave */
/** @} */

/**
 * @defgroup	DEVICE_HAL_COMMON_DEVSTATUS	Common Device Status
 * @ingroup	DEVICE_HAL_COMMON
 * @brief	definitions for device status, 1 bit for 1 function
 * @{
 */
#define DEV_DISABLED                            (0)             /*!< Bit 0 for device enabled state, disabled */
#define DEV_ENABLED                             (1 << 0)        /*!< Bit 0 for device enabled state, enabled */
#define DEV_IN_TX                               (1 << 1)        /*!< Bit 1 for device in transmit state */
#define DEV_IN_RX                               (1 << 2)        /*!< Bit 2 for device in receive state */
#define DEV_IN_XFER                             (1 << 3)        /*!< Bit 3 for device in transfer state */
#define DEV_IN_TX_ABRT                          (1 << 4)        /*!< Bit 4 for device in transmit abort state */
#define DEV_IN_RX_ABRT                          (1 << 5)        /*!< Bit 5 for device in receive abort state */
#define DEV_IN_XFER_ABRT                        (1 << 6)        /*!< Bit 6 for device in transfer abort state */
/** @} */

/**
 * @defgroup	DEVICE_HAL_COMMON_DEVID		Common Device ID
 * @ingroup	DEVICE_HAL_COMMON
 * @brief	definitions for device id,
 *	used in GPIO/UART/IIC/SPI/WNIC object identification.
 * @{
 */
typedef enum dev_id {
	DEV_ID_0        = 0,            /*!< Device ID as 0, which is the first ID */
	DEV_ID_1        = 1,            /*!< Device ID as 1 */
	DEV_ID_2        = 2,            /*!< Device ID as 2 */
	DEV_ID_3        = 3,            /*!< Device ID as 3 */
	DEV_ID_4        = 4,            /*!< Device ID as 4 */
	DEV_ID_5        = 5,            /*!< Device ID as 5 */
	DEV_ID_6        = 6,            /*!< Device ID as 6 */
	DEV_ID_7        = 7,            /*!< Device ID as 7 */
	DEV_ID_8        = 8,            /*!< Device ID as 8 */
	DEV_ID_9        = 9,            /*!< Device ID as 9 */
	DEV_ID_10       = 10,           /*!< Device ID as 10 */
	DEV_ID_INV      = 0xFFFFFFFF    /*!< Invalid Device ID */
} DEV_ID;
/** Device ID definition, start from 0 */
#define DEV_ID_DEF(id)                  (id)
/** @} */

/**
 * Invalid Interrupt Vector Number
 * When interrupt number is set to this value,
 * all interrupt related function in the device
 * driver source code shouldn't be called,
 * that means the interrupt processing maybe done
 * in outside of device driver, maybe done in the device
 * object instantiation
 */
#define DEV_INTNO_INVALID               (0xFFFFFFFF)

/**
 * @defgroup	DEVICE_HAL_COMMON_DEFCMD	Common Device Defining Command
 * @ingroup	DEVICE_HAL_COMMON
 * @brief	definitions for defining command code
 * @details	here defines macros to define command code,
 * 	in system code, use @ref DEV_SET_SYSCMD to define command code.
 * 	in user code, use @ref DEV_SET_USRCMD to define command code.
 * 	So that there will be no conflicts in system and user defined command code.
 * 	this used used in
 * 	@ref DEVICE_HAL_UART, @ref DEVICE_HAL_SPI,
 * 	@ref DEVICE_HAL_IIC, @ref DEVICE_HAL_GPIO,
 *     	and in user code
 * @{
 */

/**
 * macros for control command base
 */
#define DEV_SYS_CMDBSE                          (0x00000000)                    /*!< default system device control command base(defined by embARC) */
#define DEV_USR_CMDBSE                          (0x80000000)                    /*!< default user device control command base(defined by user) in user implementing */
#define DEV_SET_SYSCMD(cmd)                     (DEV_SYS_CMDBSE | (cmd))        /*!< set device system control command */
#define DEV_SET_USRCMD(cmd)                     (DEV_USR_CMDBSE | (cmd))        /*!< set device user control command */

#define CONV2VOID(param)                        ((void *)(param))               /*!< convert param into void * type */
/** @} */

/**
 * Common Device Buffer Structure
 */
typedef struct dev_buffer
{
	void *buf;      /*!< buffer pointer */
	uint32_t len;   /*!< buffer length in bytes */
	uint32_t ofs;   /*!< current offset in buffer */
} DEV_BUFFER;

/** Init device buffer */
#define DEV_BUFFER_INIT(devbuf, buffer, size)	\
{ 												\
	(devbuf)->buf = (void *)(buffer);			\
	(devbuf)->len = (uint32_t)(size);			\
	(devbuf)->ofs = (uint32_t)(0);				\
}

/**
 * Device callback function typedef.
 * This is usually used in device callback settings,
 * and ptr should be the device object pointer,
 * such as DEV_IIC
 */
typedef void (*DEV_CALLBACK) (void *ptr);


////////////////////// Additional Definitions by Synaptics /////////////////////

/// General macros, should be provided by the system
#ifndef MIN
#define MIN(a, b)							((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b)							((a) > (b) ? (a) : (b))
#endif
#define ABS(a)              				((a) > (0) ? (a) : (-(a)))

#define INIT_CODE							__attribute__( ( section( "init_code" ) ) )
#define ISR_CODE							__attribute__( ( section( "isr_code" ) ) )

//Defining memory attributes
#if defined(__ARMCC_VERSION)
#define NO_INIT_ATTRIBUTE 	 	 			__attribute__((used, section(".bss.NoInit")))
#else
#define NO_INIT_ATTRIBUTE 	 	 			__attribute__((used, section(".bssNoInit")))
#endif

#define NON_CACHED_ATTRIBUTE 	  			__attribute__((used, section(".nonCached")))

#define NON_CACHED_ATTRIBUTE_1024 	 	 	__attribute__ ((section(".nonCached"),aligned (1024)))
#define NON_CACHED_ATTRIBUTE_32				__attribute__ ((section(".nonCached"),aligned (32)))

#define SRAM_DATA_ATTRIBUTE					__attribute__((used, section(".sram.data")))
#define SRAM_DATA_ATTRIBUTE_16				__attribute__((used, section(".sram.data"), aligned(16)))

#define DEV_LOOP_GUARD_MAX_COUNT			10000


/*
 * Device working mode
 */
#define DEV_OP_SEND							(1)     		/*!< Indicate that the current operation is send/transmit */
#define DEV_OP_RECEIVE						(2)     		/*!< Indicate that the current operation is receive */

/*
 * Device interrupt status bits
 */
#define DEV_GINT_DISABLED					(0)             /*!< interrupt disabled for control iic irq/fiq */
#define DEV_GINT_ENABLE						(1 << 0)        /*!< interrupt enabled for control iic irq/fiq */
#define DEV_TXINT_ENABLE					(1 << 1)        /*!< interrupt enabled for control transmit process */
#define DEV_RXINT_ENABLE					(1 << 2)        /*!< interrupt enabled for control transmit process */

/*
 * Device error codes (in addition to CMSIS errors)
 */
#define DEV_ERROR_NOT_INITIALIZED			(ARM_DRIVER_ERROR_SPECIFIC - 1)		///< device instance was not initialized
#define DEV_ERROR_TX_TIMEOUT				(ARM_DRIVER_ERROR_SPECIFIC - 2)		///< device reached timeout during transmission
#define DEV_ERROR_RX_TIMEOUT				(ARM_DRIVER_ERROR_SPECIFIC - 3)		///< device reached timeout during reception
#define DEV_ERROR_TX_BUSY					(ARM_DRIVER_ERROR_SPECIFIC - 4)		///< device Tx is busy
#define DEV_ERROR_RX_BUSY					(ARM_DRIVER_ERROR_SPECIFIC - 5)		///< device Rx is busy
#define DEV_ERROR_CONFIG_DMA				(ARM_DRIVER_ERROR_SPECIFIC - 6)		///< DMA configure failed
#define DEV_ERROR_FIFO_NOT_READY			(ARM_DRIVER_ERROR_SPECIFIC - 7)		///< device FIFO is not ready for read or write
#define DEV_ERROR_TX_ABORT					(ARM_DRIVER_ERROR_SPECIFIC - 8)		///< Tx transfer aborted


//**************************** Function definitions ****************************

/**
 * @brief	Reset a peripheral device
 *
 * @param	reset_bit -	bit location of the device in the peripheral reset register
 * @return	success/error code
 */
static inline int32_t dev_software_reset(uint8_t reset_bit)
{
	uint32_t reset_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_APB_PERIF_RST_OFFSET;
	uint32_t reset_stat_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_APB_PERIF_RST_STS_OFFSET;
	uint32_t loop_cnt = 0;									// loop guard

	/// issue a reset of the device
	hw_reg_write_field(reset_reg_addr, reset_bit, 1, 1);

	/// wait for reset process to complete
	while (hw_reg_read_field(reset_stat_reg_addr, reset_bit, 1) == 0)
	{
		if (++loop_cnt > DEV_LOOP_GUARD_MAX_COUNT)			// reached timeout?
			return ARM_DRIVER_ERROR_TIMEOUT;
	}

	/// clear the bit in the reset and status registers
	hw_reg_write_field(reset_stat_reg_addr, reset_bit, 1, 0);
	hw_reg_write_field(reset_reg_addr, reset_bit, 1, 0);

	return ARM_DRIVER_OK;
}


/** @} */
#endif /* _DEVICE_HAL_COMMON_H_ */
