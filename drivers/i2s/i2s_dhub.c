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

#include "i2s_dhub.h"

#include "dhub_common.h"
#include "dhub_config.h"
#include "dhub_util.h"
#include "logger.h"
#include "syna_device.h"
#include "FreeRTOS.h"
#include "task.h"

#include <stdbool.h>
#include <stdint.h>

static HDL_dhub2d i2s_dhub_handle;

static DHUB_channel_config i2s_dhub_channel_config[I2S_NUM_OF_CHANNELS] =
{
    /* I2S1 TX (Write) */
    {
        .chanId        = I2S1_TX_CHANNEL_ID,
        .chanCmdBase   = I2S1_R_CHAN_CMD_BASE,
        .chanDataBase  = I2S1_R_CHAN_DATA_BASE,
        .chanCmdSize   = I2S1_R_CHAN_CMD_SIZE,
        .chanDataSize  = I2S1_R_CHAN_DATA_SIZE,
        .chanMtuSize   = dHubChannel_CFG_MTU_8byte,
        .chanQos       = 0,
        .chanSelfLoop  = 0,
        .chanEnable    = 1,
    },

    /* I2S1 RX (Read) */
    {
        .chanId        = I2S1_RX_CHANNEL_ID,
        .chanCmdBase   = I2S1_W_CHAN_CMD_BASE,
        .chanDataBase  = I2S1_W_CHAN_DATA_BASE,
        .chanCmdSize   = I2S1_W_CHAN_CMD_SIZE,
        .chanDataSize  = I2S1_W_CHAN_DATA_SIZE,
        .chanMtuSize   = dHubChannel_CFG_MTU_8byte,
        .chanQos       = 0,
        .chanSelfLoop  = 0,
        .chanEnable    = 1,
    },

    /* I2S2 TX */
    {
        .chanId        = I2S2_TX_CHANNEL_ID,
        .chanCmdBase   = I2S2_R_CHAN_CMD_BASE,
        .chanDataBase  = I2S2_R_CHAN_DATA_BASE,
        .chanCmdSize   = I2S2_R_CHAN_CMD_SIZE,
        .chanDataSize  = I2S2_R_CHAN_DATA_SIZE,
        .chanMtuSize   = dHubChannel_CFG_MTU_8byte,
        .chanQos       = 0,
        .chanSelfLoop  = 0,
        .chanEnable    = 1,
    },

    /* I2S2 RX */
    {
        .chanId        = I2S2_RX_CHANNEL_ID,
        .chanCmdBase   = I2S2_W_CHAN_CMD_BASE,
        .chanDataBase  = I2S2_W_CHAN_DATA_BASE,
        .chanCmdSize   = I2S2_W_CHAN_CMD_SIZE,
        .chanDataSize  = I2S2_W_CHAN_DATA_SIZE,
        .chanMtuSize   = dHubChannel_CFG_MTU_8byte,
        .chanQos       = 0,
        .chanSelfLoop  = 0,
        .chanEnable    = 1,
    },

    /* I2S3 TX */
    {
        .chanId        = I2S3_TX_CHANNEL_ID,
        .chanCmdBase   = I2S3_R_CHAN_CMD_BASE,
        .chanDataBase  = I2S3_R_CHAN_DATA_BASE,
        .chanCmdSize   = I2S3_R_CHAN_CMD_SIZE,
        .chanDataSize  = I2S3_R_CHAN_DATA_SIZE,
        .chanMtuSize   = dHubChannel_CFG_MTU_8byte,
        .chanQos       = 0,
        .chanSelfLoop  = 0,
        .chanEnable    = 1,
    },

    /* I2S3 RX */
    {
        .chanId        = I2S3_RX_CHANNEL_ID,
        .chanCmdBase   = I2S3_W_CHAN_CMD_BASE,
        .chanDataBase  = I2S3_W_CHAN_DATA_BASE,
        .chanCmdSize   = I2S3_W_CHAN_CMD_SIZE,
        .chanDataSize  = I2S3_W_CHAN_DATA_SIZE,
        .chanMtuSize   = dHubChannel_CFG_MTU_8byte,
        .chanQos       = 0,
        .chanSelfLoop  = 0,
        .chanEnable    = 1,
    },
};

static const char * const i2s_dhub_chan_name[] = {
    "I2S1_R",
    "I2S1_W",
    "I2S2_R",
    "I2S2_W",
    "I2S3_R",
    "I2S3_W"
};

static const char * const i2s_dhub_name = "AVIO DHUB";

