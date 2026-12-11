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
 * @file    watchdog_sample_app.c
 *
 * @brief   Watchdog driver sample application for SL2610
 *
 * @details Implements 5 watchdog test cases:
 *          WDG-FN-01: Start watchdog, do not service - verify reset
 *          WDG-FN-02: 5s timeout, refresh every 2s for 10s - no reset
 *          WDG-FN-03: 3s timeout, refresh every 1s - normal operation
 *          WDG-FN-04: Stop/restart with new timeout
 *          WDG-FN-05: Multiple refreshes before expiry
 *
 *          NOTE: SL2610 does NOT have AON module, so WDG-FN-01 cannot
 *          verify the reset cause via AON POR registers. The test will
 *          start the watchdog without servicing and the system should
 *          reset. Verification is done by observing the system reboot.
 */

#include <assert.h>
#include "watchdog_sample_app.h"
#include "watchdog.h"
#include "watchdog_internal.h"
#include "clk.h"
#include "hw_reg_macro.h"
#include "timer.h"
#include "logger.h"
#include "FreeRTOS.h"
#include "task.h"
#include "secure_definition.h"

static uint32_t reset_test_phase __attribute__((section(".noinit")));

/**
 * @brief   WDG-FN-01: Start watchdog, do not service - system resets after timeout
 * @details SL2610 does NOT have AON, so we cannot programmatically verify the
 *          reset cause. The test starts the watchdog with a 2s timeout and
 *          does not service it. The system should reset.
 *          Verification: observe system reboot on the console.
 */
static uint32_t wdg_fn_01_reset_no_service(void)
{
    int32_t rc;

    if (reset_test_phase != CONFIG_APP_WATCHDOG_RESET_MAGIC) {
        /* Phase 1: Start watchdog and wait for reset */
        LOG_INFO(LOG_MOD_WATCHDOG, "=== WDG-FN-01: WATCHDOG RESET TEST Phase 1 ===\n");
        LOG_INFO(LOG_MOD_WATCHDOG, "Starting watchdog with 2s timeout, no servicing.\n");
        LOG_INFO(LOG_MOD_WATCHDOG, "System should reset in ~2 seconds.\n");
        LOG_INFO(LOG_MOD_WATCHDOG, "NOTE: SL2610 has no AON - verify reset by observing reboot.\n");

        /* Small delay to let system stabilize */
        vTaskDelay(pdMS_TO_TICKS(100));

        reset_test_phase = CONFIG_APP_WATCHDOG_RESET_MAGIC;
        rc = watchdog_start(CONFIG_APP_WATCHDOG_INSTANCE, 2);
        if (rc != WATCHDOG_STATUS_OK) {
            LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog_start returned %d\n", rc);
            reset_test_phase = 0;
            return 1;
        }

        /* If reset does not happen within this window, fail this test case
         * instead of force-triggering a reset path. */
        vTaskDelay(pdMS_TO_TICKS(5000));
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog timeout did not reset system.\n");
        (void)watchdog_stop(CONFIG_APP_WATCHDOG_INSTANCE);
        reset_test_phase = 0;
        return 1;
    } else {
        /* Phase 2: After reset, we know watchdog triggered the reset */
        LOG_INFO(LOG_MOD_WATCHDOG, "=== WDG-FN-01: WATCHDOG RESET TEST Phase 2 ===\n");
        LOG_INFO(LOG_MOD_WATCHDOG, "System reset occurred after watchdog timeout!\n");
        LOG_INFO(LOG_MOD_WATCHDOG, "PASS: WDG-FN-01 - System reset detected (no AON verification)\n");
        reset_test_phase = 0;
        return 0;
    }
}

/**
 * @brief   WDG-FN-02: 5s timeout, refresh every 2s for 10s - no reset occurs
 */
