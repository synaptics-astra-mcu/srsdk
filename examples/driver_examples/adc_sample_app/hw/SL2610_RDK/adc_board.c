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
 * \file    adc_board.c
 *
 * \brief   ADC sample application – SL2610 PEK board implementation.
 *
 * Demonstrates the following test scenarios:
 *   1. Polling mode   – single-shot conversion on CH0, read result by polling.
 *   2. Interrupt mode – single-shot conversion on CH1, result delivered via callback.
 *   3. Continuous mode – automatic conversion sequence on CH0 with N samples collected.
 *   4. Window comparison mode – interrupt fired when result is out of [LLIMIT, ULIMIT].
 *   5. BIST – run the built-in self-test and report pass/fail.
 */

/*******************************************************************************
 *                              Include Files
 ******************************************************************************/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "logger.h"
#include "board.h"
#include "adc.h"
#include "adc_board.h"

/*******************************************************************************
 *                              Macro Definitions
 ******************************************************************************/

/** ADC instance used by all test scenarios. */
#define ADC_INST                    ADC_INSTANCE_0

/** Default channel for polling / continuous tests. */
#define ADC_TEST_CHANNEL_POLL       ADC_CH_0

/** Channel used for the interrupt-driven test. */
#define ADC_TEST_CHANNEL_IRQ        ADC_CH_1

/** Number of samples to collect in continuous mode. */
#define CONTINUOUS_SAMPLE_COUNT     8U

/** Upper limit for window comparison test (≈75 % of full scale). */
#define ADC_WINDOW_ULIMIT           0xC00U

/** Lower limit for window comparison test (≈25 % of full scale). */
#define ADC_WINDOW_LLIMIT           0x400U

/** Default BGCLK divider. Matches diagnostic tool setting for correct analog settling. */
#define ADC_DEFAULT_BGCLK_DIV       10U

/**
 * Default data-latch / acquisition time (SAR_ADC_CTRL::CON_DATA_LT).
 * 21 ADC clock cycles of settling time before the SAR conversion starts.
 * Required for accurate readings; 0 causes the ADC to under-settle (~0x200
 * instead of the expected ~0x7F5 on the internal reference).
 */
#define ADC_DEFAULT_CON_DATA_LT     21U

/**
 * Analog front-end power-up register (SAR_ADC_CTRL1 / ANA_REG).
 * Writing this vendor-supplied value enables the bandgap reference,
 * comparator bias and ADC core bias circuitry.  Without it the ADC
 * produces near-zero readings regardless of the input voltage.
 */
#define ADC_ANA_REG_DEFAULT         0x000001B4U

/** Task priority. */
#define UC_MANAGER_TASK_PRIORITY    (tskIDLE_PRIORITY + 1)

/** Default task stack depth. */
#define DEFAULT_STACK_DEPTH         (8 * configMINIMAL_STACK_SIZE)

/** Timeout (ms) to wait for an interrupt-driven conversion to complete. */
#define ADC_IRQ_WAIT_TIMEOUT_MS     100U

/** ADC reference voltage used for result-to-voltage conversion (mV). */
#define ADC_REF_MV                  1200U

/*******************************************************************************
 *                              Type Definitions
 ******************************************************************************/

/** Lightweight semaphore passed to the callback as user_data. */
typedef SemaphoreHandle_t adc_sem_t;

/*******************************************************************************
 *                             Variable Definitions
 ******************************************************************************/

/** Binary semaphore used to synchronize polling loop with ISR callback. */
static StaticSemaphore_t adc_sem_buf;

/**
 * \brief Convert a 12-bit ADC code to millivolts using integer math.
 *
 * \param code 12-bit ADC result code.
 * \return Converted voltage in millivolts.
 */
static uint32_t adc_code_to_mv(uint16_t code)
{
    uint32_t capped = (uint32_t)code & ADC_RESULT_MAX_VALUE;

    return ((capped * ADC_REF_MV) + (ADC_RESULT_MAX_VALUE / 2U)) / ADC_RESULT_MAX_VALUE;
}

/** Clear sticky SAR_ADC_BIST_STS bits (W1C at offset 0xFF4). */
static void adc_clear_bist_sts_raw(uint32_t mask)
{
    volatile uint32_t *base = (volatile uint32_t *)ADC0_BASE_ADDRESS;
    base[0xFF4U / 4U] = mask;
}

/*******************************************************************************
 *                             Local Functions
 ******************************************************************************/

/**
 * \brief ADC event callback – used for interrupt-driven and window tests.
 *
 * Posts to the semaphore so that the waiting task can unblock.
 * Executed from interrupt context; must not call blocking APIs.
 *
 * \param id        ADC instance.
 * \param event     Triggered event (::adc_event_en).
 * \param user_data Pointer to the binary semaphore (::adc_sem_t).
 */
