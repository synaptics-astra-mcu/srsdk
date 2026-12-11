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
 * \file    timer_sample_app.c
 *
 * \brief   Timer driver sample application
 */
/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdbool.h>
#include <stdint.h>
#include "timer_sample_app.h"
#include "timer.h"
#include "logger.h"
#include "FreeRTOS.h"
#include "task.h"

/*******************************************************************************
*                              Variable definitions
*******************************************************************************/
static volatile uint32_t timer_callback_count;
static volatile uint32_t timer_callback_timer_id;
static volatile timer_event timer_callback_event;

/*******************************************************************************
*                           Function Definitions
*******************************************************************************/
/**
 * \brief Common callback used by sample-app timer testcases.
 *
 * \param timer_id Identifier of the timer that generated the callback.
 * \param event    Timer event associated with the callback.
 */
static void timer_sample_common_callback(uint32_t timer_id, timer_event event)
{
    timer_callback_count++;
    timer_callback_timer_id = timer_id;
    timer_callback_event = event;
}

/**
 * \brief Clear shared callback-observation state before a testcase begins.
 */
static void timer_sample_reset_callback_state(void)
{
    timer_callback_count = 0;
    timer_callback_timer_id = UINT32_MAX;
    timer_callback_event = TIMER_CANCELLED;
}

/**
 * \brief Wait until a callback counter reaches a target value or times out.
 *
 * \param counter    Pointer to the counter updated by the timer callback.
 * \param target     Minimum counter value required for success.
 * \param timeout_ms Maximum wait time in milliseconds.
 *
 * \return `true` when the target count is observed before timeout,
 *         otherwise `false`.
 */
static bool timer_sample_wait_for_counter(volatile uint32_t *counter,
                                          uint32_t target,
                                          uint32_t timeout_ms)
{
    TickType_t start = xTaskGetTickCount();
    TickType_t timeout_ticks = pdMS_TO_TICKS(timeout_ms);

    while ((xTaskGetTickCount() - start) <= timeout_ticks) {
        if (*counter >= target) {
            return true;
        }
        vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_TIMER_WAIT_STEP_MS));
    }

    return (*counter >= target);
}

/**
 * \brief Check whether the system counter advanced between two snapshots.
 *
 * \param low_1  Low 32-bit value from the first system-counter read.
 * \param high_1 High 32-bit value from the first system-counter read.
 * \param low_2  Low 32-bit value from the second system-counter read.
 * \param high_2 High 32-bit value from the second system-counter read.
 *
 * \return `true` when the second snapshot is greater than the first snapshot,
 *         otherwise `false`.
 */
static bool timer_sample_system_count_advanced(uint32_t low_1,
                                               uint32_t high_1,
                                               uint32_t low_2,
                                               uint32_t high_2)
{
    if (high_2 > high_1) {
        return true;
    }

    return ((high_2 == high_1) && (low_2 > low_1));
}

/**
 * \brief Validate blocking timer wait APIs in microseconds and ticks.
 *
 * \return timer_test_result_t Result of the testcase execution.
 */
timer_test_result_t timer_test_blocking_wait_apis(void)
{
    int32_t rc;

    LOG_INFO(LOG_MOD_TIMER, "=== [TMR-FN-01] Blocking Wait API Test ===\r\n");

    LOG_INFO(LOG_MOD_TIMER, " Waiting for %u us using blocking delay API...\r\n",
             CONFIG_APP_TIMER_WAIT_US);

    rc = timer_wait_us(CONFIG_APP_TIMER_WAIT_US);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Microsecond blocking wait failed: rc=%d\r\n", rc);
        return TIMER_TEST_FAIL;
    }

    LOG_INFO(LOG_MOD_TIMER, " Microsecond blocking wait completed\r\n");
    LOG_INFO(LOG_MOD_TIMER, " Waiting for %u ticks using blocking delay API...\r\n",
             CONFIG_APP_TIMER_WAIT_TICKS);

    rc = timer_wait_ticks(CONFIG_APP_TIMER_WAIT_TICKS);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Tick-based blocking wait failed: rc=%d\r\n", rc);
        return TIMER_TEST_FAIL;
    }

    LOG_INFO(LOG_MOD_TIMER, " Tick-based blocking wait completed\r\n");
    return TIMER_TEST_PASS;
}

