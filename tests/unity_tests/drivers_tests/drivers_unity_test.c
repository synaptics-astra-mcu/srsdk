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

//****************************** Include files *********************************

#if CONFIG_MODULE_LOGGER_ENABLED
	#include "logger.h"
#endif
#include "pinmux_unity_test.h"
#include "drivers_unity_test.h"
#include "irq_unity_test.h"
#include "clk_unity_test.h"
#if CONFIG_MODULE_UART_ENABLED
	#include "uart_unity_test.h"
#endif
#if CONFIG_MODULE_I2C_ENABLED
	#include "i2c_unity_test.h"
#endif
#if CONFIG_MODULE_DMA_ENABLED
	// #include "dma_unity_test.h"
#endif
#if CONFIG_MODULE_GPIO_ENABLED
	#include "gpio_unity_test.h"
#endif

#if CONFIG_MODULE_TIMERS_ENABLED
	#include "timer_unity_test.h"
#endif
#if CONFIG_MODULE_WATCHDOG_ENABLED
	#include "watchdog_unity_test.h"
#endif
#if CONFIG_MODULE_CACHE_ENABLED
	#include "cache_unity_test.h"
#endif
#if CONFIG_MODULE_MPU_ENABLED
	#include "mpu_unity_test.h"
#endif
#if CONFIG_MODULE_I2S_ENABLED
	#include "i2s_unity_test.h"
#endif
#if CONFIG_MODULE_PMU_ENABLED
	#include "pmu_unity_test.h"
#endif
#if CONFIG_MODULE_LP_SENSE_ENABLED
	#include "lp_sense_unity_test.h"
#endif
#if CONFIG_MODULE_SPI_ENABLED
	#include "spi_unity_test.h"
#endif
#if CONFIG_MODULE_AON_ENABLED
	#include "aon_unity_test.h"
#endif

#if CONFIG_MODULE_IMAGE_PROC_ENABLED
	#include "image_proc_unity_test.h"
#endif

#if CONFIG_MODULE_IPC_ENABLED
	#include "ipc_unity_test.h"
#endif

#if CONFIG_MODULE_SDIO_ENABLED
	#include "sdio_unity_test.h"
#endif

//**************************** Function definitions ****************************

/**
 * \brief	Run the unity tests of all drivers
 * \details	1. Configures the system: clocks, logger
 * 	        2. Calls the main test of each driver if enabled
 *
 * \param	none
 * \return	zero (success)
 */
int drivers_unity_test_main()
{
#if CONFIG_MODULE_LOGGER_ENABLED
	logger_init(LOGGER_IF_CONSOLE, 1024, LOGGER_ENABLE_ALL_MODULES, CONFIG_LOG_LVL_LOWEST_AVAILABLE, 1);
#endif

#if CONFIG_MODULE_IMAGE_PROC_ENABLED
	imgproc_unity_test_main();
#endif

#if CONFIG_MODULE_LP_SENSE_ENABLED
	lp_sense_unity_test_main();
#endif

#if CONFIG_MODULE_MPU_ENABLED
	mpu_unity_test_main();
#endif

#if	CONFIG_MODULE_CACHE_ENABLED
	cache_unity_test_main();
#endif

#if CONFIG_MODULE_TIMERS_ENABLED
	timer_unity_test_main();
#endif

#if CONFIG_MODULE_WATCHDOG_ENABLED
	watchdog_unity_test_main();
#endif

#if CONFIG_MODULE_I2S_ENABLED
	i2s_unity_test_main();
#endif

#if CONFIG_MODULE_IPC_ENABLED
	ipc_unity_test_main();
#endif

#if CONFIG_MODULE_I2C_ENABLED
	i2c_unity_test_main();
#endif

	pinmux_unity_test_main();

#if CONFIG_MODULE_GPIO_ENABLED
	gpio_unity_test_main();
#endif

#if CONFIG_MODULE_UART_ENABLED
	uart_unity_test_main();
#endif

#if CONFIG_MODULE_PMU_ENABLED
	pmu_unity_test_main();
#endif

#if	CONFIG_MODULE_SDIO_ENABLED
	sdio_unity_test_main();
#endif

#if CONFIG_MODULE_SPI_ENABLED
	spi_unity_test_main();
#endif

	clk_unity_test_main();

#if CONFIG_MODULE_AON_ENABLED
	aon_unity_test_main();
#endif

	return 0;
}