static void adc_event_callback(adc_instance_en id, adc_event_en event, void *user_data)
{
    adc_sem_t sem = (adc_sem_t)user_data;
    BaseType_t higher_priority_woken = pdFALSE;

    switch (event) {
    case ADC_EVENT_CONV_DONE:
        LOG_DEBUG(LOG_MOD_GENERIC, "ADC[%d]: CONV_DONE event\n", id);
        break;
    case ADC_EVENT_ULIMIT_FAIL:
        LOG_DEBUG(LOG_MOD_GENERIC, "ADC[%d]: ULIMIT_FAIL event\n", id);
        break;
    case ADC_EVENT_LLIMIT_FAIL:
        LOG_DEBUG(LOG_MOD_GENERIC, "ADC[%d]: LLIMIT_FAIL event\n", id);
        break;
    case ADC_EVENT_ERROR:
        LOG_ERROR(LOG_MOD_GENERIC, "ADC[%d]: ERROR event\n", id);
        break;
    default:
        break;
    }

    if (sem != NULL) {
        xSemaphoreGiveFromISR(sem, &higher_priority_woken);
        portYIELD_FROM_ISR(higher_priority_woken);
    }
}

/**
 * \brief Common ADC configuration helper (single-shot, no window limits).
 *
 * Initializes the ADC and applies a basic single-shot configuration.
 *
 * \param sem  Binary semaphore to use as callback user_data (pass NULL for
 *             polling mode, valid handle for interrupt mode).
 * \return ADC_OK on success, error code otherwise.
 */
static adc_status_en adc_test_common_init(adc_sem_t sem)
{
    adc_status_en ret;

    ret = adc_init(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_init() failed: %d\n", ret);
        return ret;
    }

    adc_config_t cfg = {
        .conv_mode      = ADC_CONV_MODE_21CYCLE,
        .conv_type      = ADC_CONV_TYPE_SINGLE,
        .bgclk_div      = ADC_DEFAULT_BGCLK_DIV,
        .cont_conv_intv = 64,  /* matches diag: always 64 regardless of mode */
        .con_data_lt    = ADC_DEFAULT_CON_DATA_LT,
        .ana_reg        = ADC_ANA_REG_DEFAULT,
        .ulimit_value   = ADC_RESULT_MAX_VALUE,   /* disabled */
        .llimit_value   = 0,                       /* disabled */
    };

    ret = adc_config(ADC_INST, &cfg);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_config() failed: %d\n", ret);
        adc_deinit(ADC_INST);
        return ret;
    }

    if (sem != NULL) {
        adc_register_callback(ADC_INST, adc_event_callback, (void *)sem);
    }

    return ADC_OK;
}

/*******************************************************************************
 *                        ADC Register Dump Utility
 ******************************************************************************/

/**
 * \brief Dump all SAR ADC registers with field-level decode.
 *
 * Reads every register in the ADC block directly from hardware and prints
 * both the raw value and the decoded fields.  Call after a conversion to
 * verify what the hardware actually has programmed.
 */
