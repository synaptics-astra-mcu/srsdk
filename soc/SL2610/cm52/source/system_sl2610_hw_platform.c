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

#include "syna_device.h"
#include "clk.h"
#if CONFIG_SECLIB_ENABLED
#include "secure_definition.h"
#endif /* CONFIG_SECLIB_ENABLED */

#if defined(CONFIG_MODULE_FC_ENABLED) && CONFIG_MODULE_FC_ENABLED
#include "fc_platform.h"
#include "fc_registers.h"
#include "hw_reg_macro.h"
#include "registers/mcs_sec_registers.h"
#include "registers/uart_registers.h"
#include "sl2610_clk.h"

/** \brief PPC interrupt enable mask used by the validation flow. */
#define FC_PLATFORM_PPC_INT_ENABLE_MASK     UINT32_MAX
/** \brief PPC interrupt clear mask used by the validation flow. */
#define FC_PLATFORM_PPC_INT_CLEAR_MASK      UINT32_MAX
/** \brief PPC non-secure attribute register used by PPC validation. */
#define FC_PLATFORM_PPC_NS0_REG             (CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_0_OFFSET)
/** \brief PPC access-permission register used by PPC validation. */
#define FC_PLATFORM_PPC_AP0_REG             (CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_0_OFFSET)
/** \brief PPC interrupt-enable register used by PPC validation. */
#define FC_PLATFORM_PPC_INT_EN_REG          (CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_EN_OFFSET)
/** \brief PPC interrupt-clear register used by PPC validation. */
#define FC_PLATFORM_PPC_INT_CLR_REG         (CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_CLR_OFFSET)
/** \brief PPC interrupt-status register used by PPC validation. */
#define FC_PLATFORM_PPC_INT_STAT_REG        (CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_STAT_OFFSET)
/** \brief UART TX FIFO threshold used while validating TX DMA requests. */
#define FC_PLATFORM_UART_TX_DMA_THRESHOLD   1u

#if defined(FC_PLATFORM_LOCAL_OVERRIDE) || !defined(CONFIG_SECLIB_ENABLED) || \
    (defined(CONFIG_SECLIB_ENABLED) && !CONFIG_SECLIB_ENABLED)
/*
 * FC owns the PPC recovery handler whenever seclib is not present to provide a
 * strong PERIF_ppc_Hanler. A strong symbol here is required so it overrides the
 * startup weak while(1) default; otherwise PPC validation hangs on the faulting
 * read because the recovery handler never runs.
 */
#define FC_PLATFORM_PPC_HANDLER_ATTR        ISR_CODE
#else
/** \brief seclib owns PERIF_ppc_Hanler; FC provides a weak fallback. */
#define FC_PLATFORM_PPC_HANDLER_ATTR        ISR_CODE __attribute__((weak))
#endif

static volatile uint32_t fc_platform_ppc_active_mask;
static volatile uint32_t fc_platform_ppc_status_snapshot;

/**
 * \brief Program the AIRCR BFHFNMINS bit when present.
 *
 * \param value BFHFNMINS field value already shifted into register position.
 */
static void fc_platform_write_aircr_bfhfnmins(uint32_t value)
{
#ifdef SCB_AIRCR_BFHFNMINS_Msk
    uint32_t aircr = SCB->AIRCR;

    aircr &= ~(SCB_AIRCR_VECTKEY_Msk | SCB_AIRCR_BFHFNMINS_Msk);
    aircr |= (0x5FAu << SCB_AIRCR_VECTKEY_Pos) | value;
    SCB->AIRCR = aircr;
    __DSB();
    __ISB();
#else
    (void)value;
#endif
}

/**
 * \brief Clear FC reset associations and pending interrupt status.
 */
void fc_platform_disarm_reset_routes(void)
{
    (void)clk_soc_enable(CLK_POW);

    for (uint32_t reset_id = 0u; reset_id < FC_CONFIG_RESET_NUM; reset_id++) {
        for (uint32_t entry = 0u; entry < FC_CONFIG_ASSO_ENTRY_NUM; entry++) {
            FC_RESET(FC0_BASE_ADDRESS, reset_id, entry) = 0u;
        }
    }

    FC_INTR_CLEAR(FC0_BASE_ADDRESS) = UINT32_MAX;
    __DSB();
    __ISB();
}