static const char * const i2s_dhub_intr_name[] = {
    "CH0_intr",
    "CH1_intr",
    "CH2_intr",
    "CH3_intr",
    "CH4_intr",
    "CH5_intr",
    "CH6_intr",
    "CH7_intr",
    "CH8_intr",
    "CH9_intr",
    "CH10_intr",
    "CH11_intr",
    "CH12_intr",
    "CH13_intr",
    "CH14_intr",
    "CH15_intr",
    "avio_intr0",
    "avio_intr1",
    "avio_intr2",
    "avio_intr3",
    "avio_intr4",
    "avio_intr5",
    "avio_intr6",
    "avio_intr7",
    "avio_intr8",
    "avio_intr9",
    "avio_intr10",
    "avio_intr11",
    "avio_intr12",
    "avio_intr13",
    "avio_intr14",
    "avio_intr15"
};

static bool i2s_dhub_initialized = false;

/**
 * \brief Validate a DHUB handle pointer.
 *
 * \param pdhubHandle DHUB handle pointer to validate.
 *
 * \return true if the handle is valid, false otherwise.
 */
static bool i2s_dhub_is_valid_handle(const HDL_dhub2d *pdhubHandle)
{
    return (pdhubHandle != NULL) && (pdhubHandle == &i2s_dhub_handle);
}

/**
 * \brief Get the DHUB handle.
 *
 * This function returns a pointer to the DHUB handle.
 *
 * \return A pointer to the DHUB handle.
 */
HDL_dhub2d *i2s_dhub_backend_get_handle(void)
{
    return &i2s_dhub_handle;
}

/**
 * \brief Validate a DHUB channel index.
 *
 * \param channel Channel index to validate.
 *
 * \return true if the channel index is valid, false otherwise.
 */
static bool i2s_dhub_is_valid_channel(int channel)
{
    return (channel >= 0) && (channel < I2S_NUM_OF_CHANNELS);
}

/**
 * \brief Validate a DHUB interrupt index.
 *
 * \param intr Interrupt index to validate.
 *
 * \return true if the interrupt index is valid, false otherwise.
 */
static bool i2s_dhub_is_valid_intr(int intr)
{
    return (intr >= 0) && (intr < I2S_DHUB_INTR_HANDLER_MAX);
}

/**
 * \brief Return a bitmask for the specified DHUB channel.
 *
 * \param channel Channel index.
 *
 * \return Bitmask for the channel, or 0 if invalid.
 */
static uint32_t i2s_dhub_channel_mask(int channel)
{
    if (!i2s_dhub_is_valid_channel(channel) || ((unsigned int)channel >= (sizeof(uint32_t) * 8U))) {
        return 0U;
    }

    return (1U << (unsigned int)channel);
}

/**
 * \brief Return a bitmask for the specified DHUB interrupt index.
 *
 * \param intr Interrupt index.
 *
 * \return Bitmask for the interrupt, or 0 if invalid.
 */
static uint32_t i2s_dhub_intr_mask(int intr)
{
    if (!i2s_dhub_is_valid_intr(intr) || ((unsigned int)intr >= (sizeof(uint32_t) * 8U))) {
        return 0U;
    }

    return (1U << (unsigned int)intr);
}

static bool i2s_dhub_ptr_to_u32(const void *ptr, uint32_t *out_addr)
{
    uintptr_t addr;

    if ((ptr == NULL) || (out_addr == NULL)) {
        return false;
    }

    addr = (uintptr_t)ptr;
    if (addr > (uintptr_t)UINT32_MAX) {
        return false;
    }

    *out_addr = (uint32_t)addr;
    return true;
}

/**
 * \brief Enable or disable the shared I2S DHUB interrupt line.
 *
 * \param cpuId CPU identifier used for interrupt routing.
 * \param enable Non-zero to enable the IRQ, zero to disable it.
 */
void i2s_dhub_backend_irq_control(int32_t cpuId, int32_t enable)
{
    i2s_dhub_soc_irq_control(cpuId, enable);
}

/**
 * \brief Deinitialize the shared I2S DHUB backend for a CPU domain.
 *
 * \param cpuId CPU identifier used for interrupt routing.
 */
void i2s_dhub_backend_deinit(int32_t cpuId)
{
    taskENTER_CRITICAL();
    if (!i2s_dhub_initialized) {
        taskEXIT_CRITICAL();
        return;
    }
    i2s_dhub_initialized = false;
    taskEXIT_CRITICAL();

    i2s_dhub_soc_irq_control(cpuId, 0);
    DHUB_Context_Deinit();
}

/**
 * \brief Initialize the shared I2S DHUB backend for a CPU domain.
 *
 * \param cpuId CPU identifier used for interrupt routing.
 */