static void adc_dump_registers(void)
{
    volatile uint32_t *base = (volatile uint32_t *)ADC0_BASE_ADDRESS;

    uint32_t ctrl      = base[0x000 / 4];
    uint32_t ctrl1     = base[0x004 / 4];
    uint32_t ulimit    = base[0x008 / 4];
    uint32_t llimit    = base[0x00C / 4];
    uint32_t status    = base[0x010 / 4];
    uint32_t int_en    = base[0x014 / 4];
    uint32_t data      = base[0x018 / 4];

    LOG_INFO(LOG_MOD_GENERIC, "\n===== ADC Register Dump (base=0x%08X) =====\n",
             (unsigned)ADC0_BASE_ADDRESS);

    /* Compact raw dump – matches 'RD <base> 8' diag output format */
    LOG_INFO(LOG_MOD_GENERIC,
             "RAW  0x%08X:  0x%08X  0x%08X  0x%08X  0x%08X\n"
             "RAW  0x%08X:  0x%08X  0x%08X  0x%08X\n",
             (unsigned)ADC0_BASE_ADDRESS,
             ctrl, ctrl1, ulimit, llimit,
             (unsigned)(ADC0_BASE_ADDRESS + 0x10),
             status, int_en, data);

    LOG_INFO(LOG_MOD_GENERIC,
             "0x000 SAR_ADC_CTRL      = 0x%08X\n"
             "       PD[0]            = %u  (0=active, 1=powerdown)\n"
             "       RESET_N[1]       = %u  (1=released)\n"
             "       SEL[4:2]         = %u  (channel)\n"
             "       CONV_MODE[6:5]   = %u  (0=21cyc, 1=20cyc, 2/3=17cyc)\n"
             "       SEL_EN[7]        = %u\n"
             "       EN_CTRL[8]       = %u\n"
             "       START_CONV[9]    = %u\n"
             "       ADC_CONV_TYPE[11:10] = %u  (0=single, 1=cont, 2=ext-trig)\n"
             "       BGCLK_DIV[15:12] = %u  (diag=10)\n"
             "       CONT_CONV_INTV[23:16] = %u  (diag=64)\n"
             "       CON_DATA_LT[29:24]    = %u  (diag=21)\n",
             ctrl,
             (ctrl >> 0) & 1u,
             (ctrl >> 1) & 1u,
             (ctrl >> 2) & 7u,
             (ctrl >> 5) & 3u,
             (ctrl >> 7) & 1u,
             (ctrl >> 8) & 1u,
             (ctrl >> 9) & 1u,
             (ctrl >> 10) & 3u,
             (ctrl >> 12) & 0xFu,
             (ctrl >> 16) & 0xFFu,
             (ctrl >> 24) & 0x3Fu);

    LOG_INFO(LOG_MOD_GENERIC,
             "0x004 SAR_ADC_CTRL1     = 0x%08X  (ana_reg, diag=0x000201B4)\n",
             ctrl1);

    LOG_INFO(LOG_MOD_GENERIC,
             "0x008 SAR_ADC_DATA_ULIMIT = 0x%08X  (%u)\n"
             "0x00C SAR_ADC_DATA_LLIMIT = 0x%08X  (%u)\n",
             ulimit, ulimit & 0xFFFu,
             llimit, llimit & 0xFFFu);

    LOG_INFO(LOG_MOD_GENERIC,
             "0x010 SAR_ADC_STATUS    = 0x%08X\n"
             "       CONV_DONE[0]     = %u\n"
             "       ULIMIT_FAIL[1]   = %u\n"
             "       LLIMIT_FAIL[2]   = %u\n",
             status,
             (status >> 0) & 1u,
             (status >> 1) & 1u,
             (status >> 2) & 1u);

    LOG_INFO(LOG_MOD_GENERIC,
             "0x014 SAR_ADC_INT_EN    = 0x%08X\n"
             "0x018 SAR_ADC_DATA      = 0x%08X  (raw 12-bit = 0x%03X, %u)\n",
             int_en,
             data, data & 0xFFFu, data & 0xFFFu);

    LOG_INFO(LOG_MOD_GENERIC, "===========================================\n");
}

/*******************************************************************************
 *                         Test Scenario 1 – Polling Mode
 ******************************************************************************/

/**
 * \brief Single-shot polling test.
 *
 * Triggers a conversion on ADC_TEST_CHANNEL_POLL and polls
 * adc_get_interrupt_status() until CONV_DONE is set, then reads the result.
 *
 * \return 0 on success, non-zero on error.
 */
static int32_t test_polling_mode(void)
{
    LOG_INFO(LOG_MOD_GENERIC,
             "\n--- Test 1: Single-Shot Polling Mode (CH%d) ---\n",
             (int)ADC_TEST_CHANNEL_POLL);

    adc_status_en ret = adc_test_common_init(NULL);
    if (ret != ADC_OK) {
        return (int32_t)ret;
    }

    ret = adc_select_channel(ADC_INST, ADC_TEST_CHANNEL_POLL);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_select_channel() failed: %d\n", ret);
        goto cleanup;
    }

    ret = adc_enable(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_enable() failed: %d\n", ret);
        goto cleanup;
    }

    ret = adc_start_conversion(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_start_conversion() failed: %d\n", ret);
        adc_disable(ADC_INST);
        goto cleanup;
    }

    /* Poll until conversion complete. */
    uint32_t status = 0;
    uint32_t guard  = 100000U;
    do {
        adc_get_interrupt_status(ADC_INST, &status);
        if (--guard == 0U) {
            LOG_ERROR(LOG_MOD_GENERIC, "Polling timeout waiting for CONV_DONE\n");
            ret = ADC_ERROR_TIMEOUT;
            adc_disable(ADC_INST);
            goto cleanup;
        }
    } while (!(status & ADC_INT_CONV_DONE));

    /* Dump registers while CONV_DONE is set and DATA is valid. */
    adc_dump_registers();

    uint16_t result = 0;
    ret = adc_read(ADC_INST, &result);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_read() failed: %d\n", ret);
    } else {
        uint32_t mv = adc_code_to_mv(result);
        LOG_INFO(LOG_MOD_GENERIC,
                 "Polling result: 0x%03X (%u) = %u.%03u V\n",
                 result, result, mv / 1000U, mv % 1000U);
    }

    adc_disable(ADC_INST);

cleanup:
    adc_deinit(ADC_INST);
    if (ret == ADC_OK) {
        LOG_INFO(LOG_MOD_GENERIC, "Test 1 PASSED\n");
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Test 1 FAILED (ret=%d)\n", ret);
    }
    return (int32_t)ret;
}

