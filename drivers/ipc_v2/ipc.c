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
* \file    ipc.c
*
* \brief   This file contains API and local functions of the generic IPC driver.
*
*/


/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "ipc.h"
#include "logger.h"
#include "irq.h"
#include <stddef.h>
#include "clk.h"
#include "fw_bit_defs.h"

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/

#define IPC_IRQ_DEFAULT_PRIORITY 6U
#define IPC_IRQ_PARAM_MBOX(_id, _mbox)  (((unsigned int)(_id) << 8) | ((unsigned int)(_mbox) & 0xFF))

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

/**
 * \brief IPC mailbox callback information structure.
 *
 * This structure combines the callback function pointer and user data
 * for a mailbox callback registration.
 */
typedef struct {
    ipc_mailbox_cb_t callback;    /**< Callback function pointer */
    void            *user_data;   /**< User-defined data pointer */
} ipc_mailbox_cb_info_t;

/**
 * \brief IPC lock callback information structure.
 *
 * This structure combines the callback function pointer and user data
 * for a lock callback registration.
 */
typedef struct {
    ipc_lock_cb_t   callback;    /**< Callback function pointer */
    void            *user_data;   /**< User-defined data pointer */
} ipc_lock_cb_info_t;


/**
 * \brief IPC context structure.
 *
 * This structure holds all runtime information for an IPC instance, including
 * base address, interrupt numbers, mailbox count, and callback information.
 */
typedef struct {
    IPC_REG_Type *base_address;                         /**< Base address of the IPC peripheral registers */
    IRQn_Type     irqn_lock;                            /**< Interrupt number associated with the IPC instance */
    const IRQn_Type *irqn_mb;                           /**< Pointer to SoC-provided mailbox IRQ list */
    uint32_t     mailbox_count;                        /**< Number of mailboxes provided by the SoC */
    ipc_mailbox_cb_info_t mb_callbacks[SOC_IPC_MBX_MAX];   /**< Callback info for each mailbox (size=max, used=mailbox_count) */
    ipc_lock_cb_info_t lock_callback;                /**< Callback info for lock interrupt */
    bool is_inited;                                     /**< Flag to indicate if the IPC instance is initialized */
} ipc_ctx_t;

/*******************************************************************************
*                             Variable definitions
*******************************************************************************/
#define IPC_CTX(id, BASE, IRQn, MB_COUNT, ...)                          \
    static const IRQn_Type ctx_##id##_mb_irqs[] = { __VA_ARGS__ };                                \
    static ipc_ctx_t ctx_##id = {                                                                 \
        .base_address   = (IPC_REG_Type *)(BASE),                                                \
        .irqn_lock      = (IRQn),                                                                \
        .irqn_mb        = ctx_##id##_mb_irqs,                                                    \
        .mailbox_count  = (uint32_t)(MB_COUNT),                                                  \
        .mb_callbacks   = { {0} },                                                               \
        .lock_callback  = {NULL, NULL},                                                          \
        .is_inited      = false                                                                   \
    };
    SOC_IPC_LIST
#undef IPC_CTX

static ipc_ctx_t * const ctx_map[IPC_INSTANCE_COUNT] =
{
#define IPC_CTX(id, ...) (&ctx_##id),
    SOC_IPC_LIST
#undef IPC_CTX
};

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
* \brief Retrieve the IPC context structure for the specified instance.
*
* Returns a pointer to the internal IPC context structure associated with the
* given IPC instance. The context holds all runtime information such as buffer
* pointers, transfer state, and configuration for that instance.
*
* If the provided instance index is invalid or out of range, this function returns NULL.
*
* \param id  IPC instance identifier (e.g., IPC0)
*
* \return Pointer to the corresponding \ref ipc_ctx_t structure, or NULL if the instance is invalid.
*/

__STATIC_INLINE ipc_ctx_t *get_ipc_ctx(ipc_instance_en id)
{
    if (id < IPC_INSTANCE_COUNT) {
        return ctx_map[id];
    } else {
        return NULL;
    }
}

