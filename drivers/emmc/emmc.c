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

/*
 * \file    emmc.c
 *
 * \brief   This file contains API and local functions of the eMMC driver
 *
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "emmc.h"
#include "logger.h"
#include "emmchc.h"
#include "irq.h"

/*******************************************************************************
*                              Type definitions
*******************************************************************************/

/**
 * \brief Context for a single eMMC instance.
 *
 * This structure holds information of an eMMC controller
 * including its base address, IRQ line, and block size.
 */
typedef struct {
    uint32_t base_address;  /**< eMMC host register base */
    IRQn_Type irq;          /**< NVIC IRQ line for this instance */
    uint32_t block_size;    /**< Block size for this instance */
} emmc_ctx_t;

/*******************************************************************************
*                            Variable declarations
*******************************************************************************/

#define EMMC_IRQ_DEFAULT_PRIORITY 6U

#define EMMC_CTX(ID, BASE, IRQNUM)                \
    static emmc_ctx_t emmc_ctx_##ID = {           \
        .base_address = (uint32_t)(BASE),        \
        .irq          = (IRQn_Type)(IRQNUM),     \
        .block_size   = EMMC_BLOCK_SIZE,         \
    };
SOC_EMMC_LIST
#undef EMMC_CTX

static emmc_ctx_t * const emmc_ctx_map[EMMC_COUNT] = {
    #define EMMC_CTX(ID, BASE, IRQNUM) (&emmc_ctx_##ID),
    SOC_EMMC_LIST
    #undef EMMC_CTX
};

const char * const emmc_hwpart_names[] = {
    "user",   /* EMMC_HWPART_DEFAULT */
    "boot0",  /* EMMC_HWPART_BOOT1 */
    "boot1",  /* EMMC_HWPART_BOOT2 */
    "rpmb",   /* EMMC_HWPART_RPMB */
    "gp1",    /* EMMC_HWPART_GP1 */
    "gp2",    /* EMMC_HWPART_GP2 */
    "gp3",    /* EMMC_HWPART_GP3 */
    "gp4",    /* EMMC_HWPART_GP4 */
};

/*******************************************************************************
*                             Function Definitions
*******************************************************************************/

/**
 * \brief Retrieves the eMMC context structure for the specified eMMC instance.
 * \param id eMMC Instance ID.
 * \return Pointer to the corresponding eMMC context.
 */
__STATIC_INLINE emmc_ctx_t *get_emmc_ctx(emmc_instance_en id)
 {
     return  emmc_ctx_map[id];
}

emmc_status_en emmc_intr_enable(emmc_instance_en id, int enable);
void emmc_handle_isr(emmc_instance_en id);

static int emmc_irq_wrapper(unsigned int param)
{
    emmc_instance_en id = (emmc_instance_en)param;
    emmc_intr_enable(id, 0);
    emmc_handle_isr(id);
    emmc_intr_enable(id, 1);
    return 0;
}

/**
 * \brief Enable/disable NVIC interrupt for eMMC instance.
 * \param ctx Pointer to eMMC context structure.
 * \param enable 1 to enable, 0 to disable interrupt.
 * \return uint32_t Always returns 0.
 */
__STATIC_INLINE uint32_t emmc_enable_irq(emmc_ctx_t *ctx, int enable)
{
    if (enable)
       irq_enable((unsigned int)ctx->irq);
    else
       irq_disable((unsigned int)ctx->irq);
    return 0;
}

/**
 * \brief Enable/disable eMMC interrupts
 * \param enable 1 to enable, 0 to disable
 * \return void
 */
 __STATIC_INLINE void emmc_intr_switch(int enable)
{
    g_emmc_config.intr_flag = enable;
}

/**
 * \brief Initialize an eMMC controller instance.
 * \param id The eMMC instance ID to initialize.
 * \return emmc_status_en
 */
