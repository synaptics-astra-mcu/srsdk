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

#include "logger.h"
#include "irq.h"
#include "timer.h"
#include "uart.h"
#include "clk.h"
#include "mpu.h"
#include "mpu_table.h"
#include "cache.h"
#include "syna_version.h"
#include "syna_system_init.h"

#if CONFIG_MODULE_XSPI_FLASH_ENABLED
#include "flash.h"
#endif /* CONFIG_MODULE_XSPI_FLASH_ENABLED */

#if CONFIG_MODULE_CRYPTO_ENABLED
#include "crypto.h"
#endif /* CONFIG_MODULE_CRYPTO_ENABLED */

#if CONFIG_MODULE_WATCHDOG_ENABLED
#include "watchdog.h"
#endif /* CONFIG_MODULE_WATCHDOG_ENABLED */

#define ATTRIBUTE_MAGIC_NUMBER              (0x5500B05B)
#define NV_DATA_A_OFFSET                    (0x94) /* To remove once nvm_driver data is ready */

#if CONFIG_MODULE_WATCHDOG_ENABLED
#define CONFIG_APP_WATCHDOG_INSTANCE                   (0)    /* Watchdog instance ID */
#define WATCHDOG_TIMEOUT_SECONDS            (10)   /* Watchdog timeout in seconds */
#endif /* CONFIG_MODULE_WATCHDOG_ENABLED */

/**
 * @brief  Fix security for ethos-u NPU
 */
int32_t sse300_sec_acc_init(void)
{
    uint32_t val = 0;
    uint32_t offset = 0;

    val = hw_reg_read(SACFG_BASE_ADDRESS + SACFG_SPCSECCTRL_OFFSET);

    if (val & 1) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Unable to write security related register\n");
        LOG_ERROR(LOG_MOD_SYSTEM,"You can reset or turn off PD_SYS\n");
        return -1;
    }

    for (offset = 0; offset < 16; offset += 4) {
        /* allow secure unprivileged and privileged access, also align MPU setting */
        hw_reg_write(SACFG_BASE_ADDRESS + SACFG_PERIPHSPPPCEXP0_OFFSET + offset, 0xFFFF);
    }

    /* set all MSC (master security controller) from non-secure to secure mode */
    hw_reg_write(SACFG_BASE_ADDRESS + SACFG_NSMSCEXP_OFFSET, 0);

    return 0;
}

/**
 * \brief   Initializes the clock tree and system clock.
 */
static inline void clk_init(void)
{
    clk_init_tree(CLK_PLL_CFG_HIGH);      /* init clock tree */
    SystemCoreClockUpdate();              /* set system clock */
}

/**
* \brief   Initialize and log system tick information
*/
void systick_init(void)
{
    uint32_t system_core_clk;
    uint32_t soc_base_clk;

    clk_get_rate(CPU_CLK, &system_core_clk);     /* System clock rate */
    clk_get_rate(SOC_BASE_CLK, &soc_base_clk);   /* SOC base clock rate */

    LOG_INFO(LOG_MOD_SYSTEM, "System clock rate = %d MHz\n", system_core_clk / 1000000);
    LOG_INFO(LOG_MOD_SYSTEM, "soc_base_clock (slow_clk) rate = %d MHz\n", soc_base_clk / 1000000);

#if !CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK
    LOG_INFO(LOG_MOD_SYSTEM, "SysTick is clocked by cpu_clk (PLL) at rate of %d MHz\n", \
        system_core_clk / 1000000);
#else
    LOG_INFO(LOG_MOD_SYSTEM, "SysTick is clocked by slow_timer (XTAL) at rate of %d MHz\n", \
        soc_base_clk / 1000000);
#endif
}

#if CONFIG_MODULE_XSPI_FLASH_ENABLED
/**
 * @brief	Initialize xSPI flash instance
 * @return	Success/error status
 */
static inline int32_t sys_xspi_flash_init(void)
{
    return flash_init(FLASH_INSTANCE_0, 0, SPI_NOR);
}
#endif /* CONFIG_MODULE_XSPI_FLASH_ENABLED */

#if CONFIG_MODULE_CRYPTO_ENABLED && CONFIG_MODULE_XSPI_FLASH_ENABLED
/**
 * \brief   Initialize AXI crypto on-the-fly decryption.
 */
