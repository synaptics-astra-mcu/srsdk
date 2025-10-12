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
 * @file	cache_test.c
 *
 * @brief	This file contains functions to unit test the Cache driver
 *
 * @details The tests are divided into 2 types:
 *			positive tests - check functionality, expected to pass
 *			negative tests - check error conditions, expected to fail
 */

//****************************** Include files *********************************

#include "FreeRTOS.h"
#include "Driver_Common.h"
#include "syna_device.h"
#include "hardware_reg.h"
#if 0
    #include "lp_cache_registers.h"
#endif
#include "hw_reg_macro.h"
#include "logger.h"
#include "cache.h"
#include "cache_test.h"

#if CACHE_DRIVER_DEBUG
    #include "mpu.h"
    #include "pmu.h"
#endif


//**************************** Macro definitions *******************************

#define CACHE_TEST_VM0_START_ADDRESS			VM0_BASE_ADDRESS
#define CACHE_TEST_NUM_LOOPS				50
#define CACHE_TEST_MIN_IMPROV					0.05		// expected at least 5% performance improvement when cache is enabled
#define INCLUDE_PERFORMANCE_TEST				0			// for data cache testing
#define CACHE_TEST_BUF_SIZE						100


//************************ Local Variable Definitions **************************

#if !INCLUDE_PERFORMANCE_TEST
    static uint8_t buf_in[CACHE_TEST_BUF_SIZE];
    static uint8_t buf_out[CACHE_TEST_BUF_SIZE];
#endif


//**************************** Function definitions ****************************

#if INCLUDE_PERFORMANCE_TEST

typedef signed short	int16;
typedef signed long		int32;

void cache_test_performance_function(void)
{
    int16 ram_buff[400];
    const int16 weight_buffer[2] = {1};
    int16* ram = &ram_buff[0];
    const int16	*weights = &weight_buffer[0];

    int		input_start_index = 0;
    int		output_start_index = 0;
    int		weight_start_index = 0;
    short	input_dim_width = 20;
    short	input_dim_height = 20;
    short	conv_dim_width = 8;
    short	conv_dim_height = 8;
    short	conv_dim_depth = 8;
    short	conv_num_of_kernels = 5;
    short	stride_width = 5;
    short	stride_height = 5;
    int16* pWeights;
    int16* pRam_input_index_line;
    int16* pRam_input_index_col;
    int16* pRam_input_index_kernel_line;
    int16* pRam_input_index_kernel_col;
    int16* pRam_output_index_line;
    int16* pRam_output;
    int input_line_offset;
    int output_line_size;
    int output_line_offset;
    int line;
    int col;
    int depth;
    int kernel_id;
    int kernel_height;
    int kernel_width;
    int input_next_line_offset;
    int input_stride_offset;
    int last_line;
    int last_col;
    int32 accumulator32;
    int16 wTempVal;

    input_next_line_offset	= input_dim_width * conv_dim_depth * stride_height;
    input_line_offset		= input_dim_width * conv_dim_depth;
    input_stride_offset		= stride_width * conv_dim_depth;
    output_line_size		= ((input_dim_width - conv_dim_width) / stride_width) + 1;
    output_line_offset		= output_line_size * conv_num_of_kernels;

    last_line				= input_dim_height - conv_dim_height;
    last_col				= input_dim_width - conv_dim_width;

    pRam_output_index_line = &ram[output_start_index];
    pRam_input_index_line = &ram[input_start_index];

    for (line = 0; line <= last_line; line += stride_height )
    {
        pRam_input_index_col	= pRam_input_index_line;
        pRam_output		= pRam_output_index_line;
        for (col = 0; col <= last_col; col += stride_width )
        {
            pWeights = (int16*) &weights[weight_start_index];
            for (kernel_id = 0; kernel_id < conv_num_of_kernels; kernel_id++ )
            {
                pRam_input_index_kernel_line = pRam_input_index_col;
                accumulator32	= 0;
                for( kernel_height=0; kernel_height<conv_dim_height; kernel_height++ )
                {
                    pRam_input_index_kernel_col = pRam_input_index_kernel_line;
                    for( kernel_width=0; kernel_width<conv_dim_width; kernel_width++ )
                    {
                        for( depth=0; depth<conv_dim_depth; depth++ )
                        {
                            accumulator32 = accumulator32 + ((*pRam_input_index_kernel_col) * (*pWeights));
                            pRam_input_index_kernel_col++;
                            (*pWeights)++;
                        } // close for depth
                    } // close for kernel_width
                    pRam_input_index_kernel_line	+= input_line_offset;
                } // close for kernel_height
                accumulator32 = accumulator32 >> 8;
                wTempVal = ((int16)(accumulator32));
                wTempVal = wTempVal + (*pWeights);
                *pRam_output = wTempVal;
                pRam_output++;
            } // close for kernel_id
            pRam_input_index_col += input_stride_offset;
        } // close for col
        pRam_input_index_line	+= input_next_line_offset;
        pRam_output_index_line	+= output_line_offset;
    } // close for line
}
#endif // INCLUDE_PERFORMANCE_TEST