void i2s_dhub_backend_init(int32_t cpuId)
{
    taskENTER_CRITICAL();
    if (i2s_dhub_initialized) {
        taskEXIT_CRITICAL();
        return;
    }
    i2s_dhub_initialized = true;
    taskEXIT_CRITICAL();

    /* Initialize the DHUB context with required details. */
    DHUB_InitContext(DHUB_128bBCM_TYPE_64b, MEMMAP_I2S_BCM_REG_BASE, 0);

    /* Use default interrupt-clear policy unless configured elsewhere. */
    DHUB_ConfigContext(0);

    /* Allow dhub to be initialized only once */
    DhubInitialization(
        cpuId,
        Aio64b_DHUB_BASE,
        Aio64b_HBO_SRAM_BASE,
        &i2s_dhub_handle,
        i2s_dhub_channel_config,
        I2S_NUM_OF_CHANNELS,
        DHUB_TYPE_64BIT,
        (char *)i2s_dhub_name,
        (char **)i2s_dhub_chan_name,
        (char **)i2s_dhub_intr_name
    );

    /* Register dhub interrupt handler */
    i2s_dhub_soc_irq_control(cpuId, 1);
}

/**
 * \brief Clear a completed interrupt/pending state for a DHUB channel.
 *
 * \param ch Logical channel identifier.
 * \param pdhubHandle Shared DHUB handle.
 */
void i2s_dhub_channel_clear(int ch, HDL_dhub2d *pdhubHandle)
{
    HDL_semaphore *pSemHandle;
    uint32_t ch_mask;

    if (!i2s_dhub_is_valid_handle(pdhubHandle)) {
        return;
    }
    ch_mask = i2s_dhub_channel_mask(ch);
    if (ch_mask == 0U) {
        return;
    }
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
    if (pSemHandle == NULL) {
        return;
    }

    while ((semaphore_chk_full(pSemHandle, -1) & ch_mask) != 0U)
    {
        /* pop sema */
        semaphore_pop(pSemHandle, ch, 1);
        semaphore_clr_full(pSemHandle, ch);
    }
}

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
int i2s_dhub_channel_submit(int ch, uint32_t buff, uint32_t buff_size, HDL_dhub2d *pdhubHandle)
{
    int result;
    const int chk_sem_id = 0;
    const int upd_sem_id = 0;

    if (!i2s_dhub_is_valid_handle(pdhubHandle) ||
        !i2s_dhub_is_valid_channel(ch) ||
        (buff_size == 0U)) {
        return 0;
    }

    result =
        dhub_channel_write_cmd(
            &pdhubHandle->dhub,      /*! Handle to HDL_dhub */
            ch,                      /*! Channel ID */
            buff,                    /*! CMD: buffer address */
            (int)buff_size,          /*! CMD: number of bytes to transfer */
            0,                       /*! CMD: semaphore operation at CMD/MTU (0/1) */
            chk_sem_id,              /*! CMD: non-zero to check semaphore */
            upd_sem_id,              /*! CMD: non-zero to update semaphore */
            1,                       /*! CMD: raise interrupt at CMD finish */
            NULL,                    /*! NULL -> directly update dHub
                                         Non-NULL -> receive programming sequence
                                          in (addr, data) pairs */
            0                        /*! Current cmdQ pointer (64-bit word)
                                          0 -> read from HW
                                          Otherwise -> updated pointer returned */
        );

    if (!result) {
        LOG_DEBUG(LOG_MOD_I2S, "Fail to write command to channel %d\n", ch);
    }
    return result;
}

/**
 * \brief Wait for a DHUB channel transfer to complete.
 *
 * \param ch Logical channel identifier.
 * \param timeout Timeout in milliseconds. Zero means no wait.
 * \param pdhubHandle Shared DHUB handle.
 *
 * \return 0 on success, -1 on timeout or invalid input.
 */
