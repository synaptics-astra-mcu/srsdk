/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2026 Synaptics Incorporated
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
 * \file    fc_sample_app.c
 *
 * \brief   FC real-source validation application.
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdbool.h>
#include <stdint.h>
#include "cache.h"
#include "dev_common.h"
#include "dma.h"
#include "fc.h"
#include "fc_sample_app.h"
#include "watchdog.h"
#include "logger.h"
#include "FreeRTOS.h"
#include "task.h"
#include "syna_device.h"
#include "fc_platform.h"

/*******************************************************************************
*                              Macro definitions
*******************************************************************************/
#define FC_SAMPLE_FAULT_COUNT \
    ((uint32_t)FC_CONFIG_FAULT_GRP_NUM * (uint32_t)CONFIG_APP_FC_FAULTS_PER_GROUP)
#define FC_DMA_DEFAULT_PRIORITY         0u
#define FC_DMA_DEFAULT_FILL_VALUE       0u
#define FC_LOG_SEPARATOR                "============================================================"

/*******************************************************************************
*                              Type definitions
*******************************************************************************/
typedef struct {
    uint32_t isr_status;
    uint32_t log_status;
    uint32_t status_snapshot;
    uint32_t callback_count;
    uint32_t callback_status;
    uint32_t log_count;
    uint32_t log_id;
} fc_capture_t;

typedef struct {
    volatile uint32_t magic;
    volatile uint32_t phase;
    volatile uint32_t isr_status;
    volatile uint32_t log_status;
    volatile uint32_t status_snapshot;
    volatile uint32_t callback_count;
    volatile uint32_t callback_status;
    volatile uint32_t log_count;
    volatile uint32_t log_id;
} fc_wd_retained_t;

typedef struct {
    volatile uint32_t magic;
    volatile uint32_t phase;
} fc_reset_retained_t;

typedef struct {
    fc_capture_t capture;
    fc_platform_ppc_state_t saved_state;
    fc_platform_uart_dma_state_t uart_dma_state;
    uint32_t saved_nvic_enabled;
    uint32_t saved_nvic_priority;
} fc_ppc_context_t;

typedef struct {
    const char *name;
    uint8_t fault_id;
    uint8_t intr_id;
    uint8_t trig_id;
    uint8_t seed;
    uint32_t transfer_bytes;
    uint16_t pulse_width;
    uint32_t req_id;
    uint32_t timeout_loops;
    uint32_t expected_log_id;
    bool route_all_faults;
    bool dest_uart_fifo;
} fc_dma_trigger_config_t;

typedef struct {
    uint32_t status_before;
    uint32_t status_after;
} fc_dma_context_t;

typedef struct {
    fc_capture_t capture;
    fc_platform_exception_state_t saved_state;
    volatile uint32_t exception_active;
    volatile uint32_t exception_count;
    volatile uint32_t exception_cfsr;
    volatile uint32_t exception_hfsr;
} fc_sys_exception_context_t;

/*******************************************************************************
*                              Variable definitions
*******************************************************************************/
static const fc_instance_en fc_instance = FC0;

static fc_wd_retained_t fc_wd_state NO_INIT_ATTRIBUTE;
static fc_reset_retained_t fc_reset_state NO_INIT_ATTRIBUTE;
static uint8_t fc_dma_src[CONFIG_APP_FC_DMA_BUFFER_BYTES_MAX] SRAM_DATA_ATTRIBUTE_32;
static uint8_t fc_dma_dst[CONFIG_APP_FC_DMA_BUFFER_BYTES_MAX] SRAM_DATA_ATTRIBUTE_32;
static fc_dma_context_t fc_dma_ctx;
static fc_ppc_context_t fc_ppc_ctx;
static fc_sys_exception_context_t fc_sys_exception_ctx;

/*******************************************************************************
*                           Function declarations
*******************************************************************************/
static bool fc_handle_recoverable_exception(uint32_t *stack_address);
void fc_exception_handler_c(uint32_t exc_return);

/*******************************************************************************
*                           Function definitions
*******************************************************************************/
/**
 * \brief Reset a task-side FC capture structure to invalid defaults.
 *
 * \param capture Capture structure to clear.
 */
static void fc_capture_clear(fc_capture_t *capture)
{
    if (capture == NULL) {
        return;
    }

    capture->isr_status = (uint32_t)FC_ERROR;
    capture->log_status = (uint32_t)FC_ERROR;
    capture->status_snapshot = 0u;
    capture->callback_count = 0u;
    capture->callback_status = 0u;
    capture->log_count = 0u;
    capture->log_id = CONFIG_APP_FC_INVALID_LOG_ID;
}

/**
 * \brief Capture interrupt, ISR, and first-log state from the FC driver.
 *
 * \param capture Capture structure to update.
 */
static void fc_capture_result(fc_capture_t *capture)
{
    fc_log_entry_t entry;
    uint32_t status = 0u;
    uint16_t count = 0u;

    if (capture == NULL) {
        return;
    }

    if (fc_get_interrupt_status(fc_instance, &status) == FC_OK) {
        capture->status_snapshot = status;
    }

    if (fc_get_log_count(fc_instance, &count) == FC_OK) {
        capture->log_count = (uint32_t)count;
        if (count > 0u) {
            capture->log_status = (uint32_t)fc_read_log(fc_instance, 0u, &entry);
            if (capture->log_status == (uint32_t)FC_OK) {
                capture->log_id = (uint32_t)entry.id;
            }
        } else {
            capture->log_status = (uint32_t)FC_OK;
        }
    }

    capture->isr_status = (uint32_t)fc_isr(fc_instance);
}

/**
 * \brief Clear retained watchdog validation state.
 */
static void fc_wd_clear_phase(void)
{
    fc_wd_state.magic = 0u;
    fc_wd_state.phase = 0u;
    fc_wd_state.isr_status = (uint32_t)FC_ERROR;
    fc_wd_state.log_status = (uint32_t)FC_ERROR;
    fc_wd_state.status_snapshot = 0u;
    fc_wd_state.callback_count = 0u;
    fc_wd_state.callback_status = 0u;
    fc_wd_state.log_count = 0u;
    fc_wd_state.log_id = (uint32_t)CONFIG_APP_FC_INVALID_LOG_ID;
}

/**
 * \brief Return the configured FC validation sequence name.
 *
 * \return Human-readable test sequence name.
 */
static const char *fc_test_name(void)
{
#if CONFIG_APP_FC_TEST_CASE_WD
    return "Watchdog interrupt + DMA trigger + Reset";
#elif CONFIG_APP_FC_TEST_CASE_PPC
    return "PPC interrupt + DMA trigger + Reset";
#elif CONFIG_APP_FC_TEST_CASE_SYS_EXCEPTION
    return "System fault interrupt + DMA trigger + Reset";
#else
    return "Watchdog interrupt + DMA trigger + Reset";
#endif
}

/**
 * \brief Log a failed FC driver operation.
 *
 * \param operation Operation name.
 * \param status FC status returned by the operation.
 *
 * \return true when status is FC_OK, otherwise false.
 */
static bool fc_check_status_error(const char *operation, fc_status_en status)
{
    if (status != FC_OK) {
        LOG_ERROR(LOG_MOD_FC, "%s failed, status=%d\r\n",
                  operation, status);
        return false;
    }

    return true;
}

/**
 * \brief Validate interrupt callback, ISR, and log capture for an FC route.
 *
 * \param name Test route name.
 * \param capture Captured FC state.
 * \param expected_intr Expected interrupt bit mask.
 *
 * \return FC_OK when all expected capture fields are present.
 */
static fc_status_en fc_validate_capture(const char *name,
                                        const fc_capture_t *capture,
                                        uint32_t expected_intr)
{
    fc_status_en status = FC_OK;

    if (capture == NULL) {
        return FC_ERROR_PARAMETER;
    }

    LOG_INFO(LOG_MOD_FC,
             "FC %s ISR capture: expected_intr=0x%08x intr_status=0x%08x callback_status=0x%08x callback_count=%u log_count=%u first_log_id=0x%04x isr_status=%d\r\n",
             name,
             (unsigned int)expected_intr,
             (unsigned int)capture->status_snapshot,
             (unsigned int)capture->callback_status,
             (unsigned int)capture->callback_count,
             (unsigned int)capture->log_count,
             (unsigned int)capture->log_id,
             (int)capture->isr_status);

    if (capture->isr_status != (uint32_t)FC_OK) {
        LOG_ERROR(LOG_MOD_FC,
                  "FC ISR did not complete for %s validation\r\n",
                  name);
        status = FC_ERROR;
    }

    if (((capture->status_snapshot & expected_intr) == 0u) &&
        ((capture->callback_status & expected_intr) == 0u)) {
        LOG_ERROR(LOG_MOD_FC,
                  "FC interrupt was not observed on status or callback, expected bit 0x%08x\r\n",
                  (unsigned int)expected_intr);
        status = FC_ERROR;
    }

    if ((capture->callback_count == 0u) ||
        ((capture->callback_status & expected_intr) == 0u)) {
        LOG_ERROR(LOG_MOD_FC,
                  "FC callback did not observe %s interrupt\r\n",
                  name);
        status = FC_ERROR;
    }

    if ((capture->log_count == 0u) ||
        (capture->log_status != (uint32_t)FC_OK)) {
        LOG_ERROR(LOG_MOD_FC,
                  "FC log did not capture %s fault\r\n",
                  name);
        status = FC_ERROR;
    } else if ((capture->log_id == 0u) ||
               (capture->log_id > FC_SAMPLE_FAULT_COUNT)) {
        LOG_ERROR(LOG_MOD_FC,
                  "FC log ID out of valid hardware fault range, got 0x%04x\r\n",
                  (unsigned int)capture->log_id);
        status = FC_ERROR;
    }

    return status;
}

/**
 * \brief FC event callback used by ISR validation paths.
 *
 * \param id FC instance ID.
 * \param status Pending interrupt mask reported by the driver ISR.
 * \param log_count FC log count at ISR time.
 * \param user_data Optional capture structure for task-side tests.
 */
static void fc_event_cb(fc_instance_en id, uint32_t status,
                        uint16_t log_count, void *user_data)
{
    fc_capture_t *capture = NULL;

    (void)id;

    /*
     * user_data identifies task-context capture destinations for PPC/system-fault
     * validation. Watchdog paths intentionally register NULL and capture into
     * retained watchdog state so results survive reset transitions.
     */
    capture = (fc_capture_t *)user_data;
    if ((capture == &fc_ppc_ctx.capture) ||
        (capture == &fc_sys_exception_ctx.capture)) {
        capture->callback_count++;
        capture->callback_status = status;
        (void)log_count;
        return;
    }

    fc_wd_state.callback_count++;
    fc_wd_state.callback_status = status;
    (void)log_count;
}

/**
 * \brief Configure every FC fault input as an unmasked level fault.
 *
 * \return FC_OK or the failing FC driver status.
 */