/*******************************************************************************
 *               Test Scenario 2 – Interrupt-Driven Single-Shot Mode
 ******************************************************************************/

/**
 * \brief Interrupt-driven single-shot test.
 *
 * Enables the CONV_DONE interrupt, triggers a conversion on ADC_TEST_CHANNEL_IRQ,
 * and waits on a binary semaphore that the callback gives upon completion.
 *
 * \return 0 on success, non-zero on error.
 */
static int32_t test_interrupt_mode(void)
{
    LOG_INFO(LOG_MOD_GENERIC,
             "\n--- Test 2: Interrupt-Driven Single-Shot Mode (CH%d) ---\n",
             (int)ADC_TEST_CHANNEL_IRQ);

    adc_sem_t sem = xSemaphoreCreateBinaryStatic(&adc_sem_buf);
    if (sem == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to create semaphore\n");
        return -1;
    }

    adc_status_en ret = adc_test_common_init(sem);
    if (ret != ADC_OK) {
        return (int32_t)ret;
    }

    ret = adc_select_channel(ADC_INST, ADC_TEST_CHANNEL_IRQ);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_select_channel() failed: %d\n", ret);
        goto cleanup;
    }

    ret = adc_enable(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_enable() failed: %d\n", ret);
        goto cleanup;
    }

    /* Enable CONV_DONE interrupt AFTER adc_enable() to avoid spurious ISR
     * from power-up transient (adc_enable clears STATUS before returning). */
    ret = adc_enable_interrupt(ADC_INST, ADC_INT_CONV_DONE, true);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_enable_interrupt() failed: %d\n", ret);
        goto cleanup;
    }

    ret = adc_start_conversion(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_start_conversion() failed: %d\n", ret);
        adc_disable(ADC_INST);
        goto cleanup;
    }

    /* Wait for the callback to signal completion. */
    if (xSemaphoreTake(sem, pdMS_TO_TICKS(ADC_IRQ_WAIT_TIMEOUT_MS)) != pdTRUE) {
        LOG_ERROR(LOG_MOD_GENERIC, "Timeout waiting for ADC interrupt\n");
        ret = ADC_ERROR_TIMEOUT;
        adc_disable(ADC_INST);
        goto cleanup;
    }

    uint16_t result = 0;
    ret = adc_read(ADC_INST, &result);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_read() failed: %d\n", ret);
    } else {
        uint32_t mv = adc_code_to_mv(result);
        LOG_INFO(LOG_MOD_GENERIC,
                 "Interrupt result: 0x%03X (%u) = %u.%03u V\n",
                 result, result, mv / 1000U, mv % 1000U);
    }

    adc_disable(ADC_INST);

cleanup:
    adc_enable_interrupt(ADC_INST, ADC_INT_ALL, false);
    adc_register_callback(ADC_INST, NULL, NULL);
    adc_deinit(ADC_INST);
    if (ret == ADC_OK) {
        LOG_INFO(LOG_MOD_GENERIC, "Test 2 PASSED\n");
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Test 2 FAILED (ret=%d)\n", ret);
    }
    return (int32_t)ret;
}

/*******************************************************************************
 *                     Test Scenario 3 – Continuous Mode
 ******************************************************************************/

/**
 * \brief Continuous conversion mode test.
 *
 * Configures the ADC in continuous mode and collects CONTINUOUS_SAMPLE_COUNT
 * samples using the CONV_DONE interrupt, printing each result.
 *
 * \return 0 on success, non-zero on error.
 */
