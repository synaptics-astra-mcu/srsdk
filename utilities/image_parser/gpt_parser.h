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

#ifndef _GPT_PARSER_H_
#define _GPT_PARSER_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include Files
*******************************************************************************/

#include <stddef.h>
#include <stdint.h>
#include "gpt.h"

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/

#define PARTITION_NOT_EXIST        (-1)

/* FIXME: U-Boot uses this format to set UTF16 characters currently. */
/* Add below definitions just for common drivers. */
#define BL_NORMAL_NAME          "bl_normal"
#define KERNEL_NAME             "boot"
#define RECOVERY_NAME           "recovery"
#define FTS_NAME                "fts"
#define DEVINFO_NAME            "devinfo"
#define MISC_NAME               "misc"
#define FRP_NAME                "frp"
#define KERNEL_A_NAME           "boot_a"
#define KERNEL_B_NAME           "boot_b"
#define LOGO_A_NAME             "fastlogo_a"
#define LOGO_B_NAME             "fastlogo_b"
#define TZK_A_NAME              "tzk_a"
#define TZK_B_NAME              "tzk_b"
#define BL_A_NAME               "bl_a"
#define BL_B_NAME               "bl_b"
#define FASTBOOT_A_NAME         "fastboot_a"
#define FASTBOOT_B_NAME         "fastboot_b"
#define KEY_A_NAME              "key_a"
#define KEY_B_NAME              "key_b"
#define DTBO_A_NAME             "dtbo_a"
#define DTBO_B_NAME             "dtbo_b"
#define FIRMWARE_A_NAME         "firmware_a"
#define FIRMWARE_B_NAME         "firmware_b"
#define VENDOR_BOOT_A_NAME      "vendor_boot_a"
#define VENDOR_BOOT_B_NAME      "vendor_boot_b"
#define INIT_BOOT_A_NAME        "init_boot_a"
#define INIT_BOOT_B_NAME        "init_boot_b"
#define SM_FW_A_NAME            "sysmgr_a"
#define SM_FW_B_NAME            "sysmgr_b"

#define SDIO_BLK_SIZE           0x200
#define UUID_STR_LEN            37

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

typedef enum {
    GPT_BLOCKDEV_EMMC = 0,
    GPT_BLOCKDEV_SDIO = 1,
} gpt_blockdev_en;

typedef struct {
    int (*read)(uint64_t addr, uint32_t size, uint8_t *buf);
    int (*write)(uint64_t addr, uint32_t size, uint8_t *buf);
    int (*get_capacity)(uint64_t *bytes);
    int (*select_partition)(uint32_t part);
} gpt_blockdev_ops_t;

/*******************************************************************************
*                              API Declarations
*******************************************************************************/

/**
 * @brief Get EMMC block device operations for GPT access.
 *
 * @return Pointer to ops on success, NULL if not available.
 */
__attribute__((weak)) const gpt_blockdev_ops_t *gpt_get_emmc_ops(void);

/**
 * @brief Get SDIO block device operations for GPT access.
 *
 * @return Pointer to ops on success, NULL if not available.
 */
__attribute__((weak)) const gpt_blockdev_ops_t *gpt_get_sdio_ops(void);

/**
 * @brief Dump cached GPT entries to the log.
 */
void dump_gpt_table(void);

/**
 * @brief Parse GPT entries from an in-memory header + entry array.
 *
 * @details Copies non-empty entries into the local cache.
 *
 * @param[in] part  Hardware partition index being parsed, or -1 if N/A.
 * @param[in] hdr   Pointer to GPT header.
 * @param[in] entry Pointer to the first GPT entry in the array.
 *
 * @return 0 on success, -1 on failure.
 */
int parse_gpt_table(int32_t part, struct gpt_hdr *hdr, struct gpt_ent *entry);

/**
 * @brief Convert a UUID to a string.
 *
 * @param[out] s   Destination string buffer.
 * @param[in]  len Size of @p s in bytes (must be >= @ref UUID_STR_LEN).
 * @param[in]  u   UUID to convert.
 */
void uuid_to_str(char *s, size_t len, const struct uuid *u);