/**
 * \brief Validate system-counter progression and remaining-time query APIs.
 *
 * \return timer_test_result_t Result of the testcase execution.
 */
timer_test_result_t timer_test_system_count_and_remaining(void)
{
    int32_t rc;
    uint32_t timer_id = UINT32_MAX;
    uint32_t low_1, high_1, low_2, high_2;
    uint32_t remaining_ticks, remaining_us;
    timer_status status;
    bool timer_started = false;

    LOG_INFO(LOG_MOD_TIMER, "=== [TMR-FN-04] System Count and Remaining Time Test ===\r\n");
    rc = timer_get_system_count(&low_1, &high_1);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to read initial system counter: rc=%d\r\n", rc);
        return TIMER_TEST_FAIL;
    }

    vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_TIMER_WAIT_STEP_MS));

    rc = timer_get_system_count(&low_2, &high_2);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to read second system counter: rc=%d\r\n", rc);
        return TIMER_TEST_FAIL;
    }

    if (!timer_sample_system_count_advanced(low_1, high_1, low_2, high_2)) {
        LOG_ERROR(LOG_MOD_TIMER, " System counter did not advance between snapshots\r\n");
        return TIMER_TEST_FAIL;
    }

    LOG_INFO(LOG_MOD_TIMER, " System counter advanced: [%u:%u] -> [%u:%u]\r\n",
             high_1, low_1, high_2, low_2);

    LOG_INFO(LOG_MOD_TIMER, " Verifying system counter progression and remaining time...\r\n");

    rc = timer_start_us(CONFIG_APP_TIMER_ONESHOT_TIMEOUT_US,
                        NULL,
                        &timer_id,
                        TIMER_MODE_ONE_SHOT);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to start one-shot timer: rc=%d\r\n", rc);
        return TIMER_TEST_FAIL;
    }

    timer_started = true;
    rc = timer_get_status(timer_id, &status);
    if ((rc != TIMER_NO_ERROR) || (status != TIMER_RUNNING)) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to read timer status after start: rc=%d status=%d\r\n",
                  rc, status);
        goto cleanup;
    }

    rc = timer_get_remaining_ticks(timer_id, &remaining_ticks);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to read remaining time in ticks: rc=%d\r\n", rc);
        goto cleanup;
    }

    rc = timer_get_remaining_us(timer_id, &remaining_us);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to read remaining time in microseconds: rc=%d\r\n", rc);
        goto cleanup;
    }

    if ((remaining_ticks == 0U) || (remaining_us == 0U)) {
        LOG_ERROR(LOG_MOD_TIMER, " Remaining time values are invalid: ticks=%u us=%u\r\n",
                  remaining_ticks, remaining_us);
        goto cleanup;
    }

    LOG_INFO(LOG_MOD_TIMER, " Remaining time: %u ticks, %u us\r\n",
             remaining_ticks, remaining_us);

    rc = timer_stop(timer_id);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to stop timer %u: rc=%d\r\n", timer_id, rc);
        return TIMER_TEST_FAIL;
    }

    timer_started = false;
    LOG_INFO(LOG_MOD_TIMER, " Remaining-time query completed and timer %u was stopped\r\n",
             timer_id);
    return TIMER_TEST_PASS;

cleanup:
    if (timer_started) {
        (void)timer_stop(timer_id);
    }

    return TIMER_TEST_FAIL;
}

/**
 * \brief Validate one-shot timer behavior and post-expiry idle transition.
 *
 * \return timer_test_result_t Result of the testcase execution.
 */
