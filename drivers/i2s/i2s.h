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
 * @file	i2s.h
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the I2S driver
 *
 * @details The I2S communication protocol is a 3 Wire protocol that simply handles audio data through 
 *          a 3-line serial bus which includes SCK (Continuous Serial Clock), WS (Word Select) & SD (Serial Data).
 *          1) SCK - Also known as BCLK. Frequency = (SampleRate*Bits) * Number of Channels
 *          2) WS - Also known as FS. If WS=0, then channel 1 is used. If WS=1, then channel 2 is used
 *          3) SD - The transmitter transmits data only after one clock pulse after change in WS.
 *                  The receiver uses the WS signal for synchronisation of the serial data.
 */

#ifndef _I2S_H_
#define _I2S_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>
#include "Driver_Common.h"  // Required for ARM_DRIVER_ERROR_SPECIFIC definition

//**************************** Macro definitions *******************************

/// Additional error codes
#define I2S_ERROR_RX_NOT_INITIALIZED        (ARM_DRIVER_ERROR_SPECIFIC - 20)		///< I2S driver RX path not initialized
#define I2S_ERROR_TX_NOT_INITIALIZED        (ARM_DRIVER_ERROR_SPECIFIC - 21)		///< I2S driver TX path not initialized
#define I2S_ERROR_RX_NOT_ACTIVE             (ARM_DRIVER_ERROR_SPECIFIC - 22)		///< I2S driver RX path not active, has yet to be started
#define I2S_ERROR_TX_NOT_ACTIVE             (ARM_DRIVER_ERROR_SPECIFIC - 23)		///< I2S driver TX path not active, has yet to be started
#define I2S_ERROR_INVALID_DIRECTION         (ARM_DRIVER_ERROR_SPECIFIC - 24)		///< I2S driver invalid direction
#define I2S_ERROR_SINE_UNSUPPORTED          (ARM_DRIVER_ERROR_SPECIFIC - 25)		///< I2S driver sine bit rate unsupported
#define I2S_ERROR_MODE_UNSUPPORTED          (ARM_DRIVER_ERROR_SPECIFIC - 26)		///< I2S driver mode unsupported
#define I2S_ERROR_RX_NOT_READY              (ARM_DRIVER_ERROR_SPECIFIC - 27)		///< I2S driver RX path not ready
#define I2S_ERROR_TX_NOT_READY              (ARM_DRIVER_ERROR_SPECIFIC - 28)		///< I2S driver TX path not ready
#define I2S_ERROR_INVALID_BIT_DEPTH         (ARM_DRIVER_ERROR_SPECIFIC - 29)		///< I2S driver invalid bit depth
#define I2S_ERROR_USB_NOT_AVAILABLE         (ARM_DRIVER_ERROR_SPECIFIC - 30)		///< I2S driver reporting that USB unavailable
#define I2S_ERROR_USB_WRITE_ERR             (ARM_DRIVER_ERROR_SPECIFIC - 31)		///< I2S driver reporting USB write error

//***************************** Type definitions *******************************

/**
 * @brief   en_i2s_direction - direction selection (Rx/Tx)
 */
typedef enum
{
    I2S_DIR_RX = 0,
    I2S_DIR_TX = 1
} en_i2s_direction;

/**
 * @brief   en_i2s_mode - mode selection
 */
typedef enum
{
    I2S_MODE_I2S = 0,
    I2S_MODE_PCM,   // Not supported
    I2S_MODE_TDM    // Not supported
} en_i2s_mode;

/**
 * @brief   en_i2s_control - master/slave selection
 */
typedef enum
{
    I2S_SLAVE = 0,
    I2S_MASTER
} en_i2s_control;

/**
 * @brief   en_i2s_status - status indication
 */
typedef enum
{
    I2S_STATUS_UNINITIALIZED = 0,
    I2S_STATUS_STOPPED,
    I2S_STATUS_ACTIVE,
    I2S_STATUS_MUTED
} en_i2s_status;

/**
 * @brief   i2s_status_t - I2S status structure
 */
typedef struct
{
    en_i2s_status tx_status;
    en_i2s_status rx_status;
} st_i2s_status;

/**
 * @brief   i2s_init_t - I2S initialization structure
 */
typedef struct
{
    en_i2s_mode mode;   // I2S / PCM / TDM
    en_i2s_control control;   // Master / Slave 
    uint16_t num_of_channels;
    uint16_t dma_based;
    uint16_t bit_depth;
    uint16_t sample_rate;
    uint16_t audio_src;
} st_i2s_init;

/**
 * @brief   pf_i2s_cb - I2S driver callback function pointer to run when RX/TX interrupt occurs
 */
typedef void (*pf_i2s_cb) (uint32_t* p_buffer, uint32_t buf_len);

//*************************** Variable Declarations ****************************

//*************************** Function Declarations ****************************

/**
 * @brief	I2S driver initialization
 * @param	i2s_init_cfg - i2s init configuration
 * @return	Success/error code
 */
int32_t i2s_init(st_i2s_init* p_i2s_init_cfg);

/**
 * @brief	I2S driver un-initialization
 * @param	none
 * @return	Success/error code
 */
int32_t i2s_uninit(void);

/**
 * @brief	I2S driver start
 * @param	direction - selected direction (RX/TX)
 * @param   cb_func - callback function
 * @return	Success/error code
 */
int32_t i2s_start(en_i2s_direction direction, pf_i2s_cb cb_func);

/**
 * @brief	I2S driver stop
 * @param	direction - selected direction (RX/TX)
 * @return	Success/error code
 */
int32_t i2s_stop(en_i2s_direction direction);

/**
 * @brief	I2S mute/unmute
 * @param	direction - selected direction (RX/TX)
 * @return	Success/error code
 */
int32_t i2s_mute_unmute(en_i2s_direction direction);

/**
 * @brief	    I2S get status
 * @param[OUT]  p_status - pointer to status of driver
 * @return	    Success/error code
 */
int32_t i2s_get_status(st_i2s_status* p_status);

/**
 * @brief	    I2S record
 * @param[OUT]  p_recording_buff - pointer to recording buffer
 * @param[OUT]  p_buff_len - pointer to recording buffer length
 * @return	    Success/error code
 */
int32_t i2s_record(uint32_t** p_recording_buff, uint32_t* p_buff_len);

/**
 * @brief	    I2S transmit
 * @param       p_transmit_buff - pointer to transmit buffer
 * @param       buff_len - transmit buffer length
 * @return	    Success/error code
 */
int32_t i2s_transmit(uint32_t* p_transmit_buff, uint32_t buff_len);

/**
 * @brief	    I2S sine test
 * @return	    Success/error code
 */
int32_t i2s_sine_test(void);

/**
 * @brief	    Send recording through the USB interface
 * @return	    Success/error code
 */
int32_t i2s_send_recording_usb(void);

/**
 * @brief	    Stream RX mics audio through USB interface
 * @param       seconds - number of seconds to stream data
 * @return	    Success/error code
 */
int32_t i2s_stream_rx_usb(uint8_t seconds);

#ifdef __cplusplus
}
#endif

#endif	// _I2S_H_