/**
 * @brief Read and parse the device's GPT and cache partition entries.
 *
 * @param[in] tbuff Temporary buffer used for GPT reads.
 *
 * @return 0 on success, -1 on failure.
 */
int get_gpt(void *tbuff);

/**
 * @brief Read GPT and cache partition entries.
 *
 * @param[in] tbuff Temporary buffer used for GPT reads.
 *
 * @return 0 on success, -1 on failure.
 */
int get_partition_info(void *tbuff);

/**
 * @brief Find a cached partition entry by name.
 *
 * @param[in] name Partition name (UTF-8/ASCII).
 *
 * @return Entry index on success, @ref PARTITION_NOT_EXIST on failure.
 */
int find_partition(const char *name);

/**
 * @brief Copy cached GPT entry @p num into @p gpte.
 *
 * @param[in]  num  Entry index.
 * @param[out] gpte Destination GPT entry.
 *
 * @return Entry index on success, @ref PARTITION_NOT_EXIST on failure.
 */
int fetch_partition_info(int num, struct gpt_ent *gpte);

/**
 * @brief Get the number of cached GPT entries.
 *
 * @return Number of cached partition entries.
 */
unsigned int get_gpt_entry_number(void);

/**
 * @brief Read a partition image from the beginning of the partition.
 *
 * @param[in]  gpte       Partition entry.
 * @param[in]  image_size Bytes to read.
 * @param[out] image_buff Destination buffer.
 *
 * @return 0 on success, -1 on failure.
 */
long long read_image(struct gpt_ent *gpte, unsigned int image_size, unsigned char *image_buff);

/**
 * @brief Read bytes from a partition at a given offset.
 *
 * @param[in]  gpte      Partition entry.
 * @param[in]  pt_offset Offset in bytes from partition start.
 * @param[in]  size      Bytes to read.
 * @param[out] image_buf Destination buffer.
 *
 * @return 0 on success, -1 on failure.
 */
long long read_image_from_offset(struct gpt_ent *gpte, unsigned int pt_offset, unsigned int size, unsigned char *image_buf);

/**
 * @brief Read a partition image by partition name.
 *
 * @param[in]  module_name Partition name (UTF-8/ASCII).
 * @param[in]  image_size  Bytes to read.
 * @param[out] image_buff  Destination buffer.
 *
 * @return 0 on success, -1 on failure.
 */
long long read_image_by_ptname(const char *module_name, unsigned int image_size, unsigned char *image_buff);

/**
 * @brief Write a partition image from the beginning of the partition.
 *
 * @param[in] gpte       Partition entry.
 * @param[in] image_size Bytes to write.
 * @param[in] image_buff Source buffer.
 *
 * @return 0 on success, -1 on failure.
 */
long long write_image(struct gpt_ent *gpte, unsigned int image_size, unsigned char *image_buff);

/**
 * @brief Write bytes to a partition at a given offset.
 *
 * @param[in] gpte      Partition entry.
 * @param[in] pt_offset Offset in bytes from partition start.
 * @param[in] size      Bytes to write.
 * @param[in] image_buf Source buffer.
 *
 * @return 0 on success, -1 on failure.
 */
long long write_image_to_offset(struct gpt_ent *gpte, unsigned int pt_offset, unsigned int size, unsigned char *image_buf);

/**
 * @brief Select which block device implementation GPT/partition reads use.
 *
 * Default is GPT_BLOCKDEV_EMMC.
 *
 * @return 0 on success, -1 if the device is not available/enabled.
 */
int gpt_select_blockdev(gpt_blockdev_en dev);

/**
 * @brief Set SDIO instance used when GPT_BLOCKDEV_SDIO is selected.
 *
 * @note For SDIO0/SDIO1, pass 0/1 respectively.
 *
 * @return 0 on success, -1 if SDIO is not available/enabled.
 */
int gpt_set_sdio_instance(uint32_t instance);

/**
 * @brief Get SDIO instance used when GPT_BLOCKDEV_SDIO is selected.
 *
 * @return uint32_t - SDIO instance.
 */
uint32_t gpt_get_sdio_instance(void);

#ifdef __cplusplus
}
#endif

#endif