timer_test_result_t timer_test_oneshot_mode(void)
{
    int32_t rc;
    uint32_t timer_id = UINT32_MAX;
    timer_status status;
    uint32_t wait_ms;
    bool timer_started = false;

    timer_sample_reset_callback_state();

    LOG_INFO(LOG_MOD_TIMER, "=== [TMR-FN-02] One-Shot Mode Test ===\r\n");
    LOG_INFO(LOG_MOD_TIMER, " Starting one-shot timer for %u us...\r\n",
             CONFIG_APP_TIMER_ONESHOT_TIMEOUT_US);

    rc = timer_start_us(CONFIG_APP_TIMER_ONESHOT_TIMEOUT_US,
                        timer_sample_common_callback,
                        &timer_id,
                        TIMER_MODE_ONE_SHOT);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to start one-shot timer: rc=%d\r\n", rc);
        return TIMER_TEST_FAIL;
    }
    timer_started = true;
    rc = timer_get_status(timer_id, &status);
    if ((rc != TIMER_NO_ERROR) || (status != TIMER_RUNNING)) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to read timer status after start: rc=%d status=%d\r\n",
                  rc, status);
        goto cleanup;
    }

    wait_ms = (CONFIG_APP_TIMER_ONESHOT_TIMEOUT_US / 1000U) + CONFIG_APP_TIMER_MARGIN_MS;

    if (!timer_sample_wait_for_counter(&timer_callback_count, 1U, wait_ms)) {
        LOG_ERROR(LOG_MOD_TIMER, " Expiry callback was not received within %u ms\r\n", wait_ms);
        goto cleanup;
    }
    if (timer_callback_count != 1U) {
        LOG_ERROR(LOG_MOD_TIMER, " Expected exactly one callback, observed %u\r\n",
                  timer_callback_count);
        goto cleanup;
    }

    if (timer_callback_timer_id != timer_id) {
        LOG_ERROR(LOG_MOD_TIMER, " Callback timer id mismatch: expected %u got %u\r\n",
                  timer_id, timer_callback_timer_id);
        goto cleanup;
    }

    if (timer_callback_event != TIMER_EXPIRED) {
        LOG_ERROR(LOG_MOD_TIMER, " Callback event mismatch: expected EXPIRED got %s\r\n",
                  (timer_callback_event == TIMER_EXPIRED) ? "EXPIRED" :
                  ((timer_callback_event == TIMER_CANCELLED) ? "CANCELLED" : "UNKNOWN"));
        goto cleanup;
    }

    LOG_INFO(LOG_MOD_TIMER, " Callback received from timer %u: count=%u event=%s\r\n",
             timer_callback_timer_id,
             timer_callback_count,
             (timer_callback_event == TIMER_EXPIRED) ? "EXPIRED" :
             ((timer_callback_event == TIMER_CANCELLED) ? "CANCELLED" : "UNKNOWN"));

    vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_TIMER_POST_ONESHOT_GUARD_MS));
    if (timer_callback_count != 1U) {
        LOG_ERROR(LOG_MOD_TIMER, " Callback repeated unexpectedly: count=%u\r\n",
                  timer_callback_count);
        goto cleanup;
    }

    rc = timer_get_status(timer_id, &status);
    if ((rc != TIMER_NO_ERROR) || (status != TIMER_IDLE)) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to confirm IDLE state after expiry: rc=%d status=%d\r\n",
                  rc, status);
        goto cleanup;
    }

    LOG_INFO(LOG_MOD_TIMER, " Timer returned to %s after one-shot expiry\r\n",
             (status == TIMER_RUNNING) ? "RUNNING" :
             ((status == TIMER_IDLE) ? "IDLE" : "UNKNOWN"));
    return TIMER_TEST_PASS;

cleanup:
    if (timer_started) {
        (void)timer_stop(timer_id);
    }

    return TIMER_TEST_FAIL;
}

/**
 * \brief Validate periodic timer behavior and explicit stop handling.
 *
 * \return timer_test_result_t Result of the testcase execution.
 */