static int ipc_mb_irq_wrapper(unsigned int param)
{
    ipc_instance_en id = (ipc_instance_en)(param >> 8);
    ipc_mailbox_en mbox = (ipc_mailbox_en)(param & 0xFF);
    ipc_isr(id, (int32_t)mbox, -1);
    return 0;
}

static int ipc_lock_irq_wrapper(unsigned int param)
{
    ipc_instance_en id = (ipc_instance_en)param;
    ipc_isr(id, -1, 1);
    return 0;
}

/**
* \brief Initialize the IPC peripheral and internal driver structures.
*
* This function initializes the specified IPC instance by setting up the hardware,
* configuring internal data structures, and preparing the peripheral for further configuration
* and use. It must be called before any other IPC operations such as setting the configuration
* or starting transfers.
*
* \param id  IPC instance identifier (e.g., IPC0)
*
* \return Status code of type \ref ipc_status_en:
* - IPC_OK              : Initialization successful
* - IPC_ERROR_PARAMETER : Invalid instance identifier
*/

INIT_CODE ipc_status_en ipc_init(ipc_instance_en id)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (ctx == NULL) {
        return IPC_ERROR_PARAMETER;
    }

    if (ctx->is_inited) {
        return IPC_OK;
    }
    /* Clear any prior interrupt enables or lock state (optional safety) */
    IPC_P1_INT_STATUS(ctx->base_address) = 0xFFFFFFFF;
    IPC_P1_LOCK_INT_ENABLE(ctx->base_address) = 0x0;
    IPC_P1_MBX_INT_ENABLE(ctx->base_address) = 0x0;

    /* Register and enable interrupts */
    for (uint32_t i = 0; i < ctx->mailbox_count; ++i) {
        if (irq_request((unsigned int)ctx->irqn_mb[i], IPC_IRQ_DEFAULT_PRIORITY,
                        ipc_mb_irq_wrapper, IPC_IRQ_PARAM_MBOX(id, i)) != 0) {
            return IPC_ERROR_PARAMETER;
        }
        if (irq_enable((unsigned int)ctx->irqn_mb[i]) != 0) {
            return IPC_ERROR_PARAMETER;
        }
    }
    if (irq_request((unsigned int)ctx->irqn_lock, IPC_IRQ_DEFAULT_PRIORITY,
                    ipc_lock_irq_wrapper, (unsigned int)id) != 0) {
        return IPC_ERROR_PARAMETER;
    }
    if (irq_enable((unsigned int)ctx->irqn_lock) != 0) {
        return IPC_ERROR_PARAMETER;
    }
    ipc_lock_irq_mask_set(id, false);
    ctx->is_inited = true;
    return IPC_OK;
}

/**
* \brief Deinitialize the IPC peripheral and release driver resources.
*
* This function deinitializes the specified IPC instance, resets the hardware state,
* disables clocks and interrupts, and releases any internal resources used by the driver.
* After calling this function, the IPC instance must be reinitialized before use.
*
* \param id  IPC instance identifier (e.g., IPC0)
*
* \return Status code of type \ref ipc_status_en:
* -  IPC_OK              : Deinitialization successful
* -  IPC_ERROR_PARAMETER : Invalid IPC instance identifier
*/
ipc_status_en ipc_deinit(ipc_instance_en id)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx || !ctx->is_inited)
        return IPC_ERROR_PARAMETER;

    /* Disable and release IRQs */
    for (uint32_t i = 0; i < ctx->mailbox_count; i++) {
        irq_disable((unsigned int)ctx->irqn_mb[i]);
        irq_release((unsigned int)ctx->irqn_mb[i]);
    }
    irq_disable((unsigned int)ctx->irqn_lock);
    irq_release((unsigned int)ctx->irqn_lock);

    /* Mask IPC interrupts */
    IPC_P1_MBX_INT_ENABLE(ctx->base_address) = 0;
    IPC_P1_LOCK_INT_ENABLE(ctx->base_address) = 0;

    /* Clear callbacks */
    memset(ctx->mb_callbacks, 0, sizeof(ctx->mb_callbacks));
    ctx->lock_callback.callback = NULL;
    ctx->lock_callback.user_data = NULL;

    ctx->is_inited = false;
    return IPC_OK;
}