static uint32_t wdg_fn_02_long_timeout_refresh(void)
{
    int32_t rc;
    uint32_t i;
    const uint32_t timeout_seconds = 5;
    const uint32_t refresh_interval_s = 2;
    const uint32_t test_duration_s = 10;

    LOG_INFO(LOG_MOD_WATCHDOG, "=== WDG-FN-02: 5s timeout, 2s refresh, 10s duration ===\n");
    rc = watchdog_start(CONFIG_APP_WATCHDOG_INSTANCE, timeout_seconds);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog_start returned %d\n", rc);
        return 1;
    }

    for (i = 0; i < test_duration_s / refresh_interval_s; i++) {
        timer_wait_us(refresh_interval_s * 1000000);
        LOG_INFO(LOG_MOD_WATCHDOG, "[t=%us] Refreshing watchdog...\n", (i + 1) * refresh_interval_s);
        rc = watchdog_refresh(CONFIG_APP_WATCHDOG_INSTANCE);
        if (rc != WATCHDOG_STATUS_OK) {
            LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: Refresh failed at t=%us, rc=%d\n",
                      (i + 1) * refresh_interval_s, rc);
            watchdog_stop(CONFIG_APP_WATCHDOG_INSTANCE);
            return 1;
        }
    }
    rc = watchdog_stop(CONFIG_APP_WATCHDOG_INSTANCE);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog_stop returned %d\n", rc);
        return 1;
    }

    LOG_INFO(LOG_MOD_WATCHDOG, "PASS: WDG-FN-02 - No reset occurred\n");
    return 0;
}

/**
 * @brief   WDG-FN-03: 3s timeout, refresh every 1s - normal periodic operation
 */
static uint32_t wdg_fn_03_normal_operation(void)
{
    int32_t rc;
    uint32_t i;
    const uint32_t timeout_seconds = 3;
    const uint32_t refresh_interval_ms = 1000;
    const uint32_t test_duration_s = 10;

    LOG_INFO(LOG_MOD_WATCHDOG, "=== WDG-FN-03: 3s timeout, 1s refresh, 10s duration ===\n");
    rc = watchdog_start(CONFIG_APP_WATCHDOG_INSTANCE, timeout_seconds);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog_start returned %d\n", rc);
        return 1;
    }

    for (i = 0; i < test_duration_s; i++) {
        timer_wait_us(refresh_interval_ms * 1000);
        LOG_INFO(LOG_MOD_WATCHDOG, "[t=%us] Refreshing watchdog...\n", i + 1);
        rc = watchdog_refresh(CONFIG_APP_WATCHDOG_INSTANCE);
        if (rc != WATCHDOG_STATUS_OK) {
            LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: Refresh failed at t=%us, rc=%d\n", i + 1, rc);
            watchdog_stop(CONFIG_APP_WATCHDOG_INSTANCE);
            return 1;
        }
    }
    rc = watchdog_stop(CONFIG_APP_WATCHDOG_INSTANCE);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog_stop returned %d\n", rc);
        return 1;
    }

    LOG_INFO(LOG_MOD_WATCHDOG, "PASS: WDG-FN-03 - Watchdog did not trigger during normal operation\n");
    return 0;
}

/**
 * @brief   WDG-FN-04: 5s timeout, refresh at 2s, stop at 3s, restart with 4s timeout
 */