emmc_status_en emmc_init(emmc_instance_en id)
{
    emmc_ctx_t *ctx = get_emmc_ctx(id);
    int ret_val;
    if (!ctx)
        return (uint32_t)EMMC_ERROR_INVALID_INSTANCE;

    emmc_soc_init();
    irq_request((unsigned int)ctx->irq, EMMC_IRQ_DEFAULT_PRIORITY,
                emmc_irq_wrapper, (unsigned int)id);

    emmc_setup_prop((uint32_t)ctx->base_address);

    g_emmc_config.bus_width = EMMC_DEVICEBW_SDR8B;
    g_emmc_config.current_speed_mode = EMMC_MODE_LEGACY;
    g_emmc_config.bus_vol  = 1;

    int result = emmc_hc_init((uint32_t)ctx->base_address, g_emmc_config.bus_vol);
    if (result != 0) {
        LOG_ERROR(LOG_MOD_EMMC, "EMMC_HC_Init failed: %d\n", result);
        return (uint32_t)result;
    }

    emmc_intr_switch(1);
    emmc_hc_cap();

    if (emmc_wait_for_card_detect() == 1) {
        result = emmc_wrp_init(g_emmc_config.dma_mode,
                            g_emmc_config.bus_width,
                            g_emmc_config.tx_delay_sweep_flag,
                            g_emmc_config.intr_flag,
                            (uint32_t)ctx->base_address,
                            g_emmc_config.mi_mode,
                            g_emmc_config.adma_rd_flag,
                            g_emmc_config.adma_wr_flag
                            );
    } else {
        result = NOT_FOUND_ERROR;
    }

    if (result != NO_ERROR) {
        LOG_ERROR(LOG_MOD_EMMC, "EMMC init failed: %d\n", result);
    }

    if (g_emmc_config.intr_err) {
        LOG_ERROR(LOG_MOD_EMMC, "ISR ERR\n");
    }

#if CONFIG_EMMC_MODE_LEGACY_OPT
    ret_val = emmc_set_mode(id, EMMC_MODE_LEGACY);
#elif CONFIG_EMMC_MODE_HSSDR_OPT
    ret_val = emmc_set_mode(id, EMMC_MODE_HSSDR);
#elif CONFIG_EMMC_MODE_HSDDR_OPT
    ret_val = emmc_set_mode(id, EMMC_MODE_HSDDR);
#elif CONFIG_EMMC_MODE_HS200_OPT
    ret_val = emmc_set_mode(id, EMMC_MODE_HS200);
#elif CONFIG_EMMC_MODE_HS400_OPT
    ret_val = emmc_set_mode(id, EMMC_MODE_HS400);
#else
    #error "No valid EMMC mode selected"
#endif
    if(ret_val != NO_ERROR) {
        LOG_ERROR(LOG_MOD_EMMC, "Set mode failed: %d\n", ret_val);
    }

    result += g_emmc_config.intr_err;
    g_emmc_config.intr_err = 0;
    return (uint32_t)result;
}

/**
 * \brief Enable or disable NVIC interrupt for an eMMC instance.
 * \param id The eMMC instance ID for interrupt control.
 * \param enable Interrupt enable control flag.
 * \return emmc_status_en
 */
emmc_status_en emmc_intr_enable(emmc_instance_en id, int enable)
{
    emmc_ctx_t *ctx = get_emmc_ctx(id);
    return emmc_enable_irq(ctx, enable);
}

/**
 * \brief Switch active eMMC partition for an instance.
 * \param id The eMMC instance ID for partition switching.
 * \param partition_number The target partition number to switch to.
 * \return emmc_status_en
 */
emmc_status_en emmc_switch_bootpart(emmc_instance_en id, uint32_t partition_number, uint32_t ack)
{
    emmc_ctx_t *ctx = get_emmc_ctx(id);
    if (!ctx) return (uint32_t)PARAMETER_ERROR;

    if (partition_number > (uint32_t)EMMC_HWPART_GP4) {
        LOG_ERROR(LOG_MOD_EMMC, "Partition %u not implemented (use 0..7)\n", partition_number);
        return (uint32_t)PARAMETER_ERROR;
    }

    emmc_status_en ret = emmc_switch_boot_partition(partition_number, ack, g_emmc_config.intr_flag);
    if (ret) {
        LOG_WARNING(LOG_MOD_EMMC, "Switching to partition %u(%s) failed\n",
                partition_number, emmc_hwpart_names[partition_number]);
    }
    return ret;
}

/**
 * \brief Switch active eMMC partition for an instance.
 * \param id The eMMC instance ID for partition switching.
 * \param partition_number The target partition number to switch to.
 * \return emmc_status_en
 */
emmc_status_en emmc_switch_part(emmc_instance_en id, uint32_t partition_number)
{
    emmc_ctx_t *ctx = get_emmc_ctx(id);
    if (!ctx) return (uint32_t)PARAMETER_ERROR;

    if (partition_number > (uint32_t)EMMC_HWPART_GP4) {
        LOG_ERROR(LOG_MOD_EMMC, "Partition %u not implemented (use 0..7)\n", partition_number);
        return (uint32_t)PARAMETER_ERROR;
    }

    emmc_status_en ret = emmc_switch_partition((int)partition_number, g_emmc_config.intr_flag);
    if (ret) {
        LOG_WARNING(LOG_MOD_EMMC, "Switching to partition %u(%s) failed\n",
                partition_number, emmc_hwpart_names[partition_number]);
    }
    return ret;
}