int i2s_dhub_channel_wait_complete(int ch, int32_t timeout, HDL_dhub2d *pdhubHandle)
{
    uint32_t sem_full_mask;
    uint32_t ch_mask;
    TickType_t poll_delay_ticks;
    TickType_t start_tick;
    TickType_t timeout_ticks;
    int seen_activity = 0;
    HDL_semaphore *pSemHandle;

    if (!i2s_dhub_is_valid_handle(pdhubHandle) || (timeout < 0)) {
        return -1;
    }

    ch_mask = i2s_dhub_channel_mask(ch);
    if (ch_mask == 0U) {
        return -1;
    }
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
    if (pSemHandle == NULL) {
        return -1;
    }
    if (timeout == 0) {
        sem_full_mask = semaphore_chk_full(pSemHandle, -1);
        if ((sem_full_mask & ch_mask) == 0U) {
            return -1;
        }
        semaphore_pop(pSemHandle, ch, 1);
        semaphore_clr_full(pSemHandle, ch);
        return 0;
    }

    poll_delay_ticks = pdMS_TO_TICKS(1U);
    if (poll_delay_ticks == 0U) {
        poll_delay_ticks = 1U;
    }
    timeout_ticks = pdMS_TO_TICKS((TickType_t)timeout);
    if (timeout_ticks == 0U) {
        timeout_ticks = 1U;
    }
    start_tick = xTaskGetTickCount();

    while (((sem_full_mask = semaphore_chk_full(pSemHandle, -1)) & ch_mask) == 0U)
    {
        uint32_t busy = dhub_channel_busy(&pdhubHandle->dhub);
        uint32_t pending = dhub_channel_pending(&pdhubHandle->dhub);

        if (((busy | pending) & ch_mask) != 0U) {
            seen_activity = 1;
        } else if (seen_activity) {
            return 0;
        }

        vTaskDelay(poll_delay_ticks);
        if ((xTaskGetTickCount() - start_tick) >= timeout_ticks)
        {
            LOG_DEBUG(LOG_MOD_I2S, "DMA timeout on channel %d\n", ch);
            return -1;
        }
    }

    /* pop sema */
    semaphore_pop(pSemHandle, ch, 1);
    semaphore_clr_full(pSemHandle, ch);
    if ((semaphore_chk_full(pSemHandle, -1) & ch_mask) != 0U)
    {
        LOG_DEBUG(LOG_MOD_I2S, "Error: dHub channel %d interrupt is NOT cleared\n", ch);
        return -1;
    }

    return 0;
}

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
                             int32_t dmaId, int32_t mtuByte)
{
    HDL_dhub *dhub;
    uint32_t reg_addr;
    T32dHubChannel_CFG  cfg;
    DHUB_channel_config *dhub_config = NULL;

    if ((cfg_param == NULL) ||
        !i2s_dhub_is_valid_handle(cfg_param->pdhubHandle) ||
        !i2s_dhub_is_valid_channel(dmaId)) {
        return SYNA_DHUB_EBADPARAM;
    }

    dhub = (HDL_dhub *)&cfg_param->pdhubHandle->dhub;
    dhub_config = i2s_dhub_channel_config;

    switch (mtuByte)
    {
        case dHubChannel_CFG_MTU_8byte:
            dhub->MTUb[dmaId] = 3;
            break;
        case dHubChannel_CFG_MTU_32byte:
            dhub->MTUb[dmaId] = 5;
            break;
        case dHubChannel_CFG_MTU_128byte:
            dhub->MTUb[dmaId] = 7;
            break;
        case dHubChannel_CFG_MTU_4096byte:
            dhub->MTUb[dmaId] = 12;
            break;
        default:
            return SYNA_DHUB_EBADPARAM;
    }

    cfg.u32 = 0;
    cfg.uCFG_MTU = mtuByte;
    cfg.uCFG_QoS = dhub_config[dmaId].chanQos;
    cfg.uCFG_selfLoop = dhub_config[dmaId].chanSelfLoop;
    switch (cfg_param->chan_param.uchInverseScanMode)
    {
        case 0:
            cfg.uCFG_hScan = 0;
            cfg.uCFG_vScan = 0;
            break;
        case 1:
            cfg.uCFG_hScan = 1;
            cfg.uCFG_vScan = 0;
            break;
        case 2:
            cfg.uCFG_hScan = 0;
            cfg.uCFG_vScan = 1;
            break;
        case 3:
            cfg.uCFG_hScan = 1;
            cfg.uCFG_vScan = 1;
            break;
        default:
            return SYNA_DHUB_EBADPARAM;
    }

    reg_addr = dhub->ra + RA_dHubReg_ARR + ((uint32_t)dmaId * sizeof(SIE_dHubChannel));
    (void)reg_addr;
    dhub_config[dmaId].chanMtuSize = mtuByte;

    return SYNA_DHUB_OK;
}

/**
 * \brief Program the DHUB configuration queue for 2nd DMA usage.
 *
 * \param cfg_param DHUB configuration parameters.
 *
 * \return DHUB status code.
 */
