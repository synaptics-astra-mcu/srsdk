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
* \file    lcdc_wrap.h
*
* \brief   This file contains wrapper functions for the LCDC driver,
*          providing device creation, initialization, and start/stop operations
*          at a higher level of abstraction.
*
*/

#ifndef _LCDC_WRAP_H_
#define _LCDC_WRAP_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "lcdc.h"

/***************************************************************************//**
* \defgroup group_lcdc_wrap_driver LCDC Wrapper
* \ingroup  group_lcdc_driver
* \{
*
* The LCDC Wrapper module provides higher-level convenience functions for
* LCDC device management, including device allocation, initialization,
* and start/stop operations.
*
*/

/*******************************************************************************
 *                              Functions
 *******************************************************************************/

/**
* \defgroup group_lcdc_wrap_functions Wrapper Functions
* \ingroup group_lcdc_wrap_driver
* \{
* \brief LCDC wrapper API functions
*/

/**
 * \brief Allocate and initialize a new LCDC device instance.
 *
 * Allocates memory for an LCDC device structure (lcdc_device_t) and initializes
 * all fields to their defaults. This includes setting up BCM resources, frame
 * queues, and a protection mutex for thread-safe operations.
 *
 * \return Pointer to the newly created and initialized device on success,
 *         NULL on memory allocation failure or BCM resource initialization failure.
 *
 * \see lcdc_create(), lcdc_deinitialize()
 *
 * \ingroup group_lcdc_wrap_functions
 */
lcdc_device_t* lcdc_create_dev(void);

/**
 * \brief Allocate an LCDC display configuration structure.
 *
 * Allocates memory for an LCDC display configuration structure (lcdc_display_config_t).
 * The caller is responsible for populating all configuration fields before passing
 * the structure to lcdc_wrap_start().
 *
 * \return Pointer to the newly allocated configuration structure, or NULL on
 *         memory allocation failure.
 *
 * \see lcdc_create(), lcdc_wrap_start()
 *
 * \ingroup group_lcdc_wrap_functions
 */
lcdc_display_config_t* lcdc_alloc_dispCfg(void);

/**
 * \brief Start LCDC display output with the given configuration.
 *
 * Initializes and starts the LCDC hardware for display operations using the
 * provided configuration. This includes:
 * - Performing one-time initialization of the VPP DHUB backend on the first call
 * - Registering the IRQ context
 * - Enabling the LCDC interrupt
 * - Programming the BCM scheduler trigger event
 * - Enabling the VPP semaphore interrupt
 * - Issuing initial configuration update to hardware
 *
 * \param[in] dev    LCDC device handle.
 * \param[in] config Display configuration to apply.
 *
 * \see lcdc_wrap_stop(), lcdc_start()
 *
 * \ingroup group_lcdc_wrap_functions
 */
void lcdc_wrap_start(lcdc_device_t* dev, lcdc_display_config_t *dispcfg);

/**
 * \brief Stop LCDC display output and flush all pending DMA operations.
 *
 * Stops the LCDC hardware and performs the following cleanup operations:
 * - Clears the 2D DMA channels for Y and C planes
 * - Clears the DLR timing generator and client registers
 * - Clears dHub channels
 * - Flushes the BCM scheduler queue
 *
 * \param[in] dev LCDC device handle. No-op if NULL.
 *
 * \see lcdc_wrap_start()
 *
 * \ingroup group_lcdc_wrap_functions
 */
void lcdc_wrap_stop(lcdc_device_t *dev);

/**
 * \brief Mark the device configuration as pending a hardware update.
 *
 * Sets the updateCfg flag on the device, causing the next interrupt handler
 * invocation to re-apply the display configuration to the LCDC hardware.
 *
 * \param[in] dev LCDC device handle. No-op if NULL.
 *
 * \ingroup group_lcdc_wrap_functions
 */
void lcdc_wrap_trigger_cfg(lcdc_device_t *dev);

/**
 * \brief Enable or disable the LCDC dHub AVIO interrupt.
 *
 * Controls the interrupt enable state for the dHub AVIO0 interrupt line,
 * calling either NVIC_EnableIRQ or NVIC_DisableIRQ.
 *
 * \param[in] enable 1 to enable the interrupt, 0 to disable.
 *
 * \return Always returns 0.
 *
 * \ingroup group_lcdc_wrap_functions
 */
uint32_t lcdc_enable_irq(int enable);

/**
 * \brief Transfer display ownership between the M52 and A55 processors.
 *
 * Controls which processor drives the LCDC update path, enabling power
 * management and CPU switching scenarios. Use the LCDC_POWER_* constants
 * defined in lcdc.h for the power_state parameter.
 *
 * \param[in] dev        LCDC device handle.
 * \param[in] power_state LCDC power state selector:
 *     - LCDC_POWER_SUSPEND: Disable the LCDC IRQ and hand off control to A55.
 *     - LCDC_POWER_RESUME:  Re-enable the LCDC IRQ and resume M52 control.
 *
 * \return 0 on success, 1 if the power_state selector is invalid.
 *
 * \ingroup group_lcdc_wrap_functions
 */
unsigned int lcdc_set_power(lcdc_device_t *dev, unsigned int power_state);

/**
 * \brief Enable or disable the LCDC resume-sync one-shot gate.
 *
 * When enabled, this function snapshots the current LCDC interrupt count and
 * sets a target count equal to:
 *   current_count + LCDC_RESUME_SYNC_INTR_THRESHOLD.
 * The LCDC IRQ handler checks this target on each interrupt; once the count
 * reaches or exceeds the target, it calls lp_disp_resume_sync_from_isr() once
 * and auto-disables the gate.
 *
 * When disabled, any pending resume-sync request is cleared immediately.
 *
 * \param[in] enable true to arm the one-shot resume-sync gate, false to clear it.
 *
 * \ingroup group_lcdc_wrap_functions
 */
void lcdc_arm_resume_sync(bool enable);

/** \} */  /* end of group_lcdc_wrap_functions */
/** \} */  /* end of group_lcdc_wrap_driver */

#ifdef __cplusplus
}
#endif

#endif
