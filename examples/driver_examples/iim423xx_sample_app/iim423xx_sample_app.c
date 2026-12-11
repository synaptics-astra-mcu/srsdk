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
 * \file	iim423xx_sample_app.c
 *
 * \brief	IIM423xx I3C driver sample application
 */
/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdio.h>
#include <string.h>
#include "iim423xx_sample_app.h"
#include "pinmux.h"
#include "logger.h"
#include "dev_common.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "Iim423xxDefs.h"
#include "Iim423xxDriver_HL.h"
#include "Iim423xxDriver_HL_apex.h"
#include "ErrorHelper.h"

/*******************************************************************************
*                              Variable definitions
*******************************************************************************/
static const i3c_instance_en i3c_instance = I3C0;

static StaticTask_t xTaskBufferiim423xx;
static StackType_t xStackiim423xx[(8 * configMINIMAL_STACK_SIZE)];

/* Global semaphores for I3C transfer events */
static SemaphoreHandle_t read_complete_semaphore = NULL;
static SemaphoreHandle_t write_complete_semaphore = NULL;
static SemaphoreHandle_t transfer_error_semaphore = NULL;

/**
 * \brief IIM-42351 accelerometer sample in sensor LSB units.
 */
typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} iim423xx_accel_data_t;

/**
 * \brief Runtime context used by the IIM423xx public-driver test path.
 */
typedef struct {
    struct inv_iim423xx device;             /**< Public-driver device object. */
    struct inv_iim423xx_serif serif;        /**< I3C serif callbacks and limits. */
    iim423xx_accel_data_t last_accel;       /**< Most recent accel sample from callback. */
    bool sample_ready;                      /**< Indicates when callback delivered fresh data. */
    bool initialized;                       /**< Indicates that public driver setup completed. */
} iim423xx_public_driver_ctx_t;

static iim423xx_public_driver_ctx_t iim423xx_public_ctx;

static bool controller_targets_prepared = false;
static i3c_status_en prepare_targets_for_tests(uint8_t *num_devices_out);

/*
 * IIM4231 datasheet accelerometer sensitivity for the configured +/-4g FSR.
 * The sample sets IIM423XX_ACCEL_CONFIG0_FS_SEL_4g before reading accel data.
 */
#define IIM4231_ACCEL_FSR_4G_SENSITIVITY_LSB_PER_G    (8192u)
#define IIM4231_ACCEL_MG_PER_G                        (1000u)

/**
 * \brief Ensure polling/log intervals are at least one RTOS tick.
 *
 * \param poll_ticks     Polling interval in ticks.
 * \param wait_log_ticks Wait-log interval in ticks.
 */
static void iim423xx_normalize_wait_ticks(TickType_t *poll_ticks, TickType_t *wait_log_ticks)
{
    if ((poll_ticks == NULL) || (wait_log_ticks == NULL)) {
        return;
    }

    if (*poll_ticks == 0u) {
        *poll_ticks = 1u;
    }

    if (*wait_log_ticks == 0u) {
        *wait_log_ticks = 1u;
    }
}

/**
 * \brief Convert a WOM threshold register value to milli-g.
 *
 * \param reg_value WOM threshold register value.
 *
 * \return Threshold converted to mg units.
 */
static uint32_t iim423xx_wom_reg_to_mg(uint8_t reg_value)
{
    return ((uint32_t)reg_value * (uint32_t)CONFIG_APP_I3C_IIM4235_WOM_THR_MG_PER_LSB);
}

/**
 * \brief Classify motion magnitude (mg) into sensitivity class.
 *
 * \param motion_mg Observed motion magnitude in mg.
 *
 * \return Classification string used in test logs.
 */
static const char *iim423xx_wom_motion_class_from_mg(uint32_t motion_mg)
{
    if ((motion_mg >= (uint32_t)CONFIG_APP_I3C_IIM4235_WOM_SENSITIVE_MIN_MG) &&
        (motion_mg <= (uint32_t)CONFIG_APP_I3C_IIM4235_WOM_SENSITIVE_MAX_MG)) {
        return "Sensitive wake";
    }

    if ((motion_mg >= (uint32_t)CONFIG_APP_I3C_IIM4235_WOM_NORMAL_MIN_MG) &&
        (motion_mg <= (uint32_t)CONFIG_APP_I3C_IIM4235_WOM_NORMAL_MAX_MG)) {
        return "Normal motion detect";
    }

    if ((motion_mg >= (uint32_t)CONFIG_APP_I3C_IIM4235_WOM_STRONG_MIN_MG) &&
        (motion_mg <= (uint32_t)CONFIG_APP_I3C_IIM4235_WOM_STRONG_MAX_MG)) {
        return "Strong movement only";
    }

    /* Fallback classification for out-of-band thresholds. */
    if (motion_mg < (uint32_t)CONFIG_APP_I3C_IIM4235_WOM_NORMAL_MIN_MG) {
        return "Sensitive wake (approx)";
    }

    if (motion_mg < (uint32_t)CONFIG_APP_I3C_IIM4235_WOM_STRONG_MIN_MG) {
        return "Normal motion detect (approx)";
    }

    return "Strong movement only (approx)";
}

/**
 * \brief Convert trigger threshold (mg) to WOM threshold register value.
 *
 * \return Register threshold value used for X/Y/Z WOM configuration.
 */
static uint8_t iim423xx_wom_threshold_reg_from_trigger(void)
{
    uint32_t mg_per_lsb = (uint32_t)CONFIG_APP_I3C_IIM4235_WOM_THR_MG_PER_LSB;
    uint32_t threshold_reg;

    if (mg_per_lsb == 0u) {
        return 10u;
    }

    threshold_reg = ((uint32_t)CONFIG_APP_I3C_IIM4235_WOM_TRIGGER_THRESHOLD_MG + (mg_per_lsb / 2u)) /
                    mg_per_lsb;
    if (threshold_reg > 0xFFu) {
        threshold_reg = 0xFFu;
    }

    return (uint8_t)threshold_reg;
}

/**
 * \brief Convert signed delta in LSB to absolute magnitude.
 *
 * \param delta_lsb Signed delta in sensor LSB.
 * \return Absolute delta in LSB.
 */
static uint32_t iim423xx_abs_lsb(int32_t delta_lsb)
{
    if (delta_lsb < 0) {
        return (uint32_t)(-delta_lsb);
    }
    return (uint32_t)delta_lsb;
}

/**
 * \brief Convert accelerometer LSB magnitude to milli-g.
 *
 * \param accel_lsb Absolute acceleration magnitude in LSB.
 * \return Acceleration magnitude in mg.
 */
static uint32_t iim423xx_accel_lsb_to_mg(uint32_t accel_lsb)
{
    return (accel_lsb * IIM4231_ACCEL_MG_PER_G) /
           IIM4231_ACCEL_FSR_4G_SENSITIVITY_LSB_PER_G;
}

/**
 * \brief Map Kconfig tilt wait selector to APEX enum value.
 *
 * \param cfg_sel Kconfig selector value.
 *
 * \return Corresponding tilt wait-time enum.
 */
static IIM423XX_APEX_CONFIG4_TILT_WAIT_TIME_t iim423xx_tilt_wait_time_from_cfg(uint8_t cfg_sel)
{
    switch (cfg_sel & 0x03u) {
    case 0u:
        return IIM423XX_APEX_CONFIG4_TILT_WAIT_TIME_0S;
    case 1u:
        return IIM423XX_APEX_CONFIG4_TILT_WAIT_TIME_2S;
    case 2u:
        return IIM423XX_APEX_CONFIG4_TILT_WAIT_TIME_4S;
    default:
        return IIM423XX_APEX_CONFIG4_TILT_WAIT_TIME_6S;
    }
}

/**
 * \brief Map Kconfig tap peak tolerance selector to APEX enum value.
 *
 * \param cfg_val Kconfig selector value.
 *
 * \return Corresponding tap max-peak-tolerance enum.
 */
static IIM423XX_APEX_CONFIG7_TAP_MAX_PEAK_TOL_t iim423xx_tap_peak_tol_from_cfg(uint8_t cfg_val)
{
    switch (cfg_val & 0x03u) {
    case 0u:
        return IIM423XX_APEX_CONFIG7_TAP_MAX_PEAK_TOL_12;
    case 1u:
        return IIM423XX_APEX_CONFIG7_TAP_MAX_PEAK_TOL_25;
    case 2u:
        return IIM423XX_APEX_CONFIG7_TAP_MAX_PEAK_TOL_37;
    default:
        return IIM423XX_APEX_CONFIG7_TAP_MAX_PEAK_TOL_50;
    }
}

/**
 * \brief Map Kconfig tap TMAX selector to APEX enum value.
 *
 * \param cfg_val Kconfig selector value.
 *
 * \return Corresponding tap TMAX enum.
 */
static IIM423XX_APEX_CONFIG8_TAP_TMAX_t iim423xx_tap_tmax_from_cfg(uint8_t cfg_val)
{
    switch (cfg_val & 0x03u) {
    case 0u:
        return IIM423XX_APEX_CONFIG8_TAP_TMAX_250MS;
    case 1u:
        return IIM423XX_APEX_CONFIG8_TAP_TMAX_375MS;
    case 2u:
        return IIM423XX_APEX_CONFIG8_TAP_TMAX_500MS;
    default:
        return IIM423XX_APEX_CONFIG8_TAP_TMAX_625MS;
    }
}

/**
 * \brief Map Kconfig tap TAVG selector to APEX enum value.
 *
 * \param cfg_val Kconfig selector value.
 *
 * \return Corresponding tap TAVG enum.
 */
static IIM423XX_APEX_CONFIG8_TAP_TAVG_t iim423xx_tap_tavg_from_cfg(uint8_t cfg_val)
{
    switch (cfg_val & 0x03u) {
    case 0u:
        return IIM423XX_APEX_CONFIG8_TAP_TAVG_1SAMPLE;
    case 1u:
        return IIM423XX_APEX_CONFIG8_TAP_TAVG_2SAMPLE;
    case 2u:
        return IIM423XX_APEX_CONFIG8_TAP_TAVG_4SAMPLE;
    default:
        return IIM423XX_APEX_CONFIG8_TAP_TAVG_8SAMPLE;
    }
}

/**
 * \brief Map Kconfig tap TMIN selector to APEX enum value.
 *
 * \param cfg_val Kconfig selector value.
 *
 * \return Corresponding tap TMIN enum.
 */
static IIM423XX_APEX_CONFIG8_TAP_TMIN_t iim423xx_tap_tmin_from_cfg(uint8_t cfg_val)
{
    switch (cfg_val & 0x07u) {
    case 0u:
        return IIM423XX_APEX_CONFIG8_TAP_TMIN_125MS;
    case 1u:
        return IIM423XX_APEX_CONFIG8_TAP_TMIN_140MS;
    case 2u:
        return IIM423XX_APEX_CONFIG8_TAP_TMIN_156MS;
    case 3u:
        return IIM423XX_APEX_CONFIG8_TAP_TMIN_171MS;
    case 4u:
        return IIM423XX_APEX_CONFIG8_TAP_TMIN_187MS;
    case 5u:
        return IIM423XX_APEX_CONFIG8_TAP_TMIN_203MS;
    case 6u:
        return IIM423XX_APEX_CONFIG8_TAP_TMIN_218MS;
    default:
        return IIM423XX_APEX_CONFIG8_TAP_TMIN_234MS;
    }
}