uint32_t i2s_dhub_cfg_2nddma(I2S_DHUB_CFG_2NDDMA_PARAM *cfg_param)
{
    int32_t burst = 0;
    int32_t step1 = 0;
    int32_t size1 = 0;
    int32_t step2 = 0;
    int32_t size2 = 0;
    uint32_t ret_val;
    int32_t *cfg_q;

    if ((cfg_param == NULL) || (cfg_param->cfgQ == NULL)) {
        return SYNA_DHUB_EBADPARAM;
    }

    burst = cfg_param->width;
    step1 = cfg_param->width;
    size1 = 1;

    step2 = cfg_param->stride;

    size2 = cfg_param->height;
    cfg_q = cfg_param->cfgQ;
    if (cfg_param->dmaId == cfg_param->chan_param.channelDmaId[0]) {
        if (!i2s_dhub_ptr_to_u32((const void *)(cfg_q + 2),
                                    &cfg_param->chan_param.last_frame_addrY)) {
            return SYNA_DHUB_EBADPARAM;
        }
    }
    if (cfg_param->dmaId == cfg_param->chan_param.channelDmaId[1]) {
        if (!i2s_dhub_ptr_to_u32((const void *)(cfg_q + 2),
                                    &cfg_param->chan_param.last_frame_addrUV)) {
            return SYNA_DHUB_EBADPARAM;
        }
    } else {
        cfg_param->chan_param.last_frame_addrUV = 0;
    }
    ret_val = START_2NDDMA(
        cfg_param->dhubId,
        cfg_param->dmaId,
        cfg_param->addr,
        burst,
        step1,
        size1,
        step2,
        size2,
        (T64b *)cfg_param->cfgQ
    );

    return ret_val;
}

/**
 * \brief Update DHUB channel QoS configuration.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param qosMask Bitmask indicating channels with QoS enabled.
 *
 * \return DHUB status code.
 */
int i2s_dhub_update_channel_cfg(HDL_dhub2d *pdhubHandle, uint32_t qosMask)
{
    DHUB_channel_config *dhub_config;
    int i, nChan = 0;

    if (!i2s_dhub_is_valid_handle(pdhubHandle)) {
        return SYNA_DHUB_EBADPARAM;
    }

    dhub_config = i2s_dhub_channel_config;
    nChan = I2S_NUM_OF_CHANNELS;

    for (i = 0; i < nChan; i++) {
        dhub_config[i].chanQos = ((qosMask & (1U << (unsigned int)i)) != 0) ? 1 : 0;
    }

    return SYNA_DHUB_OK;
}

void i2s_dhub_context_deinit(void)
{
    DHUB_Context_Deinit();
}

/**
 * \brief Dump interrupt counters and channel status for all DHUB channels.
 *
 * \param pdhubHandle Shared DHUB handle.
 */
void i2s_dhub_intr_all_dump_dhub_status(HDL_dhub2d *pdhubHandle)
{
    DHUB_CONTEXT_INFO *pCtxInfo = DHUB_GetContextInfoByHandle(pdhubHandle);
    DHUB_channel_config *dhub_config;
    int32_t numOfChans;
    const char *dhubName;
    char **chanName;
    const char *notDefinedStr = "-NA-";
    int32_t i;
    int32_t chanId;

    if (!i2s_dhub_is_valid_handle(pdhubHandle) || !pCtxInfo) {
        return;
    }

    dhub_config = pCtxInfo->pDhubConfig;
    numOfChans = pCtxInfo->numOfChans;
    dhubName = pCtxInfo->dhubName;
    chanName = pCtxInfo->chanName;

    LOG_DEBUG(LOG_MOD_I2S, "DHUB: %s\n", dhubName ? dhubName : notDefinedStr);
    LOG_DEBUG(LOG_MOD_I2S, "%18s) \t:     chanId  Empty    Full     AlmostEmpty  AlmostFull\n",
              "Sl#(ChannelName       ");

    for (i = 0; i < numOfChans; i++)
    {
        chanId = dhub_config[i].chanId;
        LOG_DEBUG(LOG_MOD_I2S, "%2d (%-18s) \t: %8X %8X %8X %8X     %8X\n", i,
                  chanName ? chanName[chanId] : notDefinedStr, chanId,
                  pCtxInfo->DhubChannelIntrCount[i][0],
                  pCtxInfo->DhubChannelIntrCount[i][1],
                  pCtxInfo->DhubChannelIntrCount[i][2],
                  pCtxInfo->DhubChannelIntrCount[i][3]);
    }
}

/**
 * \brief Enable or disable a DHUB channel interrupt.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param intr DHUB interrupt index to configure.
 * \param enable Non-zero to enable, zero to disable.
 */
