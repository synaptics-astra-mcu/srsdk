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

#ifndef __I2S_DHUB_H__
#define __I2S_DHUB_H__

#include <stdio.h>
#include <stdint.h>

#include "dhub.h"
#include "dhub_drv.h"

#define I2S_DHUB_CONTEXT_INFO_MAX DHUB_CONTEXT_INFO_MAX
#define I2S_DHUB_INTR_HANDLER_MAX DHUB_INTR_HANDLER_MAX

typedef enum __I2S_RESET_CTRL__ {
    I2S_RESET_CTRL_DISABLE = 0,
    I2S_RESET_CTRL_ENABLE,
} I2S_RESET_CTRL;

typedef int (*I2S_DHUB_INTR_HANDLER)(uint32_t intrNum, void *pArgs);

typedef struct I2S_DHUB_CFG_2NDDMA_CHANNEL_PARAM_s {
    /* Path/channel related information */
    int32_t uchInverseScanMode;
    /* Y & UV channel ID - R0, R1 */
    int32_t channelDmaId[2];
    int32_t m_mtrR__en;

    /* Output params */
    /* BCM buffer address at which Y & UV start address is stored. Used for early push */
    uint32_t last_frame_addrY;
    uint32_t last_frame_addrUV;

    /* MTR/Virtual stride computed for given i/p DMA stride */
    int32_t m_mtrR_updSemId_Y;
    int32_t m_mtrR_updSemId_UV;
} I2S_DHUB_CFG_2NDDMA_CHANNEL_PARAM;

typedef struct I2S_DHUB_CFG_2NDDMA_FRAME_PARAM_s {
    /* Frame buffer related information */
    int32_t m_is_compressed;

    /* Input DMA stride */
    int32_t m_buf_stride;
    int32_t m_buf_stride_UV;
} I2S_DHUB_CFG_2NDDMA_FRAME_PARAM;

typedef struct I2S_DHUB_CFG_2NDDMA_PARAM_s {
    /* Input params */
    int32_t dhubId;
    HDL_dhub2d *pdhubHandle;
    int32_t dmaId;
    uint32_t addr;
    int32_t width;  /* Number of bytes in a line or tile line */
    int32_t stride; /* Number of bytes in a line or tile line */
    int32_t height; /* Number of lines or tile lines */
    int32_t *cfgQ;
    int32_t mtrREn;
    int32_t updSemId;
    int32_t chkSemId;

    I2S_DHUB_CFG_2NDDMA_CHANNEL_PARAM chan_param;
    I2S_DHUB_CFG_2NDDMA_FRAME_PARAM frame_param;
} I2S_DHUB_CFG_2NDDMA_PARAM;

/* Enable debug log in the DHUB ISR and other modules */
#ifndef I2S_DHUB_DEBUG_FLAGS
#define I2S_DHUB_DEBUG_FLAGS 0U
#endif

#ifndef I2S_DEBUG_LOG_MODULE_DHUB
#define I2S_DEBUG_LOG_MODULE_DHUB 0U
#endif

#define IS_I2S_DEBUG_LOG_ENABLE(flag, module)     ((flag) & (0x01U << (module)))
#define IS_I2S_DEBUG_LOG_REG_ENABLE(flag, module) ((flag) & (0x10000U << (module)))
#define _IS_I2S_DEBUG_LOG_REG_ENABLE(module)      IS_I2S_DEBUG_LOG_REG_ENABLE(I2S_DHUB_DEBUG_FLAGS, module)
#define _IS_I2S_DEBUG_LOG_REG_PROCESS(module)     do { if (_IS_I2S_DEBUG_LOG_REG_ENABLE(module)) { i2s_dhub_intr_log_to_reg(module); } } while (0)

#ifdef I2S_DEBUG_LOG_MODULE_DHUB_ENABLE
#define I2S_DEBUG_LOG_DHUB(...)                   do { if (IS_I2S_DEBUG_LOG_ENABLE(I2S_DHUB_DEBUG_FLAGS, I2S_DEBUG_LOG_MODULE_DHUB)) { printf("%s:%d: ", __func__, __LINE__); printf(__VA_ARGS__); } \
                                                         _IS_I2S_DEBUG_LOG_REG_PROCESS(I2S_DEBUG_LOG_MODULE_DHUB); } while(0)

