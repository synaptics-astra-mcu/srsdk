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

/*******************************************************************************
*                              Include Files
*******************************************************************************/

#include <string.h>
#include <stdio.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <limits.h>
#include "uuid.h"
#include "gpt.h"
#include "gpt_parser.h"
#include "syna_device.h"
#include "logger.h"

/*******************************************************************************
*                              Macro definitions
*******************************************************************************/

#define MAX_GPT_ENTRY           32
#define MAX_ENT_NAME            36
#define GPT_HDR_SIZE_MIN        92U
#define GPT_LBA_SIZE            SDIO_BLK_SIZE
#define GPT_RW_CHUNK_SIZE       (512U * 1024U)
#define START_ADDR_GPT          0x0U /* Start from MBR */
#define GPT_PRI_READ_SIZE       0x6800U  /* 26 KiB */
#define GPT_ALT_READ_SIZE       0x4200U  /* 16.5 KiB */
#define GPT_HEADER_OFFSET       0x200
#define GPT_TABLE_OFFSET        0x400
#define GPT_PART_SIZE           0x4000U  /* GPT TABLE MAXIMUM SIZE 16 KiB */

/*******************************************************************************
*                              Type definitions
*******************************************************************************/

typedef struct {
    int num;
    struct gpt_ent entry[MAX_GPT_ENTRY];
} gpt_table_t;

/*******************************************************************************
 *                              Variable Declarations
*******************************************************************************/

static gpt_table_t gptes;
static uint32_t gpt_entry_hwpart[MAX_GPT_ENTRY];
static gpt_blockdev_en g_blockdev = GPT_BLOCKDEV_EMMC;
static uint32_t g_sdio_instance;
static const gpt_blockdev_ops_t *g_ops;

/*******************************************************************************
*                              Static Functions 
*******************************************************************************/

/**
 * @brief Bounded string length helper.
 *
 * @param[in] s      Input string.
 * @param[in] maxlen Maximum number of bytes to scan.
 *
 * @return Length of @p s, bounded by @p maxlen.
 */
static size_t gpt_strnlen(const char *s, size_t maxlen)
{
    size_t i;
    for (i = 0; i < maxlen && s[i]; i++) {
    }
    return i;
}

/**
 * @brief Convert an EFI UTF-16 partition name to a C string.
 *
 * @param[out] s        Destination buffer.
 * @param[in]  ent_name UTF-16 partition name.
 * @param[in]  n        Size of @p s in bytes.
 */
static void gpt_convert_efi_name_to_char(char *s, const uint16_t *ent_name, int n)
{
    const char *ent_name_tmp = (const char *)ent_name;
    unsigned char index = 0x00;

    memset((void *)s, 0x00, n);

    for (index = 0; (index << 1) < (unsigned int)n; index++) {
        s[index] = ent_name_tmp[index << 1];

        if (!s[index]) {
            break;
        }
    }

    return;
}

/**
 * @brief Log a single GPT entry.
 *
 * @param[in] gpte GPT entry to dump.
 */
static void dump_gpt_entry(struct gpt_ent *gpte)
{
    char ent_name_char[72] = {0};

    if (!gpte) {
        return;
    }

    gpt_convert_efi_name_to_char(ent_name_char, gpte->ent_name, sizeof(gpte->ent_name));

    if (gpte->ent_lba_end >= gpte->ent_lba_start) {
        uint64_t blocks = gpte->ent_lba_end - gpte->ent_lba_start + 1U;
        LOG_INFO(LOG_MOD_SYSTEM, "%s: start=%08" PRIX64 ", end=%08" PRIX64 " blocks(%" PRIX64 ")\n",
                 ent_name_char,
                 (uint64_t)gpte->ent_lba_start,
                 (uint64_t)gpte->ent_lba_end,
                 (uint64_t)blocks);
    }
}

#ifndef GET_ALIGNED
/**
 * @brief Round up an address to the next alignment boundary.
 *
 * @param[in] address Address to align.
 * @param[in] align   Alignment in bytes (power of two expected).
 *
 * @return Aligned address (or @p address if @p align is 0).
 */
static uintptr_t get_aligned(uintptr_t address, uintptr_t align)
{
    if (align == 0U) {
        return address;
    }
    return (address + align - 1U) & ~(align - 1U);
}
#endif

