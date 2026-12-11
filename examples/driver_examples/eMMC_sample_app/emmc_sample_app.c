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

/****************************** Include files *********************************/

#include "FreeRTOS.h"
#include "task.h"
#include "emmc_sample_app.h"
#include "logger.h"
#include "sl2610_device.h"
#include "cache.h"

#ifndef EMMC_INSTANCE_0
#define EMMC_INSTANCE_0 0U
#endif

#ifndef CONFIG_APP_BUF_LENGTH
#define CONFIG_APP_BUF_LENGTH 4096U
#endif

/**************************** Macro definitions *******************************/

#define EMMC_PROFILE_START(profile_var) TickType_t profile_var = xTaskGetTickCount()
#define EMMC_PROFILE_END(profile_var, api)                                      \
    do                                                                          \
    {                                                                           \
        TickType_t __end = xTaskGetTickCount();                                 \
        uint32_t duration_ms =                                                  \
            (uint32_t)(((__end - (profile_var)) * 1000U) / configTICK_RATE_HZ);\
                                                                                \
        if (duration_ms == 0U)                                                  \
            duration_ms = 1U;                                                   \
                                                                                \
        uint32_t speed_kBps =                                                   \
            (uint32_t)(((uint64_t)CONFIG_APP_BUF_LENGTH) / duration_ms);        \
                                                                                \
        uint32_t speed_MBps = speed_kBps / 1000U;                               \
        uint32_t speed_frac = (speed_kBps % 1000U) / 10U;                       \
                                                                                \
        LOG_INFO(LOG_MOD_EMMC,                                                  \
                 "Time for %s = %u.%02u MB/s (%u ms)\n",                        \
                 api, speed_MBps, speed_frac, duration_ms);                     \
    } while (0)

static emmc_error_code_t emmc_profile_read_write(uint8_t mode, const char *mode_name)
{
    emmc_error_code_t ret;
    int i;
    volatile uint8_t *rd_buff = (volatile uint8_t *)0xB1A00000;
    volatile uint8_t *wr_buff = (volatile uint8_t *)0xB1C00000;

    LOG_INFO(LOG_MOD_EMMC, "Testing EMMC Read/Write in %s Mode !!\n", mode_name);

    for (i = 0; i < CONFIG_APP_BUF_LENGTH; i++)
    {
        wr_buff[i] = (i % 255);
    }

    ret = emmc_set_mode(EMMC_INSTANCE_0, mode);
    if (ret != NO_ERROR) {
        LOG_ERROR(LOG_MOD_EMMC, "emmc set mode errcode:%d \n", ret);
        return ret;
    }

    EMMC_PROFILE_START(emmc_write);
    ret = emmc_write_bytes(EMMC_INSTANCE_0, 0, CONFIG_APP_BUF_LENGTH,
                           (uint8_t *)DDR_REGION_MCU2SOC((uintptr_t)wr_buff));
    if (ret != NO_ERROR) {
        LOG_ERROR(LOG_MOD_EMMC, "emmc write failed errcode:%d \n", ret);
        return ret;
    }
    EMMC_PROFILE_END(emmc_write, "emmc_write_bytes");

    EMMC_PROFILE_START(emmc_read);
    ret = emmc_read_bytes(EMMC_INSTANCE_0, 0, CONFIG_APP_BUF_LENGTH,
                          (uint8_t *)DDR_REGION_MCU2SOC((uintptr_t)rd_buff));
    if (ret != NO_ERROR) {
        LOG_ERROR(LOG_MOD_EMMC, "emmc read failed errcode:%d \n", ret);
        return ret;
    }
    EMMC_PROFILE_END(emmc_read, "emmc_read_bytes");

    for (i = 0; i < CONFIG_APP_BUF_LENGTH; i++)
    {
        if (rd_buff[i] != wr_buff[i])
        {
            LOG_ERROR(LOG_MOD_EMMC, "EMMC Read/Write failed, Data Mismatched at byte:%d\n", i);
            return (emmc_error_code_t)-1;
        }
    }

    LOG_INFO(LOG_MOD_EMMC, "EMMC Read/Write successful in %s mode\n", mode_name);
    return NO_ERROR;
}

/**
 * \brief  EMMC Sample Application
 *
 * \details Demonstrates basic eMMC initialization, read, and write operations.
 *          The application writes a fixed pattern to a buffer, writes it to
 *          eMMC storage, reads it back, and verifies data integrity by comparing
 *          the read buffer with the original write buffer. Status messages are
 *          logged throughout the process to aid in debugging and validation.
 *
 *
 * \return      None
 */

void emmc_sample_app_main(void)
{
    emmc_error_code_t ret;

    LOG_INFO(LOG_MOD_EMMC, "Starting EMMC Sample App! \n");

    ret = emmc_init(EMMC_INSTANCE_0);
    if (ret != NO_ERROR) {
        LOG_ERROR(LOG_MOD_EMMC, "emmc init failed errcode:%d \n", ret);
        return;
    }

    ret = emmc_profile_read_write(EMMC_MODE_HSSDR, "HSSDR");
    if (ret != NO_ERROR)
        return;

    ret = emmc_profile_read_write(EMMC_MODE_LEGACY, "Legacy");
    if (ret != NO_ERROR)
        return;

    ret = emmc_profile_read_write(EMMC_MODE_HS200, "HS200");
    if (ret != NO_ERROR)
        return;

    ret = emmc_profile_read_write(EMMC_MODE_HS400, "HS400");
    if (ret != NO_ERROR)
        return;

    LOG_INFO(LOG_MOD_UART, "EMMC Sample App Completed!\n");

    while (1)
    {
        ;
    }

    return;
}