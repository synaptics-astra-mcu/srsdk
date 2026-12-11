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

#ifndef I2S_SAMPLE_APP_H
#define I2S_SAMPLE_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdint.h>
#include "i2s.h"
#include <syna_device.h>
#include "FreeRTOS.h"
#include "semphr.h"

/*******************************************************************************
*                              App configuration macros
*******************************************************************************/

#define I2S_ASYNC_TX_RX_ITERS      (10)
#define I2S_WAIT_STEP_MS           (10)
#define I2S_RX_WAIT_TIMEOUT_MS     (3000)
#define I2S_TX_SETTLE_MS           (6000)
#define I2S_RX_COMPARE_DELAY_MS    (10)

#define I2S_APP_TARGET_IRQ_HZ      (100U)
#define I2S_APP_BYTES_PER_SAMPLE   ((uint32_t)CONFIG_APP_I2S_WORD_SIZE / 8U)
#define I2S_NUMBER_OF_CHANNEL      ((uint32_t)CONFIG_APP_I2S_NUM_CHANNELS)
#define I2S_APP_FRAME_BYTES            (I2S_APP_BYTES_PER_SAMPLE * I2S_NUMBER_OF_CHANNEL)
#define I2S_APP_SINE_FRAMES        (32U)
/* Target ~100 IRQ/s: round up for non-divisible sample rates (e.g., 22050/11025). */
#define I2S_APP_BLOCK_FRAMES_RAW \
    ((uint32_t)((CONFIG_APP_I2S_SAMPLE_RATE + (I2S_APP_TARGET_IRQ_HZ - 1U)) / I2S_APP_TARGET_IRQ_HZ))
#define I2S_APP_BLOCK_FRAMES_UNALIGNED \
    (((I2S_APP_BLOCK_FRAMES_RAW % I2S_APP_SINE_FRAMES) == 0U) ? \
        (I2S_APP_BLOCK_FRAMES_RAW + 1U) : I2S_APP_BLOCK_FRAMES_RAW)
#define I2S_APP_TX_POOL_BLOCK_MAX_BYTES (4096U)
#define I2S_APP_BLOCK_FRAMES_POOL_MAX \
    ((uint32_t)(I2S_APP_TX_POOL_BLOCK_MAX_BYTES / I2S_APP_FRAME_BYTES))
#define I2S_APP_BLOCK_FRAMES_POOL_SAFE \
    ((I2S_APP_BLOCK_FRAMES_POOL_MAX == 0U) ? 1U : I2S_APP_BLOCK_FRAMES_POOL_MAX)
#define I2S_APP_BLOCK_FRAMES_CLAMPED \
    ((I2S_APP_BLOCK_FRAMES_UNALIGNED <= I2S_APP_BLOCK_FRAMES_POOL_SAFE) ? \
        I2S_APP_BLOCK_FRAMES_UNALIGNED : I2S_APP_BLOCK_FRAMES_POOL_SAFE)
#if (CONFIG_APP_I2S_USE_DRIVER_MANAGED_BUFFER != 0)
#define I2S_APP_BLOCK_FRAMES I2S_APP_BLOCK_FRAMES_CLAMPED
#else
#define I2S_APP_BLOCK_FRAMES I2S_APP_BLOCK_FRAMES_CLAMPED
#endif

#define I2S_APP_DRIVER_BLOCK_BYTES_RAW (I2S_APP_BLOCK_FRAMES * I2S_APP_FRAME_BYTES)
#define I2S_APP_ROUND_UP(value, align) \
    (((value) + ((align) - 1U)) / (align) * (align))
#define I2S_APP_BLOCK_ALIGN_MULT \
    (((I2S_APP_FRAME_BYTES % 4U) == 0U) ? 1U : (((I2S_APP_FRAME_BYTES % 2U) == 0U) ? 2U : 4U))
#define I2S_APP_BLOCK_ALIGN_BYTES  (I2S_APP_FRAME_BYTES * I2S_APP_BLOCK_ALIGN_MULT)
#define I2S_APP_DRIVER_BLOCK_BYTES \
    (I2S_APP_ROUND_UP(I2S_APP_DRIVER_BLOCK_BYTES_RAW, I2S_APP_BLOCK_ALIGN_BYTES))
#define I2S_APP_FIFO_DEPTH_WORDS   (I2S_APP_DRIVER_BLOCK_BYTES / sizeof(uint32_t))

#define I2S_TX_BLOCK_WORDS         (I2S_APP_DRIVER_BLOCK_BYTES / sizeof(uint32_t))
#define I2S_CAPTURE_WORDS          (I2S_APP_DRIVER_BLOCK_BYTES / sizeof(uint32_t))
#define I2S_RX_CAPTURE_WORDS       (I2S_APP_DRIVER_BLOCK_BYTES / sizeof(uint32_t))
#define I2S_ASYNC_RX_WORDS         (I2S_APP_DRIVER_BLOCK_BYTES / sizeof(uint32_t))

/*******************************************************************************
*                              Function declarations
*******************************************************************************/

/*******************************************************************************
* Function Name: i2s_sample_app_main
********************************************************************************
*
* Main entry function for the I2S sample application.
*
* \return void
*
*******************************************************************************/
void i2s_sample_app_main(void);

#ifdef __cplusplus
}
#endif

#endif /* I2S_SAMPLE_APP_H */