/**
 * \brief Clear processor fault status registers used for local fault capture.
 */
void fc_platform_clear_exception_status(void)
{
    SCB->CFSR = SCB->CFSR;
    SCB->HFSR = SCB->HFSR;
    __DSB();
    __ISB();
}

/**
 * \brief Read the processor Configurable Fault Status Register.
 *
 * \return Current CFSR value.
 */
uint32_t fc_platform_get_exception_cfsr(void)
{
    return SCB->CFSR;
}

/**
 * \brief Read the processor Hard Fault Status Register.
 *
 * \return Current HFSR value.
 */
uint32_t fc_platform_get_exception_hfsr(void)
{
    return SCB->HFSR;
}

/**
 * \brief Save exception state and enable recoverable UsageFault handling.
 *
 * \param state Optional state storage updated with current exception settings.
 */
void fc_platform_system_exception_save_and_arm(
    fc_platform_exception_state_t *state)
{
    if (state != NULL) {
        state->shcsr = SCB->SHCSR;
        state->aircr_bfhfnmins = 0u;
    }

    fc_platform_clear_exception_status();
    SCB->SHCSR |= SCB_SHCSR_USGFAULTENA_Msk;
    __DSB();
    __ISB();
}

/**
 * \brief Restore saved processor exception settings.
 *
 * \param state State captured by one of the save-and-arm helpers.
 */
void fc_platform_exception_restore(
    const fc_platform_exception_state_t *state)
{
    if (state == NULL) {
        return;
    }

    fc_platform_clear_exception_status();
    SCB->SHCSR = state->shcsr;
    fc_platform_write_aircr_bfhfnmins(state->aircr_bfhfnmins);
    __DSB();
    __ISB();
}

/**
 * \brief Build a PPC mask for a selected bit.
 *
 * \param bit PPC bit index.
 *
 * \return Mask containing the selected bit.
 */
uint32_t fc_platform_ppc_bit_mask(uint32_t bit)
{
    return 1u << bit;
}

/**
 * \brief Save PPC state and arm the selected target as privileged-only.
 *
 * \param state      Optional PPC state storage.
 * \param target_bit PPC target bit to arm.
 */
void fc_platform_ppc_save_and_arm(fc_platform_ppc_state_t *state,
                                  uint32_t target_bit)
{
    uint32_t bit_mask = fc_platform_ppc_bit_mask(target_bit);

    if (state != NULL) {
        state->ns0 = hw_reg_read(FC_PLATFORM_PPC_NS0_REG);
        state->ap0 = hw_reg_read(FC_PLATFORM_PPC_AP0_REG);
        state->int_en = hw_reg_read(FC_PLATFORM_PPC_INT_EN_REG);
    }

    hw_reg_write(FC_PLATFORM_PPC_INT_CLR_REG, FC_PLATFORM_PPC_INT_CLEAR_MASK);
    hw_reg_write(FC_PLATFORM_PPC_INT_CLR_REG, 0u);
    hw_reg_write(FC_PLATFORM_PPC_INT_EN_REG, FC_PLATFORM_PPC_INT_ENABLE_MASK);
    fc_platform_ppc_active_mask = bit_mask;
    fc_platform_ppc_status_snapshot = 0u;

    if (state != NULL) {
        hw_reg_write(FC_PLATFORM_PPC_NS0_REG, state->ns0 | bit_mask);
        hw_reg_write(FC_PLATFORM_PPC_AP0_REG, state->ap0 & ~bit_mask);
    }

    __DSB();
    __ISB();
}

/**
 * \brief Reapply the PPC target setting after a violation.
 *
 * \param target_bit PPC target bit to arm.
 */
void fc_platform_ppc_rearm_target(uint32_t target_bit)
{
    hw_reg_write(FC_PLATFORM_PPC_NS0_REG,
                 hw_reg_read(FC_PLATFORM_PPC_NS0_REG) |
                 fc_platform_ppc_bit_mask(target_bit));
    __DSB();
    __ISB();
}

/**
 * \brief Restore PPC state saved before validation.
 *
 * \param state PPC state captured by \ref fc_platform_ppc_save_and_arm.
 */