/**
 * \brief Write a 32-bit value to the specified co processor mailbox register.
 *
 * This function writes to one of the IPC_P0_MBXx registers associated with
 * the given instance and mailbox. The write may trigger an interrupt if enabled.
 *
 * \param id    IPC instance identifier.
 *
 * \param mbox  Target mailbox (SOC_IPC_MBX0 to SOC_IPC_MBX3).
 *
 * \param value Value to write to the mailbox.
 */
 void ipc_write_comailbox(ipc_instance_en id, ipc_mailbox_en mbox, uint32_t value)
 {
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx || mbox >= ctx->mailbox_count) return;
    soc_ipc_write_remote_mailbox(ctx ->base_address, (uint32_t)mbox, value);
}

/**
 * \brief Read a 32-bit value from the specified co processor mailbox register.
 *
 * This function reads from one of the IPC_P0_MBXx registers associated with
 * the given instance and mailbox.
 *
 * \param id    IPC instance identifier.
 *
 * \param mbox  Target mailbox (valid mailbox index for this SoC).
 *
 * \return      Value read from the mailbox register, or 0 if invalid parameters.
 */
 ipc_status_en ipc_read_comailbox(ipc_instance_en id, ipc_mailbox_en mbox, uint32_t *out_value)
 {
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx || !out_value || mbox >= ctx->mailbox_count) return IPC_ERROR_PARAMETER;
    *out_value = soc_ipc_read_remote_mailbox(ctx ->base_address, (uint32_t)mbox);
    return IPC_OK;
}

/**
 * \brief Write a 32-bit value to the specified mailbox register.
 *
 * This function writes to one of the IPC_P0_MBXx registers associated with
 * the given instance and mailbox. The write may trigger an interrupt if enabled.
 *
 * \param id    IPC instance identifier.
 *
 * \param mbox  Target mailbox (SOC_IPC_MBX0 to SOC_IPC_MBX3).
 *
 * \param value Value to write to the mailbox.
 */
void ipc_write_mailbox(ipc_instance_en id, ipc_mailbox_en mbox, uint32_t value)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx || mbox >= ctx->mailbox_count) return;
    soc_ipc_write_local_mailbox(ctx ->base_address, (uint32_t)mbox, value);
}

/**
 * \brief Read a 32-bit value from the specified mailbox register.
 *
 * This function reads from one of the IPC_P1_MBXx registers associated with
 * the given instance and mailbox.
 *
 * \param id    IPC instance identifier.
 *
 * \param mbox  Target mailbox (SOC_IPC_MBX0 to SOC_IPC_MBX3).
 *
 * \return      Status code indicating success or failure.
 */
ipc_status_en  ipc_read_mailbox(ipc_instance_en id, ipc_mailbox_en mbox, uint32_t *out_value)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx || !out_value || mbox >= ctx->mailbox_count) return IPC_ERROR_PARAMETER;
    *out_value = soc_ipc_read_local_mailbox(ctx ->base_address, (uint32_t)mbox);
    return IPC_OK;
}

/**
 * \brief Attempt to acquire a hardware lock.
 *
 * This function attempts to acquire the specified lock bit by writing to the
 * IPC_P1_LOCK_SET register and verifying the lock was successfully acquired.
 *
 * \param id       IPC instance identifier.
 *
 * \param lock_id  Lock index (0–31).
 *
 * \return         IPC_OK if the lock was successfully acquired, IPC_ERROR_BUSY if already held.
 */