static fc_status_en fc_config_all_faults(void)
{
    fc_fault_config_t fault_cfg = {
        .fault_id = 0u,
        .type = FC_FAULT_LEVEL,
        .mask = false
    };
    fc_status_en status;

    for (uint8_t fault_id = 0u; fault_id < FC_SAMPLE_FAULT_COUNT; fault_id++) {
        fault_cfg.fault_id = fault_id;
        status = fc_config_fault(fc_instance, &fault_cfg);
        if (status != FC_OK) {
            return status;
        }
    }

    return FC_OK;
}

/**
 * \brief Configure one FC fault input with the requested type.
 *
 * \param fault_id FC fault input ID.
 * \param type Fault signal type.
 *
 * \return FC_OK or the failing FC driver status.
 */
static fc_status_en fc_config_single_fault_type(uint8_t fault_id,
                                                fc_fault_type_en type)
{
    fc_fault_config_t fault_cfg = {
        .fault_id = fault_id,
        .type = type,
        .mask = false
    };

    return fc_config_fault(fc_instance, &fault_cfg);
}

/**
 * \brief Prepare an association table that routes all fault inputs.
 *
 * \param assoc Association table to populate.
 *
 * \return FC_OK or FC_ERROR_PARAMETER.
 */
static fc_status_en fc_prepare_all_fault_association(fc_fault_assoc_t *assoc)
{
    if (assoc == NULL) {
        return FC_ERROR_PARAMETER;
    }

    for (uint8_t i = 0; i < FC_CONFIG_ASSO_ENTRY_NUM; i++) {
        assoc->entry[i] = UINT32_MAX;
    }

    return FC_OK;
}

/**
 * \brief Prepare an association table for one fault input.
 *
 * \param assoc Association table to populate.
 * \param fault_id FC fault input ID.
 *
 * \return FC_OK or FC_ERROR_PARAMETER.
 */
static fc_status_en fc_prepare_single_fault_association(fc_fault_assoc_t *assoc,
                                                        uint8_t fault_id)
{
    uint8_t group;
    uint8_t bit;

    if (assoc == NULL) {
        return FC_ERROR_PARAMETER;
    }

    if (fault_id >= FC_SAMPLE_FAULT_COUNT) {
        return FC_ERROR_PARAMETER;
    }

    for (uint8_t i = 0; i < FC_CONFIG_ASSO_ENTRY_NUM; i++) {
        assoc->entry[i] = 0u;
    }

    group = (uint8_t)(fault_id / CONFIG_APP_FC_FAULTS_PER_GROUP);
    bit = (uint8_t)(fault_id % CONFIG_APP_FC_FAULTS_PER_GROUP);
    assoc->entry[group] = (1u << bit);
    return FC_OK;
}

/**
 * \brief Configure an FC interrupt route, optionally also routing reset.
 *
 * \param fault_id Fault input ID for single-fault routing.
 * \param intr_id FC interrupt output ID.
 * \param reset_id FC reset output ID.
 * \param user_data Callback user data.
 * \param route_all_faults true to associate all fault inputs.
 * \param route_reset true to also associate the reset output.
 * \param label Operation label used in error logs.
 *
 * \return FC_OK or the failing FC driver status.
 */
static fc_status_en fc_config_fault_interrupt_path(uint8_t fault_id,
                                                   uint8_t intr_id,
                                                   uint8_t reset_id,
                                                   void *user_data,
                                                   bool route_all_faults,
                                                   bool route_reset,
                                                   const char *label)
{
    fc_intr_config_t intr_cfg = {
        .intr_id = intr_id,
        .timeout_clear_enable = false,
        .mask = false,
        .type = FC_INTR_LEVEL
    };
    fc_fault_assoc_t assoc;
    fc_timing_config_t timing_cfg = {
        .type = FC_TIMING_RESET_WIDTH,
        .value = 0u
    };
    fc_status_en status;

    status = fc_init(fc_instance);
    if (!fc_check_status_error("fc_init", status)) {
        return status;
    }

    status = fc_register_callback(fc_instance, fc_event_cb, user_data);
    if (!fc_check_status_error("fc_register_callback", status)) {
        return status;
    }

    status = fc_erase_log(fc_instance);
    if (!fc_check_status_error("fc_erase_log", status)) {
        return status;
    }

    if (route_all_faults) {
        status = fc_config_all_faults();
        if (!fc_check_status_error("fc_config_fault all inputs", status)) {
            return status;
        }

        status = fc_prepare_all_fault_association(&assoc);
        if (!fc_check_status_error("fc_prepare_all_fault_association", status)) {
            return status;
        }
    } else {
        status = fc_config_single_fault_type(fault_id,
                                             route_reset ? FC_FAULT_PULSE :
                                                           FC_FAULT_LEVEL);
        if (!fc_check_status_error("fc_config_fault selected source", status)) {
            return status;
        }

        status = fc_prepare_single_fault_association(&assoc, fault_id);
        if (!fc_check_status_error("fc_prepare_fault_association", status)) {
            return status;
        }
    }

    status = fc_config_interrupt(fc_instance, &intr_cfg);
    if (!fc_check_status_error(label, status)) {
        return status;
    }

    status = fc_set_fault_association(fc_instance, FC_ASSOC_INTERRUPT,
                                      intr_id, &assoc);
    if (!fc_check_status_error("fc_set_fault_association interrupt", status)) {
        return status;
    }

    if (route_reset) {
        timing_cfg.value = (uint16_t)CONFIG_APP_FC_RESET_PULSE_WIDTH;
        status = fc_config_timing(fc_instance, &timing_cfg);
        if (!fc_check_status_error("fc_config_timing reset width", status)) {
            return status;
        }

        status = fc_set_fault_association(fc_instance, FC_ASSOC_RESET,
                                          reset_id, &assoc);
        if (!fc_check_status_error("fc_set_fault_association reset", status)) {
            return status;
        }
    }

    return FC_OK;
}

/**
 * \brief Configure an FC trigger route observed by DMA.
 *
 * \param dma_cfg DMA-trigger validation configuration.
 * \param user_data Callback user data.
 *
 * \return FC_OK or the failing FC driver status.
 */
static fc_status_en fc_config_fault_dma_trigger_path(const fc_dma_trigger_config_t *dma_cfg,
                                                     void *user_data)
{
    fc_intr_config_t intr_cfg;
    fc_timing_config_t timing_cfg;
    fc_fault_assoc_t assoc;
    fc_status_en status;

    if (dma_cfg == NULL) {
        return FC_ERROR_PARAMETER;
    }

    intr_cfg.intr_id = dma_cfg->intr_id;
    intr_cfg.timeout_clear_enable = false;
    intr_cfg.mask = false;
    intr_cfg.type = FC_INTR_LEVEL;
    timing_cfg.type = FC_TIMING_TRIGGER_WIDTH;
    timing_cfg.value = dma_cfg->pulse_width;

    status = fc_init(fc_instance);
    if (!fc_check_status_error("fc_init", status)) {
        return status;
    }

    status = fc_register_callback(fc_instance, fc_event_cb, user_data);
    if (!fc_check_status_error("fc_register_callback", status)) {
        return status;
    }

    status = fc_erase_log(fc_instance);
    if (!fc_check_status_error("fc_erase_log", status)) {
        return status;
    }

    if (dma_cfg->route_all_faults) {
        status = fc_config_all_faults();
        if (!fc_check_status_error("fc_config_fault all inputs", status)) {
            return status;
        }

        status = fc_prepare_all_fault_association(&assoc);
        if (!fc_check_status_error("fc_prepare_all_fault_association", status)) {
            return status;
        }
    } else {
        status = fc_config_single_fault_type(dma_cfg->fault_id, FC_FAULT_LEVEL);
        if (!fc_check_status_error("fc_config_fault dma trigger source", status)) {
            return status;
        }

        status = fc_prepare_single_fault_association(&assoc, dma_cfg->fault_id);
        if (!fc_check_status_error("fc_prepare_fault_association", status)) {
            return status;
        }
    }

    status = fc_config_interrupt(fc_instance, &intr_cfg);
    if (!fc_check_status_error("fc_config_interrupt dma trigger observer", status)) {
        return status;
    }

    status = fc_set_fault_association(fc_instance, FC_ASSOC_INTERRUPT,
                                      dma_cfg->intr_id, &assoc);
    if (!fc_check_status_error("fc_set_fault_association interrupt", status)) {
        return status;
    }

    status = fc_config_timing(fc_instance, &timing_cfg);
    if (!fc_check_status_error("fc_config_timing trigger width", status)) {
        return status;
    }

    status = fc_set_fault_association(fc_instance, FC_ASSOC_TRIGGER,
                                      dma_cfg->trig_id, &assoc);
    if (!fc_check_status_error("fc_set_fault_association trigger", status)) {
        return status;
    }

    return FC_OK;
}

/**
 * \brief Configure watchdog fault source for interrupt and optional reset.
 *
 * \param route_reset true to associate watchdog fault with FC reset output.
 *
 * \return FC_OK or the failing FC driver status.
 */
static fc_status_en fc_wd_configure(bool route_reset)
{
    fc_intr_config_t intr_cfg = {
        .intr_id = (uint8_t)CONFIG_APP_FC_WD_INTERRUPT_ID,
        .timeout_clear_enable = false,
        .mask = false,
        .type = FC_INTR_LEVEL
    };
    fc_timing_config_t timing_cfg = {
        .type = FC_TIMING_INTERRUPT_TIMEOUT,
        .value = (uint16_t)CONFIG_APP_FC_WD_INTERRUPT_TIMEOUT
    };
    fc_fault_assoc_t assoc;
    fc_status_en status;

    status = fc_init(fc_instance);
    if (!fc_check_status_error("fc_init", status)) {
        return status;
    }

    status = fc_register_callback(fc_instance, fc_event_cb, NULL);
    if (!fc_check_status_error("fc_register_callback", status)) {
        return status;
    }

    status = fc_erase_log(fc_instance);
    if (!fc_check_status_error("fc_erase_log", status)) {
        return status;
    }

    status = fc_config_single_fault_type((uint8_t)CONFIG_APP_FC_WD_RST_FAULT_ID,
                                         FC_FAULT_LEVEL);
    if (!fc_check_status_error("fc_config_fault watchdog source", status)) {
        return status;
    }

    status = fc_config_interrupt(fc_instance, &intr_cfg);
    if (!fc_check_status_error("fc_config_interrupt observer", status)) {
        return status;
    }

    status = fc_config_timing(fc_instance, &timing_cfg);
    if (!fc_check_status_error("fc_config_timing interrupt timeout", status)) {
        return status;
    }

    timing_cfg.type = FC_TIMING_RESET_WIDTH;
    timing_cfg.value = (uint16_t)CONFIG_APP_FC_WD_RESET_PULSE_WIDTH;
    status = fc_config_timing(fc_instance, &timing_cfg);
    if (!fc_check_status_error("fc_config_timing reset width", status)) {
        return status;
    }

    status = fc_prepare_single_fault_association(&assoc,
                                                 (uint8_t)CONFIG_APP_FC_WD_RST_FAULT_ID);
    if (!fc_check_status_error("fc_prepare_fault_association", status)) {
        return status;
    }

    status = fc_set_fault_association(fc_instance, FC_ASSOC_INTERRUPT,
                                      (uint8_t)CONFIG_APP_FC_WD_INTERRUPT_ID,
                                      &assoc);
    if (!fc_check_status_error("fc_set_fault_association interrupt", status)) {
        return status;
    }

    if (route_reset) {
        status = fc_set_fault_association(fc_instance, FC_ASSOC_RESET,
                                          (uint8_t)CONFIG_APP_FC_WD_RESET_ID,
                                          &assoc);
        if (!fc_check_status_error("fc_set_fault_association reset", status)) {
            return status;
        }
    }

    return FC_OK;
}