/*******************************************************************************
*                             Function Definitions
*******************************************************************************/

/**
 * @brief Select the GPT block device backend.
 *
 * @param[in] dev Block device type to use.
 *
 * @return 0 on success, -1 on failure.
 */
int gpt_select_blockdev(gpt_blockdev_en dev)
{
    const gpt_blockdev_ops_t *ops = NULL;

    switch (dev) {
    case GPT_BLOCKDEV_EMMC:
        ops = gpt_get_emmc_ops();
        if (ops) {
            g_blockdev = dev;
            g_ops = ops;
            return 0;
        }
        break;
    case GPT_BLOCKDEV_SDIO:
        ops = gpt_get_sdio_ops();
        if (ops) {
            g_blockdev = dev;
            g_ops = ops;
            return 0;
        }
        break;
    default:
        return -1;
    }

    return -1;
}

/**
 * @brief Set SDIO controller instance for GPT access.
 *
 * @param[in] instance SDIO controller instance index.
 *
 * @return 0 on success.
 */
int gpt_set_sdio_instance(uint32_t instance)
{
    g_sdio_instance = instance;
    return 0;
}

/**
 * @brief Get the configured SDIO controller instance.
 *
 * @return SDIO controller instance index.
 */
uint32_t gpt_get_sdio_instance(void)
{
    return g_sdio_instance;
}

/**
 * @brief Dump cached GPT entries to the log.
 */
void dump_gpt_table(void)
{
    int i = 0;
    for (i = 0; i < gptes.num; i++) {
        LOG_DEBUG(LOG_MOD_SYSTEM,"[%02d,sd%02d] ", i, i);
        dump_gpt_entry(&(gptes.entry[i]));
    }
}

/**
 * @brief Parse GPT entries from an in-memory header + entry array.
 *
 * @details Copies non-empty entries into the local cache up to @ref MAX_GPT_ENTRY.
 *
 * @param[in] part  Hardware partition index being parsed, or -1 if N/A.
 * @param[in] hdr   Pointer to GPT header.
 * @param[in] entry Pointer to the first GPT entry in the array.
 *
 * @return 0 on success, -1 on failure.
 */
int parse_gpt_table(int32_t part, struct gpt_hdr *hdr, struct gpt_ent *entry)
{
    uint32_t num_in_hdr;
    uint32_t num_to_scan;
    uint32_t entsz;
    const uint8_t *p = (const uint8_t *)(const void *)entry;

    if (!hdr || !entry) {
        return -1;
    }

    if ((memcmp(hdr->hdr_sig, GPT_HDR_SIG, 8) != 0) || (hdr->hdr_revision != GPT_HDR_REVISION)) {
        if (part >= 0) {
            LOG_DEBUG(LOG_MOD_SYSTEM, "gpt header data corrupted at part %" PRId32 "\n", part);
        } else {
            LOG_DEBUG(LOG_MOD_SYSTEM, "gpt header data corrupted\n");
        }
        return -1;
    }

    if ((hdr->hdr_size < GPT_HDR_SIZE_MIN) || (hdr->hdr_size > GPT_LBA_SIZE)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "invalid gpt header size=%" PRIu32 "\n", hdr->hdr_size);
        return -1;
    }

    num_in_hdr = hdr->hdr_entries;
    entsz = hdr->hdr_entsz;
    if ((entsz < sizeof(struct gpt_ent)) || ((entsz & 0x7U) != 0U)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "invalid gpt entry size: %" PRIu32 "\n", entsz);
        return -1;
    }

    if ((num_in_hdr == 0U) ||
        ((uint64_t)num_in_hdr > (UINT64_MAX / (uint64_t)entsz)) ||
        (((uint64_t)num_in_hdr * (uint64_t)entsz) > GPT_PART_SIZE)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "invalid gpt table size entries=%" PRIu32 " entsz=%" PRIu32 "\n",
                  num_in_hdr, entsz);
        return -1;
    }

    if (gptes.num >= MAX_GPT_ENTRY) {
        return 0;
    }

    num_to_scan = ((MAX_GPT_ENTRY - (uint32_t)gptes.num) > num_in_hdr) ?
                  num_in_hdr : (MAX_GPT_ENTRY - (uint32_t)gptes.num);
    /* TODO: Consider scanning full GPT entry array instead of limiting to MAX_GPT_ENTRY. */

    for (uint32_t i = 0; i < num_to_scan; i++) {
        struct gpt_ent tmp;
        static const struct uuid zero_uuid = {0};

        /*
         * Avoid potentially unaligned accesses: GPT entry array can be only
         * 8-byte aligned and entsz may exceed sizeof(struct gpt_ent).
         */
        memcpy(&tmp, p + ((size_t)i * (size_t)entsz), sizeof(tmp));
        if (memcmp(&tmp.ent_type, &zero_uuid, sizeof(zero_uuid)) == 0) {
            continue;
        }

        memcpy(&gptes.entry[gptes.num], &tmp, sizeof(struct gpt_ent));
        gpt_entry_hwpart[gptes.num] = (part >= 0) ? (uint32_t)part : 0U;
        gptes.num++;
    }

    return 0;
}