void fc_platform_ppc_restore(const fc_platform_ppc_state_t *state)
{
    if (state == NULL) {
        return;
    }

    hw_reg_write(FC_PLATFORM_PPC_AP0_REG, state->ap0);
    hw_reg_write(FC_PLATFORM_PPC_NS0_REG, state->ns0);
    hw_reg_write(FC_PLATFORM_PPC_INT_CLR_REG, FC_PLATFORM_PPC_INT_CLEAR_MASK);
    hw_reg_write(FC_PLATFORM_PPC_INT_CLR_REG, 0u);
    hw_reg_write(FC_PLATFORM_PPC_INT_EN_REG, state->int_en);
    fc_platform_ppc_active_mask = 0u;
    __DSB();
    __ISB();
}

/**
 * \brief Read an address to provoke a PPC violation.
 *
 * \param target_addr Address to read.
 */
void fc_platform_ppc_trigger_read(uintptr_t target_addr)
{
    volatile uint32_t *target = (volatile uint32_t *)target_addr;
    volatile uint32_t sink;

    sink = *target;
    (void)sink;
}

/**
 * \brief Read PPC interrupt status.
 *
 * \return Current PPC interrupt status.
 */
uint32_t fc_platform_ppc_get_interrupt_status(void)
{
    return hw_reg_read(FC_PLATFORM_PPC_INT_STAT_REG) |
           fc_platform_ppc_status_snapshot;
}

/**
 * \brief Get the UART0 transmit FIFO register address.
 *
 * \return UART0 transmit holding register address.
 */
uintptr_t fc_platform_uart0_tx_fifo_addr(void)
{
    return (uintptr_t)&UART_THR(UART0_BASE_ADDRESS);
}

/**
 * \brief Save UART0 DMA-related state and enable TX DMA requests.
 *
 * \param state Optional UART DMA state storage.
 */
void fc_platform_uart0_dma_save_and_enable(
    fc_platform_uart_dma_state_t *state)
{
    if (state != NULL) {
        state->fcr = UART_FCR(UART0_BASE_ADDRESS);
        state->sdmam = UART_SDMAM(UART0_BASE_ADDRESS);
        state->stet = UART_STET(UART0_BASE_ADDRESS);
    }

    UART_STET(UART0_BASE_ADDRESS) = FC_PLATFORM_UART_TX_DMA_THRESHOLD;
    UART_SDMAM(UART0_BASE_ADDRESS) = UART_SDMAM__SDMAM_SET(1u);
    UART_FCR(UART0_BASE_ADDRESS) =
        (UART_FCR(UART0_BASE_ADDRESS) |
         UART_FCR__FIFOE_SET(1u) |
         UART_FCR__DMAM_SET(1u)) &
        (UART_FCR__RSVD_FCR_31to8_CLEAR &
         UART_FCR__XFIFOR_CLEAR &
         UART_FCR__RFIFOR_CLEAR);
    __DSB();
    __ISB();
}

/**
 * \brief Restore UART0 DMA-related state saved before validation.
 *
 * \param state UART DMA state captured by save-and-enable.
 */
void fc_platform_uart0_dma_restore(
    const fc_platform_uart_dma_state_t *state)
{
    if (state == NULL) {
        return;
    }

    UART_STET(UART0_BASE_ADDRESS) = state->stet;
    UART_SDMAM(UART0_BASE_ADDRESS) = state->sdmam;
    UART_FCR(UART0_BASE_ADDRESS) =
        (state->fcr & (UART_FCR__FIFOE_MASK |
                       UART_FCR__DMAM_MASK |
                       UART_FCR__TET_MASK |
                       UART_FCR__RT_MASK));
    __DSB();
    __ISB();
}

/**
 * \brief Recover PPC access for the active FC validation target.
 *
 * The violating load instruction is retried after the PPC interrupt returns.
 * Restore access for the active target before the platform clears the PPC
 * interrupt so the retry completes and the sample can validate FC capture in
 * task context.
 *
 * \param status PPC interrupt status captured by the platform IRQ handler.
 */
static void fc_platform_ppc_irq_recover(uint32_t status)
{
    fc_platform_ppc_status_snapshot |= status;

    if (fc_platform_ppc_active_mask != 0u) {
        hw_reg_write(FC_PLATFORM_PPC_AP0_REG,
                     hw_reg_read(FC_PLATFORM_PPC_AP0_REG) |
                     fc_platform_ppc_active_mask);
    }

    __DSB();
    __ISB();
}