/**
 * \brief Configure watchdog fault source for FC trigger/DMA validation.
 *
 * \return FC_OK or the failing FC driver status.
 */
static fc_status_en fc_wd_configure_dma_trigger(void)
{
    const fc_dma_trigger_config_t dma_cfg = {
        .name = "Watchdog",
        .fault_id = (uint8_t)CONFIG_APP_FC_WD_RST_FAULT_ID,
        .intr_id = (uint8_t)CONFIG_APP_FC_WD_INTERRUPT_ID,
        .trig_id = (uint8_t)CONFIG_APP_FC_WD_DMA_TRIGGER_ID,
        .seed = 0xA5u,
        .transfer_bytes = (uint32_t)CONFIG_APP_FC_WD_DMA_TRANSFER_BYTES,
        .pulse_width = (uint16_t)CONFIG_APP_FC_WD_DMA_TRIGGER_PULSE_WIDTH,
        .req_id = (uint32_t)CONFIG_APP_FC_WD_DMA_TRIGGER_REQ_ID,
        .timeout_loops = (uint32_t)CONFIG_APP_FC_DMA_TIMEOUT_LOOPS,
        .expected_log_id = (uint32_t)CONFIG_APP_FC_WD_RST_FAULT_ID + 1u,
        .route_all_faults = false
    };

    LOG_INFO(LOG_MOD_FC,
             "FC Watchdog DMA trigger config: fault_id=%u trig_id=%u transfer_bytes=%u\r\n",
             (unsigned int)dma_cfg.fault_id,
             (unsigned int)dma_cfg.trig_id,
             (unsigned int)dma_cfg.transfer_bytes);

    return fc_config_fault_dma_trigger_path(&dma_cfg, NULL);
}

/**
 * \brief Configure PPC violation source for FC interrupt validation.
 *
 * \return FC_OK or the failing FC driver status.
 */
static fc_status_en fc_ppc_configure(void)
{
    LOG_INFO(LOG_MOD_FC,
             "FC PPC config: fault_map=all(%u) intr_id=%u ppc_bit=%u target_addr=0x%08x\r\n",
             (unsigned int)FC_SAMPLE_FAULT_COUNT,
             (unsigned int)CONFIG_APP_FC_PPC_INTERRUPT_ID,
             (unsigned int)CONFIG_APP_FC_PPC_TARGET_BIT,
             (unsigned int)CONFIG_APP_FC_PPC_TARGET_ADDR);

    return fc_config_fault_interrupt_path(0u,
                                          (uint8_t)CONFIG_APP_FC_PPC_INTERRUPT_ID,
                                          (uint8_t)CONFIG_APP_FC_PPC_RESET_ID,
                                          &fc_ppc_ctx.capture,
                                          true,
                                          false,
                                          "fc_config_interrupt ppc observer");
}

/**
 * \brief Configure PPC violation source for FC reset validation.
 *
 * \return FC_OK or the failing FC driver status.
 */
static fc_status_en fc_ppc_configure_reset(void)
{
    LOG_INFO(LOG_MOD_FC,
             "FC PPC reset config: fault_map=all(%u) intr_id=%u reset_id=%u ppc_bit=%u target_addr=0x%08x\r\n",
             (unsigned int)FC_SAMPLE_FAULT_COUNT,
             (unsigned int)CONFIG_APP_FC_PPC_INTERRUPT_ID,
             (unsigned int)CONFIG_APP_FC_PPC_RESET_ID,
             (unsigned int)CONFIG_APP_FC_PPC_TARGET_BIT,
             (unsigned int)CONFIG_APP_FC_PPC_TARGET_ADDR);

    return fc_config_fault_interrupt_path(0u,
                                          (uint8_t)CONFIG_APP_FC_PPC_INTERRUPT_ID,
                                          (uint8_t)CONFIG_APP_FC_PPC_RESET_ID,
                                          &fc_ppc_ctx.capture,
                                          true,
                                          true,
                                          "fc_config_interrupt ppc reset observer");
}

/**
 * \brief Configure PPC violation source for FC trigger/DMA validation.
 *
 * \return FC_OK or the failing FC driver status.
 */
static fc_status_en fc_ppc_configure_dma_trigger(void)
{
    const fc_dma_trigger_config_t dma_cfg = {
        .name = "PPC",
        .fault_id = (uint8_t)CONFIG_APP_FC_PPC_DMA_TRIGGER_FAULT_ID,
        .intr_id = (uint8_t)CONFIG_APP_FC_PPC_INTERRUPT_ID,
        .trig_id = (uint8_t)CONFIG_APP_FC_PPC_DMA_TRIGGER_ID,
        .seed = 0x01u,
        .transfer_bytes = (uint32_t)CONFIG_APP_FC_PPC_DMA_TRANSFER_BYTES,
        .pulse_width = (uint16_t)CONFIG_APP_FC_PPC_DMA_TRIGGER_PULSE_WIDTH,
        .req_id = (uint32_t)CONFIG_APP_FC_PPC_DMA_TRIGGER_REQ_ID,
        .timeout_loops = (uint32_t)CONFIG_APP_FC_PPC_DMA_TIMEOUT_LOOPS,
        .expected_log_id = (uint32_t)CONFIG_APP_FC_PPC_DMA_TRIGGER_FAULT_ID + 1u,
        .route_all_faults = false
    };

    LOG_INFO(LOG_MOD_FC,
             "FC PPC DMA trigger config: fault_id=%u trig_id=%u ppc_bit=%u target_addr=0x%08x\r\n",
             (unsigned int)CONFIG_APP_FC_PPC_DMA_TRIGGER_FAULT_ID,
             (unsigned int)CONFIG_APP_FC_PPC_DMA_TRIGGER_ID,
             (unsigned int)CONFIG_APP_FC_PPC_TARGET_BIT,
             (unsigned int)CONFIG_APP_FC_PPC_TARGET_ADDR);

    return fc_config_fault_dma_trigger_path(&dma_cfg, &fc_ppc_ctx.capture);
}

/**
 * \brief Save PPC/NVIC state and arm the PPC violation source.
 */
static void fc_ppc_save_and_arm(void)
{
    fc_ppc_ctx.saved_nvic_enabled = NVIC_GetEnableIRQ(PERIF_PPC_IRQn);
    fc_ppc_ctx.saved_nvic_priority = NVIC_GetPriority(PERIF_PPC_IRQn);

    fc_platform_ppc_save_and_arm(&fc_ppc_ctx.saved_state,
                                 CONFIG_APP_FC_PPC_TARGET_BIT);

    NVIC_ClearPendingIRQ(PERIF_PPC_IRQn);
    NVIC_EnableIRQ(PERIF_PPC_IRQn);
    __DSB();
    __ISB();
}

/**
 * \brief Restore PPC/NVIC state after PPC validation.
 */
static void fc_ppc_restore(void)
{
    fc_platform_ppc_rearm_target(CONFIG_APP_FC_PPC_TARGET_BIT);
    fc_platform_ppc_restore(&fc_ppc_ctx.saved_state);
    NVIC_ClearPendingIRQ(PERIF_PPC_IRQn);
    NVIC_SetPriority(PERIF_PPC_IRQn, fc_ppc_ctx.saved_nvic_priority);
    if (fc_ppc_ctx.saved_nvic_enabled != 0u) {
        NVIC_EnableIRQ(PERIF_PPC_IRQn);
    } else {
        NVIC_DisableIRQ(PERIF_PPC_IRQn);
    }
}

/**
 * \brief Wait for the PPC violation to propagate into FC.
 */
static void fc_ppc_wait_for_fault_propagation(void)
{
    for (volatile uint32_t i = 0u;
         i < (uint32_t)CONFIG_APP_FC_PPC_CAPTURE_DELAY_LOOPS;
         i++) {
        __asm__ volatile("nop");
    }
}

/**
 * \brief Capture FC and PPC interrupt status after PPC fault injection.
 */
static void fc_ppc_capture_result(void)
{
    fc_capture_result(&fc_ppc_ctx.capture);
    fc_ppc_ctx.capture.status_snapshot |= fc_platform_ppc_get_interrupt_status();
}

/**
 * \brief Initialize DMA source/destination buffers for trigger validation.
 *
 * \param dma_cfg DMA-trigger validation configuration.
 */
static void fc_dma_prepare_buffers(const fc_dma_trigger_config_t *dma_cfg)
{
    for (uint32_t i = 0u; i < (uint32_t)CONFIG_APP_FC_DMA_BUFFER_BYTES_MAX; i++) {
        fc_dma_src[i] = (uint8_t)(dma_cfg->seed + i);
        fc_dma_dst[i] = 0u;
    }

    cache_clean_addr((uint32_t *)fc_dma_src, sizeof(fc_dma_src));
    cache_clean_addr((uint32_t *)fc_dma_dst, sizeof(fc_dma_dst));
}

/**
 * \brief Convert a DMA status into FC sample status and log failures.
 *
 * \param operation DMA operation name.
 * \param status DMA driver status.
 *
 * \return FC_OK when DMA_OK is observed, otherwise FC_ERROR.
 */
static fc_status_en fc_dma_check_status(const char *operation,
                                        dma_status_en status)
{
    if (status != DMA_OK) {
        LOG_ERROR(LOG_MOD_FC, "%s failed, dma_status=%d\r\n",
                  operation, status);
        return FC_ERROR;
    }

    return FC_OK;
}

/**
 * \brief Poll a DMA channel until the expected status bit is observed.
 *
 * \param req_id DMA request/channel ID.
 * \param expected_mask DMA status bit mask to wait for.
 * \param timeout_loops Maximum poll iterations.
 * \param status_snapshot Optional final status output.
 *
 * \return FC_OK, FC_ERROR_TIMEOUT, or FC_ERROR for DMA driver failures.
 */
static fc_status_en fc_dma_wait_for_status(uint32_t req_id,
                                           uint32_t expected_mask,
                                           uint32_t timeout_loops,
                                           uint32_t *status_snapshot)
{
    uint32_t status = 0u;
    dma_status_en dma_status;

    for (uint32_t i = 0u; i < timeout_loops; i++) {
        dma_status = dma_get_status(DMA_1,
                                    req_id,
                                    &status);
        if (dma_status != DMA_OK) {
            return fc_dma_check_status("dma_get_status", dma_status);
        }

        if ((status & expected_mask) != 0u) {
            if (status_snapshot != NULL) {
                *status_snapshot = status;
            }
            return FC_OK;
        }
    }

    if (status_snapshot != NULL) {
        *status_snapshot = status;
    }

    LOG_ERROR(LOG_MOD_FC,
              "DMA status 0x%08x did not reach expected mask 0x%08x\r\n",
              (unsigned int)status,
              (unsigned int)expected_mask);
    return FC_ERROR_TIMEOUT;
}