/**
 * @brief Convert a UUID to a string.
 *
 * @param[out] s   Destination string buffer.
 * @param[in]  len Size of @p s in bytes (must be >= @ref UUID_STR_LEN).
 * @param[in]  u   UUID to convert.
 */
void uuid_to_str(char *s, size_t len, const struct uuid *u)
{
    if (!s || !u) {
        return;
    }

    if (len < UUID_STR_LEN) {
        return;
    }

    snprintf(s, len,
             "%08x-%04x-%04x-%04x-%04x%04x%04x",
             u->time_low,
             u->time_mid,
             u->time_hi_and_version,
             (u->clock_seq_hi_and_reserved << 8) | u->clock_seq_low,
             (u->node[0] << 8) | u->node[1],
             (u->node[2] << 8) | u->node[3],
             (u->node[4] << 8) | u->node[5]);
}

/**
 * @brief Read and parse the device's GPT and cache partition entries.
 *
 * @details
 * The caller must provide a temporary buffer in @p tbuff. For EMMC/SDIO DMA
 * transfers, the code aligns the buffer pointer to a 512-byte boundary.
 *
 * Required buffer size:
 * - At least @ref GPT_PRI_READ_SIZE bytes after alignment.
 * - Since the aligned pointer may advance by up to 511 bytes, callers should
 *   provide at least (@ref GPT_PRI_READ_SIZE + 511) bytes in total.
 *
 * @note
 * This function currently uses fixed offsets for header/table within the
 * pre-read region. See TODOs below for using header-derived LBAs.
 *
 * @param[in] tbuff Temporary buffer used for GPT reads (must be non-NULL).
 *
 * @return 0 on success, -1 on failure.
 */