static uint32_t cache_test_stress_icache(void)
{
    TickType_t start_time, end_time;

    start_time = xTaskGetTickCount();

    // Nested loops
    for (int i = 0; i < CACHE_TEST_NUM_LOOPS; ++i)
    {
        for (int j = 0; j < CACHE_TEST_NUM_LOOPS; ++j)
        {
#if INCLUDE_PERFORMANCE_TEST
            cache_test_performance_function();
#else
            for (int k = 0; k < CACHE_TEST_NUM_LOOPS; ++k)
            {

                if (memcmp(buf_in, buf_out, sizeof(buf_out)) == 0)
                    memcpy(buf_out, buf_in, sizeof(buf_out));
                else
                    memcpy(buf_in, buf_out, sizeof(buf_in));
            }
#endif
        }
    }

    end_time = xTaskGetTickCount();
    return (uint32_t)(end_time - start_time);
}

/**
 * @brief	Test instruction cache enable/disable
 * @param	none
 * @return	Success/error code
 */
uint32_t cache_test_enable_disable_icache(void)
{
#if CONFIG_MODULE_CACHE_ICACHE_ENABLED
    int32_t rc;
    uint32_t duration_en, duration_dis;

    // Enable I-Cache
  #if 0
    HW_REG_FIELD_WRITE(LP_CACHE_BASE_ADDRESS, LP_CACHE_MAINT_STATUS, CACHE_ENABLED, 1)		///< mark as enabled
  #endif
    rc = cache_enable(CACHE_TYPE_INSTRUCTION);
    if (rc != ARM_DRIVER_OK)
        return CACHE_TEST_RC_FAIL;

    duration_en = cache_test_stress_icache();

    // Disable I-Cache
  #if 0
    HW_REG_FIELD_WRITE(LP_CACHE_BASE_ADDRESS, LP_CACHE_MAINT_STATUS, CACHE_ENABLED, 0)		///< mark as disabled
  #endif
    rc = cache_disable(CACHE_TYPE_INSTRUCTION);
    if (rc != ARM_DRIVER_OK)
        return CACHE_TEST_RC_FAIL;

    duration_dis = cache_test_stress_icache();

    LOG_DEBUG(LOG_MOD_CACHE, "%s: stress test durations (cache en/dis) = %d, %d\n", __FUNCTION__, duration_en, duration_dis);

#else
    // verify error code
    rc = cache_enable(CACHE_TYPE_INSTRUCTION);
    if (rc != CACHE_ERROR_INVALID_TYPE)
        return CACHE_TEST_RC_FAIL;

    rc = cache_disable(CACHE_TYPE_INSTRUCTION);
    if (rc != CACHE_ERROR_INVALID_TYPE)
        return CACHE_TEST_RC_FAIL;
#endif // CONFIG_MODULE_CACHE_ICACHE_ENABLED

    return CACHE_TEST_RC_OK;
}

#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
/**
 * @brief	Run data cache stress test
 * @param	none
 * @return	Test duration in system ticks (msec)
 * @note	The function assumes running in an RTOS task context
 */
static uint32_t cache_test_stress_dcache(void)
{
    return 0;									// temporary
}
#endif

/**
 * @brief	Test data cache enable/disable
 * @param	none
 * @return	Success/error code
 */
uint32_t cache_test_enable_disable_dcache(void)
{
    int32_t rc;
#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
    uint32_t duration_en, duration_dis;

    // Enable D-Cache
    rc = cache_enable(CACHE_TYPE_DATA);
    if (rc != ARM_DRIVER_OK)
        return CACHE_TEST_RC_FAIL;

    duration_en = cache_test_stress_dcache();

    // Disable D-Cache
    rc = cache_disable(CACHE_TYPE_DATA);
    if (rc != ARM_DRIVER_OK)
        return CACHE_TEST_RC_FAIL;

    duration_dis = cache_test_stress_dcache();

    LOG_DEBUG(LOG_MOD_CACHE, "%s: stress test durations (cache en/dis) = %d, %d\n", __FUNCTION__, duration_en, duration_dis);
#else
    // verify error code
    rc = cache_enable(CACHE_TYPE_DATA);
    if (rc != CACHE_ERROR_INVALID_TYPE)
        return CACHE_TEST_RC_FAIL;

    rc = cache_disable(CACHE_TYPE_DATA);
    if (rc != CACHE_ERROR_INVALID_TYPE)
        return CACHE_TEST_RC_FAIL;
#endif

    return CACHE_TEST_RC_OK;
}

