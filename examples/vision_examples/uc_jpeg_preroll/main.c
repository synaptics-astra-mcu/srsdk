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


/*******************************************************************************
*                          Include files
*******************************************************************************/

#include <assert.h>
#include "logger.h"
#include "board.h"
#include "timer.h"
#include "fw_tasks.h"
#include "uc_jpeg_preroll.h"
#include "io_expander.h"
#include "imgproc_wrapper.h"
#include "dma.h"
#include "aon.h"
#include "usb.h"
#include "pwr_mng.h"
#include "cdm_sense.h"
#include "syna_version.h"
#include "syna_system_init.h"
#include "irq.h"
#include "sense_data_flow.h"
#include "hw_init.h"

/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/

#define DEFAULT_STACK_DEPTH					(8 * configMINIMAL_STACK_SIZE)

/*******************************************************************************
*                          Variable declarations
*******************************************************************************/

static StackType_t  xStackAutonrun[DEFAULT_STACK_DEPTH];
static StaticTask_t xTaskBufferAutorun;

#if CONFIG_SENSOR_PS5416_PARALLEL
static volatile int g_lpsense_isr_status;
static void lp_sense_df_cb_handler(uint32_t status, uint32_t lps_dma_status, uint32_t dma_status, uint32_t fvf_status1)
{
    (void)lps_dma_status;
    (void)dma_status;
    (void)fvf_status1;

    LOG_INFO(LOG_MOD_LP_SENSE, "LP Sense DF Callback: status=0x%x\n", status);
    g_lpsense_isr_status = 1;
}
#endif

#if REMOVE_SEMIHOSTING_USAGE
    __asm(".global __use_no_semihosting\n\t");
#endif

#if !defined(__ARMCC_VERSION)
    __attribute__((cmse_nonsecure_entry))
    void dummy_veneer(void) {
    }
#endif

#if DISABLE_SCATTER_LOADING
    void $sub$$__scatterload(void) {}
#endif


const char *g3_wake_cause[] = { "N/A", "N/A", "N/A", "N/A", "LPP_TRIG0", "LPP_TRIG1", "LPP_TRIG2",
                                "LPP_TRIG3", "AON_I2C_TRIG1", "AON_I2C_TRIG2", "AON_I2C_TRIG3",
                                "AON_I2C_TRIG4", "TIMER1", "TIMER2", "TIMER3", "LP_GPI0_HIGH",
                                "LP_GPI1_HIGH", "LP_GPI2_HIGH", "LP_GPI3_HIGH", "LP_GPI0_LOW",
                                "LP_GPI1_LOW", "LP_GPI2_LOW", "LP_GPI3_LOW", "IMG_FRM_END",
                                "CDM_EVENT", "STAT_EVENT", "AUDIO_EVENT", "LPS_ERR",
                                "G1_TIMEOUT_ERR", "I2C_ERR", "M4_WATCHDOG" };

static io_exp_configs pi4ioe5v6416_exp_config = {0};


#if !CONFIG_MODULE_USB_USE_INTERNAL_TASK_BUFFERS

#if CFG_TUSB_DEBUG
#define USB_DEV_STACK_SIZE                  USB_DEFAULT_DEVICE_STACK_SIZE_DBG
#else
#define USB_DEV_STACK_SIZE                  USB_DEFAULT_DEVICE_STACK_SIZE
#endif

#define USB_DEVICE_TASK_PRIORITY            USB_DEFAULT_DEVICE_TASK_PRIORITY

size_t  g_usb_event_loop_stack_size = USB_DEFAULT_EVENT_LOOP_STACK_SIZE;
size_t  g_usb_device_stack_size = USB_DEV_STACK_SIZE;
uint8_t g_usb_device_task_priority = USB_DEVICE_TASK_PRIORITY;
uint8_t g_usb_event_loop_task_priority = USB_DEFAULT_EVENT_LOOP_TASK_PRIORITY;

