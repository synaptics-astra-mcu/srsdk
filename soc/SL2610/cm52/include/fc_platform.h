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
 * \file    fc_platform.h
 * \version 1.00
 * \brief   FC platform helper interface for SL2610 validation flows.
 * \details
 * This header declares platform-owned helpers used by FC validation code to
 * provoke and restore PPC, system-exception, and reset-route conditions.
 *
 * \copyright
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright 2026 Synaptics Incorporated
 */

#ifndef FC_PLATFORM_H
#define FC_PLATFORM_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/
/** \brief Rename platform symbols for app-local override builds. */
#ifdef FC_PLATFORM_LOCAL_OVERRIDE
#define fc_platform_disarm_reset_routes fc_app_platform_disarm_reset_routes
#define fc_platform_clear_exception_status fc_app_platform_clear_exception_status
#define fc_platform_get_exception_cfsr fc_app_platform_get_exception_cfsr
#define fc_platform_get_exception_hfsr fc_app_platform_get_exception_hfsr
#define fc_platform_system_exception_save_and_arm fc_app_platform_system_exception_save_and_arm
#define fc_platform_exception_restore fc_app_platform_exception_restore
#define fc_platform_ppc_bit_mask fc_app_platform_ppc_bit_mask
#define fc_platform_ppc_save_and_arm fc_app_platform_ppc_save_and_arm
#define fc_platform_ppc_rearm_target fc_app_platform_ppc_rearm_target
#define fc_platform_ppc_restore fc_app_platform_ppc_restore
#define fc_platform_ppc_trigger_read fc_app_platform_ppc_trigger_read
#define fc_platform_ppc_get_interrupt_status fc_app_platform_ppc_get_interrupt_status
#define fc_platform_ppc_irq_recover_hook fc_app_platform_ppc_irq_recover_hook
#define fc_platform_uart0_tx_fifo_addr fc_app_platform_uart0_tx_fifo_addr
#define fc_platform_uart0_dma_save_and_enable fc_app_platform_uart0_dma_save_and_enable
#define fc_platform_uart0_dma_restore fc_app_platform_uart0_dma_restore
#endif

/*******************************************************************************
*                               Data Structures
*******************************************************************************/
/**
 * \brief PPC register state saved before validation modifies PPC routing.
 */
typedef struct {
    uint32_t ns0;                                      /**< Saved PPC_NS_0 value */
    uint32_t ap0;                                      /**< Saved PPC_AP_0 value */
    uint32_t int_en;                                   /**< Saved PPC interrupt enable value */
} fc_platform_ppc_state_t;

/**
 * \brief Processor exception state saved before recoverable fault injection.
 */
typedef struct {
    uint32_t shcsr;                                    /**< Saved System Handler Control register */
    uint32_t aircr_bfhfnmins;                          /**< Saved AIRCR BFHFNMINS field */
} fc_platform_exception_state_t;

/**
 * \brief UART0 DMA-related register state saved before validation.
 */
typedef struct {
    uint32_t fcr;                                      /**< Saved FIFO control register */
    uint32_t sdmam;                                    /**< Saved shadow DMA mode register */
    uint32_t stet;                                     /**< Saved shadow TX FIFO trigger register */
} fc_platform_uart_dma_state_t;

/*******************************************************************************
*                            Function Prototypes
*******************************************************************************/
/**
 * \brief Clear all FC reset associations and pending interrupt state.
 */
void fc_platform_disarm_reset_routes(void);

/**
 * \brief Clear processor configurable, hard, and secure fault status bits.
 */
void fc_platform_clear_exception_status(void);

/**
 * \brief Read the processor Configurable Fault Status Register.
 *
 * \return Current CFSR value.
 */
uint32_t fc_platform_get_exception_cfsr(void);

/**
 * \brief Read the processor Hard Fault Status Register.
 *
 * \return Current HFSR value.
 */
uint32_t fc_platform_get_exception_hfsr(void);

/**
 * \brief Save exception state and enable recoverable UsageFault injection.
 *
 * \param state Optional state storage to restore after validation.
 */
void fc_platform_system_exception_save_and_arm(
    fc_platform_exception_state_t *state);

/**
 * \brief Restore exception routing and status state saved by an arm helper.
 *
 * \param state State captured by a save-and-arm helper.
 */
void fc_platform_exception_restore(
    const fc_platform_exception_state_t *state);

/**
 * \brief Build a PPC bit mask for one target bit.
 *
 * \param bit PPC target bit.
 *
 * \return Mask containing \p bit.
 */
uint32_t fc_platform_ppc_bit_mask(uint32_t bit);

/**
 * \brief Save PPC state, enable PPC interrupts, and arm one target violation.
 *
 * \param state      Optional state storage to restore after validation.
 * \param target_bit PPC target bit to make privileged-only.
 */
void fc_platform_ppc_save_and_arm(fc_platform_ppc_state_t *state,
                                  uint32_t target_bit);

/**
 * \brief Reapply the PPC target violation setting after the fault fires.
 *
 * \param target_bit PPC target bit to rearm.
 */
void fc_platform_ppc_rearm_target(uint32_t target_bit);

/**
 * \brief Restore PPC registers saved before validation.
 *
 * \param state State captured by \ref fc_platform_ppc_save_and_arm.
 */
void fc_platform_ppc_restore(const fc_platform_ppc_state_t *state);

/**
 * \brief Read a target address to provoke a PPC violation.
 *
 * \param target_addr Address to read.
 */
void fc_platform_ppc_trigger_read(uintptr_t target_addr);

/**
 * \brief Read the PPC interrupt status register.
 *
 * \return Current PPC interrupt status.
 */
uint32_t fc_platform_ppc_get_interrupt_status(void);

/**
 * \brief Get the UART0 transmit FIFO register address.
 *
 * \return UART0 transmit holding register address.
 */
uintptr_t fc_platform_uart0_tx_fifo_addr(void);

/**
 * \brief Save UART0 DMA state and enable TX DMA request generation.
 *
 * \param state Optional state storage to restore after validation.
 */
void fc_platform_uart0_dma_save_and_enable(
    fc_platform_uart_dma_state_t *state);

/**
 * \brief Restore UART0 DMA state saved before validation.
 *
 * \param state State captured by \ref fc_platform_uart0_dma_save_and_enable.
 */
void fc_platform_uart0_dma_restore(
    const fc_platform_uart_dma_state_t *state);

/**
 * \brief Optional PPC IRQ recovery hook for platform handlers outside FC.
 *
 * \param status PPC interrupt status captured by the active handler.
 */
void fc_platform_ppc_irq_recover_hook(uint32_t status);

#ifdef __cplusplus
}
#endif

#endif /* FC_PLATFORM_H */