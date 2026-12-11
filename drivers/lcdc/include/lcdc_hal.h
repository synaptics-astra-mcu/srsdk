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
* \file    lcdc_hal.h
*
* \brief   This file contains the HAL definitions
*          for the LCDC driver, including low-level hardware interface functions
*          and register access macros.
*
*/

#ifndef _LCDC_HAL_H_
#define _LCDC_HAL_H_

#ifdef __cplusplus
extern "C" {
#endif

/***************************************************************************//**
* \defgroup group_lcdc_hal_driver LCDC HAL
* \ingroup  group_lcdc_driver
* \{
*
* The LCDC HAL module provides low-level hardware abstraction and control for
* the LCDC peripheral, including interrupt management, reset operations, and
* register access utilities.
*
*/

/*******************************************************************************
 *                              Macros
 *******************************************************************************/

/** \brief Interrupt flag for frame start event. */
#define INT_FRAME_START 1

/** \brief Interrupt flag for frame done event. */
#define INT_FRAME_DONE  2

/** \brief Interrupt flag for underrun event. */
#define INT_UNDERRUN    4

/** \brief LCDC DSI command mode enable flag. */
#define LCDC_DSI_CMD_MODE   (1 << 14)

/** \brief LCDC tearing effect (TE) signal wait flag. */
#define LCDC_WAIT_FOR_TE    (1 << 15)

/** \brief Write 32-bit value to memory-mapped register. */
#define BFM_HOST_Bus_Write32(offset, val)       (*(volatile unsigned int*)(offset) = (val))

/** \brief Read 32-bit value from memory-mapped register. */
#define BFM_HOST_Bus_Read32(offset, holder)     (*(unsigned int*)(holder) = *(volatile unsigned int*)(offset))

/*******************************************************************************
 *                              Functions
 *******************************************************************************/

/**
* \defgroup group_lcdc_hal_functions HAL Functions
* \ingroup group_lcdc_hal_driver
* \{
* \brief Low-level LCDC hardware control functions
*/

/**
 * \brief Enable LCDC interrupt generation at the hardware level.
 *
 * Unmasks the LCDC interrupt in the VPP interrupt controller so that
 * display events (frame start, frame done, underrun) can be signalled
 * to the interrupt handler.
 *
 * \ingroup group_lcdc_hal_functions
 */
void lcdc_interrupt_enable(void);

/**
 * \brief Issue a software reset to the LCDC instance.
 *
 * Toggles the software reset bit in the LCDC control register for the
 * instance identified by \p sel, restoring all registers to their defaults.
 *
 * \param[in] sel LCDC instance selector (0-based index).
 *
 * \ingroup group_lcdc_hal_functions
 */
void lcdc_sw_reset(unsigned int sel);

/**
 * \brief Write a 32-bit value to an LCDC register.
 *
 * Performs a memory-mapped 32-bit register write at the address computed
 * from the device base address and the given offset.
 *
 * \param[in] dev  LCDC device handle (provides the register base address).
 * \param[in] addr Register offset address.
 * \param[in] val  Value to write.
 *
 * \ingroup group_lcdc_hal_functions
 */
void lcdc_writel(lcdc_device_t *dev, unsigned long addr, unsigned long val);

/**
 * \brief Configure the LCDC display layer renderer (DLR) registers.
 *
 * Programs the timing, resolution, pixel format, sync polarity, and DMA
 * channel settings in the DLR hardware from the supplied display configuration.
 *
 * \param[in] dev     LCDC device handle.
 * \param[in] dispcfg Display configuration to apply.
 *
 * \ingroup group_lcdc_hal_functions
 */
void lcdc_config_dlr(lcdc_device_t *dev, lcdc_display_config_t *dispcfg);

/**
 * \brief LCDC interrupt service handler.
 *
 * Processes the current display interrupt by performing the following operations:
 * - Advancing the frame buffer state machine
 * - Triggering the next DMA transfer
 * - Recycling the completed frame
 * - Incrementing interrupt and underrun counters on the device
 *
 * \param[in] dev  LCDC device handle.
 * \param[in] dCfg Active display configuration.
 *
 * \ingroup group_lcdc_hal_functions
 */
void lcdc_irq(lcdc_device_t *dev, lcdc_display_config_t *dCfg);

/**
 * \brief Stop LCDC hardware and disable active display output.
 *
 * Clears the display enable bit in the DLR control register, halting
 * pixel output and DMA activity immediately.
 *
 * \param[in] dev LCDC device handle.
 *
 * \ingroup group_lcdc_hal_functions
 */
void lcdc_stop(lcdc_device_t *dev);

/**
 * \brief Clear the DLR timing generator registers.
 *
 * Resets all horizontal and vertical timing registers (sync pulse width,
 * back/front porches, active area) to zero, disabling sync signal generation.
 *
 * \param[in] dev LCDC device handle.
 *
 * \ingroup group_lcdc_hal_functions
 */
void lcdc_dlr_clearTg(lcdc_device_t *dev);

/**
 * \brief Clear the DLR client registers for the given source pixel format.
 *
 * Resets the DMA base address, stride, and dimension fields of the DLR
 * client plane that corresponds to the specified pixel format, disabling
 * its data fetch path.
 *
 * \param[in] dev    LCDC device handle.
 * \param[in] scrfmt Source pixel format (lcdc_pix_fmt enum value) that identifies
 *                   which DLR client plane to clear.
 *
 * \ingroup group_lcdc_hal_functions
 */
void lcdc_dlr_clearClient(lcdc_device_t *dev, int scrfmt);

/** \} */  /* end of group_lcdc_hal_functions */
/** \} */  /* end of group_lcdc_hal_driver */

#ifdef __cplusplus
}
#endif

#endif    /* LCDC_HAL_H_ */