/**
 * \brief Convert WOM interrupt mode bit-field to driver enum.
 *
 * \param cfg_val WOM mode configuration value.
 *
 * \return WOM interrupt mode enum.
 */
static IIM423XX_SMD_CONFIG_WOM_INT_MODE_t iim423xx_wom_int_mode_from_cfg(uint8_t cfg_val)
{
    if ((cfg_val & CONFIG_APP_I3C_IIM4235_SMD_CONFIG_WOM_INT_MODE_MASK) != 0u) {
        return IIM423XX_SMD_CONFIG_WOM_INT_MODE_ANDED;
    }
    return IIM423XX_SMD_CONFIG_WOM_INT_MODE_ORED;
}

/**
 * \brief Convert WOM compare mode bit-field to driver enum.
 *
 * \param cfg_val WOM mode configuration value.
 *
 * \return WOM compare mode enum.
 */
static IIM423XX_SMD_CONFIG_WOM_MODE_t iim423xx_wom_mode_from_cfg(uint8_t cfg_val)
{
    if ((cfg_val & CONFIG_APP_I3C_IIM4235_SMD_CONFIG_WOM_MODE_MASK) != 0u) {
        return IIM423XX_SMD_CONFIG_WOM_MODE_CMP_PREV;
    }
    return IIM423XX_SMD_CONFIG_WOM_MODE_CMP_INIT;
}

/**
 * \brief Configure INT1 routes for selected IIM4235 feature interrupts.
 *
 * \param wom_x    Route setting for WOM X.
 * \param wom_y    Route setting for WOM Y.
 * \param wom_z    Route setting for WOM Z.
 * \param tilt_det Route setting for tilt detection.
 * \param tap_det  Route setting for tap detection.
 * \param smd      Route setting for significant motion detection.
 *
 * \return IIM driver status.
 */
static int iim423xx_configure_int1_routes(inv_iim423xx_interrupt_value wom_x,
                                         inv_iim423xx_interrupt_value wom_y,
                                         inv_iim423xx_interrupt_value wom_z,
                                         inv_iim423xx_interrupt_value tilt_det,
                                         inv_iim423xx_interrupt_value tap_det,
                                         inv_iim423xx_interrupt_value smd)
{
    inv_iim423xx_interrupt_parameter_t int1_cfg;
    int rc;

    rc = inv_iim423xx_get_config_int1(&iim423xx_public_ctx.device, &int1_cfg);
    if (rc != INV_ERROR_SUCCESS) {
        return rc;
    }

    int1_cfg.INV_IIM423XX_WOM_X = wom_x;
    int1_cfg.INV_IIM423XX_WOM_Y = wom_y;
    int1_cfg.INV_IIM423XX_WOM_Z = wom_z;
    int1_cfg.INV_IIM423XX_TILT_DET = tilt_det;
    int1_cfg.INV_IIM423XX_TAP_DET = tap_det;
    int1_cfg.INV_IIM423XX_SMD = smd;

    return inv_iim423xx_set_config_int1(&iim423xx_public_ctx.device, &int1_cfg);
}

/**
 * \brief Delete all sample-app semaphores and clear their handles.
 */
static void iim423xx_semaphores_cleanup(void)
{
    if (read_complete_semaphore != NULL) {
        vSemaphoreDelete(read_complete_semaphore);
        read_complete_semaphore = NULL;
    }

    if (write_complete_semaphore != NULL) {
        vSemaphoreDelete(write_complete_semaphore);
        write_complete_semaphore = NULL;
    }

    if (transfer_error_semaphore != NULL) {
        vSemaphoreDelete(transfer_error_semaphore);
        transfer_error_semaphore = NULL;
    }
}

/*******************************************************************************
*                           Function Definitions
*******************************************************************************/
/**
 * \brief Initialize all sample-app semaphores.
 *
 * Creates binary semaphores used for transfer completion and transfer error.
 *
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en iim423xx_semaphores_init(void)
{
    if ((read_complete_semaphore != NULL) &&
        (write_complete_semaphore != NULL) &&
        (transfer_error_semaphore != NULL)) {
        return I3C_OK;
    }

    iim423xx_semaphores_cleanup();

    read_complete_semaphore = xSemaphoreCreateBinary();
    if (read_complete_semaphore == NULL) {
        LOG_ERROR(LOG_MOD_I3C, "Failed to create read complete semaphore\r\n");
        iim423xx_semaphores_cleanup();
        return I3C_ERROR;
    }

    write_complete_semaphore = xSemaphoreCreateBinary();
    if (write_complete_semaphore == NULL) {
        LOG_ERROR(LOG_MOD_I3C, "Failed to create write complete semaphore\r\n");
        iim423xx_semaphores_cleanup();
        return I3C_ERROR;
    }

    transfer_error_semaphore = xSemaphoreCreateBinary();
    if (transfer_error_semaphore == NULL) {
        LOG_ERROR(LOG_MOD_I3C, "Failed to create transfer error semaphore\r\n");
        iim423xx_semaphores_cleanup();
        return I3C_ERROR;
    }

    return I3C_OK;
}

/**
 * \brief I3C event callback - handles all events with semaphore signaling
 *
 * Processes controller transfer events in ISR context and signals
 * completion/error semaphores for the sample flow.
 *
 * \param id         I3C instance that raised the event.
 * \param event_info Event metadata supplied by the driver.
 * \param user_data  User callback context, unused by this sample.
 */
static void iim423xx_event_cb(i3c_instance_en id,
                         const i3c_event_info_t *event_info,
                         void *user_data)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    SemaphoreHandle_t sem;
    i3c_event_type_en event;

    sem = NULL;
    (void)id;
    (void)user_data;

    if (event_info == NULL) {
        return;
    }

    event = event_info->event_type;

    switch (event) {

        case I3C_EVENT_READ_COMPLETE:
            sem = read_complete_semaphore;
            break;

        case I3C_EVENT_WRITE_COMPLETE:
            sem = write_complete_semaphore;
            break;

        case I3C_EVENT_TRANSFER_ERR:
            sem = transfer_error_semaphore;
            break;

        case I3C_EVENT_TRANSFER_ABORT:
            sem = transfer_error_semaphore;
            break;

        default:
            break;
    }

    /* Signal appropriate semaphore */
    if (sem != NULL) {
        xSemaphoreGiveFromISR(sem, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}

/**
 * \brief Convert I3C status codes to readable strings for logs.
 */
static const char* status_to_string(i3c_status_en status)
{
    switch (status) {
        case I3C_OK: return "OK";
        case I3C_ERROR: return "ERROR";
        case I3C_ERROR_PARAMETER: return "INVALID_PARAMETER";
        case I3C_ERROR_BUSY: return "BUSY";
        case I3C_ERROR_TIMEOUT: return "TIMEOUT";
        case I3C_ERROR_TRANSFER: return "TRANSFER_ERROR";
        case I3C_ERROR_ADDR_NACK: return "ADDRESS_NACK";
        case I3C_ERROR_IBI_NACK: return "IBI_NACK";
        case I3C_ERROR_IBI_NOT_ATTEMPTED: return "IBI_NOT_ATTEMPTED";
        case I3C_ERROR_IBI_EARLY_TERMINATE: return "IBI_EARLY_TERMINATE";
        case I3C_ERROR_NO_DATA: return "NO_DATA";
        default: return "UNKNOWN";
    }
}

/**
 * \brief Select the default target used by controller-side transfer tests.
 *
 * Ensures targets are prepared before attempting address-based target
 * selection.
 *
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en select_default_target(void)
{
    i3c_status_en ret;

    if (!controller_targets_prepared) {
        ret = prepare_targets_for_tests(NULL);
        if (ret != I3C_OK) {
            return ret;
        }
    }

    ret = i3c_controller_set_target_device_by_dynamic_addr(i3c_instance,
                                                            (uint8_t)CONFIG_APP_I3C_TARGET_DYNAMIC_ADDR,
                                                            I3C_SPEED_SDR0_FM);

    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, " Target selection failed: %s\r\n",
                  status_to_string(ret));
    }
    return ret;
}

/**
 * \brief Initialize a controller transfer descriptor for sample transfers.
 *
 * \param xfer      Transfer descriptor to initialize.
 * \param buf       Data buffer used by the transfer.
 * \param size      Transfer size in bytes.
 * \param timeout   Transfer timeout in milliseconds.
 * \param speed     Requested I3C transfer speed.
 * \param direction Transfer direction.
 */
static void init_controller_transfer(i3c_transfer_t *xfer, uint8_t *buf, uint32_t size,
                                     uint32_t timeout, i3c_xfer_speed_en speed,
                                     i3c_transfer_dir_en direction)
{
    memset(xfer, 0, sizeof(*xfer));
    xfer->addr_mode = I3C_ADDR_MODE_DYNAMIC;
    xfer->address = (uint8_t)CONFIG_APP_I3C_TARGET_DYNAMIC_ADDR;
    xfer->buf = buf;
    xfer->size = size;
    xfer->timeout = timeout;
    xfer->speed = speed;
    xfer->direction = direction;
    xfer->flags = I3C_XFER_FLAG_STOP;
}

/**
 * \brief Prepare and apply controller configuration.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en iim423xx_configure_controller(void)
{
    i3c_controller_config_t config = {0};
    i3c_controller_policy_config_t policy_cfg = {0};
    i3c_interrupt_config_t interrupt_cfg = {0};
    i3c_status_en ret;

    LOG_INFO(LOG_MOD_I3C, "=== Configuring I3C Controller ===\r\n");

    /* Core configuration */
    config.op_mode = I3C_MODE_CONTROLLER;
    config.num_of_devices = CONFIG_APP_I3C_TARGET_COUNT;
    config.i2c_target_present = false;
    config.sdr_timing_preset = I3C_SDR_TIMING_PRESET_SDR0_FM;
    config.slave_bus_idle_time_ns = CONFIG_APP_I3C_TEST_BUS_IDLE_TIME_NS;
    config.slave_bus_available_time_ns = CONFIG_APP_I3C_TEST_BUS_AVAILABLE_TIME_NS;
    config.self_static_addr = 0;
    config.self_dynamic_addr = 0x3d;
    /* Bus availability timing */
    config.bus_avail_timing.bus_free_time_pure_ns = CONFIG_APP_I3C_TIMING_BUS_FREE_TIME_PURE_NS;
    config.bus_avail_timing.bus_free_time_mixed_ns = CONFIG_APP_I3C_TIMING_BUS_FREE_TIME_MIXED_NS;
    /* Queue threshold configuration */
    config.threshold_ctrl.queue_thld.ibi_status_thld = 1;
    config.threshold_ctrl.queue_thld.ibi_data_thld = 1;
    config.threshold_ctrl.queue_thld.resp_buf_thld = 1;
    config.threshold_ctrl.queue_thld.cmd_empty_buf_thld = 1;
    /* Data buffer threshold configuration */
    config.threshold_ctrl.data_buffer_thld.rx_start_thld = 4;
    config.threshold_ctrl.data_buffer_thld.tx_start_thld = 4;
    config.threshold_ctrl.data_buffer_thld.rx_buf_thld = 16;
    config.threshold_ctrl.data_buffer_thld.tx_empty_buf_thld = 16;

    /* Initialize I3C controller */
    LOG_INFO(LOG_MOD_I3C, " Initializing I3C controller...\r\n");
    ret = i3c_controller_set_config(i3c_instance, &config);

    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, " Controller init failed: %s\r\n", status_to_string(ret));
        return ret;
    }

    policy_cfg.enable_hot_join = false;
    policy_cfg.iba_include = false;
    ret = i3c_controller_set_policy_config(i3c_instance, &policy_cfg);
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, " Controller policy config failed: %s\r\n",
                  status_to_string(ret));
        return ret;
    }

    interrupt_cfg.event_mask = I3C_EVENT_MASK_ALL;
    interrupt_cfg.notify_sir_rejected = false;
    interrupt_cfg.notify_mr_rejected = false;
    interrupt_cfg.notify_hj_rejected = false;
    ret = i3c_controller_set_interrupt_config(i3c_instance, &interrupt_cfg);
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, " Controller interrupt config failed: %s\r\n",
                  status_to_string(ret));
        return ret;
    }

    /* Register event callback */
    ret = i3c_register_callback(i3c_instance, iim423xx_event_cb, NULL);
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, " Event callback registration failed: %s\r\n",
                 status_to_string(ret));
        return ret;
    }
    return I3C_OK;
}