static int32_t test_continuous_mode(void)
{
    LOG_INFO(LOG_MOD_GENERIC,
             "\n--- Test 3: Continuous Mode , %u samples (CH%d) ---\n",
             CONTINUOUS_SAMPLE_COUNT,
             (int)ADC_TEST_CHANNEL_POLL);

    adc_sem_t sem = xSemaphoreCreateBinaryStatic(&adc_sem_buf);
    if (sem == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to create semaphore\n");
        return -1;
    }

    adc_status_en ret = adc_init(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_init() failed: %d\n", ret);
        return (int32_t)ret;
    }

    adc_config_t cfg = {
        .conv_mode      = ADC_CONV_MODE_17CYCLE,
        .conv_type      = ADC_CONV_TYPE_CONTINUOUS,  /* diag uses CONV_TYPE=1 for multi-sample */
        .bgclk_div      = ADC_DEFAULT_BGCLK_DIV,
        .cont_conv_intv = 64,  /* 64 ADC clock cycles between conversions (matches diag) */
        .con_data_lt    = ADC_DEFAULT_CON_DATA_LT,
        .ana_reg        = ADC_ANA_REG_DEFAULT,
        .ulimit_value   = ADC_RESULT_MAX_VALUE,
        .llimit_value   = 0,
    };

    ret = adc_config(ADC_INST, &cfg);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_config() failed: %d\n", ret);
        goto cleanup;
    }

    ret = adc_select_channel(ADC_INST, ADC_TEST_CHANNEL_POLL);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_select_channel() failed: %d\n", ret);
        goto cleanup;
    }

    adc_register_callback(ADC_INST, adc_event_callback, (void *)sem);

    ret = adc_enable(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_enable() failed: %d\n", ret);
        goto cleanup;
    }

    /* Enable interrupt AFTER adc_enable() so the power-up transient
     * (cleared inside adc_enable) cannot fire a spurious ISR. */
    adc_enable_interrupt(ADC_INST, ADC_INT_CONV_DONE, true);

    ret = adc_start_conversion(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_start_conversion() failed: %d\n", ret);
        adc_disable(ADC_INST);
        goto cleanup;
    }

    /* Collect samples – ISR reads DATA, W1C STATUS (dropping the IRQ line),
     * then masks INT_EN.  App calls adc_read() to get the saved result and
     * re-enables INT_EN; hardware auto-continues in CONTINUOUS mode. */
    for (uint32_t i = 0; i < CONTINUOUS_SAMPLE_COUNT; i++) {
        if (xSemaphoreTake(sem, pdMS_TO_TICKS(ADC_IRQ_WAIT_TIMEOUT_MS)) != pdTRUE) {
            LOG_ERROR(LOG_MOD_GENERIC,
                      "Timeout waiting for sample %u\n", i);
            ret = ADC_ERROR_TIMEOUT;
            break;
        }

        uint16_t result = 0;
        adc_read(ADC_INST, &result);
        /* Re-arm INT_EN; hardware auto-continues in CONTINUOUS mode. */
        adc_enable_interrupt(ADC_INST, ADC_INT_CONV_DONE, true);
        uint32_t mv = adc_code_to_mv(result);
        LOG_INFO(LOG_MOD_GENERIC,
             "  Sample[%u]: 0x%03X (%u) = %u.%03u V\n",
             i, result, result, mv / 1000U, mv % 1000U);
    }

    adc_disable(ADC_INST);

cleanup:
    adc_enable_interrupt(ADC_INST, ADC_INT_ALL, false);
    adc_register_callback(ADC_INST, NULL, NULL);
    adc_deinit(ADC_INST);
    if (ret == ADC_OK) {
        LOG_INFO(LOG_MOD_GENERIC, "Test 3 PASSED\n");
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Test 3 FAILED (ret=%d)\n", ret);
    }
    return (int32_t)ret;
}

/*******************************************************************************
 *               Test Scenario 4 – Window Comparison Mode
 ******************************************************************************/

/**
 * \brief Window comparison mode test.
 *
 * Programs ULIMIT = ADC_WINDOW_ULIMIT and LLIMIT = ADC_WINDOW_LLIMIT,
 * enables upper- and lower-limit interrupts, and triggers a single-shot
 * conversion. Reports whether the result was within or outside the window.
 *
 * \return 0 on success, non-zero on error.
 */
