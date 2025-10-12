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
 * @file	hal_common.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the HAL API common to HW drivers
 *
 * @details
 */

#ifndef _HAL_COMMON_H_
#define _HAL_COMMON_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>


//************************ Macro and enum definitions **************************

/**
 * @brief	Operation modes
 */
typedef enum hal_op_mode
{
	HAL_OP_MODE_MASTER	= 0,								///< the device is working as master
	HAL_OP_MODE_SLAVE										///< the device is working as slave
} en_hal_op_mode;

/**
 * @brief	Activation status
 */
typedef enum hal_activation_status
{
    HAL_DISABLE		= 0,
	HAL_STAT_OFF	= 0,
    HAL_ENABLE		= 1,
	HAL_STAT_ON		= 1
} en_hal_activation_status;

/**
 * @brief	Directions
 */
typedef enum hal_direction
{
	HAL_DIR_INPUT = 0,										///< direction is input (read/receive)
	HAL_DIR_OUTPUT											///< direction is output (write/send/transmit)
} en_hal_direction;

/**
 * @brief	Power states
 */
typedef enum hal_power_state
{
	HAL_POWER_OFF,											///< power off: no operation possible
	HAL_POWER_LOW,											///< low Power mode: retain state, detect and signal wake-up events
	HAL_POWER_FULL											///< power on: full operation at maximum performance
} en_hal_power_state;

/**
 * @brief	Transfer methods
 */
typedef enum hal_xfer_method
{
	HAL_XFER_METHOD_BLOCK,									///< read/write data in blocking mode
	HAL_XFER_METHOD_NONBLOCK,								///< read/write data in non-blocking mode
	HAL_XFER_METHOD_DMA										///< read/write data using DMA (M2P, P2M)
} en_hal_xfer_method;

/**
 * @brief	Active modes
 */
typedef enum hal_polarity
{
	HAL_POLARITY_ACTIVE_LOW = 0,							///< polarity is active low
	HAL_POLARITY_ACTIVE_HIGH = 1							///< polarity is active high
} en_hal_polarity;

/**
 * @brief	Pull states
 */
typedef enum hal_pull_state
{
	HAL_PULL_DOWN = 0,										///< line is pulled down
	HAL_PULL_UP = 1,										///< line is pulled up
	HAL_PULL_DISABLED = 0XFF								///< line is not pulled
} en_hal_pull_state;

#define HAL_INVALID_RST_BIT					-1				///< Invalid reset bit value

/**
 * @brief	HW and SW events
 *
 * @note	Do not change macro values as they are aligned to UART driver CMSIS API
 */
#define HAL_EVENT_WRITE_COMPLETE			(1UL << 0)  	///< write/send/transmit completed
#define HAL_EVENT_READ_COMPLETE				(1UL << 1)  	///< read/receive completed
#define HAL_EVENT_TRANSFER_COMPLETE			(1UL << 2)  	///< transfer completed
#define HAL_EVENT_TX_UNDERFLOW        		(1UL << 4)		///< Transmit data not available (Synchronous Slave)
#define HAL_EVENT_RX_OVERFLOW				(1UL << 5)		///< Receive data overflow
#define HAL_EVENT_RX_TIMEOUT				(1UL << 6)		///< Receive character timeout
#define HAL_EVENT_UNKNOWN_ERROR				(1UL << 14)		///< unknown error
#define HAL_EVENT_BUSY						(1UL << 15)		///< illegal operation while device is busy
#define HAL_EVENT_TX_DMA_TRANSFER_COMPLETE	(1UL << 16)     ///< DMA Tx transfer completed
#define HAL_EVENT_RX_DMA_TRANSFER_COMPLETE	(1UL << 17)     ///< DMA Rx transfer completed
#define HAL_EVENT_TX_DMA_TRANSFER_ERROR		(1UL << 18)		///< DMA encountered an error during Tx transaction
#define HAL_EVENT_RX_DMA_TRANSFER_ERROR		(1UL << 19)		///< DMA encountered an error during Rx transaction
#define HAL_EVENT_LAST						(1UL << 19)     ///< last common event. Driver specific events should be defined as:
															///< (HAL_EVENT_LAST << 1), (HAL_EVENT_LAST << 2) etc.

/**
 * @brief	Error codes
 */
#define HAL_STATUS_OK						 0				///< operation succeeded
#define HAL_ERROR_UNKNOWN					-1				///< unspecified error
#define HAL_ERROR_BUSY						-2				///< device/instance is busy
#define HAL_ERROR_TIMEOUT					-3				///< timeout occurred
#define HAL_ERROR_UNSUPPORTED				-4				///< configuration of operation not supported
#define HAL_ERROR_PARAMETER					-5				///< parameter type or value error
#define HAL_ERROR_INSTANCE					-6				///< instance is not valid
#define HAL_ERROR_NOT_INITIALIZED			-7				///< device instance was not initialized
#define HAL_ERROR_TX_TIMEOUT				-8				///< device reached timeout during transmission
#define HAL_ERROR_RX_TIMEOUT				-9				///< device reached timeout during reception
#define HAL_ERROR_TX_BUSY					-10				///< device Tx is busy
#define HAL_ERROR_RX_BUSY					-11				///< device Rx is busy
#define HAL_ERROR_CONFIG_DMA				-12				///< DMA configuration failed
#define HAL_ERROR_FIFO_NOT_READY			-13				///< device FIFO is not ready for read or write
#define HAL_ERROR_TX_ABORT					-14				///< Tx transfer aborted
#define HAL_ERROR_LAST						-31				///< last HAL common error code. Driver specific error codes should be defined as:
															///< (HAL_ERROR_LAST - 1), (HAL_ERROR_LAST - 2) etc.

//***************************** Type definitions *******************************

/**
 * @brief	Event callback function type
 */
typedef void (*fpt_hal_event_cb)(uint32_t event_mask);		///< Pointer to event handling callback function


//*************************** Variable Declarations ****************************


//*************************** Function declarations ****************************


#ifdef __cplusplus
}
#endif

#endif /* _HAL_COMMON_H_ */