int get_gpt(void *tbuff)
{
    /* Buffer must be at least 512-byte aligned because of the DMA requirement. */
    unsigned char *buff;

    int ret;
    struct gpt_hdr *hdr = NULL;
    struct gpt_ent *entry = NULL;
    uint64_t cap_bytes = 0;
    uint64_t start = START_ADDR_GPT;

    if (!tbuff) {
        return -1;
    }

    buff = (unsigned char *)(uintptr_t)get_aligned((uintptr_t)tbuff, 512U);

    if (!g_ops) {
        (void)gpt_select_blockdev(g_blockdev);
    }
    if (!g_ops || !g_ops->read || !g_ops->get_capacity) {
        LOG_ERROR(LOG_MOD_SYSTEM, "no GPT blockdev ops registered\n");
        goto gpt_err;
    }

    gptes.num = 0;
    (void)memset(gpt_entry_hwpart, 0, sizeof(gpt_entry_hwpart));

    if ((g_blockdev == GPT_BLOCKDEV_EMMC) && g_ops->select_partition) {
        uint32_t i;
        uint32_t part;
        static const uint32_t legacy_parts[] = {0U, 4U, 5U, 6U, 7U};
        static const uint32_t local_parts[] = {0U, 1U, 2U, 3U};
        const uint32_t *parts = legacy_parts;
        size_t part_count = sizeof(legacy_parts) / sizeof(legacy_parts[0]);

        /*
         * Some platforms expose legacy eMMC partition IDs (0,4..7), while
         * others support direct driver IDs (0..3). Probe once and adapt.
         */
        if (g_ops->select_partition(4U) != 0) {
            parts = local_parts;
            part_count = sizeof(local_parts) / sizeof(local_parts[0]);
        }
        ret = g_ops->select_partition(0U);
        if (ret != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM,
            "failed to restore eMMC user partition\n");
            goto gpt_err;
        }

        for (i = 0U; i < part_count; i++) {
            part = parts[i];
            if (g_ops->select_partition(part) != 0) {
                LOG_DEBUG(LOG_MOD_SYSTEM, "select eMMC partition failed at part %" PRIu32 "\n", part);
                continue;
            }

            /* Primary GPT in selected hardware partition. */
            start = START_ADDR_GPT;
            if (g_ops->read(start, GPT_PRI_READ_SIZE, buff) != 0) {
                LOG_DEBUG(LOG_MOD_SYSTEM, "read primary gpt error at part %" PRIu32 "\n", part);
                break;
            }

            hdr = (struct gpt_hdr *)(buff + GPT_HEADER_OFFSET);
            entry = (struct gpt_ent *)(buff + GPT_TABLE_OFFSET);

            if (parse_gpt_table((int32_t)part, hdr, entry) == 0) {
                continue;
            }

            if (part == 0U) {
                /* Backup GPT fallback is only valid for user area (part 0). */
                if (g_ops->get_capacity(&cap_bytes) != 0) {
                    LOG_ERROR(LOG_MOD_SYSTEM, "read capacity error\n");
                    goto gpt_err;
                }

                if (cap_bytes < GPT_ALT_READ_SIZE) {
                    LOG_ERROR(LOG_MOD_SYSTEM, "capacity too small\n");
                    goto gpt_err;
                }

                start = cap_bytes - GPT_ALT_READ_SIZE;
                if (g_ops->read(start, GPT_ALT_READ_SIZE, buff) != 0) {
                    LOG_DEBUG(LOG_MOD_SYSTEM, "read alt gpt error at part 0\n");
                    goto gpt_err;
                }

                hdr = (struct gpt_hdr *)(buff + GPT_PART_SIZE);
                entry = (struct gpt_ent *)(buff);
                (void)parse_gpt_table((int32_t)part, hdr, entry);
            }
        }

        ret = g_ops->select_partition(0U);
        if (ret != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM,
            "failed to restore eMMC user partition\n");
            goto gpt_err;
        }
        if (gptes.num == 0) {
            goto gpt_err;
        }
        return 0;
    }

    if (g_ops->get_capacity(&cap_bytes) != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "read capacity error\n");
        goto gpt_err;
    }

    if (cap_bytes < GPT_PRI_READ_SIZE) {
        LOG_ERROR(LOG_MOD_SYSTEM, "capacity too small for primary GPT read\n");
        goto alt_gpt;
    }

    /* TODO: Do not assume fixed GPT offsets; validate using header fields (LBA/entry LBA). */
    /* TODO: Validate GPT header fields (hdr_lba_self, hdr_lba_alt, usable LBA range). */
    /* TODO: Implement CRC32 validation for GPT header and partition entries. */

    /* primary_gpt: */
    if (g_ops->read(start, GPT_PRI_READ_SIZE, buff) != 0) {
        LOG_DEBUG(LOG_MOD_SYSTEM, "read primary gpt error\n");
        goto alt_gpt;
    }
    hdr = (struct gpt_hdr *)(buff + GPT_HEADER_OFFSET);
    entry = (struct gpt_ent *)(buff + GPT_TABLE_OFFSET);

    goto gpt_parse;
alt_gpt:
    if (cap_bytes < GPT_ALT_READ_SIZE) {
        LOG_ERROR(LOG_MOD_SYSTEM, "capacity too small\n");
        goto gpt_err;
    }
    start = cap_bytes - GPT_ALT_READ_SIZE;
    if (g_ops->read(start, GPT_ALT_READ_SIZE, buff) != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "read alt gpt error\n");
        goto gpt_err;
    }
    hdr = (struct gpt_hdr *)(buff + GPT_PART_SIZE);
    entry = (struct gpt_ent *)(buff);

gpt_parse:
    ret = parse_gpt_table(-1, hdr, entry);

    if (ret != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "parse partition info error\n");
        return -1;
    }
    return 0;