timer_test_result_t timer_test_periodic_mode(void)
{
    int32_t rc;
    uint32_t timer_id = UINT32_MAX;
    timer_status status;
    uint32_t target_hits = CONFIG_APP_TIMER_PERIODIC_TARGET_HITS;
    uint32_t count_after_stop;
    uint32_t timeout_ms;
    bool timer_started = false;

    timer_sample_reset_callback_state();

    LOG_INFO(LOG_MOD_TIMER, "=== [TMR-FN-03] Periodic Mode Test ===\r\n");
    LOG_INFO(LOG_MOD_TIMER, " Starting periodic timer for %u us...\r\n",
             CONFIG_APP_TIMER_PERIODIC_TIMEOUT_US);

    rc = timer_start_us(CONFIG_APP_TIMER_PERIODIC_TIMEOUT_US,
                        timer_sample_common_callback,
                        &timer_id,
                        TIMER_MODE_PERIODIC);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to start periodic timer: rc=%d\r\n", rc);
        return TIMER_TEST_FAIL;
    }

    timer_started = true;
    rc = timer_get_status(timer_id, &status);
    if ((rc != TIMER_NO_ERROR) || (status != TIMER_RUNNING)) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to read timer status after start: rc=%d status=%d\r\n",
                  rc, status);
        goto cleanup;
    }

    timeout_ms = ((CONFIG_APP_TIMER_PERIODIC_TIMEOUT_US / 1000U) * target_hits * 4U) +
                 CONFIG_APP_TIMER_MARGIN_MS;

    if (!timer_sample_wait_for_counter(&timer_callback_count, target_hits, timeout_ms)) {
        LOG_ERROR(LOG_MOD_TIMER, " Expected %u periodic callbacks within %u ms, observed %u\r\n",
                  target_hits, timeout_ms, timer_callback_count);
        goto cleanup;
    }
    if (timer_callback_timer_id != timer_id) {
        LOG_ERROR(LOG_MOD_TIMER, " Callback timer id mismatch: expected %u got %u\r\n",
                  timer_id, timer_callback_timer_id);
        goto cleanup;
    }

    if (timer_callback_event != TIMER_EXPIRED) {
        LOG_ERROR(LOG_MOD_TIMER, " Callback event mismatch: expected EXPIRED got %s\r\n",
                  (timer_callback_event == TIMER_EXPIRED) ? "EXPIRED" :
                  ((timer_callback_event == TIMER_CANCELLED) ? "CANCELLED" : "UNKNOWN"));
        goto cleanup;
    }

    LOG_INFO(LOG_MOD_TIMER, " Observed %u callbacks from timer %u\r\n",
             timer_callback_count, timer_callback_timer_id);

    rc = timer_stop(timer_id);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to stop timer %u: rc=%d\r\n", timer_id, rc);
        return TIMER_TEST_FAIL;
    }

    timer_started = false;
    rc = timer_get_status(timer_id, &status);
    if ((rc != TIMER_NO_ERROR) || (status != TIMER_IDLE)) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to confirm IDLE state after stop: rc=%d status=%d\r\n",
                  rc, status);
        return TIMER_TEST_FAIL;
    }

    LOG_INFO(LOG_MOD_TIMER, " Timer stopped and moved to %s\r\n",
             (status == TIMER_RUNNING) ? "RUNNING" :
             ((status == TIMER_IDLE) ? "IDLE" : "UNKNOWN"));

    count_after_stop = timer_callback_count;
    vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_TIMER_PERIODIC_STOP_GUARD_MS));

    if (timer_callback_count != count_after_stop) {
        LOG_ERROR(LOG_MOD_TIMER, " Callback count changed after stop: before=%u after=%u\r\n",
                  count_after_stop, timer_callback_count);
        return TIMER_TEST_FAIL;
    }

    LOG_INFO(LOG_MOD_TIMER, " No additional callbacks observed after stop\r\n");
    return TIMER_TEST_PASS;

cleanup:
    if (timer_started) {
        (void)timer_stop(timer_id);
    }

    return TIMER_TEST_FAIL;
}

/**
 * \brief Validate cancelling a running one-shot timer before expiry.
 *
 * \return timer_test_result_t Result of the testcase execution.
 */