void i2s_dhub_intr_enable(HDL_dhub2d *pdhubHandle, int intr, int enable)
{
    HDL_semaphore *pSemHandle;
    uint32_t intr_mask;

    if (!i2s_dhub_is_valid_handle(pdhubHandle)) {
        return;
    }
    intr_mask = i2s_dhub_intr_mask(intr);
    if (intr_mask == 0U) {
        return;
    }

    LOG_DEBUG(LOG_MOD_I2S, "i2s_dhub_intr_enable enable %d\n", enable);
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
    if (pSemHandle == NULL) {
        return;
    }
    semaphore_cfg(pSemHandle, intr, 1, 0);
    semaphore_clr_full(pSemHandle, intr);
    semaphore_intr_enable(pSemHandle, intr, 0, enable, 0, 0, 0);
}

/**
 * \brief Enable or disable all interrupt sources for a DHUB channel.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param intr DHUB interrupt index to configure.
 * \param enable_mask Mask of interrupt sources to enable.
 */
void i2s_dhub_intr_all_enable(HDL_dhub2d *pdhubHandle, int intr, uint32_t enable_mask)
{
    HDL_semaphore *pSemHandle;
    int emptyFlag = I2S_DHUB_CHAN_INTR_MASK_EMPTY_FLAG(enable_mask);
    int fullFlag = I2S_DHUB_CHAN_INTR_MASK_FULL_FLAG(enable_mask);
    int almostEmptyFlag = I2S_DHUB_CHAN_INTR_MASK_ALMOSTEMPTY_FLAG(enable_mask);
    int almostFullFlag = I2S_DHUB_CHAN_INTR_MASK_ALMOSTFULL_FLAG(enable_mask);

    if (!i2s_dhub_is_valid_handle(pdhubHandle) || !i2s_dhub_is_valid_intr(intr)) {
        return;
    }
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
    if (pSemHandle == NULL) {
        return;
    }
    semaphore_cfg(pSemHandle, intr, 1, 0);

    semaphore_clr_empty(pSemHandle, intr);
    semaphore_clr_full(pSemHandle, intr);
    semaphore_clr_almostEmpty(pSemHandle, intr);
    semaphore_clr_almostFull(pSemHandle, intr);

    semaphore_intr_enable(pSemHandle, intr, emptyFlag, fullFlag, almostEmptyFlag, almostFullFlag, 0);
}

/**
 * \brief Check and clear interrupt status for a DHUB channel.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param intr DHUB interrupt index to query.
 *
 * \return Bitmask of interrupt sources that were pending.
 */
uint32_t i2s_dhub_intr_all_check_status(HDL_dhub2d *pdhubHandle, int intr)
{
    uint32_t intr_clear_mask = 0U;
    HDL_semaphore *pSemHandle;

    if (!i2s_dhub_is_valid_handle(pdhubHandle) || !i2s_dhub_is_valid_intr(intr)) {
        return 0;
    }
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
    if (pSemHandle == NULL) {
        return 0;
    }
    if (semaphore_chk_full(pSemHandle, intr)) {
        semaphore_clr_full(pSemHandle, intr);
        intr_clear_mask |= I2S_DHUB_CHAN_INTR_MASK_GETMASK(I2S_DHUB_CHAN_INTR_MASK_FULL_NDX);
    }
    if (semaphore_chk_empty(pSemHandle, intr)) {
        semaphore_clr_empty(pSemHandle, intr);
        intr_clear_mask |= I2S_DHUB_CHAN_INTR_MASK_GETMASK(I2S_DHUB_CHAN_INTR_MASK_EMPTY_NDX);
    }
    if (semaphore_chk_almostEmpty(pSemHandle, intr)) {
        semaphore_clr_almostEmpty(pSemHandle, intr);
        intr_clear_mask |= I2S_DHUB_CHAN_INTR_MASK_GETMASK(I2S_DHUB_CHAN_INTR_MASK_ALMOSTEMPTY_NDX);
    }
    if (semaphore_chk_almostFull(pSemHandle, intr)) {
        semaphore_clr_almostFull(pSemHandle, intr);
        intr_clear_mask |= I2S_DHUB_CHAN_INTR_MASK_GETMASK(I2S_DHUB_CHAN_INTR_MASK_ALMOSTFULL_NDX);
    }

    return intr_clear_mask;
}

/**
 * \brief Clear and reset interrupt counters for all DHUB channels.
 *
 * \param pdhubHandle Shared DHUB handle.
 */