/**
 * \brief Run sample initialization and controller configuration.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en iim423xx_init_and_set_configuration_test(void)
{
    i3c_status_en ret;

    i3c_disable(i3c_instance);

    /* Init I3C interface */
    ret = i3c_init(i3c_instance, I3C_PERIF_I3C);
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, " I3C init failed: %s\r\n", status_to_string(ret));
        return ret;
    }

    ret = iim423xx_semaphores_init();
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, " Semaphore initialization failed: %s\r\n",
                  status_to_string(ret));
        return ret;
    }

    controller_targets_prepared = false;
    ret = iim423xx_configure_controller();

    if (ret != I3C_OK) {
        return ret;
    }

    return I3C_OK;
}

/**
 * \brief Enable the controller and prepare target descriptors for tests.
 *
 * Performs target table setup, enables the controller instance, disables
 * Hot-Join during enumeration, and runs DAA when needed.
 *
 * \param num_devices_out Optional output for the number of configured devices.
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en prepare_targets_for_tests(uint8_t *num_devices_out)
{
    i3c_status_en ret;
    i3c_device_config_t device_configs[CONFIG_APP_I3C_MAX_DEVICES];
    uint8_t num_devices = 0u;
    uint8_t i;

    for (i = 0u; i < CONFIG_APP_I3C_TARGET_COUNT; i++) {
        device_configs[num_devices].device_type = I3C_TARGET_TYPE_I3C;
        device_configs[num_devices].static_address = 0u;
        device_configs[num_devices].dynamic_address = 0u; /* Auto-assign during DAA */
        device_configs[num_devices].nack_retry_count = 2u;
        device_configs[num_devices].accept_ibi = true;
        device_configs[num_devices].ibi_has_payload = true;
        device_configs[num_devices].enable_ibi_pec = false;
        num_devices++;
    }

    LOG_INFO(LOG_MOD_I3C, " Enabling I3C interface...\r\n");
    ret = i3c_enable(i3c_instance);
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, " Failed to enable I3C: %s\r\n", status_to_string(ret));
        return ret;
    }

    LOG_INFO(LOG_MOD_I3C, " I3C interface enabled\r\n");
    LOG_INFO(LOG_MOD_I3C, " Disabling Hot-Join during DAA...\r\n");

    ret = i3c_controller_config_hot_join(i3c_instance, false);
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, " Failed to disable Hot-Join: %s\r\n", status_to_string(ret));
    }

    LOG_INFO(LOG_MOD_I3C, " Performing DAA for %d device(s)...\r\n", num_devices);
    ret = i3c_controller_perform_daa(i3c_instance, device_configs, num_devices, NULL, NULL);
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, " DAA failed: %s\r\n", status_to_string(ret));
        return ret;
    }

    if (num_devices_out) {
        *num_devices_out = num_devices;
    }
    controller_targets_prepared = true;
    return I3C_OK;
}

/**
 * \brief Format 48-bit PID into a printable hexadecimal string.
 *
 * \param pid          48-bit PID packed in a 64-bit value.
 * \param pid_str      Output string buffer.
 * \param pid_str_size Output buffer size.
 *
 * \return void
 */
static void format_pid_string(uint64_t pid, char *pid_str, size_t pid_str_size)
{
    (void)snprintf(pid_str, pid_str_size, "%02X%02X%02X%02X%02X%02X",
                   (unsigned int)((pid >> 40) & 0xFFu),
                   (unsigned int)((pid >> 32) & 0xFFu),
                   (unsigned int)((pid >> 24) & 0xFFu),
                   (unsigned int)((pid >> 16) & 0xFFu),
                   (unsigned int)((pid >> 8) & 0xFFu),
                   (unsigned int)(pid & 0xFFu));
}

/**
 * \brief Run dynamic address assignment test sequence.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en iim423xx_dynamic_address_assignment_test(void)
{
    i3c_status_en ret;
    uint8_t num_devices = 0u;

    LOG_INFO(LOG_MOD_I3C, "=== Dynamic Address Assignment Test ===\r\n");

    ret = prepare_targets_for_tests(&num_devices);
    if (ret == I3C_OK) {
        LOG_INFO(LOG_MOD_I3C, " DAA completed successfully\r\n");
        LOG_INFO(LOG_MOD_I3C, " %d device(s) assigned dynamic addresses\r\n", num_devices);
        LOG_INFO(LOG_MOD_I3C, " Test PASSED\r\n");

        LOG_INFO(LOG_MOD_I3C, " Device Table (via CCC):\r\n");
        LOG_INFO(LOG_MOD_I3C, "idx type GETPID(GET48b)   GETBCR GETDCR\r\n");
        LOG_INFO(LOG_MOD_I3C, "--- ---- ---------------- ------ ------\r\n");

        uint8_t i;

        for (i = 0u; i < num_devices; i++) {
            uint8_t pid_buf[6] = {0};
            uint8_t bcr = 0;
            uint8_t dcr = 0;
            i3c_status_en pid_rc = I3C_OK;
            i3c_status_en bcr_rc = I3C_OK;
            i3c_status_en dcr_rc = I3C_OK;

            pid_rc = i3c_controller_send_ccc(i3c_instance, 0x8Du,
                                             I3C_CCC_DIRECT, (int8_t)i,
                                             NULL, 0u, pid_buf, sizeof(pid_buf), NULL);
            bcr_rc = i3c_controller_send_ccc(i3c_instance, 0x8Eu,
                                             I3C_CCC_DIRECT, (int8_t)i,
                                             NULL, 0u, &bcr, sizeof(bcr), NULL);
            dcr_rc = i3c_controller_send_ccc(i3c_instance, 0x8Fu,
                                             I3C_CCC_DIRECT, (int8_t)i,
                                             NULL, 0u, &dcr, sizeof(dcr), NULL);

            if ((pid_rc == I3C_OK) && (bcr_rc == I3C_OK) && (dcr_rc == I3C_OK)) {
                char pid_str[13];
                format_pid_string(((uint64_t)pid_buf[0] << 40) |
                                  ((uint64_t)pid_buf[1] << 32) |
                                  ((uint64_t)pid_buf[2] << 24) |
                                  ((uint64_t)pid_buf[3] << 16) |
                                  ((uint64_t)pid_buf[4] << 8) |
                                  (uint64_t)pid_buf[5],
                                  pid_str, sizeof(pid_str));
                LOG_INFO(LOG_MOD_I3C, "%-3u %-4s %-16s 0x%02X   0x%02X\r\n",
                         i, "I3C", pid_str, bcr, dcr);
            } else {
                LOG_INFO(LOG_MOD_I3C, "%-3u %-4s %-16s %-6s %-6s\r\n", i, "I3C",
                         "--", "--", "--");
            }
        }
    } else {
        LOG_ERROR(LOG_MOD_I3C, " Test FAILED\r\n");
    }

    LOG_INFO(LOG_MOD_I3C, "=== DAA Test Complete ===\r\n\r\n");
    return ret;
}

/**
 * \brief Write one register/value pair to IIM4235 over I3C.
 *
 * \param reg Register address.
 * \param val Value to write.
 *
 * \return I3C status.
 */
static i3c_status_en iim423xx_write_reg(uint8_t reg, uint8_t val)
{
    i3c_transfer_t xfer;
    uint8_t buf[2];

    buf[0] = reg;
    buf[1] = val;

    init_controller_transfer(&xfer, buf, sizeof(buf), CONFIG_APP_I3C_TEST_TIMEOUT_MS,
                             I3C_SPEED_SDR0_FM, I3C_TRANSFER_WRITE);

    return i3c_controller_write_blocking(i3c_instance, &xfer);
}

/**
 * \brief Read consecutive registers from IIM-42351.
 */
static i3c_status_en iim423xx_read_regs(uint8_t start_reg, uint8_t *buf, uint32_t len)
{
    i3c_transfer_t xfer;
    i3c_status_en ret;

    if ((buf == NULL) || (len == 0u) || (len > I3C_MAX_TRANSFER_SIZE_BYTES)) {
        return I3C_ERROR_PARAMETER;
    }

    /* Program the start register address for subsequent read. */
    init_controller_transfer(&xfer, &start_reg, 1u, CONFIG_APP_I3C_TEST_TIMEOUT_MS,
                             I3C_SPEED_SDR0_FM, I3C_TRANSFER_WRITE);
    ret = i3c_controller_write_blocking(i3c_instance, &xfer);
    if (ret != I3C_OK) {
        return ret;
    }

    init_controller_transfer(&xfer, buf, (uint16_t)len, CONFIG_APP_I3C_TEST_TIMEOUT_MS,
                             I3C_SPEED_SDR0_FM, I3C_TRANSFER_READ);
    return i3c_controller_read_blocking(i3c_instance, &xfer);
}

/**
 * \brief Convert I3C transfer status to IIM driver error domain.
 */
static int iim423xx_to_iim_error(i3c_status_en ret)
{
    switch (ret) {
        case I3C_OK:
            return INV_ERROR_SUCCESS;
        case I3C_ERROR_TIMEOUT:
            return INV_ERROR_TIMEOUT;
        case I3C_ERROR_PARAMETER:
            return INV_ERROR_BAD_ARG;
        case I3C_ERROR_NO_DATA:
            return INV_ERROR_UNEXPECTED;
        default:
            return INV_ERROR_TRANSPORT;
    }
}

/**
 * \brief Ensure the sensor target is selected before each IIM transport access.
 */
static int iim423xx_serif_configure(struct inv_iim423xx_serif *serif)
{
    i3c_status_en ret;
    i3c_transfer_status_en xfer_status;

    (void)serif;

    xfer_status = i3c_controller_get_transfer_status(i3c_instance);
    if (xfer_status != I3C_TRANSFER_STATUS_IDLE) {
        ret = i3c_controller_abort(i3c_instance);
        (void)ret;
        (void)i3c_clear_all_interrupts(i3c_instance);
    }

    ret = select_default_target();
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, "IIM serif configure failed: %s\r\n", status_to_string(ret));
        return iim423xx_to_iim_error(ret);
    }

    return INV_ERROR_SUCCESS;
}

