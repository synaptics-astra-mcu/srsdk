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
 * @file	hal_common_internal.h
 *
 * @brief	This file contains definitions, variable and function declarations of the
 * 		 	HAL API common to HW drivers which are not exported to external clients
 *
 * @details
 */

#ifndef _HAL_COMMON_INTERNAL_H_
#define _HAL_COMMON_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include <stdint.h>


//************************ Macro and enum definitions **************************

/**
 * @brief	Driver version macro
 */
#define HAL_VERSION_MAJOR_MINOR(major, minor)	(((major) << 8) | (minor))

/**
 * @brief	General macros (should be provided by the system)
 */
#ifndef MIN
	#define MIN(a, b)							((a) < (b) ? (a) : (b))
	#define MAX(a, b)							((a) > (b) ? (a) : (b))
	#define ABS(a)              				((a) > (0) ? (a) : (-(a)))
#endif

/**
 * @brief	Bit manipulation commands
 */
#ifndef EXTRACT_BIT_U64
	#define EXTRACT_BIT_U64(n,X) 				((X & (1ULL << n)) >> n) ///< Extract Nth bit from a 64-bit number: X
#endif
#ifndef SET_BIT_U64
	#define SET_BIT_U64(bit_index) 				(1ULL << (bit_index))	 ///< Set Nth bit of a 64-bit number to be: 1
#endif

/**
 * @brief	Code sections
 */
#ifndef INIT_CODE
	#define INIT_CODE							__attribute__( ( section( "init_code" ) ) )
#endif
#ifndef ISR_CODE
	#define ISR_CODE							__attribute__( ( section( "isr_code" ) ) )
#endif

/**
 * @brief	Max value for loop guard counter
 */
#define HAL_LOOP_GUARD_MAX_COUNT				10000

/**
 * @brief	Invalid interrupt vector number
 */
#define HAL_INT_NUM_INVALID						0xFFFFFFFF

/**
 * @brief	Interrupt status bits
 */
typedef enum hal_int_status
{
	HAL_GINT_DISABLE	= (0),								///< interrupt disabled for device control
	HAL_GINT_ENABLE		= (1 << 0),							///< interrupt enabled for device control
	HAL_TX_INT_ENABLE	= (1 << 1),							///< interrupt enabled for transmit process
	HAL_RX_INT_ENABLE	= (1 << 2)							///< interrupt enabled for receive process
} en_hal_int_status;

/**
 * @brief	API type used by the client (API used for init function)
 */
typedef enum hal_api_type
{
	HAL_API_HAL,											///< active API is HAL
	HAL_API_CMSIS,											///< active API is CMSIS
	HAL_API_OTHER											///< active API is another API
} en_hal_api_type;


//***************************** Type definitions *******************************

/**
 * @brief	Data buffer Structure
 */
typedef struct hal_data_buf
{
	void		*addr;      								///< buffer start address
	uint32_t	len;										///< buffer length in bytes
	uint32_t	offset;										///< current offset in buffer
} st_hal_data_buf;

/**
 * @brief	Instance status
 */
typedef struct hal_inst_status
{
	uint32_t initialized:	1;								///< Instance initialization status: 0 - not initialized, 1 - initialized
	uint32_t enabled:		1;								///< Instance enable status: 0 - disabled, 1 - enabled
	uint32_t reserved:		6;
} st_hal_inst_status;


//*************************** Variable Declarations ****************************


//*************************** Function declarations ****************************

/**
 * @brief	Reset a peripheral device
 *
 * @param	reset_bit -	bit location of the device in the peripheral reset register
 * @return	none
 */
int32_t hal_software_reset(int8_t reset_bit);


//**************************** Function definitions ****************************

/**
 * @brief	Initialize a data buffer structure
 *
 * @param	buf_str	- pointer to structure of type st_hal_data_buf
 * 			addr	- address of data buffer
 * 			len		- length of data buffer
 * @return	none
 */
static inline void hal_init_buf(volatile st_hal_data_buf *buf_str, void *buf_addr, uint32_t buf_len)
{
	buf_str->addr =	buf_addr;
	buf_str->len =	buf_len;
	buf_str->offset = 0;
}


#ifdef __cplusplus
}
#endif

#endif /* _HAL_COMMON_INTERNAL_H_ */