void i2s_dhub_intr_all_clear_dhub_status(HDL_dhub2d *pdhubHandle)
{
    DHUB_CONTEXT_INFO *pCtxInfo = DHUB_GetContextInfoByHandle(pdhubHandle);
    int i, j, chanId, intr;

    HDL_semaphore *pSemHandle;
    if (!i2s_dhub_is_valid_handle(pdhubHandle) || (pCtxInfo == NULL)) {
        return;
    }

    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
    if (pSemHandle == NULL) {
        return;
    }

    for (i = 0; i < pCtxInfo->numOfChans; i++)
    {
        chanId = pCtxInfo->pDhubConfig[i].chanId;
        intr = chanId;
        semaphore_clr_empty(pSemHandle, intr);
        semaphore_clr_full(pSemHandle, intr);
        semaphore_clr_almostEmpty(pSemHandle, intr);
        semaphore_clr_almostFull(pSemHandle, intr);

        for (j = 0; j < 4; j++)
        {
            pCtxInfo->DhubChannelIntrCount[i][j] = 0;
        }
    }
}

/**
 * \brief Update interrupt counters for all DHUB channels.
 *
 * \param pdhubHandle Shared DHUB handle.
 */
void i2s_dhub_intr_all_update_dhub_status(HDL_dhub2d *pdhubHandle)
{
    DHUB_CONTEXT_INFO *pCtxInfo = DHUB_GetContextInfoByHandle(pdhubHandle);
    int i;
    int j;
    int chanId;
    uint32_t clearStatus;

    if (!i2s_dhub_is_valid_handle(pdhubHandle) || (pCtxInfo == NULL)) {
        return;
    }

    for (i = 0; i < pCtxInfo->numOfChans; i++)
    {
        chanId = pCtxInfo->pDhubConfig[i].chanId;
        clearStatus = i2s_dhub_intr_all_check_status(pdhubHandle, chanId);
        for (j = 0; j < 4; j++)
        {
            if (clearStatus & (I2S_DHUB_CHAN_INTR_MASK_GETMASK(j))) {
                pCtxInfo->DhubChannelIntrCount[i][j]++;
            }
        }
    }
}

/**
 * \brief Iterate all DHUB contexts and invoke the supplied callback.
 *
 * \param dhubIntrAllFunc Callback invoked per DHUB context.
 */
void i2s_dhub_intr_all_iterate(i2s_dhub_intr_all_func_t dhubIntrAllFunc)
{
    int ndx = 0;

    while (1) {
        DHUB_CONTEXT_INFO *pCtxInfo = DHUB_GetContextInfo(ndx);
        if (pCtxInfo) {
            dhubIntrAllFunc(pCtxInfo->pDhubHandle);
            ndx++;
        } else {
            break;
        }
    }
}

/**
 * \brief Update interrupt counters for all DHUB channels.
 */
void i2s_dhub_intr_all_update_status(void)
{
    i2s_dhub_intr_all_iterate(i2s_dhub_intr_all_update_dhub_status);
}

/**
 * \brief Clear and reset interrupt counters for all DHUB channels.
 */
void i2s_dhub_intr_all_clear_status(void)
{
    i2s_dhub_intr_all_iterate(i2s_dhub_intr_all_clear_dhub_status);
}

/**
 * \brief Dump interrupt counters and channel status for all DHUB channels.
 */
void i2s_dhub_intr_all_dump_status(void)
{
    i2s_dhub_intr_all_iterate(i2s_dhub_intr_all_dump_dhub_status);
}

/**
 * \brief Check and clear interrupt status for a single DHUB channel.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param intr DHUB interrupt index to query.
 *
 * \return Non-zero if an interrupt was pending, zero otherwise.
 */
int i2s_dhub_intr_check_status(HDL_dhub2d *pdhubHandle, int intr)
{
    uint32_t instat;
    uint32_t intr_status = 0U;
    HDL_semaphore *pSemHandle;
    uint32_t intr_mask;

    if (!i2s_dhub_is_valid_handle(pdhubHandle)) {
        return 0;
    }
    intr_mask = i2s_dhub_intr_mask(intr);
    if (intr_mask == 0U) {
        return 0;
    }
    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
    if (pSemHandle == NULL) {
        return 0;
    }
    instat = semaphore_chk_full(pSemHandle, -1);

    if ((instat & intr_mask) != 0U) {
        semaphore_pop(pSemHandle, intr, 1);
        semaphore_clr_full(pSemHandle, intr);
        intr_status = 1;
    }
    return intr_status;
}

/**
 * \brief Register an interrupt handler for a DHUB channel.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param intr DHUB interrupt index to register.
 * \param pArgs User argument passed to the handler.
 * \param intrHandler Interrupt handler callback.
 */