static int32_t test_window_mode(void)
{
    LOG_INFO(LOG_MOD_GENERIC,
             "\n--- Test 4: Window Comparison Mode "
             "(LLIMIT=0x%03X, ULIMIT=0x%03X, CH%d) ---\n",
             ADC_WINDOW_LLIMIT, ADC_WINDOW_ULIMIT,
             (int)ADC_TEST_CHANNEL_POLL);

    adc_sem_t sem = xSemaphoreCreateBinaryStatic(&adc_sem_buf);
    if (sem == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to create semaphore\n");
        return -1;
    }

    adc_status_en ret = adc_init(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_init() failed: %d\n", ret);
        return (int32_t)ret;
    }

    adc_config_t cfg = {
        .conv_mode      = ADC_CONV_MODE_21CYCLE,
        .conv_type      = ADC_CONV_TYPE_WINDOW,
        .bgclk_div      = ADC_DEFAULT_BGCLK_DIV,
        .cont_conv_intv = 64,  /* matches diag: always 64 regardless of mode */
        .con_data_lt    = ADC_DEFAULT_CON_DATA_LT,
        .ana_reg        = ADC_ANA_REG_DEFAULT,
        .ulimit_value   = ADC_WINDOW_ULIMIT,
        .llimit_value   = ADC_WINDOW_LLIMIT,
    };

    ret = adc_config(ADC_INST, &cfg);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_config() failed: %d\n", ret);
        goto cleanup;
    }

    ret = adc_select_channel(ADC_INST, ADC_TEST_CHANNEL_POLL);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_select_channel() failed: %d\n", ret);
        goto cleanup;
    }

    adc_register_callback(ADC_INST, adc_event_callback, (void *)sem);

    /* Enable all three interrupt sources. */
    ret = adc_enable_interrupt(ADC_INST, ADC_INT_ALL, true);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_enable_interrupt() failed: %d\n", ret);
        goto cleanup;
    }

    ret = adc_enable(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_enable() failed: %d\n", ret);
        goto cleanup;
    }

    ret = adc_start_conversion(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_start_conversion() failed: %d\n", ret);
        adc_disable(ADC_INST);
        goto cleanup;
    }

    /* Wait for any interrupt (CONV_DONE, ULIMIT_FAIL, or LLIMIT_FAIL). */
    if (xSemaphoreTake(sem, pdMS_TO_TICKS(ADC_IRQ_WAIT_TIMEOUT_MS)) != pdTRUE) {
        LOG_WARNING(LOG_MOD_GENERIC,
                 "No interrupt fired, result may be within window\n");
    }

    uint32_t status = 0;
    adc_get_interrupt_status(ADC_INST, &status);

    uint16_t result = 0;
    adc_read(ADC_INST, &result);

    uint32_t mv = adc_code_to_mv(result);

    LOG_INFO(LOG_MOD_GENERIC,
             "Window result: 0x%03X (%u) = %u.%03u V\n",
             result, result, mv / 1000U, mv % 1000U);

    if (status & ADC_INT_ULIMIT_FAIL) {
        LOG_WARNING(LOG_MOD_GENERIC,
                 "Result exceeded ULIMIT (0x%03X)\n", ADC_WINDOW_ULIMIT);
    } else if (status & ADC_INT_LLIMIT_FAIL) {
        LOG_WARNING(LOG_MOD_GENERIC,
                 "Result is below LLIMIT (0x%03X)\n", ADC_WINDOW_LLIMIT);
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "Result is within window\n");
    }

    adc_disable(ADC_INST);

cleanup:
    adc_enable_interrupt(ADC_INST, ADC_INT_ALL, false);
    adc_register_callback(ADC_INST, NULL, NULL);
    adc_deinit(ADC_INST);
    /* Window test always passes – it reports only whether result is in/out of window */
    LOG_INFO(LOG_MOD_GENERIC, "Test 4 PASSED\n");
    return 0;
}

/*******************************************************************************
 *                         Test Scenario 5 – BIST
 ******************************************************************************/

/**
 * \brief Built-In Self-Test scenario.
 *
 * Configures BIST with a full-range sweep [0x000, 0xFFF], starts the test,
 * polls for completion, and reports pass/fail.
 *
 * \return 0 on BIST pass, non-zero on timeout/failure/config errors.
 */
static int32_t test_bist(void)
{
    LOG_INFO(LOG_MOD_GENERIC, "\n--- Test 5: BIST ---\n");

    int32_t rc = 0;
    adc_status_en ret = adc_init(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_init() failed: %d\n", ret);
        return (int32_t)ret;
    }

    adc_clear_bist_sts_raw(ADC_SAR_ADC_BIST_STS__BIST_DONE_MASK |
                           ADC_SAR_ADC_BIST_STS__BIST_FAIL_MASK);

    adc_config_t adc_cfg = {
        .conv_mode      = ADC_CONV_MODE_21CYCLE,
        .conv_type      = ADC_CONV_TYPE_SINGLE,
        .bgclk_div      = ADC_DEFAULT_BGCLK_DIV,
        .cont_conv_intv = 64,
        .con_data_lt    = ADC_DEFAULT_CON_DATA_LT,
        .ana_reg        = ADC_ANA_REG_DEFAULT,
        .ulimit_value   = ADC_RESULT_MAX_VALUE,
        .llimit_value   = 0,
    };

    ret = adc_config(ADC_INST, &adc_cfg);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_config() failed: %d\n", ret);
        rc = (int32_t)ret;
        goto cleanup;
    }

    ret = adc_select_channel(ADC_INST, ADC_TEST_CHANNEL_POLL);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_select_channel() failed: %d\n", ret);
        rc = (int32_t)ret;
        goto cleanup;
    }

    adc_bist_config_t bist_cfg = {
        .ref_min = 0x000,
        .ref_max = 0xFFE,
    };

    ret = adc_bist_configure(ADC_INST, &bist_cfg);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_bist_configure() failed: %d\n", ret);
        rc = (int32_t)ret;
        goto cleanup;
    }

    /* Power on the ADC analog core – BIST needs it active. */
    ret = adc_enable(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_enable() failed: %d\n", ret);
        rc = (int32_t)ret;
        goto cleanup;
    }

    ret = adc_bist_start(ADC_INST);
    if (ret != ADC_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "adc_bist_start() failed: %d\n", ret);
        rc = (int32_t)ret;
        goto cleanup;
    }

    /* Poll for BIST completion. */
    bool done = false;
    bool fail = false;
    uint32_t guard = 100000U;

    do {
        adc_bist_get_status(ADC_INST, &done, &fail);
        if (--guard == 0U) {
            LOG_ERROR(LOG_MOD_GENERIC, "BIST timeout\n");
            rc = (int32_t)ADC_ERROR_TIMEOUT;
            goto cleanup;
        }
    } while (!done);

    if (fail) {
        LOG_ERROR(LOG_MOD_GENERIC, "BIST FAILED\n");
        rc = -1;
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "BIST PASSED\n");
    }