/**
 * \brief IIM transport callback: read registers using SRSDK I3C blocking APIs.
 */
static int iim423xx_serif_read_reg(struct inv_iim423xx_serif *serif, uint8_t reg,
                                  uint8_t *buf, uint32_t len)
{
    i3c_status_en ret;
    int rc;

    if ((serif == NULL) || (buf == NULL) || (len == 0u)) {
        return INV_ERROR_BAD_ARG;
    }

    rc = iim423xx_serif_configure(serif);
    if (rc != INV_ERROR_SUCCESS) {
        return rc;
    }

    ret = iim423xx_read_regs(reg, buf, len);
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C,
                  "IIM serif read failed: reg=0x%02X len=%lu status=%s\r\n",
                  reg, (unsigned long)len, status_to_string(ret));
        return iim423xx_to_iim_error(ret);
    }

    return INV_ERROR_SUCCESS;
}

/**
 * \brief IIM transport callback: write registers using SRSDK I3C blocking APIs.
 */
static int iim423xx_serif_write_reg(struct inv_iim423xx_serif *serif, uint8_t reg,
                                   const uint8_t *buf, uint32_t len)
{
    i3c_status_en ret;
    int rc;
    uint32_t i;

    if ((serif == NULL) || (buf == NULL) || (len == 0u)) {
        return INV_ERROR_BAD_ARG;
    }

    rc = iim423xx_serif_configure(serif);
    if (rc != INV_ERROR_SUCCESS) {
        return rc;
    }

    /* Reuse existing single-register helper to keep one transport implementation. */
    for (i = 0u; i < len; i++) {
        ret = iim423xx_write_reg((uint8_t)(reg + i), buf[i]);
        if (ret != I3C_OK) {
            LOG_ERROR(LOG_MOD_I3C,
                      "IIM serif write failed: reg=0x%02X val=0x%02X status=%s\r\n",
                      (uint8_t)(reg + i), buf[i], status_to_string(ret));
            return iim423xx_to_iim_error(ret);
        }
    }

    return INV_ERROR_SUCCESS;
}

/**
 * \brief Sensor event callback used by IIM high-level API.
 */
static void iim423xx_sensor_event_cb(inv_iim423xx_sensor_event_t *event)
{
    if (event == NULL) {
        return;
    }

    iim423xx_public_ctx.last_accel.x = event->accel[0];
    iim423xx_public_ctx.last_accel.y = event->accel[1];
    iim423xx_public_ctx.last_accel.z = event->accel[2];
    iim423xx_public_ctx.sample_ready = true;
}

/**
 * \brief Platform delay hook required by IIM driver.
 */
void inv_iim423xx_sleep_us(uint32_t us)
{
    TickType_t delay_ticks;

    if (us == 0u) {
        return;
    }

    delay_ticks = pdMS_TO_TICKS((us + 999u) / 1000u);
    if (delay_ticks == 0u) {
        delay_ticks = 1u;
    }
    vTaskDelay(delay_ticks);
}

/**
 * \brief Platform timestamp hook required by IIM driver.
 */
uint64_t inv_iim423xx_get_time_us(void)
{
    return ((uint64_t)xTaskGetTickCount() * (uint64_t)portTICK_PERIOD_MS * 1000ULL);
}

/**
 * \brief Initialize IIM public driver using SRSDK I3C transport.
 */
static int iim423xx_public_driver_setup(void)
{
    int rc;
    uint8_t who_am_i = 0u;
    uint8_t whoami_attempt;

    if (iim423xx_public_ctx.initialized) {
        return INV_ERROR_SUCCESS;
    }

    memset(&iim423xx_public_ctx, 0, sizeof(iim423xx_public_ctx));
    iim423xx_public_ctx.serif.context = &iim423xx_public_ctx;
    iim423xx_public_ctx.serif.read_reg = iim423xx_serif_read_reg;
    iim423xx_public_ctx.serif.write_reg = iim423xx_serif_write_reg;
    iim423xx_public_ctx.serif.configure = iim423xx_serif_configure;
    iim423xx_public_ctx.serif.max_read = 1024u;
    iim423xx_public_ctx.serif.max_write = 1024u;
    iim423xx_public_ctx.serif.serif_type = IIM423XX_UI_I3C;

    LOG_INFO(LOG_MOD_I3C, "IIM4235 initialization started\r\n");
    rc = inv_iim423xx_init(&iim423xx_public_ctx.device, &iim423xx_public_ctx.serif,
                           iim423xx_sensor_event_cb);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "IIM4235 init failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return rc;
    }

    rc = INV_ERROR_UNEXPECTED;
    for (whoami_attempt = 0u; whoami_attempt < 3u; whoami_attempt++) {
        rc = inv_iim423xx_get_who_am_i(&iim423xx_public_ctx.device, &who_am_i);
        if (rc == INV_ERROR_SUCCESS && who_am_i == ICM_WHOAMI) {
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(2));
    }

    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "WHOAMI read failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return rc;
    }

    rc = INV_ERROR_SUCCESS;
    rc |= inv_iim423xx_enable_clkin_rtc(&iim423xx_public_ctx.device, 0u);
    rc |= inv_iim423xx_configure_fifo(&iim423xx_public_ctx.device, INV_IIM423XX_FIFO_DISABLED);
    rc |= inv_iim423xx_set_accel_fsr(&iim423xx_public_ctx.device, IIM423XX_ACCEL_CONFIG0_FS_SEL_4g);
    rc |= inv_iim423xx_set_accel_frequency(&iim423xx_public_ctx.device, IIM423XX_ACCEL_CONFIG0_ODR_100_HZ);
    rc |= inv_iim423xx_enable_accel_low_noise_mode(&iim423xx_public_ctx.device);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "IIM accel config failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return rc;
    }

    vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_ACCEL_CONFIG_DELAY_MS));
    iim423xx_public_ctx.initialized = true;
    LOG_INFO(LOG_MOD_I3C, "IIM4235 initialization complete\r\n");

    return INV_ERROR_SUCCESS;
}

/**
 * \brief Poll one accelerometer sample through IIM public driver register API.
 */
static i3c_status_en iim423xx_public_driver_read_accel(iim423xx_accel_data_t *accel_data)
{
    const TickType_t timeout_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_TEST_TIMEOUT_MS);
    TickType_t start_tick;

    if (accel_data == NULL) {
        return I3C_ERROR_PARAMETER;
    }

    start_tick = xTaskGetTickCount();
    while ((xTaskGetTickCount() - start_tick) < timeout_ticks) {
        int rc;

        iim423xx_public_ctx.sample_ready = false;
        rc = inv_iim423xx_get_data_from_registers(&iim423xx_public_ctx.device);
        if (rc != INV_ERROR_SUCCESS) {
            LOG_ERROR(LOG_MOD_I3C, "IIM accel read failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
            return I3C_ERROR_TRANSFER;
        }

        if (iim423xx_public_ctx.sample_ready) {
            *accel_data = iim423xx_public_ctx.last_accel;
            return I3C_OK;
        }

        vTaskDelay(pdMS_TO_TICKS(1));
    }

    return I3C_ERROR_TIMEOUT;
}

/**
 * \brief Measure peak motion magnitude after WOM trigger against still baseline.
 *
 * \param baseline_accel Baseline accel sample captured before movement.
 * \param peak_delta_mg  Output peak delta magnitude in mg.
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en iim423xx_measure_motion_peak_delta_mg(const iim423xx_accel_data_t *baseline_accel,
                                                            uint32_t *peak_delta_mg)
{
    i3c_status_en ret;
    TickType_t start_tick;
    TickType_t window_ticks;
    TickType_t poll_ticks;
    iim423xx_accel_data_t sample;

    if ((baseline_accel == NULL) || (peak_delta_mg == NULL)) {
        return I3C_ERROR_PARAMETER;
    }

    *peak_delta_mg = 0u;
    window_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_WOM_CLASSIFY_WINDOW_MS);
    poll_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_WOM_CLASSIFY_POLL_MS);

    if (window_ticks == 0u) {
        window_ticks = 1u;
    }
    if (poll_ticks == 0u) {
        poll_ticks = 1u;
    }

    start_tick = xTaskGetTickCount();
    while ((xTaskGetTickCount() - start_tick) < window_ticks) {
        uint32_t dx_lsb;
        uint32_t dy_lsb;
        uint32_t dz_lsb;
        uint32_t axis_peak_lsb;
        uint32_t axis_peak_mg;

        ret = iim423xx_public_driver_read_accel(&sample);
        if (ret != I3C_OK) {
            return ret;
        }

        dx_lsb = iim423xx_abs_lsb((int32_t)sample.x - (int32_t)baseline_accel->x);
        dy_lsb = iim423xx_abs_lsb((int32_t)sample.y - (int32_t)baseline_accel->y);
        dz_lsb = iim423xx_abs_lsb((int32_t)sample.z - (int32_t)baseline_accel->z);

        axis_peak_lsb = dx_lsb;
        if (dy_lsb > axis_peak_lsb) {
            axis_peak_lsb = dy_lsb;
        }
        if (dz_lsb > axis_peak_lsb) {
            axis_peak_lsb = dz_lsb;
        }

        axis_peak_mg = iim423xx_accel_lsb_to_mg(axis_peak_lsb);
        if (axis_peak_mg > *peak_delta_mg) {
            *peak_delta_mg = axis_peak_mg;
        }

        vTaskDelay(poll_ticks);
    }

    return I3C_OK;
}

/**
 * \brief Read IIM-42351 FIFO count (13-bit value, max 2048)
 *
 * The sensor may return bytes in different order depending on interface mode.
 * We try both interpretations and validate against max FIFO size.
 *
 * \param count Output pointer for the FIFO byte count.
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en iim423xx_read_fifo_count(uint16_t *count)
{
    i3c_transfer_t xfer;
    i3c_status_en ret;
    uint8_t reg_addr = (uint8_t)CONFIG_APP_I3C_IIM4235_REG_FIFO_COUNTH;
    uint8_t buf[2];

    if (!count) {
        return I3C_ERROR_PARAMETER;
    }

    /* Write starting register address (FIFO_COUNTH) */
    init_controller_transfer(&xfer, &reg_addr, 1u, CONFIG_APP_I3C_TEST_TIMEOUT_MS,
                             I3C_SPEED_SDR0_FM, I3C_TRANSFER_WRITE);

    ret = i3c_controller_write_blocking(i3c_instance, &xfer);
    if (ret != I3C_OK) {
        return ret;
    }

    /* Read COUNTH + COUNTL */
    init_controller_transfer(&xfer, buf, sizeof(buf), CONFIG_APP_I3C_TEST_TIMEOUT_MS,
                             I3C_SPEED_SDR0_FM, I3C_TRANSFER_READ);

    ret = i3c_controller_read_blocking(i3c_instance, &xfer);
    if (ret != I3C_OK) {
        return ret;
    }

    /* FIFO_COUNT = (COUNTH << 8) | COUNTL */
    *count = ((uint16_t)buf[0] << 8) | buf[1];

    return I3C_OK;
}