/**
 * \brief Read bytes from eMMC with block alignment.
 * \param id The eMMC instance ID for the read operation.
 * \param start The byte address to start reading from.
 * \param size The number of bytes to read from the eMMC device.
 * \param buf Pointer to the destination buffer for read data.
 * \return emmc_status_en
 */
emmc_status_en emmc_read_bytes(emmc_instance_en id, uint64_t start, uint32_t size, uint8_t *buf)
{
    emmc_ctx_t *ctx = get_emmc_ctx(id);
    if (!ctx) return (uint32_t)PARAMETER_ERROR;

    if (!buf) return (uint32_t)PARAMETER_ERROR;
    if ((start % ctx->block_size) != 0u) {
        LOG_ERROR(LOG_MOD_EMMC, "Read start must be %u-byte aligned\n", ctx->block_size);
        return (uint32_t)PARAMETER_ERROR;
    }

    uint32_t blks = (size + ctx->block_size - 1u) / ctx->block_size;
    uint32_t start_blk = (uint32_t)(start / ctx->block_size);
    uint32_t end_blk   = start_blk + blks;

    while (start_blk < end_blk) {
        uint32_t chunk = (blks <= 0xFFFFu) ? blks : 0xFFFFu;
        int rc = emmc_read(start_blk, chunk, (uint8_t *)buf, g_emmc_config.intr_flag,
                        g_emmc_config.mi_mode, g_emmc_config.adma_rd_flag, g_emmc_config.adma_wr_flag);
        if (rc != NO_ERROR) {
            LOG_ERROR(LOG_MOD_EMMC, "EMMC read failed @blk %u (cnt %u)\n", start_blk, chunk);
            return (uint32_t)rc;
        }
        blks      -= chunk;
        start_blk += chunk;
        buf       += ctx->block_size * chunk;
    }

    if (g_emmc_config.intr_err) {
        int rc = g_emmc_config.intr_err;
        g_emmc_config.intr_err = 0;
        return (uint32_t)rc;
    }
    return (uint32_t)NO_ERROR;
}

/**
 * \brief Write bytes to eMMC with block alignment.
 * \param id The eMMC instance ID for the write operation.
 * \param start The byte address to start writing to.
 * \param size The number of bytes to write to the eMMC device.
 * \param buf Pointer to the source buffer containing data to write.
 * \return emmc_status_en
 */
emmc_status_en emmc_write_bytes(emmc_instance_en id, uint64_t start, uint32_t size, const uint8_t *buf)
{
    emmc_ctx_t *ctx = get_emmc_ctx(id);
    if (!ctx) return (uint32_t)PARAMETER_ERROR;
    if (!buf) return (uint32_t)PARAMETER_ERROR;
    if ((start % ctx->block_size) != 0u) {
        LOG_ERROR(LOG_MOD_EMMC, "Write start must be %u-byte aligned\n", ctx->block_size);
        return (uint32_t)PARAMETER_ERROR;
    }

    uint32_t blks = (size + ctx->block_size - 1u) / ctx->block_size;
    uint32_t start_blk = (uint32_t)(start / ctx->block_size);
    uint32_t end_blk   = start_blk + blks;

    while (start_blk < end_blk) {
        uint32_t chunk = (blks <= 0xFFFFu) ? blks : 0xFFFFu;
        int rc = emmc_write(start_blk, chunk, buf,
                            g_emmc_config.intr_flag,
                            g_emmc_config.mi_mode,
                            g_emmc_config.adma_rd_flag,
                            g_emmc_config.adma_wr_flag);
        if (rc != NO_ERROR) {
            LOG_ERROR(LOG_MOD_EMMC, "EMMC write failed @blk %u (cnt %u)\n", start_blk, chunk);
            return (uint32_t)rc;
        }
        blks      -= chunk;
        start_blk += chunk;
        buf       += ctx->block_size * chunk;
    }

    if (g_emmc_config.intr_err) {
        int rc = g_emmc_config.intr_err;
        g_emmc_config.intr_err = 0;
        return (uint32_t)rc;
    }

    return (uint32_t)NO_ERROR;
}

