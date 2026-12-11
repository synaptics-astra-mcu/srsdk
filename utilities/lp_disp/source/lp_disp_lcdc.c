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
* \file    lp_disp_lcdc.c
*
 * \brief   This file contains the LP_DISP LCDC wrapper functions used to
*          bridge the system manager display module to the LCDC driver.
*
*/

#include <string.h>
#include <stdbool.h>
#include "rpmsg/lp_disp_rpmsg.h"
#include "lp_disp_lcdc.h"
#include "lp_disp_frame.h"
#include "logger.h"
#include "lcdc.h"

typedef struct {
    lcdc_device_t *dev;
    lcdc_display_config_t *cfg;
    bool initialized;
} lp_disp_lcdc_ctx_t;

/* Private display runtime context used by sys_mng display wrappers. */
static lp_disp_lcdc_ctx_t s_lp_disp_lcdc_ctx = {
    .dev = NULL,
    .cfg = NULL,
    .initialized = false,
};

/**
 * \brief Initialize the LCDC display path and start output if needed.
 *
 * On the first call, this initializes the display pipeline, pushes the
 * boot pattern frame, and starts the LCDC. On later calls, it transfers
 * display ownership back to the M52 side.
 *
 * \param[in] initial_pattern Pattern ID to display on first initialization.
 *
 * \return MV_LCDC_OK on success, or an error code from the LCDC layer.
 */
int lp_disp_lcdc_init(int initial_pattern)
{
    int ret = MV_LCDC_OK;
    if(!s_lp_disp_lcdc_ctx.initialized) {
        ret = lp_disp_frame_pushframe(s_lp_disp_lcdc_ctx.dev,
                      s_lp_disp_lcdc_ctx.cfg->timing.width/2,
                      s_lp_disp_lcdc_ctx.cfg->timing.height/2,
                      LCDC_SCALE_HV,
                      initial_pattern,
                      LCDC_PIXFMT_1BPP);
        if(ret == MV_LCDC_OK) {
            lcdc_start(s_lp_disp_lcdc_ctx.dev, s_lp_disp_lcdc_ctx.cfg);
            s_lp_disp_lcdc_ctx.initialized = true;
        }
    }
    else {
        lcdc_resume(s_lp_disp_lcdc_ctx.dev);
    }
    return ret;
}

/**
 * \brief Suspend the LCDC device and hand display ownership to the A55.
 *
 * \return 0 on success, 1 on failure.
 */
unsigned int lp_disp_lcdc_suspend(void)
{
    return lcdc_suspend(s_lp_disp_lcdc_ctx.dev);
}

/**
 * \brief Resume the LCDC device and arm the resume-sync handshake.
 *
 * \return 0 on success, 1 on failure.
 */
unsigned int lp_disp_lcdc_resume(void)
{
    return lcdc_resume(s_lp_disp_lcdc_ctx.dev);
}

/**
 * \brief Update currently displayed LP pattern.
 *
 * \param[in] pattern_type Pattern selector ID.
 */
void lp_disp_lcdc_update_pattern(int pattern_type)
{
    if (s_lp_disp_lcdc_ctx.dev != NULL) {
        lp_disp_frame_pushframe(s_lp_disp_lcdc_ctx.dev,
                            s_lp_disp_lcdc_ctx.cfg->timing.width/2,
                            s_lp_disp_lcdc_ctx.cfg->timing.height/2,
                            LCDC_SCALE_HV,
                            pattern_type,
                            LCDC_PIXFMT_1BPP);
    }
}

/**
 * \brief Read current LCDC interrupt counter for LP display device.
 *
 * \return Interrupt count when device is initialized, otherwise 0.
 */
uint32_t lp_disp_lcdc_get_interrupt_count(void)
{
    if (s_lp_disp_lcdc_ctx.dev != NULL) {
        return lcdc_get_interrupt_count(s_lp_disp_lcdc_ctx.dev);
    }
    return 0;
}

/**
 * \brief Perform software-only initialization for LP display LCDC context.
 *
 * Creates LCDC device/config context and starts RPMsg integration when enabled.
 *
 * \return MV_LCDC_OK on success, or LCDC error code on failure.
 */
int lp_disp_lcdc_sw_init(void)
{
    int ret;
    ret = lcdc_create(&s_lp_disp_lcdc_ctx.dev, &s_lp_disp_lcdc_ctx.cfg);
    if (ret != MV_LCDC_OK) {
        LOG_ERROR(LOG_MOD_LCDC, "[lp_disp_lcdc_sw_init] ERROR: lcdc_create failed (%d)\r\n", ret);
        return ret;
    }
    LOG_INFO(LOG_MOD_LCDC,"[lp_disp_lcdc_sw_init] OK: dev=%p dCfg=%p\r\n", s_lp_disp_lcdc_ctx.dev, s_lp_disp_lcdc_ctx.cfg);

#ifdef CONFIG_MODULE_DISP_RPMSG_ENABLED
    /* Initialize display RPMsg communication */
    lp_disp_rpmsg_init();
#endif

    return MV_LCDC_OK;
}

/* ======================== RPmsg Display Integration ======================== */

/**
 * \brief Apply display configuration from Linux to the MCU LCDC.
 *
 * Updates only timing-related fields; format remains 1bpp for the boot
 * pattern.
 *
 * \param[in] config Panel display config message from Linux.
 * \return 0 on success, negative on failure.
 */
int lp_disp_lcdc_apply_config(const lp_disp_rpmsg_cfg_msg_t *config)
{
    if (!config) {
        LOG_ERROR(LOG_MOD_LCDC, "[LP_DISP] Invalid display config\n");
        return -1;
    }

    if (!s_lp_disp_lcdc_ctx.dev || !s_lp_disp_lcdc_ctx.cfg) {
        LOG_ERROR(LOG_MOD_LCDC, "[LP_DISP] LCDC not initialized\n");
        return -2;
    }

    LP_DISP_RPMSG_LOG("[LP_DISP] Applying config: %ux%u\n",
             config->xres, config->yres);

    /* Resolution - update active display area */
    s_lp_disp_lcdc_ctx.cfg->timing.width = config->xres;
    s_lp_disp_lcdc_ctx.cfg->timing.height = config->yres;

    LP_DISP_RPMSG_LOG("[LP_DISP] Config updated (applied on next lcdc_start)\n");

    return 0;  /* Success */
}