gpt_err:
    LOG_ERROR(LOG_MOD_SYSTEM, "both primary and alt gpt are wrong!\n");
    return -1;
}

/*
 * GPT buffer requirements:
 * - Buffer must be >= GPT_PRI_READ_SIZE bytes after 512B alignment adjustment.
 * - Callers should provide at least (GPT_PRI_READ_SIZE + 511) bytes total.
 */

/**
 * @brief Read GPT and cache partition entries.
 *
 * @param[in] tbuff Temporary buffer used for GPT reads.
 *
 * @return 0 on success, -1 on failure.
 */
int get_partition_info(void *tbuff)
{
    int ret;

    ret = get_gpt(tbuff);
    if (ret != 0) {
        return -1;
    }

    return 0;
}


/**
 * @brief Find a cached partition entry by name.
 *
 * @param[in] name Partition name (UTF-8/ASCII).
 *
 * @return Entry index on success, @ref PARTITION_NOT_EXIST on failure.
 */
int find_partition(const char *name)
{
    int i = 0;
    char ent_name_char[72] = {0};

    if (!name) {
        return PARTITION_NOT_EXIST;
    }

    for (i = 0; i < gptes.num; i++) {
        gpt_convert_efi_name_to_char(ent_name_char, gptes.entry[i].ent_name, sizeof(gptes.entry[i].ent_name));
        if (gpt_strnlen(name, MAX_ENT_NAME) != gpt_strnlen(ent_name_char, MAX_ENT_NAME)) {
            continue;
        }
        if (memcmp(name, ent_name_char, gpt_strnlen(name, MAX_ENT_NAME)) == 0) {
            return i;
        }
    }

    return PARTITION_NOT_EXIST;
}

/**
 * @brief Copy cached GPT entry @p num into @p gpte.
 *
 * @return Entry index on success, @ref PARTITION_NOT_EXIST on failure.
 */
int fetch_partition_info(int num, struct gpt_ent *gpte)
{
    if (!gpte) {
        return PARTITION_NOT_EXIST;
    }

    if ((num >= 0) && (num < gptes.num)) {
        if ((g_blockdev == GPT_BLOCKDEV_EMMC) && g_ops && g_ops->select_partition) {
            if (g_ops->select_partition(gpt_entry_hwpart[num]) != 0) {
                LOG_ERROR(LOG_MOD_SYSTEM,
                          "failed to select eMMC partition=%" PRIu32 " for GPT entry=%d\n",
                          gpt_entry_hwpart[num], num);
                return PARTITION_NOT_EXIST;
            }
        }
        memcpy(gpte, &(gptes.entry[num]), sizeof(struct gpt_ent));
        return num;
    }
    return PARTITION_NOT_EXIST;
}

/**
 * @brief Get the number of cached GPT entries.
 *
 * @return Number of cached partition entries.
 */
unsigned int get_gpt_entry_number(void)
{
    return gptes.num;
}

/**
 * @brief Read a partition image from the beginning of the partition.
 *
 * @return 0 on success, -1 on failure.
 */
long long read_image(struct gpt_ent *gpte, unsigned int image_size, unsigned char *image_buff)
{
    return read_image_from_offset(gpte, 0, image_size, image_buff);
}

/**
 * @brief Read a partition image by partition name.
 *
 * @return 0 on success, -1 on failure.
 */
long long read_image_by_ptname(const char *module_name, unsigned int image_size, unsigned char *image_buff)
{
    struct gpt_ent gpte;
    int pt_index = find_partition(module_name);
    if (pt_index < 0) {
        return -1;
    }
    (void)fetch_partition_info(pt_index, &gpte);

    return read_image(&gpte, image_size, image_buff);
}

/**
 * @brief Read bytes from a partition at a given offset.
 *
 * @details Validates offset/size against the cached partition bounds and reads
 *          from the selected block device.
 *
 * @return 0 on success, -1 on failure.
 */