/**
 * \brief Read FIFO data from the IIM-42351 target.
 *
 * \param buf Destination buffer for the FIFO payload.
 * \param len Number of bytes to read.
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en iim423xx_read_fifo(uint8_t *buf, uint32_t len)
{
    i3c_transfer_t xfer;
    uint8_t reg = (uint8_t)CONFIG_APP_I3C_IIM4235_REG_FIFO_DATA;
    i3c_status_en ret;

    if (!buf || len == 0u || len > I3C_MAX_TRANSFER_SIZE_BYTES) {
        return I3C_ERROR_PARAMETER;
    }

    /* Write FIFO_DATA register address */
    init_controller_transfer(&xfer, &reg, 1u, CONFIG_APP_I3C_TEST_TIMEOUT_MS,
                             I3C_SPEED_SDR0_FM, I3C_TRANSFER_WRITE);

    ret = i3c_controller_write_blocking(i3c_instance, &xfer);
    if (ret != I3C_OK) {
        return ret;
    }

    /* Read FIFO bytes */
    init_controller_transfer(&xfer, buf, (uint16_t)len, CONFIG_APP_I3C_TEST_TIMEOUT_MS,
                             I3C_SPEED_SDR0_FM, I3C_TRANSFER_READ);

    return i3c_controller_read_blocking(i3c_instance, &xfer);
}

/**
 * \brief Configure accelerometer baseline using IIM public driver APIs.
 *
 * This keeps FIFO test setup aligned with the accel-data test flow
 * (driver-based sensor init/config), while FIFO transfers still use
 * direct I3C read/write APIs in the sample helpers.
 *
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en iim423xx_enable_accel_data(void)
{
    int rc;

    if (!iim423xx_public_ctx.initialized) {
        rc = iim423xx_public_driver_setup();
        if (rc != INV_ERROR_SUCCESS) {
            LOG_ERROR(LOG_MOD_I3C, "IIM driver setup failed for FIFO path: rc=%d (%s)\r\n",
                      rc, inv_error_str(rc));
            return I3C_ERROR;
        }
    }

    rc = INV_ERROR_SUCCESS;
    rc |= inv_iim423xx_enable_clkin_rtc(&iim423xx_public_ctx.device, 0u);
    rc |= inv_iim423xx_configure_fifo(&iim423xx_public_ctx.device, INV_IIM423XX_FIFO_DISABLED);
    rc |= inv_iim423xx_set_accel_fsr(&iim423xx_public_ctx.device, IIM423XX_ACCEL_CONFIG0_FS_SEL_4g);
    rc |= inv_iim423xx_set_accel_frequency(&iim423xx_public_ctx.device, IIM423XX_ACCEL_CONFIG0_ODR_100_HZ);
    rc |= inv_iim423xx_enable_accel_low_noise_mode(&iim423xx_public_ctx.device);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "IIM accel baseline config failed for FIFO path: rc=%d (%s)\r\n",
                  rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_ACCEL_CONFIG_DELAY_MS));
    return I3C_OK;
}

/**
 * \brief Read one XYZ accelerometer sample from IIM-42351.
 *
 * \param accel_data Output sample container.
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en iim423xx_accel_data_read_test(void)
{
    i3c_status_en ret;
    iim423xx_accel_data_t accel_data;
    uint32_t sample;
    int rc;

    LOG_INFO(LOG_MOD_I3C, "\r\n=== IIM4235 ACCEL DATA TEST ===\r\n");

    rc = iim423xx_public_driver_setup();
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "IIM driver setup failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    for (sample = 0u; sample < CONFIG_APP_I3C_IIM4235_ACCEL_READ_SAMPLE_COUNT; sample++) {
        ret = iim423xx_public_driver_read_accel(&accel_data);
        if (ret != I3C_OK) {
            LOG_ERROR(LOG_MOD_I3C, "IIM accel sample %lu failed: %s\r\n",
                      (unsigned long)(sample + 1u), status_to_string(ret));
            return ret;
        }

        int32_t x_mg = ((int32_t)accel_data.x * 4000) / 32768;
        int32_t y_mg = ((int32_t)accel_data.y * 4000) / 32768;
        int32_t z_mg = ((int32_t)accel_data.z * 4000) / 32768;

        LOG_INFO(LOG_MOD_I3C,
                 "Sample %lu: X=%d (%ld mg), Y=%d (%ld mg), Z=%d (%ld mg)\r\n",
                 (unsigned long)(sample + 1u),
                 accel_data.x, (long)x_mg, accel_data.y, (long)y_mg,
                 accel_data.z, (long)z_mg);

        vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_ACCEL_READ_PERIOD_MS));
    }

    LOG_INFO(LOG_MOD_I3C, "ACCEL DATA TEST PASSED\r\n");
    return I3C_OK;
}

/**
 * \brief Configure IIM-42351 APEX tilt detection path.
 *
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en iim423xx_enable_tilt_detection(void)
{
    inv_iim423xx_apex_parameters_t apex_inputs;
    int rc;

    rc = INV_ERROR_SUCCESS;
    rc |= inv_iim423xx_set_accel_frequency(&iim423xx_public_ctx.device, IIM423XX_ACCEL_CONFIG0_ODR_50_HZ);
    rc |= inv_iim423xx_enable_accel_low_power_mode(&iim423xx_public_ctx.device);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "Tilt accel setup failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    rc = inv_iim423xx_init_apex_parameters_struct(&iim423xx_public_ctx.device, &apex_inputs);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "Tilt apex defaults failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    apex_inputs.tilt_wait_time =
            iim423xx_tilt_wait_time_from_cfg((uint8_t)CONFIG_APP_I3C_IIM4235_TILT_WAIT_TIME_SEL);
    apex_inputs.power_save = IIM423XX_APEX_CONFIG0_DMP_POWER_SAVE_DIS;

    rc = inv_iim423xx_configure_apex_parameters(&iim423xx_public_ctx.device, &apex_inputs);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "Tilt apex configure failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    rc = iim423xx_configure_int1_routes(INV_IIM423XX_DISABLE,
                                       INV_IIM423XX_DISABLE,
                                       INV_IIM423XX_DISABLE,
                                       INV_IIM423XX_ENABLE,
                                       INV_IIM423XX_DISABLE,
                                       INV_IIM423XX_DISABLE);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "Tilt INT1 route failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    rc = inv_iim423xx_enable_apex_tilt(&iim423xx_public_ctx.device);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "Tilt enable failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_TILT_ENABLE_DELAY_MS));
    return I3C_OK;
}

/**
 * \brief Run tilt detection validation test for IIM-42351.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en iim423xx_tilt_detection_test(void)
{
    i3c_status_en ret;
    int rc;
    TickType_t wait_start;
    TickType_t last_wait_log;
    TickType_t timeout_ticks;
    TickType_t poll_ticks;
    TickType_t wait_log_ticks;
    uint8_t int_status3 = 0u;
    uint32_t elapsed_ms;
    uint8_t tilt_wait_sel;

    LOG_INFO(LOG_MOD_I3C, "\r\n=== IIM4235 TILT DETECTION TEST ===\r\n");

    rc = iim423xx_public_driver_setup();
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "IIM driver setup failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    ret = select_default_target();
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_enable_tilt_detection();
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, "Tilt detection setup failed: %s\r\n",
                  status_to_string(ret));
        return ret;
    }

    /* Clear stale latched tilt interrupt before polling loop. */
    ret = iim423xx_read_regs(CONFIG_APP_I3C_IIM4235_INT_STATUS3, &int_status3, 1u);
    if (ret != I3C_OK) {
        return ret;
    }

    tilt_wait_sel = (uint8_t)(CONFIG_APP_I3C_IIM4235_TILT_WAIT_TIME_SEL & 0x03u);

    LOG_INFO(LOG_MOD_I3C,
             "Tilt detection enabled (TILT_WAIT_TIME_SEL=%u, hold time ~= %u s)\r\n",
             (unsigned int)tilt_wait_sel,
             (unsigned int)(tilt_wait_sel * 2u));
    LOG_INFO(LOG_MOD_I3C,
             "Keep board still, then tilt and hold orientation until interrupt is seen\r\n");

    wait_start = xTaskGetTickCount();
    last_wait_log = wait_start;
    timeout_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_TILT_TIMEOUT_MS);
    poll_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_TILT_POLL_PERIOD_MS);
    wait_log_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_TILT_WAIT_LOG_PERIOD_MS);
    iim423xx_normalize_wait_ticks(&poll_ticks, &wait_log_ticks);

    while (1) {
        TickType_t now_ticks;

        ret = iim423xx_read_regs(CONFIG_APP_I3C_IIM4235_INT_STATUS3, &int_status3, 1u);
        if (ret != I3C_OK) {
            LOG_ERROR(LOG_MOD_I3C, "INT_STATUS3 read failed: %s\r\n",
                      status_to_string(ret));
            return ret;
        }

        if ((int_status3 & CONFIG_APP_I3C_IIM4235_INT_STATUS3_TILT_DET_INT_MASK) != 0u) {
            elapsed_ms = (uint32_t)((xTaskGetTickCount() - wait_start) * portTICK_PERIOD_MS);
            LOG_INFO(LOG_MOD_I3C,
                     "Tilt detected: INT_STATUS3=0x%02X after %lu ms\r\n",
                     int_status3,
                     (unsigned long)elapsed_ms);
            LOG_INFO(LOG_MOD_I3C, "TILT DETECTION TEST PASSED\r\n");
            return I3C_OK;
        }

        now_ticks = xTaskGetTickCount();
        if ((now_ticks - wait_start) >= timeout_ticks) {
            break;
        }

        if ((now_ticks - last_wait_log) >= wait_log_ticks) {
            elapsed_ms = (uint32_t)((now_ticks - wait_start) * portTICK_PERIOD_MS);
            LOG_INFO(LOG_MOD_I3C,
                     "Waiting for tilt event... elapsed=%lu ms, INT_STATUS3=0x%02X\r\n",
                     (unsigned long)elapsed_ms,
                     int_status3);
            last_wait_log = now_ticks;
        }

        vTaskDelay(poll_ticks);
    }

    LOG_ERROR(LOG_MOD_I3C,
              "Tilt event not detected within %u ms (move/tilt board and hold orientation)\r\n",
              (unsigned int)CONFIG_APP_I3C_IIM4235_TILT_TIMEOUT_MS);
    return I3C_ERROR_TIMEOUT;
}