#else //I2S_DEBUG_LOG_MODULE_DHUB_ENABLE
#define I2S_DEBUG_LOG_DHUB(...)
#endif //I2S_DEBUG_LOG_MODULE_DHUB_ENABLE

/* DHUB Channel interrupt types */
#define I2S_DHUB_CHAN_INTR_MASK_EMPTY_NDX         0
#define I2S_DHUB_CHAN_INTR_MASK_FULL_NDX          1
#define I2S_DHUB_CHAN_INTR_MASK_ALMOSTEMPTY_NDX   2
#define I2S_DHUB_CHAN_INTR_MASK_ALMOSTFULL_NDX    3
/* Get mask DHUB Channel interrupt type */
#define I2S_DHUB_CHAN_INTR_MASK_GETMASK(NDX)      (0x1U << (NDX))
/* Check DHUB Channel interrupt type mask */
#define I2S_DHUB_CHAN_INTR_MASK_EMPTY_FLAG(mask)       \
        (((mask) & (I2S_DHUB_CHAN_INTR_MASK_GETMASK(I2S_DHUB_CHAN_INTR_MASK_EMPTY_NDX))) ? 1 : 0)
#define I2S_DHUB_CHAN_INTR_MASK_FULL_FLAG(mask)        \
        (((mask) & (I2S_DHUB_CHAN_INTR_MASK_GETMASK(I2S_DHUB_CHAN_INTR_MASK_FULL_NDX))) ? 1 : 0)
#define I2S_DHUB_CHAN_INTR_MASK_ALMOSTEMPTY_FLAG(mask) \
        (((mask) & (I2S_DHUB_CHAN_INTR_MASK_GETMASK(I2S_DHUB_CHAN_INTR_MASK_ALMOSTEMPTY_NDX))) ? 1 : 0)
#define I2S_DHUB_CHAN_INTR_MASK_ALMOSTFULL_FLAG(mask)  \
        (((mask) & (I2S_DHUB_CHAN_INTR_MASK_GETMASK(I2S_DHUB_CHAN_INTR_MASK_ALMOSTFULL_NDX))) ? 1 : 0)

typedef void (*i2s_dhub_intr_all_func_t)(HDL_dhub2d *pdhubHandle);

/**
 * \brief Get the DHUB handle.
 *
 * This function returns a pointer to the DHUB handle.
 *
 */
HDL_dhub2d *i2s_dhub_backend_get_handle(void);

/**
 * \brief Initialize the shared I2S DHUB backend for a CPU domain.
 *
 * \param cpuId CPU identifier used for interrupt routing.
 */
void i2s_dhub_backend_init(int32_t cpuId);

/**
 * \brief Enable or disable the shared I2S DHUB backend interrupt line.
 *
 * \param cpuId CPU identifier used for interrupt routing.
 * \param enable Non-zero to enable the IRQ, zero to disable it.
 */
void i2s_dhub_backend_irq_control(int32_t cpuId, int32_t enable);

/**
 * \brief Deinitialize the shared I2S DHUB backend for a CPU domain.
 *
 * \param cpuId CPU identifier used for interrupt routing.
 */
void i2s_dhub_backend_deinit(int32_t cpuId);

/**
 * \brief Clear a completed interrupt/pending state for a DHUB channel.
 *
 * \param ch Logical channel identifier.
 * \param pdhubHandle Shared DHUB handle.
 */
void i2s_dhub_channel_clear(int ch, HDL_dhub2d *pdhubHandle);

/**
 * \brief Queue a DHUB command for a channel transfer.
 *
 * \param ch Logical channel identifier.
 * \param buff Source or destination SoC-visible address.
 * \param buff_size Transfer size in bytes.
 * \param pdhubHandle Shared DHUB handle.
 *
 * \return Non-zero on success, zero on failure.
 */
int i2s_dhub_channel_submit(int ch, uint32_t buff, uint32_t buff_size,
                            HDL_dhub2d *pdhubHandle);

