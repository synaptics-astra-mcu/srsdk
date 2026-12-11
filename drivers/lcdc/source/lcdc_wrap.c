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
* \file    lcdc_wrap.c
*
* \brief   This file contains the wrapper function implementation for the
*          LCDC driver, providing device creation, initialization, and
*          start/stop operations at a higher level of abstraction.
*
*/

#include "com_type.h"
#include "avio.h"
#include "framequeue.h"
#include "lcdc_bcm.h"
#include "lcdc.h"
#include "lcdc_device.h"
#include "lcdc_fb.h"
#include "lcdc_dhub.h"
#include "lcdc_log.h"
#include "lcdc_wrap.h"
#include "lcdc_hal.h"
#include "lcdc_shm.h"
#include "dhub_hal.h"
#include "lp_disp.h"
#include "syna_device.h"
#include "klamath_intr.h" 

#define LCDC_MCU_IRQ  (IRQ_mcu2soc_36 + IRQ_SOC2MCU_dhub_avio0_0)

/* Structure to pass context to interrupt handler */
typedef struct {
    lcdc_device_t *dev;
    lcdc_display_config_t *dCfg;
} lcdc_irq_context_t;

/* Global LCDC IRQ context */
static lcdc_irq_context_t g_lcdc_irq_context = {0};

#define LCDC_RESUME_SYNC_INTR_THRESHOLD  2
static volatile bool g_lcdc_resume_sync_pending = false;
static volatile unsigned int g_lcdc_resume_sync_target_intr = 0;

void lcdc_arm_resume_sync(bool enable)
{
    g_lcdc_resume_sync_pending = enable;
    if (enable) {
        unsigned int base_intr = 0;
        if (g_lcdc_irq_context.dev != NULL) {
            base_intr = g_lcdc_irq_context.dev->interrupt_count;
        }
        g_lcdc_resume_sync_target_intr =
            base_intr + LCDC_RESUME_SYNC_INTR_THRESHOLD;
    } else {
        g_lcdc_resume_sync_target_intr = 0;
    }
}

uint32_t lcdc_enable_irq(int enable)
{
    IRQn_Type intr_idx = IRQ_mcu2soc_36 + IRQ_SOC2MCU_dhub_avio0_0;
    if (enable == 1) {
        NVIC_EnableIRQ((IRQn_Type)intr_idx);
    } else {
        NVIC_DisableIRQ((IRQn_Type)intr_idx);
    }
    return 0;
}

unsigned int lcdc_set_power(lcdc_device_t *dev, unsigned int power_state)
{
    if (power_state == LCDC_POWER_RESUME) {
        dev->updateCfg = 1;
        lcdc_enable_irq(1);
        return 0;
    }
    if (power_state == LCDC_POWER_SUSPEND) {
        lcdc_enable_irq(0);
        DISP_LOG_INFO("DISP:switch2A55[%d]\r\n", dev->interrupt_count);
        return 0;
    }

    return 1;
}

lcdc_device_t* lcdc_create_dev(void)
{
    lcdc_device_t *dev;

    dev = (lcdc_device_t *)GaloisMalloc(sizeof(lcdc_device_t));
    if (dev == NULL) {
        LOG_ERROR(LOG_MOD_LCDC, "%s: Failed to allocate lcdc_device_t \r\n", __func__);
        return NULL;
    }
    if (LCDC_BCM_Init_Resources(&(dev->res)) != MV_LCDC_OK) {
        GaloisFree(dev);
        LOG_ERROR(LOG_MOD_LCDC, "%s: Failed to initialize BCM resources \r\n", __func__);
        return NULL;
    }

    /* Initialize device structure */
    dev->base_addr = LCDC2_REG_BASE;
    dev->dmaRID_Y_R = avioDhubChMap_vpp128b_LCDC2_Y_R;
    dev->dmaRID_C_R = avioDhubChMap_vpp128b_LCDC2_C_R;
    dev->dhubID = (int)(uintptr_t)(&VPP_dhubHandle);
    dev->intrID = avioDhubSemMap_vpp128b_vpp_intr0;
    dev->intrNo = BCMQMap_VPP_event5;
    dev->interrupt_count = 0;
    dev->underrun_count = 0;
    dev->m_srcfmt = RGB888_CONFIG1;
    dev->m_order = 0;
    dev->m_1bpp_scl = LCDC_SCALE_HV;
    dev->content_width = 320;
    dev->content_height = 240;
    dev->previous_frame = NULL;
    dev->current_frame = NULL;
    dev->updateCfg = 0;
    dev->res.bcm_buffers.current = NULL;
    dev->res.dma_config_queues.current = NULL;
    dev->res.bcm_config_queues.current = NULL;
    dev->res.bcm_enable = 1;
    dev->res.bcm_autopush_en = 1;
    dev->previous_frame = NULL;
    dev->current_frame = NULL;

    /*reset frame queues*/
    frmq_reset(&(dev->inputq));
    frmq_reset(&(dev->outputq));

    MV_OSAL_Mutex_Create(&(dev->res.lock));
    return dev;
}

