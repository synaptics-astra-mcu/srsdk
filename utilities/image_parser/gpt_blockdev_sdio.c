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

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "gpt_parser.h"

#if CONFIG_MODULE_SDIO_ENABLED

#include "sdio.h"

#define GPT_SDIO_MAX_BLOCKS_PER_CMD  (0xFFFFU) /* SDIO_CMD23_BLOCKS_NUM_MASK */
#define GPT_SDIO_TIMEOUT             (0xEU)    /* SDIO_MAX_TIMEOUT from sdio.c */

/**
 * @brief Check whether a pointer is 4-byte aligned.
 */
static bool gpt_is_aligned_4(const void *p)
{
    return ((((uintptr_t)p) & 0x3U) == 0U);
}

/**
 * @brief Read bytes from SDIO at a byte address.
 */
static int gpt_sdio_read_bytes(uint64_t start, uint32_t size, uint8_t *dest)
{
    const sdio_instance_en inst = (sdio_instance_en)gpt_get_sdio_instance();
    uint8_t scratch[SDIO_BLK_SIZE] __attribute__((aligned(4)));
    sdio_write_read_config_t cfg = {
        .data = (uint32_t *)scratch,
        .address = 0,
        .numberOfBlocks = 0,
        .autoCommand = SDIO_AUTO_CMD_NONE,
        .dataTimeout = GPT_SDIO_TIMEOUT,
        .enReliableWrite = false,
        .enableDma = false,
    };

    if (!dest || size == 0U) {
        return 0;
    }

    uint64_t block = start / SDIO_BLK_SIZE;
    uint32_t offset = (uint32_t)(start % SDIO_BLK_SIZE);

    while (size > 0U) {
        if ((offset != 0U) || !gpt_is_aligned_4(dest)) {
            cfg.data = (uint32_t *)scratch;
            cfg.address = (uint32_t)block;
            cfg.numberOfBlocks = 1U;
            cfg.autoCommand = SDIO_AUTO_CMD_NONE;
            if (sdio_sd_card_read(inst, &cfg) != SDIO_OK) {
                return -1;
            }

            uint32_t copy_len = SDIO_BLK_SIZE - offset;
            if (copy_len > size) {
                copy_len = size;
            }
            memcpy(dest, &scratch[offset], copy_len);

            dest += copy_len;
            size -= copy_len;
            block += 1U;
            offset = 0U;
            continue;
        }

        if (size < SDIO_BLK_SIZE) {
            cfg.data = (uint32_t *)scratch;
            cfg.address = (uint32_t)block;
            cfg.numberOfBlocks = 1U;
            cfg.autoCommand = SDIO_AUTO_CMD_NONE;
            if (sdio_sd_card_read(inst, &cfg) != SDIO_OK) {
                return -1;
            }
            memcpy(dest, scratch, size);
            return 0;
        }

        uint32_t blocks = size / SDIO_BLK_SIZE;
        if (blocks > GPT_SDIO_MAX_BLOCKS_PER_CMD) {
            blocks = GPT_SDIO_MAX_BLOCKS_PER_CMD;
        }

        cfg.data = (uint32_t *)dest;
        cfg.address = (uint32_t)block;
        cfg.numberOfBlocks = blocks;
        cfg.autoCommand = (blocks > 1U) ? SDIO_AUTO_CMD_12 : SDIO_AUTO_CMD_NONE;

        if (sdio_sd_card_read(inst, &cfg) != SDIO_OK) {
            return -1;
        }

        uint32_t bytes = blocks * SDIO_BLK_SIZE;
        dest += bytes;
        size -= bytes;
        block += blocks;
    }

    return 0;
}

/**
 * @brief Write bytes to SDIO at a byte address.
 */
static int gpt_sdio_write_bytes(uint64_t addr, uint32_t size, uint8_t *buf)
{
    const sdio_instance_en inst = (sdio_instance_en)gpt_get_sdio_instance();
    uint8_t scratch[SDIO_BLK_SIZE] __attribute__((aligned(4)));
    sdio_write_read_config_t cfg = {
        .data = (uint32_t *)scratch,
        .address = 0,
        .numberOfBlocks = 0,
        .autoCommand = SDIO_AUTO_CMD_NONE,
        .dataTimeout = GPT_SDIO_TIMEOUT,
        .enReliableWrite = false,
        .enableDma = false,
    };

    if (!buf || size == 0U) {
        return 0;
    }

    uint64_t block = addr / SDIO_BLK_SIZE;
    uint32_t offset = (uint32_t)(addr % SDIO_BLK_SIZE);

    while (size > 0U) {
        /* If the write isn't a full aligned block write, do RMW on a scratch block. */
        if ((offset != 0U) || (size < SDIO_BLK_SIZE) || !gpt_is_aligned_4(buf)) {
            cfg.data = (uint32_t *)scratch;
            cfg.address = (uint32_t)block;
            cfg.numberOfBlocks = 1U;
            cfg.autoCommand = SDIO_AUTO_CMD_NONE;

            if (sdio_sd_card_read(inst, &cfg) != SDIO_OK) {
                return -1;
            }

            uint32_t copy_len = SDIO_BLK_SIZE - offset;
            if (copy_len > size) {
                copy_len = size;
            }
            memcpy(&scratch[offset], buf, copy_len);

            if (sdio_sd_card_write(inst, &cfg) != SDIO_OK) {
                return -1;
            }

            buf += copy_len;
            size -= copy_len;
            block += 1U;
            offset = 0U;
            continue;
        }

        /* Full-block aligned writes can go directly via the user buffer. */
        uint32_t blocks = size / SDIO_BLK_SIZE;
        if (blocks > GPT_SDIO_MAX_BLOCKS_PER_CMD) {
            blocks = GPT_SDIO_MAX_BLOCKS_PER_CMD;
        }

        cfg.data = (uint32_t *)buf;
        cfg.address = (uint32_t)block;
        cfg.numberOfBlocks = blocks;
        cfg.autoCommand = (blocks > 1U) ? SDIO_AUTO_CMD_12 : SDIO_AUTO_CMD_NONE;

        if (sdio_sd_card_write(inst, &cfg) != SDIO_OK) {
            return -1;
        }

        uint32_t bytes = blocks * SDIO_BLK_SIZE;
        buf += bytes;
        size -= bytes;
        block += blocks;
    }

    return 0;
}

/**
 * @brief Get SDIO device capacity in bytes.
 */
static int gpt_sdio_get_capacity(uint64_t *bytes)
{
    uint32_t blocks = 0;

    if (!bytes) {
        return -1;
    }

    if (sdio_get_block_count((sdio_instance_en)gpt_get_sdio_instance(), &blocks) != SDIO_OK) {
        return -1;
    }

    *bytes = (uint64_t)blocks * (uint64_t)SDIO_BLK_SIZE;
    return 0;
}

static const gpt_blockdev_ops_t gpt_sdio_ops = {
    .read = gpt_sdio_read_bytes,
    .write = gpt_sdio_write_bytes,
    .get_capacity = gpt_sdio_get_capacity,
    .select_partition = NULL,
};

/**
 * @brief Get the SDIO-backed GPT block device operations.
 */
const gpt_blockdev_ops_t *gpt_get_sdio_ops(void)
{
    return &gpt_sdio_ops;
}

#endif