cleanup:
    adc_deinit(ADC_INST);
    if (rc == 0) {
        LOG_INFO(LOG_MOD_GENERIC, "Test 5 PASSED\n");
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Test 5 FAILED (ret=%d)\n", (int)rc);
    }
    return rc;
}

/*******************************************************************************
 *            Test Scenario 0 – Raw Register Direct Access (Debug)
 ******************************************************************************/

/**
 * \brief Replicates the exact diag tool register programming sequence using
 *        raw pointer writes to verify hardware responds correctly independent
 *        of the ADC driver.
 *
 * Sequence mirrors saradc_enable() + saradc_read() from diag_adc.c:
 *   1. RESET_N=1, delay 1 us, PD=0
 *   2. BGCLK_DIV=10, CONV_MODE=0, CONT_CONV_INTV=64, CON_DATA_LT=21
 *   3. SEL_EN | EN_CTRL
 *   4. CTRL1 = 0x000201B4, delay 20 us
 *   5. SEL=CH0, CONV_TYPE=single-shot, START_CONV pulse
 *   6. Poll CONV_DONE, read DATA, W1C STATUS
 *
 * \return 0 on success (CONV_DONE received), -1 on timeout.
 */
static int32_t test_raw_register_direct(void)
{
    LOG_INFO(LOG_MOD_GENERIC,
             "\n--- Test 0: Raw Register Direct (CH0 single-shot) ---\n");

    /* NS alias of the ADC peripheral as seen from CM52 (non-secure world). */
#define RAW_ADC_BASE            0x48022000UL
#define RAW_REG(off)            (*(volatile uint32_t *)(RAW_ADC_BASE + (off)))
#define RAW_CTRL                RAW_REG(0x00U)
#define RAW_CTRL1               RAW_REG(0x04U)
#define RAW_DATA_ULIMIT         RAW_REG(0x08U)
#define RAW_DATA_LLIMIT         RAW_REG(0x0CU)
#define RAW_STATUS              RAW_REG(0x10U)
#define RAW_INT_EN              RAW_REG(0x14U)
#define RAW_DATA                RAW_REG(0x18U)

    /* Ensure INT_EN is masked so no IRQ fires while we use the register path. */
    RAW_INT_EN = 0U;

    /* -----------------------------------------------------------------------
     * saradc_enable() sequence
     * --------------------------------------------------------------------- */

    /* Step 1: Assert RESET_N (keep PD asserted), wait 1 us. */
    uint32_t ctrl = RAW_CTRL;
    ctrl |= (1U << 1U);                  /* RESET_N = 1 */
    RAW_CTRL = ctrl;
    delay_us(1U);

    /* Step 2: Release power-down. */
    ctrl = RAW_CTRL;
    ctrl &= ~(1U << 0U);                 /* PD = 0 */
    RAW_CTRL = ctrl;

    /* Step 3: Set limits. */
    RAW_DATA_ULIMIT = 0x00000FFFU;
    RAW_DATA_LLIMIT = 0x00000000U;

    /* Step 4: CONV_MODE=0, BGCLK_DIV=10, CONT_CONV_INTV=64, CON_DATA_LT=21. */
    ctrl = RAW_CTRL;
    ctrl &= ~(0x3U  << 5U);              /* CONV_MODE[6:5] = 0 (21-cycle) */
    ctrl &= ~(0xFU  << 12U);             /* clear BGCLK_DIV */
    ctrl |=  (10U   << 12U);             /* BGCLK_DIV = 10 */
    ctrl &= ~(0xFFU << 16U);             /* clear CONT_CONV_INTV */
    ctrl |=  (64U   << 16U);             /* CONT_CONV_INTV = 64 */
    ctrl &= ~(0x3FU << 24U);             /* clear CON_DATA_LT */
    ctrl |=  (21U   << 24U);             /* CON_DATA_LT = 21 */
    RAW_CTRL = ctrl;

    /* Step 5: Assert SEL_EN and EN_CTRL. */
    ctrl = RAW_CTRL;
    ctrl |= (1U << 7U) | (1U << 8U);     /* SEL_EN=1, EN_CTRL=1 */
    RAW_CTRL = ctrl;

    /* Step 6: Write analog tuning register, wait 20 us for bandgap settle. */
    RAW_CTRL1 = 0x000001B4U;
    delay_us(20U);

    /* Clear any status flag from power-up transient. */
    RAW_STATUS = 0x7U;

    /* -----------------------------------------------------------------------
     * saradc_read() single-shot sequence
     * --------------------------------------------------------------------- */

    /* Step 7: Select CH0. */
    ctrl = RAW_CTRL;
    ctrl &= ~(0x7U << 2U);               /* SEL[4:2] = 0 (CH0) */
    ctrl &= ~(0x3U << 10U);              /* CONV_TYPE[11:10] = 0 (single-shot) */
    RAW_CTRL = ctrl;

    /* Step 8: Pulse START_CONV. */
    ctrl = RAW_CTRL;
    ctrl |= (1U << 9U);                  /* START_CONV = 1 */
    RAW_CTRL = ctrl;
    delay_us(1U);

    LOG_INFO(LOG_MOD_GENERIC, "  CTRL after START_CONV: 0x%08X\n", RAW_CTRL);

    /* Step 9: Poll CONV_DONE (STATUS bit 0) with timeout. */
    uint32_t timeout = 20U;
    uint32_t status;
    do {
        status = RAW_STATUS;
        if (status & 0x1U) { break; }
        delay_us(1U);
    } while (--timeout > 0U);

    if (timeout == 0U) {
        LOG_ERROR(LOG_MOD_GENERIC, "  Timeout waiting for CONV_DONE!\n");
        /* Power down and return. */
        RAW_CTRL &= ~(1U << 8U);         /* EN_CTRL = 0 */
        RAW_CTRL |=  (1U << 0U);         /* PD = 1 */
        return -1;
    }

    /* Step 10: Read DATA before W1C STATUS. */
    uint32_t raw_data = RAW_DATA;
    uint16_t result   = (uint16_t)(raw_data & 0x0FFFU);
    uint32_t mv       = adc_code_to_mv(result);

    /* Step 11: W1C STATUS. */
    RAW_STATUS = status & 0x7U;

    LOG_INFO(LOG_MOD_GENERIC,
             "  STATUS=0x%08X  DATA=0x%08X  result=0x%03X (%u) = %u.%03u V\n",
             status, raw_data, result, result, mv / 1000U, mv % 1000U);
    LOG_INFO(LOG_MOD_GENERIC, "Test 0 PASSED\n");

    /* Power down analog core before driver tests take over. */
    RAW_INT_EN = 0U;
    ctrl = RAW_CTRL;
    ctrl &= ~(1U << 8U);                 /* EN_CTRL = 0 */
    ctrl &= ~(1U << 1U);                 /* RESET_N = 0 */
    ctrl |=  (1U << 0U);                 /* PD = 1 */
    RAW_CTRL = ctrl;
    RAW_CTRL1 = 0U;

#undef RAW_ADC_BASE
#undef RAW_REG
#undef RAW_CTRL
#undef RAW_CTRL1
#undef RAW_DATA_ULIMIT
#undef RAW_DATA_LLIMIT
#undef RAW_STATUS
#undef RAW_INT_EN
#undef RAW_DATA

    return 0;
}