/**
 * \brief Prepare and start a DMA transfer that waits for an FC trigger.
 *
 * \param dma_cfg DMA-trigger validation configuration.
 *
 * \return FC_OK, FC_ERROR_PARAMETER, FC_ERROR_TIMEOUT, or FC_ERROR.
 */
static fc_status_en fc_dma_arm_trigger_transfer(const fc_dma_trigger_config_t *dma_cfg)
{
    dma_channel_config_t config = {
        .mode = DMA_TRANSFER_MODE_1D,
        .config_1d = {
            .x_type = DMA_OP_CONTINUE,
            .src_addr = (uint32_t)fc_dma_src,
            .dest_addr = (uint32_t)fc_dma_dst,
            .transfer_size = 0u,
            .unit_size = DMA_UNIT_SIZE_1BYTE,
            .src_burst_size = DMA_BURST_SIZE_1,
            .dest_burst_size = DMA_BURST_SIZE_1,
            .src_x_increment = 1,
            .dest_x_increment = 1,
            .fill_value = FC_DMA_DEFAULT_FILL_VALUE,
            .template_config = { 0 },
            .link_addr = 0u
        },
        .priority = FC_DMA_DEFAULT_PRIORITY,
        .src_security = DMA_SECURITY_SECURE,
        .dest_security = DMA_SECURITY_SECURE,
        .src_privilege = DMA_PRIVILEGE_PRIVILEGED,
        .dest_privilege = DMA_PRIVILEGE_PRIVILEGED,
        .src_trigger = { 0 },
        .dest_trigger = { 0 },
        .auto_restart = {
            .enable_auto_restart = false,
            .infinite_restart = false,
            .restart_count = 0u
        },
        .reg_reload_type = DMA_REG_RELOAD_DISABLED,
        .callback = NULL,
        .user_data = NULL
    };
    dma_hw_trigger_config_t trigger_cfg = {
        .trig_in_event = DMA_TRIGGER_SOURCE,
        .trig_type = DMA_TRIG_HW_REQ,
        .mode = DMA_HW_TRIG_MODE_COMMAND,
        .block_size = 0u,
        .trig_in_sel = 0u
    };
    dma_status_en dma_status;

    if ((dma_cfg == NULL) ||
        (dma_cfg->transfer_bytes == 0u) ||
        (dma_cfg->transfer_bytes > (uint32_t)CONFIG_APP_FC_DMA_BUFFER_BYTES_MAX)) {
        return FC_ERROR_PARAMETER;
    }

    config.config_1d.transfer_size = (uint32_t)dma_cfg->transfer_bytes;
    trigger_cfg.trig_in_sel = (dma_trigger_in_sel_en)dma_cfg->req_id;
    if (dma_cfg->dest_uart_fifo) {
        config.config_1d.dest_addr = (uint32_t)fc_platform_uart0_tx_fifo_addr();
        config.config_1d.dest_x_increment = 0;
        config.dest_security = DMA_SECURITY_NON_SECURE;
        trigger_cfg.trig_in_event = DMA_TRIGGER_DEST;
        trigger_cfg.mode = DMA_HW_TRIG_MODE_PERIPHERAL;
        trigger_cfg.block_size = 1u;
        trigger_cfg.trig_in_sel = DMA_TRIG_UART0_TX;
    }

    fc_dma_prepare_buffers(dma_cfg);
    fc_dma_ctx.status_before = 0u;
    fc_dma_ctx.status_after = 0u;

    dma_status = dma_init(DMA_1);
    if ((dma_status != DMA_OK) && (dma_status != DMA_ERROR_ALREADY_INITIALIZED)) {
        (void)fc_dma_check_status("dma_init", dma_status);
        return FC_ERROR;
    }

    dma_status = dma_request_specific_channel(DMA_1, dma_cfg->req_id);
    if (fc_dma_check_status("dma_request_specific_channel", dma_status) != FC_OK) {
        (void)dma_deinit(DMA_1);
        return FC_ERROR;
    }

    dma_status = dma_prepare_transfer(DMA_1, dma_cfg->req_id, &config);
    if (fc_dma_check_status("dma_prepare_transfer", dma_status) != FC_OK) {
        (void)dma_free_channel(DMA_1, dma_cfg->req_id);
        (void)dma_deinit(DMA_1);
        return FC_ERROR;
    }

    dma_status = dma_hw_trig_config(DMA_1, dma_cfg->req_id, &trigger_cfg);
    if (fc_dma_check_status("dma_hw_trig_config", dma_status) != FC_OK) {
        (void)dma_free_channel(DMA_1, dma_cfg->req_id);
        (void)dma_deinit(DMA_1);
        return FC_ERROR;
    }

    dma_status = dma_peripheral_unmask_request(DMA_1,
                                               dma_cfg->req_id,
                                               dma_cfg->dest_uart_fifo);
    if (fc_dma_check_status("dma_peripheral_unmask_request", dma_status) != FC_OK) {
        (void)dma_free_channel(DMA_1, dma_cfg->req_id);
        (void)dma_deinit(DMA_1);
        return FC_ERROR;
    }

    dma_status = dma_start_transfer(DMA_1, dma_cfg->req_id);
    if (fc_dma_check_status("dma_start_transfer", dma_status) != FC_OK) {
        (void)dma_free_channel(DMA_1, dma_cfg->req_id);
        (void)dma_deinit(DMA_1);
        return FC_ERROR;
    }

    if (dma_cfg->dest_uart_fifo) {
        return FC_OK;
    }

    return fc_dma_wait_for_status(dma_cfg->req_id,
                                  DMA_DMACH_CH_STATUS__STAT_SRCTRIGINWAIT_MASK,
                                  dma_cfg->timeout_loops,
                                  &fc_dma_ctx.status_before);
}

/**
 * \brief Capture DMA completion after the FC trigger fires.
 *
 * \param dma_cfg DMA-trigger validation configuration.
 *
 * \return FC_OK, FC_ERROR_PARAMETER, FC_ERROR_TIMEOUT, or FC_ERROR.
 */
static fc_status_en fc_dma_capture_after_trigger(const fc_dma_trigger_config_t *dma_cfg)
{
    fc_status_en status;

    if (dma_cfg == NULL) {
        return FC_ERROR_PARAMETER;
    }

    status = fc_dma_wait_for_status(dma_cfg->req_id,
                                    DMA_DMACH_CH_STATUS__STAT_DONE_MASK,
                                    dma_cfg->timeout_loops,
                                    &fc_dma_ctx.status_after);

    if (!dma_cfg->dest_uart_fifo) {
        cache_invalidate_addr(CACHE_TYPE_DATA,
                              (uint32_t *)fc_dma_dst,
                              sizeof(fc_dma_dst));
    }
    return status;
}

/**
 * \brief Free the DMA channel used by FC trigger validation.
 *
 * \param req_id DMA request/channel ID.
 */
static void fc_dma_cleanup(uint32_t req_id)
{
    /* Best-effort cleanup: both operations are safe to call during unwind paths. */
    (void)dma_free_channel(DMA_1, req_id);
    (void)dma_deinit(DMA_1);
}

/**
 * \brief Validate FC interrupt/log capture and DMA copy result.
 *
 * \param dma_cfg DMA-trigger validation configuration.
 * \param capture Captured FC state.
 *
 * \return FC_OK, FC_ERROR_PARAMETER, or FC_ERROR.
 */
static fc_status_en fc_validate_dma_trigger_result(const fc_dma_trigger_config_t *dma_cfg,
                                                   const fc_capture_t *capture)
{
    fc_status_en status = FC_OK;

    if ((dma_cfg == NULL) || (capture == NULL)) {
        return FC_ERROR_PARAMETER;
    }

    if (dma_cfg->dest_uart_fifo) {
        LOG_INFO(LOG_MOD_FC,
                 "FC %s DMA result: expected_intr=0x%08x intr_status=0x%08x callback_status=0x%08x done_status=0x%08x transfer_bytes=%u uart_fifo_addr=0x%08x first_byte=0x%02x log_count=%u first_log_id=0x%04x expected_log_id=0x%04x\r\n",
                 dma_cfg->name,
                 (unsigned int)(1u << dma_cfg->intr_id),
                 (unsigned int)capture->status_snapshot,
                 (unsigned int)capture->callback_status,
                 (unsigned int)fc_dma_ctx.status_after,
                 (unsigned int)dma_cfg->transfer_bytes,
                 (unsigned int)fc_platform_uart0_tx_fifo_addr(),
                 (unsigned int)fc_dma_src[0],
                 (unsigned int)capture->log_count,
                 (unsigned int)capture->log_id,
                 (unsigned int)dma_cfg->expected_log_id);
    } else {
        LOG_INFO(LOG_MOD_FC,
                 "FC %s DMA result: expected_intr=0x%08x intr_status=0x%08x callback_status=0x%08x wait_for_trigger=0x%08x done_status=0x%08x transfer_bytes=%u copied_first_byte=0x%02x->0x%02x log_count=%u first_log_id=0x%04x expected_log_id=0x%04x\r\n",
                 dma_cfg->name,
                 (unsigned int)(1u << dma_cfg->intr_id),
                 (unsigned int)capture->status_snapshot,
                 (unsigned int)capture->callback_status,
                 (unsigned int)fc_dma_ctx.status_before,
                 (unsigned int)fc_dma_ctx.status_after,
                 (unsigned int)dma_cfg->transfer_bytes,
                 (unsigned int)fc_dma_src[0],
                 (unsigned int)fc_dma_dst[0],
                 (unsigned int)capture->log_count,
                 (unsigned int)capture->log_id,
                 (unsigned int)dma_cfg->expected_log_id);
    }

    if ((capture->log_count == 0u) ||
        (capture->log_status != (uint32_t)FC_OK)) {
        LOG_ERROR(LOG_MOD_FC,
                  "FC log did not capture %s DMA-trigger fault\r\n",
                  dma_cfg->name);
        status = FC_ERROR;
    } else if ((dma_cfg->expected_log_id != 0u) &&
               (capture->log_id != dma_cfg->expected_log_id)) {
        LOG_ERROR(LOG_MOD_FC,
                  "FC %s DMA-trigger log ID mismatch, expected 0x%04x got 0x%04x\r\n",
                  dma_cfg->name,
                  (unsigned int)dma_cfg->expected_log_id,
                  (unsigned int)capture->log_id);
        status = FC_ERROR;
    }

    if ((capture->status_snapshot & (1u << dma_cfg->intr_id)) == 0u &&
        (capture->callback_status & (1u << dma_cfg->intr_id)) == 0u) {
        LOG_ERROR(LOG_MOD_FC,
                  "FC interrupt was not observed during %s DMA-trigger validation\r\n",
                  dma_cfg->name);
        status = FC_ERROR;
    }

    if (!dma_cfg->dest_uart_fifo &&
        ((fc_dma_ctx.status_before &
          DMA_DMACH_CH_STATUS__STAT_SRCTRIGINWAIT_MASK) == 0u)) {
        LOG_ERROR(LOG_MOD_FC,
                  "DMA channel was not waiting for trigger before %s fault, status=0x%08x\r\n",
                  dma_cfg->name,
                  (unsigned int)fc_dma_ctx.status_before);
        status = FC_ERROR;
    }

    if ((fc_dma_ctx.status_after &
         DMA_DMACH_CH_STATUS__STAT_DONE_MASK) == 0u) {
        LOG_ERROR(LOG_MOD_FC,
                  "DMA transfer did not complete after FC trigger, status=0x%08x\r\n",
                  (unsigned int)fc_dma_ctx.status_after);
        status = FC_ERROR;
    }

    if (!dma_cfg->dest_uart_fifo) {
        for (uint32_t i = 0u; i < (uint32_t)dma_cfg->transfer_bytes; i++) {
            if (fc_dma_dst[i] != fc_dma_src[i]) {
                LOG_ERROR(LOG_MOD_FC,
                          "DMA trigger data mismatch at %u, src=0x%02x dst=0x%02x\r\n",
                          (unsigned int)i,
                          (unsigned int)fc_dma_src[i],
                          (unsigned int)fc_dma_dst[i]);
                status = FC_ERROR;
                break;
            }
        }
    }

    return status;
}