lcdc_display_config_t* lcdc_alloc_dispCfg(void)
{
    lcdc_display_config_t *dCfg;
    dCfg = (lcdc_display_config_t *)GaloisMalloc(sizeof(lcdc_display_config_t));
    return dCfg;
}

void LCDC_IRQ_Handler(void) {
    /* Get context from global variable - ISRs can't receive parameters from hardware */
    lcdc_irq_context_t *ctx = &g_lcdc_irq_context;
    int instat, intrID;
    HDL_semaphore *pSemHandle = dhub_semaphore(&VPP_dhubHandle.dhub);

    /* Initialize intrID to the expected LCDC interrupt */
    intrID = avioDhubSemMap_vpp128b_vpp_intr0;

    /* check avio0 interrupt status to figure out which CPCB interrupt */
    instat = semaphore_chk_full(pSemHandle, -1);

    if (instat & (1 << intrID)){
        semaphore_pop(pSemHandle, intrID, 1);
        semaphore_clr_full(pSemHandle, intrID);
        if(ctx->dev != NULL) {
            lcdc_irq(ctx->dev, ctx->dCfg);
            if (g_lcdc_resume_sync_pending &&
                ctx->dev->interrupt_count >= g_lcdc_resume_sync_target_intr) {
                g_lcdc_resume_sync_pending = false;
                /* DISP_LOG_INFO("DISP:DBG resume-sync threshold reached (cur=%d target=%u)\r\n",
                                  ctx->dev->interrupt_count, g_lcdc_resume_sync_target_intr); */
                g_lcdc_resume_sync_target_intr = 0;
                lp_disp_resume_sync_from_isr();
            }
        }
        instat &= ~(1 << intrID);
    }
    if (instat != 0) {
        unsigned int pending = (unsigned int)instat;

        /* already handled vpp_intr0 and skip CH2 */
        pending &= ~(1U << (unsigned int)intrID);
        pending &= ~(1U << (unsigned int)avioDhubSemMap_vpp128b_CH2_intr);

        while (pending != 0U) {
            int i = (int)__builtin_ctz(pending);
            semaphore_pop(pSemHandle, i, 1);
            semaphore_clr_full(pSemHandle, i);
            pending &= (pending - 1U);
        }
    }
}

void lcdc_set_irq_context(lcdc_device_t *dev, lcdc_display_config_t *dCfg) 
{
    IRQn_Type intr_idx = IRQ_mcu2soc_36 + IRQ_SOC2MCU_dhub_avio0_0;
    
    /* Set up global interrupt context */
    g_lcdc_irq_context.dev = dev;
    g_lcdc_irq_context.dCfg = dCfg;
}

void lcdc_wrap_start(lcdc_device_t* dev, lcdc_display_config_t *dispcfg)
{
    /* Should be invoked once, during the first start of the LCDC display path.
     * Perform software-only initialization of the VPP DHUB backend.*/
    lcdc_dhub_hw_init(true); 

    lcdc_set_irq_context(dev, dispcfg);
    lcdc_enable_irq(1);
    LCDC_BCM_SCHED_SetMux(LCDC_BCM_QID, dev->intrNo);
    lcdc_semaintr_enable(avioDhubSemMap_vpp128b_vpp_intr0, 1);
    lcdc_semaintr_enable(avioDhubSemMap_vpp128b_vpp_intr15, 0);
    lcdc_wrap_trigger_cfg(dev);
}

void lcdc_wrap_stop(lcdc_device_t *dev)
{
    if (dev == NULL) {
        return;
    }

    lcdc_stop(dev);

    CLEAR_2NDDMA(&VPP_dhubHandle, dev->dmaRID_Y_R);
    CLEAR_2NDDMA(&VPP_dhubHandle, dev->dmaRID_C_R);

    lcdc_dlr_clearTg(dev);
    lcdc_dlr_clearClient(dev, LCDC_PIXFMT_1BPP);

    DhubChannelClear(&VPP_dhubHandle.dhub, dev->dmaRID_Y_R, NULL);
    DhubChannelClear(&VPP_dhubHandle.dhub, dev->dmaRID_C_R, NULL);

    LCDC_BCM_SCHED_QueueFlush(LCDC_BCM_QID);
}

/**
 * \brief Set LCDC device update configuration flag
 * \param[in] dev LCDC device pointer
 */
void lcdc_wrap_trigger_cfg(lcdc_device_t *dev)
{
    if (dev != NULL) {
        dev->updateCfg = 1;
    }
}
