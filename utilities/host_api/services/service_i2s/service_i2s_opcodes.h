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
* @file     service_i2s_opcodes.h
* @brief    host API interface for the i2s
* @bug      No known bugs.
*/

#ifndef _SERVICE_I2S_OPCODES_H_
#define _SERVICE_I2S_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include <stdint.h>
#if CONFIG_MODULE_I2S_ENABLED
#include "i2s.h"
#endif

//**************************** Macro definitions *******************************

#define I2S_OPCODE_INIT                 0x1
#define I2S_OPCODE_UNINIT               0x2
#define I2S_OPCODE_START                0x3
#define I2S_OPCODE_STOP                 0x4
#define I2S_OPCODE_MUTE_UNMUTE          0x5
#define I2S_OPCODE_GET_STATUS           0x6
#define I2S_OPCODE_RECORD               0x7
#define I2S_OPCODE_TRANSMIT             0x8
#define I2S_OPCODE_SINUS_TEST           0x9
#define I2S_OPCODE_SEND_RECORDING_USB   0xA
#define I2S_OPCODE_STREAM_RX_USB        0xB
#define I2S_OPCODE_STREAM_AUDIO         0xC

//*************************** Function Declarations ****************************

/**
 *  @brief 	I2S driver initialization
 */
int service_i2s_init(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

/**
 * @brief 	I2S driver un-initialization
 */
int service_i2s_uninit(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

/**
 * @brief 	I2S driver start
 */
int service_i2s_start(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

/**
 * @brief	I2S driver stop
 */
int service_i2s_stop(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

/**
 * @brief	I2S mute/unmute
 */
int service_i2s_mute_unmute(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

/**
 * @brief	I2S get status
 */
int service_i2s_get_status(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

/**
 * @brief	I2S record
 */
int service_i2s_record(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

/**
 * @brief	I2S transmit
 */
int service_i2s_transmit(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

/**
 * @brief	I2S sinus test
 */
int service_i2s_sinus_test(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

/**
 * @brief	I2S send recording through usb
 */
int service_i2s_send_recording_usb(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

/**
 * @brief	I2S stream rx through usb
 */
int service_i2s_stream_rx_usb(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

/**
 * @brief	I2S stream audio through usb
 */
int service_i2s_stream_audio(uint8_t id, uint8_t* p_input, uint8_t* p_output_data);

#ifdef __cplusplus
}
#endif
#endif /// _SERVICE_I2S_OPCODES_H_