timer_test_result_t timer_test_cancel_running_oneshot(void)
{
    int32_t rc;
    uint32_t timer_id = UINT32_MAX;
    timer_status status;
    bool timer_started = false;

    timer_sample_reset_callback_state();

    LOG_INFO(LOG_MOD_TIMER, "=== [TMR-FN-05] Cancel Running One-Shot Test ===\r\n");
    LOG_INFO(LOG_MOD_TIMER, " Cancel: starting one-shot timer for %u us...\r\n",
             CONFIG_APP_TIMER_CANCEL_TIMEOUT_US);

    rc = timer_start_us(CONFIG_APP_TIMER_CANCEL_TIMEOUT_US,
                        timer_sample_common_callback,
                        &timer_id,
                        TIMER_MODE_ONE_SHOT);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Cancel: failed to start one-shot timer: rc=%d\r\n", rc);
        return TIMER_TEST_FAIL;
    }

    timer_started = true;
    rc = timer_get_status(timer_id, &status);
    if ((rc != TIMER_NO_ERROR) || (status != TIMER_RUNNING)) {
        LOG_ERROR(LOG_MOD_TIMER, " Cancel: failed to read timer status after start: rc=%d status=%d\r\n",
                  rc, status);
        goto cleanup;
    }

    vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_TIMER_CANCEL_AFTER_MS));

    rc = timer_stop(timer_id);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Cancel: failed to stop timer %u: rc=%d\r\n", timer_id, rc);
        return TIMER_TEST_FAIL;
    }

    timer_started = false;

    rc = timer_get_status(timer_id, &status);
    if ((rc != TIMER_NO_ERROR) || (status != TIMER_IDLE)) {
        LOG_ERROR(LOG_MOD_TIMER, " Cancel: failed to confirm IDLE state after stop: rc=%d status=%d\r\n",
                  rc, status);
        return TIMER_TEST_FAIL;
    }

    LOG_INFO(LOG_MOD_TIMER, " Cancel: timer %u stopped before expiry, status=%s\r\n",
             timer_id,
             (status == TIMER_RUNNING) ? "RUNNING" :
             ((status == TIMER_IDLE) ? "IDLE" : "UNKNOWN"));

    vTaskDelay(pdMS_TO_TICKS((CONFIG_APP_TIMER_CANCEL_TIMEOUT_US / 1000U) +
                             CONFIG_APP_TIMER_MARGIN_MS));
    if (timer_callback_count != 0U) {
        LOG_ERROR(LOG_MOD_TIMER, " Cancel: expiry callback was observed after stop: count=%u\r\n",
                  timer_callback_count);
        return TIMER_TEST_FAIL;
    }

    LOG_INFO(LOG_MOD_TIMER, " Cancel: no expiry callback observed after cancellation\r\n");
    return TIMER_TEST_PASS;

cleanup:
    if (timer_started) {
        (void)timer_stop(timer_id);
    }

    return TIMER_TEST_FAIL;
}

/**
 * \brief Validate one-shot and periodic behavior on slow-clock timers.
 *
 * \return timer_test_result_t Result of the testcase execution.
 */