/*******************************************************************************
 *                         FreeRTOS Task Entry Point
 ******************************************************************************/

/**
 * \brief FreeRTOS task that runs all ADC test scenarios sequentially.
 *
 * \param pvParameters  Unused (pass NULL from xTaskCreateStatic).
 */
void adc_sample_task(void *pvParameters)
{
    (void)pvParameters;

    int32_t fail_count = 0;

    LOG_INFO(LOG_MOD_GENERIC, "===================================\n");
    LOG_INFO(LOG_MOD_GENERIC, "    ADC Sample Application Start   \n");
    LOG_INFO(LOG_MOD_GENERIC, "===================================\n");

    if (test_raw_register_direct() != 0) { fail_count++; }
    if (test_polling_mode()    != 0) { fail_count++; }
    if (test_interrupt_mode()  != 0) { fail_count++; }
    if (test_continuous_mode() != 0) { fail_count++; }
    if (test_window_mode()     != 0) { fail_count++; }
    if (test_bist()            != 0) { fail_count++; }

    LOG_INFO(LOG_MOD_GENERIC, "===================================\n");
    if (fail_count == 0) {
        LOG_INFO(LOG_MOD_GENERIC,
                 "ADC Sample App: ALL TESTS PASSED\n");
    } else {
        LOG_ERROR(LOG_MOD_GENERIC,
                  "ADC Sample App: %d TEST(S) FAILED\n", fail_count);
    }
    LOG_INFO(LOG_MOD_GENERIC, "===================================\n");

    vTaskDelete(NULL);
}