/**
 * \brief Clear recoverable system-exception validation state.
 */
static void fc_sys_exception_clear_result(void)
{
    fc_capture_clear(&fc_sys_exception_ctx.capture);
    fc_sys_exception_ctx.exception_count = 0u;
    fc_sys_exception_ctx.exception_cfsr = 0u;
    fc_sys_exception_ctx.exception_hfsr = 0u;
}

/**
 * \brief Configure recoverable system exception source for FC interrupt validation.
 *
 * \return FC_OK or the failing FC driver status.
 */
static fc_status_en fc_sys_exception_configure(void)
{
    LOG_INFO(LOG_MOD_FC,
             "FC system exception config: fault_id=%u intr_id=%u\r\n",
             (unsigned int)CONFIG_APP_FC_SYS_EXCEPTION_FAULT_ID,
             (unsigned int)CONFIG_APP_FC_SYS_EXCEPTION_INTERRUPT_ID);

    return fc_config_fault_interrupt_path((uint8_t)CONFIG_APP_FC_SYS_EXCEPTION_FAULT_ID,
                                          (uint8_t)CONFIG_APP_FC_SYS_EXCEPTION_INTERRUPT_ID,
                                          (uint8_t)CONFIG_APP_FC_SYS_EXCEPTION_RESET_ID,
                                          &fc_sys_exception_ctx.capture,
                                          true,
                                          false,
                                          "fc_config_interrupt system exception observer");
}

/**
 * \brief Configure recoverable system exception source for FC reset validation.
 *
 * \return FC_OK or the failing FC driver status.
 */
static fc_status_en fc_sys_exception_configure_reset(void)
{
    LOG_INFO(LOG_MOD_FC,
             "FC system exception reset config: fault_id=%u intr_id=%u reset_id=%u\r\n",
             (unsigned int)CONFIG_APP_FC_SYS_EXCEPTION_FAULT_ID,
             (unsigned int)CONFIG_APP_FC_SYS_EXCEPTION_INTERRUPT_ID,
             (unsigned int)CONFIG_APP_FC_SYS_EXCEPTION_RESET_ID);

    return fc_config_fault_interrupt_path((uint8_t)CONFIG_APP_FC_SYS_EXCEPTION_FAULT_ID,
                                          (uint8_t)CONFIG_APP_FC_SYS_EXCEPTION_INTERRUPT_ID,
                                          (uint8_t)CONFIG_APP_FC_SYS_EXCEPTION_RESET_ID,
                                          &fc_sys_exception_ctx.capture,
                                          true,
                                          true,
                                          "fc_config_interrupt system exception reset observer");
}

/**
 * \brief Configure recoverable system exception source for FC trigger/DMA validation.
 *
 * \return FC_OK or the failing FC driver status.
 */
static fc_status_en fc_sys_exception_configure_dma_trigger(void)
{
    const fc_dma_trigger_config_t dma_cfg = {
        .name = "System fault",
        .fault_id = (uint8_t)CONFIG_APP_FC_SYS_EXCEPTION_FAULT_ID,
        .intr_id = (uint8_t)CONFIG_APP_FC_SYS_EXCEPTION_INTERRUPT_ID,
        .trig_id = (uint8_t)CONFIG_APP_FC_SYS_EXCEPTION_DMA_TRIGGER_ID,
        .seed = 0x3Cu,
        .transfer_bytes = (uint32_t)CONFIG_APP_FC_SYS_EXCEPTION_DMA_TRANSFER_BYTES,
        .pulse_width = (uint16_t)CONFIG_APP_FC_SYS_EXCEPTION_DMA_TRIGGER_PULSE_WIDTH,
        .req_id = (uint32_t)CONFIG_APP_FC_SYS_EXCEPTION_DMA_TRIGGER_REQ_ID,
        .timeout_loops = (uint32_t)CONFIG_APP_FC_DMA_TIMEOUT_LOOPS,
        .expected_log_id = (uint32_t)CONFIG_APP_FC_SYS_EXCEPTION_DMA_EXPECTED_LOG_ID,
        .route_all_faults = true
    };

    LOG_INFO(LOG_MOD_FC,
             "FC system exception DMA trigger config: fault_id=%u trig_id=%u transfer_bytes=%u\r\n",
             (unsigned int)dma_cfg.fault_id,
             (unsigned int)dma_cfg.trig_id,
             (unsigned int)dma_cfg.transfer_bytes);

    return fc_config_fault_dma_trigger_path(&dma_cfg, &fc_sys_exception_ctx.capture);
}

/**
 * \brief Save exception state and arm recoverable exception handling.
 */
static void fc_sys_exception_save_and_arm(void)
{
    fc_sys_exception_ctx.exception_active = 1u;
    fc_platform_system_exception_save_and_arm(&fc_sys_exception_ctx.saved_state);
}

/**
 * \brief Restore exception state after system-fault validation.
 */
static void fc_sys_exception_restore(void)
{
    fc_sys_exception_ctx.exception_active = 0u;
    fc_platform_exception_restore(&fc_sys_exception_ctx.saved_state);
}

/**
 * \brief Execute an undefined instruction to raise UsageFault.
 */
static void fc_trigger_usagefault_udf(void) __attribute__((naked));
static void fc_trigger_usagefault_udf(void)
{
    __asm volatile(
        ".hword %c0    \n"
        "bx lr         \n"
        :
        : "i"(CONFIG_APP_FC_USAGEFAULT_UDF_OPCODE)
    );
}

/**
 * \brief Wait for the recoverable exception to propagate into FC.
 */
static void fc_sys_exception_wait_for_fault_propagation(void)
{
    for (volatile uint32_t i = 0u;
         i < (uint32_t)CONFIG_APP_FC_SYS_EXCEPTION_CAPTURE_DELAY_LOOPS;
         i++) {
        __asm__ volatile("nop");
    }
}

/**
 * \brief Capture FC state after recoverable exception injection.
 */
static void fc_sys_exception_capture_result(void)
{
    fc_capture_result(&fc_sys_exception_ctx.capture);
}

/**
 * \brief Validate recoverable exception and FC interrupt/log capture.
 *
 * \return FC_OK when exception and FC capture are valid.
 */
static fc_status_en fc_sys_exception_validate_result(void)
{
    fc_status_en status;
    uint32_t expected_intr = (1u << CONFIG_APP_FC_SYS_EXCEPTION_INTERRUPT_ID);

    LOG_INFO(LOG_MOD_FC,
             "CM52 exception capture: count=%u cfsr=0x%08x hfsr=0x%08x\r\n",
             (unsigned int)fc_sys_exception_ctx.exception_count,
             (unsigned int)fc_sys_exception_ctx.exception_cfsr,
             (unsigned int)fc_sys_exception_ctx.exception_hfsr);

    status = fc_validate_capture("system exception",
                                 &fc_sys_exception_ctx.capture,
                                 expected_intr);

    if (fc_sys_exception_ctx.exception_count == 0u) {
        LOG_ERROR(LOG_MOD_FC,
                  "System exception handler did not capture the injected CM52 fault\r\n");
        status = FC_ERROR;
    }

    if ((fc_sys_exception_ctx.exception_cfsr == 0u) && (fc_sys_exception_ctx.exception_hfsr == 0u)) {
        LOG_ERROR(LOG_MOD_FC,
                  "System exception capture did not latch CFSR or HFSR bits\r\n");
        status = FC_ERROR;
    }

    return status;
}

/**
 * \brief Resolve the stacked exception frame from EXC_RETURN.
 *
 * \param exc_return EXC_RETURN value captured from LR.
 *
 * \return Pointer to the active exception stack frame.
 */
static uint32_t *fc_get_exception_stack_address_from_exc_return(uint32_t exc_return)
{
    bool use_nonsecure_stack = ((exc_return & EXC_RETURN_S) == 0u);
    bool use_psp = ((exc_return & EXC_RETURN_SPSEL) != 0u);

    if (use_nonsecure_stack) {
        return (uint32_t *)(uintptr_t)(use_psp ? __TZ_get_PSP_NS()
                                               : __TZ_get_MSP_NS());
    }

    return (uint32_t *)(uintptr_t)(use_psp ? __get_PSP() : __get_MSP());
}

/**
 * \brief Capture and skip a recoverable injected exception.
 *
 * \param stack_address Active exception stack frame.
 *
 * \return true when the exception was handled by the sample.
 */
static bool fc_handle_recoverable_exception(uint32_t *stack_address)
{
    if (stack_address == NULL) {
        return false;
    }

    if (fc_sys_exception_ctx.exception_active != 0u) {
        fc_sys_exception_ctx.exception_count++;
        fc_sys_exception_ctx.exception_cfsr = fc_platform_get_exception_cfsr();
        fc_sys_exception_ctx.exception_hfsr = fc_platform_get_exception_hfsr();
        stack_address[CONFIG_APP_FC_EXCEPTION_STACK_PC_INDEX] +=
            CONFIG_APP_FC_EXCEPTION_SKIP_BYTES;
        fc_platform_clear_exception_status();
        return true;
    }

    return false;
}

/**
 * \brief Common C exception handler used by recoverable FC fault injection.
 *
 * \param exc_return Exception return value captured from LR.
 */
void __attribute__((used)) fc_exception_handler_c(uint32_t exc_return)
{
    uint32_t *stack_address = fc_get_exception_stack_address_from_exc_return(exc_return);

    if (fc_handle_recoverable_exception(stack_address)) {
        return;
    }

    while (1) {
        __asm__ volatile("nop");
    }
}

/**
 * \brief UsageFault vector used by the recoverable system-fault test.
 */
void UsageFault_Handler(void) __attribute__((naked));
void UsageFault_Handler(void)
{
    __asm volatile(
        "mov r0, lr                \n"
        "b fc_exception_handler_c  \n"
    );
}

/**
 * \brief BusFault vector used by recoverable system-fault tests.
 */