/**
 * \brief Optional PPC recovery hook used by non-FC PPC handlers.
 *
 * When secure library code owns PERIF_ppc_Hanler, it can call this hook to
 * keep FC PPC validation behavior aligned with the FC-local handler path.
 *
 * \param status PPC interrupt status captured by the active IRQ handler.
 */
void fc_platform_ppc_irq_recover_hook(uint32_t status)
{
    fc_platform_ppc_irq_recover(status);
}

/**
 * \brief PPC interrupt handler used by FC PPC validation.
 */
FC_PLATFORM_PPC_HANDLER_ATTR int PERIF_ppc_Hanler(void)
{
    uint32_t status = hw_reg_read(FC_PLATFORM_PPC_INT_STAT_REG);

    fc_platform_ppc_irq_recover_hook(status);
    hw_reg_write(FC_PLATFORM_PPC_INT_CLR_REG, status);
    hw_reg_write(FC_PLATFORM_PPC_INT_CLR_REG, 0u);
    NVIC_ClearPendingIRQ(PERIF_PPC_IRQn);
    __DSB();
    __ISB();

    return 0;
}
#endif /* defined(CONFIG_MODULE_FC_ENABLED) && CONFIG_MODULE_FC_ENABLED */

/*----------------------------------------------------------------------------
  Define clocks
 *----------------------------------------------------------------------------*/
#define  XTAL									(25000000UL)
#define  SYSTEM_CLOCK							(200*1000*1000) /* 200MHz */
#define  PERIPHERAL_CLOCK						(100000000UL)

/*----------------------------------------------------------------------------
  Externals
 *----------------------------------------------------------------------------*/
#if defined (__VTOR_PRESENT) && (__VTOR_PRESENT == 1U)
    extern uint32_t __VECTOR_TABLE;
#endif

/*----------------------------------------------------------------------------
  System Core Clock Variable
 *----------------------------------------------------------------------------*/
uint32_t SystemCoreClock = SYSTEM_CLOCK;
uint32_t SystemTickClock = XTAL;
uint32_t PeripheralClock = PERIPHERAL_CLOCK;

/*----------------------------------------------------------------------------
  System Core Clock update function
 *----------------------------------------------------------------------------*/
void SystemCoreClockUpdate (void)
{
    uint32_t system_core_clk;

    clk_get_rate(SOC_BASE_CLK, &system_core_clk);
    SystemCoreClock = system_core_clk;
    /* PeripheralClock = PERIPHERAL_CLOCK */	/* TODO: update according to clock tree if used */
}

void enable_fpu()
{
    /* Enable CP10 and CP11 */
    SCB->CPACR |= ((3U << 20U) | /* CP10 Full Access */
                   (3U << 22U) );/* CP11 Full Access */

    /* Enable Non-secure to acess CP11 and CP10 no matter FPU is used or not in non-secure code. */
    SCB->NSACR |= ((1U << 11U) | /* CP10 Full Access */
                   (1U << 10U) );/* CP11 Full Access */

    /* ASPEN = 1 ==> Hardware should automatically preserve floating point
        * context on exception entry and restore on exception return.
        * LSPEN = 1 ==> Enable lazy context save of FP state. */
    FPU->FPCCR |= FPU_FPCCR_ASPEN_Msk | FPU_FPCCR_LSPEN_Msk;

    __DSB();
    __ISB();
}

/*----------------------------------------------------------------------------
  System initialization function
 *----------------------------------------------------------------------------*/
void SystemInit (void)
{
#if defined (__VTOR_PRESENT) && (__VTOR_PRESENT == 1U)
    SCB->VTOR = (uint32_t)(&__VECTOR_TABLE);
#endif

#if (__FPU_PRESENT == 1) && (__FPU_USED == 1)
    enable_fpu();
#endif

    /* Enable Loop and branch info cache */
    SCB->CCR |= SCB_CCR_LOB_Msk;

    /* Enable Branch Prediction */
    SCB->CCR |= SCB_CCR_BP_Msk;
    __DSB();
    __ISB();
#if CONFIG_SECLIB_ENABLED
    sau_init();
#endif

    /* Reset systick pending to 0 via bit 25 */
    SCB->ICSR |= SCB_ICSR_PENDSTCLR_Msk;
}