#if configSUPPORT_STATIC_ALLOCATION
StackType_t  g_usb_event_loop_stack[USB_DEFAULT_EVENT_LOOP_STACK_SIZE];
StaticTask_t g_usb_event_loop_taskdef;
StackType_t  g_usb_device_stack[USB_DEV_STACK_SIZE];
StaticTask_t g_usb_device_taskdef;
#endif

#endif /* !CONFIG_MODULE_USB_USE_INTERNAL_TASK_BUFFERS */

/*******************************************************************************
*                          Function Macro Definitons
*******************************************************************************/

/**
 * \brief     initialize the USB instances and related system configurations:
 */
#define sys_usb_init() (usb_all_install())

/*******************************************************************************
*                          Function definitions
*******************************************************************************/

/**
 * \brief Resolves and logs the wake-up cause from Gear3 (G3) low-power state.
 *
 * This function reads the Gear3 wake-up cause mask and determines the source
 * of the wake-up event (e.g., GPIO, timer, I2C, CDM, etc.). It logs the
 * resolved wake-up source using a predefined mapping and optionally
 * triggers sensor power-off routines depending on the wake event.
 */
static inline void sys_resolve_wake_condition(void)
{
    int8_t bit_position;
    uint32_t g3_wake_causes_mask, aon_reset_cause_mask;

    g3_wake_causes_mask = pwr_mng_get_g3_wake_causes();
    LOG_INFO(LOG_MOD_AON, "Gear3 wake causes mask:  %x\n", g3_wake_causes_mask);

    bit_position = bitmask_to_bit_position(g3_wake_causes_mask);
    /*  Print wake event */
    if (bit_position < 4)   /* No bit "1" was found on bit-mask, this is full POR */
    {
        LOG_INFO(LOG_MOD_AON, "Gear3 wake-up cause:  %s\n", "None (Full POR)");
    } else {
        LOG_INFO(LOG_MOD_AON, "Gear3 wake-up cause:  %s\n", g3_wake_cause[bit_position]);
        if ((g3_wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_TIMER2_MASK)
            || (g3_wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_HIGH_MASK)
            || (g3_wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_LP_GPIO1_HIGH_MASK)
            || (g3_wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_LP_GPIO0_LOW_MASK)) {
            LOG_INFO(LOG_MOD_AON, "Going to power off the sensor \n");

            pi4ioe5v6416_exp_config.i2c_instance = board_get_i2c_instance();
            pi4ioe5v6416_exp_config.expander_type = PI4IOE5V6416;
            pi4ioe5v6416_exp_config.exp_slv_addr = CONFIG_IO_EXPANDER_SLV_ADDR;
            pi4ioe5v6416_exp_config.gpio_id = 5;
#if CONFIG_SENSOR_PS5416_PARALLEL
            hal_sense_register_isr_handler(lp_sense_df_cb_handler);
            irq_set_priority(LPSENSE_frm_prcssing_done_IRQn, 0);
            hal_sense_enable_isr(true);
            LOG_INFO(LOG_MOD_AON, "Waiting for LP Sense ISR to poweroff the sensor in blanking time\n");
            while (!g_lpsense_isr_status) {
                __WFI();
            }
            g_lpsense_isr_status = 0;
            hal_sense_enable_isr(false);
            irq_set_priority(LPSENSE_frm_prcssing_done_IRQn, IRQ_DEFAULT_INT_PRIORITY);

            pi4ioe5v6416_exp_config.value = 0;
#else
            pi4ioe5v6416_exp_config.value = 1;
#endif
            pi4ioe5v6416_exp_config.port = 1;

            io_exp_gpio_out_set(&pi4ioe5v6416_exp_config);
        }
        if(g3_wake_causes_mask & AON_MAIN_SM_WAKE_EVENT_CDM_EVENT_MASK) {
            st_image_sense_cdm_status image_sense_cdm_status;
            img_sense_cdm_get_status(&image_sense_cdm_status);
            LOG_INFO(LOG_MOD_LP_SENSE, "num_of_hotpix %d\n",
                image_sense_cdm_status.num_of_hotpix);
            LOG_INFO(LOG_MOD_LP_SENSE, "num_of_eros_hotpix %d\n",
                image_sense_cdm_status.num_of_eros_hotpix);
        }
    }
    aon_reset_cause_mask = pwr_mng_get_aon_reset_causes_mask();
    LOG_INFO(LOG_MOD_AON, "AON POR causes mask:  %x\n", aon_reset_cause_mask);
}