void BusFault_Handler(void) __attribute__((naked));
void BusFault_Handler(void)
{
    __asm volatile(
        "mov r0, lr                \n"
        "b fc_exception_handler_c  \n"
    );
}

/**
 * \brief SecureFault vector used by recoverable system-fault tests.
 */
void SecureFault_Handler(void) __attribute__((naked));
void SecureFault_Handler(void)
{
    __asm volatile(
        "mov r0, lr                \n"
        "b fc_exception_handler_c  \n"
    );
}

/**
 * \brief Start watchdog and wait until the hook advances retained phase.
 *
 * \param armed_phase Retained watchdog phase expected while armed.
 *
 * \return FC_OK or FC_ERROR when watchdog_start fails.
 */
static fc_status_en fc_wd_arm_and_wait(uint32_t armed_phase)
{
    int32_t rc;

    fc_wd_clear_phase();
    fc_wd_state.magic = CONFIG_APP_FC_WD_VALIDATION_MAGIC;
    fc_wd_state.phase = armed_phase;

    if (debugger_is_attached()) {
        LOG_WARNING(LOG_MOD_FC,
                    "Debugger detected; watchdog timeout behavior may be affected\r\n");
    }

    LOG_INFO(LOG_MOD_FC,
             "Starting watchdog instance %u for %u second timeout\r\n",
             (unsigned int)CONFIG_APP_FC_WD_INSTANCE,
             (unsigned int)CONFIG_APP_FC_WD_TIMEOUT_SECONDS);
    if ((armed_phase == CONFIG_APP_FC_WD_PHASE_INTR_ARMED) ||
        (armed_phase == CONFIG_APP_FC_WD_PHASE_DMA_ARMED)) {
        LOG_INFO(LOG_MOD_FC,
                 "Do not refresh watchdog; the interrupt hook will continue validation\r\n");
    } else {
        LOG_INFO(LOG_MOD_FC,
                 "Do not refresh watchdog; the system will reboot to continue validation\r\n");
    }

    rc = watchdog_start((int32_t)CONFIG_APP_FC_WD_INSTANCE,
                        (uint32_t)CONFIG_APP_FC_WD_TIMEOUT_SECONDS);
    if (rc != WATCHDOG_STATUS_OK) {
        LOG_ERROR(LOG_MOD_FC, "watchdog_start failed, rc=%d\r\n", rc);
        fc_wd_clear_phase();
        (void)fc_deinit(fc_instance);
        return FC_ERROR;
    }

    while (fc_wd_state.phase == armed_phase) {
        vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_FC_IDLE_DELAY_MS));
    }

    return FC_OK;
}

/**
 * \brief Capture FC state from watchdog hook context before reset handling.
 *
 * \param done_phase Phase stored after capture completes.
 */
static void fc_wd_capture_before_reset(uint32_t done_phase)
{
    fc_log_entry_t entry;
    uint32_t status = 0u;
    uint16_t count = 0u;

    fc_wd_state.status_snapshot = 0u;
    fc_wd_state.isr_status = (uint32_t)FC_ERROR;
    fc_wd_state.log_status = (uint32_t)FC_ERROR;
    fc_wd_state.log_count = 0u;
    fc_wd_state.log_id = (uint32_t)CONFIG_APP_FC_INVALID_LOG_ID;

    if (fc_get_interrupt_status(fc_instance, &status) == FC_OK) {
        fc_wd_state.status_snapshot = status;
    }

    if (fc_get_log_count(fc_instance, &count) == FC_OK) {
        fc_wd_state.log_count = (uint32_t)count;
        if (count > 0u) {
            fc_wd_state.log_status = (uint32_t)fc_read_log(fc_instance, 0u, &entry);
            if (fc_wd_state.log_status == (uint32_t)FC_OK) {
                fc_wd_state.log_id = (uint32_t)entry.id;
            }
        } else {
            fc_wd_state.log_status = (uint32_t)FC_OK;
        }
    }

    fc_wd_state.isr_status = (uint32_t)fc_isr(fc_instance);
    fc_wd_state.phase = done_phase;
}

/**
 * \brief Wait for watchdog fault propagation into FC.
 */
static void fc_wd_wait_for_fault_propagation(void)
{
    for (volatile uint32_t i = 0u;
         i < (uint32_t)CONFIG_APP_FC_WD_CAPTURE_DELAY_LOOPS;
         i++) {
        __asm__ volatile("nop");
    }
}

/**
 * \brief Clear retained reset-validation state.
 */
static void fc_reset_clear_phase(void)
{
    fc_reset_state.magic = 0u;
    fc_reset_state.phase = 0u;
}

/**
 * \brief Mark a reset-validation route as armed in retained state.
 *
 * \param phase Reset validation phase to store.
 */
static void fc_reset_arm(uint32_t phase)
{
    fc_reset_state.magic = CONFIG_APP_FC_RESET_VALIDATION_MAGIC;
    fc_reset_state.phase = phase;
}

/**
 * \brief Resolve expected watchdog reset IRQ for the configured instance.
 *
 * \return Corresponding WATCHDOGx_RST_IRQn value.
 */
static int32_t fc_wd_expected_reset_irq(void)
{
    if ((int32_t)CONFIG_APP_FC_WD_INSTANCE == 1) {
        return WATCHDOG1_RST_IRQn;
    }

    if ((int32_t)CONFIG_APP_FC_WD_INSTANCE ==
        CONFIG_APP_FC_WD_INSTANCE_MAX) {
        return WATCHDOG2_RST_IRQn;
    }

    return WATCHDOG0_RST_IRQn;
}

/**
 * \brief Validate that execution resumed after a reset route was armed.
 *
 * \param name Reset route name.
 * \param expected_phase Expected retained reset phase.
 *
 * \return FC_OK or FC_ERROR.
 */
static fc_status_en fc_validate_reset_route_only(const char *name,
                                                 uint32_t expected_phase)
{
    if ((fc_reset_state.magic != CONFIG_APP_FC_RESET_VALIDATION_MAGIC) ||
        (fc_reset_state.phase != expected_phase)) {
        LOG_ERROR(LOG_MOD_FC,
                  "FC %s reset validation resumed with unexpected phase=%lu magic=0x%08lx\r\n",
                  name,
                  (unsigned long)fc_reset_state.phase,
                  (unsigned long)fc_reset_state.magic);
        fc_reset_clear_phase();
        return FC_ERROR;
    }

    LOG_INFO(LOG_MOD_FC,
             "FC %s Reset PASS: reboot observed while reset output was armed\r\n",
             name);
    fc_reset_clear_phase();
    return FC_OK;
}

/**
 * \brief Watchdog reset interrupt hook used to capture FC state pre-reboot.
 *
 * \param event Watchdog event pointer supplied by the watchdog driver.
 */
ISR_CODE void watchdog_hook(void *event)
{
    int32_t active_irq = (int32_t)__get_IPSR() -
                         CONFIG_APP_FC_EXCEPTION_ACTIVE_IRQ_OFFSET;
    int32_t expected_reset_irq = fc_wd_expected_reset_irq();

    (void)event;

    if (fc_wd_state.magic == CONFIG_APP_FC_WD_VALIDATION_MAGIC) {
        if (active_irq != expected_reset_irq) {
            return;
        }

        if (fc_wd_state.phase == CONFIG_APP_FC_WD_PHASE_INTR_ARMED) {
            (void)watchdog_stop((int32_t)CONFIG_APP_FC_WD_INSTANCE);
            fc_wd_wait_for_fault_propagation();
            fc_wd_capture_before_reset(CONFIG_APP_FC_WD_PHASE_INTR_DONE);
        } else if (fc_wd_state.phase == CONFIG_APP_FC_WD_PHASE_DMA_ARMED) {
            (void)watchdog_stop((int32_t)CONFIG_APP_FC_WD_INSTANCE);
            fc_wd_wait_for_fault_propagation();
            fc_wd_capture_before_reset(CONFIG_APP_FC_WD_PHASE_DMA_DONE);
        }
    }
}

/**
 * \brief Validate FC capture collected by the watchdog hook.
 *
 * \param name Test route name.
 *
 * \return FC_OK or FC_ERROR.
 */
static fc_status_en fc_wd_validate_interrupt_capture(const char *name)
{
    uint32_t expected_intr = (1u << CONFIG_APP_FC_WD_INTERRUPT_ID);
    uint32_t expected_log_id = (uint32_t)CONFIG_APP_FC_WD_RST_FAULT_ID + 1u;
    fc_status_en status = FC_OK;

    LOG_INFO(LOG_MOD_FC,
             "FC %s ISR capture: expected_intr=0x%08x intr_status=0x%08x callback_status=0x%08x callback_count=%u log_count=%u first_log_id=0x%04x expected_log_id=0x%04x isr_status=%d\r\n",
             name,
             (unsigned int)expected_intr,
             (unsigned int)fc_wd_state.status_snapshot,
             (unsigned int)fc_wd_state.callback_status,
             (unsigned int)fc_wd_state.callback_count,
             (unsigned int)fc_wd_state.log_count,
             (unsigned int)fc_wd_state.log_id,
             (unsigned int)expected_log_id,
             (int)fc_wd_state.isr_status);

    if (fc_wd_state.isr_status != (uint32_t)FC_OK) {
        LOG_ERROR(LOG_MOD_FC, "FC ISR did not complete during watchdog hook\r\n");
        status = FC_ERROR;
    }

    if (((fc_wd_state.status_snapshot & expected_intr) == 0u) &&
        ((fc_wd_state.callback_status & expected_intr) == 0u)) {
        LOG_ERROR(LOG_MOD_FC,
                  "FC interrupt was not observed on status or callback, expected bit 0x%08x\r\n",
                  (unsigned int)expected_intr);
        status = FC_ERROR;
    }

    if ((fc_wd_state.callback_count == 0u) ||
        ((fc_wd_state.callback_status & expected_intr) == 0u)) {
        LOG_ERROR(LOG_MOD_FC, "FC callback did not observe watchdog interrupt\r\n");
        status = FC_ERROR;
    }

    if ((fc_wd_state.log_count == 0u) || (fc_wd_state.log_status != (uint32_t)FC_OK)) {
        LOG_ERROR(LOG_MOD_FC, "FC log did not capture watchdog fault\r\n");
        status = FC_ERROR;
    } else if (fc_wd_state.log_id != expected_log_id) {
        LOG_ERROR(LOG_MOD_FC,
                  "FC log ID mismatch, expected 0x%04x got 0x%04x\r\n",
                  (unsigned int)expected_log_id,
                  (unsigned int)fc_wd_state.log_id);
        status = FC_ERROR;
    }

    fc_wd_clear_phase();
    return status;
}

/**
 * \brief Run watchdog interrupt validation and continue after result capture.
 *
 * \return FC_OK after interrupt validation, otherwise an FC error code.
 */