static int32_t sys_axi_crypto_otf_init(void)
{
    st_nvm_fw  local_st_nvm;
    uint32_t *attribute_magic_num = (uint32_t*)(XSPI_XIP_BASE_ADDRESS);
    uint32_t *nvm_offset_in_flash = (uint32_t*)((XSPI_XIP_BASE_ADDRESS + NV_DATA_A_OFFSET));
    uint32_t *nvm_address_in_flash = (uint32_t*)((XSPI_XIP_BASE_ADDRESS + *nvm_offset_in_flash));
    uint32_t rc = ARM_DRIVER_OK;

    if (*attribute_magic_num == ATTRIBUTE_MAGIC_NUMBER) {
        if (*nvm_address_in_flash == FW_NVM_MAGIC_NUM) {
            memcpy(&local_st_nvm, nvm_address_in_flash, sizeof(st_nvm_fw));

            rc = crypto_AXIcryptOTF_init(&local_st_nvm.data.security);

            if (rc != ARM_DRIVER_OK) {
                LOG_ERROR(LOG_MOD_SYSTEM, "crypto_AXIcryptOTF_init() failed! rc = %d\n", rc);
            }
        } else {
            LOG_WARNING(LOG_MOD_SYSTEM, "fw_nvm section is not valid! \n");
        }
    } else {
        LOG_WARNING(LOG_MOD_SYSTEM, "No flash found \n");
    }

    /* return OK as we don't want to fail the case host boot with flash attached
       but not programmed. */
    return ARM_DRIVER_OK;
}
#endif // CONFIG_MODULE_CRYPTO_ENABLED && CONFIG_MODULE_XSPI_FLASH_ENABLED

#if defined(__clang__) && !defined(__ARMCC_VERSION)
__attribute__((section(".gnu.sgstubs")))
void llvm_dummy_stub(void) {
}

__attribute__((section(".sram.data")))
void llvm_dummy_sram_data(void) {
}
#endif

int syna_system_init(void)
{
    int32_t rc = ARM_DRIVER_OK;
    bool error_occured = false;

    /* initialize security bits for ethos-u*/
    if (sse300_sec_acc_init() != 0) {
        LOG_ERROR(LOG_MOD_GENERIC, "sse300_sec_acc_init() - failed");
    }

    /* Init system clocks. */
    clk_init();

    /* Init interrupt controller. */
    irq_init();

    /* Init Memory Protection Unit (MPU). */
    mpu_region_t mpu_regions_table[MPU_NUM_OF_REGIONS] = {0};
    mpu_create_region_table(mpu_regions_table);
    if ((rc = mpu_init(mpu_regions_table)) != MPU_OK) {
        LOG_ERROR(LOG_MOD_MPU,"mpu_init() failed! rc = %d\n", rc);
        error_occured = true;
    }

    /* Enable Instruction Cache. */
    if ((rc = cache_enable(CACHE_TYPE_INSTRUCTION)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_CACHE,"cache_enable(CACHE_TYPE_INSTRUCTION) failed! rc = %d\n", rc);
        error_occured = true;
    }

    /* Enable Data Cache. */
    if ((rc = cache_enable(CACHE_TYPE_DATA)) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_CACHE,"cache_enable(CACHE_TYPE_DATA) failed! rc = %d\n", rc);
        error_occured = true;
    }

#if CONFIG_MODULE_XSPI_FLASH_ENABLED
    /* Init xSPI flash interface. */
    rc = sys_xspi_flash_init();
    if ((rc != FLASH_DRIVER_OK) || (rc != FLASH_DRIVER_ERROR_NO_FLASH)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "sys_xspi_flash_init() failed! rc = %d\n", rc);
        error_occured = true;
    }
    if (flash_configure_direct_mode(FLASH_INSTANCE_0) != XSPI_DRIVER_OK) {
        error_occured = true;
    }
#endif

#if CONFIG_MODULE_CRYPTO_ENABLED && CONFIG_MODULE_XSPI_FLASH_ENABLED
    /* Init AXI crypto engine. */
    rc = sys_axi_crypto_otf_init();
    if ( rc != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "sys_axi_crypto_otf_init() failed! rc = %d\n", rc);
        error_occured = true;
    }
#endif

#if CONFIG_MODULE_WATCHDOG_ENABLED
    /* Initialize and start watchdog timer only if debugger is not attached */
    if (!debugger_is_attached()) {
        rc = watchdog_start(CONFIG_APP_WATCHDOG_INSTANCE, WATCHDOG_TIMEOUT_SECONDS);
        if (rc != WATCHDOG_STATUS_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "watchdog_start() failed! rc = %d\n", rc);
            error_occured = true;
        }
    } else {
        LOG_INFO(LOG_MOD_SYSTEM, "Debugger attached - watchdog not started\n");
    }
#endif

    /* System tick information */
    systick_init();

    if(error_occured != true) {
        LOG_INFO(LOG_MOD_SYSTEM, "System initialization complete without errors.\n");
    }

    return rc;
}

void syna_hash(void)
{
    LOG_INFO(LOG_MOD_SYSTEM, "M52:: Build Date %s Time %s Commit %s\n", BUILD_DATE, BUILD_TIME, GIT_COMMIT_HASH);
}