ipc_status_en ipc_acquire_lock(ipc_instance_en id, uint32_t lock_id)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    uint32_t mask = BIT(lock_id);

    IPC_P1_LOCK_SET(ctx->base_address) = mask;

    if (IPC_P1_LOCK_STATUS(ctx->base_address) & mask)
        return IPC_OK;

    return IPC_ERROR_LOCK_BUSY;
}
/**
 * \brief Release a previously acquired hardware lock.
 *
 * Clears the specified lock bit in the IPC_P1_LOCK_CLR register.
 *
 * \param id       IPC instance identifier.
 *
 * \param lock_id  Lock index (0–31).
 */
void ipc_release_lock(ipc_instance_en id, uint8_t lock_id)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx || lock_id >= IPC_MAX_LOCK_BITS) return;
    uint32_t mask = (1U << lock_id);
    IPC_P1_LOCK_CLR(ctx->base_address) = mask;
}

/**
 * \brief Check the status of a specified lock bit.
 *
 * \param id       IPC instance identifier.
 *
 * \param lock_id  Lock index (0–31).
 *
 * \return         true if the lock is currently held, false otherwise.
 */
bool ipc_check_lock(ipc_instance_en id, uint8_t lock_id)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx || lock_id >= IPC_MAX_LOCK_BITS) return false;
    uint32_t mask = (1U << lock_id);
    return (IPC_P1_LOCK_STATUS(ctx->base_address) & mask) != 0;
}

/**
 * \brief Enable an interrupt for a specified mailbox and interrupt type.
 *
 * \param id     IPC instance identifier.
 *
 * \param mbox   Target mailbox (SOC_IPC_MBX0 to SOC_IPC_MBX3).
 *
 * \param type   Type of interrupt to enable (write or value change).
 */
void ipc_enable_mailbox_interrupt(ipc_instance_en id, ipc_mailbox_en mbox, ipc_intr_type_t type)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx || mbox >= ctx->mailbox_count) return;
    uint32_t mask = (1U << mbox);
    if (type == IPC_INTR_WRITE) {
        IPC_P1_MBX_INT_ENABLE(ctx->base_address) |= mask;
    } else if (type == IPC_INTR_CHANGE) {
        IPC_P1_MBX_INT_ENABLE(ctx->base_address) |= (mask << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_POS);
    }
}

/**
 * \brief Disable an interrupt for a specified mailbox and interrupt type.
 *
 * \param id     IPC instance identifier.
 *
 * \param mbox   Target mailbox (SOC_IPC_MBX0 to SOC_IPC_MBX3).
 *
 * \param type   Type of interrupt to disable (write or value change).
 */
void ipc_disable_mailbox_interrupt(ipc_instance_en id, ipc_mailbox_en mbox, ipc_intr_type_t type)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx || mbox >= ctx->mailbox_count) return;
    uint32_t mask = (1U << mbox);
    if (type == IPC_INTR_WRITE) {
        IPC_P1_MBX_INT_ENABLE(ctx->base_address) &= ~mask;
    } else if (type == IPC_INTR_CHANGE) {
        IPC_P1_MBX_INT_ENABLE(ctx->base_address) &= ~(mask << IPC_REG_IPC_IPC_CSR_P1_IPC_MBX_INT_ENABLE__IPC_MBX0_CHG_INTR_EN_POS);
    }
}

/**
 * \brief Enable interrupt generation for a specific lock bit.
 *
 * \param id       IPC instance identifier.
 *
 * \param lock_id  Lock index (0–31).
 */
void ipc_enable_lock_interrupt(ipc_instance_en id, uint8_t lock_id)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx || lock_id >= IPC_MAX_LOCK_BITS) return;
    uint32_t mask = (1U << lock_id);
    IPC_P1_LOCK_INT_ENABLE(ctx->base_address) |= mask;
}

/**
 * \brief Disable interrupt generation for a specific lock bit.
 *
 * \param id       IPC instance identifier.
 *
 * \param lock_id  Lock index (0–31).
 */
void ipc_disable_lock_interrupt(ipc_instance_en id, uint8_t lock_id) {
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx || lock_id >= IPC_MAX_LOCK_BITS) return;
    uint32_t mask = (1U << lock_id);
    IPC_P1_LOCK_INT_ENABLE(ctx->base_address) &= ~mask;
}