long long read_image_from_offset(struct gpt_ent *gpte, unsigned int pt_offset, unsigned int size, unsigned char *image_buf)
{
    uint64_t part_blocks;
    uint64_t part_bytes;
    uint64_t start;
    uint32_t remaining = size;
    const uint32_t chunk_size = GPT_RW_CHUNK_SIZE;

    if (size == 0U) {
        return 0;
    }

    if (!gpte || !image_buf) {
        return -1;
    }

    if (gpte->ent_lba_end < gpte->ent_lba_start) {
        LOG_ERROR(LOG_MOD_SYSTEM, "invalid partition range\n");
        return -1;
    }

    part_blocks = gpte->ent_lba_end - gpte->ent_lba_start + 1U;
    if (part_blocks > (UINT64_MAX / SDIO_BLK_SIZE)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "partition size overflow\n");
        return -1;
    }
    part_bytes = part_blocks * SDIO_BLK_SIZE;
    if ((uint64_t)pt_offset > part_bytes) {
        LOG_ERROR(LOG_MOD_SYSTEM, "partition offset out of range\n");
        return -1;
    }
    if ((uint64_t)remaining > (part_bytes - (uint64_t)pt_offset)) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                  "image exceeds partition (offset=%" PRIu32 " size=%" PRIu32 " part_bytes=%" PRIu64 ")\n",
                  pt_offset, size, part_bytes);
        return -1;
    }

    if ((uint64_t)gpte->ent_lba_start > (UINT64_MAX / (uint64_t)SDIO_BLK_SIZE)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "partition start overflow\n");
        return -1;
    }
    start = (uint64_t)gpte->ent_lba_start * (uint64_t)SDIO_BLK_SIZE;
    if (start > (UINT64_MAX - (uint64_t)pt_offset)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "partition start+offset overflow\n");
        return -1;
    }
    start += (uint64_t)pt_offset;

    if (!g_ops) {
        (void)gpt_select_blockdev(g_blockdev);
    }
    if (!g_ops || !g_ops->read) {
        LOG_ERROR(LOG_MOD_SYSTEM, "no read op\n");
        return -1;
    }

    while (remaining > 0U) {
        uint32_t cur = (remaining < chunk_size) ? remaining : chunk_size;
        if (g_ops->read(start, cur, (uint8_t *)image_buf) != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM, "blockdev read error\n");
            return -1;
        }
        remaining -= cur;
        start += cur;
        image_buf += cur;
    }

    return 0;
}

/**
 * @brief Write a partition image from the beginning of the partition.
 *
 * @return 0 on success, -1 on failure.
 */
long long write_image(struct gpt_ent *gpte, unsigned int image_size, unsigned char *image_buff)
{
    return write_image_to_offset(gpte, 0, image_size, image_buff);
}

/**
 * @brief Write bytes to a partition at a given offset.
 *
 * @return 0 on success, -1 on failure.
 */
long long write_image_to_offset(struct gpt_ent *gpte, unsigned int pt_offset, unsigned int size, unsigned char *image_buf)
{
    uint64_t part_blocks;
    uint64_t part_bytes;
    uint64_t start;

    if (!gpte || !image_buf) {
        return -1;
    }

    if (size == 0U) {
        return 0;
    }

    if (gpte->ent_lba_end < gpte->ent_lba_start) {
        return -1;
    }

    part_blocks = gpte->ent_lba_end - gpte->ent_lba_start + 1U;
    if (part_blocks > (UINT64_MAX / SDIO_BLK_SIZE)) {
        return -1;
    }
    part_bytes = part_blocks * SDIO_BLK_SIZE;
    if ((uint64_t)pt_offset > part_bytes) {
        return -1;
    }
    if ((uint64_t)size > (part_bytes - (uint64_t)pt_offset)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "write exceeds partition\n");
        return -1;
    }

    if ((uint64_t)gpte->ent_lba_start > (UINT64_MAX / (uint64_t)SDIO_BLK_SIZE)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "partition start overflow\n");
        return -1;
    }
    start = (uint64_t)gpte->ent_lba_start * (uint64_t)SDIO_BLK_SIZE;
    if (start > (UINT64_MAX - (uint64_t)pt_offset)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "partition start+offset overflow\n");
        return -1;
    }
    start += (uint64_t)pt_offset;

    if (!g_ops) {
        (void)gpt_select_blockdev(g_blockdev);
    }
    if (!g_ops || !g_ops->write) {
        LOG_ERROR(LOG_MOD_SYSTEM, "no write op\n");
        return -1;
    }

    return g_ops->write(start, size, (uint8_t *)image_buf);
}