/**
 * \brief Get total eMMC capacity in bytes from EXT_CSD register.
 * \param id The eMMC instance ID for capacity query.
 * \return uint64_t
 */
uint64_t emmc_get_capacity_bytes(emmc_instance_en id)
{
    emmc_ctx_t *ctx = get_emmc_ctx(id);
    if (!ctx) return 0ull;
    uint32_t sector_count = g_emmc_config.device_sector_count;
    return (uint64_t)sector_count * 512ull;
}

/**
 * \brief Erase a specified byte range on the eMMC device.
 * \param id The eMMC instance ID for the erase operation.
 * \param start The starting byte address for the erase operation.
 * \param size The number of bytes to erase from the start address.
 * \return emmc_status_en
 */
emmc_status_en emmc_erase_bytes(emmc_instance_en id, uint64_t start, uint64_t size)
{
    emmc_ctx_t *ctx = get_emmc_ctx(id);
    if (!ctx) return (uint32_t)PARAMETER_ERROR;
    return (uint32_t)emmc_erase((long long)start, (long long)size, g_emmc_config.intr_flag);
}


/**
 * \brief Control eMMC bus clock output and frequency.
 * \param id The eMMC instance ID for clock control.
 * \param enable Clock output enable control.
 * \param rate Clock divider or selector value for frequency control.
 * \return emmc_status_en
 */
emmc_status_en emmc_set_clock(emmc_instance_en id, unsigned int enable, unsigned int rate)
{
    emmc_ctx_t *ctx = get_emmc_ctx(id);
    if (!ctx) return (uint32_t)PARAMETER_ERROR;
    return (uint32_t)emmc_clock_config(enable, rate, (uint32_t)ctx->base_address);
}

/**
 * \brief Switch eMMC operating mode for enhanced performance.
 * \param id The eMMC instance ID for mode switching.
 * \param mode The target eMMC operating mode.
 * \return emmc_status_en
 */
emmc_status_en emmc_set_mode(emmc_instance_en id, uint8_t mode)
{
    emmc_ctx_t *ctx = get_emmc_ctx(id);
    if (!ctx) return (uint32_t)PARAMETER_ERROR;
    return (uint32_t)emmc_switch_mode(mode, (uint32_t)ctx->base_address, g_emmc_config.intr_flag);
}

/**
 * \brief Top-level interrupt service routine trampoline.
 * \param id The eMMC instance ID for interrupt handling.
 * \return void
 */
void emmc_handle_isr(emmc_instance_en id)
{
    emmc_ctx_t *ctx = get_emmc_ctx(id);
    if (!ctx) return;
    emmc_isr_bg(NULL);
}

/**
 * \brief Switch partition and read data from the eMMC device.
 * \param id The eMMC instance ID for the operation.
 * \param partition_number The target partition number to switch to and read from.
 * \param start Start address/offset within the selected partition in bytes.
 * \param size The number of bytes to read from the partition.
 * \param buf Pointer to the destination buffer for read data.
 * \return emmc_status_en
 */
emmc_status_en emmc_switch_part_read_bytes(emmc_instance_en id, uint32_t partition_number,
                            uint64_t start, uint32_t size, uint8_t *buf)
{
    emmc_status_en ret = EMMC_OK;
    ret = emmc_switch_part(id, partition_number);
    if (ret != EMMC_OK) {
        LOG_WARNING(LOG_MOD_EMMC, "Switching to partition %u failed ret=%d\n",
                partition_number, ret);
        return ret;
    }
    return emmc_read_bytes(id, start, size, buf);
}

/**
 * \brief Switch partition and write data to the eMMC device.
 * \param id The eMMC instance ID for the operation.
 * \param partition_number The target partition number to switch to and write to.
 * \param start Start address/offset within the selected partition in bytes.
 * \param size The number of bytes to write to the partition.
 * \param buf Pointer to the source buffer containing data to write.
 * \return emmc_status_en
 */
emmc_status_en emmc_switch_part_write_bytes(emmc_instance_en id, uint32_t partition_number,
                            uint64_t start, uint32_t size, uint8_t *buf)
{
    emmc_status_en ret = EMMC_OK;
    ret = emmc_switch_part(id, partition_number);
    if (ret != EMMC_OK) {
        LOG_WARNING(LOG_MOD_EMMC, "Switching to partition %u failed ret=%d\n",
                partition_number, ret);
        return ret;
    }
    return emmc_write_bytes(id, start, size, buf);
}


 /** @} */ /* end of EMMC_DRIVER group */