fc_status_en fc_run_wd_interrupt_validation(void)
{
    fc_status_en status;

    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    LOG_INFO(LOG_MOD_FC, "FC Watchdog ISR validation\r\n");
    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    LOG_INFO(LOG_MOD_FC,
             "FC Watchdog setup: fault_id=%u intr_id=%u reset_id=%u route_reset=0 capture_delay=%u\r\n",
             (unsigned int)CONFIG_APP_FC_WD_RST_FAULT_ID,
             (unsigned int)CONFIG_APP_FC_WD_INTERRUPT_ID,
             (unsigned int)CONFIG_APP_FC_WD_RESET_ID,
             (unsigned int)CONFIG_APP_FC_WD_CAPTURE_DELAY_LOOPS);
    status = fc_wd_configure(false);
    if (status != FC_OK) {
        (void)fc_deinit(fc_instance);
        return status;
    }

    status = fc_wd_arm_and_wait(CONFIG_APP_FC_WD_PHASE_INTR_ARMED);
    if (status != FC_OK) {
        return status;
    }

    status = fc_wd_validate_interrupt_capture("watchdog interrupt");
    if (status == FC_OK) {
        LOG_INFO(LOG_MOD_FC, "FC Watchdog ISR PASS\r\n");
    }
    (void)fc_deinit(fc_instance);
    return status;
}

/**
 * \brief Run watchdog DMA-trigger validation and continue after hook capture.
 *
 * \return FC_OK after DMA-trigger validation, otherwise an FC error code.
 */
fc_status_en fc_run_wd_dma_trigger_validation(void)
{
    const fc_dma_trigger_config_t dma_cfg = {
        .name = "Watchdog",
        .fault_id = (uint8_t)CONFIG_APP_FC_WD_RST_FAULT_ID,
        .intr_id = (uint8_t)CONFIG_APP_FC_WD_INTERRUPT_ID,
        .trig_id = (uint8_t)CONFIG_APP_FC_WD_DMA_TRIGGER_ID,
        .seed = 0xA5u,
        .transfer_bytes = (uint32_t)CONFIG_APP_FC_WD_DMA_TRANSFER_BYTES,
        .pulse_width = (uint16_t)CONFIG_APP_FC_WD_DMA_TRIGGER_PULSE_WIDTH,
        .req_id = (uint32_t)CONFIG_APP_FC_WD_DMA_TRIGGER_REQ_ID,
        .timeout_loops = (uint32_t)CONFIG_APP_FC_DMA_TIMEOUT_LOOPS,
        .expected_log_id = (uint32_t)CONFIG_APP_FC_WD_RST_FAULT_ID + 1u,
        .route_all_faults = false
    };
    fc_capture_t capture;
    fc_status_en status;
    fc_status_en result_status;

    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    LOG_INFO(LOG_MOD_FC, "FC Watchdog DMA trigger validation\r\n");
    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");

    status = fc_wd_configure_dma_trigger();
    if (status != FC_OK) {
        (void)fc_deinit(fc_instance);
        return status;
    }

    status = fc_dma_arm_trigger_transfer(&dma_cfg);
    if (status != FC_OK) {
        fc_dma_cleanup(dma_cfg.req_id);
        (void)fc_deinit(fc_instance);
        return status;
    }

    status = fc_wd_arm_and_wait(CONFIG_APP_FC_WD_PHASE_DMA_ARMED);
    if (status != FC_OK) {
        fc_dma_cleanup(dma_cfg.req_id);
        (void)fc_deinit(fc_instance);
        return status;
    }

    status = fc_dma_capture_after_trigger(&dma_cfg);

    fc_capture_clear(&capture);
    capture.isr_status = fc_wd_state.isr_status;
    capture.log_status = fc_wd_state.log_status;
    capture.status_snapshot = fc_wd_state.status_snapshot;
    capture.callback_count = fc_wd_state.callback_count;
    capture.callback_status = fc_wd_state.callback_status;
    capture.log_count = fc_wd_state.log_count;
    capture.log_id = fc_wd_state.log_id;

    result_status = fc_validate_dma_trigger_result(&dma_cfg, &capture);
    if ((status == FC_OK) && (result_status != FC_OK)) {
        status = result_status;
    }

    if (status == FC_OK) {
        LOG_INFO(LOG_MOD_FC, "FC Watchdog DMA trigger PASS\r\n");
    }

    fc_wd_clear_phase();
    fc_dma_cleanup(dma_cfg.req_id);
    (void)fc_deinit(fc_instance);
    return status;
}

/**
 * \brief Run watchdog reset validation with FC reset routing armed.
 *
 * \return FC_OK after reboot validation, otherwise an FC error code.
 */
fc_status_en fc_run_wd_reset_validation(void)
{
    fc_status_en status;

    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    LOG_INFO(LOG_MOD_FC, "FC Watchdog Reset validation\r\n");
    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    LOG_INFO(LOG_MOD_FC,
             "FC Watchdog setup: fault_id=%u intr_id=%u reset_id=%u route_reset=1 capture_delay=%u\r\n",
             (unsigned int)CONFIG_APP_FC_WD_RST_FAULT_ID,
             (unsigned int)CONFIG_APP_FC_WD_INTERRUPT_ID,
             (unsigned int)CONFIG_APP_FC_WD_RESET_ID,
             (unsigned int)CONFIG_APP_FC_WD_CAPTURE_DELAY_LOOPS);
    status = fc_wd_configure(true);
    if (status != FC_OK) {
        (void)fc_deinit(fc_instance);
        return status;
    }

    status = fc_wd_arm_and_wait(CONFIG_APP_FC_WD_PHASE_RESET_ARMED);
    if (status != FC_OK) {
        return status;
    }
    LOG_ERROR(LOG_MOD_FC,
               "FC Watchdog Reset validation completed without FC reset\r\n");
    return FC_ERROR;
}

/**
 * \brief Run PPC interrupt validation.
 *
 * \return FC_OK when PPC interrupt and log capture are observed.
 */
fc_status_en fc_run_ppc_interrupt_validation(void)
{
    fc_status_en status;

    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    LOG_INFO(LOG_MOD_FC, "FC PPC ISR validation\r\n");
    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    fc_capture_clear(&fc_ppc_ctx.capture);

    status = fc_ppc_configure();
    if (status != FC_OK) {
        (void)fc_deinit(fc_instance);
        return status;
    }

    fc_ppc_save_and_arm();
    LOG_INFO(LOG_MOD_FC,
             "Triggering PPC violation by reading 0x%08x after making PPC0 bit %u privileged-only\r\n",
             (unsigned int)CONFIG_APP_FC_PPC_TARGET_ADDR,
             (unsigned int)CONFIG_APP_FC_PPC_TARGET_BIT);
    fc_platform_ppc_trigger_read((uintptr_t)CONFIG_APP_FC_PPC_TARGET_ADDR);
    fc_ppc_wait_for_fault_propagation();
    fc_ppc_capture_result();
    fc_ppc_restore();

    status = fc_validate_capture("PPC", &fc_ppc_ctx.capture,
                                 (1u << CONFIG_APP_FC_PPC_INTERRUPT_ID));
    if (status == FC_OK) {
        LOG_INFO(LOG_MOD_FC, "FC PPC ISR PASS\r\n");
    }
    (void)fc_deinit(fc_instance);
    return status;
}

/**
 * \brief Run PPC DMA-trigger validation.
 *
 * \return FC_OK when PPC fault log capture is observed for the trigger route.
 */
fc_status_en fc_run_ppc_dma_trigger_validation(void)
{
    const fc_dma_trigger_config_t dma_cfg = {
        .name = "PPC",
        .fault_id = (uint8_t)CONFIG_APP_FC_PPC_DMA_TRIGGER_FAULT_ID,
        .intr_id = (uint8_t)CONFIG_APP_FC_PPC_INTERRUPT_ID,
        .trig_id = (uint8_t)CONFIG_APP_FC_PPC_DMA_TRIGGER_ID,
        .seed = 0x01u,
        .transfer_bytes = (uint32_t)CONFIG_APP_FC_PPC_DMA_TRANSFER_BYTES,
        .pulse_width = (uint16_t)CONFIG_APP_FC_PPC_DMA_TRIGGER_PULSE_WIDTH,
        .req_id = (uint32_t)CONFIG_APP_FC_PPC_DMA_TRIGGER_REQ_ID,
        .timeout_loops = (uint32_t)CONFIG_APP_FC_PPC_DMA_TIMEOUT_LOOPS,
        .expected_log_id = (uint32_t)CONFIG_APP_FC_PPC_DMA_TRIGGER_FAULT_ID + 1u,
        .route_all_faults = false,
        .dest_uart_fifo = true
    };
    fc_status_en status;
    fc_status_en result_status;

    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    LOG_INFO(LOG_MOD_FC, "FC PPC DMA trigger validation\r\n");
    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    fc_capture_clear(&fc_ppc_ctx.capture);

    status = fc_ppc_configure_dma_trigger();
    if (status != FC_OK) {
        (void)fc_deinit(fc_instance);
        return status;
    }

    fc_ppc_save_and_arm();
    LOG_INFO(LOG_MOD_FC,
             "Triggering PPC violation by reading 0x%08x with FC trigger output %u armed; UART TX DMA request %u runs after capture\r\n",
             (unsigned int)CONFIG_APP_FC_PPC_TARGET_ADDR,
             (unsigned int)CONFIG_APP_FC_PPC_DMA_TRIGGER_ID,
             (unsigned int)CONFIG_APP_FC_PPC_DMA_TRIGGER_REQ_ID);
    fc_platform_ppc_trigger_read((uintptr_t)CONFIG_APP_FC_PPC_TARGET_ADDR);
    fc_ppc_wait_for_fault_propagation();
    fc_ppc_capture_result();

    fc_platform_uart0_dma_save_and_enable(&fc_ppc_ctx.uart_dma_state);
    status = fc_dma_arm_trigger_transfer(&dma_cfg);
    if (status != FC_OK) {
        fc_platform_uart0_dma_restore(&fc_ppc_ctx.uart_dma_state);
        fc_ppc_restore();
        fc_dma_cleanup(dma_cfg.req_id);
        (void)fc_deinit(fc_instance);
        return status;
    }

    status = fc_dma_capture_after_trigger(&dma_cfg);
    fc_platform_uart0_dma_restore(&fc_ppc_ctx.uart_dma_state);
    fc_ppc_restore();

    result_status = fc_validate_dma_trigger_result(&dma_cfg, &fc_ppc_ctx.capture);
    if ((status == FC_OK) && (result_status != FC_OK)) {
        status = result_status;
    }
    if (status == FC_OK) {
        LOG_INFO(LOG_MOD_FC, "FC PPC DMA trigger PASS\r\n");
    }
    fc_dma_cleanup(dma_cfg.req_id);
    (void)fc_deinit(fc_instance);
    return status;
}

/**
 * \brief Run PPC reset validation.
 *
 * \return FC_ERROR if execution continues without the expected reset.
 */
