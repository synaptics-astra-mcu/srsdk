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
* @file  image_proc_unity_test.c
*
* @brief unit test for image processing
*
*/

//****************************** Include files *********************************

#include <stdint.h>
#include "hw_reg_macro.h"
#include "FreeRTOS.h"
#include "unity.h"
#include "semphr.h"
#include "logger.h"
#include "dev_common.h"
#include "hal_common.h"
#include "clk.h"
#define IMGPROC_AGGREGATION_TEST 0
#include "dma.h"
#include "board.h"
#include "syna_system_init.h"
#include "syna_device.h"
#include "i2c.h"
#include "uart.h"
#include "irq.h"
#include "pinmux.h"
#include "hardware_defs.h"
#include "i2c_test.h"

/* Enable this macro to test host2dhub sense + passthru, imageres dhub sense + passthru,
 * passthru and host2dhub sense cases together.
 */
#define IMGPROC_SENSING_PASSTHRU_TEST 0
/* Enable this macro to test passthru case */
#define IMGPROC_PASSTHRU_TEST 0
/* Enable this macro to test host2dhub sense case */
#define IMGPROC_SENSING_TEST 0
/*Enable this macro to test imageres dhub sense + passthru case */
#define IMGPROC_IMGRESSENSE_PASSTHRU_TEST 0
/*Enable this macro to test imageres lpsense + passthru case */
#define IMGPROC_IMGRES_LPSENSE_TEST 0

uint32_t image_proc_init(void);
uint32_t image_proc_deinit(void);
uint32_t sys_i2c_init(void);
uint32_t sys_uart_init(void);
uint32_t sys_clk_init(void);

void vTaskMipiDataPathChange(void *pvParameters);
void vTaskMipiPassThrough(void *pvParameters);
void vTaskMipiRxCamera(void *pvParameters);
void vTaskMipiAggregation(void *pvParameters);
void vTaskMipiImgresSensePassthru(void *pvParameters);
void vTaskImgProcToSense(void *pvParameters);


void imgproc_preparation()
{
    static bool preparation_done = false;

    if(preparation_done == false) {
        uint32_t rc;
        preparation_done = true;
        clk_init_tree(CLK_PLL_CFG_HIGH);
        board_pinmux_init();
#if CONFIG_MODULE_I2C_ENABLED==0
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(0, 1, "Missing I2C master");
#endif
        // initialize pins
        i2c_test_config_mux();

#if IMGPROC_IMGRES_LPSENSE_TEST
        rc = dma_init(DMA_INSTANCE_1);
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMA_RC_OK, "dma 1 init Error");

        rc = dma_init(DMA_INSTANCE_0);
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, DMA_RC_OK, "dma 0 init Error");
#endif
        rc = image_proc_init();
        TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, ARM_DRIVER_OK, "image_proc_init Error");
    }
}

#if IMGPROC_SENSING_PASSTHRU_TEST
static void csirx_imgproc_sense_passthru_start()
{
    imgproc_preparation();
    vTaskMipiDataPathChange(NULL);
}
#endif

#if IMGPROC_PASSTHRU_TEST
static void csirx_imgproc_passthru_start()
{
    imgproc_preparation();
    vTaskMipiPassThrough(NULL);
}
#endif

#if IMGPROC_IMGRESSENSE_PASSTHRU_TEST
static void csirx_imgproc_imgressense_passthru_start()
{
    imgproc_preparation();
    vTaskMipiImgresSensePassthru(NULL);
}
#endif

#if IMGPROC_IMGRES_LPSENSE_TEST
static void csirx_imgproc_imgres_lpsense_start()
{
    imgproc_preparation();
    vTaskImgProcToSense(NULL);
}
#endif

#if IMGPROC_SENSING_TEST
static void csirx_imgproc_sensing_start()
{
    imgproc_preparation();
    vTaskMipiRxCamera(NULL);
}
#endif

#if IMGPROC_AGGREGATION_TEST
static void csirx_imgproc_aggregate_start()
{
    imgproc_preparation();
    vTaskMipiAggregation(NULL);
}
#endif

int imgproc_unity_test_main(void)
{
    UNITY_BEGIN();

#if IMGPROC_PASSTHRU_TEST
    RUN_TEST(csirx_imgproc_passthru_start);
#endif
#if IMGPROC_SENSING_PASSTHRU_TEST
    RUN_TEST(csirx_imgproc_sense_passthru_start);
#endif
#if IMGPROC_SENSING_TEST
    RUN_TEST(csirx_imgproc_sensing_start);
#endif
#if IMGPROC_AGGREGATION_TEST
    RUN_TEST(csirx_imgproc_aggregate_start);
#endif
#if IMGPROC_IMGRESSENSE_PASSTHRU_TEST
    RUN_TEST(csirx_imgproc_imgressense_passthru_start);
#endif
#if IMGPROC_IMGRES_LPSENSE_TEST
    RUN_TEST(csirx_imgproc_imgres_lpsense_start);
#endif
    image_proc_deinit();
    return(UNITY_END());
}