/**
 * \brief Application specific driver initialization
 */
static void app_driver_init(void)
{
    int32_t rc = ARM_DRIVER_OK;
    bool error_occured = false;

    /* Init system timers. */
    if ((rc = timer_init()) != ARM_DRIVER_OK) {
        LOG_INFO(LOG_MOD_TIMER, "timer_init() failed! rc = %d\n", rc);
        error_occured = true;
    }

    /* Init DMA controller instance 1. */
    if ((rc = dma_init(DMA_1)) != DMA_OK) {
        LOG_ERROR(LOG_MOD_DMA,"dma_init(DMA_INSTANCE_1) failed! rc = %d\n", rc);
        error_occured = true;
    }

    /* Init DMA controller instance 0. */
    if ((rc = dma_init(DMA_0)) != DMA_OK) {
        LOG_ERROR(LOG_MOD_DMA,"dma_init(DMA_INSTANCE_0) failed! rc = %d\n", rc);
        error_occured = true;
    }

    /* Init USB peripheral. */
    rc = sys_usb_init();
    if ((rc != ARM_DRIVER_OK) && (rc != USB_ERROR_NOT_CONNECTED)) {
        LOG_ERROR(LOG_MOD_USB,"sys_usb_init() failed! rc = %d\n",rc);
        error_occured = true;
    }

    /* Init image processing. */
    if ((rc = image_proc_init()) != IMAGE_PROC_RC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "image_proc_init() failed! rc = %d\n", rc);
        error_occured = true;
    }

    /* Init low-power sense module. */
    lp_sense_init();

    /* Power Management Initialization */
    if ((rc = pwr_mng_init()) != ARM_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "pwr_mng_init() failed! rc = %d\n", rc);
        error_occured = true;
    }

    if(error_occured != true) {
        LOG_INFO(LOG_MOD_SYSTEM, "Application drivers initialization complete without errors.\n");
    }
}

void app_register_services(void)
{
    uc_jpeg_preroll_register();
}

/**
 * \brief Main application entry point.
 */
int main(void)
{
    /* Initialize system drivers */
    syna_system_init();

    /* Configure app and board initialization sequence. */
    app_board_init();

    /* Initialize runtime logger from centralized service setup. */
    syna_logger_init();

    /* Initialize app specific drivers */
    app_driver_init();

    /* Create syna services task */
    syna_service_init();

    /* Print SDK version */
    sdk_version();

    /* Handle power management and wake-up cause. */
    sys_resolve_wake_condition();

#if CONFIG_APP_UC_AUTO_RUN
    /* Automatically creates and starts the jpeg preroll use case */
    xTaskCreateStatic((void*)uc_jpeg_preroll_autorun,   /* Task function */
                        "jpeg sample APP Create",       /* Task name (for debugging) */
                        DEFAULT_STACK_DEPTH,            /* Stack depth (in words) */
                        NULL,                           /* Task parameter */
                        UC_MANAGER_TASK_PRIORITY,       /* Task priority */
                        xStackAutonrun,                 /* Stack buffer */
                        &xTaskBufferAutorun             /* Task control block (TCB) */
                    );
#endif

    /* Schedules idle and user tasks */
    vTaskStartScheduler();

    /* Should never reach here, ensures control never returns */
    assert(0);

    return 0;
}