timer_test_result_t timer_test_slowclk_modes(void)
{
    int32_t rc;
    uint32_t timer_id = UINT32_MAX;
    timer_status status;
    uint32_t timeout_ms;
    uint32_t target_hits = CONFIG_APP_TIMER_PERIODIC_TARGET_HITS;
    uint32_t count_after_stop;
    bool timer_started = false;

    timer_sample_reset_callback_state();

    LOG_INFO(LOG_MOD_TIMER, "=== [TMR-FN-06] Slow-Clock Timer Mode Test ===\r\n");
    LOG_INFO(LOG_MOD_TIMER, " Starting slow-clock one-shot timer for %u us...\r\n",
             CONFIG_APP_TIMER_SLOWCLK_TIMEOUT_US);

    rc = timer_start_us_slowclk(CONFIG_APP_TIMER_SLOWCLK_TIMEOUT_US,
                                timer_sample_common_callback,
                                &timer_id,
                                TIMER_MODE_ONE_SHOT);

    if (rc == TIMER_ERROR_INVALID_ID) {
        LOG_INFO(LOG_MOD_TIMER, " Slow-clock timer is not available on this target; skipping test\r\n");
        return TIMER_TEST_SKIP;
    }

    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to start slow-clock one-shot timer: rc=%d\r\n", rc);
        return TIMER_TEST_FAIL;
    }

    timer_started = true;
    rc = timer_get_status(timer_id, &status);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to read slow-clock timer status after start: rc=%d\r\n",
                  rc);
        goto cleanup;
    }

    timeout_ms = (CONFIG_APP_TIMER_SLOWCLK_TIMEOUT_US / 1000U) + CONFIG_APP_TIMER_MARGIN_MS;

    if (!timer_sample_wait_for_counter(&timer_callback_count, 1U, timeout_ms)) {
        LOG_ERROR(LOG_MOD_TIMER, " Slow-clock one-shot callback was not received within %u ms\r\n",
                  timeout_ms);
        goto cleanup;
    }

    if ((timer_callback_timer_id != timer_id) ||
        (timer_callback_event != TIMER_EXPIRED)) {
        LOG_ERROR(LOG_MOD_TIMER, " Slow-clock one-shot callback validation failed: id=%u event=%s\r\n",
                  timer_callback_timer_id,
                  (timer_callback_event == TIMER_EXPIRED) ? "EXPIRED" :
                  ((timer_callback_event == TIMER_CANCELLED) ? "CANCELLED" : "UNKNOWN"));
        goto cleanup;
    }

    LOG_INFO(LOG_MOD_TIMER, " Slow-clock one-shot callback received from timer %u\r\n",
             timer_callback_timer_id);

    rc = timer_get_status(timer_id, &status);
    if ((rc != TIMER_NO_ERROR) || (status != TIMER_IDLE)) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to confirm IDLE state after slow-clock one-shot: rc=%d status=%d\r\n",
                  rc, status);
        goto cleanup;
    }

    LOG_INFO(LOG_MOD_TIMER, " Slow-clock one-shot timer returned to %s\r\n",
             (status == TIMER_RUNNING) ? "RUNNING" :
             ((status == TIMER_IDLE) ? "IDLE" : "UNKNOWN"));

    timer_started = false;
    /* Reset shared callback state so the periodic phase is validated independently. */
    timer_sample_reset_callback_state();
    LOG_INFO(LOG_MOD_TIMER, " Starting slow-clock periodic timer for %u us...\r\n",
             CONFIG_APP_TIMER_SLOWCLK_PERIODIC_TIMEOUT_US);

    rc = timer_start_us_slowclk(CONFIG_APP_TIMER_SLOWCLK_PERIODIC_TIMEOUT_US,
                                timer_sample_common_callback,
                                &timer_id,
                                TIMER_MODE_PERIODIC);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to start slow-clock periodic timer: rc=%d\r\n", rc);
        return TIMER_TEST_FAIL;
    }

    timer_started = true;
    rc = timer_get_status(timer_id, &status);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to read slow-clock periodic status after start: rc=%d\r\n",
                  rc);
        goto cleanup;
    }

    timeout_ms = ((CONFIG_APP_TIMER_SLOWCLK_PERIODIC_TIMEOUT_US / 1000U) * target_hits * 4U) +
                 CONFIG_APP_TIMER_MARGIN_MS;

    if (!timer_sample_wait_for_counter(&timer_callback_count, target_hits, timeout_ms)) {
        LOG_ERROR(LOG_MOD_TIMER, " Expected %u slow-clock periodic callbacks, observed %u\r\n",
                  target_hits, timer_callback_count);
        goto cleanup;
    }
    if ((timer_callback_timer_id != timer_id) ||
        (timer_callback_event != TIMER_EXPIRED)) {
        LOG_ERROR(LOG_MOD_TIMER, " Slow-clock periodic callback validation failed: id=%u event=%s\r\n",
                  timer_callback_timer_id,
                  (timer_callback_event == TIMER_EXPIRED) ? "EXPIRED" :
                  ((timer_callback_event == TIMER_CANCELLED) ? "CANCELLED" : "UNKNOWN"));
        goto cleanup;
    }

    LOG_INFO(LOG_MOD_TIMER, " Observed %u slow-clock periodic callbacks from timer %u\r\n",
             timer_callback_count, timer_callback_timer_id);

    rc = timer_stop(timer_id);
    if (rc != TIMER_NO_ERROR) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to stop slow-clock periodic timer %u: rc=%d\r\n",
                  timer_id, rc);
        return TIMER_TEST_FAIL;
    }

    timer_started = false;
    rc = timer_get_status(timer_id, &status);
    if ((rc != TIMER_NO_ERROR) || (status != TIMER_IDLE)) {
        LOG_ERROR(LOG_MOD_TIMER, " Failed to confirm IDLE state after slow-clock periodic stop: rc=%d status=%d\r\n",
                  rc, status);
        return TIMER_TEST_FAIL;
    }

    LOG_INFO(LOG_MOD_TIMER, " Slow-clock periodic timer stopped and moved to %s\r\n",
             (status == TIMER_RUNNING) ? "RUNNING" :
             ((status == TIMER_IDLE) ? "IDLE" : "UNKNOWN"));

    count_after_stop = timer_callback_count;
    vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_TIMER_PERIODIC_STOP_GUARD_MS));

    if (timer_callback_count != count_after_stop) {
        LOG_ERROR(LOG_MOD_TIMER, " Slow-clock callback count changed after stop: before=%u after=%u\r\n",
                  count_after_stop, timer_callback_count);
        return TIMER_TEST_FAIL;
    }

    LOG_INFO(LOG_MOD_TIMER, " No additional slow-clock callbacks observed after stop\r\n");
    return TIMER_TEST_PASS;