/**
 * @brief	Test cache invalidate address
 * @param	none
 * @return	Success/error code
 */
uint32_t cache_test_invalidate_addr(void)
{
    int32_t rc;
    void* p_address = (void*)CACHE_TEST_VM0_START_ADDRESS;
    uint32_t size_in_bytes = 2;

    // Invalidate I-Cache address
    rc = cache_invalidate_addr(CACHE_TYPE_INSTRUCTION, p_address, size_in_bytes);
#if CONFIG_MODULE_CACHE_ICACHE_ENABLED
    if (rc != ARM_DRIVER_OK)
#else
    if (rc != CACHE_ERROR_INVALID_TYPE)
#endif
    return CACHE_TEST_RC_FAIL;

    // Invalidate D-Cache address
    rc = cache_invalidate_addr(CACHE_TYPE_DATA, p_address, size_in_bytes);
#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
    if (rc != ARM_DRIVER_OK)
#else
    if (rc != CACHE_ERROR_INVALID_TYPE)
#endif
        return CACHE_TEST_RC_FAIL;

    return CACHE_TEST_RC_OK;
}

/**
 * @brief	Test cache invalidate all
 * @param	none
 * @return	Success/error code
 */
uint32_t cache_test_invalidate_all(void)
{
    int32_t rc;

    // Invalidate entire I-Cache
    rc = cache_invalidate_all(CACHE_TYPE_INSTRUCTION);
#if CONFIG_MODULE_CACHE_ICACHE_ENABLED
    if (rc != ARM_DRIVER_OK)
#else
    if (rc != CACHE_ERROR_INVALID_TYPE)
#endif
        return CACHE_TEST_RC_FAIL;

    // Invalidate entire D-Cache
    rc = cache_invalidate_all(CACHE_TYPE_DATA);
#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
    if (rc != ARM_DRIVER_OK)
#else
    if (rc != CACHE_ERROR_INVALID_TYPE)
#endif
        return CACHE_TEST_RC_FAIL;

    return CACHE_TEST_RC_OK;
}

/**
 * @brief	Test cache clean address
 * @param	none
 * @return	Success/error code
 */
uint32_t cache_test_clean_addr(void)
{
    int32_t rc;
    void* p_address = (void*)CACHE_TEST_VM0_START_ADDRESS;
    uint32_t size_in_bytes = 2;

    // Clean D-Cache address
    rc = cache_clean_addr(p_address, size_in_bytes);
#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
    if (rc != ARM_DRIVER_OK)
#else
    if (rc != ARM_DRIVER_ERROR_UNSUPPORTED)
#endif
        return CACHE_TEST_RC_FAIL;

    return CACHE_TEST_RC_OK;
}

/**
 * @brief	Test cache clean all
 * @param	none
 * @return	Success/error code
 */
uint32_t cache_test_clean_all(void)
{
    int32_t rc;

    // Clean entire D-Cache
    rc = cache_clean_all();
#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
    if (rc != ARM_DRIVER_OK)
#else
    if (rc != ARM_DRIVER_ERROR_UNSUPPORTED)
#endif
        return CACHE_TEST_RC_FAIL;

    return CACHE_TEST_RC_OK;
}

/**
 * @brief	Test cache clean and invalidate address
 * @param	none
 * @return	Success/error code
 */
uint32_t cache_test_clean_and_invalidate_addr(void)
{
    int32_t rc;
    void* p_address = (void*)CACHE_TEST_VM0_START_ADDRESS;
    uint32_t size_in_bytes = 2;

    // Clean and invalidate D-Cache address
    rc = cache_clean_and_invalidate_addr(p_address, size_in_bytes);
#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
    if (rc != ARM_DRIVER_OK)
#else
    if (rc != ARM_DRIVER_ERROR_UNSUPPORTED)
#endif
        return CACHE_TEST_RC_FAIL;

    return CACHE_TEST_RC_OK;
}

/**
 * @brief	Test cache clean and invalidate all
 * @param	none
 * @return	Success/error code
 */
uint32_t cache_test_clean_and_invalidate_all(void)
{
    int32_t rc;

    // Clean and invalidate entire D-Cache
    rc = cache_clean_and_invalidate_all();
#if CONFIG_MODULE_CACHE_DCACHE_ENABLED
    if (rc != ARM_DRIVER_OK)
#else
    if (rc != ARM_DRIVER_ERROR_UNSUPPORTED)
#endif
        return CACHE_TEST_RC_FAIL;

    return CACHE_TEST_RC_OK;
}