/**
 * \brief Read the current interrupt status for the IPC instance.
 *
 * This function returns the bitfield representing all raised interrupt sources.
 *
 * \param id  IPC instance identifier.
 *
 * \return    Bitfield of current interrupt status.
 */
uint32_t ipc_get_interrupt_status(ipc_instance_en id) {
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    return ctx ? IPC_P1_INT_STATUS(ctx->base_address) : 0;
}

/**
 * \brief Acknowledge (clear) active interrupts using a bitmask.
 *
 * Writing 1s to the status register clears the specified interrupt bits.
 *
 * \param id         IPC instance identifier.
 *
 * \param intr_mask  Bitmask of interrupt bits to clear.
 */
void ipc_acknowledge_interrupt(ipc_instance_en id, uint32_t intr_mask) {
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx) return;
    /* W1C register: write exactly the bits to clear */
    IPC_P1_INT_STATUS(ctx->base_address) = intr_mask;
}

/**
 * \brief Enable or disable mailbox interrupt.
 *
 * This function enables or dsiables the mailbox interrupts.
 *
 * - enable = 1 → lock interrupts are enabled
 * - enable = 0 → lock interrupts are disabled
 *
 * \param id          IPC instance identifier.
 *
 * \param id      IPC instance identifier.
 * 
 * \param mailbox_id  Mailbox identifier (0-3 for SOC_IPC_MBX0 to SOC_IPC_MBX3).
 *
 * \param enable      1 to enable mailbox interrupts, 0 to disable mailbox interrupts.
 *
 * \return            IPC_OK on success, IPC_ERROR_PARAMETER on error.
 */
ipc_status_en ipc_mailbox_irq_en(ipc_instance_en id, int mailbox_id, bool enable)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx || mailbox_id < 0 || mailbox_id >= ctx->mailbox_count) return IPC_ERROR_PARAMETER;

    uint32_t int_mask = IPC_P1_INT_MASK(ctx->base_address);

    if (enable) {
        int_mask |= (1 << mailbox_id);
    } else {
        int_mask &= ~(1 << mailbox_id);
    }

    IPC_P1_INT_MASK(ctx->base_address) = int_mask;
    return IPC_OK;
}

/**
 * \brief Set or clear the lock interrupt mask.
 *
 * Controls the lock interrupt mask bit
 *
 * - mask = 1 → lock interrupts are unmasked (disabled)
 * - mask = 0 → lock interrupts are masked (enabled)
 *
 * \param id    IPC instance identifier.
 *
 * \param mask  0 to unmask lock interrupts, 1 to mask lock interrupts.
 *
 * \return IPC_OK on success, IPC_ERROR_PARAMETER on error.
 */
ipc_status_en ipc_lock_irq_mask_set(ipc_instance_en id, bool mask)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (!ctx) return IPC_ERROR_PARAMETER;

    uint32_t int_mask = IPC_P1_INT_MASK(ctx->base_address);

    if (mask) {
        int_mask &= ~(1 << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_LOCK_INTR_POS); /* Clear bit 4 to mask lock interrupts */
    } else {
        int_mask |= (1 << IPC_REG_IPC_IPC_CSR_P1_IPC_INT_STATUS__IPC_LOCK_INTR_POS);  /* Set bit 4 to unmask lock interrupts */
    }

    IPC_P1_INT_MASK(ctx->base_address) = int_mask;
    return IPC_OK;
}

/**
 * \brief Register a callback function for a specific IPC mailbox.
 *
 * This function registers a callback that will be invoked from interrupt context
 * when the specified mailbox interrupt is serviced by \ref ipc_isr.
 * Pass a NULL callback to unregister.
 *
 * \param id       IPC instance identifier.
 *
 * \param mailbox  Mailbox identifier (valid mailbox index for this SoC).
 *
 * \param cb       Callback function pointer (NULL to unregister).
 *
 * \param user_data Opaque pointer passed back to the callback.
 *
 * \return         IPC_OK on success, IPC_ERROR_PARAMETER on invalid args.
 */