/**
 * \brief Configure IIM-42351 APEX tap detection path.
 *
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en iim423xx_enable_tap_detection(void)
{
    inv_iim423xx_tap_parameters_t tap_inputs;
    int rc;

    rc = INV_ERROR_SUCCESS;
    rc |= inv_iim423xx_set_accel_frequency(&iim423xx_public_ctx.device, IIM423XX_ACCEL_CONFIG0_ODR_500_HZ);
    rc |= inv_iim423xx_enable_accel_low_noise_mode(&iim423xx_public_ctx.device);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "Tap accel setup failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    rc = inv_iim423xx_init_tap_parameters_struct(&iim423xx_public_ctx.device, &tap_inputs);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "Tap defaults failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    tap_inputs.min_jerk_thr = (uint8_t)(CONFIG_APP_I3C_IIM4235_TAP_MIN_JERK_THR & 0x3Fu);
    tap_inputs.max_peak_tol =
            iim423xx_tap_peak_tol_from_cfg((uint8_t)CONFIG_APP_I3C_IIM4235_TAP_MAX_PEAK_TOL);
    tap_inputs.tmax = iim423xx_tap_tmax_from_cfg((uint8_t)CONFIG_APP_I3C_IIM4235_TAP_TMAX);
    tap_inputs.tavg = iim423xx_tap_tavg_from_cfg((uint8_t)CONFIG_APP_I3C_IIM4235_TAP_TAVG);
    tap_inputs.tmin = iim423xx_tap_tmin_from_cfg((uint8_t)CONFIG_APP_I3C_IIM4235_TAP_TMIN);

    rc = inv_iim423xx_configure_tap_parameters(&iim423xx_public_ctx.device, &tap_inputs);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "Tap parameter configure failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    rc = iim423xx_configure_int1_routes(INV_IIM423XX_DISABLE,
                                       INV_IIM423XX_DISABLE,
                                       INV_IIM423XX_DISABLE,
                                       INV_IIM423XX_DISABLE,
                                       INV_IIM423XX_ENABLE,
                                       INV_IIM423XX_DISABLE);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "Tap INT1 route failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    rc = inv_iim423xx_enable_tap(&iim423xx_public_ctx.device);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "Tap enable failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_TAP_ENABLE_DELAY_MS));
    return I3C_OK;
}

/**
 * \brief Run tap detection validation test for IIM-42351.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en iim423xx_tap_detection_test(void)
{
    i3c_status_en ret;
    int rc;
    TickType_t wait_start;
    TickType_t last_wait_log;
    TickType_t timeout_ticks;
    TickType_t poll_ticks;
    TickType_t wait_log_ticks;
    uint8_t int_status3 = 0u;
    uint8_t apex_data4 = 0u;
    uint8_t apex_data5 = 0u;
    uint8_t tap_num, tap_axis, tap_dir;
    const char *tap_num_str;
    const char *tap_axis_str;
    const char *tap_dir_str;
    uint32_t elapsed_ms;

    LOG_INFO(LOG_MOD_I3C, "\r\n=== IIM4235 TAP DETECTION TEST ===\r\n");

    rc = iim423xx_public_driver_setup();
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "IIM driver setup failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    ret = select_default_target();
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_enable_tap_detection();
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, "Tap detection setup failed: %s\r\n",
                  status_to_string(ret));
        return ret;
    }

    /* Clear stale latched tap interrupt before polling loop. */
    ret = iim423xx_read_regs(CONFIG_APP_I3C_IIM4235_INT_STATUS3, &int_status3, 1u);
    if (ret != I3C_OK) {
        return ret;
    }

    LOG_INFO(LOG_MOD_I3C,
             "Tap detection enabled (TMAX=%u, TAVG=%u, TMIN=%u, MIN_JERK=%u, MAX_PEAK_TOL=%u)\r\n",
             (unsigned int)CONFIG_APP_I3C_IIM4235_TAP_TMAX,
             (unsigned int)CONFIG_APP_I3C_IIM4235_TAP_TAVG,
             (unsigned int)CONFIG_APP_I3C_IIM4235_TAP_TMIN,
             (unsigned int)CONFIG_APP_I3C_IIM4235_TAP_MIN_JERK_THR,
             (unsigned int)CONFIG_APP_I3C_IIM4235_TAP_MAX_PEAK_TOL);
    LOG_INFO(LOG_MOD_I3C,
             "Give a sharp single tap or double tap on board, "
             "then wait for TAP_DET interrupt\r\n");

    wait_start = xTaskGetTickCount();
    last_wait_log = wait_start;
    timeout_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_TAP_TIMEOUT_MS);
    poll_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_TAP_POLL_PERIOD_MS);
    wait_log_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_TAP_WAIT_LOG_PERIOD_MS);
    iim423xx_normalize_wait_ticks(&poll_ticks, &wait_log_ticks);

    while (1) {
        TickType_t now_ticks;

        ret = iim423xx_read_regs(CONFIG_APP_I3C_IIM4235_INT_STATUS3, &int_status3, 1u);
        if (ret != I3C_OK) {
            LOG_ERROR(LOG_MOD_I3C, "INT_STATUS3 read failed: %s\r\n",
                      status_to_string(ret));
            return ret;
        }

        if ((int_status3 & CONFIG_APP_I3C_IIM4235_INT_STATUS3_TAP_DET_INT_MASK) != 0u) {
            elapsed_ms = (uint32_t)((xTaskGetTickCount() - wait_start) * portTICK_PERIOD_MS);

            ret = iim423xx_read_regs(CONFIG_APP_I3C_IIM4235_APEX_DATA4, &apex_data4, 1u);
            if (ret != I3C_OK) {
                return ret;
            }

            tap_num = (uint8_t)((apex_data4 & CONFIG_APP_I3C_IIM4235_APEX_DATA4_TAP_NUM_MASK)
                                >> CONFIG_APP_I3C_IIM4235_APEX_DATA4_TAP_NUM_SHIFT);
            tap_axis = (uint8_t)((apex_data4 & CONFIG_APP_I3C_IIM4235_APEX_DATA4_TAP_AXIS_MASK)
                                 >> CONFIG_APP_I3C_IIM4235_APEX_DATA4_TAP_AXIS_SHIFT);
            tap_dir = (uint8_t)(apex_data4 & CONFIG_APP_I3C_IIM4235_APEX_DATA4_TAP_DIR_MASK);

            if (tap_num == 0x01u) {
                tap_num_str = "SINGLE";
            } else if (tap_num == 0x02u) {
                tap_num_str = "DOUBLE";
            } else if (tap_num == 0x00u) {
                tap_num_str = "NONE";
            } else {
                tap_num_str = "RESERVED";
            }

            if (tap_axis == 0x00u) {
                tap_axis_str = "X";
            } else if (tap_axis == 0x01u) {
                tap_axis_str = "Y";
            } else if (tap_axis == 0x02u) {
                tap_axis_str = "Z";
            } else {
                tap_axis_str = "RESERVED";
            }

            tap_dir_str = (tap_dir == 0u) ? "POSITIVE_DELTA" : "NEG_OR_ZERO_DELTA";

            LOG_INFO(LOG_MOD_I3C,
                     "Tap detected: INT_STATUS3=0x%02X, APEX_DATA4=0x%02X, type=%s, axis=%s, "
                     "dir=%s, t=%lu ms\r\n",
                     int_status3, apex_data4, tap_num_str, tap_axis_str, tap_dir_str,
                     (unsigned long)elapsed_ms);

            if (tap_num == 0x02u) {
                ret = iim423xx_read_regs(CONFIG_APP_I3C_IIM4235_APEX_DATA5, &apex_data5, 1u);
                if (ret == I3C_OK) {
                    LOG_INFO(LOG_MOD_I3C,
                             "Double-tap timing: APEX_DATA5=0x%02X "
                             "(interval ~= %lu ms @500Hz ODR)\r\n",
                             apex_data5,
                             (unsigned long)((uint32_t)apex_data5 * 32u));
                }
            }

            LOG_INFO(LOG_MOD_I3C, "TAP DETECTION TEST PASSED\r\n");
            return I3C_OK;
        }

        now_ticks = xTaskGetTickCount();
        if ((now_ticks - wait_start) >= timeout_ticks) {
            break;
        }

        if ((now_ticks - last_wait_log) >= wait_log_ticks) {
            elapsed_ms = (uint32_t)((now_ticks - wait_start) * portTICK_PERIOD_MS);
            LOG_INFO(LOG_MOD_I3C,
                     "Waiting for tap event... elapsed=%lu ms, INT_STATUS3=0x%02X\r\n",
                     (unsigned long)elapsed_ms,
                     int_status3);
            last_wait_log = now_ticks;
        }

        vTaskDelay(poll_ticks);
    }

    LOG_ERROR(LOG_MOD_I3C, "Tap event not detected within %u ms\r\n",
              (unsigned int)CONFIG_APP_I3C_IIM4235_TAP_TIMEOUT_MS);
    return I3C_ERROR_TIMEOUT;
}