static uint32_t wdg_fn_04_stop_restart(void)
{
    int32_t rc;

    LOG_INFO(LOG_MOD_WATCHDOG, "=== WDG-FN-04: Stop/restart with new timeout ===\n");

    /* Start with 5s timeout */
    LOG_INFO(LOG_MOD_WATCHDOG, "Starting with 5s timeout\n");
    rc = watchdog_start(CONFIG_APP_WATCHDOG_INSTANCE, 5);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog_start(5s) returned %d\n", rc);
        return 1;
    }

    /* Refresh at t=2s */
    LOG_INFO(LOG_MOD_WATCHDOG, "Waiting 2s then refreshing...\n");
    timer_wait_us(2000000);
    rc = watchdog_refresh(CONFIG_APP_WATCHDOG_INSTANCE);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: Refresh at 2s failed, rc=%d\n", rc);
            watchdog_stop(CONFIG_APP_WATCHDOG_INSTANCE);
        return 1;
    }

    /* Stop at t=3s */
    LOG_INFO(LOG_MOD_WATCHDOG, "Waiting 1s more (t=3s) then stopping...\n");
    timer_wait_us(1000000);
    rc = watchdog_stop(CONFIG_APP_WATCHDOG_INSTANCE);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog_stop returned %d\n", rc);
        return 1;
    }

    /* Restart with 4s timeout */
    LOG_INFO(LOG_MOD_WATCHDOG, "Restarting with 4s timeout\n");
    rc = watchdog_start(CONFIG_APP_WATCHDOG_INSTANCE, 4);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog_start(4s) returned %d\n", rc);
        return 1;
    }

    /* Refresh after 2s to verify new timeout works */
    timer_wait_us(2000000);
    rc = watchdog_refresh(CONFIG_APP_WATCHDOG_INSTANCE);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: Refresh after restart failed, rc=%d\n", rc);
            watchdog_stop(CONFIG_APP_WATCHDOG_INSTANCE);
        return 1;
    }
    rc = watchdog_stop(CONFIG_APP_WATCHDOG_INSTANCE);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog_stop after restart returned %d\n", rc);
        return 1;
    }

    LOG_INFO(LOG_MOD_WATCHDOG, "PASS: WDG-FN-04 - Stop/restart with new timeout successful\n");
    return 0;
}

/**
 * @brief   WDG-FN-05: 2s timeout, refresh every 0.5s multiple times before expiry
 */
static uint32_t wdg_fn_05_multiple_refresh(void)
{
    int32_t rc;
    uint32_t i;
    const uint32_t timeout_seconds = 2;
    const uint32_t refresh_interval_us = 500000; /* 0.5s */
    const uint32_t num_refreshes = 8;            /* 4 seconds total */

    LOG_INFO(LOG_MOD_WATCHDOG, "=== WDG-FN-05: 2s timeout, 0.5s refresh, %u refreshes ===\n",
             num_refreshes);
    rc = watchdog_start(CONFIG_APP_WATCHDOG_INSTANCE, timeout_seconds);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog_start returned %d\n", rc);
        return 1;
    }

    for (i = 0; i < num_refreshes; i++) {
        timer_wait_us(refresh_interval_us);
        rc = watchdog_refresh(CONFIG_APP_WATCHDOG_INSTANCE);
        if (rc != WATCHDOG_STATUS_OK) {
            LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: Refresh #%u failed, rc=%d\n", i + 1, rc);
            watchdog_stop(CONFIG_APP_WATCHDOG_INSTANCE);
            return 1;
        }
        LOG_INFO(LOG_MOD_WATCHDOG, "Refresh #%u OK\n", i + 1);
    }
    rc = watchdog_stop(CONFIG_APP_WATCHDOG_INSTANCE);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog_stop returned %d\n", rc);
        return 1;
    }

    LOG_INFO(LOG_MOD_WATCHDOG, "PASS: WDG-FN-05 - All %u refreshes succeeded\n", num_refreshes);
    return 0;
}

/**
 * @brief   Main entry point for watchdog sample application
 * @details Runs all 5 test cases. WDG-FN-01 is run first since it requires
 *          a clean GWDT state (no prior start/stop cycles) and causes a reset.
 *          After reset, Phase 2 verifies FN-01 then runs FN-02 through FN-05.
 */