ipc_status_en ipc_register_mailbox_callback(ipc_instance_en id, ipc_mailbox_en mailbox,
                                           ipc_mailbox_cb_t cb, void *user_data)
{
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (ctx == NULL) {
        return IPC_ERROR_PARAMETER;
    }
    if (mailbox >= ctx->mailbox_count) {
        return IPC_ERROR_PARAMETER;
    }
    ctx->mb_callbacks[mailbox].callback = cb;
    ctx->mb_callbacks[mailbox].user_data = user_data;

    return IPC_OK;
}

/**
 * \brief Register a callback function for IPC lock interrupts.
 *
 * The registered callback will be invoked from interrupt context whenever the
 * IPC lock interrupt is asserted and handled by \ref ipc_isr. Pass NULL to
 * unregister the callback.
 *
 * \param id        IPC instance identifier.
 *
 * \param cb        Callback function pointer (NULL to unregister).
 *
 * \param user_data Opaque pointer passed back to the callback.
 *
 * \return          IPC_OK on success, IPC_ERROR_PARAMETER on invalid args.
 */
 ipc_status_en ipc_register_lock_callback(ipc_instance_en id, ipc_lock_cb_t cb, void *user_data)
 {
     ipc_ctx_t *ctx = get_ipc_ctx(id);
     if (ctx == NULL) {
         return IPC_ERROR_PARAMETER;
     }
     ctx->lock_callback.callback = cb;
     ctx->lock_callback.user_data = user_data;
     return IPC_OK;
 }

/**
 * \brief Common IPC interrupt service routine.
 *
 * This function handles IPC interrupts for both mailbox and lock events.
 * It reads the interrupt status, invokes registered callbacks, and acknowledges
 * the interrupts. This function is optimized to handle multiple interrupt types
 * efficiently from a single ISR entry point.
 *
 * \param id IPC instance identifier
 * \param interrupt_type Type of interrupt (mailbox ID 0-3 or IPC_LOCK for lock interrupt)
 *
 * \note
 * - Called from interrupt context - keep processing minimal
 *
 * - Automatically reads interrupt status and acknowledges interrupts
 *
 * - Invokes registered callbacks for mailbox events
 *
 * - Handles both mailbox and lock interrupt types
 */
void ipc_isr(ipc_instance_en id, int32_t mailbox_id, int32_t lock_id)
{
    /* Read interrupt status and clear the corresponding bit using W1C. */
    uint32_t status = ipc_get_interrupt_status(id);
    /* Acknowledge using named constant for lock, or mailbox bit for 0..3 */
    uint32_t ack_mask = 0;
    if (lock_id == -1 && mailbox_id != -1) {
        ack_mask = (1U << mailbox_id);
    } else if (mailbox_id == -1 && lock_id != -1) {
        ack_mask = (1U << IPC_REG_IPC_IPC_CSR_P1_IPC_MASK_INT__IPC_LOCK_MSK_INTR_POS);
    }
    if (ack_mask) {
        ipc_acknowledge_interrupt(id, ack_mask);
    }
    /* Get context for the specified IPC instance */
    ipc_ctx_t *ctx = get_ipc_ctx(id);
    if (ctx == NULL) {
        return; /* Invalid instance - early exit */
    }
    /* Dispatch callbacks */
    if (lock_id == -1 && mailbox_id != -1) {
        ipc_mailbox_cb_info_t *cb_info = &ctx->mb_callbacks[mailbox_id];
        if (cb_info->callback != NULL) {
            cb_info->callback(id, (ipc_mailbox_en)mailbox_id, status, cb_info->user_data);
        }
    } else if (mailbox_id == -1 && lock_id != -1) {
        if (ctx->lock_callback.callback != NULL) {
            ctx->lock_callback.callback(id, status, ctx->lock_callback.user_data);
        }
    }
}