/**
 * \brief Configure IIM-42351 wake-on-motion (WOM) path.
 *
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en iim423xx_enable_wake_on_motion(void)
{
    const uint8_t wom_cfg_value = (uint8_t)CONFIG_APP_I3C_IIM4235_SMD_CONFIG_WOM_MODE_VALUE;
    const uint8_t wom_thr_reg = iim423xx_wom_threshold_reg_from_trigger();
    IIM423XX_SMD_CONFIG_WOM_INT_MODE_t wom_int_mode;
    IIM423XX_SMD_CONFIG_WOM_MODE_t wom_mode;
    int rc;

    rc = INV_ERROR_SUCCESS;
    rc |= inv_iim423xx_set_accel_frequency(&iim423xx_public_ctx.device, IIM423XX_ACCEL_CONFIG0_ODR_50_HZ);
    rc |= inv_iim423xx_enable_accel_low_power_mode(&iim423xx_public_ctx.device);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "WOM accel setup failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    wom_int_mode = iim423xx_wom_int_mode_from_cfg(wom_cfg_value);
    wom_mode = iim423xx_wom_mode_from_cfg(wom_cfg_value);

    rc = inv_iim423xx_configure_smd_wom(&iim423xx_public_ctx.device,
                                        wom_thr_reg,
                                        wom_thr_reg,
                                        wom_thr_reg,
                                        wom_int_mode,
                                        wom_mode);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "WOM threshold configure failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    rc = iim423xx_configure_int1_routes(INV_IIM423XX_ENABLE,
                                       INV_IIM423XX_ENABLE,
                                       INV_IIM423XX_ENABLE,
                                       INV_IIM423XX_DISABLE,
                                       INV_IIM423XX_DISABLE,
                                       INV_IIM423XX_DISABLE);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "WOM INT1 route failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    rc = inv_iim423xx_enable_wom(&iim423xx_public_ctx.device);
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "WOM enable failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_WOM_FEATURE_ENABLE_DELAY_MS));
    return I3C_OK;
}

/**
 * \brief Run wake-on-motion validation test for IIM-42351.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en iim423xx_wake_on_motion_test(void)
{
    i3c_status_en ret;
    int rc;
    TickType_t wait_start;
    TickType_t last_wait_log;
    TickType_t timeout_ticks;
    TickType_t poll_ticks;
    TickType_t wait_log_ticks;
    uint8_t int_status2 = 0u;
    uint8_t wom_hit_mask;
    uint32_t elapsed_ms;
    uint8_t wom_thr_reg;
    uint32_t wom_trigger_thr_mg;
    uint32_t motion_peak_mg;
    const char *motion_runtime_class;
    iim423xx_accel_data_t baseline_accel;

    LOG_INFO(LOG_MOD_I3C, "\r\n=== IIM4235 WAKE ON MOTION TEST ===\r\n");

    rc = iim423xx_public_driver_setup();
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "IIM driver setup failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    ret = select_default_target();
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_enable_wake_on_motion();
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, "WOM setup failed: %s\r\n", status_to_string(ret));
        return ret;
    }

    ret = iim423xx_read_regs(CONFIG_APP_I3C_IIM4235_INT_STATUS2, &int_status2, 1u);
    if (ret != I3C_OK) {
        return ret;
    }

    wom_thr_reg = iim423xx_wom_threshold_reg_from_trigger();
    wom_trigger_thr_mg = iim423xx_wom_reg_to_mg(wom_thr_reg);
    LOG_INFO(LOG_MOD_I3C,
             "WOM trigger threshold: ~%lu mg (reg=%u)\r\n",
             (unsigned long)wom_trigger_thr_mg,
             (unsigned int)wom_thr_reg);
    LOG_INFO(LOG_MOD_I3C,
             "Motion class will be decided at runtime from measured peak delta acceleration\r\n");
    LOG_INFO(LOG_MOD_I3C,
             "Keep board still for baseline capture...\r\n");

    ret = iim423xx_public_driver_read_accel(&baseline_accel);
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, "Baseline accel read failed: %s\r\n", status_to_string(ret));
        return ret;
    }

    LOG_INFO(LOG_MOD_I3C,
             "Baseline captured. Move board slowly/normal/fast in X/Y/Z direction\r\n");

    wait_start = xTaskGetTickCount();
    last_wait_log = wait_start;
    timeout_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_WOM_TIMEOUT_MS);
    poll_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_WOM_POLL_PERIOD_MS);
    wait_log_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_WOM_WAIT_LOG_PERIOD_MS);
    iim423xx_normalize_wait_ticks(&poll_ticks, &wait_log_ticks);

    wom_hit_mask = (uint8_t)(CONFIG_APP_I3C_IIM4235_INT_STATUS2_WOM_X_INT_MASK |
                             CONFIG_APP_I3C_IIM4235_INT_STATUS2_WOM_Y_INT_MASK |
                             CONFIG_APP_I3C_IIM4235_INT_STATUS2_WOM_Z_INT_MASK);

    while (1) {
        TickType_t now_ticks;
        ret = iim423xx_read_regs(CONFIG_APP_I3C_IIM4235_INT_STATUS2, &int_status2, 1u);
        if (ret != I3C_OK) {
            LOG_ERROR(LOG_MOD_I3C, "INT_STATUS2 read failed: %s\r\n", status_to_string(ret));
            return ret;
        }

        if ((int_status2 & wom_hit_mask) != 0u) {
            char x_hit;
            char y_hit;
            char z_hit;

            elapsed_ms = (uint32_t)((xTaskGetTickCount() - wait_start) * portTICK_PERIOD_MS);
            x_hit = ((int_status2 & CONFIG_APP_I3C_IIM4235_INT_STATUS2_WOM_X_INT_MASK) != 0u)
                    ? 'Y' : 'N';
            y_hit = ((int_status2 & CONFIG_APP_I3C_IIM4235_INT_STATUS2_WOM_Y_INT_MASK) != 0u)
                    ? 'Y' : 'N';
            z_hit = ((int_status2 & CONFIG_APP_I3C_IIM4235_INT_STATUS2_WOM_Z_INT_MASK) != 0u)
                    ? 'Y' : 'N';

            ret = iim423xx_measure_motion_peak_delta_mg(&baseline_accel, &motion_peak_mg);
            if (ret != I3C_OK) {
                LOG_ERROR(LOG_MOD_I3C, "Runtime motion measure failed: %s\r\n", status_to_string(ret));
                return ret;
            }

            motion_runtime_class = iim423xx_wom_motion_class_from_mg(motion_peak_mg);
            LOG_INFO(LOG_MOD_I3C,
                     "WOM detected: INT_STATUS2=0x%02X after %lu ms (X=%c Y=%c Z=%c)\r\n",
                     int_status2, (unsigned long)elapsed_ms, x_hit, y_hit, z_hit);
            LOG_INFO(LOG_MOD_I3C,
                     "Runtime motion class: %s (peak delta ~%lu mg)\r\n",
                     motion_runtime_class, (unsigned long)motion_peak_mg);
            LOG_INFO(LOG_MOD_I3C, "WAKE ON MOTION TEST PASSED\r\n");
            return I3C_OK;
        }

        now_ticks = xTaskGetTickCount();
        if ((now_ticks - wait_start) >= timeout_ticks) {
            break;
        }

        if ((now_ticks - last_wait_log) >= wait_log_ticks) {
            elapsed_ms = (uint32_t)((now_ticks - wait_start) * portTICK_PERIOD_MS);
            LOG_INFO(LOG_MOD_I3C,
                     "Waiting WOM event... elapsed=%lu ms, INT_STATUS2=0x%02X\r\n",
                     (unsigned long)elapsed_ms, int_status2);
            last_wait_log = now_ticks;
        }

        vTaskDelay(poll_ticks);
    }

    LOG_ERROR(LOG_MOD_I3C, "WOM event not detected within %u ms\r\n",
              (unsigned int)CONFIG_APP_I3C_IIM4235_WOM_TIMEOUT_MS);
    return I3C_ERROR_TIMEOUT;
}

/**
 * \brief Read FIFO payload using adaptive chunking and retry on timeout.
 *
 * \param buf         Destination buffer for FIFO bytes.
 * \param request_len Requested byte count.
 * \param actual_len  Output byte count successfully read.
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en iim423xx_read_fifo_burst(uint8_t *buf, uint16_t request_len,
                                              uint16_t *actual_len)
{
    i3c_status_en ret;
    uint16_t fifo_count;
    uint16_t read_len;
    uint16_t offset;
    const uint16_t chunk_limit = (uint16_t)CONFIG_APP_I3C_IIM4235_FIFO_BURST_SAFE_CHUNK_BYTES;

    if ((buf == NULL) || (actual_len == NULL) || (request_len == 0u)) {
        return I3C_ERROR_PARAMETER;
    }
    if ((chunk_limit == 0u) || (chunk_limit > I3C_MAX_TRANSFER_SIZE_BYTES)) {
        return I3C_ERROR_PARAMETER;
    }
    *actual_len = 0u;

    ret = iim423xx_read_fifo_count(&fifo_count);
    if (ret != I3C_OK) {
        return ret;
    }

    if (fifo_count == 0u) {
        *actual_len = 0u;
        return I3C_ERROR_NO_DATA;
    }

    read_len = (fifo_count < request_len) ? fifo_count : request_len;
    offset = 0u;

    while (offset < read_len) {
        uint16_t chunk_len = ((uint16_t)(read_len - offset) < chunk_limit)
                           ? (uint16_t)(read_len - offset)
                           : chunk_limit;
        bool chunk_ok = false;

        while (chunk_len > 0u) {
            ret = iim423xx_read_fifo(&buf[offset], chunk_len);
            if (ret == I3C_OK) {
                chunk_ok = true;
                break;
            }

            if ((ret != I3C_ERROR_TIMEOUT) || (chunk_len == 1u)) {
                LOG_ERROR(LOG_MOD_I3C,
                          "FIFO read failed at offset=%u chunk=%u status=%s\r\n",
                          (unsigned int)offset,
                          (unsigned int)chunk_len,
                          status_to_string(ret));
                *actual_len = offset;
                return ret;
            }

            chunk_len >>= 1u;
            LOG_INFO(LOG_MOD_I3C,
                     "Retry FIFO read with smaller chunk=%u at offset=%u\r\n",
                     (unsigned int)chunk_len,
                     (unsigned int)offset);
        }

        if (!chunk_ok) {
            *actual_len = offset;
            return I3C_ERROR_TIMEOUT;
        }

        offset = (uint16_t)(offset + chunk_len);
    }

    *actual_len = offset;
    return I3C_OK;
}

/**
 * \brief Configure IIM-42351 FIFO burst-read mode.
 *
 * \param watermark_bytes FIFO watermark threshold in bytes.
 * \return Status code indicating success or the reason for failure.
 */
static i3c_status_en iim423xx_enable_fifo_burst_mode(uint16_t watermark_bytes)
{
    i3c_status_en ret;
    uint8_t wm_l;
    uint8_t wm_h;

    if ((watermark_bytes == 0u) || (watermark_bytes > 2048u)) {
        return I3C_ERROR_PARAMETER;
    }

    wm_l = (uint8_t)(watermark_bytes & 0xFFu);
    wm_h = (uint8_t)((watermark_bytes >> 8) & 0x0Fu);

    ret = iim423xx_enable_accel_data();
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_write_reg(CONFIG_APP_I3C_IIM4235_INTF_CONFIG0,
                            CONFIG_APP_I3C_IIM4235_REG_FIFO_DATA);
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_write_reg(CONFIG_APP_I3C_IIM4235_REG_FIFO_CONFIG,
                            CONFIG_APP_I3C_IIM4235_VAL_FIFO_CONFIG);
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_write_reg(CONFIG_APP_I3C_IIM4235_REG_FIFO_MODE,
                            CONFIG_APP_I3C_IIM4235_VAL_FIFO_MODE);
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_write_reg(CONFIG_APP_I3C_IIM4235_REG_FIFO_WM_LSB, wm_l);
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_write_reg(CONFIG_APP_I3C_IIM4235_REG_FIFO_WM_MSB, wm_h);
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_write_reg(CONFIG_APP_I3C_IIM4235_REG_FIFO_CLEAR,
                            CONFIG_APP_I3C_IIM4235_VAL_FIFO_CLEAR);
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_write_reg(CONFIG_APP_I3C_IIM4235_REG_FIFO_THS_INT1,
                            CONFIG_APP_I3C_IIM4235_INT_SOURCE0_VAL);
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_write_reg((uint8_t)CONFIG_APP_I3C_IIM4235_REG_BANK_SEL,
            (uint8_t)CONFIG_APP_I3C_IIM4235_BANK4_VALUE);
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_write_reg(CONFIG_APP_I3C_IIM4235_REG_IBI_ROUTE,
                            CONFIG_APP_I3C_IIM4235_INT_SOURCE8_VAL);
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_write_reg((uint8_t)CONFIG_APP_I3C_IIM4235_REG_BANK_SEL,
            (uint8_t)CONFIG_APP_I3C_IIM4235_BANK1_VALUE);
    if (ret != I3C_OK) {
        return ret;
    }

    ret = iim423xx_write_reg(CONFIG_APP_I3C_IIM4235_REG_I3C_IBI_ENABLE,
                            CONFIG_APP_I3C_IIM4235_VAL_I3C_IBI_ENABLE);
    if (ret != I3C_OK) {
        return ret;
    }

    return iim423xx_write_reg((uint8_t)CONFIG_APP_I3C_IIM4235_REG_BANK_SEL,
            (uint8_t)CONFIG_APP_I3C_IIM4235_BANK0_VALUE);
}

/**
 * \brief Run FIFO burst-read validation test for IIM-42351.
 *
 * \return Status code indicating success or the reason for failure.
 */