void watchdog_sample_app_main(void)
{
    uint32_t pass_count = 0;
    uint32_t fail_count = 0;
    uint32_t rc;
    uint32_t rst_cause = soc_get_reset_cause();
    bool is_wdt_reset = soc_is_sw_reset_cause(rst_cause);

    LOG_INFO(LOG_MOD_WATCHDOG, "========================================\n");
    LOG_INFO(LOG_MOD_WATCHDOG, "  Watchdog Sample Application (SL2610)\n");
    LOG_INFO(LOG_MOD_WATCHDOG, "========================================\n");
    LOG_INFO(LOG_MOD_WATCHDOG, "CHIP_RST_CAUSE_STS=0x%08x\n", rst_cause);

    LOG_INFO(LOG_MOD_WATCHDOG, "Mode: WATCHDOG_INSTANCE=%d\n", CONFIG_APP_WATCHDOG_INSTANCE);

    /* Configure all watchdog peripherals and system counter as secure for this application */
    if (ppc_set_peripheral_secure("MCU_WD0", true) != 0) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: Failed to configure MCU_WD0 as secure\n");
        vTaskDelete(NULL);
        return;
    }
    if (ppc_set_peripheral_secure("MCU_WD1", true) != 0) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: Failed to configure MCU_WD1 as secure\n");
        vTaskDelete(NULL);
        return;
    }
    if (ppc_set_peripheral_secure("MCU_WD2", true) != 0) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: Failed to configure MCU_WD2 as secure\n");
        vTaskDelete(NULL);
        return;
    }
    if (ppc_set_peripheral_secure("MCU_SYSCOUNT_CTRL", true) != 0) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: Failed to configure MCU_SYSCOUNT_CTRL as secure\n");
        vTaskDelete(NULL);
        return;
    }

    /* Initialize watchdog driver and register IRQ handlers */
    rc = watchdog_init();
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "FAIL: watchdog_init() returned %d\n", rc);
        vTaskDelete(NULL);
        return;
    }

    /* Check if we are in phase 2 of WDG-FN-01 (after watchdog reset)*/
    if (is_wdt_reset || (reset_test_phase == CONFIG_APP_WATCHDOG_RESET_MAGIC)) {
        LOG_INFO(LOG_MOD_WATCHDOG, "Detected post-reset phase for WDG-FN-01\n");
        rc = wdg_fn_01_reset_no_service();
        if (rc == 0) { pass_count++; } else { fail_count++; }

        /* After reset, run the remaining functional tests */
        rc = wdg_fn_02_long_timeout_refresh();
        if (rc == 0) { pass_count++; } else { fail_count++; }

        rc = wdg_fn_03_normal_operation();
        if (rc == 0) { pass_count++; } else { fail_count++; }

        rc = wdg_fn_04_stop_restart();
        if (rc == 0) { pass_count++; } else { fail_count++; }

        rc = wdg_fn_05_multiple_refresh();
        if (rc == 0) { pass_count++; } else { fail_count++; }

        LOG_INFO(LOG_MOD_WATCHDOG, "========================================\n");
        LOG_INFO(LOG_MOD_WATCHDOG, "  Results: %u passed, %u failed (of 5)\n", pass_count, fail_count);
        LOG_INFO(LOG_MOD_WATCHDOG, "========================================\n");
        LOG_INFO(LOG_MOD_WATCHDOG, "All watchdog tests complete!\n");

        vTaskDelete(NULL);
        return;
    }

    /* First boot: Run WDG-FN-01 first since it requires a clean GWDT state
     * (no prior watchdog start/stop cycles). This causes a system reset. */
    LOG_INFO(LOG_MOD_WATCHDOG, "Running WDG-FN-01 (will cause system reset)...\n");
    rc = wdg_fn_01_reset_no_service();

    /* Should not reach here if WDG-FN-01 works correctly */
    LOG_ERROR(LOG_MOD_WATCHDOG, "ERROR: WDG-FN-01 did not cause reset!\n");
    fail_count++;

    /* If reset didn't happen, run remaining tests anyway */
    rc = wdg_fn_02_long_timeout_refresh();
    if (rc == 0) { pass_count++; } else { fail_count++; }

    rc = wdg_fn_03_normal_operation();
    if (rc == 0) { pass_count++; } else { fail_count++; }

    rc = wdg_fn_04_stop_restart();
    if (rc == 0) { pass_count++; } else { fail_count++; }

    rc = wdg_fn_05_multiple_refresh();
    if (rc == 0) { pass_count++; } else { fail_count++; }

    LOG_INFO(LOG_MOD_WATCHDOG, "========================================\n");
    LOG_INFO(LOG_MOD_WATCHDOG, "  Results: %u passed, %u failed (of 5)\n", pass_count, fail_count);
    LOG_INFO(LOG_MOD_WATCHDOG, "========================================\n");

    watchdog_deinit();
    vTaskDelete(NULL);
}