cleanup:
    if (timer_started) {
        (void)timer_stop(timer_id);
    }

    return TIMER_TEST_FAIL;
}

/**
 * \brief Execute the configured timer sample-app testcase sequence.
 */
void timer_sample_app_main(void)
{
    timer_test_result_t result;

    LOG_INFO(LOG_MOD_TIMER, "\r\n");
    LOG_INFO(LOG_MOD_TIMER, "========================================\r\n");
    LOG_INFO(LOG_MOD_TIMER, " Timer Sample Application\r\n");
    LOG_INFO(LOG_MOD_TIMER, "========================================\r\n");
    LOG_INFO(LOG_MOD_TIMER, " Running the configured timer validation testcases\r\n");

#if defined(CONFIG_APP_TIMER_TEST_BLOCKING_WAIT_APIS)
    result = timer_test_blocking_wait_apis();
    if (result == TIMER_TEST_PASS) {
        LOG_INFO(LOG_MOD_TIMER, "=== [TMR-FN-01] Blocking Wait API Test PASSED ===\r\n\r\n");
    } else {
        LOG_ERROR(LOG_MOD_TIMER, "=== [TMR-FN-01] Blocking Wait API Test FAILED ===\r\n\r\n");
        vTaskDelete(NULL);
        return;
    }
#endif

#if defined(CONFIG_APP_TIMER_TEST_ONESHOT_MODE)
    result = timer_test_oneshot_mode();
    if (result == TIMER_TEST_PASS) {
        LOG_INFO(LOG_MOD_TIMER, "=== [TMR-FN-02] One-Shot Mode Test PASSED ===\r\n\r\n");
    } else {
        LOG_ERROR(LOG_MOD_TIMER, "=== [TMR-FN-02] One-Shot Mode Test FAILED ===\r\n\r\n");
        vTaskDelete(NULL);
        return;
    }
#endif

#if defined(CONFIG_APP_TIMER_TEST_PERIODIC_MODE)
    result = timer_test_periodic_mode();
    if (result == TIMER_TEST_PASS) {
        LOG_INFO(LOG_MOD_TIMER, "=== [TMR-FN-03] Periodic Mode Test PASSED ===\r\n\r\n");
    } else {
        LOG_ERROR(LOG_MOD_TIMER, "=== [TMR-FN-03] Periodic Mode Test FAILED ===\r\n\r\n");
        vTaskDelete(NULL);
        return;
    }
#endif

#if defined(CONFIG_APP_TIMER_TEST_SYSTEM_COUNT_AND_REMAINING)
    result = timer_test_system_count_and_remaining();
    if (result == TIMER_TEST_PASS) {
        LOG_INFO(LOG_MOD_TIMER, "=== [TMR-FN-04] System Count and Remaining Time Test PASSED ===\r\n\r\n");
    } else {
        LOG_ERROR(LOG_MOD_TIMER, "=== [TMR-FN-04] System Count and Remaining Time Test FAILED ===\r\n\r\n");
        vTaskDelete(NULL);
        return;
    }
#endif

#if defined(CONFIG_APP_TIMER_TEST_CANCEL_RUNNING_ONESHOT)
    result = timer_test_cancel_running_oneshot();
    if (result == TIMER_TEST_PASS) {
        LOG_INFO(LOG_MOD_TIMER, "=== [TMR-FN-05] Cancel Running One-Shot Test PASSED ===\r\n\r\n");
    } else {
        LOG_ERROR(LOG_MOD_TIMER, "=== [TMR-FN-05] Cancel Running One-Shot Test FAILED ===\r\n\r\n");
        vTaskDelete(NULL);
        return;
    }
#endif

#if defined(CONFIG_APP_TIMER_TEST_SLOWCLK_MODES)
    result = timer_test_slowclk_modes();
    if (result == TIMER_TEST_PASS) {
        LOG_INFO(LOG_MOD_TIMER, "=== [TMR-FN-06] Slow-Clock Timer Mode Test PASSED ===\r\n\r\n");
    } else {
        LOG_ERROR(LOG_MOD_TIMER, "=== [TMR-FN-06] Slow-Clock Timer Mode Test FAILED ===\r\n\r\n");
        vTaskDelete(NULL);
        return;
    }
#endif

    LOG_INFO(LOG_MOD_TIMER, "=== Timer Sample Application Execution Completed ===\r\n");

    vTaskDelete(NULL);
}