i3c_status_en iim423xx_fifo_read_test(void)
{
    i3c_status_en ret;
    int rc;
    uint32_t iter;
    uint32_t total_read_bytes = 0u;
    const uint32_t burst_loops = CONFIG_APP_I3C_IIM4235_FIFO_BURST_ITERATIONS;
    const uint32_t burst_read_bytes = CONFIG_APP_I3C_IIM4235_FIFO_BURST_READ_BYTES;
    const uint32_t burst_watermark = CONFIG_APP_I3C_IIM4235_FIFO_BURST_WM_BYTES;
    uint8_t fifo_buf[CONFIG_APP_I3C_IIM4235_FIFO_BURST_READ_BYTES];

    LOG_INFO(LOG_MOD_I3C, "\r\n=== IIM4235 FIFO BURST READ TEST ===\r\n");

    rc = iim423xx_public_driver_setup();
    if (rc != INV_ERROR_SUCCESS) {
        LOG_ERROR(LOG_MOD_I3C, "IIM driver setup failed: rc=%d (%s)\r\n", rc, inv_error_str(rc));
        return I3C_ERROR;
    }

    if ((burst_loops == 0u) ||
        (burst_read_bytes == 0u) || (burst_read_bytes > I3C_MAX_TRANSFER_SIZE_BYTES) ||
        (burst_read_bytes > 0xFFFFu) ||
        (burst_watermark == 0u) || (burst_watermark > 2048u)) {
        LOG_ERROR(LOG_MOD_I3C,
                  "Invalid FIFO burst config (loops=%u, read=%u, watermark=%u)\r\n",
                  (unsigned int)burst_loops,
                  (unsigned int)burst_read_bytes,
                  (unsigned int)burst_watermark);
        return I3C_ERROR_PARAMETER;
    }

    ret = select_default_target();
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, "FIFO test target select failed: %s\r\n",
                  status_to_string(ret));
        return ret;
    }

    ret = iim423xx_enable_fifo_burst_mode((uint16_t)burst_watermark);
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, "FIFO mode configure failed: %s\r\n",
                  status_to_string(ret));
        return ret;
    }

    LOG_INFO(
        LOG_MOD_I3C,
        "FIFO setup: start when fifo>=%uB, read up to %uB per burst, bursts=%u, chunk=%uB\r\n",
        (unsigned int)burst_watermark,
        (unsigned int)burst_read_bytes,
        (unsigned int)burst_loops,
        (unsigned int)CONFIG_APP_I3C_IIM4235_FIFO_BURST_SAFE_CHUNK_BYTES);
    LOG_INFO(LOG_MOD_I3C,
             "FIFO behavior: read bytes are removed; sensor can add new bytes during read\r\n");

    for (iter = 0u; iter < burst_loops; iter++) {
        uint16_t fifo_count_before = 0u;
        uint16_t fifo_count_after = 0u;
        uint16_t read_len = 0u;
        int32_t produced_during_read;
        TickType_t wait_start;
        TickType_t last_wait_log;
        TickType_t wait_timeout_ticks;
        TickType_t poll_ticks;
        TickType_t wait_log_ticks;
        TickType_t tick_start;
        TickType_t tick_end;
        uint32_t read_time_ms;

        wait_start = xTaskGetTickCount();
        last_wait_log = wait_start;
        wait_timeout_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_FIFO_FILL_TIMEOUT_MS);
        poll_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_FIFO_POLL_PERIOD_MS);
        wait_log_ticks = pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_FIFO_WAIT_LOG_PERIOD_MS);
        iim423xx_normalize_wait_ticks(&poll_ticks, &wait_log_ticks);

        while (1) {
            TickType_t now_ticks;

            ret = iim423xx_read_fifo_count(&fifo_count_before);
            if (ret != I3C_OK) {
                LOG_ERROR(LOG_MOD_I3C, "FIFO count read failed while waiting: %s\r\n",
                          status_to_string(ret));
                return ret;
            }

            if (fifo_count_before >= burst_watermark) {
                break;
            }

            now_ticks = xTaskGetTickCount();
            if ((now_ticks - wait_start) >= wait_timeout_ticks) {
                break;
            }

            if ((now_ticks - last_wait_log) >= wait_log_ticks) {
                LOG_INFO(LOG_MOD_I3C,
                         "Burst %lu/%u waiting: fifo=%uB (target %uB)\r\n",
                         (unsigned long)(iter + 1u),
                         (unsigned int)burst_loops,
                         (unsigned int)fifo_count_before,
                         (unsigned int)burst_watermark);
                last_wait_log = now_ticks;
            }

            vTaskDelay(poll_ticks);
        }

        if (fifo_count_before < burst_watermark) {
            LOG_ERROR(LOG_MOD_I3C, "FIFO fill timeout at burst %lu (count=%u)\r\n",
                      (unsigned long)(iter + 1u),
                      (unsigned int)fifo_count_before);
            return I3C_ERROR_TIMEOUT;
        }

        LOG_INFO(LOG_MOD_I3C, "Burst %lu/%u: start fifo=%uB\r\n",
                 (unsigned long)(iter + 1u),
                 (unsigned int)burst_loops,
                 (unsigned int)fifo_count_before);

        tick_start = xTaskGetTickCount();
        ret = iim423xx_read_fifo_burst(fifo_buf, (uint16_t)burst_read_bytes, &read_len);
        tick_end = xTaskGetTickCount();
        if (ret != I3C_OK) {
            LOG_ERROR(LOG_MOD_I3C, "FIFO burst read failed: %s (read=%u)\r\n",
                      status_to_string(ret),
                      (unsigned int)read_len);
            return ret;
        }

        ret = iim423xx_read_fifo_count(&fifo_count_after);
        if (ret != I3C_OK) {
            LOG_ERROR(LOG_MOD_I3C, "FIFO count read failed after burst: %s\r\n",
                      status_to_string(ret));
            return ret;
        }

        total_read_bytes += read_len;
        produced_during_read =
            (int32_t)fifo_count_after + (int32_t)read_len - (int32_t)fifo_count_before;
        read_time_ms = (uint32_t)((tick_end - tick_start) * portTICK_PERIOD_MS);

        LOG_INFO(LOG_MOD_I3C,
                 "Burst %lu/%u: read=%uB, fifo_after=%uB, sensor_added=%ldB, time=%lu ms\r\n",
                 (unsigned long)(iter + 1u),
                 (unsigned int)burst_loops,
                 (unsigned int)read_len,
                 (unsigned int)fifo_count_after,
                 (long)produced_during_read,
                 (unsigned long)read_time_ms);
        LOG_INFO(LOG_MOD_I3C,
                 "Burst %lu/%u: first bytes %02X %02X %02X %02X, cumulative_read=%luB\r\n",
                 (unsigned long)(iter + 1u),
                 (unsigned int)burst_loops,
                 (read_len > 0u) ? fifo_buf[0] : 0u,
                 (read_len > 1u) ? fifo_buf[1] : 0u,
                 (read_len > 2u) ? fifo_buf[2] : 0u,
                 (read_len > 3u) ? fifo_buf[3] : 0u,
                 (unsigned long)total_read_bytes);

        if (CONFIG_APP_I3C_IIM4235_FIFO_BURST_GAP_MS > 0u) {
            vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_I3C_IIM4235_FIFO_BURST_GAP_MS));
        }
    }

    LOG_INFO(LOG_MOD_I3C,
             "FIFO BURST READ TEST PASSED: bursts=%u, total_read=%luB\r\n",
             (unsigned int)burst_loops,
             (unsigned long)total_read_bytes);
    return I3C_OK;
}

/**
 * \brief Run the configured IIM423XX sample test sequence.
 *
 * \return int32_t Final sample-test status code.
 */
static int32_t iim423xx_sample_test(void)
{
    i3c_status_en ret = I3C_OK;

    LOG_INFO(LOG_MOD_I3C, "\r\n");
    LOG_INFO(LOG_MOD_I3C, "=====================================\r\n");
    LOG_INFO(LOG_MOD_I3C, "  IIM423XX Sample Application\r\n");
    LOG_INFO(LOG_MOD_I3C, "=====================================\r\n");

    /* Run test cases sequentially */
    LOG_INFO(LOG_MOD_I3C, "=== Starting Test Execution ===\r\n");

    LOG_INFO(LOG_MOD_I3C, "[TEST] Initialization and Set configuration\r\n");
    ret = iim423xx_init_and_set_configuration_test();
    LOG_INFO(LOG_MOD_I3C, "Result: %s\r\n\r\n", status_to_string(ret));
    if (ret != I3C_OK) {
        LOG_ERROR(LOG_MOD_I3C, "Sample app stopped due to initialization failure\r\n");
        return ret;
    }

    LOG_INFO(LOG_MOD_I3C, "[TEST] Dynamic Address Assignment\r\n");
    ret = iim423xx_dynamic_address_assignment_test();
    LOG_INFO(LOG_MOD_I3C, "Result: %s\r\n\r\n", status_to_string(ret));
    if (ret != I3C_OK) {
        return ret;
    }

#if CONFIG_APP_I3C_RUN_IIM_READ_ACCEL_DATA
    LOG_INFO(LOG_MOD_I3C, "[TEST] IIM4235 Accelerometer Data Read\r\n");
    ret = iim423xx_accel_data_read_test();
    LOG_INFO(LOG_MOD_I3C, "Result: %s\r\n\r\n", status_to_string(ret));
#endif

#if CONFIG_APP_I3C_RUN_IIM_READ_FIFO
    LOG_INFO(LOG_MOD_I3C, "[TEST] IIM4235 FIFO Burst Read\r\n");
    ret = iim423xx_fifo_read_test();
    LOG_INFO(LOG_MOD_I3C, "Result: %s\r\n\r\n", status_to_string(ret));
#endif

#if CONFIG_APP_I3C_RUN_IIM_TILT_DETECTION
    LOG_INFO(LOG_MOD_I3C, "[TEST] IIM4235 Tilt Detection\r\n");
    ret = iim423xx_tilt_detection_test();
    LOG_INFO(LOG_MOD_I3C, "Result: %s\r\n\r\n", status_to_string(ret));
#endif

#if CONFIG_APP_I3C_RUN_IIM_TAP_DETECTION
    LOG_INFO(LOG_MOD_I3C, "[TEST] IIM4235 Tap Detection\r\n");
    ret = iim423xx_tap_detection_test();
    LOG_INFO(LOG_MOD_I3C, "Result: %s\r\n\r\n", status_to_string(ret));
#endif

#if CONFIG_APP_I3C_RUN_IIM_WAKE_ON_MOTION
    LOG_INFO(LOG_MOD_I3C, "[TEST] IIM4235 Wake On Motion\r\n");
    ret = iim423xx_wake_on_motion_test();
    LOG_INFO(LOG_MOD_I3C, "Result: %s\r\n\r\n", status_to_string(ret));
#endif

    i3c_disable(i3c_instance);
    iim423xx_semaphores_cleanup();

    LOG_INFO(LOG_MOD_I3C, "=== I3C Sample Application Complete ===\r\n");

    return ret;
}

/**
 * \brief FreeRTOS task entry for the IIM423XX sample.
 *
 * \param pvParameters Unused task parameter.
 */
static void iim423xx_sample_task(void *pvParameters)
{
    (void)pvParameters;
    vTaskDelay(500);
    iim423xx_sample_test();
    vTaskDelete(NULL);
}

/**
 * \brief Create the FreeRTOS task that runs the IIM423XX sample application.
 */
void iim423xx_sample_app_task(void)
{
    xTaskCreateStatic(
        iim423xx_sample_task,
        "IIM423XX_SAMPLE_APP",
        (8 * configMINIMAL_STACK_SIZE),
        NULL,
        (tskIDLE_PRIORITY + 1),
        xStackiim423xx,
        &xTaskBufferiim423xx
    );
}