/**
 * \brief Wait for a DHUB channel transfer to complete.
 *
 * \param ch Logical channel identifier.
 * \param timeout Timeout in milliseconds. Zero means no wait.
 * \param pdhubHandle Shared DHUB handle.
 *
 * \return 0 on success, -1 on timeout or invalid input.
 */
int i2s_dhub_channel_wait_complete(int ch, int32_t timeout,
                                   HDL_dhub2d *pdhubHandle);

/**
 * \brief Enable or disable all interrupt sources for a DHUB channel.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param intr DHUB interrupt index to configure.
 * \param enable_mask Mask of interrupt sources to enable.
 */
void i2s_dhub_intr_all_enable(HDL_dhub2d *pdhubHandle, int intr,
                              uint32_t enable_mask);

/**
 * \brief Check and clear interrupt status for a DHUB channel.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param intr DHUB interrupt index to query.
 *
 * \return Bitmask of interrupt sources that were pending.
 */
uint32_t i2s_dhub_intr_all_check_status(HDL_dhub2d *pdhubHandle, int intr);

/**
 * \brief Clear and reset interrupt counters for all DHUB channels.
 */
void i2s_dhub_intr_all_clear_status(void);

/**
 * \brief Update interrupt counters for all DHUB channels.
 */
void i2s_dhub_intr_all_update_status(void);

/**
 * \brief Dump interrupt counters and channel status for all DHUB channels.
 */
void i2s_dhub_intr_all_dump_status(void);

/**
 * \brief Enable or disable a DHUB channel interrupt.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param intr DHUB interrupt index to configure.
 * \param enable Non-zero to enable, zero to disable.
 */
void i2s_dhub_intr_enable(HDL_dhub2d *pdhubHandle, int intr, int enable);

/**
 * \brief Check and clear interrupt status for a single DHUB channel.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param intr DHUB interrupt index to query.
 *
 * \return Non-zero if an interrupt was pending, zero otherwise.
 */
int i2s_dhub_intr_check_status(HDL_dhub2d *pdhubHandle, int intr);

/**
 * \brief Register an interrupt handler for a DHUB channel.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param intr DHUB interrupt index to register.
 * \param pArgs User argument passed to the handler.
 * \param intrHandler Interrupt handler callback.
 */
void i2s_dhub_intr_register_handler(HDL_dhub2d *pdhubHandle, int intr, void *pArgs, I2S_DHUB_INTR_HANDLER intrHandler);

/**
 * \brief Dispatch DHUB interrupts to registered handlers.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param instat Interrupt status bitmap.
 */
void i2s_dhub_intr_handler(HDL_dhub2d *pdhubHandle, uint32_t instat);

/**
 * \brief Log interrupt debug state to the DHUB debug register.
 *
 * \param module Module index to log.
 */
void i2s_dhub_intr_log_to_reg(int module);

/**
 * \brief Configure a DHUB channel for 2nd DMA usage.
 *
 * \param cfg_param DHUB configuration parameters.
 * \param dmaId DHUB channel index.
 * \param mtuByte MTU size in bytes.
 *
 * \return DHUB status code.
 */
int i2s_dhub_set_channel_cfg(I2S_DHUB_CFG_2NDDMA_PARAM *cfg_param,
                             int32_t dmaId, int32_t mtuByte);

/**
 * \brief Program the DHUB configuration queue for 2nd DMA usage.
 *
 * \param cfg_param DHUB configuration parameters.
 *
 * \return DHUB status code.
 */
uint32_t i2s_dhub_cfg_2nddma(I2S_DHUB_CFG_2NDDMA_PARAM *cfg_param);

/**
 * \brief Update DHUB channel QoS configuration.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param qosMask Bitmask indicating channels with QoS enabled.
 *
 * \return DHUB status code.
 */
int i2s_dhub_update_channel_cfg(HDL_dhub2d *pdhubHandle, uint32_t qosMask);

/**
 * \brief Deinitialize the I2S DHUB context.
 *
 * This function releases resources used by the I2S DHUB.
 *
 * \return None.
 */
void i2s_dhub_context_deinit(void);

#endif // __I2S_DHUB_H__
