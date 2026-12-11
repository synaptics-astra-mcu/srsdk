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
#include "gpt_parser.h"

#if CONFIG_MODULE_EMMC_ENABLED

#include "emmc.h"
#include "syna_device.h"

static uint32_t gpt_emmc_part;

/**
 * @brief Read bytes from eMMC at a byte address.
 */
static int gpt_emmc_read(uint64_t addr, uint32_t size, uint8_t *buf)
{
    if (!buf || size == 0U) {
        return 0;
    }
    return (emmc_switch_part_read_bytes(EMMC_INSTANCE_0, gpt_emmc_part, addr, size, DDR_REGION_MCU2SOC(buf)) == 0) ? 0 : -1;
}

/**
 * @brief Write bytes to eMMC at a byte address.
 */
static int gpt_emmc_write(uint64_t addr, uint32_t size, uint8_t *buf)
{
    if (!buf || size == 0U) {
        return 0;
    }
    return (emmc_switch_part_write_bytes(EMMC_INSTANCE_0, gpt_emmc_part, addr, size, (uint8_t *)DDR_REGION_MCU2SOC(buf)) == 0) ? 0 : -1;
}

/**
 * @brief Get eMMC device capacity in bytes.
 */
static int gpt_emmc_get_capacity(uint64_t *bytes)
{
    if (!bytes) {
        return -1;
    }
    *bytes = emmc_get_capacity_bytes(EMMC_INSTANCE_0);
    return 0;
}

static int gpt_emmc_select_partition(uint32_t part)
{
    if (part >= (uint32_t)EMMC_HWPART_COUNT) {
        return -1;
    }
    gpt_emmc_part = part;
    return 0;
}

static const gpt_blockdev_ops_t gpt_emmc_ops = {
    .read = gpt_emmc_read,
    .write = gpt_emmc_write,
    .get_capacity = gpt_emmc_get_capacity,
    .select_partition = gpt_emmc_select_partition,
};

/**
 * @brief Get the eMMC-backed GPT block device operations.
 */
const gpt_blockdev_ops_t *gpt_get_emmc_ops(void)
{
    return &gpt_emmc_ops;
}

#endif
