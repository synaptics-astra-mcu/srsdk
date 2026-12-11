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
* \file    lp_disp_lcdc.h
*
* \brief   This file contains the LP_DISP LCDC wrapper API used to bridge
*          the system manager display module to the LCDC driver.
*
*/

#ifndef _LP_DISP_LCDC_H_
#define _LP_DISP_LCDC_H_

#include <stdint.h>

/**
 * \brief Initialize the LCDC display path and start output if needed.
 *
 * On the first call, this initializes the display pipeline, pushes
 * the boot pattern frame, and starts the LCDC. On later calls, it transfers
 * display ownership back to the M52 side.
 *
 * \param[in] initial_pattern Pattern ID to display on first initialization.
 *
 * \return MV_LCDC_OK on success, or an error code from the LCDC layer.
 */
int lp_disp_lcdc_init(int initial_pattern);

/**
 * \brief Suspend the LCDC device and hand display ownership to the A55.
 *
 * \return 0 on success, 1 on failure.
 */
unsigned int lp_disp_lcdc_suspend(void);

/**
 * \brief Resume the LCDC device and arm the resume-sync handshake.
 *
 * \return 0 on success, 1 on failure.
 */
unsigned int lp_disp_lcdc_resume(void);

/**
 * \brief Update the pattern currently displayed by the LCDC wrapper.
 *
 * \param[in] pattern_type Pattern identifier understood by the frame generator.
 */
void lp_disp_lcdc_update_pattern(int pattern_type);

/**
 * \brief Get current interrupt count from the LCDC device.
 *
 * \return Current interrupt count, or 0 if device not initialized.
 */
uint32_t lp_disp_lcdc_get_interrupt_count(void);

/**
 * \brief Perform software-only LCDC setup.
 *
 * Creates the LCDC device and configuration context and, when RPMsg
 * support is enabled, starts the display RPMsg integration task.
 *
 * \return MV_LCDC_OK on success, or a negative error code on failure.
 */
int lp_disp_lcdc_sw_init(void);

#endif //_LP_DISP_LCDC_H_