fc_status_en fc_run_ppc_reset_validation(void)
{
    fc_status_en status;

    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    LOG_INFO(LOG_MOD_FC, "FC PPC Reset validation\r\n");
    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    fc_capture_clear(&fc_ppc_ctx.capture);

    status = fc_ppc_configure_reset();
    if (status != FC_OK) {
        (void)fc_deinit(fc_instance);
        return status;
    }

    fc_ppc_save_and_arm();
    fc_reset_arm(CONFIG_APP_FC_RESET_PHASE_PPC_ARMED);
    LOG_INFO(LOG_MOD_FC,
             "Triggering PPC violation by reading 0x%08x with FC reset route armed\r\n",
             (unsigned int)CONFIG_APP_FC_PPC_TARGET_ADDR);
    fc_platform_ppc_trigger_read((uintptr_t)CONFIG_APP_FC_PPC_TARGET_ADDR);
    fc_ppc_wait_for_fault_propagation();

    LOG_ERROR(LOG_MOD_FC,
              "PPC violation completed without FC reset\r\n");
    fc_reset_clear_phase();
    fc_ppc_restore();
    (void)fc_deinit(fc_instance);
    return FC_ERROR;
}

/**
 * \brief Run PPC interrupt, DMA-trigger, and reset validation.
 *
 * \return FC_OK when the complete PPC validation sequence passes.
 */
fc_status_en fc_run_ppc_validation(void)
{
    fc_status_en status;

    status = fc_run_ppc_interrupt_validation();
    if (status != FC_OK) {
        return status;
    }

    status = fc_run_ppc_dma_trigger_validation();
    if (status != FC_OK) {
        return status;
    }

    return fc_run_ppc_reset_validation();
}

/**
 * \brief Run system-fault interrupt validation.
 *
 * \return FC_OK when exception, interrupt, and log capture are observed.
 */
fc_status_en fc_run_sys_exception_interrupt_validation(void)
{
    fc_status_en status;

    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    LOG_INFO(LOG_MOD_FC, "FC System fault ISR validation\r\n");
    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    fc_sys_exception_clear_result();

    status = fc_sys_exception_configure();
    if (status != FC_OK) {
        (void)fc_deinit(fc_instance);
        return status;
    }

    fc_sys_exception_save_and_arm();
    LOG_INFO(LOG_MOD_FC,
             "Triggering recoverable CM52 UsageFault via UDF instruction\r\n");
    fc_trigger_usagefault_udf();
    fc_sys_exception_wait_for_fault_propagation();
    fc_sys_exception_capture_result();
    fc_sys_exception_restore();

    status = fc_sys_exception_validate_result();
    if (status == FC_OK) {
        LOG_INFO(LOG_MOD_FC, "FC System fault ISR PASS\r\n");
    }
    (void)fc_deinit(fc_instance);
    return status;
}

/**
 * \brief Run system-fault DMA-trigger validation.
 *
 * \return FC_OK when exception, trigger, and DMA result are observed.
 */
fc_status_en fc_run_sys_exception_dma_trigger_validation(void)
{
    const fc_dma_trigger_config_t dma_cfg = {
        .name = "System fault",
        .fault_id = (uint8_t)CONFIG_APP_FC_SYS_EXCEPTION_FAULT_ID,
        .intr_id = (uint8_t)CONFIG_APP_FC_SYS_EXCEPTION_INTERRUPT_ID,
        .trig_id = (uint8_t)CONFIG_APP_FC_SYS_EXCEPTION_DMA_TRIGGER_ID,
        .seed = 0x3Cu,
        .transfer_bytes = (uint32_t)CONFIG_APP_FC_SYS_EXCEPTION_DMA_TRANSFER_BYTES,
        .pulse_width = (uint16_t)CONFIG_APP_FC_SYS_EXCEPTION_DMA_TRIGGER_PULSE_WIDTH,
        .req_id = (uint32_t)CONFIG_APP_FC_SYS_EXCEPTION_DMA_TRIGGER_REQ_ID,
        .timeout_loops = (uint32_t)CONFIG_APP_FC_DMA_TIMEOUT_LOOPS,
        .expected_log_id = (uint32_t)CONFIG_APP_FC_SYS_EXCEPTION_DMA_EXPECTED_LOG_ID,
        .route_all_faults = true
    };
    fc_status_en status;
    fc_status_en result_status;

    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    LOG_INFO(LOG_MOD_FC, "FC System fault DMA trigger validation\r\n");
    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    fc_sys_exception_clear_result();

    status = fc_sys_exception_configure_dma_trigger();
    if (status != FC_OK) {
        (void)fc_deinit(fc_instance);
        return status;
    }

    status = fc_dma_arm_trigger_transfer(&dma_cfg);
    if (status != FC_OK) {
        fc_dma_cleanup(dma_cfg.req_id);
        (void)fc_deinit(fc_instance);
        return status;
    }

    fc_sys_exception_save_and_arm();
    LOG_INFO(LOG_MOD_FC,
             "Triggering recoverable CM52 UsageFault with FC trigger output %u armed for DMA request %u\r\n",
             (unsigned int)dma_cfg.trig_id,
             (unsigned int)dma_cfg.req_id);
    fc_trigger_usagefault_udf();
    fc_sys_exception_wait_for_fault_propagation();
    fc_sys_exception_capture_result();
    status = fc_dma_capture_after_trigger(&dma_cfg);
    fc_sys_exception_restore();

    result_status = fc_validate_dma_trigger_result(&dma_cfg, &fc_sys_exception_ctx.capture);
    if ((status == FC_OK) && (result_status != FC_OK)) {
        status = result_status;
    }

    if (status == FC_OK) {
        LOG_INFO(LOG_MOD_FC, "FC System fault DMA trigger PASS\r\n");
    }

    fc_dma_cleanup(dma_cfg.req_id);
    (void)fc_deinit(fc_instance);
    return status;
}

/**
 * \brief Run system-fault reset validation.
 *
 * \return FC_ERROR if execution continues without the expected reset.
 */
fc_status_en fc_run_sys_exception_reset_validation(void)
{
    fc_status_en status;

    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    LOG_INFO(LOG_MOD_FC, "FC System fault Reset validation\r\n");
    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    fc_sys_exception_clear_result();

    status = fc_sys_exception_configure_reset();
    if (status != FC_OK) {
        (void)fc_deinit(fc_instance);
        return status;
    }

    fc_sys_exception_save_and_arm();
    fc_reset_arm(CONFIG_APP_FC_RESET_PHASE_SYS_ARMED);
    LOG_INFO(LOG_MOD_FC,
             "Triggering recoverable CM52 UsageFault with FC reset route armed\r\n");
    fc_trigger_usagefault_udf();
    fc_sys_exception_wait_for_fault_propagation();

    LOG_ERROR(LOG_MOD_FC,
              "System exception completed without FC reset\r\n");
    fc_reset_clear_phase();
    fc_sys_exception_restore();
    (void)fc_deinit(fc_instance);
    return FC_ERROR;
}

/**
 * \brief Run system-fault interrupt, DMA-trigger, and reset validation.
 *
 * \return FC_OK when the complete system-fault validation sequence passes.
 */
fc_status_en fc_run_sys_exception_validation(void)
{
    fc_status_en status;

    status = fc_run_sys_exception_interrupt_validation();
    if (status != FC_OK) {
        return status;
    }

    status = fc_run_sys_exception_dma_trigger_validation();
    if (status != FC_OK) {
        return status;
    }

    return fc_run_sys_exception_reset_validation();
}

/**
 * \brief Validate watchdog reset route after reboot.
 *
 * \return FC_OK.
 */
static fc_status_en fc_wd_validate_reset_route_only(void)
{
    LOG_INFO(LOG_MOD_FC,
             "FC Watchdog Reset PASS: reboot observed while fault_id=%u reset_id=%u route remained armed (phase=%lu)\r\n",
             (unsigned int)CONFIG_APP_FC_WD_RST_FAULT_ID,
             (unsigned int)CONFIG_APP_FC_WD_RESET_ID,
             (unsigned long)fc_wd_state.phase);
    fc_wd_clear_phase();
    return FC_OK;
}

/**
 * \brief Start the FC sample app task body.
 *
 * \param arg Unused task argument.
 */
void fc_sample_app_main(void *arg)
{
    fc_status_en status = FC_OK;

    (void)arg;

    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");
    LOG_INFO(LOG_MOD_FC, "FC validation: %s\r\n", fc_test_name());
    LOG_INFO(LOG_MOD_FC, FC_LOG_SEPARATOR "\r\n");

    if (fc_wd_state.magic == CONFIG_APP_FC_WD_VALIDATION_MAGIC) {
        if (fc_wd_state.phase == CONFIG_APP_FC_WD_PHASE_INTR_DONE) {
            status = fc_wd_validate_interrupt_capture("watchdog interrupt");
#if CONFIG_APP_FC_TEST_CASE_WD
            if (status == FC_OK) {
                LOG_INFO(LOG_MOD_FC, "FC Watchdog ISR PASS\r\n");
                status = fc_run_wd_dma_trigger_validation();
            }
            if (status == FC_OK) {
                status = fc_run_wd_reset_validation();
            }
#endif
        } else if (fc_wd_state.phase == CONFIG_APP_FC_WD_PHASE_DMA_DONE) {
            LOG_ERROR(LOG_MOD_FC,
                      "Watchdog DMA validation resumed without task-side DMA capture\r\n");
            fc_wd_clear_phase();
            status = FC_ERROR;
        } else if (fc_wd_state.phase == CONFIG_APP_FC_WD_PHASE_RESET_ARMED) {
            status = fc_wd_validate_reset_route_only();
        } else {
            LOG_ERROR(LOG_MOD_FC,
                      "System reset occurred before FC watchdog hook completed, phase=%lu\r\n",
                      (unsigned long)fc_wd_state.phase);
            fc_wd_clear_phase();
            status = FC_ERROR;
        }
    } else if (fc_reset_state.magic == CONFIG_APP_FC_RESET_VALIDATION_MAGIC) {
        if (fc_reset_state.phase == CONFIG_APP_FC_RESET_PHASE_PPC_ARMED) {
            status = fc_validate_reset_route_only("PPC", CONFIG_APP_FC_RESET_PHASE_PPC_ARMED);
        } else if (fc_reset_state.phase == CONFIG_APP_FC_RESET_PHASE_SYS_ARMED) {
            status = fc_validate_reset_route_only("System fault",
                                                  CONFIG_APP_FC_RESET_PHASE_SYS_ARMED);
        } else {
            LOG_ERROR(LOG_MOD_FC,
                      "System reset occurred with unknown FC reset phase=%lu\r\n",
                      (unsigned long)fc_reset_state.phase);
            fc_reset_clear_phase();
            status = FC_ERROR;
        }
    } else {
#if CONFIG_APP_FC_TEST_CASE_WD
        status = fc_run_wd_interrupt_validation();
        if (status == FC_OK) {
            status = fc_run_wd_dma_trigger_validation();
        }
        if (status == FC_OK) {
            status = fc_run_wd_reset_validation();
        }
#elif CONFIG_APP_FC_TEST_CASE_PPC
        status = fc_run_ppc_validation();
#elif CONFIG_APP_FC_TEST_CASE_SYS_EXCEPTION
        status = fc_run_sys_exception_validation();
#else
        status = fc_run_wd_interrupt_validation();
#endif
    }

    if (status == FC_OK) {
        LOG_INFO(LOG_MOD_FC, "FC validation PASS\r\n");
    } else {
        LOG_ERROR(LOG_MOD_FC, "FC validation FAIL: status=%d\r\n",
                  status);
    }

    vTaskDelete(NULL);
}