void i2s_dhub_intr_register_handler(HDL_dhub2d *pdhubHandle, int intr, void *pArgs, I2S_DHUB_INTR_HANDLER intrHandler)
{
    DHUB_CONTEXT_INFO *pCtxInfo = DHUB_GetContextInfoByHandle(pdhubHandle);
    int intrNum = intr;

    if (!i2s_dhub_is_valid_handle(pdhubHandle) || !i2s_dhub_is_valid_intr(intrNum)) {
        return;
    }

    if (pCtxInfo != NULL) {
        pCtxInfo->pIntrHandler[intrNum] = intrHandler;
        pCtxInfo->pIntrHandlerArgs[intrNum] = pArgs;
    }
    i2s_dhub_intr_enable(pdhubHandle, intr,  (intrHandler == NULL) ? 0 : 1);
}

/**
 * \brief Dispatch DHUB interrupts to registered handlers.
 *
 * \param pdhubHandle Shared DHUB handle.
 * \param instat Interrupt status bitmap.
 */
void i2s_dhub_intr_handler(HDL_dhub2d *pdhubHandle, uint32_t instat)
{
    DHUB_CONTEXT_INFO *pCtxInfo = DHUB_GetContextInfoByHandle(pdhubHandle);
    HDL_semaphore *pSemHandle;
    static int optimizedLog = 0;
    int intrNum = 0;

    if (!i2s_dhub_is_valid_handle(pdhubHandle) || (pCtxInfo == NULL)) {
        return;
    }

    pSemHandle = dhub_semaphore(&pdhubHandle->dhub);
    if (pSemHandle == NULL) {
        return;
    }
    if (!instat) {
        if (pSemHandle) {
            instat = semaphore_chk_full(pSemHandle, -1);
        }
    }

    if (optimizedLog) {
        I2S_DEBUG_LOG_DHUB(":START:[%x]\n", instat);
    } else {
        I2S_DEBUG_LOG_DHUB(":START: %s[%p:%x]\n", pCtxInfo->dhubName, pSemHandle, instat);
    }

    while (instat && (intrNum < I2S_DHUB_INTR_HANDLER_MAX)) {
        uint32_t intrMaskId = i2s_dhub_intr_mask(intrNum);

        if (intrMaskId == 0U) {
            break;
        }

        if (instat & intrMaskId) {
            instat &= ~intrMaskId;
            semaphore_pop(pSemHandle, intrNum, 1);
            semaphore_clr_full(pSemHandle, intrNum);
            if (pCtxInfo->pIntrHandler[intrNum]) {
                I2S_DEBUG_LOG_DHUB("Invoke_Handler:%s:%x|%s:\n", pCtxInfo->dhubName, intrNum, pCtxInfo->intrName[intrNum]);
                (*pCtxInfo->pIntrHandler[intrNum])(intrNum, pCtxInfo->pIntrHandlerArgs[intrNum]);
            }
        }
        intrNum++;
    }

    if (optimizedLog) {
        I2S_DEBUG_LOG_DHUB(":END:[%x]\n", instat);
    } else {
        optimizedLog = 1;
        I2S_DEBUG_LOG_DHUB(":END: %s[%p:%x] \n", pCtxInfo->dhubName, pSemHandle, instat);
    }
}

/**
 * \brief Log interrupt debug state to the DHUB debug register.
 *
 * \param module Module index to log.
 */
void i2s_dhub_intr_log_to_reg(int module)
{
    static int logged_reg_addr = 0;
    uint32_t reg_addr = 0;
    uintptr_t debug_log_reg_addr = (uintptr_t)&g_dhubContext.debugLogReg;
    uintptr_t debug_log_mod_addr = (uintptr_t)g_dhubContext.debugLogMod;

    if (!logged_reg_addr) {
        logged_reg_addr = 1;
        LOG_DEBUG(LOG_MOD_I2S,
                  "I2S Debug Reg Address = %x, Variable Addr = %lx/%lx\n",
                  reg_addr,
                  (unsigned long)debug_log_reg_addr,
                  (unsigned long)debug_log_mod_addr);
    }

    if (_IS_I2S_DEBUG_LOG_REG_ENABLE(module)) {
        int msbBitPos, lsbBitPos;
        /* Bit positions: <15-12><11-8><7-4><3-0> */
        msbBitPos = ((module + 1) * 4);
        lsbBitPos = msbBitPos - 4;
        msbBitPos -= 1;
        _BFSET_(g_dhubContext.debugLogReg, msbBitPos, lsbBitPos, g_dhubContext.debugLogMod[module]);
        if (reg_addr) {
            DHUB_REG_WRITE32(reg_addr, g_dhubContext.debugLogReg);
        }
        g_dhubContext.debugLogMod[module] = (g_dhubContext.debugLogMod[module] + 1) & 0xF;
    }
}
